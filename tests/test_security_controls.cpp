// Copyright © 2026 Richard M. Hamilton.
// SPDX-License-Identifier: GPL-3.0-only
// Additional permission: Copperfin Application, Runtime, and Toolchain Exception 1.0; see LICENSE.

#include "copperfin/localization/localization.h"
#include "copperfin/platform/file_version.h"
#include "copperfin/platform/path.h"
#include "copperfin/security/audit_stream.h"
#include "copperfin/security/authorization.h"
#include "copperfin/security/external_process_policy.h"
#include "copperfin/security/external_process_policy_test_hooks.h"
#include "copperfin/security/physical_path_containment.h"
#include "copperfin/security/process_hardening.h"
#include "copperfin/security/secret_provider.h"
#include "copperfin/security/security_model.h"
#include "copperfin/security/sha256.h"
#include "test_environment_support.h"

#include <algorithm>
#include <atomic>
#include <cerrno>
#include <cctype>
#include <chrono>
#include <cstring>
#include <cstdlib>
#include <cwctype>
#include <filesystem>
#include <functional>
#include <fstream>
#include <future>
#include <iostream>
#include <limits>
#include <thread>
#include <vector>

#if defined(_WIN32)
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <csignal>
#include <fcntl.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/un.h>
#include <sys/wait.h>
#include <unistd.h>
#if defined(__linux__)
#include <sys/resource.h>
#endif
#endif

namespace {

using copperfin::test_support::ScopedEnvironmentValue;
using copperfin::test_support::set_env_value;

int failures = 0;

void expect(bool condition, const std::string& message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << "\n";
        ++failures;
    }
}

std::string read_file_bytes(const std::filesystem::path& path) {
    std::ifstream input(path, std::ios::binary);
    return std::string(
        std::istreambuf_iterator<char>(input),
        std::istreambuf_iterator<char>());
}

void write_file_bytes(const std::filesystem::path& path, const std::string& bytes) {
    std::filesystem::create_directories(path.parent_path());
    std::ofstream output(path, std::ios::binary | std::ios::trunc);
    output.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
}

void test_authorization() {
    const auto profile = copperfin::security::default_native_security_profile();
    expect(
        copperfin::security::role_has_permission(profile, "build-engineer", "build.execute"),
        "build-engineer should have build.execute permission");
    expect(
        !copperfin::security::role_has_permission(profile, "developer", "build.release"),
        "developer should not have build.release permission");
}

void test_secret_provider() {
    ScopedEnvironmentValue secret_value("COPPERFIN_TEST_SECRET", "alpha-secret");

    const auto secret = copperfin::security::resolve_secret_reference("env:COPPERFIN_TEST_SECRET");
    expect(secret.ok, "secret provider should resolve env references");
    if (secret.ok) {
        expect(secret.value == "alpha-secret", "resolved secret value should match environment value");
    }

    const auto invalid = copperfin::security::resolve_secret_reference("plain-text-secret");
    expect(!invalid.ok, "secret provider should reject non-provider references");
    expect(
        invalid.error == "Secret reference must use env:<NAME> format.",
        "#2388: secret provider should preserve the default localized invalid-reference diagnostic");
}

void test_audit_stream_chain() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_security_control_tests";
    const fs::path audit_path = temp_root / "audit" / "events.log";

    std::error_code ignored;
    fs::remove_all(temp_root, ignored);

    const auto first = copperfin::security::append_immutable_audit_event(
        audit_path.string(),
        "runtime.start",
        "unit-test-entry-one");
    expect(first.ok, "first audit event append should succeed");

    const auto second = copperfin::security::append_immutable_audit_event(
        audit_path.string(),
        "runtime.complete",
        "unit-test-entry-two");
    expect(second.ok, "second audit event append should succeed");

    std::ifstream input(audit_path, std::ios::binary);
    std::string line;
    int line_count = 0;
    while (std::getline(input, line)) {
        if (!line.empty()) {
            ++line_count;
        }
    }
    expect(line_count == 2, "audit stream should persist appended events");

    fs::remove_all(temp_root, ignored);
}

void test_audit_stream_preserves_unicode_paths() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() /
        copperfin::platform::path_from_utf8_string(
            "copperfin_security_unicode_audit_tests-\xC3\xA9-\xF0\x9F\x9A\x80");
    const fs::path package_root = temp_root / "package";
    const fs::path contained_log = package_root / "logs" /
        copperfin::platform::path_from_utf8_string(
            "security-\xC3\xA9-\xF0\x9F\x9A\x80.log");
    const fs::path direct_log = temp_root / "direct" / "events.log";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(package_root);

    const auto contained = copperfin::security::append_immutable_audit_event_to_contained_file(
        copperfin::platform::path_to_utf8_string(contained_log),
        copperfin::platform::path_to_utf8_string(package_root),
        "runtime.unicode",
        "contained");
    expect(contained.ok, "contained audit append should preserve Unicode package and log paths");
    const auto contained_chain = copperfin::security::verify_immutable_audit_chain(
        copperfin::platform::path_to_utf8_string(contained_log));
    expect(contained_chain.ok && contained_chain.entries == 1U,
           "contained Unicode audit log should retain a valid chain");
    expect(read_file_bytes(contained_log).find("|runtime.unicode|contained|") != std::string::npos,
           "contained Unicode audit log should persist its invariant event fields");

    const auto direct = copperfin::security::append_immutable_audit_event(
        copperfin::platform::path_to_utf8_string(direct_log),
        "runtime.direct",
        "direct");
    expect(direct.ok, "direct audit append should preserve a Unicode parent path");
    const auto direct_chain = copperfin::security::verify_immutable_audit_chain(
        copperfin::platform::path_to_utf8_string(direct_log));
    expect(direct_chain.ok && direct_chain.entries == 1U,
           "direct Unicode audit log should retain a valid chain");

    fs::remove_all(temp_root, ignored);
}

void test_sha256_helpers() {
    const auto digest = copperfin::security::sha256_hex_for_text("copperfin-security");
    expect(digest.ok, "sha256 text digest should succeed");
    if (digest.ok) {
        expect(!digest.hex_digest.empty(), "sha256 digest should not be empty");
        expect(digest.hex_digest.size() == 64U, "sha256 hex digest should be 64 characters");
    }

    const auto missing_file = copperfin::security::sha256_hex_for_file("missing-security-hash-input.bin");
    expect(!missing_file.ok, "sha256 file digest should fail for missing input");
    expect(
        missing_file.error == "Unable to open file for SHA-256: missing-security-hash-input.bin",
        "#2388: SHA-256 file diagnostics should preserve the default localized missing-file message");
}

void test_security_diagnostics_resolve_through_localization_catalog() {
    const auto catalog_root = copperfin::localization::resolve_catalog_root();
    const auto english_catalog = copperfin::localization::load_catalogs(catalog_root, "en-US");
    const auto spanish_catalog = copperfin::localization::load_catalogs(catalog_root, "es-419");
    const auto portuguese_catalog = copperfin::localization::load_catalogs(catalog_root, "pt-BR");
    const auto pseudo_catalog = copperfin::localization::load_catalogs(catalog_root, "qps-ploc");

    expect(
        english_catalog.translate(
            "Security.Secret.Error.EnvironmentVariableNotFound",
            {{"variableName", "COPPERFIN_TEST_MISSING_SECRET"}}) ==
            "Secret environment variable was not found: COPPERFIN_TEST_MISSING_SECRET",
        "#2388: secret diagnostics should preserve named placeholders");
    expect(
        english_catalog.translate("Security.Audit.Error.MalformedLine", {{"lineNumber", "7"}}) ==
            "Malformed audit line 7",
        "#2388: audit diagnostics should resolve through the en-US catalog");
    expect(
        english_catalog.translate("Security.Audit.Error.InvalidExistingLogTail") ==
            "Existing audit log has an invalid or truncated tail.",
        "#3970: invalid existing audit-tail diagnostics should resolve through the en-US catalog");
    expect(
        english_catalog.translate("Security.Audit.Error.ReadExistingLogFailed") ==
            "Unable to read existing audit log.",
        "#3970: existing audit-log read diagnostics should resolve through the en-US catalog");
    expect(
        english_catalog.translate(
            "Security.ExternalProcessPolicy.Error.ResolveExecutableOnPathFailed",
            {{"executableName", "dotnet"}}) ==
            "Unable to resolve executable on PATH: dotnet",
        "#2388: external process diagnostics should preserve executable placeholders");
    expect(
        spanish_catalog.translate("Security.ProcessHardening.Status.NoopOutsideWindows") ==
            "El refuerzo de seguridad de procesos no realiza ninguna acción fuera de Windows por el momento.",
        "#2601: es-419 process-hardening status should localize the prose");
    expect(
        spanish_catalog.translate("Security.Secret.Error.InvalidReferenceFormat") ==
            "La referencia del secreto debe usar el formato env:<NAME>.",
        "#2601: es-419 secret reference format error should localize the prose");
    expect(
        portuguese_catalog.translate("Security.Audit.Error.MalformedLine", {{"lineNumber", "7"}}) ==
            "Linha de auditoria malformada 7",
        "#2601: pt-BR audit malformed-line error should localize the prose");
    expect(
        portuguese_catalog.translate("Security.Sha256.Error.OpenFileFailed", {{"path", "missing.bin"}}) ==
            "Não foi possível abrir o arquivo para SHA-256: missing.bin",
        "#2601: pt-BR SHA-256 open-file error should localize the prose while preserving the path");
    expect(
        pseudo_catalog.translate("Security.ProcessHardening.Status.NoopOutsideWindows") !=
            english_catalog.translate("Security.ProcessHardening.Status.NoopOutsideWindows"),
        "#2388: security diagnostics should be pseudo-localizable");
    expect(
        pseudo_catalog.translate("Security.Audit.Error.InvalidExistingLogTail") !=
            english_catalog.translate("Security.Audit.Error.InvalidExistingLogTail"),
        "#3970: invalid existing audit-tail diagnostics should be pseudo-localizable");
}

void test_security_diagnostics_follow_selected_locale() {
    {
        ScopedEnvironmentValue locale("COPPERFIN_LOCALE");
        set_env_value("COPPERFIN_LOCALE", "es-419", true);
        const auto invalid = copperfin::security::resolve_secret_reference("plain-text-secret");
        expect(!invalid.ok, "#2601: es-419 invalid secret reference should still fail");
        expect(
            invalid.error == "La referencia del secreto debe usar el formato env:<NAME>.",
            "#2601: es-419 invalid secret reference should route through the selected locale");
    }

    {
        ScopedEnvironmentValue locale("COPPERFIN_LOCALE");
        set_env_value("COPPERFIN_LOCALE", "pt-BR", true);
        const auto missing_file = copperfin::security::sha256_hex_for_file("missing-security-hash-input.bin");
        expect(!missing_file.ok, "#2601: pt-BR SHA-256 missing-file lookup should still fail");
        expect(
            missing_file.error == "Não foi possível abrir o arquivo para SHA-256: missing-security-hash-input.bin",
            "#2601: pt-BR SHA-256 missing-file error should route through the selected locale");
    }

    {
        ScopedEnvironmentValue locale("COPPERFIN_LOCALE");
        set_env_value("COPPERFIN_LOCALE", "qps-ploc", true);
        const auto invalid = copperfin::security::resolve_secret_reference("plain-text-secret");
        expect(!invalid.ok, "#2601: qps-ploc invalid secret reference should still fail");
        expect(
            invalid.error.find("[!! ") == 0U &&
                invalid.error.find("Secret reference must use env:<NAME> format.") == std::string::npos,
            "#2601: qps-ploc invalid secret reference should pseudo-localize the prose");
    }
}

