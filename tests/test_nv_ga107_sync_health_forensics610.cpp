// SPDX-License-Identifier: MIT
// Host-only end-to-end verification of NVGa107SyncHealthForensics610.hpp:
//   - Complete 4-stage GA107 silicon hardware forensics & health sweep across
//     GR SM-order/FLCN DMEM + GDDR6 PHY/CBC/Remapper/Carveouts + FIFO/USERD + PCI/BAR/PEX/Lanes
//   - Deterministic HEALTHY / WARN_DEGRADED / CRITICAL_HARDWARE_FAULT / FAILED_INCOMPLETE verdicts
//   - Cross-queue Compute->3D->Present hardware timeline sync packet compilation & fenced GR0 run!
#include "NVGa107SyncHealthForensics610.hpp"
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

static void put16(unsigned char *p, NVU32 v)
{
    p[0] = static_cast<unsigned char>(v & 0xffu);
    p[1] = static_cast<unsigned char>((v >> 8) & 0xffu);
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

struct HealthRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    NVGspRmCoreHandles610 core = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;

    NVU32 dmemFree = 49152u, calFail = 0u, maxRemapBanks = 0u;
    NVU32 chInUse = 16u, pexFatal = 0u, laneErr = 0u;
    NVGspWprU64 bar0Bytes = 16ull << 20;
    NVU32 failCmd = 0u;

    HealthRmSim()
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
        nvGspRpc610InitFromCompletion(&layout, &comp, &sess);
        put32(shared.data() + layout.commandQueueOffset + 16u, sess.txWritePtr);
        put32(shared.data() + layout.commandQueueOffset + NV_GSP_MSGQ_RX_HEADER_OFFSET, sess.rxReadPtr);
        put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
        put32(shared.data() + layout.statusQueueOffset + sess.rxHeaderOffset, gspTxReadPtr);
        core.hClient = 0xc1d00001u; core.hDevice = 0xc1d00002u; core.hSubdevice = 0xc1d00003u;
        core.rootAllocated = core.deviceAllocated = core.subdeviceAllocated = true;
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
            const NVU32 cmd = get32(r.data() + 8u);
            NVU32 rmStatus = 0u;
            unsigned char *p = r.data() + NV_GSP_RM_CONTROL_610_HEADER_BYTES;

            if (cmd == failCmd) {
                rmStatus = 0x56u;
            } else if (cmd == NV2080_CTRL_CMD_GR_GET_GLOBAL_SM_ORDER_610) {
                put16(p + 9216u, 20u); put16(p + 9218u, 10u);
            } else if (cmd == NV2080_CTRL_CMD_GR_GET_RESIDENT_CHANNEL_610) {
                put32(p, 7u);
            } else if (cmd == NV2080_CTRL_CMD_FLCN_GET_DMEM_USAGE_610) {
                put32(p + 4u, 65536u); put32(p + 8u, dmemFree);
            } else if (cmd == NV2080_CTRL_CMD_FLCN_GET_ENGINE_ARCH_610) {
                put32(p + 4u, NV_GA107_FLCN_ARCH_RISCV);
            } else if (cmd == NV2080_CTRL_CMD_FB_GET_CAL_LOCK_FAILED_610) {
                put32(p + 4u, calFail);
            } else if (cmd == NV2080_CTRL_CMD_FB_GET_CBC_BASE_ADDR_610) {
                put32(p + 4u, 256u); put64(p + 8u, 0xfe000000ull);
            } else if (cmd == NV2080_CTRL_CMD_FB_GET_ROW_REMAP_HISTOGRAM_610) {
                put32(p + 0u, 64u); put32(p + 16u, maxRemapBanks);
            } else if (cmd == NV2080_CTRL_CMD_FB_GET_CARVEOUT_REGION_INFO_610) {
                put32(p + 0u, 1u); put64(p + 8u, 0xff000000ull); put64(p + 16u, 4ull << 20); put32(p + 24u, NV_GA107_CARVEOUT_UEFI);
            } else if (cmd == NV2080_CTRL_CMD_FIFO_GET_PHYS_CH_COUNT_610) {
                put32(p + 0u, 2048u); put32(p + 4u, chInUse);
            } else if (cmd == NV2080_CTRL_CMD_FIFO_GET_USERD_LOCATION_610) {
                put32(p + 0u, NV_GA107_USERD_APERTURE_SYSMEM); put32(p + 4u, NV_GA107_USERD_ATTR_WRITECOMBINED);
            } else if (cmd == NV2080_CTRL_CMD_BUS_GET_PCI_INFO_610) {
                put32(p + 0u, 0x25a210deu); put32(p + 8u, 0xa1u);
            } else if (cmd == NV2080_CTRL_CMD_BUS_GET_PCI_BAR_INFO_610) {
                put32(p + 0u, 3u);
                put64(p + 8u + 8u, bar0Bytes);
                put64(p + 8u + 24u + 8u, 256ull << 20);
                put64(p + 8u + 48u + 8u, 32ull << 20);
            } else if (cmd == NV2080_CTRL_CMD_BUS_GET_PEX_COUNTERS_610) {
                p[11u] = static_cast<unsigned char>(pexFatal);
            } else if (cmd == NV2080_CTRL_CMD_BUS_GET_PEX_LANE_COUNTERS_610) {
                p[2u + 3u] = static_cast<unsigned char>(laneErr);
            }

            put32(r.data() + 12u, rmStatus);
            const auto raw = buildWire(fn, seq, rxNextTransport++, 0u, r);
            const NVU32 re = static_cast<NVU32>(raw.size()) / 4096u;
            for (NVU32 e = 0u; e < re; ++e) {
                const NVU32 slot = (rxProducer + e) % sess.rxMessageCount;
                std::memcpy(shared.data() + layout.statusQueueOffset + sess.rxEntryOffset + slot * 4096u,
                            raw.data() + e * 4096u, 4096u);
            }
            rxProducer = (rxProducer + re) % sess.rxMessageCount;
            put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
        }
    }

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<HealthRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<HealthRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<HealthRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

