// SPDX-License-Identifier: MIT
// GA107 Official NVIDIA Xid Error Decoder & Automated Recovery Policy Engine.
//
// All Xid error code values verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/nverror.h:
//   13  = ROBUST_CHANNEL_GR_EXCEPTION
//   31  = ROBUST_CHANNEL_FIFO_ERROR_MMU_ERR_FLT
//   32  = ROBUST_CHANNEL_PBDMA_ERROR
//   39..41, 70..72, 75..77, 85 = ROBUST_CHANNEL_CE0..CE9_ERROR
//   43  = ROBUST_CHANNEL_RESETCHANNEL_VERIF_ERROR
//   44  = ROBUST_CHANNEL_GR_FAULT_DURING_CTXSW
//   45  = ROBUST_CHANNEL_PREEMPTIVE_REMOVAL
//   48  = ROBUST_CHANNEL_GPU_ECC_DBE
//   58  = FB_MEMORY_ERROR
//   62  = PMU_HALT_ERROR
//   69  = ROBUST_CHANNEL_GR_CLASS_ERROR
//   79  = ROBUST_CHANNEL_GPU_HAS_FALLEN_OFF_THE_BUS
//   94  = ROBUST_CHANNEL_CONTAINED_ERROR
//   95  = ROBUST_CHANNEL_UNCONTAINED_ERROR
//   119 = GSP_RPC_TIMEOUT
//   120 = GSP_ERROR
//   154 = GPU_RECOVERY_ACTION_CHANGED
//   158 = GPU_FATAL_TIMEOUT
//   167 = PCIE_FATAL_TIMEOUT
//   169 = SEC2_HALT_ERROR
//   171 = UNCORRECTABLE_DRAM_ERROR.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct MMIO.

#ifndef NV_GA107_XID_POLICY610_HPP
#define NV_GA107_XID_POLICY610_HPP

#include "NVGa107ChannelRecovery610.hpp"

// Verified nverror.h Xid constants.
#define NV_XID_GR_EXCEPTION                       13u
#define NV_XID_MMU_FAULT                          31u
#define NV_XID_PBDMA_ERROR                        32u
#define NV_XID_CE0_ERROR                          39u
#define NV_XID_CE1_ERROR                          40u
#define NV_XID_CE2_ERROR                          41u
#define NV_XID_RESETCHANNEL_VERIF                 43u
#define NV_XID_GR_CTXSW_FAULT                     44u
#define NV_XID_PREEMPTIVE_REMOVAL                 45u
#define NV_XID_GPU_ECC_DBE                        48u
#define NV_XID_FB_MEMORY_ERROR                    58u
#define NV_XID_PMU_HALT_ERROR                     62u
#define NV_XID_GR_CLASS_ERROR                     69u
#define NV_XID_CE3_ERROR                          70u
#define NV_XID_CE4_ERROR                          71u
#define NV_XID_CE5_ERROR                          72u
#define NV_XID_CE6_ERROR                          75u
#define NV_XID_CE7_ERROR                          76u
#define NV_XID_CE8_ERROR                          77u
#define NV_XID_FALLEN_OFF_THE_BUS                 79u
#define NV_XID_CE9_ERROR                          85u
#define NV_XID_CONTAINED_ERROR                    94u
#define NV_XID_UNCONTAINED_ERROR                  95u
#define NV_XID_GSP_RPC_TIMEOUT                    119u
#define NV_XID_GSP_ERROR                          120u
#define NV_XID_GPU_RECOVERY_ACTION_CHANGED        154u
#define NV_XID_GPU_FATAL_TIMEOUT                  158u
#define NV_XID_PCIE_FATAL_TIMEOUT                 167u
#define NV_XID_SEC2_HALT_ERROR                    169u
#define NV_XID_UNCORRECTABLE_DRAM_ERROR           171u

enum NVGa107XidAction610 : NVU32 {
    NV_XID_ACT_LOG_ONLY             = 0u, // Informational / non-fatal telemetry
    NV_XID_ACT_RESET_CHANNEL        = 1u, // Contained channel fault -> STOP_CHANNEL + RESET_CHANNEL
    NV_XID_ACT_GPU_RESET_OR_RELOAD  = 2u, // Uncontained / GSP / PMU / DRAM fatal -> quarantine & reload/reset
    NV_XID_ACT_PCI_LINK_LOST_FATAL  = 3u  // Fallen off bus / PCIe fatal timeout -> LINK_LOST, stop MMIO!
};

