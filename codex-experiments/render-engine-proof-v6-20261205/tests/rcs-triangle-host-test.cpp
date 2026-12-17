// SPDX-License-Identifier: MIT
// Host verification of Tiger Lake RCS triangle state, batch, image, and readback.
#include "IntelGtRcsTriangleImage.hpp"

#include <cmath>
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

static bool pointInTriangle(double px, double py)
{
    // Vertices in pixel space after Y-flip viewport (21x17):
    // (-1,-1) -> (0, 17), (1,-1) -> (21, 17), (-1, 0.5) -> (0, 4.25).
    const double x0 = 0.0, y0 = 17.0;
    const double x1 = 21.0, y1 = 17.0;
    const double x2 = 0.0, y2 = 4.25;
    const double e0 = (x1 - x0) * (py - y0) - (y1 - y0) * (px - x0);
    const double e1 = (x2 - x1) * (py - y1) - (y2 - y1) * (px - x1);
    const double e2 = (x0 - x2) * (py - y2) - (y0 - y2) * (px - x2);
    return (e0 <= 0.0 && e1 <= 0.0 && e2 <= 0.0) ||
           (e0 >= 0.0 && e1 >= 0.0 && e2 >= 0.0);
}

static void testStateComposeAndRefusals()
{
    IgGtRcsTriangleState sentinel{};
    std::memset(&sentinel, 0x5A, sizeof(sentinel));
    IgGtRcsTriangleState st = sentinel;

    const IGU64 limit = static_cast<IGU64>(1u) << 47;
    check(!igGtRcsTriangleComposeState(nullptr, 0x12000u, 0x11000u), "null out refused");
    check(!igGtRcsTriangleComposeState(&st, 0u, 0x11000u), "zero render addr refused");
    check(!igGtRcsTriangleComposeState(&st, 0x12000u, 0u), "zero vertex addr refused");
    check(!igGtRcsTriangleComposeState(&st, 0x12000u, 0x12000u), "aliasing addrs refused");
    check(!igGtRcsTriangleComposeState(&st, 0x12004u, 0x11000u), "unaligned render refused");
    check(!igGtRcsTriangleComposeState(&st, 0x12000u, 0x11008u), "unaligned vertex refused");
    check(!igGtRcsTriangleComposeState(&st, limit, 0x11000u), "render at limit refused");
    check(!igGtRcsTriangleComposeState(&st, 0x12000u, limit), "vertex at limit refused");
    check(std::memcmp(&st, &sentinel, sizeof(st)) == 0, "refusals leave state untouched");

    check(igGtRcsTriangleComposeState(&st, 0x12000u, 0x11000u), "valid state accepted");
    check(st.renderSurface[8] == 0x12000u && st.renderSurface[9] == 0u, "render addr low/high");
    check(st.vertexBuffer[2] == 0x11000u && st.vertexBuffer[3] == 0u, "vertex addr low/high");
    check(st.vertexBuffer[4] == 24u, "vertex buffer size 24 bytes");
    check(st.bindingTable[0] == IG_GTRT_RENDER_SURFACE_OFFSET, "BTI0 points to surface");
    check(st.pixelShaderBindingTable[1] == IG_GTRT_BINDING_TABLE_OFFSET, "PS BTI offset");
    check(st.primitive[0] == 0x7B000005u && st.primitive[2] == 3u, "3DPRIMITIVE 3 verts");
}

