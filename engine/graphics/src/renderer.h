#pragma once

#include <string_view>

#include "core_types.h"
#include "../../platform/src/window.h"

namespace fadub {

// High-level renderer. Wraps an SDL GPU device and command buffer.
class Renderer {
public:
    Renderer();
    ~Renderer();

    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    bool initialize(NativeWindow* window);
    void shutdown();

    // Begin a frame: acquire swapchain texture, start command buffer.
    bool begin_frame();
    // End a frame: submit command buffer, present.
    void end_frame();

    [[nodiscard]] bool is_valid() const { return m_device != nullptr; }

    [[nodiscard]] i32 width() const { return m_width; }
    [[nodiscard]] i32 height() const { return m_height; }

    void set_clear_color(f32 r, f32 g, f32 b, f32 a) {
        m_clear_r = r; m_clear_g = g; m_clear_b = b; m_clear_a = a;
    }

private:
    NativeWindow* m_window = nullptr;
    struct GpuDevice* m_device = nullptr;

    i32 m_width = 0;
    i32 m_height = 0;

    f32 m_clear_r = 0.1f;
    f32 m_clear_g = 0.1f;
    f32 m_clear_b = 0.15f;
    f32 m_clear_a = 1.0f;
};

} // namespace fadub
