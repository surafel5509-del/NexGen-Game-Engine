#ifndef NEXGEN_RENDERER_BACKEND_H
#define NEXGEN_RENDERER_BACKEND_H

namespace nexgen {
namespace core {
namespace renderer {

// Selects the concrete Renderer implementation.
//  - Software : CPU reference/headless rasterizer (used for tests & CI without a
//               GPU; also a safe fallback). Fully implemented & verified.
//  - OpenGLES : OpenGL ES 3.0 hardware backend (Android). Compiled only inside
//               the NDK toolchain (NEXGEN_ENABLE_GLES).
enum class RendererBackend { Software, OpenGLES };

} // namespace renderer
} // namespace core
} // namespace nexgen

#endif // NEXGEN_RENDERER_BACKEND_H
