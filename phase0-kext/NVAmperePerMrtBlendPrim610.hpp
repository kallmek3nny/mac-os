// SPDX-License-Identifier: MIT
// GA107 Ampere 3D (AMPERE_B = 0xC797) Independent Per-MRT (0..7) Blending,
// Dual-Source Blend Factors (SRC1_COLOR / SRC1_ALPHA), Blend Optimizations,
// Provoking Vertex, and FPU-Free Line Width & Point Size Encoders (`clc797.h`).
//
// All method byte offsets and bitfields verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/class/clc797.h
// using Clang `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - NVC797_SET_ITERATED_BLEND_OPTIMIZATION         = 0x02f4 (NOOP 1:0 = 0..3)
//   - NVC797_SET_BLEND_OPT_CONTROL                   = 0x0fdc (ALLOW_FLOAT_PIXEL_KILLS 0:0)
//   - NVC797_SET_BLEND_STATE_PER_TARGET              = 0x12e4 (ENABLE 0:0)
//   - NVC797_SET_LINE_WIDTH_FLOAT                    = 0x13b0 (IEEE-754 f32 bits)
//   - NVC797_SET_POINT_SIZE                          = 0x1518 (IEEE-754 f32 bits)
//   - NVC797_SET_PROVOKING_VERTEX                    = 0x1684 (0=FIRST, 1=LAST)
//   - NVC797_SET_BLEND_PER_TARGET_SEPARATE_FOR_ALPHA(0..7) = 0x1e00 + j*32
//     followed consecutively by COLOR_OP(+4), COLOR_SRC(+8), COLOR_DST(+12),
//     ALPHA_OP(+16), ALPHA_SRC(+20), ALPHA_DST(+24).
//
// FPU-free: floating-point line width and point size validated as IEEE-754 NVU32 bits.
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_AMPERE_PER_MRT_BLEND_PRIM610_HPP
#define NV_AMPERE_PER_MRT_BLEND_PRIM610_HPP

#include "NVAmpere3dState610.hpp"

// Verified clc797.h method byte offsets.
#define NV_C797_SET_ITERATED_BLEND_OPT                 0x02f4u
#define NV_C797_SET_BLEND_OPT_CONTROL                  0x0fdcu
#define NV_C797_SET_BLEND_STATE_PER_TARGET             0x12e4u
#define NV_C797_SET_LINE_WIDTH_FLOAT                   0x13b0u
#define NV_C797_SET_POINT_SIZE                         0x1518u
#define NV_C797_SET_PROVOKING_VERTEX                   0x1684u
#define NV_C797_SET_BLEND_PER_TARGET_BASE              0x1e00u
#define NV_C797_SET_BLEND_PER_TARGET_STRIDE            32u

#define NV_C797_MAX_COLOR_TARGETS                      8u

// Verified clc797.h D3D/Metal blend operations (1..5) and blend factors (1..19, skipping 12/13 on dest).
#define NV_C797_BLEND_D3D_OP_ADD                       0x01u
#define NV_C797_BLEND_D3D_OP_SUBTRACT                  0x02u
#define NV_C797_BLEND_D3D_OP_REV_SUBTRACT              0x03u
#define NV_C797_BLEND_D3D_OP_MIN                       0x04u
#define NV_C797_BLEND_D3D_OP_MAX                       0x05u

#define NV_C797_BLEND_D3D_FACTOR_ZERO                  0x01u
#define NV_C797_BLEND_D3D_FACTOR_ONE                   0x02u
#define NV_C797_BLEND_D3D_FACTOR_SRC_COLOR             0x03u
#define NV_C797_BLEND_D3D_FACTOR_INV_SRC_COLOR         0x04u
#define NV_C797_BLEND_D3D_FACTOR_SRC_ALPHA             0x05u
#define NV_C797_BLEND_D3D_FACTOR_INV_SRC_ALPHA         0x06u
#define NV_C797_BLEND_D3D_FACTOR_DST_ALPHA             0x07u
#define NV_C797_BLEND_D3D_FACTOR_INV_DST_ALPHA         0x08u
#define NV_C797_BLEND_D3D_FACTOR_DST_COLOR             0x09u
#define NV_C797_BLEND_D3D_FACTOR_INV_DST_COLOR         0x0au
#define NV_C797_BLEND_D3D_FACTOR_SRC_ALPHA_SAT         0x0bu
#define NV_C797_BLEND_D3D_FACTOR_BLEND_FACTOR          0x0eu
#define NV_C797_BLEND_D3D_FACTOR_INV_BLEND_FACTOR      0x0fu
#define NV_C797_BLEND_D3D_FACTOR_SRC1_COLOR            0x10u
#define NV_C797_BLEND_D3D_FACTOR_INV_SRC1_COLOR        0x11u
#define NV_C797_BLEND_D3D_FACTOR_SRC1_ALPHA            0x12u
#define NV_C797_BLEND_D3D_FACTOR_INV_SRC1_ALPHA        0x13u

// Verified clc797.h iterated blend optimization modes (0..3) & provoking vertex (0..1).
#define NV_C797_ITER_BLEND_OPT_NEVER                   0u
#define NV_C797_ITER_BLEND_OPT_SRC_RGBA_0000           1u
#define NV_C797_ITER_BLEND_OPT_SRC_ALPHA_0             2u
#define NV_C797_ITER_BLEND_OPT_SRC_RGBA_0001           3u

#define NV_C797_PROVOKING_VERTEX_FIRST                 0u
#define NV_C797_PROVOKING_VERTEX_LAST                  1u

// IEEE-754 f32 bit bounds for line width & point size (0x3f800000 = 1.0f, 0x44800000 = 1024.0f).
#define NV_C797_PRIM_SIZE_ONE_F32_BITS                 0x3f800000u
#define NV_C797_PRIM_SIZE_MAX_F32_BITS                 0x44800000u

