#ifndef NEXGEN_CORE_ENGINE_H
#define NEXGEN_CORE_ENGINE_H

#include "nexgen/core/api.h"
#include "nexgen/core/version.h"

#include <string>

namespace nexgen {
namespace core {

// ---------------------------------------------------------------------------
// Engine: Phase-1 application/lifecycle entry point.
//
// This is intentionally minimal.  It owns the single runtime lifecycle state
// machine (Uninitialized -> Initializing -> Running <-> Paused -> Shutdown) and
// exposes the compiled version.  Later phases (ECS, renderer, physics, ...)
// will be wired in here behind the same interface, so callers (and the JNI
// bridge) never change.
//
// It is a Meyers singleton for now.  When dependency injection is needed
// (editor vs. device runtime), the constructor will be made public and an
// explicit owner introduced; the public surface is already injection-friendly.
// ---------------------------------------------------------------------------
class NEXGEN_API Engine {
public:
    enum class State { Uninitialized, Initializing, Running, Paused, Shutdown };

    struct InitParams {
        InitParams() = default;
        std::string app_name = "NextGen Application";
        uint32_t target_fps  = 60;
        bool enable_logging  = true;
    };

    static Engine& instance();

    bool initialize();
    bool initialize(const InitParams& params);
    void shutdown();

    State state() const { return state_; }
    bool isRunning() const { return state_ == State::Running; }

    Version version() const { return Version::current(); }
    std::string versionString() const { return Version::current().toString(); }
    std::string name() const { return "NextGen 2D Engine"; }

private:
    Engine();
    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;

    State state_ = State::Uninitialized;
    InitParams params_;
};

} // namespace core
} // namespace nexgen

#endif // NEXGEN_CORE_ENGINE_H
