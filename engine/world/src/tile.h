#pragma once

#include "core_types.h"

namespace fadub {

// A single tile in the world grid. Stores terrain type and height.
struct Tile {
    u32 terrain_id = 0;   // 0 = empty/void
    f32 height = 0.0f;    // tile height (for 2.5D)
    u32 flags = 0;        // walkable, buildable, etc.
};

} // namespace fadub