void test_security_profile_follows_selected_locale() {
    ScopedEnvironmentValue locale("COPPERFIN_LOCALE");

    set_env_value("COPPERFIN_LOCALE", "en-US", true);
    const auto english_profile = copperfin::security::default_native_security_profile();

    set_env_value("COPPERFIN_LOCALE", "es-419", true);
    const auto spanish_profile = copperfin::security::default_native_security_profile();

    const auto english_project_open = std::find_if(
        english_profile.permissions.begin(),
        english_profile.permissions.end(),
        [](const auto& permission) { return permission.id == "project.open"; });
    const auto spanish_project_open = std::find_if(
        spanish_profile.permissions.begin(),
        spanish_profile.permissions.end(),
        [](const auto& permission) { return permission.id == "project.open"; });
    expect(english_project_open != english_profile.permissions.end(),
           "en-US security profile should expose project.open");
    expect(spanish_project_open != spanish_profile.permissions.end(),
           "es-419 security profile should expose project.open");
    if (english_project_open != english_profile.permissions.end() &&
        spanish_project_open != spanish_profile.permissions.end()) {
        expect(english_project_open->title == "Open Project",
               "initial security profile should use the selected en-US catalog");
        expect(spanish_project_open->title == "Abrir proyecto",
               "subsequent security profile should follow an in-process locale change");
    }
}

// #247 [gap-06a]
void test_authorization_unknown_role_returns_false() {
    const auto profile = copperfin::security::default_native_security_profile();
    expect(
        !copperfin::security::role_has_permission(profile, "completely-unknown-role", "build.execute"),
        "unknown role should return false from role_has_permission");
    expect(
        !copperfin::security::role_has_permission(profile, "", "build.execute"),
        "empty role id should return false from role_has_permission");
}

// #255 [gap-06b]
void test_authorization_empty_permission_returns_false() {
    const auto profile = copperfin::security::default_native_security_profile();
    expect(
        !copperfin::security::role_has_permission(profile, "build-engineer", ""),
        "empty permission id should return false even for a known role");
    expect(
        !copperfin::security::role_has_permission(profile, "build-engineer", "nonexistent.permission"),
        "nonexistent permission id should return false for a known role");
}

// #245 [gap-06c]
void test_secret_provider_missing_env_var_returns_not_ok() {
    // Ensure the variable is absent before testing.
    const std::string missing_var = "COPPERFIN_MISSING_SECRET_XYZ";
    ScopedEnvironmentValue missing_secret(missing_var);

    const auto result = copperfin::security::resolve_secret_reference("env:" + missing_var);
    expect(!result.ok, "resolve_secret_reference should return not-ok for a missing environment variable");
    expect(!result.error.empty(), "resolve_secret_reference should provide an error message for a missing variable");
    expect(
        result.error == "Secret environment variable was not found: " + missing_var,
        "#2388: missing secret diagnostics should preserve variable-name placeholders");
}

void test_secret_provider_rejects_malformed_env_var_names() {
    const auto whitespace = copperfin::security::resolve_secret_reference("env:COPPERFIN BAD SECRET");
    expect(!whitespace.ok, "resolve_secret_reference should reject whitespace in environment variable names");
    expect(whitespace.error.find("invalid characters") != std::string::npos,
           "malformed secret reference should report invalid-character diagnostics");

    const auto equals = copperfin::security::resolve_secret_reference("env:COPPERFIN=BAD");
    expect(!equals.ok, "resolve_secret_reference should reject '=' in environment variable names");
    expect(equals.error.find("invalid characters") != std::string::npos,
           "equals-sign secret reference should report invalid-character diagnostics");

    const auto control = copperfin::security::resolve_secret_reference(std::string("env:COPPERFIN\tBAD"));
    expect(!control.ok, "resolve_secret_reference should reject control characters in environment variable names");
    expect(control.error.find("invalid characters") != std::string::npos,
           "control-character secret reference should report invalid-character diagnostics");
}

// #248 [gap-06d]
void test_audit_stream_tamper_detection() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_security_tamper_tests";
    const fs::path clean_log = temp_root / "clean" / "events.log";
    const fs::path tampered_log = temp_root / "tampered" / "events.log";

    std::error_code ignored;
    fs::remove_all(temp_root, ignored);

    // Build a clean two-entry chain and record the second hash.
    copperfin::security::append_immutable_audit_event(clean_log.string(), "op.one", "clean-detail-one");
    const auto clean_second = copperfin::security::append_immutable_audit_event(
        clean_log.string(), "op.two", "clean-detail-two");
    expect(clean_second.ok, "clean audit chain second append should succeed");

    // Build the same chain in the tampered log.
    copperfin::security::append_immutable_audit_event(tampered_log.string(), "op.one", "clean-detail-one");
    copperfin::security::append_immutable_audit_event(tampered_log.string(), "op.two", "clean-detail-two");

    // Corrupt the tampered log: replace one character in the first line.
    {
        std::ifstream src(tampered_log, std::ios::binary);
        std::string contents((std::istreambuf_iterator<char>(src)), std::istreambuf_iterator<char>());
        if (!contents.empty()) {
                // Corrupt the LAST line's hash field so that the next append picks up a different prev_hash.
                // The last line ends with '|<64-hex-chars>\n'; flip the first hex digit of that hash.
                const auto last_pipe = contents.rfind('|');
                if (last_pipe != std::string::npos && last_pipe + 1 < contents.size()) {
                    const std::size_t hash_pos = last_pipe + 1;
                    contents[hash_pos] = (contents[hash_pos] == 'f') ? '0' : 'f';
                }
        }
        std::ofstream dst(tampered_log, std::ios::trunc | std::ios::binary);
        dst << contents;
    }

    // Append a third entry to each log.
    const auto clean_third = copperfin::security::append_immutable_audit_event(
        clean_log.string(), "op.three", "detail-three");
    const auto tampered_third = copperfin::security::append_immutable_audit_event(
        tampered_log.string(), "op.three", "detail-three");

    expect(clean_third.ok, "clean third append should succeed");
    expect(tampered_third.ok, "tampered third append should still succeed (append does not verify)");

    // The two third-entry hashes must differ because the chain root was mutated.
    expect(
        clean_third.entry_hash != tampered_third.entry_hash,
        "audit chain hash should differ when an earlier entry was tampered");

    fs::remove_all(temp_root, ignored);
}

void test_audit_stream_chain_verification() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_security_audit_verify_tests";
    const fs::path good_log = temp_root / "good" / "events.log";
    const fs::path tampered_log = temp_root / "tampered" / "events.log";
    const fs::path deleted_line_log = temp_root / "deleted" / "events.log";

    std::error_code ignored;
    fs::remove_all(temp_root, ignored);

    const auto one = copperfin::security::append_immutable_audit_event(good_log.string(), "runtime.start", "good-one");
    const auto two = copperfin::security::append_immutable_audit_event(good_log.string(), "runtime.middle", "good-two");
    const auto three = copperfin::security::append_immutable_audit_event(good_log.string(), "runtime.finish", "good-three");
    expect(one.ok && two.ok && three.ok, "good audit chain append operations should succeed");
    if (one.ok && two.ok && three.ok) {
        const auto verify_good = copperfin::security::verify_immutable_audit_chain(good_log.string());
        expect(verify_good.ok, "verify_immutable_audit_chain should validate a clean log");
        expect(verify_good.entries == 3U, "verify_immutable_audit_chain should report all three entries");
    }

    const auto t1 = copperfin::security::append_immutable_audit_event(tampered_log.string(), "runtime.start", "tamper-one");
    expect(t1.ok, "tampered log first append should succeed");
    if (t1.ok) {
        const auto t2 = copperfin::security::append_immutable_audit_event(tampered_log.string(), "runtime.middle", "tamper-two");
        expect(t2.ok, "tampered log second append should succeed");
        if (t2.ok) {
            std::ifstream source(tampered_log, std::ios::binary);
            std::string text((std::istreambuf_iterator<char>(source)), std::istreambuf_iterator<char>());
            const auto hash_pos = text.rfind("tamper-two");
            if (hash_pos != std::string::npos) {
                // Corrupt the visible detail text; hash validation should fail.
                text[hash_pos] = 'x';
            }
            std::ofstream target(tampered_log, std::ios::trunc | std::ios::binary);
            target << text;
        }

        const auto verify_tampered = copperfin::security::verify_immutable_audit_chain(tampered_log.string());
        expect(!verify_tampered.ok, "verify_immutable_audit_chain should fail on tampered detail/hash input");
        expect(!verify_tampered.error.empty(), "audit verification error should be reported for tampered log");
    }

    const auto d1 = copperfin::security::append_immutable_audit_event(deleted_line_log.string(), "runtime.start", "delete-one");
    expect(d1.ok, "deleted-line test first append should succeed");
    if (d1.ok) {
        const auto d2 = copperfin::security::append_immutable_audit_event(deleted_line_log.string(), "runtime.middle", "delete-two");
        expect(d2.ok, "deleted-line test second append should succeed");
    }
    {
        std::ifstream source(deleted_line_log, std::ios::binary);
        std::string contents((std::istreambuf_iterator<char>(source)), std::istreambuf_iterator<char>());
        const auto line_break = contents.find('\n');
        if (line_break != std::string::npos) {
            contents.erase(0, line_break + 1U);
        }
        std::ofstream target(deleted_line_log, std::ios::trunc | std::ios::binary);
        target << contents;
    }
    const auto verify_deleted = copperfin::security::verify_immutable_audit_chain(deleted_line_log.string());
    expect(!verify_deleted.ok, "verify should fail when a middle audit line is removed");
    expect(!verify_deleted.error.empty(), "audit verification should report chain break for deleted line");

    fs::remove_all(temp_root, ignored);
}

