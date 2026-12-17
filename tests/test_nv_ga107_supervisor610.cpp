// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107Supervisor610.hpp:
//   - Unified IRQ demux + Xid policy + Driver lifecycle + 8-client context isolation
//   - Healthy IRQ wakeups (CPU_DOORBELL, GR0, COPY4)
//   - Contained MMU/Xid 31 fault isolates ONLY App A while App B stays 100% live!
//   - Client recovery strictly requires BOTH RC reset AND MMU TLB invalidation!
//   - Unattributed contained fault fails closed by quarantining the device
//   - Fatal GSP/Xid 119 quarantines device; dead BAR0 / Xid 79 enters LINK_LOST
//   - Sleep refuses active client quarantine; wake verifies fresh non-dead BOOT_0!
#include "NVGa107Supervisor610.hpp"
#include <cstdio>
#include <memory>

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

static NVGa107IntrVectorTable610 makeVectors()
{
    NVGa107IntrVectorTable610 t = {};
    nvGa107IntrVectorTableInit610(&t);
    t.engineVectorsValid = t.staticVectorsValid = true;
    t.gr0NotifVector = 128u;
    t.copyNotifVectors[4] = 132u; t.copyVectorValidMask = (1u << 4);
    t.cpuDoorbellVector = 156u;
    t.nonReplayableFaultVector = 54u;
    return t;
}

