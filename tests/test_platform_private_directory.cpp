// Copyright © 2026 Richard M. Hamilton.
// SPDX-License-Identifier: GPL-3.0-only
// Additional permission: Copperfin Application, Runtime, and Toolchain Exception 1.0; see LICENSE.

#include "copperfin/platform/private_directory.h"
#include "copperfin/platform/private_executable_image.h"
#include "bounded_process_private.h"

#include <array>
#include <chrono>
#include <cerrno>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#if defined(__APPLE__)
#include <membership.h>
#include <sys/acl.h>
#elif defined(__linux__)
#include <linux/filter.h>
#include <linux/posix_acl.h>
#include <linux/posix_acl_xattr.h>
#include <linux/seccomp.h>
#include <sys/prctl.h>
#include <sys/syscall.h>
#include <sys/xattr.h>
#endif
#endif

namespace {

using copperfin::platform::PrivateDirectoryFailure;
using copperfin::platform::create_private_directory;
using copperfin::platform::create_private_directory_in_verified_parent;
using copperfin::platform::remove_empty_private_directory_in_verified_parent;
using copperfin::platform::verify_private_directory;
using copperfin::platform::PrivateExecutableImageFailure;
using copperfin::platform::materialize_private_executable_image_in_verified_parent;
using copperfin::platform::PrivatePosixBoundedProcessRequest;
using copperfin::platform::run_bounded_posix_private_executable;

int failures = 0;

void expect(const bool condition, const std::string& message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        ++failures;
    }
}

class TempTree {
public:
    TempTree() {
        const auto suffix = std::chrono::steady_clock::now()
                                .time_since_epoch()
                                .count();
        root = std::filesystem::canonical(
                   std::filesystem::temp_directory_path()) /
            ("copperfin-private-directory-" + std::to_string(suffix));
        std::filesystem::create_directory(root);
#if !defined(_WIN32)
        std::filesystem::permissions(
            root,
            std::filesystem::perms::owner_all,
            std::filesystem::perm_options::replace);
#endif
    }

    ~TempTree() {
        std::error_code ignored;
        std::filesystem::remove_all(root, ignored);
    }

    std::filesystem::path root;
};

struct TestDirectoryIdentity {
    std::uint64_t storage_id = 0U;
    std::uint64_t file_id = 0U;
    std::uint64_t creation_ticks = 0U;
};

