// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107VaspaceFault610.hpp:
//   - NV90F1 sparse VA page-table reserve/release (0x90f10103 / 0x90f10104, 32 B)
//   - Strict 4K/64K/2M/512M alignment, lo<=hi, (hi+1) aligned, and 49-bit VA bounds
//   - NV90F1 host-RM managed VA size (0x90f10107) & VAS heap info (0x90f10108, 56 B)
//   - NVC36F channel BAR2 fault replay method buffer (0xc36f0109) & WST notifier index (0xc36f010a)!
#include "NVGa107VaspaceFault610.hpp"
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
static NVGspWprU64 get64(const unsigned char *p)
{
    return static_cast<NVGspWprU64>(get32(p + 0u)) | (static_cast<NVGspWprU64>(get32(p + 4u)) << 32);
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

struct VasFaultRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    NVGspRmCoreHandles610 core = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;

    NVU32 lastObj = 0u, lastCmd = 0u, lastWstIdx = 0u;
    NVGspWprU64 lastPageSize = 0ull, lastLo = 0ull, lastHi = 0ull;
    NVGspWprU64 lastBar2Rq0 = 0ull, lastBar2Rq1 = 0ull;
    NVGspWprU64 heapTotal = 512ull * 1024ull * 1024ull * 1024ull;
    NVGspWprU64 heapFree = 480ull * 1024ull * 1024ull * 1024ull;
    NVGspWprU64 heapUsable = 476ull * 1024ull * 1024ull * 1024ull;
    NVGspWprU64 heapLargest = 256ull * 1024ull * 1024ull * 1024ull;

    VasFaultRmSim()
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
            lastObj = get32(r.data() + 4u);
            lastCmd = get32(r.data() + 8u);
            put32(r.data() + 12u, 0u);
            unsigned char *p = r.data() + NV_GSP_RM_CONTROL_610_HEADER_BYTES;

            if (lastCmd == NV90F1_CTRL_CMD_VASPACE_RESERVE_ENTRIES_610 ||
                lastCmd == NV90F1_CTRL_CMD_VASPACE_RELEASE_ENTRIES_610) {
                lastPageSize = get64(p + 8u); lastLo = get64(p + 16u); lastHi = get64(p + 24u);
            } else if (lastCmd == NV90F1_CTRL_CMD_VASPACE_GET_HOST_RM_MANAGED_SIZE_610) {
                put64(p + 8u, 128ull); // 128 MiB
            } else if (lastCmd == NV90F1_CTRL_CMD_VASPACE_GET_VAS_HEAP_INFO_610) {
                put64(p + 8u, heapFree); put64(p + 16u, heapTotal);
                put64(p + 24u, 0x100000000ull); put64(p + 32u, heapLargest);
                put64(p + 40u, heapUsable); put32(p + 48u, 14u);
            } else if (lastCmd == NVC36F_CTRL_CMD_GPFIFO_UPDATE_FAULT_METHOD_BUFFER_610) {
                lastBar2Rq0 = get64(p + 0u); lastBar2Rq1 = get64(p + 8u);
            } else if (lastCmd == NVC36F_CTRL_CMD_GPFIFO_SET_WST_NOTIF_INDEX_610) {
                lastWstIdx = get32(p + 0u);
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

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<VasFaultRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<VasFaultRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<VasFaultRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

int main()
{
    VasFaultRmSim rm;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    const auto io = rm.io(); const auto timing = rm.timing(); const auto budget = VasFaultRmSim::budget();
    const NVU32 cap = static_cast<NVU32>(rm.shared.size());
    const NVU32 hVas = 0xc1d00040u;
    const NVU32 hCh = 0xc1d00050u;

    // 1. Reserve 2 MiB sparse VA range [0x20000000, 0x203fffff] cleanly!
    checkBool("NV90F1 RESERVE_ENTRIES reserves 2 MiB aligned sparse range on hVaspace",
              nvGa107VaspaceReserveEntries610(&rm.sess, &rm.core, hVas, NV_GA107_VAS_PAGE_2M,
                                              0x20000000ull, 0x203fffffull, &io, &timing, &budget,
                                              rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastObj == hVas && rm.lastCmd == NV90F1_CTRL_CMD_VASPACE_RESERVE_ENTRIES_610 &&
              rm.lastPageSize == NV_GA107_VAS_PAGE_2M && rm.lastLo == 0x20000000ull && rm.lastHi == 0x203fffffull);

    // 2. Release 64 KiB sparse VA range cleanly!
    checkBool("NV90F1 RELEASE_ENTRIES releases 64 KiB aligned sparse range on hVaspace",
              nvGa107VaspaceReleaseEntries610(&rm.sess, &rm.core, hVas, NV_GA107_VAS_PAGE_64K,
                                              0x10000000ull, 0x100fffffull, &io, &timing, &budget,
                                              rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastCmd == NV90F1_CTRL_CMD_VASPACE_RELEASE_ENTRIES_610);

    // 3. 4 KiB and 512 MiB page sizes accepted cleanly!
    checkBool("4 KiB and 512 MiB GA107 page sizes accepted cleanly",
              nvGa107VasPageRangeValid(NV_GA107_VAS_PAGE_4K, 0x1000ull, 0x1fffull) &&
              nvGa107VasPageRangeValid(NV_GA107_VAS_PAGE_512M, 0x20000000ull, 0x3fffffffull));

    // 4. Unsupported pageSize (16 KiB), unaligned lo, unaligned (hi+1), lo>hi, or >49-bit VA refused!
    checkBool("invalid pageSize, unaligned lo/(hi+1), lo>hi, or >49-bit VA refused",
              !nvGa107VasPageRangeValid(16384ull, 0x10000ull, 0x1ffffull) &&
              !nvGa107VasPageRangeValid(NV_GA107_VAS_PAGE_64K, 0x10001000ull, 0x100fffffull) &&
              !nvGa107VasPageRangeValid(NV_GA107_VAS_PAGE_64K, 0x10000000ull, 0x100ffffeull) &&
              !nvGa107VasPageRangeValid(NV_GA107_VAS_PAGE_4K, 0x2000ull, 0x1fffull) &&
              !nvGa107VasPageRangeValid(NV_GA107_VAS_PAGE_4K, 0x1000ull, (1ull << 49) | 0xfffull));

    // 5. GET_HOST_RM_MANAGED_SIZE returns 128 MiB!
    NVGspWprU64 rmMiB = 0ull;
    checkBool("NV90F1 GET_HOST_RM_MANAGED_SIZE returns 128 MiB",
              nvGa107VaspaceQueryHostRmManagedSize610(&rm.sess, &rm.core, hVas, &io, &timing, &budget,
                                                      rm.shared.data(), cap, ws.get(), &rmMiB) == NV_GSP_RM610_OK &&
              rmMiB == 128ull);

    // 6. GET_VAS_HEAP_INFO (56 B) decodes full 49-bit VA heap telemetry!
    NVGa107VasHeapInfo610 hi = {};
    checkBool("NV90F1 GET_VAS_HEAP_INFO (56 B) decodes free/total/usable/largest/numFreeBlocks",
              nvGa107VaspaceQueryHeapInfo610(&rm.sess, &rm.core, hVas, &io, &timing, &budget,
                                             rm.shared.data(), cap, ws.get(), &hi) == NV_GSP_RM610_OK &&
              hi.valid && hi.bytesTotal == rm.heapTotal && hi.bytesFree == rm.heapFree &&
              hi.usableBytesFree == rm.heapUsable && hi.largestFreeSize == rm.heapLargest &&
              hi.numFreeBlocks == 14u);

    // 7. Inconsistent VAS heap telemetry (free > total or usable > free or total==0) fails closed!
    rm.heapFree = rm.heapTotal + 4096ull;
    const bool badF = nvGa107VaspaceQueryHeapInfo610(&rm.sess, &rm.core, hVas, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &hi) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.heapFree = 480ull * 1024ull * 1024ull * 1024ull;
    rm.heapUsable = rm.heapFree + 4096ull;
    const bool badU = nvGa107VaspaceQueryHeapInfo610(&rm.sess, &rm.core, hVas, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &hi) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.heapUsable = 476ull * 1024ull * 1024ull * 1024ull;
    checkBool("inconsistent VAS heap telemetry fails closed with ERR_WIRE_FORMAT", badF && badU);

    // 8. NVC36F UPDATE_FAULT_METHOD_BUFFER binds dual runqueue BAR2 addresses cleanly!
    checkBool("NVC36F UPDATE_FAULT_METHOD_BUFFER binds RQ0 & RQ1 4KiB-aligned BAR2 addresses",
              nvGa107ChannelUpdateFaultMethodBuffer610(&rm.sess, &rm.core, hCh,
                                                       0x0000000100200000ull, 0x0000000100240000ull,
                                                       &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastObj == hCh && rm.lastBar2Rq0 == 0x0000000100200000ull && rm.lastBar2Rq1 == 0x0000000100240000ull);

    // 9. Single-runqueue (RQ1 == 0) accepted; zero RQ0 or unaligned RQ0/RQ1 refused!
    checkBool("RQ1==0 accepted; zero RQ0 or unaligned (<4KiB) RQ0/RQ1 refused",
              nvGa107ChannelUpdateFaultMethodBuffer610(&rm.sess, &rm.core, hCh, 0x0000000100200000ull, 0ull, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              nvGa107ChannelUpdateFaultMethodBuffer610(&rm.sess, &rm.core, hCh, 0ull, 0ull, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107ChannelUpdateFaultMethodBuffer610(&rm.sess, &rm.core, hCh, 0x100200100ull, 0ull, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107ChannelUpdateFaultMethodBuffer610(&rm.sess, &rm.core, hCh, 0x100200000ull, 0x100240080ull, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 10. NVC36F SET_WORK_SUBMIT_TOKEN_NOTIF_INDEX sets valid slot 4 cleanly!
    checkBool("NVC36F SET_WORK_SUBMIT_TOKEN_NOTIF_INDEX sets valid notifier slot 4",
              nvGa107ChannelSetWorkSubmitTokenNotifIndex610(&rm.sess, &rm.core, hCh, 4u,
                                                            &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastObj == hCh && rm.lastWstIdx == 4u);

    // 11. Notifier slot 0 (RC error slot!) or >63 refused!
    checkBool("WST notifier slot 0 (RC slot protection) or >63 refused with ERR_ARGUMENT",
              nvGa107ChannelSetWorkSubmitTokenNotifIndex610(&rm.sess, &rm.core, hCh, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107ChannelSetWorkSubmitTokenNotifIndex610(&rm.sess, &rm.core, hCh, 64u, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 12. Zero hVaspace refused across all NV90F1 helpers!
    checkBool("zero hVaspace refused across all NV90F1 helpers",
              nvGa107VaspaceReserveEntries610(&rm.sess, &rm.core, 0u, NV_GA107_VAS_PAGE_4K, 0x1000ull, 0x1fffull, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107VaspaceQueryHostRmManagedSize610(&rm.sess, &rm.core, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &rmMiB) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107VaspaceQueryHeapInfo610(&rm.sess, &rm.core, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &hi) == NV_GSP_RM610_ERR_ARGUMENT);

    // 13. Zero hChannel refused across NVC36F helpers!
    checkBool("zero hChannel refused across NVC36F helpers",
              nvGa107ChannelUpdateFaultMethodBuffer610(&rm.sess, &rm.core, 0u, 0x10000000ull, 0ull, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107ChannelSetWorkSubmitTokenNotifIndex610(&rm.sess, &rm.core, 0u, 1u, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 14. Read-only IO refused across NV90F1 & NVC36F RPCs!
    auto roIo = io; roIo.allowWrites = false;
    checkBool("allowWrites=false refused across NV90F1 & NVC36F RPCs",
              nvGa107VaspaceReserveEntries610(&rm.sess, &rm.core, hVas, NV_GA107_VAS_PAGE_4K, 0x1000ull, 0x1fffull, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get()) != NV_GSP_RM610_OK &&
              nvGa107VaspaceQueryHeapInfo610(&rm.sess, &rm.core, hVas, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &hi) != NV_GSP_RM610_OK &&
              nvGa107ChannelUpdateFaultMethodBuffer610(&rm.sess, &rm.core, hCh, 0x10000000ull, 0ull, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get()) != NV_GSP_RM610_OK);

    // 15. Unallocated subdevice refused on NV90F1; unallocated root refused on NVC36F!
    auto noSub = rm.core; noSub.subdeviceAllocated = false;
    auto noRoot = rm.core; noRoot.rootAllocated = false;
    checkBool("unallocated subdevice/root refused across NV90F1 & NVC36F helpers",
              nvGa107VaspaceReleaseEntries610(&rm.sess, &noSub, hVas, NV_GA107_VAS_PAGE_4K, 0x1000ull, 0x1fffull, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107ChannelSetWorkSubmitTokenNotifIndex610(&rm.sess, &noRoot, hCh, 1u, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 16. largestFreeSize > bytesFree in VAS heap info fails closed!
    rm.heapLargest = rm.heapFree + 4096ull;
    checkBool("largestFreeSize > bytesFree fails closed with ERR_WIRE_FORMAT",
              nvGa107VaspaceQueryHeapInfo610(&rm.sess, &rm.core, hVas, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &hi) == NV_GSP_RM610_ERR_WIRE_FORMAT);
    rm.heapLargest = 256ull * 1024ull * 1024ull * 1024ull;

    // 17. Null output pointers refused cleanly!
    checkBool("null output pointers refused cleanly",
              nvGa107VaspaceQueryHostRmManagedSize610(&rm.sess, &rm.core, hVas, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107VaspaceQueryHeapInfo610(&rm.sess, &rm.core, hVas, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 18. Null workspace or session refused cleanly!
    checkBool("null session or workspace refused cleanly",
              nvGa107VaspaceReserveEntries610(nullptr, &rm.core, hVas, NV_GA107_VAS_PAGE_4K, 0x1000ull, 0x1fffull, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107ChannelUpdateFaultMethodBuffer610(&rm.sess, &rm.core, hCh, 0x10000000ull, 0ull, &io, &timing, &budget, rm.shared.data(), cap, nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 19. Upper 49-bit VA boundary (ending at 2^49 - 1) accepted cleanly!
    checkBool("top 49-bit VA page [2^49 - 4096, 2^49 - 1] accepted cleanly",
              nvGa107VasPageRangeValid(NV_GA107_VAS_PAGE_4K, (1ull << 49) - 4096ull, (1ull << 49) - 1ull));

    // 20. Verified ctrl90f1.h & ctrlc36f.h LP64 wire sizes (32/16/56/16/4 B) pinned!
    checkBool("verified ctrl90f1 & ctrlc36f LP64 wire sizes & command IDs pinned",
              NV_GA107_VAS_RESERVE_PARAMS_BYTES == 32u &&
              NV_GA107_VAS_HOST_RM_SIZE_PARAMS_BYTES == 16u &&
              NV_GA107_VAS_HEAP_INFO_PARAMS_BYTES == 56u &&
              NV_GA107_FAULT_METHOD_BUF_PARAMS_BYTES == 16u &&
              NV_GA107_WST_NOTIF_INDEX_PARAMS_BYTES == 4u &&
              NV90F1_CTRL_CMD_VASPACE_GET_VAS_HEAP_INFO_610 == 0x90f10108u &&
              NVC36F_CTRL_CMD_GPFIFO_UPDATE_FAULT_METHOD_BUFFER_610 == 0xc36f0109u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
