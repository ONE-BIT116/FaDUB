#include "timestep.h"

#include <algorithm>

namespace fadub {

FixedTimestep::FixedTimestep(f64 target_ups)
    : m_tick_dt(1.0 / target_ups) {}

f64 FixedTimestep::update(f64 dt_seconds) {
    if (m_paused && !m_pending_step) {
        m_interpolation = 0.0;
        return 0.0;
    }

    f64 scaled_dt = dt_seconds * m_speed;
    m_accumulator += scaled_dt;

    // Cap accumulator to prevent spiral of death.
    f64 max_accum = m_tick_dt * (f64)m_max_accumulator_ticks;
    if (m_accumulator > max_accum) {
        m_accumulator = max_accum;
    }

    m_interpolation = m_accumulator / m_tick_dt;
    if (m_interpolation > 1.0) m_interpolation = 1.0;
    return m_interpolation;
}

void FixedTimestep::consume_tick() {
    m_accumulator -= m_tick_dt;
    if (m_accumulator < 0.0) m_accumulator = 0.0;
    m_tick_count += 1;
    m_pending_step = false;
}

void FixedTimestep::set_paused(bool paused) {
    m_paused = paused;
    if (!paused) m_pending_step = false;
}

void FixedTimestep::set_speed(f64 speed) {
    m_speed = speed < 0.0 ? 0.0 : speed;
}

void FixedTimestep::step_one() {
    m_pending_step = true;
}

} // namespace fadub
