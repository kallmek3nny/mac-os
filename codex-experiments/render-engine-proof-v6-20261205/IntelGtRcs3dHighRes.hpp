// SPDX-License-Identifier: MIT
// High-resolution (up to 256x256, 64-draw, 1024-vertex) Tiger Lake RCS 3D
// render-pass composer inside a single 2 MiB private PPGTT Page Table (Pt),
// plus exact Gen12 TileY D32_FLOAT swizzle math and BCS0 scanout-present BLT.
// 100% pure integer code (zero floating-point instructions for -mkernel safety).
#ifndef IntelGtRcs3dHighRes_hpp
#define IntelGtRcs3dHighRes_hpp

#include "IntelGtRcs3dHighResABI.h"
#include "IntelGtRcs3dRender.hpp"

// Fits inside ONE single Gen12 PPGTT Page Table (512 pages = 2 MiB, 0x00000..0x1FFFFF).
// Pages 0..31 (0x00000..0x1FFFF) preserve the proven 128 KiB base context layout.
static const IGU32 IG_GTHR_BASE_BYTES        = 32u * 4096u;  // 128 KiB (fPool: pages 0..31)
static const IGU32 IG_GTHR_EXTRA_PAGES       = 224u;         // Pages 32..255 (fHighResPool: 896 KiB)
static const IGU32 IG_GTHR_EXTRA_BYTES       = IG_GTHR_EXTRA_PAGES * 4096u;
static const IGU32 IG_GTHR_POOL_PAGES        = 256u; // 1 MiB (half of one 2 MiB PT)
static const IGU32 IG_GTHR_POOL_BYTES        = IG_GTHR_POOL_PAGES * 4096u;
static const IGU32 IG_GTHR_COLOR_VA          = 0x20000u; // Pages  32.. 95 (256 KiB): 256x256 BGRA8 linear
static const IGU32 IG_GTHR_DEPTH_VA          = 0x60000u; // Pages  96..159 (256 KiB): 256x256 D32_FLOAT TileY
static const IGU32 IG_GTHR_TEX_VA            = 0xA0000u; // Pages 160..223 (256 KiB): 256x256 BGRA8 linear tex
static const IGU32 IG_GTHR_VERTEX_VA         = 0xE0000u; // Pages 224..231 ( 32 KiB): 1024 x 32B vertices
static const IGU32 IG_GTHR_BATCH_VA          = 0xE8000u; // Pages 232..237 ( 24 KiB): 6144 dwords (64 draws)
static const IGU32 IG_GTHR_DYNAMIC_VA        = 0xEE000u; // Pages 238..241 ( 16 KiB): 64 draws dynamic state
static const IGU32 IG_GTHR_UNIFORM_VA        = 0xF2000u; // Pages 242..243 (  8 KiB): 64 draws x 64B MVPs

static const IGU32 IG_GTHR_MAX_DIM           = 256u;
static const IGU32 IG_GTHR_PITCH_BYTES       = 1024u; // 256 pixels x 4B (8 TileY tiles wide)
static const IGU32 IG_GTHR_MAX_VERTICES      = 1024u;
static const IGU32 IG_GTHR_MAX_DRAWS         = 64u;
static const IGU32 IG_GTHR_BATCH_MAX_DWORDS  = 6144u; // 6 pages = 24 KiB
static const IGU32 IG_GTHR_DYNAMIC_PAGES     = 4u;    // 4 pages = 16 KiB

// Dynamic state heap layout inside IG_GTHR_DYNAMIC_VA (16 KiB = 0x0000..0x3FFF, all aligned, disjoint):
//   0x0000..0x003F: COLOR_CALC_STATE (64B-aligned)
//   0x0040..0x007F: CPS_STATE        (32B-aligned)
//   0x0100..0x10FF: 64 x 64B BLEND_STATE       (64B-aligned, 4096 B)
//   0x1100..0x18FF: 64 x 32B SCISSOR_RECT      (32B-aligned, 2048 B)
//   0x1900..0x20FF: 64 x 32B SAMPLER_STATE     (32B-aligned, 2048 B)
//   0x2100..0x30FF: 64 x 64B SF_CLIP_VIEWPORT  (64B-aligned, 4096 B)
//   0x3100..0x38FF: 64 x 32B CC_VIEWPORT       (32B-aligned, 2048 B)
static const IGU32 IG_GTHR_COLOR_CALC_OFFSET   = 0x0000u;
static const IGU32 IG_GTHR_CPS_STATE_OFFSET    = 0x0040u;
static const IGU32 IG_GTHR_BLEND_BASE_OFFSET   = 0x0100u;
static const IGU32 IG_GTHR_SCISSOR_BASE_OFFSET = 0x1100u;
static const IGU32 IG_GTHR_SAMPLER_BASE_OFFSET = 0x1900u;
static const IGU32 IG_GTHR_SFCLIP_BASE_OFFSET  = 0x2100u;
static const IGU32 IG_GTHR_CCVP_BASE_OFFSET    = 0x3100u;

// Sub-pass 2 (direct RCS0 hardware-scaled present onto live eDP scanout) slots:
static const IGU32 IG_GTHR_PRESENT_RT_SURF_OFFSET   = 0x100u; // Inside IG_GTRT_SURFACE_VA (0x19000)
static const IGU32 IG_GTHR_PRESENT_TEX_SURF_OFFSET  = 0x140u;
static const IGU32 IG_GTHR_PRESENT_BTI_OFFSET       = 0x180u;
static const IGU32 IG_GTHR_PRESENT_BLEND_OFFSET     = 0x3900u; // Inside IG_GTHR_DYNAMIC_VA (0xEE000)
static const IGU32 IG_GTHR_PRESENT_SFCLIP_OFFSET    = 0x3940u;
static const IGU32 IG_GTHR_PRESENT_CCVP_OFFSET      = 0x3980u;
static const IGU32 IG_GTHR_PRESENT_SCISSOR_OFFSET   = 0x39A0u;
static const IGU32 IG_GTHR_PRESENT_SAMPLER_OFFSET   = 0x39C0u;
static const IGU32 IG_GTHR_PRESENT_MVP_OFFSET       = 0x1000u; // Inside IG_GTHR_UNIFORM_VA (0xF2000)
static const IGU32 IG_GTHR_PRESENT_QUAD_FIRST_VERT  = 1020u;   // Inside IG_GTHR_VERTEX_VA (0xE0000)

// Exact Intel Gen12 Legacy TileY (TILE_Y0) byte offset for a 32-bit (4 Bpp) pixel.
// Each 4 KiB TileY tile is 128 bytes wide x 32 rows tall, organized as 8 vertical
// 16-byte (OWord) columns x 32 rows (512 bytes per column).
// Requires pitchBytes to be a non-zero multiple of 128 bytes.
static inline IGU32 igGtGen12TileYOffset32(IGU32 x, IGU32 y, IGU32 pitchBytes)
{
    const IGU32 tilesPerRow = pitchBytes >> 7;
    const IGU32 byteX = x << 2;
    const IGU32 tileX = byteX >> 7;
    const IGU32 tileY = y >> 5;
    const IGU32 inTileX = byteX & 0x7Fu;
    const IGU32 inTileY = y & 0x1Fu;
    const IGU32 owordCol = inTileX >> 4;
    const IGU32 inOword = inTileX & 0x0Fu;
    return ((tileY * tilesPerRow + tileX) << 12) | (owordCol << 9) | (inTileY << 4) | inOword;
}

// Compute 32-row aligned TileY QPitch in 4-row units (Mesa isl_emit_depth_stencil.c:200).
static inline IGU32 igGtGen12DepthQPitch(IGU32 height)
{
    const IGU32 alignedRows = (height + 31u) & ~31u;
    return alignedRows >> 2;
}

