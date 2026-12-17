// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107DriverLifecycle.hpp:
//   - COLD -> LIVE activation with BAR0 NV_PMC_BOOT_0 probe + Ampere interrupt enable
//   - UserClient admission gating (LIVE+healthy OK, COLD/SUSPENDED/LINK_LOST/RC-faulted refused)
//   - Hardware MSI/IRQ servicing + W1C leaf ack + surprise PCIe 0xFFFFFFFF LINK_LOST isolation
//   - Clean S3 sleep quiesce (LIVE -> SUSPENDED_CLEAN) -> wake resume (SUSPENDED_CLEAN -> LIVE)
//   - Quarantined sleep -> SUSPENDED_QUARANTINED -> refuses resume without full cold reset
//   - Normal unload -> STOPPED terminal state!
#include "NVGa107DriverLifecycle.hpp"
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
    p[0] = static_cast<unsigned char>(v & 0xffu);
    p[1] = static_cast<unsigned char>((v >> 8) & 0xffu);
    p[2] = static_cast<unsigned char>((v >> 16) & 0xffu);
    p[3] = static_cast<unsigned char>((v >> 24) & 0xffu);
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

struct LifecycleRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session initSess = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;

    LifecycleRmSim() { reset(); }
    void reset()
    {
        gspTxReadPtr = 2u; rxProducer = 1u; rxNextTransport = 1u; now = 100000ull;
        nvGspBuildQueuePlan610(0u, &layout);
        shared.assign(layout.sharedBytes, 0u);
        NVGspBootCompletionResult comp = {};
        comp.status = NV_GSP_COMPLETION_OBSERVED_INIT_DONE;
        comp.stage = NV_GSP_COMPLETION_END;
        comp.clockCalls = 4u; comp.lastClockSample = 99000u; comp.sentRpcCount = 2u;
        comp.txWritePtr = 2u; comp.nextTxTransportSequence = 2u;
        comp.rxMessageCount = (layout.statusQueueBytes - 4096u) / 4096u;
        comp.rxHeaderOffset = 32u; comp.rxEntryOffset = 4096u;
        comp.rxReadPtr = 1u; comp.nextRxTransportSequence = 1u;
        comp.statusLinked = comp.initDoneObserved = comp.initDoneSuccessful = comp.initDoneConsumed = true;
        nvGspRpc610InitFromCompletion(&layout, &comp, &initSess);
        put32(shared.data() + layout.commandQueueOffset + 16u, initSess.txWritePtr);
        put32(shared.data() + layout.commandQueueOffset + NV_GSP_MSGQ_RX_HEADER_OFFSET, initSess.rxReadPtr);
        put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
        put32(shared.data() + layout.statusQueueOffset + initSess.rxHeaderOffset, gspTxReadPtr);
    }

    void enqueueRx(const std::vector<unsigned char> &raw)
    {
        const NVU32 elems = static_cast<NVU32>(raw.size()) / 4096u;
        for (NVU32 e = 0u; e < elems; ++e) {
            const NVU32 slot = (rxProducer + e) % initSess.rxMessageCount;
            std::memcpy(shared.data() + layout.statusQueueOffset + initSess.rxEntryOffset + slot * 4096u,
                        raw.data() + e * 4096u, 4096u);
        }
        rxProducer = (rxProducer + elems) % initSess.rxMessageCount;
        put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
    }

    void processTx()
    {
        const NVU32 hostWp = get32(shared.data() + layout.commandQueueOffset + 16u);
        while (gspTxReadPtr != hostWp) {
            const NVU32 firstOff = layout.commandQueueOffset + initSess.txEntryOffset + gspTxReadPtr * 4096u;
            const NVU32 rpcBytes = get32(shared.data() + firstOff + 24u);
            const NVU32 elems = (16u + rpcBytes + 4095u) / 4096u;
            std::vector<unsigned char> linear(elems * 4096u, 0u);
            for (NVU32 e = 0u; e < elems; ++e) {
                const NVU32 slot = (gspTxReadPtr + e) % initSess.txMessageCount;
                std::memcpy(linear.data() + e * 4096u,
                            shared.data() + layout.commandQueueOffset + initSess.txEntryOffset + slot * 4096u, 4096u);
            }
            gspTxReadPtr = (gspTxReadPtr + elems) % initSess.txMessageCount;
            put32(shared.data() + layout.statusQueueOffset + initSess.rxHeaderOffset, gspTxReadPtr);

            const NVU32 fn = get32(linear.data() + 28u);
            const NVU32 seq = get32(linear.data() + 40u);
            std::vector<unsigned char> r(linear.data() + 48u, linear.data() + 16u + rpcBytes);
            if (fn == NV_GSP_RPC610_FN_FREE) {
                put32(r.data() + 12u, 0u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            } else if (fn == NV_GSP_RPC610_FN_UNLOADING_GUEST_DRIVER) {
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, {}));
            }
        }
    }

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<LifecycleRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<LifecycleRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<LifecycleRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

