#ifndef NEXGEN_CORE_MATH_VEC2_H
#define NEXGEN_CORE_MATH_VEC2_H

#include <cmath>

namespace nexgen {
namespace core {
namespace math {

// 2D vector. Plain-old-data friendly, header-only.
struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;

    Vec2() = default;
    Vec2(float x_, float y_) : x(x_), y(y_) {}

    Vec2 operator+(const Vec2& o) const { return {x + o.x, y + o.y}; }
    Vec2 operator-(const Vec2& o) const { return {x - o.x, y - o.y}; }
    Vec2 operator*(float s) const { return {x * s, y * s}; }
    Vec2 operator/(float s) const { return {x / s, y / s}; }
    Vec2& operator+=(const Vec2& o) { x += o.x; y += o.y; return *this; }
    Vec2& operator-=(const Vec2& o) { x -= o.x; y -= o.y; return *this; }

    float dot(const Vec2& o) const { return x * o.x + y * o.y; }

    float length() const { return std::sqrt(x * x + y * y); }

    Vec2 normalized() const {
        const float l = length();
        return l > 0.0f ? Vec2{x / l, y / l} : Vec2{};
    }
};

} // namespace math
} // namespace core
} // namespace nexgen

#endif // NEXGEN_CORE_MATH_VEC2_H
