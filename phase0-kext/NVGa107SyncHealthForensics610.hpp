// SPDX-License-Identifier: MIT
// GA107 610.57.04 Unified Cross-Queue Hardware Synchronization & Full Silicon
// Health/Forensics Diagnostics Suite:
//
//   1. Hardware Multi-Queue Cross-Engine Timeline Sync Compiler
//      (NVAmpereHostSyncMemOp610 + NVAmpere3dShaderCacheMme610 +
//       NVAmpereViewportStencil610 + NVAmperePerMrtBlendPrim610):
//        - Compute (0xC7C0) -> 3D (0xC797) GPU-to-GPU dependency via C56F
//          ACQ_STRICT_GEQ (SWITCH_TSG) + L2_FLUSH_DIRTY + SYS_MEMBAR
//        - Full 3D graphics pipeline preamble (VP/FP shaders, WFI cache barrier,
//          FP64-compat NaN, viewport clip + unit depth, per-MRT alpha blend,
//          back-stencil/ZBC, primitive size)
//        - 3D -> Copy Engine (0xC7B5) handoff via C56F WFI + 64-bit PTIMER
//          timestamped RELEASE + NON_STALL_INTERRUPT + TSG YIELD
//   2. Full GA107 Silicon Hardware Forensics & Health Sweep
//      (NVGa107GrCtxFlcn610 + NVGa107VramDiagCbc610 +
//       NVGa107FifoChannelAdmin610 + NVGa107BusPciPexDiag610):
//        - GR Global SM Order (9240 B off-stack), resident GR0 chID, Falcon DMEM
//          usage & arch
//        - GDDR6 calibration lock errors, CBC backing store, row-remapper
//          histogram, VRAM carveouts
//        - FIFO channel capacity & USERD location
//        - PCI vendor/device/BAR0..7 map, PEX AER counters & per-lane errors
//        - Classifies into HEALTHY / WARN_DEGRADED / CRITICAL_HARDWARE_FAULT.
//
// Stack-safe: caller supplies NVGa107HealthForensicsWorkspace610 off the kernel stack.
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_SYNC_HEALTH_FORENSICS610_HPP
#define NV_GA107_SYNC_HEALTH_FORENSICS610_HPP

#include "NVAmpere3dShaderCacheMme610.hpp"
#include "NVAmpereHostSyncMemOp610.hpp"
#include "NVAmperePerMrtBlendPrim610.hpp"
#include "NVAmpereViewportStencil610.hpp"
#include "NVGa107BusPciPexDiag610.hpp"
#include "NVGa107FifoChannelAdmin610.hpp"
#include "NVGa107GrCtxFlcn610.hpp"
#include "NVGa107VramDiagCbc610.hpp"

#define NV_GA107_HEALTH_STAGE_GR_FLCN                  (1u << 0)
#define NV_GA107_HEALTH_STAGE_VRAM_CBC                 (1u << 1)
#define NV_GA107_HEALTH_STAGE_FIFO_USERD               (1u << 2)
#define NV_GA107_HEALTH_STAGE_BUS_PCI_PEX              (1u << 3)
#define NV_GA107_HEALTH_STAGE_ALL_MASK                 0x0fu

#define NV_GA107_HEALTH_WARN_DMEM_PRESSURE             (1u << 0)
#define NV_GA107_HEALTH_WARN_GDDR6_CAL_ERRORS          (1u << 1)
#define NV_GA107_HEALTH_WARN_PEX_LANE_ERRORS           (1u << 2)
#define NV_GA107_HEALTH_WARN_LOW_CHANNEL_HEADROOM      (1u << 3)
#define NV_GA107_HEALTH_CRIT_BANK_EXHAUSTED            (1u << 16)
#define NV_GA107_HEALTH_CRIT_PEX_FATAL_OR_NONFATAL     (1u << 17)
#define NV_GA107_HEALTH_CRIT_SHORT_BAR0                (1u << 18)