#if !defined(_WIN32)
bool verify_nonregular_path_promptly_rejected(const std::filesystem::path& path, const std::string& label) {
    const pid_t child = ::fork();
    if (child < 0) {
        expect(false, label + ": watchdog child should start");
        return false;
    }
    if (child == 0) {
        const auto result = copperfin::security::verify_immutable_audit_chain(path.string());
        _exit(!result.ok && !result.error.empty() ? EXIT_SUCCESS : EXIT_FAILURE);
    }

    int status = 0;
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(2);
    while (std::chrono::steady_clock::now() < deadline) {
        const pid_t waited = ::waitpid(child, &status, WNOHANG);
        if (waited == child) {
            const bool rejected = WIFEXITED(status) && WEXITSTATUS(status) == EXIT_SUCCESS;
            expect(rejected, label + ": public verifier should reject promptly");
            return rejected;
        }
        if (waited < 0) {
            expect(false, label + ": waitpid should succeed");
            return false;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    (void)::kill(child, SIGKILL);
    (void)::waitpid(child, &status, 0);
    expect(false, label + ": verifier blocked instead of rejecting promptly");
    return false;
}

void test_audit_chain_rejects_fifo_paths_and_binds_read_to_open_file() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() /
        ("copperfin_security_audit_fifo_" +
         std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    std::error_code error;
    fs::create_directories(temp_root, error);
    expect(!error, "audit FIFO test directory should be created");

    const fs::path absent = temp_root / "absent.log";
    const auto absent_result = copperfin::security::verify_immutable_audit_chain(absent.string());
    expect(absent_result.ok && absent_result.entries == 0U,
           "missing audit log should preserve the established empty-chain result");

    const fs::path empty = temp_root / "empty.log";
    write_file_bytes(empty, {});
    const auto empty_result = copperfin::security::verify_immutable_audit_chain(empty.string());
    expect(empty_result.ok && empty_result.entries == 0U, "empty regular audit log should verify");

    const fs::path valid = temp_root / "valid.log";
    const auto appended = copperfin::security::append_immutable_audit_event(
        valid.string(), "runtime.test", "fifo-regression");
    expect(appended.ok, "valid audit fixture should be created");
    const auto valid_result = copperfin::security::verify_immutable_audit_chain(valid.string());
    expect(valid_result.ok && valid_result.entries == 1U,
           "valid regular audit log should still verify through the opened descriptor");

    const fs::path malformed = temp_root / "malformed.log";
    write_file_bytes(malformed, "not|a|valid|audit|chain|line\n");
    const auto malformed_result = copperfin::security::verify_immutable_audit_chain(malformed.string());
    expect(!malformed_result.ok && !malformed_result.error.empty(),
           "malformed regular audit log should remain a structured verification failure");

    const fs::path unreadable = temp_root / "unreadable.log";
    write_file_bytes(unreadable, read_file_bytes(valid));
    expect(::chmod(unreadable.c_str(), 0000) == 0, "unreadable regular audit fixture should be set up");
    const int readability_probe = ::open(unreadable.c_str(), O_RDONLY | O_CLOEXEC);
    if (readability_probe < 0 && (errno == EACCES || errno == EPERM)) {
        const auto unreadable_result = copperfin::security::verify_immutable_audit_chain(
            unreadable.string());
        expect(unreadable_result.ok && unreadable_result.entries == 0U,
               "unopenable regular audit log should preserve the empty-chain result");
    }
    if (readability_probe >= 0) {
        (void)::close(readability_probe);
    }
    expect(::chmod(unreadable.c_str(), 0600) == 0,
           "unreadable regular audit fixture should restore owner access");

    const fs::path fifo = temp_root / "events.fifo";
    expect(::mkfifo(fifo.c_str(), 0600) == 0, "audit FIFO fixture should be created");
    (void)verify_nonregular_path_promptly_rejected(fifo, "direct FIFO");

    const fs::path fifo_link = temp_root / "events-link.log";
    fs::create_symlink(fifo.filename(), fifo_link, error);
    expect(!error, "symlink-to-FIFO fixture should be created");
    if (!error) {
        (void)verify_nonregular_path_promptly_rejected(fifo_link, "symlink to FIFO");
    }

    // Bind from a child with a short relative name: macOS sun_path can be too
    // small for a socket path beneath its long system TMPDIR.
    const pid_t socket_child = ::fork();
    expect(socket_child >= 0, "audit socket fixture child should start");
    if (socket_child == 0) {
        if (::chdir(temp_root.c_str()) != 0) {
            _exit(EXIT_FAILURE);
        }
        const int socket_descriptor = ::socket(AF_UNIX, SOCK_STREAM, 0);
        if (socket_descriptor < 0) {
            _exit(EXIT_FAILURE);
        }
        sockaddr_un address {};
        address.sun_family = AF_UNIX;
        constexpr char socket_name[] = "events.sock";
        std::memcpy(address.sun_path, socket_name, sizeof(socket_name));
        if (::bind(socket_descriptor, reinterpret_cast<sockaddr*>(&address), sizeof(address)) != 0 ||
            ::symlink(socket_name, "events-socket-link.log") != 0) {
            _exit(EXIT_FAILURE);
        }
        const auto direct = copperfin::security::verify_immutable_audit_chain(socket_name);
        const auto linked = copperfin::security::verify_immutable_audit_chain(
            "events-socket-link.log");
        _exit(!direct.ok && !direct.error.empty() && !linked.ok && !linked.error.empty()
            ? EXIT_SUCCESS : EXIT_FAILURE);
    }
    if (socket_child > 0) {
        int status = 0;
        bool finished = false;
        const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(2);
        while (std::chrono::steady_clock::now() < deadline) {
            const pid_t waited = ::waitpid(socket_child, &status, WNOHANG);
            if (waited == socket_child) {
                finished = true;
                break;
            }
            if (waited < 0) {
                break;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        if (!finished) {
            (void)::kill(socket_child, SIGKILL);
            (void)::waitpid(socket_child, &status, 0);
        }
        expect(finished && WIFEXITED(status) && WEXITSTATUS(status) == EXIT_SUCCESS,
               "direct and linked socket paths should reject promptly");
    }

#if defined(__linux__)
    const fs::path large_malformed = temp_root / "large-malformed.log";
    write_file_bytes(large_malformed, "malformed\n");
    fs::resize_file(large_malformed, 64U * 1024U * 1024U, error);
    expect(!error, "large sparse audit fixture should be created");
    if (!error) {
        const pid_t child = ::fork();
        expect(child >= 0, "bounded-memory audit verifier child should start");
        if (child == 0) {
            const rlimit memory_limit {128U * 1024U * 1024U, 128U * 1024U * 1024U};
            if (::setrlimit(RLIMIT_AS, &memory_limit) != 0) {
                _exit(EXIT_FAILURE);
            }
            try {
                const auto result = copperfin::security::verify_immutable_audit_chain(
                    large_malformed.string());
                _exit(!result.ok && !result.error.empty() ? EXIT_SUCCESS : EXIT_FAILURE);
            } catch (...) {
                _exit(EXIT_FAILURE);
            }
        }
        if (child > 0) {
            int status = 0;
            expect(::waitpid(child, &status, 0) == child && WIFEXITED(status) &&
                       WEXITSTATUS(status) == EXIT_SUCCESS,
                   "malformed first line should reject under a bounded memory limit");
        }
    }
#endif

    // Atomically pivot one pathname between a regular log and a FIFO while
    // repeatedly exercising the public API. Every successful open must read
    // the one-event regular file; FIFO opens must reject rather than wait.
    const fs::path regular_target = temp_root / "regular-target.log";
    const fs::path fifo_target = temp_root / "fifo-target";
    const fs::path pivot = temp_root / "pivot.log";
    const fs::path pivot_next = temp_root / "pivot-next.log";
    write_file_bytes(regular_target, read_file_bytes(valid));
    expect(::mkfifo(fifo_target.c_str(), 0600) == 0, "race FIFO target should be created");
    fs::create_symlink(regular_target.filename(), pivot, error);
    expect(!error, "initial regular pivot symlink should be created");
    if (!error) {
        const pid_t child = ::fork();
        if (child < 0) {
            expect(false, "race watchdog child should start");
        } else if (child == 0) {
            std::atomic<bool> stop{false};
            std::thread replacer([&] {
                bool use_fifo = true;
                while (!stop.load(std::memory_order_relaxed)) {
                    std::error_code replace_error;
                    fs::create_symlink(
                        use_fifo ? fifo_target.filename() : regular_target.filename(),
                        pivot_next,
                        replace_error);
                    if (!replace_error) {
                        fs::rename(pivot_next, pivot, replace_error);
                    }
                    if (replace_error) {
                        _exit(4);
                    }
                    use_fifo = !use_fifo;
                }
            });
            int outcome = EXIT_SUCCESS;
            for (int attempt = 0; attempt < 250; ++attempt) {
                const auto result = copperfin::security::verify_immutable_audit_chain(pivot.string());
                if (result.ok && result.entries != 1U) {
                    outcome = 2;
                    break;
                }
                if (!result.ok && result.error.empty()) {
                    outcome = 3;
                    break;
                }
            }
            stop.store(true, std::memory_order_relaxed);
            replacer.join();
            _exit(outcome);
        } else {
            int status = 0;
            const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(3);
            bool finished = false;
            while (std::chrono::steady_clock::now() < deadline) {
                const pid_t waited = ::waitpid(child, &status, WNOHANG);
                if (waited == child) {
                    finished = true;
                    break;
                }
                if (waited < 0) {
                    break;
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
            }
            if (!finished) {
                (void)::kill(child, SIGKILL);
                (void)::waitpid(child, &status, 0);
            }
            expect(finished, "path-replacement race should complete within its watchdog bound");
            expect(finished && WIFEXITED(status) && WEXITSTATUS(status) == EXIT_SUCCESS,
                   "path-replacement race should read regular descriptors or reject FIFO descriptors"
                   " (exit status " + std::to_string(finished && WIFEXITED(status)
                       ? WEXITSTATUS(status) : -1) + ")");
        }
    }

    fs::remove_all(temp_root, error);
    expect(!error, "audit FIFO test directory should be cleaned up");
}
#endif

void test_audit_stream_append_rejects_invalid_existing_tail() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_security_audit_tail_tests";
    const fs::path empty_log = temp_root / "empty" / "events.log";
    const fs::path blank_log = temp_root / "blank" / "events.log";
    const fs::path whitespace_log = temp_root / "whitespace" / "events.log";
    const fs::path blank_crlf_log = temp_root / "blank-crlf" / "events.log";
    const fs::path malformed_log = temp_root / "malformed" / "events.log";
    const fs::path truncated_log = temp_root / "truncated" / "events.log";
    const fs::path invalid_hash_log = temp_root / "invalid-hash" / "events.log";
    const fs::path invalid_previous_hash_log = temp_root / "invalid-previous" / "events.log";
    const fs::path localized_malformed_log = temp_root / "localized-malformed" / "events.log";
    const fs::path whitespace_injected_log = temp_root / "whitespace-injected" / "events.log";
    const fs::path unreadable_log = temp_root / "unreadable" / "events.log";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);

    write_file_bytes(empty_log, {});
    const auto empty_append = copperfin::security::append_immutable_audit_event(
        empty_log.string(), "runtime.empty", "empty-log");
    expect(empty_append.ok, "#3970: an existing zero-byte audit log should start at GENESIS");
    const auto empty_verify = copperfin::security::verify_immutable_audit_chain(empty_log.string());
    expect(empty_verify.ok && empty_verify.entries == 1U,
           "#3970: a first append to a zero-byte audit log should produce one valid entry");

    write_file_bytes(blank_log, "\n\n");
    const auto blank_append = copperfin::security::append_immutable_audit_event(
        blank_log.string(), "runtime.blank", "blank-log");
    expect(blank_append.ok, "#3970: a blank-only audit log should start at GENESIS");
    const auto blank_verify = copperfin::security::verify_immutable_audit_chain(blank_log.string());
    expect(blank_verify.ok && blank_verify.entries == 1U,
           "#3970: a first append after blank lines should produce one valid entry");

    const auto reject_unchanged = [&](
        const fs::path& path,
        const std::string& fixture,
        const std::string& label) {
        write_file_bytes(path, fixture);
        const std::string before = read_file_bytes(path);
        const auto result = copperfin::security::append_immutable_audit_event(
            path.string(), "runtime.rejected", label);
        expect(!result.ok, "#3970: " + label + " should reject audit append");
        expect(
            result.error == "Existing audit log has an invalid or truncated tail.",
            "#3970: " + label + " should use the localized invalid-tail diagnostic");
        expect(result.entry_hash.empty(), "#3970: " + label + " should not return a new entry hash");
        expect(read_file_bytes(path) == before, "#3970: " + label + " should leave the audit bytes unchanged");
    };

    reject_unchanged(malformed_log, "not|enough|fields\n", "malformed tail");
    reject_unchanged(whitespace_log, "  \t  ", "unterminated whitespace tail");
    reject_unchanged(blank_crlf_log, "\r\n\r\n", "CRLF whitespace tail");
    reject_unchanged(
        invalid_hash_log,
        "1|runtime.start|detail|GENESIS|not-a-sha256-hash\n",
        "invalid observed hash");
    reject_unchanged(
        invalid_previous_hash_log,
        "1|runtime.start|detail|not-a-previous-hash|" + std::string(64U, '0') + "\n",
        "invalid previous hash");

    write_file_bytes(localized_malformed_log, "not|enough|fields\n");
    const std::string localized_before = read_file_bytes(localized_malformed_log);
    {
        ScopedEnvironmentValue locale("COPPERFIN_LOCALE");
        set_env_value("COPPERFIN_LOCALE", "es-419", true);
        const auto localized = copperfin::security::append_immutable_audit_event(
            localized_malformed_log.string(), "runtime.rejected", "localized-malformed-tail");
        expect(!localized.ok, "#3970: localized malformed-tail append should reject corruption");
        expect(
            localized.error == "El registro de auditoría existente tiene un final no válido o truncado.",
            "#3970: malformed-tail rejection should route through the selected locale");
        expect(localized.entry_hash.empty(),
               "#3970: localized malformed-tail rejection should not return an entry hash");
    }
    expect(read_file_bytes(localized_malformed_log) == localized_before,
           "#3970: localized malformed-tail rejection should leave audit bytes unchanged");

    const auto initial = copperfin::security::append_immutable_audit_event(
        truncated_log.string(), "runtime.start", "valid-before-truncation");
    expect(initial.ok, "#3970: truncated-tail fixture should begin with a valid event");
    if (initial.ok) {
        std::string truncated = read_file_bytes(truncated_log);
        if (!truncated.empty() && truncated.back() == '\n') {
            truncated.pop_back();
        }
        reject_unchanged(truncated_log, truncated, "non-newline-terminated tail");
    }

    const auto whitespace_fixture = copperfin::security::append_immutable_audit_event(
        whitespace_injected_log.string(), "runtime.start", "before-whitespace-injection");
    expect(whitespace_fixture.ok, "#3970: whitespace-injection fixture should begin with a valid event");
    if (whitespace_fixture.ok) {
        write_file_bytes(
            whitespace_injected_log,
            " \t\n" + read_file_bytes(whitespace_injected_log));
        const auto whitespace_verify = copperfin::security::verify_immutable_audit_chain(
            whitespace_injected_log.string());
        expect(!whitespace_verify.ok && whitespace_verify.entries == 0U,
               "#3970: verification should not ignore injected whitespace-only audit lines");
    }

    fs::create_directories(unreadable_log);
    const auto unreadable = copperfin::security::append_immutable_audit_event(
        unreadable_log.string(), "runtime.unreadable", "directory-at-log-path");
    expect(!unreadable.ok, "#3970: an unreadable existing audit path should reject append");
    expect(
        unreadable.error == "Unable to read existing audit log.",
        "#3970: an unreadable existing audit path should use the localized read diagnostic");
    expect(unreadable.entry_hash.empty(),
           "#3970: an unreadable existing audit path should not return a new entry hash");
    expect(fs::is_directory(unreadable_log) && fs::is_empty(unreadable_log),
           "#3970: unreadable existing audit rejection should leave the directory path unchanged");

    fs::remove_all(temp_root, ignored);
}

void test_audit_stream_localized_malformed_line_diagnostic() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_security_malformed_audit_tests";
    const fs::path malformed_log = temp_root / "audit" / "events.log";

    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(malformed_log.parent_path());

    {
        std::ofstream output(malformed_log, std::ios::binary);
        output << "not|enough|fields\n";
    }

    const auto result = copperfin::security::verify_immutable_audit_chain(malformed_log.string());
    expect(!result.ok, "verify_immutable_audit_chain should reject malformed audit lines");
    expect(
        result.error == "Malformed audit line 1",
        "#2388: audit verification should preserve the default localized malformed-line diagnostic");

    fs::remove_all(temp_root, ignored);
}

void test_contained_audit_append_rechecks_open_file_identity() {
    namespace fs = std::filesystem;
    const fs::path temp_root =
        fs::temp_directory_path() / "copperfin_contained_audit_append_tests";
    const fs::path package_root = temp_root / "package";
    const fs::path outside_root = temp_root / "outside";
    const fs::path outside_log = outside_root / "events.log";
    const fs::path hard_link_log = package_root / "hard-linked.log";
    const fs::path valid_log = package_root / "nested" / "events.log";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(package_root);
    fs::create_directories(outside_root);
    write_file_bytes(outside_log, {});

    std::error_code hard_link_error;
    fs::create_hard_link(outside_log, hard_link_log, hard_link_error);
    if (!hard_link_error) {
        const auto rejected = copperfin::security::append_immutable_audit_event_to_contained_file(
            hard_link_log.string(),
            package_root.string(),
            "runtime.rejected",
            "hard-link");
        expect(!rejected.ok,
               "#4015: contained audit append should reject a multiply linked file at open time");
        expect(read_file_bytes(outside_log).empty(),
               "#4015: append-time hard-link rejection should leave the external identity unchanged");
        fs::remove(hard_link_log, ignored);
    }

    const auto valid = copperfin::security::append_immutable_audit_event_to_contained_file(
        valid_log.string(),
        package_root.string(),
        "runtime.valid",
        "contained");
    expect(valid.ok,
           "#4015: contained audit append should create missing direct package directories and the audit leaf");
    const auto valid_chain = copperfin::security::verify_immutable_audit_chain(valid_log.string());
    expect(valid_chain.ok && valid_chain.entries == 1U,
           "#4015: contained audit append should preserve the immutable chain contract");

    fs::remove_all(temp_root, ignored);
}

void test_direct_audit_append_rejects_linked_leaf() {
    namespace fs = std::filesystem;
    const fs::path temp_root =
        fs::temp_directory_path() / "copperfin_direct_audit_link_tests";
    const fs::path outside_root = temp_root / "outside";
    const fs::path outside_log = outside_root / "events.log";
    const fs::path audit_root = temp_root / "audit";
    const fs::path hard_link_log = audit_root / "hard-linked.log";
    const fs::path symlink_log = audit_root / "symlinked.log";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(outside_root);
    fs::create_directories(audit_root);
    write_file_bytes(outside_log, {});

    std::error_code hard_link_error;
    fs::create_hard_link(outside_log, hard_link_log, hard_link_error);
    if (!hard_link_error) {
        const auto rejected = copperfin::security::append_immutable_audit_event(
            hard_link_log.string(),
            "build.rejected",
            "hard-link");
        expect(!rejected.ok,
               "#4375: direct audit append should reject a multiply linked leaf");
        expect(read_file_bytes(outside_log).empty(),
               "#4375: direct hard-link rejection should preserve the external file");
        fs::remove(hard_link_log, ignored);
    }

    std::error_code symlink_error;
    fs::create_symlink(outside_log, symlink_log, symlink_error);
    if (!symlink_error) {
        const auto rejected = copperfin::security::append_immutable_audit_event(
            symlink_log.string(),
            "build.rejected",
            "symlink");
        expect(!rejected.ok,
               "#4375: direct audit append should reject a symlinked leaf");
        expect(read_file_bytes(outside_log).empty(),
               "#4375: direct symlink rejection should preserve the external file");
    }

    fs::remove_all(temp_root, ignored);
}

void test_contained_audit_append_serializes_concurrent_writers() {
    namespace fs = std::filesystem;
    const fs::path temp_root =
        fs::temp_directory_path() / "copperfin_contained_audit_concurrency_tests";
    const fs::path package_root = temp_root / "package";
    const fs::path log_path = package_root / "audit" / "events.log";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(package_root);

    constexpr int writer_count = 4;
    constexpr int events_per_writer = 12;
    std::atomic<int> append_failures{0};
    std::vector<std::thread> writers;
    for (int writer = 0; writer < writer_count; ++writer) {
        writers.emplace_back([&, writer] {
            for (int event = 0; event < events_per_writer; ++event) {
                const auto result = copperfin::security::append_immutable_audit_event_to_contained_file(
                    log_path.string(),
                    package_root.string(),
                    "runtime.concurrent",
                    "writer=" + std::to_string(writer) + ",event=" + std::to_string(event));
                if (!result.ok) {
                    append_failures.fetch_add(1, std::memory_order_relaxed);
                }
            }
        });
    }
    for (auto& writer : writers) {
        writer.join();
    }

    expect(append_failures.load(std::memory_order_relaxed) == 0,
           "#4015: contained audit writers should serialize without append failures");
    const auto chain = copperfin::security::verify_immutable_audit_chain(log_path.string());
    expect(chain.ok && chain.entries == static_cast<std::size_t>(writer_count * events_per_writer),
           "#4015: concurrent contained audit writers should preserve every immutable chain entry");

    fs::remove_all(temp_root, ignored);
}

void test_external_process_and_process_hardening_diagnostics() {
#ifndef _WIN32
    const copperfin::security::ExternalProcessPolicy policy{
        .executable_name = "dotnet",
        .allowed_path_roots = {},
        .allowed_publishers = {},
        .require_trusted_signature = true
    };
    const auto authorization = copperfin::security::authorize_external_process(policy);
    expect(!authorization.allowed, "external process authorization should report unsupported platforms outside Windows");
    expect(
        authorization.error == "External process policy authorization is implemented for Windows only.",
        "#2388: external process policy should preserve the default localized non-Windows diagnostic");

    {
        ScopedEnvironmentValue unavailable_path("PATH");
        const copperfin::security::ExternalProcessPolicy default_path_policy{
            .executable_name = "sh",
            .allowed_path_roots = {"/bin", "/usr/bin"},
            .allowed_publishers = {},
            .require_trusted_signature = false
        };
        const auto default_path_authorization =
            copperfin::security::authorize_external_process(default_path_policy);
        expect(default_path_authorization.allowed,
               "#4372: unset POSIX PATH should retain default authorized executable discovery");
    }

    const auto hardening = copperfin::security::apply_default_process_hardening();
    expect(hardening.applied, "process hardening should be a no-op success outside Windows");
    expect(
        hardening.message == "Process hardening is currently a no-op outside Windows.",
        "#2388: process hardening should preserve the default localized non-Windows status");
#endif
}

#ifndef _WIN32
void test_external_process_authorization_rejects_replacement() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() /
        "copperfin_external_process_revalidation_tests";
    const fs::path fixture_path = temp_root / "authorized-tool";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);
    fs::copy_file("/bin/sh", fixture_path, fs::copy_options::overwrite_existing, ignored);
    if (ignored) {
        expect(false, "#4376: POSIX revalidation fixture should be created");
        fs::remove_all(temp_root, ignored);
        return;
    }
    fs::permissions(
        fixture_path,
        fs::perms::owner_exec | fs::perms::owner_read,
        fs::perm_options::add,
        ignored);

    const copperfin::security::ExternalProcessPolicy policy{
        .executable_name = fixture_path.string(),
        .allowed_path_roots = {temp_root.string()},
        .allowed_publishers = {},
        .require_trusted_signature = false
    };
    auto authorization = copperfin::security::authorize_external_process(policy);
    expect(authorization.allowed,
           "#4376: POSIX external-process authorization should accept the fixture");
    expect(
        copperfin::security::revalidate_external_process_authorization(authorization),
        "#4376: unchanged authorized executable should pass revalidation");

    const fs::path original_path = temp_root / "authorized-tool.original";
    const fs::path replacement_path = temp_root / "authorized-tool.replacement";
    fs::copy_file(fixture_path, replacement_path, fs::copy_options::overwrite_existing, ignored);
    if (!ignored) {
        fs::rename(fixture_path, original_path, ignored);
    }
    if (!ignored) {
        fs::rename(replacement_path, fixture_path, ignored);
    }
    expect(!ignored, "#4376: POSIX revalidation fixture should be replaceable");
    if (!ignored) {
        expect(
            !copperfin::security::revalidate_external_process_authorization(authorization),
            "#4376: replacing an authorized executable should fail revalidation");
        expect(
            authorization.error ==
                "The authorized executable changed before launch.",
            "#4376: replacement denial should use the localized diagnostic");
    }

    fs::remove_all(temp_root, ignored);
}

