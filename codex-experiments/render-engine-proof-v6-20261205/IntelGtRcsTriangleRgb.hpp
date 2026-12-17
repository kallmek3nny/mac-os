// SPDX-License-Identifier: MIT
// Parameterized Tiger Lake RCS 3D smooth-RGBA triangle packet/image composer.
// Pure integer code (zero floating-point instructions for -mkernel safety).
#ifndef IntelGtRcsTriangleRgb_hpp
#define IntelGtRcsTriangleRgb_hpp

#include "IntelGtRcsTriangleABI.h"
#include "IntelGtRcsTriangleImage.hpp"

static const IGU32 IG_GTRT_RGB_VERTEX_STRIDE_BYTES = 24u;
static const IGU32 IG_GTRT_RGB_PS_OFFSET = 320u; // 64B-aligned past 272-byte VS.

// Tiger Lake 12p1 binaries assembled from tgl-triangle-rgb-{vs,ps}.asm with IGA.
// VS SHA-256: 87483eb78fc95b42ce371c351ba64958ae96a25a7348de7608203df27b15689e
// PS SHA-256: fcd9cc3b153799b9652fee9a92d771ebc97a7199f11cf50c0485df64ce77aece
static const IGU32 IG_GTRT_RGB_VS[] = {
    0x80030061u, 0x70050220u, 0x00460105u, 0x00000000u,
    0x80030061u, 0x71054220u, 0x00000000u, 0x00000000u,
    0x80030061u, 0x72054220u, 0x00000000u, 0x00000000u,
    0x80030061u, 0x73054220u, 0x00000000u, 0x00000000u,
    0x80030061u, 0x74054220u, 0x00000000u, 0x00000000u,
    0x80030061u, 0x75050220u, 0x00460205u, 0x00000000u,
    0x80030061u, 0x76050220u, 0x00460305u, 0x00000000u,
    0x80030061u, 0x77054220u, 0x00000000u, 0x00000000u,
    0x80030061u, 0x78054220u, 0x00000000u, 0x3F800000u,
    0x00039031u, 0x00000000u, 0x600E704Cu, 0x02000000u,
    0x80030061u, 0x79050220u, 0x00460105u, 0x00000000u,
    0x80030061u, 0x7A050220u, 0x00460405u, 0x00000000u,
    0x80030061u, 0x7B050220u, 0x00460505u, 0x00000000u,
    0x80030061u, 0x7C050220u, 0x00460605u, 0x00000000u,
    0x80030061u, 0x7D050220u, 0x00460705u, 0x00000000u,
    0x80003001u, 0x00010000u, 0x00000000u, 0x00000000u,
    0x00030131u, 0x00000004u, 0x604E792Cu, 0x02000000u,
};
static const IGU32 IG_GTRT_RGB_PS[] = {
    0x8003005Bu, 0x7C0402A0u, 0x0A0A0464u, 0x04040205u,
    0x8003005Bu, 0x7D0402A0u, 0x0A0A04E4u, 0x04840205u,
    0x8003005Bu, 0x7E0402A0u, 0x0A0A0564u, 0x05040205u,
    0x8003005Bu, 0x7F0402A0u, 0x0A0A05E4u, 0x05840205u,
    0x8003015Bu, 0x7C040AACu, 0x0A0A7C05u, 0x04240305u,
    0x8003005Bu, 0x7D040AACu, 0x0A0A7D05u, 0x04A40305u,
    0x8003005Bu, 0x7E040AACu, 0x0A0A7E05u, 0x05240305u,
    0x8003005Bu, 0x7F040AACu, 0x0A0A7F05u, 0x05A40305u,
    0x00030132u, 0x00000004u, 0x58007C24u, 0x00C40000u,
};

