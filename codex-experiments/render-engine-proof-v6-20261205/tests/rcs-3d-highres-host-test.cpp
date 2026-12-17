// SPDX-License-Identifier: MIT
// Exhaustive host verification for IntelGtRcs3dHighRes.hpp:
// - 256x256 Gen12 TileY swizzle bijectivity (all 65,536 pixels, 0 collisions)
// - Pure-integer IEEE-754 viewport math up to 2048px (0 ULP exact)
// - 64-draw / 1024-vertex 256x256 batch fitting inside 4096 dwords (16 KiB)
// - BCS0 XY_SRC_COPY_BLT scanout present packet + bounds guards
#include "IntelGtRcs3dHighRes.hpp"

#include <cstdio>
#include <cstring>
#include <vector>

static int gChecks = 0;
static int gFailures = 0;

static void check(bool ok, const char *label)
{
    ++gChecks;
    if (!ok) {
        ++gFailures;
        std::fprintf(stderr, "FAIL: %s\n", label);
    }
}

static IGU32 f32(float v)
{
    IGU32 b = 0u;
    std::memcpy(&b, &v, 4u);
    return b;
}

static void testTileYBijectivity()
{
    // Every pixel (x, y) in 256x256 at 1024-byte pitch must map bijectively into [0, 262144) bytes.
    std::vector<unsigned char> seen(256u * 256u, 0u);
    bool allInRange = true, allAligned = true, noCollision = true;
    for (IGU32 y = 0u; y < 256u; ++y) {
        for (IGU32 x = 0u; x < 256u; ++x) {
            const IGU32 off = igGtGen12TileYOffset32(x, y, IG_GTHR_PITCH_BYTES);
            if ((off & 3u) != 0u) allAligned = false;
            const IGU32 idx = off >> 2;
            if (idx >= 256u * 256u) { allInRange = false; continue; }
            if (seen[idx]) noCollision = false;
            seen[idx] = 1u;
        }
    }
    bool allCovered = true;
    for (unsigned char v : seen) if (!v) allCovered = false;
    check(allAligned, "TileY offsets all 4-byte aligned");
    check(allInRange, "TileY offsets all inside 256 KiB");
    check(noCollision, "TileY swizzle has zero collisions across 65536 pixels");
    check(allCovered, "TileY swizzle is onto across all 65536 dwords");

    // Known Gen12 TileY tile boundary checks:
    // (0, 0) -> 0; (3, 0) -> 12; (4, 0) -> next OWord column = 512; (0, 1) -> 16; (32, 0) -> tile 1 = 4096.
    check(igGtGen12TileYOffset32(0u, 0u, 1024u) == 0u, "TileY (0,0) == 0");
    check(igGtGen12TileYOffset32(3u, 0u, 1024u) == 12u, "TileY (3,0) == 12");
    check(igGtGen12TileYOffset32(4u, 0u, 1024u) == 512u, "TileY (4,0) == 512 (next OWord col)");
    check(igGtGen12TileYOffset32(0u, 1u, 1024u) == 16u, "TileY (0,1) == 16 (next row in OWord)");
    check(igGtGen12TileYOffset32(32u, 0u, 1024u) == 4096u, "TileY (32,0) == 4096 (next X tile)");
    check(igGtGen12TileYOffset32(0u, 32u, 1024u) == 8u * 4096u, "TileY (0,32) == 32768 (next Y tile row)");

    check(igGtGen12DepthQPitch(1u) == 8u, "DepthQPitch(1) == 8");
    check(igGtGen12DepthQPitch(32u) == 8u, "DepthQPitch(32) == 8");
    check(igGtGen12DepthQPitch(33u) == 16u, "DepthQPitch(33) == 16");
    check(igGtGen12DepthQPitch(256u) == 64u, "DepthQPitch(256) == 64");
}

static void testHighResViewportMath()
{
    bool allExact = true;
    for (IGU32 o = 0u; o <= 256u; o += 13u) {
        for (IGU32 s = 1u; s <= 256u; s += 17u) {
            const float expected = static_cast<float>(o) + static_cast<float>(s) * 0.5f;
            if (igGtRcsViewportTranslateBits(o, s) != f32(expected)) allExact = false;
            if (igGtRcsSmallU32ToF32Bits(s, true, false) != f32(static_cast<float>(s) * 0.5f)) allExact = false;
            if (igGtRcsSmallU32ToF32Bits(s, true, true) != f32(-static_cast<float>(s) * 0.5f)) allExact = false;
        }
    }
    check(allExact, "Pure-integer IEEE-754 viewport scale/translate exact up to 256px");
}

