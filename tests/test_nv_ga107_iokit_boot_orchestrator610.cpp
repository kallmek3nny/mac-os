// SPDX-License-Identifier: MIT
// Host-only full-lifecycle verification of NVGa107IokitBootOrchestrator610.hpp:
//   - COLD -> 8-stage live silicon bring-up -> LIVE_FULL_METAL3 / LIVE_DEGRADED
//   - 32-selector IOUserClient v3 dispatch (Extended Audit + Metal 3 Frame + VRAM Fill)
//   - Contained single-client Xid isolation keeps orchestrator LIVE; fatal Xid/dead BAR0 -> QUARANTINED/LINK_LOST
//   - Clean S3/S4/GC6 sleep-wake (blocking sleep when client quarantined, detecting dead BOOT_0 on wake)
//   - Clean shutdown unsubscribing all 5 core event notifiers & blocking post-stop calls!
#include "NVGa107IokitBootOrchestrator610.hpp"
#include <cstdio>
#include <cstring>
#include <memory>
#include <vector>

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

static void put32(unsigned char *p, NVU32 v)
{
    p[0] = static_cast<unsigned char>(v & 0xffu); p[1] = static_cast<unsigned char>((v >> 8) & 0xffu);
    p[2] = static_cast<unsigned char>((v >> 16) & 0xffu); p[3] = static_cast<unsigned char>((v >> 24) & 0xffu);
}
static void put64(unsigned char *p, NVGspWprU64 v)
{
    put32(p + 0u, static_cast<NVU32>(v & 0xffffffffull));
    put32(p + 4u, static_cast<NVU32>(v >> 32));
}
static NVU32 get32(const unsigned char *p)
{
    return static_cast<NVU32>(p[0]) | (static_cast<NVU32>(p[1]) << 8) |
           (static_cast<NVU32>(p[2]) << 16) | (static_cast<NVU32>(p[3]) << 24);
}
static std::vector<unsigned char> buildWire(NVU32 fn, NVU32 seq, NVU32 tSeq, NVU32 rpcRes,
                                            const std::vector<unsigned char> &pl)
{
    const NVU32 rpcBytes = 32u + static_cast<NVU32>(pl.size());
    const NVU32 totalBytes = 16u + rpcBytes;
    const NVU32 padded = (totalBytes + 4095u) & ~4095u;
    std::vector<unsigned char> out(padded, 0u);
    put32(out.data() + 0u, 0xc0000001u); put32(out.data() + 4u, 0x2510de7eu);
    put32(out.data() + 12u, tSeq); put32(out.data() + 16u, 0x03000000u);
    put32(out.data() + 20u, 0x43505256u); put32(out.data() + 24u, rpcBytes);
    put32(out.data() + 28u, fn); put32(out.data() + 32u, rpcRes); put32(out.data() + 40u, seq);
    if (!pl.empty()) std::memcpy(out.data() + 48u, pl.data(), pl.size());
    NVU32 csum = 0u;
    for (NVU32 i = 0u; i < ((totalBytes + 7u) & ~7u); i += 4u) csum ^= get32(out.data() + i);
    put32(out.data() + 8u, csum);
    return out;
}

struct OrchRmSim {
    NVGspQueuePlan layout = {};
    NVGa107GpuRuntime610 rt = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;

    NVU32 simType = 0u;
    bool failIdle = false;
    NVU32 eventSubCount = 0u, eventUnsubCount = 0u, idleTrueCount = 0u, idleFalseCount = 0u;

