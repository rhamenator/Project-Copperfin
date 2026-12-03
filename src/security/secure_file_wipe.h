// Copyright © 2026 Richard M. Hamilton.
// SPDX-License-Identifier: GPL-3.0-only
// Additional permission: Copperfin Application, Runtime, and Toolchain Exception 1.0; see LICENSE.

#pragma once

#include "../platform/scoped_resource.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <limits>
#include <system_error>
#include <utility>
#include <vector>

#if !defined(_WIN32)
#include <cerrno>
#include <fcntl.h>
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

inline bool validate_named_file(const OpenFile& file) noexcept {
    if (!inspect_handle(file)) {
        return false;
    }
    copperfin::platform::ScopedHandle path_handle(::CreateFileW(
        file.path.c_str(), FILE_READ_ATTRIBUTES,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OPEN_REPARSE_POINT, nullptr));
    BY_HANDLE_FILE_INFORMATION path_identity{};
    return path_handle.valid() &&
        ::GetFileInformationByHandle(path_handle.get(), &path_identity) != 0 &&
        same_file_identity(file.identity, path_identity) &&
        (path_identity.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) == 0U &&
        path_identity.nNumberOfLinks == 1U;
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
    if (!open_file(expected.path, file) || !same_file_identity(expected.identity, file.identity) ||
        !validate_named_file(file)) {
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
    // O_NONBLOCK makes a path swapped to a FIFO between enumeration and open
    // harmless: fstat rejects it without waiting for a peer.
    copperfin::platform::ScopedFd handle(::open(
        path.c_str(), O_WRONLY | O_NOFOLLOW | O_CLOEXEC | O_NONBLOCK));
    if (!handle.valid()) {
        return false;
    }
    struct stat opened{};
    struct stat named{};
    if (::fstat(handle.get(), &opened) != 0 || !S_ISREG(opened.st_mode) || opened.st_nlink != 1 ||
        ::lstat(path.c_str(), &named) != 0 || !S_ISREG(named.st_mode) ||
        !same_file_identity(opened, named) || named.st_nlink != 1) {
        return false;
    }
    result.path = path;
    result.handle = std::move(handle);
    result.identity = opened;
    result.has_identity = true;
    return true;
}

inline bool wipe_open_file(const OpenFile& expected) noexcept {
    OpenFile file;
    if (!open_file(expected.path, file) || !same_file_identity(expected.identity, file.identity)) {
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
    return open_file(file.path, current) && same_file_identity(file.identity, current.identity);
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

        // Revalidate every retained handle and its current pathname before the
        // first write, so a stable unsafe entry leaves the whole journal intact.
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
        error.clear();
        std::filesystem::remove_all(root, error);
        return !error;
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
inline SecureRetireResult secure_retire_tree(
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
                return {.retired = true,
                        .removed = secure_remove_tree(destination),
                        .retained_path = destination};
            }
            if (error != std::errc::file_exists && error != std::errc::directory_not_empty) {
                return {};
            }
        }
        return {};
    } catch (...) {
        return {};
    }
}

}  // namespace copperfin::security
