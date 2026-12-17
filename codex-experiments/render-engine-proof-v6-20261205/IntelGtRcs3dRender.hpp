// SPDX-License-Identifier: MIT
// Unified bounded Tiger Lake RCS 3D render-pass packet/image composer.
// Pure integer code (zero floating-point instructions for -mkernel safety).
// Packet layouts verified against Mesa 25.2.0 gen120.xml.
#ifndef IntelGtRcs3dRender_hpp
#define IntelGtRcs3dRender_hpp

#include "IntelGtRcs3dRenderABI.h"
#include "IntelGtRcsTriangleRgb.hpp"

// Additional private PPGTT pages inside the existing 32-page (128 KiB) pool.
static const IGU32 IG_GTR3D_UNIFORM_VA = 0x1B000u; // Page 27 (IndirectObject): 8 x 64B MVPs
static const IGU32 IG_GTR3D_DEPTH_VA   = 0x1D000u; // Page 29: 1 TileY tile (128B x 32 = 4 KiB) D32_FLOAT
static const IGU32 IG_GTR3D_TEX_VA     = 0x1E000u; // Page 30: Linear 2D BGRA8 sampled texture

// Surface-state page (0x19000) layout
static const IGU32 IG_GTR3D_RT0_SURF_OFFSET  = 0x40u;
static const IGU32 IG_GTR3D_TEX0_SURF_OFFSET = 0x80u;
static const IGU32 IG_GTR3D_BTI_OFFSET       = 0xC0u;

// Dynamic-state page (0x1A000) layout (all hardware-aligned, disjoint, < 0x800)
static const IGU32 IG_GTR3D_COLOR_CALC_OFFSET    = 0x0C0u; // 64B-aligned, 24B (0x0C0..0x0DF)
static const IGU32 IG_GTR3D_CPS_STATE_OFFSET     = 0x0E0u; // 32B-aligned, 32B (0x0E0..0x0FF)
static const IGU32 IG_GTR3D_BLEND_BASE_OFFSET    = 0x100u; // 8 x 64B (64B-aligned! 0x100..0x2FF)
static const IGU32 IG_GTR3D_SCISSOR_BASE_OFFSET  = 0x300u; // 8 x 32B (32B-aligned, 0x300..0x3FF)
static const IGU32 IG_GTR3D_SAMPLER_BASE_OFFSET  = 0x400u; // 8 x 32B (32B-aligned, 0x400..0x4FF)
static const IGU32 IG_GTR3D_SFCLIP_BASE_OFFSET   = 0x500u; // 8 x 64B (64B-aligned, 0x500..0x6FF)
static const IGU32 IG_GTR3D_CCVP_BASE_OFFSET     = 0x700u; // 8 x 32B (32B-aligned, 0x700..0x7FF)

// Kernel page (0x1C000) layout (64B aligned, disjoint)
static const IGU32 IG_GTR3D_MVP_VS_OFFSET     = 0x000u; // 464 B (0x000..0x1CF)
static const IGU32 IG_GTR3D_RGB_PS_OFFSET     = 0x200u; // 144 B (0x200..0x28F)
static const IGU32 IG_GTR3D_TEX_PS_OFFSET     = 0x300u; // 112 B (0x300..0x36F)
static const IGU32 IG_GTR3D_LIT_TEX_PS_OFFSET = 0x400u; // 240 B (0x400..0x4EF)

