// SPDX-License-Identifier: MIT
// Full 18-Selector GA107 IOUserClient ABI (selectors 0..17), extending
// NVGa107UserClientExt610 (0..13) with:
//   14: NV_GA107_UC_SEL_QUERY_TELEMETRY     - live P-state, GPU temp C, RC error/watchdog diagnostics
//   15: NV_GA107_UC_SEL_SET_PERF_STATE      - boost clocks (1LEVEL/MAX/CLEAR), AC/Battery, aux power P0..P4
//   16: NV_GA107_UC_SEL_RECOVER_CHANNEL     - MMU fault readout + STOP_CHANNEL + RESET_CHANNEL + quarantine lift
//   17: NV_GA107_UC_SEL_3D_TEXTURED_PASS    - full shader-driven textured 3D render pass (RT0/ZT/VS/PS/TIC/TSC/MVP/VB/IB)
//
// Security invariants:
//   - Userspace passes ONLY buffer slot indices (0..31) and validated byte offsets;
//     raw GPU VAs, physical GDDR6 addresses, and kernel pointers never cross the ABI.
//   - Every struct carries explicit padding, static_assert size pin, reserved-zero
//     rejection, and write-privilege enforcement on mutating selectors (15..17).
//   - Failed SEL_3D_TEXTURED_PASS quarantines every referenced buffer slot.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct MMIO.

#ifndef NV_GA107_USER_CLIENT_FULL610_HPP
#define NV_GA107_USER_CLIENT_FULL610_HPP

#include "NVAmperePipeline610.hpp"
#include "NVGa107ChannelRecovery610.hpp"
#include "NVGa107PerfThermal610.hpp"
#include "NVGa107UserClientExt610.hpp"

#define NV_GA107_UC_FULL_SELECTOR_COUNT        18u

enum NVGa107UcFullSelector : NVU32 {
    NV_GA107_UC_SEL_QUERY_TELEMETRY   = 14u,
    NV_GA107_UC_SEL_SET_PERF_STATE    = 15u,
    NV_GA107_UC_SEL_RECOVER_CHANNEL   = 16u,
    NV_GA107_UC_SEL_3D_TEXTURED_PASS  = 17u
};

// Bitmask for NVGa107UcSetPerfIn::applyMask.
#define NV_GA107_UC_PERF_APPLY_BOOST_BIT       (1u << 0)
#define NV_GA107_UC_PERF_APPLY_POWER_SRC_BIT   (1u << 1)
#define NV_GA107_UC_PERF_APPLY_AUX_PWR_BIT     (1u << 2)
#define NV_GA107_UC_PERF_APPLY_ALL_MASK        (NV_GA107_UC_PERF_APPLY_BOOST_BIT | NV_GA107_UC_PERF_APPLY_POWER_SRC_BIT | NV_GA107_UC_PERF_APPLY_AUX_PWR_BIT)

// ---------------------------------------------------------------------------
// 1. Fixed-width ABI structs (selectors 14..17)
// ---------------------------------------------------------------------------

struct NVGa107UcTelemetryOut {
    NVU32 currentPstateMask;
    NVU32 currentPstateLevel;
    NVU32 availableThermalSensors;
    NVU32 thermalTargetType;
    signed int gpuTempC;
    signed int minTempC;
    signed int maxTempC;
    NVU32 thermalRangeValid;
    NVU32 rcErrorCount;
    NVU32 rcWatchdogFlags;
};
static_assert(sizeof(NVGa107UcTelemetryOut) == 40u, "NVGa107UcTelemetryOut size drift");

struct NVGa107UcSetPerfIn {
    NVU32 applyMask;       // non-zero subset of NV_GA107_UC_PERF_APPLY_*_BIT
    NVU32 boostCmd;        // 0=CLEAR, 1=1LEVEL, 2=TO_MAX
    NVU32 boostCuda;       // 0 or 1
    NVU32 boostDurationSec;// 0 on CLEAR, 1..3600 or 0xFFFFFFFF on boost
    NVU32 powerSource;     // 0=AC, 1=BATTERY
    NVU32 auxPowerState;   // 0..4
    NVU32 reserved0;       // must be 0
    NVU32 reserved1;       // must be 0
};
static_assert(sizeof(NVGa107UcSetPerfIn) == 32u, "NVGa107UcSetPerfIn size drift");

