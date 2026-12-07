#ifndef NEXGEN_RENDERER_TYPES_H
#define NEXGEN_RENDERER_TYPES_H

#include "nexgen/core/math/color.h"
#include "nexgen/core/math/mat4.h"
#include "nexgen/core/math/rect.h"
#include "nexgen/core/math/vec2.h"

#include <cstdint>
#include <string>

namespace nexgen {
namespace core {
namespace renderer {

// Opaque GPU/CPU resource handles. 0 is always "invalid".
using TextureHandle = uint32_t;
using ShaderHandle  = uint32_t;
constexpr TextureHandle kInvalidTexture = 0;
constexpr ShaderHandle  kInvalidShader  = 0;

// How a draw call's pixels combine with the framebuffer.
enum class BlendMode { Opaque, Alpha };

// A single vertex consumed by every backend (position in world space, UV in
// [0,1] texture space, per-vertex tint).
struct Vertex {
    math::Vec2  pos;
    math::Vec2  uv;
    math::Color color;
};

} // namespace renderer
} // namespace core
} // namespace nexgen

#endif // NEXGEN_RENDERER_TYPES_H
