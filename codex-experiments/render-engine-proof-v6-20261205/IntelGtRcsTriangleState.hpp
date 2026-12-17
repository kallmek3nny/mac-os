// SPDX-License-Identifier: MIT
#ifndef IntelGtRcsTriangleState_hpp
#define IntelGtRcsTriangleState_hpp

#include "IntelGtCmd.hpp"

// Offline Gen12 state for tgl-triangle-{vs,ps}.asm. The caller must supply
// private PPGTT backing, base addresses, and the rest of the 3D batch.
// Packet layouts follow Mesa 25.2.0 genxml (gen120 and its imports).
struct IgGtRcsTriangleState {
    IGU32 renderSurface[16];
    IGU32 bindingTable[1];
    IGU32 sfClipViewport[16];
    IGU32 ccViewport[2];
    IGU32 sfClipViewportPointer[2];
    IGU32 ccViewportPointer[2];
    IGU32 drawingRectangle[4];
    IGU32 vertexBuffer[5];
    IGU32 vertexElement[3];
    IGU32 componentPacking[5];
    IGU32 vertexShader[9];
    IGU32 pixelShader[12];
    IGU32 pixelShaderExtra[2];
    IGU32 pixelShaderBindingTable[2];
    IGU32 topology[2];
    IGU32 primitive[7];
};

static const IGU32 IG_GTRT_WIDTH = 21u;
static const IGU32 IG_GTRT_HEIGHT = 17u;
static const IGU32 IG_GTRT_PITCH_BYTES = 128u;
static const IGU32 IG_GTRT_TARGET_PAGE_BYTES = 4096u;
static const IGU32 IG_GTRT_TARGET_DWORDS = IG_GTRT_TARGET_PAGE_BYTES / sizeof(IGU32);
static const IGU32 IG_GTRT_ROW_DWORDS = IG_GTRT_PITCH_BYTES / sizeof(IGU32);
static const IGU32 IG_GTRT_CLEAR_BGRA = 0xFF000000u;
static const IGU32 IG_GTRT_DRAW_BGRA = 0xFFFF0000u;
static const IGU32 IG_GTRT_PADDING = 0xA5A5A5A5u;
static const IGU32 IG_GTRT_VERTEX_STRIDE_BYTES = 8u;
static const IGU32 IG_GTRT_VERTEX_COUNT = 3u;
static const IGU32 IG_GTRT_RENDER_SURFACE_OFFSET = 64u;
static const IGU32 IG_GTRT_BINDING_TABLE_OFFSET = 128u;
static const IGU32 IG_GTRT_SF_CLIP_VIEWPORT_OFFSET = 64u;
static const IGU32 IG_GTRT_CC_VIEWPORT_OFFSET = 128u;
static const IGU32 IG_GTRT_VS_OFFSET = 0u;
static const IGU32 IG_GTRT_PS_OFFSET = 192u;

// IEEE binary32 words. With the viewport below, the diagonal misses every
// pixel center. The kernel does not need floating-point instructions.
static const IGU32 IG_GTRT_VERTICES[IG_GTRT_VERTEX_COUNT][2] = {
    { 0xBF800000u, 0xBF800000u }, // -1, -1
    { 0x3F800000u, 0xBF800000u }, //  1, -1
    { 0xBF800000u, 0x3F000000u }, // -1,  0.5
};

