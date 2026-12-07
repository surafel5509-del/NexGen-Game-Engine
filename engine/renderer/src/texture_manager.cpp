#include "nexgen/renderer/texture_manager.h"

namespace nexgen {
namespace core {
namespace renderer {

TextureHandle TextureManager::load(const std::string& name, uint32_t w, uint32_t h,
                                   const uint8_t* rgba8) {
    auto it = byName_.find(name);
    if (it != byName_.end())
        return it->second.handle; // de-duplicated

    const TextureHandle handle = renderer_.createTexture(w, h, rgba8);
    Record rec{handle, w, h};
    byName_[name] = rec;
    byHandle_[handle]  = rec;
    return handle;
}

TextureHandle TextureManager::find(const std::string& name) const {
    auto it = byName_.find(name);
    return it == byName_.end() ? kInvalidTexture : it->second.handle;
}

bool TextureManager::contains(TextureHandle h) const {
    return byHandle_.find(h) != byHandle_.end();
}

uint32_t TextureManager::width(TextureHandle h) const {
    auto it = byHandle_.find(h);
    return it == byHandle_.end() ? 0u : it->second.w;
}

uint32_t TextureManager::height(TextureHandle h) const {
    auto it = byHandle_.find(h);
    return it == byHandle_.end() ? 0u : it->second.h;
}

void TextureManager::unload(const std::string& name) {
    auto it = byName_.find(name);
    if (it == byName_.end()) return;
    renderer_.destroyTexture(it->second.handle);
    byHandle_.erase(it->second.handle);
    byName_.erase(it);
}

void TextureManager::unloadAll() {
    for (auto& kv : byName_)
        renderer_.destroyTexture(kv.second.handle);
    byName_.clear();
    byHandle_.clear();
}

} // namespace renderer
} // namespace core
} // namespace nexgen
