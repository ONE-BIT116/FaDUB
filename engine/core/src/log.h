#pragma once

#include <string>
#include <string_view>

#include "core_types.h"

namespace fadub {

enum class LogLevel {
    Debug,
    Info,
    Warn,
    Error,
    Fatal,
};

// Format and write a log message. Thread-safe.
void log(LogLevel level, std::string_view tag, std::string_view message);

// Convenience printf-style logging.
void logf(LogLevel level, std::string_view tag,
          const char* fmt, ...);

} // namespace fadub