static inline bool igGtRcsTriangleComposeState(IgGtRcsTriangleState *out,
                                               IGU64 renderAddress,
                                               IGU64 vertexAddress)
{
    // Use separate, aligned lower-half PPGTT pages. An entire target with
    // padded rows and all three XY pairs fit inside their respective pages.
    const IGU64 addressLimit = static_cast<IGU64>(1u) << 47;
    const IGU64 pageMask = IG_GTRT_TARGET_PAGE_BYTES - 1u;
    if (!out || !renderAddress || !vertexAddress || renderAddress == vertexAddress ||
        renderAddress >= addressLimit || vertexAddress >= addressLimit ||
        ((renderAddress | vertexAddress) & pageMask) != 0u)
        return false;

    static_assert(IG_GTRT_PITCH_BYTES >= IG_GTRT_WIDTH * 4u, "BGRA8 row fits");
    static_assert(IG_GTRT_PITCH_BYTES * IG_GTRT_HEIGHT <= IG_GTRT_TARGET_PAGE_BYTES,
                  "target fits");
    static_assert(IG_GTRT_WIDTH == 21u && IG_GTRT_HEIGHT == 17u,
                  "the fixed viewport words must match the target");
    static_assert(sizeof(IG_GTRT_VERTICES[0]) == IG_GTRT_VERTEX_STRIDE_BYTES,
                  "vertex layout matches fetch");
    static_assert(sizeof(IG_GTRT_VERTICES) <= IG_GTRT_TARGET_PAGE_BYTES, "vertices fit");
    // Tiger Lake's UC MOCS entry is index 3. The field takes index << 1.
    const IGU32 uncachedMocs = 3u << 1;
    const IGU32 bgra8Unorm = 192u;
    const IGU32 rg32Float = 133u;
    const IGU32 triangleList = 4u;

    *out = {
        { // RENDER_SURFACE_STATE, linear 2D, HALIGN_4 and VALIGN_4.
          (1u << 29) | (bgra8Unorm << 18) | (1u << 16) | (1u << 14) | 0x3Fu,
          (1u << 31) | (uncachedMocs << 24), // Enable Unorm Path in Color Pipe.
          ((IG_GTRT_HEIGHT - 1u) << 16) | (IG_GTRT_WIDTH - 1u),
          IG_GTRT_PITCH_BYTES - 1u,
          0u, 1u << 8, 0u, // One mip level, no auxiliary surface.
          (4u << 25) | (5u << 22) | (6u << 19) | (7u << 16), // RGBA swizzle.
          static_cast<IGU32>(renderAddress), static_cast<IGU32>(renderAddress >> 32) },
        { IG_GTRT_RENDER_SURFACE_OFFSET }, // Pixel shader BTI 0.
        { // SF_CLIP_VIEWPORT. Flip Y so the target has a top-left origin.
          0x41280000u, 0xC1080000u, 0x3F800000u, // Scale (10.5, -8.5, 1).
          0x41280000u, 0x41080000u, 0u,          // Translate (10.5, 8.5, 0).
          0u, 0u, 0xBF800000u, 0x3F800000u, 0xBF800000u, 0x3F800000u,
          0u, 0x41A00000u, 0u, 0x41800000u }, // Inclusive viewport (0..20, 0..16).
        { 0u, 0x3F800000u }, // CC_VIEWPORT, depth range 0..1.
        { 0x78210000u, IG_GTRT_SF_CLIP_VIEWPORT_OFFSET },
        { 0x78230000u, IG_GTRT_CC_VIEWPORT_OFFSET },
        { 0x79000002u, 0u, ((IG_GTRT_HEIGHT - 1u) << 16) | (IG_GTRT_WIDTH - 1u),
          0u }, // 3DSTATE_DRAWING_RECTANGLE, inclusive maximums.
        { 0x78080003u, // 3DSTATE_VERTEX_BUFFERS, slot 0.
          (1u << 25) | (uncachedMocs << 16) | (1u << 14) | IG_GTRT_VERTEX_STRIDE_BYTES,
          static_cast<IGU32>(vertexAddress), static_cast<IGU32>(vertexAddress >> 32),
          sizeof(IG_GTRT_VERTICES) },
        { 0x78090001u, (1u << 25) | (rg32Float << 16), // 3DSTATE_VERTEX_ELEMENTS.
          (1u << 28) | (1u << 24) | (2u << 20) | (3u << 16) }, // XY, 0, 1.
        { 0x78550003u, 0x3u, 0u, 0u, 0u }, // 3DSTATE_VF_COMPONENT_PACKING, XY.
        { 0x78100007u, IG_GTRT_VS_OFFSET, 0u, 0u, 0u, 0u, // 3DSTATE_VS.
          (2u << 20) | (1u << 11), // Start at r2, read one URB unit.
          (545u << 22) | (1u << 2) | 1u, 0u }, // TGL VS thread limit, SIMD8, enabled.
        { 0x7820000Au, IG_GTRT_PS_OFFSET, 0u, (1u << 30) | (1u << 18), // 3DSTATE_PS.
          0u, 0u, (63u << 23) | 1u, 2u << 16, 0u, 0u, 0u, 0u },
        { 0x784F0000u, 1u << 31 }, // 3DSTATE_PS_EXTRA, valid, no interpolants.
        { 0x782A0000u, IG_GTRT_BINDING_TABLE_OFFSET }, // 3DSTATE_BINDING_TABLE_POINTERS_PS.
        { 0x784B0000u, triangleList }, // 3DSTATE_VF_TOPOLOGY.
        { 0x7B000005u, triangleList, IG_GTRT_VERTEX_COUNT, 0u, 1u, 0u, 0u }, // 3DPRIMITIVE.
    };
    return true;
}

