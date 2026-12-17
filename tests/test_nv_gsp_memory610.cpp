// SPDX-License-Identifier: MIT
// Host-only verification of NVGspMemory610.hpp:
//   - Clang LP64-verified rpc_alloc_memory_v13_01 (NV_VGPU_MSG_FUNCTION_ALLOC_MEMORY = 4)
//     contiguous (1-PTE) and multi-page noncontiguous PTE list encoding (including
//     multi-page continuation TX > NV_GSP_RPC610_MAX_RECORD_PAYLOAD_BYTES!)
//   - NV01_MEMORY_VIRTUAL (0x70) allocation & limit reply parsing
//   - Atomic nvGspMapMemoryToGpuVa610 (ALLOC_MEMORY -> MAP_MEMORY_DMA with automatic
//     FREE rollback on MAP failure) and reverse nvGspUnmapAndFreeMemory610 teardown.
#include "NVGspMemory610.hpp"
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

static NVU32 get32(const unsigned char *p)
{
    return (NVU32)p[0] | ((NVU32)p[1] << 8) | ((NVU32)p[2] << 16) | ((NVU32)p[3] << 24);
}
static NVGspWprU64 get64(const unsigned char *p)
{
    return (NVGspWprU64)get32(p) | ((NVGspWprU64)get32(p + 4) << 32);
}
static void put32(unsigned char *p, NVU32 v)
{
    for (unsigned i = 0; i < 4; ++i) p[i] = static_cast<unsigned char>(v >> (8u * i));
}
static void put64(unsigned char *p, NVGspWprU64 v)
{
    put32(p, static_cast<NVU32>(v & 0xffffffffull));
    put32(p + 4, static_cast<NVU32>(v >> 32));
}

static std::vector<unsigned char> buildWireRecord(
    NVU32 function, NVU32 rpcSequence, NVU32 transportSeq, NVU32 rpcResult,
    const std::vector<unsigned char> &payload)
{
    const NVU32 rpcBytes = 32u + static_cast<NVU32>(payload.size());
    const NVU32 totalBytes = 16u + rpcBytes;
    const NVU32 padded = (totalBytes + 4095u) & ~4095u;
    std::vector<unsigned char> out(padded, 0u);
    put32(out.data() + 0u, 0xc0000001u);
    put32(out.data() + 4u, 0x2510de7eu);
    put32(out.data() + 12u, transportSeq);
    put32(out.data() + 16u, 0x03000000u);
    put32(out.data() + 20u, 0x43505256u);
    put32(out.data() + 24u, rpcBytes);
    put32(out.data() + 28u, function);
    put32(out.data() + 32u, rpcResult);
    put32(out.data() + 40u, rpcSequence);
    if (!payload.empty()) std::memcpy(out.data() + 48u, payload.data(), payload.size());
    NVU32 csum = 0u;
    const NVU32 aligned = (totalBytes + 7u) & ~7u;
    for (NVU32 i = 0u; i < aligned; i += 4u) csum ^= get32(out.data() + i);
    put32(out.data() + 8u, csum);
    return out;
}

