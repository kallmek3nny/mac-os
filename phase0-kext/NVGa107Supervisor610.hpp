// SPDX-License-Identifier: MIT
// GA107 Unified Top-Level Driver Supervisor & Self-Healing Fault Coordinator:
//   - Ties together live hardware IRQ demuxing (NVGa107IntrVectors610),
//     official nverror.h Xid policy (NVGa107XidPolicy610), driver power/link
//     lifecycle (NVGa107DriverLifecycle), and 8-process isolated GPU contexts
//     (NVGa107ContextManager610) into ONE fail-closed state controller!
//   - Guarantees:
//       1. Dead-read IRQ OR Xid 79/167 -> immediate LINK_LOST + all clients quarantined
//       2. Fatal GSP/PMU/DRAM/uncontained Xid -> device SUSPENDED_QUARANTINED + all clients quarantined
//       3. Contained MMU/GR/CE fault on active Client K -> isolates ONLY Client K
//          while GPU stays LIVE and Clients != K continue uninterrupted!
//       4. Unattributed contained fault escalates safely to device quarantine (never dropped!)
//       5. Client recovery requires BOTH hardware RC reset AND MMU TLB invalidation confirmed!
//       6. Clean sleep refused if any client remains quarantined or GPU is LINK_LOST.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_SUPERVISOR610_HPP
#define NV_GA107_SUPERVISOR610_HPP

#include "NVGa107ContextManager610.hpp"
#include "NVGa107DriverLifecycle.hpp"
#include "NVGa107IntrVectors610.hpp"
#include "NVGa107XidPolicy610.hpp"

enum NVGa107SupervisorOutcome610 : NVU32 {
    NV_SUP_OUTCOME_OK                  = 0u, // Healthy wakeups; GPU remains LIVE
    NV_SUP_OUTCOME_CLIENT_ISOLATED     = 1u, // Contained fault: single client quarantined; GPU stays LIVE
    NV_SUP_OUTCOME_DEVICE_QUARANTINED  = 2u, // Device-fatal fault: all clients quarantined; needs GPU reset/reload
    NV_SUP_OUTCOME_LINK_LOST           = 3u, // PCIe link lost / dead BAR0 read: stop all MMIO!
    NV_SUP_OUTCOME_ERR_ARGUMENT        = 4u,
    NV_SUP_OUTCOME_ERR_STATE           = 5u,
    NV_SUP_OUTCOME_ERR_QUARANTINED     = 6u
};

struct NVGa107SupervisorStepReport610 {
    NVGa107SupervisorOutcome610 outcome;
    NVGa107DemuxedIrq610 demux;
    NVGa107XidAction610 policyAction;
    NVU32 isolatedClientId; // valid (< MAX_CLIENTS) only when outcome == CLIENT_ISOLATED
    bool wakeGspDoorbell;
    bool wakeGr0;
    NVU32 wakeCopyMask;
};

struct NVGa107Supervisor610 {
    bool initialized;
    NVGa107DriverLifecycle610 lifecycle;
    NVGa107IntrVectorTable610 intrVectors;
    NVGa107ContextManager610 *ctxMgr;
    bool clientNeedsRcAndTlbFlush[NV_GA107_CTX_MGR_MAX_CLIENTS];
    bool requiresGpuResetOrReload;
    NVU32 totalIrqEventsProcessed;
    NVU32 totalClientIsolations;
    NVU32 totalClientRecoveries;
};

static inline bool nvGa107SupervisorInit610(
    NVGa107Supervisor610 *sup, NVGa107ContextManager610 *ctxMgr)
{
    if (!sup || !ctxMgr || !ctxMgr->initialized) return false;
    *sup = {};
    nvGa107LifecycleInit610(&sup->lifecycle);
    nvGa107IntrVectorTableInit610(&sup->intrVectors);
    sup->ctxMgr = ctxMgr;
    sup->initialized = true;
    return true;
}

static inline NVGa107SupervisorOutcome610 nvGa107SupervisorAttachLive610(
    NVGa107Supervisor610 *sup,
    const NVGa107IntrVectorTable610 *vectors,
    NVU32 boot0Observed)
{
    if (!sup || !vectors || nvLooksLikeDeadRead(boot0Observed))
        return NV_SUP_OUTCOME_ERR_ARGUMENT;
    if (!sup->initialized || sup->lifecycle.state != NV_DRV_STATE_COLD)
        return NV_SUP_OUTCOME_ERR_STATE;
    if (!vectors->engineVectorsValid && !vectors->staticVectorsValid)
        return NV_SUP_OUTCOME_ERR_ARGUMENT;

    sup->intrVectors = *vectors;
    sup->lifecycle.boot0Observed = boot0Observed;
    sup->lifecycle.state = NV_DRV_STATE_LIVE;
    return NV_SUP_OUTCOME_OK;
}

