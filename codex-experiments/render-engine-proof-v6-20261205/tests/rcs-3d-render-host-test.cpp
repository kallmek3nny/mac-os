// SPDX-License-Identifier: MIT
// Host verification of unified Tiger Lake RCS 3D render-pass composer:
// multi-draw, 4x4 MVP push constants, D32_FLOAT depth buffer, alpha blending,
// custom viewport & scissor rects, LoadActionLoad, and 2D sampled textures.
#include "IntelGtRcs3dRender.hpp"

#include <cstdio>
#include <cstring>

static int gChecks = 0;
static int gFailures = 0;

static void check(bool condition, const char *label)
{
    ++gChecks;
    if (!condition) {
        ++gFailures;
        std::fprintf(stderr, "FAIL: %s\n", label);
    }
}

static IGU32 f32(float v)
{
    IGU32 bits = 0u;
    std::memcpy(&bits, &v, sizeof(bits));
    return bits;
}

static void setIdentityMvp(unsigned int mvp[16])
{
    for (int i = 0; i < 16; ++i) mvp[i] = 0u;
    mvp[0] = mvp[5] = mvp[10] = mvp[15] = f32(1.0f);
}

static IgGtRenderPassRequest makeMultiFeatureRequest()
{
    IgGtRenderPassRequest req{};
    req.width = 24u;
    req.height = 20u;
    req.loadAction = IGGT_LOAD_ACTION_CLEAR;
    req.clearColor = 0xFF000000u;
    req.clearDepthBits = f32(1.0f);
    req.flags = IGGT_RENDER_FLAG_DEPTH_ENABLE | IGGT_RENDER_FLAG_TEX_ENABLE | IGGT_RENDER_FLAG_RELEASE_AFTER;
    req.texWidth = 4u;
    req.texHeight = 4u;
    req.vertexCount = 10u;
    req.drawCount = 3u;

    // Draw 0: opaque 3D depth-tested triangle (TRILIST, verts 0..2)
    req.vertices[0] = {f32(-0.8f), f32(-0.8f), f32(0.5f), f32(1.0f), f32(1.0f), f32(0.0f), f32(0.0f), f32(1.0f)};
    req.vertices[1] = {f32( 0.8f), f32(-0.8f), f32(0.5f), f32(1.0f), f32(0.0f), f32(1.0f), f32(0.0f), f32(1.0f)};
    req.vertices[2] = {f32( 0.0f), f32( 0.8f), f32(0.5f), f32(1.0f), f32(0.0f), f32(0.0f), f32(1.0f), f32(1.0f)};
    // Draw 1: alpha-blended closer triangle with scissor + custom viewport (verts 3..5)
    req.vertices[3] = {f32(-0.5f), f32(-0.5f), f32(0.2f), f32(1.0f), f32(1.0f), f32(1.0f), f32(0.0f), f32(0.5f)};
    req.vertices[4] = {f32( 0.5f), f32(-0.5f), f32(0.2f), f32(1.0f), f32(1.0f), f32(1.0f), f32(0.0f), f32(0.5f)};
    req.vertices[5] = {f32( 0.0f), f32( 0.5f), f32(0.2f), f32(1.0f), f32(1.0f), f32(1.0f), f32(0.0f), f32(0.5f)};
    // Draw 2: textured quad (TRISTRIP, verts 6..9)
    req.vertices[6] = {f32(-1.0f), f32(-1.0f), f32(0.8f), f32(1.0f), f32(0.0f), f32(1.0f), f32(0.0f), f32(1.0f)};
    req.vertices[7] = {f32( 1.0f), f32(-1.0f), f32(0.8f), f32(1.0f), f32(1.0f), f32(1.0f), f32(0.0f), f32(1.0f)};
    req.vertices[8] = {f32(-1.0f), f32( 1.0f), f32(0.8f), f32(1.0f), f32(0.0f), f32(0.0f), f32(0.0f), f32(1.0f)};
    req.vertices[9] = {f32( 1.0f), f32( 1.0f), f32(0.8f), f32(1.0f), f32(1.0f), f32(0.0f), f32(0.0f), f32(1.0f)};

    // 4x4 checkerboard texture
    for (IGU32 i = 0u; i < 16u; ++i)
        req.texturePixels[i] = ((i / 4u + i % 4u) & 1u) ? 0xFFFFFFFFu : 0xFF0000FFu;

    req.draws[0].topology = IGGT_TOPO_TRILIST;
    req.draws[0].vertexStart = 0u;
    req.draws[0].vertexCount = 3u;
    req.draws[0].psMode = IGGT_PS_MODE_VERTEX_COLOR;
    req.draws[0].cullMode = IGGT_CULL_NONE;
    req.draws[0].depthTestEnable = 1u;
    req.draws[0].depthWriteEnable = 1u;
    req.draws[0].depthCompareFunc = IGGT_CMP_LESS;
    setIdentityMvp(req.draws[0].mvpBits);

    req.draws[1].topology = IGGT_TOPO_TRILIST;
    req.draws[1].vertexStart = 3u;
    req.draws[1].vertexCount = 3u;
    req.draws[1].psMode = IGGT_PS_MODE_VERTEX_COLOR;
    req.draws[1].cullMode = IGGT_CULL_BACK;
    req.draws[1].frontCCW = 1u;
    req.draws[1].depthTestEnable = 1u;
    req.draws[1].depthWriteEnable = 0u;
    req.draws[1].depthCompareFunc = IGGT_CMP_LEQUAL;
    req.draws[1].blendEnable = 1u;
    req.draws[1].srcColorFactor = IGGT_BLEND_SRC_ALPHA;
    req.draws[1].dstColorFactor = IGGT_BLEND_INV_SRC_ALPHA;
    req.draws[1].colorBlendOp = IGGT_BLEND_OP_ADD;
    req.draws[1].srcAlphaFactor = IGGT_BLEND_ONE;
    req.draws[1].dstAlphaFactor = IGGT_BLEND_INV_SRC_ALPHA;
    req.draws[1].alphaBlendOp = IGGT_BLEND_OP_ADD;
    req.draws[1].scissorEnable = 1u;
    req.draws[1].scissorMinX = 2u; req.draws[1].scissorMaxX = 20u;
    req.draws[1].scissorMinY = 3u; req.draws[1].scissorMaxY = 18u;
    req.draws[1].customViewport = 1u;
    req.draws[1].vpOriginX = 2u; req.draws[1].vpOriginY = 2u;
    req.draws[1].vpWidth = 18u; req.draws[1].vpHeight = 14u;
    req.draws[1].vpMinDepthBits = f32(0.0f);
    req.draws[1].vpMaxDepthBits = f32(1.0f);
    setIdentityMvp(req.draws[1].mvpBits);

    req.draws[2].topology = IGGT_TOPO_TRISTRIP;
    req.draws[2].vertexStart = 6u;
    req.draws[2].vertexCount = 4u;
    req.draws[2].psMode = IGGT_PS_MODE_TEXTURE_2D;
    req.draws[2].cullMode = IGGT_CULL_NONE;
    req.draws[2].depthTestEnable = 1u;
    req.draws[2].depthWriteEnable = 1u;
    req.draws[2].depthCompareFunc = IGGT_CMP_LESS;
    req.draws[2].samplerFilter = IGGT_FILTER_LINEAR;
    req.draws[2].samplerAddrMode = IGGT_ADDR_CLAMP;
    setIdentityMvp(req.draws[2].mvpBits);
    return req;
}

