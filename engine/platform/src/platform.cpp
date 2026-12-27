#include "platform.h"

#include <SDL3/SDL.h>

#include "log.h"

namespace fadub {

static bool g_initialized = false;

bool platform_init() {
    if (g_initialized) {
        return true;
    }
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) < 0) {
        log(LogLevel::Error, "platform", SDL_GetError());
        return false;
    }
    g_initialized = true;
    log(LogLevel::Info, "platform", "platform initialized");
    return true;
}

void platform_shutdown() {
    if (!g_initialized) {
        return;
    }
    SDL_Quit();
    g_initialized = false;
    log(LogLevel::Info, "platform", "platform shut down");
}

u64 platform_now_ms() {
    return SDL_GetTicks();
}

void platform_sleep_ms(u32 ms) {
    SDL_Delay(ms);
}

} // namespace fadub
