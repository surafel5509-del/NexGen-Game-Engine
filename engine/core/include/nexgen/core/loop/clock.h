#ifndef NEXGEN_CORE_LOOP_CLOCK_H
#define NEXGEN_CORE_LOOP_CLOCK_H

#include <chrono>

namespace nexgen {
namespace core {

// Wall-clock time source, in seconds (double precision).
// Used by GameLoop; injectable in tests via a custom clock function.
class Clock {
public:
    using Duration = std::chrono::duration<double>;
    using TimePoint = std::chrono::time_point<std::chrono::steady_clock>;

    // Seconds since an arbitrary epoch (monotonic).
    static double now() {
        const auto t = std::chrono::steady_clock::now();
        return std::chrono::duration<double>(t.time_since_epoch()).count();
    }

    // Sleep for `seconds` (defined in clock.cpp; needs <thread>).
    static void sleepFor(double seconds);
};

} // namespace core
} // namespace nexgen

#endif // NEXGEN_CORE_LOOP_CLOCK_H