struct IgGtHighResPassSpec {
    IGU32 width;          // 1..256
    IGU32 height;         // 1..256
    IGU32 loadAction;     // IGGT_LOAD_ACTION_CLEAR or IGGT_LOAD_ACTION_LOAD
    IGU32 clearColor;     // BGRA8
    IGU32 clearDepthBits; // IEEE-754 in [0, 1]
    IGU32 flags;          // IGGT_RENDER_FLAG_*
    IGU32 texWidth;       // 1..256 when TEX_ENABLE
    IGU32 texHeight;      // 1..256 when TEX_ENABLE
    IGU32 vertexCount;    // 3..1024
    IGU32 drawCount;      // 1..64
    const IgGtRenderDrawCmd *draws;
    const IgGtRenderVertex3DBits *vertices;
    const IGU32 *initialPixels; // width * height BGRA8 when loadAction == LOAD, else nullptr
    const IGU32 *texturePixels; // texWidth * texHeight BGRA8 when TEX_ENABLE, else nullptr
};

static inline bool igGtRcsHighResValidate(const IgGtHighResPassSpec *spec)
{
    if (!spec || !spec->draws || !spec->vertices) return false;
    if (spec->width == 0u || spec->width > IG_GTHR_MAX_DIM ||
        spec->height == 0u || spec->height > IG_GTHR_MAX_DIM)
        return false;
    if (spec->loadAction != IGGT_LOAD_ACTION_CLEAR && spec->loadAction != IGGT_LOAD_ACTION_LOAD)
        return false;
    const IGU32 allowedFlags = IGGT_RENDER_FLAG_RELEASE_AFTER | IGGT_RENDER_FLAG_DEPTH_ENABLE |
                               IGGT_RENDER_FLAG_TEX_ENABLE;
    if ((spec->flags & ~allowedFlags) != 0u) return false;
    const bool depthEnabled = (spec->flags & IGGT_RENDER_FLAG_DEPTH_ENABLE) != 0u;
    const bool texEnabled = (spec->flags & IGGT_RENDER_FLAG_TEX_ENABLE) != 0u;
    if (depthEnabled && !igGtRcsF32BitsInRange(spec->clearDepthBits, false, 0))
        return false;
    if (texEnabled) {
        if (spec->texWidth == 0u || spec->texWidth > IG_GTHR_MAX_DIM ||
            spec->texHeight == 0u || spec->texHeight > IG_GTHR_MAX_DIM)
            return false;
    } else if (spec->texWidth != 0u || spec->texHeight != 0u) {
        return false;
    }
    if (spec->vertexCount < 3u || spec->vertexCount > IG_GTHR_MAX_VERTICES ||
        spec->drawCount == 0u || spec->drawCount > IG_GTHR_MAX_DRAWS)
        return false;
    for (IGU32 i = 0u; i < spec->vertexCount; ++i) {
        const IgGtRenderVertex3DBits &v = spec->vertices[i];
        if (!igGtRcsF32BitsFinite(v.xBits) || !igGtRcsF32BitsFinite(v.yBits) ||
            !igGtRcsF32BitsFinite(v.zBits) || !igGtRcsF32BitsFinite(v.wBits) ||
            !igGtRcsF32BitsFinite(v.a0Bits) || !igGtRcsF32BitsFinite(v.a1Bits) ||
            !igGtRcsF32BitsFinite(v.a2Bits) || !igGtRcsF32BitsFinite(v.a3Bits))
            return false;
    }
    for (IGU32 d = 0u; d < spec->drawCount; ++d) {
        const IgGtRenderDrawCmd &cmd = spec->draws[d];
        if (cmd.reserved0 != 0u || cmd.reserved1 != 0u) return false;
        if (cmd.topology != IGGT_TOPO_TRILIST && cmd.topology != IGGT_TOPO_TRISTRIP) return false;
        if (cmd.vertexCount < 3u || cmd.vertexStart > spec->vertexCount ||
            cmd.vertexCount > spec->vertexCount - cmd.vertexStart)
            return false;
        if (cmd.topology == IGGT_TOPO_TRILIST && (cmd.vertexCount % 3u) != 0u) return false;
        if (cmd.psMode > IGGT_PS_MODE_LIT_TEXTURE_2D) return false;
        if ((cmd.psMode == IGGT_PS_MODE_TEXTURE_2D || cmd.psMode == IGGT_PS_MODE_LIT_TEXTURE_2D) &&
            !texEnabled)
            return false;
        if (cmd.cullMode != IGGT_CULL_NONE && cmd.cullMode != IGGT_CULL_FRONT &&
            cmd.cullMode != IGGT_CULL_BACK)
            return false;
        if (cmd.frontCCW > 1u || cmd.depthTestEnable > 1u || cmd.depthWriteEnable > 1u ||
            cmd.blendEnable > 1u || cmd.scissorEnable > 1u || cmd.customViewport > 1u ||
            cmd.fillMode > IGGT_FILL_WIREFRAME || cmd.colorWriteDisableMask > IGGT_WRITE_DISABLE_ALL ||
            cmd.depthClipDisable > 1u || cmd.depthBiasEnable > 1u)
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
            if (cmd.scissorMinX > cmd.scissorMaxX || cmd.scissorMaxX >= spec->width ||
                cmd.scissorMinY > cmd.scissorMaxY || cmd.scissorMaxY >= spec->height)
                return false;
        }
        if (cmd.customViewport) {
            if (cmd.vpWidth == 0u || cmd.vpHeight == 0u ||
                cmd.vpOriginX >= spec->width || cmd.vpWidth > spec->width - cmd.vpOriginX ||
                cmd.vpOriginY >= spec->height || cmd.vpHeight > spec->height - cmd.vpOriginY ||
                !igGtRcsF32BitsInRange(cmd.vpMinDepthBits, false, 0) ||
                !igGtRcsF32BitsInRange(cmd.vpMaxDepthBits, false, 0))
                return false;
        }
        if (cmd.samplerFilter > IGGT_FILTER_LINEAR || cmd.samplerAddrMode > IGGT_ADDR_CLAMP)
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
        for (IGU32 m = 0u; m < 16u; ++m)
            if (!igGtRcsF32BitsFinite(cmd.mvpBits[m])) return false;
    }
    return true;
}

