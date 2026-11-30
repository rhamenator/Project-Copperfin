// Copyright © 2026 Richard M. Hamilton.
// SPDX-License-Identifier: GPL-3.0-only
// Additional permission: Copperfin Application, Runtime, and Toolchain Exception 1.0; see LICENSE.

#include "copperfin/vfp/asset_inspector.h"
#include "copperfin/vfp/cdx_header.h"
#include "copperfin/vfp/index_probe.h"

#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

#if !defined(_WIN32)
#include <csignal>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

namespace {

namespace fs = std::filesystem;
int failures = 0;

void expect(bool condition, const std::string& message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

fs::path unique_test_directory() {
    const auto nonce = std::chrono::steady_clock::now().time_since_epoch().count();
    return fs::temp_directory_path() /
        ("copperfin_vfp_index_file_admission_" + std::to_string(nonce));
}

void expect_regular_file_controls(const fs::path& cdx_path) {
    const auto probe = copperfin::vfp::parse_index_probe_from_file(cdx_path.string());
    expect(probe.ok && probe.probe.kind == copperfin::vfp::IndexKind::cdx,
           "regular CDX index probes should preserve parsing: " + probe.error);

    const auto header = copperfin::vfp::parse_cdx_header_from_file(cdx_path.string());
    expect(header.ok, "regular CDX header parsing should remain valid: " + header.error);

    const auto inspected = copperfin::vfp::inspect_asset(cdx_path.string());
    expect(inspected.ok && inspected.family == copperfin::vfp::AssetFamily::index,
           "regular CDX inspection should preserve its public route: " + inspected.error);
}

#if !defined(_WIN32)

void expect_prompt_rejection(const std::string& label, const std::function<bool()>& rejected) {
    const pid_t child = ::fork();
    if (child < 0) {
        expect(false, label + ": fork should succeed");
        return;
    }
    if (child == 0) {
        ::alarm(5U);
        _exit(rejected() ? EXIT_SUCCESS : EXIT_FAILURE);
    }

    int status = 0;
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(2);
    while (std::chrono::steady_clock::now() < deadline) {
        const pid_t waited = ::waitpid(child, &status, WNOHANG);
        if (waited == child) {
            if (WIFSIGNALED(status)) {
                expect(false, label + ": child watchdog terminated a blocked API call");
                return;
            }
            expect(WIFEXITED(status) && WEXITSTATUS(status) == EXIT_SUCCESS,
                   label + ": API should promptly return a structured rejection");
            return;
        }
        if (waited < 0) {
            expect(false, label + ": waitpid should succeed");
            return;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    (void)::kill(child, SIGKILL);
    (void)::waitpid(child, &status, 0);
    expect(false, label + ": API blocked on an unpaired FIFO");
}

bool index_probe_rejects(const fs::path& path) {
    return !copperfin::vfp::parse_index_probe_from_file(path.string()).ok;
}

bool cdx_header_rejects(const fs::path& path) {
    return !copperfin::vfp::parse_cdx_header_from_file(path.string()).ok;
}

bool inspector_rejects(const fs::path& path) {
    return !copperfin::vfp::inspect_asset(path.string()).ok;
}

void test_fifo_paths_are_rejected_promptly() {
    const fs::path directory = unique_test_directory();
    std::error_code ignored;
    fs::create_directories(directory, ignored);
    expect(!ignored, "FIFO-test directory creation should succeed");

    const fs::path direct_fifo = directory / "blocked.cdx";
    const fs::path fifo_symlink = directory / "blocked-link.cdx";
    expect(::mkfifo(direct_fifo.c_str(), 0600) == 0, "test FIFO creation should succeed");
    fs::create_symlink(direct_fifo.filename(), fifo_symlink, ignored);
    expect(!ignored, "symlink-to-FIFO creation should succeed");

    for (const fs::path& candidate : {direct_fifo, fifo_symlink}) {
        const std::string kind = candidate == direct_fifo ? "direct FIFO" : "symlink-to-FIFO";
        expect_prompt_rejection(kind + " index probe", [&]() {
            return index_probe_rejects(candidate);
        });
        expect_prompt_rejection(kind + " direct CDX header", [&]() {
            return cdx_header_rejects(candidate);
        });
        expect_prompt_rejection(kind + " asset inspector", [&]() {
            return inspector_rejects(candidate);
        });
    }

    const fs::path replaced_path = directory / "replaced.cdx";
    fs::copy_file(
        fs::path(COPPERFIN_TEST_SOURCE_DIR) /
            "tests/fixtures/vfp9-descending-observation-output/descending.CDX",
        replaced_path);
    expect_regular_file_controls(replaced_path);
    fs::remove(replaced_path, ignored);
    expect(!ignored, "regular replacement control should be removed before FIFO replacement");
    expect(::mkfifo(replaced_path.c_str(), 0600) == 0,
           "replaced path should become a FIFO before public APIs open it");
    expect_prompt_rejection("regular-path-to-FIFO replacement index probe", [&]() {
        return index_probe_rejects(replaced_path);
    });
    expect_prompt_rejection("regular-path-to-FIFO replacement CDX header", [&]() {
        return cdx_header_rejects(replaced_path);
    });
    expect_prompt_rejection("regular-path-to-FIFO replacement asset inspector", [&]() {
        return inspector_rejects(replaced_path);
    });

    fs::remove_all(directory, ignored);
}

#endif

void test_missing_index_paths_return_without_blocking() {
    const fs::path path = unique_test_directory() / "missing.cdx";
    const auto probe = copperfin::vfp::parse_index_probe_from_file(path.string());
    expect(!probe.ok && !probe.error.empty(),
           "missing index probe paths should retain a structured error");

    const auto header = copperfin::vfp::parse_cdx_header_from_file(path.string());
    expect(!header.ok && !header.error.empty(),
           "missing direct CDX header paths should retain a structured error");

    const auto inspected = copperfin::vfp::inspect_asset(path.string());
    expect(!inspected.ok && !inspected.error.empty(),
           "missing index inspector paths should retain a structured error");
}

void test_malformed_regular_index_paths_return_structured_errors() {
    const fs::path directory = unique_test_directory();
    std::error_code ignored;
    fs::create_directories(directory, ignored);
    expect(!ignored, "malformed-file directory creation should succeed");

    const fs::path path = directory / "malformed.cdx";
    {
        std::ofstream output(path, std::ios::binary);
        const std::vector<char> bytes(32U, '\0');
        output.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
        expect(output.good(), "malformed regular CDX control should be written");
    }

    const auto probe = copperfin::vfp::parse_index_probe_from_file(path.string());
    expect(!probe.ok && !probe.error.empty(),
           "malformed regular index probes should remain structured rejections");

    const auto header = copperfin::vfp::parse_cdx_header_from_file(path.string());
    expect(!header.ok && !header.error.empty(),
           "malformed regular CDX headers should remain structured rejections");

    const auto inspected = copperfin::vfp::inspect_asset(path.string());
    expect(!inspected.ok && !inspected.error.empty(),
           "malformed regular CDX inspection should remain a structured rejection");
    fs::remove_all(directory, ignored);
}

void test_regular_index_paths_preserve_parsing() {
    const fs::path fixture = fs::path(COPPERFIN_TEST_SOURCE_DIR) /
        "tests/fixtures/vfp9-descending-observation-output/descending.CDX";
    expect_regular_file_controls(fixture);

#if !defined(_WIN32)
    const fs::path directory = unique_test_directory();
    std::error_code ignored;
    fs::create_directories(directory, ignored);
    expect(!ignored, "regular-symlink directory creation should succeed");
    const fs::path link = directory / "regular-link.cdx";
    fs::create_symlink(fixture, link, ignored);
    expect(!ignored, "regular CDX symlink creation should succeed");
    if (!ignored) {
        expect_regular_file_controls(link);
    }
    fs::remove_all(directory, ignored);
#endif
}

}  // namespace

int main() {
    test_missing_index_paths_return_without_blocking();
    test_malformed_regular_index_paths_return_structured_errors();
    test_regular_index_paths_preserve_parsing();
#if !defined(_WIN32)
    test_fifo_paths_are_rejected_promptly();
#endif

    if (failures != 0) {
        std::cerr << failures << " test(s) failed.\n";
        return EXIT_FAILURE;
    }
    std::cout << "All tests passed.\n";
    return EXIT_SUCCESS;
}
