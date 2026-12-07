#ifndef NEXGEN_RENDERER_TEXTURE_MANAGER_H
#define NEXGEN_RENDERER_TEXTURE_MANAGER_H

#include "nexgen/renderer/renderer.h"
#include "nexgen/renderer/types.h"

#include <cstdint>
#include <string>
#include <unordered_map>

namespace nexgen {
namespace core {
namespace renderer {

// Owns texture lifetimes on behalf of game/editor code and de-duplicates by
// name. Backed by a Renderer; never holds GPU state itself.
class TextureManager {
public:
    explicit TextureManager(Renderer& renderer) : renderer_(renderer) {}

    // Returns an existing handle if `name` was already loaded (de-dup). Otherwise
    // creates a new texture from RGBA8 pixel data.
    TextureHandle load(const std::string& name, uint32_t w, uint32_t h, const uint8_t* rgba8);

    TextureHandle find(const std::string& name) const;
    bool          contains(TextureHandle h) const;

    uint32_t width(TextureHandle h)  const;
    uint32_t height(TextureHandle h) const;

    void unload(const std::string& name);
    void unloadAll();

private:
    Renderer& renderer_;
    struct Record { TextureHandle handle = kInvalidTexture; uint32_t w = 0, h = 0; };
    std::unordered_map<std::string, Record> byName_;
    std::unordered_map<TextureHandle, Record> byHandle_;
    uint32_t next_ = 1;
};

} // namespace renderer
} // namespace core
} // namespace nexgen

#endif // NEXGEN_RENDERER_TEXTURE_MANAGER_H