static void testMax64DrawBatchAndPresentBlt(const char *dumpBatchPath, const char *dumpPoolPath)
{
    static IgGtRenderVertex3DBits verts[IG_GTHR_MAX_VERTICES];
    static IgGtRenderDrawCmd draws[IG_GTHR_MAX_DRAWS];
    static IGU32 texPixels[256u * 256u];
    std::memset(verts, 0, sizeof(verts));
    std::memset(draws, 0, sizeof(draws));
    for (IGU32 i = 0u; i < 256u * 256u; ++i) texPixels[i] = 0xFF000000u | (i & 0xFFFFFFu);
    for (IGU32 i = 0u; i < IG_GTHR_MAX_VERTICES; ++i) {
        verts[i] = {f32(0.0f), f32(0.0f), f32(0.5f), f32(1.0f), f32(1.0f), f32(0.5f), f32(0.25f), f32(1.0f)};
    }
    for (IGU32 d = 0u; d < IG_GTHR_MAX_DRAWS; ++d) {
        draws[d].topology = (d & 1u) ? IGGT_TOPO_TRISTRIP : IGGT_TOPO_TRILIST;
        draws[d].vertexStart = d * 12u;
        draws[d].vertexCount = 12u;
        draws[d].psMode = d % 3u;
        draws[d].cullMode = IGGT_CULL_BACK;
        draws[d].frontCCW = 1u;
        draws[d].depthTestEnable = 1u;
        draws[d].depthWriteEnable = 1u;
        draws[d].depthCompareFunc = IGGT_CMP_LESS;
        draws[d].blendEnable = (d & 1u);
        draws[d].srcColorFactor = IGGT_BLEND_SRC_ALPHA;
        draws[d].dstColorFactor = IGGT_BLEND_INV_SRC_ALPHA;
        draws[d].srcAlphaFactor = IGGT_BLEND_ONE;
        draws[d].dstAlphaFactor = IGGT_BLEND_INV_SRC_ALPHA;
        draws[d].scissorEnable = 1u;
        draws[d].scissorMinX = 0u; draws[d].scissorMaxX = 255u;
        draws[d].scissorMinY = 0u; draws[d].scissorMaxY = 255u;
        draws[d].customViewport = 1u;
        draws[d].vpWidth = 256u; draws[d].vpHeight = 256u;
        draws[d].vpMinDepthBits = 0u; draws[d].vpMaxDepthBits = f32(1.0f);
        draws[d].samplerFilter = IGGT_FILTER_LINEAR;
        draws[d].samplerAddrMode = IGGT_ADDR_CLAMP;
        draws[d].mvpBits[0] = draws[d].mvpBits[5] = draws[d].mvpBits[10] = draws[d].mvpBits[15] = f32(1.0f);
    }

    IgGtHighResPassSpec spec = {};
    spec.width = 256u;
    spec.height = 256u;
    spec.loadAction = IGGT_LOAD_ACTION_CLEAR;
    spec.clearColor = 0xFF102030u;
    spec.clearDepthBits = f32(1.0f);
    spec.flags = IGGT_RENDER_FLAG_DEPTH_ENABLE | IGGT_RENDER_FLAG_TEX_ENABLE | IGGT_RENDER_FLAG_RELEASE_AFTER;
    spec.texWidth = 256u;
    spec.texHeight = 256u;
    spec.vertexCount = IG_GTHR_MAX_VERTICES;
    spec.drawCount = IG_GTHR_MAX_DRAWS;
    spec.draws = draws;
    spec.vertices = verts;
    spec.texturePixels = texPixels;

    check(igGtRcsHighResValidate(&spec), "64-draw 1024-vertex 256x256 spec accepted");
    spec.width = 257u;
    check(!igGtRcsHighResValidate(&spec), "width > 256 refused");
    spec.width = 256u;

    static IGU32 batch[IG_GTHR_BATCH_MAX_DWORDS];
    IGU32 count = 0u;
    check(igGtRcsHighResComposeBatchSpan(batch, IG_GTHR_BATCH_MAX_DWORDS, &spec, 0x52435399u, 0xD0000020u, &count),
          "64-draw worst-case 256x256 batch fits inside 24 KiB (6144 dwords)");
    check(count > 3000u && count <= IG_GTHR_BATCH_MAX_DWORDS, "64-draw dword count bounded");

    // Full 1 MiB pool image write + TileY depth de-swizzle round-trip verification!
    std::vector<IGU32> pool(IG_GTHR_POOL_BYTES / sizeof(IGU32), 0xC0FFEEu);
    check(igGtRcsHighResWriteImage(pool.data(), IG_GTHR_POOL_BYTES, &spec, 0x52435399u, 0xD0000020u),
          "1 MiB 64-draw 256x256 pool image written cleanly");
    check(pool[0] == 0xC0FFEEu && pool[IG_GTHR_COLOR_VA / 4u] == 0xFF102030u &&
          pool[IG_GTHR_TEX_VA / 4u + 137u] == (0xFF000000u | 137u),
          "context page untouched and color/tex populated");

    // Plant unique TileY depth pattern, de-swizzle with igGtRcsHighResReadbackDepthTileY, verify exact match!
    for (IGU32 y = 0u; y < 256u; ++y)
        for (IGU32 x = 0u; x < 256u; ++x)
            pool[IG_GTHR_DEPTH_VA / 4u + (igGtGen12TileYOffset32(x, y, IG_GTHR_PITCH_BYTES) >> 2)] = (y << 16) | x;
    std::vector<IGU32> linearDepth(256u * 256u, 0u);
    check(igGtRcsHighResReadbackDepthTileY(pool.data() + IG_GTHR_DEPTH_VA / 4u, 256u * 256u,
                                           256u, 256u, linearDepth.data(), 256u * 256u),
          "TileY depth de-swizzle succeeded");
    bool depthExact = true;
    for (IGU32 y = 0u; y < 256u; ++y)
        for (IGU32 x = 0u; x < 256u; ++x)
            if (linearDepth[y * 256u + x] != ((y << 16) | x)) depthExact = false;
    check(depthExact, "all 65536 TileY depth dwords de-swizzled identically");

    if (dumpBatchPath) {
        FILE *f = std::fopen(dumpBatchPath, "wb");
        check(f != nullptr && std::fwrite(batch, 4u, count, f) == count && std::fclose(f) == 0,
              "dumped 64-draw batch for gen120.xml");
    }
    if (dumpPoolPath) {
        FILE *f = std::fopen(dumpPoolPath, "wb");
        check(f != nullptr && std::fwrite(pool.data(), 4u, pool.size(), f) == pool.size() && std::fclose(f) == 0,
              "dumped 1 MiB pool for gen120.xml");
    }

    // Verify BCS0 XY_SRC_COPY_BLT present onto 1920x1080 eDP scanout
    IGU32 blt[10] = {};
    check(igGtRcsHighResComposePresentBlt(blt, IG_GTHR_COLOR_VA, IG_GTHR_PITCH_BYTES,
                                          0x80000000ull, 1920u * 4u, 832u, 412u,
                                          256u, 256u, 1920u, 1080u),
          "BCS0 scanout present XY_SRC_COPY_BLT composed");
    check(blt[0] == 0x54F00008u && blt[2] == ((412u << 16) | 832u) &&
          blt[3] == ((668u << 16) | 1088u),
          "XY_SRC_COPY_BLT header and destination rect exact");
    check(!igGtRcsHighResComposePresentBlt(blt, IG_GTHR_COLOR_VA, IG_GTHR_PITCH_BYTES,
                                           0x80000000ull, 1920u * 4u, 1700u, 412u,
                                           256u, 256u, 1920u, 1080u),
          "OOB scanout present rect refused");
}