void test_external_process_authorization_follows_posix_volume_case_semantics() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() /
        "copperfin_external_process_root_case_tests";
    const fs::path allowed_root = temp_root / "AllowedRoot";
    const fs::path fixture_path = allowed_root / "authorized-tool";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(allowed_root, ignored);
    fs::copy_file("/bin/sh", fixture_path, fs::copy_options::overwrite_existing, ignored);
    if (ignored) {
        expect(false, "#197: POSIX allowed-root case fixture should be created");
        fs::remove_all(temp_root, ignored);
        return;
    }
    fs::permissions(
        fixture_path,
        fs::perms::owner_exec | fs::perms::owner_read,
        fs::perm_options::add,
        ignored);

    const copperfin::security::ExternalProcessPolicy exact_policy{
        .executable_name = fixture_path.string(),
        .allowed_path_roots = {allowed_root.string()},
        .allowed_publishers = {},
        .require_trusted_signature = false
    };
    expect(copperfin::security::authorize_external_process(exact_policy).allowed,
           "#197: POSIX external-process policy should accept its exact allowed root");

    const fs::path sibling_root = temp_root / "AllowedRoot-sibling";
    const copperfin::security::ExternalProcessPolicy sibling_policy{
        .executable_name = fixture_path.string(),
        .allowed_path_roots = {sibling_root.string()},
        .allowed_publishers = {},
        .require_trusted_signature = false
    };
    expect(!copperfin::security::authorize_external_process(sibling_policy).allowed,
           "#197: POSIX external-process policy should reject a sibling-prefix root");

    const fs::path case_variant_root = temp_root / "aLLOWEDrOOT";
    std::error_code equivalent_error;
    const bool volume_is_case_insensitive =
        fs::equivalent(case_variant_root, allowed_root, equivalent_error) &&
        !equivalent_error;
    const copperfin::security::ExternalProcessPolicy case_variant_policy{
        .executable_name = fixture_path.string(),
        .allowed_path_roots = {case_variant_root.string()},
        .allowed_publishers = {},
        .require_trusted_signature = false
    };
    const auto case_variant_authorization =
        copperfin::security::authorize_external_process(case_variant_policy);
    expect(case_variant_authorization.allowed == volume_is_case_insensitive,
           "#197: POSIX allowed-root comparison should follow the containing volume's case semantics");

    fs::remove_all(temp_root, ignored);
}