struct NVGa107XidClassification610 {
    NVU32 xid;
    const char *name;
    NVGa107XidAction610 action;
    NVGa107RecoveryEngine610 targetEngine;
    NVU32 resetReason;
    bool containedToChannel;
    bool fatalToDevice;
};

static inline bool nvGa107XidIsCeError(NVU32 xid)
{
    return (xid >= NV_XID_CE0_ERROR && xid <= NV_XID_CE2_ERROR) ||
           (xid >= NV_XID_CE3_ERROR && xid <= NV_XID_CE5_ERROR) ||
           (xid >= NV_XID_CE6_ERROR && xid <= NV_XID_CE8_ERROR) ||
           (xid == NV_XID_CE9_ERROR);
}

static inline NVGa107XidClassification610 nvGa107ClassifyXid610(NVU32 xid)
{
    NVGa107XidClassification610 c = {};
    c.xid = xid;
    c.targetEngine = NV_RECOVERY_ENG_GR3D;
    c.resetReason = NV_GA107_RESET_REASON_DEFAULT;

    if (nvGa107XidIsCeError(xid)) {
        c.name = "CE_ENGINE_ERROR";
        c.action = NV_XID_ACT_RESET_CHANNEL;
        c.targetEngine = NV_RECOVERY_ENG_CE;
        c.containedToChannel = true;
        return c;
    }

    switch (xid) {
    case NV_XID_GR_EXCEPTION:
        c.name = "GR_EXCEPTION";
        c.action = NV_XID_ACT_RESET_CHANNEL;
        c.containedToChannel = true;
        return c;
    case NV_XID_MMU_FAULT:
        c.name = "FIFO_MMU_FAULT";
        c.action = NV_XID_ACT_RESET_CHANNEL;
        c.resetReason = NV_GA107_RESET_REASON_MMU_FLT;
        c.containedToChannel = true;
        return c;
    case NV_XID_PBDMA_ERROR:
        c.name = "PBDMA_ERROR";
        c.action = NV_XID_ACT_RESET_CHANNEL;
        c.containedToChannel = true;
        return c;
    case NV_XID_RESETCHANNEL_VERIF:
        c.name = "RESETCHANNEL_VERIF_ERROR";
        c.action = NV_XID_ACT_RESET_CHANNEL;
        c.resetReason = NV_GA107_RESET_REASON_VERIF;
        c.containedToChannel = true;
        return c;
    case NV_XID_GR_CTXSW_FAULT:
        c.name = "GR_FAULT_DURING_CTXSW";
        c.action = NV_XID_ACT_RESET_CHANNEL;
        c.containedToChannel = true;
        return c;
    case NV_XID_PREEMPTIVE_REMOVAL:
        c.name = "PREEMPTIVE_REMOVAL";
        c.action = NV_XID_ACT_RESET_CHANNEL;
        c.resetReason = NV_GA107_RESET_REASON_KILL_PROCESS;
        c.containedToChannel = true;
        return c;
    case NV_XID_GR_CLASS_ERROR:
        c.name = "GR_CLASS_ERROR";
        c.action = NV_XID_ACT_RESET_CHANNEL;
        c.containedToChannel = true;
        return c;
    case NV_XID_CONTAINED_ERROR:
        c.name = "CONTAINED_ERROR";
        c.action = NV_XID_ACT_RESET_CHANNEL;
        c.containedToChannel = true;
        return c;
    case NV_XID_GPU_ECC_DBE:
        c.name = "GPU_ECC_DBE";
        c.action = NV_XID_ACT_GPU_RESET_OR_RELOAD;
        c.fatalToDevice = true;
        return c;
    case NV_XID_FB_MEMORY_ERROR:
        c.name = "FB_MEMORY_ERROR";
        c.action = NV_XID_ACT_GPU_RESET_OR_RELOAD;
        c.fatalToDevice = true;
        return c;
    case NV_XID_PMU_HALT_ERROR:
        c.name = "PMU_HALT_ERROR";
        c.action = NV_XID_ACT_GPU_RESET_OR_RELOAD;
        c.fatalToDevice = true;
        return c;
    case NV_XID_UNCONTAINED_ERROR:
        c.name = "UNCONTAINED_ERROR";
        c.action = NV_XID_ACT_GPU_RESET_OR_RELOAD;
        c.fatalToDevice = true;
        return c;
    case NV_XID_GSP_RPC_TIMEOUT:
        c.name = "GSP_RPC_TIMEOUT";
        c.action = NV_XID_ACT_GPU_RESET_OR_RELOAD;
        c.fatalToDevice = true;
        return c;
    case NV_XID_GSP_ERROR:
        c.name = "GSP_ERROR";
        c.action = NV_XID_ACT_GPU_RESET_OR_RELOAD;
        c.fatalToDevice = true;
        return c;
    case NV_XID_GPU_FATAL_TIMEOUT:
        c.name = "GPU_FATAL_TIMEOUT";
        c.action = NV_XID_ACT_GPU_RESET_OR_RELOAD;
        c.fatalToDevice = true;
        return c;
    case NV_XID_SEC2_HALT_ERROR:
        c.name = "SEC2_HALT_ERROR";
        c.action = NV_XID_ACT_GPU_RESET_OR_RELOAD;
        c.fatalToDevice = true;
        return c;
    case NV_XID_UNCORRECTABLE_DRAM_ERROR:
        c.name = "UNCORRECTABLE_DRAM_ERROR";
        c.action = NV_XID_ACT_GPU_RESET_OR_RELOAD;
        c.fatalToDevice = true;
        return c;
    case NV_XID_FALLEN_OFF_THE_BUS:
        c.name = "GPU_HAS_FALLEN_OFF_THE_BUS";
        c.action = NV_XID_ACT_PCI_LINK_LOST_FATAL;
        c.fatalToDevice = true;
        return c;
    case NV_XID_PCIE_FATAL_TIMEOUT:
        c.name = "PCIE_FATAL_TIMEOUT";
        c.action = NV_XID_ACT_PCI_LINK_LOST_FATAL;
        c.fatalToDevice = true;
        return c;
    case NV_XID_GPU_RECOVERY_ACTION_CHANGED:
        c.name = "GPU_RECOVERY_ACTION_CHANGED";
        c.action = NV_XID_ACT_LOG_ONLY;
        return c;
    default:
        c.name = "UNKNOWN_XID";
        // Fail conservatively on unknown non-zero Xids: log-only only for 0, else reset channel!
        c.action = (xid == 0u) ? NV_XID_ACT_LOG_ONLY : NV_XID_ACT_RESET_CHANNEL;
        c.containedToChannel = (xid != 0u);
        return c;
    }
}

