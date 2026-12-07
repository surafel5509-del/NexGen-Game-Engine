#include "nexgen/core/logging.h"
#include "nexgen/core/build_config.h"

#include <cstdio>

#ifdef NEXGEN_PLATFORM_ANDROID
    #include <android/log.h>
#endif

namespace nexgen {
namespace core {

namespace {

const char* level_name(LogLevel l) {
    switch (l) {
        case LogLevel::Trace: return "TRACE";
        case LogLevel::Debug: return "DEBUG";
        case LogLevel::Info:  return "INFO";
        case LogLevel::Warn:  return "WARN";
        case LogLevel::Error: return "ERROR";
        case LogLevel::Fatal: return "FATAL";
    }
    return "?";
}

void default_sink(LogLevel level, std::string_view tag, std::string_view message) {
#ifdef NEXGEN_PLATFORM_ANDROID
    int prio = ANDROID_LOG_UNKNOWN;
    switch (level) {
        case LogLevel::Trace: prio = ANDROID_LOG_VERBOSE; break;
        case LogLevel::Debug: prio = ANDROID_LOG_DEBUG;   break;
        case LogLevel::Info:  prio = ANDROID_LOG_INFO;    break;
        case LogLevel::Warn:  prio = ANDROID_LOG_WARN;    break;
        case LogLevel::Error: prio = ANDROID_LOG_ERROR;   break;
        case LogLevel::Fatal: prio = ANDROID_LOG_FATAL;   break;
    }
    const char* tag_c = tag.empty() ? "NexGen" : tag.data();
    __android_log_print(prio, tag_c, "%.*s",
                        static_cast<int>(message.size()), message.data());
#else
    std::fprintf(stderr, "[%s] %.*s: %.*s\n",
                 level_name(level),
                 static_cast<int>(tag.size()), tag.data(),
                 static_cast<int>(message.size()), message.data());
    std::fflush(stderr);
#endif
}

} // namespace

Logger::Logger() : sink_(default_sink), min_level_(LogLevel::Debug) {}

Logger& Logger::instance() {
    static Logger s;
    return s;
}

void Logger::setSink(LogSink sink) { sink_ = std::move(sink); }

void Logger::log(LogLevel level, std::string_view tag, std::string_view message) {
    if (static_cast<int>(level) < static_cast<int>(min_level_)) return;
    if (sink_) sink_(level, tag, message);
}

void log_trace (std::string_view t, std::string_view m) { Logger::instance().trace(t, m); }
void log_debug (std::string_view t, std::string_view m) { Logger::instance().debug(t, m); }
void log_info  (std::string_view t, std::string_view m) { Logger::instance().info(t,  m); }
void log_warn  (std::string_view t, std::string_view m) { Logger::instance().warn(t,  m); }
void log_error (std::string_view t, std::string_view m) { Logger::instance().error(t, m); }
void log_fatal (std::string_view t, std::string_view m) { Logger::instance().fatal(t, m); }

} // namespace core
} // namespace nexgen
