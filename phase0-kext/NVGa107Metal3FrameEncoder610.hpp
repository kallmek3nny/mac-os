// SPDX-License-Identifier: MIT
// GA107 610.57.04 Unified Metal-3-Style Multi-Engine Frame Encoder across
// Ampere Compute (0xC7C0), Ampere 3D (0xC797), and Ampere Copy Engine (0xC7B5):
//   1. Compute Prepass (0xC7C0):
//        TIC/TSC pool & bindless CB binding + shader/texture cache barriers +
//        CWD ref-counter/SKED/PCAS2 graph dispatch + optional MME atomic counter
//   2. Metal 3 3D Render Pass (0xC797):
//        Hardware ZCULL bank plan & region config + Metal UPPER_LEFT window/clip +
//        per-MRT color compression + programmable MSAA sample positions + inline
//        4x4 MVP constant-buffer upload & VP/FP bind + predicated render enable +
//        per-stream instancing & baseVertex/baseInstance + compact instanced
//        indexed draw + optional 3D MME atomic counter
//   3. PRIME Present Blit (0xC7B5):
//        Optional zero-source constant VRAM clear + 2D RGBA8 -> BGRA8(A=0xFF)
//        hardware swizzle copy to macOS IOSurface scanout buffer + 64-bit 4-word
//        PTIMER timestamped timeline semaphore release with non-blocking IRQ.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_METAL3_FRAME_ENCODER610_HPP
#define NV_GA107_METAL3_FRAME_ENCODER610_HPP

#include "NVAmpereComputeCacheGraph610.hpp"
#include "NVAmpereZcullMme610.hpp"
#include "NVAmpereConstBufWindow610.hpp"
#include "NVAmpereInstancedMsaaCond610.hpp"
#include "NVAmpereCeRemapSem610.hpp"

#define NV_GA107_COMPUTE_STREAM_MAX_DWORDS             64u
#define NV_GA107_CE_PRESENT_STREAM_MAX_DWORDS          64u

struct NVGa107ComputeStream610 {
    NVU32 push[NV_GA107_COMPUTE_STREAM_MAX_DWORDS];
    NVU32 count;
};

struct NVGa107CePresentStream610 {
    NVU32 push[NV_GA107_CE_PRESENT_STREAM_MAX_DWORDS];
    NVU32 count;
};

struct NVGa107ComputePrepassDesc610 {
    NVGspWprU64 samplerPoolVa49;
    NVU32 samplerMaxIndex;
    NVGspWprU64 headerPoolVa49;
    NVU32 headerMaxIndex;
    NVU32 bindlessCbSlot;
    NVU32 cwdRefSelect;
    NVU32 cwdRefValue16;
    NVGspWprU64 qmdGpuVa40;
    NVU32 pcas2Action;
    NVU32 pcas2Select;
    NVU32 pcas2OffsetMinusOne;
    NVGspWprU64 atomicCounterVa49; // 0 = skip compute MME atomic increment
};

struct NVGa107Metal3RenderPassDesc610 {
    NVU32 widthPixels;
    NVU32 heightPixels;
    NVU32 depthLayers;
    NVGspWprU64 zcullStorageVa40;
    NVU32 mrtColorCompressionMask8;
    NVU32 msaaMode;
    NVAmpereSamplePos610 msaaSamplePos[16];
    NVGspWprU64 mvpConstBufVa40;
    NVU32 mvpConstBufSizeBytes;
    NVU32 mvpMatrixDwords[16];
    NVU32 renderEnableMode;
    NVGspWprU64 predicateVa40;
    NVU32 instancedStreamIndex;
    NVU32 instanceFrequencyDivisor;
    NVU32 baseVertex;
    NVU32 baseInstance;
    NVU32 indexFmt;
    NVU32 firstIndex;
    NVU32 indexCount;
    NVU32 topology;
    NVU32 instanceCount;
    NVGspWprU64 drawCounterVa49; // 0 = skip 3D MME atomic increment
};

struct NVGa107PrimePresentDesc610 {
    NVGspWprU64 clearTargetVa49;    // 0 = skip constant VRAM clear
    NVU32 clearPixelCount;
    NVU32 clearPatternRgba;
    NVGspWprU64 srcRgbaVa49;
    NVU32 srcPitchBytes;
    NVGspWprU64 dstBgraScanoutVa49;
    NVU32 dstPitchBytes;
    NVU32 widthPixels;
    NVU32 heightPixels;
    bool forceOpaqueAlpha;
    NVGspWprU64 timelineSemVa49;
    NVGspWprU64 timelineValue64;
    bool signalIrq;
};