struct CrossQueueGr0HwSim {
    NVU32 gpGet = 0u, gpPut = 0u, sem = 0u;
    std::vector<NVU32> lastPush;
    NVGspWprU64 now = 100000ull;
    static NVU32 readUserd(void *c, NVU32, NVU32 *v) { *v = static_cast<CrossQueueGr0HwSim *>(c)->gpGet; return 0u; }
    static NVU32 writeUserd(void *c, NVU32, NVU32 v) { static_cast<CrossQueueGr0HwSim *>(c)->gpPut = v; return 0u; }
    static NVU32 writePush(void *c, NVU32, const NVU32 *dw, NVU32 n)
    {
        static_cast<CrossQueueGr0HwSim *>(c)->lastPush.assign(dw, dw + n);
        return 0u;
    }
    static NVU32 writeGp(void *, NVU32, NVGspWprU64) { return 0u; }
    static NVU32 readSem(void *c, NVU32 *v)
    {
        auto &s = *static_cast<CrossQueueGr0HwSim *>(c);
        if (s.lastPush.size() >= 7u) { s.sem = s.lastPush[s.lastPush.size() - 2u]; s.gpGet = s.gpPut; }
        *v = s.sem; return 0u;
    }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 write32(void *, NVU32, NVU32) { return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<CrossQueueGr0HwSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<CrossQueueGr0HwSim *>(c)->now += u; }
    NVGspCeSubmitIo610 io() { return {readUserd, writeUserd, writePush, writeGp, readSem, fence, write32, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspCeSubmitBudget610 budget() { return {100u, 1000u, 32u, 100000ull}; }
};

static NVGa107CrossQueue3dPassDesc610 makePassDesc()
{
    NVGa107CrossQueue3dPassDesc610 d = {};
    d.waitComputeSemVa40 = 0x001b00000008ull; d.waitComputeValue64 = 10ull;
    d.emitTlbInvalidateBeforePass = true;
    d.vsProgramVa40 = 0x001700001000ull; d.vsRegCount = 48u;
    d.psProgramVa40 = 0x001700004000ull; d.psRegCount = 64u;
    d.viewport0 = { 0u, 0u, 1920u, 1080u, NV_C797_F32_ZERO_BITS, NV_C797_F32_ONE_BITS };
    d.mrt0Blend = {
        true, true,
        NV_C797_BLEND_D3D_OP_ADD, NV_C797_BLEND_D3D_FACTOR_SRC_ALPHA, NV_C797_BLEND_D3D_FACTOR_INV_SRC_ALPHA,
        NV_C797_BLEND_D3D_OP_ADD, NV_C797_BLEND_D3D_FACTOR_ONE, NV_C797_BLEND_D3D_FACTOR_INV_SRC_ALPHA
    };
    d.signalPresentSemVa40 = 0x001b00000020ull; d.signalPresentValue64 = 11ull;
    d.nonStallInterruptToken = 0x77u;
    d.yieldTsgAfterRelease = true;
    return d;
}

int main()
{
    HealthRmSim rm;
    auto ws = std::make_unique<NVGa107HealthForensicsWorkspace610>();
    const auto io = rm.io(); const auto timing = rm.timing(); const auto budget = HealthRmSim::budget();
    const NVU32 cap = static_cast<NVU32>(rm.shared.size());

    // 1. Complete 4-stage healthy GA107 sweep returns HEALTHY & all 4 stage bits set!
    NVGa107HealthForensicsReport610 rep = {};
    checkBool("healthy 4-stage GA107 forensics sweep produces NV_HEALTH_VERDICT_HEALTHY",
              nvGa107RunHardwareHealthForensics610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &rep) == NV_GSP_RM610_OK &&
              rep.completedStagesMask == NV_GA107_HEALTH_STAGE_ALL_MASK &&
              rep.verdict == NV_HEALTH_VERDICT_HEALTHY && rep.diagnosticFlags == 0u &&
              rep.smMap.numSm == 20u && rep.residentGrChannelId == 7u &&
              rep.sec2EngineArch == NV_GA107_FLCN_ARCH_RISCV && rep.pciInfo.deviceId == 0x25a2u);

    // 2. High Falcon DMEM pressure (>=85%) classifies as WARN_DEGRADED + WARN_DMEM_PRESSURE!
    rm.dmemFree = 4096u;
    checkBool("high Falcon DMEM pressure classifies as WARN_DEGRADED",
              nvGa107RunHardwareHealthForensics610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &rep) == NV_GSP_RM610_OK &&
              rep.verdict == NV_HEALTH_VERDICT_WARN_DEGRADED && (rep.diagnosticFlags & NV_GA107_HEALTH_WARN_DMEM_PRESSURE) != 0u);
    rm.dmemFree = 49152u;

