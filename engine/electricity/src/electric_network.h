#pragma once

#include <vector>
#include <unordered_map>
#include <cstdint>

#include "core_types.h"

namespace fadub {

// An electric network: a connected group of producers, consumers, storage,
// and poles. Aggregates production/consumption at the network level so we
// don't iterate every producer-consumer pair each tick.
class ElectricNetwork {
public:
    ElectricNetwork() = default;
    explicit ElectricNetwork(u32 id);
    ~ElectricNetwork() = default;

    [[nodiscard]] u32 id() const { return m_id; }

    // Register a consumer/producer/storage on this network.
    void add_consumer(EntityId entity, f32 power_draw);
    void add_producer(EntityId entity, f32 power_output);
    void add_storage(EntityId entity, f32 capacity, f32 initial_charge);
    void remove_entity(EntityId entity);

    // Called each tick when the network topology changed: recompute aggregate
    // production/consumption (only for affected networks).
    void recalculate();

    [[nodiscard]] f32 total_production() const { return m_total_production; }
    [[nodiscard]] f32 total_consumption() const { return m_total_consumption; }
    [[nodiscard]] f32 net_power() const { return m_total_production - m_total_consumption; }
    [[nodiscard]] bool has_power() const { return m_total_production >= m_total_consumption || m_stored_energy > 0.0f; }

    // Consume stored energy to cover a deficit; returns energy actually supplied.
    f32 consume_stored(f32 amount);

private:
    u32 m_id;
    f32 m_total_production = 0.0f;
    f32 m_total_consumption = 0.0f;
    f32 m_stored_energy = 0.0f;
    f32 m_storage_capacity = 0.0f;
};

class ElectricSystem {
public:
    ElectricSystem();
    ~ElectricSystem();

    // Register an entity as part of the electric network.
    void add_network_entity(EntityId entity, u32 network_id, bool consumer, f32 draw,
                            bool producer, f32 output);
    void remove_network_entity(EntityId entity);

    // Recalculate only the affected networks (call after topology change).
    void recalculate_network(u32 network_id);

    [[nodiscard]] ElectricNetwork* network(u32 id);
    [[nodiscard]] ElectricNetwork const* network(u32 id) const;

    // Per-tick: resolve power for all networks (aggregate + distribute).
    void update();

private:
    std::unordered_map<u32, ElectricNetwork> m_networks;
    // entity -> network id
    std::unordered_map<u32, u32> m_entity_network;
};

} // namespace fadub
