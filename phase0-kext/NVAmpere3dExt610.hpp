// SPDX-License-Identifier: MIT
// GA107 Ampere 3D Graphics Engine (AMPERE_B = 0xC797, SM 8.6) Extended Pipeline
// Encoders: Multi-Render-Target (MRT 0..7), Per-RT Color Write Masks, Viewport
// Transform & Scissor Array (0..15), Two-Sided Stencil State, MSAA Anti-Alias
// Mode, and Base-Vertex / Base-Instance Instanced Indexed Draw.
//
// All method offsets and bitfields verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/class/clc797.h:
//   SET_INSTANCE_COUNT = 0x0220 (:403)
//   SET_COLOR_TARGET_A(j) = 0x0800 + j*64 (:955)
//   SET_VIEWPORT_SCALE_X..OFFSET_Z(j) = 0x0a00..0x0a14 + j*32 (:1075-1091)
//   SET_SCISSOR_ENABLE/HORIZONTAL/VERTICAL(j) = 0x0e00/0x0e04/0x0e08 + j*16 (:1495-1506)
//   SET_CT_SELECT = 0x121c (:2286-2295: TARGET_COUNT=3:0, TARGET0..7 @ 4+3*i)
//   SET_STENCIL_TEST..MASK = 0x1380..0x139c (:2760-2847)
//   SET_GLOBAL_BASE_VERTEX_INDEX / BASE_INSTANCE_INDEX = 0x1434 / 0x1438 (:2934-2937)
//   SET_TWO_SIDED_STENCIL_TEST / BACK_STENCIL_* = 0x1594..0x15a4 (:3104-3166)
//   SET_ANTI_ALIAS = 0x15d0 (:3215-3227)
//   BEGIN = 0x1618 (:3321, INSTANCE_ID=27:26)
//   SET_CT_WRITE(i) = 0x1a00 + i*4 (:3884-3896: R=bit0, G=bit4, B=bit8, A=bit12).
//
// Dependency-free: no IOKit headers, no heap allocation, no direct MMIO.

#ifndef NV_AMPERE_3D_EXT610_HPP
#define NV_AMPERE_3D_EXT610_HPP

#include "NVAmpere3dState610.hpp"

// Verified clc797.h method offsets.
#define NV_C797_SET_INSTANCE_COUNT                 0x0220u
#define NV_C797_SET_COLOR_TARGET_A_IDX(j)          (0x0800u + (j) * 64u)
#define NV_C797_SET_VIEWPORT_SCALE_X(j)            (0x0a00u + (j) * 32u)
#define NV_C797_SET_SCISSOR_ENABLE(j)              (0x0e00u + (j) * 16u)
#define NV_C797_SET_STENCIL_TEST                   0x1380u
#define NV_C797_SET_GLOBAL_BASE_VERTEX_INDEX       0x1434u
#define NV_C797_SET_TWO_SIDED_STENCIL_TEST         0x1594u
#define NV_C797_SET_ANTI_ALIAS                     0x15d0u
#define NV_C797_SET_CT_WRITE(i)                    (0x1a00u + (i) * 4u)

#define NV_C797_MAX_MRT_TARGETS                    8u
#define NV_C797_MAX_VIEWPORTS                      16u

// Verified clc797.h stencil op & compare func encodings (D3D/OGL).
#define NV_C797_STENCIL_OP_KEEP                    0x00001e00u
#define NV_C797_STENCIL_OP_ZERO                    0x00000000u
#define NV_C797_STENCIL_OP_REPLACE                 0x00001e01u
#define NV_C797_STENCIL_OP_INCRSAT                 0x00001e02u
#define NV_C797_STENCIL_OP_DECRSAT                 0x00001e03u
#define NV_C797_STENCIL_OP_INVERT                  0x0000150au
#define NV_C797_STENCIL_OP_INCR                    0x00008507u
#define NV_C797_STENCIL_OP_DECR                    0x00008508u