enum NVGa107HealthVerdict610 : NVU32 {
    NV_HEALTH_VERDICT_HEALTHY                   = 0u,
    NV_HEALTH_VERDICT_WARN_DEGRADED             = 1u,
    NV_HEALTH_VERDICT_CRITICAL_HARDWARE_FAULT   = 2u,
    NV_HEALTH_VERDICT_FAILED_INCOMPLETE         = 3u
};

// Off-stack workspace keeping 256 KiB RM scratch + 18 KiB SM-order buffers off the macOS kernel stack!
struct NVGa107HealthForensicsWorkspace610 {
    NVGspRmBootstrap610Workspace rmWs;
    NVGa107GlobalSmOrderWorkspace610 smWs;
};

struct NVGa107HealthForensicsReport610 {
    NVU32 completedStagesMask;
    NVU32 failedStageBit;
    NVU32 diagnosticFlags;
    NVGspRm610Status lastStatus;
    NVGa107HealthVerdict610 verdict;

    NVGa107GlobalSmMap610 smMap;
    NVU32 residentGrChannelId;
    NVGa107FlcnDmemUsage610 gspFlcnDmem;
    NVU32 sec2EngineArch;

    NVGa107FbCalibrationErrors610 gddr6Cal;
    NVGa107FbCbcBackingInfo610 cbcInfo;
    NVGa107FbRowRemapHistogram610 rowRemap;
    NVGa107FbCarveoutMap610 carveouts;

    NVGa107FifoChannelCapacity610 channelCap;
    NVGa107FifoUserdLocation610 userdLoc;

    NVGa107BusPciInfo610 pciInfo;
    NVGa107BusBarMap610 barMap;
    NVGa107BusPexErrorSnapshot610 pexErrors;
    NVGa107BusPexLaneSnapshot610 pexLanes;
};

struct NVGa107CrossQueue3dPassDesc610 {
    NVGspWprU64 waitComputeSemVa40;   // 0 = no upstream compute wait
    NVGspWprU64 waitComputeValue64;
    bool emitTlbInvalidateBeforePass;
    NVGspWprU64 vsProgramVa40;
    NVU32 vsRegCount;
    NVGspWprU64 psProgramVa40;
    NVU32 psRegCount;
    NVAmpereViewportClip610 viewport0;
    NVAmpereMrtBlendDesc610 mrt0Blend;
    NVGspWprU64 signalPresentSemVa40; // 16B-aligned 40-bit VA for 64-bit timestamped handoff to CE
    NVGspWprU64 signalPresentValue64;
    NVU32 nonStallInterruptToken;
    bool yieldTsgAfterRelease;
};

static inline NVGa107HealthVerdict610 nvGa107ClassifyHealthForensics610(
    const NVGa107HealthForensicsReport610 *r, NVU32 *diagFlagsOut)
{
    if (diagFlagsOut) *diagFlagsOut = 0u;
    if (!r || (r->completedStagesMask & NV_GA107_HEALTH_STAGE_ALL_MASK) != NV_GA107_HEALTH_STAGE_ALL_MASK)
        return NV_HEALTH_VERDICT_FAILED_INCOMPLETE;

    NVU32 fl = 0u;
    if (r->rowRemap.anyBankExhausted)              fl |= NV_GA107_HEALTH_CRIT_BANK_EXHAUSTED;
    if (r->pexErrors.linkHasFatalOrNonFatalErrors) fl |= NV_GA107_HEALTH_CRIT_PEX_FATAL_OR_NONFATAL;
    if (!r->barMap.bar0Valid16MiB)                 fl |= NV_GA107_HEALTH_CRIT_SHORT_BAR0;
    if (r->gspFlcnDmem.highPressureWarning)        fl |= NV_GA107_HEALTH_WARN_DMEM_PRESSURE;
    if (!r->gddr6Cal.healthy)                      fl |= NV_GA107_HEALTH_WARN_GDDR6_CAL_ERRORS;
    if (!r->pexLanes.healthy)                      fl |= NV_GA107_HEALTH_WARN_PEX_LANE_ERRORS;
    if (r->channelCap.channelsAvailable < 16u)     fl |= NV_GA107_HEALTH_WARN_LOW_CHANNEL_HEADROOM;
    if (diagFlagsOut) *diagFlagsOut = fl;

    if ((fl & (NV_GA107_HEALTH_CRIT_BANK_EXHAUSTED |
               NV_GA107_HEALTH_CRIT_PEX_FATAL_OR_NONFATAL |
               NV_GA107_HEALTH_CRIT_SHORT_BAR0)) != 0u)
        return NV_HEALTH_VERDICT_CRITICAL_HARDWARE_FAULT;
    if (fl != 0u)
        return NV_HEALTH_VERDICT_WARN_DEGRADED;
    return NV_HEALTH_VERDICT_HEALTHY;
}