// Tiger Lake 12p1 binaries assembled from tgl-3d-mvp-vs.asm and tgl-3d-tex-ps.asm.
// MVP_VS SHA-256: 7cc660cc88cafc47ce5f9bbe26abf8d00112272f0f84079de06b02758603727b
// TEX_PS SHA-256: cbea245f78c182fc04a8c028926b1dd6fb19fb88a8ebee17333e903f990d32d9
static const IGU32 IG_GTR3D_MVP_VS[] = {
    0x80030061u, 0x70050220u, 0x00460105u, 0x00000000u,
    0x80030061u, 0x71054220u, 0x00000000u, 0x00000000u,
    0x80030061u, 0x72054220u, 0x00000000u, 0x00000000u,
    0x80030061u, 0x73054220u, 0x00000000u, 0x00000000u,
    0x80030061u, 0x74054220u, 0x00000000u, 0x00000000u,
    0x80030041u, 0x75050AA0u, 0x0A460405u, 0x00000204u,
    0x80030041u, 0x76050AA0u, 0x0A460405u, 0x00000224u,
    0x80030041u, 0x77050AA0u, 0x0A460405u, 0x00000244u,
    0x80030041u, 0x78050AA0u, 0x0A460405u, 0x00000264u,
    0x8003015Bu, 0x75040AA8u, 0x0A0A7505u, 0x02840505u,
    0x8003005Bu, 0x76040AA8u, 0x0A0A7605u, 0x02A40505u,
    0x8003005Bu, 0x77040AA8u, 0x0A0A7705u, 0x02C40505u,
    0x8003005Bu, 0x78040AA8u, 0x0A0A7805u, 0x02E40505u,
    0x8003015Bu, 0x75040AA8u, 0x0A0A7505u, 0x03040605u,
    0x8003005Bu, 0x76040AA8u, 0x0A0A7605u, 0x03240605u,
    0x8003005Bu, 0x77040AA8u, 0x0A0A7705u, 0x03440605u,
    0x8003005Bu, 0x78040AA8u, 0x0A0A7805u, 0x03640605u,
    0x8003015Bu, 0x75040AA8u, 0x0A0A7505u, 0x03840705u,
    0x8003005Bu, 0x76040AA8u, 0x0A0A7605u, 0x03A40705u,
    0x8003005Bu, 0x77040AA8u, 0x0A0A7705u, 0x03C40705u,
    0x8003005Bu, 0x78040AA8u, 0x0A0A7805u, 0x03E40705u,
    0x00039031u, 0x00000000u, 0x600E704Cu, 0x02000000u,
    0x80030061u, 0x79050220u, 0x00460105u, 0x00000000u,
    0x80030061u, 0x7A050220u, 0x00460805u, 0x00000000u,
    0x80030061u, 0x7B050220u, 0x00460905u, 0x00000000u,
    0x80030061u, 0x7C050220u, 0x00460A05u, 0x00000000u,
    0x80030061u, 0x7D050220u, 0x00460B05u, 0x00000000u,
    0x80003001u, 0x00010000u, 0x00000000u, 0x00000000u,
    0x00030131u, 0x00000004u, 0x604E792Cu, 0x02000000u,
};
static const IGU32 IG_GTR3D_TEX_PS[] = {
    0x8003005Bu, 0x780402A0u, 0x0A0A0464u, 0x04040205u,
    0x8003005Bu, 0x790402A0u, 0x0A0A04E4u, 0x04840205u,
    0x8003015Bu, 0x78040AA8u, 0x0A0A7805u, 0x04240305u,
    0x8003005Bu, 0x79040AA8u, 0x0A0A7905u, 0x04A40305u,
    0x00039031u, 0x7C240000u, 0x20027814u, 0x00E00000u,
    0x80002001u, 0x00010000u, 0x00000000u, 0x00000000u,
    0x00030132u, 0x00000004u, 0x58007C24u, 0x00C40000u,
};
// LIT_TEX_PS SHA-256: b33daac63de789b7e19b59adb054b261c3f49a12eddc965f16b49da34ad0c8b1
static const IGU32 IG_GTR3D_LIT_TEX_PS[] = {
    0x8003005Bu, 0x780402A0u, 0x0A0A0464u, 0x04040205u,
    0x8003005Bu, 0x790402A0u, 0x0A0A04E4u, 0x04840205u,
    0x8003005Bu, 0x7A0402A0u, 0x0A0A0564u, 0x05040205u,
    0x8003005Bu, 0x7B0402A0u, 0x0A0A05E4u, 0x05840205u,
    0x8003015Bu, 0x78040AA8u, 0x0A0A7805u, 0x04240305u,
    0x8003005Bu, 0x79040AA8u, 0x0A0A7905u, 0x04A40305u,
    0x8003005Bu, 0x7A040AA8u, 0x0A0A7A05u, 0x05240305u,
    0x8003005Bu, 0x7B040AA8u, 0x0A0A7B05u, 0x05A40305u,
    0x00039031u, 0x7C240000u, 0x20027814u, 0x00E00000u,
    0x80002001u, 0x00010000u, 0x00000000u, 0x00000000u,
    0x80030041u, 0x7C050AA0u, 0x0A467C05u, 0x00467A05u,
    0x80030041u, 0x7D050AA0u, 0x0A467D05u, 0x00467A05u,
    0x80030041u, 0x7E050AA0u, 0x0A467E05u, 0x00467A05u,
    0x80030041u, 0x7F050AA0u, 0x0A467F05u, 0x00467B05u,
    0x00030132u, 0x00000004u, 0x58007C24u, 0x00C40000u,
};

// Pure-integer IEEE-754 finiteness check (exponent != 0xFF).
static inline bool igGtRcsF32BitsFinite(IGU32 bits)
{
    return (bits & 0x7F800000u) != 0x7F800000u;
}

// Pure-integer IEEE-754 encoding of (origin + size / 2.0f) for small ints (0..64).
// Uses value2 = 2 * origin + size, then converts value2 / 2.0f exactly.
static inline IGU32 igGtRcsViewportTranslateBits(IGU32 origin, IGU32 size)
{
    return igGtRcsSmallU32ToF32Bits(2u * origin + size, true, false);
}

static inline bool igGtRcsBlendFactorValid(IGU32 factor)
{
    switch (factor) {
        case IGGT_BLEND_ONE:
        case IGGT_BLEND_SRC_COLOR:
        case IGGT_BLEND_SRC_ALPHA:
        case IGGT_BLEND_DST_ALPHA:
        case IGGT_BLEND_DST_COLOR:
        case IGGT_BLEND_ZERO:
        case IGGT_BLEND_INV_SRC_COLOR:
        case IGGT_BLEND_INV_SRC_ALPHA:
        case IGGT_BLEND_INV_DST_ALPHA:
        case IGGT_BLEND_INV_DST_COLOR:
            return true;
        default:
            return false;
    }
}

