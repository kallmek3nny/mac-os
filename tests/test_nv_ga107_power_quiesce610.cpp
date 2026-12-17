// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107PowerQuiesce610.hpp:
//   - Clang LP64-verified rpc_unloading_guest_driver_v1F_07 (fn=47, 8 B) codec
//   - Clean normal unload & S3 sleep quiesce sequence:
//     3D teardown -> Runtime teardown -> CPU interrupt tree disable ->
//     UNLOADING_GUEST_DRIVER -> NV_PGSP_FALCON_MAILBOX0 (0x00110040) suspend
//     wait -> boot DMA obligation retirement (preserving promRestorePending!)
//   - Critical dead-read safety hardening: 0xFFFFFFFF in MAILBOX0 fails closed
//     with ERR_DEAD_READ and keeps ALL live GSP boot DMA backing pinned
//   - Timeout and quarantined-channel preservation of boot DMA obligations.
#include "NVGa107PowerQuiesce610.hpp"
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

static NVU32 get32(const unsigned char *p)
{
    return (NVU32)p[0] | ((NVU32)p[1] << 8) | ((NVU32)p[2] << 16) | ((NVU32)p[3] << 24);
}
static void put32(unsigned char *p, NVU32 v)
{
    for (unsigned i = 0; i < 4; ++i) p[i] = static_cast<unsigned char>(v >> (8u * i));
}

static std::vector<unsigned char> buildWire(
    NVU32 fn, NVU32 seq, NVU32 tSeq, NVU32 rpcRes, const std::vector<unsigned char> &pl)
{
    const NVU32 rpcBytes = 32u + static_cast<NVU32>(pl.size());
    const NVU32 totalBytes = 16u + rpcBytes;
    const NVU32 padded = (totalBytes + 4095u) & ~4095u;
    std::vector<unsigned char> out(padded, 0u);
    put32(out.data() + 0u, 0xc0000001u);
    put32(out.data() + 4u, 0x2510de7eu);
    put32(out.data() + 12u, tSeq);
    put32(out.data() + 16u, 0x03000000u);
    put32(out.data() + 20u, 0x43505256u);
    put32(out.data() + 24u, rpcBytes);
    put32(out.data() + 28u, fn);
    put32(out.data() + 32u, rpcRes);
    put32(out.data() + 40u, seq);
    if (!pl.empty()) std::memcpy(out.data() + 48u, pl.data(), pl.size());
    NVU32 csum = 0u;
    const NVU32 aligned = (totalBytes + 7u) & ~7u;
    for (NVU32 i = 0u; i < aligned; i += 4u) csum ^= get32(out.data() + i);
    put32(out.data() + 8u, csum);
    return out;
}