int main()
{
    auto vram = std::make_unique<NVGa107VramAllocator610>();
    NVGspStaticInfo610 si = {};
    si.fbLength = 0x100000000ull; si.numFbRegions = 1u;
    si.fbRegions[0] = {0x00100000ull, 0xefffffffull, 100u, 1u, true, true, false};
    nvGa107VramInitFromStaticInfo610(vram.get(), &si);

    auto mgr = std::make_unique<NVGa107ContextManager610>();
    nvGa107CtxMgrInit610(mgr.get(), vram.get(), 256ull * 1024ull * 1024ull);

    auto sup = std::make_unique<NVGa107Supervisor610>();
    const auto vecs = makeVectors();

    // 1. Supervisor initializes COLD and rejects new clients before attachLive.
    checkBool("supervisor initializes COLD & rejects clients until LIVE",
              nvGa107SupervisorInit610(sup.get(), mgr.get()) &&
              sup->lifecycle.state == NV_DRV_STATE_COLD &&
              !nvGa107SupervisorCanAcceptNewClient610(sup.get()));

    // 2. Dead BOOT_0 refused by attachLive; valid GA107 BOOT_0 transitions COLD -> LIVE!
    checkBool("attachLive refuses dead BOOT_0 and transitions valid GA107 BOOT_0 to LIVE",
              nvGa107SupervisorAttachLive610(sup.get(), &vecs, 0xffffffffu) == NV_SUP_OUTCOME_ERR_ARGUMENT &&
              nvGa107SupervisorAttachLive610(sup.get(), &vecs, 0x177000a1u) == NV_SUP_OUTCOME_OK &&
              sup->lifecycle.state == NV_DRV_STATE_LIVE &&
              nvGa107SupervisorCanAcceptNewClient610(sup.get()));

    // 3. Create two active process contexts (App A & App B) each holding 32 MiB VRAM.
    NVU32 ctxA = 99u, ctxB = 99u, bufA = 99u, bufB = 99u;
    NVGspWprU64 vaA = 0ull, vaB = 0ull;
    const NVGspWprU64 sz32M = 32ull * 1024ull * 1024ull;
    nvGa107CtxMgrCreateContext610(mgr.get(), 1001u, 0ull, &ctxA);
    nvGa107CtxMgrCreateContext610(mgr.get(), 1002u, 0ull, &ctxB);
    nvGa107CtxMgrAllocBuffer610(mgr.get(), ctxA, true, NV_GPUVA_ZONE_SURFACE, sz32M, 0ull, &bufA, &vaA);
    nvGa107CtxMgrAllocBuffer610(mgr.get(), ctxB, true, NV_GPUVA_ZONE_SURFACE, sz32M, 0ull, &bufB, &vaB);
    checkBool("two active clients (App A & App B) hold 64 MiB combined VRAM",
              mgr->activeClientCount == 2u && vram->allocatedBytes == 2ull * sz32M);

    // 4. Healthy hardware IRQ (CPU_DOORBELL + GR0 + COPY4) dispatches exact wakeups!
    NVGa107IntrSnapshot610 snap = {};
    snap.leafPending[4] = (1u << 0) | (1u << 4) | (1u << 28); // 128, 132, 156
    NVGspEventTracker610 ev = {}; nvGspEventTracker610Init(&ev);
    NVGa107SupervisorStepReport610 rep = {};
    checkBool("healthy IRQ delivers wakeGspDoorbell, wakeGr0 & wakeCopyMask(1<<4) while staying LIVE",
              nvGa107SupervisorProcessIrqAndEvents610(sup.get(), &snap, &ev, NV_GA107_CTX_MGR_MAX_CLIENTS, &rep) == NV_SUP_OUTCOME_OK &&
              rep.wakeGspDoorbell && rep.wakeGr0 && rep.wakeCopyMask == (1u << 4) &&
              sup->lifecycle.state == NV_DRV_STATE_LIVE);

    // 5. Contained MMU fault (vec 54 + Xid 31) on App A isolates ONLY App A; App B stays 100% live!
    NVGa107IntrSnapshot610 mmuSnap = {};
    mmuSnap.leafPending[1] = (1u << 22); // vec 54 NON_REPLAYABLE_FAULT
    ev.osErrorLogCount = 1u; ev.lastOsError.exceptType = NV_XID_MMU_FAULT;
    checkBool("contained MMU fault on App A isolates ONLY App A; GPU stays LIVE & App B unaffected!",
              nvGa107SupervisorProcessIrqAndEvents610(sup.get(), &mmuSnap, &ev, ctxA, &rep) == NV_SUP_OUTCOME_CLIENT_ISOLATED &&
              rep.isolatedClientId == ctxA &&
              sup->lifecycle.state == NV_DRV_STATE_LIVE &&
              mgr->clients[ctxA].faulted && !mgr->clients[ctxB].faulted &&
              sup->clientNeedsRcAndTlbFlush[ctxA] && !sup->clientNeedsRcAndTlbFlush[ctxB] &&
              vram->quarantinedBytes == sz32M && vram->allocatedBytes == sz32M);

    // 6. Sleep refused while App A remains quarantined!
    checkBool("clean sleep refused while App A remains quarantined",
              nvGa107SupervisorBeginSleep610(sup.get()) == NV_SUP_OUTCOME_ERR_QUARANTINED &&
              sup->lifecycle.state == NV_DRV_STATE_LIVE);

    // 7. Client recovery refuses if EITHER rcResetConfirmed or mmuTlbInvalidated is false!
    checkBool("client recovery refuses missing RC reset or missing MMU TLB invalidation",
              nvGa107SupervisorCompleteClientRecovery610(sup.get(), ctxA, true, false) == NV_SUP_OUTCOME_ERR_QUARANTINED &&
              nvGa107SupervisorCompleteClientRecovery610(sup.get(), ctxA, false, true) == NV_SUP_OUTCOME_ERR_QUARANTINED &&
              mgr->clients[ctxA].faulted);

    // 8. Client recovery succeeds when BOTH RC reset AND MMU TLB invalidation are confirmed!
    checkBool("client recovery lifts App A quarantine when BOTH RC reset & MMU TLB flush confirmed",
              nvGa107SupervisorCompleteClientRecovery610(sup.get(), ctxA, true, true) == NV_SUP_OUTCOME_OK &&
              !mgr->clients[ctxA].faulted && !sup->clientNeedsRcAndTlbFlush[ctxA] &&
              vram->quarantinedBytes == 0ull && sup->totalClientRecoveries == 1u);

    // 9. Duplicate recovery call on already-healthy client refused with ERR_STATE.
    checkBool("duplicate recovery on already-recovered client refused with ERR_STATE",
              nvGa107SupervisorCompleteClientRecovery610(sup.get(), ctxA, true, true) == NV_SUP_OUTCOME_ERR_STATE);

    // 10. Clean sleep + wake cycle with valid fresh BOOT_0 succeeds!
    checkBool("clean sleep -> wake cycle with valid GA107 BOOT_0 returns to LIVE",
              nvGa107SupervisorBeginSleep610(sup.get()) == NV_SUP_OUTCOME_OK &&
              sup->lifecycle.state == NV_DRV_STATE_SUSPENDED_CLEAN &&
              !nvGa107SupervisorCanAcceptNewClient610(sup.get()) &&
              nvGa107SupervisorCompleteWake610(sup.get(), 0x177000a1u) == NV_SUP_OUTCOME_OK &&
              sup->lifecycle.state == NV_DRV_STATE_LIVE &&
              sup->lifecycle.sleepCount == 1u && sup->lifecycle.resumeCount == 1u);

    // 11. Wake with dead BAR0 BOOT_0 (0xFFFFFFFF) transitions IMMEDIATELY to LINK_LOST!
    nvGa107SupervisorBeginSleep610(sup.get());
    checkBool("wake with dead BAR0 BOOT_0 (0xFFFFFFFF) transitions immediately to LINK_LOST",
              nvGa107SupervisorCompleteWake610(sup.get(), 0xffffffffu) == NV_SUP_OUTCOME_LINK_LOST &&
              sup->lifecycle.state == NV_DRV_STATE_LINK_LOST &&
              sup->requiresGpuResetOrReload &&
              !nvGa107SupervisorCanAcceptNewClient610(sup.get()));

    // 12. Fresh supervisor: unattributed contained fault escalates safely to DEVICE_QUARANTINED!
    nvGa107SupervisorInit610(sup.get(), mgr.get());
    nvGa107SupervisorAttachLive610(sup.get(), &vecs, 0x177000a1u);
    checkBool("unattributed contained fault fails closed -> DEVICE_QUARANTINED (both clients quarantined!)",
              nvGa107SupervisorProcessIrqAndEvents610(sup.get(), &mmuSnap, &ev, NV_GA107_CTX_MGR_MAX_CLIENTS, &rep) == NV_SUP_OUTCOME_DEVICE_QUARANTINED &&
              sup->lifecycle.state == NV_DRV_STATE_SUSPENDED_QUARANTINED &&
              sup->requiresGpuResetOrReload &&
              mgr->clients[ctxA].faulted && mgr->clients[ctxB].faulted);

    // 13. Recovery refused while device is SUSPENDED_QUARANTINED.
    checkBool("client recovery & wake refused while device is SUSPENDED_QUARANTINED",
              nvGa107SupervisorCompleteClientRecovery610(sup.get(), ctxA, true, true) == NV_SUP_OUTCOME_ERR_STATE &&
              nvGa107SupervisorCompleteWake610(sup.get(), 0x177000a1u) == NV_SUP_OUTCOME_ERR_STATE);

    // Reset clients cleanly for next scenario.
    nvGa107CtxMgrRecoverContext610(mgr.get(), ctxA);
    nvGa107CtxMgrRecoverContext610(mgr.get(), ctxB);

    // 14. Fatal GSP RPC timeout (Xid 119) quarantines device & all active clients!
    nvGa107SupervisorInit610(sup.get(), mgr.get());
    nvGa107SupervisorAttachLive610(sup.get(), &vecs, 0x177000a1u);
    nvGspEventTracker610Init(&ev);
    ev.osErrorLogCount = 1u; ev.lastOsError.exceptType = NV_XID_GSP_RPC_TIMEOUT;
    NVGa107IntrSnapshot610 emptySnap = {};
    checkBool("Xid 119 (GSP_RPC_TIMEOUT) transitions device to SUSPENDED_QUARANTINED & isolates all clients",
              nvGa107SupervisorProcessIrqAndEvents610(sup.get(), &emptySnap, &ev, ctxA, &rep) == NV_SUP_OUTCOME_DEVICE_QUARANTINED &&
              sup->requiresGpuResetOrReload && mgr->clients[ctxA].faulted && mgr->clients[ctxB].faulted);

    nvGa107CtxMgrRecoverContext610(mgr.get(), ctxA);
    nvGa107CtxMgrRecoverContext610(mgr.get(), ctxB);

    // 15. Xid 79 (GPU_HAS_FALLEN_OFF_THE_BUS) transitions immediately to LINK_LOST!
    nvGa107SupervisorInit610(sup.get(), mgr.get());
    nvGa107SupervisorAttachLive610(sup.get(), &vecs, 0x177000a1u);
    nvGspEventTracker610Init(&ev);
    ev.osErrorLogCount = 1u; ev.lastOsError.exceptType = NV_XID_FALLEN_OFF_THE_BUS;
    checkBool("Xid 79 (FALLEN_OFF_THE_BUS) transitions immediately to LINK_LOST & quarantines all clients",
              nvGa107SupervisorProcessIrqAndEvents610(sup.get(), &emptySnap, &ev, ctxA, &rep) == NV_SUP_OUTCOME_LINK_LOST &&
              sup->lifecycle.state == NV_DRV_STATE_LINK_LOST &&
              mgr->clients[ctxA].faulted && mgr->clients[ctxB].faulted);

    nvGa107CtxMgrRecoverContext610(mgr.get(), ctxA);
    nvGa107CtxMgrRecoverContext610(mgr.get(), ctxB);

    // 16. Dead-read IRQ snapshot transitions immediately to LINK_LOST even if event tracker is clean!
    nvGa107SupervisorInit610(sup.get(), mgr.get());
    nvGa107SupervisorAttachLive610(sup.get(), &vecs, 0x177000a1u);
    nvGspEventTracker610Init(&ev);
    NVGa107IntrSnapshot610 deadSnap = {}; deadSnap.deadReadDetected = true;
    checkBool("dead-read IRQ snapshot transitions immediately to LINK_LOST",
              nvGa107SupervisorProcessIrqAndEvents610(sup.get(), &deadSnap, &ev, NV_GA107_CTX_MGR_MAX_CLIENTS, &rep) == NV_SUP_OUTCOME_LINK_LOST &&
              sup->lifecycle.state == NV_DRV_STATE_LINK_LOST);

    // 17. Processing IRQ while LINK_LOST refused with ERR_STATE.
    checkBool("processing IRQ while LINK_LOST returns ERR_STATE",
              nvGa107SupervisorProcessIrqAndEvents610(sup.get(), &emptySnap, &ev, NV_GA107_CTX_MGR_MAX_CLIENTS, &rep) == NV_SUP_OUTCOME_ERR_STATE);

    // 18. Double attachLive refused with ERR_STATE.
    nvGa107SupervisorInit610(sup.get(), mgr.get());
    nvGa107SupervisorAttachLive610(sup.get(), &vecs, 0x177000a1u);
    checkBool("double attachLive refused with ERR_STATE",
              nvGa107SupervisorAttachLive610(sup.get(), &vecs, 0x177000a1u) == NV_SUP_OUTCOME_ERR_STATE);

    // 19. Unpopulated vector table refused by attachLive.
    nvGa107SupervisorInit610(sup.get(), mgr.get());
    NVGa107IntrVectorTable610 emptyVecs = {}; nvGa107IntrVectorTableInit610(&emptyVecs);
    checkBool("unpopulated vector table refused by attachLive",
              nvGa107SupervisorAttachLive610(sup.get(), &emptyVecs, 0x177000a1u) == NV_SUP_OUTCOME_ERR_ARGUMENT);

    // 20. Null pointers refused cleanly across all supervisor APIs.
    checkBool("null pointers refused cleanly across all NVGa107Supervisor610 APIs",
              !nvGa107SupervisorInit610(nullptr, mgr.get()) &&
              !nvGa107SupervisorInit610(sup.get(), nullptr) &&
              nvGa107SupervisorAttachLive610(nullptr, &vecs, 0x177000a1u) == NV_SUP_OUTCOME_ERR_ARGUMENT &&
              nvGa107SupervisorProcessIrqAndEvents610(nullptr, &emptySnap, &ev, 0u, &rep) == NV_SUP_OUTCOME_ERR_ARGUMENT &&
              nvGa107SupervisorProcessIrqAndEvents610(sup.get(), &emptySnap, &ev, 0u, nullptr) == NV_SUP_OUTCOME_ERR_ARGUMENT &&
              nvGa107SupervisorCompleteClientRecovery610(nullptr, 0u, true, true) == NV_SUP_OUTCOME_ERR_ARGUMENT &&
              nvGa107SupervisorBeginSleep610(nullptr) == NV_SUP_OUTCOME_ERR_ARGUMENT &&
              nvGa107SupervisorCompleteWake610(nullptr, 0x177000a1u) == NV_SUP_OUTCOME_ERR_ARGUMENT);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
