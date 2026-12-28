#include "collision.h"

#include <algorithm>

namespace fadub {

SpatialHash::SpatialHash(f32 cell_size) : m_cell_size(cell_size) {}

i64 SpatialHash::hash_pair(i32 a, i32 b) {
    // Cantor pairing with sign handling for negative coordinates.
    u64 x = (u64)(a >= 0 ? 2 * a : -2 * a - 1);
    u64 y = (u64)(b >= 0 ? 2 * b : -2 * b - 1);
    u64 s = x + y;
    return (i64)((s * (s + 1)) / 2 + y);
}

void SpatialHash::insert(EntityId id, AABB const& bounds) {
    i32 gx0 = (i32)(bounds.min_x / m_cell_size);
    i32 gx1 = (i32)(bounds.max_x / m_cell_size);
    i32 gy0 = (i32)(bounds.min_y / m_cell_size);
    i32 gy1 = (i32)(bounds.max_y / m_cell_size);

    std::vector<CellKey> cells;
    for (i32 gy = gy0; gy <= gy1; ++gy) {
        for (i32 gx = gx0; gx <= gx1; ++gx) {
            u64 key = (u64)hash_pair(gx, gy);
            m_grid[key].push_back(id);
            cells.push_back(CellKey{gx, gy});
        }
    }
    m_entity_cells[id.index] = std::move(cells);
}

void SpatialHash::remove(EntityId id) {
    auto it = m_entity_cells.find(id.index);
    if (it == m_entity_cells.end()) return;
    for (CellKey const& ck : it->second) {
        u64 key = (u64)hash_pair(ck.gx, ck.gy);
        auto git = m_grid.find(key);
        if (git == m_grid.end()) continue;
        auto& vec = git->second;
        vec.erase(std::remove(vec.begin(), vec.end(), id), vec.end());
        if (vec.empty()) m_grid.erase(git);
    }
    m_entity_cells.erase(it);
}

void SpatialHash::update(EntityId id, AABB const& bounds) {
    remove(id);
    insert(id, bounds);
}

void SpatialHash::clear() {
    m_grid.clear();
    m_entity_cells.clear();
}

std::vector<EntityId> SpatialHash::query(AABB const& bounds) const {
    i32 gx0 = (i32)(bounds.min_x / m_cell_size);
    i32 gx1 = (i32)(bounds.max_x / m_cell_size);
    i32 gy0 = (i32)(bounds.min_y / m_cell_size);
    i32 gy1 = (i32)(bounds.max_y / m_cell_size);

    std::vector<EntityId> result;
    for (i32 gy = gy0; gy <= gy1; ++gy) {
        for (i32 gx = gx0; gx <= gx1; ++gx) {
            u64 key = (u64)hash_pair(gx, gy);
            auto it = m_grid.find(key);
            if (it == m_grid.end()) continue;
            result.insert(result.end(), it->second.begin(), it->second.end());
        }
    }
    return result;
}

} // namespace fadub
