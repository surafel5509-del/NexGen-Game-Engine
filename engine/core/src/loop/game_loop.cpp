#include "nexgen/core/loop/game_loop.h"
#include <algorithm>

namespace nexgen {
namespace core {

void GameLoop::step() {
    const double now = clock_();
    if (!started_) {
        last_ = now;
        started_ = true;
    }
    double frameTime = now - last_;
    last_ = now;
    if (frameTime > config_.maxFrameTime)
        frameTime = config_.maxFrameTime;

    accumulator_ += frameTime;

    while (accumulator_ >= config_.fixedDt) {
        update_(config_.fixedDt);
        accumulator_ -= config_.fixedDt;
        ++updateCount_;
    }

    const double alpha = accumulator_ / config_.fixedDt;
    render_(alpha);
    ++renderCount_;
}

void GameLoop::runFor(double seconds) {
    const double start = clock_();
    while (clock_() - start < seconds) {
        step();
    }
}

} // namespace core
} // namespace nexgen