static inline bool igGtRcsRenderPassValidate(const IgGtRenderPassRequest *req)
{
    if (!req || req->reserved0 != 0u || req->reserved1 != 0u) return false;
    if (req->width == 0u || req->width > IGGT_RENDER_MAX_WIDTH ||
        req->height == 0u || req->height > IGGT_RENDER_MAX_HEIGHT ||
        req->width * req->height > IGGT_RENDER_MAX_PIXELS)
        return false;
    if (req->loadAction != IGGT_LOAD_ACTION_CLEAR && req->loadAction != IGGT_LOAD_ACTION_LOAD)
        return false;
    const IGU32 allowedFlags = IGGT_RENDER_FLAG_RELEASE_AFTER | IGGT_RENDER_FLAG_DEPTH_ENABLE |
                               IGGT_RENDER_FLAG_TEX_ENABLE;
    if ((req->flags & ~allowedFlags) != 0u) return false;

    const bool depthEnabled = (req->flags & IGGT_RENDER_FLAG_DEPTH_ENABLE) != 0u;
    const bool texEnabled = (req->flags & IGGT_RENDER_FLAG_TEX_ENABLE) != 0u;
    if (depthEnabled && !igGtRcsF32BitsInRange(req->clearDepthBits, false, 0))
        return false;
    if (texEnabled) {
        if (req->texWidth == 0u || req->texWidth > IGGT_RENDER_MAX_WIDTH ||
            req->texHeight == 0u || req->texHeight > IGGT_RENDER_MAX_HEIGHT ||
            req->texWidth * req->texHeight > IGGT_RENDER_MAX_PIXELS)
            return false;
    } else if (req->texWidth != 0u || req->texHeight != 0u) {
        return false;
    }

    if (req->vertexCount < 3u || req->vertexCount > IGGT_RENDER_MAX_VERTICES ||
        req->drawCount == 0u || req->drawCount > IGGT_RENDER_MAX_DRAWS)
        return false;

    for (IGU32 i = 0u; i < req->vertexCount; ++i) {
        const IgGtRenderVertex3DBits &v = req->vertices[i];
        if (!igGtRcsF32BitsFinite(v.xBits) || !igGtRcsF32BitsFinite(v.yBits) ||
            !igGtRcsF32BitsFinite(v.zBits) || !igGtRcsF32BitsFinite(v.wBits) ||
            !igGtRcsF32BitsFinite(v.a0Bits) || !igGtRcsF32BitsFinite(v.a1Bits) ||
            !igGtRcsF32BitsFinite(v.a2Bits) || !igGtRcsF32BitsFinite(v.a3Bits))
            return false;
    }

    for (IGU32 d = 0u; d < req->drawCount; ++d) {
        const IgGtRenderDrawCmd &cmd = req->draws[d];
        if (cmd.reserved0 != 0u || cmd.reserved1 != 0u) return false;
        if (cmd.topology != IGGT_TOPO_TRILIST && cmd.topology != IGGT_TOPO_TRISTRIP) return false;
        if (cmd.vertexCount < 3u || cmd.vertexStart > req->vertexCount ||
            cmd.vertexCount > req->vertexCount - cmd.vertexStart)
            return false;
        if (cmd.topology == IGGT_TOPO_TRILIST && (cmd.vertexCount % 3u) != 0u) return false;
        if (cmd.psMode != IGGT_PS_MODE_VERTEX_COLOR &&
            cmd.psMode != IGGT_PS_MODE_TEXTURE_2D &&
            cmd.psMode != IGGT_PS_MODE_LIT_TEXTURE_2D)
            return false;
        if ((cmd.psMode == IGGT_PS_MODE_TEXTURE_2D || cmd.psMode == IGGT_PS_MODE_LIT_TEXTURE_2D) &&
            !texEnabled)
            return false;
        if (cmd.cullMode != IGGT_CULL_NONE && cmd.cullMode != IGGT_CULL_FRONT &&
            cmd.cullMode != IGGT_CULL_BACK)
            return false;
        if (cmd.frontCCW > 1u || cmd.depthTestEnable > 1u || cmd.depthWriteEnable > 1u ||
            cmd.blendEnable > 1u || cmd.scissorEnable > 1u || cmd.customViewport > 1u)
            return false;
        if ((cmd.depthTestEnable || cmd.depthWriteEnable) && !depthEnabled) return false;
        if (cmd.depthCompareFunc > IGGT_CMP_GEQUAL) return false;
        if (cmd.blendEnable) {
            if (!igGtRcsBlendFactorValid(cmd.srcColorFactor) ||
                !igGtRcsBlendFactorValid(cmd.dstColorFactor) ||
                !igGtRcsBlendFactorValid(cmd.srcAlphaFactor) ||
                !igGtRcsBlendFactorValid(cmd.dstAlphaFactor) ||
                cmd.colorBlendOp > IGGT_BLEND_OP_MAX ||
                cmd.alphaBlendOp > IGGT_BLEND_OP_MAX)
                return false;
        }
        if (cmd.scissorEnable) {
            if (cmd.scissorMinX > cmd.scissorMaxX || cmd.scissorMaxX >= req->width ||
                cmd.scissorMinY > cmd.scissorMaxY || cmd.scissorMaxY >= req->height)
                return false;
        }
        if (cmd.customViewport) {
            if (cmd.vpWidth == 0u || cmd.vpHeight == 0u ||
                cmd.vpOriginX >= req->width || cmd.vpWidth > req->width - cmd.vpOriginX ||
                cmd.vpOriginY >= req->height || cmd.vpHeight > req->height - cmd.vpOriginY ||
                !igGtRcsF32BitsInRange(cmd.vpMinDepthBits, false, 0) ||
                !igGtRcsF32BitsInRange(cmd.vpMaxDepthBits, false, 0))
                return false;
        }
        if (cmd.samplerFilter > IGGT_FILTER_LINEAR || cmd.samplerAddrMode > IGGT_ADDR_CLAMP)
            return false;
        if (cmd.fillMode > IGGT_FILL_WIREFRAME || cmd.colorWriteDisableMask > IGGT_WRITE_DISABLE_ALL ||
            cmd.depthClipDisable > 1u || cmd.depthBiasEnable > 1u)
            return false;
        if (cmd.depthBiasEnable) {
            if (!igGtRcsF32BitsFinite(cmd.depthBiasConstantBits) ||
                !igGtRcsF32BitsFinite(cmd.depthBiasSlopeBits) ||
                !igGtRcsF32BitsFinite(cmd.depthBiasClampBits))
                return false;
        } else if (cmd.depthBiasConstantBits != 0u || cmd.depthBiasSlopeBits != 0u ||
                   cmd.depthBiasClampBits != 0u) {
            return false;
        }
        for (IGU32 m = 0u; m < 16u; ++m) {
            if (!igGtRcsF32BitsFinite(cmd.mvpBits[m])) return false;
        }
    }
    return true;
}

struct IgGtRcs3dRenderBatchWriter {
    IGU32 *words;
    IGU32 capacity;
    IGU32 count;
    bool overflowed;

    void emit(IGU32 word)
    {
        if (count < capacity) words[count++] = word;
        else overflowed = true;
    }

    template <unsigned N>
    void append(const IGU32 (&packet)[N])
    {
        for (IGU32 word : packet) emit(word);
    }
};

struct IgGtRcs3dRenderBatch {
    IGU32 words[1024]; // Fits inside one 4 KiB private PPGTT batch page.
    IGU32 count;
    bool overflowed;
};