    OrchRmSim()
    {
        nvGspBuildQueuePlan610(0u, &layout);
        shared.assign(layout.sharedBytes, 0u);
        NVGspBootCompletionResult comp = {};
        comp.status = NV_GSP_COMPLETION_OBSERVED_INIT_DONE; comp.stage = NV_GSP_COMPLETION_END;
        comp.clockCalls = 4u; comp.lastClockSample = 99000u; comp.sentRpcCount = 2u;
        comp.txWritePtr = 2u; comp.nextTxTransportSequence = 2u;
        comp.rxMessageCount = (layout.statusQueueBytes - 4096u) / 4096u;
        comp.rxHeaderOffset = 32u; comp.rxEntryOffset = 4096u;
        comp.rxReadPtr = 1u; comp.nextRxTransportSequence = 1u;
        comp.statusLinked = comp.initDoneObserved = comp.initDoneSuccessful = comp.initDoneConsumed = true;
        nvGspRpc610InitFromCompletion(&layout, &comp, &rt.session);
        put32(shared.data() + layout.commandQueueOffset + 16u, rt.session.txWritePtr);
        put32(shared.data() + layout.commandQueueOffset + NV_GSP_MSGQ_RX_HEADER_OFFSET, rt.session.rxReadPtr);
        put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
        put32(shared.data() + layout.statusQueueOffset + rt.session.rxHeaderOffset, gspTxReadPtr);
        rt.core.hClient = 0xc1d00001u; rt.core.hDevice = 0xc1d00002u; rt.core.hSubdevice = 0xc1d00003u;
        rt.core.rootAllocated = rt.core.deviceAllocated = rt.core.subdeviceAllocated = true;
    }

