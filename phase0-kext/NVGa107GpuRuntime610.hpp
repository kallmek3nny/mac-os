// SPDX-License-Identifier: MIT
// Unified GA107 (RTX 3050 Mobile) 610.57.04 GPU Engine Runtime Orchestrator.
//
// Connects every verified post-GSP_INIT_DONE layer into one cohesive, zero-heap,
// callback-driven runtime object:
//   - NVGspRpc610Session (live 610 RPC transport)
//   - NVGspEventTracker610 (async Xid / RC / MMU fault / lockdown / fatal gate)
//   - NVGspRmBootstrap610 (core RM handles: Root/Device/Subdevice/VASpace/CopyTSG)
//   - NVGspMemory610 (NV01_MEMORY_VIRTUAL 0x70 + 32-slot client GPU buffer table)
//   - NVGspCeChannel610 + NVGspCeSubmitRunner610 (Copy-Engine 0xC7B5 channel & runner)
//   - NVAmpereCompute610 (Compute-Engine 0xC7C0 SM 8.6 channel, init & QMD runner)
//
// Safety invariants enforced by construction:
//   1. Submissions are gated on nvGspEventTracker610SubmissionAllowed(&rt->events).
//   2. Buffer copies and compute QMD dispatches validate slot ownership, bounds,
//      and alignment against the registered GPU buffer table before hardware I/O.
//   3. Compute QMD launch requires prior fenced C7C0 SM 8.6 context init.
//   4. Any fault or timeout that poisons a channel quarantines every referenced
//      buffer slot; quarantined buffers and channels stay pinned through teardown
//      (preventing DMA use-after-free).
//   5. Reverse-order teardown: Compute channel -> Copy channel -> unmap/free
//      buffers -> NV01_MEMORY_VIRTUAL -> core RM handles.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct MMIO.

#ifndef NV_GA107_GPU_RUNTIME610_HPP
#define NV_GA107_GPU_RUNTIME610_HPP

#include "NVAmpereCompute610.hpp"
#include "NVGspEvents610.hpp"
#include "NVGspMemory610.hpp"

#define NV_GA107_RUNTIME_MAX_BUFFERS           32u
#define NV_GA107_RUNTIME_HANDLE_MEM_BASE       0xcaf10000u

enum NVGa107RuntimeStatus610 {
    NV_RT610_NOT_ATTEMPTED = 0,
    NV_RT610_OK,
    NV_RT610_DISABLED,
    NV_RT610_ERR_ARGUMENT,
    NV_RT610_ERR_STATE,
    NV_RT610_ERR_EVENT_BLOCKED,
    NV_RT610_ERR_TABLE_FULL,
    NV_RT610_ERR_BAD_SLOT,
    NV_RT610_ERR_BOUNDS,
    NV_RT610_ERR_QUARANTINED,
    NV_RT610_ERR_RM,
    NV_RT610_ERR_SUBMIT
};

struct NVGa107RuntimeBufferSlot610 {
    bool active;
    bool quarantined;
    NVU32 hClass;
    NVGspGpuMapping610 mapping;
};

struct NVGa107GpuRuntime610 {
    bool initialized;
    bool coreReady;
    bool virtualMemAllocated;
    bool ceChannelReady;
    bool computeChannelReady;
    bool computeContextInitialized;

    NVGspRpc610Session session;
    NVGspEventTracker610 events;
    NVGspRmCoreHandles610 core;
    NVGspStaticInfo610 staticInfo;

    NVU32 hVirtualMem;
    NVGspWprU64 virtualMemLimit;
    NVU32 nextMemoryHandle;

    NVGspCeChannel610State ceChannel;
    NVGspCeSubmitState610 ceSubmit;

    NVAmpereComputeChannelState610 computeChannel;
    NVGspCeSubmitState610 computeSubmit;

    NVGa107RuntimeBufferSlot610 buffers[NV_GA107_RUNTIME_MAX_BUFFERS];
};

static inline void nvGa107RuntimeInit610(
    NVGa107GpuRuntime610 *rt,
    const NVGspRpc610Session *liveSession,
    NVU32 hVirtualMem)
{
    if (!rt) return;
    *rt = {};
    if (!liveSession || !liveSession->active || liveSession->faulted || !hVirtualMem) return;
    rt->session = *liveSession;
    nvGspEventTracker610Init(&rt->events);
    rt->hVirtualMem = hVirtualMem;
    rt->nextMemoryHandle = NV_GA107_RUNTIME_HANDLE_MEM_BASE;
    nvGspCeSubmitStateInit610(&rt->ceSubmit, liveSession->lastClockSample);
    nvGspCeSubmitStateInit610(&rt->computeSubmit, liveSession->lastClockSample);
    rt->initialized = true;
}

