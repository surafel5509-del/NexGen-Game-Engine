#ifndef NEXGEN_CORE_MATH_VEC3_H
#define NEXGEN_CORE_MATH_VEC3_H

#include <cmath>

namespace nexgen {
namespace core {
namespace math {

struct Vec3 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;

    Vec3() = default;
    Vec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    Vec3 operator+(const Vec3& o) const { return {x + o.x, y + o.y, z + o.z}; }
    Vec3 operator-(const Vec3& o) const { return {x - o.x, y - o.y, z - o.z}; }
    Vec3 operator*(float s) const { return {x * s, y * s, z * s}; }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }

    float dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }

    float length() const { return std::sqrt(x * x + y * y + z * z); }

    Vec3 normalized() const {
        const float l = length();
        return l > 0.0f ? Vec3{x / l, y / l, z / l} : Vec3{};
    }
};

} // namespace math
} // namespace core
} // namespace nexgen

#endif // NEXGEN_CORE_MATH_VEC3_H