static inline bool igGtRcsHighResComposeBatchSpan(IGU32 *outWords, IGU32 maxWords,
                                                  const IgGtHighResPassSpec *spec,
                                                  IGU32 sequence, IGU32 l3Allocation,
                                                  IGU32 *outCount)
{
    if (outCount) *outCount = 0u;
    if (!outWords || maxWords == 0u || !sequence || !igGtRcsTriangleL3Ready(l3Allocation) ||
        !igGtRcsHighResValidate(spec))
        return false;

    IgGtRcs3dRenderBatchWriter writer = {outWords, maxWords, 0u, false};
    IgGtRcs3dRenderBatchWriter *out = &writer;

    const bool depthEnabled = (spec->flags & IGGT_RENDER_FLAG_DEPTH_ENABLE) != 0u;
    const bool texEnabled = (spec->flags & IGGT_RENDER_FLAG_TEX_ENABLE) != 0u;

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

    const IGU32 csDebugMode2[] = {0x11000001u, 0x000020D8u, (1u << 20) | (1u << 4)};
    const IGU32 baseFlags = (IG_GTRT_UC_MOCS << 4) | 1u;
    const IGU32 onePage = (1u << 12) | 1u;
    const IGU32 dynSize = (IG_GTHR_DYNAMIC_PAGES << 12) | 1u; // 4 pages = 16 KiB
    const IGU32 stateBase[] = {
        0x61010014u, baseFlags, 0u, IG_GTRT_UC_MOCS << 16,
        IG_GTRT_SURFACE_VA | baseFlags, 0u, IG_GTHR_DYNAMIC_VA | baseFlags, 0u,
        baseFlags, 0u, IG_GTRT_KERNEL_VA | baseFlags, 0u,
        1u, dynSize, 1u, onePage,
        IG_GTRT_SURFACE_VA | baseFlags, 0u, 0u, baseFlags, 0u, 0u,
    };
    const IGU32 urbStart = (4u << 10) | (4u << 21);
    const IGU32 urb[] = {
        0x78580001u, urbStart, 64u | (64u << 16),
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
    const IGU32 pushAlloc[] = {
        0x79120000u, 8u, 0x79130000u, 0u, 0x79140000u, 0u,
        0x79150000u, 0u, 0x79160000u, 0u,
        0x786D1E00u, IG_GTRT_UC_MOCS,
    };
    const IGU32 drawingRect[] = {
        0x79000002u, 0u, ((spec->height - 1u) << 16) | (spec->width - 1u), 0u,
    };
    const IGU32 vertexBuffer[] = {
        0x78080003u,
        (1u << 25) | (IG_GTRT_UC_MOCS << 16) | (1u << 14) | sizeof(IgGtRenderVertex3DBits),
        IG_GTHR_VERTEX_VA, 0u,
        spec->vertexCount * static_cast<IGU32>(sizeof(IgGtRenderVertex3DBits)),
    };
    const IGU32 vertexElements[] = {
        0x78090003u,
        (1u << 25) | 0u,
        (1u << 28) | (1u << 24) | (1u << 20) | (1u << 16),
        (1u << 25) | 16u,
        (1u << 28) | (1u << 24) | (1u << 20) | (1u << 16),
    };
    const IGU32 compPacking[] = {0x78550003u, 0xFFu, 0u, 0u, 0u};
    const IGU32 vertexFetch[] = {
        0x780C0200u, 0u, 0x784A0000u, 0u, 0x78560001u, 0u, 0u,
        0x78490001u, 0u, 0u, 0x78490001u, 1u, 0u,
    };
    const IGU32 vertexShader[] = {
        0x78100007u, IG_GTR3D_MVP_VS_OFFSET, 0u, 0u, 0u, 0u,
        (2u << 20) | (1u << 11),
        (545u << 22) | (1u << 2) | 1u, 0u,
    };
    const IGU32 clipSfFixed[] = {
        0x78120002u, 1u << 18, (1u << 31) | (1u << 30) | (1u << 26), 0u,
        0x78130002u, 1u << 1, 1u << 29, 8u,
        0x780D0000u, 0u,
        0x78180000u, 1u,
        0x78520003u, 0u, 0u, 0u, 0u,
        0x781F0004u, (3u << 28) | (1u << 22) | (1u << 21) | (1u << 11) | (1u << 5),
        0u, 0u, 0xFFFFFFFFu, 0xFFFFFFFFu,
        0x78510009u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u,
        0x78140000u, 1u << 11,
    };
    const IGU32 depthBuffer[] = {
        0x78050006u,
        depthEnabled ? ((1u << 29) | (1u << 28) | (1u << 24) | (IG_GTHR_PITCH_BYTES - 1u))
                     : ((7u << 29) | (1u << 24)),
        depthEnabled ? IG_GTHR_DEPTH_VA : 0u,
        0u,
        depthEnabled ? (((spec->height - 1u) << 17) | ((spec->width - 1u) << 1)) : 0u,
        IG_GTRT_UC_MOCS,
        depthEnabled ? (15u << 26) : 0u,
        depthEnabled ? igGtGen12DepthQPitch(spec->height) : 0u,
    };
    const IGU32 staticDepthAux[] = {
        0x78060006u, 7u << 29, 0u, 0u, 0u, IG_GTRT_UC_MOCS, 0u, 0u,
        0x78070003u, IG_GTRT_UC_MOCS << 25, 0u, 0u, 0u,
        0x78040001u, 0u, 0u,
        0x78710002u, 0u, 0u, 0u,
        0x78220000u, IG_GTHR_CPS_STATE_OFFSET,
        0x780E0000u, IG_GTHR_COLOR_CALC_OFFSET | 1u,
        0x782A0000u, IG_GTR3D_BTI_OFFSET,
    };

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

    for (IGU32 d = 0u; d < spec->drawCount; ++d) {
        const IgGtRenderDrawCmd &cmd = spec->draws[d];
        if (d > 0u) {
            const IGU32 interDrawSync[] = {pc | hdc, stall | rtFlush | depthStall | depthFlush, 0u, 0u, 0u, 0u};
            out->append(interDrawSync);
        }
        const IGU32 pushMvp[] = {
            0x78150009u | (IG_GTRT_UC_MOCS << 8),
            0u, 2u << 16, 0u, 0u, 0u, 0u, 0u, 0u,
            IG_GTHR_UNIFORM_VA + d * 64u, 0u,
        };
        out->append(pushMvp);
        out->append(vertexShader);

        const IGU32 vpPtrs[] = {
            0x78210000u, IG_GTHR_SFCLIP_BASE_OFFSET + d * 64u,
            0x78230000u, IG_GTHR_CCVP_BASE_OFFSET + d * 32u,
            0x780F0000u, IG_GTHR_SCISSOR_BASE_OFFSET + d * 32u,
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

        const IGU32 dsDw1 = (cmd.depthCompareFunc << 5) | (cmd.depthTestEnable << 1) | cmd.depthWriteEnable;
        const IGU32 depthStencil[] = {0x784E0002u, dsDw1, 0u, 0u};
        out->append(depthStencil);

        const bool indepAlpha = cmd.blendEnable &&
            (cmd.srcAlphaFactor != cmd.srcColorFactor || cmd.dstAlphaFactor != cmd.dstColorFactor ||
             cmd.alphaBlendOp != cmd.colorBlendOp);
        const IGU32 psBlendDw1 = (1u << 30) |
            (cmd.blendEnable ? ((1u << 29) | (cmd.srcAlphaFactor << 24) |
                                (cmd.dstAlphaFactor << 19) | (cmd.srcColorFactor << 14) |
                                (cmd.dstColorFactor << 9) | (indepAlpha ? (1u << 7) : 0u)) : 0u);
        const IGU32 blendPkts[] = {
            0x78240000u, (IG_GTHR_BLEND_BASE_OFFSET + d * 64u) | 1u,
            0x784D0000u, psBlendDw1,
        };
        out->append(blendPkts);

        const bool useTex = cmd.psMode == IGGT_PS_MODE_TEXTURE_2D || cmd.psMode == IGGT_PS_MODE_LIT_TEXTURE_2D;
        if (useTex) {
            const IGU32 samplerPtr[] = {0x782F0000u, IG_GTHR_SAMPLER_BASE_OFFSET + d * 32u};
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

static inline bool igGtRcsHighResWriteImage(IGU32 *pool, IGU32 poolBytes,
                                            const IgGtHighResPassSpec *spec,
                                            IGU32 sequence, IGU32 l3Allocation)
{
    static_assert(IG_GTHR_UNIFORM_VA + IG_GTHR_MAX_DRAWS * 64u <= IG_GTHR_POOL_BYTES,
                  "1 MiB high-res pool layout must fit inside IG_GTHR_POOL_BYTES");
    static_assert(IG_GTHR_CCVP_BASE_OFFSET + IG_GTHR_MAX_DRAWS * 32u <= IG_GTHR_DYNAMIC_PAGES * 4096u,
                  "64-draw dynamic state heap must fit inside 4 dynamic pages");
    if (!pool || poolBytes < IG_GTHR_POOL_BYTES || !sequence ||
        !igGtRcsTriangleL3Ready(l3Allocation) || !igGtRcsHighResValidate(spec))
        return false;
    if (spec->loadAction == IGGT_LOAD_ACTION_LOAD && !spec->initialPixels) return false;
    const bool texEnabled = (spec->flags & IGGT_RENDER_FLAG_TEX_ENABLE) != 0u;
    if (texEnabled && !spec->texturePixels) return false;

    // Zero owned metadata/batch/state/uniform/kernel regions (leaves pages 0..16 context/ring untouched).
    auto zeroRange = [&](IGU32 startVa, IGU32 bytes) {
        IGU32 *dst = pool + startVa / sizeof(IGU32);
        const IGU32 dwords = bytes / sizeof(IGU32);
        for (IGU32 i = 0u; i < dwords; ++i) dst[i] = 0u;
    };
    zeroRange(IG_GTRT_FENCE_VA, 4096u);
    zeroRange(IG_GTRT_SURFACE_VA, 4096u);
    zeroRange(IG_GTRT_KERNEL_VA, 4096u);
    zeroRange(IG_GTHR_VERTEX_VA, 32768u);
    zeroRange(IG_GTHR_BATCH_VA, IG_GTHR_BATCH_MAX_DWORDS * 4u);
    zeroRange(IG_GTHR_DYNAMIC_VA, IG_GTHR_DYNAMIC_PAGES * 4096u);
    zeroRange(IG_GTHR_UNIFORM_VA, 8192u);

    // Stream 64-draw batch directly into 24 KiB PPGTT batch pages (zero kernel stack buffer).
    IGU32 batchWords = 0u;
    if (!igGtRcsHighResComposeBatchSpan(pool + IG_GTHR_BATCH_VA / sizeof(IGU32),
                                        IG_GTHR_BATCH_MAX_DWORDS, spec, sequence, l3Allocation,
                                        &batchWords) || batchWords == 0u)
        return false;

    // Initialize 256x256 linear BGRA8 color target (with sentinel padding outside width x height).
    IGU32 *color = pool + IG_GTHR_COLOR_VA / sizeof(IGU32);
    const IGU32 rowDwords = IG_GTHR_PITCH_BYTES / sizeof(IGU32);
    for (IGU32 r = 0u; r < IG_GTHR_MAX_DIM; ++r) {
        for (IGU32 c = 0u; c < rowDwords; ++c) {
            if (r < spec->height && c < spec->width) {
                color[r * rowDwords + c] = (spec->loadAction == IGGT_LOAD_ACTION_LOAD)
                    ? spec->initialPixels[r * spec->width + c]
                    : spec->clearColor;
            } else {
                color[r * rowDwords + c] = IG_GTRT_PADDING;
            }
        }
    }

    // Initialize 256x256 TileY D32_FLOAT depth buffer (constant fill is TileY-invariant).
    if ((spec->flags & IGGT_RENDER_FLAG_DEPTH_ENABLE) != 0u) {
        IGU32 *depth = pool + IG_GTHR_DEPTH_VA / sizeof(IGU32);
        const IGU32 depthDwords = (IG_GTHR_MAX_DIM * IG_GTHR_PITCH_BYTES) / sizeof(IGU32);
        for (IGU32 i = 0u; i < depthDwords; ++i) depth[i] = spec->clearDepthBits;
    }

    // Populate optional 256x256 linear 2D BGRA8 sampled texture (1024-byte pitch).
    if (texEnabled) {
        zeroRange(IG_GTHR_TEX_VA, IG_GTHR_MAX_DIM * IG_GTHR_PITCH_BYTES);
        IGU32 *tex = pool + IG_GTHR_TEX_VA / sizeof(IGU32);
        for (IGU32 r = 0u; r < spec->texHeight; ++r)
            for (IGU32 c = 0u; c < spec->texWidth; ++c)
                tex[r * rowDwords + c] = spec->texturePixels[r * spec->texWidth + c];
    }

    // Copy vertices (up to 1024 x 32B = 32 KiB).
    auto *bytes = reinterpret_cast<unsigned char *>(pool);
    const IGU32 vertBytes = spec->vertexCount * static_cast<IGU32>(sizeof(IgGtRenderVertex3DBits));
    const auto *vertSrc = reinterpret_cast<const unsigned char *>(spec->vertices);
    for (IGU32 i = 0u; i < vertBytes; ++i) bytes[IG_GTHR_VERTEX_VA + i] = vertSrc[i];

    // Surface states (BTI 0 = RT0, optional BTI 1 = TEX0; TGL PRM EnableUnormPathInColorPipe = 1).
    const IGU32 bgra8Unorm = 192u;
    const IGU32 rtSurface[16] = {
        (1u << 29) | (bgra8Unorm << 18) | (1u << 16) | (1u << 14) | 0x3Fu,
        (1u << 31) | (IG_GTRT_UC_MOCS << 24),
        ((spec->height - 1u) << 16) | (spec->width - 1u),
        IG_GTHR_PITCH_BYTES - 1u,
        0u, 1u << 8, 0u,
        (4u << 25) | (5u << 22) | (6u << 19) | (7u << 16),
        IG_GTHR_COLOR_VA, 0u,
    };
    igGtRcsTriangleCopyRecord(bytes + IG_GTRT_SURFACE_VA, IG_GTR3D_RT0_SURF_OFFSET, rtSurface);
    if (texEnabled) {
        const IGU32 texSurface[16] = {
            (1u << 29) | (bgra8Unorm << 18) | (1u << 16) | (1u << 14) | 0x3Fu,
            (1u << 31) | (IG_GTRT_UC_MOCS << 24),
            ((spec->texHeight - 1u) << 16) | (spec->texWidth - 1u),
            IG_GTHR_PITCH_BYTES - 1u,
            0u, 1u << 8, 0u,
            (4u << 25) | (5u << 22) | (6u << 19) | (7u << 16),
            IG_GTHR_TEX_VA, 0u,
        };
        igGtRcsTriangleCopyRecord(bytes + IG_GTRT_SURFACE_VA, IG_GTR3D_TEX0_SURF_OFFSET, texSurface);
    }
    const IGU32 bti[2] = {IG_GTR3D_RT0_SURF_OFFSET, texEnabled ? IG_GTR3D_TEX0_SURF_OFFSET : 0u};
    igGtRcsTriangleCopyRecord(bytes + IG_GTRT_SURFACE_VA, IG_GTR3D_BTI_OFFSET, bti);

    // Per-draw dynamic state & uniform MVP matrices (up to 64 draws).
    for (IGU32 d = 0u; d < spec->drawCount; ++d) {
        const IgGtRenderDrawCmd &cmd = spec->draws[d];
        igGtRcsTriangleCopyRecord(bytes + IG_GTHR_UNIFORM_VA, d * 64u, cmd.mvpBits);

        const IGU32 vpOx = cmd.customViewport ? cmd.vpOriginX : 0u;
        const IGU32 vpOy = cmd.customViewport ? cmd.vpOriginY : 0u;
        const IGU32 vpW = cmd.customViewport ? cmd.vpWidth : spec->width;
        const IGU32 vpH = cmd.customViewport ? cmd.vpHeight : spec->height;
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
        igGtRcsTriangleCopyRecord(bytes + IG_GTHR_DYNAMIC_VA, IG_GTHR_SFCLIP_BASE_OFFSET + d * 64u, sfClipVp);

        const IGU32 ccVp[2] = {
            cmd.customViewport ? cmd.vpMinDepthBits : 0u,
            cmd.customViewport ? cmd.vpMaxDepthBits : 0x3F800000u,
        };
        igGtRcsTriangleCopyRecord(bytes + IG_GTHR_DYNAMIC_VA, IG_GTHR_CCVP_BASE_OFFSET + d * 32u, ccVp);

        const IGU32 scMinX = cmd.scissorEnable ? cmd.scissorMinX : 0u;
        const IGU32 scMinY = cmd.scissorEnable ? cmd.scissorMinY : 0u;
        const IGU32 scMaxX = cmd.scissorEnable ? cmd.scissorMaxX : (spec->width - 1u);
        const IGU32 scMaxY = cmd.scissorEnable ? cmd.scissorMaxY : (spec->height - 1u);
        const IGU32 scissor[2] = {(scMinY << 16) | scMinX, (scMaxY << 16) | scMaxX};
        igGtRcsTriangleCopyRecord(bytes + IG_GTHR_DYNAMIC_VA, IG_GTHR_SCISSOR_BASE_OFFSET + d * 32u, scissor);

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
        igGtRcsTriangleCopyRecord(bytes + IG_GTHR_DYNAMIC_VA, IG_GTHR_BLEND_BASE_OFFSET + d * 64u, blendState);

        const IGU32 linearRound = (cmd.samplerFilter == IGGT_FILTER_LINEAR) ? (0x3Fu << 13) : 0u;
        const IGU32 sampler[4] = {
            (2u << 27) | (cmd.samplerFilter << 17) | (cmd.samplerFilter << 14),
            0u, 0u,
            linearRound | (cmd.samplerAddrMode << 6) | (cmd.samplerAddrMode << 3) | cmd.samplerAddrMode,
        };
        igGtRcsTriangleCopyRecord(bytes + IG_GTHR_DYNAMIC_VA, IG_GTHR_SAMPLER_BASE_OFFSET + d * 32u, sampler);
    }

    // All 4 verified Tiger Lake 12p1 shader binaries.
    igGtRcsTriangleCopyRecord(bytes + IG_GTRT_KERNEL_VA, IG_GTR3D_MVP_VS_OFFSET, IG_GTR3D_MVP_VS);
    igGtRcsTriangleCopyRecord(bytes + IG_GTRT_KERNEL_VA, IG_GTR3D_RGB_PS_OFFSET, IG_GTRT_RGB_PS);
    igGtRcsTriangleCopyRecord(bytes + IG_GTRT_KERNEL_VA, IG_GTR3D_TEX_PS_OFFSET, IG_GTR3D_TEX_PS);
    igGtRcsTriangleCopyRecord(bytes + IG_GTRT_KERNEL_VA, IG_GTR3D_LIT_TEX_PS_OFFSET, IG_GTR3D_LIT_TEX_PS);
    return true;
}

// De-swizzle a Gen12 TileY D32_FLOAT depth buffer back to tightly-packed linear binary32 bits.
static inline bool igGtRcsHighResReadbackDepthTileY(const volatile IGU32 *depthTiles, IGU32 depthDwords,
                                                    IGU32 width, IGU32 height,
                                                    IGU32 *outLinearDepth, IGU32 outDwords)
{
    if (!depthTiles || !outLinearDepth || width == 0u || width > IG_GTHR_MAX_DIM ||
        height == 0u || height > IG_GTHR_MAX_DIM ||
        depthDwords < (IG_GTHR_MAX_DIM * IG_GTHR_PITCH_BYTES) / sizeof(IGU32) ||
        outDwords < width * height)
        return false;
    for (IGU32 y = 0u; y < height; ++y) {
        for (IGU32 x = 0u; x < width; ++x) {
            const IGU32 tileDword = igGtGen12TileYOffset32(x, y, IG_GTHR_PITCH_BYTES) >> 2;
            outLinearDepth[y * width + x] = depthTiles[tileDword];
        }
    }
    return true;
}

// Compose one Gen12 BCS0 XY_SRC_COPY_BLT (10 dwords) presenting the GPU-rendered
// BGRA8 3D framebuffer (linear, IG_GTHR_PITCH_BYTES) onto a validated rectangle of
// the inherited eDP scanout surface (zero CPU copy, pure GPU RCS->BCS present!).
static inline bool igGtRcsHighResComposePresentBlt(IGU32 outDwords[10],
                                                   IGU64 srcAddr, IGU32 srcPitchBytes,
                                                   IGU64 dstAddr, IGU32 dstPitchBytes,
                                                   IGU32 dstX, IGU32 dstY,
                                                   IGU32 width, IGU32 height,
                                                   IGU32 scanoutW, IGU32 scanoutH)
{
    if (!outDwords || !srcAddr || !dstAddr || width == 0u || height == 0u ||
        width > IG_GTHR_MAX_DIM || height > IG_GTHR_MAX_DIM ||
        dstX >= scanoutW || width > scanoutW - dstX ||
        dstY >= scanoutH || height > scanoutH - dstY ||
        srcPitchBytes < width * 4u || dstPitchBytes < scanoutW * 4u ||
        (srcPitchBytes & 3u) != 0u || (dstPitchBytes & 3u) != 0u ||
        srcPitchBytes > 0x7FFFu || dstPitchBytes > 0x7FFFu)
        return false;

    // Gen12 XY_SRC_COPY_BLT (client 0x2, opcode 0x53, 32-bit RGB+Alpha write, length = 8 -> 10 dwords)
    outDwords[0] = (2u << 29) | (0x53u << 22) | (3u << 20) | 8u;
    outDwords[1] = (3u << 24) | (0xCCu << 16) | dstPitchBytes; // 32bpp, SRCCOPY ROP 0xCC
    outDwords[2] = (dstY << 16) | dstX;                        // Dst X1, Y1
    outDwords[3] = ((dstY + height) << 16) | (dstX + width);   // Dst X2, Y2 (exclusive)
    outDwords[4] = static_cast<IGU32>(dstAddr);
    outDwords[5] = static_cast<IGU32>(dstAddr >> 32);
    outDwords[6] = 0u;                                         // Src X1=0, Y1=0
    outDwords[7] = srcPitchBytes;
    outDwords[8] = static_cast<IGU32>(srcAddr);
    outDwords[9] = static_cast<IGU32>(srcAddr >> 32);
    return true;
}

struct IgGtRcsScanoutPresentSpec {
    IGU64 dstGpuAddr;    // 64-byte aligned private-PPGTT address of screen pixel (presentX, presentY)
    IGU32 dstPitchBytes; // scanout strideBytes (e.g. 7680 for 1920x1080 BGRA8), multiple of 64
    IGU32 dstWidth;      // 1..1024
    IGU32 dstHeight;     // 1..1024
    bool linearFilter;
};

static inline bool igGtRcsHighResValidateRequest(const IgGtHighResPassRequest *req,
                                                 bool textureAlreadyUploaded)
{
    if (!req || req->reserved0 != 0u || req->reserved1 != 0u) return false;
    if (req->width == 0u || req->width > IGGT_HIGHRES_MAX_DIM ||
        req->height == 0u || req->height > IGGT_HIGHRES_MAX_DIM)
        return false;
    if (req->loadAction != IGGT_LOAD_ACTION_CLEAR && req->loadAction != IGGT_LOAD_ACTION_LOAD)
        return false;
    const IGU32 allowedFlags = IGGT_RENDER_FLAG_RELEASE_AFTER | IGGT_RENDER_FLAG_DEPTH_ENABLE |
                               IGGT_RENDER_FLAG_TEX_ENABLE | IGGT_HIGHRES_FLAG_PRESENT_SCANOUT |
                               IGGT_HIGHRES_FLAG_PRESENT_LINEAR | IGGT_HIGHRES_FLAG_KEEP_TEXTURE;
    if ((req->flags & ~allowedFlags) != 0u) return false;
    const bool depthEnabled = (req->flags & IGGT_RENDER_FLAG_DEPTH_ENABLE) != 0u;
    const bool texEnabled = (req->flags & IGGT_RENDER_FLAG_TEX_ENABLE) != 0u;
    const bool keepTex = (req->flags & IGGT_HIGHRES_FLAG_KEEP_TEXTURE) != 0u;
    if (keepTex && (!texEnabled || !textureAlreadyUploaded)) return false;
    if (depthEnabled && !igGtRcsF32BitsInRange(req->clearDepthBits, false, 0)) return false;
    if (texEnabled) {
        if (req->texWidth == 0u || req->texWidth > IGGT_HIGHRES_MAX_TEX_DIM ||
            req->texHeight == 0u || req->texHeight > IGGT_HIGHRES_MAX_TEX_DIM)
            return false;
    } else if (req->texWidth != 0u || req->texHeight != 0u) {
        return false;
    }
    if ((req->flags & IGGT_HIGHRES_FLAG_PRESENT_SCANOUT) != 0u) {
        if ((req->presentX & 15u) != 0u || req->presentWidth == 0u || req->presentWidth > 1024u ||
            req->presentHeight == 0u || req->presentHeight > 1024u)
            return false;
    }
    if (req->vertexCount < 3u || req->vertexCount > IGGT_HIGHRES_MAX_VERTICES ||
        req->drawCount == 0u || req->drawCount > IGGT_HIGHRES_MAX_DRAWS)
        return false;

    IgGtHighResPassSpec spec = {};
    spec.width = req->width;
    spec.height = req->height;
    spec.loadAction = req->loadAction;
    spec.clearColor = req->clearColor;
    spec.clearDepthBits = req->clearDepthBits;
    spec.flags = req->flags & (IGGT_RENDER_FLAG_RELEASE_AFTER | IGGT_RENDER_FLAG_DEPTH_ENABLE |
                               IGGT_RENDER_FLAG_TEX_ENABLE);
    spec.texWidth = req->texWidth;
    spec.texHeight = req->texHeight;
    spec.vertexCount = req->vertexCount;
    spec.drawCount = req->drawCount;
    spec.draws = req->draws;
    spec.vertices = req->vertices;
    return igGtRcsHighResValidate(&spec);
}

// Split-pool session image writer (basePool = 128 KiB fPool @ 0x00000,
// highResPool = 896 KiB fHighResPool @ 0x20000) with optional Sub-pass 2
// direct RCS0 hardware-scaled presentation onto the live Stage 4 eDP scanout!
static inline bool igGtRcsHighResWriteSessionImage(IGU32 *basePool, IGU32 baseBytes,
                                                   IGU32 *highResPool, IGU32 highResBytes,
                                                   const IgGtHighResPassRequest *req,
                                                   const IgGtRcsScanoutPresentSpec *present,
                                                   IGU32 sequence, IGU32 l3Allocation,
                                                   bool textureAlreadyUploaded)
{
    if (!basePool || baseBytes < IG_GTHR_BASE_BYTES ||
        !highResPool || highResBytes < IG_GTHR_EXTRA_BYTES ||
        !sequence || !igGtRcsTriangleL3Ready(l3Allocation) ||
        !igGtRcsHighResValidateRequest(req, textureAlreadyUploaded))
        return false;
    const bool doPresent = (req->flags & IGGT_HIGHRES_FLAG_PRESENT_SCANOUT) != 0u;
    if (doPresent) {
        if (!present || !present->dstGpuAddr || (present->dstGpuAddr & 63ull) != 0ull ||
            present->dstPitchBytes < present->dstWidth * 4u || (present->dstPitchBytes & 63u) != 0u ||
            present->dstWidth == 0u || present->dstWidth > 1024u ||
            present->dstHeight == 0u || present->dstHeight > 1024u)
            return false;
    }

    auto *baseBytesPtr = reinterpret_cast<unsigned char *>(basePool);
    auto *hiBytesPtr = reinterpret_cast<unsigned char *>(highResPool);
    auto hiDwords = [&](IGU32 va) -> IGU32 * { return highResPool + (va - IG_GTHR_COLOR_VA) / sizeof(IGU32); };
    auto hiPtr = [&](IGU32 va) -> unsigned char * { return hiBytesPtr + (va - IG_GTHR_COLOR_VA); };
    auto zeroDw = [](IGU32 *p, IGU32 dwords) { for (IGU32 i = 0u; i < dwords; ++i) p[i] = 0u; };

    zeroDw(basePool + IG_GTRT_FENCE_VA / 4u, 1024u);
    zeroDw(basePool + IG_GTRT_SURFACE_VA / 4u, 1024u);
    zeroDw(basePool + IG_GTRT_KERNEL_VA / 4u, 1024u);
    zeroDw(hiDwords(IG_GTHR_BATCH_VA), IG_GTHR_BATCH_MAX_DWORDS);
    zeroDw(hiDwords(IG_GTHR_DYNAMIC_VA), IG_GTHR_DYNAMIC_PAGES * 1024u);
    zeroDw(hiDwords(IG_GTHR_UNIFORM_VA), 2048u);

    // Build batch (Sub-pass 1: 256x256 3D render; optional Sub-pass 2: direct RCS0 live scanout blit).
    IgGtHighResPassSpec spec = {};
    spec.width = req->width; spec.height = req->height;
    spec.loadAction = req->loadAction; spec.clearColor = req->clearColor;
    spec.clearDepthBits = req->clearDepthBits;
    spec.flags = req->flags & (IGGT_RENDER_FLAG_RELEASE_AFTER | IGGT_RENDER_FLAG_DEPTH_ENABLE |
                               IGGT_RENDER_FLAG_TEX_ENABLE);
    spec.texWidth = req->texWidth; spec.texHeight = req->texHeight;
    spec.vertexCount = req->vertexCount; spec.drawCount = req->drawCount;
    spec.draws = req->draws; spec.vertices = req->vertices;

    IGU32 *batchDst = hiDwords(IG_GTHR_BATCH_VA);
    IGU32 batchWords = 0u;
    if (!igGtRcsHighResComposeBatchSpan(batchDst, IG_GTHR_BATCH_MAX_DWORDS, &spec,
                                        sequence, l3Allocation, &batchWords) || batchWords < 8u)
        return false;

    if (doPresent) {
        // Expand vertex buffer bound to 1024 vertices so verts 1020..1023 (present quad) are in bounds.
        for (IGU32 i = 0u; i + 5u <= batchWords; ++i) {
            if (batchDst[i] == 0x78080003u && batchDst[i + 2u] == IG_GTHR_VERTEX_VA) {
                batchDst[i + 4u] = IG_GTHR_MAX_VERTICES * static_cast<IGU32>(sizeof(IgGtRenderVertex3DBits));
                break;
            }
        }
        // Replace final flush+BB_END (last 7 dwords) with inter-pass flush + Sub-pass 2 + final flush+BB_END!
        IgGtRcs3dRenderBatchWriter w = {batchDst, IG_GTHR_BATCH_MAX_DWORDS, batchWords - 7u, false};
        const IGU32 pc = IG_GTR3D_PIPE_CONTROL_HEADER_I915_0x7A000004;
        const IGU32 stall = IG_GTR3D_PIPE_CONTROL_CS_STALL_I915_0x00100000;
        const IGU32 hdc = IG_GTR3D_PIPE_CONTROL_HDC_FLUSH_I915_0x00000200;
        const IGU32 rtFlush = 1u << 12;
        const IGU32 dcFlush = 1u << 5;
        const IGU32 depthStall = 1u << 13;
        const IGU32 depthFlush = 1u;
        const IGU32 readCaches = (1u << 11) | (1u << 10) | (1u << 4) | (1u << 3) | (1u << 2);
        const IGU32 syncSubpass[] = {
            pc | hdc, stall | rtFlush | dcFlush | depthStall | depthFlush, 0u, 0u, 0u, 0u,
            pc | (1u << 10), readCaches, 0u, 0u, 0u, 0u,
        };
        const IGU32 nullDepth[] = {
            0x78050006u, (7u << 29) | (1u << 24), 0u, 0u, 0u, IG_GTRT_UC_MOCS, 0u, 0u,
            0x784E0002u, 0u, 0u, 0u,
        };
        const IGU32 presentDrawRect[] = {
            0x79000002u, 0u, ((present->dstHeight - 1u) << 16) | (present->dstWidth - 1u), 0u,
        };
        const IGU32 presentBti[] = {0x782A0000u, IG_GTHR_PRESENT_BTI_OFFSET};
        const IGU32 presentMvp[] = {
            0x78150009u | (IG_GTRT_UC_MOCS << 8),
            0u, 2u << 16, 0u, 0u, 0u, 0u, 0u, 0u,
            IG_GTHR_UNIFORM_VA + IG_GTHR_PRESENT_MVP_OFFSET, 0u,
        };
        const IGU32 presentVs[] = {
            0x78100007u, IG_GTR3D_MVP_VS_OFFSET, 0u, 0u, 0u, 0u,
            (2u << 20) | (1u << 11), (545u << 22) | (1u << 2) | 1u, 0u,
        };
        const IGU32 presentState[] = {
            0x78210000u, IG_GTHR_PRESENT_SFCLIP_OFFSET,
            0x78230000u, IG_GTHR_PRESENT_CCVP_OFFSET,
            0x780F0000u, IG_GTHR_PRESENT_SCISSOR_OFFSET,
            0x78500003u, (1u << 26) | (IGGT_CULL_NONE << 16) | 1u, 0u, 0u, 0u,
            0x78240000u, IG_GTHR_PRESENT_BLEND_OFFSET | 1u,
            0x784D0000u, 1u << 30,
            0x782F0000u, IG_GTHR_PRESENT_SAMPLER_OFFSET,
            0x7820000Au, IG_GTR3D_TEX_PS_OFFSET, 0u, (1u << 30) | (1u << 27) | (2u << 18),
            0u, 0u, (63u << 23) | 1u, 4u << 16, 0u, 0u, 0u, 0u,
            0x784F0000u, (1u << 31) | (1u << 8),
            0x784B0000u, IGGT_TOPO_TRISTRIP,
            0x7B000005u, IGGT_TOPO_TRISTRIP, 4u, IG_GTHR_PRESENT_QUAD_FIRST_VERT, 1u, 0u, 0u,
        };
        const IGU32 finalFlush[] = {
            pc | hdc, (1u << 28) | (1u << 30) | stall | (1u << 14) | depthStall | rtFlush | (1u << 7) | dcFlush | depthFlush,
            IG_GTRT_FENCE_VA + IG_GTRT_FLUSH_MARKER, 0u, sequence, 0u,
            IG_GT_MI_OPCODE_BB_END_I915_0x0A << 23,
        };
        w.append(syncSubpass);
        w.append(nullDepth);
        w.append(presentDrawRect);
        w.append(presentBti);
        w.append(presentMvp);
        w.append(presentVs);
        w.append(presentState);
        w.append(finalFlush);
        if (w.overflowed) return false;
    }

    // Initialize color target (CLEAR fills rect + padding; LOAD preserves prior GPU color target inside rect).
    IGU32 *color = hiDwords(IG_GTHR_COLOR_VA);
    const IGU32 rowDwords = IG_GTHR_PITCH_BYTES / sizeof(IGU32);
    for (IGU32 r = 0u; r < IG_GTHR_MAX_DIM; ++r) {
        for (IGU32 c = 0u; c < rowDwords; ++c) {
            if (r < req->height && c < req->width) {
                if (req->loadAction == IGGT_LOAD_ACTION_CLEAR)
                    color[r * rowDwords + c] = req->clearColor;
            } else {
                color[r * rowDwords + c] = IG_GTRT_PADDING;
            }
        }
    }

    // Clear 256x256 TileY depth buffer.
    if ((req->flags & IGGT_RENDER_FLAG_DEPTH_ENABLE) != 0u) {
        IGU32 *depth = hiDwords(IG_GTHR_DEPTH_VA);
        const IGU32 depthDwords = (IG_GTHR_MAX_DIM * IG_GTHR_PITCH_BYTES) / sizeof(IGU32);
        for (IGU32 i = 0u; i < depthDwords; ++i) depth[i] = req->clearDepthBits;
    }

    // Upload 2D texture unless KEEP_TEXTURE reuses prior GPU texture.
    const bool texEnabled = (req->flags & IGGT_RENDER_FLAG_TEX_ENABLE) != 0u;
    const bool keepTex = (req->flags & IGGT_HIGHRES_FLAG_KEEP_TEXTURE) != 0u;
    if (texEnabled && !keepTex) {
        IGU32 *tex = hiDwords(IG_GTHR_TEX_VA);
        for (IGU32 r = 0u; r < req->texHeight; ++r)
            for (IGU32 c = 0u; c < req->texWidth; ++c)
                tex[r * rowDwords + c] = req->texturePixels[r * req->texWidth + c];
    }

    // Upload mesh vertices.
    const IGU32 vertBytes = req->vertexCount * static_cast<IGU32>(sizeof(IgGtRenderVertex3DBits));
    const auto *vertSrc = reinterpret_cast<const unsigned char *>(req->vertices);
    unsigned char *vertDst = hiPtr(IG_GTHR_VERTEX_VA);
    for (IGU32 i = 0u; i < vertBytes; ++i) vertDst[i] = vertSrc[i];

    // Surface states (Sub-pass 1: RT0 + TEX0).
    const IGU32 bgra8Unorm = 192u;
    const IGU32 rtSurface[16] = {
        (1u << 29) | (bgra8Unorm << 18) | (1u << 16) | (1u << 14) | 0x3Fu,
        (1u << 31) | (IG_GTRT_UC_MOCS << 24),
        ((req->height - 1u) << 16) | (req->width - 1u),
        IG_GTHR_PITCH_BYTES - 1u,
        0u, 1u << 8, 0u,
        (4u << 25) | (5u << 22) | (6u << 19) | (7u << 16),
        IG_GTHR_COLOR_VA, 0u,
    };
    igGtRcsTriangleCopyRecord(baseBytesPtr + IG_GTRT_SURFACE_VA, IG_GTR3D_RT0_SURF_OFFSET, rtSurface);
    if (texEnabled) {
        const IGU32 texSurface[16] = {
            (1u << 29) | (bgra8Unorm << 18) | (1u << 16) | (1u << 14) | 0x3Fu,
            (1u << 31) | (IG_GTRT_UC_MOCS << 24),
            ((req->texHeight - 1u) << 16) | (req->texWidth - 1u),
            IG_GTHR_PITCH_BYTES - 1u,
            0u, 1u << 8, 0u,
            (4u << 25) | (5u << 22) | (6u << 19) | (7u << 16),
            IG_GTHR_TEX_VA, 0u,
        };
        igGtRcsTriangleCopyRecord(baseBytesPtr + IG_GTRT_SURFACE_VA, IG_GTR3D_TEX0_SURF_OFFSET, texSurface);
    }
    const IGU32 bti[2] = {IG_GTR3D_RT0_SURF_OFFSET, texEnabled ? IG_GTR3D_TEX0_SURF_OFFSET : 0u};
    igGtRcsTriangleCopyRecord(baseBytesPtr + IG_GTRT_SURFACE_VA, IG_GTR3D_BTI_OFFSET, bti);

    // Per-draw dynamic state & uniform MVP matrices.
    unsigned char *dynPtr = hiPtr(IG_GTHR_DYNAMIC_VA);
    unsigned char *uniPtr = hiPtr(IG_GTHR_UNIFORM_VA);
    for (IGU32 d = 0u; d < req->drawCount; ++d) {
        const IgGtRenderDrawCmd &cmd = req->draws[d];
        igGtRcsTriangleCopyRecord(uniPtr, d * 64u, cmd.mvpBits);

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
        igGtRcsTriangleCopyRecord(dynPtr, IG_GTHR_SFCLIP_BASE_OFFSET + d * 64u, sfClipVp);

        const IGU32 ccVp[2] = {
            cmd.customViewport ? cmd.vpMinDepthBits : 0u,
            cmd.customViewport ? cmd.vpMaxDepthBits : 0x3F800000u,
        };
        igGtRcsTriangleCopyRecord(dynPtr, IG_GTHR_CCVP_BASE_OFFSET + d * 32u, ccVp);

        const IGU32 scMinX = cmd.scissorEnable ? cmd.scissorMinX : 0u;
        const IGU32 scMinY = cmd.scissorEnable ? cmd.scissorMinY : 0u;
        const IGU32 scMaxX = cmd.scissorEnable ? cmd.scissorMaxX : (req->width - 1u);
        const IGU32 scMaxY = cmd.scissorEnable ? cmd.scissorMaxY : (req->height - 1u);
        const IGU32 scissor[2] = {(scMinY << 16) | scMinX, (scMaxY << 16) | scMaxX};
        igGtRcsTriangleCopyRecord(dynPtr, IG_GTHR_SCISSOR_BASE_OFFSET + d * 32u, scissor);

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
        igGtRcsTriangleCopyRecord(dynPtr, IG_GTHR_BLEND_BASE_OFFSET + d * 64u, blendState);

        const IGU32 linearRound = (cmd.samplerFilter == IGGT_FILTER_LINEAR) ? (0x3Fu << 13) : 0u;
        const IGU32 sampler[4] = {
            (2u << 27) | (cmd.samplerFilter << 17) | (cmd.samplerFilter << 14),
            0u, 0u,
            linearRound | (cmd.samplerAddrMode << 6) | (cmd.samplerAddrMode << 3) | cmd.samplerAddrMode,
        };
        igGtRcsTriangleCopyRecord(dynPtr, IG_GTHR_SAMPLER_BASE_OFFSET + d * 32u, sampler);
    }

    // Sub-pass 2 state: direct hardware-scaled blit from IG_GTHR_COLOR_VA -> live eDP scanout!
    if (doPresent) {
        const IGU32 presentRt[16] = {
            (1u << 29) | (bgra8Unorm << 18) | (1u << 16) | (1u << 14) | 0x3Fu,
            (1u << 31) | (IG_GTRT_UC_MOCS << 24),
            ((present->dstHeight - 1u) << 16) | (present->dstWidth - 1u),
            present->dstPitchBytes - 1u,
            0u, 1u << 8, 0u,
            (4u << 25) | (5u << 22) | (6u << 19) | (7u << 16),
            static_cast<IGU32>(present->dstGpuAddr),
            static_cast<IGU32>(present->dstGpuAddr >> 32),
        };
        const IGU32 presentTex[16] = {
            (1u << 29) | (bgra8Unorm << 18) | (1u << 16) | (1u << 14) | 0x3Fu,
            (1u << 31) | (IG_GTRT_UC_MOCS << 24),
            ((req->height - 1u) << 16) | (req->width - 1u),
            IG_GTHR_PITCH_BYTES - 1u,
            0u, 1u << 8, 0u,
            (4u << 25) | (5u << 22) | (6u << 19) | (7u << 16),
            IG_GTHR_COLOR_VA, 0u,
        };
        const IGU32 presentBtiRec[2] = {IG_GTHR_PRESENT_RT_SURF_OFFSET, IG_GTHR_PRESENT_TEX_SURF_OFFSET};
        igGtRcsTriangleCopyRecord(baseBytesPtr + IG_GTRT_SURFACE_VA, IG_GTHR_PRESENT_RT_SURF_OFFSET, presentRt);
        igGtRcsTriangleCopyRecord(baseBytesPtr + IG_GTRT_SURFACE_VA, IG_GTHR_PRESENT_TEX_SURF_OFFSET, presentTex);
        igGtRcsTriangleCopyRecord(baseBytesPtr + IG_GTRT_SURFACE_VA, IG_GTHR_PRESENT_BTI_OFFSET, presentBtiRec);

        const IGU32 pSfClip[16] = {
            igGtRcsSmallU32ToF32Bits(present->dstWidth, true, false),
            igGtRcsSmallU32ToF32Bits(present->dstHeight, true, true),
            0x3F800000u,
            igGtRcsViewportTranslateBits(0u, present->dstWidth),
            igGtRcsViewportTranslateBits(0u, present->dstHeight),
            0u,
            0u, 0u, 0xBF800000u, 0x3F800000u, 0xBF800000u, 0x3F800000u,
            0u, igGtRcsSmallU32ToF32Bits(present->dstWidth - 1u, false, false),
            0u, igGtRcsSmallU32ToF32Bits(present->dstHeight - 1u, false, false),
        };
        const IGU32 pCcVp[2] = {0u, 0x3F800000u};
        const IGU32 pScissor[2] = {0u, ((present->dstHeight - 1u) << 16) | (present->dstWidth - 1u)};
        const IGU32 pBlend[3] = {0u, 0u, (2u << 2) | (1u << 1) | 1u};
        const IGU32 pFilter = present->linearFilter ? IGGT_FILTER_LINEAR : IGGT_FILTER_NEAREST;
        const IGU32 pRound = present->linearFilter ? (0x3Fu << 13) : 0u;
        const IGU32 pSamp[4] = {
            (2u << 27) | (pFilter << 17) | (pFilter << 14), 0u, 0u,
            pRound | (IGGT_ADDR_CLAMP << 6) | (IGGT_ADDR_CLAMP << 3) | IGGT_ADDR_CLAMP,
        };
        igGtRcsTriangleCopyRecord(dynPtr, IG_GTHR_PRESENT_SFCLIP_OFFSET, pSfClip);
        igGtRcsTriangleCopyRecord(dynPtr, IG_GTHR_PRESENT_CCVP_OFFSET, pCcVp);
        igGtRcsTriangleCopyRecord(dynPtr, IG_GTHR_PRESENT_SCISSOR_OFFSET, pScissor);
        igGtRcsTriangleCopyRecord(dynPtr, IG_GTHR_PRESENT_BLEND_OFFSET, pBlend);
        igGtRcsTriangleCopyRecord(dynPtr, IG_GTHR_PRESENT_SAMPLER_OFFSET, pSamp);

        const IGU32 identMvp[16] = {
            0x3F800000u, 0u, 0u, 0u, 0u, 0x3F800000u, 0u, 0u,
            0u, 0u, 0x3F800000u, 0u, 0u, 0u, 0u, 0x3F800000u,
        };
        igGtRcsTriangleCopyRecord(uniPtr, IG_GTHR_PRESENT_MVP_OFFSET, identMvp);

        // Full-screen TRISTRIP quad at vertices 1020..1023 (NDC [-1..1] -> UV [0..1]).
        const IgGtRenderVertex3DBits quad[4] = {
            {0xBF800000u, 0xBF800000u, 0u, 0x3F800000u, 0u, 0x3F800000u, 0u, 0x3F800000u},
            {0x3F800000u, 0xBF800000u, 0u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0u, 0x3F800000u},
            {0xBF800000u, 0x3F800000u, 0u, 0x3F800000u, 0u, 0u, 0u, 0x3F800000u},
            {0x3F800000u, 0x3F800000u, 0u, 0x3F800000u, 0x3F800000u, 0u, 0u, 0x3F800000u},
        };
        igGtRcsTriangleCopyRecord(vertDst,
            IG_GTHR_PRESENT_QUAD_FIRST_VERT * static_cast<IGU32>(sizeof(IgGtRenderVertex3DBits)), quad);
    }

    // All 4 verified Tiger Lake 12p1 shader binaries.
    igGtRcsTriangleCopyRecord(baseBytesPtr + IG_GTRT_KERNEL_VA, IG_GTR3D_MVP_VS_OFFSET, IG_GTR3D_MVP_VS);
    igGtRcsTriangleCopyRecord(baseBytesPtr + IG_GTRT_KERNEL_VA, IG_GTR3D_RGB_PS_OFFSET, IG_GTRT_RGB_PS);
    igGtRcsTriangleCopyRecord(baseBytesPtr + IG_GTRT_KERNEL_VA, IG_GTR3D_TEX_PS_OFFSET, IG_GTR3D_TEX_PS);
    igGtRcsTriangleCopyRecord(baseBytesPtr + IG_GTRT_KERNEL_VA, IG_GTR3D_LIT_TEX_PS_OFFSET, IG_GTR3D_LIT_TEX_PS);
    return true;
}

static inline bool igGtRcsHighResReadbackColor(const volatile IGU32 *highResPool, IGU32 highResDwords,
                                               IGU32 width, IGU32 height,
                                               IgGtHighResPassResponse *out,
                                               IGU32 *outPaddingMismatches)
{
    if (outPaddingMismatches) *outPaddingMismatches = 0u;
    const IGU32 rowDwords = IG_GTHR_PITCH_BYTES / sizeof(IGU32);
    if (!highResPool || highResDwords < IG_GTHR_MAX_DIM * rowDwords ||
        width == 0u || width > IG_GTHR_MAX_DIM || height == 0u || height > IG_GTHR_MAX_DIM)
        return false;
    IGU32 padBad = 0u;
    for (IGU32 r = 0u; r < IG_GTHR_MAX_DIM; ++r) {
        for (IGU32 c = 0u; c < rowDwords; ++c) {
            if (r >= height || c >= width) {
                if (highResPool[r * rowDwords + c] != IG_GTRT_PADDING) ++padBad;
            }
        }
    }
    if (outPaddingMismatches) *outPaddingMismatches = padBad;
    if (padBad != 0u) return false;
    if (out) {
        out->width = width;
        out->height = height;
        out->pitchBytes = width * 4u;
        out->bytes = width * height * 4u;
        for (IGU32 r = 0u; r < height; ++r)
            for (IGU32 c = 0u; c < width; ++c)
                out->pixels[r * width + c] = highResPool[r * rowDwords + c];
        for (IGU32 i = width * height; i < IGGT_HIGHRES_MAX_PIXELS; ++i) out->pixels[i] = 0u;
    }
    return true;
}

#endif // IntelGtRcs3dHighRes_hpp
