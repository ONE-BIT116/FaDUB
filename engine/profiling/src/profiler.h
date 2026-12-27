#pragma once

#include <string>
#include <unordered_map>
#include <vector>
#include <deque>
#include <chrono>
#include <cstdint>

#include "core_types.h"

namespace fadub {

using Clock = std::chrono::steady_clock;
using TimePoint = Clock::time_point;
using Seconds = std::chrono::duration<f64>;

// A single named timing measurement.
struct ProfileSample {
    std::string name;
    f64 last_ms = 0.0;      // last measured duration (ms)
    f64 min_ms = 0.0;
    f64 max_ms = 0.0;
    f64 avg_ms = 0.0;
    u64 count = 0;
    f64 total_ms = 0.0;
};

// A scoped timer: starts on construction, stops on destruction, accumulates
// into the named profile sample. Non-copyable, movable.
class ScopedTimer {
public:
    explicit ScopedTimer(ProfileSample& sample);
    ~ScopedTimer();

    ScopedTimer(const ScopedTimer&) = delete;
    ScopedTimer& operator=(const ScopedTimer&) = delete;
    ScopedTimer(ScopedTimer&&) = default;
    ScopedTimer& operator=(ScopedTimer&&) = default;

private:
    ProfileSample* m_sample;
    TimePoint m_start;
};

// The profiler: named samples updated each frame/tick, plus a rolling history
// for frame-time and tick-time graphs.
class Profiler {
public:
    Profiler();
    ~Profiler();

    [[nodiscard]] ProfileSample& sample(std::string_view name);
    [[nodiscard]] ProfileSample const* find_sample(std::string_view name) const;

    // Begin a named timed block; returns a guard that stops the timer on scope
    // exit. Use via: auto guard = profiler.timer("tick");
    [[nodiscard]] ScopedTimer timer(std::string_view name);

    // Record a discrete sample value (not a duration) for counters like
    // entity counts, draw calls, etc.
    void record(std::string_view name, f64 value);

    // Frame bookkeeping: call at end of each frame to finalize rolling averages
    // and push history points.
    void end_frame();

    [[nodiscard]] std::deque<f64> const& frame_time_history() const {
        return m_frame_time_ms;
    }
    [[nodiscard]] std::deque<f64> const& tick_time_history() const {
        return m_tick_time_ms;
    }
    [[nodiscard]] usize history_size() const { return m_history_size; }

private:
    void update_sample(ProfileSample& s, f64 ms);

    std::unordered_map<std::string, ProfileSample> m_samples;
    std::deque<f64> m_frame_time_ms;
    std::deque<f64> m_tick_time_ms;
    usize m_history_size = 300;
    TimePoint m_frame_start;
};

} // namespace fadub
