// Copyright © 2026 Richard M. Hamilton.
// SPDX-License-Identifier: GPL-3.0-only
// Additional permission: Copperfin Application, Runtime, and Toolchain Exception 1.0; see LICENSE.

#include "copperfin/vfp/dbf_table.h"
#include "prg_engine_test_support.h"

#include <chrono>
#include <csignal>
#include <cstdint>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#if !defined(_WIN32)
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

namespace {

namespace fs = std::filesystem;
using namespace copperfin::test_support;

fs::path unique_test_directory() {
    const auto nonce = std::chrono::steady_clock::now().time_since_epoch().count();
    return fs::temp_directory_path() /
        ("copperfin_append_from_regular_file_admission_" + std::to_string(nonce));
}

void run_append_program(
    const fs::path& program_path,
    const fs::path& destination_path,
    const fs::path& source_path,
    const std::string& type) {
    write_text(
        program_path,
        "USE '" + destination_path.string() + "'\n" +
            "APPEND FROM '" + source_path.string() + "' TYPE " + type + "\n" +
            "RETURN\n");
}

bool run_rejected_session(
    const fs::path& directory,
    const fs::path& program_path,
    const std::string& type) {
    auto session = copperfin::runtime::PrgRuntimeSession::create(
        make_runtime_session_options(program_path, directory, false));
    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    return !state.completed &&
        state.message.find("APPEND FROM TYPE " + type + ":") != std::string::npos;
}

void test_regular_sdf_source_remains_accepted() {
    const fs::path directory = unique_test_directory();
    std::error_code error;
    fs::create_directories(directory, error);
    expect(!error, "regular-source test directory should be created");

    const fs::path destination_path = directory / "destination.dbf";
    const fs::path source_path = directory / "source.sdf";
    const fs::path program_path = directory / "regular_sdf.prg";
    write_simple_dbf(destination_path, {"ALPHA"});
    write_text(source_path, "BRAVO     \r\n");
    run_append_program(program_path, destination_path, source_path, "SDF");

    auto session = copperfin::runtime::PrgRuntimeSession::create(
        make_runtime_session_options(program_path, directory, false));
    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed, "regular SDF source should remain accepted: " + state.message);

    const auto table = copperfin::vfp::parse_dbf_table_from_file(destination_path.string(), 10U);
    expect(table.ok, "regular SDF import destination should remain readable: " + table.error);
    expect(table.ok && table.table.records.size() == 2U,
           "regular SDF import should preserve its existing append behavior");
    expect(table.ok && table.table.records.size() == 2U &&
               table.table.records[1].values[0].display_value == "BRAVO",
           "regular SDF import should preserve the imported field value");

    fs::remove_all(directory, error);
    expect(!error, "regular-source test directory should be cleaned up");
}

#if !defined(_WIN32)

bool completes_promptly_as_rejection(
    const fs::path& directory,
    const fs::path& program_path,
    const std::string& type,
    const std::string& label) {
    const pid_t child = ::fork();
    if (child < 0) {
        expect(false, label + ": watchdog child should start");
        return false;
    }
    if (child == 0) {
        ::alarm(5U);
        _exit(run_rejected_session(directory, program_path, type) ? EXIT_SUCCESS : EXIT_FAILURE);
    }

    int status = 0;
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(1500);
    while (std::chrono::steady_clock::now() < deadline) {
        const pid_t waited = ::waitpid(child, &status, WNOHANG);
        if (waited == child) {
            if (WIFSIGNALED(status)) {
                expect(false, label + ": API call was terminated by the child watchdog");
                return false;
            }
            const bool rejected = WIFEXITED(status) && WEXITSTATUS(status) == EXIT_SUCCESS;
            expect(rejected, label + ": APPEND FROM should return a structured error promptly");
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
    expect(false, label + ": APPEND FROM blocked on an unpaired FIFO");
    return false;
}

std::vector<std::uint8_t> read_file_bytes(const fs::path& path) {
    std::ifstream input(path, std::ios::binary);
    expect(input.good(), "test file should be readable: " + path.string());
    const std::string bytes{
        std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>()};
    return {bytes.begin(), bytes.end()};
}

void test_nonregular_append_sources_are_rejected_promptly_and_without_mutation() {
    const fs::path directory = unique_test_directory();
    std::error_code error;
    fs::create_directories(directory, error);
    expect(!error, "FIFO-test directory should be created");

    const fs::path destination_path = directory / "destination.dbf";
    const fs::path fifo_path = directory / "unpaired.fifo";
    const fs::path fifo_symlink_path = directory / "unpaired-link.txt";
    write_simple_dbf(destination_path, {"ALPHA"});
    const std::vector<std::uint8_t> original_destination = read_file_bytes(destination_path);
    expect(::mkfifo(fifo_path.c_str(), 0600) == 0, "test FIFO should be created");
    fs::create_symlink(fifo_path.filename(), fifo_symlink_path, error);
    expect(!error, "symlink-to-FIFO control should be created");

    struct FormatCase {
        std::string name;
        std::string type_clause;
        std::string diagnostic_type;
    };
    const std::vector<FormatCase> formats{
        {"SDF", "SDF", "SDF"},
        {"JSON", "JSON", "JSON"},
        {"CSV", "CSV", "DELIMITED"},
        {"DELIMITED", "DELIMITED", "DELIMITED"},
        {"TAB", "TAB", "DELIMITED"},
        {"DIF", "DIF", "DIF"},
        {"SYLK", "SYLK", "SYLK"},
        {"XLS", "XLS", "XLS"},
    };

    for (const FormatCase& format : formats) {
        for (const auto& [source_name, source_path] : std::vector<std::pair<std::string, fs::path>>{
                 {"direct FIFO", fifo_path},
                 {"symlink-to-FIFO", fifo_symlink_path}}) {
            const fs::path program_path = directory / (format.name + "_" + source_name + ".prg");
            run_append_program(program_path, destination_path, source_path, format.type_clause);
            const std::string label = format.name + " " + source_name;
            if (completes_promptly_as_rejection(
                    directory, program_path, format.diagnostic_type, label)) {
                expect(read_file_bytes(destination_path) == original_destination,
                       label + ": rejected source must leave destination bytes unchanged");
                const auto table = copperfin::vfp::parse_dbf_table_from_file(
                    destination_path.string(), 10U);
                expect(table.ok && table.table.records.size() == 1U &&
                           table.table.records[0].values[0].display_value == "ALPHA",
                       label + ": rejected source must preserve the destination record");
            }
        }
    }

    fs::remove_all(directory, error);
    expect(!error, "FIFO-test directory and links should be cleaned up");
}

#endif

}  // namespace

int main() {
    test_regular_sdf_source_remains_accepted();
#if !defined(_WIN32)
    test_nonregular_append_sources_are_rejected_promptly_and_without_mutation();
#endif

    if (copperfin::test_support::test_failures() != 0) {
        return EXIT_FAILURE;
    }
    std::cout << "All tests passed.\n";
    return EXIT_SUCCESS;
}
