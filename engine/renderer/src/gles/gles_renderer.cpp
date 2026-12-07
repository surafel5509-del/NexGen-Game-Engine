// Compiled only with NEXGEN_ENABLE_GLES (Android/NDK). See header note.
#ifdef NEXGEN_ENABLE_GLES

#include "nexgen/renderer/gles/gles_renderer.h"
#include "nexgen/renderer/shaders.h"

#include <GLES3/gl3.h>
#include <cstring>
#include <string>

namespace nexgen {
namespace core {
namespace renderer {

namespace {

uint32_t compileShader(uint32_t type, const char* src) {
    const uint32_t sh = glCreateShader(type);
    glShaderSource(sh, 1, &src, nullptr);
    glCompileShader(sh);
    int ok = 0;
    glGetShaderiv(sh, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[512];
        glGetShaderInfoLog(sh, sizeof(log), nullptr, log);
        glDeleteShader(sh);
        return 0;
    }
    return sh;
}

uint32_t linkProgram(uint32_t vs, uint32_t fs) {
    const uint32_t p = glCreateProgram();
    glAttachShader(p, vs);
    glAttachShader(p, fs);
    glLinkProgram(p);
    int ok = 0;
    glGetProgramiv(p, GL_LINK_STATUS, &ok);
    if (!ok) {
        glDeleteProgram(p);
        return 0;
    }
    glDeleteShader(vs);
    glDeleteShader(fs);
    return p;
}

} // namespace

GLRenderer::~GLRenderer() { shutdown(); }

bool GLRenderer::initialize(uint32_t width, uint32_t height) {
    if (width == 0 || height == 0) return false;
    width_ = width; height_ = height;

    const char* version = reinterpret_cast<const char*>(glGetString(GL_VERSION));
    if (!version || std::strstr(version, "OpenGL ES 3") == nullptr)
        return false; // require GLES 3.0

    const uint32_t vs = compileShader(GL_VERTEX_SHADER, kSpriteVertexShaderGLSL);
    const uint32_t fs = compileShader(GL_FRAGMENT_SHADER, kSpriteFragmentShaderGLSL);
    if (vs == 0 || fs == 0) return false;
    program_ = linkProgram(vs, fs);
    if (program_ == 0) return false;

    uViewProj_ = glGetUniformLocation(program_, "uViewProj");
    uTex_      = glGetUniformLocation(program_, "uTex");

    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);
    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    // Vertex layout: vec2 pos(0), vec2 uv(1), vec4 color(2)
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          reinterpret_cast<void*>(offsetof(Vertex, pos)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          reinterpret_cast<void*>(offsetof(Vertex, uv)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          reinterpret_cast<void*>(offsetof(Vertex, color)));
    glBindVertexArray(0);
    return true;
}

void GLRenderer::shutdown() {
    if (vbo_) glDeleteBuffers(1, &vbo_);
    if (vao_) glDeleteVertexArrays(1, &vao_);
    for (auto& kv : textures_) glDeleteTextures(1, &kv.second);
    for (auto& kv : programs_) glDeleteProgram(kv.second);
    textures_.clear();
    programs_.clear();
    vao_ = vbo_ = program_ = 0;
}

TextureHandle GLRenderer::createTexture(uint32_t w, uint32_t h, const uint8_t* rgba8) {
    if (w == 0 || h == 0 || !rgba8) return kInvalidTexture;
    uint32_t tex = 0;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, rgba8);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    const TextureHandle hnd = nextTex_++;
    textures_[hnd] = tex;
    return hnd;
}

void GLRenderer::destroyTexture(TextureHandle h) {
    auto it = textures_.find(h);
    if (it == textures_.end()) return;
    glDeleteTextures(1, &it->second);
    textures_.erase(it);
}

ShaderHandle GLRenderer::createShaderProgram(const std::string& vs, const std::string& fs) {
    const uint32_t v = compileShader(GL_VERTEX_SHADER, vs.c_str());
    const uint32_t f = compileShader(GL_FRAGMENT_SHADER, fs.c_str());
    if (v == 0 || f == 0) return kInvalidShader;
    const uint32_t p = linkProgram(v, f);
    if (p == 0) return kInvalidShader;
    const ShaderHandle hnd = nextProg_++;
    programs_[hnd] = p;
    return hnd;
}

void GLRenderer::destroyShaderProgram(ShaderHandle h) {
    auto it = programs_.find(h);
    if (it == programs_.end()) return;
    glDeleteProgram(it->second);
    programs_.erase(it);
}

void GLRenderer::beginFrame(const math::Color& clearColor, const math::Mat4& viewProj) {
    glViewport(0, 0, width_, height_);
    glClearColor(clearColor.r, clearColor.g, clearColor.b, clearColor.a);
    glClear(GL_COLOR_BUFFER_BIT);
    glUseProgram(program_);
    glUniformMatrix4fv(uViewProj_, 1, GL_FALSE, viewProj.m);
    glUniform1i(uTex_, 0);
    glBindVertexArray(vao_);
    glActiveTexture(GL_TEXTURE0);
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    (void)viewProj;
}

void GLRenderer::drawQuads(TextureHandle tex, const Vertex* verts, size_t quadCount,
                           BlendMode blend) {
    (void)blend;
    auto it = textures_.find(tex);
    if (it != textures_.end())
        glBindTexture(GL_TEXTURE_2D, it->second);
    glBufferData(GL_ARRAY_BUFFER, quadCount * 4 * sizeof(Vertex), verts, GL_DYNAMIC_DRAW);
    glDrawArrays(GL_TRIANGLES, 0, static_cast<int>(quadCount) * 6);
}

void GLRenderer::endFrame() {
    glBindVertexArray(0);
    glFlush();
}

} // namespace renderer
} // namespace core
} // namespace nexgen

#endif // NEXGEN_ENABLE_GLES
