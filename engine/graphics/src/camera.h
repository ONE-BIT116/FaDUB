#pragma once

#include "core_types.h"

namespace fadub {

// Orthographic 2.5D camera: position, zoom, and view/projection transforms.
class Camera {
public:
    Camera();

    // Set the viewport size in screen pixels.
    void set_viewport(i32 width, i32 height);

    // World-space position of the camera center.
    void set_position(f32 x, f32 y);
    void move(f32 dx, f32 dy);

    [[nodiscard]] f32 zoom() const { return m_zoom; }
    [[nodiscard]] f32 x() const { return m_x; }
    [[nodiscard]] f32 y() const { return m_y; }
    [[nodiscard]] i32 viewport_w() const { return m_viewport_w; }
    [[nodiscard]] i32 viewport_h() const { return m_viewport_h; }

    void set_zoom(f32 zoom);

    // Convert a world position to screen space.
    [[nodiscard]] FVec2 world_to_screen(f32 wx, f32 wy) const;
    // Convert screen space back to world space.
    [[nodiscard]] FVec2 screen_to_world(f32 sx, f32 sy) const;

    // Returns the world-space AABB currently visible.
    [[nodiscard]] AABB visible_world_rect() const;

private:
    f32 m_x = 0.0f;
    f32 m_y = 0.0f;
    f32 m_zoom = 1.0f;
    i32 m_viewport_w = 1280;
    i32 m_viewport_h = 720;
};

} // namespace fadub
