// SPDX-License-Identifier: MIT
// GA107 (RTX 3050 Mobile) fixed-width IOUserClient selector ABI and pure
// host-testable transport dispatcher wired directly into NVGa107GpuRuntime610.
//
// Design:
//   - Fixed-width explicit-padding structs with compile-time static_assert size
//     pins so userspace (macOS clang) and kernel (-mkernel) share byte-identical
//     layouts with zero pointer-width ambiguity.
//   - Strict selector table validation: rejects unknown selectors (>= 8),
//     mismatched input/output struct byte sizes, null pointers, and non-zero
//     reserved fields (forward-compatibility + uninitialized-stack guard).
//   - Dispatches validated calls directly into NVGa107GpuRuntime610 for
//     status/event queries, copy-engine submission, compute SM 8.6 context init,
//     and fenced QMD compute dispatch (buffer registration/unregistration require
//     caller-supplied IOKit DMA page lists so userspace cannot forge physical
//     addresses!).
//
// Dependency-free: no IOKit headers, no heap allocation, no direct MMIO.

#ifndef NV_GA107_USER_CLIENT_TRANSPORT_HPP
#define NV_GA107_USER_CLIENT_TRANSPORT_HPP

#include "NVGa107GpuRuntime610.hpp"

#define NV_GA107_UC_ABI_VERSION              1u
#define NV_GA107_UC_SELECTOR_COUNT           8u

enum NVGa107UcSelector : NVU32 {
    NV_GA107_UC_SEL_GET_STATUS        = 0u,
    NV_GA107_UC_SEL_REGISTER_BUFFER   = 1u,
    NV_GA107_UC_SEL_UNREGISTER_BUFFER = 2u,
    NV_GA107_UC_SEL_COPY_BUFFERS      = 3u,
    NV_GA107_UC_SEL_INIT_COMPUTE      = 4u,
    NV_GA107_UC_SEL_DISPATCH_COMPUTE  = 5u,
    NV_GA107_UC_SEL_GET_EVENT_SUMMARY = 6u,
    NV_GA107_UC_SEL_POP_POST_EVENT    = 7u
};

enum NVGa107UcStatus : NVU32 {
    NV_GA107_UC_OK               = 0u,
    NV_GA107_UC_ERR_SELECTOR     = 1u,
    NV_GA107_UC_ERR_SIZE         = 2u,
    NV_GA107_UC_ERR_ARGUMENT     = 3u,
    NV_GA107_UC_ERR_RESERVED     = 4u,
    NV_GA107_UC_ERR_DISABLED     = 5u,
    NV_GA107_UC_ERR_RUNTIME      = 6u
};

// ---------------------------------------------------------------------------
// 1. Fixed-width ABI payload structures (explicit padding, identical across
//    Apple clang -mkernel, MSVC x64, and GCC x64)
// ---------------------------------------------------------------------------

struct NVGa107UcStatusOut {
    NVU32 abiVersion;
    NVU32 flags; // bit0=coreReady, bit1=ceReady, bit2=computeReady, bit3=computeCtxInit,
                 // bit4=lockdown, bit5=rcFaulted, bit6=recoveryReq, bit7=fatalGspEvent
    NVU32 activeBuffers;
    NVU32 quarantinedBuffers;
    NVU32 ceCompletedJobs;
    NVU32 computeCompletedJobs;
    NVGspWprU64 virtualMemLimit;
    NVGspWprU64 fbLength;
};
static_assert(sizeof(NVGa107UcStatusOut) == 40u, "NVGa107UcStatusOut size drift");

struct NVGa107UcRegisterBufferIn {
    NVGspWprU64 lengthBytes;
    NVU32 flags;    // bit0=isVidmem, bit1=nonContiguous, bits[3:2]=coherency (0..2)
    NVU32 reserved; // must be 0
};
static_assert(sizeof(NVGa107UcRegisterBufferIn) == 16u, "NVGa107UcRegisterBufferIn size drift");

