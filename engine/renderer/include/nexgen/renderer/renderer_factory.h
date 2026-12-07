#ifndef NEXGEN_RENDERER_RENDERER_FACTORY_H
#define NEXGEN_RENDERER_RENDERER_FACTORY_H

#include "nexgen/renderer/backend.h"
#include "nexgen/renderer/renderer.h"

#include <memory>

namespace nexgen {
namespace core {
namespace renderer {

// Creates and initializes a Renderer of the requested backend. Caller owns the
// returned object. On Android, use RendererBackend::OpenGLES (requires a current
// EGL/GL context). On host/CI, use RendererBackend::Software.
std::unique_ptr<Renderer> createRenderer(RendererBackend backend,
                                         uint32_t width, uint32_t height);

} // namespace renderer
} // namespace core
} // namespace nexgen

#endif // NEXGEN_RENDERER_RENDERER_FACTORY_H