static void testL3AndBatch()
{
    const IGU32 split32 = (32u << 1) | (88u << 25);
    const IGU32 split16 = (16u << 1) | (104u << 25);
    check(igGtRcsTriangleL3Ready(split32), "L3 32/88 accepted");
    check(igGtRcsTriangleL3Ready(split16), "L3 16/104 accepted");
    check(!igGtRcsTriangleL3Ready(0u), "L3 zero refused");
    check(!igGtRcsTriangleL3Ready(0xFFFFFFFFu), "L3 dead-read refused");
    check(!igGtRcsTriangleL3Ready(1u << 9), "L3 full-way refused");
    check(!igGtRcsTriangleL3Ready(split32 | 1u), "L3 error bit refused");

    IgGtRcsTriangleBatch sentinel{};
    std::memset(&sentinel, 0x3C, sizeof(sentinel));
    IgGtRcsTriangleBatch bad = sentinel;
    check(!igGtRcsTriangleComposeBatch(nullptr, IG_GTRT_DRAW, 1u, split32), "null batch refused");
    check(!igGtRcsTriangleComposeBatch(&bad, IG_GTRT_DRAW, 0u, split32), "zero seq refused");
    check(!igGtRcsTriangleComposeBatch(&bad, IG_GTRT_SETUP_ONLY, 0u, split32), "setup zero seq refused");
    check(!igGtRcsTriangleComposeBatch(&bad, IG_GTRT_DRAW, 1u, 0u), "bad L3 refused");
    check(std::memcmp(&bad, &sentinel, sizeof(bad)) == 0, "batch refusals leave output untouched");

    IgGtRcsTriangleBatch setup{}, draw{};
    const IGU32 seq = 0x52435331u;
    check(igGtRcsTriangleComposeBatch(&setup, IG_GTRT_SETUP_ONLY, seq, split32), "setup batch ok");
    check(igGtRcsTriangleComposeBatch(&draw, IG_GTRT_DRAW, seq, split16), "draw batch ok");
    check(setup.count == 261u, "setup batch dword count is 261");
    check(draw.count == 268u, "draw batch dword count is 268");
    const IGU32 prefix = setup.count - 7u;
    check(std::memcmp(setup.words, draw.words, prefix * sizeof(IGU32)) == 0,
          "setup and draw share identical prefix");
    check(draw.words[prefix] == 0x7B000005u, "draw inserts 3DPRIMITIVE after state marker");
    check(std::memcmp(setup.words + prefix, draw.words + prefix + 7u, 7u * sizeof(IGU32)) == 0,
          "setup and draw share identical flush+BB_END tail");
    check(draw.words[1] == IG_GTRT_FENCE_VA + IG_GTRT_ENTRY_MARKER && draw.words[3] == seq,
          "entry checkpoint address and sequence");
    check(draw.words[prefix - 3u] == IG_GTRT_FENCE_VA + IG_GTRT_STATE_MARKER &&
          draw.words[prefix - 1u] == seq, "state checkpoint address and sequence");
    check(draw.words[draw.count - 5u] == IG_GTRT_FENCE_VA + IG_GTRT_FLUSH_MARKER &&
          draw.words[draw.count - 3u] == seq, "flush checkpoint address and sequence");
    check(draw.words[draw.count - 1u] == 0x05000000u, "MI_BATCH_BUFFER_END terminates batch");
}

static void testTargetAndReadback()
{
    IGU32 target[IG_GTRT_TARGET_DWORDS];
    IgGtRcsTriangleMismatch mm{};
    check(!igGtRcsTriangleInitTarget(nullptr, IG_GTRT_TARGET_DWORDS), "init null refused");
    check(!igGtRcsTriangleInitTarget(target, IG_GTRT_TARGET_DWORDS - 1u), "init short refused");
    check(igGtRcsTriangleInitTarget(target, IG_GTRT_TARGET_DWORDS), "init target ok");
    check(igGtRcsTriangleCheckTarget(target, IG_GTRT_TARGET_DWORDS, &mm, false),
          "undrawn target passes setup check");
    check(!igGtRcsTriangleCheckTarget(target, IG_GTRT_TARGET_DWORDS, &mm, true),
          "undrawn target fails draw check");

    IGU32 red = 0u, black = 0u;
    for (IGU32 row = 0; row < IG_GTRT_HEIGHT; ++row) {
        for (IGU32 col = 0; col < IG_GTRT_WIDTH; ++col) {
            const double px = static_cast<double>(col) + 0.5;
            const double py = static_cast<double>(row) + 0.5;
            if (pointInTriangle(px, py)) {
                target[row * IG_GTRT_ROW_DWORDS + col] = IG_GTRT_DRAW_BGRA;
                ++red;
            } else {
                ++black;
            }
        }
    }
    check(red == 134u && black == 223u, "independent rasterizer gets 134 red and 223 black");
    check(igGtRcsTriangleCheckTarget(target, IG_GTRT_TARGET_DWORDS, &mm, true),
          "independent rasterized triangle passes exact readback check");

    // Corrupt a covered pixel (row 5 col 1), an uncovered pixel (row 5 col 2),
    // a row-padding dword, and a page-tail dword.
    target[5u * IG_GTRT_ROW_DWORDS + 1u] = 0xFF0000FFu;
    check(!igGtRcsTriangleCheckTarget(target, IG_GTRT_TARGET_DWORDS, &mm, true),
          "corrupted covered pixel caught");
    check(mm.byteOffset == (5u * IG_GTRT_ROW_DWORDS + 1u) * 4u &&
          mm.expected == IG_GTRT_DRAW_BGRA && mm.actual == 0xFF0000FFu,
          "corrupted covered pixel offset/expected/actual exact");
    target[5u * IG_GTRT_ROW_DWORDS + 1u] = IG_GTRT_DRAW_BGRA;

    target[5u * IG_GTRT_ROW_DWORDS + 2u] = IG_GTRT_DRAW_BGRA;
    check(!igGtRcsTriangleCheckTarget(target, IG_GTRT_TARGET_DWORDS, &mm, true),
          "corrupted uncovered pixel caught");
    check(mm.byteOffset == (5u * IG_GTRT_ROW_DWORDS + 2u) * 4u &&
          mm.expected == IG_GTRT_CLEAR_BGRA && mm.actual == IG_GTRT_DRAW_BGRA,
          "corrupted uncovered pixel offset/expected/actual exact");
    target[5u * IG_GTRT_ROW_DWORDS + 2u] = IG_GTRT_CLEAR_BGRA;

    target[IG_GTRT_WIDTH] = 0u;
    check(!igGtRcsTriangleCheckTarget(target, IG_GTRT_TARGET_DWORDS, &mm, true),
          "corrupted row padding caught");
    check(mm.byteOffset == IG_GTRT_WIDTH * 4u && mm.expected == IG_GTRT_PADDING && mm.actual == 0u,
          "corrupted row padding details exact");
    target[IG_GTRT_WIDTH] = IG_GTRT_PADDING;

    target[IG_GTRT_TARGET_DWORDS - 1u] = 0x12345678u;
    check(!igGtRcsTriangleCheckTarget(target, IG_GTRT_TARGET_DWORDS, &mm, true),
          "corrupted page tail caught");
    check(mm.byteOffset == (IG_GTRT_TARGET_DWORDS - 1u) * 4u, "corrupted tail offset exact");
}

