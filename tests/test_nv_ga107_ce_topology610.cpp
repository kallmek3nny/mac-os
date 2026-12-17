// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107CeTopology610.hpp:
//   - NV2080_CTRL_CMD_CE_GET_CAPS_V2 (0x20802a03, 8 B) & CE_GET_CE_PCE_MASK (0x20802a02, 8 B)
//   - Automatic full-duplex GA107 async LCE selection:
//       COPY0/1 = GRCE (skipped for async!),
//       COPY2   = SYSMEM_READ async Host->VRAM upload LCE,
//       COPY3   = SYSMEM_WRITE async VRAM->Host PRIME readback LCE (distinct from COPY2!),
//       COPY4   = PIPELINED_BL + BL_GT_64K VRAM<->VRAM Blocklinear LCE,
//       COPY5   = DECOMP-only CE (must NEVER be picked for async copies!)
#include "NVGa107CeTopology610.hpp"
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

struct CeRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    NVGspRmCoreHandles610 core = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;

    unsigned char caps0[10] = {};
    unsigned char caps1[10] = {};
    NVU32 pceMasks[10] = {};

    CeRmSim()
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

        // Authentic GA107 mobile CE floorplan:
        // COPY0: GRCE (shared with GR0)
        caps0[0] = NV_GA107_CE_CAP0_GRCE | NV_GA107_CE_CAP0_SHARED | NV_GA107_CE_CAP0_SYSMEM;
        caps1[0] = NV_GA107_CE_CAP1_PIPELINED_BL; pceMasks[0] = 0x1u;
        // COPY2: Dedicated async SYSMEM_READ (Host -> VRAM upload!)
        caps0[2] = NV_GA107_CE_CAP0_SYSMEM | NV_GA107_CE_CAP0_SYSMEM_READ | NV_GA107_CE_CAP0_BL_GT_64K;
        caps1[2] = NV_GA107_CE_CAP1_PIPELINED_BL; pceMasks[2] = 0x2u;
        // COPY3: Dedicated async SYSMEM_WRITE (VRAM -> Host PRIME readback!)
        caps0[3] = NV_GA107_CE_CAP0_SYSMEM | NV_GA107_CE_CAP0_SYSMEM_WRITE;
        caps1[3] = NV_GA107_CE_CAP1_NONPIPELINED_BL; pceMasks[3] = 0x4u;
        // COPY4: High-bandwidth 2-PCE pipelined Blocklinear VRAM<->VRAM LCE
        caps0[4] = NV_GA107_CE_CAP0_BL_GT_64K | NV_GA107_CE_CAP0_P2P;
        caps1[4] = NV_GA107_CE_CAP1_PIPELINED_BL | NV_GA107_CE_CAP1_SCRUB; pceMasks[4] = 0x18u;
        // COPY5: DECOMP-only CE (must NEVER be picked for async copies!)
        caps0[5] = NV_GA107_CE_CAP0_SYSMEM | NV_GA107_CE_CAP0_SYSMEM_READ | NV_GA107_CE_CAP0_SYSMEM_WRITE;
        caps1[5] = NV_GA107_CE_CAP1_DECOMP | NV_GA107_CE_CAP1_PIPELINED_BL; pceMasks[5] = 0x20u;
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
            const NVU32 eng = get32(p + 0u);
            const NVU32 idx = (eng >= NV_GA107_CE_ENGINE_TYPE_COPY0) ? (eng - NV_GA107_CE_ENGINE_TYPE_COPY0) : 99u;
            if (idx < 10u) {
                if (cmd == NV2080_CTRL_CMD_CE_GET_CAPS_V2_610) {
                    p[4u] = caps0[idx]; p[5u] = caps1[idx];
                } else if (cmd == NV2080_CTRL_CMD_CE_GET_CE_PCE_MASK_610) {
                    put32(p + 4u, pceMasks[idx]);
                }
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

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<CeRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<CeRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<CeRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

int main()
{
    CeRmSim rm;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    const auto io = rm.io(); const auto timing = rm.timing(); const auto budget = CeRmSim::budget();
    const NVU32 cap = static_cast<NVU32>(rm.shared.size());

    // 1. Discover full GA107 CE topology across COPY0..5 (bitmask 0x3f).
    NVGa107CeTopology610 topo = {};
    checkBool("discoverCeTopology probes COPY0..5 and marks 5 present engines (COPY1 stubbed -> 0 PCEs)",
              nvGa107DiscoverCeTopology610(&rm.sess, &rm.core, 0x3fu, &io, &timing, &budget,
                                           rm.shared.data(), cap, ws.get(), &topo) == NV_GSP_RM610_OK &&
              topo.valid && topo.presentCount == 5u &&
              !topo.engines[1].present && topo.engines[4].pceCount == 2u);

    // 2. Optimal full-duplex async roles: COPY2 = Upload (SYSMEM_READ), COPY3 = PRIME Readback (SYSMEM_WRITE)!
    checkBool("optimal async roles select COPY2 (Upload), distinct COPY3 (PRIME Readback), COPY4 (2-PCE Blocklinear), COPY0 (GRCE)",
              topo.asyncUploadCopyIdx == 2u &&
              topo.asyncPrimeReadCopyIdx == 3u &&
              topo.blocklinearCopyIdx == 4u &&
              topo.grceCopyIdx == 0u);

    // 3. DECOMP-only COPY5 is strictly excluded from async copy selection even with high cap bits!
    checkBool("DECOMP-only COPY5 flagged isDecompOnly & never picked for async copy roles",
              topo.engines[5].isDecompOnly &&
              topo.asyncUploadCopyIdx != 5u &&
              topo.asyncPrimeReadCopyIdx != 5u &&
              topo.blocklinearCopyIdx != 5u);

    // 4. SCRUB capability decoded on COPY4.
    checkBool("COPY4 decodes isScrub && supportsPipelinedBl && supportsBlGt64k",
              topo.engines[4].isScrub && topo.engines[4].supportsPipelinedBl && topo.engines[4].supportsBlGt64k);

    // 5. GRCE-only SKU fallback: probing ONLY COPY0 falls back to COPY0 cleanly!
    NVGa107CeTopology610 grceOnly = {};
    checkBool("GRCE-only SKU (COPY0 only) falls back cleanly to COPY0 for upload & PRIME readback",
              nvGa107DiscoverCeTopology610(&rm.sess, &rm.core, 0x01u, &io, &timing, &budget,
                                           rm.shared.data(), cap, ws.get(), &grceOnly) == NV_GSP_RM610_OK &&
              grceOnly.asyncUploadCopyIdx == 0u && grceOnly.asyncPrimeReadCopyIdx == 0u && grceOnly.grceCopyIdx == 0u);

    // 6. Single async LCE SKU (COPY2 only) reuses COPY2 for both upload & PRIME readback!
    NVGa107CeTopology610 singleAsync = {};
    checkBool("single async LCE (COPY2 only) assigns COPY2 to both upload & PRIME readback",
              nvGa107DiscoverCeTopology610(&rm.sess, &rm.core, 0x04u, &io, &timing, &budget,
                                           rm.shared.data(), cap, ws.get(), &singleAsync) == NV_GSP_RM610_OK &&
              singleAsync.asyncUploadCopyIdx == 2u && singleAsync.asyncPrimeReadCopyIdx == 2u);

    // 7. Stubbed-only probe (COPY1 with pceMask=0) fails closed with ERR_WIRE_FORMAT!
    NVGa107CeTopology610 emptyTopo = {};
    checkBool("stubbed CE with pceMask==0 fails closed (ERR_WIRE_FORMAT)",
              nvGa107DiscoverCeTopology610(&rm.sess, &rm.core, 0x02u, &io, &timing, &budget,
                                           rm.shared.data(), cap, ws.get(), &emptyTopo) == NV_GSP_RM610_ERR_WIRE_FORMAT);

    // 8. DECOMP-only probe (COPY5 only) fails closed (no usable async copy CE!).
    checkBool("DECOMP-only CE topology fails closed (no usable async copy CE)",
              nvGa107DiscoverCeTopology610(&rm.sess, &rm.core, 0x20u, &io, &timing, &budget,
                                           rm.shared.data(), cap, ws.get(), &emptyTopo) == NV_GSP_RM610_ERR_WIRE_FORMAT);

    // 9. Querying single COPY engine directly works cleanly.
    NVGa107CeEngineInfo610 one = {};
    checkBool("nvGa107QueryOneCeEngine610 decodes COPY3 SYSMEM_WRITE accurately",
              nvGa107QueryOneCeEngine610(&rm.sess, &rm.core, 3u, &io, &timing, &budget,
                                         rm.shared.data(), cap, ws.get(), &one) == NV_GSP_RM610_OK &&
              one.present && one.enhancedSysmemWrite && !one.enhancedSysmemRead && !one.isGrce);

    // 10. Two equal SYSMEM LCEs without enhanced bits still pick two DISTINCT LCEs for upload vs readback!
    NVGa107CeTopology610 sym = {};
    sym.engines[2] = {true, 2u, NV_GA107_CE_ENGINE_TYPE_COPY0 + 2u, 0x1u, 1u, 0u, 0u, false, false, true, false, false, false, false, false, false};
    sym.engines[3] = {true, 3u, NV_GA107_CE_ENGINE_TYPE_COPY0 + 3u, 0x2u, 1u, 0u, 0u, false, false, true, false, false, false, false, false, false};
    checkBool("two identical async SYSMEM LCEs assign distinct upload & PRIME readback engines",
              nvGa107SelectOptimalCopyEngines610(&sym) &&
              sym.asyncUploadCopyIdx == 2u && sym.asyncPrimeReadCopyIdx == 3u);

    // 11. Dedicated (non-shared) LCE outranks shared LCE of equal PCE count!
    NVGa107CeTopology610 sh = {};
    sh.engines[2] = {true, 2u, NV_GA107_CE_ENGINE_TYPE_COPY0 + 2u, 0x1u, 1u, 0u, 0u, false, true, true, true, false, false, false, false, false};
    sh.engines[3] = {true, 3u, NV_GA107_CE_ENGINE_TYPE_COPY0 + 3u, 0x2u, 1u, 0u, 0u, false, false, true, true, false, false, false, false, false};
    checkBool("unshared async LCE outranks shared async LCE for upload",
              nvGa107SelectOptimalCopyEngines610(&sh) && sh.asyncUploadCopyIdx == 3u);

    // 12. Higher PCE count breaks ties between equal async LCEs!
    NVGa107CeTopology610 pceTie = {};
    pceTie.engines[2] = {true, 2u, NV_GA107_CE_ENGINE_TYPE_COPY0 + 2u, 0x1u, 1u, 0u, 0u, false, false, true, true, false, false, false, false, false};
    pceTie.engines[3] = {true, 3u, NV_GA107_CE_ENGINE_TYPE_COPY0 + 3u, 0x6u, 2u, 0u, 0u, false, false, true, true, false, false, false, false, false};
    checkBool("higher PCE count (2 vs 1) wins tie-break for async upload LCE",
              nvGa107SelectOptimalCopyEngines610(&pceTie) && pceTie.asyncUploadCopyIdx == 3u);

    // 13. copyIndex >= 10 refused in nvGa107QueryOneCeEngine610.
    checkBool("copyIndex >= 10 refused with ERR_ARGUMENT",
              nvGa107QueryOneCeEngine610(&rm.sess, &rm.core, 10u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &one) == NV_GSP_RM610_ERR_ARGUMENT);

    // 14. Zero or out-of-range probeCopyMask (>= bit 10) refused!
    checkBool("zero or >10-bit probeCopyMask refused with ERR_ARGUMENT",
              nvGa107DiscoverCeTopology610(&rm.sess, &rm.core, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &topo) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107DiscoverCeTopology610(&rm.sess, &rm.core, (1u << 10), &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &topo) == NV_GSP_RM610_ERR_ARGUMENT);

    // 15. Read-only IO refused cleanly.
    auto roIo = io; roIo.allowWrites = false;
    checkBool("allowWrites=false refused across CE topology queries",
              nvGa107QueryOneCeEngine610(&rm.sess, &rm.core, 2u, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &one) != NV_GSP_RM610_OK &&
              nvGa107DiscoverCeTopology610(&rm.sess, &rm.core, 0x04u, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &topo) != NV_GSP_RM610_OK);

    // 16. Unallocated subdevice refused cleanly.
    auto noSub = rm.core; noSub.subdeviceAllocated = false;
    checkBool("unallocated subdevice refused cleanly",
              nvGa107DiscoverCeTopology610(&rm.sess, &noSub, 0x04u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &topo) == NV_GSP_RM610_ERR_ARGUMENT);

    // 17. Null pointers refused cleanly.
    checkBool("null pointers refused cleanly across CE topology helpers",
              !nvGa107SelectOptimalCopyEngines610(nullptr) &&
              nvGa107QueryOneCeEngine610(&rm.sess, &rm.core, 2u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107DiscoverCeTopology610(&rm.sess, &rm.core, 0x04u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 18. Popcount helper accuracy across edge values.
    checkBool("nvGa107CePopcount handles 0, 1, 0x18, 0xffffffff",
              nvGa107CePopcount(0u) == 0u && nvGa107CePopcount(1u) == 1u &&
              nvGa107CePopcount(0x18u) == 2u && nvGa107CePopcount(0xffffffffu) == 32u);

    // 19. Non-SYSMEM-only engine topology (COPY4 only) fails closed for asyncUpload!
    checkBool("VRAM-only LCE without SYSMEM cap (COPY4 only) fails closed",
              nvGa107DiscoverCeTopology610(&rm.sess, &rm.core, 0x10u, &io, &timing, &budget,
                                           rm.shared.data(), cap, ws.get(), &emptyTopo) == NV_GSP_RM610_ERR_WIRE_FORMAT);

    // 20. Verified LP64 wire payload sizes (8 B / 8 B) & COPY0 engine base (0x15) pinned!
    checkBool("verified ctrl2080ce.h LP64 sizes (8/8 B) & COPY0 base (0x15) pinned",
              NV_GA107_CE_PCE_MASK_PARAMS_BYTES == 8u &&
              NV_GA107_CE_CAPS_V2_PARAMS_BYTES == 8u &&
              NV_GA107_CE_ENGINE_TYPE_COPY0 == 0x15u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
