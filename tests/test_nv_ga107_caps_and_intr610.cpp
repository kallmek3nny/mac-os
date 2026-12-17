// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107CapsAndIntr610.hpp:
//   - Live 610.57.04 NV2080_CTRL_CMD_GPU_GET_ENGINES_V2 (0x20800170),
//     NV2080_CTRL_CMD_GR_GET_INFO_V2 (0x20801228), and
//     NV2080_CTRL_CMD_FB_GET_INFO_V2 (0x20801303) capability RPCs
//   - Ampere GA107 CPU Interrupt Tree (0x00B81000..0x00B81640) top-before-leaf
//     disable, leaf-before-top enable, W1C poll/ack, dry-mode gating, aperture
//     enforcement, and 0xFFFFFFFF dead-read rejection.
#include "NVGa107CapsAndIntr610.hpp"
#include <cstdio>
#include <cstring>
#include <memory>
#include <utility>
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

struct CapsRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000u;

    CapsRmSim()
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
            if (fn == NV_GSP_RPC610_FN_GSP_RM_CONTROL) {
                const NVU32 cmd = get32(r.data() + 8u);
                put32(r.data() + 12u, 0u);
                unsigned char *p = r.data() + NV_GSP_RM_CONTROL_610_HEADER_BYTES;
                if (cmd == NV_GSP_RM_CTRL_CMD_GPU_GET_ENGINES_V2) {
                    const NVU32 engs[] = {NV_GSP_ENG610_GR0, NV_GSP_ENG610_COPY0 + 2u, NV_GSP_ENG610_COPY0 + 4u,
                                          NV_GSP_ENG610_NVDEC0, NV_GSP_ENG610_NVENC0};
                    put32(p + 0u, 5u);
                    for (NVU32 i = 0u; i < 5u; ++i) put32(p + 4u + i * 4u, engs[i]);
                } else if (cmd == NV_GSP_RM_CTRL_CMD_GR_GET_INFO_V2) {
                    const NVU32 n = get32(p + 0u);
                    for (NVU32 i = 0u; i < n; ++i) {
                        const NVU32 idx = get32(p + 4u + i * 8u);
                        NVU32 val = 0u;
                        if (idx == NV_GSP_GR_INFO_SHADER_PIPE_COUNT) val = 2u;
                        else if (idx == NV_GSP_GR_INFO_SHADER_PIPE_SUB_COUNT) val = 16u; // GA107 RTX 3050 Mobile 16 SMs!
                        else if (idx == NV_GSP_GR_INFO_SM_VERSION) val = 0x0806u;
                        else if (idx == NV_GSP_GR_INFO_MAX_WARPS_PER_SM) val = 48u;
                        else if (idx == NV_GSP_GR_INFO_MAX_THREADS_PER_WARP) val = 32u;
                        put32(p + 8u + i * 8u, val);
                    }
                } else if (cmd == NV_GSP_RM_CTRL_CMD_FB_GET_INFO_V2) {
                    const NVU32 n = get32(p + 0u);
                    for (NVU32 i = 0u; i < n; ++i) {
                        const NVU32 idx = get32(p + 4u + i * 8u);
                        NVU32 val = 0u;
                        if (idx == NV_GSP_FB_INFO_RAM_SIZE) val = 4194304u; // 4 GiB in KiB
                        else if (idx == NV_GSP_FB_INFO_TOTAL_RAM_SIZE) val = 4194304u;
                        else if (idx == NV_GSP_FB_INFO_HEAP_SIZE) val = 4063232u;
                        else if (idx == NV_GSP_FB_INFO_BUS_WIDTH) val = 128u;
                        else if (idx == NV_GSP_FB_INFO_RAM_TYPE) val = 17u; // GDDR6
                        else if (idx == NV_GSP_FB_INFO_L2CACHE_SIZE) val = 2097152u; // 2 MiB L2
                        put32(p + 8u + i * 8u, val);
                    }
                }
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            }
        }
    }

    static NVU32 write32(void *ctx, NVU32, NVU32) { static_cast<CapsRmSim *>(ctx)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *ctx, NVGspWprU64 *o) { *o = static_cast<CapsRmSim *>(ctx)->now; return true; }
    static void delayUs(void *ctx, NVU32 u) { static_cast<CapsRmSim *>(ctx)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {100u, 8u, 32u, 2000u, 20000000ull}; }
};

