#include "nexgen/renderer/camera.h"
#include "nexgen/core/math/vec2.h"
#include "nexgen/core/math/vec3.h"
#include "test_framework.h"

#include <cmath>

using namespace nexgen::core::renderer;
using namespace nexgen::core::math;

// Mirror the SoftwareRenderer's world->screen mapping for assertions.
static Vec2 worldToScreen(const Mat4& vp, uint32_t w, uint32_t h, const Vec2& world) {
    Vec3 c = vp.transformPoint(Vec3(world.x, world.y, 0));
    return Vec2((c.x * 0.5f + 0.5f) * w, (1.0f - (c.y * 0.5f + 0.5f)) * h);
}

NEXGEN_TEST(camera_centers_position) {
    OrthographicCamera2D cam;
    cam.position = Vec2(400, 300);
    cam.viewport = Vec2(800, 600);
    cam.zoom = 1.0f;
    Mat4 vp = cam.viewProjection();
    Vec2 s = worldToScreen(vp, 800, 600, Vec2(400, 300));
    NEXGEN_CHECK(std::abs(s.x - 400.0f) < 1e-3f);
    NEXGEN_CHECK(std::abs(s.y - 300.0f) < 1e-3f);
}

NEXGEN_TEST(camera_maps_edges) {
    OrthographicCamera2D cam;
    cam.position = Vec2(0, 0);
    cam.viewport = Vec2(800, 600);
    Mat4 vp = cam.viewProjection();
    Vec2 right = worldToScreen(vp, 800, 600, Vec2(400, 0)); // one half-viewport right
    NEXGEN_CHECK(std::abs(right.x - 800.0f) < 1e-3f);
    Vec2 top = worldToScreen(vp, 800, 600, Vec2(0, 300));  // one half-viewport up
    NEXGEN_CHECK(std::abs(top.y - 0.0f) < 1e-3f);
}

NEXGEN_TEST(camera_zoom_scales) {
    OrthographicCamera2D cam;
    cam.position = Vec2(0, 0);
    cam.viewport = Vec2(800, 600);
    cam.zoom = 2.0f;
    Mat4 vp = cam.viewProjection();
    Vec2 right = worldToScreen(vp, 800, 600, Vec2(200, 0)); // 200*2 == half-viewport
    NEXGEN_CHECK(std::abs(right.x - 800.0f) < 1e-3f);
}
