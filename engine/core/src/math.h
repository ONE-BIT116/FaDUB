#pragma once

#include "core_types.h"

#include <cmath>

namespace fadub::math {

[[nodiscard]] inline constexpr f32 clamp(f32 v, f32 lo, f32 hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

[[nodiscard]] inline constexpr i32 clamp(i32 v, i32 lo, i32 hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

[[nodiscard]] inline constexpr f32 lerp(f32 a, f32 b, f32 t) {
    return a + (b - a) * t;
}

[[nodiscard]] inline constexpr f32 abs(f32 v) { return v < 0.0f ? -v : v; }

[[nodiscard]] inline constexpr f32 sq(f32 v) { return v * v; }

// Isometric projection constants.
inline constexpr f32 ISO_TILE_W = 64.0f;   // screen width of one tile
inline constexpr f32 ISO_TILE_H = 32.0f;   // screen height of one tile
inline constexpr f32 ISO_TILE_HALF_W = ISO_TILE_W * 0.5f;
inline constexpr f32 ISO_TILE_HALF_H = ISO_TILE_H * 0.5f;

// Convert a tile coordinate (and height) to screen space (isometric projection).
[[nodiscard]] inline FVec2 tile_to_screen(i32 tx, i32 ty, f32 tz = 0.0f) {
    FVec2 out;
    out.x = (tx - ty) * ISO_TILE_HALF_W;
    out.y = (tx + ty) * ISO_TILE_HALF_H - tz;
    return out;
}

// Convert screen coordinates back to a tile coordinate (inverse isometric).
[[nodiscard]] inline TileCoord screen_to_tile(f32 sx, f32 sy) {
    // Inverse of:
    //   sx = (tx - ty) * half_w
    //   sy = (tx + ty) * half_h - tz   (tz ignored for picking the floor tile)
    f32 txf = (sx / ISO_TILE_HALF_W + sy / ISO_TILE_HALF_H) * 0.5f;
    f32 tyf = (sy / ISO_TILE_HALF_H - sx / ISO_TILE_HALF_W) * 0.5f;
    return TileCoord{i32(std::round(txf)), i32(std::round(tyf))};
}

} // namespace fadub::math
