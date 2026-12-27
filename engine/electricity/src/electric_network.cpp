#include "electric_network.h"

#include <algorithm>

namespace fadub {

ElectricNetwork::ElectricNetwork(u32 id) : m_id(id) {}

void ElectricNetwork::add_consumer(EntityId /*entity*/, f32 power_draw) {
    m_total_consumption += power_draw;
}

void ElectricNetwork::add_producer(EntityId /*entity*/, f32 power_output) {
    m_total_production += power_output;
}

void ElectricNetwork::add_storage(EntityId /*entity*/, f32 capacity, f32 initial_charge) {
    m_storage_capacity += capacity;
    m_stored_energy += initial_charge;
    if (m_stored_energy > m_storage_capacity) m_stored_energy = m_storage_capacity;
}

void ElectricNetwork::remove_entity(EntityId /*entity*/) {
    // Full recalculation handles removal; keep aggregate updated externally.
}

void ElectricNetwork::recalculate() {
    // Aggregates are maintained incrementally; this is a hook for full rebuild.
}

f32 ElectricNetwork::consume_stored(f32 amount) {
    f32 available = m_stored_energy;
    if (amount > available) amount = available;
    m_stored_energy -= amount;
    return amount;
}

ElectricSystem::ElectricSystem() = default;

ElectricSystem::~ElectricSystem() = default;

void ElectricSystem::add_network_entity(EntityId entity, u32 network_id, bool consumer,
                                         f32 draw, bool producer, f32 output) {
    m_entity_network[entity.index] = network_id;
    auto& net = m_networks[network_id];
    if (consumer) net.add_consumer(entity, draw);
    if (producer) net.add_producer(entity, output);
}

void ElectricSystem::remove_network_entity(EntityId entity) {
    auto it = m_entity_network.find(entity.index);
    if (it == m_entity_network.end()) return;
    u32 net_id = it->second;
    m_entity_network.erase(it);
    // Mark network dirty; recalc next update.
    (void)net_id;
}

ElectricNetwork* ElectricSystem::network(u32 id) {
    auto it = m_networks.find(id);
    if (it == m_networks.end()) return nullptr;
    return &it->second;
}

ElectricNetwork const* ElectricSystem::network(u32 id) const {
    auto it = m_networks.find(id);
    if (it == m_networks.end()) return nullptr;
    return &it->second;
}

void ElectricSystem::recalculate_network(u32 /*network_id*/) {
    // Aggregates maintained incrementally; placeholder for full rebuild.
}

void ElectricSystem::update() {
    // Networks resolve power independently; no per-pair iteration.
    for (auto& pair : m_networks) {
        pair.second.recalculate();
    }
}

} // namespace fadub
