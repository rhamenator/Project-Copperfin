#pragma once

#if defined(COPPERFIN_ENABLE_SECURE_FILE_WIPE_TEST_HOOKS)

#include <atomic>

namespace copperfin::security::secure_file_wipe_test_hooks {

// Shared by the runtime and focused regression executable. This one-shot
// hook makes a post-wipe directory-removal failure deterministic on hosts
// whose ACLs or privileges do not honor a chmod-based failure fixture.
inline std::atomic<bool> fail_next_removal_after_wipe{false};

inline void fail_next_removal_after_wipe_for_testing() noexcept {
    fail_next_removal_after_wipe.store(true, std::memory_order_relaxed);
}

inline bool consume_removal_failure_after_wipe_for_testing() noexcept {
    return fail_next_removal_after_wipe.exchange(false, std::memory_order_relaxed);
}

inline bool removal_failure_after_wipe_is_armed_for_testing() noexcept {
    return fail_next_removal_after_wipe.load(std::memory_order_relaxed);
}

}  // namespace copperfin::security::secure_file_wipe_test_hooks

#endif