static inline bool nvGa107RuntimeRangeFits610(
    NVGspWprU64 bufLen, NVGspWprU64 offset, NVGspWprU64 bytes)
{
    return bytes > 0ull && offset <= bufLen && bytes <= bufLen - offset;
}

// Bootstrap core RM handles (Root/Device/Subdevice/VASpace/CopyTSG) and
// allocate the runtime's NV01_MEMORY_VIRTUAL (0x70) virtual VA context.
static inline NVGa107RuntimeStatus610 nvGa107RuntimeBootstrapCore610(
    NVGa107GpuRuntime610 *rt,
    const NVGspRpc610Io *io,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    const NVGspRmBootstrap610Config *coreCfg,
    NVGspRmBootstrap610Workspace *workspace,
    NVGspRmBootstrap610Result *coreOut,
    NVU32 *virtualRmStatusOut)
{
    if (!rt || !io || !timing || !budget || !shared || !coreCfg || !workspace || !coreOut)
        return NV_RT610_ERR_ARGUMENT;
    if (!rt->initialized || rt->coreReady) return NV_RT610_ERR_STATE;
    if (!nvGspEventTracker610SubmissionAllowed(&rt->events)) return NV_RT610_ERR_EVENT_BLOCKED;

    const auto bst = nvGspBootstrapGa107RmCore610(
        &rt->session, io, timing, budget, shared, sharedCapacity, coreCfg, workspace, coreOut);
    rt->core = coreOut->handles;
    rt->staticInfo = coreOut->staticInfo;
    if (bst == NV_GSP_RM610_DISABLED) return NV_RT610_DISABLED;
    if (bst != NV_GSP_RM610_OK) return NV_RT610_ERR_RM;

    NVGspWprU64 vLimit = 0ull;
    NVU32 vRmSt = 0u;
    NVGspRpc610CallResult vRpc = {};
    const auto vst = nvGspRmAllocVirtualMemory610(
        &rt->session, io, timing, budget, shared, sharedCapacity, workspace,
        rt->core.hClient, rt->core.hDevice, rt->hVirtualMem, rt->core.hVaspace,
        0ull, 0ull, &vLimit, &vRmSt, &vRpc);
    if (virtualRmStatusOut) *virtualRmStatusOut = vRmSt;
    if (vst == NV_GSP_RM610_DISABLED) return NV_RT610_DISABLED;
    if (vst != NV_GSP_RM610_OK) return NV_RT610_ERR_RM;

    rt->virtualMemAllocated = true;
    rt->virtualMemLimit = vLimit;
    rt->coreReady = true;
    return NV_RT610_OK;
}

