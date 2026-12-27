#pragma once

#include "core_types.h"

namespace fadub {

// Fixed-timestep accumulator. Drives the simulation at a fixed UPS independent
// of render FPS. Provides an interpolation factor [0,1] for rendering between
// ticks.
class FixedTimestep {
public:
    // Construct with target updates per second.
    explicit FixedTimestep(f64 target_ups = 60.0);

    // Feed elapsed real time (seconds). Returns the interpolation factor for
    // the current frame (alpha between previous and current sim state).
    f64 update(f64 dt_seconds);

    // Advance one simulation tick. Returns true if a tick should run now.
    [[nodiscard]] bool should_tick() const { return m_accumulator >= m_tick_dt; }

    // Consume one tick's worth of accumulator.
    void consume_tick();

    [[nodiscard]] f64 tick_dt() const { return m_tick_dt; }
    [[nodiscard]] f64 interpolation() const { return m_interpolation; }
    [[nodiscard]] u64 tick_count() const { return m_tick_count; }

    // Simulation control.
    void set_paused(bool paused);
    [[nodiscard]] bool is_paused() const { return m_paused; }
    void set_speed(f64 speed);  // simulation speed multiplier (1.0 = normal)
    [[nodiscard]] f64 speed() const { return m_speed; }
    // Single-step one tick when paused.
    void step_one();

    // Cap the maximum accumulator to avoid spiral of death (in ticks).
    void set_max_accumulator_ticks(i32 max_ticks);
    [[nodiscard]] i32 max_accumulator_ticks() const { return m_max_accumulator_ticks; }

private:
    f64 m_tick_dt;          // seconds per tick
    f64 m_accumulator = 0.0;
    f64 m_interpolation = 0.0;
    f64 m_speed = 1.0;
    bool m_paused = false;
    bool m_pending_step = false;
    u64 m_tick_count = 0;
    i32 m_max_accumulator_ticks = 10;  // cap to prevent spiral of death
};

} // namespace fadub
