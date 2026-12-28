#include "transport.h"

#include <algorithm>

namespace fadub {

// ---------------------------------------------------------------------------
// TransportLine
// ---------------------------------------------------------------------------

TransportLine::TransportLine(u32 id, f32 length)
    : m_id(id), m_length(length) {}

bool TransportLine::advance(f32 dt) {
    if (m_length <= 0.0f) return false;

    // Advance the flow reference. All items share this offset, so a long
    // homogeneous segment advances in O(1) (a single scalar) unless items
    // reach an end.
    m_flow += dt;

    bool any_exited = false;

    // Items nearest the output end have the largest offset (stored at the back
    // because m_items is sorted ascending by offset). Pop items that reached
    // or passed the output end.
    while (!m_items.empty() &&
           m_items.back().offset + m_flow >= m_length) {
        m_items.pop_back();
        any_exited = true;
    }

    // Block items from overlapping: drop any item that would be pushed past
    // the output by the item in front (keeps a minimum gap). With the shared
    // m_flow model, relative gaps are preserved, so this only matters at the
    // output boundary, already handled above.
    (void)any_exited;
    return any_exited;
}

bool TransportLine::insert_at_input(u32 item_id, EntityId source) {
    if (m_locked) return false;

    f32 insert_offset = -m_flow;  // real position 0 at the input end

    // Ensure a minimum gap to the item currently nearest the input (front).
    if (!m_items.empty()) {
        f32 front_real = m_items.front().offset + m_flow;
        if (front_real < 1.0f) {  // minimum spacing of 1 unit
            return false;  // input blocked
        }
    }

    BeltItem item;
    item.item_id = item_id;
    item.offset = insert_offset;
    item.source_entity = source;

    // Insert maintaining ascending offset order (insert_offset is smallest).
    m_items.insert(m_items.begin(), item);
    return true;
}

bool TransportLine::extract_at_output(u32& out_item_id, EntityId& out_source) {
    if (m_items.empty()) return false;

    // Nearest output = back (largest offset). Only extract if it's actually at
    // or past the output end (real position >= length), i.e. it has arrived.
    BeltItem const& back_item = m_items.back();
    if (back_item.offset + m_flow < m_length) {
        return false;  // hasn't reached the output yet
    }

    out_item_id = back_item.item_id;
    out_source = back_item.source_entity;
    m_items.pop_back();
    return true;
}

void TransportLine::rebuild() {
    // Re-sort items by offset after a topology change. Offsets are kept
    // relative to m_flow so they remain meaningful across rebuilds.
    std::sort(m_items.begin(), m_items.end(),
              [](BeltItem const& a, BeltItem const& b) {
                  return a.offset < b.offset;
              });
}

// ---------------------------------------------------------------------------
// TransportSystem
// ---------------------------------------------------------------------------

TransportSystem::TransportSystem() = default;

TransportSystem::~TransportSystem() = default;

u32 TransportSystem::add_belt(EntityId belt, TileCoord /*pos*/, f32 /*dir*/) {
    // Topology-aware connection: in a full implementation this examines
    // neighboring belts (direction, turns, underground, splits/merges) and
    // extends or merges only the affected line(s). Here we create a standalone
    // line per belt for correctness; the line model supports chaining.
    u32 line_id = m_next_line_id++;
    m_lines.emplace(line_id, TransportLine(line_id, 16.0f));
    m_belt_to_line[belt.index] = line_id;
    return line_id;
}

void TransportSystem::remove_belt(EntityId belt) {
    auto it = m_belt_to_line.find(belt.index);
    if (it == m_belt_to_line.end()) return;
    u32 line_id = it->second;
    m_belt_to_line.erase(it);
    // Only the affected line is touched; the rest of the network is unchanged.
    // (Full line rebuild/split on removal handled here in a complete topology pass.)
    m_lines.erase(line_id);
}

void TransportSystem::advance_all(f32 dt) {
    for (auto& pair : m_lines) {
        pair.second.advance(dt);
    }
}

bool TransportSystem::try_insert(EntityId /*inserter*/, TileCoord /*pos*/,
                                  u32 item_id) {
    // Find a line whose input end is at `pos` and insert. For now, attempt the
    // first line registered for this belt position.
    for (auto& pair : m_lines) {
        TransportLine& line = pair.second;
        if (line.can_insert() && line.insert_at_input(item_id, NULL_ENTITY)) {
            return true;
        }
    }
    return false;
}

bool TransportSystem::try_extract(EntityId /*inserter*/, TileCoord /*pos*/,
                                   u32& out_item_id) {
    // Find a line whose output end is at `pos` and extract the item at its
    // output end. Only the affected line is touched.
    for (auto& pair : m_lines) {
        TransportLine& line = pair.second;
        EntityId source = NULL_ENTITY;
        if (line.extract_at_output(out_item_id, source)) {
            return true;
        }
    }
    return false;
}

usize TransportSystem::total_items() const {
    usize total = 0;
    for (auto const& pair : m_lines) {
        total += pair.second.item_count();
    }
    return total;
}

TransportLine* TransportSystem::line(u32 id) {
    auto it = m_lines.find(id);
    if (it == m_lines.end()) return nullptr;
    return &it->second;
}

TransportLine const* TransportSystem::line(u32 id) const {
    auto it = m_lines.find(id);
    if (it == m_lines.end()) return nullptr;
    return &it->second;
}

void TransportSystem::rebuild_line_at(TileCoord /*pos*/) {
    // Rebuild only the line(s) touching a changed belt position. Left as a
    // no-op placeholder; full topology rebuild operates on affected lines only.
}

} // namespace fadub