// Exact IEEE-754 binary32 encoding for small unsigned integers (0..1024)
// and exact halves (value / 2.0f) with optional sign bit, zero FP instructions.
static inline IGU32 igGtRcsSmallU32ToF32Bits(IGU32 value, bool half, bool negate)
{
    if (value == 0u) return 0u;
    IGU32 msb = 0u;
    for (IGU32 v = value >> 1u; v != 0u; v >>= 1u) ++msb;
    const IGU32 exponent = (half ? 126u : 127u) + msb;
    const IGU32 mantissa = (value << (23u - msb)) & 0x7FFFFFu;
    return (negate ? 0x80000000u : 0u) | (exponent << 23u) | mantissa;
}

// Validate IEEE-754 binary32 bits are finite and in [0, 1] or [-1, 1].
static inline bool igGtRcsF32BitsInRange(IGU32 bits, bool allowNegative, IGU32 *outNormalized)
{
    const IGU32 absBits = bits & 0x7FFFFFFFu;
    // Reject NaN, Infinity, or magnitude > 1.0f (0x3F800000).
    if (absBits > 0x3F800000u) return false;
    // Normalize -0.0f to +0.0f.
    if (absBits == 0u) {
        if (outNormalized) *outNormalized = 0u;
        return true;
    }
    if (!allowNegative && (bits & 0x80000000u) != 0u) return false;
    if (outNormalized) *outNormalized = bits;
    return true;
}

static inline bool igGtRcsTriangleRgbValidateRequest(const IgGtTriangleDrawRequest *req,
                                                     IGU32 outVertices[3][6])
{
    if (!req || !outVertices || req->reserved != 0u) return false;
    if (req->width == 0u || req->width > IGGT_TRIANGLE_MAX_WIDTH ||
        req->height == 0u || req->height > IGGT_TRIANGLE_MAX_HEIGHT ||
        req->width * req->height > IGGT_TRIANGLE_MAX_PIXELS)
        return false;

    IGU32 validated[3][6];
    for (IGU32 v = 0u; v < 3u; ++v) {
        const IgGtTriangleVertexBits &in = req->vertices[v];
        if (!igGtRcsF32BitsInRange(in.xBits, true, &validated[v][0]) ||
            !igGtRcsF32BitsInRange(in.yBits, true, &validated[v][1]) ||
            !igGtRcsF32BitsInRange(in.rBits, false, &validated[v][2]) ||
            !igGtRcsF32BitsInRange(in.gBits, false, &validated[v][3]) ||
            !igGtRcsF32BitsInRange(in.bBits, false, &validated[v][4]) ||
            !igGtRcsF32BitsInRange(in.aBits, false, &validated[v][5]))
            return false;
    }
    for (IGU32 v = 0u; v < 3u; ++v)
        for (IGU32 c = 0u; c < 6u; ++c) outVertices[v][c] = validated[v][c];
    return true;
}

struct IgGtRcsTriangleRgbState {
    IGU32 renderSurface[16];
    IGU32 bindingTable[1];
    IGU32 sfClipViewport[16];
    IGU32 ccViewport[2];
    IGU32 sfClipViewportPointer[2];
    IGU32 ccViewportPointer[2];
    IGU32 drawingRectangle[4];
    IGU32 vertexBuffer[5];
    IGU32 vertexElement[5];
    IGU32 componentPacking[5];
    IGU32 vertexShader[9];
    IGU32 pixelShader[12];
    IGU32 pixelShaderExtra[2];
    IGU32 pixelShaderBindingTable[2];
    IGU32 topology[2];
    IGU32 primitive[7];
};

