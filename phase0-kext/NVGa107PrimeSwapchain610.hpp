// SPDX-License-Identifier: MIT
// GA107 Triple-Buffered Async GPU-to-GPU PRIME Swapchain & Frame Pacing
// Coordinator for Muxless RTX 3050 Mobile -> Tiger Lake Intel eDP Scanout.
//
// Pipeline per frame N (backbuffer slot = N % 3):
//   1. Acquire backbuffer slot: polls retired presents; waits only if slot's
//      previous present ticket is still in flight (triple-buffering avoids
//      CPU stalls while 2 prior frames drain on silicon!).
//   2. 3D Engine (AMPERE_B = 0xC797) renders into backbuffer[slot] and appends
//      clc56f 64-bit TIMELINE_SIGNAL(renderSemVa, frameId, WFI=1, TIMESTAMP=1),
//      submitted async onto the 3D NVGa107InFlightRing610.
//   3. Copy Engine (AMPERE_DMA_COPY_B = 0xC7B5) immediately submits a chained
//      async pushbuffer prefixed with clc56f 64-bit TIMELINE_WAIT(renderSemVa,
//      frameId, SWITCH_TSG=1) -> 0xC7B5 linear copy backbuffer[slot] -> Tiger
//      Lake Intel scanout sink -> TIMELINE_SIGNAL(presentSemVa, frameId, WFI=1,
//      TIMESTAMP=1), with ZERO CPU wait between 3D and CE!
//   4. Poll present completions: authorizes Tiger Lake scanout flip strictly
//      for retired frameIds, tracking live frame-pacing counters.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_PRIME_SWAPCHAIN610_HPP
#define NV_GA107_PRIME_SWAPCHAIN610_HPP

#include "NVAmperePipeline610.hpp"
#include "NVGa107SharedOffload610.hpp"
#include "NVGa107TimelineSched610.hpp"

#define NV_GA107_SWAPCHAIN_BUFFERS                 3u
#define NV_GA107_SWAPCHAIN_CE_SUBCHANNEL           4u
#define NV_GA107_SWAPCHAIN_CE_LAUNCH_FLAGS         (NV_PB_C7B5_LAUNCH_NON_PIPELINED | NV_PB_C7B5_LAUNCH_FLUSH_ENABLE | NV_PB_C7B5_LAUNCH_SRC_PITCH | NV_PB_C7B5_LAUNCH_DST_PITCH | NV_PB_C7B5_LAUNCH_DISABLE_PLC)
#define NV_GA107_SWAPCHAIN_CE_CHAIN_DWORDS         (NV_C56F_TIMELINE_OP_DWORDS + NV_PB_COPY_WORDS_PER_LAUNCH + NV_C56F_TIMELINE_OP_DWORDS)

enum NVGa107SwapchainStatus610 : NVU32 {
    NV_SWAP610_OK              = 0u,
    NV_SWAP610_ERR_ARGUMENT    = 1u,
    NV_SWAP610_ERR_STATE       = 2u,
    NV_SWAP610_ERR_QUARANTINED = 3u,
    NV_SWAP610_ERR_SUBMIT      = 4u,
    NV_SWAP610_ERR_TIMEOUT     = 5u,
    NV_SWAP610_ERR_BUSY        = 6u
};

struct NVGa107SwapchainBackbuffer610 {
    NVGspWprU64 gpuVa;          // 40-bit GDDR6 RT0 VA (256B aligned)
    NVGspWprU64 renderPushVa;   // 40-bit 3D pushbuffer VA for this slot
    NVU32 renderPushOffset;
    NVGspWprU64 presentPushVa;  // 40-bit CE pushbuffer VA for this slot
    NVU32 presentPushOffset;
    NVGspWprU64 lastPresentFrameId; // 0 if idle/retired
    bool inFlight;
};

struct NVGa107SwapchainConfig610 {
    NVU32 width;
    NVU32 height;
    NVU32 strideBytes;
    NVU32 colorFormat;
    NVGspWprU64 renderSemGpuVa;   // 40-bit, 16B aligned (64-bit value + 64-bit PTIMER)
    NVGspWprU64 presentSemGpuVa;  // 40-bit, 16B aligned
    NVU32 gpFifoEntries3d;
    NVU32 workSubmitToken3d;
    NVU32 gpFifoEntriesCe;
    NVU32 workSubmitTokenCe;
    NVGa107SharedSinkTarget610 intelSink;
    NVGa107SwapchainBackbuffer610 buffers[NV_GA107_SWAPCHAIN_BUFFERS];
};

