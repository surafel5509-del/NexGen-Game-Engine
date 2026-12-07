#include "nexgen/scene/scene.h"

#include "nexgen/core/version.h"

#include <fstream>

namespace nexgen {
namespace core {
namespace scene {

Scene::Scene(std::string name) : name_(std::move(name)) {}

ecs::Entity Scene::createEntity(const std::string& name) {
    const ecs::Entity e = world_.createEntity();
    world_.addComponent<ecs::Transform>(e);
    auto& n = world_.addComponent<ecs::Name>(e);
    n.value = name;
    return e;
}

void Scene::destroyEntity(ecs::Entity e) {
    world_.destroyEntity(e);
}

void Scene::setParent(ecs::Entity child, ecs::Entity parent) {
    world_.setParent(child, parent);
}

std::string Scene::toJson() const {
    serialization::JsonValue root = serialization::JsonValue::objectValue();
    root["format"]  = serialization::JsonValue::stringValue("nexgen-scene");
    root["version"] = serialization::JsonValue::numberValue(1.0);
    root["engine"]  = serialization::JsonValue::stringValue(Version::current().toString());
    root["name"]    = serialization::JsonValue::stringValue(name_);

    serialization::JsonValue ents = serialization::JsonValue::arrayValue();
    for (ecs::Entity e : world_.entities()) {
        serialization::JsonValue ent = serialization::JsonValue::objectValue();
        ent["id"] = serialization::JsonValue::numberValue(static_cast<double>(e));

        if (const auto* n = world_.getComponent<ecs::Name>(e))
            ent["name"] = serialization::JsonValue::stringValue(n->value);

        if (const auto* t = world_.getComponent<ecs::Transform>(e)) {
            serialization::JsonValue tj = serialization::JsonValue::objectValue();
            tj["x"]  = serialization::JsonValue::numberValue(t->position.x);
            tj["y"]  = serialization::JsonValue::numberValue(t->position.y);
            tj["r"]  = serialization::JsonValue::numberValue(t->rotation);
            tj["sx"] = serialization::JsonValue::numberValue(t->scale.x);
            tj["sy"] = serialization::JsonValue::numberValue(t->scale.y);
            ent["transform"] = std::move(tj);
        }

        const ecs::Entity parent = world_.getParent(e);
        if (parent != ecs::kNullEntity)
            ent["parent"] = serialization::JsonValue::numberValue(static_cast<double>(parent));

        ents.push(ent);
    }
    root["entities"] = std::move(ents);
    return serialization::writeJson(root);
}

bool Scene::fromJson(const std::string& json) {
    serialization::JsonValue root;
    if (!serialization::parseJson(json, root) || !root.isObject())
        return false;

    if (const auto* nm = root.find("name"))
        name_ = nm->asString();

    world_.clear();

    // First pass: recreate entities + components, mapping old id -> new id.
    std::unordered_map<uint64_t, ecs::Entity> idMap;
    if (const auto* ents = root.find("entities")) {
        for (const auto& ent : ents->asArray()) {
            const double oldId = ent.find("id") ? ent.find("id")->asNumber() : 0.0;
            const ecs::Entity e = world_.createEntity();
            idMap[static_cast<uint64_t>(oldId)] = e;

            if (const auto* nm = ent.find("name"))
                world_.addComponent<ecs::Name>(e).value = nm->asString();
            else
                world_.addComponent<ecs::Name>(e);

            if (const auto* tj = ent.find("transform")) {
                auto& t = world_.addComponent<ecs::Transform>(e);
                if (const auto* x = tj->find("x"))  t.position.x = static_cast<float>(x->asNumber());
                if (const auto* y = tj->find("y"))  t.position.y = static_cast<float>(y->asNumber());
                if (const auto* r = tj->find("r"))  t.rotation   = static_cast<float>(r->asNumber());
                if (const auto* sx = tj->find("sx")) t.scale.x    = static_cast<float>(sx->asNumber());
                if (const auto* sy = tj->find("sy")) t.scale.y    = static_cast<float>(sy->asNumber());
            } else {
                world_.addComponent<ecs::Transform>(e);
            }
        }
        // Second pass: restore hierarchy.
        for (const auto& ent : ents->asArray()) {
            const auto* parentField = ent.find("parent");
            if (!parentField) continue;
            const uint64_t oldId = static_cast<uint64_t>(ent.find("id")->asNumber());
            const uint64_t oldParent = static_cast<uint64_t>(parentField->asNumber());
            auto it = idMap.find(oldId);
            auto pit = idMap.find(oldParent);
            if (it != idMap.end() && pit != idMap.end())
                world_.setParent(it->second, pit->second);
        }
    }
    return true;
}

bool Scene::save(const std::string& path) const {
    std::ofstream out(path, std::ios::binary);
    if (!out) return false;
    out << toJson();
    return static_cast<bool>(out);
}

bool Scene::load(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return false;
    std::string content((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    return fromJson(content);
}

} // namespace scene
} // namespace core
} // namespace nexgen