struct Bar0Mock {
    NVU32 boot0 = 0x177000a1u; // GA107 real silicon BOOT_0
    NVU32 topPending = 0x1u;
    NVU32 leafPending[NV_GA107_CPU_INTR_LEAF_COUNT] = {0x5u, 0u, 0u, 0u, 0u, 0u, 0u, 0u};
    NVU32 mailbox0 = NV_GSP_LIBOS_PROCESSOR_SUSPENDED_BIT;
    bool linkLost = false;
    NVU32 ackWrites = 0u, enableWrites = 0u;

    static NVU32 rd(void *c, NVU32 reg, NVU32 *v)
    {
        auto &b = *static_cast<Bar0Mock *>(c);
        if (b.linkLost) { *v = 0xffffffffu; return 0u; }
        if (reg == NV_GA107_PMC_BOOT_0_REG) *v = b.boot0;
        else if (reg == NV_GA107_CPU_INTR_TOP0) *v = b.topPending;
        else if (reg == NV_PGSP_FALCON_MAILBOX0_REG) *v = b.mailbox0;
        else if (reg >= NV_GA107_CPU_INTR_LEAF_BASE &&
                 reg < NV_GA107_CPU_INTR_LEAF_BASE + NV_GA107_CPU_INTR_LEAF_COUNT * 4u)
            *v = b.leafPending[(reg - NV_GA107_CPU_INTR_LEAF_BASE) / 4u];
        else *v = 0u;
        return 0u;
    }
    static NVU32 wr(void *c, NVU32 reg, NVU32 val)
    {
        auto &b = *static_cast<Bar0Mock *>(c);
        if (reg >= NV_GA107_CPU_INTR_LEAF_BASE &&
            reg < NV_GA107_CPU_INTR_LEAF_BASE + NV_GA107_CPU_INTR_LEAF_COUNT * 4u) {
            b.leafPending[(reg - NV_GA107_CPU_INTR_LEAF_BASE) / 4u] &= ~val;
            ++b.ackWrites;
        } else if (reg == NV_GA107_CPU_INTR_TOP0_EN_SET) {
            ++b.enableWrites;
        }
        return 0u;
    }
    NVGa107IntrIo610 io(bool allowWrites = true) { return {rd, wr, this, allowWrites}; }
};

static void makeReadyRuntime(NVGa107GpuRuntime610 *rt, const NVGspRpc610Session &sess)
{
    nvGa107RuntimeInit610(rt, &sess, 0xcaf00010u);
    rt->coreReady = rt->core.rootAllocated = rt->core.deviceAllocated = rt->core.subdeviceAllocated = true;
    rt->core.hClient = 0xc1d00001u; rt->core.hDevice = 0xc1d00002u; rt->core.hSubdevice = 0xc1d00003u;
}

