#pragma once

#include <string_view>

#include "core_types.h"

namespace fadub {

// Platform initialization / shutdown. Wraps SDL startup.
bool platform_init();
void platform_shutdown();

// Returns milliseconds since engine start.
u64 platform_now_ms();

// Sleeps for at least the given milliseconds (platform-aware).
void platform_sleep_ms(u32 ms);

} // namespace fadub
