#ifndef NEXGEN_RENDERER_RENDERER_H
#define NEXGEN_RENDERER_RENDERER_H

#include "nexgen/renderer/backend.h"
#include "nexgen/renderer/types.h"

#include <string>

namespace nexgen {
namespace core {
namespace renderer {

// ---------------------------------------------------------------------------
// Renderer: backend-agnostic drawing surface (ADR-0003).
//
// Game/editor code talks ONLY to this interface.  Backends (Software, GLES)
// implement it.  A frame is: beginFrame(clear, camera) -> N x drawQuads ->
// endFrame().  Resource creation (textures/shaders) is explicit so lifetimes
// are owned by the caller via managers.
// ---------------------------------------------------------------------------
class Renderer {
public:
    virtual ~Renderer() = default;

    virtual bool initialize(uint32_t width, uint32_t height) = 0;
    virtual void shutdown() = 0;

    virtual uint32_t width()  const = 0;
    virtual uint32_t height() const = 0;

    // --- Resources ---
    virtual TextureHandle createTexture(uint32_t w, uint32_t h, const uint8_t* rgba8) = 0;
    virtual void          destroyTexture(TextureHandle h) = 0;
    virtual ShaderHandle  createShaderProgram(const std::string& vs, const std::string& fs) = 0;
    virtual void          destroyShaderProgram(ShaderHandle h) = 0;

    // --- Frame ---
    // `viewProj` is the camera's view-projection matrix (world -> clip space).
    virtual void beginFrame(const math::Color& clearColor, const math::Mat4& viewProj) = 0;
    // Draws `quadCount` textured quads (4 vertices each, two triangles).
    virtual void drawQuads(TextureHandle tex, const Vertex* verts, size_t quadCount,
                           BlendMode blend) = 0;
    virtual void endFrame() = 0;

    virtual RendererBackend backend() const = 0;

    // Optional: copy the current framebuffer as RGBA8. Returns false if the
    // backend cannot read back (most hardware backends can via glReadPixels).
    virtual bool readPixels(uint8_t* rgba8Out) const {
        (void)rgba8Out;
        return false;
    }
};

} // namespace renderer
} // namespace core
} // namespace nexgen

#endif // NEXGEN_RENDERER_RENDERER_H
