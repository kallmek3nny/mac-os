// SPDX-License-Identifier: MIT
// Extended GA107 IOUserClient Selectors 8..13 bridging live capabilities,
// host-owned GDDR6 VRAM allocation (0x82), Ampere 3D (0xC797) clear & indexed
// draw, and PRIME Tiger Lake Intel scanout offload into the fixed-width ABI.
//
// Security invariants:
//   - Userspace NEVER supplies or sees raw physical GDDR6 VRAM addresses
//     (tracked strictly inside kernel-private NVGa107UcExtState610::slotFbBase[]).
//   - Userspace NEVER supplies raw Intel peer DMA addresses for PRIME offload
//     (the kernel supplies the validated NVGa107SharedSinkTarget610).
//   - Every extended ABI struct has explicit padding + static_assert size pin,
//     non-zero reserved-field rejection, and write-privilege enforcement.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct MMIO.

#ifndef NV_GA107_USER_CLIENT_EXT610_HPP
#define NV_GA107_USER_CLIENT_EXT610_HPP

#include "NVAmpere3dState610.hpp"
#include "NVGa107CapsAndIntr610.hpp"
#include "NVGa107SharedOffload610.hpp"
#include "NVGa107UserClientTransport.hpp"
#include "NVGa107VramAllocator610.hpp"

#define NV_GA107_UC_EXT_SELECTOR_COUNT        14u
#define NV_GA107_UC_SLOT_NONE                 0xffffffffu

enum NVGa107UcExtSelector : NVU32 {
    NV_GA107_UC_SEL_GET_CAPABILITIES   = 8u,
    NV_GA107_UC_SEL_ALLOC_VIDMEM       = 9u,
    NV_GA107_UC_SEL_FREE_VIDMEM        = 10u,
    NV_GA107_UC_SEL_3D_CLEAR           = 11u,
    NV_GA107_UC_SEL_3D_DRAW_INDEXED    = 12u,
    NV_GA107_UC_SEL_OFFLOAD_TO_INTEL   = 13u
};

// ---------------------------------------------------------------------------
// 1. Fixed-width extended ABI structs (explicit padding + static_assert pins)
// ---------------------------------------------------------------------------

struct NVGa107UcCapabilitiesOut {
    NVU32 hasGr0;
    NVU32 copyEngineMask;
    NVU32 firstCopyEngineIndex;
    NVU32 smCount;
    NVU32 smVersion;
    NVU32 maxWarpsPerSm;
    NVU32 maxThreadsPerWarp;
    NVU32 ramSizeKiB;
    NVU32 busWidthBits;
    NVU32 l2CacheBytes;
    NVGspWprU64 vramUsableBytes;
    NVGspWprU64 vramAllocatedBytes;
    NVGspWprU64 vramQuarantinedBytes;
};
static_assert(sizeof(NVGa107UcCapabilitiesOut) == 64u, "NVGa107UcCapabilitiesOut size drift");

struct NVGa107UcAllocVidmemIn {
    NVGspWprU64 requestedBytes;
    NVGspWprU64 alignmentBytes; // 0 -> default 64 KiB
    NVU32 coherency;            // 0=uncached, 1=cached, 2=write-combine
    NVU32 reserved;             // must be 0
};
static_assert(sizeof(NVGa107UcAllocVidmemIn) == 24u, "NVGa107UcAllocVidmemIn size drift");

struct NVGa107UcAllocVidmemOut {
    NVU32 runtimeStatus;
    NVU32 slot;
    NVGspWprU64 gpuVa;
    NVGspWprU64 alignedBytes;
};
static_assert(sizeof(NVGa107UcAllocVidmemOut) == 24u, "NVGa107UcAllocVidmemOut size drift");

struct NVGa107UcFreeVidmemIn {
    NVU32 slot;
    NVU32 reserved; // must be 0
};
static_assert(sizeof(NVGa107UcFreeVidmemIn) == 8u, "NVGa107UcFreeVidmemIn size drift");

struct NVGa107Uc3dClearIn {
    NVU32 rtSlot;
    NVU32 width;
    NVU32 height;
    NVU32 strideBytes;
    NVU32 format;          // A8R8G8B8 (0xCF) or X8R8G8B8 (0xE6)
    NVU32 pushSlot;
    NVU32 pushOffsetBytes;
    NVU32 fenceSlot;
    NVGspWprU64 fenceOffset;
    NVU32 clearRgbaFloatBits[4];
    NVU32 reserved0;       // must be 0
    NVU32 reserved1;       // must be 0
};
static_assert(sizeof(NVGa107Uc3dClearIn) == 64u, "NVGa107Uc3dClearIn size drift");

