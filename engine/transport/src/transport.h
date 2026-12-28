#pragma once

#include <vector>
#include <deque>
#include <unordered_map>
#include <cstdint>
#include <functional>

#include "core_types.h"

namespace fadub {

// A single item riding a transport line. Its position is stored as a relative
// offset along the line (0 = start, length = end), not as an absolute world
// coordinate. This lets a long homogeneous belt segment be advanced in O(1)
// by shifting the line offset rather than touching every item.
struct BeltItem {
    u32 item_id = 0;          // item type id (0 = empty)
    f32 offset = 0.0f;        // distance along the line from its start
    EntityId source_entity = NULL_ENTITY; // who placed it (inserter/belt)
};

// One contiguous transport line: an ordered chain of belt entities through
// which items flow from an input end to an output end. Items on the line are
// stored compactly by offset. The line can turn, go underground, split, or
// merge; only the affected line is rebuilt when belts are built/removed.
class TransportLine {
public:
    TransportLine(u32 id, f32 length);
    ~TransportLine() = default;

    [[nodiscard]] u32 id() const { return m_id; }
    [[nodiscard]] f32 length() const { return m_length; }
    [[nodiscard]] f32 flow_offset() const { return m_flow; }
    [[nodiscard]] bool locked() const { return m_locked; }

    // Items sorted by offset along the line.
    [[nodiscard]] std::vector<BeltItem> const& items() const { return m_items; }
    [[nodiscard]] usize item_count() const { return m_items.size(); }

    // Advance the whole line by `dt` distance (free movement, O(1) when no
    // item reaches an end). Returns true if any item reached the output end.
    bool advance(f32 dt);

    // Insert an item at the input end (offset 0). Returns false if the line is
    // locked/full or there's no room for the first item.
    bool insert_at_input(u32 item_id, EntityId source);

    // Extract the item nearest the output end (if any within reach).
    [[nodiscard]] bool extract_at_output(u32& out_item_id, EntityId& out_source);

    // Whether an item can be inserted right now (input not blocked).
    [[nodiscard]] bool can_insert() const { return !m_locked && !m_items.empty() == false; }

    void set_locked(bool locked) { m_locked = locked; }

    // Rebuild the line's item ordering after topology change (caller ensures
    // item offsets remain valid relative to the new layout).
    void rebuild();

    // Connect/disconnect endpoints.
    void set_input(EntityId id) { m_input_entity = id; }
    void set_output(EntityId id) { m_output_entity = id; }
    [[nodiscard]] EntityId input_entity() const { return m_input_entity; }
    [[nodiscard]] EntityId output_entity() const { return m_output_entity; }

private:
    u32 m_id;
    f32 m_length;
    f32 m_flow = 0.0f;  // shared flow offset applied to all items on this line
    bool m_locked = false;
    std::vector<BeltItem> m_items;   // sorted ascending by offset
    EntityId m_input_entity = NULL_ENTITY;
    EntityId m_output_entity = NULL_ENTITY;
};

// Transport system: owns all transport lines and connects belt entities into
// lines. Only rebuilds lines affected by belt placement/removal — never the
// whole network each tick.
class TransportSystem {
public:
    TransportSystem();
    ~TransportSystem();

    // Register a belt entity as part of the network. Returns the line id it
    // belongs to (or null if it couldn't be connected yet).
    u32 add_belt(EntityId belt, TileCoord pos, f32 dir);
    void remove_belt(EntityId belt);

    // Advance all lines by `dt` distance (called once per simulation tick).
    void advance_all(f32 dt);

    // Inserter-facing: try to insert an item onto the line feeding `pos`.
    bool try_insert(EntityId inserter, TileCoord pos, u32 item_id);
    // Inserter-facing: try to extract an item from the line at `pos`.
    bool try_extract(EntityId inserter, TileCoord pos, u32& out_item_id);

    [[nodiscard]] usize line_count() const { return m_lines.size(); }
    [[nodiscard]] usize total_items() const;

    [[nodiscard]] TransportLine* line(u32 id);
    [[nodiscard]] TransportLine const* line(u32 id) const;

private:
    using LineMap = std::unordered_map<u32, TransportLine>;
    LineMap m_lines;
    u32 m_next_line_id = 1;
    // belt entity -> line id
    std::unordered_map<u32, u32> m_belt_to_line;

    // Rebuild the line(s) touching a given belt position after a topology change.
    void rebuild_line_at(TileCoord pos);
};

} // namespace fadub