void test_external_process_authorization_rejects_empty_allowed_path_roots() {
    const copperfin::security::ExternalProcessPolicy policy{
        .executable_name = "sh",
        .allowed_path_roots = {},
        .allowed_publishers = {},
        .require_trusted_signature = false
    };
    const auto authorization = copperfin::security::authorize_external_process(policy);
    expect(
        !authorization.allowed,
        "#5431: POSIX external-process policy should deny an empty allowed_path_roots "
        "(fail closed), matching the Windows path fixed for the same scenario");
    expect(
        authorization.error ==
            "No allowed path roots are configured; the policy denies all paths.",
        "#5431/copilot-review: the empty-allowed_path_roots denial should carry its own "
        "diagnostic (not one that could also mean 'resolved but outside the configured "
        "roots'), and this assertion should fail if a future change makes the denial "
        "happen for an unrelated reason (e.g. 'sh' no longer resolvable on PATH)");
}
#endif

#ifdef _WIN32
void test_external_process_policy_preserves_unicode_paths() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() /
        copperfin::platform::path_from_utf8_string("copperfin_security_policy_\xC3\xA9");
    const fs::path fixture_directory = temp_root / "bin";
    const fs::path fixture_path = fixture_directory / "copperfin-policy-fixture.exe";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(fixture_directory);

    wchar_t system_directory[MAX_PATH]{};
    const UINT system_directory_length =
        GetSystemDirectoryW(system_directory, MAX_PATH);
    const fs::path system_command = system_directory_length == 0U
        ? fs::path{}
        : fs::path(std::wstring(system_directory, system_directory_length)) / L"cmd.exe";
    if (system_command.empty() || !fs::exists(system_command, ignored)) {
        expect(false, "#4277: Windows Unicode external-process fixture should find cmd.exe");
        fs::remove_all(temp_root, ignored);
        return;
    }
    fs::copy_file(system_command, fixture_path, fs::copy_options::overwrite_existing, ignored);
    if (ignored) {
        expect(false, "#4277: Windows Unicode external-process fixture should copy cmd.exe");
        fs::remove_all(temp_root, ignored);
        return;
    }

    const DWORD path_length = GetEnvironmentVariableW(L"PATH", nullptr, 0U);
    std::wstring original_path;
    if (path_length > 0U) {
        original_path.resize(static_cast<std::size_t>(path_length));
        const DWORD copied_length = GetEnvironmentVariableW(
            L"PATH",
            original_path.data(),
            path_length);
        original_path.resize(static_cast<std::size_t>(copied_length));
    }
    const std::wstring fixture_path_value = fixture_directory.wstring() + L";" + original_path;
    const bool path_set = SetEnvironmentVariableW(L"PATH", fixture_path_value.c_str()) != FALSE;
    if (!path_set) {
        expect(false, "#4277: Windows Unicode external-process fixture should update PATH");
        fs::remove_all(temp_root, ignored);
        return;
    }

    const copperfin::security::ExternalProcessPolicy policy{
        .executable_name = "copperfin-policy-fixture.exe",
        .allowed_path_roots = {copperfin::platform::path_to_utf8_string(temp_root)},
        .allowed_publishers = {},
        .require_trusted_signature = false
    };
    auto authorization = copperfin::security::authorize_external_process(policy);
    const auto resolved_path = copperfin::platform::path_from_utf8_string(authorization.resolved_path);
    const auto canonical_fixture_path = fs::weakly_canonical(fixture_path, ignored);
    expect(authorization.allowed,
           "#4277: Windows external-process policy should authorize a Unicode executable inside its allowed root");
    expect(
        copperfin::security::revalidate_external_process_authorization(authorization),
        "#4376: Windows external-process authorization should remain current before launch");
    expect(authorization.resolved_path.find("\xC3\xA9") != std::string::npos,
           "#4277: Windows external-process policy should preserve the non-ASCII path component in its result");
    expect(resolved_path == canonical_fixture_path,
           "#4277: Windows external-process policy should preserve canonical filesystem identity in its result");
    expect(fs::equivalent(resolved_path, fixture_path, ignored),
           "#4277: Windows external-process policy should resolve the Unicode fixture to the copied executable");

    std::string case_variant_root = copperfin::platform::path_to_utf8_string(temp_root);
    const std::string root_marker = "copperfin_security_policy_";
    const std::size_t root_marker_start = case_variant_root.find(root_marker);
    expect(root_marker_start != std::string::npos,
           "#4329: Windows external-process fixture should retain its ASCII root marker");
    if (root_marker_start != std::string::npos) {
        std::string uppercase_marker = root_marker;
        std::transform(
            uppercase_marker.begin(),
            uppercase_marker.end(),
            uppercase_marker.begin(),
            [](const char ch) {
                return ch >= 'a' && ch <= 'z'
                    ? static_cast<char>(ch - 'a' + 'A')
                    : ch;
            });
        case_variant_root.replace(root_marker_start, root_marker.size(), uppercase_marker);
        const copperfin::security::ExternalProcessPolicy case_variant_policy{
            .executable_name = "copperfin-policy-fixture.exe",
            .allowed_path_roots = {case_variant_root},
            .allowed_publishers = {},
            .require_trusted_signature = false
        };
        const auto case_variant_authorization =
            copperfin::security::authorize_external_process(case_variant_policy);
        expect(case_variant_authorization.allowed,
               "#4329: Windows external-process policy should accept case-equivalent allowed roots");
    }

    const fs::path sibling_root = temp_root.parent_path() /
        (temp_root.filename().wstring() + L"-sibling");
    const copperfin::security::ExternalProcessPolicy sibling_policy{
        .executable_name = "copperfin-policy-fixture.exe",
        .allowed_path_roots = {copperfin::platform::path_to_utf8_string(sibling_root)},
        .allowed_publishers = {},
        .require_trusted_signature = false
    };
    const auto sibling_authorization =
        copperfin::security::authorize_external_process(sibling_policy);
    expect(!sibling_authorization.allowed,
           "#4329: Windows external-process policy should reject sibling-prefix roots");

    if (original_path.empty()) {
        SetEnvironmentVariableW(L"PATH", nullptr);
    } else {
        SetEnvironmentVariableW(L"PATH", original_path.c_str());
    }
    fs::remove_all(temp_root, ignored);
}

void test_external_process_policy_rejects_empty_allowed_path_roots() {
    const copperfin::security::ExternalProcessPolicy policy{
        .executable_name = "cmd.exe",
        .allowed_path_roots = {},
        .allowed_publishers = {},
        .require_trusted_signature = false
    };
    const auto authorization = copperfin::security::authorize_external_process(policy);
    expect(!authorization.allowed,
           "#5431: Windows external-process policy should deny an empty allowed_path_roots "
           "(fail closed) rather than treating it as unrestricted, matching POSIX behavior");
    expect(
        authorization.error ==
            "No allowed path roots are configured; the policy denies all paths.",
        "#5431/copilot-review: the empty-allowed_path_roots denial should carry its own "
        "diagnostic distinct from PathOutsideAllowedRoots, and this assertion should fail "
        "if a future change makes the denial happen for an unrelated reason (e.g. "
        "cmd.exe no longer resolvable on PATH)");
}

namespace {
std::filesystem::path g_external_process_policy_swap_original;
bool g_external_process_policy_swap_performed = false;

void external_process_policy_pre_identity_check_test_hook() {
    // Simulates an attacker attempting to replace the resolved executable
    // right after authorize_external_process() opens it for the
    // exclusive duration of verification (issue #5454). Unlike the
    // original #5430 mitigation this replaces, that open's share mode
    // denies write/delete sharing to other openers, so this rename
    // should now *fail* -- the assertions below check that it does,
    // proving the swap is prevented rather than merely detected
    // after the fact.
    std::error_code rename_error;
    std::filesystem::path moved_aside = g_external_process_policy_swap_original;
    moved_aside += L".moved-aside";
    std::filesystem::rename(
        g_external_process_policy_swap_original, moved_aside, rename_error);
    g_external_process_policy_swap_performed = !rename_error;
    if (g_external_process_policy_swap_performed) {
        std::ofstream replacement(
            g_external_process_policy_swap_original, std::ios::binary | std::ios::trunc);
        replacement << "replacement-bytes-different-length-and-content";
    }
}
}  // namespace

void test_external_process_policy_rejects_executable_swapped_during_authorization() {
    namespace fs = std::filesystem;
    const fs::path temp_root =
        fs::temp_directory_path() / L"copperfin_external_process_policy_swap_race";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    wchar_t system_directory[MAX_PATH]{};
    const UINT system_directory_length = GetSystemDirectoryW(system_directory, MAX_PATH);
    const fs::path system_command = system_directory_length == 0U
        ? fs::path{}
        : fs::path(std::wstring(system_directory, system_directory_length)) / L"cmd.exe";
    if (system_command.empty() || !fs::exists(system_command, ignored)) {
        expect(false, "#5430: Windows executable-swap fixture should find cmd.exe");
        fs::remove_all(temp_root, ignored);
        return;
    }
    const fs::path fixture_path = temp_root / L"copperfin-policy-swap-fixture.exe";
    fs::copy_file(system_command, fixture_path, fs::copy_options::overwrite_existing, ignored);
    if (ignored) {
        expect(false, "#5430: Windows executable-swap fixture should copy cmd.exe");
        fs::remove_all(temp_root, ignored);
        return;
    }

    const DWORD path_length = GetEnvironmentVariableW(L"PATH", nullptr, 0U);
    std::wstring original_path;
    if (path_length > 0U) {
        original_path.resize(static_cast<std::size_t>(path_length));
        const DWORD copied_length = GetEnvironmentVariableW(
            L"PATH", original_path.data(), path_length);
        original_path.resize(static_cast<std::size_t>(copied_length));
    }
    const std::wstring fixture_path_value = temp_root.wstring() + L";" + original_path;
    const bool path_set = SetEnvironmentVariableW(L"PATH", fixture_path_value.c_str()) != FALSE;
    if (!path_set) {
        expect(false, "#5430: Windows executable-swap fixture should update PATH");
        fs::remove_all(temp_root, ignored);
        return;
    }

    g_external_process_policy_swap_original = fixture_path;
    g_external_process_policy_swap_performed = false;
    copperfin::security::set_external_process_policy_pre_identity_check_test_hook_for_testing(
        &external_process_policy_pre_identity_check_test_hook);

    const copperfin::security::ExternalProcessPolicy policy{
        .executable_name = "copperfin-policy-swap-fixture.exe",
        .allowed_path_roots = {copperfin::platform::path_to_utf8_string(temp_root)},
        .allowed_publishers = {},
        .require_trusted_signature = false
    };
    const auto authorization = copperfin::security::authorize_external_process(policy);

    copperfin::security::set_external_process_policy_pre_identity_check_test_hook_for_testing(
        nullptr);

    if (original_path.empty()) {
        SetEnvironmentVariableW(L"PATH", nullptr);
    } else {
        SetEnvironmentVariableW(L"PATH", original_path.c_str());
    }

    // #5454: authorize_external_process() now holds the executable open
    // (denying write/delete sharing) for the duration of verification,
    // so the attempted swap itself must fail -- this is a stronger
    // property than #5430's original "detect the swap after the fact"
    // mitigation, which was vulnerable to an ABA swap (verify a
    // different, trusted file, then swap the original back before the
    // final identity check) that this handle-bound design closes by
    // construction: there is only ever one file object in play.
    expect(!g_external_process_policy_swap_performed,
           "#5454: renaming/replacing the resolved executable while authorization holds it "
           "open for verification must fail with a sharing violation, not merely be detected "
           "after the fact");
    expect(authorization.allowed,
           "#5454: when the swap attempt is correctly blocked, authorization should proceed "
           "normally against the original, untouched executable");

    std::error_code cleanup_error;
    fs::remove_all(temp_root, cleanup_error);
}

