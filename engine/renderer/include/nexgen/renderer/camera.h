#ifndef NEXGEN_RENDERER_CAMERA_H
#define NEXGEN_RENDERER_CAMERA_H

#include "nexgen/core/math/mat4.h"
#include "nexgen/core/math/vec2.h"

namespace nexgen {
namespace core {
namespace renderer {

// 2D orthographic camera. Maps a world-space rectangle (centered on `position`,
// scaled by `zoom`) into the viewport (clip space). y is world-up.
class OrthographicCamera2D {
public:
    math::Vec2 position{0.0f, 0.0f};  // world point shown at viewport center
    math::Vec2 viewport{800.0f, 600.0f};
    float      zoom = 1.0f;
    float      nearPlane = -1.0f;
    float      farPlane  = 1.0f;

    // viewProjection = ortho(0..vpW, 0..vpH) * T(vp/2) * T(-position) * scale(zoom)
    // This yields screen = zoom*world - position + vp/2, i.e. `position` is shown
    // at the viewport centre and 1 world unit == 1 pixel at zoom 1.
    math::Mat4 viewProjection() const {
        const math::Mat4 ortho =
            math::Mat4::ortho(0.0f, viewport.x, 0.0f, viewport.y, nearPlane, farPlane);
        const math::Mat4 view =
            math::Mat4::translate(viewport.x * 0.5f, viewport.y * 0.5f, 0.0f) *
            math::Mat4::translate(-position.x, -position.y, 0.0f) *
            math::Mat4::scale(zoom, zoom, 1.0f);
        return ortho * view;
    }
};

} // namespace renderer
} // namespace core
} // namespace nexgen

#endif // NEXGEN_RENDERER_CAMERA_H
