// SPDX-License-Identifier: MIT
// GA107 Top-Level Shipping macOS IOService Boot-to-Metal3-Ready Lifecycle
// Orchestrator.
//
// Unifies the entire GA107 610.57.04 kernel driver stack into one deterministic,
// fail-closed state machine:
//   - NVGa107ExtendedProbe610 (8-stage live silicon audit + core event subscription)
//   - NVGa107Supervisor610    (IRQ demux + Xid policy + 8-client fault isolation + sleep/wake)
//   - NVGa107UserClientV3610  (32-selector 0..31 macOS IOUserClient ABI v3)
//   - NVGa107PerfBar1Sem610   (GSP-RM GPU idle notification across S3/S4/GC6 sleep-wake).
//
// State machine:
//   COLD -> LIVE_FULL_METAL3 (READY_FULL_ACCEL) or LIVE_DEGRADED (non-fatal degraded)
//        -> SLEEPING_GC6 -> LIVE_* on clean wake with non-dead BOOT_0
//        -> FAULT_QUARANTINED (unrecoverable device Xid) or LINK_LOST (dead BAR0 read / Xid 79)
//        -> STOPPED (clean event unsubscribe + teardown).
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_IOKIT_BOOT_ORCHESTRATOR610_HPP
#define NV_GA107_IOKIT_BOOT_ORCHESTRATOR610_HPP

#include "NVGa107Supervisor610.hpp"
#include "NVGa107UserClientV3610.hpp"

enum NVGa107OrchState610 : NVU32 {
    NV_ORCH_STATE_COLD              = 0u,
    NV_ORCH_STATE_LIVE_FULL_METAL3  = 1u,
    NV_ORCH_STATE_LIVE_DEGRADED     = 2u,
    NV_ORCH_STATE_SLEEPING_GC6      = 3u,
    NV_ORCH_STATE_FAULT_QUARANTINED = 4u,
    NV_ORCH_STATE_LINK_LOST         = 5u,
    NV_ORCH_STATE_STOPPED           = 6u
};

enum NVGa107OrchStatus610 : NVU32 {
    NV_ORCH_OK                      = 0u,
    NV_ORCH_ERR_ARGUMENT            = 1u,
    NV_ORCH_ERR_STATE               = 2u,
    NV_ORCH_ERR_AUDIT_FATAL         = 3u,
    NV_ORCH_ERR_SUPERVISOR          = 4u,
    NV_ORCH_ERR_QUARANTINED         = 5u,
    NV_ORCH_ERR_LINK_LOST           = 6u,
    NV_ORCH_ERR_RM                  = 7u
};

struct NVGa107BootOrchestrator610 {
    bool initialized;
    NVGa107OrchState610 state;
    NVGa107OrchState610 stateBeforeSleep;
    bool coreEventsSubscribed;
    NVGa107Supervisor610 supervisor;
    NVGa107ExtendedAuditReport610 auditReport;
    NVGa107Gc6State610 gc6State;
    NVU32 dispatchedUcCalls;
    NVU32 blockedUcCalls;
    NVU32 completedSleeps;
    NVU32 completedWakes;
};

static inline bool nvGa107OrchestratorInit610(
    NVGa107BootOrchestrator610 *orch, NVGa107ContextManager610 *ctxMgr)
{
    if (!orch || !ctxMgr || !ctxMgr->initialized) return false;
    *orch = {};
    if (!nvGa107SupervisorInit610(&orch->supervisor, ctxMgr)) return false;
    orch->state = NV_ORCH_STATE_COLD;
    orch->initialized = true;
    return true;
}

static inline bool nvGa107OrchestratorIsLive(const NVGa107BootOrchestrator610 *orch)
{
    return orch && orch->initialized &&
           (orch->state == NV_ORCH_STATE_LIVE_FULL_METAL3 || orch->state == NV_ORCH_STATE_LIVE_DEGRADED);
}

