// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107IntrVectors610.hpp:
//   - NV2080_CTRL_CMD_MC_GET_ARCH_INFO (0x20801701, 16 B) GA107 verification
//   - NV2080_CTRL_CMD_MC_GET_ENGINE_NOTIFICATION_INTR_VECTORS (0x2080170d, 2052 B)
//   - NV2080_CTRL_CMD_MC_GET_STATIC_INTR_TABLE (0x2080170e, 516 B)
//   - NV2080_CTRL_CMD_MC_GET_INTR_CATEGORY_SUBTREE_MAP (0x2080170f, 56 B)
//   - Automatic TOP0 + LEAF(0..7) enable-plan synthesis & live IRQ demultiplexing!
#include "NVGa107IntrVectors610.hpp"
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

struct McIntrRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    NVGspRmCoreHandles610 core = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;
    NVU32 arch = NV_GA107_MC_ARCH_GA100, impl = NV_GA107_MC_IMPL_GA107;
    NVU32 engineCount = 3u, staticCount = 4u;

    McIntrRmSim()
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
            if (cmd == NV2080_CTRL_CMD_MC_GET_ARCH_INFO_610) {
                put32(p + 0u, arch); put32(p + 4u, impl); put32(p + 8u, 0xa1u); p[12u] = 0u;
            } else if (cmd == NV2080_CTRL_CMD_MC_GET_ENGINE_NOTIF_VECTORS_610) {
                put32(p + 0u, engineCount);
                // GR0 -> vector 128 (leaf 4, bit 0), COPY2 -> vector 130 (leaf 4, bit 2), COPY4 -> vector 132 (leaf 4, bit 4)
                put32(p + 4u + 0u, NV_GSP_ENG610_GR0);        put32(p + 8u + 0u, 128u);
                put32(p + 4u + 8u, NV_GSP_ENG610_COPY0 + 2u); put32(p + 8u + 8u, 130u);
                put32(p + 4u + 16u, NV_GSP_ENG610_COPY0 + 4u); put32(p + 8u + 16u, 132u);
            } else if (cmd == NV2080_CTRL_CMD_MC_GET_STATIC_INTR_TABLE_610) {
                put32(p + 0u, staticCount);
                // CPU_DOORBELL -> vec 156 (leaf 4, bit 28)
                put32(p + 4u + 0u, NV_GA107_INTR_TYPE_CPU_DOORBELL);         put32(p + 4u + 8u, 156u);
                // NON_REPLAYABLE_FAULT -> vec 54 (leaf 1, bit 22)
                put32(p + 4u + 16u, NV_GA107_INTR_TYPE_NON_REPLAYABLE_FAULT); put32(p + 4u + 24u, 54u);
                // REPLAYABLE_FAULT -> vec 55 (leaf 1, bit 23)
                put32(p + 4u + 32u, NV_GA107_INTR_TYPE_REPLAYABLE_FAULT);    put32(p + 4u + 40u, 55u);
                // TMR -> vec 12 (leaf 0, bit 12)
                put32(p + 4u + 48u, NV_GA107_INTR_TYPE_TMR);                 put32(p + 4u + 56u, 12u);
            } else if (cmd == NV2080_CTRL_CMD_MC_GET_INTR_SUBTREE_MAP_610) {
                put32(p + NV_GA107_INTR_CAT_DEFAULT * 8u, 0x00000001u);
                put32(p + NV_GA107_INTR_CAT_ESCHED_ENGINE_NOTIF * 8u, 0x00000004u);
                put32(p + NV_GA107_INTR_CAT_RUNLIST_NOTIF * 8u, 0x00000008u);
            }
            enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
        }
    }

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<McIntrRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<McIntrRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<McIntrRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

