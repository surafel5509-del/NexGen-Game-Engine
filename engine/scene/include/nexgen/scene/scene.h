#ifndef NEXGEN_SCENE_SCENE_H
#define NEXGEN_SCENE_SCENE_H

#include "nexgen/ecs/entity.h"
#include "nexgen/ecs/world.h"
#include "nexgen/serialization/json.h"

#include <memory>
#include <string>

namespace nexgen {
namespace core {
namespace scene {

// A Scene owns an ECS World and adds hierarchy + (de)serialization.
//
// Serialization format is versioned JSON (see toJson/fromJson) so project files
// remain backward-compatible as the engine grows (ADR-0007 / rule #15). Only the
// components we currently have (Transform, Name) are serialized; additional
// component types are added here as the engine gains them.
class Scene {
public:
    explicit Scene(std::string name);

    const std::string& name() const { return name_; }
    ecs::World&       world() { return world_; }
    const ecs::World& world() const { return world_; }

    ecs::Entity createEntity(const std::string& name = "");
    void        destroyEntity(ecs::Entity e);
    void        setParent(ecs::Entity child, ecs::Entity parent);

    // Serialization (versioned).
    std::string toJson() const;
    bool        fromJson(const std::string& json);
    bool        save(const std::string& path) const;
    bool        load(const std::string& path);

private:
    std::string  name_;
    ecs::World   world_;
};

} // namespace scene
} // namespace core
} // namespace nexgen

#endif // NEXGEN_SCENE_SCENE_H
