// SPDX-License-Identifier: MIT
// GA107 610.57.04 Unified 8-Stage Extended Live Silicon Audit & Capability
// Cross-Check Orchestrator.
//
// Composes all live 610.57.04 RM_CONTROL discovery layers into one stack-safe,
// fail-closed boot audit:
//   Stage 1: Simulation check, GET_ENGINES_V2, GPC/TPC/ZCULL floorplan, OEM board
//   Stage 2: GET_CLASSLIST_V2 (8 GA107 classes), brand/subdevices, FIFO caps
//   Stage 3: GSP firmware version/features & live GSP-RM heap pressure (<85%)
//   Stage 4: GR_GET_ZCULL_INFO bank geometry
//   Stage 5: PERF power source, Semaphore surface layout, Static BAR1, WPR1/WPR2
//   Stage 6: RC error count, RC watchdog state, RC recovery state
//   Stage 7: Optional NV90F1 VASpace Host-RM size & VAS heap info (when hVaspace != 0)
//   Stage 8: Optional 5-notifier core GA107 event subscription (when requested).
//
// Stack-safe: caller supplies NVGa107ExtendedProbeWorkspace610 off the kernel stack.
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_EXTENDED_PROBE610_HPP
#define NV_GA107_EXTENDED_PROBE610_HPP

#include "NVGa107EngineTopologyBoard610.hpp"
#include "NVGa107ClassListFifo610.hpp"
#include "NVGa107GspEventHeap610.hpp"
#include "NVGa107PerfBar1Sem610.hpp"
#include "NVGa107RcWatchdogIommu610.hpp"
#include "NVGa107VaspaceFault610.hpp"
#include "NVAmpereZcullMme610.hpp"

// Stage completion bitmask flags.
#define NV_GA107_EXT_STAGE_TOPOLOGY_BOARD              (1u << 0)
#define NV_GA107_EXT_STAGE_CLASSLIST_FIFO              (1u << 1)
#define NV_GA107_EXT_STAGE_GSP_HEAP                    (1u << 2)
#define NV_GA107_EXT_STAGE_ZCULL_GEOM                  (1u << 3)
#define NV_GA107_EXT_STAGE_PERF_BAR1_WPR               (1u << 4)
#define NV_GA107_EXT_STAGE_RC_WATCHDOG                 (1u << 5)
#define NV_GA107_EXT_STAGE_VASPACE_HEAP                (1u << 6)
#define NV_GA107_EXT_STAGE_CORE_EVENTS                 (1u << 7)

// Extended silicon readiness verdicts.
enum NVGa107ExtendedAuditVerdict610 : NVU32 {
    NV_GA107_EXT_VERDICT_READY_FULL_ACCEL          = 0u,
    NV_GA107_EXT_VERDICT_DEGRADED_SIMULATION       = 1u,
    NV_GA107_EXT_VERDICT_DEGRADED_MISSING_CLASSES  = 2u,
    NV_GA107_EXT_VERDICT_DEGRADED_GSP_HEAP_PRESSURE = 3u,
    NV_GA107_EXT_VERDICT_DEGRADED_RC_ERRORS_PENDING = 4u,
    NV_GA107_EXT_VERDICT_DEGRADED_WPR2_INACTIVE    = 5u,
    NV_GA107_EXT_VERDICT_FAILED_FATAL              = 6u
};

// Caller-owned off-stack workspace keeping 256 KiB RPC scratch off the macOS kernel stack!
struct NVGa107ExtendedProbeWorkspace610 {
    NVGspRmBootstrap610Workspace rmWs;
};

struct NVGa107ExtendedAuditOptions610 {
    NVU32 hVaspace;             // 0 = skip Stage 7 VASpace query
    bool subscribeCoreEvents;   // true = subscribe 5 core notifiers in Stage 8
    bool queryOemBoardInfo;     // optional (some consumer laptops lack InfoROM OEM object)
};

struct NVGa107ExtendedAuditReport610 {
    NVU32 completedStagesMask;
    NVU32 failedStageBit;
    NVGspRm610Status lastStatus;
    NVGa107ExtendedAuditVerdict610 verdict;

    // Stage 1: Engine / Topology / Board
    NVU32 simulationType;
    bool isLiveSilicon;
    NVGa107EngineInventory610 engines;
    NVGa107GpcFloorplan610 floorplan;
    NVGa107OemBoardInfo610 oemBoard;

    // Stage 2: ClassList / Brand / FIFO
    NVGa107ClassListAudit610 classAudit;
    NVGa107DeviceBrandInfo610 brandInfo;
    NVGa107FifoCapsAndProps610 fifoCaps;