struct NVGa107PrimeSwapchain610 {
    bool initialized;
    bool quarantined;
    NVU32 width;
    NVU32 height;
    NVU32 strideBytes;
    NVU32 colorFormat;
    NVGspWprU64 frameBytes;
    NVGspWprU64 renderSemGpuVa;
    NVGspWprU64 presentSemGpuVa;
    NVGa107SharedSinkTarget610 intelSink;
    NVGa107SwapchainBackbuffer610 buffers[NV_GA107_SWAPCHAIN_BUFFERS];
    NVGa107InFlightRing610 ring3d;
    NVGa107InFlightRing610 ringCe;
    NVU32 nextAcquireSlot;
    NVGspWprU64 nextFrameId;
    NVGspWprU64 highestRetiredPresentFrameId;
    NVU32 framesSubmitted;
    NVU32 framesPresented;
    NVU32 cpuWaitStalls;
};

struct NVGa107SwapchainPresentReport610 {
    NVGspWprU64 frameId;
    NVU32 backbufferIndex;
    NVGspWprU64 renderTicket;
    NVGspWprU64 presentTicket;
    NVGspWprU64 highestFlipAuthorizedFrameId;
    bool intelFlipAuthorizedNow;
};

static inline NVGa107SwapchainStatus610 nvGa107PrimeSwapchainInit610(
    NVGa107PrimeSwapchain610 *sc, const NVGa107SwapchainConfig610 *cfg)
{
    if (!sc || !cfg) return NV_SWAP610_ERR_ARGUMENT;
    *sc = {};
    if (!cfg->width || !cfg->height || !cfg->strideBytes ||
        cfg->strideBytes < cfg->width * 4u || (cfg->strideBytes & 255u) != 0u ||
        !cfg->intelSink.peerMappingValidated || cfg->intelSink.widthPixels != cfg->width ||
        cfg->intelSink.heightPixels != cfg->height || cfg->intelSink.strideBytes != cfg->strideBytes)
        return NV_SWAP610_ERR_ARGUMENT;

    const NVGspWprU64 fBytes = static_cast<NVGspWprU64>(cfg->strideBytes) * cfg->height;
    if (!fBytes || fBytes > cfg->intelSink.sinkCapacityBytes || fBytes > 0xffffffffull)
        return NV_SWAP610_ERR_ARGUMENT;
    if (!nvAmpereComputeVa40Valid(cfg->renderSemGpuVa, 16ull, 16u) ||
        !nvAmpereComputeVa40Valid(cfg->presentSemGpuVa, 16ull, 16u) ||
        cfg->renderSemGpuVa == cfg->presentSemGpuVa)
        return NV_SWAP610_ERR_ARGUMENT;

    for (NVU32 i = 0u; i < NV_GA107_SWAPCHAIN_BUFFERS; ++i) {
        const auto &b = cfg->buffers[i];
        if (!nvAmpereComputeVa40Valid(b.gpuVa, fBytes, 256u) ||
            !nvAmpereComputeVa40Valid(b.renderPushVa, 1024ull, 4u) ||
            !nvAmpereComputeVa40Valid(b.presentPushVa, 256ull, 4u))
            return NV_SWAP610_ERR_ARGUMENT;
        for (NVU32 j = 0u; j < i; ++j) {
            if (b.gpuVa == cfg->buffers[j].gpuVa) return NV_SWAP610_ERR_ARGUMENT;
        }
    }

    if (nvGa107InFlightRingInit610(&sc->ring3d, cfg->gpFifoEntries3d, cfg->workSubmitToken3d,
                                   NV_GA107_SWAPCHAIN_BUFFERS) != NV_SCHED610_OK ||
        nvGa107InFlightRingInit610(&sc->ringCe, cfg->gpFifoEntriesCe, cfg->workSubmitTokenCe,
                                   NV_GA107_SWAPCHAIN_BUFFERS) != NV_SCHED610_OK)
        return NV_SWAP610_ERR_ARGUMENT;

    sc->width = cfg->width;
    sc->height = cfg->height;
    sc->strideBytes = cfg->strideBytes;
    sc->colorFormat = cfg->colorFormat;
    sc->frameBytes = fBytes;
    sc->renderSemGpuVa = cfg->renderSemGpuVa;
    sc->presentSemGpuVa = cfg->presentSemGpuVa;
    sc->intelSink = cfg->intelSink;
    for (NVU32 i = 0u; i < NV_GA107_SWAPCHAIN_BUFFERS; ++i) {
        sc->buffers[i] = cfg->buffers[i];
        sc->buffers[i].lastPresentFrameId = 0ull;
        sc->buffers[i].inFlight = false;
    }
    sc->nextFrameId = 1ull;
    sc->initialized = true;
    return NV_SWAP610_OK;
}