// Run complete 4-stage GA107 silicon hardware forensics & health sweep!
static inline NVGspRm610Status nvGa107RunHardwareHealthForensics610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    NVGa107HealthForensicsWorkspace610 *ws,
    NVGa107HealthForensicsReport610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};
    out->verdict = NV_HEALTH_VERDICT_FAILED_INCOMPLETE;

    // Stage 1: GR Global SM Order, Resident GR0 Channel, Falcon DMEM & SEC2 Engine Arch.
    auto st = nvGa107GrQueryGlobalSmOrder610(session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &ws->smWs, &out->smMap);
    if (st == NV_GSP_RM610_OK)
        st = nvGa107GrQueryCurrentResidentChannel610(session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->residentGrChannelId);
    if (st == NV_GSP_RM610_OK)
        st = nvGa107FlcnQueryDmemUsage610(session, core, 1u, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->gspFlcnDmem);
    if (st == NV_GSP_RM610_OK)
        st = nvGa107FlcnQueryEngineArch610(session, core, 0x26u /* SEC2 */, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->sec2EngineArch);
    if (st != NV_GSP_RM610_OK) { out->failedStageBit = NV_GA107_HEALTH_STAGE_GR_FLCN; out->lastStatus = st; return st; }
    out->completedStagesMask |= NV_GA107_HEALTH_STAGE_GR_FLCN;

    // Stage 2: GDDR6 PHY Calibration, CBC Backing Store, Row-Remapper Histogram & VRAM Carveouts.
    st = nvGa107FbQueryCalibrationLockFailures610(session, core, false, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->gddr6Cal);
    if (st == NV_GSP_RM610_OK)
        st = nvGa107FbQueryCbcBaseAddr610(session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->cbcInfo);
    if (st == NV_GSP_RM610_OK)
        st = nvGa107FbQueryRowRemapperHistogram610(session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->rowRemap);
    if (st == NV_GSP_RM610_OK)
        st = nvGa107FbQueryCarveoutRegions610(session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->carveouts);
    if (st != NV_GSP_RM610_OK) { out->failedStageBit = NV_GA107_HEALTH_STAGE_VRAM_CBC; out->lastStatus = st; return st; }
    out->completedStagesMask |= NV_GA107_HEALTH_STAGE_VRAM_CBC;

    // Stage 3: FIFO Physical Channel Capacity & USERD Aperture.
    st = nvGa107FifoQueryPhysicalChannelCount610(session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->channelCap);
    if (st == NV_GSP_RM610_OK)
        st = nvGa107FifoQueryUserdLocation610(session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->userdLoc);
    if (st != NV_GSP_RM610_OK) { out->failedStageBit = NV_GA107_HEALTH_STAGE_FIFO_USERD; out->lastStatus = st; return st; }
    out->completedStagesMask |= NV_GA107_HEALTH_STAGE_FIFO_USERD;

    // Stage 4: PCI Identity, BAR0..7 Map, PEX AER Counters & Per-Lane Errors.
    st = nvGa107BusQueryPciInfo610(session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->pciInfo);
    if (st == NV_GSP_RM610_OK)
        st = nvGa107BusQueryPciBarInfo610(session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->barMap);
    if (st == NV_GSP_RM610_OK)
        st = nvGa107BusQueryPexCounters610(session, core, NV_GA107_PEX_MASK_CORE_ERRORS, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->pexErrors);
    if (st == NV_GSP_RM610_OK)
        st = nvGa107BusQueryPexLaneCounters610(session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->pexLanes);
    if (st != NV_GSP_RM610_OK) { out->failedStageBit = NV_GA107_HEALTH_STAGE_BUS_PCI_PEX; out->lastStatus = st; return st; }
    out->completedStagesMask |= NV_GA107_HEALTH_STAGE_BUS_PCI_PEX;

    out->lastStatus = NV_GSP_RM610_OK;
    out->verdict = nvGa107ClassifyHealthForensics610(out, &out->diagnosticFlags);
    return NV_GSP_RM610_OK;
}