    void processTx()
    {
        const NVU32 hostWp = get32(shared.data() + layout.commandQueueOffset + 16u);
        while (gspTxReadPtr != hostWp) {
            const NVU32 firstOff = layout.commandQueueOffset + rt.session.txEntryOffset + gspTxReadPtr * 4096u;
            const NVU32 rpcBytes = get32(shared.data() + firstOff + 24u);
            const NVU32 elems = (16u + rpcBytes + 4095u) / 4096u;
            std::vector<unsigned char> linear(elems * 4096u, 0u);
            for (NVU32 e = 0u; e < elems; ++e) {
                const NVU32 slot = (gspTxReadPtr + e) % rt.session.txMessageCount;
                std::memcpy(linear.data() + e * 4096u,
                            shared.data() + layout.commandQueueOffset + rt.session.txEntryOffset + slot * 4096u, 4096u);
            }
            gspTxReadPtr = (gspTxReadPtr + elems) % rt.session.txMessageCount;
            put32(shared.data() + layout.statusQueueOffset + rt.session.rxHeaderOffset, gspTxReadPtr);

            const NVU32 fn = get32(linear.data() + 28u);
            const NVU32 seq = get32(linear.data() + 40u);
            std::vector<unsigned char> r(linear.data() + 48u, linear.data() + 16u + rpcBytes);
            const NVU32 cmd = get32(r.data() + 8u);
            NVU32 rmStatus = 0u;
            unsigned char *p = r.data() + NV_GSP_RM_CONTROL_610_HEADER_BYTES;

            if (cmd == NV2080_CTRL_CMD_GPU_GET_SIMULATION_INFO_610) {
                put32(p, simType);
            } else if (cmd == NV2080_CTRL_CMD_GPU_GET_ENGINES_V2_610) {
                put32(p, 2u); put32(p + 4u, NV_GA107_ENG_GRAPHICS); put32(p + 8u, NV_GA107_ENG_COPY0);
            } else if (cmd == NV2080_CTRL_CMD_GPU_GET_FERMI_GPC_INFO_610) {
                put32(p, 0x3u);
            } else if (cmd == NV2080_CTRL_CMD_GPU_GET_FERMI_TPC_INFO_610 || cmd == NV2080_CTRL_CMD_GPU_GET_FERMI_ZCULL_INFO_610) {
                put32(p + 4u, 0x1fu);
            } else if (cmd == NV0080_CTRL_CMD_GPU_GET_CLASSLIST_V2_610) {
                const NVU32 cls[8] = { 0xc797u, 0xc7c0u, 0xc7b5u, 0x902du, 0xc56fu, 0xa06cu, 0x90f1u, 0xc561u };
                put32(p, 8u);
                for (NVU32 i = 0u; i < 8u; ++i) put32(p + 4u + i * 4u, cls[i]);
            } else if (cmd == NV0080_CTRL_CMD_GPU_GET_NUM_SUBDEVICES_610) {
                put32(p, 1u);
            } else if (cmd == NV0080_CTRL_CMD_GPU_GET_BRAND_CAPS_610) {
                put32(p, 0u);
            } else if (cmd == NV0080_CTRL_CMD_FIFO_GET_CAPS_V2_610) {
                p[0u] = 0x03u; p[1u] = 0x05u;
            } else if (cmd == NV0080_CTRL_CMD_FIFO_GET_ENGINE_CTX_PROPS_610) {
                put32(p + 4u, 256u); put32(p + 8u, 65536u);
            } else if (cmd == NV0080_CTRL_CMD_FIFO_GET_LATENCY_BUF_SIZE_610) {
                put32(p + 4u, 64u); put32(p + 8u, 256u);
            } else if (cmd == NV2080_CTRL_CMD_GSP_GET_FEATURES_610) {
                put32(p, 1u); p[4u] = 1u; p[5u] = 1u; std::memcpy(p + 6u, "610.57.04-GA107", 15u);
            } else if (cmd == NV2080_CTRL_CMD_GSP_GET_RM_HEAP_STATS_610) {
                const NVGspWprU64 mgd = 64ull << 20; const NVGspWprU64 al = 16ull << 20;
                put64(p + 8u, mgd); put64(p + 16u, mgd - al);
                put64(p + 24u, al); put64(p + 32u, al); put32(p + 48u, 100u);
                put64(p + 56u, al); put64(p + 64u, al); put32(p + 80u, 120u);
            } else if (cmd == NV2080_CTRL_CMD_GR_GET_ZCULL_INFO_610) {
                put32(p + 0u, 16u); put32(p + 4u, 32u); put32(p + 8u, 1024u);
                put32(p + 12u, 4096u); put32(p + 16u, 32u); put32(p + 20u, 32u);
                put32(p + 24u, 64u); put32(p + 28u, 62u); put32(p + 32u, 64u); put32(p + 36u, 64u);
            } else if (cmd == NV2080_CTRL_CMD_PERF_GET_POWERSTATE_610) {
                put32(p, NV_GA107_POWER_SOURCE_AC);
            } else if (cmd == NV2080_CTRL_CMD_FB_GET_SEM_SURFACE_LAYOUT_610) {
                put64(p + 0u, 16ull); put64(p + 8u, 32ull); put64(p + 16u, 64ull);
                put32(p + 24u, NV_GA107_SEM_CAP_MONITORED_FENCE | NV_GA107_SEM_CAP_64BIT_SEMAPHORES);
            } else if (cmd == NV2080_CTRL_CMD_FB_GET_STATIC_BAR1_INFO_610) {
                p[0u] = 1u; p[1u] = 1u; put64(p + 16u, 256ull << 20);
            } else if (cmd == NV2080_CTRL_CMD_FB_GET_WPR_REGION_INFO_610) {
                put64(p + 16u, 0xf0000000ull); put64(p + 24u, 0xfc000000ull); put64(p + 32u, 0xf0000000ull);
            } else if (cmd == NV2080_CTRL_CMD_RC_GET_ERROR_COUNT_610) {
                put32(p, 0u);
            } else if (cmd == NV2080_CTRL_CMD_RC_GET_WATCHDOG_INFO_610) {
                put32(p, NV_GA107_WD_FLAG_RUNNING | NV_GA107_WD_FLAG_INITIALIZED);
            } else if (cmd == NV2080_CTRL_CMD_GET_RC_RECOVERY_610) {
                put32(p, 1u);
            } else if (cmd == NV2080_CTRL_CMD_EVENT_SET_NOTIFICATION_610) {
                if (get32(p + 4u) == NV_GA107_EVENT_ACTION_REPEAT) ++eventSubCount;
                else ++eventUnsubCount;
            } else if (cmd == NV2080_CTRL_CMD_PERF_GPU_IS_IDLE_610) {
                if (failIdle) rmStatus = 0x56u;
                else if (get32(p + 4u) == NV_GA107_GPU_IDLE_ACTION_TRUE) ++idleTrueCount;
                else ++idleFalseCount;
            }

            put32(r.data() + 12u, rmStatus);
            const auto raw = buildWire(fn, seq, rxNextTransport++, 0u, r);
            const NVU32 re = static_cast<NVU32>(raw.size()) / 4096u;
            for (NVU32 e = 0u; e < re; ++e) {
                const NVU32 slot = (rxProducer + e) % rt.session.rxMessageCount;
                std::memcpy(shared.data() + layout.statusQueueOffset + rt.session.rxEntryOffset + slot * 4096u,
                            raw.data() + e * 4096u, 4096u);
            }
            rxProducer = (rxProducer + re) % rt.session.rxMessageCount;
            put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
        }
    }

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<OrchRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<OrchRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<OrchRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

int main()
{
    auto sim = std::make_unique<OrchRmSim>();
    auto probeWs = std::make_unique<NVGa107ExtendedProbeWorkspace610>();
    auto frameWs = std::make_unique<NVGa107UcV3FrameWorkspace610>();
    auto vram = std::make_unique<NVGa107VramAllocator610>();
    NVGspStaticInfo610 si = {};
    si.fbLength = 0x100000000ull; si.numFbRegions = 1u;
    si.fbRegions[0] = {0x00100000ull, 0xefffffffull, 100u, 1u, true, true, false};
    nvGa107VramInitFromStaticInfo610(vram.get(), &si);

    auto ctxMgr = std::make_unique<NVGa107ContextManager610>();
    nvGa107CtxMgrInit610(ctxMgr.get(), vram.get(), 256ull * 1024ull * 1024ull);
    NVU32 cid0 = 0u, cid1 = 0u;
    nvGa107CtxMgrCreateContext610(ctxMgr.get(), 1001u, 0ull, &cid0);
    nvGa107CtxMgrCreateContext610(ctxMgr.get(), 1002u, 0ull, &cid1);

    auto orch = std::make_unique<NVGa107BootOrchestrator610>();
    auto rmIo = sim->io(); auto rmTm = sim->timing(); auto rmBd = OrchRmSim::budget();
    const NVU32 cap = static_cast<NVU32>(sim->shared.size());

    NVGa107IntrVectorTable610 vecs = {};
    nvGa107IntrVectorTableInit610(&vecs);
    vecs.cpuDoorbellVector = 156u; vecs.gr0NotifVector = 128u; vecs.nonReplayableFaultVector = 54u;
    vecs.staticVectorsValid = vecs.engineVectorsValid = true;
    const NVU32 kGa107Boot0 = 0x177000a1u;

    // 1. Orchestrator initializes in COLD state!
    checkBool("nvGa107OrchestratorInit610 enters COLD state cleanly",
              nvGa107OrchestratorInit610(orch.get(), ctxMgr.get()) &&
              orch->state == NV_ORCH_STATE_COLD && !nvGa107OrchestratorIsLive(orch.get()));

    // 2. Calls before bring-up are blocked!
    NVGa107UcV3ClientBindings610 bind = {};
    bind.samplerPoolVa49 = 0x0001800000001000ull; bind.headerPoolVa49 = 0x0001800000100000ull;
    bind.qmdGpuVa40 = 0x001200004100ull; bind.zcullStorageVa40 = 0x001500001000ull;
    bind.mvpConstBufVa40 = 0x001400002100ull; bind.mvpConstBufSizeBytes = 4096u;
    bind.renderRgbaVa49 = 0x0001000000000000ull; bind.scanoutBgraVa49 = 0x0001000010000000ull;
    bind.timelineSemVa49 = 0x0001b00000000010ull; bind.atomicCounterVa49 = 0x0001d00000000008ull;
    NVGa107UcV3DispatchContext610 v3Ctx = {};
    v3Ctx.v2.full.ext.base.rt = &sim->rt;
    v3Ctx.v2.full.ext.base.rmIo = &rmIo; v3Ctx.v2.full.ext.base.rmTiming = &rmTm; v3Ctx.v2.full.ext.base.rmBudget = &rmBd;
    v3Ctx.v2.full.ext.base.shared = sim->shared.data(); v3Ctx.v2.full.ext.base.sharedCapacity = cap;
    v3Ctx.v2.full.ext.base.workspace = &probeWs->rmWs; v3Ctx.v2.full.ext.base.callerMayWrite = true;
    v3Ctx.bindings = &bind; v3Ctx.frameWs = frameWs.get();

    NVGa107UcExtendedAuditSummaryOut sum = {};
    checkBool("UserClient calls blocked while orchestrator is COLD",
              nvGa107OrchestratorDispatchUserClientV3610(orch.get(), &v3Ctx, NV_GA107_UC_SEL_QUERY_EXTENDED_AUDIT, nullptr, 0u, &sum, sizeof(sum)) == NV_GA107_UC_ERR_RUNTIME &&
              orch->blockedUcCalls == 1u);

    // 3. Full bring-up runs 8-stage audit, subscribes 5 core events, and enters LIVE_FULL_METAL3!
    const NVGa107ExtendedAuditOptions610 opts = { 0u, true, false };
    checkBool("nvGa107OrchestratorBringUp610 enters LIVE_FULL_METAL3 & subscribes 5 core events",
              nvGa107OrchestratorBringUp610(orch.get(), &sim->rt.session, &sim->rt.core, &opts, &vecs, kGa107Boot0,
                                            &rmIo, &rmTm, &rmBd, sim->shared.data(), cap, probeWs.get()) == NV_ORCH_OK &&
              orch->state == NV_ORCH_STATE_LIVE_FULL_METAL3 && nvGa107OrchestratorIsLive(orch.get()) &&
              orch->coreEventsSubscribed && sim->eventSubCount == 5u);

    // 4. Double bring-up from LIVE state refused with ERR_STATE!
    checkBool("double bring-up from LIVE state refused with ERR_STATE",
              nvGa107OrchestratorBringUp610(orch.get(), &sim->rt.session, &sim->rt.core, &opts, &vecs, kGa107Boot0,
                                            &rmIo, &rmTm, &rmBd, sim->shared.data(), cap, probeWs.get()) == NV_ORCH_ERR_STATE);

    // 5. Selector 24 extended summary & Selector 27 169-dword Metal 3 frame succeed while LIVE_FULL_METAL3!
    NVGa107UcMetal3FrameIn m3In = {};
    m3In.widthPixels = 1920u; m3In.heightPixels = 1080u; m3In.depthLayers = 1u;
    m3In.msaaMode = NV_C797_MSAA_2X2; m3In.mrtCompressionMask8 = 0x01u;
    m3In.instancedStreamIndex = 1u; m3In.instanceFrequencyDivisor = 1u;
    m3In.indexFmt = NV_C797_IDX_FMT_U16; m3In.indexCount = 36u; m3In.topology = 4u; m3In.instanceCount = 8u;
    m3In.frameFlags = NV_UC_M3_FLAG_VALID_MASK; m3In.timelineValue64 = 1ull;
    NVGa107UcMetal3FrameOut m3Out = {};
    checkBool("LIVE_FULL_METAL3 dispatches selector 24 & selector 27 (169 dw Metal 3 frame)",
              nvGa107OrchestratorDispatchUserClientV3610(orch.get(), &v3Ctx, NV_GA107_UC_SEL_QUERY_EXTENDED_AUDIT, nullptr, 0u, &sum, sizeof(sum)) == NV_GA107_UC_OK &&
              nvGa107OrchestratorDispatchUserClientV3610(orch.get(), &v3Ctx, NV_GA107_UC_SEL_ENCODE_METAL3_FRAME, &m3In, sizeof(m3In), &m3Out, sizeof(m3Out)) == NV_GA107_UC_OK &&
              m3Out.totalDwords == 169u && orch->dispatchedUcCalls == 2u);

    // 6. Clean sleep notifies GSP-RM idle(true), sets gc6State, blocks selector 27, permits cached selector 24!
    checkBool("EnterSleep notifies GSP-RM idle, enters SLEEPING_GC6 & gates Metal 3 frame submits",
              nvGa107OrchestratorEnterSleep610(orch.get(), &sim->rt.session, &sim->rt.core, &rmIo, &rmTm, &rmBd, sim->shared.data(), cap, &probeWs->rmWs) == NV_ORCH_OK &&
              orch->state == NV_ORCH_STATE_SLEEPING_GC6 && orch->gc6State.inGc6 && sim->idleTrueCount == 1u &&
              nvGa107OrchestratorDispatchUserClientV3610(orch.get(), &v3Ctx, NV_GA107_UC_SEL_ENCODE_METAL3_FRAME, &m3In, sizeof(m3In), &m3Out, sizeof(m3Out)) == NV_GA107_UC_ERR_RUNTIME &&
              nvGa107OrchestratorDispatchUserClientV3610(orch.get(), &v3Ctx, NV_GA107_UC_SEL_QUERY_EXTENDED_AUDIT, nullptr, 0u, &sum, sizeof(sum)) == NV_GA107_UC_OK);

    // 7. Clean wake with fresh non-dead BOOT_0 restores LIVE_FULL_METAL3 & re-enables Metal 3 frame submits!
    checkBool("Wake with fresh GA107 BOOT_0 restores LIVE_FULL_METAL3 & re-enables frame submits",
              nvGa107OrchestratorWake610(orch.get(), kGa107Boot0, &sim->rt.session, &sim->rt.core, &rmIo, &rmTm, &rmBd, sim->shared.data(), cap, &probeWs->rmWs) == NV_ORCH_OK &&
              orch->state == NV_ORCH_STATE_LIVE_FULL_METAL3 && !orch->gc6State.inGc6 && sim->idleFalseCount == 1u &&
              nvGa107OrchestratorDispatchUserClientV3610(orch.get(), &v3Ctx, NV_GA107_UC_SEL_ENCODE_METAL3_FRAME, &m3In, sizeof(m3In), &m3Out, sizeof(m3Out)) == NV_GA107_UC_OK);

    // 8. Contained MMU fault (Xid 31) on Client 0 isolates Client 0 while orchestrator stays LIVE!
    NVGa107IntrSnapshot610 snap = {};
    snap.leafPending[1] = (1u << 22); // vec 54 NON_REPLAYABLE_FAULT
    NVGspEventTracker610 evts = {}; nvGspEventTracker610Init(&evts);
    evts.osErrorLogCount = 1u; evts.lastOsError.exceptType = NV_XID_MMU_FAULT; // MMU fault (contained!)
    NVGa107SupervisorStepReport610 stepRep = {};
    checkBool("contained Xid 31 isolates client 0 while orchestrator stays LIVE_FULL_METAL3",
              nvGa107OrchestratorProcessIrq610(orch.get(), &snap, &evts, cid0, &stepRep) == NV_SUP_OUTCOME_CLIENT_ISOLATED &&
              stepRep.isolatedClientId == cid0 && orch->state == NV_ORCH_STATE_LIVE_FULL_METAL3);

    // 9. Sleep refused with ERR_QUARANTINED while Client 0 remains quarantined!
    checkBool("EnterSleep refused with ERR_QUARANTINED while Client 0 awaits RC+TLB recovery",
              nvGa107OrchestratorEnterSleep610(orch.get(), &sim->rt.session, &sim->rt.core, &rmIo, &rmTm, &rmBd, sim->shared.data(), cap, &probeWs->rmWs) == NV_ORCH_ERR_QUARANTINED);

    // 10. Recovering Client 0 (RC + TLB confirmed) allows clean sleep again!
    checkBool("after Client 0 RC+TLB recovery, EnterSleep & Wake succeed cleanly",
              nvGa107SupervisorCompleteClientRecovery610(&orch->supervisor, cid0, true, true) == NV_SUP_OUTCOME_OK &&
              nvGa107OrchestratorEnterSleep610(orch.get(), &sim->rt.session, &sim->rt.core, &rmIo, &rmTm, &rmBd, sim->shared.data(), cap, &probeWs->rmWs) == NV_ORCH_OK &&
              nvGa107OrchestratorWake610(orch.get(), kGa107Boot0, &sim->rt.session, &sim->rt.core, &rmIo, &rmTm, &rmBd, sim->shared.data(), cap, &probeWs->rmWs) == NV_ORCH_OK);

    // 11. Sleep failure in GSP-RM idle notify rolls supervisor cleanly back to LIVE!
    sim->failIdle = true;
    checkBool("GSP-RM idle failure during EnterSleep rolls back cleanly to LIVE_FULL_METAL3",
              nvGa107OrchestratorEnterSleep610(orch.get(), &sim->rt.session, &sim->rt.core, &rmIo, &rmTm, &rmBd, sim->shared.data(), cap, &probeWs->rmWs) == NV_ORCH_ERR_RM &&
              orch->state == NV_ORCH_STATE_LIVE_FULL_METAL3 && !orch->gc6State.inGc6);
    sim->failIdle = false;

    // 12. Clean shutdown unsubscribes all 5 core events, enters STOPPED & blocks further calls!
    checkBool("Shutdown unsubscribes 5 core events, enters STOPPED & blocks further UserClient calls",
              nvGa107OrchestratorShutdown610(orch.get(), &sim->rt.session, &sim->rt.core, &rmIo, &rmTm, &rmBd, sim->shared.data(), cap, &probeWs->rmWs) == NV_ORCH_OK &&
              orch->state == NV_ORCH_STATE_STOPPED && sim->eventUnsubCount == 5u &&
              nvGa107OrchestratorDispatchUserClientV3610(orch.get(), &v3Ctx, NV_GA107_UC_SEL_QUERY_EXTENDED_AUDIT, nullptr, 0u, &sum, sizeof(sum)) == NV_GA107_UC_ERR_RUNTIME);

    // 13. Idempotent second shutdown succeeds cleanly!
    checkBool("idempotent second Shutdown returns NV_ORCH_OK",
              nvGa107OrchestratorShutdown610(orch.get(), &sim->rt.session, &sim->rt.core, &rmIo, &rmTm, &rmBd, sim->shared.data(), cap, &probeWs->rmWs) == NV_ORCH_OK);

    // 14. Dead BAR0 BOOT_0 (0xFFFFFFFF) during bring-up transitions immediately to LINK_LOST!
    auto orch2 = std::make_unique<NVGa107BootOrchestrator610>();
    nvGa107OrchestratorInit610(orch2.get(), ctxMgr.get());
    checkBool("dead BAR0 BOOT_0 during bring-up transitions immediately to LINK_LOST",
              nvGa107OrchestratorBringUp610(orch2.get(), &sim->rt.session, &sim->rt.core, &opts, &vecs, 0xffffffffu,
                                            &rmIo, &rmTm, &rmBd, sim->shared.data(), cap, probeWs.get()) == NV_ORCH_ERR_LINK_LOST &&
              orch2->state == NV_ORCH_STATE_LINK_LOST);

    // 15. Degraded non-fatal silicon audit (FMODEL simType=3) enters LIVE_DEGRADED!
    sim->simType = 3u;
    nvGa107OrchestratorInit610(orch2.get(), ctxMgr.get());
    const NVGa107ExtendedAuditOptions610 noEvtOpts = { 0u, false, false };
    checkBool("non-fatal degraded audit (FMODEL) enters LIVE_DEGRADED",
              nvGa107OrchestratorBringUp610(orch2.get(), &sim->rt.session, &sim->rt.core, &noEvtOpts, &vecs, kGa107Boot0,
                                            &rmIo, &rmTm, &rmBd, sim->shared.data(), cap, probeWs.get()) == NV_ORCH_OK &&
              orch2->state == NV_ORCH_STATE_LIVE_DEGRADED);
    sim->simType = 0u;

    // 16. Dead BAR0 BOOT_0 on Wake transitions immediately to LINK_LOST!
    auto ctxMgr2 = std::make_unique<NVGa107ContextManager610>();
    nvGa107CtxMgrInit610(ctxMgr2.get(), vram.get(), 256ull * 1024ull * 1024ull);
    nvGa107OrchestratorInit610(orch2.get(), ctxMgr2.get());
    nvGa107OrchestratorBringUp610(orch2.get(), &sim->rt.session, &sim->rt.core, &noEvtOpts, &vecs, kGa107Boot0,
                                  &rmIo, &rmTm, &rmBd, sim->shared.data(), cap, probeWs.get());
    nvGa107OrchestratorEnterSleep610(orch2.get(), &sim->rt.session, &sim->rt.core, &rmIo, &rmTm, &rmBd, sim->shared.data(), cap, &probeWs->rmWs);
    checkBool("dead BAR0 BOOT_0 on Wake transitions immediately to LINK_LOST",
              nvGa107OrchestratorWake610(orch2.get(), 0xffffffffu, &sim->rt.session, &sim->rt.core, &rmIo, &rmTm, &rmBd, sim->shared.data(), cap, &probeWs->rmWs) == NV_ORCH_ERR_LINK_LOST &&
              orch2->state == NV_ORCH_STATE_LINK_LOST);

    // 17. Uncontained/fatal GSP Xid 119 transitions orchestrator to FAULT_QUARANTINED (blocks Metal 3, allows read-only summary)!
    nvGa107OrchestratorInit610(orch2.get(), ctxMgr2.get());
    nvGa107OrchestratorBringUp610(orch2.get(), &sim->rt.session, &sim->rt.core, &noEvtOpts, &vecs, kGa107Boot0,
                                  &rmIo, &rmTm, &rmBd, sim->shared.data(), cap, probeWs.get());
    NVGspEventTracker610 fatalEv = {}; nvGspEventTracker610Init(&fatalEv);
    fatalEv.osErrorLogCount = 1u; fatalEv.lastOsError.exceptType = NV_XID_GSP_RPC_TIMEOUT; // GSP RPC timeout fatal!
    checkBool("fatal Xid 119 transitions to FAULT_QUARANTINED, blocks Metal 3 & keeps read-only summary",
              nvGa107OrchestratorProcessIrq610(orch2.get(), &snap, &fatalEv, NV_GA107_CTX_MGR_MAX_CLIENTS, &stepRep) == NV_SUP_OUTCOME_DEVICE_QUARANTINED &&
              orch2->state == NV_ORCH_STATE_FAULT_QUARANTINED &&
              nvGa107OrchestratorDispatchUserClientV3610(orch2.get(), &v3Ctx, NV_GA107_UC_SEL_ENCODE_METAL3_FRAME, &m3In, sizeof(m3In), &m3Out, sizeof(m3Out)) == NV_GA107_UC_ERR_RUNTIME &&
              nvGa107OrchestratorDispatchUserClientV3610(orch2.get(), &v3Ctx, NV_GA107_UC_SEL_QUERY_EXTENDED_AUDIT, nullptr, 0u, &sum, sizeof(sum)) == NV_GA107_UC_OK);

    // 18. Dead-read IRQ snapshot transitions immediately to LINK_LOST & blocks even read-only summary!
    nvGa107OrchestratorInit610(orch2.get(), ctxMgr2.get());
    nvGa107OrchestratorBringUp610(orch2.get(), &sim->rt.session, &sim->rt.core, &noEvtOpts, &vecs, kGa107Boot0,
                                  &rmIo, &rmTm, &rmBd, sim->shared.data(), cap, probeWs.get());
    NVGa107IntrSnapshot610 deadSnap = {}; deadSnap.deadReadDetected = true;
    NVGspEventTracker610 noEv = {};
    checkBool("dead-read IRQ transitions to LINK_LOST & blocks all calls",
              nvGa107OrchestratorProcessIrq610(orch2.get(), &deadSnap, &noEv, NV_GA107_CTX_MGR_MAX_CLIENTS, &stepRep) == NV_SUP_OUTCOME_LINK_LOST &&
              orch2->state == NV_ORCH_STATE_LINK_LOST &&
              nvGa107OrchestratorDispatchUserClientV3610(orch2.get(), &v3Ctx, NV_GA107_UC_SEL_QUERY_EXTENDED_AUDIT, nullptr, 0u, &sum, sizeof(sum)) == NV_GA107_UC_ERR_RUNTIME);

    // 19. Wake from non-SLEEPING state refused with ERR_STATE!
    checkBool("Wake from non-SLEEPING state refused with ERR_STATE",
              nvGa107OrchestratorWake610(orch2.get(), kGa107Boot0, &sim->rt.session, &sim->rt.core, &rmIo, &rmTm, &rmBd, sim->shared.data(), cap, &probeWs->rmWs) == NV_ORCH_ERR_STATE);

    // 20. Null pointers refused cleanly across all orchestrator APIs!
    checkBool("null pointers refused cleanly across all orchestrator APIs",
              !nvGa107OrchestratorInit610(nullptr, ctxMgr.get()) &&
              !nvGa107OrchestratorInit610(orch2.get(), nullptr) &&
              nvGa107OrchestratorBringUp610(nullptr, &sim->rt.session, &sim->rt.core, &opts, &vecs, kGa107Boot0, &rmIo, &rmTm, &rmBd, sim->shared.data(), cap, probeWs.get()) == NV_ORCH_ERR_ARGUMENT &&
              nvGa107OrchestratorDispatchUserClientV3610(nullptr, &v3Ctx, 24u, nullptr, 0u, &sum, sizeof(sum)) == NV_GA107_UC_ERR_ARGUMENT &&
              nvGa107OrchestratorShutdown610(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0u, nullptr) == NV_ORCH_ERR_ARGUMENT);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
