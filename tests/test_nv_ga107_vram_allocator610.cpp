// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107VramAllocator610.hpp:
//   - Initialization from GspStaticConfigInfo (usable vs protected WPR/FRTS regions)
//   - 64 KiB alignment, custom alignment (e.g. 2 MiB big-page), splitting, and
//     automatic adjacent free-block coalescing
//   - Protected WPR/FRTS span exclusion & quarantined block pinning
//   - Live integration with NVGa107GpuRuntime610 (NV01_MEMORY_LIST_FBMEM = 0x82
//     + MAP_MEMORY_DMA, automatic GDDR6 rollback on GSP failure, and quarantine
//     propagation into physical VRAM allocator on stalled job).
#include "NVGa107VramAllocator610.hpp"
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

static std::vector<unsigned char> buildWire(
    NVU32 fn, NVU32 seq, NVU32 tSeq, NVU32 rpcRes, const std::vector<unsigned char> &pl)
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

struct VramRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000u;
    NVGspWprU64 nextVa = 0x0000000500000000ull;
    bool failNextMap = false;
    NVU32 lastAllocClass = 0u;
    NVGspWprU64 lastAllocPfn = 0ull;

    VramRmSim()
    {
        nvGspBuildQueuePlan610(0u, &layout);
        shared.assign(layout.sharedBytes, 0u);
        NVGspBootCompletionResult comp = {};
        comp.status = NV_GSP_COMPLETION_OBSERVED_INIT_DONE;
        comp.stage = NV_GSP_COMPLETION_END;
        comp.clockCalls = 4u;
        comp.lastClockSample = 99000u;
        comp.sentRpcCount = 2u;
        comp.txWritePtr = 2u;
        comp.nextTxTransportSequence = 2u;
        comp.rxMessageCount = (layout.statusQueueBytes - 4096u) / 4096u;
        comp.rxHeaderOffset = 32u;
        comp.rxEntryOffset = 4096u;
        comp.rxReadPtr = 1u;
        comp.nextRxTransportSequence = 1u;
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
            const std::vector<unsigned char> pl(linear.data() + 48u, linear.data() + 16u + rpcBytes);
            if (fn == NV_GSP_RPC610_FN_ALLOC_MEMORY) {
                lastAllocClass = get32(pl.data() + 12u);
                lastAllocPfn = get64(pl.data() + 56u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, {}));
            } else if (fn == NV_GSP_RPC610_FN_MAP_MEMORY_DMA) {
                std::vector<unsigned char> r = pl;
                if (failNextMap) {
                    failNextMap = false;
                    put32(r.data() + 48u, 0x29u);
                } else {
                    const NVGspWprU64 len = get64(pl.data() + 24u);
                    put64(r.data() + 40u, nextVa);
                    nextVa += ((len + 0xffffull) & ~0xffffull);
                    put32(r.data() + 48u, 0u);
                }
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            } else if (fn == NV_GSP_RPC610_FN_UNMAP_MEMORY_DMA) {
                std::vector<unsigned char> r = pl;
                put32(r.data() + 40u, 0u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            } else if (fn == NV_GSP_RPC610_FN_FREE) {
                std::vector<unsigned char> r = pl;
                put32(r.data() + 12u, 0u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            }
        }
    }

    static NVU32 write32(void *ctx, NVU32, NVU32) { static_cast<VramRmSim *>(ctx)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *ctx, NVGspWprU64 *o) { *o = static_cast<VramRmSim *>(ctx)->now; return true; }
    static void delayUs(void *ctx, NVU32 u) { static_cast<VramRmSim *>(ctx)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {100u, 8u, 32u, 2000u, 20000000ull}; }
};

static NVGspStaticInfo610 makeGa107FbLayout()
{
    NVGspStaticInfo610 info = {};
    info.fbLength = 0x100000000ull; // 4 GiB GDDR6
    info.numFbRegions = 3u;
    // Region 0: usable 0x00100000 .. 0xEFFFFFFF (3839 MiB usable; skip low 1 MiB).
    info.fbRegions[0] = {0x00100000ull, 0xefffffffull, 100u, 1u, true, true, false};
    // Region 1: protected WPR2 + FRTS 0xF0000000 .. 0xF7FFFFFF (128 MiB protected!).
    info.fbRegions[1] = {0xf0000000ull, 0xf7ffffffull, 0u, 2u, false, false, true};
    // Region 2: usable upper tail 0xF8000000 .. 0xFFFEFFFF (~128 MiB usable).
    info.fbRegions[2] = {0xf8000000ull, 0xfffeffffull, 100u, 1u, true, true, false};
    return info;
}