int main()
{
    LifecycleRmSim rm;
    Bar0Mock bar0;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    auto rt = std::make_unique<NVGa107GpuRuntime610>();
    makeReadyRuntime(rt.get(), rm.initSess);

    const auto rmIo = rm.io();
    const auto rmTiming = rm.timing();
    const auto rmBudget = LifecycleRmSim::budget();
    const auto bar0Io = bar0.io(true);
    const NVU32 leafMasks[NV_GA107_CPU_INTR_LEAF_COUNT] = {0x5u, 0u, 0u, 0u, 0u, 0u, 0u, 0u};

    NVGa107DriverLifecycle610 lc = {};
    nvGa107LifecycleInit610(&lc);

    // 1. Initial state is COLD and refuses UserClient admission.
    checkBool("initial COLD state refuses UserClient admission",
              lc.state == NV_DRV_STATE_COLD && !nvGa107DriverMayAcceptUserClient610(&lc, rt.get()));

    // 2. Activate COLD -> LIVE probes GA107 BOOT_0 and unmasks interrupts.
    checkBool("nvGa107DriverActivate610 transitions COLD -> LIVE, captures BOOT_0, & enables interrupts",
              nvGa107DriverActivate610(&lc, rt.get(), &bar0Io, 0x1u, leafMasks) == NV_LIFE610_OK &&
              lc.state == NV_DRV_STATE_LIVE && lc.boot0Observed == 0x177000a1u &&
              bar0.enableWrites == 1u && nvGa107DriverMayAcceptUserClient610(&lc, rt.get()));

    // 3. Double activate refused (must be COLD).
    checkBool("double activate from LIVE refused with ERR_STATE",
              nvGa107DriverActivate610(&lc, rt.get(), &bar0Io, 0x1u, leafMasks) == NV_LIFE610_ERR_STATE);

    // 4. Service hardware interrupt polls & W1C-acks pending leaf bits!
    NVGa107IntrSnapshot610 snap = {};
    checkBool("serviceHardwareInterrupt acknowledges 2 pending leaf bits and increments serviced count",
              nvGa107DriverServiceInterrupt610(&lc, rt.get(), &bar0Io, &snap) == NV_LIFE610_OK &&
              snap.totalPendingBits == 2u && bar0.ackWrites == 1u &&
              bar0.leafPending[0] == 0u && lc.interruptsServiced == 1u && lc.totalPendingBitsSeen == 2u);

    // 5. RC event blocks UserClient admission even while LIVE!
    rt->events.rcFaulted = true;
    checkBool("RC fault blocks new UserClient admission while LIVE",
              !nvGa107DriverMayAcceptUserClient610(&lc, rt.get()));
    rt->events.rcFaulted = false;

    // 6. Clean S3 sleep quiesce: LIVE -> SUSPENDED_CLEAN, releasing boot backing!
    const NVGa107QuiesceBudget610 qBudget = {100u, 1000u, 16u, 10000000ull};
    NVGa107BootObligations bootOb = {};
    bootOb.retainWprReferencedBacking = bootOb.retainLibosList =
        bootOb.retainLibosReferencedBacking = bootOb.retainQueueBacking = true;
    NVGa107QuiesceResult610 qRes = {};
    checkBool("clean S3 sleep quiesce transitions LIVE -> SUSPENDED_CLEAN and authorizes boot release",
              nvGa107DriverEnterSleep610(&lc, rt.get(), nullptr, nullptr, &rmIo, &rmTiming, &rmBudget,
                                         &bar0Io, &qBudget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                         ws.get(), NV_GSP_UNLOAD_SUSPEND_S3, &bootOb, &qRes) == NV_LIFE610_OK &&
              lc.state == NV_DRV_STATE_SUSPENDED_CLEAN && lc.bootBackingReleasedOnSleep &&
              lc.sleepCount == 1u && !nvGa107DriverMayAcceptUserClient610(&lc, rt.get()));

    // 7. Interrupt servicing while SUSPENDED_CLEAN refused.
    checkBool("interrupt servicing refused while SUSPENDED_CLEAN",
              nvGa107DriverServiceInterrupt610(&lc, rt.get(), &bar0Io, &snap) == NV_LIFE610_ERR_STATE);

    // 8. Resume from SUSPENDED_CLEAN after fresh GSP wake reboot -> LIVE!
    rm.reset();
    makeReadyRuntime(rt.get(), rm.initSess);
    checkBool("resume from SUSPENDED_CLEAN verifies BAR0 alive, re-enables interrupts, & restores LIVE",
              nvGa107DriverResumeFromSleep610(&lc, rt.get(), &bar0Io) == NV_LIFE610_OK &&
              lc.state == NV_DRV_STATE_LIVE && lc.resumeCount == 1u &&
              bar0.enableWrites == 2u && !lc.bootBackingReleasedOnSleep &&
              nvGa107DriverMayAcceptUserClient610(&lc, rt.get()));

    // 9. Resume while already LIVE refused.
    checkBool("resume while already LIVE returns ERR_STATE",
              nvGa107DriverResumeFromSleep610(&lc, rt.get(), &bar0Io) == NV_LIFE610_ERR_STATE);

    // 10. Normal driver unload transitions LIVE -> STOPPED (cannot resume from STOPPED!).
    checkBool("normal driver unload transitions LIVE -> STOPPED and refuses resume",
              nvGa107DriverEnterSleep610(&lc, rt.get(), nullptr, nullptr, &rmIo, &rmTiming, &rmBudget,
                                         &bar0Io, &qBudget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                         ws.get(), NV_GSP_UNLOAD_NORMAL, &bootOb, &qRes) == NV_LIFE610_OK &&
              lc.state == NV_DRV_STATE_STOPPED &&
              nvGa107DriverResumeFromSleep610(&lc, rt.get(), &bar0Io) == NV_LIFE610_ERR_STATE);

    // 11. Surprise PCIe link loss (0xFFFFFFFF) during IRQ -> LINK_LOST + session faulted!
    rm.reset(); makeReadyRuntime(rt.get(), rm.initSess);
    nvGa107LifecycleInit610(&lc);
    nvGa107DriverActivate610(&lc, rt.get(), &bar0Io, 0x1u, leafMasks);
    bar0.linkLost = true;
    checkBool("PCIe 0xFFFFFFFF dead read in IRQ transitions LIVE -> LINK_LOST & faults session",
              nvGa107DriverServiceInterrupt610(&lc, rt.get(), &bar0Io, &snap) == NV_LIFE610_ERR_DEAD_READ &&
              lc.state == NV_DRV_STATE_LINK_LOST && rt->session.faulted &&
              rt->session.quarantineQueue && !nvGa107DriverMayAcceptUserClient610(&lc, rt.get()));

    // 12. Activate on dead PCIe link fails closed into LINK_LOST!
    nvGa107LifecycleInit610(&lc);
    rm.reset(); makeReadyRuntime(rt.get(), rm.initSess);
    checkBool("activate on dead PCIe link (0xFFFFFFFF BOOT_0) fails into LINK_LOST",
              nvGa107DriverActivate610(&lc, rt.get(), &bar0Io, 0x1u, leafMasks) == NV_LIFE610_ERR_DEAD_READ &&
              lc.state == NV_DRV_STATE_LINK_LOST);
    bar0.linkLost = false;

    // 13. Quarantined channel during S3 sleep -> SUSPENDED_QUARANTINED -> refuses wake resume!
    nvGa107LifecycleInit610(&lc);
    rm.reset(); makeReadyRuntime(rt.get(), rm.initSess);
    nvGa107DriverActivate610(&lc, rt.get(), &bar0Io, 0x1u, leafMasks);
    rt->ceChannel.channelAllocated = true;
    rt->ceSubmit.faulted = true;
    rt->ceSubmit.obligations.quarantineChannel = true;
    checkBool("quarantined sleep enters SUSPENDED_QUARANTINED, retains boot backing, & blocks resume",
              nvGa107DriverEnterSleep610(&lc, rt.get(), nullptr, nullptr, &rmIo, &rmTiming, &rmBudget,
                                         &bar0Io, &qBudget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                         ws.get(), NV_GSP_UNLOAD_SUSPEND_S3, &bootOb, &qRes) == NV_LIFE610_ERR_QUARANTINED &&
              lc.state == NV_DRV_STATE_SUSPENDED_QUARANTINED && !lc.bootBackingReleasedOnSleep &&
              nvGa107DriverResumeFromSleep610(&lc, rt.get(), &bar0Io) == NV_LIFE610_ERR_STATE);

    // 14. Dead PCIe link on wake resume -> LINK_LOST!
    nvGa107LifecycleInit610(&lc);
    rm.reset(); makeReadyRuntime(rt.get(), rm.initSess);
    nvGa107DriverActivate610(&lc, rt.get(), &bar0Io, 0x1u, leafMasks);
    nvGa107DriverEnterSleep610(&lc, rt.get(), nullptr, nullptr, &rmIo, &rmTiming, &rmBudget,
                               &bar0Io, &qBudget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                               ws.get(), NV_GSP_UNLOAD_SUSPEND_S3, &bootOb, &qRes);
    rm.reset(); makeReadyRuntime(rt.get(), rm.initSess);
    bar0.linkLost = true;
    checkBool("dead PCIe link on wake transitions SUSPENDED_CLEAN -> LINK_LOST",
              nvGa107DriverResumeFromSleep610(&lc, rt.get(), &bar0Io) == NV_LIFE610_ERR_DEAD_READ &&
              lc.state == NV_DRV_STATE_LINK_LOST);
    bar0.linkLost = false;

    // 15. All-zero BOOT_0 (unmapped/wrong BAR) refused by BAR0 liveness probe!
    bar0.boot0 = 0u;
    NVU32 b0 = 1u;
    checkBool("all-zero BOOT_0 refused by nvGa107ProbeBar0Boot0Alive610",
              !nvGa107ProbeBar0Boot0Alive610(&bar0Io, &b0));
    bar0.boot0 = 0x177000a1u;

    // 16. Read-only bar0Io refuses activate interrupt enable without transitioning to LIVE.
    nvGa107LifecycleInit610(&lc);
    const auto roBar0 = bar0.io(false);
    checkBool("read-only bar0Io refuses interrupt unmask during activate",
              nvGa107DriverActivate610(&lc, rt.get(), &roBar0, 0x1u, leafMasks) == NV_LIFE610_ERR_INTR &&
              lc.state == NV_DRV_STATE_COLD);

    // 17. Uninitialized runtime refused by activate and resume.
    NVGa107GpuRuntime610 emptyRt = {};
    checkBool("uninitialized runtime refused by activate",
              nvGa107DriverActivate610(&lc, &emptyRt, &bar0Io, 0x1u, leafMasks) == NV_LIFE610_ERR_STATE);

    // 18. Sleep from COLD refused with ERR_STATE.
    checkBool("enterSleep from COLD refused with ERR_STATE",
              nvGa107DriverEnterSleep610(&lc, rt.get(), nullptr, nullptr, &rmIo, &rmTiming, &rmBudget,
                                         &bar0Io, &qBudget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                         ws.get(), NV_GSP_UNLOAD_SUSPEND_S3, &bootOb, &qRes) == NV_LIFE610_ERR_STATE);

    // 19. Null pointers refused cleanly across lifecycle APIs.
    checkBool("null pointers refused cleanly across lifecycle helpers",
              nvGa107DriverActivate610(nullptr, rt.get(), &bar0Io, 0x1u, leafMasks) == NV_LIFE610_ERR_ARGUMENT &&
              nvGa107DriverServiceInterrupt610(&lc, rt.get(), &bar0Io, nullptr) == NV_LIFE610_ERR_ARGUMENT &&
              nvGa107DriverEnterSleep610(&lc, rt.get(), nullptr, nullptr, &rmIo, &rmTiming, &rmBudget,
                                         &bar0Io, &qBudget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                         ws.get(), NV_GSP_UNLOAD_SUSPEND_S3, &bootOb, nullptr) == NV_LIFE610_ERR_ARGUMENT &&
              nvGa107DriverResumeFromSleep610(nullptr, rt.get(), &bar0Io) == NV_LIFE610_ERR_ARGUMENT);

    // 20. Faulted session refused by UserClient admission gate.
    nvGa107DriverActivate610(&lc, rt.get(), &bar0Io, 0x1u, leafMasks);
    rt->session.faulted = true;
    checkBool("faulted GSP session blocks UserClient admission even when state==LIVE",
              !nvGa107DriverMayAcceptUserClient610(&lc, rt.get()));

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
