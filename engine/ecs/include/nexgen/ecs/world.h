#ifndef NEXGEN_ECS_WORLD_H
#define NEXGEN_ECS_WORLD_H

#include "nexgen/core/math/mat4.h"
#include "nexgen/core/math/vec2.h"
#include "nexgen/ecs/components/name.h"
#include "nexgen/ecs/components/transform.h"
#include "nexgen/ecs/entity.h"

#include <algorithm>
#include <memory>
#include <typeindex>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace nexgen {
namespace core {
namespace ecs {

// ---------------------------------------------------------------------------
// World: the ECS container.
//
// - Entities are stable 64-bit ids.
// - Components are stored per-type in dense maps (sparse-set-friendly lookup by
//   entity), created lazily on first use. This keeps add/get/has O(1) and makes
//   single-component iteration trivial.
// - Hierarchy (parent/child) is tracked separately and folded into world-matrix
//   computation, so transforms support nesting (e.g. a sprite parented to a
//   moving platform) without a separate scene-graph type.
// ---------------------------------------------------------------------------
class World {
public:
    Entity createEntity() {
        Entity e = nextId_++;
        alive_.insert(e);
        return e;
    }

    void destroyEntity(Entity e) {
        if (!alive_.count(e)) return;
        for (auto& kv : stores_)
            kv.second->remove(e);
        auto it = children_.find(e);
        if (it != children_.end()) {
            for (Entity c : it->second) parent_.erase(c);
        }
        parent_.erase(e);
        children_.erase(e);
        alive_.erase(e);
    }

    bool isAlive(Entity e) const { return alive_.count(e) > 0; }

    // Enumerate all live entities (read-only). Used by serialization/scene export.
    const std::unordered_set<Entity>& entities() const { return alive_; }

    // Destroy every live entity, resetting the world.
    void clear() {
        std::vector<Entity> ids(alive_.begin(), alive_.end());
        for (Entity e : ids) destroyEntity(e);
    }

    template <class C, class... Args>
    C& addComponent(Entity e, Args&&... args) {
        auto& store = getStore<C>();
        auto it = store.data.find(e);
        if (it != store.data.end()) return it->second;
        auto res = store.data.emplace(e, C{std::forward<Args>(args)...});
        return res.first->second;
    }

    template <class C>
    C* getComponent(Entity e) {
        auto* store = findStore<C>();
        if (!store) return nullptr;
        auto it = store->data.find(e);
        return it == store->data.end() ? nullptr : &it->second;
    }

    template <class C>
    const C* getComponent(Entity e) const {
        auto* store = findStore<C>();
        if (!store) return nullptr;
        auto it = store->data.find(e);
        return it == store->data.end() ? nullptr : &it->second;
    }

    template <class C>
    bool hasComponent(Entity e) const {
        auto* store = findStore<C>();
        return store && store->data.find(e) != store->data.end();
    }

    template <class C>
    void removeComponent(Entity e) {
        auto* store = findStore<C>();
        if (store) store->data.erase(e);
    }

    // --- Hierarchy ---
    void setParent(Entity child, Entity parent) {
        if (child == parent || child == kNullEntity) return;
        auto pit = parent_.find(child);
        if (pit != parent_.end()) {
            Entity old = pit->second;
            if (old != kNullEntity) {
                auto cit = children_.find(old);
                if (cit != children_.end()) {
                    auto& v = cit->second;
                    v.erase(std::remove(v.begin(), v.end(), child), v.end());
                }
            }
        }
        parent_[child] = parent;
        if (parent != kNullEntity)
            children_[parent].push_back(child);
    }

    Entity getParent(Entity e) const {
        auto it = parent_.find(e);
        return it == parent_.end() ? kNullEntity : it->second;
    }

    const std::vector<Entity>& children(Entity e) const {
        static const std::vector<Entity> kEmpty;
        auto it = children_.find(e);
        return it == children_.end() ? kEmpty : it->second;
    }

    // World matrix = parent.world * local (root-first traversal).
    math::Mat4 worldTransform(Entity e) const {
        std::vector<Entity> chain;
        Entity cur = e;
        while (cur != kNullEntity) {
            chain.push_back(cur);
            cur = getParent(cur);
        }
        math::Mat4 m = math::Mat4::identity();
        for (auto it = chain.rbegin(); it != chain.rend(); ++it) {
            const Transform* t = getComponent<Transform>(*it);
            if (t) m = m * t->localMatrix();
        }
        return m;
    }

    // --- Component storage (type-erased, lazily created per component type) ---
private:
    struct IStore {
        virtual ~IStore() = default;
        virtual bool has(Entity e) const = 0;
        virtual void remove(Entity e) = 0;
    };

    template <class C>
    struct Store : IStore {
        std::unordered_map<Entity, C> data;
        bool has(Entity e) const override { return data.find(e) != data.end(); }
        void remove(Entity e) override { data.erase(e); }
    };

    // --- Single-component view ---
public:
    template <class C>
    struct View {
        using iterator = typename std::unordered_map<Entity, C>::iterator;
        iterator begin() { return store->data.begin(); }
        iterator end()   { return store->data.end(); }
        explicit View(Store<C>* s) : store(s) {}
        Store<C>* store;
    };

    template <class C>
    View<C> view() {
        return View<C>(&getStore<C>());
    }

private:
    template <class C>
    Store<C>& getStore() {
        auto& up = stores_[typeid(C)];
        if (!up) up = std::make_unique<Store<C>>();
        return static_cast<Store<C>&>(*up);
    }

    template <class C>
    Store<C>* findStore() const {
        auto it = stores_.find(typeid(C));
        return it == stores_.end() ? nullptr : static_cast<Store<C>*>(it->second.get());
    }

    uint64_t nextId_ = 1;
    std::unordered_set<Entity> alive_;
    std::unordered_map<std::type_index, std::unique_ptr<IStore>> stores_;
    std::unordered_map<Entity, Entity> parent_;
    std::unordered_map<Entity, std::vector<Entity>> children_;
};

} // namespace ecs
} // namespace core
} // namespace nexgen

#endif // NEXGEN_ECS_WORLD_H