static void testPhysicalVramAllocator()
{
    const auto info = makeGa107FbLayout();
    NVGa107VramAllocator610 vram = {};
    checkBool("VRAM allocator initializes from 4 GiB GA107 static FB regions excluding protected WPR",
              nvGa107VramInitFromStaticInfo610(&vram, &info) == NV_VRAM610_OK &&
              vram.initialized && vram.blockCount == 2u && vram.protectedCount == 1u &&
              vram.totalUsableBytes == (0xeff00000ull + 0x07ff0000ull));

    // Reject overlapping usable+protected region in corrupt static info.
    auto badInfo = info;
    badInfo.fbRegions[0].limit = 0xf00fffffull; // overlaps protected WPR!
    NVGa107VramAllocator610 badVram = {};
    checkBool("usable region overlapping protected WPR span is rejected",
              nvGa107VramInitFromStaticInfo610(&badVram, &badInfo) == NV_VRAM610_ERR_PROTECTED_OVERLAP);

    // Allocate 3 blocks (64K, 2M-aligned 4M, 1M) -> verify alignment, splitting, and zero WPR overlap!
    NVGspWprU64 b0 = 0ull, s0 = 0ull, b1 = 0ull, s1 = 0ull, b2 = 0ull, s2 = 0ull;
    checkBool("64 KiB round-up alloc succeeds at base 0x100000",
              nvGa107VramAllocBlock610(&vram, 4096ull, 0ull, &b0, &s0) == NV_VRAM610_OK &&
              b0 == 0x100000ull && s0 == 0x10000ull);
    checkBool("2 MiB-aligned 4 MiB alloc aligns cleanly and preserves leading free gap",
              nvGa107VramAllocBlock610(&vram, 4ull * 1024ull * 1024ull, 2ull * 1024ull * 1024ull, &b1, &s1) == NV_VRAM610_OK &&
              b1 == 0x200000ull && s1 == 4ull * 1024ull * 1024ull);
    checkBool("1 MiB alloc fits back inside leading gap or after 4 MiB block without overlap",
              nvGa107VramAllocBlock610(&vram, 1ull * 1024ull * 1024ull, 0x10000ull, &b2, &s2) == NV_VRAM610_OK &&
              !nvGa107VramSpansOverlap610(b2, s2, b0, s0) &&
              !nvGa107VramSpansOverlap610(b2, s2, b1, s1) &&
              !nvGa107VramOverlapsProtected610(&vram, b2, s2));

    // Free all 3 blocks in arbitrary order -> must coalesce cleanly back to 2 free regions!
    checkBool("freeing all 3 blocks coalesces back to exact 2 original regions and 0 allocated bytes",
              nvGa107VramFreeBlock610(&vram, b1) == NV_VRAM610_OK &&
              nvGa107VramFreeBlock610(&vram, b0) == NV_VRAM610_OK &&
              nvGa107VramFreeBlock610(&vram, b2) == NV_VRAM610_OK &&
              vram.allocatedBytes == 0ull && vram.blockCount == 2u);

    // Quarantined block cannot be freed and stays excluded from future allocations!
    checkBool("quarantined VRAM block refuses free and stays pinned in quarantinedBytes",
              nvGa107VramAllocBlock610(&vram, 0x100000ull, 0x10000ull, &b0, &s0) == NV_VRAM610_OK &&
              nvGa107VramQuarantineBlock610(&vram, b0) == NV_VRAM610_OK &&
              nvGa107VramFreeBlock610(&vram, b0) == NV_VRAM610_ERR_QUARANTINED &&
              vram.allocatedBytes == 0ull && vram.quarantinedBytes == 0x100000ull);
    checkBool("subsequent allocation skips quarantined block cleanly",
              nvGa107VramAllocBlock610(&vram, 0x100000ull, 0x10000ull, &b1, &s1) == NV_VRAM610_OK &&
              b1 == b0 + s0);

    // Negative argument / OOM guards.
    checkBool("zero size and sub-64K or non-power-of-two alignment refused",
              nvGa107VramAllocBlock610(&vram, 0ull, 0x10000ull, &b2, &s2) == NV_VRAM610_ERR_ARGUMENT &&
              nvGa107VramAllocBlock610(&vram, 0x10000ull, 4096ull, &b2, &s2) == NV_VRAM610_ERR_ARGUMENT &&
              nvGa107VramAllocBlock610(&vram, 0x10000ull, 0x30000ull, &b2, &s2) == NV_VRAM610_ERR_ARGUMENT);
    checkBool("request exceeding largest usable region returns ERR_NO_SPACE",
              nvGa107VramAllocBlock610(&vram, 0x100000000ull, 0x10000ull, &b2, &s2) == NV_VRAM610_ERR_NO_SPACE);
    checkBool("freeing unknown address returns ERR_NOT_FOUND",
              nvGa107VramFreeBlock610(&vram, 0xdead0000ull) == NV_VRAM610_ERR_NOT_FOUND);
    checkBool("null args refused cleanly",
              nvGa107VramInitFromStaticInfo610(nullptr, &info) == NV_VRAM610_ERR_ARGUMENT &&
              nvGa107VramAllocBlock610(&vram, 0x10000ull, 0x10000ull, nullptr, &s2) == NV_VRAM610_ERR_ARGUMENT);
    checkBool("uninitialized allocator refuses alloc/free/quarantine with ERR_STATE",
              ([&]() {
                  NVGa107VramAllocator610 empty = {};
                  return nvGa107VramAllocBlock610(&empty, 0x10000ull, 0x10000ull, &b2, &s2) == NV_VRAM610_ERR_STATE &&
                         nvGa107VramFreeBlock610(&empty, 0x100000ull) == NV_VRAM610_ERR_STATE &&
                         nvGa107VramQuarantineBlock610(&empty, 0x100000ull) == NV_VRAM610_ERR_STATE;
              })());
}