static inline bool nvGa107SupervisorCanAcceptNewClient610(const NVGa107Supervisor610 *sup)
{
    return sup && sup->initialized &&
           sup->lifecycle.state == NV_DRV_STATE_LIVE &&
           !sup->requiresGpuResetOrReload;
}

static inline void nvGa107SupervisorQuarantineAllClients610(NVGa107Supervisor610 *sup)
{
    for (NVU32 i = 0u; i < NV_GA107_CTX_MGR_MAX_CLIENTS; ++i) {
        if (sup->ctxMgr->clients[i].active) {
            (void)nvGa107CtxMgrQuarantineContext610(sup->ctxMgr, i);
            sup->clientNeedsRcAndTlbFlush[i] = true;
        }
    }
}

static inline bool nvGa107SupervisorAnyClientQuarantined610(const NVGa107Supervisor610 *sup)
{
    if (!sup || !sup->ctxMgr) return true;
    for (NVU32 i = 0u; i < NV_GA107_CTX_MGR_MAX_CLIENTS; ++i) {
        if (sup->ctxMgr->clients[i].active &&
            (sup->ctxMgr->clients[i].faulted || sup->clientNeedsRcAndTlbFlush[i]))
            return true;
    }
    return false;
}

// Process one hardware IRQ snapshot + GSP event tracker state and execute the
// highest-severity containment/wakeup action atomically!
static inline NVGa107SupervisorOutcome610 nvGa107SupervisorProcessIrqAndEvents610(
    NVGa107Supervisor610 *sup,
    const NVGa107IntrSnapshot610 *irqSnap,
    const NVGspEventTracker610 *events,
    NVU32 attributedFaultClientId, // NV_GA107_CTX_MGR_MAX_CLIENTS if unattributed
    NVGa107SupervisorStepReport610 *reportOut)
{
    if (!sup || !irqSnap || !events || !reportOut) return NV_SUP_OUTCOME_ERR_ARGUMENT;
    *reportOut = {};
    reportOut->isolatedClientId = NV_GA107_CTX_MGR_MAX_CLIENTS;

    if (!sup->initialized || sup->lifecycle.state != NV_DRV_STATE_LIVE) {
        reportOut->outcome = NV_SUP_OUTCOME_ERR_STATE;
        return reportOut->outcome;
    }

    ++sup->totalIrqEventsProcessed;
    const auto policy = nvGa107SelectRecoveryActionFromEvents610(events);
    reportOut->policyAction = policy;

    // Priority 1: PCIe dead BAR0 read OR Xid 79 / 167 -> immediate LINK_LOST!
    if (irqSnap->deadReadDetected || policy == NV_XID_ACT_PCI_LINK_LOST_FATAL) {
        sup->lifecycle.state = NV_DRV_STATE_LINK_LOST;
        sup->requiresGpuResetOrReload = true;
        nvGa107SupervisorQuarantineAllClients610(sup);
        reportOut->outcome = NV_SUP_OUTCOME_LINK_LOST;
        return reportOut->outcome;
    }

    // Demux live leaf bits cleanly.
    if (!nvGa107DemuxIntrSnapshot610(&sup->intrVectors, irqSnap, &reportOut->demux)) {
        sup->lifecycle.state = NV_DRV_STATE_LINK_LOST;
        sup->requiresGpuResetOrReload = true;
        nvGa107SupervisorQuarantineAllClients610(sup);
        reportOut->outcome = NV_SUP_OUTCOME_LINK_LOST;
        return reportOut->outcome;
    }

    // Priority 2: Device-fatal GSP / PMU / DRAM / uncontained Xid -> quarantine device!
    if (policy == NV_XID_ACT_GPU_RESET_OR_RELOAD) {
        sup->lifecycle.state = NV_DRV_STATE_SUSPENDED_QUARANTINED;
        sup->requiresGpuResetOrReload = true;
        nvGa107SupervisorQuarantineAllClients610(sup);
        reportOut->outcome = NV_SUP_OUTCOME_DEVICE_QUARANTINED;
        return reportOut->outcome;
    }

    // Priority 3: Contained MMU / GR / CE fault -> isolate ONLY the offending client!
    if (reportOut->demux.nonReplayableMmuFaultFired || policy == NV_XID_ACT_RESET_CHANNEL) {
        if (attributedFaultClientId < NV_GA107_CTX_MGR_MAX_CLIENTS &&
            sup->ctxMgr->clients[attributedFaultClientId].active) {
            (void)nvGa107CtxMgrQuarantineContext610(sup->ctxMgr, attributedFaultClientId);
            sup->clientNeedsRcAndTlbFlush[attributedFaultClientId] = true;
            ++sup->totalClientIsolations;
            reportOut->isolatedClientId = attributedFaultClientId;
            reportOut->wakeGspDoorbell = reportOut->demux.gspCpuDoorbellFired;
            reportOut->outcome = NV_SUP_OUTCOME_CLIENT_ISOLATED;
            return reportOut->outcome;
        }
        // Fail closed: an unattributed fault CANNOT be silently dropped!
        sup->lifecycle.state = NV_DRV_STATE_SUSPENDED_QUARANTINED;
        sup->requiresGpuResetOrReload = true;
        nvGa107SupervisorQuarantineAllClients610(sup);
        reportOut->outcome = NV_SUP_OUTCOME_DEVICE_QUARANTINED;
        return reportOut->outcome;
    }

    // Priority 4: Healthy hardware wakeups!
    reportOut->wakeGspDoorbell = reportOut->demux.gspCpuDoorbellFired;
    reportOut->wakeGr0 = reportOut->demux.gr0NotifyFired;
    reportOut->wakeCopyMask = reportOut->demux.copyNotifyFiredMask;
    reportOut->outcome = NV_SUP_OUTCOME_OK;
    return reportOut->outcome;
}

