#include "window.h"

#include <SDL3/SDL.h>

#include "log.h"

namespace fadub {

Window::Window() = default;

Window::~Window() {
    destroy();
}

bool Window::create(const WindowConfig& cfg) {
    if (m_window) {
        destroy();
    }

    Uint32 flags = SDL_WINDOW_RESIZABLE;
    if (cfg.fullscreen) {
        flags |= SDL_WINDOW_FULLSCREEN;
    }

    m_window = SDL_CreateWindow(std::string(cfg.title).c_str(),
                                cfg.width, cfg.height, flags);
    if (!m_window) {
        log(LogLevel::Error, "window", SDL_GetError());
        return false;
    }

    m_width = cfg.width;
    m_height = cfg.height;
    m_should_close = false;
    log(LogLevel::Info, "window", "window created");
    return true;
}

void Window::destroy() {
    if (m_window) {
        SDL_DestroyWindow(m_window);
        m_window = nullptr;
    }
}

bool Window::poll_events() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_EVENT_QUIT:
                m_should_close = true;
                break;
            case SDL_EVENT_WINDOW_RESIZED:
                m_width = event.window.data1;
                m_height = event.window.data2;
                if (m_resize_cb) {
                    m_resize_cb(m_width, m_height);
                }
                break;
            case SDL_EVENT_KEY_DOWN:
            case SDL_EVENT_KEY_UP:
                if (m_key_cb) {
                    m_key_cb(event.key.key, event.key.scancode,
                             event.type == SDL_EVENT_KEY_DOWN ? 1 : 0,
                             (i32)event.key.mod);
                }
                break;
            default:
                break;
        }
    }
    return !m_should_close;
}

} // namespace fadub