struct IntrHwSim {
    NVU32 top = 0u;
    NVU32 leaf[NV_GA107_CPU_INTR_LEAF_COUNT] = {};
    std::vector<std::pair<NVU32, NVU32>> writes;

    static NVU32 read32(void *ctx, NVU32 reg, NVU32 *val)
    {
        auto &s = *static_cast<IntrHwSim *>(ctx);
        if (reg == NV_GA107_CPU_INTR_TOP0) { *val = s.top; return 0u; }
        if (reg >= NV_GA107_CPU_INTR_LEAF_BASE &&
            reg < NV_GA107_CPU_INTR_LEAF_BASE + NV_GA107_CPU_INTR_LEAF_COUNT * 4u) {
            *val = s.leaf[(reg - NV_GA107_CPU_INTR_LEAF_BASE) / 4u];
            return 0u;
        }
        return 1u;
    }
    static NVU32 write32(void *ctx, NVU32 reg, NVU32 val)
    {
        auto &s = *static_cast<IntrHwSim *>(ctx);
        s.writes.push_back({reg, val});
        if (reg >= NV_GA107_CPU_INTR_LEAF_BASE &&
            reg < NV_GA107_CPU_INTR_LEAF_BASE + NV_GA107_CPU_INTR_LEAF_COUNT * 4u) {
            s.leaf[(reg - NV_GA107_CPU_INTR_LEAF_BASE) / 4u] &= ~val;
        }
        return 0u;
    }
    NVGa107IntrIo610 io(bool allowWrites = true) { return {read32, write32, this, allowWrites}; }
};

static void testCapabilityRpcs()
{
    CapsRmSim rm;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    NVGspRmCoreHandles610 core = {};
    core.hClient = 0xcaf00001u;
    core.hSubdevice = 0xcaf00003u;
    core.rootAllocated = core.subdeviceAllocated = true;

    const auto io = rm.io();
    const auto timing = rm.timing();
    const auto budget = CapsRmSim::budget();
    NVU32 rmSt = ~0u;
    NVGspRpc610CallResult rpcRes = {};

    NVGa107EngineRoster610 roster = {};
    checkBool("GPU_GET_ENGINES_V2 discovers GR0, COPY2/COPY4 (first CE=2), NVDEC0, and NVENC0",
              nvGspQueryGa107Engines610(&rm.sess, &io, &timing, &budget,
                  rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                  &core, ws.get(), &roster, &rmSt, &rpcRes) == NV_GSP_RM610_OK &&
              rmSt == 0u && roster.totalEngines == 5u && roster.hasGr0 &&
              roster.copyEngineCount == 2u && roster.firstCopyEngineIndex == 2u &&
              roster.copyEngineMask == ((1u << 2) | (1u << 4)) &&
              roster.nvdecCount == 1u && roster.nvencCount == 1u);

    NVGa107GrCaps610 gr = {};
    checkBool("GR_GET_INFO_V2 discovers GA107 SM 8.6 (16 SMs, 48 warps/SM, 32 threads/warp)",
              nvGspQueryGa107GrInfo610(&rm.sess, &io, &timing, &budget,
                  rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                  &core, ws.get(), &gr, &rmSt, &rpcRes) == NV_GSP_RM610_OK &&
              gr.shaderPipeCount == 2u && gr.shaderPipeSubCount == 16u &&
              gr.smVersion == 0x0806u && gr.maxWarpsPerSm == 48u && gr.maxThreadsPerWarp == 32u);

    NVGa107FbCaps610 fb = {};
    checkBool("FB_GET_INFO_V2 discovers 4 GiB GDDR6, 128-bit bus, and 2 MiB L2 cache",
              nvGspQueryGa107FbInfo610(&rm.sess, &io, &timing, &budget,
                  rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                  &core, ws.get(), &fb, &rmSt, &rpcRes) == NV_GSP_RM610_OK &&
              fb.ramSizeKiB == 4194304u && fb.busWidthBits == 128u &&
              fb.ramType == 17u && fb.l2CacheBytes == 2097152u);

    // Wire format overflow guard for engineCount > 84.
    unsigned char badEng[NV_GSP_RM_GPU_GET_ENGINES_V2_BYTES] = {};
    put32(badEng + 0u, 85u);
    checkBool("engineCount > 84 refused with ERR_WIRE_FORMAT",
              nvGspParseEnginesV2Reply610(badEng, sizeof(badEng), &roster) == NV_GSP_RM610_ERR_WIRE_FORMAT);
    checkBool("truncated engines reply refused with ERR_SIZE",
              nvGspParseEnginesV2Reply610(badEng, 100u, &roster) == NV_GSP_RM610_ERR_SIZE);
    checkBool("unallocated subdevice refused before RPC IO",
              ([&]() {
                  NVGspRmCoreHandles610 badCore = core;
                  badCore.subdeviceAllocated = false;
                  return nvGspQueryGa107GrInfo610(&rm.sess, &io, &timing, &budget,
                             rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                             &badCore, ws.get(), &gr, &rmSt, &rpcRes) == NV_GSP_RM610_ERR_ARGUMENT;
              })());
}

