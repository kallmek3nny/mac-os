// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107ExtendedProbe610.hpp:
//   - Full 8-stage extended live silicon audit across all 7 discovery headers
//   - Deterministic classification of READY_FULL_ACCEL vs all 5 DEGRADED & FATAL verdicts
//   - Optional VASpace (Stage 7), Core Events (Stage 8), and OEM Board InfoROM handling!
#include "NVGa107ExtendedProbe610.hpp"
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

struct ExtProbeRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    NVGspRmCoreHandles610 core = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;

    NVU32 simType = 0u;
    bool drop3dClass = false, dropGraphicsEngine = false, dropSem64 = false;
    NVGspWprU64 gspHeapAlloc = 16ull * 1024ull * 1024ull;
    NVU32 rcErrCount = 0u;
    bool wpr2On = true;
    bool oemNotSupported = false;
    NVU32 failCmd = 0u;

    ExtProbeRmSim()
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
                rmStatus = 0x56u; // NV_ERR_NOT_SUPPORTED
            } else if (cmd == NV2080_CTRL_CMD_GPU_GET_SIMULATION_INFO_610) {
                put32(p, simType);
            } else if (cmd == NV2080_CTRL_CMD_GPU_GET_ENGINES_V2_610) {
                NVU32 cnt = 0u;
                if (!dropGraphicsEngine) put32(p + 4u + (cnt++) * 4u, NV_GA107_ENG_GRAPHICS);
                put32(p + 4u + (cnt++) * 4u, NV_GA107_ENG_COPY0);
                put32(p + 4u + (cnt++) * 4u, NV_GA107_ENG_COPY1);
                put32(p + 4u + (cnt++) * 4u, NV_GA107_ENG_NVDEC0);
                put32(p + 4u + (cnt++) * 4u, NV_GA107_ENG_SEC2);
                put32(p, cnt);
            } else if (cmd == NV2080_CTRL_CMD_GPU_GET_FERMI_GPC_INFO_610) {
                put32(p, 0x3u);
            } else if (cmd == NV2080_CTRL_CMD_GPU_GET_FERMI_TPC_INFO_610 || cmd == NV2080_CTRL_CMD_GPU_GET_FERMI_ZCULL_INFO_610) {
                put32(p + 4u, 0x1fu);
            } else if (cmd == NV2080_CTRL_CMD_GPU_GET_OEM_BOARD_INFO_610) {
                if (oemNotSupported) rmStatus = 0x56u;
                else { put32(p, 0x20220615u); std::memcpy(p + 4u, "RTX 3050 Mobile", 15u); p[44u] = 'S'; p[94u] = 'P'; }
            } else if (cmd == NV0080_CTRL_CMD_GPU_GET_CLASSLIST_V2_610) {
                const NVU32 cls[8] = {
                    0xc797u, 0xc7c0u, 0xc7b5u, 0x902du, 0xc56fu, 0xa06cu, 0x90f1u, 0xc561u
                };
                NVU32 n = 0u;
                for (NVU32 i = 0u; i < 8u; ++i) {
                    if (drop3dClass && cls[i] == 0xc797u) continue;
                    put32(p + 4u + (n++) * 4u, cls[i]);
                }
                put32(p, n);
            } else if (cmd == NV0080_CTRL_CMD_GPU_GET_NUM_SUBDEVICES_610) {
                put32(p, 1u);
            } else if (cmd == NV0080_CTRL_CMD_GPU_GET_BRAND_CAPS_610) {
                put32(p, 0u);
            } else if (cmd == NV0080_CTRL_CMD_FIFO_GET_CAPS_V2_610) {
                p[0u] = 0x03u; p[1u] = 0x05u;
            } else if (cmd == NV0080_CTRL_CMD_FIFO_GET_ENGINE_CTX_PROPS_610) {
                put32(p + 4u, 256u); put32(p + 8u, 65536u);
            } else if (cmd == NV0080_CTRL_CMD_FIFO_GET_LATENCY_BUF_SIZE_610) {
                put32(p + 4u, 64u); put32(p + 8u, 256u);
            } else if (cmd == NV2080_CTRL_CMD_GSP_GET_FEATURES_610) {
                put32(p, 1u); p[4u] = 1u; p[5u] = 1u; std::memcpy(p + 6u, "610.57.04-GA107", 15u);
            } else if (cmd == NV2080_CTRL_CMD_GSP_GET_RM_HEAP_STATS_610) {
                const NVGspWprU64 mgd = 64ull * 1024ull * 1024ull;
                put64(p + 8u, mgd); put64(p + 16u, mgd - gspHeapAlloc);
                put64(p + 24u, gspHeapAlloc); put64(p + 32u, gspHeapAlloc); put32(p + 48u, 500u);
                put64(p + 56u, gspHeapAlloc); put64(p + 64u, gspHeapAlloc); put32(p + 80u, 600u);
            } else if (cmd == NV2080_CTRL_CMD_GR_GET_ZCULL_INFO_610) {
                put32(p + 0u, 16u); put32(p + 4u, 32u); put32(p + 8u, 1024u);
                put32(p + 12u, 4096u); put32(p + 16u, 32u); put32(p + 20u, 32u);
                put32(p + 24u, 64u); put32(p + 28u, 62u); put32(p + 32u, 64u); put32(p + 36u, 64u);
            } else if (cmd == NV2080_CTRL_CMD_PERF_GET_POWERSTATE_610) {
                put32(p, NV_GA107_POWER_SOURCE_AC);
            } else if (cmd == NV2080_CTRL_CMD_FB_GET_SEM_SURFACE_LAYOUT_610) {
                put64(p + 0u, 16ull); put64(p + 8u, 32ull); put64(p + 16u, 64ull);
                put32(p + 24u, NV_GA107_SEM_CAP_MONITORED_FENCE | (dropSem64 ? 0u : NV_GA107_SEM_CAP_64BIT_SEMAPHORES));
            } else if (cmd == NV2080_CTRL_CMD_FB_GET_STATIC_BAR1_INFO_610) {
                p[0u] = 1u; p[1u] = 1u; put64(p + 8u, 0ull); put64(p + 16u, 256ull * 1024ull * 1024ull);
            } else if (cmd == NV2080_CTRL_CMD_FB_GET_WPR_REGION_INFO_610) {
                put64(p + 16u, wpr2On ? 0xf0000000ull : 0ull);
                put64(p + 24u, wpr2On ? 0xfc000000ull : 0ull);
                put64(p + 32u, wpr2On ? 0xf0000000ull : 0ull);
            } else if (cmd == NV2080_CTRL_CMD_RC_GET_ERROR_COUNT_610) {
                put32(p, rcErrCount);
            } else if (cmd == NV2080_CTRL_CMD_RC_GET_WATCHDOG_INFO_610) {
                put32(p, NV_GA107_WD_FLAG_RUNNING | NV_GA107_WD_FLAG_INITIALIZED);
            } else if (cmd == NV2080_CTRL_CMD_GET_RC_RECOVERY_610) {
                put32(p, 1u);
            } else if (cmd == NV90F1_CTRL_CMD_VASPACE_GET_HOST_RM_MANAGED_SIZE_610) {
                put64(p + 8u, 128ull);
            } else if (cmd == NV90F1_CTRL_CMD_VASPACE_GET_VAS_HEAP_INFO_610) {
                put64(p + 8u, 480ull << 30); put64(p + 16u, 512ull << 30);
                put64(p + 24u, 0x100000000ull); put64(p + 32u, 256ull << 30);
                put64(p + 40u, 476ull << 30); put32(p + 48u, 8u);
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

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<ExtProbeRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<ExtProbeRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<ExtProbeRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

int main()
{
    ExtProbeRmSim rm;
    auto ws = std::make_unique<NVGa107ExtendedProbeWorkspace610>();
    const auto io = rm.io(); const auto timing = rm.timing(); const auto budget = ExtProbeRmSim::budget();
    const NVU32 cap = static_cast<NVU32>(rm.shared.size());

    // 1. Full 8-stage healthy GA107 audit produces READY_FULL_ACCEL & sets all 8 stage bits!
    const NVGa107ExtendedAuditOptions610 fullOpts = { 0xc1d00040u, true, true };
    NVGa107ExtendedAuditReport610 rep = {};
    checkBool("full 8-stage GA107 extended audit completes with READY_FULL_ACCEL (0xff stages)",
              nvGa107RunExtendedSiliconAudit610(&rm.sess, &rm.core, &fullOpts, &io, &timing, &budget,
                                                rm.shared.data(), cap, ws.get(), &rep) == NV_GSP_RM610_OK &&
              rep.completedStagesMask == 0xffu &&
              rep.verdict == NV_GA107_EXT_VERDICT_READY_FULL_ACCEL &&
              rep.isLiveSilicon && rep.floorplan.totalTpcCount == 10u &&
              rep.classAudit.allRequiredGa107Present && rep.wprInfo.wpr2Active &&
              rep.subscribedCoreEventsCount == 5u && rep.hostRmManagedVaMiB == 128ull);

    // 2. OEM board InfoROM returning NOT_SUPPORTED is non-fatal (consumer laptops may omit InfoROM OEM)!
    rm.oemNotSupported = true;
    checkBool("missing optional InfoROM OEM board object stays READY_FULL_ACCEL",
              nvGa107RunExtendedSiliconAudit610(&rm.sess, &rm.core, &fullOpts, &io, &timing, &budget,
                                                rm.shared.data(), cap, ws.get(), &rep) == NV_GSP_RM610_OK &&
              rep.verdict == NV_GA107_EXT_VERDICT_READY_FULL_ACCEL && !rep.oemBoard.valid);
    rm.oemNotSupported = false;

    // 3. Skipping optional Stages 7 & 8 (hVaspace=0, subscribeCoreEvents=false) completes stages 0x3f -> READY!
    const NVGa107ExtendedAuditOptions610 coreOpts = { 0u, false, false };
    checkBool("mandatory 6-stage audit (skipping optional Stages 7/8) completes with READY_FULL_ACCEL",
              nvGa107RunExtendedSiliconAudit610(&rm.sess, &rm.core, &coreOpts, &io, &timing, &budget,
                                                rm.shared.data(), cap, ws.get(), &rep) == NV_GSP_RM610_OK &&
              rep.completedStagesMask == 0x3fu && rep.verdict == NV_GA107_EXT_VERDICT_READY_FULL_ACCEL);

    // 4. Missing 0xC797 class produces DEGRADED_MISSING_CLASSES!
    rm.drop3dClass = true;
    checkBool("missing 0xC797 hardware class classifies as DEGRADED_MISSING_CLASSES",
              nvGa107RunExtendedSiliconAudit610(&rm.sess, &rm.core, &coreOpts, &io, &timing, &budget,
                                                rm.shared.data(), cap, ws.get(), &rep) == NV_GSP_RM610_OK &&
              rep.verdict == NV_GA107_EXT_VERDICT_DEGRADED_MISSING_CLASSES);
    rm.drop3dClass = false;

    // 5. Simulation environment (FMODEL = 3) produces DEGRADED_SIMULATION!
    rm.simType = 3u;
    checkBool("FMODEL simulation type classifies as DEGRADED_SIMULATION",
              nvGa107RunExtendedSiliconAudit610(&rm.sess, &rm.core, &coreOpts, &io, &timing, &budget,
                                                rm.shared.data(), cap, ws.get(), &rep) == NV_GSP_RM610_OK &&
              rep.verdict == NV_GA107_EXT_VERDICT_DEGRADED_SIMULATION);
    rm.simType = 0u;

    // 6. Inactive WPR2 produces DEGRADED_WPR2_INACTIVE!
    rm.wpr2On = false;
    checkBool("inactive WPR2 carveout classifies as DEGRADED_WPR2_INACTIVE",
              nvGa107RunExtendedSiliconAudit610(&rm.sess, &rm.core, &coreOpts, &io, &timing, &budget,
                                                rm.shared.data(), cap, ws.get(), &rep) == NV_GSP_RM610_OK &&
              rep.verdict == NV_GA107_EXT_VERDICT_DEGRADED_WPR2_INACTIVE);
    rm.wpr2On = true;

    // 7. >=85% GSP-RM heap utilization produces DEGRADED_GSP_HEAP_PRESSURE!
    rm.gspHeapAlloc = 58ull * 1024ull * 1024ull;
    checkBool("high GSP heap pressure (>=85%) classifies as DEGRADED_GSP_HEAP_PRESSURE",
              nvGa107RunExtendedSiliconAudit610(&rm.sess, &rm.core, &coreOpts, &io, &timing, &budget,
                                                rm.shared.data(), cap, ws.get(), &rep) == NV_GSP_RM610_OK &&
              rep.verdict == NV_GA107_EXT_VERDICT_DEGRADED_GSP_HEAP_PRESSURE);
    rm.gspHeapAlloc = 16ull * 1024ull * 1024ull;

    // 8. Non-zero RC error count produces DEGRADED_RC_ERRORS_PENDING!
    rm.rcErrCount = 2u;
    checkBool("pending RC errors (>0) classify as DEGRADED_RC_ERRORS_PENDING",
              nvGa107RunExtendedSiliconAudit610(&rm.sess, &rm.core, &coreOpts, &io, &timing, &budget,
                                                rm.shared.data(), cap, ws.get(), &rep) == NV_GSP_RM610_OK &&
              rep.verdict == NV_GA107_EXT_VERDICT_DEGRADED_RC_ERRORS_PENDING);
    rm.rcErrCount = 0u;

    // 9. Missing GR engine classifies as FAILED_FATAL!
    rm.dropGraphicsEngine = true;
    checkBool("missing GR0 engine classifies as FAILED_FATAL",
              nvGa107RunExtendedSiliconAudit610(&rm.sess, &rm.core, &coreOpts, &io, &timing, &budget,
                                                rm.shared.data(), cap, ws.get(), &rep) == NV_GSP_RM610_OK &&
              rep.verdict == NV_GA107_EXT_VERDICT_FAILED_FATAL);
    rm.dropGraphicsEngine = false;

    // 10. Missing 64-bit semaphore support classifies as FAILED_FATAL!
    rm.dropSem64 = true;
    checkBool("missing 64-bit timeline semaphore support classifies as FAILED_FATAL",
              nvGa107RunExtendedSiliconAudit610(&rm.sess, &rm.core, &coreOpts, &io, &timing, &budget,
                                                rm.shared.data(), cap, ws.get(), &rep) == NV_GSP_RM610_OK &&
              rep.verdict == NV_GA107_EXT_VERDICT_FAILED_FATAL);
    rm.dropSem64 = false;

    // 11. Failure in Stage 1 (GET_ENGINES_V2) stops immediately & records failedStageBit = STAGE_TOPOLOGY_BOARD!
    rm.failCmd = NV2080_CTRL_CMD_GPU_GET_ENGINES_V2_610;
    checkBool("Stage 1 failure stops immediately and records failedStageBit = TOPOLOGY_BOARD",
              nvGa107RunExtendedSiliconAudit610(&rm.sess, &rm.core, &coreOpts, &io, &timing, &budget,
                                                rm.shared.data(), cap, ws.get(), &rep) != NV_GSP_RM610_OK &&
              rep.failedStageBit == NV_GA107_EXT_STAGE_TOPOLOGY_BOARD &&
              rep.verdict == NV_GA107_EXT_VERDICT_FAILED_FATAL);

    // 12. Failure in Stage 2 (CLASSLIST_V2) records failedStageBit = CLASSLIST_FIFO!
    rm.failCmd = NV0080_CTRL_CMD_GPU_GET_CLASSLIST_V2_610;
    checkBool("Stage 2 failure records failedStageBit = CLASSLIST_FIFO",
              nvGa107RunExtendedSiliconAudit610(&rm.sess, &rm.core, &coreOpts, &io, &timing, &budget,
                                                rm.shared.data(), cap, ws.get(), &rep) != NV_GSP_RM610_OK &&
              rep.failedStageBit == NV_GA107_EXT_STAGE_CLASSLIST_FIFO);

    // 13. Failure in Stage 3 (GSP_GET_FEATURES) records failedStageBit = GSP_HEAP!
    rm.failCmd = NV2080_CTRL_CMD_GSP_GET_FEATURES_610;
    checkBool("Stage 3 failure records failedStageBit = GSP_HEAP",
              nvGa107RunExtendedSiliconAudit610(&rm.sess, &rm.core, &coreOpts, &io, &timing, &budget,
                                                rm.shared.data(), cap, ws.get(), &rep) != NV_GSP_RM610_OK &&
              rep.failedStageBit == NV_GA107_EXT_STAGE_GSP_HEAP);

    // 14. Failure in Stage 4 (GR_GET_ZCULL_INFO) records failedStageBit = ZCULL_GEOM!
    rm.failCmd = NV2080_CTRL_CMD_GR_GET_ZCULL_INFO_610;
    checkBool("Stage 4 failure records failedStageBit = ZCULL_GEOM",
              nvGa107RunExtendedSiliconAudit610(&rm.sess, &rm.core, &coreOpts, &io, &timing, &budget,
                                                rm.shared.data(), cap, ws.get(), &rep) != NV_GSP_RM610_OK &&
              rep.failedStageBit == NV_GA107_EXT_STAGE_ZCULL_GEOM);

    // 15. Failure in Stage 5 (FB_GET_WPR_REGION_INFO) records failedStageBit = PERF_BAR1_WPR!
    rm.failCmd = NV2080_CTRL_CMD_FB_GET_WPR_REGION_INFO_610;
    checkBool("Stage 5 failure records failedStageBit = PERF_BAR1_WPR",
              nvGa107RunExtendedSiliconAudit610(&rm.sess, &rm.core, &coreOpts, &io, &timing, &budget,
                                                rm.shared.data(), cap, ws.get(), &rep) != NV_GSP_RM610_OK &&
              rep.failedStageBit == NV_GA107_EXT_STAGE_PERF_BAR1_WPR);

    // 16. Failure in Stage 6 (RC_GET_WATCHDOG_INFO) records failedStageBit = RC_WATCHDOG!
    rm.failCmd = NV2080_CTRL_CMD_RC_GET_WATCHDOG_INFO_610;
    checkBool("Stage 6 failure records failedStageBit = RC_WATCHDOG",
              nvGa107RunExtendedSiliconAudit610(&rm.sess, &rm.core, &coreOpts, &io, &timing, &budget,
                                                rm.shared.data(), cap, ws.get(), &rep) != NV_GSP_RM610_OK &&
              rep.failedStageBit == NV_GA107_EXT_STAGE_RC_WATCHDOG);

    // 17. Failure in optional Stage 7 (VAS_HEAP_INFO) when requested records failedStageBit = VASPACE_HEAP!
    rm.failCmd = NV90F1_CTRL_CMD_VASPACE_GET_VAS_HEAP_INFO_610;
    checkBool("Stage 7 failure when hVaspace!=0 records failedStageBit = VASPACE_HEAP",
              nvGa107RunExtendedSiliconAudit610(&rm.sess, &rm.core, &fullOpts, &io, &timing, &budget,
                                                rm.shared.data(), cap, ws.get(), &rep) != NV_GSP_RM610_OK &&
              rep.failedStageBit == NV_GA107_EXT_STAGE_VASPACE_HEAP);
    rm.failCmd = 0u;

    // 18. Read-only IO fails closed on Stage 1!
    auto roIo = io; roIo.allowWrites = false;
    checkBool("allowWrites=false fails closed immediately at Stage 1",
              nvGa107RunExtendedSiliconAudit610(&rm.sess, &rm.core, &coreOpts, &roIo, &timing, &budget,
                                                rm.shared.data(), cap, ws.get(), &rep) != NV_GSP_RM610_OK &&
              rep.completedStagesMask == 0u);

    // 19. Null report classifier returns FAILED_FATAL; null args refused!
    checkBool("null report/options/workspace/output pointers refused cleanly",
              nvGa107ClassifyExtendedAudit610(nullptr) == NV_GA107_EXT_VERDICT_FAILED_FATAL &&
              nvGa107RunExtendedSiliconAudit610(&rm.sess, &rm.core, nullptr, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &rep) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107RunExtendedSiliconAudit610(&rm.sess, &rm.core, &coreOpts, &io, &timing, &budget, rm.shared.data(), cap, nullptr, &rep) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107RunExtendedSiliconAudit610(&rm.sess, &rm.core, &coreOpts, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 20. Unallocated device handle refused cleanly!
    auto noDev = rm.core; noDev.deviceAllocated = false;
    checkBool("unallocated device handle refused with ERR_ARGUMENT",
              nvGa107RunExtendedSiliconAudit610(&rm.sess, &noDev, &coreOpts, &io, &timing, &budget,
                                                rm.shared.data(), cap, ws.get(), &rep) == NV_GSP_RM610_ERR_ARGUMENT);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