static inline bool igGtRcsRenderPassComposeBatchSpan(IGU32 *outWords, IGU32 maxWords,
                                                     const IgGtRenderPassRequest *req,
                                                     IGU32 sequence, IGU32 l3Allocation,
                                                     IGU32 *outCount)
{
    if (outCount) *outCount = 0u;
    if (!outWords || maxWords == 0u || !sequence || !igGtRcsTriangleL3Ready(l3Allocation) ||
        !igGtRcsRenderPassValidate(req))
        return false;
    IgGtRcs3dRenderBatchWriter writer = {outWords, maxWords, 0u, false};
    IgGtRcs3dRenderBatchWriter *out = &writer;

    const bool depthEnabled = (req->flags & IGGT_RENDER_FLAG_DEPTH_ENABLE) != 0u;
    const bool texEnabled = (req->flags & IGGT_RENDER_FLAG_TEX_ENABLE) != 0u;

    const IGU32 pc = IG_GTR3D_PIPE_CONTROL_HEADER_I915_0x7A000004;
    const IGU32 stall = IG_GTR3D_PIPE_CONTROL_CS_STALL_I915_0x00100000;
    const IGU32 hdc = IG_GTR3D_PIPE_CONTROL_HDC_FLUSH_I915_0x00000200;
    const IGU32 rtFlush = 1u << 12;
    const IGU32 dcFlush = 1u << 5;
    const IGU32 depthStall = 1u << 13;
    const IGU32 depthFlush = 1u;
    const IGU32 store = (0x20u << 23) | 2u;
    const IGU32 entry[] = {store, IG_GTRT_FENCE_VA + IG_GTRT_ENTRY_MARKER, 0u, sequence};
    const IGU32 drain[] = {pc | hdc, stall | rtFlush | dcFlush | depthStall | depthFlush, 0u, 0u, 0u, 0u};
    const IGU32 readCaches = (1u << 11) | (1u << 10) | (1u << 4) | (1u << 3) | (1u << 2);
    const IGU32 invalidate[] = {pc | (1u << 10), readCaches, 0u, 0u, 0u, 0u};
    IGU32 preamble[IG_GTR3D_PREAMBLE_DWORDS];
    if (!igGtRcs3dPreambleSucceeded(
            igGtRcs3dWritePreamble(preamble, IG_GTR3D_PREAMBLE_DWORDS, 0)))
        return false;

    // Context-saved RCS0 CS_DEBUG_MODE2 (0x20D8): enable 64-bit absolute PPGTT
    // addresses in 3DSTATE_CONSTANT_ALL (matches Mesa iris_init_render_context).
    const IGU32 csDebugMode2[] = {0x11000001u, 0x000020D8u, (1u << 20) | (1u << 4)};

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
        0x78580001u, urbStart, 64u | (64u << 16), // VS: 64 entries x 64B (fits 3 VUE slots)
        0x78590001u, urbStart, 0u,
        0x785A0001u, urbStart, 0u,
        0x785B0001u, urbStart, 0u,
    };
    const IGU32 inactiveStages[] = {
        0x781B0007u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u,
        0x781C0003u, 0u, 0u, 0u, 0u,
        0x781D0009u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u,
        0x781E0003u, 0u, 0u, 0u, 0u,
        0x78110008u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u,
        0x786C0004u, 0u, 0u, 0u, 0u, 0u,
    };
    // Reserve 8 KiB at offset 0 of the 32 KiB push-constant URB region for VS MVP.
    const IGU32 pushAlloc[] = {
        0x79120000u, 8u,           // VS: 8 KiB at offset 0
        0x79130000u, 0u,           // HS
        0x79140000u, 0u,           // DS
        0x79150000u, 0u,           // GS
        0x79160000u, 0u,           // PS
        0x786D1E00u, IG_GTRT_UC_MOCS, // Empty CONSTANT_ALL for HS/DS/GS/PS (mask 0x1E)
    };
    const IGU32 drawingRect[] = {
        0x79000002u, 0u, ((req->height - 1u) << 16) | (req->width - 1u), 0u,
    };
    const IGU32 vertexBuffer[] = {
        0x78080003u,
        (1u << 25) | (IG_GTRT_UC_MOCS << 16) | (1u << 14) | sizeof(IgGtRenderVertex3DBits),
        IG_GTRT_VERTEX_VA, 0u,
        req->vertexCount * static_cast<IGU32>(sizeof(IgGtRenderVertex3DBits)),
    };
    // Two 128-bit elements: elem 0 = pos (xyzw @ +0), elem 1 = attr0 (rgba/uv @ +16).
    const IGU32 vertexElements[] = {
        0x78090003u,
        (1u << 25) | 0u,
        (1u << 28) | (1u << 24) | (1u << 20) | (1u << 16),
        (1u << 25) | 16u,
        (1u << 28) | (1u << 24) | (1u << 20) | (1u << 16),
    };
    const IGU32 compPacking[] = {0x78550003u, 0xFFu, 0u, 0u, 0u};
    const IGU32 vertexFetch[] = {
        0x780C0200u, 0u,     // 3DSTATE_VF, Component Packing Enable
        0x784A0000u, 0u,     // 3DSTATE_VF_SGVS
        0x78560001u, 0u, 0u, // 3DSTATE_VF_SGVS_2
        0x78490001u, 0u, 0u, // 3DSTATE_VF_INSTANCING elem 0
        0x78490001u, 1u, 0u, // 3DSTATE_VF_INSTANCING elem 1
    };
    // 3DSTATE_VS: MVP VS at offset 0. Per Mesa brw_compile_vs.cpp:346,
    // DispatchGRFStartRegisterForURBData = 2 (r0=header, r1=URB handles); hardware
    // places the 2 pushed MVP GRFs at r2..r3 and the 1 URB read unit (8 GRFs) at r4..r11!
    const IGU32 vertexShader[] = {
        0x78100007u, IG_GTR3D_MVP_VS_OFFSET, 0u, 0u, 0u, 0u,
        (2u << 20) | (1u << 11),
        (545u << 22) | (1u << 2) | 1u, 0u,
    };
    const IGU32 clipSfFixed[] = {
        0x78120002u, 1u << 18, (1u << 31) | (1u << 30) | (1u << 26), 0u, // CLIP (D3D Z [0..1])
        0x78130002u, 1u << 1, 1u << 29, 8u,                             // SF
        0x780D0000u, 0u,                                                // MULTISAMPLE, 1x
        0x78180000u, 1u,                                                // SAMPLE_MASK
        0x78520003u, 0u, 0u, 0u, 0u,                                    // WM_HZ_OP
        // 3DSTATE_SBE: 1 smooth output attr (slot 2), swizzle on, read offset 1, len 1.
        0x781F0004u, (3u << 28) | (1u << 22) | (1u << 21) | (1u << 11) | (1u << 5),
        0u, 0u, 0xFFFFFFFFu, 0xFFFFFFFFu,
        0x78510009u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u,            // SBE_SWIZ: attr0 -> slot 2
        0x78140000u, 1u << 11,                                          // WM: BIM_PERSPECTIVE_PIXEL
    };

    // Depth buffer state: 1 TileY 4 KiB page (D32_FLOAT, 128B pitch) when enabled, else SURFTYPE_NULL.
    // Note gen120.xml bit offsets: DW4 Width [1..14], Height [17..30]; DW6 MipTailStartLOD [26..29];
    // DW7 SurfaceQPitch [0..14] = 32 rows >> 2 = 8 (matches Mesa 25.2.0 isl_emit_depth_stencil.c).
    const IGU32 depthBuffer[] = {
        0x78050006u,
        depthEnabled ? ((1u << 29) | (1u << 28) | (1u << 24) | (IG_GTRT_PITCH_BYTES - 1u))
                     : ((7u << 29) | (1u << 24)),
        depthEnabled ? IG_GTR3D_DEPTH_VA : 0u,
        0u,
        depthEnabled ? (((req->height - 1u) << 17) | ((req->width - 1u) << 1)) : 0u,
        IG_GTRT_UC_MOCS,
        depthEnabled ? (15u << 26) : 0u,
        depthEnabled ? 8u : 0u,
    };
    const IGU32 staticDepthAux[] = {
        0x78060006u, 7u << 29, 0u, 0u, 0u, IG_GTRT_UC_MOCS, 0u, 0u, // Null stencil
        0x78070003u, IG_GTRT_UC_MOCS << 25, 0u, 0u, 0u,             // Null HiZ
        0x78040001u, 0u, 0u,                                        // CLEAR_PARAMS
        0x78710002u, 0u, 0u, 0u,                                    // DEPTH_BOUNDS off
        0x78220000u, IG_GTR3D_CPS_STATE_OFFSET,                     // CPS_POINTERS
        0x780E0000u, IG_GTR3D_COLOR_CALC_OFFSET | 1u,               // CC_STATE_POINTERS
        0x782A0000u, IG_GTR3D_BTI_OFFSET,                           // BINDING_TABLE_POINTERS_PS
    };

    out->count = 0u;
    out->overflowed = false;
    out->append(entry);
    out->append(drain);
    out->append(invalidate);
    out->append(preamble);
    out->append(csDebugMode2);
    out->append(stateBase);
    out->append(invalidate);
    out->append(urb);
    out->append(inactiveStages);
    out->append(pushAlloc);
    out->append(drawingRect);
    out->append(vertexBuffer);
    out->append(vertexElements);
    out->append(compPacking);
    out->append(vertexFetch);
    out->append(clipSfFixed);
    out->append(depthBuffer);
    out->append(staticDepthAux);

    const IGU32 ready[] = {store, IG_GTRT_FENCE_VA + IG_GTRT_STATE_MARKER, 0u, sequence};
    out->append(ready);

    // Emit each draw's dynamic state pointers, pipeline switches, MVP push constant, and 3DPRIMITIVE.
    for (IGU32 d = 0u; d < req->drawCount; ++d) {
        const IgGtRenderDrawCmd &cmd = req->draws[d];
        if (d > 0u) {
            // Deterministic pixel/depth sync between overlapping draws in one render pass.
            const IGU32 interDrawSync[] = {pc | hdc, stall | rtFlush | depthStall | depthFlush, 0u, 0u, 0u, 0u};
            out->append(interDrawSync);
        }

        // Push this draw's 64-byte MVP matrix (2 x 256-bit GRFs -> r2..r3 in VS)
        // via 3DSTATE_CONSTANT_VS slot 3 (avoids Tiger Lake Gfx12.0 Wa_16011448509
        // on 3DSTATE_CONSTANT_ALL and Skylake/Gen12 slot-3-zero PRM restriction;
        // matches Mesa 25.2.0 iris_state.c:6512-6531, 7257-7269).
        const IGU32 pushMvp[] = {
            0x78150009u | (IG_GTRT_UC_MOCS << 8),
            0u, 2u << 16,
            0u, 0u,
            0u, 0u,
            0u, 0u,
            IG_GTR3D_UNIFORM_VA + d * 64u, 0u,
        };
        out->append(pushMvp);
        out->append(vertexShader);

        // Per-draw viewports, scissor, raster, depth/stencil, blend, sampler, PS, topology, primitive.
        const IGU32 vpPtrs[] = {
            0x78210000u, IG_GTR3D_SFCLIP_BASE_OFFSET + d * 64u,
            0x78230000u, IG_GTR3D_CCVP_BASE_OFFSET + d * 32u,
            0x780F0000u, IG_GTR3D_SCISSOR_BASE_OFFSET + d * 32u,
        };
        out->append(vpPtrs);

        const IGU32 zClipBits = cmd.depthClipDisable ? 0u : ((1u << 26) | 1u);
        const IGU32 fillBits = (cmd.fillMode << 5) | (cmd.fillMode << 3);
        const IGU32 biasBits = cmd.depthBiasEnable ? ((1u << 9) | (1u << 8)) : 0u;
        const IGU32 rasterDw1 = zClipBits | (cmd.frontCCW << 21) | (cmd.cullMode << 16) |
                                biasBits | fillBits | (cmd.scissorEnable << 1);
        const IGU32 rasterPkt[] = {
            0x78500003u, rasterDw1,
            cmd.depthBiasEnable ? cmd.depthBiasConstantBits : 0u,
            cmd.depthBiasEnable ? cmd.depthBiasSlopeBits : 0u,
            cmd.depthBiasEnable ? cmd.depthBiasClampBits : 0u,
        };
        out->append(rasterPkt);

        const IGU32 dsDw1 = (cmd.depthCompareFunc << 5) |
                            (cmd.depthTestEnable << 1) |
                            cmd.depthWriteEnable;
        const IGU32 depthStencil[] = {0x784E0002u, dsDw1, 0u, 0u};
        out->append(depthStencil);

        const bool indepAlpha = cmd.blendEnable &&
            (cmd.srcAlphaFactor != cmd.srcColorFactor || cmd.dstAlphaFactor != cmd.dstColorFactor ||
             cmd.alphaBlendOp != cmd.colorBlendOp);
        const IGU32 psBlendDw1 = (1u << 30) |
            (cmd.blendEnable ? ((1u << 29) |
                                (cmd.srcAlphaFactor << 24) |
                                (cmd.dstAlphaFactor << 19) |
                                (cmd.srcColorFactor << 14) |
                                (cmd.dstColorFactor << 9) |
                                (indepAlpha ? (1u << 7) : 0u)) : 0u);
        const IGU32 blendPkts[] = {
            0x78240000u, (IG_GTR3D_BLEND_BASE_OFFSET + d * 64u) | 1u,
            0x784D0000u, psBlendDw1,
        };
        out->append(blendPkts);

        const bool useTex = cmd.psMode == IGGT_PS_MODE_TEXTURE_2D ||
                            cmd.psMode == IGGT_PS_MODE_LIT_TEXTURE_2D;
        if (useTex) {
            const IGU32 samplerPtr[] = {0x782F0000u, IG_GTR3D_SAMPLER_BASE_OFFSET + d * 32u};
            out->append(samplerPtr);
        }
        const IGU32 btiCount = texEnabled ? 2u : 1u;
        const IGU32 samplerCount = useTex ? 1u : 0u;
        const IGU32 psKernelOffset = (cmd.psMode == IGGT_PS_MODE_LIT_TEXTURE_2D)
            ? IG_GTR3D_LIT_TEX_PS_OFFSET
            : (cmd.psMode == IGGT_PS_MODE_TEXTURE_2D ? IG_GTR3D_TEX_PS_OFFSET : IG_GTR3D_RGB_PS_OFFSET);
        const IGU32 psPkt[] = {
            0x7820000Au, psKernelOffset, 0u,
            (1u << 30) | (samplerCount << 27) | (btiCount << 18),
            0u, 0u, (63u << 23) | 1u, 4u << 16, 0u, 0u, 0u, 0u,
        };
        const IGU32 psExtra[] = {0x784F0000u, (1u << 31) | (1u << 8)};
        const IGU32 topoPkt[] = {0x784B0000u, cmd.topology};
        const IGU32 primPkt[] = {0x7B000005u, cmd.topology, cmd.vertexCount, cmd.vertexStart, 1u, 0u, 0u};
        out->append(psPkt);
        out->append(psExtra);
        out->append(topoPkt);
        out->append(primPkt);
    }

    const IGU32 flush[] = {pc | hdc, (1u << 28) | (1u << 30) |
        stall | (1u << 14) | depthStall | rtFlush | (1u << 7) | dcFlush | depthFlush,
        IG_GTRT_FENCE_VA + IG_GTRT_FLUSH_MARKER, 0u, sequence, 0u};
    const IGU32 end[] = {IG_GT_MI_OPCODE_BB_END_I915_0x0A << 23};
    out->append(flush);
    out->append(end);
    if (out->overflowed) return false;
    if (outCount) *outCount = out->count;
    return true;
}

