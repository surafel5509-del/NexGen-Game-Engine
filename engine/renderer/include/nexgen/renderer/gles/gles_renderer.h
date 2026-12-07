#ifndef NEXGEN_RENDERER_GLES_GLES_RENDERER_H
#define NEXGEN_RENDERER_GLES_GLES_RENDERER_H

// NOTE: This file is only compiled when NEXGEN_ENABLE_GLES is defined (set by the
// Android/NDK CMake build). It requires the NDK-provided <GLES3/gl3.h>. It is NOT
// built or verified in the Linux CI sandbox (no GPU/headers); verify on device.

#include "nexgen/renderer/renderer.h"
#include "nexgen/renderer/types.h"

#include <cstdint>
#include <unordered_map>

namespace nexgen {
namespace core {
namespace renderer {

// OpenGL ES 3.0 hardware backend. Assumes a current EGL/GL context (the Android
// app creates the surface; this class only issues GL calls). Mirrors the
// SoftwareRenderer pipeline so game code is backend-agnostic.
class GLRenderer : public Renderer {
public:
    GLRenderer() = default;
    ~GLRenderer() override;

    bool initialize(uint32_t width, uint32_t height) override;
    void shutdown() override;

    uint32_t width()  const override { return width_; }
    uint32_t height() const override { return height_; }

    TextureHandle createTexture(uint32_t w, uint32_t h, const uint8_t* rgba8) override;
    void          destroyTexture(TextureHandle h) override;
    ShaderHandle  createShaderProgram(const std::string& vs, const std::string& fs) override;
    void          destroyShaderProgram(ShaderHandle h) override;

    void beginFrame(const math::Color& clearColor, const math::Mat4& viewProj) override;
    void drawQuads(TextureHandle tex, const Vertex* verts, size_t quadCount,
                   BlendMode blend) override;
    void endFrame() override;

    RendererBackend backend() const override { return RendererBackend::OpenGLES; }

private:
    uint32_t width_ = 0, height_ = 0;
    uint32_t program_ = 0;
    int      uViewProj_ = -1;
    int      uTex_ = -1;
    uint32_t vao_ = 0, vbo_ = 0;
    std::unordered_map<TextureHandle, uint32_t> textures_;
    std::unordered_map<ShaderHandle, uint32_t>  programs_;
    uint32_t nextTex_ = 1, nextProg_ = 1;
};

} // namespace renderer
} // namespace core
} // namespace nexgen

#endif // NEXGEN_RENDERER_GLES_GLES_RENDERER_H