static void testRuntimeVidmemBridge()
{
    VramRmSim rm;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    auto rt = std::make_unique<NVGa107GpuRuntime610>();
    nvGa107RuntimeInit610(rt.get(), &rm.sess, 0xcaf00010u);
    rt->core.hClient = 0xcaf00001u;
    rt->core.hDevice = 0xcaf00002u;
    rt->coreReady = true;
    rt->virtualMemAllocated = true;

    const auto info = makeGa107FbLayout();
    NVGa107VramAllocator610 vram = {};
    nvGa107VramInitFromStaticInfo610(&vram, &info);

    const auto rmIo = rm.io();
    const auto rmTiming = rm.timing();
    const auto rmBudget = VramRmSim::budget();

    // 1. Live 8 MiB GDDR6 VRAM allocation -> registers NV01_MEMORY_LIST_FBMEM (0x82) + maps GPU VA!
    NVU32 slot = 99u;
    NVGspWprU64 gpuVa = 0ull, fbBase = 0ull;
    NVGspMapToGpuVaResult610 mapRes = {};
    checkBool("nvGa107RuntimeAllocVidmem610 allocates 8 MiB GDDR6 and maps NV01_MEMORY_LIST_FBMEM (0x82)",
              nvGa107RuntimeAllocVidmem610(rt.get(), &vram, &rmIo, &rmTiming, &rmBudget,
                  rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(),
                  8ull * 1024ull * 1024ull, 0x100000ull, NV_GSP_OS02_COH_UNCACHED,
                  &slot, &gpuVa, &fbBase, &mapRes) == NV_RT610_OK &&
              slot == 0u && gpuVa == 0x0000000500000000ull && fbBase == 0x100000ull &&
              rm.lastAllocClass == NV_GSP_RM_CLASS_MEMORY_LIST_FBMEM &&
              rm.lastAllocPfn == (fbBase >> 12) &&
              vram.allocatedBytes == 8ull * 1024ull * 1024ull);

    // 2. GSP MAP_MEMORY_DMA failure automatically rolls back the GDDR6 physical block!
    rm.failNextMap = true;
    NVU32 failSlot = 99u;
    NVGspWprU64 failVa = 0ull, failFb = 0ull;
    checkBool("GSP MAP_MEMORY_DMA failure rolls back physical GDDR6 VRAM block cleanly",
              nvGa107RuntimeAllocVidmem610(rt.get(), &vram, &rmIo, &rmTiming, &rmBudget,
                  rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(),
                  4ull * 1024ull * 1024ull, 0x10000ull, NV_GSP_OS02_COH_UNCACHED,
                  &failSlot, &failVa, &failFb, &mapRes) == NV_RT610_ERR_RM &&
              vram.allocatedBytes == 8ull * 1024ull * 1024ull);

    // 3. Clean free returns GDDR6 physical block to allocator and unmaps/frees from GSP!
    NVGspRmTeardown610Result td = {};
    checkBool("nvGa107RuntimeFreeVidmem610 unmaps/frees from GSP and returns GDDR6 block to pool",
              nvGa107RuntimeFreeVidmem610(rt.get(), &vram, &rmIo, &rmTiming, &rmBudget,
                  rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(),
                  slot, fbBase, &td) == NV_RT610_OK &&
              vram.allocatedBytes == 0ull && vram.blockCount == 2u && !rt->buffers[0].active);

    // 4. Quarantined runtime VRAM slot propagates quarantine to physical GDDR6 allocator!
    checkBool("re-allocated 2 MiB VRAM buffer propagates quarantine into GDDR6 pool on stalled job",
              nvGa107RuntimeAllocVidmem610(rt.get(), &vram, &rmIo, &rmTiming, &rmBudget,
                  rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(),
                  2ull * 1024ull * 1024ull, 0x10000ull, NV_GSP_OS02_COH_UNCACHED,
                  &slot, &gpuVa, &fbBase, &mapRes) == NV_RT610_OK &&
              ([&]() {
                  rt->buffers[slot].quarantined = true;
                  return nvGa107RuntimeFreeVidmem610(rt.get(), &vram, &rmIo, &rmTiming, &rmBudget,
                             rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(),
                             slot, fbBase, &td) == NV_RT610_ERR_QUARANTINED &&
                         vram.quarantinedBytes == 2ull * 1024ull * 1024ull &&
                         vram.allocatedBytes == 0ull;
              })());

    // 5. Event-blocked runtime refuses VRAM allocation without touching VRAM pool!
    rt->events.lockdownEngaged = true;
    checkBool("active GSP lockdown blocks nvGa107RuntimeAllocVidmem610 before allocating VRAM",
              nvGa107RuntimeAllocVidmem610(rt.get(), &vram, &rmIo, &rmTiming, &rmBudget,
                  rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(),
                  0x100000ull, 0x10000ull, NV_GSP_OS02_COH_UNCACHED,
                  &failSlot, &failVa, &failFb, &mapRes) == NV_RT610_ERR_EVENT_BLOCKED &&
              vram.allocatedBytes == 0ull);
    checkBool("all-protected FB layout refused with ERR_NO_SPACE",
              ([&]() {
                  auto allProt = info;
                  allProt.fbRegions[0].protectedRegion = true;
                  allProt.fbRegions[2].protectedRegion = true;
                  NVGa107VramAllocator610 v = {};
                  return nvGa107VramInitFromStaticInfo610(&v, &allProt) == NV_VRAM610_ERR_NO_SPACE;
              })());
    checkBool("double-quarantine is idempotent without double-counting quarantinedBytes",
              nvGa107VramQuarantineBlock610(&vram, fbBase) == NV_VRAM610_OK &&
              vram.quarantinedBytes == 2ull * 1024ull * 1024ull);
    checkBool("null runtime/workspace refused cleanly by vidmem bridge",
              nvGa107RuntimeAllocVidmem610(nullptr, &vram, &rmIo, &rmTiming, &rmBudget,
                  rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(),
                  0x10000ull, 0x10000ull, 0u, &failSlot, &failVa, &failFb, &mapRes) == NV_RT610_ERR_ARGUMENT &&
              nvGa107RuntimeFreeVidmem610(nullptr, &vram, &rmIo, &rmTiming, &rmBudget,
                  rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(),
                  0u, 0x100000ull, &td) == NV_RT610_ERR_ARGUMENT);
}

int main()
{
    testPhysicalVramAllocator();
    testRuntimeVidmemBridge();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
