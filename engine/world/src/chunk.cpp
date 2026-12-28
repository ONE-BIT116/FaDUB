#include "chunk.h"

namespace fadub {

Chunk::Chunk(TileCoord coord) : m_coord(coord) {
    m_tiles.resize(CHUNK_SIZE * CHUNK_SIZE);
}

Tile& Chunk::tile_at(i32 tx, i32 ty) {
    // m_coord already holds the chunk's world origin (set at construction).
    i32 lx = tx - m_coord.x;
    i32 ly = ty - m_coord.y;
    return m_tiles[(usize)ly * CHUNK_SIZE + (usize)lx];
}

Tile const& Chunk::tile_at(i32 tx, i32 ty) const {
    i32 lx = tx - m_coord.x;
    i32 ly = ty - m_coord.y;
    return m_tiles[(usize)ly * CHUNK_SIZE + (usize)lx];
}

} // namespace fadub
