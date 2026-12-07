#include "nexgen/core/loop/clock.h"

#include <thread>

namespace nexgen {
namespace core {

void Clock::sleepFor(double seconds) {
    std::this_thread::sleep_for(std::chrono::duration<double>(seconds));
}

} // namespace core
} // namespace nexgen
