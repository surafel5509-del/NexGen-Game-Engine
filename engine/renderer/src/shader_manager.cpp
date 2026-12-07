#include "nexgen/renderer/shader_manager.h"

namespace nexgen {
namespace core {
namespace renderer {

ShaderHandle ShaderManager::load(const std::string& name, const std::string& vs,
                                 const std::string& fs) {
    auto it = byName_.find(name);
    if (it != byName_.end())
        return it->second;

    const ShaderHandle h = renderer_.createShaderProgram(vs, fs);
    byName_[name]   = h;
    byHandle_[h]    = 1;
    return h;
}

ShaderHandle ShaderManager::find(const std::string& name) const {
    auto it = byName_.find(name);
    return it == byName_.end() ? kInvalidShader : it->second;
}

bool ShaderManager::contains(ShaderHandle h) const {
    return byHandle_.find(h) != byHandle_.end();
}

void ShaderManager::unloadAll() {
    for (auto& kv : byName_)
        renderer_.destroyShaderProgram(kv.second);
    byName_.clear();
    byHandle_.clear();
}

} // namespace renderer
} // namespace core
} // namespace nexgen