static void testAmpereInterruptTreeController()
{
    checkBool("interrupt register helpers match Ampere dev_vm.h BAR0 0x00B80000 offsets",
              NV_GA107_CPU_INTR_TOP0 == 0x00B81600u &&
              NV_GA107_CPU_INTR_TOP0_EN_SET == 0x00B81608u &&
              NV_GA107_CPU_INTR_TOP0_EN_CLEAR == 0x00B81610u &&
              nvGa107IntrLeafReg(0u) == 0x00B81000u &&
              nvGa107IntrLeafReg(7u) == 0x00B8101cu &&
              nvGa107IntrLeafEnSetReg(3u) == 0x00B8120cu &&
              nvGa107IntrLeafEnClearReg(5u) == 0x00B81414u);

    checkBool("aperture guard accepts CPU_INTR registers and rejects stray/unaligned BAR0 offsets",
              nvGa107IntrRegAllowed610(NV_GA107_CPU_INTR_TOP0) &&
              nvGa107IntrRegAllowed610(NV_GA107_CPU_INTR_LEAF_TRIGGER) &&
              !nvGa107IntrRegAllowed610(NV_GA107_CPU_INTR_TOP0 + 1u) &&
              !nvGa107IntrRegAllowed610(0x00B80090u) &&
              !nvGa107IntrRegAllowed610(0x00110000u));

    IntrHwSim hw;
    const auto ioDry = hw.io(false);
    const auto ioLive = hw.io(true);
    const NVU32 leafMasks[NV_GA107_CPU_INTR_LEAF_COUNT] = {0x00000003u, 0u, 0x00000010u, 0u, 0u, 0u, 0u, 0u};

    checkBool("dry disable/enable returns DISABLED with zero BAR0 writes",
              nvGa107IntrDisableAll610(&ioDry) == NV_INTR610_DISABLED &&
              nvGa107IntrEnableMask610(&ioDry, 0x00000005u, leafMasks) == NV_INTR610_DISABLED &&
              hw.writes.empty());

    // DisableAll writes TOP_EN_CLEAR FIRST, then LEAF_EN_CLEAR(0..7).
    checkBool("DisableAll masks TOP0_EN_CLEAR before LEAF_EN_CLEAR(0..7)",
              nvGa107IntrDisableAll610(&ioLive) == NV_INTR610_OK &&
              hw.writes.size() == 9u &&
              hw.writes[0].first == NV_GA107_CPU_INTR_TOP0_EN_CLEAR &&
              hw.writes[1].first == nvGa107IntrLeafEnClearReg(0u) &&
              hw.writes[8].first == nvGa107IntrLeafEnClearReg(7u));

    // EnableMask writes non-zero LEAF_EN_SET registers FIRST, then TOP0_EN_SET!
    hw.writes.clear();
    checkBool("EnableMask unmasks leaves 0 & 2 before TOP0_EN_SET",
              nvGa107IntrEnableMask610(&ioLive, 0x00000005u, leafMasks) == NV_INTR610_OK &&
              hw.writes.size() == 3u &&
              hw.writes[0].first == nvGa107IntrLeafEnSetReg(0u) && hw.writes[0].second == 0x03u &&
              hw.writes[1].first == nvGa107IntrLeafEnSetReg(2u) && hw.writes[1].second == 0x10u &&
              hw.writes[2].first == NV_GA107_CPU_INTR_TOP0_EN_SET && hw.writes[2].second == 0x05u);

    // Poll without ack reads pending bits with zero writes.
    hw.writes.clear();
    hw.top = 0x00000005u;
    hw.leaf[0] = 0x00000003u; // 2 bits
    hw.leaf[2] = 0x00000010u; // 1 bit
    NVGa107IntrSnapshot610 snap = {};
    checkBool("read-only poll captures 3 pending interrupt bits with zero BAR0 writes",
              nvGa107IntrPollAndAck610(&ioDry, false, &snap) == NV_INTR610_OK &&
              snap.topPending == 0x05u && snap.totalPendingBits == 3u &&
              snap.leafAcked[0] == 0u && hw.writes.empty());

    // Poll with ack W1C-clears ONLY non-zero leaf registers!
    checkBool("live poll+ack W1C-clears leaves 0 & 2 and leaves zero pending",
              nvGa107IntrPollAndAck610(&ioLive, true, &snap) == NV_INTR610_OK &&
              snap.leafAcked[0] == 0x03u && snap.leafAcked[2] == 0x10u &&
              hw.writes.size() == 2u && hw.leaf[0] == 0u && hw.leaf[2] == 0u);

    // Dead-read 0xFFFFFFFF in TOP0 stops immediately with ERR_DEAD_READ and zero W1C writes!
    hw.writes.clear();
    hw.top = 0xffffffffu;
    checkBool("TOP0 all-ones dead-read fails closed with ERR_DEAD_READ and zero writes",
              nvGa107IntrPollAndAck610(&ioLive, true, &snap) == NV_INTR610_ERR_DEAD_READ &&
              snap.deadReadDetected && hw.writes.empty());

    // Dead-read 0xFFFFFFFF in LEAF(1) stops immediately with ERR_DEAD_READ!
    hw.top = 0x01u;
    hw.leaf[0] = 0u;
    hw.leaf[1] = 0xffffffffu;
    checkBool("LEAF(1) all-ones dead-read fails closed with ERR_DEAD_READ and zero writes",
              nvGa107IntrPollAndAck610(&ioLive, true, &snap) == NV_INTR610_ERR_DEAD_READ &&
              snap.deadReadDetected && hw.writes.empty());

    // Out-of-aperture write refused cleanly.
    checkBool("direct write outside CPU_INTR aperture returns ERR_APERTURE with zero writes",
              nvGa107IntrWriteReg610(&ioLive, 0x00110000u, 1u) == NV_INTR610_ERR_APERTURE &&
              hw.writes.empty());

    // Null pointer guards.
    checkBool("null IO / output / mask pointers refused with ERR_ARGUMENT",
              nvGa107IntrDisableAll610(nullptr) == NV_INTR610_ERR_ARGUMENT &&
              nvGa107IntrEnableMask610(&ioLive, 1u, nullptr) == NV_INTR610_ERR_ARGUMENT &&
              nvGa107IntrPollAndAck610(&ioLive, false, nullptr) == NV_INTR610_ERR_ARGUMENT);
    checkBool("poll with ackLeaves=true in dry mode stops at DISABLED with zero writes",
              ([&]() {
                  hw.top = 0x01u;
                  hw.leaf[0] = 0x02u;
                  hw.leaf[1] = 0u;
                  return nvGa107IntrPollAndAck610(&ioDry, true, &snap) == NV_INTR610_DISABLED &&
                         hw.writes.empty();
              })());
    checkBool("610 capability struct size constants match Clang LP64 ABI",
              NV_GSP_RM_GPU_GET_ENGINES_V2_BYTES == 340u &&
              NV_GSP_RM_GR_GET_INFO_V2_BYTES == 528u &&
              NV_GSP_RM_FB_GET_INFO_V2_BYTES == 1028u);
    checkBool("GR and FB control command IDs match 610.57.04 SDK headers",
              NV_GSP_RM_CTRL_CMD_GPU_GET_ENGINES_V2 == 0x20800170u &&
              NV_GSP_RM_CTRL_CMD_GR_GET_INFO_V2 == 0x20801228u &&
              NV_GSP_RM_CTRL_CMD_FB_GET_INFO_V2 == 0x20801303u);
    checkBool("engine constants match cl2080_notification.h",
              NV_GSP_ENG610_GR0 == 0x01u && NV_GSP_ENG610_COPY0 == 0x09u &&
              NV_GSP_ENG610_NVDEC0 == 0x13u && NV_GSP_ENG610_NVENC0 == 0x1bu);
}

int main()
{
    testCapabilityRpcs();
    testAmpereInterruptTreeController();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
