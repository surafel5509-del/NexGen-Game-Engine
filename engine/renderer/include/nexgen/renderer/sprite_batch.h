#ifndef NEXGEN_RENDERER_SPRITE_BATCH_H
#define NEXGEN_RENDERER_SPRITE_BATCH_H

#include "nexgen/renderer/renderer.h"
#include "nexgen/renderer/types.h"

#include <vector>

namespace nexgen {
namespace core {
namespace renderer {

// Collects sprites and flushes them to a Renderer, grouping consecutive
// same-texture quads into a single draw call (minimising state changes — the
// essence of sprite batching). Draw order within a texture run is preserved,
// which matters for alpha-blended sprites.
class SpriteBatcher {
public:
    void begin() { entries_.clear(); }

    // Draw a sprite centered at `center` (world), `size` (world), sampling the
    // normalized UV rectangle `srcUV` from `tex`, tinted by `tint`.
    void draw(TextureHandle tex, const math::Vec2& center, const math::Vec2& size,
              const math::RectF& srcUV, const math::Color& tint) {
        const math::Vec2 half = size * 0.5f;
        const float l = center.x - half.x;
        const float r = center.x + half.x;
        const float b = center.y - half.y;
        const float t = center.y + half.y;

        Entry e;
        e.tex = tex;
        e.v[0] = Vertex{{l, t}, {srcUV.x,            srcUV.y},             tint}; // top-left
        e.v[1] = Vertex{{r, t}, {srcUV.right(),     srcUV.y},             tint}; // top-right
        e.v[2] = Vertex{{r, b}, {srcUV.right(),     srcUV.bottom()},      tint}; // bottom-right
        e.v[3] = Vertex{{l, b}, {srcUV.x,           srcUV.bottom()},      tint}; // bottom-left
        entries_.push_back(e);
    }

    // Flush to the renderer. Returns the number of draw calls issued (batches).
    size_t flush(Renderer& renderer) {
        size_t batches = 0;
        std::vector<Vertex> buffer;
        buffer.reserve(entries_.size() * 4);

        size_t i = 0;
        while (i < entries_.size()) {
            const TextureHandle cur = entries_[i].tex;
            buffer.clear();
            size_t j = i;
            while (j < entries_.size() && entries_[j].tex == cur) {
                buffer.insert(buffer.end(), entries_[j].v, entries_[j].v + 4);
                ++j;
            }
            if (!buffer.empty()) {
                renderer.drawQuads(cur, buffer.data(), buffer.size() / 4, BlendMode::Alpha);
                ++batches;
            }
            i = j;
        }
        entries_.clear();
        return batches;
    }

    size_t pending() const { return entries_.size(); }

private:
    struct Entry { TextureHandle tex; Vertex v[4]; };
    std::vector<Entry> entries_;
};

} // namespace renderer
} // namespace core
} // namespace nexgen

#endif // NEXGEN_RENDERER_SPRITE_BATCH_H