static inline bool igGtRcsRenderPassComposeBatch(IgGtRcs3dRenderBatch *out,
                                                 const IgGtRenderPassRequest *req,
                                                 IGU32 sequence, IGU32 l3Allocation)
{
    if (!out) return false;
    out->count = 0u;
    out->overflowed = false;
    const bool ok = igGtRcsRenderPassComposeBatchSpan(out->words, 1024u, req, sequence,
                                                      l3Allocation, &out->count);
    out->overflowed = !ok;
    return ok;
}

static inline bool igGtRcsRenderPassWriteImage(IGU32 *pool, IGU32 poolBytes,
                                               const IgGtRenderPassRequest *req,
                                               IGU32 sequence, IGU32 l3Allocation)
{
    static_assert(IG_GTR3D_MVP_VS_OFFSET + sizeof(IG_GTR3D_MVP_VS) <= IG_GTR3D_RGB_PS_OFFSET &&
                  IG_GTR3D_RGB_PS_OFFSET + sizeof(IG_GTRT_RGB_PS) <= IG_GTR3D_TEX_PS_OFFSET &&
                  IG_GTR3D_TEX_PS_OFFSET + sizeof(IG_GTR3D_TEX_PS) <= IG_GTR3D_LIT_TEX_PS_OFFSET &&
                  IG_GTR3D_LIT_TEX_PS_OFFSET + sizeof(IG_GTR3D_LIT_TEX_PS) <= IG_GTRT_TARGET_PAGE_BYTES,
                  "3D render kernel ranges must fit and be disjoint");
    if (!pool || poolBytes < IG_GTR3D_TEX_VA + IG_GTRT_TARGET_PAGE_BYTES ||
        !sequence || !igGtRcsTriangleL3Ready(l3Allocation) ||
        !igGtRcsRenderPassValidate(req))
        return false;

    const IGU32 ownedPages[] = {
        IG_GTRT_VERTEX_VA, IG_GTRT_FENCE_VA, IG_GTRT_BATCH_VA, IG_GTRT_SURFACE_VA,
        IG_GTRT_DYNAMIC_VA, IG_GTR3D_UNIFORM_VA, IG_GTRT_KERNEL_VA, IG_GTR3D_DEPTH_VA, IG_GTR3D_TEX_VA,
    };
    for (IGU32 page : ownedPages) {
        for (IGU32 i = 0u; i < IG_GTRT_TARGET_DWORDS; ++i)
            pool[page / sizeof(IGU32) + i] = 0u;
    }

    // Compose batch directly into the private PPGTT batch page (zero 4 KiB kernel stack frame).
    IGU32 batchWords = 0u;
    if (!igGtRcsRenderPassComposeBatchSpan(pool + IG_GTRT_BATCH_VA / sizeof(IGU32),
                                           IG_GTRT_TARGET_DWORDS, req, sequence, l3Allocation,
                                           &batchWords) || batchWords == 0u)
        return false;

    // Initialize color target page: clearColor or initialPixels inside width x height, padding outside.
    IGU32 *target = pool + IG_GTRT_TARGET_VA / sizeof(IGU32);
    for (IGU32 i = 0u; i < IG_GTRT_TARGET_DWORDS; ++i) {
        const IGU32 row = i / IG_GTRT_ROW_DWORDS;
        const IGU32 col = i % IG_GTRT_ROW_DWORDS;
        if (row < req->height && col < req->width) {
            target[i] = (req->loadAction == IGGT_LOAD_ACTION_LOAD)
                ? req->initialPixels[row * req->width + col]
                : req->clearColor;
        } else {
            target[i] = IG_GTRT_PADDING;
        }
    }

    // Initialize TileY D32_FLOAT depth page to uniform clearDepthBits (TileY invariant for constant fill).
    if ((req->flags & IGGT_RENDER_FLAG_DEPTH_ENABLE) != 0u) {
        IGU32 *depth = pool + IG_GTR3D_DEPTH_VA / sizeof(IGU32);
        for (IGU32 i = 0u; i < IG_GTRT_TARGET_DWORDS; ++i) depth[i] = req->clearDepthBits;
    }

    // Populate optional linear 2D BGRA8 sampled texture page (128-byte pitch).
    const bool texEnabled = (req->flags & IGGT_RENDER_FLAG_TEX_ENABLE) != 0u;
    if (texEnabled) {
        IGU32 *tex = pool + IG_GTR3D_TEX_VA / sizeof(IGU32);
        for (IGU32 row = 0u; row < req->texHeight; ++row) {
            for (IGU32 col = 0u; col < req->texWidth; ++col) {
                tex[row * IG_GTRT_ROW_DWORDS + col] = req->texturePixels[row * req->texWidth + col];
            }
        }
    }

    // Copy vertices.
    auto *bytes = reinterpret_cast<unsigned char *>(pool);
    const IGU32 vertBytes = req->vertexCount * static_cast<IGU32>(sizeof(IgGtRenderVertex3DBits));
    const auto *vertSrc = reinterpret_cast<const unsigned char *>(req->vertices);
    for (IGU32 i = 0u; i < vertBytes; ++i) bytes[IG_GTRT_VERTEX_VA + i] = vertSrc[i];

    // Surface states (BTI 0 = RT0, optional BTI 1 = Tex0) + Binding Table.
    const IGU32 bgra8Unorm = 192u;
    const IGU32 rtSurface[16] = {
        (1u << 29) | (bgra8Unorm << 18) | (1u << 16) | (1u << 14) | 0x3Fu,
        (1u << 31) | (IG_GTRT_UC_MOCS << 24),
        ((req->height - 1u) << 16) | (req->width - 1u),
        IG_GTRT_PITCH_BYTES - 1u,
        0u, 1u << 8, 0u,
        (4u << 25) | (5u << 22) | (6u << 19) | (7u << 16),
        IG_GTRT_TARGET_VA, 0u,
    };
    igGtRcsTriangleCopyRecord(bytes + IG_GTRT_SURFACE_VA, IG_GTR3D_RT0_SURF_OFFSET, rtSurface);
    if (texEnabled) {
        // TGL PRM / Mesa isl_surface_state.c:554: EnableUnormPathInColorPipe (DW1 bit 31)
        // must never be programmed to 0 on Gen11..Gen12.0.
        const IGU32 texSurface[16] = {
            (1u << 29) | (bgra8Unorm << 18) | (1u << 16) | (1u << 14) | 0x3Fu,
            (1u << 31) | (IG_GTRT_UC_MOCS << 24),
            ((req->texHeight - 1u) << 16) | (req->texWidth - 1u),
            IG_GTRT_PITCH_BYTES - 1u,
            0u, 1u << 8, 0u,
            (4u << 25) | (5u << 22) | (6u << 19) | (7u << 16),
            IG_GTR3D_TEX_VA, 0u,
        };
        igGtRcsTriangleCopyRecord(bytes + IG_GTRT_SURFACE_VA, IG_GTR3D_TEX0_SURF_OFFSET, texSurface);
    }
    const IGU32 bti[2] = {IG_GTR3D_RT0_SURF_OFFSET, texEnabled ? IG_GTR3D_TEX0_SURF_OFFSET : 0u};
    igGtRcsTriangleCopyRecord(bytes + IG_GTRT_SURFACE_VA, IG_GTR3D_BTI_OFFSET, bti);

    // Per-draw dynamic state & uniform MVP matrices.
    for (IGU32 d = 0u; d < req->drawCount; ++d) {
        const IgGtRenderDrawCmd &cmd = req->draws[d];
        igGtRcsTriangleCopyRecord(bytes + IG_GTR3D_UNIFORM_VA, d * 64u, cmd.mvpBits);

        const IGU32 vpOx = cmd.customViewport ? cmd.vpOriginX : 0u;
        const IGU32 vpOy = cmd.customViewport ? cmd.vpOriginY : 0u;
        const IGU32 vpW = cmd.customViewport ? cmd.vpWidth : req->width;
        const IGU32 vpH = cmd.customViewport ? cmd.vpHeight : req->height;
        const IGU32 sfClipVp[16] = {
            igGtRcsSmallU32ToF32Bits(vpW, true, false),
            igGtRcsSmallU32ToF32Bits(vpH, true, true),
            0x3F800000u,
            igGtRcsViewportTranslateBits(vpOx, vpW),
            igGtRcsViewportTranslateBits(vpOy, vpH),
            0u,
            0u, 0u, 0xBF800000u, 0x3F800000u, 0xBF800000u, 0x3F800000u,
            igGtRcsSmallU32ToF32Bits(vpOx, false, false),
            igGtRcsSmallU32ToF32Bits(vpOx + vpW - 1u, false, false),
            igGtRcsSmallU32ToF32Bits(vpOy, false, false),
            igGtRcsSmallU32ToF32Bits(vpOy + vpH - 1u, false, false),
        };
        igGtRcsTriangleCopyRecord(bytes + IG_GTRT_DYNAMIC_VA, IG_GTR3D_SFCLIP_BASE_OFFSET + d * 64u, sfClipVp);

        const IGU32 ccVp[2] = {
            cmd.customViewport ? cmd.vpMinDepthBits : 0u,
            cmd.customViewport ? cmd.vpMaxDepthBits : 0x3F800000u,
        };
        igGtRcsTriangleCopyRecord(bytes + IG_GTRT_DYNAMIC_VA, IG_GTR3D_CCVP_BASE_OFFSET + d * 32u, ccVp);

        const IGU32 scMinX = cmd.scissorEnable ? cmd.scissorMinX : 0u;
        const IGU32 scMinY = cmd.scissorEnable ? cmd.scissorMinY : 0u;
        const IGU32 scMaxX = cmd.scissorEnable ? cmd.scissorMaxX : (req->width - 1u);
        const IGU32 scMaxY = cmd.scissorEnable ? cmd.scissorMaxY : (req->height - 1u);
        const IGU32 scissor[2] = {(scMinY << 16) | scMinX, (scMaxY << 16) | scMaxX};
        igGtRcsTriangleCopyRecord(bytes + IG_GTRT_DYNAMIC_VA, IG_GTR3D_SCISSOR_BASE_OFFSET + d * 32u, scissor);

        const bool indepAlpha = cmd.blendEnable &&
            (cmd.srcAlphaFactor != cmd.srcColorFactor || cmd.dstAlphaFactor != cmd.dstColorFactor ||
             cmd.alphaBlendOp != cmd.colorBlendOp);
        const IGU32 blendEntryDw0 = (cmd.colorWriteDisableMask & 0xFu) | (cmd.blendEnable
            ? ((1u << 31) | (cmd.srcColorFactor << 26) | (cmd.dstColorFactor << 21) |
               (cmd.colorBlendOp << 18) | (cmd.srcAlphaFactor << 13) |
               (cmd.dstAlphaFactor << 8) | (cmd.alphaBlendOp << 5))
            : 0u);
        const IGU32 blendState[3] = {
            indepAlpha ? (1u << 30) : 0u,
            blendEntryDw0,
            (2u << 2) | (1u << 1) | 1u,
        };
        igGtRcsTriangleCopyRecord(bytes + IG_GTRT_DYNAMIC_VA, IG_GTR3D_BLEND_BASE_OFFSET + d * 64u, blendState);

        // SAMPLER_STATE: LODPreClampMode = CLAMP_MODE_OGL (2 << 27), U/V/R rounding for LINEAR
        // (matches Mesa 25.2.0 iris_state.c:2551-2568).
        const IGU32 linearRound = (cmd.samplerFilter == IGGT_FILTER_LINEAR) ? (0x3Fu << 13) : 0u;
        const IGU32 sampler[4] = {
            (2u << 27) | (cmd.samplerFilter << 17) | (cmd.samplerFilter << 14),
            0u,
            0u,
            linearRound | (cmd.samplerAddrMode << 6) | (cmd.samplerAddrMode << 3) | cmd.samplerAddrMode,
        };
        igGtRcsTriangleCopyRecord(bytes + IG_GTRT_DYNAMIC_VA, IG_GTR3D_SAMPLER_BASE_OFFSET + d * 32u, sampler);
    }

    // Shader binaries in private kernel page.
    igGtRcsTriangleCopyRecord(bytes + IG_GTRT_KERNEL_VA, IG_GTR3D_MVP_VS_OFFSET, IG_GTR3D_MVP_VS);
    igGtRcsTriangleCopyRecord(bytes + IG_GTRT_KERNEL_VA, IG_GTR3D_RGB_PS_OFFSET, IG_GTRT_RGB_PS);
    igGtRcsTriangleCopyRecord(bytes + IG_GTRT_KERNEL_VA, IG_GTR3D_TEX_PS_OFFSET, IG_GTR3D_TEX_PS);
    igGtRcsTriangleCopyRecord(bytes + IG_GTRT_KERNEL_VA, IG_GTR3D_LIT_TEX_PS_OFFSET, IG_GTR3D_LIT_TEX_PS);
    return true;
}

