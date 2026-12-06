// Copyright © 2026 Richard M. Hamilton.
// SPDX-License-Identifier: GPL-3.0-only
// Additional permission: Copperfin Application, Runtime, and Toolchain Exception 1.0; see LICENSE.

#include "copperfin/platform/bounded_process.h"
#include "copperfin/platform/environment.h"
#include "copperfin/platform/path.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cerrno>
#include <cstdio>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <fcntl.h>
#include <io.h>
#else
#include <fcntl.h>
#if defined(__linux__)
#include <linux/filter.h>
#include <linux/seccomp.h>
#include <stddef.h>
#include <sys/prctl.h>
#include <sys/syscall.h>
#endif
#include <sys/resource.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

namespace {

int failures = 0;

unsigned long current_process_id() {
#if defined(_WIN32)
    return static_cast<unsigned long>(::GetCurrentProcessId());
#else
    return static_cast<unsigned long>(::getpid());
#endif
}

void expect(const bool condition, const std::string& message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        ++failures;
    }
}

void write_marker(const std::filesystem::path& path, const std::string& value) {
    std::ofstream output(path, std::ios::binary | std::ios::trunc);
    output << value;
}

void configure_binary_standard_streams() {
#if defined(_WIN32)
    (void)::_setmode(::_fileno(stdin), _O_BINARY);
    (void)::_setmode(::_fileno(stdout), _O_BINARY);
    (void)::_setmode(::_fileno(stderr), _O_BINARY);
#endif
}

#if defined(_WIN32)

std::wstring quote_argument(const std::wstring& value) {
    std::wstring result(1U, L'"');
    std::size_t backslashes = 0U;
    for (const wchar_t character : value) {
        if (character == L'\\') {
            ++backslashes;
            continue;
        }
        if (character == L'"') {
            result.append(backslashes * 2U + 1U, L'\\');
            result.push_back(L'"');
            backslashes = 0U;
            continue;
        }
        result.append(backslashes, L'\\');
        backslashes = 0U;
        result.push_back(character);
    }
    result.append(backslashes * 2U, L'\\');
    result.push_back(L'"');
    return result;
}

bool spawn_grandchild(
    const std::filesystem::path& executable,
    const std::filesystem::path& marker) {
    std::wstring command = quote_argument(executable.wstring()) + L" --grandchild " +
        quote_argument(marker.wstring());
    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION process{};
    const BOOL started = ::CreateProcessW(
        executable.c_str(), command.data(), nullptr, nullptr, FALSE,
        CREATE_NO_WINDOW, nullptr, nullptr, &startup, &process);
    if (started == FALSE) {
        return false;
    }
    (void)::CloseHandle(process.hThread);
    (void)::CloseHandle(process.hProcess);
    return true;
}

#else

bool spawn_grandchild(
    const std::filesystem::path& executable,
    const std::filesystem::path& marker) {
    const pid_t child = ::fork();
    if (child == 0) {
        const std::string executable_bytes = executable.string();
        const std::string marker_bytes = marker.string();
        const char* arguments[]{
            executable_bytes.c_str(), "--grandchild", marker_bytes.c_str(), nullptr};
        ::execv(executable_bytes.c_str(), const_cast<char* const*>(arguments));
        _exit(127);
    }
    return child > 0;
}

#endif