struct MemRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session session = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 50000u;
    NVU32 ioCount = 0u;
    NVU32 continuationCount = 0u;
    bool failNextMapDma = false;
    NVGspWprU64 nextAssignedVa = 0x0000002000000000ull;
    std::vector<NVU32> rpcFns;
    std::vector<NVU32> freedHandles;
    NVU32 lastAllocMemClass = 0u;
    NVU32 lastAllocMemPteCount = 0u;
    NVGspWprU64 lastAllocMemFirstPfn = 0ull;
    NVGspWprU64 lastAllocMemLastPfn = 0ull;

    // Reassembly buffer for multi-page continuation TX RPCs.
    bool inContinuation = false;
    NVU32 pendingFn = 0u, pendingSeq = 0u, pendingTargetBytes = 0u;
    std::vector<unsigned char> pendingPayload;

    MemRmSim()
    {
        nvGspBuildQueuePlan610(0u, &layout);
        shared.assign(layout.sharedBytes, 0u);
        NVGspBootCompletionResult comp = {};
        comp.status = NV_GSP_COMPLETION_OBSERVED_INIT_DONE;
        comp.stage = NV_GSP_COMPLETION_END;
        comp.clockCalls = 4u;
        comp.lastClockSample = 49000u;
        comp.sentRpcCount = 2u;
        comp.txWritePtr = 2u;
        comp.nextTxTransportSequence = 2u;
        comp.rxMessageCount = (layout.statusQueueBytes - 4096u) / 4096u;
        comp.rxHeaderOffset = 32u;
        comp.rxEntryOffset = 4096u;
        comp.rxReadPtr = 1u;
        comp.nextRxTransportSequence = 1u;
        comp.statusLinked = comp.initDoneObserved = comp.initDoneSuccessful = comp.initDoneConsumed = true;
        nvGspRpc610InitFromCompletion(&layout, &comp, &session);
        put32(shared.data() + layout.commandQueueOffset + 16u, session.txWritePtr);
        put32(shared.data() + layout.commandQueueOffset + NV_GSP_MSGQ_RX_HEADER_OFFSET, session.rxReadPtr);
        put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
        put32(shared.data() + layout.statusQueueOffset + session.rxHeaderOffset, gspTxReadPtr);
    }

    void enqueueRx(const std::vector<unsigned char> &raw)
    {
        const NVU32 elems = static_cast<NVU32>(raw.size()) / 4096u;
        for (NVU32 e = 0u; e < elems; ++e) {
            const NVU32 slot = (rxProducer + e) % session.rxMessageCount;
            std::memcpy(shared.data() + layout.statusQueueOffset + session.rxEntryOffset + slot * 4096u,
                        raw.data() + e * 4096u, 4096u);
        }
        rxProducer = (rxProducer + elems) % session.rxMessageCount;
        put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
    }

    void dispatchCompleteRpc(NVU32 fn, NVU32 seq, const std::vector<unsigned char> &payload)
    {
        rpcFns.push_back(fn);
        std::vector<unsigned char> reply = payload;
        if (fn == NV_GSP_RPC610_FN_ALLOC_MEMORY) {
            lastAllocMemClass = get32(payload.data() + 12u);
            lastAllocMemPteCount = get32(payload.data() + 40u);
            if (lastAllocMemPteCount > 0u &&
                payload.size() >= NV_GSP_RM_ALLOC_MEMORY_HDR_BYTES + lastAllocMemPteCount * 8u) {
                lastAllocMemFirstPfn = get64(payload.data() + NV_GSP_RM_ALLOC_MEMORY_HDR_BYTES);
                lastAllocMemLastPfn = get64(payload.data() + NV_GSP_RM_ALLOC_MEMORY_HDR_BYTES +
                                            (lastAllocMemPteCount - 1u) * 8u);
            }
            enqueueRx(buildWireRecord(fn, seq, rxNextTransport++, 0u, {}));
        } else if (fn == NV_GSP_RPC610_FN_GSP_RM_ALLOC) {
            put32(reply.data() + 16u, 0u);
            const NVU32 hCls = get32(payload.data() + 12u);
            if (hCls == NV_GSP_RM_CLASS_NV01_MEMORY_VIRTUAL &&
                reply.size() >= NV_GSP_RM_ALLOC_610_HEADER_BYTES + NV_GSP_RM_VIRTUAL_ALLOC_PARAMS_BYTES)
                put64(reply.data() + NV_GSP_RM_ALLOC_610_HEADER_BYTES + 8u, 0x000001ffffffffffull);
            enqueueRx(buildWireRecord(fn, seq, rxNextTransport++, 0u, reply));
        } else if (fn == NV_GSP_RPC610_FN_MAP_MEMORY_DMA) {
            if (failNextMapDma) {
                failNextMapDma = false;
                put32(reply.data() + 48u, 0x29u);
            } else {
                const NVGspWprU64 reqVa = get64(payload.data() + 40u);
                const NVGspWprU64 len = get64(payload.data() + 24u);
                const NVGspWprU64 assigned = reqVa ? reqVa : nextAssignedVa;
                if (!reqVa) nextAssignedVa += ((len + 0xffffull) & ~0xffffull);
                put64(reply.data() + 40u, assigned);
                put32(reply.data() + 48u, 0u);
            }
            enqueueRx(buildWireRecord(fn, seq, rxNextTransport++, 0u, reply));
        } else if (fn == NV_GSP_RPC610_FN_UNMAP_MEMORY_DMA) {
            put32(reply.data() + 40u, 0u);
            enqueueRx(buildWireRecord(fn, seq, rxNextTransport++, 0u, reply));
        } else if (fn == NV_GSP_RPC610_FN_FREE) {
            freedHandles.push_back(get32(payload.data() + 8u));
            put32(reply.data() + 12u, 0u);
            enqueueRx(buildWireRecord(fn, seq, rxNextTransport++, 0u, reply));
        }
    }

    void processTx()
    {
        const NVU32 hostWp = get32(shared.data() + layout.commandQueueOffset + 16u);
        while (gspTxReadPtr != hostWp) {
            const NVU32 firstOff = layout.commandQueueOffset + session.txEntryOffset + gspTxReadPtr * 4096u;
            const NVU32 rpcBytes = get32(shared.data() + firstOff + 24u);
            const NVU32 fn = get32(shared.data() + firstOff + 28u);
            const NVU32 seq = get32(shared.data() + firstOff + 40u);
            const NVU32 elems = (16u + rpcBytes + 4095u) / 4096u;
            std::vector<unsigned char> linear(elems * 4096u, 0u);
            for (NVU32 e = 0u; e < elems; ++e) {
                const NVU32 slot = (gspTxReadPtr + e) % session.txMessageCount;
                std::memcpy(linear.data() + e * 4096u,
                            shared.data() + layout.commandQueueOffset + session.txEntryOffset + slot * 4096u, 4096u);
            }
            gspTxReadPtr = (gspTxReadPtr + elems) % session.txMessageCount;
            put32(shared.data() + layout.statusQueueOffset + session.rxHeaderOffset, gspTxReadPtr);

            if (fn == NV_GSP_RPC610_FN_CONTINUATION_RECORD) {
                ++continuationCount;
                const NVU32 body = rpcBytes - 32u;
                pendingPayload.insert(pendingPayload.end(), linear.data() + 48u, linear.data() + 48u + body);
                if (pendingPayload.size() >= pendingTargetBytes) {
                    pendingPayload.resize(pendingTargetBytes);
                    inContinuation = false;
                    dispatchCompleteRpc(pendingFn, pendingSeq, pendingPayload);
                }
            } else {
                const NVU32 body = rpcBytes - 32u;
                const std::vector<unsigned char> payload(linear.data() + 48u, linear.data() + 48u + body);
                if (fn == NV_GSP_RPC610_FN_ALLOC_MEMORY && body >= NV_GSP_RM_ALLOC_MEMORY_HDR_BYTES) {
                    const NVU32 expected = NV_GSP_RM_ALLOC_MEMORY_HDR_BYTES + get32(payload.data() + 40u) * 8u;
                    if (expected > body) {
                        inContinuation = true;
                        pendingFn = fn;
                        pendingSeq = seq;
                        pendingTargetBytes = expected;
                        pendingPayload = payload;
                        continue;
                    }
                }
                dispatchCompleteRpc(fn, seq, payload);
            }
        }
    }

    static NVU32 write32(void *ctx, NVU32, NVU32) { auto &s = *static_cast<MemRmSim *>(ctx); ++s.ioCount; s.processTx(); return 0u; }
    static NVU32 readQueue(void *ctx, const unsigned char *b, NVU32 off, unsigned char *dst, NVU32 n, NVU32 *d) { ++static_cast<MemRmSim *>(ctx)->ioCount; std::memcpy(dst, b + off, n); *d = n; return 0u; }
    static NVU32 writeQueue(void *ctx, unsigned char *b, NVU32 off, const unsigned char *src, NVU32 n, NVU32 *d) { ++static_cast<MemRmSim *>(ctx)->ioCount; std::memcpy(b + off, src, n); *d = n; return 0u; }
    static NVU32 fence(void *ctx, NVGspBootCompletionFence) { ++static_cast<MemRmSim *>(ctx)->ioCount; return 0u; }
    static NVU32 dispatchEvent(void *ctx, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { ++static_cast<MemRmSim *>(ctx)->ioCount; return 0u; }
    static NVU32 service(void *ctx, NVGspBootCompletionHealth *h) { ++static_cast<MemRmSim *>(ctx)->ioCount; *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *ctx, NVGspWprU64 *out) { *out = static_cast<MemRmSim *>(ctx)->now; return true; }
    static void delayUs(void *ctx, NVU32 us) { static_cast<MemRmSim *>(ctx)->now += us; }
    NVGspRpc610Io io(bool w = true) { return {write32, readQueue, writeQueue, fence, dispatchEvent, service, this, w}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {100u, 8u, 32u, 2000u, 20000000ull}; }
};