// Verified clc797.h MSAA anti-alias sample modes.
#define NV_C797_AA_MODE_1X1                        0x0u
#define NV_C797_AA_MODE_2X1                        0x1u
#define NV_C797_AA_MODE_2X2                        0x2u // 4x MSAA
#define NV_C797_AA_MODE_4X2                        0x3u // 8x MSAA
#define NV_C797_AA_MODE_4X4                        0x6u // 16x MSAA

// Verified clc797.h BEGIN_INSTANCE_ID (bits 27:26).
#define NV_C797_BEGIN_INSTANCE_FIRST               (0u << 26)
#define NV_C797_BEGIN_INSTANCE_SUBSEQUENT          (1u << 26)

struct NVAmpere3dViewportScissor610 {
    NVU32 viewportIndex;      // 0..15
    NVU32 scaleXFloatBits;
    NVU32 scaleYFloatBits;
    NVU32 scaleZFloatBits;
    NVU32 offsetXFloatBits;
    NVU32 offsetYFloatBits;
    NVU32 offsetZFloatBits;
    bool scissorEnable;
    NVU32 scissorXMin;        // < scissorXMax <= 65535 when enabled
    NVU32 scissorXMax;
    NVU32 scissorYMin;        // < scissorYMax <= 65535 when enabled
    NVU32 scissorYMax;
};

struct NVAmpere3dStencilState610 {
    bool enable;
    NVU32 failOp;
    NVU32 zFailOp;
    NVU32 zPassOp;
    NVU32 compareFunc;        // 0x200..0x207
    NVU32 refValue;           // 0..255
    NVU32 readMask;           // 0..255
    NVU32 writeMask;          // 0..255
    bool twoSided;
    NVU32 backFailOp;
    NVU32 backZFailOp;
    NVU32 backZPassOp;
    NVU32 backCompareFunc;    // 0x200..0x207
};

static inline bool nvAmpere3dStencilOpValid(NVU32 op)
{
    return op == NV_C797_STENCIL_OP_KEEP || op == NV_C797_STENCIL_OP_ZERO ||
           op == NV_C797_STENCIL_OP_REPLACE || op == NV_C797_STENCIL_OP_INCRSAT ||
           op == NV_C797_STENCIL_OP_DECRSAT || op == NV_C797_STENCIL_OP_INVERT ||
           op == NV_C797_STENCIL_OP_INCR || op == NV_C797_STENCIL_OP_DECR;
}

// Emit 1..8 simultaneous MRT color targets (SET_COLOR_TARGET_A(0..n-1) + SET_CT_SELECT).
static inline NVGspRm610Status nvAmpere3dEmitMrtColorTargets(
    NVAmpere3dStream610 *s, const NVAmpere3dColorTarget *targets, NVU32 count)
{
    if (!s || !targets || !count || count > NV_C797_MAX_MRT_TARGETS)
        return NV_GSP_RM610_ERR_ARGUMENT;
    for (NVU32 i = 0u; i < count; ++i) {
        if (!nvAmpere3dTargetValid(targets[i], nullptr)) return NV_GSP_RM610_ERR_ARGUMENT;
    }
    // Each CT: 7 dwords (INC 6 + A,B,W,H,FMT,MEM) + SET_CT_SELECT(2) = 7*count + 2
    if (!nvAmpere3dStreamReserve(s, 7u * count + 2u)) return NV_GSP_RM610_ERR_SIZE;

    NVU32 p = s->count;
    NVU32 ctSelect = count & 0xfu;
    for (NVU32 i = 0u; i < count; ++i) {
        const auto &rt = targets[i];
        s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_COLOR_TARGET_A_IDX(i), 6u);
        s->push[p++] = static_cast<NVU32>((rt.gpuVa >> 32) & 0xffu);
        s->push[p++] = static_cast<NVU32>(rt.gpuVa & 0xffffffffull);
        s->push[p++] = rt.strideBytes; // Pitch layout: WIDTH carries stride in bytes
        s->push[p++] = rt.height;
        s->push[p++] = rt.format;
        s->push[p++] = NV_C797_COLOR_MEMORY_LAYOUT_PITCH;
        ctSelect |= ((i & 0x7u) << (4u + i * 3u));
    }
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_CT_SELECT, 1u);
    s->push[p++] = ctSelect;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Emit per-render-target RGBA color write mask (clc797.h bit-4 spacing: R=0, G=4, B=8, A=12!).