static inline bool igGtRcsTriangleRgbComposeState(IgGtRcsTriangleRgbState *out,
                                                  IGU64 renderAddress,
                                                  IGU64 vertexAddress,
                                                  IGU32 width, IGU32 height)
{
    const IGU64 addressLimit = static_cast<IGU64>(1u) << 47;
    const IGU64 pageMask = IG_GTRT_TARGET_PAGE_BYTES - 1u;
    if (!out || !renderAddress || !vertexAddress || renderAddress == vertexAddress ||
        renderAddress >= addressLimit || vertexAddress >= addressLimit ||
        ((renderAddress | vertexAddress) & pageMask) != 0u ||
        width == 0u || width > IGGT_TRIANGLE_MAX_WIDTH ||
        height == 0u || height > IGGT_TRIANGLE_MAX_HEIGHT ||
        width * height > IGGT_TRIANGLE_MAX_PIXELS)
        return false;

    static_assert(IG_GTRT_PITCH_BYTES >= IGGT_TRIANGLE_MAX_WIDTH * 4u, "max BGRA8 row fits pitch");
    static_assert(IG_GTRT_PITCH_BYTES * IGGT_TRIANGLE_MAX_HEIGHT <= IG_GTRT_TARGET_PAGE_BYTES,
                  "max target fits one 4 KiB page");
    static_assert(sizeof(IgGtTriangleDrawRequest) <= 4096u &&
                  sizeof(IgGtTriangleDrawResponse) <= 4096u,
                  "inline ABI structs fit within 4 KiB");

    const IGU32 uncachedMocs = 3u << 1;
    const IGU32 bgra8Unorm = 192u;
    const IGU32 rg32Float = 133u;
    const IGU32 rgba32Float = 0u;
    const IGU32 triangleList = 4u;
    const IGU32 halfW = igGtRcsSmallU32ToF32Bits(width, true, false);
    const IGU32 negHalfH = igGtRcsSmallU32ToF32Bits(height, true, true);
    const IGU32 halfH = igGtRcsSmallU32ToF32Bits(height, true, false);
    const IGU32 maxX = igGtRcsSmallU32ToF32Bits(width - 1u, false, false);
    const IGU32 maxY = igGtRcsSmallU32ToF32Bits(height - 1u, false, false);

    *out = {
        { // RENDER_SURFACE_STATE, linear 2D, HALIGN_4 and VALIGN_4.
          (1u << 29) | (bgra8Unorm << 18) | (1u << 16) | (1u << 14) | 0x3Fu,
          (1u << 31) | (uncachedMocs << 24),
          ((height - 1u) << 16) | (width - 1u),
          IG_GTRT_PITCH_BYTES - 1u,
          0u, 1u << 8, 0u,
          (4u << 25) | (5u << 22) | (6u << 19) | (7u << 16), // RGBA swizzle.
          static_cast<IGU32>(renderAddress), static_cast<IGU32>(renderAddress >> 32) },
        { IG_GTRT_RENDER_SURFACE_OFFSET }, // Pixel shader BTI 0.
        { // SF_CLIP_VIEWPORT, Y-flipped top-left origin.
          halfW, negHalfH, 0x3F800000u,
          halfW, halfH, 0u,
          0u, 0u, 0xBF800000u, 0x3F800000u, 0xBF800000u, 0x3F800000u,
          0u, maxX, 0u, maxY },
        { 0u, 0x3F800000u }, // CC_VIEWPORT, depth 0..1.
        { 0x78210000u, IG_GTRT_SF_CLIP_VIEWPORT_OFFSET },
        { 0x78230000u, IG_GTRT_CC_VIEWPORT_OFFSET },
        { 0x79000002u, 0u, ((height - 1u) << 16) | (width - 1u), 0u },
        { 0x78080003u, // 3DSTATE_VERTEX_BUFFERS, slot 0, pitch 24, size 72.
          (1u << 25) | (uncachedMocs << 16) | (1u << 14) | IG_GTRT_RGB_VERTEX_STRIDE_BYTES,
          static_cast<IGU32>(vertexAddress), static_cast<IGU32>(vertexAddress >> 32),
          IG_GTRT_VERTEX_COUNT * IG_GTRT_RGB_VERTEX_STRIDE_BYTES },
        { 0x78090003u, // 3DSTATE_VERTEX_ELEMENTS: elem 0 = XY @ +0, elem 1 = RGBA @ +8.
          (1u << 25) | (rg32Float << 16) | 0u,
          (1u << 28) | (1u << 24) | (2u << 20) | (3u << 16),
          (1u << 25) | (rgba32Float << 16) | 8u,
          (1u << 28) | (1u << 24) | (1u << 20) | (1u << 16) },
        { 0x78550003u, 0xF3u, 0u, 0u, 0u }, // 3DSTATE_VF_COMPONENT_PACKING: elem0=XY, elem1=RGBA.
        { 0x78100007u, IG_GTRT_VS_OFFSET, 0u, 0u, 0u, 0u, // 3DSTATE_VS.
          (2u << 20) | (1u << 11), // Start at r2, read 1 URB unit (6 packed GRFs r2..r7).
          (545u << 22) | (1u << 2) | 1u, 0u },
        { 0x7820000Au, IG_GTRT_RGB_PS_OFFSET, 0u, (1u << 30) | (1u << 18), // 3DSTATE_PS.
          0u, 0u, (63u << 23) | 1u, 4u << 16, 0u, 0u, 0u, 0u }, // Setup data starts at r4.
        { 0x784F0000u, (1u << 31) | (1u << 8) }, // 3DSTATE_PS_EXTRA: valid + AttributeEnable.
        { 0x782A0000u, IG_GTRT_BINDING_TABLE_OFFSET }, // 3DSTATE_BINDING_TABLE_POINTERS_PS.
        { 0x784B0000u, triangleList }, // 3DSTATE_VF_TOPOLOGY.
        { 0x7B000005u, triangleList, IG_GTRT_VERTEX_COUNT, 0u, 1u, 0u, 0u }, // 3DPRIMITIVE.
    };
    return true;
}