static void testAllocMemoryWireCodec()
{
    const NVGspWprU64 contigAddr = 0x0000000180000000ull;
    const NVGspAllocMemoryList610Input contigIn = {
        0xcaf00001u, 0xcaf00002u, 0xcaf00050u, NV_GSP_RM_CLASS_MEMORY_LIST_SYSTEM,
        nvGspMakeOs02Flags610(false, false, NV_GSP_OS02_COH_CACHED),
        0u, 0u, 0x10000ull, &contigAddr, 1u
    };
    unsigned char buf[128] = {};
    NVU32 bytes = 0u;
    checkBool("contiguous sysmem ALLOC_MEMORY encodes 64 bytes (56B hdr + 1 PFN)",
              nvGspBuildAllocMemory610Payload(&contigIn, buf, sizeof(buf), &bytes) == NV_GSP_RM610_OK &&
              bytes == 64u &&
              get32(buf + 0u) == 0xcaf00001u && get32(buf + 8u) == 0xcaf00050u &&
              get32(buf + 12u) == 0x81u && get32(buf + 16u) == 0x1000u &&
              get64(buf + 32u) == 0x10000ull && get32(buf + 40u) == 1u &&
              get32(buf + 48u) == (1u << 16) && get64(buf + 56u) == (contigAddr >> 12));

    auto badLoc = contigIn;
    badLoc.hClass = NV_GSP_RM_CLASS_MEMORY_LIST_FBMEM;
    checkBool("FBMEM class with PCI location flag refused",
              nvGspBuildAllocMemory610Payload(&badLoc, buf, sizeof(buf), &bytes) == NV_GSP_RM610_ERR_ARGUMENT);

    const NVGspWprU64 unaligned = 0x180000100ull;
    auto badAlign = contigIn;
    badAlign.pagePhysAddrs = &unaligned;
    checkBool("unaligned physical page address refused",
              nvGspBuildAllocMemory610Payload(&badAlign, buf, sizeof(buf), &bytes) == NV_GSP_RM610_ERR_ARGUMENT);

    const NVGspWprU64 twoPages[2] = {0x100000000ull, 0x100005000ull};
    auto badContigCount = contigIn;
    badContigCount.pagePhysAddrs = twoPages;
    badContigCount.pteCount = 2u;
    checkBool("contiguous flags with pteCount > 1 refused",
              nvGspBuildAllocMemory610Payload(&badContigCount, buf, sizeof(buf), &bytes) == NV_GSP_RM610_ERR_ARGUMENT);

    auto shortNonContig = contigIn;
    shortNonContig.flags = nvGspMakeOs02Flags610(false, true, NV_GSP_OS02_COH_CACHED);
    shortNonContig.pagePhysAddrs = twoPages;
    shortNonContig.pteCount = 2u;
    checkBool("noncontiguous PTE count shorter than byte length refused",
              nvGspBuildAllocMemory610Payload(&shortNonContig, buf, sizeof(buf), &bytes) == NV_GSP_RM610_ERR_ARGUMENT);

    unsigned char virtParams[NV_GSP_RM_VIRTUAL_ALLOC_PARAMS_BYTES] = {};
    nvGspBuildVirtualMemoryAllocParams610(0x1000000ull, 0x7fffffffull, 0xcaf00004u, virtParams);
    NVGspWprU64 parsedLimit = 0ull;
    checkBool("NV_MEMORY_VIRTUAL_ALLOCATION_PARAMS encodes 24-byte LP64 layout",
              get64(virtParams + 0u) == 0x1000000ull &&
              get64(virtParams + 8u) == 0x7fffffffull &&
              get32(virtParams + 16u) == 0xcaf00004u &&
              nvGspParseVirtualMemoryAllocReply610(virtParams, sizeof(virtParams), &parsedLimit) &&
              parsedLimit == 0x7fffffffull);
}

