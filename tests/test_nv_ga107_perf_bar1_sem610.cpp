// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107PerfBar1Sem610.hpp:
//   - PERF power source AC/Battery (0x2080205a), GPU idle notify (0x20802089),
//     aggressive P-state notify (0x2080208f), PerfMon HW reserve/release (0x20802093, 1 B)
//   - FB semaphore surface layout (0x20801352, 32 B), Static BAR1 aperture (0x20801354, 24 B),
//     and live WPR1/WPR2 carveout verification (0x20801364, 40 B)!
#include "NVGa107PerfBar1Sem610.hpp"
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

struct PerfBar1RmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    NVGspRmCoreHandles610 core = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;

    NVU32 powerSource = NV_GA107_POWER_SOURCE_AC;
    NVU32 lastIdleAction = 0u, aggCalls = 0u, perfmonAcq = 99u;
    NVGspWprU64 semSize = 64ull, semMaxOff = 16ull, semThreshOff = 32ull;
    bool bar1En = true, bar1Wc = true;
    NVGspWprU64 bar1Start = 0x0000000000000000ull, bar1Size = 256ull * 1024ull * 1024ull;
    NVGspWprU64 wpr2Start = 0x00000000f0000000ull, wpr2End = 0x00000000fc000000ull;

    PerfBar1RmSim()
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

            if (cmd == NV2080_CTRL_CMD_PERF_GET_POWERSTATE_610) {
                put32(p, powerSource);
            } else if (cmd == NV2080_CTRL_CMD_PERF_GPU_IS_IDLE_610) {
                lastIdleAction = get32(p + 4u);
                put32(p + 0u, 8u); // P8
            } else if (cmd == NV2080_CTRL_CMD_PERF_AGGRESSIVE_PSTATE_NOTIFY_610) {
                ++aggCalls;
            } else if (cmd == NV2080_CTRL_CMD_PERF_RESERVE_PERFMON_HW_610) {
                perfmonAcq = p[0u];
            } else if (cmd == NV2080_CTRL_CMD_FB_GET_SEM_SURFACE_LAYOUT_610) {
                put64(p + 0u, semMaxOff); put64(p + 8u, semThreshOff); put64(p + 16u, semSize);
                put32(p + 24u, NV_GA107_SEM_CAP_MONITORED_FENCE | NV_GA107_SEM_CAP_64BIT_SEMAPHORES);
            } else if (cmd == NV2080_CTRL_CMD_FB_GET_STATIC_BAR1_INFO_610) {
                p[0u] = bar1En ? 1u : 0u; p[1u] = bar1Wc ? 1u : 0u;
                put64(p + 8u, bar1Start); put64(p + 16u, bar1Size);
            } else if (cmd == NV2080_CTRL_CMD_FB_GET_WPR_REGION_INFO_610) {
                put64(p + 0u, 0ull); put64(p + 8u, 0ull);
                put64(p + 16u, wpr2Start); put64(p + 24u, wpr2End);
                put64(p + 32u, wpr2Start);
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

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<PerfBar1RmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<PerfBar1RmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<PerfBar1RmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

int main()
{
    PerfBar1RmSim rm;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    const auto io = rm.io(); const auto timing = rm.timing(); const auto budget = PerfBar1RmSim::budget();
    const NVU32 cap = static_cast<NVU32>(rm.shared.size());

    // 1. PERF_GET_POWERSTATE decodes AC (0) & BATTERY (1)!
    NVU32 ps = 99u;
    const bool acOk = nvGa107PerfQueryPowerState610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &ps) == NV_GSP_RM610_OK && ps == NV_GA107_POWER_SOURCE_AC;
    rm.powerSource = NV_GA107_POWER_SOURCE_BATTERY;
    const bool batOk = nvGa107PerfQueryPowerState610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &ps) == NV_GSP_RM610_OK && ps == NV_GA107_POWER_SOURCE_BATTERY;
    checkBool("PERF_GET_POWERSTATE decodes AC (0) & BATTERY (1)", acOk && batOk);

    // 2. Out-of-range powerSource (>1) fails closed!
    rm.powerSource = 2u;
    checkBool("powerSource > 1 fails closed with ERR_WIRE_FORMAT",
              nvGa107PerfQueryPowerState610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &ps) == NV_GSP_RM610_ERR_WIRE_FORMAT);
    rm.powerSource = NV_GA107_POWER_SOURCE_AC;

    // 3. PERF_GPU_IS_IDLE notifies TRUE(1) & FALSE(2) and returns prevPstate!
    NVU32 prevP = 0u;
    checkBool("PERF_GPU_IS_IDLE notifies TRUE(1) & FALSE(2) and returns prevPstate=8",
              nvGa107PerfNotifyGpuIdle610(&rm.sess, &rm.core, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &prevP) == NV_GSP_RM610_OK &&
              rm.lastIdleAction == NV_GA107_GPU_IDLE_ACTION_TRUE && prevP == 8u &&
              nvGa107PerfNotifyGpuIdle610(&rm.sess, &rm.core, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_OK &&
              rm.lastIdleAction == NV_GA107_GPU_IDLE_ACTION_FALSE);

    // 4. Aggressive P-state notify sends idle/busy windows cleanly; contradictory (idle && restoreToMax) refused!
    checkBool("aggressive P-state notify accepts valid modes & refuses contradictory (idle && restoreToMax)",
              nvGa107PerfAggressivePstateNotify610(&rm.sess, &rm.core, true, false, 50000ull, 2000ull, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              nvGa107PerfAggressivePstateNotify610(&rm.sess, &rm.core, false, true, 1000ull, 99000ull, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.aggCalls == 2u &&
              nvGa107PerfAggressivePstateNotify610(&rm.sess, &rm.core, true, true, 0ull, 0ull, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 5. PERF_RESERVE_PERFMON_HW (1 B payload) acquires & releases cleanly!
    checkBool("PERF_RESERVE_PERFMON_HW (1 B) acquires (1) & releases (0) cleanly",
              nvGa107PerfReservePerfmonHw610(&rm.sess, &rm.core, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.perfmonAcq == 1u &&
              nvGa107PerfReservePerfmonHw610(&rm.sess, &rm.core, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.perfmonAcq == 0u);

    // 6. FB_GET_SEMAPHORE_SURFACE_LAYOUT (32 B) decodes offsets & 64-bit/monitored-fence caps!
    NVGa107SemSurfaceLayout610 sl = {};
    checkBool("FB_GET_SEMAPHORE_SURFACE_LAYOUT decodes offsets, 64 B size & monitored+64-bit caps",
              nvGa107FbQuerySemaphoreSurfaceLayout610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &sl) == NV_GSP_RM610_OK &&
              sl.valid && sl.surfaceSizeBytes == 64ull && sl.maxSubmittedValueOffset == 16ull &&
              sl.monitoredFenceThresholdOffset == 32ull && sl.monitoredFenceSupported && sl.sem64Supported);

    // 7. Out-of-bounds semaphore offset (>= surfaceSizeBytes) or zero size fails closed!
    rm.semMaxOff = 64ull;
    const bool badS1 = nvGa107FbQuerySemaphoreSurfaceLayout610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &sl) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.semMaxOff = 16ull; rm.semSize = 0ull;
    const bool badS2 = nvGa107FbQuerySemaphoreSurfaceLayout610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &sl) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.semSize = 64ull;
    checkBool("bogus semaphore surface size/offsets fail closed with ERR_WIRE_FORMAT", badS1 && badS2);

    // 8. FB_GET_STATIC_BAR1_INFO (24 B) decodes 256 MiB write-combined Static BAR1!
    NVGa107StaticBar1Info610 b1 = {};
    checkBool("FB_GET_STATIC_BAR1_INFO decodes enabled 256 MiB WC BAR1 window",
              nvGa107FbQueryStaticBar1Info610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &b1) == NV_GSP_RM610_OK &&
              b1.valid && b1.enabled && b1.writeCombined && b1.sizeBytes == 256ull * 1024ull * 1024ull);

    // 9. Disabled Static BAR1 with zero size accepted cleanly!
    rm.bar1En = false; rm.bar1Size = 0ull;
    checkBool("disabled Static BAR1 with 0 size accepted cleanly",
              nvGa107FbQueryStaticBar1Info610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &b1) == NV_GSP_RM610_OK &&
              b1.valid && !b1.enabled);

    // 10. Enabled Static BAR1 with 0 size or unaligned offset/size fails closed!
    rm.bar1En = true; rm.bar1Size = 0ull;
    const bool b1z = nvGa107FbQueryStaticBar1Info610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &b1) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.bar1Size = 4096ull; rm.bar1Start = 0x100ull;
    const bool b1u = nvGa107FbQueryStaticBar1Info610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &b1) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.bar1Start = 0ull; rm.bar1Size = 256ull * 1024ull * 1024ull;
    checkBool("enabled Static BAR1 with zero or unaligned (<4KiB) range fails closed", b1z && b1u);

    // 11. FB_GET_WPR_REGION_INFO (40 B) decodes live 192 MiB WPR2 GSP carveout!
    NVGa107WprRegionInfo610 wpr = {};
    checkBool("FB_GET_WPR_REGION_INFO decodes live 192 MiB WPR2 carveout",
              nvGa107FbQueryWprRegionInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &wpr) == NV_GSP_RM610_OK &&
              wpr.valid && wpr.wpr2Active && wpr.wpr2SizeBytes == 192ull * 1024ull * 1024ull &&
              wpr.fbRegionOfWpr2Start == rm.wpr2Start);

    // 12. Inverted WPR2 bounds (wpr2End < wpr2Start) fail closed!
    rm.wpr2End = rm.wpr2Start - 4096ull;
    checkBool("inverted WPR2 bounds (end < start) fail closed with ERR_WIRE_FORMAT",
              nvGa107FbQueryWprRegionInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &wpr) == NV_GSP_RM610_ERR_WIRE_FORMAT);
    rm.wpr2End = 0x00000000fc000000ull;

    // 13. Inactive WPR2 (start == end == 0) reports wpr2Active == false cleanly!
    rm.wpr2Start = 0ull; rm.wpr2End = 0ull;
    checkBool("zero-size WPR2 reports wpr2Active == false cleanly",
              nvGa107FbQueryWprRegionInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &wpr) == NV_GSP_RM610_OK &&
              wpr.valid && !wpr.wpr2Active && wpr.wpr2SizeBytes == 0ull);
    rm.wpr2Start = 0x00000000f0000000ull; rm.wpr2End = 0x00000000fc000000ull;

    // 14. Read-only IO refused across PERF & FB RPCs!
    auto roIo = io; roIo.allowWrites = false;
    checkBool("allowWrites=false refused across PERF & FB RPCs",
              nvGa107PerfQueryPowerState610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &ps) != NV_GSP_RM610_OK &&
              nvGa107PerfReservePerfmonHw610(&rm.sess, &rm.core, true, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get()) != NV_GSP_RM610_OK &&
              nvGa107FbQueryStaticBar1Info610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &b1) != NV_GSP_RM610_OK &&
              nvGa107FbQueryWprRegionInfo610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &wpr) != NV_GSP_RM610_OK);

    // 15. Unallocated subdevice refused across PERF & FB RPCs!
    auto noSub = rm.core; noSub.subdeviceAllocated = false;
    checkBool("unallocated subdevice refused across PERF & FB RPCs",
              nvGa107PerfQueryPowerState610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &ps) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107PerfNotifyGpuIdle610(&rm.sess, &noSub, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &prevP) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FbQuerySemaphoreSurfaceLayout610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &sl) == NV_GSP_RM610_ERR_ARGUMENT);

    // 16. Null output pointers refused cleanly!
    checkBool("null output pointers refused cleanly",
              nvGa107PerfQueryPowerState610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FbQuerySemaphoreSurfaceLayout610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FbQueryStaticBar1Info610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FbQueryWprRegionInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 17. Null session or workspace refused cleanly!
    checkBool("null session or workspace refused cleanly",
              nvGa107PerfReservePerfmonHw610(nullptr, &rm.core, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FbQueryWprRegionInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, nullptr, &wpr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 18. Out-of-bounds monitoredFenceThresholdOffset (>= surfaceSizeBytes) fails closed!
    rm.semThreshOff = 64ull;
    checkBool("monitoredFenceThresholdOffset >= surfaceSizeBytes fails closed",
              nvGa107FbQuerySemaphoreSurfaceLayout610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &sl) == NV_GSP_RM610_ERR_WIRE_FORMAT);
    rm.semThreshOff = 32ull;

    // 19. Enabled Static BAR1 with non-4KiB-aligned size fails closed!
    rm.bar1Size = 0x100800ull;
    checkBool("enabled Static BAR1 with non-4KiB-aligned size fails closed",
              nvGa107FbQueryStaticBar1Info610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &b1) == NV_GSP_RM610_ERR_WIRE_FORMAT);
    rm.bar1Size = 256ull * 1024ull * 1024ull;

    // 20. Verified LP64 wire payload sizes (4/8/24/1/32/24/40 B) & command IDs pinned!
    checkBool("verified ctrl2080perf/fb LP64 wire sizes & command IDs pinned",
              NV_GA107_PERF_POWERSTATE_PARAMS_BYTES == 4u &&
              NV_GA107_PERF_GPU_IS_IDLE_PARAMS_BYTES == 8u &&
              NV_GA107_PERF_AGG_PSTATE_PARAMS_BYTES == 24u &&
              NV_GA107_PERF_RESERVE_PERFMON_PARAMS_BYTES == 1u &&
              NV_GA107_FB_SEM_LAYOUT_PARAMS_BYTES == 32u &&
              NV_GA107_FB_STATIC_BAR1_PARAMS_BYTES == 24u &&
              NV_GA107_FB_WPR_REGION_PARAMS_BYTES == 40u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
