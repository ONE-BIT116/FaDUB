#pragma once

#include <cstdint>
#include <cstddef>
#include <atomic>
#include <type_traits>

namespace fadub {

// Fixed-width integer aliases used throughout the engine.
using i8   = std::int8_t;
using i16  = std::int16_t;
using i32  = std::int32_t;
using i64  = std::int64_t;
using u8   = std::uint8_t;
using u16  = std::uint16_t;
using u32  = std::uint32_t;
using u64  = std::uint64_t;
using f32  = float;
using f64  = double;
using usize = std::size_t;

// Stable entity identifier with generation counter for detecting stale references.
struct EntityId {
    u32 index = 0;
    u32 generation = 0;

    constexpr bool operator==(EntityId const&) const = default;
    constexpr bool operator!=(EntityId const&) const = default;
    constexpr bool is_null() const { return index == u32(-1); }
};

inline constexpr EntityId NULL_ENTITY{u32(-1), u32(-1)};

// Tick counter for the fixed-timestep simulation.
using Tick = u64;

// A resource handle: index + generation, reusable across asset types.
template <typename Tag>
struct Handle {
    u32 index = u32(-1);
    u32 generation = u32(-1);

    constexpr bool operator==(Handle const&) const = default;
    constexpr bool is_null() const { return index == u32(-1); }
};

// Compile-time tag types for typed handles.
struct TextureTag;
struct SpriteTag;
struct AnimationTag;
struct SoundTag;
struct RecipeTag;
struct ChunkTag;

using TextureHandle  = Handle<TextureTag>;
using SpriteHandle   = Handle<SpriteTag>;
using AnimationHandle = Handle<AnimationTag>;
using SoundHandle    = Handle<SoundTag>;
using RecipeHandle   = Handle<RecipeTag>;
using ChunkHandle    = Handle<ChunkTag>;

// A tile coordinate on the world grid (supports negative coordinates).
struct TileCoord {
    i32 x = 0;
    i32 y = 0;

    constexpr bool operator==(TileCoord const&) const = default;
    constexpr TileCoord operator+(TileCoord const& o) const { return {x + o.x, y + o.y}; }
    constexpr TileCoord operator-(TileCoord const& o) const { return {x - o.x, y - o.y}; }
};

// World position in 2.5D space (x, y on grid plane, z = height).
struct WorldPos {
    f32 x = 0.0f;
    f32 y = 0.0f;
    f32 z = 0.0f;
};

// A 2D integer vector.
struct IVec2 {
    i32 x = 0;
    i32 y = 0;
    constexpr bool operator==(IVec2 const&) const = default;
};

// A 2D float vector.
struct FVec2 {
    f32 x = 0.0f;
    f32 y = 0.0f;
};

// A 3D float vector.
struct FVec3 {
    f32 x = 0.0f;
    f32 y = 0.0f;
    f32 z = 0.0f;
};

// Axis-aligned bounding box in world space.
struct AABB {
    f32 min_x = 0.0f;
    f32 min_y = 0.0f;
    f32 min_z = 0.0f;
    f32 max_x = 0.0f;
    f32 max_y = 0.0f;
    f32 max_z = 0.0f;

    [[nodiscard]] constexpr bool is_empty() const {
        return min_x >= max_x || min_y >= max_y || min_z >= max_z;
    }
    [[nodiscard]] constexpr bool contains(f32 x, f32 y, f32 z) const {
        return x >= min_x && x <= max_x && y >= min_y && y <= max_y &&
               z >= min_z && z <= max_z;
    }
    [[nodiscard]] constexpr bool intersects(AABB const& o) const {
        return min_x <= o.max_x && max_x >= o.min_x &&
               min_y <= o.max_y && max_y >= o.min_y &&
               min_z <= o.max_z && max_z >= o.min_z;
    }
};

} // namespace fadub
