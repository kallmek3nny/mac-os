// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107BusPciPexDiag610.hpp:
//   - BUS_GET_PCI_INFO (0x20801801, 16 B) with NVIDIA vendor 0x10DE enforcement
//   - BUS_GET_PCI_BAR_INFO (0x20801803, 200 B) BAR0(16MiB)/BAR1(256MiB)/BAR3(32MiB)
//   - BUS_GET/CLEAR/FREEZE_PEX_COUNTERS (0x20801813..15) with 31-bit mask bounds
//   - BUS_GET_PEX_LANE_COUNTERS (0x20801816, 18 B) per-lane error aggregation & worst-lane tracking!
#include "NVGa107BusPciPexDiag610.hpp"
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

struct BusPexRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    NVGspRmCoreHandles610 core = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;

    NVU32 pciDevWord = 0x25a210deu; // GA107 RTX 3050 Mobile!
    NVU32 barCount = 3u;
    NVGspWprU64 bar0Size = 16ull << 20;
    NVU32 pexCorr = 4u, pexNonFatal = 0u, pexFatal = 0u, pexReplay = 3u;
    NVU32 lastClearedMask = 0u, lastFrozenMask = 0u, lastFreezeFlag = 99u;
    NVU32 laneStatus = 0u, lane5Errs = 0u, lane7Errs = 0u;

    BusPexRmSim()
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
            put32(r.data() + 12u, 0u);
            unsigned char *p = r.data() + NV_GSP_RM_CONTROL_610_HEADER_BYTES;

            if (cmd == NV2080_CTRL_CMD_BUS_GET_PCI_INFO_610) {
                put32(p + 0u, pciDevWord); put32(p + 4u, 0x10280a5eu);
                put32(p + 8u, 0xa1u); put32(p + 12u, 0x25a2u);
            } else if (cmd == NV2080_CTRL_CMD_BUS_GET_PCI_BAR_INFO_610) {
                put32(p + 0u, barCount);
                if (barCount <= NV_GA107_BUS_PCI_BAR_MAX) {
                    put64(p + 8u + 0u * 24u + 8u, bar0Size); put64(p + 8u + 0u * 24u + 16u, 0x82000000ull);
                    if (barCount >= 2u) { put64(p + 8u + 1u * 24u + 8u, 256ull << 20); put64(p + 8u + 1u * 24u + 16u, 0x6000000000ull); }
                    if (barCount >= 3u) { put64(p + 8u + 2u * 24u + 8u, 32ull << 20); put64(p + 8u + 2u * 24u + 16u, 0x6010000000ull); }
                }
            } else if (cmd == NV2080_CTRL_CMD_BUS_GET_PEX_COUNTERS_610) {
                put32(p + 4u, pexCorr); put16(p + 8u, pexCorr);
                p[10u] = static_cast<unsigned char>(pexNonFatal);
                p[11u] = static_cast<unsigned char>(pexFatal);
                p[12u] = 0u;
                put16(p + 14u + 1u * 2u, pexReplay);
            } else if (cmd == NV2080_CTRL_CMD_BUS_CLEAR_PEX_COUNTERS_610) {
                lastClearedMask = get32(p); pexCorr = 0u; pexReplay = 0u;
            } else if (cmd == NV2080_CTRL_CMD_BUS_FREEZE_PEX_COUNTERS_610) {
                lastFrozenMask = get32(p); lastFreezeFlag = p[4u];
            } else if (cmd == NV2080_CTRL_CMD_BUS_GET_PEX_LANE_COUNTERS_610) {
                put16(p + 0u, laneStatus);
                p[2u + 5u] = static_cast<unsigned char>(lane5Errs);
                p[2u + 7u] = static_cast<unsigned char>(lane7Errs);
            }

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

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<BusPexRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<BusPexRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<BusPexRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

