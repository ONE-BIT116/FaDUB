#include "renderer.h"
#include "gpu_device.h"

#include <SDL3/SDL.h>

namespace fadub {

Renderer::Renderer() = default;

Renderer::~Renderer() {
    shutdown();
}

bool Renderer::initialize(NativeWindow* window) {
    m_window = window;
    SDL_Window* sdl_window = reinterpret_cast<SDL_Window*>(window);
    m_device = new GpuDevice();
    if (!gpu_device_create(*m_device, sdl_window)) {
        delete m_device;
        m_device = nullptr;
        m_window = nullptr;
        return false;
    }

    int w = 0, h = 0;
    SDL_GetWindowSize(sdl_window, &w, &h);
    m_width = w;
    m_height = h;
    return true;
}

void Renderer::shutdown() {
    if (m_device) {
        gpu_device_destroy(*m_device);
        delete m_device;
        m_device = nullptr;
    }
}

bool Renderer::begin_frame() {
    if (!m_device) {
        return false;
    }
    SDL_Window* sdl_window = reinterpret_cast<SDL_Window*>(m_window);
    return gpu_begin_frame(*m_device, sdl_window);
}

void Renderer::end_frame() {
    if (!m_device) {
        return;
    }
    gpu_end_frame(*m_device);
}

} // namespace fadub
