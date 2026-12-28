#include "profiler.h"

#include <algorithm>

namespace fadub {

ScopedTimer::ScopedTimer(ProfileSample& sample)
    : m_sample(&sample), m_start(Clock::now()) {}

ScopedTimer::~ScopedTimer() {
    if (!m_sample) return;
    f64 ms = std::chrono::duration<f64, std::milli>(Clock::now() - m_start).count();
    m_sample->count += 1;
    m_sample->total_ms += ms;
    m_sample->avg_ms = m_sample->total_ms / (f64)m_sample->count;
    if (m_sample->count == 1 || ms < m_sample->min_ms) m_sample->min_ms = ms;
    if (ms > m_sample->max_ms) m_sample->max_ms = ms;
    m_sample->last_ms = ms;
}

Profiler::Profiler() {
    m_frame_start = Clock::now();
}

Profiler::~Profiler() = default;

ProfileSample& Profiler::sample(std::string_view name) {
    auto it = m_samples.find(std::string(name));
    if (it == m_samples.end()) {
        ProfileSample s;
        s.name = std::string(name);
        it = m_samples.emplace(std::string(name), std::move(s)).first;
    }
    return it->second;
}

ProfileSample const* Profiler::find_sample(std::string_view name) const {
    auto it = m_samples.find(std::string(name));
    if (it == m_samples.end()) return nullptr;
    return &it->second;
}

ScopedTimer Profiler::timer(std::string_view name) {
    return ScopedTimer(sample(name));
}

void Profiler::record(std::string_view name, f64 value) {
    ProfileSample& s = sample(name);
    s.last_ms = value;
    s.count += 1;
    s.total_ms += value;
    s.avg_ms = s.total_ms / (f64)s.count;
    if (s.count == 1 || value < s.min_ms) s.min_ms = value;
    if (value > s.max_ms) s.max_ms = value;
}

void Profiler::end_frame() {
    f64 frame_ms = std::chrono::duration<f64, std::milli>(
                       Clock::now() - m_frame_start).count();
    m_frame_start = Clock::now();

    m_frame_time_ms.push_back(frame_ms);
    if (m_frame_time_ms.size() > m_history_size) {
        m_frame_time_ms.pop_front();
    }
}

} // namespace fadub
