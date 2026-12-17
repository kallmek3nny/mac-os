// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107BusClock610.hpp:
//   - NV2080_CTRL_CMD_BUS_GET_PCI_INFO (0x20801801, 16 B) vendor/device decode & non-NVIDIA refusal
//   - NV2080_CTRL_CMD_BUS_GET_PCI_BAR_INFO (0x20801803, 200 B) BAR0/BAR1/ReBAR detection & <16 MiB BAR0 refusal
//   - NV2080_CTRL_CMD_BUS_GET_INFO_V2 (0x20801823, 420 B) PCIe Gen4 x8 link caps & current link speed/width decode
//   - NV2080_CTRL_CLK_PMUMON_CLK_DOMAINS_GET_SAMPLES (6024 B) live GPC/GDDR6 clock parser & INVALID skip/refusal.
#include "NVGa107BusClock610.hpp"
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
static void put64(unsigned char *p, NVGspWprU64 v)
{
    put32(p, static_cast<NVU32>(v & 0xffffffffull));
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

struct BusRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    NVGspRmCoreHandles610 core = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;

    NVU32 pciDeviceId = 0x25a210deu; // RTX 3050 Mobile GA107
    NVU32 barCount = 3u;
    NVGspWprU64 bar0Size = 16ull * 1024ull * 1024ull;
    NVGspWprU64 bar1Size = 4096ull * 1024ull * 1024ull; // 4 GiB Resizable BAR!
    NVU32 busInfoCount = 5u;

    BusRmSim()
    {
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
        nvGspRpc610InitFromCompletion(&layout, &comp, &sess);
        put32(shared.data() + layout.commandQueueOffset + 16u, sess.txWritePtr);
        put32(shared.data() + layout.commandQueueOffset + NV_GSP_MSGQ_RX_HEADER_OFFSET, sess.rxReadPtr);
        put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
        put32(shared.data() + layout.statusQueueOffset + sess.rxHeaderOffset, gspTxReadPtr);

        core.hClient = 0xc1d00001u; core.hDevice = 0xc1d00002u; core.hSubdevice = 0xc1d00003u;
        core.rootAllocated = core.deviceAllocated = core.subdeviceAllocated = true;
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
            if (fn != NV_GSP_RPC610_FN_GSP_RM_CONTROL) continue;
            std::vector<unsigned char> r(linear.data() + 48u, linear.data() + 16u + rpcBytes);
            const NVU32 cmd = get32(r.data() + 8u);
            put32(r.data() + 12u, 0u);
            unsigned char *p = r.data() + NV_GSP_RM_CONTROL_610_HEADER_BYTES;
            if (cmd == NV2080_CTRL_CMD_BUS_GET_PCI_INFO_610) {
                put32(p + 0u, pciDeviceId);
                put32(p + 4u, 0x15141462u); // MSI subsystem
                put32(p + 8u, 0x000000a1u);
                put32(p + 12u, 0x000025a2u);
            } else if (cmd == NV2080_CTRL_CMD_BUS_GET_PCI_BAR_INFO_610) {
                put32(p + 0u, barCount);
                // BAR0
                put32(p + 8u + 0u, 0x1u);
                put32(p + 8u + 4u, static_cast<NVU32>(bar0Size / (1024ull * 1024ull)));
                put64(p + 8u + 8u, bar0Size);
                put64(p + 8u + 16u, 0x00000000a3000000ull);
                // BAR1
                put32(p + 32u + 0u, 0x2u);
                put32(p + 32u + 4u, static_cast<NVU32>(bar1Size / (1024ull * 1024ull)));
                put64(p + 32u + 8u, bar1Size);
                put64(p + 32u + 16u, 0x0000006000000000ull);
                // BAR2
                put32(p + 56u + 0u, 0x2u);
                put32(p + 56u + 4u, 32u);
                put64(p + 56u + 8u, 32ull * 1024ull * 1024ull);
                put64(p + 56u + 16u, 0x0000006100000000ull);
            } else if (cmd == NV2080_CTRL_CMD_BUS_GET_INFO_V2_610) {
                put32(p + 0u, busInfoCount);
                for (NVU32 i = 0u; i < 5u; ++i) {
                    const NVU32 idx = get32(p + 4u + i * 8u);
                    NVU32 val = 0u;
                    if (idx == NV_GA107_BUS_INFO_IDX_TYPE) val = 2u; // PCIe
                    else if (idx == NV_GA107_BUS_INFO_IDX_CAPS) val = 0x01u;
                    else if (idx == NV_GA107_BUS_INFO_IDX_PCIE_GPU_LINK_CAPS) val = (4u) | (8u << 4); // Gen4 x8
                    else if (idx == NV_GA107_BUS_INFO_IDX_PCIE_GPU_LINK_CTRL_STATUS) val = ((3u) | (8u << 4)) << 16; // Gen3 x8 active
                    else if (idx == NV_GA107_BUS_INFO_IDX_COHERENT_DMA_FLAGS) val = 0x03u;
                    put32(p + 8u + i * 8u, val);
                }
            }
            enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
        }
    }

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<BusRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<BusRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<BusRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