struct NVGa107UcRegisterBufferOut {
    NVU32 runtimeStatus;
    NVU32 slot;
    NVGspWprU64 gpuVa;
    NVGspWprU64 lengthBytes;
};
static_assert(sizeof(NVGa107UcRegisterBufferOut) == 24u, "NVGa107UcRegisterBufferOut size drift");

struct NVGa107UcUnregisterBufferIn {
    NVU32 slot;
    NVU32 reserved; // must be 0
};
static_assert(sizeof(NVGa107UcUnregisterBufferIn) == 8u, "NVGa107UcUnregisterBufferIn size drift");

struct NVGa107UcSimpleOut {
    NVU32 runtimeStatus;
    NVU32 detailStatus;
};
static_assert(sizeof(NVGa107UcSimpleOut) == 8u, "NVGa107UcSimpleOut size drift");

struct NVGa107UcCopyBuffersIn {
    NVU32 srcSlot;
    NVU32 dstSlot;
    NVGspWprU64 srcOffset;
    NVGspWprU64 dstOffset;
    NVU32 copyBytes;
    NVU32 pushSlot;
    NVU32 pushOffsetBytes;
    NVU32 fenceSlot;
    NVGspWprU64 fenceOffset;
    NVU32 reserved0; // must be 0
    NVU32 reserved1; // must be 0
};
static_assert(sizeof(NVGa107UcCopyBuffersIn) == 56u, "NVGa107UcCopyBuffersIn size drift");

struct NVGa107UcInitComputeIn {
    NVGspWprU64 sharedWindowGpuVa;
    NVGspWprU64 localWindowGpuVa;
    NVGspWprU64 localMemoryGpuVa;
    NVGspWprU64 localMemoryNonThrottledBytes;
    NVU32 maxSmCount;
    NVU32 spaVersion;
    NVU32 pushSlot;
    NVU32 pushOffsetBytes;
    NVU32 fenceSlot;
    NVU32 reserved; // must be 0
    NVGspWprU64 fenceOffset;
};
static_assert(sizeof(NVGa107UcInitComputeIn) == 64u, "NVGa107UcInitComputeIn size drift");

struct NVGa107UcDispatchComputeIn {
    NVU32 qmdSlot;
    NVU32 pushSlot;
    NVGspWprU64 qmdOffset;
    NVU32 pushOffsetBytes;
    NVU32 fenceSlot;
    NVGspWprU64 fenceOffset;
    NVU32 reserved0; // must be 0
    NVU32 reserved1; // must be 0
};
static_assert(sizeof(NVGa107UcDispatchComputeIn) == 40u, "NVGa107UcDispatchComputeIn size drift");

struct NVGa107UcSubmitOut {
    NVU32 runtimeStatus;
    NVU32 submitStatus;
    NVGspWprU64 observedFenceValue;
    NVU32 channelPoisoned;
    NVU32 reserved;
};
static_assert(sizeof(NVGa107UcSubmitOut) == 24u, "NVGa107UcSubmitOut size drift");

struct NVGa107UcEventSummaryOut {
    NVU32 totalEvents;
    NVU32 rcTriggeredCount;
    NVU32 mmuFaultQueuedCount;
    NVU32 osErrorLogCount;
    NVU32 flags; // bit0=lockdown, bit1=rcFaulted, bit2=recoveryReq, bit3=fatalGspEvent
    NVU32 fatalEventFunction;
    NVU32 lastRcEngineType;
    NVU32 lastRcChid;
    NVU32 lastRcExceptType;
    NVU32 lastXidExceptType;
    NVGspWprU64 lastRcMmuFaultAddr;
    NVU32 lastXidChid;
    NVU32 pendingPostEvents;
    char lastXidText[NV_GSP_EVENT610_XID_TEXT_CAPACITY];
};
static_assert(sizeof(NVGa107UcEventSummaryOut) == 312u, "NVGa107UcEventSummaryOut size drift");