// Poll both 3D & CE hardware timelines, release retired backbuffers, and report
// the highest retired frameId authorized for Tiger Lake scanout flip!
static inline NVGa107SwapchainStatus610 nvGa107PrimeSwapchainPollPresent610(
    NVGa107PrimeSwapchain610 *sc,
    const NVGspCeSubmitIo610 *io3d,
    const NVGspCeSubmitIo610 *ioCe,
    NVGspWprU64 *highestAuthorizedFrameOut)
{
    if (!sc || !io3d || !ioCe) return NV_SWAP610_ERR_ARGUMENT;
    if (highestAuthorizedFrameOut) *highestAuthorizedFrameOut = 0ull;
    if (!sc->initialized) return NV_SWAP610_ERR_STATE;

    (void)nvGa107InFlightPollRetired610(&sc->ring3d, io3d, nullptr);
    NVU32 newlyRetired = 0u;
    const auto stCe = nvGa107InFlightPollRetired610(&sc->ringCe, ioCe, &newlyRetired);
    if (stCe != NV_SCHED610_OK) return NV_SWAP610_ERR_SUBMIT;

    const NVGspWprU64 done = sc->ringCe.completedTimelineValue;
    if (done > sc->highestRetiredPresentFrameId)
        sc->highestRetiredPresentFrameId = done;
    sc->framesPresented = sc->ringCe.totalRetired;

    for (NVU32 i = 0u; i < NV_GA107_SWAPCHAIN_BUFFERS; ++i) {
        if (sc->buffers[i].inFlight && sc->buffers[i].lastPresentFrameId <= done)
            sc->buffers[i].inFlight = false;
    }
    if (highestAuthorizedFrameOut)
        *highestAuthorizedFrameOut = sc->highestRetiredPresentFrameId;
    return NV_SWAP610_OK;
}

// Acquire next backbuffer slot (0..2). If that slot is still in flight on CE,
// performs a bounded wait ONLY on that slot's prior present ticket!
static inline NVGa107SwapchainStatus610 nvGa107PrimeSwapchainAcquire610(
    NVGa107PrimeSwapchain610 *sc,
    const NVGspCeSubmitIo610 *io3d,
    const NVGspCeSubmitIo610 *ioCe,
    const NVGspRunTiming *timingCe,
    const NVGspCeSubmitBudget610 *budgetCe,
    NVU32 *slotIndexOut)
{
    if (!sc || !io3d || !ioCe || !timingCe || !budgetCe || !slotIndexOut)
        return NV_SWAP610_ERR_ARGUMENT;
    *slotIndexOut = 0u;
    if (!sc->initialized) return NV_SWAP610_ERR_STATE;
    if (sc->quarantined || sc->ring3d.faulted || sc->ringCe.faulted)
        return NV_SWAP610_ERR_QUARANTINED;

    const auto pst = nvGa107PrimeSwapchainPollPresent610(sc, io3d, ioCe, nullptr);
    if (pst != NV_SWAP610_OK) return pst;

    const NVU32 idx = sc->nextAcquireSlot;
    if (sc->buffers[idx].inFlight) {
        ++sc->cpuWaitStalls;
        const auto wst = nvGa107InFlightWaitForTimeline610(
            &sc->ringCe, ioCe, timingCe, budgetCe, sc->buffers[idx].lastPresentFrameId);
        if (wst != NV_SCHED610_OK) {
            sc->quarantined = true;
            return (wst == NV_SCHED610_ERR_TIMEOUT) ? NV_SWAP610_ERR_TIMEOUT : NV_SWAP610_ERR_QUARANTINED;
        }
        (void)nvGa107PrimeSwapchainPollPresent610(sc, io3d, ioCe, nullptr);
    }

    *slotIndexOut = idx;
    return NV_SWAP610_OK;
}

