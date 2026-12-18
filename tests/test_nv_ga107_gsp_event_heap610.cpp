// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107GspEventHeap610.hpp:
//   - GSP firmware features & ASCII-sanitized build version string (0x20803601, 72 B)
//   - GSP-RM firmware heap utilization & >=85% pressure warning (0x20803602, 88 B)
//   - Event notifier subscription (0x20800301, 20 B) with <200 index & 0..2 action bounds
//   - 5-notifier core GA107 driver subscribe/unsubscribe & SW event trigger (0x20800302)!
#include "NVGa107GspEventHeap610.hpp"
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

struct GspEvtHeapRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    NVGspRmCoreHandles610 core = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;

    bool featValid = true, emptyVer = false;
    NVGspWprU64 managedBytes = 64ull * 1024ull * 1024ull;
    NVGspWprU64 curAllocBytes = 16ull * 1024ull * 1024ull;
    NVGspWprU64 peakAllocBytes = 24ull * 1024ull * 1024ull;
    NVU32 notifCalls = 0u, lastNotifIdx = 999u, lastNotifAct = 999u, swTriggers = 0u;

    GspEvtHeapRmSim()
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

            if (cmd == NV2080_CTRL_CMD_GSP_GET_FEATURES_610) {
                put32(p + 0u, 1u); // UVM enabled
                p[4u] = featValid ? 1u : 0u; p[5u] = 1u;
                if (!emptyVer) std::memcpy(p + 6u, "610.57.04-GA107-GSP", 20u);
            } else if (cmd == NV2080_CTRL_CMD_GSP_GET_RM_HEAP_STATS_610) {
                put64(p + 8u, managedBytes);
                put64(p + 16u, managedBytes > curAllocBytes ? (managedBytes - curAllocBytes) : 0ull);
                put64(p + 24u, curAllocBytes); put64(p + 32u, curAllocBytes - 4096ull);
                put64(p + 40u, 4096ull); put32(p + 48u, 1200u);
                put64(p + 56u, peakAllocBytes); put64(p + 64u, peakAllocBytes - 4096ull);
                put64(p + 72u, 4096ull); put32(p + 80u, 1800u);
            } else if (cmd == NV2080_CTRL_CMD_EVENT_SET_NOTIFICATION_610) {
                ++notifCalls; lastNotifIdx = get32(p + 0u); lastNotifAct = get32(p + 4u);
            } else if (cmd == NV2080_CTRL_CMD_EVENT_SET_TRIGGER_610) {
                ++swTriggers;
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

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<GspEvtHeapRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<GspEvtHeapRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<GspEvtHeapRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

int main()
{
    GspEvtHeapRmSim rm;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    const auto io = rm.io(); const auto timing = rm.timing(); const auto budget = GspEvtHeapRmSim::budget();
    const NVU32 cap = static_cast<NVU32>(rm.shared.size());

    // 1. GSP_GET_FEATURES decodes 610.57.04 version string, UVM & defaultGspRmGpu!
    NVGa107GspFeatures610 feat = {};
    checkBool("GSP_GET_FEATURES decodes 610.57.04-GA107-GSP, UVM & defaultGspRmGpu",
              nvGa107GspQueryFeatures610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &feat) == NV_GSP_RM610_OK &&
              feat.valid && feat.uvmEnabled && feat.defaultGspRmGpu &&
              std::strcmp(feat.firmwareVersion, "610.57.04-GA107-GSP") == 0);

    // 2. bValid == false or empty firmwareVersion fails closed!
    rm.featValid = false;
    const bool invF = nvGa107GspQueryFeatures610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &feat) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.featValid = true; rm.emptyVer = true;
    const bool empF = nvGa107GspQueryFeatures610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &feat) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.emptyVer = false;
    checkBool("bValid==false or empty GSP firmware version fails closed", invF && empF);

    // 3. GSP_GET_RM_HEAP_STATS computes 25% utilization & highPressureWarning == false!
    NVGa107GspRmHeapStats610 hs = {};
    checkBool("GSP_GET_RM_HEAP_STATS decodes 16/64 MiB (25%) utilization without pressure warning",
              nvGa107GspQueryRmHeapStats610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &hs) == NV_GSP_RM610_OK &&
              hs.valid && hs.managedBytes == 64ull * 1024ull * 1024ull &&
              hs.current.allocationCount == 1200u && hs.peak.allocationCount == 1800u &&
              hs.currentUtilizationPct == 25u && !hs.highPressureWarning);

    // 4. >=85% GSP heap utilization raises highPressureWarning!
    rm.curAllocBytes = 56ull * 1024ull * 1024ull; rm.peakAllocBytes = 58ull * 1024ull * 1024ull; // 87%
    checkBool("87% GSP heap utilization raises highPressureWarning == true",
              nvGa107GspQueryRmHeapStats610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &hs) == NV_GSP_RM610_OK &&
              hs.currentUtilizationPct == 87u && hs.highPressureWarning);

    // 5. Bogus heap stats (managed==0 or current > managed) fail closed!
    rm.curAllocBytes = 70ull * 1024ull * 1024ull;
    const bool overH = nvGa107GspQueryRmHeapStats610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &hs) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.managedBytes = 0ull;
    const bool zeroH = nvGa107GspQueryRmHeapStats610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &hs) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.managedBytes = 64ull * 1024ull * 1024ull; rm.curAllocBytes = 16ull * 1024ull * 1024ull; rm.peakAllocBytes = 24ull * 1024ull * 1024ull;
    checkBool("managedBytes==0 or allocated > managed fails closed", overH && zeroH);

    // 6. Single notifier subscription (RC_ERROR = 37, REPEAT = 2) succeeds!
    checkBool("EVENT_SET_NOTIFICATION subscribes RC_ERROR (37) with REPEAT (2)",
              nvGa107EventSetNotification610(&rm.sess, &rm.core, NV_GA107_NOTIF_RC_ERROR, NV_GA107_EVENT_ACTION_REPEAT,
                                             &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastNotifIdx == NV_GA107_NOTIF_RC_ERROR && rm.lastNotifAct == NV_GA107_EVENT_ACTION_REPEAT);

    // 7. SINGLE (1) and DISABLE (0) actions accepted cleanly!
    checkBool("SINGLE (1) and DISABLE (0) notifier actions succeed cleanly",
              nvGa107EventSetNotification610(&rm.sess, &rm.core, NV_GA107_NOTIF_SW, NV_GA107_EVENT_ACTION_SINGLE,
                                             &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              nvGa107EventSetNotification610(&rm.sess, &rm.core, NV_GA107_NOTIF_SW, NV_GA107_EVENT_ACTION_DISABLE,
                                             &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK);

    // 8. Out-of-range notifierIndex (>=200) or action (>2) refused!
    checkBool("notifierIndex >= 200 or action > 2 refused with ERR_ARGUMENT",
              nvGa107EventSetNotification610(&rm.sess, &rm.core, NV_GA107_NOTIF_MAXCOUNT, NV_GA107_EVENT_ACTION_REPEAT, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107EventSetNotification610(&rm.sess, &rm.core, NV_GA107_NOTIF_GRAPHICS, 3u, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 9. Core 5-notifier driver batch subscribe & unsubscribe work cleanly!
    NVU32 cnt = 0u;
    checkBool("nvGa107EventConfigureCoreDriverSet610 subscribes & unsubscribes all 5 core notifiers",
              nvGa107EventConfigureCoreDriverSet610(&rm.sess, &rm.core, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cnt) == NV_GSP_RM610_OK &&
              cnt == 5u && rm.lastNotifIdx == NV_GA107_NOTIF_GPU_RECOVERY_ACTION && rm.lastNotifAct == NV_GA107_EVENT_ACTION_REPEAT &&
              nvGa107EventConfigureCoreDriverSet610(&rm.sess, &rm.core, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cnt) == NV_GSP_RM610_OK &&
              cnt == 5u && rm.lastNotifAct == NV_GA107_EVENT_ACTION_DISABLE);

    // 10. EVENT_SET_TRIGGER (0x20800302, 0-byte payload) fires cleanly!
    checkBool("EVENT_SET_TRIGGER fires 0-byte SW trigger RPC cleanly",
              nvGa107EventTriggerSw610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.swTriggers == 1u);

    // 11. Read-only IO refused across all 4 GSP/Event RPCs!
    auto roIo = io; roIo.allowWrites = false;
    checkBool("allowWrites=false refused across GSP & Event RPCs",
              nvGa107GspQueryFeatures610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &feat) != NV_GSP_RM610_OK &&
              nvGa107GspQueryRmHeapStats610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &hs) != NV_GSP_RM610_OK &&
              nvGa107EventSetNotification610(&rm.sess, &rm.core, NV_GA107_NOTIF_SW, 1u, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get()) != NV_GSP_RM610_OK &&
              nvGa107EventTriggerSw610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get()) != NV_GSP_RM610_OK);

    // 12. Unallocated subdevice refused cleanly!
    auto noSub = rm.core; noSub.subdeviceAllocated = false;
    checkBool("unallocated subdevice refused across GSP & Event RPCs",
              nvGa107GspQueryFeatures610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &feat) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107GspQueryRmHeapStats610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &hs) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107EventSetNotification610(&rm.sess, &noSub, NV_GA107_NOTIF_SW, 1u, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107EventTriggerSw610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 13. Null output pointers refused cleanly!
    checkBool("null output pointers refused cleanly",
              nvGa107GspQueryFeatures610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107GspQueryRmHeapStats610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 14. Null session refused cleanly!
    checkBool("null session refused cleanly",
              nvGa107GspQueryFeatures610(nullptr, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &feat) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107EventTriggerSw610(nullptr, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 15. Null workspace refused cleanly!
    checkBool("null workspace refused cleanly",
              nvGa107GspQueryRmHeapStats610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, nullptr, &hs) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107EventSetNotification610(&rm.sess, &rm.core, NV_GA107_NOTIF_SW, 1u, &io, &timing, &budget, rm.shared.data(), cap, nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 16. ASCII version sanitizer replaces control chars cleanly!
    const unsigned char rawV[64] = {'6', '1', 0x0au, '0', 0};
    char cleanV[64] = {};
    nvGa107CopyAsciiVersion64(rawV, cleanV);
    checkBool("nvGa107CopyAsciiVersion64 replaces control bytes with '?'", std::strcmp(cleanV, "61?0") == 0);

    // 17. Peak heap > managedBytes fails closed even if current <= managedBytes!
    rm.peakAllocBytes = 80ull * 1024ull * 1024ull;
    checkBool("peakAllocBytes > managedBytes fails closed",
              nvGa107GspQueryRmHeapStats610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &hs) == NV_GSP_RM610_ERR_WIRE_FORMAT);
    rm.peakAllocBytes = 24ull * 1024ull * 1024ull;

    // 18. Optional null configuredCountOut accepted by nvGa107EventConfigureCoreDriverSet610!
    checkBool("optional null configuredCountOut accepted cleanly",
              nvGa107EventConfigureCoreDriverSet610(&rm.sess, &rm.core, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_OK);

    // 19. Notifier index constants match cl2080_notification.h!
    checkBool("notifier indices match cl2080_notification.h (0/4/12/23/33/37/192/200)",
              NV_GA107_NOTIF_SW == 0u && NV_GA107_NOTIF_THERMAL_HW == 4u &&
              NV_GA107_NOTIF_GRAPHICS == 12u && NV_GA107_NOTIF_CE0 == 23u &&
              NV_GA107_NOTIF_PSTATE_CHANGE == 33u && NV_GA107_NOTIF_RC_ERROR == 37u &&
              NV_GA107_NOTIF_GPU_RECOVERY_ACTION == 192u && NV_GA107_NOTIF_MAXCOUNT == 200u);

    // 20. Verified LP64 wire payload sizes (20 / 72 / 88 B) pinned!
    checkBool("verified ctrl2080event/gsp LP64 sizes (20/72/88 B) pinned",
              NV_GA107_EVENT_SET_NOTIF_PARAMS_BYTES == 20u &&
              NV_GA107_GSP_FEATURES_PARAMS_BYTES == 72u &&
              NV_GA107_GSP_RM_HEAP_STATS_PARAMS_BYTES == 88u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
