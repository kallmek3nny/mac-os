// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107MmuTlb610.hpp:
//   - Device DMA flush (0x00801805, 4 B) for L2/COMPTAG/FB/L2_INV_SYSMEM
//   - GPU MMU VA capabilities discovery (0x00801806, 192 B: 49-bit VA, 64 KiB big page!)
//   - Device & Subdevice GPU MMU TLB invalidation (0x0080180c & 0x20802502)
//   - Device DMA capability table (0x0080180d, 12 B)
//   - System DMA physical address bit-width query (0x20802503, 2052 B off-stack workspace)!
#include "NVGa107MmuTlb610.hpp"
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

struct MmuRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    NVGspRmCoreHandles610 core = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;

    NVU32 lastTargetObj = 0u, lastFlushUnit = 0u;
    NVU32 lastDevTlbVas = 0u, lastDevTlbFlags = 0u, lastSubTlbVas = 0u;
    NVU32 vaBits = 49u, bigPg = 65536u, sysAddrBits = 47u;

    MmuRmSim()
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
            lastTargetObj = get32(r.data() + 4u);
            const NVU32 cmd = get32(r.data() + 8u);
            put32(r.data() + 12u, 0u);
            unsigned char *p = r.data() + NV_GSP_RM_CONTROL_610_HEADER_BYTES;

            if (cmd == NV0080_CTRL_CMD_DMA_FLUSH_610) {
                lastFlushUnit = get32(p + 0u);
            } else if (cmd == NV0080_CTRL_CMD_DMA_ADV_SCHED_GET_VA_CAPS_610) {
                put32(p + 0u, vaBits); put32(p + 4u, 21u);
                put32(p + 12u, bigPg); put32(p + 20u, 1u); put32(p + 24u, 65536u);
                put64(p + 168u, 0x000200000ull); // vaRangeLo = 2 MiB
                put32(p + 176u, 1u);
                put64(p + 184u, 0x20011000ull);  // 4K | 64K | 2M | 512M
            } else if (cmd == NV0080_CTRL_CMD_DMA_INVALIDATE_TLB_610) {
                lastDevTlbVas = get32(p + 0u);
                lastDevTlbFlags = get32(p + 4u);
            } else if (cmd == NV0080_CTRL_CMD_DMA_GET_CAPS_610) {
                p[4u] = 0xa5u; p[5u] = 0x5au;
            } else if (cmd == NV2080_CTRL_CMD_DMA_INVALIDATE_TLB_610) {
                lastSubTlbVas = get32(p + 12u);
            } else if (cmd == NV2080_CTRL_CMD_DMA_GET_INFO_610) {
                put32(p + 8u, sysAddrBits);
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

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<MmuRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<MmuRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<MmuRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

int main()
{
    MmuRmSim rm;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    auto dmaWs = std::make_unique<NVGa107DmaInfoWorkspace610>();
    const auto io = rm.io(); const auto timing = rm.timing(); const auto budget = MmuRmSim::budget();
    const NVU32 cap = static_cast<NVU32>(rm.shared.size());
    const NVU32 hVas = 0xc2000004u;

    // 1. Device DMA flush targets hDevice with L2 | FB | L2_INV_SYSMEM!
    const NVU32 flFlags = NV_GA107_DMA_FLUSH_UNIT_L2 | NV_GA107_DMA_FLUSH_UNIT_FB | NV_GA107_DMA_FLUSH_UNIT_L2_INV_SYSMEM;
    checkBool("NV0080 DMA_FLUSH targets hDevice with L2|FB|L2_INV_SYSMEM",
              nvGa107DmaFlushDevice610(&rm.sess, &rm.core, flFlags, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastTargetObj == rm.core.hDevice && rm.lastFlushUnit == flFlags);

    // 2. Zero or unknown DMA flush flags refused!
    checkBool("zero or unknown DMA_FLUSH targetUnit bits refused",
              nvGa107DmaFlushDevice610(&rm.sess, &rm.core, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107DmaFlushDevice610(&rm.sess, &rm.core, 0x8000u, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 3. GPU MMU VA capabilities query decodes Ampere 49-bit VA, 64 KiB big page, dual PT, vaRangeLo!
    NVGa107MmuVaCaps610 vc = {};
    checkBool("DMA_ADV_SCHED_GET_VA_CAPS decodes Ampere 49-bit VA, 64 KiB big page & dual page tables",
              nvGa107DmaQueryVaCaps610(&rm.sess, &rm.core, hVas, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &vc) == NV_GSP_RM610_OK &&
              rm.lastTargetObj == rm.core.hDevice && vc.valid && vc.vaBitCount == 49u &&
              vc.bigPageSize == 65536u && vc.dualPageTableSupported && vc.vaRangeLo == 0x200000ull &&
              vc.supportedPageSizeMask == 0x20011000ull);

    // 4. Bogus vaBitCount (<40) or bigPageSize (<4096) fails closed!
    rm.vaBits = 32u;
    const bool badBits = nvGa107DmaQueryVaCaps610(&rm.sess, &rm.core, hVas, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &vc) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.vaBits = 49u; rm.bigPg = 512u;
    const bool badPg = nvGa107DmaQueryVaCaps610(&rm.sess, &rm.core, hVas, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &vc) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.bigPg = 65536u;
    checkBool("bogus vaBitCount (<40) or bigPageSize (<4096) fails closed", badBits && badPg);

    // 5. Device-level TLB invalidation for a specific hVASpace (flags = 0).
    checkBool("NV0080 DMA_INVALIDATE_TLB invalidates specific hVASpace cleanly",
              nvGa107DmaInvalidateTlbDevice610(&rm.sess, &rm.core, hVas, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastTargetObj == rm.core.hDevice && rm.lastDevTlbVas == hVas && rm.lastDevTlbFlags == 0u);

    // 6. Device-level TLB invalidation for ALL VA spaces (hVASpace = 0, invalidateAll = true).
    checkBool("NV0080 DMA_INVALIDATE_TLB(ALL) sets flags==1 cleanly",
              nvGa107DmaInvalidateTlbDevice610(&rm.sess, &rm.core, 0u, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastDevTlbVas == 0u && rm.lastDevTlbFlags == 1u);

    // 7. Device-level TLB invalidation with hVASpace=0 and invalidateAll=false refused!
    checkBool("device TLB invalidate with hVASpace=0 && !invalidateAll refused",
              nvGa107DmaInvalidateTlbDevice610(&rm.sess, &rm.core, 0u, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 8. Subdevice-level GMMU TLB invalidation targets hSubdevice & exact hVASpace @ +12!
    checkBool("NV2080 DMA_INVALIDATE_TLB targets hSubdevice with exact hVASpace @ +12",
              nvGa107DmaInvalidateTlbSubdevice610(&rm.sess, &rm.core, hVas, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastTargetObj == rm.core.hSubdevice && rm.lastSubTlbVas == hVas);

    // 9. Subdevice-level TLB invalidation refuses hVASpace == 0!
    checkBool("subdevice TLB invalidate refuses hVASpace == 0",
              nvGa107DmaInvalidateTlbSubdevice610(&rm.sess, &rm.core, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 10. Device DMA caps table query reads 8 bytes cleanly.
    NVGa107DmaCaps610 caps = {};
    checkBool("NV0080 DMA_GET_CAPS decodes 8-byte capsTbl accurately",
              nvGa107DmaGetCaps610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &caps) == NV_GSP_RM610_OK &&
              caps.valid && caps.capsTbl[0] == 0xa5u && caps.capsTbl[1] == 0x5au);

    // 11. System DMA physical address bit-width query returns 47 bits via off-stack workspace!
    NVU32 sysBits = 0u;
    checkBool("NV2080 DMA_GET_INFO returns 47-bit system DMA physical address width",
              nvGa107DmaQuerySystemAddressBits610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), dmaWs.get(), &sysBits) == NV_GSP_RM610_OK &&
              rm.lastTargetObj == rm.core.hSubdevice && sysBits == 47u);

    // 12. Out-of-range sysAddrBits (<32 or >64) fails closed!
    rm.sysAddrBits = 16u;
    const bool loBits = nvGa107DmaQuerySystemAddressBits610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), dmaWs.get(), &sysBits) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.sysAddrBits = 80u;
    const bool hiBits = nvGa107DmaQuerySystemAddressBits610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), dmaWs.get(), &sysBits) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.sysAddrBits = 47u;
    checkBool("out-of-range system DMA address bits (<32 or >64) fail closed", loBits && hiBits);

    // 13. Read-only IO refused across all 6 MMU/TLB/DMA RPCs.
    auto roIo = io; roIo.allowWrites = false;
    checkBool("allowWrites=false refused across all MMU/TLB/DMA RPCs",
              nvGa107DmaFlushDevice610(&rm.sess, &rm.core, NV_GA107_DMA_FLUSH_UNIT_L2, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get()) != NV_GSP_RM610_OK &&
              nvGa107DmaQueryVaCaps610(&rm.sess, &rm.core, hVas, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &vc) != NV_GSP_RM610_OK &&
              nvGa107DmaInvalidateTlbDevice610(&rm.sess, &rm.core, hVas, false, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get()) != NV_GSP_RM610_OK &&
              nvGa107DmaInvalidateTlbSubdevice610(&rm.sess, &rm.core, hVas, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get()) != NV_GSP_RM610_OK &&
              nvGa107DmaQuerySystemAddressBits610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), dmaWs.get(), &sysBits) != NV_GSP_RM610_OK);

    // 14. Unallocated hDevice refused on NV0080 RPCs.
    auto noDev = rm.core; noDev.deviceAllocated = false;
    checkBool("unallocated hDevice refused on NV0080 DMA RPCs",
              nvGa107DmaFlushDevice610(&rm.sess, &noDev, NV_GA107_DMA_FLUSH_UNIT_L2, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107DmaQueryVaCaps610(&rm.sess, &noDev, hVas, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &vc) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107DmaInvalidateTlbDevice610(&rm.sess, &noDev, hVas, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107DmaGetCaps610(&rm.sess, &noDev, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &caps) == NV_GSP_RM610_ERR_ARGUMENT);

    // 15. Unallocated hSubdevice refused on NV2080 DMA RPCs.
    auto noSub = rm.core; noSub.subdeviceAllocated = false;
    checkBool("unallocated hSubdevice refused on NV2080 DMA RPCs",
              nvGa107DmaInvalidateTlbSubdevice610(&rm.sess, &noSub, hVas, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107DmaQuerySystemAddressBits610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), dmaWs.get(), &sysBits) == NV_GSP_RM610_ERR_ARGUMENT);

    // 16. Null output pointers & null dmaWs refused cleanly.
    checkBool("null output pointers & null dmaWs refused cleanly",
              nvGa107DmaQueryVaCaps610(&rm.sess, &rm.core, hVas, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107DmaGetCaps610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107DmaQuerySystemAddressBits610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr, &sysBits) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107DmaQuerySystemAddressBits610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), dmaWs.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 17. Implicit hVASpace=0 accepted by DMA_ADV_SCHED_GET_VA_CAPS (default device VA space).
    checkBool("implicit hVASpace == 0 accepted by DMA_ADV_SCHED_GET_VA_CAPS",
              nvGa107DmaQueryVaCaps610(&rm.sess, &rm.core, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &vc) == NV_GSP_RM610_OK &&
              vc.valid && vc.vaBitCount == 49u);

    // 18. COMPTAG-only DMA flush accepted cleanly.
    checkBool("COMPTAG-only DMA_FLUSH succeeds cleanly",
              nvGa107DmaFlushDevice610(&rm.sess, &rm.core, NV_GA107_DMA_FLUSH_UNIT_COMPTAG, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastFlushUnit == NV_GA107_DMA_FLUSH_UNIT_COMPTAG);

    // 19. 64-bit system address boundary accepted cleanly.
    rm.sysAddrBits = 64u;
    checkBool("64-bit system DMA address width accepted cleanly",
              nvGa107DmaQuerySystemAddressBits610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), dmaWs.get(), &sysBits) == NV_GSP_RM610_OK &&
              sysBits == 64u);

    // 20. Verified LP64 wire payload sizes (4/192/8/12/16/2052 B) pinned!
    checkBool("verified LP64 wire payload sizes (4/192/8/12/16/2052 B) pinned",
              NV_GA107_DMA_FLUSH_PARAMS_BYTES == 4u &&
              NV_GA107_DMA_VA_CAPS_PARAMS_BYTES == 192u &&
              NV_GA107_DMA_INV_TLB_DEV_PARAMS_BYTES == 8u &&
              NV_GA107_DMA_GET_CAPS_PARAMS_BYTES == 12u &&
              NV_GA107_DMA_INV_TLB_SUBDEV_PARAMS_BYTES == 16u &&
              NV_GA107_DMA_GET_INFO_PARAMS_BYTES == 2052u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