int run_helper(
    const std::filesystem::path& executable,
    const std::vector<std::string>& arguments) {
    if (arguments.empty()) {
        return 90;
    }
    if (arguments[0] == "--exit" && arguments.size() == 2U) {
        return std::stoi(arguments[1]);
    }
#if !defined(_WIN32)
    if (arguments[0] == "--fd-closed" && arguments.size() == 3U) {
        for (std::size_t index = 1U; index < arguments.size(); ++index) {
            const int descriptor = std::stoi(arguments[index]);
            errno = 0;
            if (::fcntl(descriptor, F_GETFD, 0) != -1 || errno != EBADF) {
                return static_cast<int>(80U + index);
            }
        }
        return 0;
    }
    if (arguments[0] == "--closed-stdio-launch" && arguments.size() == 3U) {
        for (const int descriptor : {STDIN_FILENO, STDOUT_FILENO, STDERR_FILENO}) {
            if (::close(descriptor) != 0) {
                return 84;
            }
        }
        const auto launched = copperfin::platform::run_bounded_process({
            .executable_path = arguments[1],
            .arguments = {"--exit", "127"},
            .working_directory = arguments[2],
            .environment = {},
            .timeout_ms = 2000U,
            .poll_interval_ms = 5U,
            .cancellation_requested = {}});
        return launched.completed() && launched.started && launched.exit_code == 127 &&
                launched.process_tree_closed
            ? 0
            : 85;
    }
#endif
    if (arguments[0] == "--record" && arguments.size() == 3U) {
        const auto explicit_value =
            copperfin::platform::read_environment_variable("COPPERFIN_TEST_VALUE");
        const auto ambient_path = copperfin::platform::read_environment_variable("PATH");
        write_marker(
            copperfin::platform::path_from_utf8_string(arguments[1]),
            copperfin::platform::path_to_utf8_string(std::filesystem::current_path()) +
                "|" + arguments[2] + "|" + explicit_value.value_or("missing") +
                "|" + (ambient_path.has_value() ? "ambient" : "isolated"));
        return 0;
    }
    if (arguments[0] == "--sleep" && arguments.size() == 2U) {
        std::this_thread::sleep_for(std::chrono::milliseconds(std::stoi(arguments[1])));
        return 0;
    }
    if (arguments[0] == "--emit" && arguments.size() == 1U) {
        configure_binary_standard_streams();
        const std::string stdout_bytes{"out\0\xFF\n", 6U};
        const std::string stderr_bytes{"err\r\n", 5U};
        std::cout.write(stdout_bytes.data(), static_cast<std::streamsize>(stdout_bytes.size()));
        std::cerr.write(stderr_bytes.data(), static_cast<std::streamsize>(stderr_bytes.size()));
        return 0;
    }
    if (arguments[0] == "--echo-input" && arguments.size() == 1U) {
        configure_binary_standard_streams();
        const std::string input{
            std::istreambuf_iterator<char>(std::cin),
            std::istreambuf_iterator<char>()};
        std::cout.write(input.data(), static_cast<std::streamsize>(input.size()));
        return 0;
    }
    if (arguments[0] == "--duplex" && arguments.size() == 2U) {
        configure_binary_standard_streams();
        const std::size_t count = static_cast<std::size_t>(std::stoul(arguments[1]));
        const std::string stdout_block(4096U, 'O');
        const std::string stderr_block(4096U, 'E');
        std::size_t emitted = 0U;
        while (emitted < count) {
            const std::size_t next = std::min(stdout_block.size(), count - emitted);
            std::cout.write(stdout_block.data(), static_cast<std::streamsize>(next));
            std::cout.flush();
            std::cerr.write(stderr_block.data(), static_cast<std::streamsize>(next));
            std::cerr.flush();
            emitted += next;
        }
        const std::string input{
            std::istreambuf_iterator<char>(std::cin),
            std::istreambuf_iterator<char>()};
        std::cout.write(input.data(), static_cast<std::streamsize>(input.size()));
        return 0;
    }
    if (arguments[0] == "--flood" && arguments.size() == 3U) {
        configure_binary_standard_streams();
        std::ostream& output = arguments[1] == "stdout" ? std::cout : std::cerr;
        const std::size_t count = static_cast<std::size_t>(std::stoul(arguments[2]));
        const std::string block(8192U, arguments[1] == "stdout" ? 'O' : 'E');
        std::size_t written = 0U;
        while (written < count) {
            const std::size_t next = std::min(block.size(), count - written);
            output.write(block.data(), static_cast<std::streamsize>(next));
            output.flush();
            written += next;
        }
        return 0;
    }
    if (arguments[0] == "--flood-both" && arguments.size() == 2U) {
        configure_binary_standard_streams();
        const std::size_t count = static_cast<std::size_t>(std::stoul(arguments[1]));
        const std::string stdout_block(4096U, 'O');
        const std::string stderr_block(4096U, 'E');
        std::size_t written = 0U;
        while (written < count) {
            const std::size_t next = std::min(stdout_block.size(), count - written);
            std::cout.write(stdout_block.data(), static_cast<std::streamsize>(next));
            std::cout.flush();
            std::cerr.write(stderr_block.data(), static_cast<std::streamsize>(next));
            std::cerr.flush();
            written += next;
        }
        return 0;
    }
    if (arguments[0] == "--emit-sleep" &&
        (arguments.size() == 2U || arguments.size() == 3U)) {
        configure_binary_standard_streams();
        std::cout << "before-wait" << std::flush;
        std::cerr << "diagnostic" << std::flush;
        if (arguments.size() == 3U) {
            write_marker(
                copperfin::platform::path_from_utf8_string(arguments[2]), "flushed");
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(std::stoi(arguments[1])));
        return 0;
    }
    if (arguments[0] == "--grandchild" && arguments.size() == 2U) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1200));
        write_marker(copperfin::platform::path_from_utf8_string(arguments[1]), "orphaned");
        return 0;
    }
    if (arguments[0] == "--tree" && arguments.size() == 2U) {
        if (!spawn_grandchild(
                executable,
                copperfin::platform::path_from_utf8_string(arguments[1]))) {
            return 91;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1200));
        return 0;
    }
    if (arguments[0] == "--tree-exit" && arguments.size() == 2U) {
        return spawn_grandchild(
            executable,
            copperfin::platform::path_from_utf8_string(arguments[1])) ? 0 : 91;
    }
    return 92;
}

