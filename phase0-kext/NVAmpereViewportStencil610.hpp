// SPDX-License-Identifier: MIT
// GA107 Ampere 3D (AMPERE_B = 0xC797) Per-Viewport Clip Boxes & Depth Ranges
// (`[minZ, maxZ]` for up to 16 Metal Viewports) + Back-Face Stencil Reference
// / Masks, Stencil Clear Value, Lossless Stencil Compression & ZBC (`clc797.h`).
//
// All method byte offsets and bitfields verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/class/clc797.h
// using Clang `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - NVC797_SET_STENCIL_ZERO_BANDWIDTH_CLEAR        = 0x07b0 (slot disable mask 14:0)
//   - NVC797_SET_VIEWPORT_CLIP_HORIZONTAL(0..15)     = 0x0c00 + j*16 (x0 15:0, width 31:16)
//   - NVC797_SET_VIEWPORT_CLIP_VERTICAL(0..15)       = 0x0c04 + j*16 (y0 15:0, height 31:16)
//   - NVC797_SET_VIEWPORT_CLIP_MIN_Z(0..15)          = 0x0c08 + j*16 (IEEE-754 f32 bits)
//   - NVC797_SET_VIEWPORT_CLIP_MAX_Z(0..15)          = 0x0c0c + j*16 (IEEE-754 f32 bits)
//   - NVC797_SET_STENCIL_CLEAR_VALUE                 = 0x0da0 (7:0)
//   - NVC797_SET_BACK_STENCIL_FUNC_REF / MASK / FMASK= 0x0f54 / 0x0f58 / 0x0f5c (7:0 each)
//   - NVC797_SET_STENCIL_COMPRESSION                 = 0x111c (enable 0:0).
//
// FPU-free: all floating-point depth bounds passed & validated as IEEE-754 NVU32 bits.
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_AMPERE_VIEWPORT_STENCIL610_HPP
#define NV_AMPERE_VIEWPORT_STENCIL610_HPP

#include "NVAmpere3dState610.hpp"

// Verified clc797.h method byte offsets.
#define NV_C797_SET_STENCIL_ZBC                        0x07b0u
#define NV_C797_SET_VP_CLIP_HORIZ_BASE                 0x0c00u
#define NV_C797_SET_VP_CLIP_STRIDE                     16u
#define NV_C797_SET_STENCIL_CLEAR_VAL                  0x0da0u
#define NV_C797_SET_BACK_STENCIL_REF                   0x0f54u
#define NV_C797_SET_STENCIL_COMPRESSION                0x111cu

#define NV_C797_VP_CLIP_MAX_COUNT                      16u
#define NV_C797_STENCIL_ZBC_MAX_MASK                   0x7fffu
#define NV_C797_F32_ZERO_BITS                          0x00000000u
#define NV_C797_F32_ONE_BITS                           0x3f800000u

struct NVAmpereViewportClip610 {
    NVU32 x0;         // 0..65535
    NVU32 y0;         // 0..65535
    NVU32 width;      // 1..65535
    NVU32 height;     // 1..65535
    NVU32 minZBits;   // IEEE-754 f32 bits (finite, non-negative; <= 1.0f if unitDepth)
    NVU32 maxZBits;   // IEEE-754 f32 bits (finite, non-negative; >= minZBits)
};

// Pure integer IEEE-754 finite-float check (no FPU instructions in macOS kernel!).
static inline bool nvC797F32UnitDepthValid(NVU32 bits, bool enforceUnit01)
{
    if ((bits & 0x80000000u) != 0u) return false; // negative or -0.0 rejected
    if ((bits & 0x7f800000u) == 0x7f800000u) return false; // Inf or NaN rejected
    if (enforceUnit01 && bits > NV_C797_F32_ONE_BITS) return false; // > 1.0f (valid order for positive IEEE-754!)
    return true;
}