// Register a host sysmem or VRAM physical page list into the runtime's virtual
// VA space via atomic ALLOC_MEMORY (fn=4) + MAP_MEMORY_DMA (fn=14).
static inline NVGa107RuntimeStatus610 nvGa107RuntimeRegisterBuffer610(
    NVGa107GpuRuntime610 *rt,
    const NVGspRpc610Io *io,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    unsigned char *allocReqBuf, NVU32 allocReqCapacity,
    NVGspRmBootstrap610Workspace *workspace,
    NVU32 hClass, NVU32 os02Flags, NVGspWprU64 lengthBytes,
    const NVGspWprU64 *pagePhysAddrs, NVU32 pteCount,
    NVU32 mapFlags, NVGspWprU64 requestedGpuVa,
    NVU32 *outSlot, NVGspWprU64 *outGpuVa,
    NVGspMapToGpuVaResult610 *mapOut)
{
    if (!rt || !io || !timing || !budget || !shared || !allocReqBuf || !workspace ||
        !pagePhysAddrs || !outSlot || !outGpuVa || !mapOut)
        return NV_RT610_ERR_ARGUMENT;
    if (!rt->initialized || !rt->coreReady || !rt->virtualMemAllocated)
        return NV_RT610_ERR_STATE;
    if (!nvGspEventTracker610SubmissionAllowed(&rt->events))
        return NV_RT610_ERR_EVENT_BLOCKED;

    NVU32 freeSlot = NV_GA107_RUNTIME_MAX_BUFFERS;
    for (NVU32 i = 0u; i < NV_GA107_RUNTIME_MAX_BUFFERS; ++i) {
        if (!rt->buffers[i].active) { freeSlot = i; break; }
    }
    if (freeSlot == NV_GA107_RUNTIME_MAX_BUFFERS) return NV_RT610_ERR_TABLE_FULL;

    const NVU32 hMem = rt->nextMemoryHandle++;
    const NVGspAllocMemoryList610Input allocIn = {
        rt->core.hClient, rt->core.hDevice, hMem, hClass, os02Flags,
        0u, 0u, lengthBytes, pagePhysAddrs, pteCount
    };
    const auto st = nvGspMapMemoryToGpuVa610(
        &rt->session, io, timing, budget, shared, sharedCapacity,
        allocReqBuf, allocReqCapacity, workspace, &allocIn,
        rt->hVirtualMem, mapFlags, requestedGpuVa, mapOut);
    if (st == NV_GSP_RM610_DISABLED) return NV_RT610_DISABLED;
    if (st != NV_GSP_RM610_OK) return NV_RT610_ERR_RM;

    rt->buffers[freeSlot].active = true;
    rt->buffers[freeSlot].quarantined = false;
    rt->buffers[freeSlot].hClass = hClass;
    rt->buffers[freeSlot].mapping = mapOut->mapping;
    *outSlot = freeSlot;
    *outGpuVa = mapOut->mapping.gpuVa;
    return NV_RT610_OK;
}

// Unmap and free a registered GPU buffer. Refuses quarantined slots so hardware
// DMA in flight after a timeout/fault can never hit freed memory!
static inline NVGa107RuntimeStatus610 nvGa107RuntimeUnregisterBuffer610(
    NVGa107GpuRuntime610 *rt,
    const NVGspRpc610Io *io,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    NVGspRmBootstrap610Workspace *workspace,
    NVU32 slot,
    NVGspRmTeardown610Result *tdOut)
{
    if (!rt || !io || !timing || !budget || !shared || !workspace || !tdOut)
        return NV_RT610_ERR_ARGUMENT;
    if (slot >= NV_GA107_RUNTIME_MAX_BUFFERS || !rt->buffers[slot].active)
        return NV_RT610_ERR_BAD_SLOT;
    if (rt->buffers[slot].quarantined)
        return NV_RT610_ERR_QUARANTINED;

    const auto st = nvGspUnmapAndFreeMemory610(
        &rt->session, io, timing, budget, shared, sharedCapacity,
        workspace, &rt->buffers[slot].mapping, 0u, tdOut);
    if (st == NV_GSP_RM610_DISABLED) return NV_RT610_DISABLED;
    if (st != NV_GSP_RM610_OK) return NV_RT610_ERR_RM;
    rt->buffers[slot] = {};
    return NV_RT610_OK;
}

static inline NVGa107RuntimeStatus610 nvGa107RuntimeBringupCopyChannel610(
    NVGa107GpuRuntime610 *rt,
    const NVGspRpc610Io *io,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    const NVGspCeChannel610Config *cfg,
    NVGspRmBootstrap610Workspace *workspace,
    NVGspCeChannel610Result *out)
{
    if (!rt || !io || !timing || !budget || !shared || !cfg || !workspace || !out)
        return NV_RT610_ERR_ARGUMENT;
    if (!rt->initialized || !rt->coreReady || rt->ceChannelReady)
        return NV_RT610_ERR_STATE;
    if (!nvGspEventTracker610SubmissionAllowed(&rt->events))
        return NV_RT610_ERR_EVENT_BLOCKED;

    const auto st = nvGspBringupGa107CeChannel610(
        &rt->session, io, timing, budget, shared, sharedCapacity,
        &rt->core, cfg, workspace, out);
    rt->ceChannel = out->channel;
    if (st == NV_GSP_RM610_DISABLED) return NV_RT610_DISABLED;
    if (st != NV_GSP_RM610_OK) return NV_RT610_ERR_RM;
    rt->ceChannelReady = true;
    return NV_RT610_OK;
}

