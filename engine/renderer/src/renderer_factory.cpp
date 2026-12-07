#include "nexgen/renderer/renderer_factory.h"
#include "nexgen/renderer/backend.h"
#include "nexgen/renderer/renderer.h"

#include "nexgen/renderer/headless/software_renderer.h"

#ifdef NEXGEN_ENABLE_GLES
#include "nexgen/renderer/gles/gles_renderer.h"
#endif

#include <memory>

namespace nexgen {
namespace core {
namespace renderer {

std::unique_ptr<Renderer> createRenderer(RendererBackend backend,
                                         uint32_t width, uint32_t height) {
    std::unique_ptr<Renderer> r;
    switch (backend) {
        case RendererBackend::Software:
            r = std::make_unique<SoftwareRenderer>();
            break;
        case RendererBackend::OpenGLES:
#ifdef NEXGEN_ENABLE_GLES
            r = std::make_unique<GLRenderer>();
#else
            // GLES backend was not compiled in (no NDK/system GLES available).
            return nullptr;
#endif
            break;
    }
    if (r && !r->initialize(width, height))
        return nullptr;
    return r;
}

} // namespace renderer
} // namespace core
} // namespace nexgen