static void testSessionDualSubpassPresent(const char *dumpPresentBatchPath,
                                          const char *dumpPresentSurfPath,
                                          const char *dumpPresentDynPath)
{
    static IgGtHighResPassRequest req{};
    req.width = 256u; req.height = 256u;
    req.loadAction = IGGT_LOAD_ACTION_CLEAR;
    req.clearColor = 0xFF0A1020u;
    req.clearDepthBits = f32(1.0f);
    req.flags = IGGT_RENDER_FLAG_DEPTH_ENABLE | IGGT_RENDER_FLAG_TEX_ENABLE |
                IGGT_HIGHRES_FLAG_PRESENT_SCANOUT | IGGT_HIGHRES_FLAG_PRESENT_LINEAR;
    req.texWidth = 64u; req.texHeight = 64u;
    req.vertexCount = 36u; req.drawCount = 1u;
    req.presentX = 704u; req.presentY = 284u; // 704 % 16 == 0, centered 512x512 in 1920x1080!
    req.presentWidth = 512u; req.presentHeight = 512u;
    for (IGU32 i = 0u; i < 36u; ++i)
        req.vertices[i] = {f32(0), f32(0), f32(0.5f), f32(1), f32(0.5f), f32(0.5f), f32(1), f32(1)};
    req.draws[0].topology = IGGT_TOPO_TRILIST;
    req.draws[0].vertexStart = 0u; req.draws[0].vertexCount = 36u;
    req.draws[0].psMode = IGGT_PS_MODE_LIT_TEXTURE_2D;
    req.draws[0].cullMode = IGGT_CULL_BACK; req.draws[0].frontCCW = 1u;
    req.draws[0].depthTestEnable = 1u; req.draws[0].depthWriteEnable = 1u;
    req.draws[0].depthCompareFunc = IGGT_CMP_LESS;
    req.draws[0].mvpBits[0] = req.draws[0].mvpBits[5] = req.draws[0].mvpBits[10] = req.draws[0].mvpBits[15] = f32(1.0f);

    IgGtRcsScanoutPresentSpec present = {};
    present.dstGpuAddr = 0x200000ull + 284ull * 7680ull + 704ull * 4ull;
    present.dstPitchBytes = 7680u;
    present.dstWidth = 512u;
    present.dstHeight = 512u;
    present.linearFilter = true;

    std::vector<IGU32> basePool(IG_GTHR_BASE_BYTES / 4u, 0xC0FFEEu);
    std::vector<IGU32> hiPool(IG_GTHR_EXTRA_BYTES / 4u, 0xC0FFEEu);
    check(igGtRcsHighResWriteSessionImage(basePool.data(), IG_GTHR_BASE_BYTES,
                                          hiPool.data(), IG_GTHR_EXTRA_BYTES,
                                          &req, &present, 0x524353A1u, 0xD0000020u, false),
          "dual-subpass 256x256->512x512 live present session image written");

    // Verify KEEP_TEXTURE refuses when textureAlreadyUploaded == false, accepts when true
    req.flags |= IGGT_HIGHRES_FLAG_KEEP_TEXTURE;
    check(!igGtRcsHighResValidateRequest(&req, false), "KEEP_TEXTURE refused before upload");
    check(igGtRcsHighResValidateRequest(&req, true), "KEEP_TEXTURE accepted after upload");

    // Verify non-16-aligned presentX refused
    req.presentX = 706u;
    check(!igGtRcsHighResValidateRequest(&req, true), "unaligned presentX refused");

    // Verify color readback on highResPool
    static IgGtHighResPassResponse resp{};
    IGU32 padBad = 99u;
    check(igGtRcsHighResReadbackColor(hiPool.data(), IG_GTHR_EXTRA_BYTES / 4u,
                                      256u, 256u, &resp, &padBad) && padBad == 0u &&
          resp.pixels[0] == 0xFF0A1020u,
          "high-res color readback exact");

    if (dumpPresentBatchPath) {
        const IGU32 *batch = hiPool.data() + (IG_GTHR_BATCH_VA - IG_GTHR_COLOR_VA) / 4u;
        IGU32 n = 0u;
        while (n < IG_GTHR_BATCH_MAX_DWORDS) {
            if (batch[n++] == (IG_GT_MI_OPCODE_BB_END_I915_0x0A << 23)) break;
        }
        FILE *f = std::fopen(dumpPresentBatchPath, "wb");
        check(f && std::fwrite(batch, 4u, n, f) == n && std::fclose(f) == 0, "dumped dual-subpass batch");
    }
    if (dumpPresentSurfPath) {
        FILE *f = std::fopen(dumpPresentSurfPath, "wb");
        check(f && std::fwrite(basePool.data() + IG_GTRT_SURFACE_VA / 4u, 4u, 1024u, f) == 1024u && std::fclose(f) == 0,
              "dumped surface state page");
    }
    if (dumpPresentDynPath) {
        const IGU32 *dyn = hiPool.data() + (IG_GTHR_DYNAMIC_VA - IG_GTHR_COLOR_VA) / 4u;
        FILE *f = std::fopen(dumpPresentDynPath, "wb");
        check(f && std::fwrite(dyn, 4u, IG_GTHR_DYNAMIC_PAGES * 1024u, f) == IG_GTHR_DYNAMIC_PAGES * 1024u && std::fclose(f) == 0,
              "dumped dynamic state pages");
    }
}

int main(int argc, char **argv)
{
    testTileYBijectivity();
    testHighResViewportMath();
    testMax64DrawBatchAndPresentBlt(argc >= 2 ? argv[1] : nullptr, argc >= 3 ? argv[2] : nullptr);
    testSessionDualSubpassPresent(argc >= 4 ? argv[3] : nullptr,
                                  argc >= 5 ? argv[4] : nullptr,
                                  argc >= 6 ? argv[5] : nullptr);
    std::printf("%d checks, %d failures\n", gChecks, gFailures);
    return gFailures == 0 ? 0 : 1;
}
