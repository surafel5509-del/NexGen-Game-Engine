#include "nexgen/renderer/camera.h"
#include "nexgen/renderer/headless/software_renderer.h"
#include "nexgen/renderer/sprite_batch.h"
#include "nexgen/renderer/texture_manager.h"
#include "test_framework.h"

#include <vector>

using namespace nexgen::core::renderer;
using namespace nexgen::core::math;

NEXGEN_TEST(software_renderer_clear) {
    SoftwareRenderer r;
    r.initialize(32, 32);
    OrthographicCamera2D cam;
    cam.viewport = Vec2(32, 32);
    cam.position = Vec2(16, 16);
    r.beginFrame(Color::fromRGBA8(10, 20, 30, 255), cam.viewProjection());
    r.endFrame();

    std::vector<uint8_t> px(32 * 32 * 4);
    NEXGEN_CHECK(r.readPixels(px.data()));
    NEXGEN_CHECK_EQ(px[0], 10);
    NEXGEN_CHECK_EQ(px[1], 20);
    NEXGEN_CHECK_EQ(px[2], 30);
    NEXGEN_CHECK_EQ(px[3], 255);
}

// The "first rendered sprite": a textured quad is submitted through the renderer
// pipeline and rasterized into the framebuffer. We assert the covered pixel is
// the texture color and an outside pixel is still the clear color.
NEXGEN_TEST(software_renderer_draws_sprite) {
    const int W = 64, H = 64;
    SoftwareRenderer r;
    r.initialize(W, H);

    uint8_t tex[2 * 2 * 4];
    for (int i = 0; i < 4; ++i) {
        tex[i * 4 + 0] = 255;
        tex[i * 4 + 1] = 0;
        tex[i * 4 + 2] = 0;
        tex[i * 4 + 3] = 255;
    }
    TextureManager tm(r);
    TextureHandle h = tm.load("red", 2, 2, tex);

    OrthographicCamera2D cam;
    cam.viewport = Vec2(W, H);
    cam.position = Vec2(W / 2.0f, H / 2.0f);
    cam.zoom = 1.0f;
    r.beginFrame(Color::fromRGBA8(0, 0, 0, 255), cam.viewProjection());

    SpriteBatcher b;
    b.begin();
    b.draw(h, Vec2(W / 2.0f, H / 2.0f), Vec2(32, 32), RectF(0, 0, 1, 1), Color(1, 1, 1, 1));
    b.flush(r);
    r.endFrame();

    std::vector<uint8_t> px(static_cast<size_t>(W) * H * 4);
    NEXGEN_CHECK(r.readPixels(px.data()));

    const int cx = W / 2, cy = H / 2;
    size_t idx = (static_cast<size_t>(cy) * W + cx) * 4;
    NEXGEN_CHECK_EQ(px[idx + 0], 255);
    NEXGEN_CHECK_EQ(px[idx + 1], 0);
    NEXGEN_CHECK_EQ(px[idx + 2], 0);
    NEXGEN_CHECK_EQ(px[idx + 3], 255);

    // Corner pixel is outside the sprite -> remains clear (black).
    NEXGEN_CHECK_EQ(px[0], 0);
    NEXGEN_CHECK_EQ(px[1], 0);
    NEXGEN_CHECK_EQ(px[2], 0);

    NEXGEN_CHECK_EQ(r.drawCallCount(), 1u);
}
