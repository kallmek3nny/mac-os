// SPDX-License-Identifier: MIT
// Host verification of parameterized Tiger Lake RCS 3D smooth-RGBA triangle composer.
#include "IntelGtRcsTriangleRgb.hpp"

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

static IGU32 f32Bits(float v)
{
    IGU32 bits = 0u;
    std::memcpy(&bits, &v, sizeof(bits));
    return bits;
}

static IgGtTriangleDrawRequest sampleRequest()
{
    IgGtTriangleDrawRequest req{};
    req.width = 21u;
    req.height = 17u;
    req.clearColor = 0xFF102030u;
    req.reserved = 0u;
    req.vertices[0] = {f32Bits(-1.0f), f32Bits(-1.0f), f32Bits(1.0f), f32Bits(0.0f), f32Bits(0.0f), f32Bits(1.0f)};
    req.vertices[1] = {f32Bits( 1.0f), f32Bits(-1.0f), f32Bits(0.0f), f32Bits(1.0f), f32Bits(0.0f), f32Bits(1.0f)};
    req.vertices[2] = {f32Bits(-1.0f), f32Bits( 0.5f), f32Bits(0.0f), f32Bits(0.0f), f32Bits(1.0f), f32Bits(1.0f)};
    return req;
}

static void testIntegerFloatBitEncoding()
{
    // Verify exact IEEE-754 bit patterns against native float conversions for all 1..32.
    check(igGtRcsSmallU32ToF32Bits(0u, false, false) == 0u, "0.0f exact");
    check(igGtRcsSmallU32ToF32Bits(21u, true, false) == 0x41280000u, "10.5f exact");
    check(igGtRcsSmallU32ToF32Bits(17u, true, true) == 0xC1080000u, "-8.5f exact");
    check(igGtRcsSmallU32ToF32Bits(20u, false, false) == 0x41A00000u, "20.0f exact");
    check(igGtRcsSmallU32ToF32Bits(16u, false, false) == 0x41800000u, "16.0f exact");
    for (IGU32 n = 1u; n <= 32u; ++n) {
        check(igGtRcsSmallU32ToF32Bits(n, false, false) == f32Bits(static_cast<float>(n)),
              "integer float exact");
        check(igGtRcsSmallU32ToF32Bits(n, true, false) == f32Bits(static_cast<float>(n) * 0.5f),
              "half float exact");
        check(igGtRcsSmallU32ToF32Bits(n, true, true) == f32Bits(-static_cast<float>(n) * 0.5f),
              "neg half float exact");
    }
}

static void testValidation()
{
    IGU32 verts[3][6];
    IgGtTriangleDrawRequest req = sampleRequest();
    check(igGtRcsTriangleRgbValidateRequest(&req, verts), "valid request accepted");
    check(verts[0][0] == f32Bits(-1.0f) && verts[1][3] == f32Bits(1.0f) && verts[2][4] == f32Bits(1.0f),
          "validated vertex bits preserved");

    // Negative zero normalized to +0.0f.
    req.vertices[0].rBits = 0x80000000u;
    check(igGtRcsTriangleRgbValidateRequest(&req, verts) && verts[0][2] == 0u, "-0.0 normalized to +0.0");
    req = sampleRequest();

    // Refusals: null, reserved, dimensions, NaN, Inf, out-of-range pos/color.
    check(!igGtRcsTriangleRgbValidateRequest(nullptr, verts), "null req refused");
    req.reserved = 1u;
    check(!igGtRcsTriangleRgbValidateRequest(&req, verts), "nonzero reserved refused");
    req = sampleRequest(); req.width = 0u;
    check(!igGtRcsTriangleRgbValidateRequest(&req, verts), "zero width refused");
    req = sampleRequest(); req.width = 33u;
    check(!igGtRcsTriangleRgbValidateRequest(&req, verts), "width > 32 refused");
    req = sampleRequest(); req.height = 32u;
    check(!igGtRcsTriangleRgbValidateRequest(&req, verts), "height > 31 refused");
    req = sampleRequest(); req.vertices[0].xBits = 0x7FC00000u; // NaN
    check(!igGtRcsTriangleRgbValidateRequest(&req, verts), "NaN pos refused");
    req = sampleRequest(); req.vertices[0].yBits = 0x7F800000u; // +Inf
    check(!igGtRcsTriangleRgbValidateRequest(&req, verts), "Inf pos refused");
    req = sampleRequest(); req.vertices[1].xBits = f32Bits(1.01f);
    check(!igGtRcsTriangleRgbValidateRequest(&req, verts), "pos > 1 refused");
    req = sampleRequest(); req.vertices[2].rBits = f32Bits(-0.01f);
    check(!igGtRcsTriangleRgbValidateRequest(&req, verts), "negative color refused");
    req = sampleRequest(); req.vertices[2].aBits = f32Bits(1.5f);
    check(!igGtRcsTriangleRgbValidateRequest(&req, verts), "color > 1 refused");
}

