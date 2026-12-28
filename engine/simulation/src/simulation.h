#pragma once

#include <functional>
#include <vector>
#include <unordered_map>
#include <deque>

#include "core_types.h"
#include "timestep.h"

namespace fadub {

// A simulation command applied during the command phase of a tick. Commands are
// applied deterministically in the order they were queued.
struct SimCommand {
    u64 tick = 0;            // tick at which the command should be applied
    u32 type = 0;            // command type (game-defined)
    u64 payload = 0;         // opaque payload (game-defined)
};

// A simulation "system": a callback that runs each tick over active entities.
using SimSystem = std::function<void(class Simulation&, Tick)>;

// Sleep/wake manager: tracks which entities are active (updating each tick)
// vs sleeping (skipped until woken by an event).
class SleepWakeManager {
public:
    SleepWakeManager() = default;

    [[nodiscard]] bool is_active(EntityId id) const;
    [[nodiscard]] bool is_sleeping(EntityId id) const;

    // Activate an entity (it will update each tick).
    void wake(EntityId id);
    // Put an entity to sleep (skip updates until woken).
    void sleep(EntityId id);

    // Queue an entity to wake at the start of the next tick.
    void request_wake(EntityId id);

    // Apply all pending wake requests. Call at start of tick.
    void apply_wakes();

    // Iterate active entities (copy of current active set).
    [[nodiscard]] std::vector<EntityId> const& active_entities() const {
        return m_active;
    }

private:
    std::vector<EntityId> m_active;          // entities updating each tick
    std::unordered_map<u32, bool> m_active_set;  // index -> true
    std::deque<EntityId> m_wake_queue;       // pending wakeups
};

// The simulation driver. Holds the fixed timestep, registered systems, and the
// active/sleeping entity partition. Game logic is added via register_system.
class Simulation {
public:
    Simulation();
    ~Simulation();

    // Feed real elapsed time; runs as many ticks as needed. Returns the render
    // interpolation factor.
    f64 update(f64 dt_seconds);

    // Run a single tick manually (used when stepping/paused).
    void tick();

    [[nodiscard]] FixedTimestep const& timestep() const { return m_timestep; }
    [[nodiscard]] FixedTimestep& timestep() { return m_timestep; }
    [[nodiscard]] Tick current_tick() const { return m_timestep.tick_count(); }

    [[nodiscard]] SleepWakeManager& sleep_wake() { return m_sleep_wake; }
    [[nodiscard]] SleepWakeManager const& sleep_wake() const { return m_sleep_wake; }

    void register_system(SimSystem sys);
    [[nodiscard]] std::vector<SimSystem> const& systems() const { return m_systems; }

    // Queue a command to be applied at a given tick (deterministic order).
    void queue_command(SimCommand cmd);
    // Apply all queued commands up to and including the given tick.
    void apply_commands(Tick up_to_tick);

    [[nodiscard]] usize active_entity_count() const {
        return m_sleep_wake.active_entities().size();
    }

private:
    FixedTimestep m_timestep;
    std::vector<SimSystem> m_systems;
    SleepWakeManager m_sleep_wake;
    std::deque<SimCommand> m_command_queue;
};

} // namespace fadub