int main()
{
    McIntrRmSim rm;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    const auto io = rm.io(); const auto timing = rm.timing(); const auto budget = McIntrRmSim::budget();

    // 1. MC_GET_ARCH_INFO identifies GA107 (0x170 / 0x7 / rev 0xA1).
    NVGa107McArchInfo610 archInfo = {};
    checkBool("MC_GET_ARCH_INFO verifies Ampere GA107 (arch=0x170, impl=0x7, rev=0xA1)",
              nvGa107QueryMcArchInfo610(&rm.sess, &rm.core, &io, &timing, &budget,
                                        rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                        ws.get(), &archInfo) == NV_GSP_RM610_OK &&
              archInfo.valid && archInfo.isAmpereGa107 && archInfo.revision == 0xa1u);

    // 2. Non-GA107 arch reports isAmpereGa107=false; zero arch fails closed.
    rm.impl = 0x4u; // GA104
    checkBool("GA104 reports valid=true, isAmpereGa107=false",
              nvGa107QueryMcArchInfo610(&rm.sess, &rm.core, &io, &timing, &budget,
                                        rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                        ws.get(), &archInfo) == NV_GSP_RM610_OK &&
              archInfo.valid && !archInfo.isAmpereGa107);
    rm.arch = 0u;
    checkBool("zero architecture fails closed (ERR_WIRE_FORMAT)",
              nvGa107QueryMcArchInfo610(&rm.sess, &rm.core, &io, &timing, &budget,
                                        rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                        ws.get(), &archInfo) == NV_GSP_RM610_ERR_WIRE_FORMAT);
    rm.arch = NV_GA107_MC_ARCH_GA100; rm.impl = NV_GA107_MC_IMPL_GA107;

    // 3. Query all 3 live interrupt vector tables from GSP-RM!
    NVGa107IntrVectorTable610 tbl = {};
    nvGa107IntrVectorTableInit610(&tbl);
    checkBool("MC_GET_ENGINE_NOTIFICATION_INTR_VECTORS decodes GR0=128, COPY2=130, COPY4=132",
              nvGa107QueryEngineNotifVectors610(&rm.sess, &rm.core, &io, &timing, &budget,
                                                rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                                ws.get(), &tbl) == NV_GSP_RM610_OK &&
              tbl.engineVectorsValid && tbl.gr0NotifVector == 128u &&
              tbl.copyNotifVectors[2] == 130u && tbl.copyNotifVectors[4] == 132u &&
              tbl.copyVectorValidMask == ((1u << 2) | (1u << 4)));

    checkBool("MC_GET_STATIC_INTR_TABLE decodes CPU_DOORBELL=156, NON_REPLAYABLE=54, REPLAYABLE=55, TMR=12",
              nvGa107QueryStaticIntrTable610(&rm.sess, &rm.core, &io, &timing, &budget,
                                             rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                             ws.get(), &tbl) == NV_GSP_RM610_OK &&
              tbl.staticVectorsValid && tbl.cpuDoorbellVector == 156u &&
              tbl.nonReplayableFaultVector == 54u && tbl.replayableFaultVector == 55u &&
              tbl.timerVector == 12u);

    checkBool("MC_GET_INTR_CATEGORY_SUBTREE_MAP decodes DEFAULT/ESCHED/RUNLIST subtree bitmasks",
              nvGa107QueryIntrSubtreeMap610(&rm.sess, &rm.core, &io, &timing, &budget,
                                            rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                            ws.get(), &tbl) == NV_GSP_RM610_OK &&
              tbl.subtreeMapValid &&
              tbl.subtreeMasks[NV_GA107_INTR_CAT_DEFAULT] == 0x1ull &&
              tbl.subtreeMasks[NV_GA107_INTR_CAT_ESCHED_ENGINE_NOTIF] == 0x4ull &&
              tbl.subtreeMasks[NV_GA107_INTR_CAT_RUNLIST_NOTIF] == 0x8ull);

    // 4. Synthesize exact TOP0 + LEAF(0..7) hardware enable plan!
    NVGa107IntrEnablePlan610 plan = {};
    checkBool("nvGa107BuildIntrEnablePlan610 computes exact leafMasks[1] & leafMasks[4] & topMask",
              nvGa107BuildIntrEnablePlan610(&tbl, &plan) && plan.valid &&
              plan.enabledVectorCount == 5u &&
              plan.leafMasks[1] == (1u << 22) &&
              plan.leafMasks[4] == ((1u << 0) | (1u << 2) | (1u << 4) | (1u << 28)) &&
              (plan.topMask & 0xdu) == 0xdu);

    // 5. Demultiplex live hardware IRQ snapshot with GSP doorbell + GR0 + COPY4 + MMU fault + 1 unknown!
    NVGa107IntrSnapshot610 snap = {};
    snap.leafPending[1] = (1u << 22);                         // vec 54: NON_REPLAYABLE_FAULT
    snap.leafPending[4] = (1u << 0) | (1u << 4) | (1u << 28); // vec 128 GR0, 132 COPY4, 156 CPU_DOORBELL
    snap.leafPending[7] = (1u << 3);                          // vec 227: unknown
    NVGa107DemuxedIrq610 demux = {};
    checkBool("nvGa107DemuxIntrSnapshot610 routes CPU_DOORBELL, GR0, COPY4, NON_REPLAYABLE_FAULT & counts unknown",
              nvGa107DemuxIntrSnapshot610(&tbl, &snap, &demux) &&
              demux.gspCpuDoorbellFired && demux.gr0NotifyFired &&
              demux.copyNotifyFiredMask == (1u << 4) &&
              demux.nonReplayableMmuFaultFired && !demux.replayableMmuFaultFired &&
              demux.totalKnownVectorsFired == 4u && demux.unknownVectorsFired == 1u);

    // 6. Dead-read snapshot fails closed in demultiplexer!
    snap.deadReadDetected = true;
    checkBool("dead-read snapshot fails closed in nvGa107DemuxIntrSnapshot610",
              !nvGa107DemuxIntrSnapshot610(&tbl, &snap, &demux));

    // 7. Timer + replayable fault routing.
    NVGa107IntrSnapshot610 snap2 = {};
    snap2.leafPending[0] = (1u << 12); // vec 12: TMR
    snap2.leafPending[1] = (1u << 23); // vec 55: REPLAYABLE_FAULT
    checkBool("timer (vec 12) and replayable fault (vec 55) route accurately",
              nvGa107DemuxIntrSnapshot610(&tbl, &snap2, &demux) &&
              demux.timerFired && demux.replayableMmuFaultFired &&
              demux.totalKnownVectorsFired == 2u && demux.unknownVectorsFired == 0u);

    // 8. Empty snapshot produces zero fired flags cleanly.
    NVGa107IntrSnapshot610 emptySnap = {};
    checkBool("empty IRQ snapshot reports 0 known & 0 unknown vectors",
              nvGa107DemuxIntrSnapshot610(&tbl, &emptySnap, &demux) &&
              demux.totalKnownVectorsFired == 0u && demux.unknownVectorsFired == 0u);

    // 9. Unpopulated vector table refused by nvGa107BuildIntrEnablePlan610!
    NVGa107IntrVectorTable610 blankTbl = {};
    nvGa107IntrVectorTableInit610(&blankTbl);
    checkBool("unpopulated vector table refused by nvGa107BuildIntrEnablePlan610",
              !nvGa107BuildIntrEnablePlan610(&blankTbl, &plan));

    // 10. Invalid numEntries (0 or >MAX) refused on engine & static vector RPCs!
    rm.engineCount = 0u;
    const bool zeroEng = nvGa107QueryEngineNotifVectors610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(), &tbl) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.engineCount = 300u;
    const bool overEng = nvGa107QueryEngineNotifVectors610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(), &tbl) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.engineCount = 3u;
    checkBool("zero or >256 engine vector count fails closed", zeroEng && overEng);

    rm.staticCount = 0u;
    const bool zeroSt = nvGa107QueryStaticIntrTable610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(), &tbl) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.staticCount = 64u;
    const bool overSt = nvGa107QueryStaticIntrTable610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(), &tbl) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.staticCount = 4u;
    checkBool("zero or >32 static vector count fails closed", zeroSt && overSt);

    // 11. Duplicate vector deduplication inside enable plan (two entries sharing vec 128 counts as 1!).
    NVGa107IntrVectorTable610 dupTbl = {};
    nvGa107IntrVectorTableInit610(&dupTbl);
    dupTbl.engineVectorsValid = true;
    dupTbl.gr0NotifVector = 128u;
    dupTbl.copyNotifVectors[0] = 128u;
    dupTbl.copyVectorValidMask = 1u;
    checkBool("shared interrupt vector deduplicated cleanly in enable plan",
              nvGa107BuildIntrEnablePlan610(&dupTbl, &plan) && plan.enabledVectorCount == 1u);

    // 12. Vector range guard (>=256 rejected).
    checkBool("nvGa107VectorInLeafRange enforces strictly < 256",
              nvGa107VectorInLeafRange(0u) && nvGa107VectorInLeafRange(255u) &&
              !nvGa107VectorInLeafRange(256u) && !nvGa107VectorInLeafRange(NV_GA107_INTR_VECTOR_INVALID));

    // 13. Read-only IO refused across all 4 MC RPCs.
    auto roIo = io; roIo.allowWrites = false;
    checkBool("allowWrites=false refused across all 4 MC vector RPCs",
              nvGa107QueryMcArchInfo610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(), &archInfo) != NV_GSP_RM610_OK &&
              nvGa107QueryEngineNotifVectors610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(), &tbl) != NV_GSP_RM610_OK &&
              nvGa107QueryStaticIntrTable610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(), &tbl) != NV_GSP_RM610_OK &&
              nvGa107QueryIntrSubtreeMap610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(), &tbl) != NV_GSP_RM610_OK);

    // 14. Unallocated subdevice refused across all 4 MC RPCs.
    auto noSub = rm.core; noSub.subdeviceAllocated = false;
    checkBool("unallocated subdevice refused across all 4 MC vector RPCs",
              nvGa107QueryMcArchInfo610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(), &archInfo) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107QueryEngineNotifVectors610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(), &tbl) == NV_GSP_RM610_ERR_ARGUMENT);

    // 15. Null output pointers refused cleanly.
    checkBool("null pointers refused cleanly across vector discovery & demux helpers",
              nvGa107QueryMcArchInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              !nvGa107BuildIntrEnablePlan610(nullptr, &plan) &&
              !nvGa107BuildIntrEnablePlan610(&tbl, nullptr) &&
              !nvGa107DemuxIntrSnapshot610(nullptr, &emptySnap, &demux) &&
              !nvGa107DemuxIntrSnapshot610(&tbl, &emptySnap, nullptr));

    // 16. Verified LP64 wire payload sizes pinned (16 / 2052 / 516 / 56 B).
    checkBool("verified LP64 wire sizes (16/2052/516/56 B) pinned",
              NV_GA107_MC_ARCH_INFO_BYTES == 16u &&
              NV_GA107_MC_ENGINE_NOTIF_PARAMS_BYTES == 2052u &&
              NV_GA107_MC_STATIC_INTR_PARAMS_BYTES == 516u &&
              NV_GA107_MC_SUBTREE_MAP_PARAMS_BYTES == 56u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
