#ifndef NEXGEN_CORE_MATH_RECT_H
#define NEXGEN_CORE_MATH_RECT_H

namespace nexgen {
namespace core {
namespace math {

// Axis-aligned rectangle (top-left origin, world or UV space).
struct RectF {
    float x = 0.0f;
    float y = 0.0f;
    float w = 0.0f;
    float h = 0.0f;

    RectF() = default;
    RectF(float x_, float y_, float w_, float h_) : x(x_), y(y_), w(w_), h(h_) {}

    float right()  const { return x + w; }
    float bottom() const { return y + h; }
};

} // namespace math
} // namespace core
} // namespace nexgen

#endif // NEXGEN_CORE_MATH_RECT_H
