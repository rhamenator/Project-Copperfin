// Copyright © 2026 Richard M. Hamilton.
// SPDX-License-Identifier: GPL-3.0-only
// Additional permission: Copperfin Application, Runtime, and Toolchain Exception 1.0; see LICENSE.

#pragma once

#include "../platform/scoped_resource.h"
#if defined(COPPERFIN_ENABLE_SECURE_FILE_WIPE_TEST_HOOKS)
#include "../../include/copperfin/security/secure_file_wipe_test_hooks.h"
#endif

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <limits>
#include <memory>
#include <string>
#include <system_error>
#include <utility>
#include <vector>

#if !defined(_WIN32)
#include <cerrno>
#include <dirent.h>
#include <fcntl.h>
#include <cstdio>
#include <sys/stat.h>
#include <unistd.h>
#endif

namespace copperfin::security {

namespace secure_file_wipe_detail {

struct OpenFile {
    std::filesystem::path path;
    bool has_identity = false;
#if defined(_WIN32)
    copperfin::platform::ScopedHandle handle;
    BY_HANDLE_FILE_INFORMATION identity{};
#else
    copperfin::platform::ScopedFd handle;
    struct stat identity{};
    std::shared_ptr<copperfin::platform::ScopedFd> root_handle;
    std::vector<std::string> relative_components;
#endif
};

#if defined(_WIN32)
inline bool same_file_identity(
    const BY_HANDLE_FILE_INFORMATION& left,
    const BY_HANDLE_FILE_INFORMATION& right) noexcept {
    return left.dwVolumeSerialNumber == right.dwVolumeSerialNumber &&
        left.nFileIndexHigh == right.nFileIndexHigh &&
        left.nFileIndexLow == right.nFileIndexLow;
}

inline bool inspect_handle(OpenFile& file) noexcept {
    BY_HANDLE_FILE_INFORMATION current{};
    if (!file.handle.valid() || ::GetFileInformationByHandle(file.handle.get(), &current) == 0 ||
        (current.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) != 0U ||
        current.nNumberOfLinks != 1U) {
        return false;
    }
    if (file.has_identity && !same_file_identity(current, file.identity)) {
        return false;
    }
    file.identity = current;
    file.has_identity = true;
    return true;
}

inline bool open_file(const std::filesystem::path& path, OpenFile& result) noexcept;

inline bool validate_named_file(const OpenFile& file) noexcept {
    OpenFile current;
    return open_file(file.path, current) && same_file_identity(file.identity, current.identity);
}

inline bool open_file(const std::filesystem::path& path, OpenFile& result) noexcept {
    copperfin::platform::ScopedHandle handle(::CreateFileW(
        path.c_str(), GENERIC_WRITE | FILE_READ_ATTRIBUTES,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OPEN_REPARSE_POINT, nullptr));
    if (!handle.valid()) {
        return false;
    }
    result.path = path;
    result.handle = std::move(handle);
    if (!inspect_handle(result)) {
        return false;
    }
    copperfin::platform::ScopedHandle named(::CreateFileW(
        path.c_str(), FILE_READ_ATTRIBUTES,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OPEN_REPARSE_POINT, nullptr));
    BY_HANDLE_FILE_INFORMATION named_info{};
    return named.valid() && ::GetFileInformationByHandle(named.get(), &named_info) != 0 &&
        same_file_identity(result.identity, named_info) &&
        (named_info.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) == 0U &&
        named_info.nNumberOfLinks == 1U;
}

inline bool wipe_open_file(const OpenFile& expected) noexcept {
    OpenFile file;
    // open_file binds this write handle to a single-link regular file and
    // verifies that a second open of the current name resolves to the same
    // identity. Keep the write on that handle: another pathname check here
    // would add opens without making a later rename capable of redirecting
    // WriteFile away from the already-validated object.
    if (!open_file(expected.path, file) || !same_file_identity(expected.identity, file.identity)) {
        return false;
    }
    LARGE_INTEGER size{};
    if (::GetFileSizeEx(file.handle.get(), &size) == 0 || size.QuadPart < 0) {
        return false;
    }
    LARGE_INTEGER zero{};
    if (::SetFilePointerEx(file.handle.get(), zero, nullptr, FILE_BEGIN) == 0) {
        return false;
    }
    const std::array<char, 65536> zeros{};
    std::uint64_t remaining = static_cast<std::uint64_t>(size.QuadPart);
    while (remaining > 0U) {
        const DWORD chunk = static_cast<DWORD>(std::min<std::uint64_t>(remaining, zeros.size()));
        DWORD written = 0U;
        if (::WriteFile(file.handle.get(), zeros.data(), chunk, &written, nullptr) == 0 || written != chunk) {
            return false;
        }
        remaining -= written;
    }
    return ::FlushFileBuffers(file.handle.get()) != 0;
}
#else
inline bool same_file_identity(const struct stat& left, const struct stat& right) noexcept {
    return left.st_dev == right.st_dev && left.st_ino == right.st_ino;
}

inline std::shared_ptr<copperfin::platform::ScopedFd> open_directory_path_no_follow(
    const std::filesystem::path& path) {
    std::error_code error;
    const std::filesystem::path absolute = std::filesystem::canonical(path, error);
    if (error || !absolute.is_absolute()) {
        return {};
    }
    copperfin::platform::ScopedFd current(::open("/", O_RDONLY | O_DIRECTORY | O_CLOEXEC));
    if (!current.valid()) {
        return {};
    }
    for (const auto& component_path : absolute.relative_path()) {
        const std::string component = component_path.native();
        if (component.empty() || component == ".") {
            continue;
        }
        if (component == "..") {
            return {};
        }
        const int child = ::openat(
            current.get(), component.c_str(), O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
        if (child < 0) {
            return {};
        }
        current.reset(child);
    }
    return std::make_shared<copperfin::platform::ScopedFd>(std::move(current));
}

inline bool open_file_at_root(
    const std::shared_ptr<copperfin::platform::ScopedFd>& root_handle,
    const std::vector<std::string>& components,
    OpenFile& result) noexcept {
    if (!root_handle || !root_handle->valid() || components.empty()) {
        return false;
    }
    const int duplicate = ::dup(root_handle->get());
    if (duplicate < 0) {
        return false;
    }
    copperfin::platform::ScopedFd current_directory(duplicate);
    for (std::size_t index = 0U; index + 1U < components.size(); ++index) {
        const std::string& component = components[index];
        if (component.empty() || component == "." || component == "..") {
            return false;
        }
        const int child = ::openat(
            current_directory.get(), component.c_str(), O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
        if (child < 0) {
            return false;
        }
        current_directory.reset(child);
    }
    const std::string& filename = components.back();
    if (filename.empty() || filename == "." || filename == "..") {
        return false;
    }
    const int descriptor = ::openat(
        current_directory.get(), filename.c_str(), O_WRONLY | O_NOFOLLOW | O_CLOEXEC | O_NONBLOCK);
    if (descriptor < 0) {
        return false;
    }
    copperfin::platform::ScopedFd handle(descriptor);
    struct stat opened{};
    if (::fstat(handle.get(), &opened) != 0 || !S_ISREG(opened.st_mode) || opened.st_nlink != 1 ||
        (result.has_identity && !same_file_identity(opened, result.identity))) {
        return false;
    }
    result.handle = std::move(handle);
    result.identity = opened;
    result.has_identity = true;
    result.root_handle = root_handle;
    result.relative_components = components;
    return true;
}

inline bool inspect_handle(OpenFile& file) noexcept {
    struct stat current{};
    if (!file.handle.valid() || ::fstat(file.handle.get(), &current) != 0 ||
        !S_ISREG(current.st_mode) || current.st_nlink != 1) {
        return false;
    }
    if (file.has_identity && !same_file_identity(current, file.identity)) {
        return false;
    }
    file.identity = current;
    file.has_identity = true;
    return true;
}

inline bool open_file(const std::filesystem::path& path, OpenFile& result) noexcept {
    try {
        const std::filesystem::path parent = path.parent_path().empty() ? std::filesystem::path(".") : path.parent_path();
        const auto root_handle = open_directory_path_no_follow(parent);
        if (!root_handle) {
            return false;
        }
        const std::string filename = path.filename().native();
        if (filename.empty() || filename == "." || filename == "..") {
            return false;
        }
        result.path = path;
        return open_file_at_root(root_handle, {filename}, result);
    } catch (...) {
        return false;
    }
}

inline bool wipe_open_file(const OpenFile& expected) noexcept {
    OpenFile file;
    const bool opened = expected.root_handle
        ? open_file_at_root(expected.root_handle, expected.relative_components, file)
        : open_file(expected.path, file);
    if (!opened || !same_file_identity(expected.identity, file.identity)) {
        return false;
    }
    if (file.identity.st_size < 0 ||
        static_cast<std::uintmax_t>(file.identity.st_size) >
            static_cast<std::uintmax_t>(std::numeric_limits<off_t>::max())) {
        return false;
    }
    const std::array<char, 65536> zeros{};
    off_t offset = 0;
    const off_t size = file.identity.st_size;
    while (offset < size) {
        const auto chunk = static_cast<std::size_t>(std::min<off_t>(size - offset, static_cast<off_t>(zeros.size())));
        const ssize_t written = ::pwrite(file.handle.get(), zeros.data(), chunk, offset);
        if (written < 0 && errno == EINTR) {
            continue;
        }
        if (written <= 0) {
            return false;
        }
        offset += static_cast<off_t>(written);
    }
    return ::fsync(file.handle.get()) == 0;
}

inline bool validate_named_file(const OpenFile& file) noexcept {
    OpenFile current;
    const bool opened = file.root_handle
        ? open_file_at_root(file.root_handle, file.relative_components, current)
        : open_file(file.path, current);
    return opened && same_file_identity(file.identity, current.identity);
}

inline bool collect_directory_files(
    const std::shared_ptr<copperfin::platform::ScopedFd>& root_handle,
    int directory,
    const std::vector<std::string>& components,
    std::vector<OpenFile>& files) {
    const int duplicate = ::openat(directory, ".", O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    if (duplicate < 0) {
        return false;
    }
    DIR* stream = ::fdopendir(duplicate);
    if (stream == nullptr) {
        ::close(duplicate);
        return false;
    }
    bool ok = true;
    for (;;) {
        errno = 0;
        dirent* entry = ::readdir(stream);
        if (entry == nullptr) {
            if (errno != 0) {
                ok = false;
            }
            break;
        }
        const std::string name(entry->d_name);
        if (name == "." || name == "..") {
            continue;
        }
        struct stat observed{};
        if (::fstatat(directory, name.c_str(), &observed, AT_SYMLINK_NOFOLLOW) != 0) {
            ok = false;
            break;
        }
        std::vector<std::string> child_components = components;
        child_components.push_back(name);
        if (S_ISDIR(observed.st_mode)) {
            const int child = ::openat(
                directory, name.c_str(), O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
            if (child < 0) {
                ok = false;
                break;
            }
            struct stat opened{};
            const bool same_directory = ::fstat(child, &opened) == 0 && same_file_identity(observed, opened) &&
                S_ISDIR(opened.st_mode);
            if (!same_directory || !collect_directory_files(root_handle, child, child_components, files)) {
                ::close(child);
                ok = false;
                break;
            }
            ::close(child);
        } else if (S_ISREG(observed.st_mode)) {
            if (observed.st_nlink != 1) {
                ok = false;
                break;
            }
            OpenFile file;
            if (!open_file_at_root(root_handle, child_components, file)) {
                ok = false;
                break;
            }
            file.handle.reset();
            files.push_back(std::move(file));
        }
    }
    if (::closedir(stream) != 0) {
        ok = false;
    }
    return ok;
}

inline bool remove_directory_contents_at(int directory) noexcept {
    const int duplicate = ::openat(directory, ".", O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    if (duplicate < 0) {
        return false;
    }
    DIR* stream = ::fdopendir(duplicate);
    if (stream == nullptr) {
        ::close(duplicate);
        return false;
    }
    bool ok = true;
    for (;;) {
        errno = 0;
        dirent* entry = ::readdir(stream);
        if (entry == nullptr) {
            if (errno != 0) {
                ok = false;
            }
            break;
        }
        const std::string name(entry->d_name);
        if (name == "." || name == "..") {
            continue;
        }
        struct stat observed{};
        if (::fstatat(directory, name.c_str(), &observed, AT_SYMLINK_NOFOLLOW) != 0) {
            ok = false;
            break;
        }
        if (S_ISDIR(observed.st_mode)) {
            copperfin::platform::ScopedFd child(::openat(
                directory, name.c_str(), O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC));
            struct stat opened{};
            if (!child.valid() || ::fstat(child.get(), &opened) != 0 || !same_file_identity(observed, opened) ||
                !remove_directory_contents_at(child.get())) {
                ok = false;
                break;
            }
            struct stat current{};
            if (::fstatat(directory, name.c_str(), &current, AT_SYMLINK_NOFOLLOW) != 0 ||
                !same_file_identity(opened, current) ||
                ::unlinkat(directory, name.c_str(), AT_REMOVEDIR) != 0) {
                ok = false;
                break;
            }
        } else if (::unlinkat(directory, name.c_str(), 0) != 0) {
            ok = false;
            break;
        }
    }
    if (::closedir(stream) != 0) {
        ok = false;
    }
    return ok;
}
#endif

inline bool collect_file(const std::filesystem::path& path, std::vector<OpenFile>& files) {
    std::error_code error;
    const auto status = std::filesystem::symlink_status(path, error);
    if (error) {
        return false;
    }
    if (std::filesystem::is_symlink(status) || !std::filesystem::is_regular_file(status)) {
        return true;
    }
    OpenFile file;
    if (!open_file(path, file)) {
        return false;
    }
    file.handle.reset();
    files.push_back(std::move(file));
    return true;
}

}  // namespace secure_file_wipe_detail

// Best-effort removal of a file or directory tree that held a copy of table data.
// Every regular file must be a single-link file and is overwritten through the
// same opened object whose identity and link count were validated. A stable
// unsafe entry is rejected before the first write, leaving the whole tree
// intact. Files are opened one at a time so journal size does not consume one
// descriptor per file. A later I/O failure may leave earlier files overwritten.
// This does not serialize same-user filesystem mutations between validation and
// writing or pin every ancestor directory against replacement. It also does not
// promise physical erasure on CoW/journaling filesystems, SSDs, snapshots, or
// backups. Never throws.
inline bool secure_wipe_file(const std::filesystem::path& file) noexcept {
    try {
        secure_file_wipe_detail::OpenFile target;
        if (!secure_file_wipe_detail::open_file(file, target)) {
            return false;
        }
        return secure_file_wipe_detail::wipe_open_file(target);
    } catch (...) {
        return false;
    }
}

inline bool secure_remove_tree(const std::filesystem::path& root) noexcept {
    try {
        std::error_code error;
        const auto status = std::filesystem::symlink_status(root, error);
        if (error == std::errc::no_such_file_or_directory) {
            return true;
        }
        if (error) {
            return false;
        }
        if (!std::filesystem::exists(status)) {
            return true;
        }

#if !defined(_WIN32)
        const std::filesystem::path parent = root.parent_path().empty() ? std::filesystem::path(".") : root.parent_path();
        const auto parent_handle = secure_file_wipe_detail::open_directory_path_no_follow(parent);
        const std::string root_name = root.filename().native();
        if (!parent_handle || root_name.empty() || root_name == "." || root_name == "..") {
            return false;
        }
        struct stat root_observed{};
        if (::fstatat(parent_handle->get(), root_name.c_str(), &root_observed, AT_SYMLINK_NOFOLLOW) != 0) {
            return errno == ENOENT;
        }
        if (S_ISREG(root_observed.st_mode)) {
            if (root_observed.st_nlink != 1) {
                return false;
            }
            secure_file_wipe_detail::OpenFile file;
            if (!secure_file_wipe_detail::open_file_at_root(parent_handle, {root_name}, file) ||
                !secure_file_wipe_detail::wipe_open_file(file)) {
                return false;
            }
            struct stat current{};
            return ::fstatat(parent_handle->get(), root_name.c_str(), &current, AT_SYMLINK_NOFOLLOW) == 0 &&
                secure_file_wipe_detail::same_file_identity(file.identity, current) &&
                ::unlinkat(parent_handle->get(), root_name.c_str(), 0) == 0;
        }
        if (!S_ISDIR(root_observed.st_mode)) {
            return ::unlinkat(parent_handle->get(), root_name.c_str(), 0) == 0;
        }
        copperfin::platform::ScopedFd opened_root(::openat(
            parent_handle->get(), root_name.c_str(), O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC));
        struct stat opened_identity{};
        if (!opened_root.valid() || ::fstat(opened_root.get(), &opened_identity) != 0 ||
            !secure_file_wipe_detail::same_file_identity(root_observed, opened_identity)) {
            return false;
        }
        const auto root_handle = std::make_shared<copperfin::platform::ScopedFd>(::dup(opened_root.get()));
        if (!root_handle->valid()) {
            return false;
        }
        std::vector<secure_file_wipe_detail::OpenFile> files;
        if (!secure_file_wipe_detail::collect_directory_files(root_handle, root_handle->get(), {}, files)) {
            return false;
        }
        for (const auto& file : files) {
            if (!secure_file_wipe_detail::validate_named_file(file)) {
                return false;
            }
        }
        for (const auto& file : files) {
            if (!secure_file_wipe_detail::wipe_open_file(file)) {
                return false;
            }
        }
#if defined(COPPERFIN_ENABLE_SECURE_FILE_WIPE_TEST_HOOKS)
        if (secure_file_wipe_test_hooks::consume_removal_failure_after_wipe_for_testing()) {
            return false;
        }
#endif
        if (!secure_file_wipe_detail::remove_directory_contents_at(root_handle->get())) {
            return false;
        }
        struct stat current_root{};
        return ::fstatat(parent_handle->get(), root_name.c_str(), &current_root, AT_SYMLINK_NOFOLLOW) == 0 &&
            secure_file_wipe_detail::same_file_identity(opened_identity, current_root) &&
            ::unlinkat(parent_handle->get(), root_name.c_str(), AT_REMOVEDIR) == 0;
#else
        std::vector<secure_file_wipe_detail::OpenFile> files;
        if (std::filesystem::is_regular_file(status)) {
            if (!secure_file_wipe_detail::collect_file(root, files)) {
                return false;
            }
        } else if (std::filesystem::is_directory(status)) {
            for (std::filesystem::recursive_directory_iterator it(root, error), end;
                 !error && it != end;
                 it.increment(error)) {
                if (!secure_file_wipe_detail::collect_file(it->path(), files)) {
                    return false;
                }
            }
            if (error) {
                return false;
            }
        }
        for (const auto& file : files) {
            if (!secure_file_wipe_detail::validate_named_file(file)) {
                return false;
            }
        }
        for (const auto& file : files) {
            if (!secure_file_wipe_detail::wipe_open_file(file)) {
                return false;
            }
        }
#if defined(COPPERFIN_ENABLE_SECURE_FILE_WIPE_TEST_HOOKS)
        if (secure_file_wipe_test_hooks::consume_removal_failure_after_wipe_for_testing()) {
            return false;
        }
#endif
        error.clear();
        std::filesystem::remove_all(root, error);
        return !error;
#endif
    } catch (...) {
        return false;
    }
}

struct SecureRetireResult {
    bool retired = false;
    bool removed = false;
    std::filesystem::path retained_path;
};

// Move a completed journal out of its replay directory before best-effort
// wiping. A cleanup failure then leaves evidence that startup cannot mistake
// for an unfinished rollback journal.
inline SecureRetireResult secure_quarantine_tree(
    const std::filesystem::path& root,
    const std::filesystem::path& quarantine_directory) noexcept {
    try {
        std::error_code error;
        const auto status = std::filesystem::symlink_status(root, error);
        if (error == std::errc::no_such_file_or_directory) {
            return {.retired = true, .removed = true, .retained_path = {}};
        }
        if (error) {
            return {};
        }
        if (!std::filesystem::exists(status)) {
            return {.retired = true, .removed = true, .retained_path = {}};
        }

        std::filesystem::create_directories(quarantine_directory, error);
        if (error) {
            return {};
        }
#if !defined(_WIN32)
        const std::filesystem::path source_parent_path =
            root.parent_path().empty() ? std::filesystem::path(".") : root.parent_path();
        const auto source_parent = secure_file_wipe_detail::open_directory_path_no_follow(source_parent_path);
        const auto destination_parent = secure_file_wipe_detail::open_directory_path_no_follow(quarantine_directory);
        const std::string source_name = root.filename().native();
        if (!source_parent || !destination_parent || source_name.empty() || source_name == "." || source_name == "..") {
            return {};
        }
        struct stat source_identity{};
        if (::fstatat(source_parent->get(), source_name.c_str(), &source_identity, AT_SYMLINK_NOFOLLOW) != 0) {
            return errno == ENOENT ? SecureRetireResult{.retired = true, .removed = true, .retained_path = {}} :
                                     SecureRetireResult{};
        }
        const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
        for (unsigned int attempt = 0U; attempt < 32U; ++attempt) {
            const std::string destination_name = "retired-" + std::to_string(stamp) + "-" + std::to_string(attempt);
            const std::filesystem::path destination = quarantine_directory / destination_name;
            bool reserved = false;
            if (S_ISDIR(source_identity.st_mode)) {
                reserved = ::mkdirat(destination_parent->get(), destination_name.c_str(), 0700) == 0;
            } else {
                const int placeholder = ::openat(
                    destination_parent->get(), destination_name.c_str(), O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, 0600);
                if (placeholder >= 0) {
                    ::close(placeholder);
                    reserved = true;
                }
            }
            if (!reserved) {
                if (errno == EEXIST) {
                    continue;
                }
                return {};
            }
            if (::renameat(source_parent->get(), source_name.c_str(), destination_parent->get(), destination_name.c_str()) == 0) {
                struct stat moved_identity{};
                if (::fstatat(destination_parent->get(), destination_name.c_str(), &moved_identity, AT_SYMLINK_NOFOLLOW) != 0 ||
                    !secure_file_wipe_detail::same_file_identity(source_identity, moved_identity)) {
                    return {};
                }
                return {.retired = true, .removed = false, .retained_path = destination};
            }
            const int rename_error = errno;
            if (S_ISDIR(source_identity.st_mode)) {
                (void)::unlinkat(destination_parent->get(), destination_name.c_str(), AT_REMOVEDIR);
            } else {
                (void)::unlinkat(destination_parent->get(), destination_name.c_str(), 0);
            }
            if (rename_error != EEXIST && rename_error != ENOTEMPTY && rename_error != ENOENT) {
                return {};
            }
            if (rename_error == ENOENT) {
                return {.retired = true, .removed = true, .retained_path = {}};
            }
        }
#else
        const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
        for (unsigned int attempt = 0U; attempt < 32U; ++attempt) {
            const std::filesystem::path destination = quarantine_directory /
                ("retired-" + std::to_string(stamp) + "-" + std::to_string(attempt));
            error.clear();
            if (std::filesystem::exists(destination, error) || error) {
                continue;
            }
            std::filesystem::rename(root, destination, error);
            if (!error) {
                return {.retired = true, .removed = false, .retained_path = destination};
            }
            if (error != std::errc::file_exists && error != std::errc::directory_not_empty) {
                return {};
            }
        }
#endif
        return {};
    } catch (...) {
        return {};
    }
}

inline SecureRetireResult secure_retire_tree(
    const std::filesystem::path& root,
    const std::filesystem::path& quarantine_directory) noexcept {
    SecureRetireResult retired = secure_quarantine_tree(root, quarantine_directory);
    if (retired.retired && !retired.retained_path.empty()) {
        retired.removed = secure_remove_tree(retired.retained_path);
    }
    return retired;
}

}  // namespace copperfin::security