struct NVAmpereMrtBlendDesc610 {
    bool blendEnable;
    bool separateAlpha;
    NVU32 colorOp;
    NVU32 colorSrcFactor;
    NVU32 colorDstFactor;
    NVU32 alphaOp;
    NVU32 alphaSrcFactor;
    NVU32 alphaDstFactor;
};

static inline bool nvC797D3dBlendOpValid(NVU32 op)
{
    return op >= NV_C797_BLEND_D3D_OP_ADD && op <= NV_C797_BLEND_D3D_OP_MAX;
}

// Rejects clc797.h reserved/unportable factor holes (0, 12, 13, >19)!
static inline bool nvC797D3dBlendFactorValid(NVU32 f)
{
    return (f >= NV_C797_BLEND_D3D_FACTOR_ZERO && f <= NV_C797_BLEND_D3D_FACTOR_SRC_ALPHA_SAT) ||
           (f >= NV_C797_BLEND_D3D_FACTOR_BLEND_FACTOR && f <= NV_C797_BLEND_D3D_FACTOR_INV_SRC1_ALPHA);
}

static inline bool nvC797PositiveF32SizeValid(NVU32 bits)
{
    if (!bits || (bits & 0x80000000u) != 0u) return false;       // <= 0 or negative
    if ((bits & 0x7f800000u) == 0x7f800000u) return false;       // Inf or NaN
    if (bits > NV_C797_PRIM_SIZE_MAX_F32_BITS) return false;     // > 1024.0f
    return true;
}

// Enable or disable independent per-MRT blend state + blend optimizations (6 dwords).
static inline NVGspRm610Status nvC797EmitBlendPerTargetModeAndOpt(
    NVAmpere3dStream610 *s,
    bool perTargetEnable, bool allowFloatPixelKills, NVU32 iteratedOptMode)
{
    if (!s || iteratedOptMode > NV_C797_ITER_BLEND_OPT_SRC_RGBA_0001)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 6u))
        return NV_GSP_RM610_ERR_SIZE;

    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_BLEND_STATE_PER_TARGET, 1u);
    s->push[p++] = perTargetEnable ? 1u : 0u;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_BLEND_OPT_CONTROL, 1u);
    s->push[p++] = allowFloatPixelKills ? 1u : 0u;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_ITERATED_BLEND_OPT, 1u);
    s->push[p++] = iteratedOptMode;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Configure independent per-MRT blend enable & equations for one color target (0..7) (2 or 10 dwords).
static inline NVGspRm610Status nvC797EmitMrtBlendConfig(
    NVAmpere3dStream610 *s, NVU32 mrtIndex, const NVAmpereMrtBlendDesc610 *desc)
{
    if (!s || !desc || mrtIndex >= NV_C797_MAX_COLOR_TARGETS)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!desc->blendEnable) {
        if (!nvAmpere3dStreamReserve(s, 2u)) return NV_GSP_RM610_ERR_SIZE;
        s->push[s->count++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_BLEND(mrtIndex), 1u);
        s->push[s->count++] = 0u;
        return NV_GSP_RM610_OK;
    }

    const NVU32 aOp  = desc->separateAlpha ? desc->alphaOp : desc->colorOp;
    const NVU32 aSrc = desc->separateAlpha ? desc->alphaSrcFactor : desc->colorSrcFactor;
    const NVU32 aDst = desc->separateAlpha ? desc->alphaDstFactor : desc->colorDstFactor;
    if (!nvC797D3dBlendOpValid(desc->colorOp) || !nvC797D3dBlendOpValid(aOp) ||
        !nvC797D3dBlendFactorValid(desc->colorSrcFactor) || !nvC797D3dBlendFactorValid(desc->colorDstFactor) ||
        !nvC797D3dBlendFactorValid(aSrc) || !nvC797D3dBlendFactorValid(aDst))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 10u))
        return NV_GSP_RM610_ERR_SIZE;

    const NVU32 base = NV_C797_SET_BLEND_PER_TARGET_BASE + mrtIndex * NV_C797_SET_BLEND_PER_TARGET_STRIDE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_BLEND(mrtIndex), 1u);
    s->push[p++] = 1u;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, base, 7u);
    s->push[p++] = desc->separateAlpha ? 1u : 0u;
    s->push[p++] = desc->colorOp;
    s->push[p++] = desc->colorSrcFactor;
    s->push[p++] = desc->colorDstFactor;
    s->push[p++] = aOp;
    s->push[p++] = aSrc;
    s->push[p++] = aDst;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Configure line width (IEEE-754 f32 bits), point size (IEEE-754 f32 bits) & provoking vertex (6 dwords).
static inline NVGspRm610Status nvC797EmitPrimitiveSizeAndProvoking(
    NVAmpere3dStream610 *s,
    NVU32 lineWidthF32Bits, NVU32 pointSizeF32Bits, NVU32 provokingVertex)
{
    if (!s || !nvC797PositiveF32SizeValid(lineWidthF32Bits) ||
        !nvC797PositiveF32SizeValid(pointSizeF32Bits) ||
        provokingVertex > NV_C797_PROVOKING_VERTEX_LAST)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 6u))
        return NV_GSP_RM610_ERR_SIZE;

    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_LINE_WIDTH_FLOAT, 1u);
    s->push[p++] = lineWidthF32Bits;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_POINT_SIZE, 1u);
    s->push[p++] = pointSizeF32Bits;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_PROVOKING_VERTEX, 1u);
    s->push[p++] = provokingVertex;
    s->count = p;
    return NV_GSP_RM610_OK;
}

#endif // NV_AMPERE_PER_MRT_BLEND_PRIM610_HPP