static inline bool igGtRcsRenderPassReadback(const volatile IGU32 *targetPage, IGU32 pageDwords,
                                             IGU32 width, IGU32 height,
                                             IgGtRenderPassResponse *out,
                                             IGU32 *outPaddingMismatches)
{
    if (outPaddingMismatches) *outPaddingMismatches = 0u;
    if (!targetPage || pageDwords < IG_GTRT_TARGET_DWORDS || !out ||
        width == 0u || width > IGGT_RENDER_MAX_WIDTH ||
        height == 0u || height > IGGT_RENDER_MAX_HEIGHT ||
        width * height > IGGT_RENDER_MAX_PIXELS)
        return false;

    IGU32 padBad = 0u;
    for (IGU32 i = 0u; i < IG_GTRT_TARGET_DWORDS; ++i) {
        const IGU32 row = i / IG_GTRT_ROW_DWORDS;
        const IGU32 col = i % IG_GTRT_ROW_DWORDS;
        if (row >= height || col >= width) {
            if (targetPage[i] != IG_GTRT_PADDING) ++padBad;
        }
    }
    if (outPaddingMismatches) *outPaddingMismatches = padBad;
    if (padBad != 0u) return false;

    out->width = width;
    out->height = height;
    out->pitchBytes = width * 4u;
    out->bytes = width * height * 4u;
    for (IGU32 r = 0u; r < height; ++r)
        for (IGU32 c = 0u; c < width; ++c)
            out->pixels[r * width + c] = targetPage[r * IG_GTRT_ROW_DWORDS + c];
    for (IGU32 i = width * height; i < IGGT_RENDER_MAX_PIXELS; ++i) out->pixels[i] = 0u;
    return true;
}

#endif // IntelGtRcs3dRender_hpp