// Lift quarantine on an isolated client ONLY AFTER both hardware RC channel reset
// AND GPU MMU TLB invalidation succeeded while the GPU remains LIVE!
static inline NVGa107SupervisorOutcome610 nvGa107SupervisorCompleteClientRecovery610(
    NVGa107Supervisor610 *sup,
    NVU32 clientId,
    bool rcResetConfirmed,
    bool mmuTlbInvalidated)
{
    if (!sup || clientId >= NV_GA107_CTX_MGR_MAX_CLIENTS) return NV_SUP_OUTCOME_ERR_ARGUMENT;
    if (!sup->initialized || sup->lifecycle.state != NV_DRV_STATE_LIVE || sup->requiresGpuResetOrReload)
        return NV_SUP_OUTCOME_ERR_STATE;
    if (!rcResetConfirmed || !mmuTlbInvalidated)
        return NV_SUP_OUTCOME_ERR_QUARANTINED;
    if (!sup->ctxMgr->clients[clientId].active || !sup->clientNeedsRcAndTlbFlush[clientId])
        return NV_SUP_OUTCOME_ERR_STATE;

    if (nvGa107CtxMgrRecoverContext610(sup->ctxMgr, clientId) != NV_CTXMGR610_OK)
        return NV_SUP_OUTCOME_ERR_STATE;
    sup->clientNeedsRcAndTlbFlush[clientId] = false;
    ++sup->totalClientRecoveries;
    return NV_SUP_OUTCOME_OK;
}

// Enter macOS S3/S4 sleep: refuses clean sleep if any client is quarantined or GPU not LIVE.
static inline NVGa107SupervisorOutcome610 nvGa107SupervisorBeginSleep610(NVGa107Supervisor610 *sup)
{
    if (!sup) return NV_SUP_OUTCOME_ERR_ARGUMENT;
    if (!sup->initialized || sup->lifecycle.state != NV_DRV_STATE_LIVE || sup->requiresGpuResetOrReload)
        return NV_SUP_OUTCOME_ERR_STATE;
    if (nvGa107SupervisorAnyClientQuarantined610(sup))
        return NV_SUP_OUTCOME_ERR_QUARANTINED;

    sup->lifecycle.state = NV_DRV_STATE_SUSPENDED_CLEAN;
    ++sup->lifecycle.sleepCount;
    return NV_SUP_OUTCOME_OK;
}

// Resume from clean sleep after verifying fresh non-dead BAR0 BOOT_0!
static inline NVGa107SupervisorOutcome610 nvGa107SupervisorCompleteWake610(
    NVGa107Supervisor610 *sup, NVU32 freshBoot0)
{
    if (!sup) return NV_SUP_OUTCOME_ERR_ARGUMENT;
    if (!sup->initialized || sup->lifecycle.state != NV_DRV_STATE_SUSPENDED_CLEAN ||
        sup->requiresGpuResetOrReload)
        return NV_SUP_OUTCOME_ERR_STATE;
    if (nvLooksLikeDeadRead(freshBoot0)) {
        sup->lifecycle.state = NV_DRV_STATE_LINK_LOST;
        sup->requiresGpuResetOrReload = true;
        return NV_SUP_OUTCOME_LINK_LOST;
    }
    sup->lifecycle.boot0Observed = freshBoot0;
    sup->lifecycle.state = NV_DRV_STATE_LIVE;
    ++sup->lifecycle.resumeCount;
    return NV_SUP_OUTCOME_OK;
}

#endif // NV_GA107_SUPERVISOR610_HPP
