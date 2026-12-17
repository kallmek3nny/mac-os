// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107FbCacheFlush610.hpp:
//   - Full-cache GPU L2 write-back + invalidate + FB_FLUSH (0x2080130e, 4024 B)
//   - Address-array L2 flush across physical blocks (up to 500 addresses)
//   - Live L2 cache power/write-back/bypass/RCM inspection (0x20801315, 16 B)
//   - Live GDDR6 FB region map decoding (0x20801320, 904 B: usable + GSP carveout!)
//   - FBP/LTC/LTS L2 cache slice topology aggregation (0x20801328, 20 B/FBP)!
#include "NVGa107FbCacheFlush610.hpp"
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

struct FbCacheRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    NVGspRmCoreHandles610 core = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;

    NVU32 lastFlushFlags = 0u, lastFlushAddrCount = 0u, lastFlushAlign = 0u;
    NVGspWprU64 lastFlushAddr0 = 0ull, lastFlushBlockSz = 0ull;
    NVU32 cachePower = 0u, cacheWriteMode = 1u, cacheBypass = 0u, cacheRcm = 0u;
    bool invertRegionLimit = false;
    NVU32 numRegions = 2u;
    NVU32 ltcPerFbp = 2u, ltsPerFbp = 4u; // GA107 128-bit bus: 2 FBPs * 2 LTCs = 4 LTCs (16 LTS slices)

    FbCacheRmSim()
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

            if (cmd == NV2080_CTRL_CMD_FB_FLUSH_GPU_CACHE_610) {
                lastFlushAddr0 = static_cast<NVGspWprU64>(get32(p + 0u)) |
                                 (static_cast<NVGspWprU64>(get32(p + 4u)) << 32);
                lastFlushAddrCount = get32(p + 4000u);
                lastFlushAlign = get32(p + 4004u);
                lastFlushBlockSz = static_cast<NVGspWprU64>(get32(p + 4008u)) |
                                   (static_cast<NVGspWprU64>(get32(p + 4012u)) << 32);
                lastFlushFlags = get32(p + 4016u);
            } else if (cmd == NV2080_CTRL_CMD_FB_GET_GPU_CACHE_INFO_610) {
                put32(p + 0u, cachePower); put32(p + 4u, cacheWriteMode);
                put32(p + 8u, cacheBypass); put32(p + 12u, cacheRcm);
            } else if (cmd == NV2080_CTRL_CMD_FB_GET_FB_REGION_INFO_610) {
                put32(p + 0u, numRegions);
                // Region 0: usable 3.75 GiB (0x0..0xefffffff) with 16 MiB reserved
                unsigned char *r0 = p + 8u;
                put64(r0 + 0u, invertRegionLimit ? 0x20000000ull : 0x00000000ull);
                put64(r0 + 8u, invertRegionLimit ? 0x10000000ull : 0xefffffffull);
                put64(r0 + 16u, 0x01000000ull); // 16 MiB reserved
                put32(r0 + 24u, 100u); r0[28u] = 1u; r0[29u] = 1u; r0[30u] = 0u;
                put32(r0 + 52u, NV_GA107_FB_REGION_TAG_NONE);
                // Region 1: 256 MiB GSP WPR2 carveout (0xf0000000..0xffffffff)
                unsigned char *r1 = p + 8u + NV_GA107_FB_REGION_ENTRY_BYTES;
                put64(r1 + 0u, 0xf0000000ull); put64(r1 + 8u, 0xffffffffull);
                put64(r1 + 16u, 0ull);
                put32(r1 + 24u, 100u); r1[28u] = 0u; r1[29u] = 0u; r1[30u] = 1u;
                put32(r1 + 52u, NV_GA107_FB_REGION_TAG_GSP_CARVEOUT);
            } else if (cmd == NV2080_CTRL_CMD_FB_GET_LTC_INFO_FOR_FBP_610) {
                put32(p + 4u, 0x3u); put32(p + 8u, ltcPerFbp);
                put32(p + 12u, 0xfu); put32(p + 16u, ltsPerFbp);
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

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<FbCacheRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<FbCacheRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<FbCacheRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

int main()
{
    FbCacheRmSim rm;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    auto flushWs = std::make_unique<NVGa107FbCacheFlushWorkspace610>();
    const auto io = rm.io(); const auto timing = rm.timing(); const auto budget = FbCacheRmSim::budget();
    const NVU32 cap = static_cast<NVU32>(rm.shared.size());

    // 1. Full-cache L2 write-back + invalidate + FB_FLUSH on SYSMEM aperture!
    checkBool("full-cache SYSMEM write-back + invalidate + FB_FLUSH encodes exact flags",
              nvGa107FbFlushGpuCacheFull610(&rm.sess, &rm.core, NV_GA107_FB_FLUSH_APERTURE_SYSMEM,
                                            true, true, true, &io, &timing, &budget,
                                            rm.shared.data(), cap, ws.get(), flushWs.get()) == NV_GSP_RM610_OK &&
              rm.lastFlushFlags == (NV_GA107_FB_FLUSH_APERTURE_SYSMEM |
                                    NV_GA107_FB_FLUSH_FLAG_WRITE_BACK |
                                    NV_GA107_FB_FLUSH_FLAG_INVALIDATE |
                                    NV_GA107_FB_FLUSH_FLAG_MODE_FULL_CACHE |
                                    NV_GA107_FB_FLUSH_FLAG_FB_FLUSH));

    // 2. Full-cache VIDMEM write-back only (no invalidate, no fbFlush).
    checkBool("full-cache VIDMEM write-back-only encodes exact flags without invalidate/fbFlush",
              nvGa107FbFlushGpuCacheFull610(&rm.sess, &rm.core, NV_GA107_FB_FLUSH_APERTURE_VIDMEM,
                                            true, false, false, &io, &timing, &budget,
                                            rm.shared.data(), cap, ws.get(), flushWs.get()) == NV_GSP_RM610_OK &&
              rm.lastFlushFlags == (NV_GA107_FB_FLUSH_FLAG_WRITE_BACK | NV_GA107_FB_FLUSH_FLAG_MODE_FULL_CACHE));

    // 3. No-op flush (writeBack=false, invalidate=false, fbFlush=false) or bad aperture (>2) refused!
    checkBool("no-op flush & invalid aperture (>2) refused with ERR_ARGUMENT",
              nvGa107FbFlushGpuCacheFull610(&rm.sess, &rm.core, NV_GA107_FB_FLUSH_APERTURE_VIDMEM,
                                            false, false, false, &io, &timing, &budget,
                                            rm.shared.data(), cap, ws.get(), flushWs.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FbFlushGpuCacheFull610(&rm.sess, &rm.core, 3u,
                                            true, false, false, &io, &timing, &budget,
                                            rm.shared.data(), cap, ws.get(), flushWs.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 4. Address-array L2 flush encodes exact addresses, count, shift, block size, and MODE_ADDRESS_ARRAY (0)!
    const NVGspWprU64 addrs[3] = {0x123456000ull, 0x123457000ull, 0x123458000ull};
    checkBool("address-array L2 flush encodes 3 64-bit addresses, 4 KiB blocks, MODE_ADDRESS_ARRAY=0",
              nvGa107FbFlushGpuCacheAddresses610(&rm.sess, &rm.core, NV_GA107_FB_FLUSH_APERTURE_SYSMEM,
                                                 addrs, 3u, 12u, 4096ull, true, true, false,
                                                 &io, &timing, &budget, rm.shared.data(), cap,
                                                 ws.get(), flushWs.get()) == NV_GSP_RM610_OK &&
              rm.lastFlushAddr0 == 0x123456000ull && rm.lastFlushAddrCount == 3u &&
              rm.lastFlushAlign == 12u && rm.lastFlushBlockSz == 4096ull &&
              (rm.lastFlushFlags & NV_GA107_FB_FLUSH_FLAG_MODE_FULL_CACHE) == 0u);

    // 5. Zero addressCount, >500 addresses, or zero blockSizeBytes refused!
    checkBool("empty/>500 address array or 0 blockSize refused with ERR_ARGUMENT",
              nvGa107FbFlushGpuCacheAddresses610(&rm.sess, &rm.core, 0u, addrs, 0u, 12u, 4096ull, true, false, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), flushWs.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FbFlushGpuCacheAddresses610(&rm.sess, &rm.core, 0u, addrs, 501u, 12u, 4096ull, true, false, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), flushWs.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FbFlushGpuCacheAddresses610(&rm.sess, &rm.core, 0u, addrs, 1u, 12u, 0ull, true, false, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), flushWs.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 6. Query GPU L2 cache info -> enabled, write-back, non-bypass, FULL RCM!
    NVGa107GpuCacheInfo610 ci = {};
    checkBool("FB_GET_GPU_CACHE_INFO reports L2 enabled, write-back, active caching",
              nvGa107FbGetGpuCacheInfo610(&rm.sess, &rm.core, &io, &timing, &budget,
                                          rm.shared.data(), cap, ws.get(), &ci) == NV_GSP_RM610_OK &&
              ci.valid && ci.powerState == 0u && ci.writeMode == 1u && ci.bypassMode == 0u && ci.l2EnabledAndCaching);

    // 7. L2 bypass mode sets l2EnabledAndCaching = false.
    rm.cacheBypass = 1u;
    checkBool("L2 bypass mode reports l2EnabledAndCaching == false",
              nvGa107FbGetGpuCacheInfo610(&rm.sess, &rm.core, &io, &timing, &budget,
                                          rm.shared.data(), cap, ws.get(), &ci) == NV_GSP_RM610_OK &&
              ci.valid && !ci.l2EnabledAndCaching);
    rm.cacheBypass = 0u;

    // 8. L2 ZERO_CACHE RCM state sets l2EnabledAndCaching = false.
    rm.cacheRcm = 3u;
    checkBool("L2 ZERO_CACHE RCM state reports l2EnabledAndCaching == false",
              nvGa107FbGetGpuCacheInfo610(&rm.sess, &rm.core, &io, &timing, &budget,
                                          rm.shared.data(), cap, ws.get(), &ci) == NV_GSP_RM610_OK &&
              ci.valid && !ci.l2EnabledAndCaching);
    rm.cacheRcm = 0u;

    // 9. Live GDDR6 FB region map decodes 3.75 GiB usable (-16 MiB reserved) + 256 MiB GSP carveout!
    NVGa107FbRegionMap610 fmap = {};
    checkBool("FB_GET_FB_REGION_INFO decodes usable GDDR6, 16 MiB reserved & 256 MiB GSP carveout",
              nvGa107FbGetRegionInfo610(&rm.sess, &rm.core, &io, &timing, &budget,
                                        rm.shared.data(), cap, ws.get(), &fmap) == NV_GSP_RM610_OK &&
              fmap.valid && fmap.regionCount == 2u &&
              fmap.regions[0].supportCompressed && fmap.regions[0].supportIso && !fmap.regions[0].isProtected &&
              fmap.regions[1].isProtected && fmap.regions[1].regionTag == NV_GA107_FB_REGION_TAG_GSP_CARVEOUT &&
              fmap.gspCarveoutBytes == 0x10000000ull &&
              fmap.totalReservedBytes == 0x01000000ull &&
              fmap.totalUsableBytes == (0xf0000000ull - 0x01000000ull));

    // 10. Inverted FB region (limit < base) fails closed!
    rm.invertRegionLimit = true;
    checkBool("inverted FB region (limit < base) fails closed (ERR_WIRE_FORMAT)",
              nvGa107FbGetRegionInfo610(&rm.sess, &rm.core, &io, &timing, &budget,
                                        rm.shared.data(), cap, ws.get(), &fmap) == NV_GSP_RM610_ERR_WIRE_FORMAT);
    rm.invertRegionLimit = false;

    // 11. Zero or >16 FB regions fail closed!
    rm.numRegions = 0u;
    const bool zReg = nvGa107FbGetRegionInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &fmap) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.numRegions = 20u;
    const bool oReg = nvGa107FbGetRegionInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &fmap) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.numRegions = 2u;
    checkBool("zero or >16 FB regions fail closed", zReg && oReg);

    // 12. FBP/LTC/LTS L2 cache topology aggregates 2 FBPs -> 4 LTCs, 8 LTS slices!
    NVGa107FbLtcTopology610 ltc = {};
    checkBool("FB_GET_LTC_INFO_FOR_FBP aggregates GA107 2-FBP -> 4 LTCs & 8 LTS slices",
              nvGa107FbGetLtcTopology610(&rm.sess, &rm.core, 0x3u, &io, &timing, &budget,
                                         rm.shared.data(), cap, ws.get(), &ltc) == NV_GSP_RM610_OK &&
              ltc.valid && ltc.fbpCount == 2u && ltc.totalLtcCount == 4u && ltc.totalLtsCount == 8u &&
              ltc.ltcCountPerFbp[0] == 2u && ltc.ltcCountPerFbp[1] == 2u);

    // 13. Zero LTC count fails closed!
    rm.ltcPerFbp = 0u;
    checkBool("zero total LTC count fails closed (ERR_WIRE_FORMAT)",
              nvGa107FbGetLtcTopology610(&rm.sess, &rm.core, 0x3u, &io, &timing, &budget,
                                         rm.shared.data(), cap, ws.get(), &ltc) == NV_GSP_RM610_ERR_WIRE_FORMAT);
    rm.ltcPerFbp = 2u;

    // 14. Zero or out-of-range fbpMask (>= bit 8) refused!
    checkBool("zero or out-of-range fbpMask refused with ERR_ARGUMENT",
              nvGa107FbGetLtcTopology610(&rm.sess, &rm.core, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &ltc) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FbGetLtcTopology610(&rm.sess, &rm.core, 0x100u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &ltc) == NV_GSP_RM610_ERR_ARGUMENT);

    // 15. Read-only IO refused across all 5 FB cache/region/LTC RPCs.
    auto roIo = io; roIo.allowWrites = false;
    checkBool("allowWrites=false refused across FB cache/region/LTC RPCs",
              nvGa107FbFlushGpuCacheFull610(&rm.sess, &rm.core, 0u, true, true, false, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), flushWs.get()) != NV_GSP_RM610_OK &&
              nvGa107FbGetGpuCacheInfo610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &ci) != NV_GSP_RM610_OK &&
              nvGa107FbGetRegionInfo610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &fmap) != NV_GSP_RM610_OK &&
              nvGa107FbGetLtcTopology610(&rm.sess, &rm.core, 0x3u, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &ltc) != NV_GSP_RM610_OK);

    // 16. Unallocated subdevice refused cleanly.
    auto noSub = rm.core; noSub.subdeviceAllocated = false;
    checkBool("unallocated subdevice refused cleanly across FB RPCs",
              nvGa107FbFlushGpuCacheFull610(&rm.sess, &noSub, 0u, true, true, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), flushWs.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FbGetRegionInfo610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &fmap) == NV_GSP_RM610_ERR_ARGUMENT);

    // 17. Null flushWs or null output pointers refused cleanly.
    checkBool("null flushWs or null output pointers refused cleanly",
              nvGa107FbFlushGpuCacheFull610(&rm.sess, &rm.core, 0u, true, false, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FbFlushGpuCacheAddresses610(&rm.sess, &rm.core, 0u, nullptr, 1u, 12u, 4096ull, true, false, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), flushWs.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FbGetGpuCacheInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FbGetRegionInfo610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FbGetLtcTopology610(&rm.sess, &rm.core, 0x1u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 18. Single FBP (non-contiguous mask 0x4 -> FBP 2) queries cleanly.
    checkBool("non-contiguous fbpMask 0x4 queries FBP 2 accurately",
              nvGa107FbGetLtcTopology610(&rm.sess, &rm.core, 0x4u, &io, &timing, &budget,
                                         rm.shared.data(), cap, ws.get(), &ltc) == NV_GSP_RM610_OK &&
              ltc.fbpCount == 1u && ltc.ltcCountPerFbp[2] == 2u && ltc.ltcCountPerFbp[0] == 0u);

    // 19. PEER aperture full flush succeeds with exact aperture bits (2).
    checkBool("PEER aperture full flush encodes aperture == 2",
              nvGa107FbFlushGpuCacheFull610(&rm.sess, &rm.core, NV_GA107_FB_FLUSH_APERTURE_PEER,
                                            false, true, false, &io, &timing, &budget,
                                            rm.shared.data(), cap, ws.get(), flushWs.get()) == NV_GSP_RM610_OK &&
              (rm.lastFlushFlags & 0x3u) == NV_GA107_FB_FLUSH_APERTURE_PEER);

    // 20. Verified LP64 wire payload sizes (4024 / 16 / 56 / 904 / 20 B) pinned!
    checkBool("verified LP64 wire payload sizes (4024/16/56/904/20 B) pinned",
              NV_GA107_FB_FLUSH_PARAMS_BYTES == 4024u &&
              NV_GA107_FB_CACHE_INFO_PARAMS_BYTES == 16u &&
              NV_GA107_FB_REGION_ENTRY_BYTES == 56u &&
              NV_GA107_FB_REGION_INFO_PARAMS_BYTES == 904u &&
              NV_GA107_FB_LTC_INFO_PARAMS_BYTES == 20u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
