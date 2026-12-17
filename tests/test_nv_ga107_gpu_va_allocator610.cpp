// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107GpuVaAllocator610.hpp:
//   - 3 isolated 40-bit zones (SHADER, POOL_CMD, SURFACE) all strictly < 1 TiB
//   - Mandatory 64 KiB guard gaps between adjacent allocations
//   - Bidirectional same-zone coalescing (never coalesces across zones!)
//   - Quarantine pinning prevents reuse/free; RC unquarantine restores cleanly
//   - Fixed 40-bit MAP_MEMORY_DMA integration (NVOS46_FLAGS_DMA_OFFSET_FIXED = 0x8000)
//     including rollback on RM error or mismatched returned GPU VA!
#include "NVGa107GpuVaAllocator610.hpp"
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
    put32(out.data() + 0u, 0xc0000001u);
    put32(out.data() + 4u, 0x2510de7eu);
    put32(out.data() + 12u, tSeq);
    put32(out.data() + 16u, 0x03000000u);
    put32(out.data() + 20u, 0x43505256u);
    put32(out.data() + 24u, rpcBytes);
    put32(out.data() + 28u, fn);
    put32(out.data() + 32u, rpcRes);
    put32(out.data() + 40u, seq);
    if (!pl.empty()) std::memcpy(out.data() + 48u, pl.data(), pl.size());
    NVU32 csum = 0u;
    const NVU32 aligned = (totalBytes + 7u) & ~7u;
    for (NVU32 i = 0u; i < aligned; i += 4u) csum ^= get32(out.data() + i);
    put32(out.data() + 8u, csum);
    return out;
}