#if !defined(_WIN32)
void test_posix_inherited_descriptor_closure(
    const std::string& executable_path,
    const std::string& working_directory) {
    struct rlimit original_limit {};
    if (::getrlimit(RLIMIT_NOFILE, &original_limit) != 0) {
        expect(false, "#7302: getrlimit should report the POSIX descriptor limit");
        return;
    }
    const int minimum_descriptor =
        original_limit.rlim_cur == RLIM_INFINITY || original_limit.rlim_cur > 128U
        ? 128
        : original_limit.rlim_cur > 64U
            ? 64
            : 3;
    const int inherited_source = ::open("/dev/null", O_RDONLY);
    if (inherited_source < 0) {
        expect(false, "#7302: open should create the inheritable descriptor fixture");
        return;
    }
    const int inherited_descriptor = ::fcntl(
        inherited_source, F_DUPFD, minimum_descriptor);
    const int inherited_error = errno;
    (void)::close(inherited_source);
    if (inherited_descriptor < 0) {
        errno = inherited_error;
        expect(false, "#7302: F_DUPFD should create a high inheritable descriptor");
        return;
    }
    const int cloexec_source = ::open("/dev/null", O_RDONLY);
    if (cloexec_source < 0) {
        (void)::close(inherited_descriptor);
        expect(false, "#7302: open should create the close-on-exec fixture");
        return;
    }
    const int cloexec_descriptor = ::fcntl(
        cloexec_source, F_DUPFD_CLOEXEC, minimum_descriptor);
    const int cloexec_error = errno;
    (void)::close(cloexec_source);
    if (cloexec_descriptor < 0) {
        errno = cloexec_error;
        (void)::close(inherited_descriptor);
        expect(false, "#7302: F_DUPFD_CLOEXEC should create its control descriptor");
        return;
    }
    const int inherited_flags = ::fcntl(inherited_descriptor, F_GETFD, 0);
    const int cloexec_flags = ::fcntl(cloexec_descriptor, F_GETFD, 0);
    if (inherited_flags == -1 || cloexec_flags == -1 ||
        ::fcntl(inherited_descriptor, F_SETFD, inherited_flags & ~FD_CLOEXEC) == -1 ||
        ::fcntl(cloexec_descriptor, F_SETFD, cloexec_flags | FD_CLOEXEC) == -1) {
        (void)::close(inherited_descriptor);
        (void)::close(cloexec_descriptor);
        expect(false, "#7302: the descriptor fixture flags should be set explicitly");
        return;
    }
    const int expected_inherited_flags =
        ::fcntl(inherited_descriptor, F_GETFD, 0);
    const int expected_cloexec_flags = ::fcntl(cloexec_descriptor, F_GETFD, 0);

    bool lowered_limit = false;
    struct rlimit restricted_limit = original_limit;
    if (inherited_descriptor >= 64 && cloexec_descriptor >= 64 &&
        (original_limit.rlim_cur == RLIM_INFINITY || original_limit.rlim_cur > 64U)) {
        restricted_limit.rlim_cur = 64U;
        lowered_limit = ::setrlimit(RLIMIT_NOFILE, &restricted_limit) == 0;
        expect(lowered_limit,
               "#7302: the high-descriptor probe should lower its soft limit successfully");
    } else {
        std::cerr << "SKIP: #7302 high descriptor beyond lowered RLIMIT_NOFILE is unavailable\n";
    }

    const auto result = copperfin::platform::run_bounded_process({
        .executable_path = executable_path,
        .arguments = {"--fd-closed", std::to_string(inherited_descriptor),
                      std::to_string(cloexec_descriptor)},
        .working_directory = working_directory,
        .environment = {},
        .timeout_ms = 2000U,
        .poll_interval_ms = 5U,
        .cancellation_requested = {}});
    if (lowered_limit) {
        expect(::setrlimit(RLIMIT_NOFILE, &original_limit) == 0,
               "#7302: the original soft descriptor limit should be restored");
    }
    expect(result.completed() && result.started && result.exit_code == 0 &&
               result.process_tree_closed,
           "#7302: exec must close inheritable and FD_CLOEXEC descriptors, including those above lowered RLIMIT_NOFILE");
    expect(::fcntl(inherited_descriptor, F_GETFD, 0) == expected_inherited_flags &&
               ::fcntl(cloexec_descriptor, F_GETFD, 0) == expected_cloexec_flags,
           "#7302: child descriptor closure must not change parent descriptor flags");
    (void)::close(inherited_descriptor);
    (void)::close(cloexec_descriptor);
}

void test_posix_launch_with_closed_standard_descriptors(
    const std::string& executable_path,
    const std::string& working_directory) {
    const pid_t process = ::fork();
    if (process == 0) {
        ::execl(executable_path.c_str(), executable_path.c_str(),
                "--closed-stdio-launch", executable_path.c_str(),
                working_directory.c_str(), static_cast<char*>(nullptr));
        _exit(86);
    }
    if (process < 0) {
        expect(false, "#7302: fork should create the closed-standard-stream harness");
        return;
    }
    int status = 0;
    pid_t waited = -1;
    do {
        waited = ::waitpid(process, &status, 0);
    } while (waited < 0 && errno == EINTR);
    expect(waited == process && WIFEXITED(status) && WEXITSTATUS(status) == 0,
           "#7302: bounded launch should work when its caller has stdin, stdout, and stderr closed");
}

#if defined(__linux__) && defined(SYS_close_range) && defined(SYS_getdents64)
bool install_procfs_fallback_filter(const bool fail_enumeration) noexcept {
    sock_filter filter[] = {
        BPF_STMT(BPF_LD | BPF_W | BPF_ABS,
                 static_cast<unsigned int>(offsetof(struct seccomp_data, nr))),
        BPF_JUMP(BPF_JMP | BPF_JEQ | BPF_K, SYS_close_range, 0U, 1U),
        BPF_STMT(BPF_RET | BPF_K,
                 SECCOMP_RET_ERRNO | static_cast<unsigned int>(ENOSYS)),
        BPF_JUMP(BPF_JMP | BPF_JEQ | BPF_K, SYS_getdents64, 0U, 1U),
        BPF_STMT(BPF_RET | BPF_K,
                 SECCOMP_RET_ERRNO |
                     static_cast<unsigned int>(fail_enumeration ? EIO : ENOSYS)),
        BPF_STMT(BPF_RET | BPF_K, SECCOMP_RET_ALLOW),
    };
    filter[3].jt = fail_enumeration ? 0U : 1U;
    const sock_fprog program{
        .len = static_cast<unsigned short>(std::size(filter)),
        .filter = const_cast<sock_filter*>(filter)};
    return ::prctl(PR_SET_NO_NEW_PRIVS, 1, 0, 0, 0) == 0 &&
        ::prctl(PR_SET_SECCOMP, SECCOMP_MODE_FILTER, &program) == 0;
}