static inline bool igGtRcsTriangleInitTarget(IGU32 *target, IGU32 dwords)
{
    if (!target || dwords < IG_GTRT_TARGET_DWORDS) return false;

    for (IGU32 index = 0; index < IG_GTRT_TARGET_DWORDS; ++index) {
        const bool pixel = index / IG_GTRT_ROW_DWORDS < IG_GTRT_HEIGHT &&
                           index % IG_GTRT_ROW_DWORDS < IG_GTRT_WIDTH;
        target[index] = pixel ? IG_GTRT_CLEAR_BGRA : IG_GTRT_PADDING;
    }
    return true;
}

struct IgGtRcsTriangleMismatch {
    IGU32 byteOffset;
    IGU32 expected;
    IGU32 actual;
};

// Call only after render-cache flush and retirement. Reports the first bad
// dword, including row padding and the unused tail of the private page.
static inline bool igGtRcsTriangleCheckTarget(const volatile IGU32 *target, IGU32 dwords,
                                               IgGtRcsTriangleMismatch *mismatch,
                                               bool drawn = true)
{
    if (mismatch) *mismatch = {IG_GTRT_TARGET_PAGE_BYTES, 0u, 0u};
    if (!target || dwords < IG_GTRT_TARGET_DWORDS) return false;

    for (IGU32 index = 0; index < IG_GTRT_TARGET_DWORDS; ++index) {
        const IGU32 row = index / IG_GTRT_ROW_DWORDS;
        const IGU32 column = index % IG_GTRT_ROW_DWORDS;
        IGU32 expected = IG_GTRT_PADDING;
        if (row < IG_GTRT_HEIGHT && column < IG_GTRT_WIDTH) {
            // Pixel centers against the diagonal of a triangle spanning the
            // full width and lower three quarters of the viewport. Scale the
            // center coordinates by two to keep the comparison exact.
            const IGU32 x = 2u * column + 1u;
            const IGU32 yFromBottom = 2u * (IG_GTRT_HEIGHT - row) - 1u;
            const bool covered = drawn && (3u * IG_GTRT_HEIGHT * x +
                                 4u * IG_GTRT_WIDTH * yFromBottom <
                                 6u * IG_GTRT_WIDTH * IG_GTRT_HEIGHT);
            expected = covered ? IG_GTRT_DRAW_BGRA : IG_GTRT_CLEAR_BGRA;
        }
        const IGU32 actual = target[index];
        if (actual != expected) {
            if (mismatch) {
                *mismatch = {index * static_cast<IGU32>(sizeof(IGU32)), expected, actual};
            }
            return false;
        }
    }
    return true;
}

#endif // IntelGtRcsTriangleState_hpp