struct NVGa107UcRecoverChannelIn {
    NVU32 engine;          // 0=CE, 1=COMPUTE, 2=GR3D
    NVU32 resetReason;     // 0..3
    NVU32 reserved0;       // must be 0
    NVU32 reserved1;       // must be 0
};
static_assert(sizeof(NVGa107UcRecoverChannelIn) == 16u, "NVGa107UcRecoverChannelIn size drift");

struct NVGa107UcRecoverChannelOut {
    NVU32 rmStatus;
    NVU32 hardwareEvicted;
    NVU32 channelTornDown;
    NVU32 bufferQuarantineCleared;
    NVU32 unquarantinedBuffers;
    NVU32 mmuFaultValid;
    NVGspWprU64 mmuFaultGpuVa;
    NVU32 mmuFaultType;
    NVU32 reserved;
    char mmuFaultString[32];
};
static_assert(sizeof(NVGa107UcRecoverChannelOut) == 72u, "NVGa107UcRecoverChannelOut size drift");

struct NVGa107Uc3dTexturedPassIn {
    NVU32 rtSlot;
    NVU32 width;
    NVU32 height;
    NVU32 strideBytes;
    NVU32 colorFormat;
    NVU32 ztSlot;            // NV_GA107_UC_SLOT_NONE if no depth target
    NVU32 ztFormat;
    NVU32 ztBlockHeightLog2;
    NVU32 depthTestEnable;
    NVU32 depthWriteEnable;
    NVU32 depthFunc;
    NVU32 blendEnable;
    NVU32 cullEnable;
    NVU32 vsSphSlot;
    NVU32 vsSphOffsetBytes;
    NVU32 vsRegCount;
    NVU32 psSphSlot;
    NVU32 psSphOffsetBytes;
    NVU32 psRegCount;
    NVU32 ticPoolSlot;
    NVU32 ticMaxIndex;
    NVU32 tscPoolSlot;
    NVU32 tscMaxIndex;
    NVU32 vsCbSlot;          // NV_GA107_UC_SLOT_NONE if none
    NVU32 vsCbBytes;
    NVU32 psCbSlot;          // NV_GA107_UC_SLOT_NONE if none
    NVU32 psCbBytes;
    NVU32 inlineVsDwordCount;// 0..16 (uploaded to vsCbSlot @ offset 0)
    NVU32 inlineVsDwords[NV_C797_MAX_INLINE_CB_DWORDS];
    NVU32 vbSlot;
    NVU32 vbStrideBytes;
    NVU32 ibSlot;
    NVU32 indexSizeCode;
    NVU32 primitiveOp;
    NVU32 firstIndex;
    NVU32 indexCount;
    NVU32 pushSlot;
    NVU32 pushOffsetBytes;
    NVU32 fenceSlot;
    NVU32 fenceOffsetBytes;
    NVU32 reserved0;         // must be 0
};
static_assert(sizeof(NVGa107Uc3dTexturedPassIn) == 224u, "NVGa107Uc3dTexturedPassIn size drift");

struct NVGa107UcFullDispatchContext610 {
    NVGa107UcExtDispatchContext610 ext;
    NVAmpere3dChannelState610 *mutableGr3dChannel; // non-const handle for SEL_RECOVER_CHANNEL
};

// ---------------------------------------------------------------------------
// 2. Full 18-selector ABI validation table
// ---------------------------------------------------------------------------

