#pragma once

#include <vector>

#include "core_types.h"

namespace fadub {

struct SpriteVertex {
    f32 x, y;        // screen position
    f32 u, v;        // texture coords
    f32 r, g, b, a;  // vertex color
    u32 texture_id;  // texture atlas slot
};

// Batches sprite quads for efficient GPU drawing.
class SpriteBatch {
public:
    SpriteBatch();
    ~SpriteBatch();

    void begin();
    // Add a quad to the batch.
    void add(f32 x, f32 y, f32 w, f32 h,
             f32 u0, f32 v0, f32 u1, f32 v1,
             f32 r, f32 g, f32 b, f32 a, u32 texture_id);
    void end();

    [[nodiscard]] const std::vector<SpriteVertex>& vertices() const { return m_vertices; }
    [[nodiscard]] usize vertex_count() const { return m_vertices.size(); }

private:
    std::vector<SpriteVertex> m_vertices;
};

} // namespace fadub
