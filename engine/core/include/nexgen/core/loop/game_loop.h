#ifndef NEXGEN_CORE_LOOP_GAME_LOOP_H
#define NEXGEN_CORE_LOOP_GAME_LOOP_H

#include <functional>
#include <cstddef>

namespace nexgen {
namespace core {

// Fixed-timestep game loop with an interpolation alpha for rendering.
//
// The accumulator pattern keeps the simulation deterministic and stable
// regardless of display refresh rate. `update(dt)` is called zero or more times
// per frame with the fixed step; `render(alpha)` is called exactly once per
// frame (alpha in [0,1) is the fraction into the next fixed step).
//
// The time source is injected so the loop is fully testable without real time.
class GameLoop {
public:
    struct Config {
        double fixedDt       = 1.0 / 60.0; // simulation step (seconds)
        double maxFrameTime  = 0.25;        // clamp to avoid spiral-of-death
    };

    using UpdateFn = std::function<void(double dt)>;
    using RenderFn = std::function<void(double alpha)>;
    using ClockFn  = std::function<double()>; // returns seconds

    GameLoop(Config config,
             UpdateFn update,
             RenderFn render,
             ClockFn clock)
        : config_(config), update_(std::move(update)),
          render_(std::move(render)), clock_(std::move(clock)) {}

    // Advance exactly one frame using the injected clock.
    void step();

    // Convenience: drive the loop for `seconds` of simulated time. Useful for
    // headless/test runs where a real display is absent.
    void runFor(double seconds);

    size_t updateCount() const { return updateCount_; }
    size_t renderCount() const { return renderCount_; }

private:
    Config config_;
    UpdateFn update_;
    RenderFn render_;
    ClockFn  clock_;

    double last_ = 0.0;
    double accumulator_ = 0.0;
    bool   started_ = false;
    size_t updateCount_ = 0;
    size_t renderCount_ = 0;
};

} // namespace core
} // namespace nexgen

#endif // NEXGEN_CORE_LOOP_GAME_LOOP_H