static void testMemoryRpcsContinuationAndRollback()
{
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    MemRmSim sim;
    const auto io = sim.io(true);
    const auto timing = sim.timing();
    const auto budget = MemRmSim::budget();

    // 1. Allocate NV01_MEMORY_VIRTUAL (0x70) virtual address context.
    NVGspWprU64 virtLimit = 0ull;
    NVU32 rmSt = ~0u;
    NVGspRpc610CallResult rpcRes = {};
    checkBool("NV01_MEMORY_VIRTUAL (0x70) allocation succeeds and returns GSP VA limit",
              nvGspRmAllocVirtualMemory610(&sim.session, &io, &timing, &budget,
                                           sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                           ws.get(), 0xcaf00001u, 0xcaf00002u, 0xcaf00040u, 0xcaf00004u,
                                           0ull, 0ull, &virtLimit, &rmSt, &rpcRes) == NV_GSP_RM610_OK &&
              rmSt == 0u && virtLimit == 0x000001ffffffffffull);

    // 2. Large noncontiguous sysmem allocation (6000 pages = 24 MiB -> 48056B > 65488B? Use 9000 pages -> 72056B > max single record!).
    const NVU32 bigPages = 9000u;
    std::vector<NVGspWprU64> pages(bigPages, 0ull);
    for (NVU32 i = 0u; i < bigPages; ++i) pages[i] = 0x200000000ull + static_cast<NVGspWprU64>(i) * 0x3000ull;
    const NVGspAllocMemoryList610Input bigIn = {
        0xcaf00001u, 0xcaf00002u, 0xcaf00051u, NV_GSP_RM_CLASS_MEMORY_LIST_SYSTEM,
        nvGspMakeOs02Flags610(false, true, NV_GSP_OS02_COH_CACHED),
        0u, 0u, static_cast<NVGspWprU64>(bigPages) * 4096ull, pages.data(), bigPages
    };
    std::vector<unsigned char> bigReq(NV_GSP_RM_ALLOC_MEMORY_HDR_BYTES + bigPages * 8u, 0u);
    NVGspMapToGpuVaResult610 mapRes = {};
    checkBool("9000-page noncontiguous sysmem maps to GPU VA via multi-record continuation RPC",
              nvGspMapMemoryToGpuVa610(&sim.session, &io, &timing, &budget,
                                       sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                       bigReq.data(), static_cast<NVU32>(bigReq.size()),
                                       ws.get(), &bigIn, 0xcaf00040u, 0u, 0ull, &mapRes) == NV_GSP_RM610_OK &&
              sim.continuationCount == 1u && sim.lastAllocMemPteCount == bigPages &&
              sim.lastAllocMemFirstPfn == (pages[0] >> 12) &&
              sim.lastAllocMemLastPfn == (pages[bigPages - 1u] >> 12) &&
              mapRes.mapping.memoryAllocated && mapRes.mapping.dmaMapped &&
              mapRes.mapping.gpuVa == 0x0000002000000000ull);

    // 3. Reverse teardown: UNMAP_MEMORY_DMA -> FREE(hMemory).
    NVGspRmTeardown610Result td = {};
    checkBool("reverse teardown unmaps DMA then frees hMemory cleanly",
              nvGspUnmapAndFreeMemory610(&sim.session, &io, &timing, &budget,
                                         sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                         ws.get(), &mapRes.mapping, 0u, &td) == NV_GSP_RM610_OK &&
              td.freedCount == 2u && td.remainingCount == 0u &&
              !mapRes.mapping.dmaMapped && !mapRes.mapping.memoryAllocated &&
              sim.freedHandles.size() == 1u && sim.freedHandles[0] == 0xcaf00051u);

    // 4. MAP_MEMORY_DMA failure triggers automatic rollback FREE(hMemory) so no handle leaks!
    sim.failNextMapDma = true;
    const NVGspWprU64 fbAddr = 0x0000000040000000ull;
    const NVGspAllocMemoryList610Input fbIn = {
        0xcaf00001u, 0xcaf00002u, 0xcaf00052u, NV_GSP_RM_CLASS_MEMORY_LIST_FBMEM,
        nvGspMakeOs02Flags610(true, false, NV_GSP_OS02_COH_UNCACHED),
        0u, 0u, 0x40000ull, &fbAddr, 1u
    };
    NVGspMapToGpuVaResult610 failRes = {};
    checkBool("MAP_MEMORY_DMA RM failure automatically rolls back hMemory via FREE",
              nvGspMapMemoryToGpuVa610(&sim.session, &io, &timing, &budget,
                                       sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                       ws->reqBuf, sizeof(ws->reqBuf),
                                       ws.get(), &fbIn, 0xcaf00040u, 0u, 0ull, &failRes) == NV_GSP_RM610_ERR_RM_STATUS &&
              failRes.rollbackAttempted && failRes.rollbackSucceeded &&
              !failRes.mapping.memoryAllocated && !failRes.mapping.dmaMapped &&
              sim.freedHandles.size() == 2u && sim.freedHandles[1] == 0xcaf00052u);

    // 5. Dry mode (allowWrites=false) returns DISABLED with zero new IO.
    const NVU32 ioBefore = sim.ioCount;
    const auto ioDry = sim.io(false);
    NVGspMapToGpuVaResult610 dryRes = {};
    checkBool("dry nvGspMapMemoryToGpuVa610 returns DISABLED with zero IO",
              nvGspMapMemoryToGpuVa610(&sim.session, &ioDry, &timing, &budget,
                                       sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                       ws->reqBuf, sizeof(ws->reqBuf),
                                       ws.get(), &fbIn, 0xcaf00040u, 0u, 0ull, &dryRes) == NV_GSP_RM610_DISABLED &&
              sim.ioCount == ioBefore && !dryRes.mapping.memoryAllocated);

    // 6. Verify static constants match 610.57.04 Clang LP64 ABI & negative edges.
    checkBool("ALLOC_MEMORY fn=4, header=56B, virtual=24B",
              NV_GSP_RPC610_FN_ALLOC_MEMORY == 4u &&
              NV_GSP_RM_ALLOC_MEMORY_HDR_BYTES == 56u &&
              NV_GSP_RM_VIRTUAL_ALLOC_PARAMS_BYTES == 24u);
    checkBool("memory class constants match 0x70 / 0x81 / 0x82",
              NV_GSP_RM_CLASS_NV01_MEMORY_VIRTUAL == 0x70u &&
              NV_GSP_RM_CLASS_MEMORY_LIST_SYSTEM == 0x81u &&
              NV_GSP_RM_CLASS_MEMORY_LIST_FBMEM == 0x82u);
    checkBool("OS02 flag helper packs physicality/location/coherency bitfields accurately",
              nvGspMakeOs02Flags610(true, true, NV_GSP_OS02_COH_WRITE_COMBINE) ==
              ((1u << 4) | (2u << 8) | (2u << 12)));
    checkBool("null output pointer returns ERR_ARGUMENT cleanly",
              nvGspMapMemoryToGpuVa610(&sim.session, &io, &timing, &budget,
                                       sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                       ws->reqBuf, sizeof(ws->reqBuf),
                                       ws.get(), &fbIn, 0xcaf00040u, 0u, 0ull, nullptr) == NV_GSP_RM610_ERR_ARGUMENT);
    checkBool("empty mapping teardown is a zero-IO OK no-op",
              nvGspUnmapAndFreeMemory610(&sim.session, &ioDry, &timing, &budget,
                                         sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                         ws.get(), &dryRes.mapping, 0u, &td) == NV_GSP_RM610_OK &&
              td.freedCount == 0u && td.remainingCount == 0u);
    checkBool("faulted session refused before touching shared queue",
              ([&]() {
                  sim.session.faulted = true;
                  NVGspMapToGpuVaResult610 fRes = {};
                  const NVU32 before = sim.ioCount;
                  const auto s = nvGspMapMemoryToGpuVa610(
                      &sim.session, &io, &timing, &budget,
                      sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                      ws->reqBuf, sizeof(ws->reqBuf),
                      ws.get(), &fbIn, 0xcaf00040u, 0u, 0ull, &fRes);
                  return s == NV_GSP_RM610_ERR_RPC_TRANSPORT &&
                         fRes.lastRpcStatus == NV_GSP_RPC610_ERR_FAULTED &&
                         sim.ioCount == before;
              })());
    checkBool("oversized pteAdjust >= 4096 refused by wire codec",
              ([&]() {
                  auto badAdj = fbIn;
                  badAdj.pteAdjust = 4096u;
                  unsigned char b[128] = {};
                  NVU32 n = 0u;
                  return nvGspBuildAllocMemory610Payload(&badAdj, b, sizeof(b), &n) == NV_GSP_RM610_ERR_ARGUMENT;
              })());
    checkBool("undersized output buffer returns ERR_SIZE",
              ([&]() {
                  unsigned char small[60] = {};
                  NVU32 n = 0u;
                  return nvGspBuildAllocMemory610Payload(&fbIn, small, sizeof(small), &n) == NV_GSP_RM610_ERR_SIZE;
              })());
    checkBool("zero pteCount refused by wire codec",
              ([&]() {
                  auto badCnt = fbIn;
                  badCnt.pteCount = 0u;
                  unsigned char b[128] = {};
                  NVU32 n = 0u;
                  return nvGspBuildAllocMemory610Payload(&badCnt, b, sizeof(b), &n) == NV_GSP_RM610_ERR_ARGUMENT;
              })());
    checkBool("unsupported hClass refused by wire codec",
              ([&]() {
                  auto badCls = fbIn;
                  badCls.hClass = 0x3eu;
                  unsigned char b[128] = {};
                  NVU32 n = 0u;
                  return nvGspBuildAllocMemory610Payload(&badCls, b, sizeof(b), &n) == NV_GSP_RM610_ERR_ARGUMENT;
              })());
    checkBool("unmap on faulted session refused without IO",
              ([&]() {
                  NVGspGpuMapping610 m = {};
                  m.dmaMapped = true;
                  m.memoryAllocated = true;
                  const NVU32 before = sim.ioCount;
                  const auto s = nvGspUnmapAndFreeMemory610(
                      &sim.session, &io, &timing, &budget,
                      sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                      ws.get(), &m, 0u, &td);
                  return s == NV_GSP_RM610_ERR_RPC_TRANSPORT &&
                         td.remainingCount == 2u && sim.ioCount == before;
              })());
}

int main()
{
    testAllocMemoryWireCodec();
    testMemoryRpcsContinuationAndRollback();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
