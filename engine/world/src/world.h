#pragma once

#include <unordered_map>
#include <vector>

#include "core_types.h"
#include "chunk.h"

namespace fadub {

// Chunk coordinate (grid of chunks).
struct ChunkCoord {
    i32 x = 0;
    i32 y = 0;
    constexpr bool operator==(ChunkCoord const&) const = default;
};

// The world holds all loaded chunks and converts between world/tile/screen space.
class World {
public:
    World();
    ~World();

    [[nodiscard]] Tile* get_tile(i32 tx, i32 ty);
    [[nodiscard]] Tile const* get_tile(i32 tx, i32 ty) const;

    // Ensure the chunk containing (tx, ty) is loaded.
    void ensure_chunk(i32 tx, i32 ty);

    [[nodiscard]] i32 chunk_count() const { return (i32)m_chunks.size(); }

private:
    using ChunkMapKey = u64;
    static ChunkMapKey make_key(i32 cx, i32 cy);

    std::unordered_map<ChunkMapKey, Chunk> m_chunks;
};

} // namespace fadub
