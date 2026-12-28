#include "sprite_batch.h"

namespace fadub {

SpriteBatch::SpriteBatch() {
    m_vertices.reserve(4096);
}

SpriteBatch::~SpriteBatch() = default;

void SpriteBatch::begin() {
    m_vertices.clear();
}

void SpriteBatch::add(f32 x, f32 y, f32 w, f32 h,
                      f32 u0, f32 v0, f32 u1, f32 v1,
                      f32 r, f32 g, f32 b, f32 a, u32 texture_id) {
    m_vertices.push_back({x,     y,     u0, v0, r, g, b, a, texture_id});
    m_vertices.push_back({x + w, y,     u1, v0, r, g, b, a, texture_id});
    m_vertices.push_back({x + w, y + h, u1, v1, r, g, b, a, texture_id});
    m_vertices.push_back({x,     y + h, u0, v1, r, g, b, a, texture_id});
}

void SpriteBatch::end() {
    // nothing to do until GPU upload is implemented
}

} // namespace fadub