struct NVGa107Uc3dDrawIndexedIn {
    NVU32 rtSlot;
    NVU32 ztSlot;            // NV_GA107_UC_SLOT_NONE if no depth target
    NVU32 width;
    NVU32 height;
    NVU32 strideBytes;
    NVU32 colorFormat;
    NVU32 depthFormat;       // ZF32 / Z24S8 / Z16 when ztSlot != SLOT_NONE
    NVU32 depthFlags;        // bit0=testEnable, bit1=writeEnable
    NVU32 depthFunc;
    NVU32 blendAndCullFlags; // bit0=blendEnable, bit1=cullEnable, bit2=frontFaceCCW
    NVU32 vbSlot;
    NVU32 vbStrideBytes;
    NVU32 ibSlot;
    NVU32 indexSizeCode;     // U16 (1) or U32 (2)
    NVU32 primitiveOp;
    NVU32 firstIndex;
    NVU32 indexCount;
    NVU32 cbVsSlot;          // NV_GA107_UC_SLOT_NONE if unused
    NVU32 cbVsSizeBytes;
    NVU32 cbPsSlot;          // NV_GA107_UC_SLOT_NONE if unused
    NVU32 cbPsSizeBytes;
    NVU32 pushSlot;
    NVU32 pushOffsetBytes;
    NVU32 fenceSlot;
    NVGspWprU64 fenceOffset;
    NVU32 reserved0;         // must be 0
    NVU32 reserved1;         // must be 0
};
static_assert(sizeof(NVGa107Uc3dDrawIndexedIn) == 112u, "NVGa107Uc3dDrawIndexedIn size drift");

struct NVGa107UcOffloadIn {
    NVU32 srcSlot;
    NVU32 pushSlot;
    NVGspWprU64 srcOffset;
    NVU32 pushOffsetBytes;
    NVU32 fenceSlot;
    NVGspWprU64 fenceOffset;
    NVGspWprU64 contentGeneration; // non-zero monotonically increasing frame id
    NVU32 reserved0;               // must be 0
    NVU32 reserved1;               // must be 0
};
static_assert(sizeof(NVGa107UcOffloadIn) == 48u, "NVGa107UcOffloadIn size drift");

struct NVGa107UcOffloadOut {
    NVU32 runtimeStatus;
    NVU32 frameBytes;
    NVGspWprU64 observedFenceValue;
    NVU32 copyLifetimePhase;
    NVU32 handoffPhase;
    NVU32 intelFlipAuthorized;
    NVU32 reserved;
};
static_assert(sizeof(NVGa107UcOffloadOut) == 32u, "NVGa107UcOffloadOut size drift");

// ---------------------------------------------------------------------------
// 2. Extended Selector Table, Kernel-Private State, & 14-Selector Dispatcher
// ---------------------------------------------------------------------------

struct NVGa107UcExtState610 {
    bool isVidmemSlot[NV_GA107_RUNTIME_MAX_BUFFERS];
    NVGspWprU64 slotFbBase[NV_GA107_RUNTIME_MAX_BUFFERS];
};

struct NVGa107UcExtDispatchContext610 {
    NVGa107UcDispatchContext610 base;
    NVGa107UcExtState610 *extState;
    NVGa107VramAllocator610 *vram;
    const NVGa107EngineRoster610 *roster;
    const NVGa107GrCaps610 *grCaps;
    const NVGa107FbCaps610 *fbCaps;
    const NVAmpere3dChannelState610 *gr3dChannel;
    NVGspCeSubmitState610 *gr3dSubmit;
    const NVGspCeSubmitIo610 *gr3dIo;
    const NVGspRunTiming *gr3dTiming;
    const NVGa107SharedSinkTarget610 *kernelIntelSink; // kernel-validated peer DMA target
};

