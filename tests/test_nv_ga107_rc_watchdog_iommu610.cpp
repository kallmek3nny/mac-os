// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107RcWatchdogIommu610.hpp:
//   - RC error count (0x20802205), multi-element 8200 B RC_GET_ERROR_V2 (0x20802213), clean history (0x20802207)
//   - Watchdog query (0x20802209) & DISABLE/ENABLE/RELEASE/SOFT_DISABLE controls
//   - RC recovery get/set (0x2080220e/d) & TDR GPU reset BEGIN/END (0x2080220f)
//   - NV0041 system-memory IOMMU GPU VAS map (0x00410122) & unmap (0x00410153) with 4KiB alignment check!
#include "NVGa107RcWatchdogIommu610.hpp"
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

struct RcIommuRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    NVGspRmCoreHandles610 core = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;

    NVU32 errCount = 3u, errRecSize = 128u;
    NVU32 wdFlags = NV_GA107_WD_FLAG_RUNNING | NV_GA107_WD_FLAG_INITIALIZED;
    NVU32 rcRecovery = 1u;
    NVU32 lastWdCmd = 0u, lastTdrCmd = 99u, lastTdrStatus = 99u;
    NVU32 lastMemHandle = 0u, lastMemSubdev = 0u, unmapCount = 0u;
    NVGspWprU64 iommuAddr = 0x0000000280400000ull;

    RcIommuRmSim()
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
            const NVU32 hObj = get32(r.data() + 4u);
            const NVU32 cmd = get32(r.data() + 8u);
            put32(r.data() + 12u, 0u);
            unsigned char *p = r.data() + NV_GSP_RM_CONTROL_610_HEADER_BYTES;

            if (cmd == NV2080_CTRL_CMD_RC_GET_ERROR_COUNT_610) {
                put32(p, errCount);
            } else if (cmd == NV2080_CTRL_CMD_RC_GET_ERROR_V2_610) {
                const NVU32 which = get32(p + 0u);
                put32(p + 4u, errRecSize);
                const NVU32 fill = (errRecSize <= NV_GA107_RC_ERROR_BUF_BYTES) ? errRecSize : 16u;
                for (NVU32 i = 0u; i < fill; ++i) p[8u + i] = static_cast<unsigned char>((which + i) & 0xffu);
            } else if (cmd == NV2080_CTRL_CMD_RC_SET_CLEAN_ERROR_HISTORY_610) {
                errCount = 0u;
            } else if (cmd == NV2080_CTRL_CMD_RC_GET_WATCHDOG_INFO_610) {
                put32(p, wdFlags);
            } else if (cmd == NV2080_CTRL_CMD_RC_DISABLE_WATCHDOG_610 ||
                       cmd == NV2080_CTRL_CMD_RC_ENABLE_WATCHDOG_610 ||
                       cmd == NV2080_CTRL_CMD_RC_RELEASE_WATCHDOG_REQUESTS_610 ||
                       cmd == NV2080_CTRL_CMD_RC_SOFT_DISABLE_WATCHDOG_610) {
                lastWdCmd = cmd;
                if (cmd == NV2080_CTRL_CMD_RC_DISABLE_WATCHDOG_610 || cmd == NV2080_CTRL_CMD_RC_SOFT_DISABLE_WATCHDOG_610)
                    wdFlags = NV_GA107_WD_FLAG_DISABLED | NV_GA107_WD_FLAG_INITIALIZED;
                else
                    wdFlags = NV_GA107_WD_FLAG_RUNNING | NV_GA107_WD_FLAG_INITIALIZED;
            } else if (cmd == NV2080_CTRL_CMD_GET_RC_RECOVERY_610) {
                put32(p, rcRecovery);
            } else if (cmd == NV2080_CTRL_CMD_SET_RC_RECOVERY_610) {
                rcRecovery = get32(p);
            } else if (cmd == NV2080_CTRL_CMD_TDR_SET_TIMEOUT_STATE_610) {
                lastTdrCmd = get32(p + 0u); lastTdrStatus = get32(p + 4u);
            } else if (cmd == NV0041_CTRL_CMD_MAP_MEMORY_FOR_GPU_ACCESS_610) {
                lastMemHandle = hObj; lastMemSubdev = get32(p + 0u);
                put64(p + 8u, iommuAddr);
            } else if (cmd == NV0041_CTRL_CMD_UNMAP_MEMORY_FOR_GPU_ACCESS_610) {
                lastMemHandle = hObj; lastMemSubdev = get32(p + 0u); ++unmapCount;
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

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<RcIommuRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<RcIommuRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<RcIommuRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

int main()
{
    RcIommuRmSim rm;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    auto rcWs = std::make_unique<NVGa107RcErrorWorkspace610>();
    const auto io = rm.io(); const auto timing = rm.timing(); const auto budget = RcIommuRmSim::budget();
    const NVU32 cap = static_cast<NVU32>(rm.shared.size());

    // 1. RC_GET_ERROR_COUNT returns 3 recorded RC errors!
    NVU32 ec = 0u;
    checkBool("RC_GET_ERROR_COUNT returns 3 recorded RC errors",
              nvGa107RcQueryErrorCount610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &ec) == NV_GSP_RM610_OK &&
              ec == 3u);

    // 2. Multi-element 8200 B RC_GET_ERROR_V2 fetches 128-byte record for index 2!
    unsigned char rec[256] = {};
    NVU32 recSz = 0u, copied = 0u;
    checkBool("multi-element 8200 B RC_GET_ERROR_V2 copies exact 128 B record for buffer 2",
              nvGa107RcGetErrorV2610(&rm.sess, &rm.core, 2u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), rcWs.get(),
                                     rec, sizeof(rec), &recSz, &copied) == NV_GSP_RM610_OK &&
              recSz == 128u && copied == 128u && rec[0] == 2u && rec[127] == 129u);

    // 3. Partial caller buffer truncates safely while reporting full recordSizeOut!
    unsigned char smallRec[16] = {};
    checkBool("RC_GET_ERROR_V2 truncates safely to 16 B caller cap while reporting full 128 B recordSize",
              nvGa107RcGetErrorV2610(&rm.sess, &rm.core, 1u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), rcWs.get(),
                                     smallRec, sizeof(smallRec), &recSz, &copied) == NV_GSP_RM610_OK &&
              recSz == 128u && copied == 16u && smallRec[0] == 1u);

    // 4. Bogus firmware outputRecordSize > 8192 fails closed (ERR_WIRE_FORMAT)!
    rm.errRecSize = NV_GA107_RC_ERROR_BUF_BYTES + 4u;
    checkBool("outputRecordSize > 8192 fails closed with ERR_WIRE_FORMAT",
              nvGa107RcGetErrorV2610(&rm.sess, &rm.core, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), rcWs.get(),
                                     rec, sizeof(rec), &recSz, &copied) == NV_GSP_RM610_ERR_WIRE_FORMAT);
    rm.errRecSize = 128u;

    // 5. RC_SET_CLEAN_ERROR_HISTORY clears error count back to 0!
    checkBool("RC_SET_CLEAN_ERROR_HISTORY clears error count to 0",
              nvGa107RcCleanErrorHistory610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              nvGa107RcQueryErrorCount610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &ec) == NV_GSP_RM610_OK &&
              ec == 0u);

    // 6. RC_GET_WATCHDOG_INFO decodes RUNNING + INITIALIZED!
    NVGa107RcWatchdogInfo610 wd = {};
    checkBool("RC_GET_WATCHDOG_INFO decodes running=true, initialized=true, disabled=false",
              nvGa107RcQueryWatchdogInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &wd) == NV_GSP_RM610_OK &&
              wd.valid && wd.running && wd.initialized && !wd.disabled);

    // 7. Watchdog DISABLE -> SOFT_DISABLE -> ENABLE -> RELEASE_REQUESTS round-trip cleanly!
    checkBool("all 4 watchdog control ops (DISABLE/SOFT_DISABLE/ENABLE/RELEASE) dispatch cleanly",
              nvGa107RcControlWatchdog610(&rm.sess, &rm.core, NV_GA107_WD_OP_DISABLE, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastWdCmd == NV2080_CTRL_CMD_RC_DISABLE_WATCHDOG_610 &&
              nvGa107RcQueryWatchdogInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &wd) == NV_GSP_RM610_OK &&
              wd.disabled && !wd.running &&
              nvGa107RcControlWatchdog610(&rm.sess, &rm.core, NV_GA107_WD_OP_SOFT_DISABLE, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastWdCmd == NV2080_CTRL_CMD_RC_SOFT_DISABLE_WATCHDOG_610 &&
              nvGa107RcControlWatchdog610(&rm.sess, &rm.core, NV_GA107_WD_OP_ENABLE, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastWdCmd == NV2080_CTRL_CMD_RC_ENABLE_WATCHDOG_610 &&
              nvGa107RcControlWatchdog610(&rm.sess, &rm.core, NV_GA107_WD_OP_RELEASE_REQUESTS, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastWdCmd == NV2080_CTRL_CMD_RC_RELEASE_WATCHDOG_REQUESTS_610);

    // 8. Invalid watchdog op (>3) refused!
    checkBool("invalid watchdog op (>3) refused with ERR_ARGUMENT",
              nvGa107RcControlWatchdog610(&rm.sess, &rm.core, 4u, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 9. RC recovery get/set toggles enabled <-> disabled cleanly!
    bool recEn = false;
    checkBool("RC recovery get/set toggles true -> false -> true cleanly",
              nvGa107RcGetRecoveryState610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &recEn) == NV_GSP_RM610_OK &&
              recEn &&
              nvGa107RcSetRecoveryState610(&rm.sess, &rm.core, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              nvGa107RcGetRecoveryState610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &recEn) == NV_GSP_RM610_OK &&
              !recEn &&
              nvGa107RcSetRecoveryState610(&rm.sess, &rm.core, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK);

    // 10. TDR GPU reset BEGIN (0) & END (1, success=true) report cleanly!
    checkBool("TDR GPU reset BEGIN (0) & END (1, status=1) report cleanly",
              nvGa107RcReportTdrResetState610(&rm.sess, &rm.core, NV_GA107_TDR_CMD_GPU_RESET_BEGIN, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastTdrCmd == 0u && rm.lastTdrStatus == 0u &&
              nvGa107RcReportTdrResetState610(&rm.sess, &rm.core, NV_GA107_TDR_CMD_GPU_RESET_END, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastTdrCmd == 1u && rm.lastTdrStatus == 1u);

    // 11. Invalid TDR command (>1) refused!
    checkBool("invalid TDR command (>1) refused with ERR_ARGUMENT",
              nvGa107RcReportTdrResetState610(&rm.sess, &rm.core, 2u, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 12. NV0041 MAP_MEMORY_FOR_GPU_ACCESS targets hMemory & returns page-aligned IOMMU address!
    NVGspWprU64 gpuAddr = 0ull;
    checkBool("NV0041 MAP_MEMORY_FOR_GPU_ACCESS targets hMemory=0xc1d09901 & returns 4KiB-aligned IOMMU VA",
              nvGa107MemMapForGpuAccess610(&rm.sess, &rm.core, 0xc1d09901u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &gpuAddr) == NV_GSP_RM610_OK &&
              rm.lastMemHandle == 0xc1d09901u && rm.lastMemSubdev == rm.core.hSubdevice &&
              gpuAddr == 0x0000000280400000ull);

    // 13. NV0041 UNMAP_MEMORY_FOR_GPU_ACCESS unmaps cleanly!
    checkBool("NV0041 UNMAP_MEMORY_FOR_GPU_ACCESS targets hMemory & succeeds",
              nvGa107MemUnmapForGpuAccess610(&rm.sess, &rm.core, 0xc1d09901u, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastMemHandle == 0xc1d09901u && rm.unmapCount == 1u);

    // 14. Zero or unaligned (<4KiB) IOMMU address returned by firmware fails closed!
    rm.iommuAddr = 0ull;
    const bool zFail = nvGa107MemMapForGpuAccess610(&rm.sess, &rm.core, 0xc1d09901u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &gpuAddr) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.iommuAddr = 0x0000000280400100ull;
    const bool uFail = nvGa107MemMapForGpuAccess610(&rm.sess, &rm.core, 0xc1d09901u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &gpuAddr) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.iommuAddr = 0x0000000280400000ull;
    checkBool("zero or non-4KiB-aligned IOMMU address fails closed with ERR_WIRE_FORMAT", zFail && uFail);

    // 15. Zero hMemory refused on both IOMMU map & unmap!
    checkBool("zero hMemory refused on IOMMU map & unmap",
              nvGa107MemMapForGpuAccess610(&rm.sess, &rm.core, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &gpuAddr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107MemUnmapForGpuAccess610(&rm.sess, &rm.core, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 16. Read-only IO refused across RC & IOMMU RPCs!
    auto roIo = io; roIo.allowWrites = false;
    checkBool("allowWrites=false refused across RC & IOMMU RPCs",
              nvGa107RcQueryErrorCount610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &ec) != NV_GSP_RM610_OK &&
              nvGa107RcGetErrorV2610(&rm.sess, &rm.core, 0u, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), rcWs.get(), rec, sizeof(rec), &recSz, &copied) != NV_GSP_RM610_OK &&
              nvGa107MemMapForGpuAccess610(&rm.sess, &rm.core, 0xc1d09901u, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &gpuAddr) != NV_GSP_RM610_OK);

    // 17. Unallocated subdevice refused across RC & IOMMU RPCs!
    auto noSub = rm.core; noSub.subdeviceAllocated = false;
    checkBool("unallocated subdevice refused across RC & IOMMU RPCs",
              nvGa107RcQueryWatchdogInfo610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &wd) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107RcCleanErrorHistory610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107MemUnmapForGpuAccess610(&rm.sess, &noSub, 0xc1d09901u, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 18. Zero recordCap with null recordOut accepted for size-only RC_GET_ERROR_V2 query!
    checkBool("recordCap==0 & recordOut==nullptr accepted for size-only RC_GET_ERROR_V2 probe",
              nvGa107RcGetErrorV2610(&rm.sess, &rm.core, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), rcWs.get(),
                                     nullptr, 0u, &recSz, &copied) == NV_GSP_RM610_OK &&
              recSz == 128u && copied == 0u);

    // 19. Null output / workspace pointers refused cleanly!
    checkBool("null output/workspace pointers refused cleanly",
              nvGa107RcQueryErrorCount610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107RcGetErrorV2610(&rm.sess, &rm.core, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr, rec, sizeof(rec), &recSz, &copied) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107RcGetErrorV2610(&rm.sess, &rm.core, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), rcWs.get(), nullptr, 16u, &recSz, &copied) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107MemMapForGpuAccess610(&rm.sess, &rm.core, 0xc1d09901u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 20. Verified LP64 wire sizes & command IDs pinned!
    checkBool("verified ctrl2080rc/ctrl0041 LP64 sizes & command IDs pinned",
              NV_GA107_RC_GET_ERROR_V2_PARAMS_BYTES == 8200u &&
              NV_GA107_TDR_PARAMS_BYTES == 8u &&
              NV_GA107_IOMMU_MAP_PARAMS_BYTES == 16u &&
              NV_GA107_IOMMU_UNMAP_PARAMS_BYTES == 4u &&
              NV0041_CTRL_CMD_MAP_MEMORY_FOR_GPU_ACCESS_610 == 0x00410122u &&
              NV0041_CTRL_CMD_UNMAP_MEMORY_FOR_GPU_ACCESS_610 == 0x00410153u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
