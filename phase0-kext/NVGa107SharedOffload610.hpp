// SPDX-License-Identifier: MIT
// GA107 (RTX 3050 Mobile) -> Tiger Lake Intel iGPU Shared-Surface PRIME Offload
// Bridge connecting NVGa107GpuRuntime610 (Copy-Engine 0xC7B5) directly into
// NvIntelSharedCopyLifetime.hpp and NvIntelSharedSurfaceHandoff.hpp.
//
// Because the target laptop is muxless (GA107 VBIOS DCB declares zero display
// paths; internal eDP is wired strictly to Tiger Lake), every rendered GA107
// frame reaches the screen by copying linear BGRA8/XRGB8888 pixels via Copy
// Engine (0xC7B5) into an Intel-published peer DMA scanout sink, waiting for
// the ordered tracking semaphore fence, and evaluating the exact NVIDIA ->
// Intel ownership handoff contract BEFORE authorizing Intel GGTT/plane flip.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct MMIO.

#ifndef NV_GA107_SHARED_OFFLOAD610_HPP
#define NV_GA107_SHARED_OFFLOAD610_HPP

#include "NVGa107GpuRuntime610.hpp"
#include "NvIntelSharedSurfaceHandoff.hpp"

#define NV_GA107_OFFLOAD_LINEAR_STRIDE_ALIGN   64u
#define NV_GA107_OFFLOAD_PEER_PAGE_ALIGN       4096u
#define NV_GA107_OFFLOAD_BGRA8_BPP             4u
#define NV_GA107_OFFLOAD_MAX_FRAME_BYTES       (64u * 1024u * 1024u)

struct NVGa107SharedSinkTarget610 {
    NVGspWprU64 peerDmaAddress;     // 4 KiB-aligned GA107-domain IOVA of Intel sink
    NVGspWprU64 sinkCapacityBytes;  // mapped byte extent of Intel sink
    NVU32 widthPixels;
    NVU32 heightPixels;
    NVU32 strideBytes;              // >= width * 4, multiple of 64 (Tiger Lake plane rule)
    NVU32 bytesPerPixel;            // must be 4 (BGRA8 / XRGB8888)
    NVGspWprU64 allocationToken;    // opaque non-zero shared backing identity
    NVGspWprU64 contentGeneration;  // opaque non-zero frame generation token
    bool peerMappingValidated;      // true only after GA107 IOMapper peer-map succeeded
};

struct NVGa107SharedOffloadResult610 {
    NVGa107RuntimeStatus610 status;
    NVU32 frameBytes;
    NVGspCeSubmitResult610 ceSubmit;
    NVIntelCopyU32 copyLifetimeVerdict;
    NvIntelSharedCopyLifetimePlan copyLifetime;
    NVIntelHandoffU32 handoffVerdict;
    NvIntelSharedSurfaceHandoffPlan handoff;
    bool intelFlipAuthorized;
};

static inline bool nvGa107OffloadComputeFrameBytes610(
    const NVGa107SharedSinkTarget610 *target, NVU32 *frameBytesOut)
{
    if (!target || !frameBytesOut) return false;
    *frameBytesOut = 0u;
    if (!target->widthPixels || !target->heightPixels ||
        target->bytesPerPixel != NV_GA107_OFFLOAD_BGRA8_BPP)
        return false;
    if ((target->strideBytes & (NV_GA107_OFFLOAD_LINEAR_STRIDE_ALIGN - 1u)) != 0u)
        return false;
    const NVGspWprU64 minRow = static_cast<NVGspWprU64>(target->widthPixels) *
                               static_cast<NVGspWprU64>(target->bytesPerPixel);
    if (static_cast<NVGspWprU64>(target->strideBytes) < minRow)
        return false;
    const NVGspWprU64 total = static_cast<NVGspWprU64>(target->strideBytes) *
                              static_cast<NVGspWprU64>(target->heightPixels);
    if (!total || total > NV_GA107_OFFLOAD_MAX_FRAME_BYTES || total > target->sinkCapacityBytes)
        return false;
    if (!target->peerDmaAddress ||
        (target->peerDmaAddress & (NV_GA107_OFFLOAD_PEER_PAGE_ALIGN - 1u)) != 0ull ||
        total - 1ull > ~0ull - target->peerDmaAddress)
        return false;
    if (!target->allocationToken || !target->contentGeneration)
        return false;
    *frameBytesOut = static_cast<NVU32>(total);
    return true;
}