// Run 8-stage extended live silicon audit, attach supervisor live, and enter LIVE_FULL_METAL3 or LIVE_DEGRADED!
static inline NVGa107OrchStatus610 nvGa107OrchestratorBringUp610(
    NVGa107BootOrchestrator610 *orch,
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGa107ExtendedAuditOptions610 *auditOpts,
    const NVGa107IntrVectorTable610 *intrVectors,
    NVU32 boot0Observed,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    NVGa107ExtendedProbeWorkspace610 *probeWs)
{
    if (!orch || !orch->initialized || !session || !core || !auditOpts ||
        !intrVectors || !io || !timing || !budget || !shared || !probeWs)
        return NV_ORCH_ERR_ARGUMENT;
    if (orch->state != NV_ORCH_STATE_COLD)
        return NV_ORCH_ERR_STATE;
    if (nvLooksLikeDeadRead(boot0Observed)) {
        orch->state = NV_ORCH_STATE_LINK_LOST;
        return NV_ORCH_ERR_LINK_LOST;
    }

    const auto st = nvGa107RunExtendedSiliconAudit610(
        session, core, auditOpts, io, timing, budget, shared, sharedCapacity, probeWs, &orch->auditReport);
    if (st != NV_GSP_RM610_OK || orch->auditReport.verdict == NV_GA107_EXT_VERDICT_FAILED_FATAL)
        return NV_ORCH_ERR_AUDIT_FATAL;

    if (nvGa107SupervisorAttachLive610(&orch->supervisor, intrVectors, boot0Observed) != NV_SUP_OUTCOME_OK)
        return NV_ORCH_ERR_SUPERVISOR;

    orch->coreEventsSubscribed = (orch->auditReport.subscribedCoreEventsCount == 5u);
    orch->state = (orch->auditReport.verdict == NV_GA107_EXT_VERDICT_READY_FULL_ACCEL)
        ? NV_ORCH_STATE_LIVE_FULL_METAL3
        : NV_ORCH_STATE_LIVE_DEGRADED;
    return NV_ORCH_OK;
}

// Route any of the 32 IOUserClient v3 selectors (0..31) through orchestrator state + supervisor telemetry!
static inline NVGa107UcStatus nvGa107OrchestratorDispatchUserClientV3610(
    NVGa107BootOrchestrator610 *orch,
    NVGa107UcV3DispatchContext610 *v3Ctx,
    NVU32 selector,
    const void *inBuf, NVU32 inBytes,
    void *outBuf, NVU32 outBytes)
{
    if (!orch || !orch->initialized || !v3Ctx) return NV_GA107_UC_ERR_ARGUMENT;

    const bool readOnlySummary = (selector == NV_GA107_UC_SEL_QUERY_EXTENDED_AUDIT ||
                                  selector == NV_GA107_UC_SEL_QUERY_DEVICE_DESCRIPTOR ||
                                  selector == NV_GA107_UC_SEL_QUERY_METAL_LIMITS);
    if (orch->state == NV_ORCH_STATE_COLD || orch->state == NV_ORCH_STATE_STOPPED ||
        orch->state == NV_ORCH_STATE_LINK_LOST ||
        (orch->state == NV_ORCH_STATE_FAULT_QUARANTINED && !readOnlySummary)) {
        ++orch->blockedUcCalls;
        return NV_GA107_UC_ERR_RUNTIME;
    }

    v3Ctx->extendedAudit = &orch->auditReport;
    v3Ctx->v2.gc6State = &orch->gc6State;
    v3Ctx->v2.anyClientQuarantined = nvGa107SupervisorAnyClientQuarantined610(&orch->supervisor);

    const auto st = nvGa107UcDispatchV3Call610(v3Ctx, selector, inBuf, inBytes, outBuf, outBytes);
    if (st == NV_GA107_UC_OK) ++orch->dispatchedUcCalls;
    else ++orch->blockedUcCalls;
    return st;
}

// Process one hardware IRQ + GSP event snapshot through supervisor & update orchestrator fault state!
static inline NVGa107SupervisorOutcome610 nvGa107OrchestratorProcessIrq610(
    NVGa107BootOrchestrator610 *orch,
    const NVGa107IntrSnapshot610 *irqSnap,
    const NVGspEventTracker610 *events,
    NVU32 attributedFaultClientId,
    NVGa107SupervisorStepReport610 *reportOut)
{
    if (!orch || !orch->initialized || !irqSnap || !events || !reportOut)
        return NV_SUP_OUTCOME_ERR_ARGUMENT;
    if (!nvGa107OrchestratorIsLive(orch))
        return NV_SUP_OUTCOME_ERR_STATE;

    const auto out = nvGa107SupervisorProcessIrqAndEvents610(
        &orch->supervisor, irqSnap, events, attributedFaultClientId, reportOut);
    if (out == NV_SUP_OUTCOME_LINK_LOST)
        orch->state = NV_ORCH_STATE_LINK_LOST;
    else if (out == NV_SUP_OUTCOME_DEVICE_QUARANTINED)
        orch->state = NV_ORCH_STATE_FAULT_QUARANTINED;
    return out;
}

