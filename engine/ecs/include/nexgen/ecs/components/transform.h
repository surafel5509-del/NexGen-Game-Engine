#ifndef NEXGEN_ECS_COMPONENTS_TRANSFORM_H
#define NEXGEN_ECS_COMPONENTS_TRANSFORM_H

#include "nexgen/core/math/mat4.h"
#include "nexgen/core/math/vec2.h"
#include "nexgen/ecs/entity.h"

namespace nexgen {
namespace core {
namespace ecs {

// Local 2D transform: position, rotation (radians, Z), uniform-ish scale.
// Designed to compose into a world matrix via parent-chain traversal in World.
struct Transform {
    math::Vec2 position{0.0f, 0.0f};
    float      rotation = 0.0f;          // radians, about Z
    math::Vec2 scale{1.0f, 1.0f};

    // Local TRS matrix (no parent applied).
    math::Mat4 localMatrix() const {
        return math::Mat4::translate(position.x, position.y, 0.0f) *
               math::Mat4::rotateZ(rotation) *
               math::Mat4::scale(scale.x, scale.y, 1.0f);
    }
};

} // namespace ecs
} // namespace core
} // namespace nexgen

#endif // NEXGEN_ECS_COMPONENTS_TRANSFORM_H
