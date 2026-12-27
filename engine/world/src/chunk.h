#pragma once

#include <vector>

#include "core_types.h"
#include "tile.h"

namespace fadub {

// One chunk of the world grid: CHUNK_SIZE x CHUNK_SIZE tiles.
class Chunk {
public:
    static constexpr i32 CHUNK_SIZE = 32;

    Chunk(TileCoord chunk_coord);
    ~Chunk() = default;

    [[nodiscard]] TileCoord coord() const { return m_coord; }

    [[nodiscard]] Tile& tile_at(i32 tx, i32 ty);
    [[nodiscard]] Tile const& tile_at(i32 tx, i32 ty) const;

    [[nodiscard]] bool contains(i32 tx, i32 ty) const {
        return tx >= m_coord.x * CHUNK_SIZE && tx < (m_coord.x + 1) * CHUNK_SIZE &&
               ty >= m_coord.y * CHUNK_SIZE && ty < (m_coord.y + 1) * CHUNK_SIZE;
    }

    [[nodiscard]] std::vector<Tile>::const_iterator tiles_begin() const {
        return m_tiles.cbegin();
    }
    [[nodiscard]] std::vector<Tile>::const_iterator tiles_end() const {
        return m_tiles.cend();
    }

    void set_dirty(bool dirty) { m_dirty = dirty; }
    [[nodiscard]] bool is_dirty() const { return m_dirty; }

private:
    TileCoord m_coord;
    std::vector<Tile> m_tiles;
    bool m_dirty = true;
};

} // namespace fadub
