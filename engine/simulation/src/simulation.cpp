#include "simulation.h"

#include <algorithm>

namespace fadub {

Simulation::Simulation() = default;

Simulation::~Simulation() = default;

f64 Simulation::update(f64 dt_seconds) {
    f64 interp = m_timestep.update(dt_seconds);
    while (m_timestep.should_tick()) {
        tick();
        m_timestep.consume_tick();
    }
    return interp;
}

void Simulation::tick() {
    Tick tick = m_timestep.tick_count() + 1;

    // Apply commands scheduled for this tick (deterministic phase).
    apply_commands(tick);

    // Apply pending wake requests.
    m_sleep_wake.apply_wakes();

    // Run all registered simulation systems over active entities.
    for (SimSystem const& sys : m_systems) {
        sys(*this, tick);
    }
}

void Simulation::register_system(SimSystem sys) {
    m_systems.push_back(std::move(sys));
}

void Simulation::queue_command(SimCommand cmd) {
    m_command_queue.push_back(cmd);
}

void Simulation::apply_commands(Tick up_to_tick) {
    while (!m_command_queue.empty() && m_command_queue.front().tick <= up_to_tick) {
        SimCommand cmd = m_command_queue.front();
        m_command_queue.pop_front();
        // Commands are applied in queue order. Game systems interpret them.
        (void)cmd;
    }
}

bool SleepWakeManager::is_active(EntityId id) const {
    auto it = m_active_set.find(id.index);
    return it != m_active_set.end() && it->second;
}

bool SleepWakeManager::is_sleeping(EntityId id) const {
    return !is_active(id);
}

void SleepWakeManager::wake(EntityId id) {
    if (is_active(id)) return;
    m_active.push_back(id);
    m_active_set[id.index] = true;
}

void SleepWakeManager::sleep(EntityId id) {
    auto it = m_active_set.find(id.index);
    if (it == m_active_set.end() || !it->second) return;
    it->second = false;
    // Remove from active vector (lazy: mark; actual compaction optional).
    m_active.erase(std::remove(m_active.begin(), m_active.end(), id), m_active.end());
}

void SleepWakeManager::request_wake(EntityId id) {
    m_wake_queue.push_back(id);
}

void SleepWakeManager::apply_wakes() {
    while (!m_wake_queue.empty()) {
        EntityId id = m_wake_queue.front();
        m_wake_queue.pop_front();
        wake(id);
    }
}

} // namespace fadub
