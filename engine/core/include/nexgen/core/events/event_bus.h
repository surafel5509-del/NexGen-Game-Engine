#ifndef NEXGEN_CORE_EVENTS_EVENT_BUS_H
#define NEXGEN_CORE_EVENTS_EVENT_BUS_H

#include <functional>
#include <memory>
#include <typeindex>
#include <unordered_map>
#include <vector>

namespace nexgen {
namespace core {
namespace events {

// Base class for all engine events. Events are value types; the bus dispatches
// them to subscribers by concrete type (no RTTI beyond std::type_index).
class Event {
public:
    virtual ~Event() = default;
};

// Minimal, dependency-free, type-safe publish/subscribe bus.
//
// Usage:
//   bus.subscribe<MyEvent>([](const MyEvent& e){ ... });
//   bus.publish(MyEvent{...});
//
// The bus is intentionally synchronous and single-threaded; ordering follows
// subscription order. Higher layers (input, scene, physics) publish via this.
class EventBus {
public:
    template <class T>
    void subscribe(std::function<void(const T&)> handler) {
        handlers_[typeid(T)].push_back(
            std::make_unique<HandlerImpl<T>>(std::move(handler)));
    }

    template <class T>
    void publish(const T& event) {
        auto it = handlers_.find(typeid(T));
        if (it == handlers_.end()) return;
        for (const auto& h : it->second)
            h->invoke(event);
    }

private:
    struct IHandler {
        virtual ~IHandler() = default;
        virtual void invoke(const Event& e) = 0;
    };

    template <class T>
    struct HandlerImpl : IHandler {
        std::function<void(const T&)> fn;
        explicit HandlerImpl(std::function<void(const T&)> f) : fn(std::move(f)) {}
        void invoke(const Event& e) override {
            fn(static_cast<const T&>(e));
        }
    };

    std::unordered_map<std::type_index, std::vector<std::unique_ptr<IHandler>>> handlers_;
};

// --- Sample engine events (payloads use primitive ids, so core stays
//      independent of ecs/scene). ---

struct EntityCreatedEvent : public Event {
    uint64_t entityId = 0;
    EntityCreatedEvent() = default;
    explicit EntityCreatedEvent(uint64_t id) : entityId(id) {}
};

struct EntityDestroyedEvent : public Event {
    uint64_t entityId = 0;
    EntityDestroyedEvent() = default;
    explicit EntityDestroyedEvent(uint64_t id) : entityId(id) {}
};

struct SceneLoadedEvent : public Event {
    std::string sceneName;
    SceneLoadedEvent() = default;
    explicit SceneLoadedEvent(std::string name) : sceneName(std::move(name)) {}
};

} // namespace events
} // namespace core
} // namespace nexgen

#endif // NEXGEN_CORE_EVENTS_EVENT_BUS_H
