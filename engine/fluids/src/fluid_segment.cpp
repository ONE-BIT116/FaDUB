#include "fluid_segment.h"

#include <algorithm>
#include <utility>

namespace fadub {

// ---------------------------------------------------------------------------
// FluidSegment
// ---------------------------------------------------------------------------

FluidSegment::FluidSegment(u32 id) : m_id(id) {}

bool FluidSegment::set_fluid(u32 fluid_id) {
    if (m_fluid_id != 0 && m_fluid_id != fluid_id) {
        return false;  // incompatible fluid already present
    }
    m_fluid_id = fluid_id;
    return true;
}

f32 FluidSegment::add_fluid(f32 amount) {
    if (amount <= 0.0f) return 0.0f;
    f32 space = free_space();
    if (space <= 0.0f) return 0.0f;
    f32 added = amount < space ? amount : space;
    m_volume += added;
    return added;
}

f32 FluidSegment::remove_fluid(f32 amount) {
    if (amount <= 0.0f) return 0.0f;
    f32 removed = amount < m_volume ? amount : m_volume;
    m_volume -= removed;
    if (m_volume <= 0.0f) {
        m_volume = 0.0f;
        m_fluid_id = 0;  // empty segment can accept a new fluid type
    }
    return removed;
}

bool FluidSegment::merge_into(FluidSegment& other) {
    // Incompatible fluids cannot mix.
    if (!is_empty() && !other.is_empty() && m_fluid_id != other.m_fluid_id) {
        return false;
    }
    // Adopt the fluid type if this segment is empty.
    if (is_empty() && !other.is_empty()) {
        m_fluid_id = other.m_fluid_id;
    }

    // Conserve total fluid.
    f32 total_volume = m_volume + other.m_volume;
    f32 total_capacity = m_capacity + other.m_capacity;

    // Drain other into this (this becomes the combined segment).
    m_volume = total_volume;
    m_capacity = total_capacity;
    if (m_volume > m_capacity) m_volume = m_capacity;

    // Move connections.
    for (EntityId c : other.m_connections) {
        m_connections.push_back(c);
    }
    other.m_connections.clear();
    other.m_volume = 0.0f;
    other.m_capacity = 0.0f;
    other.m_fluid_id = 0;
    other.m_dirty = true;
    m_dirty = true;
    return true;
}

f32 FluidSegment::split_off(f32 amount) {
    if (amount <= 0.0f) return 0.0f;
    f32 removed = amount < m_volume ? amount : m_volume;
    m_volume -= removed;
    return removed;
}

void FluidSegment::add_connection(EntityId entity) {
    m_connections.push_back(entity);
}

void FluidSegment::remove_connection(EntityId entity) {
    m_connections.erase(
        std::remove(m_connections.begin(), m_connections.end(), entity),
        m_connections.end());
}

// ---------------------------------------------------------------------------
// FluidSystem
// ---------------------------------------------------------------------------

FluidSystem::FluidSystem() = default;

FluidSystem::~FluidSystem() = default;

u32 FluidSystem::create_segment(EntityId pipe, f32 capacity) {
    u32 id = m_next_id++;
    FluidSegment seg(id);
    seg.set_fluid(0);
    auto it = m_segments.emplace(id, std::move(seg)).first;
    // Capacity is set directly; FluidSegment stores it as m_capacity via a
    // setter. Add one:
    it->second.set_capacity(capacity);
    it->second.add_connection(pipe);
    m_entity_segment[pipe.index] = id;
    return id;
}

void FluidSystem::remove_segment(EntityId pipe) {
    auto it = m_entity_segment.find(pipe.index);
    if (it == m_entity_segment.end()) return;
    u32 id = it->second;
    m_entity_segment.erase(it);
    auto sit = m_segments.find(id);
    if (sit != m_segments.end()) {
        sit->second.remove_connection(pipe);
        if (sit->second.connection_count() == 0) {
            m_segments.erase(sit);
        }
    }
}

bool FluidSystem::merge_segments(u32 id_a, u32 id_b) {
    auto a = m_segments.find(id_a);
    auto b = m_segments.find(id_b);
    if (a == m_segments.end() || b == m_segments.end()) return false;
    if (a->second.merge_into(b->second)) {
        // b absorbed a; update entity map to point to b.
        m_segments.erase(a);
        return true;
    }
    return false;
}

void FluidSystem::split_segment(EntityId /*pipe*/) {
    // Topology split: break a segment into pieces based on remaining
    // connections. Simplified: mark affected segments dirty for rebuild.
    for (auto& pair : m_segments) {
        pair.second.set_dirty(true);
    }
}

FluidSegment* FluidSystem::segment(u32 id) {
    auto it = m_segments.find(id);
    if (it == m_segments.end()) return nullptr;
    return &it->second;
}

FluidSegment const* FluidSystem::segment(u32 id) const {
    auto it = m_segments.find(id);
    if (it == m_segments.end()) return nullptr;
    return &it->second;
}

void FluidSystem::update() {
    for (auto& pair : m_segments) {
        pair.second.set_dirty(false);
    }
}

} // namespace fadub