// Build the GPU-to-GPU chained CE PRIME offload pushbuffer:
//   [0..5]   clc56f TIMELINE_WAIT(renderSemVa >= frameId, SWITCH_TSG=1)
//   [6..16]  0xC7B5 Copy Engine DMA: backbuffer -> Intel scanout sink (11 dwords)
//   [17..22] clc56f TIMELINE_SIGNAL(presentSemVa = frameId, WFI=1, TIMESTAMP=1).
static inline bool nvGa107BuildChainedPrimeCopyPush610(
    NVGspWprU64 renderSemGpuVa, NVGspWprU64 presentSemGpuVa, NVGspWprU64 frameId,
    NVGspWprU64 srcBackbufferVa, NVGspWprU64 dstIntelSinkVa, NVU32 copyBytes,
    NVU32 outDwords[NV_GA107_SWAPCHAIN_CE_CHAIN_DWORDS])
{
    if (!outDwords || !copyBytes) return false;
    if (!nvC56fEmitTimelineWait64(renderSemGpuVa, frameId, true, outDwords + 0u)) return false;

    // 0xC7B5 linear copy (subchannel 4, 9 dwords matching NVPushbuffer.hpp):
    //   OFFSET_IN_UPPER/LOWER + OFFSET_OUT_UPPER/LOWER (5) + LINE_LENGTH_IN (2) + LAUNCH_DMA (2)
    NVU32 p = NV_C56F_TIMELINE_OP_DWORDS;
    outDwords[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_GA107_SWAPCHAIN_CE_SUBCHANNEL, NV_PB_C7B5_OFFSET_IN_UPPER, 4u);
    outDwords[p++] = static_cast<NVU32>((srcBackbufferVa >> 32) & NV_PB_C7B5_OFFSET_UPPER_MASK);
    outDwords[p++] = static_cast<NVU32>(srcBackbufferVa & 0xffffffffull);
    outDwords[p++] = static_cast<NVU32>((dstIntelSinkVa >> 32) & NV_PB_C7B5_OFFSET_UPPER_MASK);
    outDwords[p++] = static_cast<NVU32>(dstIntelSinkVa & 0xffffffffull);
    outDwords[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_GA107_SWAPCHAIN_CE_SUBCHANNEL, NV_PB_C7B5_LINE_LENGTH_IN, 1u);
    outDwords[p++] = copyBytes;
    outDwords[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_GA107_SWAPCHAIN_CE_SUBCHANNEL, NV_PB_C7B5_LAUNCH_DMA, 1u);
    outDwords[p++] = NV_GA107_SWAPCHAIN_CE_LAUNCH_FLAGS;

    return nvC56fEmitTimelineSignal64(presentSemGpuVa, frameId, true, true, outDwords + p);
}