void test_external_process_policy_handles_long_paths() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / L"copperfin_security_policy_long_path";
    fs::path fixture_directory = temp_root;
    while (fixture_directory.wstring().size() <= static_cast<std::size_t>(MAX_PATH) + 32U) {
        fixture_directory /= L"long-process-policy-component-0123456789";
    }
    const fs::path fixture_path = fixture_directory / L"copperfin-policy-fixture.exe";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(fixture_directory, ignored);
    if (ignored) {
        std::cerr << "SKIP: #4324 Windows long-path fixture directory is unavailable.\n";
        fs::remove_all(temp_root, ignored);
        return;
    }

    wchar_t system_directory[MAX_PATH]{};
    const UINT system_directory_length = GetSystemDirectoryW(system_directory, MAX_PATH);
    const fs::path system_command = system_directory_length == 0U
        ? fs::path{}
        : fs::path(std::wstring(system_directory, system_directory_length)) / L"cmd.exe";
    if (system_command.empty() || !fs::exists(system_command, ignored)) {
        expect(false, "#4324: Windows long-path fixture should find cmd.exe");
        fs::remove_all(temp_root, ignored);
        return;
    }
    fs::copy_file(system_command, fixture_path, fs::copy_options::overwrite_existing, ignored);
    if (ignored) {
        std::cerr << "SKIP: #4324 Windows long-path file creation is unavailable.\n";
        fs::remove_all(temp_root, ignored);
        return;
    }

    std::wstring original_path;
    const DWORD path_length = GetEnvironmentVariableW(L"PATH", nullptr, 0U);
    if (path_length != 0U) {
        original_path.resize(static_cast<std::size_t>(path_length));
        DWORD copied_length = GetEnvironmentVariableW(
            L"PATH",
            original_path.data(),
            path_length);
        if (copied_length >= path_length) {
            original_path.resize(static_cast<std::size_t>(copied_length) + 1U);
            copied_length = GetEnvironmentVariableW(
                L"PATH",
                original_path.data(),
                static_cast<DWORD>(original_path.size()));
        }
        original_path.resize(static_cast<std::size_t>(copied_length));
    }
    const std::wstring fixture_path_value = fixture_directory.wstring() + L";" + original_path;
    const bool path_set = SetEnvironmentVariableW(L"PATH", fixture_path_value.c_str()) != FALSE;
    if (!path_set) {
        expect(false, "#4324: Windows long-path fixture should update PATH");
        fs::remove_all(temp_root, ignored);
        return;
    }

    const copperfin::security::ExternalProcessPolicy policy{
        .executable_name = "copperfin-policy-fixture.exe",
        .allowed_path_roots = {copperfin::platform::path_to_utf8_string(temp_root)},
        .allowed_publishers = {},
        .require_trusted_signature = false
    };
    const auto authorization = copperfin::security::authorize_external_process(policy);
    const auto resolved_path = copperfin::platform::path_from_utf8_string(authorization.resolved_path);
    expect(authorization.allowed,
           "#4324: Windows external-process policy should authorize an executable beyond MAX_PATH");
    expect(resolved_path == fs::weakly_canonical(fixture_path, ignored),
           "#4324: Windows external-process policy should preserve the canonical long executable path");
    expect(fs::equivalent(resolved_path, fixture_path, ignored),
           "#4324: Windows external-process policy should resolve the long fixture to the copied executable");

    if (original_path.empty()) {
        SetEnvironmentVariableW(L"PATH", nullptr);
    } else {
        SetEnvironmentVariableW(L"PATH", original_path.c_str());
    }
    fs::remove_all(temp_root, ignored);
}

// #5453: isolated unit coverage for the Windows Authenticode signer/
// publisher-matching logic, independent of any specific installed
// executable's real signature -- the coverage gap that let #5429's
// original publisher string go unverified until #5450's CI kept
// failing. Rather than generating and trust-injecting a self-signed
// test certificate (new CI infrastructure this repo doesn't have), these
// tests use the runner's original embedded-signed dotnet.exe as the
// "trusted" fixture, and this test binary's own executable (a debug
// build output, not code-signed by this repo's CI) as the "unsigned"
// fixture. #5450 established that dotnet.exe's real GitHub Actions signer
// name is ".NET", not its unauthenticated PE CompanyName of "Microsoft
// Corporation".
namespace {

std::filesystem::path signed_dotnet_exe_path() {
    namespace fs = std::filesystem;
    DWORD capacity = MAX_PATH;
    for (;;) {
        std::vector<wchar_t> buffer(capacity, L'\0');
        const DWORD result = SearchPathW(
            nullptr, L"dotnet.exe", nullptr, capacity, buffer.data(), nullptr);
        if (result == 0U) {
            return {};
        }
        if (result < capacity) {
            const fs::path candidate(std::wstring(buffer.data(), result));
            std::error_code ignored;
            return fs::is_regular_file(candidate, ignored) ? candidate : fs::path{};
        }
        if (result == std::numeric_limits<DWORD>::max()) {
            return {};
        }
        capacity = result + 1U;
    }
}

std::filesystem::path copy_signed_dotnet_fixture(const std::filesystem::path &fixture_path) {
    namespace fs = std::filesystem;
    const fs::path signed_dotnet = signed_dotnet_exe_path();
    std::error_code ignored;
    if (signed_dotnet.empty()) {
        return {};
    }
    fs::copy_file(signed_dotnet, fixture_path, fs::copy_options::overwrite_existing, ignored);
    return ignored ? fs::path{} : fixture_path;
}

std::filesystem::path current_test_executable_path() {
    wchar_t buffer[MAX_PATH]{};
    const DWORD length = GetModuleFileNameW(nullptr, buffer, MAX_PATH);
    if (length == 0U || length >= MAX_PATH) {
        return {};
    }
    return std::filesystem::path(std::wstring(buffer, length));
}

}  // namespace

void test_verify_authenticode_signature_hook_reports_trust_and_signer_for_known_signed_binary() {
    namespace fs = std::filesystem;
    const fs::path fixture_path = signed_dotnet_exe_path();
    if (fixture_path.empty()) {
        expect(false, "#5453: Authenticode probe fixture should find dotnet.exe on PATH");
        return;
    }

    const auto result = copperfin::security::verify_authenticode_signature_for_testing(
        copperfin::platform::path_to_utf8_string(fixture_path));
    expect(result.trusted, "#5453: a real Microsoft-signed system binary should verify as trusted");
    expect(!result.signer_display_name.empty(),
           "#5453: a trusted signature should carry a non-empty verified signer display name");
    expect(result.signer_display_name == ".NET",
           "#5453: dotnet.exe must expose its independently established Authenticode signer, not PE CompanyName");
    const auto version_metadata = copperfin::platform::read_file_version_metadata(fixture_path);
    expect(version_metadata.company_name == "Microsoft Corporation",
           "#5453: fixture must retain the distinct unauthenticated PE CompanyName evidence");
    expect(result.signer_display_name != version_metadata.company_name,
           "#5453: verified signer must not be sourced from unauthenticated PE CompanyName");
}

void test_external_process_authorization_allows_trusted_signature_matching_real_publisher() {
    namespace fs = std::filesystem;
    const fs::path fixture_path = signed_dotnet_exe_path();
    if (fixture_path.empty()) {
        expect(false, "#5453: Authenticode allow fixture should find dotnet.exe on PATH");
        return;
    }

    const copperfin::security::ExternalProcessPolicy policy{
        .executable_name = copperfin::platform::path_to_utf8_string(fixture_path),
        .allowed_path_roots = {copperfin::platform::path_to_utf8_string(fixture_path.parent_path())},
        .allowed_publishers = {".NET"},
        .require_trusted_signature = true
    };
    const auto authorization = copperfin::security::authorize_external_process(policy);
    expect(authorization.allowed,
           "#5453: a trusted signature whose signer matches allowed_publishers should be authorized");
}

void test_external_process_authorization_matches_publisher_case_insensitively() {
    namespace fs = std::filesystem;
    const fs::path fixture_path = signed_dotnet_exe_path();
    if (fixture_path.empty()) {
        expect(false, "#5453: Authenticode case-insensitivity fixture should find dotnet.exe on PATH");
        return;
    }

    std::string case_variant_publisher = ".NET";
    std::transform(
        case_variant_publisher.begin(),
        case_variant_publisher.end(),
        case_variant_publisher.begin(),
        [](unsigned char ch) { return static_cast<char>(std::isupper(ch) != 0 ? std::tolower(ch) : std::toupper(ch)); });

    const copperfin::security::ExternalProcessPolicy policy{
        .executable_name = copperfin::platform::path_to_utf8_string(fixture_path),
        .allowed_path_roots = {copperfin::platform::path_to_utf8_string(fixture_path.parent_path())},
        .allowed_publishers = {case_variant_publisher},
        .require_trusted_signature = true
    };
    const auto authorization = copperfin::security::authorize_external_process(policy);
    expect(authorization.allowed,
           "#5453: publisher matching should be case-insensitive, matching the existing _stricmp implementation");
}

void test_external_process_authorization_rejects_mismatched_publisher() {
    namespace fs = std::filesystem;
    const fs::path fixture_path = signed_dotnet_exe_path();
    if (fixture_path.empty()) {
        expect(false, "#5453: Authenticode mismatch fixture should find dotnet.exe on PATH");
        return;
    }

    const copperfin::security::ExternalProcessPolicy policy{
        .executable_name = copperfin::platform::path_to_utf8_string(fixture_path),
        .allowed_path_roots = {copperfin::platform::path_to_utf8_string(fixture_path.parent_path())},
        .allowed_publishers = {"Definitely-Not-A-Real-Publisher-5453"},
        .require_trusted_signature = true
    };
    const auto authorization = copperfin::security::authorize_external_process(policy);
    expect(!authorization.allowed,
           "#5453: a trusted signature whose signer does not match allowed_publishers should be denied");
    expect(authorization.error == "Executable publisher is not in the allow-list.",
           "#5453: the denial should be the distinct PublisherNotAllowed diagnostic");
}

void test_external_process_authorization_rejects_unsigned_binary_when_trust_required() {
    namespace fs = std::filesystem;
    const fs::path fixture_path = current_test_executable_path();
    if (fixture_path.empty()) {
        expect(false, "#5453: unsigned-fixture test should resolve its own running executable path");
        return;
    }

    const copperfin::security::ExternalProcessPolicy policy{
        .executable_name = copperfin::platform::path_to_utf8_string(fixture_path),
        .allowed_path_roots = {copperfin::platform::path_to_utf8_string(fixture_path.parent_path())},
        .allowed_publishers = {},
        .require_trusted_signature = true
    };
    const auto authorization = copperfin::security::authorize_external_process(policy);
    expect(!authorization.allowed,
           "#5453: an unsigned binary should be denied when require_trusted_signature is true");
    expect(authorization.error == "Executable does not have a trusted Authenticode signature.",
           "#5453: the denial should be the distinct UntrustedAuthenticodeSignature diagnostic");
}

// #5453: a non-obvious interaction the issue explicitly calls out --
// require_trusted_signature=false does not make allowed_publishers a
// no-op. Matching a publisher still requires *some* verified signer to
// compare against (verification.trusted ? ... : allowed_publishers.end()
// in authorize_external_process()), so an unsigned binary is still
// denied, just via PublisherNotAllowed rather than
// UntrustedAuthenticodeSignature, since the latter check is gated on
// require_trusted_signature specifically.
void test_external_process_authorization_requires_trust_even_when_signature_not_required() {
    namespace fs = std::filesystem;
    const fs::path fixture_path = current_test_executable_path();
    if (fixture_path.empty()) {
        expect(false, "#5453: unsigned-fixture-without-required-trust test should resolve its own running executable path");
        return;
    }

    const copperfin::security::ExternalProcessPolicy policy{
        .executable_name = copperfin::platform::path_to_utf8_string(fixture_path),
        .allowed_path_roots = {copperfin::platform::path_to_utf8_string(fixture_path.parent_path())},
        .allowed_publishers = {"AnyPublisherAtAll"},
        .require_trusted_signature = false
    };
    const auto authorization = copperfin::security::authorize_external_process(policy);
    expect(!authorization.allowed,
           "#5453: allowed_publishers should still require a verified signer even when require_trusted_signature is false");
    expect(authorization.error == "Executable publisher is not in the allow-list.",
           "#5453: with no verified signer to compare, the denial should be PublisherNotAllowed, not UntrustedAuthenticodeSignature");
}

