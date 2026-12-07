#include "nexgen/renderer/sprite_batch.h"
#include "nexgen/renderer/renderer.h"
#include "test_framework.h"

#include <string>
#include <vector>

using namespace nexgen::core::renderer;
using namespace nexgen::core::math;

// Minimal counting renderer that implements the full interface and records draws.
class CountingRenderer : public Renderer {
public:
    size_t drawQuadsCalls = 0;
    size_t quads = 0;

    bool initialize(uint32_t, uint32_t) override { return true; }
    void shutdown() override {}
    uint32_t width()  const override { return 0; }
    uint32_t height() const override { return 0; }
    TextureHandle createTexture(uint32_t, uint32_t, const uint8_t*) override { return 1; }
    void destroyTexture(TextureHandle) override {}
    ShaderHandle createShaderProgram(const std::string&, const std::string&) override { return 1; }
    void destroyShaderProgram(ShaderHandle) override {}
    void beginFrame(const nexgen::core::math::Color&, const nexgen::core::math::Mat4&) override {}
    void drawQuads(TextureHandle, const Vertex* v, size_t c, BlendMode) override {
        (void)v;
        ++drawQuadsCalls;
        quads += c;
    }
    void endFrame() override {}
    RendererBackend backend() const override { return RendererBackend::Software; }
};

NEXGEN_TEST(sprite_batch_groups_by_texture) {
    CountingRenderer r;
    SpriteBatcher b;
    b.begin();
    b.draw(1, {0, 0}, {10, 10}, RectF(0, 0, 1, 1), Color(1, 1, 1, 1));
    b.draw(2, {0, 0}, {10, 10}, RectF(0, 0, 1, 1), Color(1, 1, 1, 1));
    b.draw(1, {0, 0}, {10, 10}, RectF(0, 0, 1, 1), Color(1, 1, 1, 1));
    size_t batches = b.flush(r);
    NEXGEN_CHECK_EQ(batches, 3u);            // A, B, A -> 3 runs
    NEXGEN_CHECK_EQ(r.drawQuadsCalls, 3u);
    NEXGEN_CHECK_EQ(r.quads, 3u);
}

NEXGEN_TEST(sprite_batch_merges_same_texture_run) {
    CountingRenderer r;
    SpriteBatcher b;
    b.begin();
    b.draw(1, {0, 0}, {10, 10}, RectF(0, 0, 1, 1), Color(1, 1, 1, 1));
    b.draw(1, {0, 0}, {10, 10}, RectF(0, 0, 1, 1), Color(1, 1, 1, 1));
    b.draw(2, {0, 0}, {10, 10}, RectF(0, 0, 1, 1), Color(1, 1, 1, 1));
    size_t batches = b.flush(r);
    NEXGEN_CHECK_EQ(batches, 2u);            // A, A, B -> 2 runs
    NEXGEN_CHECK_EQ(r.drawQuadsCalls, 2u);
    NEXGEN_CHECK_EQ(r.quads, 3u);
}
