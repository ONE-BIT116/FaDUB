#include "world.h"

namespace fadub {

World::World() = default;

World::~World() = default;

World::ChunkMapKey World::make_key(i32 cx, i32 cy) {
    return ((u64)(u32)cx << 32) | (u32)(u32)cy;
}

Tile* World::get_tile(i32 tx, i32 ty) {
    ChunkCoord cc{tx / Chunk::CHUNK_SIZE, ty / Chunk::CHUNK_SIZE};
    // C++ division truncates toward zero; fix for negative coordinates.
    if (tx < 0 && tx % Chunk::CHUNK_SIZE != 0) cc.x -= 1;
    if (ty < 0 && ty % Chunk::CHUNK_SIZE != 0) cc.y -= 1;

    auto it = m_chunks.find(make_key(cc.x, cc.y));
    if (it == m_chunks.end()) {
        return nullptr;
    }
    Chunk& chunk = const_cast<Chunk&>(it->second);
    return &chunk.tile_at(tx, ty);
}

Tile const* World::get_tile(i32 tx, i32 ty) const {
    ChunkCoord cc{tx / Chunk::CHUNK_SIZE, ty / Chunk::CHUNK_SIZE};
    if (tx < 0 && tx % Chunk::CHUNK_SIZE != 0) cc.x -= 1;
    if (ty < 0 && ty % Chunk::CHUNK_SIZE != 0) cc.y -= 1;

    auto it = m_chunks.find(make_key(cc.x, cc.y));
    if (it == m_chunks.end()) {
        return nullptr;
    }
    return &it->second.tile_at(tx, ty);
}

void World::ensure_chunk(i32 tx, i32 ty) {
    ChunkCoord cc{tx / Chunk::CHUNK_SIZE, ty / Chunk::CHUNK_SIZE};
    if (tx < 0 && tx % Chunk::CHUNK_SIZE != 0) cc.x -= 1;
    if (ty < 0 && ty % Chunk::CHUNK_SIZE != 0) cc.y -= 1;

    m_chunks.emplace(make_key(cc.x, cc.y), Chunk(TileCoord{cc.x * Chunk::CHUNK_SIZE,
                                                           cc.y * Chunk::CHUNK_SIZE}));
}

} // namespace fadub