// Emit 5-dword per-viewport clip box & [minZ, maxZ] depth range for viewport 0..15.
static inline NVGspRm610Status nvC797EmitViewportClipAndDepthRange(
    NVAmpere3dStream610 *s, NVU32 viewportIndex,
    const NVAmpereViewportClip610 *vp, bool enforceMetalUnitDepth)
{
    if (!s || !vp || viewportIndex >= NV_C797_VP_CLIP_MAX_COUNT ||
        vp->x0 > 0xffffu || vp->y0 > 0xffffu ||
        !vp->width || vp->width > 0xffffu || !vp->height || vp->height > 0xffffu ||
        !nvC797F32UnitDepthValid(vp->minZBits, enforceMetalUnitDepth) ||
        !nvC797F32UnitDepthValid(vp->maxZBits, enforceMetalUnitDepth) ||
        vp->minZBits > vp->maxZBits)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 5u))
        return NV_GSP_RM610_ERR_SIZE;

    const NVU32 method = NV_C797_SET_VP_CLIP_HORIZ_BASE + viewportIndex * NV_C797_SET_VP_CLIP_STRIDE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, method, 4u);
    s->push[p++] = (vp->x0 & 0xffffu) | ((vp->width & 0xffffu) << 16);
    s->push[p++] = (vp->y0 & 0xffffu) | ((vp->height & 0xffffu) << 16);
    s->push[p++] = vp->minZBits;
    s->push[p++] = vp->maxZBits;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Batch-emit 1..16 Metal viewport clip boxes & depth ranges (5 * count dwords).
static inline NVGspRm610Status nvC797EmitViewportClipArray(
    NVAmpere3dStream610 *s, NVU32 firstViewport, NVU32 count,
    const NVAmpereViewportClip610 *vps, bool enforceMetalUnitDepth)
{
    if (!s || !vps || !count || firstViewport >= NV_C797_VP_CLIP_MAX_COUNT ||
        count > NV_C797_VP_CLIP_MAX_COUNT - firstViewport)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, count * 5u))
        return NV_GSP_RM610_ERR_SIZE;

    for (NVU32 i = 0u; i < count; ++i) {
        const auto st = nvC797EmitViewportClipAndDepthRange(s, firstViewport + i, &vps[i], enforceMetalUnitDepth);
        if (st != NV_GSP_RM610_OK) return st;
    }
    return NV_GSP_RM610_OK;
}

// Emit back-face stencil reference, write mask, compare mask & stencil clear value (6 dwords).
static inline NVGspRm610Status nvC797EmitBackStencilRefsAndClear(
    NVAmpere3dStream610 *s,
    NVU32 backRef8, NVU32 backWriteMask8, NVU32 backFuncMask8, NVU32 clearStencilVal8)
{
    if (!s || backRef8 > 0xffu || backWriteMask8 > 0xffu ||
        backFuncMask8 > 0xffu || clearStencilVal8 > 0xffu)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 6u))
        return NV_GSP_RM610_ERR_SIZE;

    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_BACK_STENCIL_REF, 3u);
    s->push[p++] = backRef8;
    s->push[p++] = backWriteMask8;
    s->push[p++] = backFuncMask8;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_STENCIL_CLEAR_VAL, 1u);
    s->push[p++] = clearStencilVal8;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Emit lossless stencil compression enable & stencil zero-bandwidth-clear (ZBC) slot mask (4 dwords).
static inline NVGspRm610Status nvC797EmitStencilCompressionAndZbc(
    NVAmpere3dStream610 *s, bool enableCompression, NVU32 zbcSlotDisableMask15)
{
    if (!s || zbcSlotDisableMask15 > NV_C797_STENCIL_ZBC_MAX_MASK)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 4u))
        return NV_GSP_RM610_ERR_SIZE;

    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_STENCIL_COMPRESSION, 1u);
    s->push[p++] = enableCompression ? 1u : 0u;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_STENCIL_ZBC, 1u);
    s->push[p++] = zbcSlotDisableMask15;
    s->count = p;
    return NV_GSP_RM610_OK;
}

#endif // NV_AMPERE_VIEWPORT_STENCIL610_HPP