static inline NVGa107RuntimeStatus610 nvGa107RuntimeBringupComputeChannel610(
    NVGa107GpuRuntime610 *rt,
    const NVGspRpc610Io *io,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    const NVAmpereComputeChannelConfig610 *cfg,
    NVGspRmBootstrap610Workspace *workspace,
    NVAmpereComputeBringupResult610 *out)
{
    if (!rt || !io || !timing || !budget || !shared || !cfg || !workspace || !out)
        return NV_RT610_ERR_ARGUMENT;
    if (!rt->initialized || !rt->coreReady || rt->computeChannelReady)
        return NV_RT610_ERR_STATE;
    if (!nvGspEventTracker610SubmissionAllowed(&rt->events))
        return NV_RT610_ERR_EVENT_BLOCKED;

    const auto st = nvGspBringupGa107ComputeChannel610(
        &rt->session, io, timing, budget, shared, sharedCapacity,
        &rt->core, cfg, workspace, out);
    rt->computeChannel = out->channel;
    if (st == NV_GSP_RM610_DISABLED) return NV_RT610_DISABLED;
    if (st != NV_GSP_RM610_OK) return NV_RT610_ERR_RM;
    rt->computeChannelReady = true;
    return NV_RT610_OK;
}

// Bounds-checked Copy-Engine (0xC7B5) buffer-to-buffer copy with automatic
// buffer quarantine if the submission poisons the CE channel!
static inline NVGa107RuntimeStatus610 nvGa107RuntimeCopyBuffers610(
    NVGa107GpuRuntime610 *rt,
    const NVGspCeSubmitIo610 *ceIo,
    const NVGspRunTiming *timing,
    const NVGspCeSubmitBudget610 *budget,
    NVU32 srcSlot, NVGspWprU64 srcOffset,
    NVU32 dstSlot, NVGspWprU64 dstOffset,
    NVU32 copyBytes,
    NVU32 pushSlot, NVU32 pushOffsetBytes,
    NVU32 fenceSlot, NVGspWprU64 fenceOffset,
    NVGspCeSubmitResult610 *out)
{
    if (!rt || !ceIo || !timing || !budget || !out) return NV_RT610_ERR_ARGUMENT;
    if (!rt->initialized || !rt->ceChannelReady) return NV_RT610_ERR_STATE;
    if (!nvGspEventTracker610SubmissionAllowed(&rt->events)) return NV_RT610_ERR_EVENT_BLOCKED;
    if (srcSlot >= NV_GA107_RUNTIME_MAX_BUFFERS || dstSlot >= NV_GA107_RUNTIME_MAX_BUFFERS ||
        pushSlot >= NV_GA107_RUNTIME_MAX_BUFFERS || fenceSlot >= NV_GA107_RUNTIME_MAX_BUFFERS)
        return NV_RT610_ERR_BAD_SLOT;

    auto &bSrc = rt->buffers[srcSlot];
    auto &bDst = rt->buffers[dstSlot];
    auto &bPush = rt->buffers[pushSlot];
    auto &bFence = rt->buffers[fenceSlot];
    if (!bSrc.active || !bDst.active || !bPush.active || !bFence.active)
        return NV_RT610_ERR_BAD_SLOT;
    if (bSrc.quarantined || bDst.quarantined || bPush.quarantined || bFence.quarantined)
        return NV_RT610_ERR_QUARANTINED;

    const NVU32 pushBytes = NV_CE_SUBMIT610_FENCED_COPY_BYTES;
    if (!nvGa107RuntimeRangeFits610(bSrc.mapping.length, srcOffset, copyBytes) ||
        !nvGa107RuntimeRangeFits610(bDst.mapping.length, dstOffset, copyBytes) ||
        !nvGa107RuntimeRangeFits610(bPush.mapping.length, pushOffsetBytes, pushBytes) ||
        !nvGa107RuntimeRangeFits610(bFence.mapping.length, fenceOffset, 4ull))
        return NV_RT610_ERR_BOUNDS;

    const NVGspCeSubmitJob610 job = {
        bSrc.mapping.gpuVa + srcOffset,
        bDst.mapping.gpuVa + dstOffset,
        copyBytes,
        bPush.mapping.gpuVa + pushOffsetBytes,
        pushOffsetBytes,
        bFence.mapping.gpuVa + fenceOffset
    };
    const auto st = nvGspCeSubmitAndWait610(
        &rt->ceChannel, &rt->ceSubmit, ceIo, timing, budget, &job, out);
    if (rt->ceSubmit.faulted || out->channelPoisoned) {
        bSrc.quarantined = true;
        bDst.quarantined = true;
        bPush.quarantined = true;
        bFence.quarantined = true;
    }
    if (st == NV_CE_SUBMIT610_DISABLED) return NV_RT610_DISABLED;
    if (st != NV_CE_SUBMIT610_OBSERVED_COMPLETE) return NV_RT610_ERR_SUBMIT;
    return NV_RT610_OK;
}