// Encode complete Ampere 0xC7C0 Compute Prepass (pool bind + cache barriers + PCAS2 dispatch + optional MME atomic).
static inline NVGspRm610Status nvGa107EncodeComputePrepass610(
    const NVGa107ComputePrepassDesc610 *desc,
    NVGa107ComputeStream610 *streamOut)
{
    if (!desc || !streamOut) return NV_GSP_RM610_ERR_ARGUMENT;
    streamOut->count = 0u;

    NVU32 n = 0u;
    auto st = nvC7c0BuildTexSamplerPoolBindPush610(
        desc->samplerPoolVa49, desc->samplerMaxIndex,
        desc->headerPoolVa49, desc->headerMaxIndex, desc->bindlessCbSlot,
        streamOut->push + streamOut->count, NV_GA107_COMPUTE_STREAM_MAX_DWORDS - streamOut->count, &n);
    if (st != NV_GSP_RM610_OK) return st;
    streamOut->count += n;

    st = nvC7c0BuildShaderCacheInvalidatePush610(
        NV_C7C0_INV_CACHE_INSTRUCTION | NV_C7C0_INV_CACHE_DATA | NV_C7C0_INV_CACHE_FLUSH_DATA | NV_C7C0_INV_CACHE_CONSTANT,
        streamOut->push + streamOut->count, NV_GA107_COMPUTE_STREAM_MAX_DWORDS - streamOut->count, &n);
    if (st != NV_GSP_RM610_OK) return st;
    streamOut->count += n;

    st = nvC7c0BuildTexSamplerCacheInvalidatePush610(
        false, 0u,
        streamOut->push + streamOut->count, NV_GA107_COMPUTE_STREAM_MAX_DWORDS - streamOut->count, &n);
    if (st != NV_GSP_RM610_OK) return st;
    streamOut->count += n;

    st = nvC7c0BuildCwdPcas2GraphActionPush610(
        desc->cwdRefSelect, desc->cwdRefValue16, false,
        desc->qmdGpuVa40, desc->pcas2Action, desc->pcas2Select, desc->pcas2OffsetMinusOne,
        streamOut->push + streamOut->count, NV_GA107_COMPUTE_STREAM_MAX_DWORDS - streamOut->count, &n);
    if (st != NV_GSP_RM610_OK) return st;
    streamOut->count += n;

    if (desc->atomicCounterVa49 != 0ull) {
        st = nvC7c0BuildMmeAtomicReductionPush610(
            desc->atomicCounterVa49, 3u /* INC */, false, true, true,
            streamOut->push + streamOut->count, NV_GA107_COMPUTE_STREAM_MAX_DWORDS - streamOut->count, &n);
        if (st != NV_GSP_RM610_OK) return st;
        streamOut->count += n;
    }
    return NV_GSP_RM610_OK;
}