    // Stage 3: GSP Features & RM Heap
    NVGa107GspFeatures610 gspFeatures;
    NVGa107GspRmHeapStats610 gspHeap;

    // Stage 4: ZCULL Geometry
    NVGa107ZcullInfo610 zcullInfo;

    // Stage 5: PERF / SemLayout / StaticBAR1 / WPR2
    NVU32 powerSource;
    NVGa107SemSurfaceLayout610 semLayout;
    NVGa107StaticBar1Info610 staticBar1;
    NVGa107WprRegionInfo610 wprInfo;

    // Stage 6: RC / Watchdog / Recovery
    NVU32 rcErrorCount;
    NVGa107RcWatchdogInfo610 watchdogInfo;
    bool rcRecoveryEnabled;

    // Stage 7 (optional): VASpace
    NVGspWprU64 hostRmManagedVaMiB;
    NVGa107VasHeapInfo610 vasHeap;

    // Stage 8 (optional): Event Subscription
    NVU32 subscribedCoreEventsCount;
};

static inline NVGa107ExtendedAuditVerdict610 nvGa107ClassifyExtendedAudit610(
    const NVGa107ExtendedAuditReport610 *r)
{
    if (!r) return NV_GA107_EXT_VERDICT_FAILED_FATAL;
    const NVU32 kMandatory = NV_GA107_EXT_STAGE_TOPOLOGY_BOARD |
                             NV_GA107_EXT_STAGE_CLASSLIST_FIFO |
                             NV_GA107_EXT_STAGE_GSP_HEAP |
                             NV_GA107_EXT_STAGE_ZCULL_GEOM |
                             NV_GA107_EXT_STAGE_PERF_BAR1_WPR |
                             NV_GA107_EXT_STAGE_RC_WATCHDOG;
    if ((r->completedStagesMask & kMandatory) != kMandatory)
        return NV_GA107_EXT_VERDICT_FAILED_FATAL;
    if (!r->engines.hasGraphics || r->engines.copyEngineCount == 0u || !r->semLayout.sem64Supported)
        return NV_GA107_EXT_VERDICT_FAILED_FATAL;
    if (!r->classAudit.allRequiredGa107Present)
        return NV_GA107_EXT_VERDICT_DEGRADED_MISSING_CLASSES;
    if (!r->isLiveSilicon)
        return NV_GA107_EXT_VERDICT_DEGRADED_SIMULATION;
    if (!r->wprInfo.wpr2Active)
        return NV_GA107_EXT_VERDICT_DEGRADED_WPR2_INACTIVE;
    if (r->gspHeap.highPressureWarning)
        return NV_GA107_EXT_VERDICT_DEGRADED_GSP_HEAP_PRESSURE;
    if (r->rcErrorCount > 0u)
        return NV_GA107_EXT_VERDICT_DEGRADED_RC_ERRORS_PENDING;
    return NV_GA107_EXT_VERDICT_READY_FULL_ACCEL;
}