// One-time fenced C7C0 SM 8.6 compute context initialization.
static inline NVGa107RuntimeStatus610 nvGa107RuntimeInitCompute610(
    NVGa107GpuRuntime610 *rt,
    const NVGspCeSubmitIo610 *compIo,
    const NVGspRunTiming *timing,
    const NVGspCeSubmitBudget610 *budget,
    const NVAmpereComputeInitConfig *cfg,
    NVU32 pushSlot, NVU32 pushOffsetBytes,
    NVU32 fenceSlot, NVGspWprU64 fenceOffset,
    NVAmpereComputeDispatchResult610 *out)
{
    if (!rt || !compIo || !timing || !budget || !cfg || !out) return NV_RT610_ERR_ARGUMENT;
    if (!rt->initialized || !rt->computeChannelReady) return NV_RT610_ERR_STATE;
    if (!nvGspEventTracker610SubmissionAllowed(&rt->events)) return NV_RT610_ERR_EVENT_BLOCKED;
    if (pushSlot >= NV_GA107_RUNTIME_MAX_BUFFERS || fenceSlot >= NV_GA107_RUNTIME_MAX_BUFFERS)
        return NV_RT610_ERR_BAD_SLOT;

    auto &bPush = rt->buffers[pushSlot];
    auto &bFence = rt->buffers[fenceSlot];
    if (!bPush.active || !bFence.active) return NV_RT610_ERR_BAD_SLOT;
    if (bPush.quarantined || bFence.quarantined) return NV_RT610_ERR_QUARANTINED;

    const NVU32 pushBytes = NV_C7C0_FENCED_INIT_PUSH_DWORDS * 4u;
    if (!nvGa107RuntimeRangeFits610(bPush.mapping.length, pushOffsetBytes, pushBytes) ||
        !nvGa107RuntimeRangeFits610(bFence.mapping.length, fenceOffset, 4ull))
        return NV_RT610_ERR_BOUNDS;

    const NVAmpereComputeInitJob610 job = {
        *cfg,
        bPush.mapping.gpuVa + pushOffsetBytes,
        pushOffsetBytes,
        bFence.mapping.gpuVa + fenceOffset
    };
    const auto st = nvAmpereComputeSubmitInitAndWait610(
        &rt->computeChannel, &rt->computeSubmit, compIo, timing, budget, &job, out);
    if (rt->computeSubmit.faulted || out->channelPoisoned) {
        bPush.quarantined = true;
        bFence.quarantined = true;
    }
    if (st == NV_CE_SUBMIT610_DISABLED) return NV_RT610_DISABLED;
    if (st != NV_CE_SUBMIT610_OBSERVED_COMPLETE) return NV_RT610_ERR_SUBMIT;
    rt->computeContextInitialized = true;
    return NV_RT610_OK;
}