static inline bool igGtRcsTriangleRgbComposeBatch(IgGtRcsTriangleBatch *out,
                                                  IGU32 width, IGU32 height,
                                                  IGU32 sequence, IGU32 l3Allocation)
{
    if (!out || !sequence || !igGtRcsTriangleL3Ready(l3Allocation)) return false;

    IgGtRcsTriangleRgbState state;
    if (!igGtRcsTriangleRgbComposeState(&state, IG_GTRT_TARGET_VA, IG_GTRT_VERTEX_VA,
                                        width, height))
        return false;

    const IGU32 pc = IG_GTR3D_PIPE_CONTROL_HEADER_I915_0x7A000004;
    const IGU32 stall = IG_GTR3D_PIPE_CONTROL_CS_STALL_I915_0x00100000;
    const IGU32 hdc = IG_GTR3D_PIPE_CONTROL_HDC_FLUSH_I915_0x00000200;
    const IGU32 rtFlush = 1u << 12;
    const IGU32 dcFlush = 1u << 5;
    const IGU32 store = (0x20u << 23) | 2u;
    const IGU32 entry[] = {store, IG_GTRT_FENCE_VA + IG_GTRT_ENTRY_MARKER, 0u, sequence};
    const IGU32 drain[] = {pc | hdc, stall | rtFlush | dcFlush, 0u, 0u, 0u, 0u};
    const IGU32 readCaches = (1u << 11) | (1u << 10) | (1u << 4) | (1u << 3) | (1u << 2);
    const IGU32 invalidate[] = {pc | (1u << 10), readCaches, 0u, 0u, 0u, 0u};
    IGU32 preamble[IG_GTR3D_PREAMBLE_DWORDS];
    if (!igGtRcs3dPreambleSucceeded(
            igGtRcs3dWritePreamble(preamble, IG_GTR3D_PREAMBLE_DWORDS, 0)))
        return false;

    const IGU32 baseFlags = (IG_GTRT_UC_MOCS << 4) | 1u;
    const IGU32 onePage = (1u << 12) | 1u;
    const IGU32 stateBase[] = {
        0x61010014u, baseFlags, 0u, IG_GTRT_UC_MOCS << 16,
        IG_GTRT_SURFACE_VA | baseFlags, 0u, IG_GTRT_DYNAMIC_VA | baseFlags, 0u,
        baseFlags, 0u, IG_GTRT_KERNEL_VA | baseFlags, 0u,
        1u, onePage, 1u, onePage,
        IG_GTRT_SURFACE_VA | baseFlags, 0u, 0u, baseFlags, 0u, 0u,
    };
    const IGU32 urbStart = (4u << 10) | (4u << 21);
    const IGU32 urb[] = {
        0x78580001u, urbStart, 64u | (64u << 16), // VS: 64 entries of 64B (holds 3 VUE slots)
        0x78590001u, urbStart, 0u,
        0x785A0001u, urbStart, 0u,
        0x785B0001u, urbStart, 0u,
    };
    const IGU32 constants[] = {
        0x79120000u, 0u, 0x79130000u, 0u, 0x79140000u, 0u,
        0x79150000u, 0u, 0x79160000u, 0u,
        0x786D1F00u, IG_GTRT_UC_MOCS,
    };
    const IGU32 inactiveStages[] = {
        0x781B0007u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u,
        0x781C0003u, 0u, 0u, 0u, 0u,
        0x781D0009u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u,
        0x781E0003u, 0u, 0u, 0u, 0u,
        0x78110008u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u,
        0x786C0004u, 0u, 0u, 0u, 0u, 0u,
    };
    const IGU32 vertexFetch[] = {
        0x780C0200u, 0u,     // 3DSTATE_VF, Component Packing Enable
        0x784A0000u, 0u,     // 3DSTATE_VF_SGVS
        0x78560001u, 0u, 0u, // 3DSTATE_VF_SGVS_2
        0x78490001u, 0u, 0u, // 3DSTATE_VF_INSTANCING, element 0 per-vertex
        0x78490001u, 1u, 0u, // 3DSTATE_VF_INSTANCING, element 1 per-vertex
    };
    const IGU32 raster[] = {
        0x78120002u, 1u << 18, (1u << 31) | (1u << 30) | (1u << 26), 0u, // CLIP
        0x78130002u, 1u << 1, 1u << 29, 8u,                             // SF
        0x78500003u, (1u << 26) | (1u << 16) | 1u, 0u, 0u, 0u,           // RASTER
        0x780D0000u, 0u,                                                // MULTISAMPLE
        0x78180000u, 1u,                                                // SAMPLE_MASK
        0x78520003u, 0u, 0u, 0u, 0u,                                     // WM_HZ_OP
        // 3DSTATE_SBE: 1 smooth output attr, swizzle enabled, read offset 1 (slot 2), len 1.
        0x781F0004u, (3u << 28) | (1u << 22) | (1u << 21) | (1u << 11) | (1u << 5),
        0u, 0u, 0xFFFFFFFFu, 0xFFFFFFFFu,
        // 3DSTATE_SBE_SWIZ: attr 0 -> source attr 0 (slot 2), no overrides.
        0x78510009u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u,
        // 3DSTATE_WM: BIM_PERSPECTIVE_PIXEL (bit 11 of DW1).
        0x78140000u, 1u << 11,
    };
    const IGU32 depthBlend[] = {
        0x78050006u, (7u << 29) | (1u << 24), 0u, 0u, 0u, IG_GTRT_UC_MOCS, 0u, 0u,
        0x78060006u, 7u << 29, 0u, 0u, 0u, IG_GTRT_UC_MOCS, 0u, 0u,
        0x78070003u, IG_GTRT_UC_MOCS << 25, 0u, 0u, 0u,
        0x78040001u, 0u, 0u,
        0x784E0002u, 0u, 0u, 0u,
        0x78710002u, 0u, 0u, 0u,
        0x78220000u, IG_GTRT_CPS_OFFSET,
        0x780E0000u, IG_GTRT_COLOR_CALC_OFFSET | 1u,
        0x78240000u, IG_GTRT_BLEND_OFFSET | 1u,
        0x784D0000u, 1u << 30,
    };
    const IGU32 ready[] = {store, IG_GTRT_FENCE_VA + IG_GTRT_STATE_MARKER, 0u, sequence};
    const IGU32 flush[] = {pc | hdc, (1u << 28) | (1u << 30) |
        stall | (1u << 14) | (1u << 13) | rtFlush | (1u << 7) | dcFlush | 1u,
        IG_GTRT_FENCE_VA + IG_GTRT_FLUSH_MARKER, 0u, sequence, 0u};
    const IGU32 end[] = {IG_GT_MI_OPCODE_BB_END_I915_0x0A << 23};

    static_assert(sizeof(entry) + sizeof(drain) + sizeof(invalidate) * 2u +
                  sizeof(preamble) + sizeof(stateBase) + sizeof(urb) + sizeof(constants) +
                  sizeof(inactiveStages) + sizeof(vertexFetch) + sizeof(raster) +
                  sizeof(depthBlend) + sizeof(state) + sizeof(ready) + sizeof(flush) +
                  sizeof(end) <= sizeof(out->words), "RGB triangle batch fits");

    out->count = 0;
    out->append(entry);
    out->append(drain);
    out->append(invalidate);
    out->append(preamble);
    out->append(stateBase);
    out->append(invalidate);
    out->append(urb);
    out->append(inactiveStages);
    out->append(constants);
    out->append(state.sfClipViewportPointer);
    out->append(state.ccViewportPointer);
    out->append(state.drawingRectangle);
    out->append(state.vertexBuffer);
    out->append(state.vertexElement);
    out->append(state.componentPacking);
    out->append(vertexFetch);
    out->append(state.topology);
    out->append(state.vertexShader);
    out->append(raster);
    out->append(depthBlend);
    out->append(state.pixelShader);
    out->append(state.pixelShaderExtra);
    out->append(state.pixelShaderBindingTable);
    out->append(ready);
    out->append(state.primitive);
    out->append(flush);
    out->append(end);
    return true;
}