void test_external_process_authorization_rejects_tampered_signature() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_security_authenticode_tampered";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    const fs::path fixture_path = copy_signed_dotnet_fixture(temp_root / "tampered-fixture.exe");
    if (fixture_path.empty()) {
        expect(false, "#5453: Authenticode tampering fixture should find and copy dotnet.exe");
        fs::remove_all(temp_root, ignored);
        return;
    }

    const auto original_probe = copperfin::security::verify_authenticode_signature_for_testing(
        copperfin::platform::path_to_utf8_string(fixture_path));
    if (!original_probe.trusted) {
        expect(false, "#5453: copied embedded-signed fixture must verify before tampering");
        fs::remove_all(temp_root, ignored);
        return;
    }

    const auto original_size = fs::file_size(fixture_path, ignored);
    if (ignored || original_size == 0U) {
        expect(false, "#5453: Authenticode tampering fixture should have a readable size");
        fs::remove_all(temp_root, ignored);
        return;
    }
    // Truncating the last byte invalidates the file's Authenticode
    // signature regardless of whether that byte fell within the
    // digest-covered content or the trailing certificate table itself --
    // either way, the file's bytes on disk no longer match what was
    // signed, which is exactly the property this test proves
    // WinVerifyTrust actually checks.
    fs::resize_file(fixture_path, original_size - 1U, ignored);
    if (ignored) {
        expect(false, "#5453: Authenticode tampering fixture should be truncatable");
        fs::remove_all(temp_root, ignored);
        return;
    }

    const copperfin::security::ExternalProcessPolicy policy{
        .executable_name = copperfin::platform::path_to_utf8_string(fixture_path),
        .allowed_path_roots = {copperfin::platform::path_to_utf8_string(temp_root)},
        .allowed_publishers = {},
        .require_trusted_signature = true
    };
    const auto authorization = copperfin::security::authorize_external_process(policy);
    expect(!authorization.allowed,
           "#5453: a tampered (truncated) signed binary should fail Authenticode verification");
    expect(authorization.error == "Executable does not have a trusted Authenticode signature.",
           "#5453: a tampered signature should be denied as untrusted, not silently accepted");

    fs::remove_all(temp_root, ignored);
}
#endif

// #252 [gap-06e]
void test_audit_stream_append_to_readonly_path_fails_gracefully() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_security_readonly_path_tests";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    // Place a regular file where the audit log's parent directory must be created.
    // create_directories will fail because "not_a_dir" is a file, not a directory.
    const fs::path blocker = temp_root / "not_a_dir";
    {
        std::ofstream f(blocker);
        f << "blocker\n";
    }
    const fs::path blocked_log = blocker / "events.log";

    const auto result = copperfin::security::append_immutable_audit_event(
        blocked_log.string(), "op.blocked", "should-not-appear");

    expect(!result.ok, "append_immutable_audit_event should return not-ok when directory creation fails");
    expect(!result.error.empty(), "append_immutable_audit_event should report an error for an unwritable path");

    fs::remove_all(temp_root, ignored);
}

void test_physical_path_containment_rejects_indirection() {
    namespace fs = std::filesystem;
    using copperfin::security::PhysicalPathContainmentFailure;

    const fs::path temp_root = fs::temp_directory_path() / "copperfin_physical_path_containment_tests";
    const fs::path package_root = temp_root / "package";
    const fs::path content_root = package_root / "content";
    const fs::path outside_root = temp_root / "outside";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(content_root);
    fs::create_directories(outside_root);

    const fs::path packaged_file = content_root / "main.prg";
    const fs::path outside_file = outside_root / "outside.prg";
    {
        std::ofstream output(packaged_file, std::ios::binary);
        output << "RETURN\n";
    }
    {
        std::ofstream output(outside_file, std::ios::binary);
        output << "RETURN\n";
    }

    const auto ordinary = copperfin::security::inspect_physical_path_containment(
        packaged_file,
        package_root);
    expect(ordinary.allowed && fs::equivalent(ordinary.canonical_path, packaged_file),
           "ordinary package files should pass physical containment inspection");
    const auto root_itself = copperfin::security::inspect_physical_path_containment(
        package_root,
        package_root);
    expect(root_itself.allowed && fs::equivalent(root_itself.canonical_path, package_root),
           "the exact package root should pass physical containment inspection");
    const auto ordinary_snapshot = copperfin::security::read_physically_contained_file_snapshot(
        ordinary,
        package_root);
    expect(ordinary_snapshot.ok && ordinary_snapshot.bytes == "RETURN\n",
           "physical file snapshots should read the same admitted package file object");
    const auto bounded_snapshot =
        copperfin::security::read_physically_contained_file_snapshot(
            ordinary,
            package_root,
            ordinary.identity.file_size - 1U);
    expect(
        !bounded_snapshot.ok &&
            bounded_snapshot.failure ==
                PhysicalPathContainmentFailure::size_limit_exceeded,
        "physical file snapshots should enforce a byte ceiling before reading");

#if defined(_WIN32)
    std::wstring differently_cased_root = package_root.native();
    std::wstring differently_cased_file = packaged_file.native();
    std::transform(
        differently_cased_root.begin(),
        differently_cased_root.end(),
        differently_cased_root.begin(),
        [](const wchar_t ch) { return static_cast<wchar_t>(std::towupper(ch)); });
    std::transform(
        differently_cased_file.begin(),
        differently_cased_file.end(),
        differently_cased_file.begin(),
        [](const wchar_t ch) { return static_cast<wchar_t>(std::towupper(ch)); });
    const auto differently_cased = copperfin::security::inspect_physical_path_containment(
        fs::path(differently_cased_file),
        fs::path(differently_cased_root));
    expect(differently_cased.allowed && fs::equivalent(differently_cased.canonical_path, packaged_file),
           "Windows package containment should compare existing path components case-insensitively");
#endif

    {
        std::ofstream output(packaged_file, std::ios::binary | std::ios::trunc);
        output << "RETURN\n? 1\n";
    }
    const auto replaced = copperfin::security::inspect_physical_path_containment(
        packaged_file,
        package_root);
    expect(replaced.allowed && replaced.identity != ordinary.identity,
           "physical containment identities should detect an ordinary file replacement or mutation");
    const auto stale_snapshot = copperfin::security::read_physically_contained_file_snapshot(
        ordinary,
        package_root);
    expect(!stale_snapshot.ok &&
               stale_snapshot.failure == PhysicalPathContainmentFailure::identity_changed,
           "physical file snapshots should reject a path changed after admission");

    const auto outside = copperfin::security::inspect_physical_path_containment(
        outside_file,
        package_root);
    expect(!outside.allowed && outside.failure == PhysicalPathContainmentFailure::outside_root,
           "lexically external package files should fail physical containment inspection");

    const fs::path file_link = content_root / "linked.prg";
    fs::create_symlink(outside_file, file_link, ignored);
    if (!ignored) {
        const auto linked = copperfin::security::inspect_physical_path_containment(
            file_link,
            package_root);
        expect(!linked.allowed && linked.failure == PhysicalPathContainmentFailure::indirect_component,
               "package file symlinks should fail physical containment inspection");
    }

    ignored.clear();
    const fs::path directory_link = content_root / "linked-dir";
    fs::create_directory_symlink(outside_root, directory_link, ignored);
    const bool directory_link_created = !ignored;
    if (!ignored) {
        const auto linked_child = copperfin::security::inspect_physical_path_containment(
            directory_link / "outside.prg",
            package_root);
        expect(!linked_child.allowed &&
                   linked_child.failure == PhysicalPathContainmentFailure::indirect_component,
               "package directory symlinks or reparse points should fail containment inspection");
    }

    ignored.clear();
    const fs::path package_alias = temp_root / "package-alias";
    fs::create_directory_symlink(package_root, package_alias, ignored);
    if (!ignored) {
        const auto aliased_path = copperfin::security::inspect_physical_path_containment(
            package_alias / "content" / "main.prg",
            package_root);
        expect(aliased_path.allowed && fs::equivalent(aliased_path.canonical_path, packaged_file),
               "a package-root path alias should preserve containment against the physical package root");
        if (directory_link_created) {
            const auto aliased_linked_child =
                copperfin::security::inspect_physical_path_containment(
                    package_alias / "content" / "linked-dir" / "outside.prg",
                    package_root);
            expect(!aliased_linked_child.allowed &&
                       aliased_linked_child.failure ==
                           PhysicalPathContainmentFailure::indirect_component,
                   "a package-root alias must not hide indirection beneath the package root");
        }

        const auto relocated = copperfin::security::inspect_physical_path_containment(
            package_alias / "content" / "main.prg",
            package_alias);
        expect(relocated.allowed && fs::equivalent(relocated.canonical_path, packaged_file),
               "a package-root deployment link should preserve physical containment beneath its target");

        fs::remove(package_alias, ignored);
        ignored.clear();
        fs::create_directory_symlink(outside_root, package_alias, ignored);
        if (!ignored) {
            const auto swapped_root_snapshot =
                copperfin::security::read_physically_contained_file_snapshot(
                    relocated,
                    package_alias);
            expect(!swapped_root_snapshot.ok &&
                       swapped_root_snapshot.failure == PhysicalPathContainmentFailure::identity_changed,
                   "physical snapshots should fail deterministically when an admitted package-root link changes target");
            fs::remove(package_alias, ignored);
        }
    }

#if defined(_WIN32)
    const DWORD short_root_size = ::GetShortPathNameW(package_root.c_str(), nullptr, 0U);
    if (short_root_size > 0U) {
        std::vector<wchar_t> short_root_buffer(short_root_size, L'\0');
        const DWORD short_root_length = ::GetShortPathNameW(
            package_root.c_str(),
            short_root_buffer.data(),
            static_cast<DWORD>(short_root_buffer.size()));
        if (short_root_length > 0U && short_root_length < short_root_buffer.size()) {
            const fs::path short_root(
                std::wstring(short_root_buffer.data(), short_root_length));
            if (short_root != package_root) {
                const auto short_candidate =
                    copperfin::security::inspect_physical_path_containment(
                        short_root / "content" / "main.prg",
                        package_root);
                expect(short_candidate.allowed &&
                           fs::equivalent(short_candidate.canonical_path, packaged_file),
                       "Windows short-path package aliases should remain physically contained");

                const auto short_root_containment =
                    copperfin::security::inspect_physical_path_containment(
                        packaged_file,
                        short_root);
                expect(short_root_containment.allowed &&
                           fs::equivalent(short_root_containment.canonical_path, packaged_file),
                       "Windows long package paths should remain contained beneath a short-path root alias");
            }
        }
    }
#endif

#if !defined(_WIN32)
    const fs::path secondary_root = "/dev/shm";
    std::error_code secondary_status_error;
    const fs::file_status secondary_status =
        fs::symlink_status(secondary_root, secondary_status_error);
    if (!secondary_status_error && fs::is_directory(secondary_status)) {
        const fs::path cross_device_file =
            secondary_root /
            ("copperfin_physical_path_cross_device_" +
             std::to_string(std::hash<std::thread::id>{}(std::this_thread::get_id())) +
             ".prg");
        write_file_bytes(cross_device_file, "RETURN\n");
        const auto filesystem_root =
            copperfin::security::inspect_physical_path_containment("/", "/");
        const auto secondary_file =
            copperfin::security::inspect_physical_path_containment(
                cross_device_file,
                secondary_root);
        if (filesystem_root.allowed && secondary_file.allowed &&
            filesystem_root.identity.storage_id != secondary_file.identity.storage_id) {
            const auto crossed_device =
                copperfin::security::inspect_physical_path_containment(
                    cross_device_file,
                    "/");
            expect(!crossed_device.allowed &&
                       crossed_device.failure ==
                           PhysicalPathContainmentFailure::cross_device_component,
                   "physical containment should reject a mounted filesystem below its root");
        }
        fs::remove(cross_device_file, ignored);
    }
#endif

    ignored.clear();
    const fs::path dangling_link = content_root / "dangling.prg";
    fs::create_symlink(outside_root / "missing.prg", dangling_link, ignored);
    if (!ignored) {
        const auto dangling = copperfin::security::inspect_physical_path_containment(
            dangling_link,
            package_root);
        expect(!dangling.allowed && dangling.failure == PhysicalPathContainmentFailure::indirect_component,
               "dangling package symlinks should fail as indirection instead of being followed");
    }

#if !defined(_WIN32)
    // A FIFO with no writer must never hang either call: both walk_contained_path()'s
    // final-component openat() and read_physically_contained_file_snapshot()'s reopen
    // use O_NONBLOCK precisely to prevent this. Bounded with a timed future rather than
    // a direct call so a regression here fails this test instead of hanging the suite.
    const fs::path fifo_path = content_root / "planted.fifo";
    if (::mkfifo(fifo_path.c_str(), 0600) == 0) {
        auto inspected_future = std::async(std::launch::async, [&]() {
            return copperfin::security::inspect_physical_path_containment(
                fifo_path, package_root);
        });
        const bool inspected_in_time =
            inspected_future.wait_for(std::chrono::seconds(3)) == std::future_status::ready;
        expect(inspected_in_time,
               "opening a FIFO during containment inspection must not hang the caller");
        if (inspected_in_time) {
            const auto fifo_containment = inspected_future.get();
            expect(fifo_containment.allowed,
                   "a FIFO is not itself an indirect component and should be admitted");
            if (fifo_containment.allowed) {
                auto snapshot_future = std::async(std::launch::async, [&]() {
                    return copperfin::security::read_physically_contained_file_snapshot(
                        fifo_containment, package_root);
                });
                const bool snapshot_in_time =
                    snapshot_future.wait_for(std::chrono::seconds(3)) ==
                    std::future_status::ready;
                expect(snapshot_in_time,
                       "reading a FIFO snapshot with no writer must not hang the caller");
                if (snapshot_in_time) {
                    const auto fifo_snapshot = snapshot_future.get();
                    expect(!fifo_snapshot.ok &&
                               fifo_snapshot.failure ==
                                   PhysicalPathContainmentFailure::not_regular_file,
                           "a FIFO must be rejected as not a regular file, not silently read");
                }
            }
        }
        fs::remove(fifo_path, ignored);
    }
#endif

    fs::remove_all(temp_root, ignored);
}