static inline bool nvGa107UcLookupFullSelector(NVU32 selector, NVGa107UcSelectorSpec *out)
{
    if (!out) return false;
    if (selector < NV_GA107_UC_EXT_SELECTOR_COUNT)
        return nvGa107UcLookupExtSelector(selector, out);
    static const NVGa107UcSelectorSpec kFull[4] = {
        {NV_GA107_UC_SEL_QUERY_TELEMETRY,  0u,                                sizeof(NVGa107UcTelemetryOut),      false},
        {NV_GA107_UC_SEL_SET_PERF_STATE,   sizeof(NVGa107UcSetPerfIn),        0u,                                 true},
        {NV_GA107_UC_SEL_RECOVER_CHANNEL,  sizeof(NVGa107UcRecoverChannelIn), sizeof(NVGa107UcRecoverChannelOut), true},
        {NV_GA107_UC_SEL_3D_TEXTURED_PASS, sizeof(NVGa107Uc3dTexturedPassIn), sizeof(NVGa107UcSubmitOut),         true},
    };
    if (selector >= NV_GA107_UC_FULL_SELECTOR_COUNT) return false;
    *out = kFull[selector - NV_GA107_UC_EXT_SELECTOR_COUNT];
    return true;
}

static inline NVGa107UcStatus nvGa107UcValidateFullCall(
    NVU32 selector, const void *inBuf, NVU32 inBytes,
    void *outBuf, NVU32 outBytes, bool callerMayWrite)
{
    NVGa107UcSelectorSpec spec = {};
    if (!nvGa107UcLookupFullSelector(selector, &spec)) return NV_GA107_UC_ERR_SELECTOR;
    if (inBytes != spec.expectedInBytes || outBytes != spec.expectedOutBytes) return NV_GA107_UC_ERR_SIZE;
    if ((spec.expectedInBytes && !inBuf) || (spec.expectedOutBytes && !outBuf)) return NV_GA107_UC_ERR_ARGUMENT;
    if (spec.requiresWritePrivilege && !callerMayWrite) return NV_GA107_UC_ERR_DISABLED;
    return NV_GA107_UC_OK;
}

static inline bool nvGa107UcSlotVaReady(
    const NVGa107GpuRuntime610 *rt, NVU32 slot, NVU32 offsetBytes, NVU32 minBytes,
    NVGspWprU64 *vaOut, NVGspWprU64 *sizeOut)
{
    if (!rt || slot >= NV_GA107_RUNTIME_MAX_BUFFERS) return false;
    const auto &b = rt->buffers[slot];
    if (!b.active || b.quarantined || !b.mapping.dmaMapped) return false;
    const NVGspWprU64 off = offsetBytes;
    const NVGspWprU64 need = minBytes;
    if (off > b.mapping.length || need > b.mapping.length - off) return false;
    if (vaOut) *vaOut = b.mapping.gpuVa + off;
    if (sizeOut) *sizeOut = b.mapping.length - off;
    return true;
}

// ---------------------------------------------------------------------------
// 3. Full 18-selector dispatcher (0..13 via Ext610, 14..17 handled here)
// ---------------------------------------------------------------------------

