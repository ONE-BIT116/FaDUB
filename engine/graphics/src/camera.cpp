#include "camera.h"

#include <algorithm>

namespace fadub {

Camera::Camera() = default;

void Camera::set_viewport(i32 width, i32 height) {
    m_viewport_w = width;
    m_viewport_h = height;
}

void Camera::set_position(f32 x, f32 y) {
    m_x = x;
    m_y = y;
}

void Camera::move(f32 dx, f32 dy) {
    m_x += dx;
    m_y += dy;
}

void Camera::set_zoom(f32 zoom) {
    m_zoom = std::clamp(zoom, 0.1f, 8.0f);
}

FVec2 Camera::world_to_screen(f32 wx, f32 wy) const {
    FVec2 out;
    out.x = (wx - m_x) * m_zoom + m_viewport_w * 0.5f;
    out.y = (wy - m_y) * m_zoom + m_viewport_h * 0.5f;
    return out;
}

FVec2 Camera::screen_to_world(f32 sx, f32 sy) const {
    FVec2 out;
    out.x = m_x + (sx - m_viewport_w * 0.5f) / m_zoom;
    out.y = m_y + (sy - m_viewport_h * 0.5f) / m_zoom;
    return out;
}

AABB Camera::visible_world_rect() const {
    FVec2 tl = screen_to_world(0.0f, 0.0f);
    FVec2 br = screen_to_world((f32)m_viewport_w, (f32)m_viewport_h);
    AABB aabb;
    aabb.min_x = tl.x;
    aabb.min_y = tl.y;
    aabb.max_x = br.x;
    aabb.max_y = br.y;
    aabb.min_z = -1000.0f;
    aabb.max_z = 1000.0f;
    return aabb;
}

} // namespace fadub