int run_procfs_fallback_probe(
    const std::vector<std::string>& arguments) {
    if (arguments.size() != 5U ||
        (arguments[1] != "success" && arguments[1] != "enumeration-error")) {
        return 86;
    }
    const bool fail_enumeration = arguments[1] == "enumeration-error";
    if (!install_procfs_fallback_filter(fail_enumeration)) {
        return 87;
    }
    const int procfs_directory = ::open(
        "/proc/self/fd", O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    if (procfs_directory < 0) {
        return 90;
    }
    std::array<char, 128U> procfs_probe_buffer{};
    errno = 0;
    const long procfs_probe = ::syscall(
        SYS_getdents64, procfs_directory, procfs_probe_buffer.data(),
        procfs_probe_buffer.size());
    const int procfs_probe_error = errno;
    (void)::close(procfs_directory);
    if ((fail_enumeration &&
         (procfs_probe != -1 || procfs_probe_error != EIO)) ||
        (!fail_enumeration && procfs_probe < 0)) {
        std::cerr << "#7302 seccomp getdents64 probe returned " << procfs_probe
                  << " errno=" << procfs_probe_error << '\n';
        return 91;
    }
    const auto result = copperfin::platform::run_bounded_process({
        .executable_path = arguments[2],
        .arguments = {"--fd-closed", arguments[4], arguments[4]},
        .working_directory = arguments[3],
        .environment = {},
        .timeout_ms = 2000U,
        .poll_interval_ms = 5U,
        .cancellation_requested = {}});
    if (fail_enumeration) {
        const bool expected =
            result.status == copperfin::platform::BoundedProcessStatus::launch_failed &&
                !result.started && result.native_error == EIO && result.process_tree_closed
            ;
        if (!expected) {
            std::cerr << "#7302 procfs enumeration failure result: status="
                      << static_cast<int>(result.status) << " started=" << result.started
                      << " native_error=" << result.native_error
                      << " process_tree_closed=" << result.process_tree_closed << '\n';
        }
        return expected ? 0 : 88;
    }
    const bool expected = result.completed() && result.started && result.exit_code == 0 &&
            result.process_tree_closed
        ;
    if (!expected) {
        std::cerr << "#7302 procfs fallback execution result: status="
                  << static_cast<int>(result.status) << " started=" << result.started
                  << " exit_code=" << result.exit_code
                  << " native_error=" << result.native_error
                  << " process_tree_closed=" << result.process_tree_closed << '\n';
    }
    return expected ? 0 : 89;
}

void test_linux_procfs_descriptor_fallback(
    const std::string& executable_path,
    const std::string& working_directory) {
    const int inherited = ::open("/dev/null", O_RDONLY);
    if (inherited < 0) {
        expect(false, "#7302: open should create the procfs fallback descriptor");
        return;
    }
    const auto run_probe = [&](const char* mode) {
        const pid_t child = ::fork();
        if (child == 0) {
            ::execl(executable_path.c_str(), executable_path.c_str(),
                    "--procfs-fallback", mode, executable_path.c_str(),
                    working_directory.c_str(), std::to_string(inherited).c_str(),
                    static_cast<char*>(nullptr));
            _exit(90);
        }
        if (child < 0) {
            expect(false, "#7302: fork should create the procfs fallback harness");
            return false;
        }
        int status = 0;
        pid_t waited = -1;
        do {
            waited = ::waitpid(child, &status, 0);
        } while (waited < 0 && errno == EINTR);
        const bool passed = waited == child && WIFEXITED(status) && WEXITSTATUS(status) == 0;
        if (!passed) {
            std::cerr << "#7302 procfs probe " << mode << " child_status="
                      << (WIFEXITED(status) ? WEXITSTATUS(status) : -1)
                      << " signal=" << (WIFSIGNALED(status) ? WTERMSIG(status) : 0)
                      << '\n';
        }
        return passed;
    };
    expect(run_probe("success"),
           "#7302: ENOSYS from close_range should exercise procfs fallback isolation and execution");
    expect(run_probe("enumeration-error"),
           "#7302: procfs enumeration failure should fail closed and report its native error");
    (void)::close(inherited);
}
#endif
#endif

int run_tests(const std::filesystem::path& executable) {
    namespace fs = std::filesystem;
    const fs::path root = fs::temp_directory_path() /
        copperfin::platform::path_from_utf8_string(
            std::string{"copperfin-bounded-process-"} + "\xC3\xA9" + "-" +
                std::to_string(current_process_id()));
    std::error_code error;
    fs::remove_all(root, error);
    error.clear();
    fs::create_directories(root, error);
    expect(!error, "#4700: bounded-process fixture root should be created");

    const std::string executable_path =
        copperfin::platform::path_to_utf8_string(fs::absolute(executable));
    const std::string root_path = copperfin::platform::path_to_utf8_string(root);
    const std::string explicit_environment_value =
        std::string{"explic"} + "\xC3\xAD" + "t";

    const auto exited = copperfin::platform::run_bounded_process({
        .executable_path = executable_path,
        .arguments = {"--exit", "37"},
        .working_directory = root_path,
        .environment = {},
        .timeout_ms = 2000U,
        .poll_interval_ms = 5U,
        .cancellation_requested = {}});
    expect(exited.completed() && exited.started && exited.exit_code == 37,
           "#4700: direct invocation should preserve the candidate exit code");
#if defined(_WIN32)
    expect(exited.peak_memory_available && exited.peak_memory_kib > 0U,
           "#4700: a Windows owned job should report peak resident memory");
#else
    expect(!exited.peak_memory_available && exited.peak_memory_kib == 0U,
           "#4700: POSIX must not expose fork-seeded wait4 memory as child memory");
#endif
    expect(exited.process_tree_closed && exited.error_code == "polyglot.process.exited",
           "#4700: normal completion should close the owned process tree");
    expect(exited.standard_output.empty() && exited.standard_error.empty(),
           "#4700: a silent candidate should capture empty output streams");
    const auto deliberate_127 = copperfin::platform::run_bounded_process({
        .executable_path = executable_path,
        .arguments = {"--exit", "127"},
        .working_directory = root_path,
        .environment = {},
        .timeout_ms = 2000U,
        .poll_interval_ms = 5U,
        .cancellation_requested = {}});
    expect(deliberate_127.completed() && deliberate_127.started &&
               deliberate_127.exit_code == 127 && deliberate_127.process_tree_closed,
           "#7302: a successfully exec'd child that deliberately exits 127 must remain distinguishable from exec failure");
#if !defined(_WIN32)
    test_posix_inherited_descriptor_closure(executable_path, root_path);
    test_posix_launch_with_closed_standard_descriptors(executable_path, root_path);
#if defined(__linux__) && defined(SYS_close_range) && defined(SYS_getdents64)
    test_linux_procfs_descriptor_fallback(executable_path, root_path);
#endif

    const fs::path invalid_executable_path = root / "invalid-executable";
    write_marker(invalid_executable_path, "not an executable image\n");
    fs::permissions(
        invalid_executable_path,
        fs::perms::owner_read | fs::perms::owner_exec,
        fs::perm_options::replace,
        error);
    const auto failed_exec = copperfin::platform::run_bounded_process({
        .executable_path = copperfin::platform::path_to_utf8_string(invalid_executable_path),
        .arguments = {},
        .working_directory = root_path,
        .environment = {},
        .timeout_ms = 2000U,
        .poll_interval_ms = 5U,
        .cancellation_requested = {}});
    expect(!error && failed_exec.status == copperfin::platform::BoundedProcessStatus::launch_failed &&
               !failed_exec.started && failed_exec.native_error == ENOEXEC &&
               failed_exec.process_tree_closed,
           "#7302: the launch-error pipe must still report a failed exec after descriptor closure");
#endif

    const auto emitted = copperfin::platform::run_bounded_process({
        .executable_path = executable_path,
        .arguments = {"--emit"},
        .working_directory = root_path,
        .environment = {},
        .timeout_ms = 2000U,
        .poll_interval_ms = 5U,
        .stdout_limit_bytes = 1024U,
        .stderr_limit_bytes = 1024U,
        .cancellation_requested = {}});
    expect(emitted.completed() && emitted.exit_code == 0,
           "#4700: exact-byte output helper should complete");
    expect(emitted.standard_output == std::string{"out\0\xFF\n", 6U},
           "#4700: stdout capture should preserve NUL, high-byte, and newline bytes");
    expect(emitted.standard_error == std::string{"err\r\n", 5U},
           "#4700: stderr capture should preserve exact CRLF bytes separately");

    const std::string binary_input{"in\0\xFE\r\n", 6U};
    const auto echoed = copperfin::platform::run_bounded_process({
        .executable_path = executable_path,
        .arguments = {"--echo-input"},
        .working_directory = root_path,
        .environment = {},
        .standard_input = binary_input,
        .timeout_ms = 2000U,
        .poll_interval_ms = 5U,
        .stdin_limit_bytes = 1024U,
        .stdout_limit_bytes = 1024U,
        .stderr_limit_bytes = 1024U,
        .cancellation_requested = {}});
    expect(echoed.completed() && echoed.exit_code == 0 &&
               echoed.standard_output == binary_input && echoed.standard_error.empty(),
           "#4700: stdin transport should preserve NUL, high-byte, CR, and LF bytes exactly");

    constexpr std::uint32_t duplex_bytes = 256U * 1024U;
    const std::string duplex_input(duplex_bytes, 'I');
    const auto duplex = copperfin::platform::run_bounded_process({
        .executable_path = executable_path,
        .arguments = {"--duplex", std::to_string(duplex_bytes)},
        .working_directory = root_path,
        .environment = {},
        .standard_input = duplex_input,
        .timeout_ms = 5000U,
        .poll_interval_ms = 5U,
        .stdin_limit_bytes = duplex_bytes,
        .stdout_limit_bytes = duplex_bytes * 2U,
        .stderr_limit_bytes = duplex_bytes,
        .cancellation_requested = {}});
    expect(duplex.completed() && duplex.exit_code == 0,
           "#4700: simultaneous stdin/stdout/stderr saturation should not deadlock");
    expect(duplex.standard_output ==
               std::string(duplex_bytes, 'O') + duplex_input &&
               duplex.standard_error == std::string(duplex_bytes, 'E'),
           "#4700: three-pipe saturation should preserve every admitted byte");

    const std::string rejected_input(1024U * 1024U, 'R');
    const auto input_closed = copperfin::platform::run_bounded_process({
        .executable_path = executable_path,
        .arguments = {"--exit", "0"},
        .working_directory = root_path,
        .environment = {},
        .standard_input = rejected_input,
        .timeout_ms = 2000U,
        .poll_interval_ms = 5U,
        .stdin_limit_bytes = static_cast<std::uint32_t>(rejected_input.size()),
        .cancellation_requested = {}});
    expect(input_closed.status == copperfin::platform::BoundedProcessStatus::launch_failed &&
               input_closed.started && input_closed.process_tree_closed &&
               input_closed.error_code == "polyglot.process.input_write_failed",
           "#4700: a child that closes stdin before consuming the request should fail closed");

    constexpr std::uint32_t saturation_bytes = 256U * 1024U;
    const auto saturated = copperfin::platform::run_bounded_process({
        .executable_path = executable_path,
        .arguments = {"--flood-both", std::to_string(saturation_bytes)},
        .working_directory = root_path,
        .environment = {},
        .timeout_ms = 5000U,
        .poll_interval_ms = 5U,
        .stdout_limit_bytes = saturation_bytes,
        .stderr_limit_bytes = saturation_bytes,
        .cancellation_requested = {}});
    expect(saturated.completed() && saturated.exit_code == 0,
           "#4700: concurrent stdout/stderr pipe saturation should not deadlock");
    expect(saturated.standard_output == std::string(saturation_bytes, 'O') &&
               saturated.standard_error == std::string(saturation_bytes, 'E'),
           "#4700: saturation capture should retain both streams exactly to their limits");

    const auto stdout_overflow = copperfin::platform::run_bounded_process({
        .executable_path = executable_path,
        .arguments = {"--flood", "stdout", "65536"},
        .working_directory = root_path,
        .environment = {},
        .timeout_ms = 5000U,
        .poll_interval_ms = 5U,
        .stdout_limit_bytes = 4096U,
        .stderr_limit_bytes = 4096U,
        .cancellation_requested = {}});
    expect(
        stdout_overflow.status ==
                copperfin::platform::BoundedProcessStatus::output_limit_exceeded &&
            stdout_overflow.error_code == "polyglot.process.stdout_limit_exceeded" &&
            stdout_overflow.standard_output == std::string(4096U, 'O') &&
            stdout_overflow.process_tree_closed,
        "#4700: stdout overflow should retain only the admitted prefix and close the tree");
    expect(
        std::string{copperfin::platform::bounded_process_status_name(
            stdout_overflow.status)} == "output-limit-exceeded",
        "#4700: output-limit status text should remain invariant");

    const auto stderr_overflow = copperfin::platform::run_bounded_process({
        .executable_path = executable_path,
        .arguments = {"--flood", "stderr", "65536"},
        .working_directory = root_path,
        .environment = {},
        .timeout_ms = 5000U,
        .poll_interval_ms = 5U,
        .stdout_limit_bytes = 4096U,
        .stderr_limit_bytes = 4096U,
        .cancellation_requested = {}});
    expect(
        stderr_overflow.status ==
                copperfin::platform::BoundedProcessStatus::output_limit_exceeded &&
            stderr_overflow.error_code == "polyglot.process.stderr_limit_exceeded" &&
            stderr_overflow.standard_error == std::string(4096U, 'E') &&
            stderr_overflow.process_tree_closed,
        "#4700: stderr overflow should retain only the admitted prefix and close the tree");

    const fs::path record_path = root / "record.txt";
    const auto recorded = copperfin::platform::run_bounded_process({
        .executable_path = executable_path,
        .arguments = {
            "--record", copperfin::platform::path_to_utf8_string(record_path),
            "space value & no shell"},
        .working_directory = root_path,
        .environment = {{
            .name = "COPPERFIN_TEST_VALUE",
            .value = explicit_environment_value}},
        .timeout_ms = 2000U,
        .poll_interval_ms = 5U,
        .cancellation_requested = {}});
    std::ifstream record(record_path, std::ios::binary);
    const std::string record_text{
        std::istreambuf_iterator<char>(record), std::istreambuf_iterator<char>()};
    const std::string expected_record_suffix =
        "|space value & no shell|" + explicit_environment_value + "|isolated";
    const bool record_suffix_matches =
        record_text.size() >= expected_record_suffix.size() &&
        record_text.compare(
            record_text.size() - expected_record_suffix.size(),
            expected_record_suffix.size(), expected_record_suffix) == 0;
    std::error_code equivalent_error;
    bool working_directory_matches = false;
    if (record_suffix_matches) {
        const std::string recorded_working_directory = record_text.substr(
            0, record_text.size() - expected_record_suffix.size());
        working_directory_matches = fs::equivalent(
            copperfin::platform::path_from_utf8_string(
                recorded_working_directory),
            root, equivalent_error);
    }
    expect(recorded.completed() && recorded.exit_code == 0,
           "#4700: direct invocation should complete in the requested directory");
    expect(
        record_suffix_matches && !equivalent_error && working_directory_matches,
        "#4700: argv, working directory, and explicit environment should survive without shell parsing or ambient PATH inheritance");

    const fs::path output_flushed_marker = root / "output-flushed.txt";
    const auto cancelled = copperfin::platform::run_bounded_process({
        .executable_path = executable_path,
        .arguments = {
            "--emit-sleep", "2000",
            copperfin::platform::path_to_utf8_string(output_flushed_marker)},
        .working_directory = root_path,
        .environment = {},
        .timeout_ms = 3000U,
        .poll_interval_ms = 10U,
        .cancellation_requested = [&output_flushed_marker]() {
            std::error_code marker_error;
            return fs::exists(output_flushed_marker, marker_error) && !marker_error;
        }});
    expect(cancelled.status == copperfin::platform::BoundedProcessStatus::cancelled &&
               cancelled.started && cancelled.process_tree_closed,
           "#4700: live cancellation should stop the owned process tree");
    expect(cancelled.elapsed_ms < 1000U,
           "#4700: cancellation should not wait for the candidate sleep to finish");
    expect(cancelled.standard_output == "before-wait" &&
               cancelled.standard_error == "diagnostic",
           "#4700: cancellation should retain exact bytes captured before tree shutdown");

    const auto output_timed_out = copperfin::platform::run_bounded_process({
        .executable_path = executable_path,
        .arguments = {"--emit-sleep", "2000"},
        .working_directory = root_path,
        .environment = {},
        .timeout_ms = 100U,
        .poll_interval_ms = 5U,
        .stdout_limit_bytes = 1024U,
        .stderr_limit_bytes = 1024U,
        .cancellation_requested = {}});
    expect(
        output_timed_out.status == copperfin::platform::BoundedProcessStatus::timed_out &&
            output_timed_out.process_tree_closed &&
            output_timed_out.standard_output == "before-wait" &&
            output_timed_out.standard_error == "diagnostic",
        "#4700: timeout should retain bounded bytes emitted before tree shutdown");

    const auto input_timed_out = copperfin::platform::run_bounded_process({
        .executable_path = executable_path,
        .arguments = {"--sleep", "2000"},
        .working_directory = root_path,
        .environment = {},
        .standard_input = rejected_input,
        .timeout_ms = 100U,
        .poll_interval_ms = 5U,
        .stdin_limit_bytes = static_cast<std::uint32_t>(rejected_input.size()),
        .cancellation_requested = {}});
    expect(input_timed_out.status == copperfin::platform::BoundedProcessStatus::timed_out &&
               input_timed_out.process_tree_closed && input_timed_out.elapsed_ms < 1000U,
           "#4700: timeout should stop a writer blocked by a child that does not read stdin");

    std::atomic_int input_cancellation_polls{0};
    const auto input_cancelled = copperfin::platform::run_bounded_process({
        .executable_path = executable_path,
        .arguments = {"--sleep", "2000"},
        .working_directory = root_path,
        .environment = {},
        .standard_input = rejected_input,
        .timeout_ms = 3000U,
        .poll_interval_ms = 5U,
        .stdin_limit_bytes = static_cast<std::uint32_t>(rejected_input.size()),
        .cancellation_requested = [&input_cancellation_polls]() {
            return input_cancellation_polls.fetch_add(1) >= 2;
        }});
    expect(input_cancelled.status == copperfin::platform::BoundedProcessStatus::cancelled &&
               input_cancelled.process_tree_closed && input_cancelled.elapsed_ms < 1000U,
           "#4700: cancellation should stop a writer blocked by unread child stdin");

    std::atomic_int throwing_cancellation_polls{0};
    const auto callback_failed = copperfin::platform::run_bounded_process({
        .executable_path = executable_path,
        .arguments = {"--sleep", "2000"},
        .working_directory = root_path,
        .environment = {},
        .timeout_ms = 3000U,
        .poll_interval_ms = 10U,
        .cancellation_requested = [&throwing_cancellation_polls]() {
            if (throwing_cancellation_polls.fetch_add(1) >= 2) {
                throw std::runtime_error("synthetic cancellation callback failure");
            }
            return false;
        }});
    expect(
        callback_failed.status ==
                copperfin::platform::BoundedProcessStatus::cancelled &&
            callback_failed.started && callback_failed.process_tree_closed,
        "#4700: a failing cancellation callback should fail closed and stop the owned process tree");

    const fs::path orphan_marker = root / "orphan.txt";
    const auto timed_out = copperfin::platform::run_bounded_process({
        .executable_path = executable_path,
        .arguments = {"--tree", copperfin::platform::path_to_utf8_string(orphan_marker)},
        .working_directory = root_path,
        .environment = {},
        .timeout_ms = 100U,
        .poll_interval_ms = 5U,
        .cancellation_requested = {}});
    expect(timed_out.status == copperfin::platform::BoundedProcessStatus::timed_out &&
               timed_out.started && timed_out.process_tree_closed,
           "#4700: timeout should stop the candidate and its descendants");
    std::this_thread::sleep_for(std::chrono::milliseconds(1300));
    expect(!fs::exists(orphan_marker),
           "#4700: a timed-out descendant must not survive to write its marker");

    const fs::path completed_orphan_marker = root / "completed-orphan.txt";
    const auto tree_exited = copperfin::platform::run_bounded_process({
        .executable_path = executable_path,
        .arguments = {
            "--tree-exit",
            copperfin::platform::path_to_utf8_string(completed_orphan_marker)},
        .working_directory = root_path,
        .environment = {},
        .timeout_ms = 1000U,
        .poll_interval_ms = 5U,
        .cancellation_requested = {}});
    expect(tree_exited.completed() && tree_exited.exit_code == 0 &&
               tree_exited.process_tree_closed,
           "#4700: normal root exit should close its remaining descendant tree");
    std::this_thread::sleep_for(std::chrono::milliseconds(1300));
    expect(!fs::exists(completed_orphan_marker),
           "#4700: a descendant must not outlive a normally completed artifact call");

    const auto pre_cancelled = copperfin::platform::run_bounded_process({
        .executable_path = executable_path,
        .arguments = {"--sleep", "10"},
        .working_directory = root_path,
        .environment = {},
        .timeout_ms = 100U,
        .poll_interval_ms = 5U,
        .cancellation_requested = []() { return true; }});
    expect(pre_cancelled.status == copperfin::platform::BoundedProcessStatus::cancelled &&
               !pre_cancelled.started,
           "#4700: pre-launch cancellation should not start the candidate");

    const auto missing = copperfin::platform::run_bounded_process({
        .executable_path = root_path + "/missing-artifact",
        .arguments = {},
        .working_directory = root_path,
        .environment = {},
        .timeout_ms = 100U,
        .poll_interval_ms = 5U,
        .cancellation_requested = {}});
    expect(missing.status == copperfin::platform::BoundedProcessStatus::launch_failed &&
               !missing.started &&
               missing.error_code == "polyglot.process.executable_unavailable",
           "#4700: a missing artifact should fail before process creation");

    const auto invalid = copperfin::platform::run_bounded_process({
        .executable_path = executable_path,
        .arguments = {},
        .working_directory = root_path,
        .environment = {},
        .timeout_ms = 0U,
        .poll_interval_ms = 1U,
        .cancellation_requested = {}});
    expect(invalid.status == copperfin::platform::BoundedProcessStatus::invalid_request &&
               !invalid.started,
           "#4700: a zero execution budget should be rejected");

    const auto zero_output_limit = copperfin::platform::run_bounded_process({
        .executable_path = executable_path,
        .arguments = {},
        .working_directory = root_path,
        .environment = {},
        .timeout_ms = 100U,
        .poll_interval_ms = 1U,
        .stdout_limit_bytes = 0U,
        .stderr_limit_bytes = 1024U,
        .cancellation_requested = {}});
    expect(
        zero_output_limit.status ==
                copperfin::platform::BoundedProcessStatus::invalid_request &&
            !zero_output_limit.started,
        "#4700: a zero output budget should reject before launch");

    const auto excessive_output_limit = copperfin::platform::run_bounded_process({
        .executable_path = executable_path,
        .arguments = {},
        .working_directory = root_path,
        .environment = {},
        .timeout_ms = 100U,
        .poll_interval_ms = 1U,
        .stdout_limit_bytes = 1024U,
        .stderr_limit_bytes = 16U * 1024U * 1024U + 1U,
        .cancellation_requested = {}});
    expect(
        excessive_output_limit.status ==
                copperfin::platform::BoundedProcessStatus::invalid_request &&
            !excessive_output_limit.started,
        "#4700: an above-hard-ceiling output budget should reject before launch");

    const auto zero_input_limit = copperfin::platform::run_bounded_process({
        .executable_path = executable_path,
        .arguments = {},
        .working_directory = root_path,
        .environment = {},
        .timeout_ms = 100U,
        .poll_interval_ms = 1U,
        .stdin_limit_bytes = 0U,
        .cancellation_requested = {}});
    expect(zero_input_limit.status ==
               copperfin::platform::BoundedProcessStatus::invalid_request &&
               !zero_input_limit.started,
           "#4700: a zero stdin budget should reject before launch");

    const auto input_above_budget = copperfin::platform::run_bounded_process({
        .executable_path = executable_path,
        .arguments = {},
        .working_directory = root_path,
        .environment = {},
        .standard_input = "too-large",
        .timeout_ms = 100U,
        .poll_interval_ms = 1U,
        .stdin_limit_bytes = 4U,
        .cancellation_requested = {}});
    expect(input_above_budget.status ==
               copperfin::platform::BoundedProcessStatus::invalid_request &&
               !input_above_budget.started,
           "#4700: request bytes above the caller stdin budget should reject before launch");

    const auto excessive_input_limit = copperfin::platform::run_bounded_process({
        .executable_path = executable_path,
        .arguments = {},
        .working_directory = root_path,
        .environment = {},
        .timeout_ms = 100U,
        .poll_interval_ms = 1U,
        .stdin_limit_bytes = 16U * 1024U * 1024U + 1U,
        .cancellation_requested = {}});
    expect(excessive_input_limit.status ==
               copperfin::platform::BoundedProcessStatus::invalid_request &&
               !excessive_input_limit.started,
           "#4700: an above-hard-ceiling stdin budget should reject before launch");

    const auto invalid_environment = copperfin::platform::run_bounded_process({
        .executable_path = executable_path,
        .arguments = {},
        .working_directory = root_path,
        .environment = {
            {.name = "DUPLICATE", .value = "one"},
            {.name = "DUPLICATE", .value = "two"}},
        .timeout_ms = 100U,
        .poll_interval_ms = 1U,
        .cancellation_requested = {}});
    expect(
        invalid_environment.status ==
            copperfin::platform::BoundedProcessStatus::invalid_request &&
            !invalid_environment.started,
        "#4700: duplicate explicit environment names should be rejected");

    const auto relative_executable = copperfin::platform::run_bounded_process({
        .executable_path = executable.filename().string(),
        .arguments = {},
        .working_directory = root_path,
        .environment = {},
        .timeout_ms = 100U,
        .poll_interval_ms = 1U,
        .cancellation_requested = {}});
    expect(
        relative_executable.status ==
                copperfin::platform::BoundedProcessStatus::invalid_request &&
            !relative_executable.started,
        "#4700: relative executable paths should be rejected before launch");

    const auto relative_working_directory =
        copperfin::platform::run_bounded_process({
            .executable_path = executable_path,
            .arguments = {},
            .working_directory = ".",
            .environment = {},
            .timeout_ms = 100U,
            .poll_interval_ms = 1U,
            .cancellation_requested = {}});
    expect(
        relative_working_directory.status ==
                copperfin::platform::BoundedProcessStatus::invalid_request &&
            !relative_working_directory.started,
        "#4700: relative working directories should be rejected before launch");

    const auto nul_argument = copperfin::platform::run_bounded_process({
        .executable_path = executable_path,
        .arguments = {std::string{"truncated\0suffix", 16U}},
        .working_directory = root_path,
        .environment = {},
        .timeout_ms = 100U,
        .poll_interval_ms = 1U,
        .cancellation_requested = {}});
    expect(
        nul_argument.status ==
                copperfin::platform::BoundedProcessStatus::invalid_request &&
            !nul_argument.started,
        "#4700: arguments containing NUL should be rejected before launch");

    fs::remove_all(root, error);
    return failures == 0 ? 0 : 1;
}

}  // namespace

#if defined(_WIN32)
int wmain(int argc, wchar_t** argv) {
    try {
        const std::filesystem::path executable = std::filesystem::absolute(argv[0]);
        std::vector<std::string> arguments;
        for (int index = 1; index < argc; ++index) {
            arguments.push_back(copperfin::platform::path_to_utf8_string(argv[index]));
        }
        return arguments.empty() ? run_tests(executable) : run_helper(executable, arguments);
    } catch (const std::exception& error) {
        std::cerr << "FAIL: bounded-process test exception: " << error.what() << '\n';
        return 99;
    }
}
#else
int main(int argc, char** argv) {
    try {
        const std::filesystem::path executable = std::filesystem::absolute(argv[0]);
        const std::vector<std::string> arguments(argv + 1, argv + argc);
#if defined(__linux__) && defined(SYS_close_range) && defined(SYS_getdents64)
        if (!arguments.empty() && arguments[0] == "--procfs-fallback") {
            return run_procfs_fallback_probe(arguments);
        }
#endif
        return arguments.empty() ? run_tests(executable) : run_helper(executable, arguments);
    } catch (const std::exception& error) {
        std::cerr << "FAIL: bounded-process test exception: " << error.what() << '\n';
        return 99;
    }
}
#endif
