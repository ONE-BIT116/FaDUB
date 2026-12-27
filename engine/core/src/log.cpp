#include "log.h"

#include <cstdarg>
#include <cstdio>
#include <mutex>
#include <ctime>

namespace fadub {

static const char* level_prefix(LogLevel level) {
    switch (level) {
        case LogLevel::Debug: return "DEBUG";
        case LogLevel::Info:  return "INFO ";
        case LogLevel::Warn:  return "WARN ";
        case LogLevel::Error: return "ERROR";
        case LogLevel::Fatal: return "FATAL";
    }
    return "???? ";
}

static std::mutex log_mutex;

void log(LogLevel level, std::string_view tag, std::string_view message) {
    std::lock_guard<std::mutex> lock(log_mutex);
    std::time_t now = std::time(nullptr);
    std::tm tm{};
#if defined(_WIN32)
    localtime_s(&tm, &now);
#else
    localtime_r(&now, &tm);
#endif
    char time_buf[32];
    std::strftime(time_buf, sizeof(time_buf), "%H:%M:%S", &tm);
    std::printf("[%s] %-5s [%.*s] %.*s\n", time_buf, level_prefix(level),
                (int)tag.size(), tag.data(), (int)message.size(), message.data());
    std::fflush(stdout);
}

void logf(LogLevel level, std::string_view tag, const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    char buf[1024];
    int n = std::vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    if (n < 0) n = 0;
    if (n >= (int)sizeof(buf)) n = (int)sizeof(buf) - 1;
    log(level, tag, std::string_view(buf, (usize)n));
}

} // namespace fadub