static void testImageBoundsAndAtomicity()
{
    const IGU32 poolDwords = (IG_GTRT_KERNEL_VA + IG_GTRT_TARGET_PAGE_BYTES) / sizeof(IGU32) + 1u;
    IGU32 pool[poolDwords];
    for (IGU32 i = 0; i < poolDwords; ++i) pool[i] = 0xC0FFEEu;

    const IGU32 split32 = (32u << 1) | (88u << 25);
    check(!igGtRcsTriangleWriteImage(nullptr, poolDwords * 4u, IG_GTRT_DRAW, 1u, split32),
          "write image null refused");
    check(!igGtRcsTriangleWriteImage(pool, IG_GTRT_KERNEL_VA + 4092u, IG_GTRT_DRAW, 1u, split32),
          "write image short pool refused");
    check(!igGtRcsTriangleWriteImage(pool, poolDwords * 4u, IG_GTRT_DRAW, 0u, split32),
          "write image zero seq refused");
    check(!igGtRcsTriangleWriteImage(pool, poolDwords * 4u, IG_GTRT_DRAW, 1u, 0u),
          "write image bad L3 refused");

    bool untouched = true;
    for (IGU32 i = 0; i < poolDwords; ++i) {
        if (pool[i] != 0xC0FFEEu) { untouched = false; break; }
    }
    check(untouched, "image refusals leave entire pool untouched");

    check(igGtRcsTriangleWriteImage(pool, (poolDwords - 1u) * 4u, IG_GTRT_DRAW, 0x52435332u, split32),
          "write image valid ok");
    check(pool[0x10000u / 4u] == 0xC0FFEEu, "unowned ring page untouched");
    check(pool[0x1B000u / 4u] == 0xC0FFEEu, "unowned indirect page untouched");
    check(pool[poolDwords - 1u] == 0xC0FFEEu, "guard dword past pool untouched");
    check(pool[IG_GTRT_FENCE_VA / 4u] == 0u, "fence page zeroed");
    check(pool[IG_GTRT_VERTEX_VA / 4u] == 0xBF800000u, "vertex 0 x written");
    check(pool[(IG_GTRT_KERNEL_VA + IG_GTRT_VS_OFFSET) / 4u] == IG_GTRT_VS[0], "VS binary placed");
    check(pool[(IG_GTRT_KERNEL_VA + IG_GTRT_PS_OFFSET) / 4u] == IG_GTRT_PS[0], "PS binary placed");
}

int main()
{
    testStateComposeAndRefusals();
    testL3AndBatch();
    testTargetAndReadback();
    testImageBoundsAndAtomicity();
    std::printf("%d checks, %d failures\n", gChecks, gFailures);
    return gFailures == 0 ? 0 : 1;
}
