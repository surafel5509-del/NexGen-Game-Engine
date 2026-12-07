#ifndef NEXGEN_RENDERER_SHADERS_H
#define NEXGEN_RENDERER_SHADERS_H

namespace nexgen {
namespace core {
namespace renderer {

// GLSL ES 3.00 sources for the standard sprite shader. Used by the GLES backend
// (and documented here so the software backend's behaviour can mirror it).
// Layout locations: 0 = position (vec2), 1 = uv (vec2), 2 = color (vec4).
inline constexpr const char* kSpriteVertexShaderGLSL = R"GLSL(
#version 300 es
layout(location = 0) in vec2 aPos;
layout(location = 1) in vec2 aUV;
layout(location = 2) in vec4 aColor;
uniform mat4 uViewProj;
out vec2 vUV;
out vec4 vColor;
void main() {
    vUV = aUV;
    vColor = aColor;
    gl_Position = uViewProj * vec4(aPos, 0.0, 1.0);
}
)GLSL";

inline constexpr const char* kSpriteFragmentShaderGLSL = R"GLSL(
#version 300 es
precision mediump float;
in vec2 vUV;
in vec4 vColor;
uniform sampler2D uTex;
out vec4 fragColor;
void main() {
    fragColor = texture(uTex, vUV) * vColor;
}
)GLSL";

} // namespace renderer
} // namespace core
} // namespace nexgen

#endif // NEXGEN_RENDERER_SHADERS_H
