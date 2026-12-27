#pragma once

#include <vector>
#include <unordered_map>
#include <cstdint>

#include "core_types.h"

namespace fadub {

// A fluid segment: a connected group of pipes sharing one fluid type, volume
// and capacity. Connected machines draw from / add to the shared segment.
// This follows Factorio's segment model (FFF #416): we do NOT simulate
// per-pipe flow; we track the segment as a whole.
class FluidSegment {
public:
    FluidSegment(u32 id);
    ~FluidSegment() = default;

    [[nodiscard]] u32 id() const { return m_id; }

    // Set the fluid type (0 = empty). Returns false if the segment already
    // holds a different fluid (prevents mixing incompatible fluids).
    bool set_fluid(u32 fluid_id);

    [[nodiscard]] u32 fluid_id() const { return m_fluid_id; }
    [[nodiscard]] bool is_empty() const { return m_fluid_id == 0; }

    // Current volume and total capacity of the segment.
    [[nodiscard]] f32 volume() const { return m_volume; }
    [[nodiscard]] f32 capacity() const { return m_capacity; }
    [[nodiscard]] f32 free_space() const { return m_capacity - m_volume; }
    void set_capacity(f32 cap) { m_capacity = cap; }

    [[nodiscard]] f32 fill_ratio() const {
        return m_capacity > 0.0f ? m_volume / m_capacity : 0.0f;
    }

    // Add fluid to the segment (from a pipe input / pump). Returns amount added.
    f32 add_fluid(f32 amount);
    // Remove fluid from the segment (for a machine/consumer). Returns amount removed.
    f32 remove_fluid(f32 amount);

    // Merge another segment into this one. Fluid is conserved; incompatible
    // fluids prevent the merge (returns false).
    bool merge_into(FluidSegment& other);

    // Split: detach `amount` of fluid into a new segment (for when a pipe
    // connection is broken). Returns the split-off segment's remaining volume.
    f32 split_off(f32 amount);

    // Connection bookkeeping: which entities connect to this segment.
    void add_connection(EntityId entity);
    void remove_connection(EntityId entity);
    [[nodiscard]] usize connection_count() const { return m_connections.size(); }

    // Mark this segment dirty so the topology is recomputed next tick.
    void set_dirty(bool dirty) { m_dirty = dirty; }
    [[nodiscard]] bool is_dirty() const { return m_dirty; }

private:
    u32 m_id;
    u32 m_fluid_id = 0;   // 0 = empty
    f32 m_volume = 0.0f;
    f32 m_capacity = 0.0f;
    std::vector<EntityId> m_connections;
    bool m_dirty = true;
};

// Fluid system: owns all segments and updates topology when pipes are added/
// removed. Only affected segments are merged/split — never the whole network.
class FluidSystem {
public:
    FluidSystem();
    ~FluidSystem();

    // Create a new segment for a pipe entity.
    u32 create_segment(EntityId pipe, f32 capacity);
    void remove_segment(EntityId pipe);

    // Merge two segments when a new pipe connection joins them.
    bool merge_segments(u32 id_a, u32 id_b);

    // Split a segment at entity `pipe` (connection broken).
    void split_segment(EntityId pipe);

    [[nodiscard]] FluidSegment* segment(u32 id);
    [[nodiscard]] FluidSegment const* segment(u32 id) const;

    // Per-tick: resolve dirty segments (topology changes).
    void update();

    [[nodiscard]] usize segment_count() const { return m_segments.size(); }

private:
    std::unordered_map<u32, FluidSegment> m_segments;
    u32 m_next_id = 1;
    // entity -> segment id
    std::unordered_map<u32, u32> m_entity_segment;
};

} // namespace fadub