struct NVGa107UcPopPostEventOut {
    NVU32 hasEvent;
    NVU32 remainingCount;
    NVU32 hClient;
    NVU32 hEvent;
    NVU32 notifyIndex;
    NVU32 data;
    NVU32 info16;
    NVU32 status;
    NVU32 eventDataSize;
    NVU32 bNotifyList;
};
static_assert(sizeof(NVGa107UcPopPostEventOut) == 40u, "NVGa107UcPopPostEventOut size drift");

// ---------------------------------------------------------------------------
// 2. Selector table & strict ABI validator
// ---------------------------------------------------------------------------

struct NVGa107UcSelectorSpec {
    NVU32 selector;
    NVU32 expectedInBytes;
    NVU32 expectedOutBytes;
    bool requiresWritePrivilege;
};

static inline bool nvGa107UcLookupSelector(NVU32 selector, NVGa107UcSelectorSpec *out)
{
    if (!out) return false;
    static const NVGa107UcSelectorSpec kTable[NV_GA107_UC_SELECTOR_COUNT] = {
        {NV_GA107_UC_SEL_GET_STATUS,        0u,                                 sizeof(NVGa107UcStatusOut),         false},
        {NV_GA107_UC_SEL_REGISTER_BUFFER,   sizeof(NVGa107UcRegisterBufferIn),  sizeof(NVGa107UcRegisterBufferOut), true},
        {NV_GA107_UC_SEL_UNREGISTER_BUFFER, sizeof(NVGa107UcUnregisterBufferIn),sizeof(NVGa107UcSimpleOut),         true},
        {NV_GA107_UC_SEL_COPY_BUFFERS,      sizeof(NVGa107UcCopyBuffersIn),     sizeof(NVGa107UcSubmitOut),         true},
        {NV_GA107_UC_SEL_INIT_COMPUTE,      sizeof(NVGa107UcInitComputeIn),     sizeof(NVGa107UcSubmitOut),         true},
        {NV_GA107_UC_SEL_DISPATCH_COMPUTE,  sizeof(NVGa107UcDispatchComputeIn), sizeof(NVGa107UcSubmitOut),         true},
        {NV_GA107_UC_SEL_GET_EVENT_SUMMARY, 0u,                                 sizeof(NVGa107UcEventSummaryOut),   false},
        {NV_GA107_UC_SEL_POP_POST_EVENT,    0u,                                 sizeof(NVGa107UcPopPostEventOut),   false},
    };
    if (selector >= NV_GA107_UC_SELECTOR_COUNT) return false;
    *out = kTable[selector];
    return true;
}

static inline NVGa107UcStatus nvGa107UcValidateCall(
    NVU32 selector,
    const void *inBuf, NVU32 inBytes,
    void *outBuf, NVU32 outBytes,
    bool callerMayWrite,
    NVGa107UcSelectorSpec *specOut)
{
    NVGa107UcSelectorSpec spec = {};
    if (!nvGa107UcLookupSelector(selector, &spec))
        return NV_GA107_UC_ERR_SELECTOR;
    if (inBytes != spec.expectedInBytes || outBytes != spec.expectedOutBytes)
        return NV_GA107_UC_ERR_SIZE;
    if ((spec.expectedInBytes && !inBuf) || (spec.expectedOutBytes && !outBuf))
        return NV_GA107_UC_ERR_ARGUMENT;
    if (spec.requiresWritePrivilege && !callerMayWrite)
        return NV_GA107_UC_ERR_DISABLED;
    if (specOut) *specOut = spec;
    return NV_GA107_UC_OK;
}

// ---------------------------------------------------------------------------
// 3. Direct runtime dispatcher (read-only queries + CE/Compute execution)
// ---------------------------------------------------------------------------

