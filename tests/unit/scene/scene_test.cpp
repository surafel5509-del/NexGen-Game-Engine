#include "nexgen/ecs/components/name.h"
#include "nexgen/ecs/components/transform.h"
#include "nexgen/scene/scene.h"
#include "nexgen/scene/scene_manager.h"
#include "test_framework.h"

#include <string>

using namespace nexgen::core::scene;
using namespace nexgen::core::ecs;
using namespace nexgen::core::math;

NEXGEN_TEST(scene_create_and_serialize_roundtrip) {
    Scene s("Level1");
    Entity player = s.createEntity("Player");
    s.world().getComponent<Transform>(player)->position = Vec2(5, 7);
    Entity enemy = s.createEntity("Enemy");
    s.world().getComponent<Transform>(enemy)->position = Vec2(20, 3);
    s.setParent(enemy, player);

    std::string json = s.toJson();
    NEXGEN_CHECK(!json.empty());

    Scene s2("Temp");
    NEXGEN_CHECK(s2.fromJson(json));
    NEXGEN_CHECK_EQ(s2.name(), std::string("Level1"));

    Entity p2 = 0, e2 = 0;
    for (auto& kv : s2.world().view<Name>()) {
        if (kv.second.value == "Player") p2 = kv.first;
        if (kv.second.value == "Enemy")  e2 = kv.first;
    }
    NEXGEN_CHECK(p2 != 0);
    NEXGEN_CHECK(e2 != 0);
    NEXGEN_CHECK_EQ(s2.world().getComponent<Transform>(p2)->position.x, 5.0f);
    NEXGEN_CHECK_EQ(s2.world().getComponent<Transform>(e2)->position.x, 20.0f);
    NEXGEN_CHECK_EQ(s2.world().getParent(e2), p2); // hierarchy restored
}

NEXGEN_TEST(scene_manager_active) {
    SceneManager mgr;
    auto a = mgr.create("A");
    NEXGEN_CHECK_EQ(mgr.active()->name(), std::string("A"));
    auto b = std::make_shared<Scene>("B");
    mgr.setActive(b);
    NEXGEN_CHECK_EQ(mgr.active()->name(), std::string("B"));
    (void)a;
}
