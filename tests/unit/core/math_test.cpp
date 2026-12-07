#include "nexgen/core/math/vec2.h"
#include "nexgen/core/math/vec3.h"
#include "nexgen/core/math/mat4.h"
#include "nexgen/core/math/color.h"
#include "test_framework.h"

#include <cmath>

using namespace nexgen::core::math;

NEXGEN_TEST(vec2_basic_ops) {
    Vec2 a(1, 2), b(3, 4);
    NEXGEN_CHECK_EQ((a + b).x, 4.0f);
    NEXGEN_CHECK_EQ((a + b).y, 6.0f);
    NEXGEN_CHECK_EQ((b - a).x, 2.0f);
    NEXGEN_CHECK_EQ(a.dot(b), 1 * 3 + 2 * 4);
    Vec2 n = a.normalized();
    NEXGEN_CHECK(std::abs(n.length() - 1.0f) < 1e-5f);
}

NEXGEN_TEST(mat4_identity_and_translate) {
    Mat4 I = Mat4::identity();
    Vec3 p(2, 3, 0);
    Vec3 r = I.transformPoint(p);
    NEXGEN_CHECK_EQ(r.x, 2.0f); NEXGEN_CHECK_EQ(r.y, 3.0f); NEXGEN_CHECK_EQ(r.z, 0.0f);

    Mat4 T = Mat4::translate(5, 7, 0);
    Vec3 t = T.transformPoint(p);
    NEXGEN_CHECK_EQ(t.x, 7.0f); NEXGEN_CHECK_EQ(t.y, 10.0f);

    Mat4 M = I * T; // I * T == T
    Vec3 m = M.transformPoint(p);
    NEXGEN_CHECK_EQ(m.x, 7.0f); NEXGEN_CHECK_EQ(m.y, 10.0f);
}

NEXGEN_TEST(mat4_ortho_maps_range) {
    Mat4 o = Mat4::ortho(0, 800, 0, 600, -1, 1);
    Vec3 left   = o.transformPoint(Vec3(0, 300, 0));
    Vec3 right  = o.transformPoint(Vec3(800, 300, 0));
    Vec3 top    = o.transformPoint(Vec3(400, 600, 0));
    Vec3 bottom = o.transformPoint(Vec3(400, 0, 0));
    NEXGEN_CHECK(std::abs(left.x   - (-1.0f)) < 1e-5f);
    NEXGEN_CHECK(std::abs(right.x  -   1.0f)  < 1e-5f);
    NEXGEN_CHECK(std::abs(top.y    -   1.0f)  < 1e-5f);
    NEXGEN_CHECK(std::abs(bottom.y - (-1.0f)) < 1e-5f);
}

NEXGEN_TEST(color_roundtrip) {
    Color c = Color::fromRGBA8(128, 64, 200, 255);
    uint8_t r, g, b, a;
    c.toRGBA8(r, g, b, a);
    NEXGEN_CHECK_EQ(r, 128); NEXGEN_CHECK_EQ(g, 64); NEXGEN_CHECK_EQ(b, 200); NEXGEN_CHECK_EQ(a, 255);
}
