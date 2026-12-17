// SPDX-License-Identifier: MIT
// GA107 Ampere 3D (AMPERE_B = 0xC797) Output-Merger Color Logic Ops, MSAA
// Alpha-To-Coverage Controls, and Unified Atomic 3D->FERMI_TWOD_A (0x902D)
// PRIME Format-Convert Command Stream Composer!
//
// Combines 0xC797 3D rendering into a Blocklinear RGBA8 surface with an atomic
// hardware WAIT_FOR_IDLE + 0x902D L1/L2 texture-data-cache invalidation +
// Blocklinear RGBA8 -> Linear BGRA8 format conversion in ONE fenced GR0 push!
//
// All method offsets & enums verified directly against clc797.h & cl902d.h:
//   - SET_ALPHA_TO_COVERAGE_DITHER_CONTROL = 0x12e0 (0=1X1, 1=2X2, 2=1X1_VIRTUAL)
//   - SET_ALPHA_TO_COVERAGE_OVERRIDE       = 0x16b4 (bit0=AA, bit1=PS_SAMPLE_MASK)
//   - SET_LOGIC_OP                         = 0x19c4 (enable 0:0)
//   - SET_LOGIC_OP_FUNC                    = 0x19c8 (0x1500 CLEAR .. 0x150F SET).
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_AMPERE_3D_LOGIC_A2C610_HPP
#define NV_AMPERE_3D_LOGIC_A2C610_HPP

#include "NVFermi2dBlit610.hpp"

// Verified clc797.h output-merger method byte offsets & constants.
#define NV_C797_SET_A2C_DITHER_CONTROL                 0x12e0u
#define NV_C797_SET_A2C_OVERRIDE                       0x16b4u
#define NV_C797_SET_LOGIC_OP                           0x19c4u
#define NV_C797_SET_LOGIC_OP_FUNC                      0x19c8u

#define NV_C797_A2C_DITHER_1X1                         0u
#define NV_C797_A2C_DITHER_2X2                         1u
#define NV_C797_A2C_DITHER_1X1_VIRTUAL                 2u

#define NV_C797_LOGIC_OP_CLEAR                         0x1500u
#define NV_C797_LOGIC_OP_AND                           0x1501u
#define NV_C797_LOGIC_OP_COPY                          0x1503u
#define NV_C797_LOGIC_OP_NOOP                          0x1505u
#define NV_C797_LOGIC_OP_XOR                           0x1506u
#define NV_C797_LOGIC_OP_OR                            0x1507u
#define NV_C797_LOGIC_OP_INVERT                        0x150au
#define NV_C797_LOGIC_OP_SET                           0x150fu

// Emit hardware Color Logic Op enable & 16-function op code (3 dwords: 0x19c4..0x19c8).
static inline NVGspRm610Status nvC797EmitLogicOp(
    NVAmpere3dStream610 *s, bool enable, NVU32 logicOpFunc)
{
    if (!s || logicOpFunc < NV_C797_LOGIC_OP_CLEAR || logicOpFunc > NV_C797_LOGIC_OP_SET)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 3u)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_LOGIC_OP, 2u);
    s->push[p++] = enable ? 1u : 0u;
    s->push[p++] = logicOpFunc;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Emit hardware MSAA Alpha-To-Coverage dither footprint & override qualifiers (4 dwords).
static inline NVGspRm610Status nvC797EmitAlphaToCoverage(
    NVAmpere3dStream610 *s, NVU32 ditherFootprint,
    bool qualifyByAntiAlias, bool qualifyByPsSampleMask)
{
    if (!s || ditherFootprint > NV_C797_A2C_DITHER_1X1_VIRTUAL)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 4u)) return NV_GSP_RM610_ERR_SIZE;
    const NVU32 ov = (qualifyByAntiAlias ? 1u : 0u) | (qualifyByPsSampleMask ? 2u : 0u);
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_A2C_DITHER_CONTROL, 1u);
    s->push[p++] = ditherFootprint;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_A2C_OVERRIDE, 1u);
    s->push[p++] = ov;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Atomic Multi-Engine 3D -> PRIME 2D Format-Convert Barrier & Blit Composer:
