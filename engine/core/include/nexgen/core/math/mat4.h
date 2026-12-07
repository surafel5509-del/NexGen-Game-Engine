#ifndef NEXGEN_CORE_MATH_MAT4_H
#define NEXGEN_CORE_MATH_MAT4_H

#include "nexgen/core/math/vec3.h"

#include <cmath>

namespace nexgen {
namespace core {
namespace math {

// Column-major 4x4 matrix (matches GLSL / OpenGL convention).
// Elements are stored as m[col*4 + row].
struct Mat4 {
    float m[16] = {0.0f};

    Mat4() {
        m[0] = m[5] = m[10] = m[15] = 1.0f;
    }

    static Mat4 identity() { return Mat4(); }

    // this * o  (apply o first, then this)
    Mat4 operator*(const Mat4& o) const {
        Mat4 r;
        for (int col = 0; col < 4; ++col) {
            for (int row = 0; row < 4; ++row) {
                float sum = 0.0f;
                for (int k = 0; k < 4; ++k)
                    sum += m[k * 4 + row] * o.m[col * 4 + k];
                r.m[col * 4 + row] = sum;
            }
        }
        return r;
    }

    // Transform a point (w = 1). For affine/ortho matrices w_out == 1.
    Vec3 transformPoint(const Vec3& p) const {
        return Vec3{
            m[0] * p.x + m[4] * p.y + m[8]  * p.z + m[12],
            m[1] * p.x + m[5] * p.y + m[9]  * p.z + m[13],
            m[2] * p.x + m[6] * p.y + m[10] * p.z + m[14]
        };
    }

    static Mat4 translate(float x, float y, float z) {
        Mat4 r;
        r.m[12] = x; r.m[13] = y; r.m[14] = z;
        return r;
    }

    static Mat4 scale(float x, float y, float z) {
        Mat4 r;
        r.m[0] = x; r.m[5] = y; r.m[10] = z;
        return r;
    }

    // Standard right-handed orthographic projection (OpenGL clip space).
    static Mat4 ortho(float left, float right, float bottom, float top,
                      float near, float far) {
        Mat4 r{}; // zero-filled
        r.m[0]  = 2.0f / (right - left);
        r.m[5]  = 2.0f / (top - bottom);
        r.m[10] = -2.0f / (far - near);
        r.m[12] = -(right + left) / (right - left);
        r.m[13] = -(top + bottom) / (top - bottom);
        r.m[14] = -(far + near) / (far - near);
        r.m[15] = 1.0f;
        return r;
    }

    // Rotation about the Z axis (sufficient for 2D). Column-major.
    static Mat4 rotateZ(float angleRad) {
        const float c = std::cos(angleRad);
        const float s = std::sin(angleRad);
        Mat4 r;
        r.m[0] = c;  r.m[1] = s;  r.m[2] = 0.0f; r.m[3] = 0.0f;
        r.m[4] = -s; r.m[5] = c;  r.m[6] = 0.0f; r.m[7] = 0.0f;
        r.m[8] = 0.0f; r.m[9] = 0.0f; r.m[10] = 1.0f; r.m[11] = 0.0f;
        r.m[12] = 0.0f; r.m[13] = 0.0f; r.m[14] = 0.0f; r.m[15] = 1.0f;
        return r;
    }
};

} // namespace math
} // namespace core
} // namespace nexgen

#endif // NEXGEN_CORE_MATH_MAT4_H