static inline NVGa107UcStatus nvGa107UcDispatchFullCall610(
    const NVGa107UcFullDispatchContext610 *fullCtx,
    NVU32 selector,
    const void *inBuf, NVU32 inBytes,
    void *outBuf, NVU32 outBytes)
{
    if (!fullCtx || !fullCtx->ext.base.rt) return NV_GA107_UC_ERR_ARGUMENT;
    const auto *ctx = &fullCtx->ext;
    if (selector < NV_GA107_UC_EXT_SELECTOR_COUNT)
        return nvGa107UcDispatchExtendedCall610(ctx, selector, inBuf, inBytes, outBuf, outBytes);

    const auto valid = nvGa107UcValidateFullCall(
        selector, inBuf, inBytes, outBuf, outBytes, ctx->base.callerMayWrite);
    if (valid != NV_GA107_UC_OK) return valid;

    auto *rt = ctx->base.rt;
    const auto &b = ctx->base;

    switch (selector) {
    case NV_GA107_UC_SEL_QUERY_TELEMETRY: {
        if (!b.rmIo || !b.rmTiming || !b.rmBudget || !b.shared || !b.workspace)
            return NV_GA107_UC_ERR_ARGUMENT;
        NVGa107PerfThermalTelemetry610 pt = {};
        if (nvGa107QueryPerfAndThermal610(
                &rt->session, &rt->core, b.rmIo, b.rmTiming, b.rmBudget,
                b.shared, b.sharedCapacity, b.workspace, &pt) != NV_GSP_RM610_OK)
            return NV_GA107_UC_ERR_RUNTIME;

        NVGa107RcDiagnostics610 rc = {};
        (void)nvGa107QueryRcDiagnostics610(
            &rt->session, &rt->core, b.rmIo, b.rmTiming, b.rmBudget,
            b.shared, b.sharedCapacity, b.workspace, &rc);

        NVGa107UcTelemetryOut out = {};
        out.currentPstateMask = pt.currentPstateMask;
        out.currentPstateLevel = pt.currentPstateLevel;
        out.availableThermalSensors = pt.thermal.availableSensors;
        out.thermalTargetType = pt.thermal.targetType;
        out.gpuTempC = pt.thermal.currentTempC;
        out.minTempC = pt.thermal.minTempC;
        out.maxTempC = pt.thermal.maxTempC;
        out.thermalRangeValid = pt.thermal.rangeValid ? 1u : 0u;
        out.rcErrorCount = rc.valid ? rc.errorCount : 0u;
        out.rcWatchdogFlags = rc.valid ? rc.watchdogStatusFlags : 0u;
        *static_cast<NVGa107UcTelemetryOut *>(outBuf) = out;
        return NV_GA107_UC_OK;
    }

    case NV_GA107_UC_SEL_SET_PERF_STATE: {
        const auto *in = static_cast<const NVGa107UcSetPerfIn *>(inBuf);
        if (in->reserved0 != 0u || in->reserved1 != 0u) return NV_GA107_UC_ERR_RESERVED;
        if (!in->applyMask || (in->applyMask & ~NV_GA107_UC_PERF_APPLY_ALL_MASK) != 0u ||
            in->boostCuda > 1u)
            return NV_GA107_UC_ERR_ARGUMENT;
        if (!b.rmIo || !b.rmTiming || !b.rmBudget || !b.shared || !b.workspace)
            return NV_GA107_UC_ERR_ARGUMENT;

        if (in->applyMask & NV_GA107_UC_PERF_APPLY_POWER_SRC_BIT) {
            const auto st = nvGa107SetPowerSource610(
                &rt->session, &rt->core, b.rmIo, b.rmTiming, b.rmBudget,
                b.shared, b.sharedCapacity, b.workspace, in->powerSource);
            if (st == NV_GSP_RM610_ERR_ARGUMENT) return NV_GA107_UC_ERR_ARGUMENT;
            if (st != NV_GSP_RM610_OK) return NV_GA107_UC_ERR_RUNTIME;
        }
        if (in->applyMask & NV_GA107_UC_PERF_APPLY_AUX_PWR_BIT) {
            const auto st = nvGa107SetAuxPowerState610(
                &rt->session, &rt->core, b.rmIo, b.rmTiming, b.rmBudget,
                b.shared, b.sharedCapacity, b.workspace, in->auxPowerState);
            if (st == NV_GSP_RM610_ERR_ARGUMENT) return NV_GA107_UC_ERR_ARGUMENT;
            if (st != NV_GSP_RM610_OK) return NV_GA107_UC_ERR_RUNTIME;
        }
        if (in->applyMask & NV_GA107_UC_PERF_APPLY_BOOST_BIT) {
            const auto st = nvGa107SetPerfBoost610(
                &rt->session, &rt->core, b.rmIo, b.rmTiming, b.rmBudget,
                b.shared, b.sharedCapacity, b.workspace,
                in->boostCmd, in->boostCuda != 0u, in->boostDurationSec);
            if (st == NV_GSP_RM610_ERR_ARGUMENT) return NV_GA107_UC_ERR_ARGUMENT;
            if (st != NV_GSP_RM610_OK) return NV_GA107_UC_ERR_RUNTIME;
        }
        return NV_GA107_UC_OK;
    }

    case NV_GA107_UC_SEL_RECOVER_CHANNEL: {
        const auto *in = static_cast<const NVGa107UcRecoverChannelIn *>(inBuf);
        if (in->reserved0 != 0u || in->reserved1 != 0u) return NV_GA107_UC_ERR_RESERVED;
        if (in->engine > static_cast<NVU32>(NV_RECOVERY_ENG_GR3D) ||
            in->resetReason >= NV_GA107_RESET_REASON_MAX)
            return NV_GA107_UC_ERR_ARGUMENT;
        if (!b.rmIo || !b.rmTiming || !b.rmBudget || !b.shared || !b.workspace)
            return NV_GA107_UC_ERR_ARGUMENT;

        NVGa107ChannelRecoveryResult610 rec = {};
        const auto st = nvGa107RecoverFaultedChannel610(
            rt, fullCtx->mutableGr3dChannel, ctx->gr3dSubmit,
            b.rmIo, b.rmTiming, b.rmBudget, b.shared, b.sharedCapacity, b.workspace,
            static_cast<NVGa107RecoveryEngine610>(in->engine), in->resetReason, &rec);

        // If hardware eviction cleared ALL buffer quarantines, restore any
        // previously quarantined physical GDDR6 VRAM blocks back to ALLOCATED
        // so userspace can cleanly free and reclaim them!
        if (st == NV_GSP_RM610_OK && rec.bufferQuarantineCleared &&
            ctx->extState && ctx->vram) {
            for (NVU32 i = 0u; i < NV_GA107_RUNTIME_MAX_BUFFERS; ++i) {
                if (ctx->extState->isVidmemSlot[i] && rt->buffers[i].active)
                    (void)nvGa107VramUnquarantineBlock610(ctx->vram, ctx->extState->slotFbBase[i]);
            }
        }

        NVGa107UcRecoverChannelOut out = {};
        out.rmStatus = static_cast<NVU32>(st);
        out.hardwareEvicted = rec.hardwareEvicted ? 1u : 0u;
        out.channelTornDown = rec.channelTornDown ? 1u : 0u;
        out.bufferQuarantineCleared = rec.bufferQuarantineCleared ? 1u : 0u;
        out.unquarantinedBuffers = rec.unquarantinedBufferCount;
        out.mmuFaultValid = rec.mmuFault.valid ? 1u : 0u;
        out.mmuFaultGpuVa = rec.mmuFault.faultGpuVa;
        out.mmuFaultType = rec.mmuFault.faultType;
        for (NVU32 i = 0u; i < 32u; ++i) out.mmuFaultString[i] = rec.mmuFault.faultString[i];
        *static_cast<NVGa107UcRecoverChannelOut *>(outBuf) = out;
        return (st == NV_GSP_RM610_OK) ? NV_GA107_UC_OK : NV_GA107_UC_ERR_RUNTIME;
    }

    case NV_GA107_UC_SEL_3D_TEXTURED_PASS: {
        const auto *in = static_cast<const NVGa107Uc3dTexturedPassIn *>(inBuf);
        if (in->reserved0 != 0u) return NV_GA107_UC_ERR_RESERVED;
        if (!ctx->gr3dChannel || !ctx->gr3dSubmit || !ctx->gr3dIo || !ctx->gr3dTiming || !b.hwBudget)
            return NV_GA107_UC_ERR_ARGUMENT;
        if (!nvGspEventTracker610SubmissionAllowed(&rt->events))
            return NV_GA107_UC_ERR_RUNTIME;
        if (in->inlineVsDwordCount > NV_C797_MAX_INLINE_CB_DWORDS)
            return NV_GA107_UC_ERR_ARGUMENT;

        NVGspWprU64 rtVa = 0ull, vsVa = 0ull, psVa = 0ull, ticVa = 0ull, tscVa = 0ull;
        NVGspWprU64 vbVa = 0ull, vbSz = 0ull, ibVa = 0ull, ibSz = 0ull;
        NVGspWprU64 pushVa = 0ull, fenceVa = 0ull;
        if (!nvGa107UcSlotVaReady(rt, in->rtSlot, 0u, 256u, &rtVa, nullptr) ||
            !nvGa107UcSlotVaReady(rt, in->vsSphSlot, in->vsSphOffsetBytes, 64u, &vsVa, nullptr) ||
            !nvGa107UcSlotVaReady(rt, in->psSphSlot, in->psSphOffsetBytes, 64u, &psVa, nullptr) ||
            !nvGa107UcSlotVaReady(rt, in->ticPoolSlot, 0u, 32u, &ticVa, nullptr) ||
            !nvGa107UcSlotVaReady(rt, in->tscPoolSlot, 0u, 32u, &tscVa, nullptr) ||
            !nvGa107UcSlotVaReady(rt, in->vbSlot, 0u, 16u, &vbVa, &vbSz) ||
            !nvGa107UcSlotVaReady(rt, in->ibSlot, 0u, 4u, &ibVa, &ibSz) ||
            !nvGa107UcSlotVaReady(rt, in->pushSlot, in->pushOffsetBytes, 1024u, &pushVa, nullptr) ||
            !nvGa107UcSlotVaReady(rt, in->fenceSlot, in->fenceOffsetBytes, 4u, &fenceVa, nullptr))
            return NV_GA107_UC_ERR_ARGUMENT;

        NVAmpereTexturedRenderPass610 pass = {};
        pass.rt0 = {rtVa, in->width, in->height, in->strideBytes, in->colorFormat};
        if (in->ztSlot != NV_GA107_UC_SLOT_NONE) {
            NVGspWprU64 ztVa = 0ull;
            if (!nvGa107UcSlotVaReady(rt, in->ztSlot, 0u, 256u, &ztVa, nullptr))
                return NV_GA107_UC_ERR_ARGUMENT;
            pass.hasDepthTarget = true;
            pass.zt = {ztVa, in->width, in->height, in->ztFormat, in->ztBlockHeightLog2};
        }
        pass.depthTestEnable = in->depthTestEnable != 0u;
        pass.depthWriteEnable = in->depthWriteEnable != 0u;
        pass.depthFunc = in->depthFunc ? in->depthFunc : NV_C797_DEPTH_FUNC_LEQUAL;
        pass.blendEnable = in->blendEnable != 0u;
        pass.blendSrcCoeff = NV_C797_BLEND_COEFF_SRC_ALPHA;
        pass.blendDstCoeff = NV_C797_BLEND_COEFF_ONE_MINUS_SRC_ALPHA;
        pass.cullEnable = in->cullEnable != 0u;
        pass.frontFace = NV_C797_FRONT_FACE_CCW;
        pass.cullFace = NV_C797_CULL_FACE_BACK;

        pass.vs = {NV_C797_STAGE_VERTEX_B, true, vsVa, in->vsRegCount, NV_C797_BIND_GROUP_VERTEX, 0u};
        pass.ps = {NV_C797_STAGE_PIXEL, true, psVa, in->psRegCount, NV_C797_BIND_GROUP_PIXEL, 0u};
        pass.ticPoolGpuVa = ticVa; pass.ticMaxIndex = in->ticMaxIndex;
        pass.tscPoolGpuVa = tscVa; pass.tscMaxIndex = in->tscMaxIndex;

        if (in->vsCbSlot != NV_GA107_UC_SLOT_NONE) {
            NVGspWprU64 vsCbVa = 0ull;
            if (!nvGa107UcSlotVaReady(rt, in->vsCbSlot, 0u, in->vsCbBytes, &vsCbVa, nullptr))
                return NV_GA107_UC_ERR_ARGUMENT;
            pass.vsCbGpuVa = vsCbVa;
            pass.vsCbBytes = in->vsCbBytes;
            if (in->inlineVsDwordCount > 0u) {
                pass.hasInlineVsUniforms = true;
                pass.vsUniforms.cbGpuVa = vsCbVa;
                pass.vsUniforms.cbSizeBytes = in->vsCbBytes;
                pass.vsUniforms.byteOffset = 0u;
                pass.vsUniforms.dwordCount = in->inlineVsDwordCount;
                for (NVU32 i = 0u; i < in->inlineVsDwordCount; ++i)
                    pass.vsUniforms.dwords[i] = in->inlineVsDwords[i];
            }
        } else if (in->inlineVsDwordCount > 0u) {
            return NV_GA107_UC_ERR_ARGUMENT;
        }
        if (in->psCbSlot != NV_GA107_UC_SLOT_NONE) {
            NVGspWprU64 psCbVa = 0ull;
            if (!nvGa107UcSlotVaReady(rt, in->psCbSlot, 0u, in->psCbBytes, &psCbVa, nullptr))
                return NV_GA107_UC_ERR_ARGUMENT;
            pass.psCbGpuVa = psCbVa;
            pass.psCbBytes = in->psCbBytes;
        }

        pass.vbGpuVa = vbVa; pass.vbBytes = vbSz; pass.vbStrideBytes = in->vbStrideBytes;
        pass.attrCount = 2u;
        pass.attrs[0] = {0u, 0u, 0u, NV_C797_ATTR_WIDTH_R32G32B32, NV_C797_ATTR_NUM_FLOAT};
        pass.attrs[1] = {1u, 0u, 12u, NV_C797_ATTR_WIDTH_R32G32, NV_C797_ATTR_NUM_FLOAT};
        pass.ibGpuVa = ibVa; pass.ibBytes = ibSz;
        pass.indexSizeCode = in->indexSizeCode;
        pass.primitiveOp = in->primitiveOp;
        pass.firstIndex = in->firstIndex;
        pass.indexCount = in->indexCount;

        NVAmpereComputeDispatchResult610 sub = {};
        const auto st = nvAmpere3dSubmitTexturedRenderPass610(
            ctx->gr3dChannel, ctx->gr3dSubmit, ctx->gr3dIo, ctx->gr3dTiming, b.hwBudget,
            pushVa, in->pushOffsetBytes, fenceVa, &pass, &sub);
        if (ctx->gr3dSubmit->faulted || sub.obligations.quarantineChannel) {
            const NVU32 slots[] = {
                in->rtSlot, in->ztSlot, in->vsSphSlot, in->psSphSlot,
                in->ticPoolSlot, in->tscPoolSlot, in->vsCbSlot, in->psCbSlot,
                in->vbSlot, in->ibSlot, in->pushSlot, in->fenceSlot
            };
            for (NVU32 s : slots) {
                if (s < NV_GA107_RUNTIME_MAX_BUFFERS && rt->buffers[s].active)
                    rt->buffers[s].quarantined = true;
            }
        }
        NVGa107UcSubmitOut out = {};
        out.runtimeStatus = (st == NV_CE_SUBMIT610_OBSERVED_COMPLETE) ? NV_RT610_OK : NV_RT610_ERR_SUBMIT;
        out.submitStatus = static_cast<NVU32>(st);
        out.observedFenceValue = sub.observedFenceValue;
        out.channelPoisoned = ctx->gr3dSubmit->faulted ? 1u : 0u;
        *static_cast<NVGa107UcSubmitOut *>(outBuf) = out;
        return (st == NV_CE_SUBMIT610_OBSERVED_COMPLETE) ? NV_GA107_UC_OK : NV_GA107_UC_ERR_RUNTIME;
    }

    default:
        return NV_GA107_UC_ERR_SELECTOR;
    }
}

#endif // NV_GA107_USER_CLIENT_FULL610_HPP
