#ifndef NEXGEN_RENDERER_SHADER_MANAGER_H
#define NEXGEN_RENDERER_SHADER_MANAGER_H

#include "nexgen/renderer/renderer.h"
#include "nexgen/renderer/types.h"

#include <string>
#include <unordered_map>

namespace nexgen {
namespace core {
namespace renderer {

// Owns shader program lifetimes and resolves them by name. The actual GLSL
// sources live in shaders.h; this class just manages the resulting handles.
class ShaderManager {
public:
    explicit ShaderManager(Renderer& renderer) : renderer_(renderer) {}

    ShaderHandle load(const std::string& name, const std::string& vs, const std::string& fs);
    ShaderHandle find(const std::string& name) const;
    bool         contains(ShaderHandle h) const;

    void unloadAll();

private:
    Renderer& renderer_;
    std::unordered_map<std::string, ShaderHandle> byName_;
    std::unordered_map<ShaderHandle, int>         byHandle_;
    uint32_t next_ = 1;
};

} // namespace renderer
} // namespace core
} // namespace nexgen

#endif // NEXGEN_RENDERER_SHADER_MANAGER_H