// Bounds- and alignment-checked fenced QMD compute dispatch (requires prior C7C0 context init).
static inline NVGa107RuntimeStatus610 nvGa107RuntimeDispatchCompute610(
    NVGa107GpuRuntime610 *rt,
    const NVGspCeSubmitIo610 *compIo,
    const NVGspRunTiming *timing,
    const NVGspCeSubmitBudget610 *budget,
    NVU32 qmdSlot, NVGspWprU64 qmdOffset,
    NVU32 pushSlot, NVU32 pushOffsetBytes,
    NVU32 fenceSlot, NVGspWprU64 fenceOffset,
    NVAmpereComputeDispatchResult610 *out)
{
    if (!rt || !compIo || !timing || !budget || !out) return NV_RT610_ERR_ARGUMENT;
    if (!rt->initialized || !rt->computeChannelReady || !rt->computeContextInitialized)
        return NV_RT610_ERR_STATE;
    if (!nvGspEventTracker610SubmissionAllowed(&rt->events)) return NV_RT610_ERR_EVENT_BLOCKED;
    if (qmdSlot >= NV_GA107_RUNTIME_MAX_BUFFERS ||
        pushSlot >= NV_GA107_RUNTIME_MAX_BUFFERS ||
        fenceSlot >= NV_GA107_RUNTIME_MAX_BUFFERS)
        return NV_RT610_ERR_BAD_SLOT;

    auto &bQmd = rt->buffers[qmdSlot];
    auto &bPush = rt->buffers[pushSlot];
    auto &bFence = rt->buffers[fenceSlot];
    if (!bQmd.active || !bPush.active || !bFence.active) return NV_RT610_ERR_BAD_SLOT;
    if (bQmd.quarantined || bPush.quarantined || bFence.quarantined)
        return NV_RT610_ERR_QUARANTINED;

    const NVU32 pushBytes = NV_C7C0_QMD_DISPATCH_PUSH_DWORDS * 4u;
    if (!nvGa107RuntimeRangeFits610(bQmd.mapping.length, qmdOffset, NV_C7C0_QMD_ALIGNMENT) ||
        !nvGa107RuntimeRangeFits610(bPush.mapping.length, pushOffsetBytes, pushBytes) ||
        !nvGa107RuntimeRangeFits610(bFence.mapping.length, fenceOffset, 4ull))
        return NV_RT610_ERR_BOUNDS;

    const NVAmpereComputeDispatchJob610 job = {
        bQmd.mapping.gpuVa + qmdOffset,
        bPush.mapping.gpuVa + pushOffsetBytes,
        pushOffsetBytes,
        bFence.mapping.gpuVa + fenceOffset
    };
    const auto st = nvAmpereComputeSubmitAndWait610(
        &rt->computeChannel, &rt->computeSubmit, compIo, timing, budget, &job, out);
    if (rt->computeSubmit.faulted || out->channelPoisoned) {
        bQmd.quarantined = true;
        bPush.quarantined = true;
        bFence.quarantined = true;
    }
    if (st == NV_CE_SUBMIT610_DISABLED) return NV_RT610_DISABLED;
    if (st != NV_CE_SUBMIT610_OBSERVED_COMPLETE) return NV_RT610_ERR_SUBMIT;
    return NV_RT610_OK;
}

struct NVGa107RuntimeTeardownReport610 {
    NVGa107RuntimeStatus610 status;
    NVU32 freedChannels;
    NVU32 pinnedChannels;
    NVU32 freedBuffers;
    NVU32 pinnedBuffers;
    bool virtualMemFreed;
    bool coreFreed;
};

