#pragma once

#include <cstdint>
#include <functional>

#include "core_types.h"
#include "camera.h"
#include "sprite_batch.h"

namespace fadub {

// Renders the visible portion of an isometric tile map using the camera.
class IsometricMapRenderer {
public:
    IsometricMapRenderer();

    // Render visible tiles. `get_tile` is called with (tx, ty) and should return
    // the tile's terrain id (0 = empty, skip).
    using TileGetter = std::function<u32(i32 tx, i32 ty)>;

    void render(Camera const& camera, TileGetter get_tile,
                SpriteBatch& batch);

private:
    // Screen-space quad for one tile, projected isometrically.
    void add_tile(SpriteBatch& batch, f32 x, f32 y, u32 terrain_id,
                  f32 tw, f32 th, f32 r, f32 g, f32 b);
};

} // namespace fadub