static void testValidation()
{
    IgGtRenderPassRequest req = makeMultiFeatureRequest();
    check(igGtRcsRenderPassValidate(&req), "valid 3-draw multi-feature pass accepted");

    check(!igGtRcsRenderPassValidate(nullptr), "null req refused");
    req.flags |= 0x80u;
    check(!igGtRcsRenderPassValidate(&req), "unknown flag refused");
    req = makeMultiFeatureRequest(); req.flags &= ~IGGT_RENDER_FLAG_DEPTH_ENABLE;
    check(!igGtRcsRenderPassValidate(&req), "depth draw without DEPTH_ENABLE refused");
    req = makeMultiFeatureRequest(); req.flags &= ~IGGT_RENDER_FLAG_TEX_ENABLE; req.texWidth = 0; req.texHeight = 0;
    check(!igGtRcsRenderPassValidate(&req), "tex draw without TEX_ENABLE refused");
    req = makeMultiFeatureRequest(); req.draws[0].vertexCount = 4u;
    check(!igGtRcsRenderPassValidate(&req), "TRILIST non-multiple-of-3 refused");
    req = makeMultiFeatureRequest(); req.draws[1].scissorMaxX = req.width;
    check(!igGtRcsRenderPassValidate(&req), "scissor OOB refused");
    req = makeMultiFeatureRequest(); req.draws[1].vpOriginX = 10u; req.draws[1].vpWidth = 15u;
    check(!igGtRcsRenderPassValidate(&req), "viewport exceeding target refused");
    req = makeMultiFeatureRequest(); req.draws[1].srcColorFactor = 99u;
    check(!igGtRcsRenderPassValidate(&req), "invalid blend factor refused");
    req = makeMultiFeatureRequest(); req.draws[2].mvpBits[0] = 0x7FC00000u;
    check(!igGtRcsRenderPassValidate(&req), "NaN MVP element refused");
    req = makeMultiFeatureRequest(); req.vertices[0].zBits = 0x7F800000u;
    check(!igGtRcsRenderPassValidate(&req), "Inf vertex coord refused");
    req = makeMultiFeatureRequest(); req.drawCount = 9u;
    check(!igGtRcsRenderPassValidate(&req), "drawCount > 8 refused");
    req = makeMultiFeatureRequest(); req.draws[0].fillMode = 2u;
    check(!igGtRcsRenderPassValidate(&req), "unsupported fillMode refused");
    req = makeMultiFeatureRequest(); req.draws[0].colorWriteDisableMask = 16u;
    check(!igGtRcsRenderPassValidate(&req), "out-of-range colorWriteDisableMask refused");
    req = makeMultiFeatureRequest(); req.draws[0].depthClipDisable = 2u;
    check(!igGtRcsRenderPassValidate(&req), "invalid depthClipDisable refused");
    req = makeMultiFeatureRequest(); req.draws[0].depthBiasEnable = 1u; req.draws[0].depthBiasConstantBits = 0x7FC00000u;
    check(!igGtRcsRenderPassValidate(&req), "NaN depthBias constant refused");
    req = makeMultiFeatureRequest(); req.draws[0].depthBiasEnable = 0u; req.draws[0].depthBiasSlopeBits = f32(1.0f);
    check(!igGtRcsRenderPassValidate(&req), "nonzero bias with depthBiasEnable=0 refused");
    req = makeMultiFeatureRequest();
    req.draws[0].fillMode = IGGT_FILL_WIREFRAME;
    req.draws[0].colorWriteDisableMask = IGGT_WRITE_DISABLE_ALL;
    req.draws[0].depthClipDisable = 1u;
    req.draws[0].depthBiasEnable = 1u;
    req.draws[0].depthBiasConstantBits = f32(2.0f);
    req.draws[0].depthBiasSlopeBits = f32(1.5f);
    req.draws[0].depthBiasClampBits = f32(0.01f);
    check(igGtRcsRenderPassValidate(&req), "valid wireframe + Z-prepass + depthClamp + depthBias accepted");
}