static inline bool nvGa107UcLookupExtSelector(NVU32 selector, NVGa107UcSelectorSpec *out)
{
    if (!out) return false;
    if (selector < NV_GA107_UC_SELECTOR_COUNT)
        return nvGa107UcLookupSelector(selector, out);
    static const NVGa107UcSelectorSpec kExt[6] = {
        {NV_GA107_UC_SEL_GET_CAPABILITIES, 0u,                               sizeof(NVGa107UcCapabilitiesOut), false},
        {NV_GA107_UC_SEL_ALLOC_VIDMEM,     sizeof(NVGa107UcAllocVidmemIn),   sizeof(NVGa107UcAllocVidmemOut),  true},
        {NV_GA107_UC_SEL_FREE_VIDMEM,      sizeof(NVGa107UcFreeVidmemIn),    sizeof(NVGa107UcSimpleOut),       true},
        {NV_GA107_UC_SEL_3D_CLEAR,         sizeof(NVGa107Uc3dClearIn),       sizeof(NVGa107UcSubmitOut),       true},
        {NV_GA107_UC_SEL_3D_DRAW_INDEXED,  sizeof(NVGa107Uc3dDrawIndexedIn), sizeof(NVGa107UcSubmitOut),       true},
        {NV_GA107_UC_SEL_OFFLOAD_TO_INTEL, sizeof(NVGa107UcOffloadIn),       sizeof(NVGa107UcOffloadOut),      true},
    };
    if (selector >= NV_GA107_UC_EXT_SELECTOR_COUNT) return false;
    *out = kExt[selector - NV_GA107_UC_SELECTOR_COUNT];
    return true;
}

static inline NVGa107UcStatus nvGa107UcValidateExtCall(
    NVU32 selector,
    const void *inBuf, NVU32 inBytes,
    void *outBuf, NVU32 outBytes,
    bool callerMayWrite)
{
    NVGa107UcSelectorSpec spec = {};
    if (!nvGa107UcLookupExtSelector(selector, &spec)) return NV_GA107_UC_ERR_SELECTOR;
    if (inBytes != spec.expectedInBytes || outBytes != spec.expectedOutBytes) return NV_GA107_UC_ERR_SIZE;
    if ((spec.expectedInBytes && !inBuf) || (spec.expectedOutBytes && !outBuf)) return NV_GA107_UC_ERR_ARGUMENT;
    if (spec.requiresWritePrivilege && !callerMayWrite) return NV_GA107_UC_ERR_DISABLED;
    return NV_GA107_UC_OK;
}