static inline bool igGtRcsTriangleRgbWriteImage(IGU32 *pool, IGU32 poolBytes,
                                                const IgGtTriangleDrawRequest *req,
                                                IGU32 sequence, IGU32 l3Allocation)
{
    static_assert(IG_GTRT_VS_OFFSET + sizeof(IG_GTRT_RGB_VS) <= IG_GTRT_RGB_PS_OFFSET &&
                  IG_GTRT_RGB_PS_OFFSET + sizeof(IG_GTRT_RGB_PS) <= IG_GTRT_TARGET_PAGE_BYTES,
                  "RGB shader ranges must fit and be disjoint");
    if (!pool || poolBytes < IG_GTRT_KERNEL_VA + IG_GTRT_TARGET_PAGE_BYTES)
        return false;

    IGU32 vertices[3][6];
    if (!igGtRcsTriangleRgbValidateRequest(req, vertices)) return false;

    IgGtRcsTriangleBatch batch;
    IgGtRcsTriangleRgbState state;
    if (!igGtRcsTriangleRgbComposeBatch(&batch, req->width, req->height, sequence, l3Allocation) ||
        !igGtRcsTriangleRgbComposeState(&state, IG_GTRT_TARGET_VA, IG_GTRT_VERTEX_VA,
                                        req->width, req->height))
        return false;

    const IGU32 ownedPages[] = {IG_GTRT_VERTEX_VA, IG_GTRT_FENCE_VA, IG_GTRT_BATCH_VA,
                               IG_GTRT_SURFACE_VA, IG_GTRT_DYNAMIC_VA, IG_GTRT_KERNEL_VA};
    for (IGU32 page : ownedPages) {
        for (IGU32 i = 0u; i < IG_GTRT_TARGET_DWORDS; ++i)
            pool[page / sizeof(IGU32) + i] = 0u;
    }

    // Initialize target page: caller clearColor inside width x height, padding outside.
    IGU32 *target = pool + IG_GTRT_TARGET_VA / sizeof(IGU32);
    for (IGU32 i = 0u; i < IG_GTRT_TARGET_DWORDS; ++i) {
        const bool pixel = i / IG_GTRT_ROW_DWORDS < req->height &&
                           i % IG_GTRT_ROW_DWORDS < req->width;
        target[i] = pixel ? req->clearColor : IG_GTRT_PADDING;
    }

    auto *bytes = reinterpret_cast<unsigned char *>(pool);
    igGtRcsTriangleCopyRecord(bytes, IG_GTRT_VERTEX_VA, vertices);
    for (IGU32 i = 0u; i < batch.count; ++i)
        pool[IG_GTRT_BATCH_VA / sizeof(IGU32) + i] = batch.words[i];
    igGtRcsTriangleCopyRecord(bytes + IG_GTRT_SURFACE_VA, IG_GTRT_RENDER_SURFACE_OFFSET,
                              state.renderSurface);
    igGtRcsTriangleCopyRecord(bytes + IG_GTRT_SURFACE_VA, IG_GTRT_BINDING_TABLE_OFFSET,
                              state.bindingTable);
    igGtRcsTriangleCopyRecord(bytes + IG_GTRT_DYNAMIC_VA, IG_GTRT_SF_CLIP_VIEWPORT_OFFSET,
                              state.sfClipViewport);
    igGtRcsTriangleCopyRecord(bytes + IG_GTRT_DYNAMIC_VA, IG_GTRT_CC_VIEWPORT_OFFSET,
                              state.ccViewport);
    const IGU32 blend[] = {0u, 0u, (2u << 2) | (1u << 1) | 1u};
    igGtRcsTriangleCopyRecord(bytes + IG_GTRT_DYNAMIC_VA, IG_GTRT_BLEND_OFFSET, blend);
    igGtRcsTriangleCopyRecord(bytes + IG_GTRT_KERNEL_VA, IG_GTRT_VS_OFFSET, IG_GTRT_RGB_VS);
    igGtRcsTriangleCopyRecord(bytes + IG_GTRT_KERNEL_VA, IG_GTRT_RGB_PS_OFFSET, IG_GTRT_RGB_PS);
    return true;
}

