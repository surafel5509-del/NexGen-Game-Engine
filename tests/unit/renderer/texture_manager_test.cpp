#include "nexgen/renderer/texture_manager.h"
#include "nexgen/renderer/headless/software_renderer.h"
#include "test_framework.h"

using namespace nexgen::core::renderer;

NEXGEN_TEST(texture_manager_load_and_dedup) {
    SoftwareRenderer r;
    r.initialize(64, 64);
    TextureManager tm(r);

    uint8_t px[4] = {255, 0, 0, 255};
    TextureHandle h1 = tm.load("red", 1, 1, px);
    NEXGEN_CHECK(h1 != kInvalidTexture);

    TextureHandle h2 = tm.load("red", 1, 1, px); // same name -> same handle
    NEXGEN_CHECK_EQ(h1, h2);

    NEXGEN_CHECK(tm.contains(h1));
    NEXGEN_CHECK_EQ(tm.width(h1), 1u);
    NEXGEN_CHECK_EQ(tm.height(h1), 1u);

    TextureHandle h3 = tm.load("blue", 1, 1, px);
    NEXGEN_CHECK(h3 != h1);
    NEXGEN_CHECK(tm.find("blue") == h3);

    tm.unload("red");
    NEXGEN_CHECK(!tm.contains(h1));
}