static void testImageBatchAndReadback()
{
    const IGU32 poolDwords = (IG_GTRT_KERNEL_VA + IG_GTRT_TARGET_PAGE_BYTES) / sizeof(IGU32) + 1u;
    IGU32 pool[poolDwords];
    for (IGU32 i = 0u; i < poolDwords; ++i) pool[i] = 0xC0FFEEu;

    const IGU32 split16 = (16u << 1) | (104u << 25);
    IgGtTriangleDrawRequest bad = sampleRequest();
    bad.width = 0u;
    check(!igGtRcsTriangleRgbWriteImage(pool, (poolDwords - 1u) * 4u, &bad, 1u, split16),
          "bad request refused before pool writes");
    check(!igGtRcsTriangleRgbWriteImage(pool, (poolDwords - 1u) * 4u, &bad, 1u, 0u),
          "bad L3 refused");
    bool untouched = true;
    for (IGU32 i = 0u; i < poolDwords; ++i) if (pool[i] != 0xC0FFEEu) untouched = false;
    check(untouched, "refusals leave pool untouched");

    const IgGtTriangleDrawRequest req = sampleRequest();
    const IGU32 seq = 0x52435341u;
    check(igGtRcsTriangleRgbWriteImage(pool, (poolDwords - 1u) * 4u, &req, seq, split16),
          "valid RGB image write ok");
    check(pool[0x10000u / 4u] == 0xC0FFEEu && pool[0x1B000u / 4u] == 0xC0FFEEu &&
          pool[poolDwords - 1u] == 0xC0FFEEu, "unowned pages and guard dword untouched");
    check(pool[IG_GTRT_TARGET_VA / 4u] == req.clearColor, "target pixel 0 initialized to clearColor");
    check(pool[(IG_GTRT_TARGET_VA + req.width * 4u) / 4u] == IG_GTRT_PADDING, "row padding sentinel set");
    check(pool[(IG_GTRT_KERNEL_VA + IG_GTRT_VS_OFFSET) / 4u] == IG_GTRT_RGB_VS[0], "RGB VS placed");
    check(pool[(IG_GTRT_KERNEL_VA + IG_GTRT_RGB_PS_OFFSET) / 4u] == IG_GTRT_RGB_PS[0], "RGB PS placed");

    IgGtRcsTriangleBatch batch{};
    check(igGtRcsTriangleRgbComposeBatch(&batch, req.width, req.height, seq, split16),
          "RGB batch compose ok");
    check(batch.count == 284u, "RGB batch dword count is 284");
    check(std::memcmp(pool + IG_GTRT_BATCH_VA / 4u, batch.words, batch.count * 4u) == 0,
          "pool batch matches composed batch");

    // Simulate GPU drawing distinct values into target rect, verify readback packing & padding guard.
    IGU32 *target = pool + IG_GTRT_TARGET_VA / 4u;
    for (IGU32 r = 0u; r < req.height; ++r)
        for (IGU32 c = 0u; c < req.width; ++c)
            target[r * IG_GTRT_ROW_DWORDS + c] = 0xFF000000u | (r << 8) | c;

    IgGtTriangleDrawResponse resp{};
    IGU32 padBad = 99u;
    check(igGtRcsTriangleRgbReadback(target, IG_GTRT_TARGET_DWORDS, req.width, req.height, &resp, &padBad),
          "clean readback passes");
    check(padBad == 0u && resp.width == 21u && resp.height == 17u &&
          resp.pitchBytes == 84u && resp.bytes == 357u * 4u, "readback metadata exact");
    check(resp.pixels[0] == 0xFF000000u && resp.pixels[16u * 21u + 20u] == (0xFF000000u | (16u << 8) | 20u),
          "readback packed pixel corners exact");
    check(resp.pixels[357u] == 0u && resp.pixels[IGGT_TRIANGLE_MAX_PIXELS - 1u] == 0u,
          "readback unused response tail zeroed");

    // Corrupt a single row-padding dword and confirm readback refuses.
    target[3u * IG_GTRT_ROW_DWORDS + 21u] = 0xDEADBEEFu;
    check(!igGtRcsTriangleRgbReadback(target, IG_GTRT_TARGET_DWORDS, req.width, req.height, &resp, &padBad),
          "corrupted padding rejected");
    check(padBad == 1u, "exact padding mismatch count reported");
}

int main()
{
    testIntegerFloatBitEncoding();
    testValidation();
    testImageBatchAndReadback();
    std::printf("%d checks, %d failures\n", gChecks, gFailures);
    return gFailures == 0 ? 0 : 1;
}