// Submit Frame N on 3D (async) + immediately chain Copy-Engine PRIME offload
// waiting on GPU hardware timeline `renderSemVa >= frameId` (zero CPU wait!).
static inline NVGa107SwapchainStatus610 nvGa107PrimeSwapchainSubmitFrame610(
    NVGa107PrimeSwapchain610 *sc,
    NVU32 backbufferIdx,
    const NVAmpereTexturedRenderPass610 *passTemplate,
    const NVGspCeSubmitIo610 *io3d, const NVGspRunTiming *timing3d,
    const NVGspCeSubmitIo610 *ioCe, const NVGspRunTiming *timingCe,
    NVGa107SwapchainPresentReport610 *out)
{
    if (!sc || !passTemplate || !io3d || !timing3d || !ioCe || !timingCe || !out)
        return NV_SWAP610_ERR_ARGUMENT;
    *out = {};
    if (!sc->initialized) return NV_SWAP610_ERR_STATE;
    if (sc->quarantined || sc->ring3d.faulted || sc->ringCe.faulted)
        return NV_SWAP610_ERR_QUARANTINED;
    if (backbufferIdx >= NV_GA107_SWAPCHAIN_BUFFERS || sc->buffers[backbufferIdx].inFlight)
        return NV_SWAP610_ERR_BUSY;

    const NVGspWprU64 frameId = sc->nextFrameId;
    auto &bb = sc->buffers[backbufferIdx];

    // 1. Compose 3D textured render pass targeting backbuffer[backbufferIdx] +
    //    append clc56f 64-bit TIMELINE_SIGNAL(renderSemVa, frameId, WFI=1, TIMESTAMP=1)!
    NVAmpereTexturedRenderPass610 pass = *passTemplate;
    pass.rt0 = {bb.gpuVa, sc->width, sc->height, sc->strideBytes, sc->colorFormat};
    NVAmpere3dStream610 stream = {};
    if (nvAmpere3dComposeTexturedRenderPass610(&pass, &stream) != NV_GSP_RM610_OK)
        return NV_SWAP610_ERR_ARGUMENT;
    if (stream.count + NV_C56F_TIMELINE_OP_DWORDS > NV_C797_STREAM_MAX_DWORDS)
        return NV_SWAP610_ERR_ARGUMENT;
    if (!nvC56fEmitTimelineSignal64(sc->renderSemGpuVa, frameId, true, true, stream.push + stream.count))
        return NV_SWAP610_ERR_ARGUMENT;
    stream.count += NV_C56F_TIMELINE_OP_DWORDS;

    // 2. Build chained CE PRIME offload pushbuffer: WAIT(3D=frameId) -> DMA -> SIGNAL(CE=frameId)!
    NVU32 cePush[NV_GA107_SWAPCHAIN_CE_CHAIN_DWORDS] = {};
    if (!nvGa107BuildChainedPrimeCopyPush610(
            sc->renderSemGpuVa, sc->presentSemGpuVa, frameId,
            bb.gpuVa, sc->intelSink.peerDmaAddress, static_cast<NVU32>(sc->frameBytes), cePush))
        return NV_SWAP610_ERR_ARGUMENT;

    // 3. Submit 3D frame async, then immediately submit chained CE offload async!
    NVGspWprU64 renderTicket = 0ull, presentTicket = 0ull;
    const auto st3d = nvGa107InFlightSubmitAsync610(
        &sc->ring3d, io3d, timing3d, stream.push, stream.count,
        bb.renderPushVa, bb.renderPushOffset, 0ull, &renderTicket);
    if (st3d != NV_SCHED610_OK) {
        if (sc->ring3d.faulted) sc->quarantined = true;
        return NV_SWAP610_ERR_SUBMIT;
    }

    const auto stCe = nvGa107InFlightSubmitAsync610(
        &sc->ringCe, ioCe, timingCe, cePush, NV_GA107_SWAPCHAIN_CE_CHAIN_DWORDS,
        bb.presentPushVa, bb.presentPushOffset, renderTicket, &presentTicket);
    if (stCe != NV_SCHED610_OK) {
        // 3D frame already rang doorbell -> quarantine swapchain conservatively!
        sc->quarantined = true;
        return NV_SWAP610_ERR_SUBMIT;
    }

    bb.lastPresentFrameId = frameId;
    bb.inFlight = true;
    sc->nextFrameId = frameId + 1ull;
    sc->nextAcquireSlot = (backbufferIdx + 1u) % NV_GA107_SWAPCHAIN_BUFFERS;
    ++sc->framesSubmitted;

    NVGspWprU64 highestAuth = 0ull;
    (void)nvGa107PrimeSwapchainPollPresent610(sc, io3d, ioCe, &highestAuth);

    out->frameId = frameId;
    out->backbufferIndex = backbufferIdx;
    out->renderTicket = renderTicket;
    out->presentTicket = presentTicket;
    out->highestFlipAuthorizedFrameId = highestAuth;
    out->intelFlipAuthorizedNow = (highestAuth >= frameId);
    return NV_SWAP610_OK;
}

// Drain all in-flight presents before destroying backbuffers/swapchain.
static inline NVGa107SwapchainStatus610 nvGa107PrimeSwapchainDrain610(
    NVGa107PrimeSwapchain610 *sc,
    const NVGspCeSubmitIo610 *io3d,
    const NVGspCeSubmitIo610 *ioCe,
    const NVGspRunTiming *timingCe,
    const NVGspCeSubmitBudget610 *budgetCe)
{
    if (!sc || !io3d || !ioCe || !timingCe || !budgetCe) return NV_SWAP610_ERR_ARGUMENT;
    if (!sc->initialized) return NV_SWAP610_ERR_STATE;
    if (sc->quarantined) return NV_SWAP610_ERR_QUARANTINED;
    if (sc->framesSubmitted == 0u) return NV_SWAP610_OK;

    const NVGspWprU64 lastFrame = sc->nextFrameId - 1ull;
    const auto wst = nvGa107InFlightWaitForTimeline610(
        &sc->ringCe, ioCe, timingCe, budgetCe, lastFrame);
    if (wst != NV_SCHED610_OK) {
        sc->quarantined = true;
        return (wst == NV_SCHED610_ERR_TIMEOUT) ? NV_SWAP610_ERR_TIMEOUT : NV_SWAP610_ERR_QUARANTINED;
    }
    (void)nvGa107PrimeSwapchainPollPresent610(sc, io3d, ioCe, nullptr);
    return NV_SWAP610_OK;
}

#endif // NV_GA107_PRIME_SWAPCHAIN610_HPP
