#pragma once

#include <functional>
#include <string_view>

#include <SDL3/SDL.h>

#include "core_types.h"

namespace fadub {

struct WindowConfig {
    std::string_view title = "FaDUB";
    i32 width = 1280;
    i32 height = 720;
    bool resizable = true;
    bool fullscreen = false;
    bool vsync = true;
};

// Opaque native window handle (SDL_Window*).
using NativeWindow = SDL_Window;

// Window created and owned by the platform layer.
class Window {
public:
    Window();
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
    Window(Window&&) = delete;
    Window& operator=(Window&&) = delete;

    bool create(const WindowConfig& cfg);
    void destroy();

    // Pump SDL events, dispatching to callbacks. Returns false when the window
    // should close.
    bool poll_events();

    [[nodiscard]] bool is_open() const { return m_window != nullptr && !m_should_close; }
    [[nodiscard]] NativeWindow* native_handle() const { return m_window; }
    [[nodiscard]] i32 width() const { return m_width; }
    [[nodiscard]] i32 height() const { return m_height; }

    using ResizeCallback = std::function<void(i32, i32)>;
    using KeyCallback    = std::function<void(i32 key, i32 scancode, i32 action, i32 mods)>;

    void set_resize_callback(ResizeCallback cb) { m_resize_cb = std::move(cb); }
    void set_key_callback(KeyCallback cb) { m_key_cb = std::move(cb); }

private:
    NativeWindow* m_window = nullptr;
    i32 m_width = 0;
    i32 m_height = 0;
    bool m_should_close = false;
    ResizeCallback m_resize_cb;
    KeyCallback m_key_cb;
};

} // namespace fadub