struct NVGa107UcDispatchContext610 {
    NVGa107GpuRuntime610 *rt;
    const NVGspRpc610Io *rmIo;
    const NVGspRunTiming *rmTiming;
    const NVGspRpc610Budget *rmBudget;
    unsigned char *shared;
    NVU32 sharedCapacity;
    NVGspRmBootstrap610Workspace *workspace;
    const NVGspCeSubmitIo610 *ceIo;
    const NVGspRunTiming *ceTiming;
    const NVGspCeSubmitIo610 *computeIo;
    const NVGspRunTiming *computeTiming;
    const NVGspCeSubmitBudget610 *hwBudget;
    bool callerMayWrite;
};

static inline void nvGa107UcFillStatusOut(const NVGa107GpuRuntime610 *rt, NVGa107UcStatusOut *out)
{
    NVGa107UcStatusOut s = {};
    s.abiVersion = NV_GA107_UC_ABI_VERSION;
    if (rt->coreReady) s.flags |= (1u << 0);
    if (rt->ceChannelReady) s.flags |= (1u << 1);
    if (rt->computeChannelReady) s.flags |= (1u << 2);
    if (rt->computeContextInitialized) s.flags |= (1u << 3);
    if (rt->events.lockdownEngaged) s.flags |= (1u << 4);
    if (rt->events.rcFaulted) s.flags |= (1u << 5);
    if (rt->events.recoveryActionRequired) s.flags |= (1u << 6);
    if (rt->events.fatalGspEventObserved) s.flags |= (1u << 7);
    for (NVU32 i = 0u; i < NV_GA107_RUNTIME_MAX_BUFFERS; ++i) {
        if (rt->buffers[i].active) {
            ++s.activeBuffers;
            if (rt->buffers[i].quarantined) ++s.quarantinedBuffers;
        }
    }
    s.ceCompletedJobs = rt->ceSubmit.completedJobs;
    s.computeCompletedJobs = rt->computeSubmit.completedJobs;
    s.virtualMemLimit = rt->virtualMemLimit;
    s.fbLength = rt->staticInfo.fbLength;
    *out = s;
}

static inline void nvGa107UcFillEventSummaryOut(
    const NVGa107GpuRuntime610 *rt, NVGa107UcEventSummaryOut *out)
{
    NVGa107UcEventSummaryOut e = {};
    e.totalEvents = rt->events.totalEvents;
    e.rcTriggeredCount = rt->events.rcTriggeredCount;
    e.mmuFaultQueuedCount = rt->events.mmuFaultQueuedCount;
    e.osErrorLogCount = rt->events.osErrorLogCount;
    if (rt->events.lockdownEngaged) e.flags |= (1u << 0);
    if (rt->events.rcFaulted) e.flags |= (1u << 1);
    if (rt->events.recoveryActionRequired) e.flags |= (1u << 2);
    if (rt->events.fatalGspEventObserved) e.flags |= (1u << 3);
    e.fatalEventFunction = rt->events.fatalEventFunction;
    e.lastRcEngineType = rt->events.lastRc.nv2080EngineType;
    e.lastRcChid = rt->events.lastRc.chid;
    e.lastRcExceptType = rt->events.lastRc.exceptType;
    e.lastRcMmuFaultAddr = rt->events.lastRc.mmuFaultAddr;
    e.lastXidExceptType = rt->events.lastOsError.exceptType;
    e.lastXidChid = rt->events.lastOsError.chid;
    e.pendingPostEvents = rt->events.postRingCount;
    for (NVU32 i = 0u; i < NV_GSP_EVENT610_XID_TEXT_CAPACITY - 1u; ++i)
        e.lastXidText[i] = rt->events.lastOsError.errString[i];
    e.lastXidText[NV_GSP_EVENT610_XID_TEXT_CAPACITY - 1u] = 0;
    *out = e;
}