int main()
{
    BusRmSim rm;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    const auto io = rm.io();
    const auto timing = rm.timing();
    const auto budget = BusRmSim::budget();

    // 1. PCI info decode (GA107 RTX 3050 Mobile 0x10DE:0x25A2).
    NVGa107BusPciInfo610 pci = {};
    checkBool("BUS_GET_PCI_INFO decodes GA107 vendor=0x10DE device=0x25A2 rev=0xA1",
              nvGa107QueryBusPciInfo610(&rm.sess, &rm.core, &io, &timing, &budget,
                                        rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                        ws.get(), &pci) == NV_GSP_RM610_OK &&
              pci.valid && pci.vendorId == 0x10deu && pci.deviceId == 0x25a2u &&
              pci.pciRevisionId == 0xa1u);

    // 2. Non-NVIDIA vendor rejected fail-closed.
    rm.pciDeviceId = 0x9a688086u;
    checkBool("non-NVIDIA vendor in BUS_GET_PCI_INFO fails closed (ERR_WIRE_FORMAT)",
              nvGa107QueryBusPciInfo610(&rm.sess, &rm.core, &io, &timing, &budget,
                                        rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                        ws.get(), &pci) == NV_GSP_RM610_ERR_WIRE_FORMAT && !pci.valid);
    rm.pciDeviceId = 0x25a210deu;

    // 3. Zero deviceId rejected fail-closed.
    rm.pciDeviceId = 0x000010deu;
    checkBool("zero deviceId in BUS_GET_PCI_INFO fails closed",
              nvGa107QueryBusPciInfo610(&rm.sess, &rm.core, &io, &timing, &budget,
                                        rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                        ws.get(), &pci) == NV_GSP_RM610_ERR_WIRE_FORMAT);
    rm.pciDeviceId = 0x25a210deu;

    // 4. BAR info with 4 GiB Resizable BAR1!
    NVGa107BusBarTopology610 bar = {};
    checkBool("BUS_GET_PCI_BAR_INFO decodes 16 MiB BAR0, 4 GiB ReBAR BAR1, & 32 MiB BAR2",
              nvGa107QueryBusBarInfo610(&rm.sess, &rm.core, &io, &timing, &budget,
                                        rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                        ws.get(), &bar) == NV_GSP_RM610_OK &&
              bar.valid && bar.barCount == 3u &&
              bar.bar0SizeBytes == 16ull * 1024ull * 1024ull &&
              bar.bar1SizeBytes == 4096ull * 1024ull * 1024ull && bar.resizableBar1);

    // 5. Classic 256 MiB BAR1 sets resizableBar1 = false.
    rm.bar1Size = 256ull * 1024ull * 1024ull;
    checkBool("classic 256 MiB BAR1 sets resizableBar1=false",
              nvGa107QueryBusBarInfo610(&rm.sess, &rm.core, &io, &timing, &budget,
                                        rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                        ws.get(), &bar) == NV_GSP_RM610_OK &&
              bar.valid && !bar.resizableBar1);

    // 6. Undersized BAR0 (<16 MiB) fails closed!
    rm.bar0Size = 8ull * 1024ull * 1024ull;
    checkBool("BAR0 smaller than 16 MiB fails closed (ERR_WIRE_FORMAT)",
              nvGa107QueryBusBarInfo610(&rm.sess, &rm.core, &io, &timing, &budget,
                                        rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                        ws.get(), &bar) == NV_GSP_RM610_ERR_WIRE_FORMAT && !bar.valid);
    rm.bar0Size = 16ull * 1024ull * 1024ull;

    // 7. Invalid barCount (0 or >8) rejected.
    rm.barCount = 0u;
    const bool zeroBars = nvGa107QueryBusBarInfo610(&rm.sess, &rm.core, &io, &timing, &budget,
                                                    rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                                    ws.get(), &bar) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.barCount = 9u;
    const bool nineBars = nvGa107QueryBusBarInfo610(&rm.sess, &rm.core, &io, &timing, &budget,
                                                    rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                                    ws.get(), &bar) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    checkBool("zero or >8 BAR count fails closed", zeroBars && nineBars);
    rm.barCount = 3u;

    // 8. PCIe link speed/width decode via BUS_GET_INFO_V2 (Gen4 x8 max, Gen3 x8 live).
    NVGa107PcieLinkInfo610 pcie = {};
    checkBool("BUS_GET_INFO_V2 decodes PCIe Gen4 x8 max and Gen3 x8 live link",
              nvGa107QueryPcieLinkInfo610(&rm.sess, &rm.core, &io, &timing, &budget,
                                          rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                          ws.get(), &pcie) == NV_GSP_RM610_OK &&
              pcie.valid && pcie.busType == 2u &&
              pcie.maxLinkSpeedGen == 4u && pcie.maxLinkWidthLanes == 8u &&
              pcie.curLinkSpeedGen == 3u && pcie.curLinkWidthLanes == 8u &&
              pcie.coherentDmaFlags == 0x03u);

    // 9. Corrupted busInfoCount (<5 or >52) rejected.
    rm.busInfoCount = 2u;
    const bool lowCnt = nvGa107QueryPcieLinkInfo610(&rm.sess, &rm.core, &io, &timing, &budget,
                                                    rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                                    ws.get(), &pcie) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.busInfoCount = 99u;
    const bool highCnt = nvGa107QueryPcieLinkInfo610(&rm.sess, &rm.core, &io, &timing, &budget,
                                                     rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                                     ws.get(), &pcie) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    checkBool("truncated (<5) or overflowing (>52) BUS_GET_INFO_V2 count fails closed", lowCnt && highCnt);
    rm.busInfoCount = 5u;

    // 10. PMUMON live clock sample parser picks latest valid sample, skipping trailing INVALID!
    std::vector<unsigned char> clkRaw(NV_GA107_CLK_PMUMON_PARAMS_BYTES, 0u);
    put32(clkRaw.data() + 12u, 3u); // numSamples = 3
    // Sample 0: valid 1500 MHz GPC / 6000 MHz DRAM
    put64(clkRaw.data() + 24u + 0u * 24u + 0u, 1000000ull);
    put32(clkRaw.data() + 24u + 0u * 24u + 8u, 1500000u);
    put32(clkRaw.data() + 24u + 0u * 24u + 12u, 6000000u);
    // Sample 1: valid 1740 MHz GPC / 6001 MHz DRAM / 1725 MHz active
    put64(clkRaw.data() + 24u + 1u * 24u + 0u, 2000000ull);
    put32(clkRaw.data() + 24u + 1u * 24u + 8u, 1740000u);
    put32(clkRaw.data() + 24u + 1u * 24u + 12u, 6001000u);
    put32(clkRaw.data() + 24u + 1u * 24u + 16u, 1200000u);
    put32(clkRaw.data() + 24u + 1u * 24u + 20u, 1725000u);
    // Sample 2: INVALID sentinel (0xFFFFFFFF)
    put32(clkRaw.data() + 24u + 2u * 24u + 8u, NV_GA107_CLK_PMUMON_INVALID);
    put32(clkRaw.data() + 24u + 2u * 24u + 12u, NV_GA107_CLK_PMUMON_INVALID);

    NVGa107ClkSample610 clk = {};
    checkBool("PMUMON clock parser skips trailing INVALID sample & extracts latest 1740 MHz GPC / 6001 MHz DRAM",
              nvGa107ParseClkPmumonSamples610(clkRaw.data(), static_cast<NVU32>(clkRaw.size()), &clk) == NV_GSP_RM610_OK &&
              clk.valid && clk.timestamp == 2000000ull &&
              clk.gpcClkFreqKHz == 1740000u && clk.dramClkFreqKHz == 6001000u &&
              clk.nvdClkFreqKHz == 1200000u && clk.activeGpcClkFreqKHz == 1725000u &&
              clk.numSamplesObserved == 3u);

    // 11. Short buffer rejected by PMUMON parser.
    checkBool("short PMUMON buffer (<6024 B) returns ERR_SIZE",
              nvGa107ParseClkPmumonSamples610(clkRaw.data(), 100u, &clk) == NV_GSP_RM610_ERR_SIZE && !clk.valid);

    // 12. Zero numSamples or >250 numSamples rejected.
    put32(clkRaw.data() + 12u, 0u);
    const bool zSamp = nvGa107ParseClkPmumonSamples610(clkRaw.data(), static_cast<NVU32>(clkRaw.size()), &clk) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    put32(clkRaw.data() + 12u, 251u);
    const bool oSamp = nvGa107ParseClkPmumonSamples610(clkRaw.data(), static_cast<NVU32>(clkRaw.size()), &clk) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    checkBool("numSamples==0 or >250 rejected by PMUMON parser", zSamp && oSamp);

    // 13. All-INVALID samples fail closed.
    std::vector<unsigned char> invRaw(NV_GA107_CLK_PMUMON_PARAMS_BYTES, 0xffu);
    put32(invRaw.data() + 12u, 2u);
    checkBool("all-INVALID PMUMON samples fail closed (ERR_WIRE_FORMAT)",
              nvGa107ParseClkPmumonSamples610(invRaw.data(), static_cast<NVU32>(invRaw.size()), &clk) == NV_GSP_RM610_ERR_WIRE_FORMAT);

    // 14. All-zero frequency samples fail closed.
    std::vector<unsigned char> zeroRaw(NV_GA107_CLK_PMUMON_PARAMS_BYTES, 0u);
    put32(zeroRaw.data() + 12u, 2u);
    checkBool("all-zero frequency PMUMON samples fail closed",
              nvGa107ParseClkPmumonSamples610(zeroRaw.data(), static_cast<NVU32>(zeroRaw.size()), &clk) == NV_GSP_RM610_ERR_WIRE_FORMAT);

    // 15. Null pointer guards on PMUMON parser.
    checkBool("null pointers refused by PMUMON parser",
              nvGa107ParseClkPmumonSamples610(nullptr, 6024u, &clk) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107ParseClkPmumonSamples610(clkRaw.data(), 6024u, nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 16. Unallocated subdevice refused across all 3 bus RPCs.
    auto badCore = rm.core; badCore.subdeviceAllocated = false;
    checkBool("unallocated subdevice refused across PCI/BAR/PCIe bus RPCs",
              nvGa107QueryBusPciInfo610(&rm.sess, &badCore, &io, &timing, &budget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(), &pci) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107QueryBusBarInfo610(&rm.sess, &badCore, &io, &timing, &budget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(), &bar) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107QueryPcieLinkInfo610(&rm.sess, &badCore, &io, &timing, &budget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(), &pcie) == NV_GSP_RM610_ERR_ARGUMENT);

    // 17. Read-only IO refuses bus RPC writes.
    auto roIo = io; roIo.allowWrites = false;
    checkBool("allowWrites=false refuses PCI/BAR/PCIe bus RPCs",
              nvGa107QueryBusPciInfo610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(), &pci) != NV_GSP_RM610_OK &&
              nvGa107QueryBusBarInfo610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(), &bar) != NV_GSP_RM610_OK &&
              nvGa107QueryPcieLinkInfo610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(), &pcie) != NV_GSP_RM610_OK);

    // 18. Null output pointers refused across bus RPCs.
    checkBool("null output pointers refused across PCI/BAR/PCIe bus RPCs",
              nvGa107QueryBusPciInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107QueryBusBarInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107QueryPcieLinkInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 19. Verified LP64 wire payload sizes pinned.
    checkBool("verified LP64 wire payload sizes (16/200/420/6024 B) pinned",
              NV_GA107_BUS_PCI_INFO_BYTES == 16u &&
              NV_GA107_BUS_PCI_BAR_INFO_BYTES == 200u &&
              NV_GA107_BUS_INFO_V2_BYTES == 420u &&
              NV_GA107_CLK_PMUMON_PARAMS_BYTES == 6024u);

    // 20. Single-BAR topology sets bar1SizeBytes=0 and resizableBar1=false safely.
    rm.barCount = 1u;
    checkBool("single-BAR topology reports BAR0 cleanly with bar1SizeBytes=0",
              nvGa107QueryBusBarInfo610(&rm.sess, &rm.core, &io, &timing, &budget,
                                        rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                        ws.get(), &bar) == NV_GSP_RM610_OK &&
              bar.barCount == 1u && bar.bar1SizeBytes == 0ull && !bar.resizableBar1);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