// Encode complete Ampere 0xC797 Metal 3 Render Pass into NVAmpere3dStream610 (ready for fenced GR0 submit!).
static inline NVGspRm610Status nvGa107EncodeMetal3RenderPass610(
    const NVGa107ZcullInfo610 *zcullInfo,
    const NVGa107Metal3RenderPassDesc610 *desc,
    NVAmpere3dStream610 *streamOut,
    NVAmpereZcullPlan610 *zcullPlanOut)
{
    if (!zcullInfo || !desc || !streamOut) return NV_GSP_RM610_ERR_ARGUMENT;
    nvAmpere3dStreamReset(streamOut);

    NVAmpereZcullPlan610 plan = {};
    if (!nvAmpereComputeZcullPlan610(zcullInfo, desc->widthPixels, desc->heightPixels, desc->depthLayers, &plan))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (zcullPlanOut) *zcullPlanOut = plan;

    auto st = nvC797EmitZcullRegionConfig(
        streamOut, &plan, desc->zcullStorageVa40, 0u, NV_C797_ZCULL_FMT_ZS_16X16_4X4, true);
    if (st != NV_GSP_RM610_OK) return st;

    const NVAmpereWindowClipConfig610 winCfg = {
        0u, 0u, 0u, 0u, desc->widthPixels, desc->heightPixels,
        NV_C797_WINDOW_ORIGIN_UPPER_LEFT, false, true
    };
    st = nvC797EmitWindowAndSurfaceClip(streamOut, &winCfg);
    if (st != NV_GSP_RM610_OK) return st;

    st = nvC797EmitColorCompressionMask(streamOut, desc->mrtColorCompressionMask8);
    if (st != NV_GSP_RM610_OK) return st;

    st = nvC797EmitMsaaRasterAndSamplePositions(streamOut, desc->msaaMode, desc->msaaSamplePos);
    if (st != NV_GSP_RM610_OK) return st;

    st = nvC797EmitConstBufInlineUpload(
        streamOut, desc->mvpConstBufVa40, desc->mvpConstBufSizeBytes, 0u, desc->mvpMatrixDwords, 16u);
    if (st != NV_GSP_RM610_OK) return st;

    st = nvC797EmitConstBufBindGroup(streamOut, NV_C797_STAGE_GROUP_VERTEX, 0u, true);
    if (st != NV_GSP_RM610_OK) return st;
    st = nvC797EmitConstBufBindGroup(streamOut, NV_C797_STAGE_GROUP_FRAGMENT, 0u, true);
    if (st != NV_GSP_RM610_OK) return st;

    st = nvC797EmitRenderEnablePredicate(
        streamOut, desc->renderEnableMode, desc->predicateVa40, false, NV_C797_RENDER_OVERRIDE_USE_ENABLE);
    if (st != NV_GSP_RM610_OK) return st;

    st = nvC797EmitVertexStreamInstance(
        streamOut, desc->instancedStreamIndex,
        desc->instanceFrequencyDivisor != 0u, desc->instanceFrequencyDivisor);
    if (st != NV_GSP_RM610_OK) return st;

    st = nvC797EmitGlobalBaseVertexInstance(streamOut, desc->baseVertex, desc->baseInstance);
    if (st != NV_GSP_RM610_OK) return st;

    st = nvC797EmitInstancedIndexBufferDraw(
        streamOut, desc->indexFmt, desc->firstIndex, desc->indexCount, desc->topology, desc->instanceCount);
    if (st != NV_GSP_RM610_OK) return st;

    if (desc->drawCounterVa49 != 0ull) {
        st = nvC797EmitMmeDmaAtomicReduction(
            streamOut, desc->drawCounterVa49, NV_C797_MME_RED_OP_INC, false, true, true);
        if (st != NV_GSP_RM610_OK) return st;
    }
    return NV_GSP_RM610_OK;
}

// Encode complete Ampere 0xC7B5 PRIME Present Blit (optional clear + RGBA8->BGRA8 swizzle + 64-bit PTIMER timeline fence).
static inline NVGspRm610Status nvGa107EncodePrimePresentBlit610(
    const NVGa107PrimePresentDesc610 *desc,
    NVGa107CePresentStream610 *streamOut)
{
    if (!desc || !streamOut || desc->timelineValue64 == 0ull)
        return NV_GSP_RM610_ERR_ARGUMENT;
    streamOut->count = 0u;

    NVU32 n = 0u;
    if (desc->clearTargetVa49 != 0ull) {
        const auto st = nvC7b5BuildConstantFillPush610(
            desc->clearTargetVa49, desc->clearPixelCount, false, desc->clearPatternRgba, 0u,
            streamOut->push + streamOut->count, NV_GA107_CE_PRESENT_STREAM_MAX_DWORDS - streamOut->count, &n);
        if (st != NV_GSP_RM610_OK) return st;
        streamOut->count += n;
    }

    const NVAmpereCeRemapSpec610 swizzle = {
        NV_C7B5_REMAP_SRC_Z,
        NV_C7B5_REMAP_SRC_Y,
        NV_C7B5_REMAP_SRC_X,
        desc->forceOpaqueAlpha ? NV_C7B5_REMAP_CONST_A : NV_C7B5_REMAP_SRC_W,
        1u, 4u, 4u, 0xffu, 0u
    };
    auto st = nvC7b5BuildSwizzleCopyPush610(
        desc->srcRgbaVa49, desc->srcPitchBytes,
        desc->dstBgraScanoutVa49, desc->dstPitchBytes,
        desc->widthPixels, desc->heightPixels, &swizzle,
        streamOut->push + streamOut->count, NV_GA107_CE_PRESENT_STREAM_MAX_DWORDS - streamOut->count, &n);
    if (st != NV_GSP_RM610_OK) return st;
    streamOut->count += n;

    st = nvC7b5BuildSem64ReleasePush610(
        desc->timelineSemVa49, desc->timelineValue64, true, desc->signalIrq,
        streamOut->push + streamOut->count, NV_GA107_CE_PRESENT_STREAM_MAX_DWORDS - streamOut->count, &n);
    if (st != NV_GSP_RM610_OK) return st;
    streamOut->count += n;

    return NV_GSP_RM610_OK;
}

#endif // NV_GA107_METAL3_FRAME_ENCODER610_HPP
