#include "nexgen/core/events/event_bus.h"
#include "test_framework.h"

#include <string>

using namespace nexgen::core::events;

NEXGEN_TEST(event_bus_publish_subscribe) {
    EventBus bus;
    int hits = 0;
    uint64_t lastId = 0;
    bus.subscribe<EntityCreatedEvent>([&](const EntityCreatedEvent& e) {
        hits++; lastId = e.entityId;
    });
    bus.publish(EntityCreatedEvent{42});
    NEXGEN_CHECK_EQ(hits, 1);
    NEXGEN_CHECK_EQ(lastId, 42u);

    // Publishing an unrelated type must not invoke the handler.
    bus.publish(SceneLoadedEvent{"level1"});
    NEXGEN_CHECK_EQ(hits, 1);
}

NEXGEN_TEST(event_bus_multiple_handlers) {
    EventBus bus;
    int a = 0, b = 0;
    bus.subscribe<SceneLoadedEvent>([&](const SceneLoadedEvent&) { a++; });
    bus.subscribe<SceneLoadedEvent>([&](const SceneLoadedEvent&) { b++; });
    bus.publish(SceneLoadedEvent{"x"});
    NEXGEN_CHECK_EQ(a, 1);
    NEXGEN_CHECK_EQ(b, 1);
}