TestDirectoryIdentity directory_identity(const std::filesystem::path& path) {
#if defined(_WIN32)
    const HANDLE directory = ::CreateFileW(
        path.c_str(), FILE_READ_ATTRIBUTES,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
        OPEN_EXISTING,
        FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
    if (directory == INVALID_HANDLE_VALUE) {
        return {};
    }
    BY_HANDLE_FILE_INFORMATION information{};
    const bool inspected =
        ::GetFileInformationByHandle(directory, &information) != 0;
    ::CloseHandle(directory);
    if (!inspected) {
        return {};
    }
    return {
        .storage_id = information.dwVolumeSerialNumber,
        .file_id =
            (static_cast<std::uint64_t>(information.nFileIndexHigh) << 32U) |
            information.nFileIndexLow,
        .creation_ticks =
            (static_cast<std::uint64_t>(
                 information.ftCreationTime.dwHighDateTime) << 32U) |
            information.ftCreationTime.dwLowDateTime};
#else
    struct stat status{};
    if (::stat(path.c_str(), &status) != 0) {
        return {};
    }
    std::uint64_t creation_ticks = 0U;
#if defined(__APPLE__)
    if (status.st_birthtimespec.tv_sec >= 0 &&
        status.st_birthtimespec.tv_nsec >= 0 &&
        status.st_birthtimespec.tv_nsec < 1'000'000'000L) {
        creation_ticks =
            static_cast<std::uint64_t>(status.st_birthtimespec.tv_sec) *
                1'000'000'000ULL +
            static_cast<std::uint64_t>(status.st_birthtimespec.tv_nsec);
    }
#elif defined(__linux__) && defined(STATX_BTIME)
    struct statx extended_status {};
    if (::statx(
            AT_FDCWD, path.c_str(), AT_SYMLINK_NOFOLLOW, STATX_BTIME,
            &extended_status) == 0 &&
        (extended_status.stx_mask & STATX_BTIME) != 0U &&
        extended_status.stx_btime.tv_sec >= 0 &&
        extended_status.stx_btime.tv_nsec < 1'000'000'000U) {
        creation_ticks =
            static_cast<std::uint64_t>(extended_status.stx_btime.tv_sec) *
                1'000'000'000ULL +
            extended_status.stx_btime.tv_nsec;
    }
#endif
    return {
        .storage_id = static_cast<std::uint64_t>(status.st_dev),
        .file_id = static_cast<std::uint64_t>(status.st_ino),
        .creation_ticks = creation_ticks};
#endif
}

#if defined(_WIN32)
std::vector<std::uint8_t> current_executable_bytes() {
    std::array<wchar_t, 32768U> module_path{};
    const DWORD length = ::GetModuleFileNameW(
        nullptr, module_path.data(), static_cast<DWORD>(module_path.size()));
    if (length == 0U || length >= module_path.size()) {
        return {};
    }
    std::ifstream input(
        std::filesystem::path(
            std::wstring(module_path.data(), static_cast<std::size_t>(length))),
        std::ios::binary | std::ios::ate);
    const std::streamoff size = input.tellg();
    constexpr std::streamoff maximum_fixture_bytes = 64LL * 1024LL * 1024LL;
    if (!input || size <= 0 || size > maximum_fixture_bytes) {
        return {};
    }
    std::vector<std::uint8_t> bytes(static_cast<std::size_t>(size));
    input.seekg(0, std::ios::beg);
    input.read(
        reinterpret_cast<char*>(bytes.data()),
        static_cast<std::streamsize>(bytes.size()));
    return input && input.gcount() == static_cast<std::streamsize>(bytes.size())
        ? bytes
        : std::vector<std::uint8_t>{};
}

bool launch_transitioned_test_image(const std::filesystem::path& image_path) {
    std::wstring command_line =
        L"\"" + image_path.native() + L"\" --rq027-child";
    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION process{};
    const BOOL created = ::CreateProcessW(
        image_path.c_str(), command_line.data(), nullptr, nullptr, FALSE,
        CREATE_NO_WINDOW, nullptr, nullptr, &startup, &process);
    if (created == FALSE) {
        return false;
    }
    const DWORD wait = ::WaitForSingleObject(process.hProcess, 10000U);
    DWORD exit_code = STILL_ACTIVE;
    const bool completed = wait == WAIT_OBJECT_0 &&
        ::GetExitCodeProcess(process.hProcess, &exit_code) != FALSE &&
        exit_code == 0U;
    if (wait != WAIT_OBJECT_0) {
        (void)::TerminateProcess(process.hProcess, 1U);
        (void)::WaitForSingleObject(process.hProcess, 5000U);
    }
    (void)::CloseHandle(process.hThread);
    (void)::CloseHandle(process.hProcess);
    return completed;
}

void test_writable_mapping_blocks_launch_transition() {
    TempTree tree;
    const auto image_path = tree.root / "mapped-transition-image.exe";
    const HANDLE writer = ::CreateFileW(
        image_path.c_str(), GENERIC_READ | GENERIC_WRITE,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
        CREATE_NEW, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OPEN_REPARSE_POINT,
        nullptr);
    std::uint8_t initial = 0x41U;
    DWORD written = 0U;
    const bool initialized = writer != INVALID_HANDLE_VALUE &&
        ::WriteFile(writer, &initial, 1U, &written, nullptr) != FALSE &&
        written == 1U && ::FlushFileBuffers(writer) != FALSE;
    const HANDLE mapping = initialized
        ? ::CreateFileMappingW(writer, nullptr, PAGE_READWRITE, 0U, 1U, nullptr)
        : nullptr;
    auto* view = mapping != nullptr
        ? static_cast<std::uint8_t*>(
              ::MapViewOfFile(mapping, FILE_MAP_WRITE, 0U, 0U, 1U))
        : nullptr;
    if (writer != INVALID_HANDLE_VALUE) {
        (void)::CloseHandle(writer);
    }
    if (view != nullptr) {
        view[0] = 0x42U;
        (void)::FlushViewOfFile(view, 1U);
    }
    ::SetLastError(ERROR_SUCCESS);
    const HANDLE denied_transition = ::CreateFileW(
        image_path.c_str(), GENERIC_READ | DELETE, FILE_SHARE_READ, nullptr,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
    const DWORD transition_error = ::GetLastError();
    expect(initialized && mapping != nullptr && view != nullptr &&
               denied_transition == INVALID_HANDLE_VALUE &&
               transition_error == ERROR_SHARING_VIOLATION,
           "RQ-CF-AGENT-027: a live writable mapping created without delete access must block the final read-only-sharing transition after its writer handle closes");
    if (denied_transition != INVALID_HANDLE_VALUE) {
        (void)::CloseHandle(denied_transition);
    }
    if (view != nullptr) {
        (void)::UnmapViewOfFile(view);
    }
    if (mapping != nullptr) {
        (void)::CloseHandle(mapping);
    }
    (void)::DeleteFileW(image_path.c_str());
}
#else
std::vector<std::uint8_t> current_executable_bytes(const char* executable_path) {
    std::error_code error;
    const auto resolved = std::filesystem::canonical(executable_path, error);
    if (error) {
        return {};
    }
    std::ifstream input(resolved, std::ios::binary | std::ios::ate);
    const std::streamoff size = input.tellg();
    constexpr std::streamoff maximum_fixture_bytes = 64LL * 1024LL * 1024LL;
    if (!input || size <= 0 || size > maximum_fixture_bytes) {
        return {};
    }
    std::vector<std::uint8_t> bytes(static_cast<std::size_t>(size));
    input.seekg(0, std::ios::beg);
    input.read(reinterpret_cast<char*>(bytes.data()),
               static_cast<std::streamsize>(bytes.size()));
    return input && input.gcount() == static_cast<std::streamsize>(bytes.size())
        ? bytes
        : std::vector<std::uint8_t>{};
}
#endif

#if !defined(_WIN32)
int descriptor_probe_child(const int argc, const char* const* argv) {
    for (int index = 2; index < argc; ++index) {
        const int descriptor = std::stoi(argv[index]);
        errno = 0;
        if (::fcntl(descriptor, F_GETFD) != -1 || errno != EBADF) {
            return 80;
        }
    }
    return 0;
}

void test_private_executable_does_not_inherit_descriptors(
    const char* executable_path) {
    TempTree tree;
    const auto ancestor = tree.root / "private-executable-ancestor";
    const auto parent_created = create_private_directory(ancestor);
    if (!parent_created.ok) {
        expect(false,
               "the private-executable descriptor test must create verified private directories");
        return;
    }
    const auto private_root = ancestor / "image-root";
    const auto root_created = create_private_directory(private_root);
    expect(root_created.ok,
           "the private-executable descriptor test must create verified private directories");
    if (!root_created.ok) {
        return;
    }

    const auto identity = directory_identity(private_root);
    const auto bytes = current_executable_bytes(executable_path);
    auto materialized = materialize_private_executable_image_in_verified_parent(
        private_root, identity.storage_id, identity.file_id,
        identity.creation_ticks, "private-fd-probe", bytes);
    expect(!bytes.empty() && materialized.materialized &&
               materialized.image.has_value(),
           "the current test executable must materialize as a private executable image");
    if (!materialized.materialized || !materialized.image.has_value()) {
        return;
    }

    const int inherited_descriptor = ::open("/dev/null", O_RDONLY);
    const int close_on_exec_descriptor = ::open("/dev/null", O_RDONLY);
    expect(inherited_descriptor >= 3 && close_on_exec_descriptor >= 3,
           "descriptor probes must use descriptors above standard I/O");
    if (inherited_descriptor < 3 || close_on_exec_descriptor < 3) {
        if (inherited_descriptor >= 0) {
            (void)::close(inherited_descriptor);
        }
        if (close_on_exec_descriptor >= 0) {
            (void)::close(close_on_exec_descriptor);
        }
        return;
    }
    const int original_flags = ::fcntl(close_on_exec_descriptor, F_GETFD);
    const bool made_close_on_exec = original_flags >= 0 &&
        ::fcntl(close_on_exec_descriptor, F_SETFD,
                original_flags | FD_CLOEXEC) == 0;
    expect(made_close_on_exec,
           "the control descriptor must be marked close-on-exec in the parent");
    if (!made_close_on_exec) {
        (void)::close(inherited_descriptor);
        (void)::close(close_on_exec_descriptor);
        return;
    }

    const int working_directory_descriptor = ::open(
        private_root.c_str(), O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    expect(working_directory_descriptor >= 0,
           "private executable launch must pin its working directory");
    if (working_directory_descriptor >= 0) {
        PrivatePosixBoundedProcessRequest request;
        request.arguments = {
            "private-fd-probe", "--fd-closed",
            std::to_string(inherited_descriptor),
            std::to_string(close_on_exec_descriptor),
            std::to_string(working_directory_descriptor)};
        request.environment = {"PATH=/usr/bin:/bin"};
        request.working_directory = private_root;
        request.working_directory_descriptor = working_directory_descriptor;
        request.transport.timeout_ms = 10000U;
        const auto result = run_bounded_posix_private_executable(
            *materialized.image, request);
        expect(result.status == copperfin::platform::BoundedProcessStatus::exited &&
                   result.started && result.process_tree_closed &&
                   result.exit_code == 0,
               "a private POSIX executable must not inherit unrelated descriptors, including an already-close-on-exec descriptor");
        (void)::close(working_directory_descriptor);
    }
    (void)::close(inherited_descriptor);
    (void)::close(close_on_exec_descriptor);
}

#if defined(__linux__)
bool force_procfs_descriptor_fallback() noexcept {
#if defined(SYS_close_range)
    const sock_filter filter[] = {
        BPF_STMT(BPF_LD | BPF_W | BPF_ABS,
                 static_cast<unsigned int>(offsetof(struct seccomp_data, nr))),
        BPF_JUMP(BPF_JMP | BPF_JEQ | BPF_K, SYS_close_range, 0U, 1U),
        BPF_STMT(BPF_RET | BPF_K,
                 SECCOMP_RET_ERRNO | static_cast<unsigned int>(ENOSYS)),
        BPF_STMT(BPF_RET | BPF_K, SECCOMP_RET_ALLOW),
    };
    const sock_fprog program{
        .len = static_cast<unsigned short>(std::size(filter)),
        .filter = const_cast<sock_filter*>(filter)};
    return ::prctl(PR_SET_NO_NEW_PRIVS, 1, 0, 0, 0) == 0 &&
        ::prctl(PR_SET_SECCOMP, SECCOMP_MODE_FILTER, &program) == 0;
#else
    return true;
#endif
}

void test_private_shebang_image_executes_with_private_descriptor() {
    TempTree tree;
    const auto private_root = tree.root / "private-script-root";
    const auto root_created = create_private_directory(private_root);
    expect(root_created.ok,
           "the private-script test must create a verified private directory");
    if (!root_created.ok) {
        return;
    }
    const auto identity = directory_identity(private_root);
    const std::string script = "#!/bin/sh\nexit 127\n";
    const std::vector<std::uint8_t> bytes(script.begin(), script.end());
    auto materialized = materialize_private_executable_image_in_verified_parent(
        private_root, identity.storage_id, identity.file_id,
        identity.creation_ticks, "private-exit-127", bytes);
    expect(materialized.materialized && materialized.image.has_value(),
           "the private shebang fixture must materialize successfully");
    if (!materialized.materialized || !materialized.image.has_value()) {
        return;
    }
    const int working_directory_descriptor = ::open(
        private_root.c_str(), O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    expect(working_directory_descriptor >= 0,
           "the private shebang launch must pin its working directory");
    if (working_directory_descriptor < 0) {
        return;
    }
    PrivatePosixBoundedProcessRequest request;
    request.arguments = {"private-exit-127"};
    request.environment = {"PATH=/usr/bin:/bin"};
    request.working_directory = private_root;
    request.working_directory_descriptor = working_directory_descriptor;
    request.transport.timeout_ms = 10000U;
    const auto result = run_bounded_posix_private_executable(
        *materialized.image, request);
    expect(result.status == copperfin::platform::BoundedProcessStatus::exited &&
               result.started && result.process_tree_closed &&
               result.exit_code == 127,
           "private fexecve must clear close-on-exec on its image descriptor for the kernel's shebang interpreter handoff");
    (void)::close(working_directory_descriptor);
}

void test_private_exec_under_procfs_fallback(const char* executable_path) {
    const pid_t child = ::fork();
    if (child == 0) {
        ::execl(executable_path, executable_path, "--procfs-fallback",
                static_cast<char*>(nullptr));
        _exit(90);
    }
    if (child < 0) {
        expect(false, "#7302: fork should create the private-image procfs fallback harness");
        return;
    }
    int status = 0;
    pid_t waited = -1;
    do {
        waited = ::waitpid(child, &status, 0);
    } while (waited < 0 && errno == EINTR);
    expect(waited == child && WIFEXITED(status) && WEXITSTATUS(status) == 0,
           "#7302: private-image isolation and shebang execution should pass with close_range forced unavailable");
}
#endif
#endif

void test_creation_and_verification() {
    TempTree tree;
    const auto private_root = tree.root / "private-root";
    const auto created = create_private_directory(private_root);
    expect(created.ok && created.failure == PrivateDirectoryFailure::none &&
               verify_private_directory(private_root).ok,
           "RQ-CF-AGENT-014: creation must produce a directly verifiable private directory");

    const auto child = private_root / "child";
    expect(create_private_directory(child).ok &&
               verify_private_directory(child).ok,
           "RQ-CF-AGENT-014: a private directory must support an explicit private child");

    const auto identity = directory_identity(private_root);
    const auto bound_child = create_private_directory_in_verified_parent(
        private_root, identity.storage_id, identity.file_id, "bound-child");
    expect(bound_child.ok &&
               verify_private_directory(private_root / "bound-child").ok,
           "RQ-CF-AGENT-014: identity-bound creation must create one direct private child");

    const auto removed = remove_empty_private_directory_in_verified_parent(
        private_root, identity.storage_id, identity.file_id, "bound-child",
        bound_child.storage_id, bound_child.file_id);
    expect(removed.ok &&
               !std::filesystem::exists(private_root / "bound-child"),
           "RQ-CF-AGENT-020: exact empty private child cleanup must remove only the identity-bound directory");

    const auto retained = create_private_directory_in_verified_parent(
        private_root, identity.storage_id, identity.file_id, "retained-child");
    std::ofstream(private_root / "retained-child" / "content") << "retain\n";
    const auto nonempty = remove_empty_private_directory_in_verified_parent(
        private_root, identity.storage_id, identity.file_id, "retained-child",
        retained.storage_id, retained.file_id);
    expect(!nonempty.ok && nonempty.failure == PrivateDirectoryFailure::not_empty &&
               std::filesystem::exists(
                   private_root / "retained-child" / "content"),
           "RQ-CF-AGENT-020: cleanup must never traverse or remove directory content");

    const auto wrong_target = remove_empty_private_directory_in_verified_parent(
        private_root, identity.storage_id, identity.file_id, "retained-child",
        retained.storage_id, retained.file_id ^ 1U);
    expect(!wrong_target.ok &&
               wrong_target.failure == PrivateDirectoryFailure::verification_failed &&
               std::filesystem::exists(private_root / "retained-child"),
           "RQ-CF-AGENT-020: target identity mismatch must preserve the directory");
    const auto wrong_parent = remove_empty_private_directory_in_verified_parent(
        private_root, identity.storage_id, identity.file_id ^ 1U,
        "retained-child", retained.storage_id, retained.file_id);
    expect(!wrong_parent.ok &&
               wrong_parent.failure ==
                   PrivateDirectoryFailure::parent_identity_changed &&
               std::filesystem::exists(private_root / "retained-child"),
           "RQ-CF-AGENT-020: parent identity mismatch must preserve the directory");
    const auto ambiguous = remove_empty_private_directory_in_verified_parent(
        private_root, identity.storage_id, identity.file_id, "../retained-child",
        retained.storage_id, retained.file_id);
    expect(!ambiguous.ok &&
               ambiguous.failure == PrivateDirectoryFailure::invalid_path &&
               std::filesystem::exists(private_root / "retained-child"),
           "RQ-CF-AGENT-020: ambiguous cleanup leaves must fail without removal");
    const auto mismatched = create_private_directory_in_verified_parent(
        private_root, identity.storage_id, identity.file_id ^ 1U,
        "mismatched-child");
    expect(!mismatched.ok &&
               mismatched.failure ==
                   PrivateDirectoryFailure::parent_identity_changed &&
               !std::filesystem::exists(private_root / "mismatched-child"),
           "RQ-CF-AGENT-014: parent identity mismatch must fail before child creation");

    const auto duplicate = create_private_directory(child);
    expect(!duplicate.ok &&
               duplicate.failure == PrivateDirectoryFailure::already_exists,
           "RQ-CF-AGENT-014: existing directories must never be adopted or modified");

    const auto ordinary = private_root / "ordinary";
    std::filesystem::create_directory(ordinary);
#if !defined(_WIN32)
    std::filesystem::permissions(
        ordinary,
        std::filesystem::perms::owner_all |
            std::filesystem::perms::group_read |
            std::filesystem::perms::group_exec,
        std::filesystem::perm_options::replace);
#endif
    expect(!verify_private_directory(ordinary).ok,
           "RQ-CF-AGENT-014: inherited or broadened directory security must fail verification");
    const auto ordinary_create = create_private_directory(ordinary);
    expect(!ordinary_create.ok &&
               ordinary_create.failure == PrivateDirectoryFailure::already_exists &&
               !verify_private_directory(ordinary).ok,
           "RQ-CF-AGENT-014: creation must not repair an existing broadened directory");

#if !defined(_WIN32)
    const auto special = private_root / "special";
    expect(create_private_directory(special).ok,
           "RQ-CF-AGENT-014: the special-mode fixture must start private");
    std::filesystem::permissions(
        special,
        std::filesystem::perms::owner_all |
            std::filesystem::perms::set_gid,
        std::filesystem::perm_options::replace);
    expect(!verify_private_directory(special).ok,
           "RQ-CF-AGENT-014: setuid, setgid, and sticky permission bits must violate exact mode 0700");

    const auto restricted = private_root / "restricted-umask";
    const mode_t prior_umask = ::umask(0700);
    const auto restricted_result = create_private_directory(restricted);
    ::umask(prior_umask);
    expect(!restricted_result.ok &&
               restricted_result.failure ==
                   PrivateDirectoryFailure::verification_failed &&
               std::filesystem::is_directory(restricted) &&
               !verify_private_directory(restricted).ok,
           "RQ-CF-AGENT-014: a restrictive owner-bit umask must fail closed without path-based repair or deletion");

    const auto writable_parent = tree.root / "writable-parent";
    std::filesystem::create_directory(writable_parent);
    std::filesystem::permissions(
        writable_parent,
        std::filesystem::perms::all,
        std::filesystem::perm_options::replace);
    const auto rejected_child = writable_parent / "rejected-child";
    const auto rejected_result = create_private_directory(rejected_child);
    expect(!rejected_result.ok &&
               rejected_result.failure == PrivateDirectoryFailure::access_denied &&
               !std::filesystem::exists(rejected_child),
           "RQ-CF-AGENT-014: a non-sticky parent writable by another principal must fail before creation");
    std::filesystem::permissions(
        writable_parent,
        std::filesystem::perms::all |
            std::filesystem::perms::sticky_bit,
        std::filesystem::perm_options::replace);
    const auto sticky_child = writable_parent / "sticky-child";
    expect(create_private_directory(sticky_child).ok &&
               verify_private_directory(sticky_child).ok,
           "RQ-CF-AGENT-014: a trusted sticky parent must retain safe leaf creation");

    const auto acl_directory = private_root / "extended-acl";
    expect(create_private_directory(acl_directory).ok,
           "RQ-CF-AGENT-014: the extended-ACL fixture must start private");
#if defined(__APPLE__)
    acl_t acl = ::acl_init(1);
    acl_entry_t entry = nullptr;
    uuid_t qualifier{};
    acl_permset_t permissions = nullptr;
    const bool acl_installed = acl != nullptr &&
        ::mbr_uid_to_uuid(::geteuid(), qualifier) == 0 &&
        ::acl_create_entry(&acl, &entry) == 0 &&
        ::acl_set_tag_type(entry, ACL_EXTENDED_ALLOW) == 0 &&
        ::acl_set_qualifier(entry, qualifier) == 0 &&
        ::acl_get_permset(entry, &permissions) == 0 &&
        ::acl_clear_perms(permissions) == 0 &&
        ::acl_add_perm(permissions, ACL_READ_DATA) == 0 &&
        ::acl_set_permset(entry, permissions) == 0 &&
        ::acl_set_file(
            acl_directory.c_str(), ACL_TYPE_EXTENDED, acl) == 0;
    if (acl != nullptr) {
        (void)::acl_free(acl);
    }
    expect(acl_installed && !verify_private_directory(acl_directory).ok,
           "RQ-CF-AGENT-014: a macOS extended ACL must violate private verification");
#elif defined(__linux__)
    struct DefaultAclBlob {
        posix_acl_xattr_header header{};
        posix_acl_xattr_entry entries[3]{};
    } acl_blob;
    acl_blob.header.a_version = POSIX_ACL_XATTR_VERSION;
    acl_blob.entries[0] = {
        .e_tag = ACL_USER_OBJ,
        .e_perm = 7U,
        .e_id = static_cast<__le32>(ACL_UNDEFINED_ID)};
    acl_blob.entries[1] = {
        .e_tag = ACL_GROUP_OBJ,
        .e_perm = 0U,
        .e_id = static_cast<__le32>(ACL_UNDEFINED_ID)};
    acl_blob.entries[2] = {
        .e_tag = ACL_OTHER,
        .e_perm = 0U,
        .e_id = static_cast<__le32>(ACL_UNDEFINED_ID)};
    const int acl_result = ::setxattr(
        acl_directory.c_str(), "system.posix_acl_default",
        &acl_blob, sizeof(acl_blob), 0);
    const int acl_error = errno;
    expect(
        (acl_result == 0 && !verify_private_directory(acl_directory).ok) ||
            (acl_result == -1 &&
                (acl_error == ENOTSUP || acl_error == EOPNOTSUPP)),
        "RQ-CF-AGENT-014: a Linux POSIX ACL must violate private verification when the filesystem supports ACLs");
#endif
#endif
}

void test_invalid_and_wrong_kind_inputs() {
    TempTree tree;
    expect(create_private_directory({}).failure ==
               PrivateDirectoryFailure::invalid_path &&
               create_private_directory("relative").failure ==
                   PrivateDirectoryFailure::invalid_path,
           "RQ-CF-AGENT-014: empty and relative creation paths must fail closed");

    const auto missing_parent = tree.root / "missing" / "child";
    expect(create_private_directory(missing_parent).failure ==
               PrivateDirectoryFailure::parent_unavailable,
           "RQ-CF-AGENT-014: creation must not fabricate intermediate directories");

    const auto dotted = tree.root / "." / "dotted";
    expect(create_private_directory(dotted).failure ==
               PrivateDirectoryFailure::invalid_path &&
               !std::filesystem::exists(tree.root / "dotted"),
           "RQ-CF-AGENT-014: dot-component ambiguity must fail without creating a leaf");

    const auto file = tree.root / "file";
    std::ofstream(file, std::ios::binary) << "not a directory\n";
    const auto file_create = create_private_directory(file);
    expect(!verify_private_directory(file).ok && !file_create.ok &&
               file_create.failure == PrivateDirectoryFailure::already_exists,
           "RQ-CF-AGENT-014: a regular file must fail verification and remain unmodified");

    const auto target = tree.root / "target";
    expect(create_private_directory(target).ok,
           "RQ-CF-AGENT-014: symlink fixture target must be private");
    const auto indirect = tree.root / "indirect";
    std::error_code link_error;
    std::filesystem::create_directory_symlink(target, indirect, link_error);
    if (!link_error) {
        expect(!verify_private_directory(indirect).ok,
               "RQ-CF-AGENT-014: symbolic links and directory reparse points must fail closed");

        const auto indirect_child = indirect / "child";
        const auto indirect_creation =
            create_private_directory(indirect_child);
        expect(!indirect_creation.ok &&
                   indirect_creation.failure ==
                       PrivateDirectoryFailure::parent_unavailable &&
                   !std::filesystem::exists(target / "child"),
               "RQ-CF-AGENT-014: creation must reject a symbolic-link parent without modifying its target");

        const auto direct_child = target / "direct-child";
        expect(create_private_directory(direct_child).ok &&
                   !verify_private_directory(indirect / "direct-child").ok,
               "RQ-CF-AGENT-014: verification must reject a private leaf reached through a symbolic-link parent");
    }
}

void test_exact_private_executable_image_materialization() {
    TempTree tree;
    const auto image_ancestor = tree.root / "image-ancestor";
    const auto ancestor_created = create_private_directory(image_ancestor);
    expect(ancestor_created.ok,
           "RQ-CF-AGENT-028: the image fixture must create a private ancestor");
    if (!ancestor_created.ok) {
        return;
    }
    const auto private_root = image_ancestor / "image-root";
    const auto created = create_private_directory(private_root);
    expect(created.ok,
           "RQ-CF-AGENT-026: the image fixture must create a private parent");
    if (!created.ok) {
        return;
    }
    const auto identity = directory_identity(private_root);
#if defined(_WIN32)
    const std::filesystem::path leaf = "copperfin-image-1.exe";
#else
    const std::filesystem::path leaf = "copperfin-image-1.bin";
#endif
    const std::vector<std::uint8_t> bytes{
        0x43U, 0x6fU, 0x70U, 0x70U, 0x65U, 0x72U, 0x66U, 0x69U, 0x6eU};
    auto materialized =
        materialize_private_executable_image_in_verified_parent(
            private_root, identity.storage_id, identity.file_id,
            identity.creation_ticks, leaf, bytes);
    expect(materialized.materialized && materialized.image.has_value() &&
               materialized.image->valid() &&
               materialized.failure == PrivateExecutableImageFailure::none,
           "RQ-CF-AGENT-026: exact bytes must become one owned executable image");
    if (!materialized.materialized || !materialized.image.has_value()) {
        std::cerr << "RQ-CF-AGENT-026 materialization failure="
                  << static_cast<std::uint32_t>(materialized.failure) << '\n';
        return;
    }
#if defined(_WIN32)
    const auto renamed_ancestor = tree.root / "image-ancestor-replaced";
    const BOOL ancestor_renamed = ::MoveFileExW(
        image_ancestor.c_str(), renamed_ancestor.c_str(),
        MOVEFILE_WRITE_THROUGH);
    expect(ancestor_renamed == FALSE &&
               std::filesystem::exists(image_ancestor) &&
               !std::filesystem::exists(renamed_ancestor),
           "RQ-CF-AGENT-028: a retained Windows image must deny ancestor-directory rename and replacement until launch completes");
    const HANDLE retained_reader = ::CreateFileW(
        (private_root / leaf).c_str(), GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_DELETE, nullptr,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
    LARGE_INTEGER retained_size{};
    std::vector<std::uint8_t> retained_bytes(bytes.size());
    DWORD retained_read = 0U;
    const bool retained_exact =
        retained_reader != INVALID_HANDLE_VALUE &&
        ::GetFileSizeEx(retained_reader, &retained_size) != FALSE &&
        retained_size.QuadPart == static_cast<LONGLONG>(bytes.size()) &&
        ::ReadFile(
            retained_reader, retained_bytes.data(),
            static_cast<DWORD>(retained_bytes.size()), &retained_read,
            nullptr) != FALSE &&
        retained_read == retained_bytes.size() && retained_bytes == bytes;
    expect(retained_exact,
           "RQ-CF-AGENT-027: the transitioned Windows image must be readable without sharing write access");
    if (retained_reader != INVALID_HANDLE_VALUE) {
        (void)::CloseHandle(retained_reader);
    }
    const HANDLE denied_writer = ::CreateFileW(
        (private_root / leaf).c_str(), GENERIC_WRITE,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
        OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    expect(denied_writer == INVALID_HANDLE_VALUE,
           "RQ-CF-AGENT-027: a transitioned Windows image must deny cooperating writers");
    if (denied_writer != INVALID_HANDLE_VALUE) {
        (void)::CloseHandle(denied_writer);
    }
    const HANDLE denied_deleter = ::CreateFileW(
        (private_root / leaf).c_str(), DELETE,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
        OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    expect(denied_deleter == INVALID_HANDLE_VALUE,
           "RQ-CF-AGENT-027: a transitioned Windows image must deny cooperating deletion");
    if (denied_deleter != INVALID_HANDLE_VALUE) {
        (void)::CloseHandle(denied_deleter);
    }
    const auto renamed_leaf = private_root / "copperfin-image-renamed.exe";
    const BOOL renamed = ::MoveFileExW(
        (private_root / leaf).c_str(), renamed_leaf.c_str(),
        MOVEFILE_WRITE_THROUGH);
    expect(renamed == FALSE &&
               std::filesystem::exists(private_root / leaf) &&
               !std::filesystem::exists(renamed_leaf),
           "RQ-CF-AGENT-027: a transitioned Windows image must retain its verified pathname binding");

    const auto executable_bytes = current_executable_bytes();
    const std::filesystem::path launch_leaf =
        "copperfin-image-launch-transition.exe";
    auto launch_materialized =
        materialize_private_executable_image_in_verified_parent(
            private_root, identity.storage_id, identity.file_id,
            identity.creation_ticks, launch_leaf, executable_bytes);
    expect(!executable_bytes.empty() && launch_materialized.materialized &&
               launch_materialized.image.has_value() &&
               launch_transitioned_test_image(private_root / launch_leaf),
           "RQ-CF-AGENT-027: CreateProcessW must launch the exact transitioned test image while its write-denying handle remains live");
    if (!launch_materialized.materialized) {
        std::cerr << "RQ-CF-AGENT-027 launch materialization failure="
                  << static_cast<std::uint32_t>(launch_materialized.failure)
                  << '\n';
    }
    launch_materialized.image.reset();
    expect(!std::filesystem::exists(private_root / launch_leaf),
           "RQ-CF-AGENT-027: transitioned launch-image destruction must remove the exact object");
#elif defined(__APPLE__)
    {
        // RQ-CF-AGENT-031 (supersedes RQ-CF-AGENT-026's POSIX unlink
        // clause for macOS only -- see PrivateExecutableImage's header
        // for the full reasoning): the image stays linked and
        // read+execute-only for its whole lifetime instead, defended by
        // a kernel-enforced code signature rather than filesystem-
        // namespace invisibility.
        std::error_code status_error;
        const auto status =
            std::filesystem::status(private_root / leaf, status_error);
        expect(!status_error &&
                   status.type() == std::filesystem::file_type::regular &&
                   status.permissions() ==
                       (std::filesystem::perms::owner_read |
                        std::filesystem::perms::owner_exec),
               "RQ-CF-AGENT-031: macOS must retain one code-signed, "
               "read+execute-only image while authority is live");
    }
#else
    expect(!std::filesystem::exists(private_root / leaf),
           "RQ-CF-AGENT-026: a POSIX image must leave no mutable pathname after creation");
#endif
    materialized.image.reset();
    expect(!std::filesystem::exists(private_root / leaf),
           "RQ-CF-AGENT-026: image destruction must remove the exact retained object");
#if defined(_WIN32)
    const BOOL released_ancestor_renamed = ::MoveFileExW(
        image_ancestor.c_str(), renamed_ancestor.c_str(),
        MOVEFILE_WRITE_THROUGH);
    const BOOL released_ancestor_restored = released_ancestor_renamed != FALSE
        ? ::MoveFileExW(
              renamed_ancestor.c_str(), image_ancestor.c_str(),
              MOVEFILE_WRITE_THROUGH)
        : FALSE;
    expect(released_ancestor_renamed != FALSE &&
               released_ancestor_restored != FALSE &&
               std::filesystem::exists(private_root),
           "RQ-CF-AGENT-028: image destruction must release every retained ancestor-directory handle");
#endif

    const auto wrong_parent =
        materialize_private_executable_image_in_verified_parent(
            private_root, identity.storage_id, identity.file_id ^ 1U,
            identity.creation_ticks, "wrong-parent-image", bytes);
    expect(!wrong_parent.materialized && !wrong_parent.image.has_value() &&
               wrong_parent.failure ==
                   PrivateExecutableImageFailure::parent_identity_changed &&
               !std::filesystem::exists(private_root / "wrong-parent-image"),
           "RQ-CF-AGENT-026: parent replacement must fail before image creation");

    const auto wrong_creation =
        materialize_private_executable_image_in_verified_parent(
            private_root, identity.storage_id, identity.file_id,
            identity.creation_ticks ^ 1U, "wrong-creation-image", bytes);
    expect(!wrong_creation.materialized && !wrong_creation.image.has_value() &&
               wrong_creation.failure ==
                   PrivateExecutableImageFailure::parent_identity_changed &&
               !std::filesystem::exists(
                   private_root / "wrong-creation-image"),
           "RQ-CF-AGENT-026: parent creation-identity mismatch must fail before image creation");

    const auto existing = private_root / "existing-image";
    std::ofstream(existing, std::ios::binary) << "preserve";
    const auto collision =
        materialize_private_executable_image_in_verified_parent(
            private_root, identity.storage_id, identity.file_id,
            identity.creation_ticks, "existing-image", bytes);
    std::ifstream preserved(existing, std::ios::binary);
    const std::string preserved_text{
        std::istreambuf_iterator<char>(preserved),
        std::istreambuf_iterator<char>()};
    expect(!collision.materialized && !collision.image.has_value() &&
               collision.failure == PrivateExecutableImageFailure::already_exists &&
               preserved_text == "preserve",
           "RQ-CF-AGENT-026: an existing leaf must be preserved rather than adopted or overwritten");
}

}  // namespace

int main(const int argc, const char* const* argv) {
#if defined(_WIN32)
    if (argc == 2 && std::string(argv[1]) == "--rq027-child") {
        return 0;
    }
    test_writable_mapping_blocks_launch_transition();
#else
#if defined(__linux__)
    if (argc == 2 && std::string(argv[1]) == "--procfs-fallback") {
        if (!force_procfs_descriptor_fallback()) {
            return 90;
        }
        test_private_executable_does_not_inherit_descriptors(argv[0]);
        test_private_shebang_image_executes_with_private_descriptor();
        return failures == 0 ? 0 : 1;
    }
#endif
    if (argc >= 4 && std::string(argv[1]) == "--fd-closed") {
        return descriptor_probe_child(argc, argv);
    }
    test_private_executable_does_not_inherit_descriptors(argv[0]);
#if defined(__linux__)
    test_private_shebang_image_executes_with_private_descriptor();
    test_private_exec_under_procfs_fallback(argv[0]);
#endif
#endif
    test_creation_and_verification();
    test_invalid_and_wrong_kind_inputs();
    test_exact_private_executable_image_materialization();
    if (failures != 0) {
        std::cerr << failures << " private-directory checks failed\n";
        return 1;
    }
    std::cout << "private-directory checks passed\n";
    return 0;
}