struct FixedVaRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;
    NVU32 lastMapFlags = 0u;
    NVGspWprU64 lastRequestedDmaOffset = 0ull;
    bool failMapDma = false;
    bool corruptReturnedVa = false;
    NVU32 unmapCount = 0u, freeCount = 0u;

    FixedVaRmSim()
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
            std::vector<unsigned char> r(linear.data() + 48u, linear.data() + 16u + rpcBytes);
            if (fn == NV_GSP_RPC610_FN_ALLOC_MEMORY) {
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, {}));
            } else if (fn == NV_GSP_RPC610_FN_MAP_MEMORY_DMA) {
                lastMapFlags = get32(r.data() + 32u);
                lastRequestedDmaOffset = static_cast<NVGspWprU64>(get32(r.data() + 40u)) |
                                         (static_cast<NVGspWprU64>(get32(r.data() + 44u)) << 32);
                if (corruptReturnedVa) {
                    // Simulate firmware violating fixed-offset contract (>40-bit VA!).
                    put32(r.data() + 40u, 0x00000000u);
                    put32(r.data() + 44u, 0x00000100u); // 1 TiB!
                }
                put32(r.data() + 48u, failMapDma ? 0x0000001fu : 0u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            } else if (fn == NV_GSP_RPC610_FN_UNMAP_MEMORY_DMA) {
                ++unmapCount;
                put32(r.data() + 40u, 0u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            } else if (fn == NV_GSP_RPC610_FN_FREE) {
                ++freeCount;
                put32(r.data() + 12u, 0u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            }
        }
    }

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<FixedVaRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<FixedVaRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<FixedVaRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

int main()
{
    NVGa107GpuVaAllocator610 a = {};
    checkBool("init sets up 3 isolated 40-bit zones strictly below 1 TiB",
              nvGa107GpuVaInit610(&a) == NV_GPUVA610_OK && a.initialized && a.blockCount == 3u &&
              a.virtualLimit == NV_GA107_GPUVA_40BIT_LIMIT);

    // 1. Allocate from each of the 3 zones + verify mandatory 64 KiB guard gaps!
    NVGspWprU64 s0 = 0, s1 = 0, p0 = 0, v0 = 0, sz = 0;
    checkBool("two adjacent SHADER allocations separated by mandatory 64 KiB guard gap",
              nvGa107GpuVaAlloc610(&a, NV_GPUVA_ZONE_SHADER, 4096ull, 0ull, &s0, &sz) == NV_GPUVA610_OK &&
              s0 == NV_GA107_GPUVA_SHADER_BASE && sz == 0x10000ull &&
              nvGa107GpuVaAlloc610(&a, NV_GPUVA_ZONE_SHADER, 4096ull, 0ull, &s1, &sz) == NV_GPUVA610_OK &&
              s1 == s0 + 0x10000ull + NV_GA107_GPUVA_GUARD_BYTES);

    checkBool("POOL_CMD and SURFACE allocations honor 2 MiB alignment and stay strictly < 40-bit ceiling",
              nvGa107GpuVaAlloc610(&a, NV_GPUVA_ZONE_POOL_CMD, 0x20000ull, 0x200000ull, &p0, &sz) == NV_GPUVA610_OK &&
              (p0 & 0x1fffffull) == 0ull && p0 >= NV_GA107_GPUVA_POOL_CMD_BASE &&
              nvGa107GpuVaAlloc610(&a, NV_GPUVA_ZONE_SURFACE, 8ull * 1024ull * 1024ull, 0x200000ull, &v0, &sz) == NV_GPUVA610_OK &&
              (v0 & 0x1fffffull) == 0ull && v0 + sz < NV_GA107_GPUVA_40BIT_LIMIT);

    // 2. Bidirectional coalescing inside SHADER zone returns to 3 free blocks when all freed!
    checkBool("freeing s0 then s1 coalesces back into single SHADER free block",
              nvGa107GpuVaFree610(&a, s0) == NV_GPUVA610_OK &&
              nvGa107GpuVaFree610(&a, s1) == NV_GPUVA610_OK &&
              nvGa107GpuVaFree610(&a, p0) == NV_GPUVA610_OK &&
              nvGa107GpuVaFree610(&a, v0) == NV_GPUVA610_OK &&
              a.blockCount == 3u && a.allocatedBytes == 0ull);

    // 3. Quarantine pins GPU VA against reuse/free; unquarantine restores cleanly!
    NVGspWprU64 q0 = 0, q1 = 0;
    checkBool("quarantined GPU VA cannot be freed and is skipped by subsequent allocations",
              nvGa107GpuVaAlloc610(&a, NV_GPUVA_ZONE_SURFACE, 0x100000ull, 0ull, &q0, &sz) == NV_GPUVA610_OK &&
              nvGa107GpuVaQuarantine610(&a, q0) == NV_GPUVA610_OK &&
              a.quarantinedBytes == 0x100000ull && a.allocatedBytes == 0ull &&
              nvGa107GpuVaFree610(&a, q0) == NV_GPUVA610_ERR_QUARANTINED &&
              nvGa107GpuVaAlloc610(&a, NV_GPUVA_ZONE_SURFACE, 0x100000ull, 0ull, &q1, &sz) == NV_GPUVA610_OK &&
              q1 != q0);

    checkBool("unquarantine restores GPU VA to ALLOCATED so subsequent free coalesces back to 3 blocks",
              nvGa107GpuVaUnquarantine610(&a, q0) == NV_GPUVA610_OK &&
              a.quarantinedBytes == 0ull && a.allocatedBytes == 0x200000ull &&
              nvGa107GpuVaFree610(&a, q1) == NV_GPUVA610_OK &&
              nvGa107GpuVaFree610(&a, q0) == NV_GPUVA610_OK &&
              a.blockCount == 3u && a.allocatedBytes == 0ull);

    // 4. Verified NVOS46 flag encoding (DMA_OFFSET_FIXED = bit 15 = 0x8000).
    checkBool("NVOS46 fixed-VA flag builder encodes ACCESS + PAGE_SIZE + DMA_OFFSET_FIXED (0x8000)",
              nvGa107MakeFixedMapDmaFlags610(NV_GA107_NVOS46_ACCESS_RW, NV_GA107_NVOS46_PAGE_SIZE_BIG) == 0x8200u &&
              nvGa107MakeFixedMapDmaFlags610(NV_GA107_NVOS46_ACCESS_RO, NV_GA107_NVOS46_PAGE_SIZE_4KB) == 0x8101u);

    // 5. Fixed 40-bit MAP_MEMORY_DMA integration!
    FixedVaRmSim rm;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    const auto io = rm.io();
    const auto timing = rm.timing();
    const auto budget = FixedVaRmSim::budget();
    const NVGspWprU64 pagePhys[1] = {0x0000000180000000ull};
    const NVGspAllocMemoryList610Input allocIn = {
        0xc1d00001u, 0xc1d00002u, 0xcaf01001u, NV_GSP_RM_CLASS_MEMORY_LIST_SYSTEM,
        nvGspMakeOs02Flags610(false, false, NV_GSP_OS02_COH_CACHED),
        0u, 0u, 0x10000ull, pagePhys, 1u
    };
    NVGspMapToGpuVaResult610 mapRes = {};
    checkBool("nvGa107AllocAndMapFixedGpuVa610 maps at exact 40-bit POOL_CMD VA with NVOS46_DMA_OFFSET_FIXED",
              nvGa107AllocAndMapFixedGpuVa610(
                  &a, NV_GPUVA_ZONE_POOL_CMD, 0x10000ull,
                  NV_GA107_NVOS46_ACCESS_RW, NV_GA107_NVOS46_PAGE_SIZE_DEFAULT,
                  &rm.sess, &io, &timing, &budget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                  ws->reqBuf, sizeof(ws->reqBuf), ws.get(), &allocIn, 0xcaf00010u, &mapRes) == NV_GSP_RM610_OK &&
              rm.lastMapFlags == NV_GA107_NVOS46_DMA_OFFSET_FIXED_BIT &&
              rm.lastRequestedDmaOffset == NV_GA107_GPUVA_POOL_CMD_BASE &&
              mapRes.mapping.gpuVa == NV_GA107_GPUVA_POOL_CMD_BASE &&
              a.allocatedBytes == 0x10000ull);
    nvGa107GpuVaFree610(&a, mapRes.mapping.gpuVa);

    // 6. Rollback on MAP_MEMORY_DMA RM error releases VA cleanly.
    rm.failMapDma = true;
    checkBool("MAP_MEMORY_DMA RM failure rolls back GPU VA cleanly (0 leaked VA)",
              nvGa107AllocAndMapFixedGpuVa610(
                  &a, NV_GPUVA_ZONE_SHADER, 0x10000ull,
                  NV_GA107_NVOS46_ACCESS_RO, NV_GA107_NVOS46_PAGE_SIZE_4KB,
                  &rm.sess, &io, &timing, &budget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                  ws->reqBuf, sizeof(ws->reqBuf), ws.get(), &allocIn, 0xcaf00010u, &mapRes) != NV_GSP_RM610_OK &&
              a.allocatedBytes == 0ull && a.blockCount == 3u);
    rm.failMapDma = false;

    // 7. Firmware returning corrupted >40-bit VA triggers automatic UNMAP + FREE + VA rollback!
    rm.corruptReturnedVa = true;
    const NVU32 unmapsBefore = rm.unmapCount, freesBefore = rm.freeCount;
    checkBool("firmware violating fixed 40-bit VA contract triggers automatic UNMAP + FREE + VA rollback",
              nvGa107AllocAndMapFixedGpuVa610(
                  &a, NV_GPUVA_ZONE_SHADER, 0x10000ull,
                  NV_GA107_NVOS46_ACCESS_RO, NV_GA107_NVOS46_PAGE_SIZE_4KB,
                  &rm.sess, &io, &timing, &budget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                  ws->reqBuf, sizeof(ws->reqBuf), ws.get(), &allocIn, 0xcaf00010u, &mapRes) == NV_GSP_RM610_ERR_WIRE_FORMAT &&
              rm.unmapCount == unmapsBefore + 1u && rm.freeCount == freesBefore + 1u &&
              a.allocatedBytes == 0ull && a.blockCount == 3u);
    rm.corruptReturnedVa = false;

    // 8. Argument & edge guards.
    NVGa107GpuVaAllocator610 bad = {};
    checkBool("init refuses >1 TiB or too-small virtualLimit",
              nvGa107GpuVaInit610(&bad, NV_GA107_GPUVA_40BIT_LIMIT + 0x10000ull) == NV_GPUVA610_ERR_ARGUMENT &&
              nvGa107GpuVaInit610(&bad, 0x10000000ull) == NV_GPUVA610_ERR_ARGUMENT);

    checkBool("uninitialized allocator refuses alloc/free/quarantine",
              nvGa107GpuVaAlloc610(&bad, NV_GPUVA_ZONE_SHADER, 4096ull, 0ull, &s0, &sz) == NV_GPUVA610_ERR_STATE &&
              nvGa107GpuVaFree610(&bad, 0x100000000ull) == NV_GPUVA610_ERR_STATE &&
              nvGa107GpuVaQuarantine610(&bad, 0x100000000ull) == NV_GPUVA610_ERR_STATE);

    checkBool("invalid zone, zero length, non-power-of-two align, and <64 KiB align refused",
              nvGa107GpuVaAlloc610(&a, NV_GPUVA_ZONE_COUNT, 4096ull, 0ull, &s0, &sz) == NV_GPUVA610_ERR_ARGUMENT &&
              nvGa107GpuVaAlloc610(&a, NV_GPUVA_ZONE_SHADER, 0ull, 0ull, &s0, &sz) == NV_GPUVA610_ERR_ARGUMENT &&
              nvGa107GpuVaAlloc610(&a, NV_GPUVA_ZONE_SHADER, 4096ull, 0x30000ull, &s0, &sz) == NV_GPUVA610_ERR_ARGUMENT &&
              nvGa107GpuVaAlloc610(&a, NV_GPUVA_ZONE_SHADER, 4096ull, 4096ull, &s0, &sz) == NV_GPUVA610_ERR_ARGUMENT);

    checkBool("request exceeding SHADER zone capacity (5 GiB > 4 GiB) returns ERR_NO_SPACE",
              nvGa107GpuVaAlloc610(&a, NV_GPUVA_ZONE_SHADER, 5ull * 1024ull * 1024ull * 1024ull, 0ull, &s0, &sz) == NV_GPUVA610_ERR_NO_SPACE);

    checkBool("freeing or quarantining unknown VA returns ERR_NOT_FOUND",
              nvGa107GpuVaFree610(&a, 0x0000000123450000ull) == NV_GPUVA610_ERR_NOT_FOUND &&
              nvGa107GpuVaQuarantine610(&a, 0x0000000123450000ull) == NV_GPUVA610_ERR_NOT_FOUND &&
              nvGa107GpuVaUnquarantine610(&a, 0x0000000123450000ull) == NV_GPUVA610_ERR_NOT_FOUND);

    // 9. Alignment lead-split & middle-free coalescing check.
    NVGspWprU64 m0 = 0, m1 = 0, m2 = 0;
    checkBool("aligned middle split (lead + alloc + trail) and out-of-order frees coalesce completely",
              nvGa107GpuVaAlloc610(&a, NV_GPUVA_ZONE_POOL_CMD, 0x10000ull, 0x10000ull, &m0, &sz) == NV_GPUVA610_OK &&
              nvGa107GpuVaAlloc610(&a, NV_GPUVA_ZONE_POOL_CMD, 0x10000ull, 0x200000ull, &m1, &sz) == NV_GPUVA610_OK &&
              nvGa107GpuVaAlloc610(&a, NV_GPUVA_ZONE_POOL_CMD, 0x10000ull, 0x10000ull, &m2, &sz) == NV_GPUVA610_OK &&
              nvGa107GpuVaFree610(&a, m1) == NV_GPUVA610_OK &&
              nvGa107GpuVaFree610(&a, m0) == NV_GPUVA610_OK &&
              nvGa107GpuVaFree610(&a, m2) == NV_GPUVA610_OK &&
              a.blockCount == 3u && a.allocatedBytes == 0ull);

    // 10. Double quarantine and double unquarantine are idempotent.
    checkBool("idempotent quarantine/unquarantine do not double-count bytes",
              nvGa107GpuVaAlloc610(&a, NV_GPUVA_ZONE_SHADER, 0x20000ull, 0ull, &s0, &sz) == NV_GPUVA610_OK &&
              nvGa107GpuVaQuarantine610(&a, s0) == NV_GPUVA610_OK &&
              nvGa107GpuVaQuarantine610(&a, s0) == NV_GPUVA610_OK &&
              a.quarantinedBytes == 0x20000ull &&
              nvGa107GpuVaUnquarantine610(&a, s0) == NV_GPUVA610_OK &&
              nvGa107GpuVaUnquarantine610(&a, s0) == NV_GPUVA610_OK &&
              a.allocatedBytes == 0x20000ull && a.quarantinedBytes == 0ull &&
              nvGa107GpuVaFree610(&a, s0) == NV_GPUVA610_OK);

    // 11. Null pointer guards.
    checkBool("null pointer arguments refused cleanly across all GPU VA allocator helpers",
              nvGa107GpuVaInit610(nullptr) == NV_GPUVA610_ERR_ARGUMENT &&
              nvGa107GpuVaAlloc610(&a, NV_GPUVA_ZONE_SHADER, 4096ull, 0ull, nullptr, &sz) == NV_GPUVA610_ERR_ARGUMENT &&
              nvGa107GpuVaFree610(nullptr, 0x100000000ull) == NV_GPUVA610_ERR_ARGUMENT &&
              nvGa107GpuVaQuarantine610(nullptr, 0x100000000ull) == NV_GPUVA610_ERR_ARGUMENT &&
              nvGa107GpuVaUnquarantine610(nullptr, 0x100000000ull) == NV_GPUVA610_ERR_ARGUMENT);

    // 12. Guard gap conservation: totalFreeBytes + allocated + guard returns to exact initial capacity!
    NVGa107GpuVaAllocator610 fresh = {};
    nvGa107GpuVaInit610(&fresh);
    checkBool("totalFreeBytes equals exact initial free capacity after all frees",
              a.totalFreeBytes == fresh.totalFreeBytes);

    // 13. Same-zone isolation: adjacent zones never merge even when both are FREE.
    checkBool("all 3 zones remain strictly distinct after coalescing",
              a.blocks[0].zone == NV_GPUVA_ZONE_SHADER &&
              a.blocks[1].zone == NV_GPUVA_ZONE_POOL_CMD &&
              a.blocks[2].zone == NV_GPUVA_ZONE_SURFACE);

    // 14. Custom smaller virtualLimit (e.g. 128 GiB) constrains SURFACE zone accurately.
    NVGa107GpuVaAllocator610 lim = {};
    const NVGspWprU64 lim128 = 128ull * 1024ull * 1024ull * 1024ull;
    checkBool("custom 128 GiB virtualLimit caps SURFACE zone accurately",
              nvGa107GpuVaInit610(&lim, lim128) == NV_GPUVA610_OK &&
              lim.blocks[2].base + lim.blocks[2].size == lim128);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
