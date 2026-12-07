#ifndef NEXGEN_CORE_LOGGING_H
#define NEXGEN_CORE_LOGGING_H

#include <string>
#include <string_view>
#include <functional>

namespace nexgen {
namespace core {

// ---------------------------------------------------------------------------
// Lightweight, dependency-free logging facade.
//
// Design notes (see ADR-0002 / rule #8 "avoid unnecessary global state"):
//   * There is exactly one logger instance (a Meyers singleton).  It owns no
//     engine state and can be fully replaced via setSink() for tests or for
//     routing into the Android logcat / editor console.
//   * On Android it routes to __android_log_print; on every other platform it
//     writes a formatted line to stderr.  Both are chosen at compile time.
//   * Levels follow the usual Trace..Fatal ladder; messages below the
//     configured minimum are dropped.
// ---------------------------------------------------------------------------
enum class LogLevel : int {
    Trace = 0,
    Debug = 1,
    Info  = 2,
    Warn  = 3,
    Error = 4,
    Fatal = 5
};

using LogSink = std::function<void(LogLevel level,
                                   std::string_view tag,
                                   std::string_view message)>;

class Logger {
public:
    static Logger& instance();

    void setSink(LogSink sink);
    void setLevel(LogLevel level) { min_level_ = level; }
    LogLevel level() const { return min_level_; }

    void log(LogLevel level, std::string_view tag, std::string_view message);

    void trace(std::string_view tag, std::string_view m) { log(LogLevel::Trace, tag, m); }
    void debug(std::string_view tag, std::string_view m) { log(LogLevel::Debug, tag, m); }
    void info (std::string_view tag, std::string_view m) { log(LogLevel::Info,  tag, m); }
    void warn (std::string_view tag, std::string_view m) { log(LogLevel::Warn,  tag, m); }
    void error(std::string_view tag, std::string_view m) { log(LogLevel::Error, tag, m); }
    void fatal(std::string_view tag, std::string_view m) { log(LogLevel::Fatal, tag, m); }

private:
    Logger();
    LogSink sink_;
    LogLevel min_level_;
};

// Convenience free functions (use the singleton).
void log_trace (std::string_view tag, std::string_view msg);
void log_debug (std::string_view tag, std::string_view msg);
void log_info  (std::string_view tag, std::string_view msg);
void log_warn  (std::string_view tag, std::string_view msg);
void log_error (std::string_view tag, std::string_view msg);
void log_fatal (std::string_view tag, std::string_view msg);

} // namespace core
} // namespace nexgen

#endif // NEXGEN_CORE_LOGGING_H
