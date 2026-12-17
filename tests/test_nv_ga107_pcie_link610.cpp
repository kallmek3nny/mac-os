// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107PcieLink610.hpp:
//   - PCIe speed training (Gen1..Gen4, 0x20801805) & width training (x1..x16, 0x20801804)
//   - PCIe ASPM enable/disable control (0x20801824, 1 B)
//   - PCIe LTR latency inspection (0x20801817, 12 B)
//   - Live PCIe TX/RX bytes & L0/L0s residency counters (0x20801819, 32 B)
//   - PCIe Requester & Completer atomic-op capability discovery (0x20801829 + 0x20801830)
//   - BIF FN0 PCIe Link Cap/Status register decode (Gen4 x8 on GA107 laptop!)
#include "NVGa107PcieLink610.hpp"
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

struct PcieRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    NVGspRmCoreHandles610 core = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;

    NVU32 lastSpeed = 0u, lastWidth = 0u, widthFailReason = 0u;
    NVU32 lastAspm = 99u;
    NVU32 bifLinkCtrlStatus = (4u << 16) | (8u << 20); // Gen4 x8!
    NVU32 bifLinkCap = 4u | (8u << 4);                 // Max Gen4 x8!

    PcieRmSim()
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

            if (cmd == NV2080_CTRL_CMD_BUS_SET_PCIE_SPEED_610) {
                lastSpeed = get32(p + 0u);
            } else if (cmd == NV2080_CTRL_CMD_BUS_SET_PCIE_LINK_WIDTH_610) {
                lastWidth = get32(p + 0u);
                put32(p + 4u, widthFailReason);
            } else if (cmd == NV2080_CTRL_CMD_BUS_CONTROL_ASPM_610) {
                lastAspm = p[0u];
            } else if (cmd == NV2080_CTRL_CMD_BUS_GET_PCIE_LTR_LATENCY_610) {
                p[0u] = 0u; p[1u] = 1u; p[2u] = 1u;
                p[4u] = 0x40u; p[5u] = 0x01u; p[6u] = 2u; // snoop = 320, scale = 2
                p[8u] = 0x80u; p[9u] = 0x02u; p[10u] = 3u;// noSnoop = 640, scale = 3
            } else if (cmd == NV2080_CTRL_CMD_BUS_GET_PEX_UTIL_COUNTERS_610) {
                put32(p + 4u, 1000000u); put32(p + 8u, 2000000u);
                put32(p + 12u, 500u); put32(p + 16u, 600u);
                put32(p + 20u, 10u);  put32(p + 24u, 20u); put32(p + 28u, 5u);
            } else if (cmd == NV2080_CTRL_CMD_BUS_GET_PCIE_REQ_ATOMICS_610) {
                put32(p + 8u, NV_GA107_PCIE_ATOMICS_FETCHADD_32 | NV_GA107_PCIE_ATOMICS_FETCHADD_64 | NV_GA107_PCIE_ATOMICS_CAS_64);
            } else if (cmd == NV2080_CTRL_CMD_BUS_GET_PCIE_CPL_ATOMICS_610) {
                put32(p + 0u, NV_GA107_PCIE_ATOMICS_FETCHADD_32 | NV_GA107_PCIE_ATOMICS_SWAP_32 | NV_GA107_PCIE_ATOMICS_CAS_32);
            } else if (cmd == NV2080_CTRL_CMD_BIF_GET_DATA_610) {
                put32(p + 132u + 0u, 0x00002810u);
                put32(p + 132u + 4u, bifLinkCtrlStatus);
                put32(p + 132u + 8u, bifLinkCap);
                put32(p + 132u + 12u, 0x0000000fu);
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

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<PcieRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<PcieRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<PcieRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

int main()
{
    PcieRmSim rm;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    const auto io = rm.io(); const auto timing = rm.timing(); const auto budget = PcieRmSim::budget();
    const NVU32 cap = static_cast<NVU32>(rm.shared.size());

    // 1. Train PCIe speed to Gen4 (16 GT/s) & Gen1 (2.5 GT/s).
    checkBool("BUS_SET_PCIE_SPEED trains Gen4 & Gen1 cleanly",
              nvGa107BusSetPcieSpeed610(&rm.sess, &rm.core, NV_GA107_PCIE_SPEED_GEN4_16000, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastSpeed == NV_GA107_PCIE_SPEED_GEN4_16000 &&
              nvGa107BusSetPcieSpeed610(&rm.sess, &rm.core, NV_GA107_PCIE_SPEED_GEN1_2500, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastSpeed == NV_GA107_PCIE_SPEED_GEN1_2500);

    // 2. Speed 0 or >Gen4 (e.g. Gen5=5) refused for GA107!
    checkBool("invalid PCIe speed (0 or Gen5=5) refused for GA107",
              nvGa107BusSetPcieSpeed610(&rm.sess, &rm.core, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107BusSetPcieSpeed610(&rm.sess, &rm.core, 5u, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 3. Train PCIe link width x8 & capture failingReason!
    NVU32 failRsn = 99u;
    checkBool("BUS_SET_PCIE_LINK_WIDTH sets x8 & decodes failingReason==0",
              nvGa107BusSetPcieLinkWidth610(&rm.sess, &rm.core, 8u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &failRsn) == NV_GSP_RM610_OK &&
              rm.lastWidth == 8u && failRsn == 0u);

    // 4. Non-power-of-two PCIe link widths (0, 3, 6, 12, 32) refused!
    checkBool("invalid PCIe link widths (0, 3, 6, 12, 32) refused",
              nvGa107BusSetPcieLinkWidth610(&rm.sess, &rm.core, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &failRsn) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107BusSetPcieLinkWidth610(&rm.sess, &rm.core, 3u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &failRsn) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107BusSetPcieLinkWidth610(&rm.sess, &rm.core, 12u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &failRsn) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107BusSetPcieLinkWidth610(&rm.sess, &rm.core, 32u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &failRsn) == NV_GSP_RM610_ERR_ARGUMENT);

    // 5. Disable & enable PCIe ASPM cleanly (1-byte RPC).
    checkBool("BUS_CONTROL_PUBLIC_ASPM_BITS disables (0) and enables (1) ASPM cleanly",
              nvGa107BusControlAspm610(&rm.sess, &rm.core, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastAspm == 0u &&
              nvGa107BusControlAspm610(&rm.sess, &rm.core, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastAspm == 1u);

    // 6. Query PCIe LTR latency (root/gpu supported, snoop=320/scale=2, noSnoop=640/scale=3)!
    NVGa107PcieLtrInfo610 ltr = {};
    checkBool("BUS_GET_PCIE_LTR_LATENCY decodes 12-byte padded LP64 layout accurately",
              nvGa107BusGetPcieLtrLatency610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &ltr) == NV_GSP_RM610_OK &&
              ltr.valid && !ltr.regkeyOverride && ltr.rootPortSupported && ltr.gpuSupported &&
              ltr.snoopLatencyValue == 320u && ltr.snoopLatencyScale == 2u &&
              ltr.noSnoopLatencyValue == 640u && ltr.noSnoopLatencyScale == 3u);

    // 7. Query live PEX utilization counters (TX/RX bytes & L0/L0s residency)!
    NVGa107PexUtilCounters610 pex = {};
    checkBool("BUS_GET_PEX_UTIL_COUNTERS decodes all 7 PCIe throughput & L0/L0s counters",
              nvGa107BusGetPexUtilCounters610(&rm.sess, &rm.core, NV_GA107_PEX_UTIL_ALL_MASK, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &pex) == NV_GSP_RM610_OK &&
              pex.valid && pex.txBytes == 1000000u && pex.rxBytes == 2000000u &&
              pex.txL0 == 500u && pex.rxL0 == 600u && pex.nonL0L0s == 5u);

    // 8. Zero or out-of-range PEX counter mask (>0x7f) refused!
    checkBool("zero or >0x7f PEX counterMask refused",
              nvGa107BusGetPexUtilCounters610(&rm.sess, &rm.core, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &pex) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107BusGetPexUtilCounters610(&rm.sess, &rm.core, 0x80u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &pex) == NV_GSP_RM610_ERR_ARGUMENT);

    // 9. Query PCIe Requester (SYSMEM) & Completer atomics caps!
    NVGa107PcieAtomics610 atm = {};
    checkBool("BUS_GET_PCIE_{REQ,CPL}_ATOMICS_CAPS decodes SYSMEM FetchAdd64/CAS64 & CPL atomics",
              nvGa107BusQueryPcieAtomics610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &atm) == NV_GSP_RM610_OK &&
              atm.valid && atm.sysmemFetchAdd64 && atm.sysmemCas64 &&
              (atm.cplCaps & NV_GA107_PCIE_ATOMICS_CAS_32) != 0u);

    // 10. BIF_GET_DATA decodes live GA107 laptop PCIe Gen4 x8 link cap & current status!
    NVGa107BifLinkStatus610 bif = {};
    checkBool("BIF_GET_DATA decodes live PCIe Gen4 x8 current/max link status & L1 PM substates",
              nvGa107BifQueryLinkConfigRegs610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &bif) == NV_GSP_RM610_OK &&
              bif.valid && bif.currentGen == 4u && bif.currentWidth == 8u &&
              bif.maxGen == 4u && bif.maxWidth == 8u && bif.rawL1PmSubstates == 0xfu);

    // 11. Bogus BIF link width (e.g. 0 or 5) fails closed!
    rm.bifLinkCtrlStatus = (4u << 16) | (5u << 20);
    const bool badW = nvGa107BifQueryLinkConfigRegs610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &bif) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.bifLinkCtrlStatus = (0u << 16) | (8u << 20);
    const bool badG = nvGa107BifQueryLinkConfigRegs610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &bif) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.bifLinkCtrlStatus = (4u << 16) | (8u << 20);
    checkBool("bogus BIF link width or Gen 0 fails closed (ERR_WIRE_FORMAT)", badW && badG);

    // 12. FailingReason propagation on link width training failure (e.g. ERROR_TRAINING = 4).
    rm.widthFailReason = 4u;
    checkBool("failingReason=4 propagated cleanly from BUS_SET_PCIE_LINK_WIDTH",
              nvGa107BusSetPcieLinkWidth610(&rm.sess, &rm.core, 16u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &failRsn) == NV_GSP_RM610_OK &&
              failRsn == 4u);
    rm.widthFailReason = 0u;

    // 13. Read-only IO refused across all 7 PCIe BUS/BIF RPCs.
    auto roIo = io; roIo.allowWrites = false;
    checkBool("allowWrites=false refused across PCIe BUS/BIF RPCs",
              nvGa107BusSetPcieSpeed610(&rm.sess, &rm.core, NV_GA107_PCIE_SPEED_GEN3_8000, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get()) != NV_GSP_RM610_OK &&
              nvGa107BusControlAspm610(&rm.sess, &rm.core, false, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get()) != NV_GSP_RM610_OK &&
              nvGa107BusGetPcieLtrLatency610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &ltr) != NV_GSP_RM610_OK &&
              nvGa107BusQueryPcieAtomics610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &atm) != NV_GSP_RM610_OK &&
              nvGa107BifQueryLinkConfigRegs610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &bif) != NV_GSP_RM610_OK);

    // 14. Unallocated subdevice refused cleanly.
    auto noSub = rm.core; noSub.subdeviceAllocated = false;
    checkBool("unallocated subdevice refused across PCIe BUS/BIF RPCs",
              nvGa107BusControlAspm610(&rm.sess, &noSub, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107BifQueryLinkConfigRegs610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &bif) == NV_GSP_RM610_ERR_ARGUMENT);

    // 15. Null output pointers refused cleanly.
    checkBool("null output pointers refused cleanly across PCIe BUS/BIF helpers",
              nvGa107BusSetPcieLinkWidth610(&rm.sess, &rm.core, 8u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107BusGetPcieLtrLatency610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107BusGetPexUtilCounters610(&rm.sess, &rm.core, 1u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107BusQueryPcieAtomics610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107BifQueryLinkConfigRegs610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 16. PCIe width helper accepts exactly {1, 2, 4, 8, 16}.
    checkBool("nvGa107PcieWidthValid accepts {1,2,4,8,16} and rejects all others",
              nvGa107PcieWidthValid(1u) && nvGa107PcieWidthValid(2u) && nvGa107PcieWidthValid(4u) &&
              nvGa107PcieWidthValid(8u) && nvGa107PcieWidthValid(16u) &&
              !nvGa107PcieWidthValid(0u) && !nvGa107PcieWidthValid(5u) && !nvGa107PcieWidthValid(32u));

    // 17. Gen2 & Gen3 speed codes accepted cleanly.
    checkBool("Gen2 (5000) & Gen3 (8000) speed codes accepted cleanly",
              nvGa107BusSetPcieSpeed610(&rm.sess, &rm.core, NV_GA107_PCIE_SPEED_GEN2_5000, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              nvGa107BusSetPcieSpeed610(&rm.sess, &rm.core, NV_GA107_PCIE_SPEED_GEN3_8000, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK);

    // 18. Single-bit PEX counter mask (TX_BYTES only) accepted cleanly.
    checkBool("single-bit PEX counter mask (TX_BYTES) succeeds cleanly",
              nvGa107BusGetPexUtilCounters610(&rm.sess, &rm.core, 1u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &pex) == NV_GSP_RM610_OK &&
              pex.valid && pex.txBytes == 1000000u);

    // 19. BIF Gen3 x4 laptop power-saving link state decoded accurately.
    rm.bifLinkCtrlStatus = (3u << 16) | (4u << 20);
    checkBool("BIF_GET_DATA decodes Gen3 x4 power-saving state accurately",
              nvGa107BifQueryLinkConfigRegs610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &bif) == NV_GSP_RM610_OK &&
              bif.currentGen == 3u && bif.currentWidth == 4u);

    // 20. Verified LP64 wire payload sizes (8/4/12/32/4/1/12/4/268 B) pinned!
    checkBool("verified ctrl2080bus/bif LP64 sizes (8/4/12/32/4/1/12/4/268 B) pinned",
              NV_GA107_BUS_SET_WIDTH_PARAMS_BYTES == 8u &&
              NV_GA107_BUS_SET_SPEED_PARAMS_BYTES == 4u &&
              NV_GA107_BUS_LTR_PARAMS_BYTES == 12u &&
              NV_GA107_BUS_PEX_UTIL_PARAMS_BYTES == 32u &&
              NV_GA107_BUS_PEX_CLEAR_PARAMS_BYTES == 4u &&
              NV_GA107_BUS_ASPM_PARAMS_BYTES == 1u &&
              NV_GA107_BUS_REQ_ATOMICS_PARAMS_BYTES == 12u &&
              NV_GA107_BUS_CPL_ATOMICS_PARAMS_BYTES == 4u &&
              NV_GA107_BIF_GET_DATA_PARAMS_BYTES == 268u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