// #5409/#5420: inspect_and_open_physically_contained_path() +
// read_physically_contained_file_snapshot_from_handle() close the residual
// TOCTOU window that the string-reopening
// read_physically_contained_file_snapshot() has: reopening
// PhysicalPathContainmentResult::canonical_path by string after the check
// means the object actually read is whatever the filesystem resolves that
// path to *at read time*, bound to the checked object only by an incidental
// identity comparison. The handle-based read is instead bound to the exact
// object the check verified for the whole call, because it never reopens by
// path at all.
void test_physical_path_containment_handle_based_read_survives_path_swap() {
    namespace fs = std::filesystem;
    using copperfin::security::PhysicalPathContainmentFailure;

    const fs::path temp_root = fs::temp_directory_path() /
        "copperfin_physical_path_containment_handle_tests";
    const fs::path package_root = temp_root / "package";
    const fs::path content_root = package_root / "content";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(content_root);

    const fs::path target_file = content_root / "target.prg";
    write_file_bytes(target_file, "ORIGINAL\n");

    auto handle = copperfin::security::inspect_and_open_physically_contained_path(
        target_file,
        package_root);
    expect(handle.result().allowed,
           "the target file should pass physical containment inspection");

    if (handle.result().allowed) {
        // Swap the path *after* the check succeeded but *before* the read:
        // delete the checked file and put a different one at the exact same
        // path, with different content and (on every real filesystem) a
        // different inode/file id.
        fs::remove(target_file, ignored);
        write_file_bytes(target_file, "SWAPPED\n");

        const auto handle_based_snapshot =
            copperfin::security::read_physically_contained_file_snapshot_from_handle(
                handle);
        expect(handle_based_snapshot.ok && handle_based_snapshot.bytes == "ORIGINAL\n",
               "a handle-based read must return the bytes of the exact object the "
               "check verified, unaffected by a path swap that happens after the "
               "check -- issue #5409's closed-window guarantee");

        // Contrast: the pre-existing string-reopening read, given the same
        // pre-swap containment result, reopens by path and observes the
        // swapped-in file -- it fails closed via the incidental identity
        // mismatch (different size/inode/mtime), not because the reopen itself
        // was ever prevented from reaching the wrong object.
        const auto string_based_snapshot =
            copperfin::security::read_physically_contained_file_snapshot(
                handle.result(),
                package_root);
        expect(!string_based_snapshot.ok &&
                   string_based_snapshot.failure ==
                       PhysicalPathContainmentFailure::identity_changed,
               "the pre-existing string-reopening read observes the swapped file "
               "and only fails closed via incidental identity mismatch, unlike "
               "the handle-based read's structural guarantee");

        // A caller may legitimately call this function more than once on the
        // same handle (it takes a const&, nothing consumes or marks it
        // read-once). Each call reads at its own explicit offset starting
        // from 0 (position-independent pread()/offset-based ReadFile()) --
        // without that, a second call would start reading from wherever the
        // first call left the descriptor's shared cursor (EOF) and
        // spuriously fail with identity_changed on the resulting truncated
        // read.
        const auto second_handle_based_snapshot =
            copperfin::security::read_physically_contained_file_snapshot_from_handle(
                handle);
        expect(second_handle_based_snapshot.ok &&
                   second_handle_based_snapshot.bytes == "ORIGINAL\n",
               "a second call to the handle-based read on the same handle must "
               "read the whole object again from the start, not a truncated "
               "read continuing from the first call's end position");
    }

    fs::remove_all(temp_root, ignored);
}

// #5420 round-2 review: read_physically_contained_file_snapshot_from_handle()
// takes its handle by const& with no documented single-caller restriction,
// so concurrent calls from separate threads on the same handle are a real,
// intended-to-be-safe use case, not misuse. An earlier version used a shared
// file-position cursor (lseek()+read() / SetFilePointerEx()+ReadFile()) reset
// at the top of every call, which raced under concurrent callers -- an
// adversarial review's concurrent-access harness empirically reproduced
// corrupted results (truncated reads, spurious identity_changed). Fixed by
// reading at an explicit, per-call offset (pread() / offset-based ReadFile())
// so concurrent calls never share mutable position state. This test can't
// force the exact interleaving the original bug needed to manifest, but it
// exercises many concurrent readers of a large-enough file that a
// position-sharing regression reliably produces wrong bytes somewhere across
// repeated runs.
void test_physical_path_containment_handle_based_read_is_safe_for_concurrent_reads() {
    namespace fs = std::filesystem;

    const fs::path temp_root = fs::temp_directory_path() /
        "copperfin_physical_path_containment_concurrent_read_tests";
    const fs::path package_root = temp_root / "package";
    const fs::path content_root = package_root / "content";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(content_root);

    const fs::path target_file = content_root / "target.prg";
    std::string expected_bytes;
    for (int line = 0; line < 4096; ++line) {
        expected_bytes += "? \"line " + std::to_string(line) + "\"\n";
    }
    write_file_bytes(target_file, expected_bytes);

    auto handle = copperfin::security::inspect_and_open_physically_contained_path(
        target_file,
        package_root);
    expect(handle.result().allowed,
           "the target file should pass physical containment inspection");

    if (handle.result().allowed) {
        constexpr int reader_count = 8;
        std::atomic<int> mismatches{0};
        std::vector<std::thread> readers;
        for (int reader = 0; reader < reader_count; ++reader) {
            readers.emplace_back([&] {
                const auto snapshot =
                    copperfin::security::read_physically_contained_file_snapshot_from_handle(
                        handle);
                if (!snapshot.ok || snapshot.bytes != expected_bytes) {
                    mismatches.fetch_add(1, std::memory_order_relaxed);
                }
            });
        }
        for (auto& reader : readers) {
            reader.join();
        }

        expect(mismatches.load(std::memory_order_relaxed) == 0,
               "concurrent handle-based reads on the same handle must each "
               "independently read the complete, correct bytes -- issue "
               "#5420's position-independent read fix");
    }

    fs::remove_all(temp_root, ignored);
}

// #5420 round-3 review: read_physically_contained_file_snapshot_from_handle()
// re-checks freshness via PhysicalPathIdentity::content_equal(), which
// deliberately excludes link_count (see the path-swap test above). But
// several existing callers of the sibling read_physically_contained_file_snapshot()
// use the *returned* PhysicalFileSnapshotResult::containment.identity.link_count
// as a security gate against hardlink-based confinement bypass
// (workspace_agent_target_containment.cpp, workspace_agent_process_containment.cpp,
// runtime_pipeline_package_content_io.cpp). The handle-based read must
// therefore still return the true, current link_count in its result, even
// though it doesn't use link_count to decide whether to fail the read.
void test_physical_path_containment_handle_based_read_returns_fresh_link_count() {
    namespace fs = std::filesystem;

    const fs::path temp_root = fs::temp_directory_path() /
        "copperfin_physical_path_containment_link_count_tests";
    const fs::path package_root = temp_root / "package";
    const fs::path content_root = package_root / "content";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(content_root);

    const fs::path target_file = content_root / "target.prg";
    write_file_bytes(target_file, "RETURN\n");

    auto handle = copperfin::security::inspect_and_open_physically_contained_path(
        target_file,
        package_root);
    expect(handle.result().allowed && handle.result().identity.link_count == 1U,
           "a freshly created file should pass containment inspection with link_count 1");

    if (handle.result().allowed) {
        // Add a hard link *after* the check succeeded but *before* the
        // read -- the checked object's link_count is now 2, even though its
        // content is completely unaffected.
        std::error_code hard_link_error;
        fs::create_hard_link(
            target_file, content_root / "target-alias.prg", hard_link_error);
        if (!hard_link_error) {
            const auto snapshot =
                copperfin::security::read_physically_contained_file_snapshot_from_handle(
                    handle);
            expect(snapshot.ok && snapshot.bytes == "RETURN\n",
                   "adding a hard link after the check must not block a "
                   "handle-based read of unchanged content");
            expect(snapshot.containment.identity.link_count == 2U,
                   "the returned containment must reflect the current, "
                   "post-read link_count, not the stale check-time value, "
                   "so a caller's own hardlink security gate sees accurate "
                   "data -- issue #5420 round-3 review finding");
        }
    }

    fs::remove_all(temp_root, ignored);
}

}  // namespace

int main() {
    test_authorization();
    test_secret_provider();
    test_audit_stream_chain();
    test_audit_stream_preserves_unicode_paths();
    test_sha256_helpers();
    test_security_diagnostics_resolve_through_localization_catalog();
    test_security_diagnostics_follow_selected_locale();
    test_security_profile_follows_selected_locale();
    test_authorization_unknown_role_returns_false();
    test_authorization_empty_permission_returns_false();
    test_secret_provider_missing_env_var_returns_not_ok();
    test_secret_provider_rejects_malformed_env_var_names();
    test_audit_stream_tamper_detection();
    test_audit_stream_chain_verification();
#if !defined(_WIN32)
    test_audit_chain_rejects_fifo_paths_and_binds_read_to_open_file();
#endif
    test_audit_stream_append_rejects_invalid_existing_tail();
    test_audit_stream_localized_malformed_line_diagnostic();
    test_contained_audit_append_rechecks_open_file_identity();
    test_direct_audit_append_rejects_linked_leaf();
    test_contained_audit_append_serializes_concurrent_writers();
    test_audit_stream_append_to_readonly_path_fails_gracefully();
    test_external_process_and_process_hardening_diagnostics();
#ifndef _WIN32
    test_external_process_authorization_rejects_replacement();
    test_external_process_authorization_follows_posix_volume_case_semantics();
    test_external_process_authorization_rejects_empty_allowed_path_roots();
#endif
#ifdef _WIN32
    test_external_process_policy_preserves_unicode_paths();
    test_external_process_policy_rejects_empty_allowed_path_roots();
    test_external_process_policy_rejects_executable_swapped_during_authorization();
    test_external_process_policy_handles_long_paths();
    test_verify_authenticode_signature_hook_reports_trust_and_signer_for_known_signed_binary();
    test_external_process_authorization_allows_trusted_signature_matching_real_publisher();
    test_external_process_authorization_matches_publisher_case_insensitively();
    test_external_process_authorization_rejects_mismatched_publisher();
    test_external_process_authorization_rejects_unsigned_binary_when_trust_required();
    test_external_process_authorization_requires_trust_even_when_signature_not_required();
    test_external_process_authorization_rejects_tampered_signature();
#endif
    test_physical_path_containment_rejects_indirection();
    test_physical_path_containment_handle_based_read_survives_path_swap();
    test_physical_path_containment_handle_based_read_is_safe_for_concurrent_reads();
    test_physical_path_containment_handle_based_read_returns_fresh_link_count();

    if (failures != 0) {
        std::cerr << failures << " test(s) failed.\n";
        return EXIT_FAILURE;
    }

    std::cout << "All tests passed.\n";
    return EXIT_SUCCESS;
}