// Synthesize the highest-severity automated recovery action across the entire
// NVGspEventTracker610 state (fatal GSP events outrank Xid / RC faults!).
static inline NVGa107XidAction610 nvGa107SelectRecoveryActionFromEvents610(
    const NVGspEventTracker610 *events)
{
    if (!events) return NV_XID_ACT_GPU_RESET_OR_RELOAD;

    // Evaluate latest Xid if any OS_ERROR_LOG or RC notification arrived.
    NVGa107XidAction610 worst = NV_XID_ACT_LOG_ONLY;
    if (events->osErrorLogCount > 0u) {
        const auto xcls = nvGa107ClassifyXid610(events->lastOsError.exceptType);
        if (xcls.action > worst) worst = xcls.action;
    }
    if (events->rcFaulted && events->lastRc.exceptType != 0u) {
        const auto rcls = nvGa107ClassifyXid610(events->lastRc.exceptType);
        if (rcls.action > worst) worst = rcls.action;
    }
    if (events->fatalGspEventObserved || events->recoveryActionRequired || events->lockdownEngaged) {
        if (NV_XID_ACT_GPU_RESET_OR_RELOAD > worst)
            worst = NV_XID_ACT_GPU_RESET_OR_RELOAD;
    }
    if (events->rcFaulted || events->mmuFaultObserved) {
        if (NV_XID_ACT_RESET_CHANNEL > worst)
            worst = NV_XID_ACT_RESET_CHANNEL;
    }
    return worst;
}

#endif // NV_GA107_XID_POLICY610_HPP