static inline NVGspRm610Status nvAmpere3dEmitColorWriteMask(
    NVAmpere3dStream610 *s, NVU32 targetIdx, bool r, bool g, bool b, bool a)
{
    if (!s || targetIdx >= NV_C797_MAX_MRT_TARGETS) return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 2u)) return NV_GSP_RM610_ERR_SIZE;
    const NVU32 mask = (r ? (1u << 0) : 0u) | (g ? (1u << 4) : 0u) |
                       (b ? (1u << 8) : 0u) | (a ? (1u << 12) : 0u);
    s->push[s->count++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_CT_WRITE(targetIdx), 1u);
    s->push[s->count++] = mask;
    return NV_GSP_RM610_OK;
}

// Emit viewport transform (SCALE_X/Y/Z + OFFSET_X/Y/Z) and scissor rect for viewport 0..15.
static inline NVGspRm610Status nvAmpere3dEmitViewportAndScissor(
    NVAmpere3dStream610 *s, const NVAmpere3dViewportScissor610 *vp)
{
    if (!s || !vp || vp->viewportIndex >= NV_C797_MAX_VIEWPORTS)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (vp->scissorEnable) {
        if (vp->scissorXMin >= vp->scissorXMax || vp->scissorXMax > 0xffffu ||
            vp->scissorYMin >= vp->scissorYMax || vp->scissorYMax > 0xffffu)
            return NV_GSP_RM610_ERR_ARGUMENT;
    }
    // VIEWPORT(7) + SCISSOR(4) = 11 dwords
    if (!nvAmpere3dStreamReserve(s, 11u)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_VIEWPORT_SCALE_X(vp->viewportIndex), 6u);
    s->push[p++] = vp->scaleXFloatBits;
    s->push[p++] = vp->scaleYFloatBits;
    s->push[p++] = vp->scaleZFloatBits;
    s->push[p++] = vp->offsetXFloatBits;
    s->push[p++] = vp->offsetYFloatBits;
    s->push[p++] = vp->offsetZFloatBits;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_SCISSOR_ENABLE(vp->viewportIndex), 3u);
    s->push[p++] = vp->scissorEnable ? 1u : 0u;
    s->push[p++] = (vp->scissorXMin & 0xffffu) | ((vp->scissorXMax & 0xffffu) << 16);
    s->push[p++] = (vp->scissorYMin & 0xffffu) | ((vp->scissorYMax & 0xffffu) << 16);
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Emit full front + optional two-sided back stencil state (0x1380..0x139c, 0x1594..0x15a4).
static inline NVGspRm610Status nvAmpere3dEmitStencilState(
    NVAmpere3dStream610 *s, const NVAmpere3dStencilState610 *st)
{
    if (!s || !st) return NV_GSP_RM610_ERR_ARGUMENT;
    if (!st->enable) {
        if (!nvAmpere3dStreamReserve(s, 2u)) return NV_GSP_RM610_ERR_SIZE;
        s->push[s->count++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_STENCIL_TEST, 1u);
        s->push[s->count++] = 0u;
        return NV_GSP_RM610_OK;
    }
    if (!nvAmpere3dStencilOpValid(st->failOp) || !nvAmpere3dStencilOpValid(st->zFailOp) ||
        !nvAmpere3dStencilOpValid(st->zPassOp) ||
        st->compareFunc < 0x200u || st->compareFunc > 0x207u ||
        st->refValue > 0xffu || st->readMask > 0xffu || st->writeMask > 0xffu)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (st->twoSided) {
        if (!nvAmpere3dStencilOpValid(st->backFailOp) || !nvAmpere3dStencilOpValid(st->backZFailOp) ||
            !nvAmpere3dStencilOpValid(st->backZPassOp) ||
            st->backCompareFunc < 0x200u || st->backCompareFunc > 0x207u)
            return NV_GSP_RM610_ERR_ARGUMENT;
    }
    // Front(9) + TwoSided(6 if twoSided else 2)
    const NVU32 need = st->twoSided ? 15u : 11u;
    if (!nvAmpere3dStreamReserve(s, need)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_STENCIL_TEST, 8u);
    s->push[p++] = 1u;
    s->push[p++] = st->failOp;
    s->push[p++] = st->zFailOp;
    s->push[p++] = st->zPassOp;
    s->push[p++] = st->compareFunc;
    s->push[p++] = st->refValue;
    s->push[p++] = st->readMask;
    s->push[p++] = st->writeMask;
    if (st->twoSided) {
        s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_TWO_SIDED_STENCIL_TEST, 5u);
        s->push[p++] = 1u;
        s->push[p++] = st->backFailOp;
        s->push[p++] = st->backZFailOp;
        s->push[p++] = st->backZPassOp;
        s->push[p++] = st->backCompareFunc;
    } else {
        s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_TWO_SIDED_STENCIL_TEST, 1u);
        s->push[p++] = 0u;
    }
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Emit MSAA anti-alias sample mode (1x1, 2x1, 2x2=4x, 4x2=8x, 4x4=16x).
static inline NVGspRm610Status nvAmpere3dEmitAntiAliasMode(
    NVAmpere3dStream610 *s, NVU32 aaMode)
{
    if (!s) return NV_GSP_RM610_ERR_ARGUMENT;
    if (aaMode != NV_C797_AA_MODE_1X1 && aaMode != NV_C797_AA_MODE_2X1 &&
        aaMode != NV_C797_AA_MODE_2X2 && aaMode != NV_C797_AA_MODE_4X2 &&
        aaMode != NV_C797_AA_MODE_4X4)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 2u)) return NV_GSP_RM610_ERR_SIZE;
    s->push[s->count++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_ANTI_ALIAS, 1u);
    s->push[s->count++] = aaMode;
    return NV_GSP_RM610_OK;
}