static inline NVGspRm610Status nvGa107AppendHostWords(
    NVAmpere3dStream610 *s, const NVU32 *words, NVU32 n)
{
    if (!s || !words || !n) return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, n)) return NV_GSP_RM610_ERR_SIZE;
    for (NVU32 i = 0u; i < n; ++i) s->push[s->count++] = words[i];
    return NV_GSP_RM610_OK;
}

// Compile complete hardware-synchronized Compute->3D->Present pushbuffer packet into NVAmpere3dStream610!
static inline NVGspRm610Status nvGa107CompileCrossQueue3dPass610(
    const NVGa107CrossQueue3dPassDesc610 *desc,
    NVAmpere3dStream610 *streamOut)
{
    if (!desc || !streamOut || !desc->signalPresentValue64)
        return NV_GSP_RM610_ERR_ARGUMENT;
    nvAmpere3dStreamReset(streamOut);

    NVU32 tmp[8] = {};
    NVU32 n = 0u;

    // 1. Optional GPU-to-GPU wait on upstream Compute (0xC7C0) 64-bit timeline semaphore!
    if (desc->waitComputeSemVa40 != 0ull) {
        if (!desc->waitComputeValue64) return NV_GSP_RM610_ERR_ARGUMENT;
        auto st = nvC56fBuildHostSemaphorePush610(
            desc->waitComputeSemVa40, desc->waitComputeValue64,
            NV_C56F_SEM_OP_ACQ_STRICT_GEQ, true, true, false, false, tmp, 8u, &n);
        if (st != NV_GSP_RM610_OK) return st;
        st = nvGa107AppendHostWords(streamOut, tmp, n);
        if (st != NV_GSP_RM610_OK) return st;
    }

    // 2. Host L2 flush dirty + SYS_MEMBAR + optional in-stream MMU TLB invalidate!
    auto st = nvC56fBuildL2CacheOpPush610(NV_C56F_MEM_OP_D_OP_L2_FLUSH_DIRTY, tmp, 8u, &n);
    if (st == NV_GSP_RM610_OK) st = nvGa107AppendHostWords(streamOut, tmp, n);
    if (st == NV_GSP_RM610_OK) st = nvC56fBuildMembarPush610(true, tmp, 8u, &n);
    if (st == NV_GSP_RM610_OK) st = nvGa107AppendHostWords(streamOut, tmp, n);
    if (st == NV_GSP_RM610_OK && desc->emitTlbInvalidateBeforePass) {
        st = nvC56fBuildMmuTlbInvalidatePush610(true, 0ull, 0u, true, true, tmp, 8u, &n);
        if (st == NV_GSP_RM610_OK) st = nvGa107AppendHostWords(streamOut, tmp, n);
    }
    if (st != NV_GSP_RM610_OK) return st;

    // 3. Full 0xC797 3D graphics pipeline preamble (VP + FP + WFI shader barrier + NaN + viewport + MRT blend + stencil + prim)!
    const NVAmpere3dPipelineStageDesc610 vs = { NV_C797_PIPE_STAGE_VERTEX_B, true, desc->vsProgramVa40, desc->vsRegCount, 0u, 8u };
    const NVAmpere3dPipelineStageDesc610 ps = { NV_C797_PIPE_STAGE_PIXEL, true, desc->psProgramVa40, desc->psRegCount, 4u, 8u };
    st = nvC797EmitPipelineShaderStage(streamOut, &vs);
    if (st == NV_GSP_RM610_OK) st = nvC797EmitPipelineShaderStage(streamOut, &ps);
    if (st == NV_GSP_RM610_OK) st = nvC797Emit3dShaderCacheBarrier(streamOut, NV_C797_3D_INV_WFI_MASK, false, true);
    if (st == NV_GSP_RM610_OK) st = nvC797EmitShaderControlAndRtLayer(streamOut, true, true, false, false, 0u, false);
    if (st == NV_GSP_RM610_OK) st = nvC797EmitViewportClipAndDepthRange(streamOut, 0u, &desc->viewport0, true);
    if (st == NV_GSP_RM610_OK) st = nvC797EmitBlendPerTargetModeAndOpt(streamOut, true, true, NV_C797_ITER_BLEND_OPT_SRC_ALPHA_0);
    if (st == NV_GSP_RM610_OK) st = nvC797EmitMrtBlendConfig(streamOut, 0u, &desc->mrt0Blend);
    if (st == NV_GSP_RM610_OK) st = nvC797EmitBackStencilRefsAndClear(streamOut, 0u, 0xffu, 0xffu, 0u);
    if (st == NV_GSP_RM610_OK) st = nvC797EmitStencilCompressionAndZbc(streamOut, true, 0u);
    if (st == NV_GSP_RM610_OK) st = nvC797EmitPrimitiveSizeAndProvoking(streamOut, NV_C797_PRIM_SIZE_ONE_F32_BITS, NV_C797_PRIM_SIZE_ONE_F32_BITS, NV_C797_PROVOKING_VERTEX_FIRST);
    if (st != NV_GSP_RM610_OK) return st;

    // 4. Host WFI + 64-bit 16B PTIMER timestamped timeline RELEASE to wake Copy Engine (0xC7B5) + non-stall IRQ + optional TSG YIELD!
    st = nvC56fBuildWfiPush610(NV_C56F_WFI_SCOPE_ALL, tmp, 8u, &n);
    if (st == NV_GSP_RM610_OK) st = nvGa107AppendHostWords(streamOut, tmp, n);
    if (st == NV_GSP_RM610_OK)
        st = nvC56fBuildHostSemaphorePush610(
            desc->signalPresentSemVa40, desc->signalPresentValue64,
            NV_C56F_SEM_OP_RELEASE, true, false, true, true, tmp, 8u, &n);
    if (st == NV_GSP_RM610_OK) st = nvGa107AppendHostWords(streamOut, tmp, n);
    if (st == NV_GSP_RM610_OK && desc->nonStallInterruptToken != 0u) {
        st = nvC56fBuildNonStallInterruptPush610(desc->nonStallInterruptToken, tmp, 8u, &n);
        if (st == NV_GSP_RM610_OK) st = nvGa107AppendHostWords(streamOut, tmp, n);
    }
    if (st == NV_GSP_RM610_OK && desc->yieldTsgAfterRelease) {
        st = nvC56fBuildYieldTsgPush610(tmp, 8u, &n);
        if (st == NV_GSP_RM610_OK) st = nvGa107AppendHostWords(streamOut, tmp, n);
    }
    return st;
}

#endif // NV_GA107_SYNC_HEALTH_FORENSICS610_HPP
