#ifndef NEXGEN_SCENE_SCENE_MANAGER_H
#define NEXGEN_SCENE_SCENE_MANAGER_H

#include "nexgen/scene/scene.h"

#include <memory>
#include <string>

namespace nexgen {
namespace core {
namespace scene {

// Tracks the active scene and supports switching. Switching is intentionally a
// simple swap for now; teardown/transition logic is added with the runtime loop
// in a later phase. Kept minimal to avoid premature lifecycle complexity.
class SceneManager {
public:
    std::shared_ptr<Scene> create(const std::string& name) {
        auto s = std::make_shared<Scene>(name);
        active_ = s;
        return s;
    }

    void setActive(std::shared_ptr<Scene> scene) { active_ = std::move(scene); }

    std::shared_ptr<Scene> active() const { return active_; }

private:
    std::shared_ptr<Scene> active_;
};

} // namespace scene
} // namespace core
} // namespace nexgen

#endif // NEXGEN_SCENE_SCENE_MANAGER_H