// After 0xC797 3D draw commands finish into `src3dRenderTarget` (e.g. Blocklinear RGBA8),
// appends:
//   1. 0xC797 WAIT_FOR_IDLE (2 dwords) so all ROP writes flush to L2 before 2D reads!
//   2. 0x902D BindObject + SetDst(Linear BGRA8) + SetSrc(3D RT, invalidateTexDataCache=true)
//      + BlitCopyOrScale (45 dwords)
//   3. 0x902D WAIT_FOR_IDLE (2 dwords) so the converted BGRA8 scanout is coherent before fence!
// Rejects overlapping src & dst GPU VA ranges!
static inline NVGspRm610Status nvAmpereEmit3dToPrime2dResolve610(
    NVAmpere3dStream610 *s,
    const NVFermi2dSurface610 *src3dRenderTarget,
    const NVFermi2dSurface610 *dstPrimeLinearBgra8,
    bool bilinearFilterIfScaled)
{
    if (!s || !nvFermi2dSurfaceValid(src3dRenderTarget) || !nvFermi2dSurfaceValid(dstPrimeLinearBgra8))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (dstPrimeLinearBgra8->blocklinear || dstPrimeLinearBgra8->format != NV_902D_FMT_A8R8G8B8)
        return NV_GSP_RM610_ERR_ARGUMENT; // macOS PRIME scanout MUST be Linear BGRA8 (A8R8G8B8)!

    // Reject overlapping source & destination GPU VA ranges!
    const NVU32 srcBpp = nvFermi2dFormatBpp(src3dRenderTarget->format);
    NVGspWprU64 srcBytes = static_cast<NVGspWprU64>(src3dRenderTarget->pitchBytes) * src3dRenderTarget->height;
    if (src3dRenderTarget->blocklinear) {
        NVAmpereBlocklinearLayout610 lay = {};
        const NVU32 d = src3dRenderTarget->depth ? src3dRenderTarget->depth : 1u;
        if (!nvAmpereComputeBlocklinearLayout610(src3dRenderTarget->width, src3dRenderTarget->height, d, 1u,
                                                 srcBpp, 1u, 1u, src3dRenderTarget->blockHeightLog2,
                                                 src3dRenderTarget->blockDepthLog2, &lay))
            return NV_GSP_RM610_ERR_ARGUMENT;
        srcBytes = lay.totalBytes;
    }
    const NVGspWprU64 dstBytes = static_cast<NVGspWprU64>(dstPrimeLinearBgra8->pitchBytes) * dstPrimeLinearBgra8->height;
    if (nvGspCeRangesOverlap64(src3dRenderTarget->gpuVa, srcBytes, dstPrimeLinearBgra8->gpuVa, dstBytes))
        return NV_GSP_RM610_ERR_ARGUMENT;

    // Need: 3D WFI (2) + Bind(6) + Dst(11) + Src+Inv(13) + Blit(15) + 2D WFI(2) = 49 dwords.
    if (!nvAmpere3dStreamReserve(s, 49u)) return NV_GSP_RM610_ERR_SIZE;

    // 1. Flush 0xC797 3D ROP pipeline before 0x902D reads the render target!
    s->push[s->count++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_WAIT_FOR_IDLE, 1u);
    s->push[s->count++] = 0u;

    // 2. Bind 0x902D on subchannel 3 + configure DST/SRC (with L1+L2 cache invalidation) + blit!
    auto st = nvFermi2dEmitBindObject610(s);
    if (st != NV_GSP_RM610_OK) return st;
    st = nvFermi2dEmitSetDstSurface610(s, dstPrimeLinearBgra8);
    if (st != NV_GSP_RM610_OK) return st;
    st = nvFermi2dEmitSetSrcSurface610(s, src3dRenderTarget, true);
    if (st != NV_GSP_RM610_OK) return st;
    const NVFermi2dBlitRect610 rect = {
        0u, 0u, src3dRenderTarget->width, src3dRenderTarget->height,
        0u, 0u, dstPrimeLinearBgra8->width, dstPrimeLinearBgra8->height,
        bilinearFilterIfScaled
    };
    st = nvFermi2dEmitBlitCopyOrScale610(s, src3dRenderTarget, dstPrimeLinearBgra8, &rect);
    if (st != NV_GSP_RM610_OK) return st;

    // 3. Flush 0x902D 2D engine before stream completion semaphore!
    s->push[s->count++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_2D_SUBCHANNEL, NV_902D_WAIT_FOR_IDLE, 1u);
    s->push[s->count++] = 0u;
    return NV_GSP_RM610_OK;
}

#endif // NV_AMPERE_3D_LOGIC_A2C610_HPP
