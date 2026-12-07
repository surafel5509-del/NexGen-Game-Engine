#include "nexgen/renderer/headless/software_renderer.h"

#include <algorithm>
#include <cstring>

namespace nexgen {
namespace core {
namespace renderer {

bool SoftwareRenderer::initialize(uint32_t width, uint32_t height) {
    if (width == 0 || height == 0) return false;
    width_ = width;
    height_ = height;
    framebuffer_.assign(static_cast<size_t>(width) * height * 4, 0);
    return true;
}

void SoftwareRenderer::shutdown() {
    framebuffer_.clear();
    textures_.clear();
    width_ = height_ = 0;
}

TextureHandle SoftwareRenderer::createTexture(uint32_t w, uint32_t h, const uint8_t* rgba8) {
    if (w == 0 || h == 0 || !rgba8) return kInvalidTexture;
    CpuTexture t;
    t.w = w; t.h = h;
    t.data.assign(rgba8, rgba8 + static_cast<size_t>(w) * h * 4);
    const TextureHandle hnd = nextTex_++;
    textures_[hnd] = std::move(t);
    return hnd;
}

void SoftwareRenderer::destroyTexture(TextureHandle h) {
    textures_.erase(h);
}

void SoftwareRenderer::beginFrame(const math::Color& clearColor, const math::Mat4& viewProj) {
    viewProj_ = viewProj;
    uint8_t r, g, b, a;
    clearColor.toRGBA8(r, g, b, a);
    uint8_t* px = framebuffer_.data();
    for (size_t i = 0; i < framebuffer_.size(); i += 4) {
        px[i] = r; px[i + 1] = g; px[i + 2] = b; px[i + 3] = a;
    }
}

bool SoftwareRenderer::readPixels(uint8_t* rgba8Out) const {
    if (!rgba8Out || framebuffer_.empty()) return false;
    std::memcpy(rgba8Out, framebuffer_.data(), framebuffer_.size());
    return true;
}

void SoftwareRenderer::drawQuads(TextureHandle tex, const Vertex* verts,
                                 size_t quadCount, BlendMode blend) {
    const CpuTexture* t = (tex == kInvalidTexture) ? nullptr : [&]() -> const CpuTexture* {
        auto it = textures_.find(tex);
        return it == textures_.end() ? nullptr : &it->second;
    }();
    for (size_t q = 0; q < quadCount; ++q)
        rasterizeQuad(t, verts + q * 4, blend);
    drawCallCount_ += quadCount;
}

void SoftwareRenderer::rasterizeQuad(const CpuTexture* tex, const Vertex* v, BlendMode blend) {
    // World -> clip (w == 1 for our ortho) -> screen (y flipped, top-left origin).
    auto toScreen = [this](const math::Vec2& p) -> math::Vec2 {
        const math::Vec3 c = viewProj_.transformPoint(math::Vec3{p.x, p.y, 0.0f});
        const float sx = (c.x * 0.5f + 0.5f) * static_cast<float>(width_);
        const float sy = (1.0f - (c.y * 0.5f + 0.5f)) * static_cast<float>(height_);
        return {sx, sy};
    };

    const math::Vec2 s0 = toScreen(v[0].pos);
    const math::Vec2 s1 = toScreen(v[1].pos);
    const math::Vec2 s2 = toScreen(v[2].pos);
    const math::Vec2 s3 = toScreen(v[3].pos);

    const auto fillTri = [&](const math::Vec2& a, const math::Vec2& b, const math::Vec2& c,
                             const Vertex& va, const Vertex& vb, const Vertex& vc) {
        const float area = (b.y - c.y) * (a.x - c.x) + (c.x - b.x) * (a.y - c.y);
        if (std::abs(area) < 1e-6f) return;
        const float inv = 1.0f / area;

        const int minX = std::max(0,            (int)std::floor(std::min({a.x, b.x, c.x})));
        const int maxX = std::min((int)width_ - 1, (int)std::ceil(std::max({a.x, b.x, c.x})));
        const int minY = std::max(0,            (int)std::floor(std::min({a.y, b.y, c.y})));
        const int maxY = std::min((int)height_ - 1, (int)std::ceil(std::max({a.y, b.y, c.y})));
        if (maxX < minX || maxY < minY) return;

        for (int y = minY; y <= maxY; ++y) {
            for (int x = minX; x <= maxX; ++x) {
                const float px = static_cast<float>(x) + 0.5f;
                const float py = static_cast<float>(y) + 0.5f;
                float w0 = ((b.y - c.y) * (px - c.x) + (c.x - b.x) * (py - c.y)) * inv;
                float w1 = ((c.y - a.y) * (px - c.x) + (a.x - c.x) * (py - c.y)) * inv;
                float w2 = 1.0f - w0 - w1;
                if (w0 < 0.0f || w1 < 0.0f || w2 < 0.0f) continue;

                math::Vec2 uv{
                    w0 * va.uv.x + w1 * vb.uv.x + w2 * vc.uv.x,
                    w0 * va.uv.y + w1 * vb.uv.y + w2 * vc.uv.y
                };
                math::Color col{
                    w0 * va.color.r + w1 * vb.color.r + w2 * vc.color.r,
                    w0 * va.color.g + w1 * vb.color.g + w2 * vc.color.g,
                    w0 * va.color.b + w1 * vb.color.b + w2 * vc.color.b,
                    w0 * va.color.a + w1 * vb.color.a + w2 * vc.color.a
                };

                uint8_t sr = 0, sg = 0, sb = 0, sa = 255;
                if (tex) {
                    const int tx = std::clamp((int)(uv.x * (tex->w - 1)), 0, (int)tex->w - 1);
                    const int ty = std::clamp((int)(uv.y * (tex->h - 1)), 0, (int)tex->h - 1);
                    const size_t idx = (static_cast<size_t>(ty) * tex->w + tx) * 4;
                    sr = tex->data[idx]; sg = tex->data[idx + 1];
                    sb = tex->data[idx + 2]; sa = tex->data[idx + 3];
                } else {
                    sa = static_cast<uint8_t>(col.a * 255.0f);
                }
                // src-over alpha blend
                const float fa = (tex ? (sa / 255.0f) * col.a : col.a);
                const float invA = 1.0f - fa;

                const size_t pidx = (static_cast<size_t>(y) * width_ + x) * 4;
                uint8_t& dr = framebuffer_[pidx];
                uint8_t& dg = framebuffer_[pidx + 1];
                uint8_t& db = framebuffer_[pidx + 2];
                uint8_t& da = framebuffer_[pidx + 3];

                const auto blendCh = [&](uint8_t src, uint8_t dst) -> uint8_t {
                    const float s = src / 255.0f * fa + dst / 255.0f * invA;
                    int i = static_cast<int>(s * 255.0f + 0.5f);
                    return static_cast<uint8_t>(i < 0 ? 0 : (i > 255 ? 255 : i));
                };
                dr = blendCh(sr, dr);
                dg = blendCh(sg, dg);
                db = blendCh(sb, db);
                // alpha channel: combine (reasonable for an offscreen buffer)
                da = blendCh(255, da);
                (void)blend;
            }
        }
    };

    fillTri(s0, s1, s2, v[0], v[1], v[2]);
    fillTri(s0, s2, s3, v[0], v[2], v[3]);
}

} // namespace renderer
} // namespace core
} // namespace nexgen