// Strict reverse-order runtime teardown respecting all quarantine obligations:
//   1. Compute channel (unless computeSubmit.faulted / quarantined)
//   2. Copy channel (unless ceSubmit.faulted / quarantined)
//   3. All non-quarantined client buffers in reverse slot order
//   4. NV01_MEMORY_VIRTUAL (only if zero buffers remain active)
//   5. Core RM handles (only if zero channels, zero buffers, and virtualMem freed)
static inline NVGa107RuntimeStatus610 nvGa107RuntimeTeardown610(
    NVGa107GpuRuntime610 *rt,
    const NVGspRpc610Io *io,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    NVGspRmBootstrap610Workspace *workspace,
    NVGa107RuntimeTeardownReport610 *out)
{
    if (!out) return NV_RT610_ERR_ARGUMENT;
    NVGa107RuntimeTeardownReport610 rep = {};
    rep.status = NV_RT610_NOT_ATTEMPTED;
    if (!rt || !io || !timing || !budget || !shared || !workspace) {
        rep.status = NV_RT610_ERR_ARGUMENT;
        *out = rep;
        return rep.status;
    }
    if (!rt->initialized) {
        rep.status = NV_RT610_OK;
        *out = rep;
        return rep.status;
    }
    if (!io->allowWrites) {
        rep.status = NV_RT610_DISABLED;
        *out = rep;
        return rep.status;
    }

    NVGa107RuntimeStatus610 firstErr = NV_RT610_OK;

    // 1. Compute channel teardown (skip if quarantined!).
    if (rt->computeChannel.computeObjAllocated || rt->computeChannel.channelAllocated ||
        rt->computeChannel.tsgAllocated) {
        if (rt->computeSubmit.faulted || rt->computeSubmit.obligations.quarantineChannel) {
            ++rep.pinnedChannels;
        } else {
            NVGspRmTeardown610Result td = {};
            const auto st = nvGspTeardownGa107ComputeChannel610(
                &rt->session, io, timing, budget, shared, sharedCapacity,
                &rt->computeChannel, workspace, &td);
            if (st == NV_GSP_RM610_OK && td.remainingCount == 0u) {
                rt->computeChannelReady = false;
                rt->computeContextInitialized = false;
                ++rep.freedChannels;
            } else {
                ++rep.pinnedChannels;
                if (firstErr == NV_RT610_OK) firstErr = NV_RT610_ERR_RM;
            }
        }
    }

    // 2. Copy channel teardown (skip if quarantined!).
    if (rt->ceChannel.copyEngineAllocated || rt->ceChannel.channelAllocated) {
        if (rt->ceSubmit.faulted || rt->ceSubmit.obligations.quarantineChannel) {
            ++rep.pinnedChannels;
        } else {
            NVGspRmTeardown610Result td = {};
            const auto st = nvGspTeardownGa107CeChannel610(
                &rt->session, io, timing, budget, shared, sharedCapacity,
                &rt->ceChannel, workspace, &td);
            if (st == NV_GSP_RM610_OK && td.remainingCount == 0u) {
                rt->ceChannelReady = false;
                ++rep.freedChannels;
            } else {
                ++rep.pinnedChannels;
                if (firstErr == NV_RT610_OK) firstErr = NV_RT610_ERR_RM;
            }
        }
    }

    // 3. Unmap & free all non-quarantined client buffers in reverse slot order.
    for (NVU32 idx = NV_GA107_RUNTIME_MAX_BUFFERS; idx > 0u; --idx) {
        const NVU32 i = idx - 1u;
        if (!rt->buffers[i].active) continue;
        if (rt->buffers[i].quarantined) {
            ++rep.pinnedBuffers;
            continue;
        }
        NVGspRmTeardown610Result td = {};
        const auto st = nvGspUnmapAndFreeMemory610(
            &rt->session, io, timing, budget, shared, sharedCapacity,
            workspace, &rt->buffers[i].mapping, 0u, &td);
        if (st == NV_GSP_RM610_OK && td.remainingCount == 0u) {
            rt->buffers[i] = {};
            ++rep.freedBuffers;
        } else {
            ++rep.pinnedBuffers;
            if (firstErr == NV_RT610_OK) firstErr = NV_RT610_ERR_RM;
        }
    }

    // 4. Free NV01_MEMORY_VIRTUAL only when zero buffers remain mapped!
    if (rt->virtualMemAllocated && rep.pinnedBuffers == 0u && !rt->session.faulted) {
        NVU32 rmSt = 0u;
        NVGspRpc610CallResult rpcRes = {};
        const auto st = nvGspRmFree610(
            &rt->session, io, timing, budget, shared, sharedCapacity,
            workspace->reqBuf, sizeof(workspace->reqBuf),
            workspace->respBuf, sizeof(workspace->respBuf),
            workspace->txScratch, sizeof(workspace->txScratch),
            workspace->rxScratch, sizeof(workspace->rxScratch),
            rt->core.hClient, rt->hVirtualMem, &rmSt, &rpcRes);
        if (st == NV_GSP_RM610_OK) {
            rt->virtualMemAllocated = false;
            rep.virtualMemFreed = true;
        } else if (firstErr == NV_RT610_OK) {
            firstErr = NV_RT610_ERR_RM;
        }
    }

    // 5. Core RM teardown only when zero channels, zero buffers, and virtualMem freed!
    if (rep.pinnedChannels == 0u && rep.pinnedBuffers == 0u && !rt->virtualMemAllocated) {
        NVGspRmTeardown610Result coreTd = {};
        const auto st = nvGspTeardownGa107RmCore610(
            &rt->session, io, timing, budget, shared, sharedCapacity,
            &rt->core, workspace, &coreTd);
        if (st == NV_GSP_RM610_OK && coreTd.remainingCount == 0u) {
            rt->coreReady = false;
            rep.coreFreed = true;
        } else if (firstErr == NV_RT610_OK) {
            firstErr = NV_RT610_ERR_RM;
        }
    }

    rep.status = (firstErr != NV_RT610_OK)
        ? firstErr
        : ((rep.pinnedChannels || rep.pinnedBuffers) ? NV_RT610_ERR_QUARANTINED : NV_RT610_OK);
    *out = rep;
    return rep.status;
}

#endif // NV_GA107_GPU_RUNTIME610_HPP
