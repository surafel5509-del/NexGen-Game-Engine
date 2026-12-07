#include "nexgen/renderer/shader_manager.h"
#include "nexgen/renderer/headless/software_renderer.h"
#include "test_framework.h"

using namespace nexgen::core::renderer;

NEXGEN_TEST(shader_manager_load_and_find) {
    SoftwareRenderer r;
    r.initialize(8, 8);
    ShaderManager sm(r);

    ShaderHandle h1 = sm.load("sprite", "vs", "fs");
    NEXGEN_CHECK(h1 != kInvalidShader);

    ShaderHandle h2 = sm.load("sprite", "vs", "fs"); // de-dup by name
    NEXGEN_CHECK_EQ(h1, h2);

    NEXGEN_CHECK(sm.contains(h1));
    NEXGEN_CHECK(sm.find("sprite") == h1);
    NEXGEN_CHECK(sm.find("missing") == kInvalidShader);

    sm.unloadAll();
    NEXGEN_CHECK(!sm.contains(h1));
}
