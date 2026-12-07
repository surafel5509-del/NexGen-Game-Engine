#include "nexgen/core/engine.h"
#include "nexgen/core/logging.h"

#include <string>

namespace nexgen {
namespace core {

Engine::Engine() = default;

Engine& Engine::instance() {
    static Engine s;
    return s;
}

bool Engine::initialize() {
    return initialize(InitParams{});
}

bool Engine::initialize(const InitParams& params) {
    if (state_ == State::Running) return true; // idempotent

    state_ = State::Initializing;
    params_ = params;

    if (params_.enable_logging) {
        log_info("Engine", "Initializing " + name() + " v" + versionString());
    }

    // Phase 1: no subsystems yet.  Core is ready as soon as version/state
    // are established.  Subsequent phases flip subsystems on here.
    state_ = State::Running;
    log_info("Engine", "Engine ready.");
    return true;
}

void Engine::shutdown() {
    if (state_ == State::Shutdown) return;
    log_info("Engine", "Shutting down.");
    state_ = State::Shutdown;
}

} // namespace core
} // namespace nexgen