// Verify untouched row padding / page tail, then copy tightly-packed BGRA8 pixels.
static inline bool igGtRcsTriangleRgbReadback(const volatile IGU32 *targetPage, IGU32 pageDwords,
                                              IGU32 width, IGU32 height,
                                              IgGtTriangleDrawResponse *out,
                                              IGU32 *outPaddingMismatches)
{
    if (outPaddingMismatches) *outPaddingMismatches = 0u;
    if (!targetPage || pageDwords < IG_GTRT_TARGET_DWORDS || !out ||
        width == 0u || width > IGGT_TRIANGLE_MAX_WIDTH ||
        height == 0u || height > IGGT_TRIANGLE_MAX_HEIGHT ||
        width * height > IGGT_TRIANGLE_MAX_PIXELS)
        return false;

    IGU32 paddingMismatches = 0u;
    for (IGU32 i = 0u; i < IG_GTRT_TARGET_DWORDS; ++i) {
        const IGU32 row = i / IG_GTRT_ROW_DWORDS;
        const IGU32 col = i % IG_GTRT_ROW_DWORDS;
        if (row >= height || col >= width) {
            if (targetPage[i] != IG_GTRT_PADDING) ++paddingMismatches;
        }
    }
    if (outPaddingMismatches) *outPaddingMismatches = paddingMismatches;
    if (paddingMismatches != 0u) return false;

    out->width = width;
    out->height = height;
    out->pitchBytes = width * 4u;
    out->bytes = width * height * 4u;
    for (IGU32 row = 0u; row < height; ++row) {
        for (IGU32 col = 0u; col < width; ++col) {
            out->pixels[row * width + col] = targetPage[row * IG_GTRT_ROW_DWORDS + col];
        }
    }
    for (IGU32 i = width * height; i < IGGT_TRIANGLE_MAX_PIXELS; ++i) out->pixels[i] = 0u;
    return true;
}

#endif // IntelGtRcsTriangleRgb_hpp
