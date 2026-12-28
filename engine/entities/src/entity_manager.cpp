#include "entity_manager.h"

namespace fadub {

EntityManager::EntityManager() = default;

EntityManager::~EntityManager() = default;

EntityId EntityManager::create_entity() {
    u32 index;
    if (!m_free_list.empty()) {
        index = m_free_list.back();
        m_free_list.pop_back();
        m_slots[index].alive = true;
        // Generation was already bumped on destroy; it stays different from
        // the old handle so stale references are detected.
    } else {
        index = (u32)m_slots.size();
        m_slots.push_back(EntitySlot{0, true});
    }
    m_alive_count += 1;
    return EntityId{index, m_slots[index].generation};
}

void EntityManager::destroy_entity(EntityId id) {
    if (id.index >= m_slots.size()) return;
    EntitySlot& slot = m_slots[id.index];
    if (!slot.alive || slot.generation != id.generation) return;
    slot.alive = false;
    slot.generation += 1;  // bump so old id is stale
    m_free_list.push_back(id.index);
    m_alive_count -= 1;
}

bool EntityManager::is_alive(EntityId id) const {
    if (id.index >= m_slots.size()) return false;
    EntitySlot const& slot = m_slots[id.index];
    return slot.alive && slot.generation == id.generation;
}

} // namespace fadub