    // 3. GDDR6 PHY calibration failure classifies as WARN_DEGRADED + WARN_GDDR6_CAL_ERRORS!
    rm.calFail = 1u;
    checkBool("GDDR6 calibration errors classify as WARN_DEGRADED",
              nvGa107RunHardwareHealthForensics610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &rep) == NV_GSP_RM610_OK &&
              rep.verdict == NV_HEALTH_VERDICT_WARN_DEGRADED && (rep.diagnosticFlags & NV_GA107_HEALTH_WARN_GDDR6_CAL_ERRORS) != 0u);
    rm.calFail = 0u;

    // 4. PCIe per-lane error classifies as WARN_DEGRADED + WARN_PEX_LANE_ERRORS!
    rm.laneErr = 3u;
    checkBool("PCIe per-lane errors classify as WARN_DEGRADED",
              nvGa107RunHardwareHealthForensics610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &rep) == NV_GSP_RM610_OK &&
              rep.verdict == NV_HEALTH_VERDICT_WARN_DEGRADED && (rep.diagnosticFlags & NV_GA107_HEALTH_WARN_PEX_LANE_ERRORS) != 0u);
    rm.laneErr = 0u;

    // 5. Low channel headroom (<16 available) classifies as WARN_DEGRADED!
    rm.chInUse = 2040u;
    checkBool("low FIFO channel headroom (<16 available) classifies as WARN_DEGRADED",
              nvGa107RunHardwareHealthForensics610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &rep) == NV_GSP_RM610_OK &&
              rep.verdict == NV_HEALTH_VERDICT_WARN_DEGRADED && (rep.diagnosticFlags & NV_GA107_HEALTH_WARN_LOW_CHANNEL_HEADROOM) != 0u);
    rm.chInUse = 16u;

    // 6. Exhausted GDDR6 row-remapper bank classifies as CRITICAL_HARDWARE_FAULT!
    rm.maxRemapBanks = 1u;
    checkBool("exhausted GDDR6 row-remapper bank classifies as CRITICAL_HARDWARE_FAULT",
              nvGa107RunHardwareHealthForensics610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &rep) == NV_GSP_RM610_OK &&
              rep.verdict == NV_HEALTH_VERDICT_CRITICAL_HARDWARE_FAULT && (rep.diagnosticFlags & NV_GA107_HEALTH_CRIT_BANK_EXHAUSTED) != 0u);
    rm.maxRemapBanks = 0u;

    // 7. Fatal PEX AER error classifies as CRITICAL_HARDWARE_FAULT!
    rm.pexFatal = 1u;
    checkBool("fatal PEX AER error classifies as CRITICAL_HARDWARE_FAULT",
              nvGa107RunHardwareHealthForensics610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &rep) == NV_GSP_RM610_OK &&
              rep.verdict == NV_HEALTH_VERDICT_CRITICAL_HARDWARE_FAULT && (rep.diagnosticFlags & NV_GA107_HEALTH_CRIT_PEX_FATAL_OR_NONFATAL) != 0u);
    rm.pexFatal = 0u;

    // 8. Short BAR0 (<16 MiB) classifies as CRITICAL_HARDWARE_FAULT!
    rm.bar0Bytes = 8ull << 20;
    checkBool("short BAR0 (<16 MiB) classifies as CRITICAL_HARDWARE_FAULT",
              nvGa107RunHardwareHealthForensics610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &rep) == NV_GSP_RM610_OK &&
              rep.verdict == NV_HEALTH_VERDICT_CRITICAL_HARDWARE_FAULT && (rep.diagnosticFlags & NV_GA107_HEALTH_CRIT_SHORT_BAR0) != 0u);
    rm.bar0Bytes = 16ull << 20;

    // 9. Stage 1..4 RPC failure stops immediately & pinpoints failedStageBit!
    rm.failCmd = NV2080_CTRL_CMD_FLCN_GET_DMEM_USAGE_610;
    const bool f1 = nvGa107RunHardwareHealthForensics610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &rep) != NV_GSP_RM610_OK && rep.failedStageBit == NV_GA107_HEALTH_STAGE_GR_FLCN;
    rm.failCmd = NV2080_CTRL_CMD_FB_GET_CBC_BASE_ADDR_610;
    const bool f2 = nvGa107RunHardwareHealthForensics610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &rep) != NV_GSP_RM610_OK && rep.failedStageBit == NV_GA107_HEALTH_STAGE_VRAM_CBC;
    rm.failCmd = NV2080_CTRL_CMD_FIFO_GET_USERD_LOCATION_610;
    const bool f3 = nvGa107RunHardwareHealthForensics610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &rep) != NV_GSP_RM610_OK && rep.failedStageBit == NV_GA107_HEALTH_STAGE_FIFO_USERD;
    rm.failCmd = NV2080_CTRL_CMD_BUS_GET_PEX_LANE_COUNTERS_610;
    const bool f4 = nvGa107RunHardwareHealthForensics610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &rep) != NV_GSP_RM610_OK && rep.failedStageBit == NV_GA107_HEALTH_STAGE_BUS_PCI_PEX;
    rm.failCmd = 0u;
    checkBool("Stage 1..4 failures stop immediately and record exact failedStageBit", f1 && f2 && f3 && f4);

    // 10. Full Cross-Queue Compute->3D->Present packet compiles to exact 96 dwords!
    // Wait(6) + L2Flush(5) + SysMembar(5) + TlbInv(5) + VP(8) + FP(8) + CacheBar(4) + ShCtrl(6) +
    // VP0(5) + BlendOpt(6) + Mrt0(10) + BackStencil(6) + StencilComp(4) + Prim(6) +
    // WFI(2) + Rel64TS(6) + Intr(2) + Yield(2) = 96 dwords!
    auto pd = makePassDesc();
    NVAmpere3dStream610 s3d = {};
    checkBool("full Cross-Queue Compute->3D->Present pass compiles to exact 96 dwords",
              nvGa107CompileCrossQueue3dPass610(&pd, &s3d) == NV_GSP_RM610_OK && s3d.count == 96u);

    // 11. Full 96-dword cross-queue packet submits fenced on GR0 & retires fence 1!
    NVAmpere3dChannelState610 ch3d = {};
    ch3d.tsgAllocated = ch3d.channelAllocated = ch3d.obj3dAllocated = true;
    ch3d.channelBound = ch3d.channelScheduled = ch3d.workSubmitTokenReady = true;
    ch3d.gpFifoEntries = 64u; ch3d.workSubmitToken = 0x801u; ch3d.readiness.submitReady = true;
    NVGspCeSubmitState610 st = {}; nvGspCeSubmitStateInit610(&st, 100000ull);
    CrossQueueGr0HwSim hw; const auto hIo = hw.io(); const auto hTm = hw.timing(); const auto hBd = CrossQueueGr0HwSim::budget();
    NVAmpereComputeDispatchResult610 res = {};
    checkBool("96-dword cross-queue packet executes fenced on GR0 & retires fence 1",
              nvAmpere3dSubmitStreamAndWait610(&ch3d, &st, &hIo, &hTm, &hBd, &s3d,
                                               0x0018000000ull, 0u, 0x0019000000ull, &res) == NV_CE_SUBMIT610_OBSERVED_COMPLETE &&
              res.observedFenceValue == 1ull &&
              hw.lastPush.size() == 96u + NV_C797_STREAM_FENCE_RESERVE_DWORDS);

    // 12. Optional stages omitted cleanly (no upstream wait, no TLB inv, no IRQ, no yield -> 96 - 15 = 81 dwords)!
    pd.waitComputeSemVa40 = 0ull; pd.emitTlbInvalidateBeforePass = false;
    pd.nonStallInterruptToken = 0u; pd.yieldTsgAfterRelease = false;
    checkBool("minimal Cross-Queue 3D pass omits optional stages cleanly (81 dwords)",
              nvGa107CompileCrossQueue3dPass610(&pd, &s3d) == NV_GSP_RM610_OK && s3d.count == 81u);

    // 13. Non-zero waitComputeSemVa40 with waitComputeValue64 == 0 refused!
    pd = makePassDesc(); pd.waitComputeValue64 = 0ull;
    checkBool("waitComputeSemVa40 != 0 with waitComputeValue64 == 0 refused",
              nvGa107CompileCrossQueue3dPass610(&pd, &s3d) == NV_GSP_RM610_ERR_ARGUMENT);

    // 14. signalPresentValue64 == 0 refused!
    pd = makePassDesc(); pd.signalPresentValue64 = 0ull;
    checkBool("signalPresentValue64 == 0 refused cleanly",
              nvGa107CompileCrossQueue3dPass610(&pd, &s3d) == NV_GSP_RM610_ERR_ARGUMENT);

    // 15. Misaligned (<16B) signalPresentSemVa40 refused!
    pd = makePassDesc(); pd.signalPresentSemVa40 = 0x001b00000008ull;
    checkBool("misaligned (<16B) timestamped present semaphore VA refused",
              nvGa107CompileCrossQueue3dPass610(&pd, &s3d) == NV_GSP_RM610_ERR_ARGUMENT);

    // 16. NaN viewport depth rejected cleanly inside cross-queue compiler!
    pd = makePassDesc(); pd.viewport0.maxZBits = 0x7fc00000u;
    checkBool("NaN viewport maxZ rejected inside cross-queue compiler",
              nvGa107CompileCrossQueue3dPass610(&pd, &s3d) == NV_GSP_RM610_ERR_ARGUMENT);

    // 17. Invalid MRT blend factor hole (12) rejected inside cross-queue compiler!
    pd = makePassDesc(); pd.mrt0Blend.colorDstFactor = 12u;
    checkBool("invalid blend factor hole 12 rejected inside cross-queue compiler",
              nvGa107CompileCrossQueue3dPass610(&pd, &s3d) == NV_GSP_RM610_ERR_ARGUMENT);

    // 18. Read-only IO fails closed on Stage 1 of hardware forensics sweep!
    auto roIo = io; roIo.allowWrites = false;
    checkBool("allowWrites=false fails closed immediately at Stage 1",
              nvGa107RunHardwareHealthForensics610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &rep) != NV_GSP_RM610_OK &&
              rep.completedStagesMask == 0u);

    // 19. Null classifier/report/workspace/stream pointers refused cleanly!
    NVU32 df = 0u;
    checkBool("null pointers refused across health sweep & cross-queue compiler",
              nvGa107ClassifyHealthForensics610(nullptr, &df) == NV_HEALTH_VERDICT_FAILED_INCOMPLETE &&
              nvGa107RunHardwareHealthForensics610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, nullptr, &rep) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107RunHardwareHealthForensics610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107CompileCrossQueue3dPass610(nullptr, &s3d) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107CompileCrossQueue3dPass610(&pd, nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 20. Unallocated subdevice refused on hardware forensics sweep!
    auto noSub = rm.core; noSub.subdeviceAllocated = false;
    checkBool("unallocated subdevice refused with ERR_ARGUMENT",
              nvGa107RunHardwareHealthForensics610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &rep) == NV_GSP_RM610_ERR_ARGUMENT);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