int main()
{
    BusPexRmSim rm;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    const auto io = rm.io(); const auto timing = rm.timing(); const auto budget = BusPexRmSim::budget();
    const NVU32 cap = static_cast<NVU32>(rm.shared.size());

    // 1. BUS_GET_PCI_INFO decodes NVIDIA GA107 (0x10DE / 0x25A2 / rev 0xA1)!
    NVGa107BusPciInfo610 pi = {};
    checkBool("BUS_GET_PCI_INFO decodes vendor=0x10DE, device=0x25A2, rev=0xA1",
              nvGa107BusQueryPciInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &pi) == NV_GSP_RM610_OK &&
              pi.valid && pi.isNvidiaVendor && pi.vendorId == 0x10deu && pi.deviceId == 0x25a2u && pi.pciRevisionId == 0xa1u);

    // 2. Non-NVIDIA vendor or zero device ID fails closed!
    rm.pciDevWord = 0x9a688086u;
    const bool badV = nvGa107BusQueryPciInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &pi) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.pciDevWord = 0x000010deu;
    const bool badD = nvGa107BusQueryPciInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &pi) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.pciDevWord = 0x25a210deu;
    checkBool("non-NVIDIA vendor (0x8086) or zero deviceId fails closed", badV && badD);

    // 3. BUS_GET_PCI_BAR_INFO decodes BAR0 (16 MiB), BAR1 (256 MiB) & BAR3 (32 MiB)!
    NVGa107BusBarMap610 bm = {};
    checkBool("BUS_GET_PCI_BAR_INFO decodes 3 BARs (16M / 256M / 32M) & bar0Valid16MiB",
              nvGa107BusQueryPciBarInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &bm) == NV_GSP_RM610_OK &&
              bm.valid && bm.barCount == 3u && bm.bar0Valid16MiB &&
              bm.bars[0].barSizeBytes == (16ull << 20) && bm.bars[1].barSizeBytes == (256ull << 20) &&
              bm.bars[2].barSizeBytes == (32ull << 20));

    // 4. Short BAR0 (<16 MiB) sets bar0Valid16MiB == false cleanly; barCount 0 or >8 fails closed!
    rm.bar0Size = 8ull << 20;
    const bool shortOk = nvGa107BusQueryPciBarInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &bm) == NV_GSP_RM610_OK && !bm.bar0Valid16MiB;
    rm.bar0Size = 16ull << 20; rm.barCount = 0u;
    const bool zeroB = nvGa107BusQueryPciBarInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &bm) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.barCount = 9u;
    const bool overB = nvGa107BusQueryPciBarInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &bm) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.barCount = 3u;
    checkBool("short BAR0 flags bar0Valid16MiB=false; barCount 0 or >8 fails closed", shortOk && zeroB && overB);

    // 5. BUS_GET_PEX_COUNTERS decodes correctable & per-counter replay count (no fatal errors)!
    NVGa107BusPexErrorSnapshot610 pe = {};
    checkBool("BUS_GET_PEX_COUNTERS decodes totalCorrectable=4, replay=3 & no fatal errors",
              nvGa107BusQueryPexCounters610(&rm.sess, &rm.core, NV_GA107_PEX_MASK_CORE_ERRORS, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &pe) == NV_GSP_RM610_OK &&
              pe.valid && pe.totalCorrectableErrors == 4u && pe.counters[1] == 3u && !pe.linkHasFatalOrNonFatalErrors);

    // 6. Non-zero non-fatal or fatal PEX errors flag linkHasFatalOrNonFatalErrors == true!
    rm.pexNonFatal = 1u;
    const bool nfFlag = nvGa107BusQueryPexCounters610(&rm.sess, &rm.core, NV_GA107_PEX_MASK_CORE_ERRORS, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &pe) == NV_GSP_RM610_OK && pe.linkHasFatalOrNonFatalErrors;
    rm.pexNonFatal = 0u; rm.pexFatal = 2u;
    const bool fFlag = nvGa107BusQueryPexCounters610(&rm.sess, &rm.core, NV_GA107_PEX_MASK_CORE_ERRORS, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &pe) == NV_GSP_RM610_OK && pe.linkHasFatalOrNonFatalErrors;
    rm.pexFatal = 0u;
    checkBool("non-fatal or fatal PEX errors raise linkHasFatalOrNonFatalErrors", nfFlag && fFlag);

    // 7. BUS_CLEAR_PEX_COUNTERS clears replay & correctable counters cleanly!
    checkBool("BUS_CLEAR_PEX_COUNTERS resets counters back to 0",
              nvGa107BusClearPexCounters610(&rm.sess, &rm.core, NV_GA107_PEX_MASK_CORE_ERRORS, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastClearedMask == NV_GA107_PEX_MASK_CORE_ERRORS &&
              nvGa107BusQueryPexCounters610(&rm.sess, &rm.core, NV_GA107_PEX_MASK_CORE_ERRORS, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &pe) == NV_GSP_RM610_OK &&
              pe.totalCorrectableErrors == 0u && pe.counters[1] == 0u);

    // 8. BUS_FREEZE_PEX_COUNTERS freezes (1) & unfreezes (0) cleanly!
    checkBool("BUS_FREEZE_PEX_COUNTERS freezes & unfreezes cleanly",
              nvGa107BusFreezePexCounters610(&rm.sess, &rm.core, NV_GA107_PEX_MASK_CORE_ERRORS, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastFreezeFlag == 1u &&
              nvGa107BusFreezePexCounters610(&rm.sess, &rm.core, NV_GA107_PEX_MASK_CORE_ERRORS, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastFreezeFlag == 0u);

    // 9. Zero or bit-31 PEX counterMask refused across get/clear/freeze!
    checkBool("zero or bit-31 PEX counterMask refused cleanly",
              nvGa107BusQueryPexCounters610(&rm.sess, &rm.core, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &pe) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107BusQueryPexCounters610(&rm.sess, &rm.core, 0x80000000u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &pe) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107BusClearPexCounters610(&rm.sess, &rm.core, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107BusFreezePexCounters610(&rm.sess, &rm.core, 0x80000000u, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 10. Healthy per-lane PEX counters report 0 total errors & healthy == true!
    NVGa107BusPexLaneSnapshot610 pl = {};
    checkBool("healthy per-lane PEX counters report totalLaneErrors==0 & healthy==true",
              nvGa107BusQueryPexLaneCounters610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &pl) == NV_GSP_RM610_OK &&
              pl.valid && pl.healthy && pl.totalLaneErrors == 0u);

    // 11. Degraded lanes (lane 5 = 2 errs, lane 7 = 9 errs, status=0x1) aggregate 11 errs & identify worstLane=7!
    rm.laneStatus = 0x01u; rm.lane5Errs = 2u; rm.lane7Errs = 9u;
    checkBool("degraded lanes aggregate 11 errors & identify worstLaneIndex == 7",
              nvGa107BusQueryPexLaneCounters610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &pl) == NV_GSP_RM610_OK &&
              !pl.healthy && pl.laneErrorStatus == 1u && pl.totalLaneErrors == 11u &&
              pl.laneErrorCounts[5] == 2u && pl.laneErrorCounts[7] == 9u && pl.worstLaneIndex == 7u);
    rm.laneStatus = 0u; rm.lane5Errs = 0u; rm.lane7Errs = 0u;

    // 12. Read-only IO refused across all 6 BUS RPCs!
    auto roIo = io; roIo.allowWrites = false;
    checkBool("allowWrites=false refused across all 6 BUS/PEX RPCs",
              nvGa107BusQueryPciInfo610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &pi) != NV_GSP_RM610_OK &&
              nvGa107BusQueryPciBarInfo610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &bm) != NV_GSP_RM610_OK &&
              nvGa107BusQueryPexCounters610(&rm.sess, &rm.core, 1u, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &pe) != NV_GSP_RM610_OK &&
              nvGa107BusClearPexCounters610(&rm.sess, &rm.core, 1u, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get()) != NV_GSP_RM610_OK &&
              nvGa107BusFreezePexCounters610(&rm.sess, &rm.core, 1u, true, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get()) != NV_GSP_RM610_OK &&
              nvGa107BusQueryPexLaneCounters610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &pl) != NV_GSP_RM610_OK);

    // 13. Unallocated subdevice refused across all 6 BUS RPCs!
    auto noSub = rm.core; noSub.subdeviceAllocated = false;
    checkBool("unallocated subdevice refused across all 6 BUS/PEX RPCs",
              nvGa107BusQueryPciInfo610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &pi) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107BusQueryPciBarInfo610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &bm) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107BusQueryPexCounters610(&rm.sess, &noSub, 1u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &pe) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107BusClearPexCounters610(&rm.sess, &noSub, 1u, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107BusFreezePexCounters610(&rm.sess, &noSub, 1u, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107BusQueryPexLaneCounters610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &pl) == NV_GSP_RM610_ERR_ARGUMENT);

    // 14. Null output pointers refused cleanly!
    checkBool("null output pointers refused cleanly",
              nvGa107BusQueryPciInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107BusQueryPciBarInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107BusQueryPexCounters610(&rm.sess, &rm.core, 1u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107BusQueryPexLaneCounters610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 15. Null session or workspace refused cleanly!
    checkBool("null session or workspace refused cleanly",
              nvGa107BusQueryPciInfo610(nullptr, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &pi) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107BusQueryPexLaneCounters610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, nullptr, &pl) == NV_GSP_RM610_ERR_ARGUMENT);

    // 16. Non-zero laneErrorStatus with 0 counter counts still flags healthy == false!
    rm.laneStatus = 0x10u;
    checkBool("non-zero laneErrorStatus with 0 counter values flags healthy == false",
              nvGa107BusQueryPexLaneCounters610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &pl) == NV_GSP_RM610_OK &&
              !pl.healthy && pl.laneErrorStatus == 0x10u);
    rm.laneStatus = 0u;

    // 17. Full 31-bit PEX counterMask (0x7fffffff) accepted cleanly!
    checkBool("full 31-bit PEX counterMask (0x7fffffff) accepted cleanly",
              nvGa107BusQueryPexCounters610(&rm.sess, &rm.core, NV_GA107_PEX_MASK_VALID_31BITS, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &pe) == NV_GSP_RM610_OK);

    // 18. Subsystem ID & extDeviceId preserved accurately!
    checkBool("PCI subsystemId (0x10280a5e) & extDeviceId (0x25a2) preserved",
              nvGa107BusQueryPciInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &pi) == NV_GSP_RM610_OK &&
              pi.pciSubSystemId == 0x10280a5eu && pi.pciExtDeviceId == 0x25a2u);

    // 19. 16-bit & 64-bit LE helpers accurate!
    const unsigned char b8[8] = { 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88 };
    checkBool("nvGa107BpGet16 & nvGa107BpGet64 decode accurately",
              nvGa107BpGet16(b8) == 0x2211u && nvGa107BpGet64(b8) == 0x8877665544332211ull);

    // 20. Verified ctrl2080bus.h LP64 wire sizes (16/200/76/4/8/18 B) & command IDs pinned!
    checkBool("verified ctrl2080bus.h LP64 wire sizes & command IDs pinned",
              NV_GA107_BUS_PCI_INFO_PARAMS_BYTES == 16u &&
              NV_GA107_BUS_PCI_BAR_INFO_PARAMS_BYTES == 200u &&
              NV_GA107_BUS_PEX_COUNTERS_PARAMS_BYTES == 76u &&
              NV_GA107_BUS_CLEAR_PEX_PARAMS_BYTES == 4u &&
              NV_GA107_BUS_FREEZE_PEX_PARAMS_BYTES == 8u &&
              NV_GA107_BUS_PEX_LANE_PARAMS_BYTES == 18u &&
              NV2080_CTRL_CMD_BUS_GET_PCI_BAR_INFO_610 == 0x20801803u &&
              NV2080_CTRL_CMD_BUS_GET_PEX_LANE_COUNTERS_610 == 0x20801816u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
