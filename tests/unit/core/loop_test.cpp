#include "nexgen/core/loop/game_loop.h"
#include "test_framework.h"

#include <vector>

using namespace nexgen::core;

NEXGEN_TEST(game_loop_fixed_timestep) {
    double t = 0.0;
    auto clock = [&]() { return t; };
    std::vector<double> updates;
    GameLoop loop({1.0 / 60.0, 0.25},
                  [&](double dt) { updates.push_back(dt); },
                  [](double) {},
                  clock);

    loop.step(); // first step just initializes the clock (no update)
    const double dt = 1.0 / 60.0;
    for (int i = 0; i < 60; ++i) {
        t += dt;        // each frame advances exactly one fixed step
        loop.step();    // -> exactly one update, one render
    }
    NEXGEN_CHECK_EQ(loop.updateCount(), 60u);
    NEXGEN_CHECK_EQ(loop.renderCount(), 61u); // 1 init + 60
    NEXGEN_CHECK_EQ(updates.size(), 60u);
    NEXGEN_CHECK(std::abs(updates[0] - dt) < 1e-9);
}

NEXGEN_TEST(game_loop_clamps_long_frame) {
    double t = 0.0;
    auto clock = [&]() { return t; };
    int updates = 0;
    GameLoop loop({1.0 / 60.0, 0.25},
                  [&](double) { ++updates; },
                  [](double) {},
                  clock);
    loop.step(); // initialize (last_ = 0)
    t = 10.0;    // huge gap; must be clamped to 0.25s => <= 15 updates
    loop.step();
    NEXGEN_CHECK(updates <= 15);
    NEXGEN_CHECK(updates >= 1);
}
