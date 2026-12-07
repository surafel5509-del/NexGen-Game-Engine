#include "nexgen/core/engine.h"
#include "nexgen/core/version.h"
#include "test_framework.h"

#include <string>

NEXGEN_TEST(engine_initialize_transitions_to_running) {
    auto& e = nexgen::core::Engine::instance();
    NEXGEN_CHECK(e.initialize());
    NEXGEN_CHECK(e.isRunning());
    NEXGEN_CHECK_EQ(static_cast<int>(e.state()),
                    static_cast<int>(nexgen::core::Engine::State::Running));
    NEXGEN_CHECK_EQ(e.version().major, 0);
    NEXGEN_CHECK_EQ(e.version().minor, 1);
    NEXGEN_CHECK_EQ(e.version().patch, 0);
    NEXGEN_CHECK_EQ(e.versionString(), std::string("0.1.0-alpha"));
    NEXGEN_CHECK_EQ(e.name(), std::string("NextGen 2D Engine"));
}

NEXGEN_TEST(engine_initialize_is_idempotent) {
    auto& e = nexgen::core::Engine::instance();
    NEXGEN_CHECK(e.initialize());
    NEXGEN_CHECK(e.isRunning());
    // Second initialize must not error / must stay running.
    NEXGEN_CHECK(e.initialize());
    NEXGEN_CHECK(e.isRunning());
    e.shutdown();
    NEXGEN_CHECK_EQ(static_cast<int>(e.state()),
                    static_cast<int>(nexgen::core::Engine::State::Shutdown));
}

NEXGEN_TEST(engine_version_matches_current) {
    auto& e = nexgen::core::Engine::instance();
    NEXGEN_CHECK(e.version() == nexgen::core::Version::current());
    e.shutdown();
}
