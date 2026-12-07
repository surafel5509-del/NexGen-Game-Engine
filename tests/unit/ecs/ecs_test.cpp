#include "nexgen/ecs/components/name.h"
#include "nexgen/ecs/components/transform.h"
#include "nexgen/ecs/world.h"
#include "test_framework.h"

#include <cmath>

using namespace nexgen::core::ecs;
using namespace nexgen::core::math;

NEXGEN_TEST(ecs_create_and_components) {
    World w;
    Entity e = w.createEntity();
    NEXGEN_CHECK(e != kNullEntity);
    NEXGEN_CHECK(w.isAlive(e));

    auto& t = w.addComponent<Transform>(e);
    t.position = Vec2(10, 20);
    NEXGEN_CHECK(w.hasComponent<Transform>(e));
    NEXGEN_CHECK_EQ(w.getComponent<Transform>(e)->position.x, 10.0f);

    w.addComponent<Name>(e).value = "Player";
    NEXGEN_CHECK_EQ(w.getComponent<Name>(e)->value, std::string("Player"));

    w.removeComponent<Transform>(e);
    NEXGEN_CHECK(!w.hasComponent<Transform>(e));
}

NEXGEN_TEST(ecs_view_iteration) {
    World w;
    Entity a = w.createEntity(); w.addComponent<Transform>(a);
    Entity b = w.createEntity(); w.addComponent<Transform>(b);
    Entity c = w.createEntity(); // no transform

    int count = 0;
    for (auto& kv : w.view<Transform>()) { (void)kv; ++count; }
    NEXGEN_CHECK_EQ(count, 2);
}

NEXGEN_TEST(ecs_hierarchy_and_world_matrix) {
    World w;
    Entity parent = w.createEntity();
    w.addComponent<Transform>(parent).position = Vec2(100, 0);
    Entity child = w.createEntity();
    w.addComponent<Transform>(child).position = Vec2(10, 0);
    w.setParent(child, parent);

    NEXGEN_CHECK_EQ(w.getParent(child), parent);
    NEXGEN_CHECK_EQ(w.children(parent).size(), 1u);

    // World transform of child = parent.pos + child.pos = (110, 0).
    Mat4 m = w.worldTransform(child);
    Vec3 p = m.transformPoint(Vec3(0, 0, 0));
    NEXGEN_CHECK(std::abs(p.x - 110.0f) < 1e-4f);
    NEXGEN_CHECK(std::abs(p.y - 0.0f)   < 1e-4f);
}

NEXGEN_TEST(ecs_destroy_removes_components) {
    World w;
    Entity e = w.createEntity();
    w.addComponent<Transform>(e);
    w.addComponent<Name>(e);
    w.destroyEntity(e);
    NEXGEN_CHECK(!w.isAlive(e));
    NEXGEN_CHECK(!w.hasComponent<Transform>(e));
}
