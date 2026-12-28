#pragma once

#include <vector>
#include <unordered_map>
#include <functional>
#include <cstdint>

#include "core_types.h"

namespace fadub {

// EntityManager owns entities and their archetype masks. Stable EntityId with
// generation guards against stale references. Entities are recycled via an
// object pool so no per-tick heap churn occurs.
class EntityManager {
public:
    EntityManager();
    ~EntityManager();

    EntityManager(const EntityManager&) = delete;
    EntityManager& operator=(const EntityManager&) = delete;

    // Create a new entity, returning a stable id.
    EntityId create_entity();
    // Destroy an entity; its id becomes invalid after generation increment.
    void destroy_entity(EntityId id);
    [[nodiscard]] bool is_alive(EntityId id) const;

    [[nodiscard]] usize entity_count() const { return m_alive_count; }
    [[nodiscard]] usize next_index() const { return m_next_free; }

private:
    struct EntitySlot {
        u32 generation = 0;
        bool alive = false;
    };

    std::vector<EntitySlot> m_slots;
    std::vector<u32> m_free_list;  // recycled indices
    usize m_alive_count = 0;
    u32 m_next_free = 0;
};

// Component storage: Structure of Arrays per component type. Component data is
// densely packed for cache-friendly iteration.
template <typename T>
class ComponentStorage {
public:
    ComponentStorage() = default;
    ~ComponentStorage() = default;

    [[nodiscard]] bool has(EntityId id) const {
        auto it = m_index.find(id.index);
        return it != m_index.end() && m_alive[it->second];
    }

    [[nodiscard]] T& get(EntityId id) {
        return m_data[m_index.at(id.index)];
    }
    [[nodiscard]] T const& get(EntityId id) const {
        return m_data[m_index.at(id.index)];
    }

    T& add(EntityId id, T const& comp) {
        usize idx = m_data.size();
        m_data.push_back(comp);
        m_alive.push_back(true);
        m_index[id.index] = idx;
        m_entity_at.push_back(id);
        return m_data[idx];
    }

    void remove(EntityId id) {
        auto it = m_index.find(id.index);
        if (it == m_index.end()) return;
        usize idx = it->second;
        // Swap-remove to keep data dense.
        usize last = m_data.size() - 1;
        if (idx != last) {
            m_data[idx] = std::move(m_data[last]);
            m_alive[idx] = m_alive[last];
            EntityId last_id = m_entity_at[last];
            m_index[last_id.index] = idx;
            m_entity_at[idx] = last_id;
        }
        m_data.pop_back();
        m_alive.pop_back();
        m_entity_at.pop_back();
        m_index.erase(it);
    }

    // Iterate over all live components (data-oriented, cache-friendly).
    using iterator = typename std::vector<T>::iterator;
    iterator begin() { return m_data.begin(); }
    iterator end() { return m_data.end(); }

    [[nodiscard]] usize size() const { return m_data.size(); }

private:
    std::vector<T> m_data;          // densely packed component data
    std::vector<bool> m_alive;      // parallel alive flags
    std::unordered_map<u32, usize> m_index;  // entity index -> data offset
    std::vector<EntityId> m_entity_at;       // data offset -> entity id
};

} // namespace fadub