// Execute complete 8-stage extended live GA107 silicon audit.
static inline NVGspRm610Status nvGa107RunExtendedSiliconAudit610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGa107ExtendedAuditOptions610 *opts,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    NVGa107ExtendedProbeWorkspace610 *ws,
    NVGa107ExtendedAuditReport610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->deviceAllocated || !core->subdeviceAllocated ||
        !opts || !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};
    out->verdict = NV_GA107_EXT_VERDICT_FAILED_FATAL;

    // Stage 1: Simulation check, Active Engines, Harvested GPC/TPC/ZCULL Floorplan, optional OEM Board.
    NVGspRm610Status st = nvGa107GpuQuerySimulationInfo610(
        session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs,
        &out->simulationType, &out->isLiveSilicon);
    if (st == NV_GSP_RM610_OK)
        st = nvGa107GpuQueryEnginesV2610(session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->engines);
    if (st == NV_GSP_RM610_OK)
        st = nvGa107GpuQueryGpcTpcZcullFloorplan610(session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->floorplan);
    if (st == NV_GSP_RM610_OK && opts->queryOemBoardInfo)
        (void)nvGa107GpuQueryOemBoardInfo610(session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->oemBoard);
    if (st != NV_GSP_RM610_OK) { out->failedStageBit = NV_GA107_EXT_STAGE_TOPOLOGY_BOARD; out->lastStatus = st; return st; }
    out->completedStagesMask |= NV_GA107_EXT_STAGE_TOPOLOGY_BOARD;

    // Stage 2: Supported ClassList, Brand/Subdevices, FIFO Caps & Context Props.
    st = nvGa107QuerySupportedClassList610(session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->classAudit);
    if (st == NV_GSP_RM610_OK)
        st = nvGa107QueryNumSubdevicesAndBrand610(session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->brandInfo);
    if (st == NV_GSP_RM610_OK)
        st = nvGa107FifoQueryCapsAndCtxProps610(session, core, NV_GA107_ENG_GRAPHICS, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->fifoCaps);
    if (st != NV_GSP_RM610_OK) { out->failedStageBit = NV_GA107_EXT_STAGE_CLASSLIST_FIFO; out->lastStatus = st; return st; }
    out->completedStagesMask |= NV_GA107_EXT_STAGE_CLASSLIST_FIFO;

    // Stage 3: GSP Firmware Features & RM Heap Pressure.
    st = nvGa107GspQueryFeatures610(session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->gspFeatures);
    if (st == NV_GSP_RM610_OK)
        st = nvGa107GspQueryRmHeapStats610(session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->gspHeap);
    if (st != NV_GSP_RM610_OK) { out->failedStageBit = NV_GA107_EXT_STAGE_GSP_HEAP; out->lastStatus = st; return st; }
    out->completedStagesMask |= NV_GA107_EXT_STAGE_GSP_HEAP;

    // Stage 4: ZCULL Hardware Geometry.
    st = nvGa107GrQueryZcullInfo610(session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->zcullInfo);
    if (st != NV_GSP_RM610_OK) { out->failedStageBit = NV_GA107_EXT_STAGE_ZCULL_GEOM; out->lastStatus = st; return st; }
    out->completedStagesMask |= NV_GA107_EXT_STAGE_ZCULL_GEOM;

    // Stage 5: PERF Power Source, Semaphore Surface Layout, Static BAR1 & WPR1/WPR2 Carveout.
    st = nvGa107PerfQueryPowerState610(session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->powerSource);
    if (st == NV_GSP_RM610_OK)
        st = nvGa107FbQuerySemaphoreSurfaceLayout610(session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->semLayout);
    if (st == NV_GSP_RM610_OK)
        st = nvGa107FbQueryStaticBar1Info610(session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->staticBar1);
    if (st == NV_GSP_RM610_OK)
        st = nvGa107FbQueryWprRegionInfo610(session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->wprInfo);
    if (st != NV_GSP_RM610_OK) { out->failedStageBit = NV_GA107_EXT_STAGE_PERF_BAR1_WPR; out->lastStatus = st; return st; }
    out->completedStagesMask |= NV_GA107_EXT_STAGE_PERF_BAR1_WPR;

    // Stage 6: RC Error Count, Watchdog Info & Recovery State.
    st = nvGa107RcQueryErrorCount610(session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->rcErrorCount);
    if (st == NV_GSP_RM610_OK)
        st = nvGa107RcQueryWatchdogInfo610(session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->watchdogInfo);
    if (st == NV_GSP_RM610_OK)
        st = nvGa107RcGetRecoveryState610(session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->rcRecoveryEnabled);
    if (st != NV_GSP_RM610_OK) { out->failedStageBit = NV_GA107_EXT_STAGE_RC_WATCHDOG; out->lastStatus = st; return st; }
    out->completedStagesMask |= NV_GA107_EXT_STAGE_RC_WATCHDOG;

    // Stage 7 (optional): NV90F1 VASpace Host-RM Size & Heap Info.
    if (opts->hVaspace != 0u) {
        st = nvGa107VaspaceQueryHostRmManagedSize610(session, core, opts->hVaspace, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->hostRmManagedVaMiB);
        if (st == NV_GSP_RM610_OK)
            st = nvGa107VaspaceQueryHeapInfo610(session, core, opts->hVaspace, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->vasHeap);
        if (st != NV_GSP_RM610_OK) { out->failedStageBit = NV_GA107_EXT_STAGE_VASPACE_HEAP; out->lastStatus = st; return st; }
        out->completedStagesMask |= NV_GA107_EXT_STAGE_VASPACE_HEAP;
    }

    // Stage 8 (optional): Subscribe all 5 Core GA107 Driver Event Notifiers.
    if (opts->subscribeCoreEvents) {
        st = nvGa107EventConfigureCoreDriverSet610(session, core, true, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->subscribedCoreEventsCount);
        if (st != NV_GSP_RM610_OK) { out->failedStageBit = NV_GA107_EXT_STAGE_CORE_EVENTS; out->lastStatus = st; return st; }
        out->completedStagesMask |= NV_GA107_EXT_STAGE_CORE_EVENTS;
    }

    out->lastStatus = NV_GSP_RM610_OK;
    out->verdict = nvGa107ClassifyExtendedAudit610(out);
    return NV_GSP_RM610_OK;
}

#endif // NV_GA107_EXTENDED_PROBE610_HPP