// Enter macOS S3/S4/GC6 sleep: checks supervisor clean-sleep gate, notifies GSP-RM idle, flips gc6State!
static inline NVGa107OrchStatus610 nvGa107OrchestratorEnterSleep610(
    NVGa107BootOrchestrator610 *orch,
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!orch || !orch->initialized || !session || !core || !io || !timing || !budget || !shared || !ws)
        return NV_ORCH_ERR_ARGUMENT;
    if (!nvGa107OrchestratorIsLive(orch))
        return NV_ORCH_ERR_STATE;

    const auto supSt = nvGa107SupervisorBeginSleep610(&orch->supervisor);
    if (supSt == NV_SUP_OUTCOME_ERR_QUARANTINED) return NV_ORCH_ERR_QUARANTINED;
    if (supSt != NV_SUP_OUTCOME_OK) return NV_ORCH_ERR_SUPERVISOR;

    if (nvGa107PerfNotifyGpuIdle610(session, core, true, io, timing, budget, shared, sharedCapacity, ws, nullptr) != NV_GSP_RM610_OK) {
        // Restore supervisor to LIVE if GSP-RM refused idle notification!
        (void)nvGa107SupervisorCompleteWake610(&orch->supervisor, orch->supervisor.lifecycle.boot0Observed);
        return NV_ORCH_ERR_RM;
    }

    orch->stateBeforeSleep = orch->state;
    orch->state = NV_ORCH_STATE_SLEEPING_GC6;
    orch->gc6State.inGc6 = true;
    ++orch->completedSleeps;
    return NV_ORCH_OK;
}

// Wake from macOS S3/S4/GC6 sleep: validates fresh non-dead BOOT_0 & clears GSP-RM idle!
static inline NVGa107OrchStatus610 nvGa107OrchestratorWake610(
    NVGa107BootOrchestrator610 *orch, NVU32 freshBoot0,
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!orch || !orch->initialized || !session || !core || !io || !timing || !budget || !shared || !ws)
        return NV_ORCH_ERR_ARGUMENT;
    if (orch->state != NV_ORCH_STATE_SLEEPING_GC6)
        return NV_ORCH_ERR_STATE;

    const auto supSt = nvGa107SupervisorCompleteWake610(&orch->supervisor, freshBoot0);
    if (supSt == NV_SUP_OUTCOME_LINK_LOST) {
        orch->state = NV_ORCH_STATE_LINK_LOST;
        orch->gc6State.inGc6 = false;
        return NV_ORCH_ERR_LINK_LOST;
    }
    if (supSt != NV_SUP_OUTCOME_OK) return NV_ORCH_ERR_SUPERVISOR;

    if (nvGa107PerfNotifyGpuIdle610(session, core, false, io, timing, budget, shared, sharedCapacity, ws, nullptr) != NV_GSP_RM610_OK) {
        orch->state = NV_ORCH_STATE_FAULT_QUARANTINED;
        return NV_ORCH_ERR_RM;
    }

    orch->gc6State.inGc6 = false;
    orch->state = (orch->stateBeforeSleep == NV_ORCH_STATE_LIVE_DEGRADED)
        ? NV_ORCH_STATE_LIVE_DEGRADED
        : NV_ORCH_STATE_LIVE_FULL_METAL3;
    ++orch->completedWakes;
    return NV_ORCH_OK;
}

// Cleanly shut down driver: unsubscribe core events (if live & subscribed) and enter STOPPED!
static inline NVGa107OrchStatus610 nvGa107OrchestratorShutdown610(
    NVGa107BootOrchestrator610 *orch,
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!orch || !orch->initialized) return NV_ORCH_ERR_ARGUMENT;
    if (orch->state == NV_ORCH_STATE_STOPPED) return NV_ORCH_OK;

    if (orch->coreEventsSubscribed && orch->state != NV_ORCH_STATE_LINK_LOST &&
        session && core && io && timing && budget && shared && ws) {
        (void)nvGa107EventConfigureCoreDriverSet610(
            session, core, false, io, timing, budget, shared, sharedCapacity, ws, nullptr);
        orch->coreEventsSubscribed = false;
    }
    nvGa107SupervisorQuarantineAllClients610(&orch->supervisor);
    orch->gc6State.inGc6 = false;
    orch->state = NV_ORCH_STATE_STOPPED;
    return NV_ORCH_OK;
}

#endif // NV_GA107_IOKIT_BOOT_ORCHESTRATOR610_HPP
