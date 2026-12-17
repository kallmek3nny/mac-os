// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107TsgPreempt610.hpp:
//   - TSG timeslice set/get (0xa06c0103/04), interleave priority (0xa06c0107),
//     hardware TSG ID query (0xa06c0106), & macOS QoS presets (UI/3D/Compute)
//   - Hardware TSG preemption (0xa06c0105) with strict <= 1s manual timeout cap
//   - FIFO channel preemptive removal (0x2080110a) & fault-bit clear (0x20801113)
//   - GR context-switch save/restore/WFI/CTA/CILP/GfxP preemption stats (0x20801215)!
#include "NVGa107TsgPreempt610.hpp"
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

struct TsgRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    NVGspRmCoreHandles610 core = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;

    NVGspWprU64 curTimesliceUs = 4000ull;
    NVU32 curInterleave = NV_GA107_TSG_INTERLEAVE_MEDIUM;
    NVU32 hwTsgId = 7u;
    NVU32 preemptCalls = 0u, lastPreemptWait = 0u, lastPreemptTimeout = 0u;
    NVU32 lastRemovedChan = 0u, lastClearFaultType = 0u, lastClearVChid = 0u;
    NVU32 ctxSaves = 42u, ctxRestores = 41u, ctxWfi = 30u, ctxCta = 8u, ctxCilp = 2u, ctxGfxp = 2u;

    TsgRmSim()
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

            if (cmd == NVA06C_CTRL_CMD_SET_TIMESLICE_610) {
                curTimesliceUs = static_cast<NVGspWprU64>(get32(p + 0u)) |
                                 (static_cast<NVGspWprU64>(get32(p + 4u)) << 32);
            } else if (cmd == NVA06C_CTRL_CMD_GET_TIMESLICE_610) {
                put32(p + 0u, static_cast<NVU32>(curTimesliceUs & 0xffffffffull));
                put32(p + 4u, static_cast<NVU32>(curTimesliceUs >> 32));
            } else if (cmd == NVA06C_CTRL_CMD_SET_INTERLEAVE_LEVEL_610) {
                curInterleave = get32(p + 0u);
            } else if (cmd == NVA06C_CTRL_CMD_GET_INFO_610) {
                put32(p + 0u, hwTsgId);
            } else if (cmd == NVA06C_CTRL_CMD_PREEMPT_610) {
                ++preemptCalls;
                lastPreemptWait = p[0u];
                lastPreemptTimeout = get32(p + 4u);
            } else if (cmd == NV2080_CTRL_CMD_FIFO_PREEMPTIVE_REMOVAL_610) {
                lastRemovedChan = get32(p + 0u);
            } else if (cmd == NV2080_CTRL_CMD_FIFO_CLEAR_FAULTED_BIT_610) {
                lastClearVChid = get32(p + 4u);
                lastClearFaultType = get32(p + 8u);
            } else if (cmd == NV2080_CTRL_CMD_GR_GET_CTXSW_STATS_610) {
                const bool reset = (get32(p + 4u) & 1u) != 0u;
                put32(p + 8u, ctxSaves); put32(p + 12u, ctxRestores);
                put32(p + 16u, ctxWfi);  put32(p + 20u, ctxCta);
                put32(p + 24u, ctxCilp); put32(p + 28u, ctxGfxp);
                if (reset) ctxSaves = ctxRestores = ctxWfi = ctxCta = ctxCilp = ctxGfxp = 0u;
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

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<TsgRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<TsgRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<TsgRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

int main()
{
    TsgRmSim rm;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    const auto io = rm.io(); const auto timing = rm.timing(); const auto budget = TsgRmSim::budget();
    const NVU32 cap = static_cast<NVU32>(rm.shared.size());
    const NVU32 hTsg = 0xc1d00010u, hChan = 0xc1d00011u;

    // 1. Set & read back TSG timeslice (2500 us).
    NVGspWprU64 gotTs = 0ull;
    checkBool("TSG SET_TIMESLICE + GET_TIMESLICE round-trips 2500 us",
              nvGa107TsgSetTimeslice610(&rm.sess, rm.core.hClient, hTsg, 2500ull, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              nvGa107TsgGetTimeslice610(&rm.sess, rm.core.hClient, hTsg, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &gotTs) == NV_GSP_RM610_OK &&
              gotTs == 2500ull);

    // 2. Zero or >10s timeslice refused with ERR_ARGUMENT!
    checkBool("zero or >10s TSG timeslice refused with ERR_ARGUMENT",
              nvGa107TsgSetTimeslice610(&rm.sess, rm.core.hClient, hTsg, 0ull, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107TsgSetTimeslice610(&rm.sess, rm.core.hClient, hTsg, NV_GA107_TSG_MAX_TIMESLICE_US + 1ull, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 3. Zero read-back timeslice fails closed (ERR_WIRE_FORMAT).
    rm.curTimesliceUs = 0ull;
    checkBool("zero GET_TIMESLICE reply fails closed",
              nvGa107TsgGetTimeslice610(&rm.sess, rm.core.hClient, hTsg, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &gotTs) == NV_GSP_RM610_ERR_WIRE_FORMAT);
    rm.curTimesliceUs = 2500ull;

    // 4. Query hardware TSG ID (0xa06c0106 -> 7).
    NVU32 tsgId = 0u;
    checkBool("TSG GET_INFO returns hardware tsgID == 7",
              nvGa107TsgGetInfo610(&rm.sess, rm.core.hClient, hTsg, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &tsgId) == NV_GSP_RM610_OK &&
              tsgId == 7u);

    // 5. Apply INTERACTIVE_UI QoS preset -> HIGH interleave + 1000 us timeslice!
    checkBool("INTERACTIVE_UI QoS profile sets HIGH interleave & 1000 us timeslice",
              nvGa107ApplyTsgQosProfile610(&rm.sess, rm.core.hClient, hTsg, NV_TSG_QOS_INTERACTIVE_UI, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.curInterleave == NV_GA107_TSG_INTERLEAVE_HIGH && rm.curTimesliceUs == 1000ull);

    // 6. Apply BACKGROUND_COMPUTE QoS preset -> LOW interleave + 16000 us timeslice!
    checkBool("BACKGROUND_COMPUTE QoS profile sets LOW interleave & 16000 us timeslice",
              nvGa107ApplyTsgQosProfile610(&rm.sess, rm.core.hClient, hTsg, NV_TSG_QOS_BACKGROUND_COMPUTE, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.curInterleave == NV_GA107_TSG_INTERLEAVE_LOW && rm.curTimesliceUs == 16000ull);

    // 7. Apply STANDARD_3D QoS preset -> MEDIUM interleave + 4000 us timeslice!
    checkBool("STANDARD_3D QoS profile sets MEDIUM interleave & 4000 us timeslice",
              nvGa107ApplyTsgQosProfile610(&rm.sess, rm.core.hClient, hTsg, NV_TSG_QOS_STANDARD_3D, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.curInterleave == NV_GA107_TSG_INTERLEAVE_MEDIUM && rm.curTimesliceUs == 4000ull);

    // 8. Invalid interleave level (>2) or QoS profile refused!
    checkBool("invalid interleave level (>2) or unknown QoS profile refused",
              nvGa107TsgSetInterleave610(&rm.sess, rm.core.hClient, hTsg, 3u, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107ApplyTsgQosProfile610(&rm.sess, rm.core.hClient, hTsg, static_cast<NVGa107TsgQosProfile610>(9u), &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 9. Hardware TSG preemption with manual 50ms timeout succeeds!
    checkBool("TSG PREEMPT (wait=true, manual=50000 us) dispatches cleanly",
              nvGa107TsgPreempt610(&rm.sess, rm.core.hClient, hTsg, true, true, 50000u, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.preemptCalls == 1u && rm.lastPreemptWait == 1u && rm.lastPreemptTimeout == 50000u);

    // 10. Manual preemption timeout == 0 or > 1,000,000 us refused!
    checkBool("manual TSG preempt timeout == 0 or > 1s refused cleanly",
              nvGa107TsgPreempt610(&rm.sess, rm.core.hClient, hTsg, true, true, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107TsgPreempt610(&rm.sess, rm.core.hClient, hTsg, true, true, NV_GA107_TSG_PREEMPT_MAX_TIMEOUT_US + 1u, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 11. Default-timeout TSG preemption (manualTimeout=false) zeros timeoutUs cleanly.
    checkBool("default-timeout TSG preempt succeeds with timeoutUs=0 on wire",
              nvGa107TsgPreempt610(&rm.sess, rm.core.hClient, hTsg, false, false, 999999u, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastPreemptWait == 0u && rm.lastPreemptTimeout == 0u);

    // 12. FIFO channel preemptive removal (0x2080110a) passes exact hChannel.
    checkBool("FIFO CHANNEL_PREEMPTIVE_REMOVAL sends exact hChannel",
              nvGa107FifoPreemptiveRemoveChannel610(&rm.sess, &rm.core, hChan, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastRemovedChan == hChan);

    // 13. FIFO CLEAR_FAULTED_BIT clears ENGINE (1) & PBDMA (2) faulted bits.
    checkBool("FIFO CLEAR_FAULTED_BIT clears ENGINE (1) & PBDMA (2) for vChid 5",
              nvGa107FifoClearFaultedBit610(&rm.sess, &rm.core, NV_GA107_FIFO_ENGINE_TYPE_GR0, 5u, NV_GA107_FIFO_FAULT_TYPE_ENGINE, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastClearVChid == 5u && rm.lastClearFaultType == NV_GA107_FIFO_FAULT_TYPE_ENGINE &&
              nvGa107FifoClearFaultedBit610(&rm.sess, &rm.core, NV_GA107_FIFO_ENGINE_TYPE_GR0, 5u, NV_GA107_FIFO_FAULT_TYPE_PBDMA, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastClearFaultType == NV_GA107_FIFO_FAULT_TYPE_PBDMA);

    // 14. Invalid faultType (0 or 3) refused in CLEAR_FAULTED_BIT!
    checkBool("invalid faultType (0 or 3) refused in nvGa107FifoClearFaultedBit610",
              nvGa107FifoClearFaultedBit610(&rm.sess, &rm.core, NV_GA107_FIFO_ENGINE_TYPE_GR0, 5u, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FifoClearFaultedBit610(&rm.sess, &rm.core, NV_GA107_FIFO_ENGINE_TYPE_GR0, 5u, 3u, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 15. GR_GET_CTXSW_STATS decodes all 6 preemption counters (save/restore/WFI/CTA/CILP/GfxP)!
    NVGa107GrCtxswStats610 st = {};
    checkBool("GR_GET_CTXSW_STATS decodes save/restore/WFI/CTA/CILP/GfxP counters accurately",
              nvGa107GrGetCtxswStats610(&rm.sess, &rm.core, hTsg, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &st) == NV_GSP_RM610_OK &&
              st.valid && st.saveCnt == 42u && st.restoreCnt == 41u &&
              st.wfiSaveCnt == 30u && st.ctaSaveCnt == 8u && st.cilpSaveCnt == 2u && st.gfxpSaveCnt == 2u);

    // 16. GR_GET_CTXSW_STATS with resetCounters=true resets RM counters after read!
    checkBool("GR_GET_CTXSW_STATS(reset=true) reads counters and resets RM state to 0",
              nvGa107GrGetCtxswStats610(&rm.sess, &rm.core, hTsg, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &st) == NV_GSP_RM610_OK &&
              st.saveCnt == 42u &&
              nvGa107GrGetCtxswStats610(&rm.sess, &rm.core, hTsg, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &st) == NV_GSP_RM610_OK &&
              st.saveCnt == 0u && st.cilpSaveCnt == 0u);

    // 17. Read-only IO refused across TSG/FIFO/CTXSW RPCs.
    auto roIo = io; roIo.allowWrites = false;
    checkBool("allowWrites=false refused across TSG preemption & FIFO removal RPCs",
              nvGa107TsgPreempt610(&rm.sess, rm.core.hClient, hTsg, true, false, 0u, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get()) != NV_GSP_RM610_OK &&
              nvGa107FifoPreemptiveRemoveChannel610(&rm.sess, &rm.core, hChan, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get()) != NV_GSP_RM610_OK &&
              nvGa107GrGetCtxswStats610(&rm.sess, &rm.core, hTsg, false, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &st) != NV_GSP_RM610_OK);

    // 18. Unallocated subdevice refused on subdevice-scoped FIFO/GR RPCs.
    auto noSub = rm.core; noSub.subdeviceAllocated = false;
    checkBool("unallocated subdevice refused on FIFO/GR RPCs",
              nvGa107FifoPreemptiveRemoveChannel610(&rm.sess, &noSub, hChan, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FifoClearFaultedBit610(&rm.sess, &noSub, NV_GA107_FIFO_ENGINE_TYPE_GR0, 0u, NV_GA107_FIFO_FAULT_TYPE_ENGINE, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107GrGetCtxswStats610(&rm.sess, &noSub, hTsg, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &st) == NV_GSP_RM610_ERR_ARGUMENT);

    // 19. Null handles & null output pointers refused cleanly.
    checkBool("zero handles & null output pointers refused cleanly",
              nvGa107TsgSetTimeslice610(&rm.sess, rm.core.hClient, 0u, 1000ull, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107TsgGetTimeslice610(&rm.sess, rm.core.hClient, hTsg, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107TsgGetInfo610(&rm.sess, rm.core.hClient, hTsg, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FifoPreemptiveRemoveChannel610(&rm.sess, &rm.core, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107GrGetCtxswStats610(&rm.sess, &rm.core, hTsg, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 20. Verified LP64 wire payload sizes (8/8/4/4/4/12/32 B) pinned!
    checkBool("verified LP64 wire payload sizes (8/8/4/4/4/12/32 B) pinned",
              NV_GA107_TSG_TIMESLICE_PARAMS_BYTES == 8u &&
              NV_GA107_TSG_PREEMPT_PARAMS_BYTES == 8u &&
              NV_GA107_TSG_GET_INFO_PARAMS_BYTES == 4u &&
              NV_GA107_TSG_INTERLEAVE_PARAMS_BYTES == 4u &&
              NV_GA107_FIFO_PREEMPT_REMOVE_PARAMS_BYTES == 4u &&
              NV_GA107_FIFO_CLEAR_FAULTED_PARAMS_BYTES == 12u &&
              NV_GA107_GR_CTXSW_STATS_PARAMS_BYTES == 32u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