static void testViewportTranslateMath()
{
    for (IGU32 o = 0u; o <= 16u; ++o) {
        for (IGU32 s = 1u; s <= 16u; ++s) {
            const float expected = static_cast<float>(o) + static_cast<float>(s) * 0.5f;
            check(igGtRcsViewportTranslateBits(o, s) == f32(expected), "viewport translate exact");
        }
    }
}

static void testBatchAndImageAndMaxDraws()
{
    const IGU32 poolDwords = (IG_GTR3D_TEX_VA + IG_GTRT_TARGET_PAGE_BYTES) / sizeof(IGU32) + 1u;
    static IGU32 pool[32u * 1024u]; // 128 KiB static so stack stays small
    for (IGU32 i = 0u; i < poolDwords; ++i) pool[i] = 0xC0FFEEu;

    const IGU32 split16 = 0xD0000020u;
    IgGtRenderPassRequest bad = makeMultiFeatureRequest();
    bad.drawCount = 0u;
    check(!igGtRcsRenderPassWriteImage(pool, (poolDwords - 1u) * 4u, &bad, 1u, split16),
          "invalid request refused before pool writes");
    bool untouched = true;
    for (IGU32 i = 0u; i < poolDwords; ++i) if (pool[i] != 0xC0FFEEu) untouched = false;
    check(untouched, "refusal leaves pool untouched");

    IgGtRenderPassRequest req = makeMultiFeatureRequest();
    check(igGtRcsRenderPassWriteImage(pool, (poolDwords - 1u) * 4u, &req, 0x52435351u, split16),
          "valid 3-draw render pass written");
    check(pool[0x10000u / 4u] == 0xC0FFEEu && pool[poolDwords - 1u] == 0xC0FFEEu,
          "ring page and guard dword untouched");
    check(pool[IG_GTR3D_DEPTH_VA / 4u] == f32(1.0f) &&
          pool[IG_GTR3D_DEPTH_VA / 4u + 1023u] == f32(1.0f),
          "TileY depth page cleared to 1.0f");
    check(pool[IG_GTR3D_TEX_VA / 4u] == 0xFF0000FFu &&
          pool[IG_GTR3D_TEX_VA / 4u + 1u] == 0xFFFFFFFFu,
          "2D texture pixels populated");
    check(pool[(IG_GTRT_KERNEL_VA + IG_GTR3D_MVP_VS_OFFSET) / 4u] == IG_GTR3D_MVP_VS[0] &&
          pool[(IG_GTRT_KERNEL_VA + IG_GTR3D_RGB_PS_OFFSET) / 4u] == IG_GTRT_RGB_PS[0] &&
          pool[(IG_GTRT_KERNEL_VA + IG_GTR3D_TEX_PS_OFFSET) / 4u] == IG_GTR3D_TEX_PS[0] &&
          pool[(IG_GTRT_KERNEL_VA + IG_GTR3D_LIT_TEX_PS_OFFSET) / 4u] == IG_GTR3D_LIT_TEX_PS[0],
          "all four shader binaries placed cleanly");
    req.draws[2].psMode = IGGT_PS_MODE_LIT_TEXTURE_2D;
    check(igGtRcsRenderPassValidate(&req), "LIT_TEXTURE_2D mode accepted with TEX_ENABLE");

    // Verify worst-case 8-draw batch still fits inside 1024 dwords (4 KiB page).
    req.drawCount = 8u;
    for (IGU32 d = 3u; d < 8u; ++d) req.draws[d] = req.draws[2];
    static IgGtRcs3dRenderBatch maxBatch{};
    check(igGtRcsRenderPassComposeBatch(&maxBatch, &req, 0x52435352u, split16),
          "8-draw worst-case batch fits in 4 KiB page");
    check(maxBatch.count <= 1024u && !maxBatch.overflowed, "8-draw count <= 1024");

    // Verify LoadActionLoad preserves initialPixels and still pads outside rect.
    req = makeMultiFeatureRequest();
    req.loadAction = IGGT_LOAD_ACTION_LOAD;
    req.initialPixels[0] = 0xFFAA5511u;
    req.initialPixels[req.width * req.height - 1u] = 0xFF224466u;
    check(igGtRcsRenderPassWriteImage(pool, (poolDwords - 1u) * 4u, &req, 0x52435353u, split16),
          "LoadActionLoad write ok");
    check(pool[IG_GTRT_TARGET_VA / 4u] == 0xFFAA5511u &&
          pool[IG_GTRT_TARGET_VA / 4u + (req.height - 1u) * IG_GTRT_ROW_DWORDS + (req.width - 1u)] == 0xFF224466u &&
          pool[IG_GTRT_TARGET_VA / 4u + req.width] == IG_GTRT_PADDING,
          "LoadActionLoad preserves pixels and padding");

    // Verify readback & padding guard.
    static IgGtRenderPassResponse resp{};
    IGU32 padBad = 99u;
    check(igGtRcsRenderPassReadback(pool + IG_GTRT_TARGET_VA / 4u, IG_GTRT_TARGET_DWORDS,
                                    req.width, req.height, &resp, &padBad),
          "clean readback passes");
    check(padBad == 0u && resp.pixels[0] == 0xFFAA5511u &&
          resp.pixels[req.width * req.height - 1u] == 0xFF224466u,
          "readback pixels exact");
    pool[IG_GTRT_TARGET_VA / 4u + req.width] = 0u;
    check(!igGtRcsRenderPassReadback(pool + IG_GTRT_TARGET_VA / 4u, IG_GTRT_TARGET_DWORDS,
                                     req.width, req.height, &resp, &padBad) && padBad == 1u,
          "corrupted padding rejected");
}

int main()
{
    testValidation();
    testViewportTranslateMath();
    testBatchAndImageAndMaxDraws();
    std::printf("%d checks, %d failures\n", gChecks, gFailures);
    return gFailures == 0 ? 0 : 1;
}
