#ifndef NEXGEN_RENDERER_HEADLESS_SOFTWARE_RENDERER_H
#define NEXGEN_RENDERER_HEADLESS_SOFTWARE_RENDERER_H

#include "nexgen/renderer/renderer.h"
#include "nexgen/renderer/types.h"

#include <cstdint>
#include <unordered_map>
#include <vector>

namespace nexgen {
namespace core {
namespace renderer {

// ---------------------------------------------------------------------------
// SoftwareRenderer: a CPU rasterizer used for headless rendering, automated
// tests, and as a safe fallback. It rasterizes textured/colored quads into an
// RGBA8 framebuffer and supports pixel read-back, so the full render pipeline
// (camera -> sprite batch -> vertices -> rasterization) is verifiable without a
// GPU. Behaviour intentionally mirrors the GLES sprite shader (src-over alpha
// blend, nearest sampling).
// ---------------------------------------------------------------------------
class SoftwareRenderer : public Renderer {
public:
    bool initialize(uint32_t width, uint32_t height) override;
    void shutdown() override;

    uint32_t width()  const override { return width_; }
    uint32_t height() const override { return height_; }

    TextureHandle createTexture(uint32_t w, uint32_t h, const uint8_t* rgba8) override;
    void          destroyTexture(TextureHandle h) override;
    ShaderHandle  createShaderProgram(const std::string&, const std::string&) override {
        return 1; // shader is implicit for the software path
    }
    void destroyShaderProgram(ShaderHandle) override {}

    void beginFrame(const math::Color& clearColor, const math::Mat4& viewProj) override;
    void drawQuads(TextureHandle tex, const Vertex* verts, size_t quadCount,
                   BlendMode blend) override;
    void endFrame() override {}

    RendererBackend backend() const override { return RendererBackend::Software; }

    bool readPixels(uint8_t* rgba8Out) const override;

    // --- Test/diagnostics ---
    size_t drawCallCount() const { return drawCallCount_; }
    const uint8_t* framebuffer() const { return framebuffer_.data(); }

private:
    struct CpuTexture { uint32_t w = 0, h = 0; std::vector<uint8_t> data; };

    void rasterizeQuad(const CpuTexture* tex, const Vertex* v, BlendMode blend);

    uint32_t width_ = 0, height_ = 0;
    std::vector<uint8_t> framebuffer_;            // RGBA8, row-major
    std::unordered_map<TextureHandle, CpuTexture> textures_;
    math::Mat4 viewProj_;
    uint32_t   nextTex_ = 1;
    size_t     drawCallCount_ = 0;
};

} // namespace renderer
} // namespace core
} // namespace nexgen

#endif // NEXGEN_RENDERER_HEADLESS_SOFTWARE_RENDERER_H
