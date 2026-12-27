#pragma once

#include <vector>
#include <unordered_map>
#include <cstdint>

#include "core_types.h"

namespace fadub {

// Broad-phase spatial hash grid. Entities register their AABB; queries return
// candidate pairs that may be colliding.
class SpatialHash {
public:
    struct CellKey {
        i32 gx, gy;
        bool operator==(CellKey const&) const = default;
    };

    SpatialHash(f32 cell_size = 64.0f);

    // Insert an entity's AABB into the grid.
    void insert(EntityId id, AABB const& bounds);
    // Remove an entity.
    void remove(EntityId id);
    // Update an entity's bounds (remove + reinsert).
    void update(EntityId id, AABB const& bounds);
    // Clear all entries.
    void clear();

    // Returns candidate entity ids whose bounds may overlap the query box.
    std::vector<EntityId> query(AABB const& bounds) const;

    [[nodiscard]] f32 cell_size() const { return m_cell_size; }

private:
    static i64 hash_pair(i32 a, i32 b);

    f32 m_cell_size;
    std::unordered_map<u64, std::vector<EntityId>> m_grid;
    // entity id -> list of cell keys it occupies (for removal)
    std::unordered_map<u32, std::vector<CellKey>> m_entity_cells;
};

// Narrow-phase: exact AABB intersection test.
[[nodiscard]] inline bool aabb_intersect(AABB const& a, AABB const& b) {
    return a.intersects(b);
}

} // namespace fadub
