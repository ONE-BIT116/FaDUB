#include "isometric_map.h"

#include <algorithm>

#include "math.h"

namespace fadub {

IsometricMapRenderer::IsometricMapRenderer() = default;

void IsometricMapRenderer::render(Camera const& camera, TileGetter get_tile,
                                  SpriteBatch& batch) {
    // Determine the tile range that could be visible. We iterate a generous
    // rectangle in tile space around the camera center.
    FVec2 cam_world(camera.x(), camera.y());
    TileCoord center = math::screen_to_tile(cam_world.x, cam_world.y);

    i32 tile_w = (i32)(camera.viewport_w() / (math::ISO_TILE_W * camera.zoom()) + 2);
    i32 tile_h = (i32)(camera.viewport_h() / (math::ISO_TILE_H * camera.zoom()) + 2);

    i32 tx0 = center.x - tile_w - 2;
    i32 tx1 = center.x + tile_w + 2;
    i32 ty0 = center.y - tile_h - 2;
    i32 ty1 = center.y + tile_h + 2;

    batch.begin();
    for (i32 ty = ty0; ty <= ty1; ++ty) {
        for (i32 tx = tx0; tx <= tx1; ++tx) {
            u32 terrain = get_tile(tx, ty);
            if (terrain == 0) {
                continue;
            }
            FVec2 screen = math::tile_to_screen(tx, ty);
            // Apply camera transform.
            screen = camera.world_to_screen(screen.x, screen.y);
            f32 tw = math::ISO_TILE_W * camera.zoom();
            f32 th = math::ISO_TILE_H * camera.zoom();

            // Simple terrain coloring.
            f32 r = 0.3f, g = 0.5f, b = 0.3f;
            if (terrain == 1) { r = 0.5f; g = 0.4f; b = 0.3f; }   // dirt
            if (terrain == 2) { r = 0.4f; g = 0.6f; b = 0.8f; }   // water

            add_tile(batch, screen.x - tw * 0.5f, screen.y - th * 0.5f,
                     terrain, tw, th, r, g, b);
        }
    }
    batch.end();
}

void IsometricMapRenderer::add_tile(SpriteBatch& batch, f32 x, f32 y,
                                    u32 /*terrain_id*/, f32 tw, f32 th,
                                    f32 r, f32 g, f32 b) {
    // Draw a flat-shaded tile quad. The quad's bounding box approximates the
    // isometric diamond for now; textured diamond quads come with the atlas.
    batch.add(x, y, tw, th,
              0.0f, 0.0f, 1.0f, 1.0f,
              r, g, b, 1.0f, 0);
}

} // namespace fadub
