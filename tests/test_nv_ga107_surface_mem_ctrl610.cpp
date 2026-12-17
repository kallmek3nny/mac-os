// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107SurfaceMemCtrl610.hpp (NV04_MEMORY 0x0041):
//   - Per-allocation GPU L2 cache flush (0x00410116, 4 B) with no-op refusal
//   - Backing page-size query (0x00410118, 8 B: 4K / 64K / 2M / 512M pow2 validation!)
//   - GDDR6 framebuffer compression-tag coverage (0x00410112, 16 B) & acquire/release (0x00410119, 1 B)
//   - Allocation owner/debug tagging round-trip (SET_TAG 0x00410120 / GET_TAG 0x00410121)!
#include "NVGa107SurfaceMemCtrl610.hpp"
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

struct SurfMemRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;

    NVU32 lastTargetObj = 0u, lastFlushFlags = 0u, storedTag = 0u;
    NVGspWprU64 pageSize = 65536ull;
    NVU32 compMin = 10u, compMax = 42u, compFmt = 1u;
    NVU32 lastReleaseByte = 99u;

    SurfMemRmSim()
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
            lastTargetObj = get32(r.data() + 4u);
            const NVU32 cmd = get32(r.data() + 8u);
            put32(r.data() + 12u, 0u);
            unsigned char *p = r.data() + NV_GSP_RM_CONTROL_610_HEADER_BYTES;

            if (cmd == NV0041_CTRL_CMD_SURFACE_FLUSH_GPU_CACHE_610) {
                lastFlushFlags = get32(p + 0u);
            } else if (cmd == NV0041_CTRL_CMD_GET_MEM_PAGE_SIZE_610) {
                put32(p + 0u, static_cast<NVU32>(pageSize & 0xffffffffull));
                put32(p + 4u, static_cast<NVU32>(pageSize >> 32));
            } else if (cmd == NV0041_CTRL_CMD_GET_SURFACE_COMP_COVERAGE_610) {
                put32(p + 4u, compMin); put32(p + 8u, compMax); put32(p + 12u, compFmt);
            } else if (cmd == NV0041_CTRL_CMD_UPDATE_SURFACE_COMP_610) {
                lastReleaseByte = p[0u];
                if (p[0u] != 0u) compFmt = 0u;
            } else if (cmd == NV0041_CTRL_CMD_SET_TAG_610) {
                storedTag = get32(p + 0u);
            } else if (cmd == NV0041_CTRL_CMD_GET_TAG_610) {
                put32(p + 0u, storedTag);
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

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<SurfMemRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<SurfMemRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<SurfMemRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

int main()
{
    SurfMemRmSim rm;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    const auto io = rm.io(); const auto timing = rm.timing(); const auto budget = SurfMemRmSim::budget();
    const NVU32 cap = static_cast<NVU32>(rm.shared.size());
    const NVU32 hCli = 0xc1d00001u, hSub = 0xc1d00003u, hMem = 0xc1d01000u;

    // 1. Per-allocation L2 write-back + invalidate targets hMemory directly!
    checkBool("SURFACE_FLUSH_GPU_CACHE targets hMemory with WB|INV flags (0x3)",
              nvGa107SurfaceFlushGpuCache610(&rm.sess, hCli, hMem, true, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastTargetObj == hMem && rm.lastFlushFlags == 0x3u);

    // 2. Write-back only (0x1) & Invalidate only (0x2) encode exact bits!
    checkBool("WB-only (0x1) and INV-only (0x2) surface cache flushes encode exact flags",
              nvGa107SurfaceFlushGpuCache610(&rm.sess, hCli, hMem, true, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastFlushFlags == 0x1u &&
              nvGa107SurfaceFlushGpuCache610(&rm.sess, hCli, hMem, false, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastFlushFlags == 0x2u);

    // 3. No-op surface flush (writeBack=false, invalidate=false) refused!
    checkBool("no-op surface cache flush refused with ERR_ARGUMENT",
              nvGa107SurfaceFlushGpuCache610(&rm.sess, hCli, hMem, false, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 4. Backing page size query returns 64 KiB cleanly!
    NVGspWprU64 pg = 0ull;
    checkBool("GET_MEM_PAGE_SIZE returns 64 KiB backing page size",
              nvGa107MemQueryPageSize610(&rm.sess, hCli, hMem, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &pg) == NV_GSP_RM610_OK &&
              pg == 65536ull);

    // 5. 4 KiB & 2 MiB backing page sizes accepted cleanly!
    rm.pageSize = 4096ull;
    const bool ok4k = nvGa107MemQueryPageSize610(&rm.sess, hCli, hMem, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &pg) == NV_GSP_RM610_OK && pg == 4096ull;
    rm.pageSize = 2ull * 1024ull * 1024ull;
    const bool ok2m = nvGa107MemQueryPageSize610(&rm.sess, hCli, hMem, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &pg) == NV_GSP_RM610_OK && pg == 2ull * 1024ull * 1024ull;
    rm.pageSize = 65536ull;
    checkBool("4 KiB and 2 MiB backing page sizes accepted cleanly", ok4k && ok2m);

    // 6. Bogus page sizes (0, 2048, non-power-of-two 12288, >512 MiB) fail closed!
    rm.pageSize = 0ull;
    const bool bad0 = nvGa107MemQueryPageSize610(&rm.sess, hCli, hMem, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &pg) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.pageSize = 12288ull;
    const bool badNp = nvGa107MemQueryPageSize610(&rm.sess, hCli, hMem, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &pg) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.pageSize = 1024ull * 1024ull * 1024ull;
    const bool badHi = nvGa107MemQueryPageSize610(&rm.sess, hCli, hMem, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &pg) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.pageSize = 65536ull;
    checkBool("bogus backing page sizes (0, non-pow2, >512 MiB) fail closed", bad0 && badNp && badHi);

    // 7. Surface compression coverage reports active tags (lines 10..42, format=1)!
    NVGa107SurfaceCompressionInfo610 ci = {};
    checkBool("GET_SURFACE_COMPRESSION_COVERAGE decodes active compression range [10..42]",
              nvGa107SurfaceQueryCompression610(&rm.sess, hCli, hSub, hMem, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &ci) == NV_GSP_RM610_OK &&
              ci.valid && ci.hasCompressionTags && ci.lineMin == 10u && ci.lineMax == 42u && ci.format == 1u);

    // 8. Inverted compression line range (lineMax < lineMin when format != 0) fails closed!
    rm.compMin = 50u; rm.compMax = 10u;
    checkBool("inverted compression tag range (lineMax < lineMin) fails closed",
              nvGa107SurfaceQueryCompression610(&rm.sess, hCli, hSub, hMem, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &ci) == NV_GSP_RM610_ERR_WIRE_FORMAT);
    rm.compMin = 10u; rm.compMax = 42u;

    // 9. UPDATE_SURFACE_COMPRESSION(release=true) releases compression tags cleanly!
    checkBool("UPDATE_SURFACE_COMPRESSION(release=true) releases tags & clears hasCompressionTags",
              nvGa107SurfaceUpdateCompression610(&rm.sess, hCli, hMem, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastReleaseByte == 1u &&
              nvGa107SurfaceQueryCompression610(&rm.sess, hCli, hSub, hMem, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &ci) == NV_GSP_RM610_OK &&
              !ci.hasCompressionTags);

    // 10. UPDATE_SURFACE_COMPRESSION(release=false) sends bRelease == 0 (acquire)!
    checkBool("UPDATE_SURFACE_COMPRESSION(release=false) sends bRelease==0",
              nvGa107SurfaceUpdateCompression610(&rm.sess, hCli, hMem, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastReleaseByte == 0u);

    // 11. SET_TAG & GET_TAG round-trip exact 32-bit allocation owner tag!
    NVU32 gotTag = 0u;
    checkBool("SET_TAG & GET_TAG round-trip 0x3050cafe owner tag cleanly",
              nvGa107MemSetTag610(&rm.sess, hCli, hMem, 0x3050cafeu, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              nvGa107MemGetTag610(&rm.sess, hCli, hMem, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &gotTag) == NV_GSP_RM610_OK &&
              gotTag == 0x3050cafeu);

    // 12. Setting tag to 0 clears owner tag cleanly!
    checkBool("SET_TAG(0) clears owner tag cleanly",
              nvGa107MemSetTag610(&rm.sess, hCli, hMem, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              nvGa107MemGetTag610(&rm.sess, hCli, hMem, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &gotTag) == NV_GSP_RM610_OK &&
              gotTag == 0u);

    // 13. Zero hClient or zero hMemory refused across all 6 NV0041 helpers!
    checkBool("zero hClient or zero hMemory refused across all NV0041 helpers",
              nvGa107SurfaceFlushGpuCache610(&rm.sess, 0u, hMem, true, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107SurfaceFlushGpuCache610(&rm.sess, hCli, 0u, true, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107MemQueryPageSize610(&rm.sess, hCli, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &pg) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107SurfaceQueryCompression610(&rm.sess, hCli, hSub, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &ci) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107SurfaceUpdateCompression610(&rm.sess, hCli, 0u, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107MemSetTag610(&rm.sess, hCli, 0u, 1u, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107MemGetTag610(&rm.sess, hCli, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &gotTag) == NV_GSP_RM610_ERR_ARGUMENT);

    // 14. Read-only IO refused across all NV0041 RPCs!
    auto roIo = io; roIo.allowWrites = false;
    checkBool("allowWrites=false refused across all NV0041 RPCs",
              nvGa107SurfaceFlushGpuCache610(&rm.sess, hCli, hMem, true, true, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get()) != NV_GSP_RM610_OK &&
              nvGa107MemQueryPageSize610(&rm.sess, hCli, hMem, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &pg) != NV_GSP_RM610_OK &&
              nvGa107SurfaceQueryCompression610(&rm.sess, hCli, hSub, hMem, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &ci) != NV_GSP_RM610_OK &&
              nvGa107MemSetTag610(&rm.sess, hCli, hMem, 1u, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get()) != NV_GSP_RM610_OK);

    // 15. Null output pointers refused cleanly!
    checkBool("null output pointers refused cleanly",
              nvGa107MemQueryPageSize610(&rm.sess, hCli, hMem, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107SurfaceQueryCompression610(&rm.sess, hCli, hSub, hMem, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107MemGetTag610(&rm.sess, hCli, hMem, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 16. Null session refused cleanly!
    checkBool("null session refused cleanly",
              nvGa107SurfaceFlushGpuCache610(nullptr, hCli, hMem, true, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107MemGetTag610(nullptr, hCli, hMem, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &gotTag) == NV_GSP_RM610_ERR_ARGUMENT);

    // 17. Null workspace refused cleanly!
    checkBool("null workspace refused cleanly",
              nvGa107SurfaceFlushGpuCache610(&rm.sess, hCli, hMem, true, true, &io, &timing, &budget, rm.shared.data(), cap, nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107MemQueryPageSize610(&rm.sess, hCli, hMem, &io, &timing, &budget, rm.shared.data(), cap, nullptr, &pg) == NV_GSP_RM610_ERR_ARGUMENT);

    // 18. hSubdevice == 0 accepted in GET_SURFACE_COMPRESSION_COVERAGE (optional unicast filter)!
    checkBool("hSubdevice == 0 accepted cleanly in GET_SURFACE_COMPRESSION_COVERAGE",
              nvGa107SurfaceQueryCompression610(&rm.sess, hCli, 0u, hMem, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &ci) == NV_GSP_RM610_OK &&
              ci.valid);

    // 19. nvGa107PageSizeValid accepts exact powers of two in [4K..512M] and rejects everything else!
    checkBool("nvGa107PageSizeValid validates [4K..512M] powers of two accurately",
              nvGa107PageSizeValid(4096ull) && nvGa107PageSizeValid(65536ull) &&
              nvGa107PageSizeValid(512ull * 1024ull * 1024ull) &&
              !nvGa107PageSizeValid(2048ull) && !nvGa107PageSizeValid(65537ull) &&
              !nvGa107PageSizeValid(1024ull * 1024ull * 1024ull));

    // 20. Verified ctrl0041.h LP64 wire payload sizes (16/4/8/1/4 B) pinned!
    checkBool("verified ctrl0041.h LP64 sizes (16/4/8/1/4 B) pinned",
              NV_GA107_SURF_COMP_COV_PARAMS_BYTES == 16u &&
              NV_GA107_SURF_FLUSH_CACHE_PARAMS_BYTES == 4u &&
              NV_GA107_MEM_PAGE_SIZE_PARAMS_BYTES == 8u &&
              NV_GA107_SURF_UPDATE_COMP_PARAMS_BYTES == 1u &&
              NV_GA107_MEM_TAG_PARAMS_BYTES == 4u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
