// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107XidPolicy610.hpp:
//   - Official nverror.h Xid decoding & classification across all severity tiers:
//     Contained channel resets (13, 31, 32, CE0..9, 43, 44, 45, 69, 94),
//     Uncontained/GSP/PMU/DRAM fatal (48, 58, 62, 95, 119, 120, 158, 169, 171),
//     PCI link-lost fatal (79, 167), and informational (154, 0)
//   - Event-tracker highest-severity recovery policy synthesis!
#include "NVGa107XidPolicy610.hpp"
#include <cstdio>
#include <cstring>

static int gChecks = 0, gFailures = 0;

static bool checkBool(const char *label, bool ok)
{
    ++gChecks;
    if (!ok) {
        ++gFailures;
        std::printf("FAIL: %s\n", label);
    }
    return ok;
}

int main()
{
    // 1. Xid 31 (MMU fault) -> RESET_CHANNEL with MMU_FLT reason & contained=true.
    const auto x31 = nvGa107ClassifyXid610(NV_XID_MMU_FAULT);
    checkBool("Xid 31 (MMU fault) classifies as contained RESET_CHANNEL with MMU_FLT reason",
              std::strcmp(x31.name, "FIFO_MMU_FAULT") == 0 &&
              x31.action == NV_XID_ACT_RESET_CHANNEL &&
              x31.resetReason == NV_GA107_RESET_REASON_MMU_FLT &&
              x31.containedToChannel && !x31.fatalToDevice);

    // 2. Xid 13 (GR exception) & 69 (GR class error) & 44 (ctxsw fault) -> contained RESET_CHANNEL GR3D.
    const auto x13 = nvGa107ClassifyXid610(NV_XID_GR_EXCEPTION);
    const auto x44 = nvGa107ClassifyXid610(NV_XID_GR_CTXSW_FAULT);
    const auto x69 = nvGa107ClassifyXid610(NV_XID_GR_CLASS_ERROR);
    checkBool("Xid 13, 44, 69 classify as contained GR3D RESET_CHANNEL",
              x13.action == NV_XID_ACT_RESET_CHANNEL && x13.targetEngine == NV_RECOVERY_ENG_GR3D &&
              x44.action == NV_XID_ACT_RESET_CHANNEL && x69.action == NV_XID_ACT_RESET_CHANNEL);

    // 3. All 10 Copy-Engine Xids (CE0..CE9: 39..41, 70..72, 75..77, 85) route to NV_RECOVERY_ENG_CE!
    const NVU32 ceXids[10] = {39u, 40u, 41u, 70u, 71u, 72u, 75u, 76u, 77u, 85u};
    bool allCeOk = true;
    for (NVU32 x : ceXids) {
        const auto c = nvGa107ClassifyXid610(x);
        if (!nvGa107XidIsCeError(x) || c.action != NV_XID_ACT_RESET_CHANNEL ||
            c.targetEngine != NV_RECOVERY_ENG_CE || !c.containedToChannel)
            allCeOk = false;
    }
    checkBool("all 10 CE0..CE9 Xids route to NV_RECOVERY_ENG_CE contained RESET_CHANNEL", allCeOk);

    // 4. Non-CE adjacent numbers (38, 42, 73, 74, 84, 86) are NOT flagged as CE errors!
    checkBool("non-CE adjacent Xids are not misclassified by nvGa107XidIsCeError",
              !nvGa107XidIsCeError(38u) && !nvGa107XidIsCeError(42u) &&
              !nvGa107XidIsCeError(73u) && !nvGa107XidIsCeError(74u) &&
              !nvGa107XidIsCeError(84u) && !nvGa107XidIsCeError(86u));

    // 5. Xid 32 (PBDMA), 43 (verif), 45 (preemptive kill), 94 (contained) -> contained RESET_CHANNEL.
    const auto x32 = nvGa107ClassifyXid610(NV_XID_PBDMA_ERROR);
    const auto x43 = nvGa107ClassifyXid610(NV_XID_RESETCHANNEL_VERIF);
    const auto x45 = nvGa107ClassifyXid610(NV_XID_PREEMPTIVE_REMOVAL);
    const auto x94 = nvGa107ClassifyXid610(NV_XID_CONTAINED_ERROR);
    checkBool("Xid 32, 43, 45, 94 map to contained RESET_CHANNEL with exact reset reasons",
              x32.action == NV_XID_ACT_RESET_CHANNEL &&
              x43.resetReason == NV_GA107_RESET_REASON_VERIF &&
              x45.resetReason == NV_GA107_RESET_REASON_KILL_PROCESS &&
              x94.action == NV_XID_ACT_RESET_CHANNEL);

    // 6. Xid 79 (GPU fallen off bus) & 167 (PCIe fatal timeout) -> PCI_LINK_LOST_FATAL!
    const auto x79 = nvGa107ClassifyXid610(NV_XID_FALLEN_OFF_THE_BUS);
    const auto x167 = nvGa107ClassifyXid610(NV_XID_PCIE_FATAL_TIMEOUT);
    checkBool("Xid 79 (FALLEN_OFF_THE_BUS) & 167 (PCIE_FATAL_TIMEOUT) classify as PCI_LINK_LOST_FATAL",
              std::strcmp(x79.name, "GPU_HAS_FALLEN_OFF_THE_BUS") == 0 &&
              x79.action == NV_XID_ACT_PCI_LINK_LOST_FATAL && x79.fatalToDevice &&
              x167.action == NV_XID_ACT_PCI_LINK_LOST_FATAL && x167.fatalToDevice);

    // 7. Xid 119 (GSP RPC timeout) & 120 (GSP error) -> GPU_RESET_OR_RELOAD!
    const auto x119 = nvGa107ClassifyXid610(NV_XID_GSP_RPC_TIMEOUT);
    const auto x120 = nvGa107ClassifyXid610(NV_XID_GSP_ERROR);
    checkBool("Xid 119 (GSP_RPC_TIMEOUT) & 120 (GSP_ERROR) classify as fatal GPU_RESET_OR_RELOAD",
              x119.action == NV_XID_ACT_GPU_RESET_OR_RELOAD && x119.fatalToDevice &&
              x120.action == NV_XID_ACT_GPU_RESET_OR_RELOAD && x120.fatalToDevice);

    // 8. Hardware memory/microcontroller fatal Xids (48, 58, 62, 95, 158, 169, 171) -> GPU_RESET_OR_RELOAD!
    const NVU32 fatalXids[7] = {
        NV_XID_GPU_ECC_DBE, NV_XID_FB_MEMORY_ERROR, NV_XID_PMU_HALT_ERROR,
        NV_XID_UNCONTAINED_ERROR, NV_XID_GPU_FATAL_TIMEOUT, NV_XID_SEC2_HALT_ERROR,
        NV_XID_UNCORRECTABLE_DRAM_ERROR
    };
    bool allFatalOk = true;
    for (NVU32 x : fatalXids) {
        const auto c = nvGa107ClassifyXid610(x);
        if (c.action != NV_XID_ACT_GPU_RESET_OR_RELOAD || !c.fatalToDevice || c.containedToChannel)
            allFatalOk = false;
    }
    checkBool("hardware fatal Xids (48/58/62/95/158/169/171) classify as GPU_RESET_OR_RELOAD", allFatalOk);

    // 9. Xid 154 (GPU_RECOVERY_ACTION_CHANGED) & Xid 0 -> LOG_ONLY.
    const auto x154 = nvGa107ClassifyXid610(NV_XID_GPU_RECOVERY_ACTION_CHANGED);
    const auto x0 = nvGa107ClassifyXid610(0u);
    checkBool("Xid 154 and Xid 0 classify as LOG_ONLY",
              x154.action == NV_XID_ACT_LOG_ONLY && x0.action == NV_XID_ACT_LOG_ONLY);

    // 10. Unknown non-zero Xid (e.g. 999) defaults conservatively to RESET_CHANNEL (not silently ignored!).
    const auto xUnk = nvGa107ClassifyXid610(999u);
    checkBool("unknown non-zero Xid (999) fails conservatively to RESET_CHANNEL",
              std::strcmp(xUnk.name, "UNKNOWN_XID") == 0 &&
              xUnk.action == NV_XID_ACT_RESET_CHANNEL && xUnk.containedToChannel);

    // 11. Healthy event tracker selects LOG_ONLY (no action needed).
    NVGspEventTracker610 ev = {};
    nvGspEventTracker610Init(&ev);
    checkBool("healthy event tracker selects NV_XID_ACT_LOG_ONLY",
              nvGa107SelectRecoveryActionFromEvents610(&ev) == NV_XID_ACT_LOG_ONLY);

    // 12. Contained RC fault selects RESET_CHANNEL.
    ev.rcFaulted = true;
    checkBool("RC fault on event tracker selects NV_XID_ACT_RESET_CHANNEL",
              nvGa107SelectRecoveryActionFromEvents610(&ev) == NV_XID_ACT_RESET_CHANNEL);

    // 13. Contained MMU fault observed selects RESET_CHANNEL.
    nvGspEventTracker610Init(&ev);
    ev.mmuFaultObserved = true;
    checkBool("MMU fault observed on event tracker selects NV_XID_ACT_RESET_CHANNEL",
              nvGa107SelectRecoveryActionFromEvents610(&ev) == NV_XID_ACT_RESET_CHANNEL);

    // 14. Fatal GSP event escalates over contained RC fault to GPU_RESET_OR_RELOAD!
    ev.fatalGspEventObserved = true;
    checkBool("fatalGspEventObserved escalates recovery policy to GPU_RESET_OR_RELOAD",
              nvGa107SelectRecoveryActionFromEvents610(&ev) == NV_XID_ACT_GPU_RESET_OR_RELOAD);

    // 15. Lockdown engaged escalates to GPU_RESET_OR_RELOAD.
    nvGspEventTracker610Init(&ev);
    ev.lockdownEngaged = true;
    checkBool("lockdownEngaged escalates recovery policy to GPU_RESET_OR_RELOAD",
              nvGa107SelectRecoveryActionFromEvents610(&ev) == NV_XID_ACT_GPU_RESET_OR_RELOAD);

    // 16. recoveryActionRequired escalates to GPU_RESET_OR_RELOAD.
    nvGspEventTracker610Init(&ev);
    ev.recoveryActionRequired = true;
    checkBool("recoveryActionRequired escalates recovery policy to GPU_RESET_OR_RELOAD",
              nvGa107SelectRecoveryActionFromEvents610(&ev) == NV_XID_ACT_GPU_RESET_OR_RELOAD);

    // 17. Xid 79 (FALLEN_OFF_THE_BUS) in OS_ERROR_LOG outranks fatalGspEvent to PCI_LINK_LOST_FATAL!
    ev.fatalGspEventObserved = true;
    ev.osErrorLogCount = 1u;
    ev.lastOsError.exceptType = NV_XID_FALLEN_OFF_THE_BUS;
    checkBool("Xid 79 in OS_ERROR_LOG outranks GSP fatal to PCI_LINK_LOST_FATAL",
              nvGa107SelectRecoveryActionFromEvents610(&ev) == NV_XID_ACT_PCI_LINK_LOST_FATAL);

    // 18. Xid 119 (GSP_RPC_TIMEOUT) in OS_ERROR_LOG escalates to GPU_RESET_OR_RELOAD.
    nvGspEventTracker610Init(&ev);
    ev.osErrorLogCount = 1u;
    ev.lastOsError.exceptType = NV_XID_GSP_RPC_TIMEOUT;
    checkBool("Xid 119 in OS_ERROR_LOG escalates to GPU_RESET_OR_RELOAD",
              nvGa107SelectRecoveryActionFromEvents610(&ev) == NV_XID_ACT_GPU_RESET_OR_RELOAD);

    // 19. Xid 31 in OS_ERROR_LOG selects RESET_CHANNEL.
    nvGspEventTracker610Init(&ev);
    ev.osErrorLogCount = 1u;
    ev.lastOsError.exceptType = NV_XID_MMU_FAULT;
    checkBool("Xid 31 in OS_ERROR_LOG selects RESET_CHANNEL",
              nvGa107SelectRecoveryActionFromEvents610(&ev) == NV_XID_ACT_RESET_CHANNEL);

    // 20. Null event tracker fails conservatively to GPU_RESET_OR_RELOAD.
    checkBool("null event tracker fails conservatively to GPU_RESET_OR_RELOAD",
              nvGa107SelectRecoveryActionFromEvents610(nullptr) == NV_XID_ACT_GPU_RESET_OR_RELOAD);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