static inline NVGa107UcStatus nvGa107UcDispatchExtendedCall610(
    const NVGa107UcExtDispatchContext610 *ctx,
    NVU32 selector,
    const void *inBuf, NVU32 inBytes,
    void *outBuf, NVU32 outBytes)
{
    if (!ctx || !ctx->base.rt) return NV_GA107_UC_ERR_ARGUMENT;
    if (selector < NV_GA107_UC_SELECTOR_COUNT)
        return nvGa107UcDispatchRuntimeCall610(&ctx->base, selector, inBuf, inBytes, outBuf, outBytes);

    const auto v = nvGa107UcValidateExtCall(selector, inBuf, inBytes, outBuf, outBytes, ctx->base.callerMayWrite);
    if (v != NV_GA107_UC_OK) return v;

    auto *rt = ctx->base.rt;
    switch (selector) {
    case NV_GA107_UC_SEL_GET_CAPABILITIES: {
        NVGa107UcCapabilitiesOut c = {};
        if (ctx->roster) {
            c.hasGr0 = ctx->roster->hasGr0 ? 1u : 0u;
            c.copyEngineMask = ctx->roster->copyEngineMask;
            c.firstCopyEngineIndex = ctx->roster->firstCopyEngineIndex;
        }
        if (ctx->grCaps) {
            c.smCount = ctx->grCaps->shaderPipeSubCount;
            c.smVersion = ctx->grCaps->smVersion;
            c.maxWarpsPerSm = ctx->grCaps->maxWarpsPerSm;
            c.maxThreadsPerWarp = ctx->grCaps->maxThreadsPerWarp;
        }
        if (ctx->fbCaps) {
            c.ramSizeKiB = ctx->fbCaps->ramSizeKiB;
            c.busWidthBits = ctx->fbCaps->busWidthBits;
            c.l2CacheBytes = ctx->fbCaps->l2CacheBytes;
        }
        if (ctx->vram && ctx->vram->initialized) {
            c.vramUsableBytes = ctx->vram->totalUsableBytes;
            c.vramAllocatedBytes = ctx->vram->allocatedBytes;
            c.vramQuarantinedBytes = ctx->vram->quarantinedBytes;
        }
        *static_cast<NVGa107UcCapabilitiesOut *>(outBuf) = c;
        return NV_GA107_UC_OK;
    }

    case NV_GA107_UC_SEL_ALLOC_VIDMEM: {
        const auto *in = static_cast<const NVGa107UcAllocVidmemIn *>(inBuf);
        if (in->reserved != 0u) return NV_GA107_UC_ERR_RESERVED;
        if (in->coherency > NV_GSP_OS02_COH_WRITE_COMBINE) return NV_GA107_UC_ERR_ARGUMENT;
        if (!ctx->extState || !ctx->vram || !ctx->base.rmIo || !ctx->base.rmTiming ||
            !ctx->base.rmBudget || !ctx->base.shared || !ctx->base.workspace)
            return NV_GA107_UC_ERR_ARGUMENT;
        NVU32 slot = NV_GA107_RUNTIME_MAX_BUFFERS;
        NVGspWprU64 gpuVa = 0ull, fbBase = 0ull;
        NVGspMapToGpuVaResult610 mapRes = {};
        const auto st = nvGa107RuntimeAllocVidmem610(
            rt, ctx->vram, ctx->base.rmIo, ctx->base.rmTiming, ctx->base.rmBudget,
            ctx->base.shared, ctx->base.sharedCapacity, ctx->base.workspace,
            in->requestedBytes, in->alignmentBytes, in->coherency,
            &slot, &gpuVa, &fbBase, &mapRes);
        auto *out = static_cast<NVGa107UcAllocVidmemOut *>(outBuf);
        *out = {};
        out->runtimeStatus = static_cast<NVU32>(st);
        if (st != NV_RT610_OK) return NV_GA107_UC_ERR_RUNTIME;
        ctx->extState->isVidmemSlot[slot] = true;
        ctx->extState->slotFbBase[slot] = fbBase;
        out->slot = slot;
        out->gpuVa = gpuVa;
        out->alignedBytes = rt->buffers[slot].mapping.length;
        return NV_GA107_UC_OK;
    }

    case NV_GA107_UC_SEL_FREE_VIDMEM: {
        const auto *in = static_cast<const NVGa107UcFreeVidmemIn *>(inBuf);
        if (in->reserved != 0u) return NV_GA107_UC_ERR_RESERVED;
        if (!ctx->extState || !ctx->vram || !ctx->base.rmIo || !ctx->base.rmTiming ||
            !ctx->base.rmBudget || !ctx->base.shared || !ctx->base.workspace)
            return NV_GA107_UC_ERR_ARGUMENT;
        auto *out = static_cast<NVGa107UcSimpleOut *>(outBuf);
        *out = {};
        if (in->slot >= NV_GA107_RUNTIME_MAX_BUFFERS || !ctx->extState->isVidmemSlot[in->slot]) {
            out->runtimeStatus = NV_RT610_ERR_BAD_SLOT;
            return NV_GA107_UC_ERR_RUNTIME;
        }
        NVGspRmTeardown610Result td = {};
        const auto st = nvGa107RuntimeFreeVidmem610(
            rt, ctx->vram, ctx->base.rmIo, ctx->base.rmTiming, ctx->base.rmBudget,
            ctx->base.shared, ctx->base.sharedCapacity, ctx->base.workspace,
            in->slot, ctx->extState->slotFbBase[in->slot], &td);
        out->runtimeStatus = static_cast<NVU32>(st);
        out->detailStatus = td.lastRmStatus;
        if (st != NV_RT610_OK) return NV_GA107_UC_ERR_RUNTIME;
        ctx->extState->isVidmemSlot[in->slot] = false;
        ctx->extState->slotFbBase[in->slot] = 0ull;
        return NV_GA107_UC_OK;
    }

    case NV_GA107_UC_SEL_3D_CLEAR: {
        const auto *in = static_cast<const NVGa107Uc3dClearIn *>(inBuf);
        if (in->reserved0 != 0u || in->reserved1 != 0u) return NV_GA107_UC_ERR_RESERVED;
        if (!ctx->gr3dChannel || !ctx->gr3dSubmit || !ctx->gr3dIo || !ctx->gr3dTiming || !ctx->base.hwBudget)
            return NV_GA107_UC_ERR_ARGUMENT;
        auto *out = static_cast<NVGa107UcSubmitOut *>(outBuf);
        *out = {};
        if (!nvGspEventTracker610SubmissionAllowed(&rt->events)) {
            out->runtimeStatus = NV_RT610_ERR_EVENT_BLOCKED;
            return NV_GA107_UC_ERR_RUNTIME;
        }
        if (in->rtSlot >= NV_GA107_RUNTIME_MAX_BUFFERS ||
            in->pushSlot >= NV_GA107_RUNTIME_MAX_BUFFERS ||
            in->fenceSlot >= NV_GA107_RUNTIME_MAX_BUFFERS) {
            out->runtimeStatus = NV_RT610_ERR_BAD_SLOT;
            return NV_GA107_UC_ERR_RUNTIME;
        }
        auto &bRt = rt->buffers[in->rtSlot];
        auto &bPush = rt->buffers[in->pushSlot];
        auto &bFence = rt->buffers[in->fenceSlot];
        if (!bRt.active || !bPush.active || !bFence.active) {
            out->runtimeStatus = NV_RT610_ERR_BAD_SLOT;
            return NV_GA107_UC_ERR_RUNTIME;
        }
        if (bRt.quarantined || bPush.quarantined || bFence.quarantined) {
            out->runtimeStatus = NV_RT610_ERR_QUARANTINED;
            return NV_GA107_UC_ERR_RUNTIME;
        }
        const NVAmpere3dColorTarget tgt = {bRt.mapping.gpuVa, in->width, in->height, in->strideBytes, in->format};
        NVGspWprU64 rtBytes = 0ull;
        if (!nvAmpere3dTargetValid(tgt, &rtBytes) || rtBytes > bRt.mapping.length ||
            !nvGa107RuntimeRangeFits610(bPush.mapping.length, in->pushOffsetBytes, NV_C797_CLEAR_PUSH_DWORDS * 4u) ||
            !nvGa107RuntimeRangeFits610(bFence.mapping.length, in->fenceOffset, 4ull)) {
            out->runtimeStatus = NV_RT610_ERR_BOUNDS;
            return NV_GA107_UC_ERR_RUNTIME;
        }
        NVAmpereComputeDispatchResult610 dRes = {};
        const auto st = nvAmpere3dSubmitClearAndWait610(
            ctx->gr3dChannel, ctx->gr3dSubmit, ctx->gr3dIo, ctx->gr3dTiming, ctx->base.hwBudget,
            &tgt, in->clearRgbaFloatBits,
            bPush.mapping.gpuVa + in->pushOffsetBytes, in->pushOffsetBytes,
            bFence.mapping.gpuVa + in->fenceOffset, &dRes);
        if (ctx->gr3dSubmit->faulted || dRes.channelPoisoned) {
            bRt.quarantined = bPush.quarantined = bFence.quarantined = true;
        }
        out->submitStatus = static_cast<NVU32>(st);
        out->observedFenceValue = dRes.observedFenceValue;
        out->channelPoisoned = dRes.channelPoisoned ? 1u : 0u;
        out->runtimeStatus = (st == NV_CE_SUBMIT610_OBSERVED_COMPLETE) ? NV_RT610_OK : NV_RT610_ERR_SUBMIT;
        return (st == NV_CE_SUBMIT610_OBSERVED_COMPLETE) ? NV_GA107_UC_OK : NV_GA107_UC_ERR_RUNTIME;
    }

    case NV_GA107_UC_SEL_3D_DRAW_INDEXED: {
        const auto *in = static_cast<const NVGa107Uc3dDrawIndexedIn *>(inBuf);
        if (in->reserved0 != 0u || in->reserved1 != 0u) return NV_GA107_UC_ERR_RESERVED;
        if (!ctx->gr3dChannel || !ctx->gr3dSubmit || !ctx->gr3dIo || !ctx->gr3dTiming || !ctx->base.hwBudget)
            return NV_GA107_UC_ERR_ARGUMENT;
        auto *out = static_cast<NVGa107UcSubmitOut *>(outBuf);
        *out = {};
        if (!nvGspEventTracker610SubmissionAllowed(&rt->events)) {
            out->runtimeStatus = NV_RT610_ERR_EVENT_BLOCKED;
            return NV_GA107_UC_ERR_RUNTIME;
        }
        auto slotOk = [&](NVU32 s, bool optional) -> bool {
            if (optional && s == NV_GA107_UC_SLOT_NONE) return true;
            return s < NV_GA107_RUNTIME_MAX_BUFFERS && rt->buffers[s].active && !rt->buffers[s].quarantined;
        };
        if (!slotOk(in->rtSlot, false) || !slotOk(in->ztSlot, true) ||
            !slotOk(in->vbSlot, false) || !slotOk(in->ibSlot, false) ||
            !slotOk(in->cbVsSlot, true) || !slotOk(in->cbPsSlot, true) ||
            !slotOk(in->pushSlot, false) || !slotOk(in->fenceSlot, false)) {
            out->runtimeStatus = NV_RT610_ERR_BAD_SLOT;
            return NV_GA107_UC_ERR_RUNTIME;
        }

        NVAmpere3dStream610 stream = {};
        nvAmpere3dStreamReset(&stream);
        const NVAmpere3dColorTarget tgt = {
            rt->buffers[in->rtSlot].mapping.gpuVa, in->width, in->height, in->strideBytes, in->colorFormat
        };
        NVGspWprU64 rtBytes = 0ull;
        if (!nvAmpere3dTargetValid(tgt, &rtBytes) || rtBytes > rt->buffers[in->rtSlot].mapping.length ||
            nvAmpere3dStreamBeginColorTarget(&stream, &tgt) != NV_GSP_RM610_OK) {
            out->runtimeStatus = NV_RT610_ERR_BOUNDS;
            return NV_GA107_UC_ERR_RUNTIME;
        }
        if (in->ztSlot != NV_GA107_UC_SLOT_NONE) {
            const NVAmpere3dDepthTarget zt = {
                rt->buffers[in->ztSlot].mapping.gpuVa, in->width, in->height, in->depthFormat, 4u
            };
            if (nvAmpere3dEmitDepthTarget(&stream, &zt) != NV_GSP_RM610_OK ||
                nvAmpere3dEmitDepthState(&stream, (in->depthFlags & 1u) != 0u,
                                         (in->depthFlags & 2u) != 0u, in->depthFunc) != NV_GSP_RM610_OK) {
                out->runtimeStatus = NV_RT610_ERR_BOUNDS;
                return NV_GA107_UC_ERR_RUNTIME;
            }
        }
        if (nvAmpere3dEmitBlendAndCull(
                &stream, (in->blendAndCullFlags & 1u) != 0u,
                NV_C797_BLEND_COEFF_SRC_ALPHA, NV_C797_BLEND_COEFF_ONE_MINUS_SRC_ALPHA,
                (in->blendAndCullFlags & 2u) != 0u,
                (in->blendAndCullFlags & 4u) ? NV_C797_FRONT_FACE_CCW : NV_C797_FRONT_FACE_CW,
                NV_C797_CULL_FACE_BACK) != NV_GSP_RM610_OK ||
            nvAmpere3dEmitVertexStream(&stream, 0u, in->vbStrideBytes,
                rt->buffers[in->vbSlot].mapping.gpuVa, rt->buffers[in->vbSlot].mapping.length) != NV_GSP_RM610_OK) {
            out->runtimeStatus = NV_RT610_ERR_BOUNDS;
            return NV_GA107_UC_ERR_RUNTIME;
        }
        if (in->cbVsSlot != NV_GA107_UC_SLOT_NONE) {
            if (in->cbVsSizeBytes > rt->buffers[in->cbVsSlot].mapping.length ||
                nvAmpere3dEmitConstantBuffer(&stream, NV_C797_BIND_GROUP_VERTEX, 0u,
                    rt->buffers[in->cbVsSlot].mapping.gpuVa, in->cbVsSizeBytes) != NV_GSP_RM610_OK) {
                out->runtimeStatus = NV_RT610_ERR_BOUNDS;
                return NV_GA107_UC_ERR_RUNTIME;
            }
        }
        if (in->cbPsSlot != NV_GA107_UC_SLOT_NONE) {
            if (in->cbPsSizeBytes > rt->buffers[in->cbPsSlot].mapping.length ||
                nvAmpere3dEmitConstantBuffer(&stream, NV_C797_BIND_GROUP_PIXEL, 0u,
                    rt->buffers[in->cbPsSlot].mapping.gpuVa, in->cbPsSizeBytes) != NV_GSP_RM610_OK) {
                out->runtimeStatus = NV_RT610_ERR_BOUNDS;
                return NV_GA107_UC_ERR_RUNTIME;
            }
        }
        if (nvAmpere3dEmitIndexedDraw(&stream,
                rt->buffers[in->ibSlot].mapping.gpuVa, rt->buffers[in->ibSlot].mapping.length,
                in->indexSizeCode, in->primitiveOp, in->firstIndex, in->indexCount) != NV_GSP_RM610_OK) {
            out->runtimeStatus = NV_RT610_ERR_BOUNDS;
            return NV_GA107_UC_ERR_RUNTIME;
        }

        const NVU32 needPushBytes = (stream.count + NV_C797_STREAM_FENCE_RESERVE_DWORDS) * 4u;
        if (!nvGa107RuntimeRangeFits610(rt->buffers[in->pushSlot].mapping.length, in->pushOffsetBytes, needPushBytes) ||
            !nvGa107RuntimeRangeFits610(rt->buffers[in->fenceSlot].mapping.length, in->fenceOffset, 4ull)) {
            out->runtimeStatus = NV_RT610_ERR_BOUNDS;
            return NV_GA107_UC_ERR_RUNTIME;
        }
        NVAmpereComputeDispatchResult610 dRes = {};
        const auto st = nvAmpere3dSubmitStreamAndWait610(
            ctx->gr3dChannel, ctx->gr3dSubmit, ctx->gr3dIo, ctx->gr3dTiming, ctx->base.hwBudget,
            &stream,
            rt->buffers[in->pushSlot].mapping.gpuVa + in->pushOffsetBytes, in->pushOffsetBytes,
            rt->buffers[in->fenceSlot].mapping.gpuVa + in->fenceOffset, &dRes);
        if (ctx->gr3dSubmit->faulted || dRes.channelPoisoned) {
            rt->buffers[in->rtSlot].quarantined = true;
            rt->buffers[in->vbSlot].quarantined = true;
            rt->buffers[in->ibSlot].quarantined = true;
            rt->buffers[in->pushSlot].quarantined = true;
            rt->buffers[in->fenceSlot].quarantined = true;
            if (in->ztSlot != NV_GA107_UC_SLOT_NONE) rt->buffers[in->ztSlot].quarantined = true;
        }
        out->submitStatus = static_cast<NVU32>(st);
        out->observedFenceValue = dRes.observedFenceValue;
        out->channelPoisoned = dRes.channelPoisoned ? 1u : 0u;
        out->runtimeStatus = (st == NV_CE_SUBMIT610_OBSERVED_COMPLETE) ? NV_RT610_OK : NV_RT610_ERR_SUBMIT;
        return (st == NV_CE_SUBMIT610_OBSERVED_COMPLETE) ? NV_GA107_UC_OK : NV_GA107_UC_ERR_RUNTIME;
    }

    case NV_GA107_UC_SEL_OFFLOAD_TO_INTEL: {
        const auto *in = static_cast<const NVGa107UcOffloadIn *>(inBuf);
        if (in->reserved0 != 0u || in->reserved1 != 0u) return NV_GA107_UC_ERR_RESERVED;
        if (!ctx->kernelIntelSink || !ctx->base.ceIo || !ctx->base.ceTiming || !ctx->base.hwBudget)
            return NV_GA107_UC_ERR_ARGUMENT;
        NVGa107SharedSinkTarget610 target = *ctx->kernelIntelSink;
        target.contentGeneration = in->contentGeneration;
        NVGa107SharedOffloadResult610 off = {};
        const auto st = nvGa107OffloadFrameToIntelSink610(
            rt, ctx->base.ceIo, ctx->base.ceTiming, ctx->base.hwBudget,
            in->srcSlot, in->srcOffset, in->pushSlot, in->pushOffsetBytes,
            in->fenceSlot, in->fenceOffset, &target, &off);
        auto *out = static_cast<NVGa107UcOffloadOut *>(outBuf);
        *out = {};
        out->runtimeStatus = static_cast<NVU32>(st);
        out->frameBytes = off.frameBytes;
        out->observedFenceValue = off.ceSubmit.observedFenceValue;
        out->copyLifetimePhase = off.copyLifetime.phase;
        out->handoffPhase = off.handoff.phase;
        out->intelFlipAuthorized = off.intelFlipAuthorized ? 1u : 0u;
        return st == NV_RT610_OK ? NV_GA107_UC_OK : NV_GA107_UC_ERR_RUNTIME;
    }

    default:
        return NV_GA107_UC_ERR_SELECTOR;
    }
}

#endif // NV_GA107_USER_CLIENT_EXT610_HPP