// Copy one linear BGRA8 frame from a registered GA107 GPU buffer (`srcSlot`)
// directly into an Intel-published shared scanout sink via Copy Engine (0xC7B5),
// await the ordered tracking semaphore fence, and evaluate both
// nvIntelSharedCopyLifetimePlan and nvIntelSharedSurfaceHandoffPlan before
// returning `intelFlipAuthorized`.
static inline NVGa107RuntimeStatus610 nvGa107OffloadFrameToIntelSink610(
    NVGa107GpuRuntime610 *rt,
    const NVGspCeSubmitIo610 *ceIo,
    const NVGspRunTiming *timing,
    const NVGspCeSubmitBudget610 *budget,
    NVU32 srcSlot, NVGspWprU64 srcOffset,
    NVU32 pushSlot, NVU32 pushOffsetBytes,
    NVU32 fenceSlot, NVGspWprU64 fenceOffset,
    const NVGa107SharedSinkTarget610 *target,
    NVGa107SharedOffloadResult610 *out)
{
    if (!out) return NV_RT610_ERR_ARGUMENT;
    NVGa107SharedOffloadResult610 res = {};
    res.status = NV_RT610_NOT_ATTEMPTED;
    res.copyLifetimeVerdict = NV_INTEL_COPY_ERR_SEQUENCE;
    res.handoffVerdict = NV_INTEL_HANDOFF_ERR_COPY_CONTRACT;

    if (!rt || !ceIo || !timing || !budget || !target) {
        res.status = NV_RT610_ERR_ARGUMENT;
        *out = res;
        return res.status;
    }
    if (!rt->initialized || !rt->ceChannelReady || !target->peerMappingValidated) {
        res.status = NV_RT610_ERR_STATE;
        *out = res;
        return res.status;
    }
    if (!nvGspEventTracker610SubmissionAllowed(&rt->events)) {
        res.status = NV_RT610_ERR_EVENT_BLOCKED;
        *out = res;
        return res.status;
    }

    NVU32 frameBytes = 0u;
    if (!nvGa107OffloadComputeFrameBytes610(target, &frameBytes)) {
        res.status = NV_RT610_ERR_BOUNDS;
        *out = res;
        return res.status;
    }
    res.frameBytes = frameBytes;

    if (srcSlot >= NV_GA107_RUNTIME_MAX_BUFFERS ||
        pushSlot >= NV_GA107_RUNTIME_MAX_BUFFERS ||
        fenceSlot >= NV_GA107_RUNTIME_MAX_BUFFERS) {
        res.status = NV_RT610_ERR_BAD_SLOT;
        *out = res;
        return res.status;
    }
    auto &bSrc = rt->buffers[srcSlot];
    auto &bPush = rt->buffers[pushSlot];
    auto &bFence = rt->buffers[fenceSlot];
    if (!bSrc.active || !bPush.active || !bFence.active) {
        res.status = NV_RT610_ERR_BAD_SLOT;
        *out = res;
        return res.status;
    }
    if (bSrc.quarantined || bPush.quarantined || bFence.quarantined) {
        res.status = NV_RT610_ERR_QUARANTINED;
        *out = res;
        return res.status;
    }
    if (!nvGa107RuntimeRangeFits610(bSrc.mapping.length, srcOffset, frameBytes) ||
        !nvGa107RuntimeRangeFits610(bPush.mapping.length, pushOffsetBytes, NV_CE_SUBMIT610_FENCED_COPY_BYTES) ||
        !nvGa107RuntimeRangeFits610(bFence.mapping.length, fenceOffset, 4ull)) {
        res.status = NV_RT610_ERR_BOUNDS;
        *out = res;
        return res.status;
    }

    const NVGspWprU64 completedBefore = rt->ceSubmit.completedFenceValue;
    const NVGspCeSubmitJob610 job = {
        bSrc.mapping.gpuVa + srcOffset,
        target->peerDmaAddress,
        frameBytes,
        bPush.mapping.gpuVa + pushOffsetBytes,
        pushOffsetBytes,
        bFence.mapping.gpuVa + fenceOffset
    };
    const auto subSt = nvGspCeSubmitAndWait610(
        &rt->ceChannel, &rt->ceSubmit, ceIo, timing, budget, &job, &res.ceSubmit);

    if (rt->ceSubmit.faulted || res.ceSubmit.channelPoisoned) {
        bSrc.quarantined = true;
        bPush.quarantined = true;
        bFence.quarantined = true;
    }

    // Feed exact observed execution evidence into the production lifetime & handoff contracts.
    NvIntelSharedCopyProgress cp = {};
    cp.peerMappingValidated = target->peerMappingValidated;
    cp.channelSubmitReady = rt->ceChannel.readiness.submitReady;
    cp.completedBeforeSubmission = completedBefore;
    cp.maxCredibleCompletionJump = rt->ceChannel.gpFifoEntries;

    if (subSt == NV_CE_SUBMIT610_OBSERVED_COMPLETE) {
        cp.copySubmissionPublished = res.ceSubmit.gpPutPublished;
        cp.trackingFencePublishedAfterCopy = res.ceSubmit.doorbellIssued;
        cp.boundedCompletionWaitUsed = true;
        cp.boundedCompletionWaitFinished = true;
        cp.completionPayloadReadSucceeded = true;
        cp.completionWaitTimedOut = false;
        cp.submittedTrackingValue = res.ceSubmit.targetFenceValue;
        cp.observedCompletionPayload = static_cast<NVU32>(res.ceSubmit.observedFenceValue & 0xffffffffull);
    } else if (res.ceSubmit.gpPutPublished) {
        // Published to hardware but did not retire cleanly -> uncertain quarantine!
        cp.copySubmissionPublished = true;
        cp.trackingFencePublishedAfterCopy = true;
        cp.boundedCompletionWaitUsed = true;
        cp.boundedCompletionWaitFinished = true;
        cp.completionPayloadReadSucceeded = false;
        cp.completionWaitTimedOut = true;
        cp.submittedTrackingValue = res.ceSubmit.targetFenceValue;
    }

    res.copyLifetimeVerdict = nvIntelSharedCopyLifetimePlan(cp, &res.copyLifetime);
    if (nvIntelSharedCopyLifetimeSucceeded(res.copyLifetimeVerdict)) {
        const NvIntelSharedSurfaceIdentity id = {target->allocationToken, target->contentGeneration};
        NvIntelSharedSurfaceHandoffProgress hp = {};
        hp.sharedSurfaceIdentity = id;
        hp.copyCompletionIdentity = id;
        hp.intelTargetIdentity = id;
        res.handoffVerdict = nvIntelSharedSurfaceHandoffPlan(
            &res.copyLifetime, &hp, nullptr, &res.handoff);
    }

    res.intelFlipAuthorized =
        subSt == NV_CE_SUBMIT610_OBSERVED_COMPLETE &&
        res.copyLifetimeVerdict == NV_INTEL_COPY_OK &&
        res.copyLifetime.completionProven &&
        res.handoffVerdict == NV_INTEL_HANDOFF_OK &&
        res.handoff.intelHandoffAuthorized &&
        res.handoff.intelMappingMayBegin &&
        !res.handoff.quarantineSharedBacking &&
        !res.handoff.quarantinePeerMapping;

    if (subSt == NV_CE_SUBMIT610_DISABLED) {
        res.status = NV_RT610_DISABLED;
    } else if (subSt == NV_CE_SUBMIT610_OBSERVED_COMPLETE && res.intelFlipAuthorized) {
        res.status = NV_RT610_OK;
    } else {
        res.status = NV_RT610_ERR_SUBMIT;
    }
    *out = res;
    return res.status;
}

#endif // NV_GA107_SHARED_OFFLOAD610_HPP