// Emit instanced indexed draw with baseVertex & baseInstance (0x1434/0x1438 + 0x0220).
static inline NVGspRm610Status nvAmpere3dEmitInstancedIndexedDraw(
    NVAmpere3dStream610 *s,
    NVGspWprU64 indexBufGpuVa, NVGspWprU64 indexBufBytes, NVU32 indexSizeCode,
    NVU32 primitiveOp, NVU32 firstIndex, NVU32 indexCount,
    NVU32 instanceCount, NVU32 baseVertex, NVU32 baseInstance)
{
    if (!s || !instanceCount) return NV_GSP_RM610_ERR_ARGUMENT;
    // BASE_VERTEX+BASE_INSTANCE(3) + INSTANCE_COUNT(2) + IB draw(15) = 20 dwords
    if (!nvAmpere3dStreamReserve(s, 20u)) return NV_GSP_RM610_ERR_SIZE;
    const NVU32 savedCount = s->count;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_GLOBAL_BASE_VERTEX_INDEX, 2u);
    s->push[p++] = baseVertex;
    s->push[p++] = baseInstance;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_INSTANCE_COUNT, 1u);
    s->push[p++] = instanceCount;
    s->count = p;

    const auto st = nvAmpere3dEmitIndexedDraw(
        s, indexBufGpuVa, indexBufBytes, indexSizeCode, primitiveOp, firstIndex, indexCount);
    if (st != NV_GSP_RM610_OK) {
        s->count = savedCount; // atomic rollback on invalid IB args!
        return st;
    }
    return NV_GSP_RM610_OK;
}

#endif // NV_AMPERE_3D_EXT610_HPP