// Dispatch selectors 0, 2, 3, 4, 5, 6, 7 directly into NVGa107GpuRuntime610.
// (Selector 1, REGISTER_BUFFER, requires kernel-owned IOKit DMA page lists and
// is handled by the IOKit UserClient shell calling nvGa107UcValidateCall +
// NVGa107PagedDma + nvGa107RuntimeRegisterBuffer610 so userspace can never
// supply raw physical addresses.)
static inline NVGa107UcStatus nvGa107UcDispatchRuntimeCall610(
    const NVGa107UcDispatchContext610 *ctx,
    NVU32 selector,
    const void *inBuf, NVU32 inBytes,
    void *outBuf, NVU32 outBytes)
{
    if (!ctx || !ctx->rt) return NV_GA107_UC_ERR_ARGUMENT;
    const auto v = nvGa107UcValidateCall(
        selector, inBuf, inBytes, outBuf, outBytes, ctx->callerMayWrite, nullptr);
    if (v != NV_GA107_UC_OK) return v;

    switch (selector) {
    case NV_GA107_UC_SEL_GET_STATUS:
        nvGa107UcFillStatusOut(ctx->rt, static_cast<NVGa107UcStatusOut *>(outBuf));
        return NV_GA107_UC_OK;

    case NV_GA107_UC_SEL_REGISTER_BUFFER:
        // Must go through kernel DMA backing allocation (never trust userspace phys addrs).
        return NV_GA107_UC_ERR_ARGUMENT;

    case NV_GA107_UC_SEL_UNREGISTER_BUFFER: {
        const auto *in = static_cast<const NVGa107UcUnregisterBufferIn *>(inBuf);
        if (in->reserved != 0u) return NV_GA107_UC_ERR_RESERVED;
        if (!ctx->rmIo || !ctx->rmTiming || !ctx->rmBudget || !ctx->shared || !ctx->workspace)
            return NV_GA107_UC_ERR_ARGUMENT;
        NVGspRmTeardown610Result td = {};
        const auto st = nvGa107RuntimeUnregisterBuffer610(
            ctx->rt, ctx->rmIo, ctx->rmTiming, ctx->rmBudget,
            ctx->shared, ctx->sharedCapacity, ctx->workspace, in->slot, &td);
        auto *out = static_cast<NVGa107UcSimpleOut *>(outBuf);
        out->runtimeStatus = static_cast<NVU32>(st);
        out->detailStatus = td.lastRmStatus;
        return st == NV_RT610_OK ? NV_GA107_UC_OK : NV_GA107_UC_ERR_RUNTIME;
    }

    case NV_GA107_UC_SEL_COPY_BUFFERS: {
        const auto *in = static_cast<const NVGa107UcCopyBuffersIn *>(inBuf);
        if (in->reserved0 != 0u || in->reserved1 != 0u) return NV_GA107_UC_ERR_RESERVED;
        if (!ctx->ceIo || !ctx->ceTiming || !ctx->hwBudget) return NV_GA107_UC_ERR_ARGUMENT;
        NVGspCeSubmitResult610 sub = {};
        const auto st = nvGa107RuntimeCopyBuffers610(
            ctx->rt, ctx->ceIo, ctx->ceTiming, ctx->hwBudget,
            in->srcSlot, in->srcOffset, in->dstSlot, in->dstOffset, in->copyBytes,
            in->pushSlot, in->pushOffsetBytes, in->fenceSlot, in->fenceOffset, &sub);
        auto *out = static_cast<NVGa107UcSubmitOut *>(outBuf);
        *out = {};
        out->runtimeStatus = static_cast<NVU32>(st);
        out->submitStatus = static_cast<NVU32>(sub.status);
        out->observedFenceValue = sub.observedFenceValue;
        out->channelPoisoned = sub.channelPoisoned ? 1u : 0u;
        return st == NV_RT610_OK ? NV_GA107_UC_OK : NV_GA107_UC_ERR_RUNTIME;
    }

    case NV_GA107_UC_SEL_INIT_COMPUTE: {
        const auto *in = static_cast<const NVGa107UcInitComputeIn *>(inBuf);
        if (in->reserved != 0u) return NV_GA107_UC_ERR_RESERVED;
        if (!ctx->computeIo || !ctx->computeTiming || !ctx->hwBudget) return NV_GA107_UC_ERR_ARGUMENT;
        const NVAmpereComputeInitConfig cfg = {
            in->sharedWindowGpuVa, in->localWindowGpuVa, in->localMemoryGpuVa,
            in->localMemoryNonThrottledBytes, in->maxSmCount, in->spaVersion
        };
        NVAmpereComputeDispatchResult610 disp = {};
        const auto st = nvGa107RuntimeInitCompute610(
            ctx->rt, ctx->computeIo, ctx->computeTiming, ctx->hwBudget,
            &cfg, in->pushSlot, in->pushOffsetBytes, in->fenceSlot, in->fenceOffset, &disp);
        auto *out = static_cast<NVGa107UcSubmitOut *>(outBuf);
        *out = {};
        out->runtimeStatus = static_cast<NVU32>(st);
        out->submitStatus = static_cast<NVU32>(disp.status);
        out->observedFenceValue = disp.observedFenceValue;
        out->channelPoisoned = disp.channelPoisoned ? 1u : 0u;
        return st == NV_RT610_OK ? NV_GA107_UC_OK : NV_GA107_UC_ERR_RUNTIME;
    }

    case NV_GA107_UC_SEL_DISPATCH_COMPUTE: {
        const auto *in = static_cast<const NVGa107UcDispatchComputeIn *>(inBuf);
        if (in->reserved0 != 0u || in->reserved1 != 0u) return NV_GA107_UC_ERR_RESERVED;
        if (!ctx->computeIo || !ctx->computeTiming || !ctx->hwBudget) return NV_GA107_UC_ERR_ARGUMENT;
        NVAmpereComputeDispatchResult610 disp = {};
        const auto st = nvGa107RuntimeDispatchCompute610(
            ctx->rt, ctx->computeIo, ctx->computeTiming, ctx->hwBudget,
            in->qmdSlot, in->qmdOffset, in->pushSlot, in->pushOffsetBytes,
            in->fenceSlot, in->fenceOffset, &disp);
        auto *out = static_cast<NVGa107UcSubmitOut *>(outBuf);
        *out = {};
        out->runtimeStatus = static_cast<NVU32>(st);
        out->submitStatus = static_cast<NVU32>(disp.status);
        out->observedFenceValue = disp.observedFenceValue;
        out->channelPoisoned = disp.channelPoisoned ? 1u : 0u;
        return st == NV_RT610_OK ? NV_GA107_UC_OK : NV_GA107_UC_ERR_RUNTIME;
    }

    case NV_GA107_UC_SEL_GET_EVENT_SUMMARY:
        nvGa107UcFillEventSummaryOut(ctx->rt, static_cast<NVGa107UcEventSummaryOut *>(outBuf));
        return NV_GA107_UC_OK;

    case NV_GA107_UC_SEL_POP_POST_EVENT: {
        NVGspPostEvent610 ev = {};
        auto *out = static_cast<NVGa107UcPopPostEventOut *>(outBuf);
        *out = {};
        if (nvGspEventTracker610PopPostEvent(&ctx->rt->events, &ev)) {
            out->hasEvent = 1u;
            out->hClient = ev.hClient;
            out->hEvent = ev.hEvent;
            out->notifyIndex = ev.notifyIndex;
            out->data = ev.data;
            out->info16 = ev.info16;
            out->status = ev.status;
            out->eventDataSize = ev.eventDataSize;
            out->bNotifyList = ev.bNotifyList ? 1u : 0u;
        }
        out->remainingCount = ctx->rt->events.postRingCount;
        return NV_GA107_UC_OK;
    }

    default:
        return NV_GA107_UC_ERR_SELECTOR;
    }
}

#endif // NV_GA107_USER_CLIENT_TRANSPORT_HPP