struct QuiesceSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000u;

    bool gotUnloadRpc = false;
    NVU32 unloadInPm = 99u, unloadGc6 = 99u, unloadLevel = 99u;
    bool failUnloadRpc = false;
    NVU32 intrDisableWrites = 0u;
    NVU32 mailbox0Reads = 0u;
    NVU32 suspendAfterReads = 2u;
    bool injectDeadReadMailbox = false;
    bool neverSuspend = false;

    QuiesceSim()
    {
        nvGspBuildQueuePlan610(0u, &layout);
        shared.assign(layout.sharedBytes, 0u);
        NVGspBootCompletionResult comp = {};
        comp.status = NV_GSP_COMPLETION_OBSERVED_INIT_DONE;
        comp.stage = NV_GSP_COMPLETION_END;
        comp.clockCalls = 4u;
        comp.lastClockSample = 99000u;
        comp.sentRpcCount = 2u;
        comp.txWritePtr = 2u;
        comp.nextTxTransportSequence = 2u;
        comp.rxMessageCount = (layout.statusQueueBytes - 4096u) / 4096u;
        comp.rxHeaderOffset = 32u;
        comp.rxEntryOffset = 4096u;
        comp.rxReadPtr = 1u;
        comp.nextRxTransportSequence = 1u;
        comp.statusLinked = comp.initDoneObserved = comp.initDoneSuccessful = comp.initDoneConsumed = true;
        nvGspRpc610InitFromCompletion(&layout, &comp, &sess);
        put32(shared.data() + layout.commandQueueOffset + 16u, sess.txWritePtr);
        put32(shared.data() + layout.commandQueueOffset + NV_GSP_MSGQ_RX_HEADER_OFFSET, sess.rxReadPtr);
        put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
        put32(shared.data() + layout.statusQueueOffset + sess.rxHeaderOffset, gspTxReadPtr);
    }

    void enqueueRx(const std::vector<unsigned char> &raw)
    {
        const NVU32 elems = static_cast<NVU32>(raw.size()) / 4096u;
        for (NVU32 e = 0u; e < elems; ++e) {
            const NVU32 slot = (rxProducer + e) % sess.rxMessageCount;
            std::memcpy(shared.data() + layout.statusQueueOffset + sess.rxEntryOffset + slot * 4096u,
                        raw.data() + e * 4096u, 4096u);
        }
        rxProducer = (rxProducer + elems) % sess.rxMessageCount;
        put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
    }

    void processTx()
    {
        const NVU32 hostWp = get32(shared.data() + layout.commandQueueOffset + 16u);
        while (gspTxReadPtr != hostWp) {
            const NVU32 firstOff = layout.commandQueueOffset + sess.txEntryOffset + gspTxReadPtr * 4096u;
            const NVU32 rpcBytes = get32(shared.data() + firstOff + 24u);
            const NVU32 elems = (16u + rpcBytes + 4095u) / 4096u;
            std::vector<unsigned char> linear(elems * 4096u, 0u);
            for (NVU32 e = 0u; e < elems; ++e) {
                const NVU32 slot = (gspTxReadPtr + e) % sess.txMessageCount;
                std::memcpy(linear.data() + e * 4096u,
                            shared.data() + layout.commandQueueOffset + sess.txEntryOffset + slot * 4096u, 4096u);
            }
            gspTxReadPtr = (gspTxReadPtr + elems) % sess.txMessageCount;
            put32(shared.data() + layout.statusQueueOffset + sess.rxHeaderOffset, gspTxReadPtr);

            const NVU32 fn = get32(linear.data() + 28u);
            const NVU32 seq = get32(linear.data() + 40u);
            std::vector<unsigned char> r(linear.data() + 48u, linear.data() + 16u + rpcBytes);
            if (fn == NV_GSP_RPC610_FN_UNLOADING_GUEST_DRIVER) {
                gotUnloadRpc = true;
                if (r.size() >= 8u) {
                    unloadInPm = r[0u];
                    unloadGc6 = r[1u];
                    unloadLevel = get32(r.data() + 4u);
                }
                enqueueRx(buildWire(fn, seq, rxNextTransport++, failUnloadRpc ? 0x55u : 0u, {}));
            } else if (fn == NV_GSP_RPC610_FN_FREE) {
                put32(r.data() + 12u, 0u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            } else if (fn == NV_GSP_RPC610_FN_UNMAP_MEMORY_DMA) {
                put32(r.data() + 40u, 0u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            }
        }
    }

    static NVU32 write32Rpc(void *ctx, NVU32, NVU32) { static_cast<QuiesceSim *>(ctx)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *ctx, NVGspWprU64 *o) { *o = static_cast<QuiesceSim *>(ctx)->now; return true; }
    static void delayUs(void *ctx, NVU32 u) { static_cast<QuiesceSim *>(ctx)->now += u; }
    static NVU32 bar0Read(void *ctx, NVU32 reg, NVU32 *val)
    {
        auto &s = *static_cast<QuiesceSim *>(ctx);
        if (reg != NV_PGSP_FALCON_MAILBOX0_REG) return 1u;
        ++s.mailbox0Reads;
        if (s.injectDeadReadMailbox) { *val = 0xffffffffu; return 0u; }
        if (!s.neverSuspend && s.mailbox0Reads >= s.suspendAfterReads)
            *val = NV_GSP_LIBOS_PROCESSOR_SUSPENDED_BIT;
        else
            *val = 0u;
        return 0u;
    }
    static NVU32 bar0Write(void *ctx, NVU32, NVU32)
    {
        ++static_cast<QuiesceSim *>(ctx)->intrDisableWrites;
        return 0u;
    }
    NVGspRpc610Io rmIo(bool w = true) { return {write32Rpc, readQ, writeQ, fence, evt, svc, this, w}; }
    NVGa107IntrIo610 bar0Io(bool w = true) { return {bar0Read, bar0Write, this, w}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget rmBudget() { return {100u, 8u, 32u, 2000u, 20000000ull}; }
    static NVGa107QuiesceBudget610 qBudget() { return {100u, 1000u, 16u, 10000000ull}; }
};

static std::unique_ptr<NVGa107GpuRuntime610> makeActiveRuntime(const NVGspRpc610Session &sess)
{
    auto rt = std::make_unique<NVGa107GpuRuntime610>();
    nvGa107RuntimeInit610(rt.get(), &sess, 0xcaf00010u);
    rt->core.hClient = 1u; rt->core.hDevice = 2u; rt->core.hSubdevice = 3u;
    rt->core.hVaspace = 4u; rt->core.hCopyTsg = 5u;
    rt->core.rootAllocated = rt->core.deviceAllocated = rt->core.subdeviceAllocated =
        rt->core.vaspaceAllocated = rt->core.copyTsgAllocated = true;
    rt->coreReady = true;
    rt->virtualMemAllocated = true;
    rt->ceChannelReady = true;
    rt->ceChannel.hClient = 1u; rt->ceChannel.hChannel = 21u; rt->ceChannel.hCopyEngine = 22u;
    rt->ceChannel.channelAllocated = rt->ceChannel.copyEngineAllocated = true;
    return rt;
}

static void testCodecAndCleanQuiesce()
{
    unsigned char buf[8] = {};
    checkBool("UNLOAD_NORMAL encodes bInPMTransition=0, bGc6=0, level=0",
              nvGspBuildUnloadingGuestDriver610(NV_GSP_UNLOAD_NORMAL, buf) &&
              buf[0] == 0u && buf[1] == 0u && get32(buf + 4u) == 0u);
    checkBool("UNLOAD_SUSPEND_S3 encodes bInPMTransition=1, bGc6=0, level=3",
              nvGspBuildUnloadingGuestDriver610(NV_GSP_UNLOAD_SUSPEND_S3, buf) &&
              buf[0] == 1u && buf[1] == 0u && get32(buf + 4u) == 3u);
    checkBool("UNLOAD_HIBERNATE_S4 encodes bInPMTransition=1, bGc6=0, level=7",
              nvGspBuildUnloadingGuestDriver610(NV_GSP_UNLOAD_HIBERNATE_S4, buf) &&
              buf[0] == 1u && buf[1] == 0u && get32(buf + 4u) == 7u);
    checkBool("UNLOAD_GC6_ENTER encodes bInPMTransition=1, bGc6=1, level=3",
              nvGspBuildUnloadingGuestDriver610(NV_GSP_UNLOAD_GC6_ENTER, buf) &&
              buf[0] == 1u && buf[1] == 1u && get32(buf + 4u) == 3u);

    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    NVGa107BootObligations liveOb = {};
    liveOb.retainWprReferencedBacking = true;
    liveOb.retainLibosList = true;
    liveOb.retainLibosReferencedBacking = true;
    liveOb.retainQueueBacking = true;
    liveOb.promRestorePending = true; // Must stay preserved independently!

    // 1. Dry mode returns DISABLED with zero writes and all obligations preserved.
    {
        QuiesceSim sim;
        auto rt = makeActiveRuntime(sim.sess);
        const auto rmDry = sim.rmIo(false);
        const auto barDry = sim.bar0Io(false);
        const auto tm = sim.timing();
        const auto rb = QuiesceSim::rmBudget();
        const auto qb = QuiesceSim::qBudget();
        NVGa107QuiesceResult610 res = {};
        checkBool("dry quiesce returns DISABLED with zero BAR0 writes and all boot obligations pinned",
                  nvGa107GracefulUnloadAndQuiesce610(rt.get(), nullptr, nullptr, &rmDry, &tm, &rb,
                      &barDry, &qb, sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                      ws.get(), NV_GSP_UNLOAD_SUSPEND_S3, &liveOb, &res) == NV_QUIESCE610_DISABLED &&
                  sim.intrDisableWrites == 0u && !sim.gotUnloadRpc &&
                  !res.gspBootBackingReleaseAuthorized &&
                  res.remainingBootObligations.retainQueueBacking);
    }

    // 2. Clean S3 sleep quiesce with 3D channel: tears down 3D+runtime, masks interrupts,
    //    sends UNLOADING_GUEST_DRIVER(S3), observes MAILBOX0 0x80000000 on poll 2,
    //    clears 4 GSP boot DMA obligations, and preserves promRestorePending!
    {
        QuiesceSim sim;
        auto rt = makeActiveRuntime(sim.sess);
        NVAmpere3dChannelState610 ch3d = {};
        ch3d.hClient = 1u; ch3d.h3dTsg = 41u; ch3d.hChannel = 42u; ch3d.h3dObj = 43u;
        ch3d.tsgAllocated = ch3d.channelAllocated = ch3d.obj3dAllocated = true;
        const auto rmLive = sim.rmIo(true);
        const auto barLive = sim.bar0Io(true);
        const auto tm = sim.timing();
        const auto rb = QuiesceSim::rmBudget();
        const auto qb = QuiesceSim::qBudget();
        NVGa107QuiesceResult610 res = {};
        checkBool("clean S3 sleep quiesce succeeds, observes GSP suspend, and retires 4 live boot DMA obligations",
                  nvGa107GracefulUnloadAndQuiesce610(rt.get(), &ch3d, nullptr, &rmLive, &tm, &rb,
                      &barLive, &qb, sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                      ws.get(), NV_GSP_UNLOAD_SUSPEND_S3, &liveOb, &res) == NV_QUIESCE610_OK &&
                  res.graphicsChannelFreed && !res.graphicsChannelPinned &&
                  res.runtimeTeardown.coreFreed && res.interruptsDisabled &&
                  sim.intrDisableWrites == 9u &&
                  res.unloadRpcSent && res.unloadRpcSucceeded &&
                  sim.unloadInPm == 1u && sim.unloadGc6 == 0u && sim.unloadLevel == 3u &&
                  res.gspSuspendObserved && res.suspendPollAttempts == 2u &&
                  res.gspBootBackingReleaseAuthorized &&
                  !res.remainingBootObligations.retainWprReferencedBacking &&
                  !res.remainingBootObligations.retainQueueBacking &&
                  res.remainingBootObligations.promRestorePending);
    }
}

static void testFailClosedDeadReadTimeoutAndQuarantine()
{
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    NVGa107BootObligations liveOb = {};
    liveOb.retainWprReferencedBacking = true;
    liveOb.retainLibosList = true;
    liveOb.retainLibosReferencedBacking = true;
    liveOb.retainQueueBacking = true;

    // 1. CRITICAL: 0xFFFFFFFF dead read in MAILBOX0 must NEVER be treated as bit-31 suspended!
    {
        QuiesceSim sim;
        sim.injectDeadReadMailbox = true;
        auto rt = makeActiveRuntime(sim.sess);
        const auto rmLive = sim.rmIo(true);
        const auto barLive = sim.bar0Io(true);
        const auto tm = sim.timing();
        const auto rb = QuiesceSim::rmBudget();
        const auto qb = QuiesceSim::qBudget();
        NVGa107QuiesceResult610 res = {};
        checkBool("MAILBOX0 0xFFFFFFFF dead read fails closed (ERR_DEAD_READ) and keeps boot DMA pinned",
                  nvGa107GracefulUnloadAndQuiesce610(rt.get(), nullptr, nullptr, &rmLive, &tm, &rb,
                      &barLive, &qb, sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                      ws.get(), NV_GSP_UNLOAD_NORMAL, &liveOb, &res) == NV_QUIESCE610_ERR_DEAD_READ &&
                  res.deadReadDetected && !res.gspSuspendObserved &&
                  !res.gspBootBackingReleaseAuthorized &&
                  res.remainingBootObligations.retainQueueBacking &&
                  rt->session.faulted);
    }

    // 2. GSP never sets bit 31 -> times out and keeps all 4 live boot DMA obligations pinned!
    {
        QuiesceSim sim;
        sim.neverSuspend = true;
        auto rt = makeActiveRuntime(sim.sess);
        const auto rmLive = sim.rmIo(true);
        const auto barLive = sim.bar0Io(true);
        const auto tm = sim.timing();
        const auto rb = QuiesceSim::rmBudget();
        const auto qb = QuiesceSim::qBudget();
        NVGa107QuiesceResult610 res = {};
        checkBool("GSP suspend timeout returns ERR_SUSPEND_TIMEOUT and keeps boot DMA pinned",
                  nvGa107GracefulUnloadAndQuiesce610(rt.get(), nullptr, nullptr, &rmLive, &tm, &rb,
                      &barLive, &qb, sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                      ws.get(), NV_GSP_UNLOAD_NORMAL, &liveOb, &res) == NV_QUIESCE610_ERR_SUSPEND_TIMEOUT &&
                  !res.gspSuspendObserved && !res.gspBootBackingReleaseAuthorized &&
                  res.remainingBootObligations.retainLibosList);
    }

    // 3. Quarantined CE channel prevents boot DMA release even if GSP suspends!
    {
        QuiesceSim sim;
        auto rt = makeActiveRuntime(sim.sess);
        rt->ceSubmit.faulted = true;
        rt->ceSubmit.obligations.quarantineChannel = true;
        const auto rmLive = sim.rmIo(true);
        const auto barLive = sim.bar0Io(true);
        const auto tm = sim.timing();
        const auto rb = QuiesceSim::rmBudget();
        const auto qb = QuiesceSim::qBudget();
        NVGa107QuiesceResult610 res = {};
        checkBool("quarantined CE channel returns ERR_QUARANTINED and keeps boot DMA pinned",
                  nvGa107GracefulUnloadAndQuiesce610(rt.get(), nullptr, nullptr, &rmLive, &tm, &rb,
                      &barLive, &qb, sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                      ws.get(), NV_GSP_UNLOAD_NORMAL, &liveOb, &res) == NV_QUIESCE610_ERR_QUARANTINED &&
                  res.gspSuspendObserved && !res.gspBootBackingReleaseAuthorized &&
                  res.remainingBootObligations.retainWprReferencedBacking);
    }

    // 4. UNLOADING_GUEST_DRIVER RM error fails closed and poisons session.
    {
        QuiesceSim sim;
        sim.failUnloadRpc = true;
        auto rt = makeActiveRuntime(sim.sess);
        const auto rmLive = sim.rmIo(true);
        const auto barLive = sim.bar0Io(true);
        const auto tm = sim.timing();
        const auto rb = QuiesceSim::rmBudget();
        const auto qb = QuiesceSim::qBudget();
        NVGa107QuiesceResult610 res = {};
        checkBool("UNLOADING_GUEST_DRIVER RPC failure returns ERR_UNLOAD_RPC and poisons session",
                  nvGa107GracefulUnloadAndQuiesce610(rt.get(), nullptr, nullptr, &rmLive, &tm, &rb,
                      &barLive, &qb, sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                      ws.get(), NV_GSP_UNLOAD_NORMAL, &liveOb, &res) == NV_QUIESCE610_ERR_UNLOAD_RPC &&
                  res.unloadRpcSent && !res.unloadRpcSucceeded &&
                  !res.gspBootBackingReleaseAuthorized && rt->session.faulted);
    }

    // 5. Quarantined 3D channel keeps graphicsChannelPinned=true and blocks boot DMA release!
    {
        QuiesceSim sim;
        auto rt = makeActiveRuntime(sim.sess);
        NVAmpere3dChannelState610 ch3d = {};
        ch3d.hClient = 1u; ch3d.h3dObj = 43u; ch3d.obj3dAllocated = true;
        NVGspCeSubmitState610 st3d = {};
        st3d.faulted = true;
        const auto rmLive = sim.rmIo(true);
        const auto barLive = sim.bar0Io(true);
        const auto tm = sim.timing();
        const auto rb = QuiesceSim::rmBudget();
        const auto qb = QuiesceSim::qBudget();
        NVGa107QuiesceResult610 res = {};
        checkBool("quarantined 3D channel pins graphicsChannelPinned and blocks boot DMA release",
                  nvGa107GracefulUnloadAndQuiesce610(rt.get(), &ch3d, &st3d, &rmLive, &tm, &rb,
                      &barLive, &qb, sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                      ws.get(), NV_GSP_UNLOAD_NORMAL, &liveOb, &res) == NV_QUIESCE610_ERR_QUARANTINED &&
                  res.graphicsChannelPinned && !res.gspBootBackingReleaseAuthorized);
    }

    // 6. Edge / constant pins.
    checkBool("UNLOADING_GUEST_DRIVER fn=47, 8B size, MAILBOX0=0x110040, SUSPENDED=0x80000000",
              NV_GSP_RPC610_FN_UNLOADING_GUEST_DRIVER == 47u &&
              NV_GSP_RM_UNLOADING_GUEST_DRIVER_BYTES == 8u &&
              NV_PGSP_FALCON_MAILBOX0_REG == 0x00110040u &&
              NV_GSP_LIBOS_PROCESSOR_SUSPENDED_BIT == 0x80000000u);
    checkBool("null output pointer returns ERR_ARGUMENT cleanly",
              nvGa107GracefulUnloadAndQuiesce610(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
                  nullptr, nullptr, nullptr, 0u, nullptr, NV_GSP_UNLOAD_NORMAL, nullptr, nullptr) == NV_QUIESCE610_ERR_ARGUMENT);
    checkBool("invalid budget (pollIntervalUs > suspendTimeoutUs) returns ERR_BUDGET cleanly",
              ([&]() {
                  QuiesceSim sim;
                  auto rt = makeActiveRuntime(sim.sess);
                  const auto rmLive = sim.rmIo(true);
                  const auto barLive = sim.bar0Io(true);
                  const auto tm = sim.timing();
                  const auto rb = QuiesceSim::rmBudget();
                  const NVGa107QuiesceBudget610 badQb = {5000u, 1000u, 16u, 10000000ull};
                  NVGa107QuiesceResult610 res = {};
                  return nvGa107GracefulUnloadAndQuiesce610(rt.get(), nullptr, nullptr, &rmLive, &tm, &rb,
                             &barLive, &badQb, sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                             ws.get(), NV_GSP_UNLOAD_NORMAL, &liveOb, &res) == NV_QUIESCE610_ERR_BUDGET;
              })());
    checkBool("null buffer rejected by nvGspBuildUnloadingGuestDriver610",
              !nvGspBuildUnloadingGuestDriver610(NV_GSP_UNLOAD_NORMAL, nullptr));
    checkBool("invalid unload mode rejected by codec",
              ([&]() {
                  unsigned char b[8] = {};
                  return !nvGspBuildUnloadingGuestDriver610(static_cast<NVGa107UnloadMode610>(99), b);
              })());
    checkBool("faulted session skips UNLOADING_GUEST_DRIVER and keeps boot DMA pinned",
              ([&]() {
                  QuiesceSim sim;
                  auto rt = makeActiveRuntime(sim.sess);
                  rt->session.faulted = true;
                  const auto rmLive = sim.rmIo(true);
                  const auto barLive = sim.bar0Io(true);
                  const auto tm = sim.timing();
                  const auto rb = QuiesceSim::rmBudget();
                  const auto qb = QuiesceSim::qBudget();
                  NVGa107QuiesceResult610 res = {};
                  const auto st = nvGa107GracefulUnloadAndQuiesce610(
                      rt.get(), nullptr, nullptr, &rmLive, &tm, &rb,
                      &barLive, &qb, sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                      ws.get(), NV_GSP_UNLOAD_NORMAL, &liveOb, &res);
                  return (st == NV_QUIESCE610_ERR_UNLOAD_RPC || st == NV_QUIESCE610_ERR_QUARANTINED) &&
                         !res.unloadRpcSent && !res.gspBootBackingReleaseAuthorized;
              })());
    checkBool("bar0Io dry-mode blocks quiesce even when rmIo.allowWrites=true",
              ([&]() {
                  QuiesceSim sim;
                  auto rt = makeActiveRuntime(sim.sess);
                  const auto rmLive = sim.rmIo(true);
                  const auto barDry = sim.bar0Io(false);
                  const auto tm = sim.timing();
                  const auto rb = QuiesceSim::rmBudget();
                  const auto qb = QuiesceSim::qBudget();
                  NVGa107QuiesceResult610 res = {};
                  return nvGa107GracefulUnloadAndQuiesce610(
                             rt.get(), nullptr, nullptr, &rmLive, &tm, &rb,
                             &barDry, &qb, sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                             ws.get(), NV_GSP_UNLOAD_NORMAL, &liveOb, &res) == NV_QUIESCE610_DISABLED;
              })());
    checkBool("hibernate S4 mode sends level=7 cleanly",
              ([&]() {
                  QuiesceSim sim;
                  auto rt = makeActiveRuntime(sim.sess);
                  const auto rmLive = sim.rmIo(true);
                  const auto barLive = sim.bar0Io(true);
                  const auto tm = sim.timing();
                  const auto rb = QuiesceSim::rmBudget();
                  const auto qb = QuiesceSim::qBudget();
                  NVGa107QuiesceResult610 res = {};
                  return nvGa107GracefulUnloadAndQuiesce610(
                             rt.get(), nullptr, nullptr, &rmLive, &tm, &rb,
                             &barLive, &qb, sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                             ws.get(), NV_GSP_UNLOAD_HIBERNATE_S4, &liveOb, &res) == NV_QUIESCE610_OK &&
                         sim.unloadLevel == NV_GSP_PM_LEVEL_HIBERNATE_S4;
              })());
    checkBool("GC6 enter mode sets bGc6Entering=1 and level=3 cleanly",
              ([&]() {
                  QuiesceSim sim;
                  auto rt = makeActiveRuntime(sim.sess);
                  const auto rmLive = sim.rmIo(true);
                  const auto barLive = sim.bar0Io(true);
                  const auto tm = sim.timing();
                  const auto rb = QuiesceSim::rmBudget();
                  const auto qb = QuiesceSim::qBudget();
                  NVGa107QuiesceResult610 res = {};
                  return nvGa107GracefulUnloadAndQuiesce610(
                             rt.get(), nullptr, nullptr, &rmLive, &tm, &rb,
                             &barLive, &qb, sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                             ws.get(), NV_GSP_UNLOAD_GC6_ENTER, &liveOb, &res) == NV_QUIESCE610_OK &&
                         sim.unloadGc6 == 1u && sim.unloadLevel == NV_GSP_PM_LEVEL_SUSPEND_S3;
              })());
    checkBool("power-level constants match NV2080_CTRL_GPU_SET_POWER_STATE_GPU_LEVEL_{0,3,7}",
              NV_GSP_PM_LEVEL_NORMAL_UNLOAD == 0u &&
              NV_GSP_PM_LEVEL_SUSPEND_S3 == 3u &&
              NV_GSP_PM_LEVEL_HIBERNATE_S4 == 7u);
}

int main()
{
    testCodecAndCleanQuiesce();
    testFailClosedDeadReadTimeoutAndQuarantine();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
