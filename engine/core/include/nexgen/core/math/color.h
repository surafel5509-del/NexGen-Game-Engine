#ifndef NEXGEN_CORE_MATH_COLOR_H
#define NEXGEN_CORE_MATH_COLOR_H

#include <cstdint>

namespace nexgen {
namespace core {
namespace math {

// Linear-ish RGBA color with float components in [0, 1].
struct Color {
    float r = 1.0f;
    float g = 1.0f;
    float b = 1.0f;
    float a = 1.0f;

    Color() = default;
    Color(float r_, float g_, float b_, float a_ = 1.0f)
        : r(r_), g(g_), b(b_), a(a_) {}

    static Color fromRGBA8(uint8_t r_, uint8_t g_, uint8_t b_, uint8_t a_ = 255) {
        return Color{r_ / 255.0f, g_ / 255.0f, b_ / 255.0f, a_ / 255.0f};
    }

    void toRGBA8(uint8_t& r_, uint8_t& g_, uint8_t& b_, uint8_t& a_) const {
        auto clamp255 = [](float v) {
            int i = static_cast<int>(v * 255.0f + 0.5f);
            return static_cast<uint8_t>(i < 0 ? 0 : (i > 255 ? 255 : i));
        };
        r_ = clamp255(r); g_ = clamp255(g); b_ = clamp255(b); a_ = clamp255(a);
    }
};

} // namespace math
} // namespace core
} // namespace nexgen

#endif // NEXGEN_CORE_MATH_COLOR_H
