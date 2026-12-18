// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107VramDiagCbc610.hpp:
//   - GDDR6 PHY calibration lock failures & reset (0x2080130c, 24 B)
//   - PTE kind capability probe FB_IS_KIND (0x20801313, 12 B)
//   - Compression Backing Store PA & power-of-2 cacheline validation (0x20801343, 32 B)
//   - GDDR6 row-remapper bank histogram & exhausted-bank flagging (0x20801347, 20 B)
//   - UEFI / Display FRM VRAM carveout region enumeration (0x20801360, 200 B)!
#include "NVGa107VramDiagCbc610.hpp"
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

struct VramDiagRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    NVGspRmCoreHandles610 core = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;

    NVU32 calRise = 0u, calFall = 0u;
    NVU32 cbcLineSize = 256u;
    NVU32 maxRemappedBanks = 0u;
    NVU32 carveoutCount = 2u, badCarveoutType = 0u;

    VramDiagRmSim()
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

            if (cmd == NV2080_CTRL_CMD_FB_GET_CAL_LOCK_FAILED_610) {
                const NVU32 fl = get32(p + 0u);
                put32(p + 4u, calRise); put32(p + 8u, calFall);
                put32(p + 12u, 0u); put32(p + 16u, 0u); put32(p + 20u, 0u);
                if (fl & 1u) { calRise = 0u; calFall = 0u; }
            } else if (cmd == NV2080_CTRL_CMD_FB_IS_KIND_610) {
                const NVU32 op = get32(p + 0u), kind = get32(p + 4u);
                // Turing/Ampere: kind 0x06 = generic memory (supported, non-compressible), 0x08 = compressible!
                if (op == NV_GA107_IS_KIND_OP_SUPPORTED) p[8u] = (kind == 0x06u || kind == 0x08u) ? 1u : 0u;
                else if (op == NV_GA107_IS_KIND_OP_COMPRESSIBLE) p[8u] = (kind == 0x08u) ? 1u : 0u;
                else p[8u] = 0u;
            } else if (cmd == NV2080_CTRL_CMD_FB_GET_CBC_BASE_ADDR_610) {
                put32(p + 0u, 0x0003f800u);
                put32(p + 4u, cbcLineSize);
                put64(p + 8u, 0x00000000fe000000ull);
                put64(p + 16u, 0x00000000fe000000ull);
                put32(p + 24u, 2048u);
            } else if (cmd == NV2080_CTRL_CMD_FB_GET_ROW_REMAP_HISTOGRAM_610) {
                put32(p + 0u, 60u); put32(p + 4u, 4u); put32(p + 8u, 0u);
                put32(p + 12u, 0u); put32(p + 16u, maxRemappedBanks);
            } else if (cmd == NV2080_CTRL_CMD_FB_GET_CARVEOUT_REGION_INFO_610) {
                put32(p + 0u, carveoutCount);
                if (carveoutCount <= NV_GA107_FB_CARVEOUT_MAX_ENTRIES) {
                    // Entry 0: UEFI 4 MiB, Entry 1: DISPLAY_FRM 16 MiB
                    put64(p + 8u + 0u, 0x00000000ff000000ull);
                    put64(p + 8u + 8u, 4ull << 20);
                    put32(p + 8u + 16u, badCarveoutType ? badCarveoutType : NV_GA107_CARVEOUT_UEFI);
                    if (carveoutCount >= 2u) {
                        put64(p + 8u + 24u + 0u, 0x00000000fe000000ull);
                        put64(p + 8u + 24u + 8u, 16ull << 20);
                        put32(p + 8u + 24u + 16u, NV_GA107_CARVEOUT_DISPLAY_FRM);
                    }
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

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<VramDiagRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<VramDiagRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<VramDiagRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

int main()
{
    VramDiagRmSim rm;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    const auto io = rm.io(); const auto timing = rm.timing(); const auto budget = VramDiagRmSim::budget();
    const NVU32 cap = static_cast<NVU32>(rm.shared.size());

    // 1. Healthy GDDR6 PHY calibration reports 0 failures & healthy == true!
    NVGa107FbCalibrationErrors610 cal = {};
    checkBool("healthy GDDR6 calibration lock reports 0 failures & healthy == true",
              nvGa107FbQueryCalibrationLockFailures610(&rm.sess, &rm.core, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cal) == NV_GSP_RM610_OK &&
              cal.valid && cal.healthy && cal.totalFailures == 0u);

    // 2. Non-zero calibration errors report healthy == false, and resetCounts=true clears them!
    rm.calRise = 2u; rm.calFall = 3u;
    const bool detOk = nvGa107FbQueryCalibrationLockFailures610(&rm.sess, &rm.core, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cal) == NV_GSP_RM610_OK &&
                       !cal.healthy && cal.totalFailures == 5u;
    const bool clrOk = nvGa107FbQueryCalibrationLockFailures610(&rm.sess, &rm.core, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cal) == NV_GSP_RM610_OK &&
                       cal.healthy && cal.totalFailures == 0u;
    checkBool("calibration errors detected (5) & resetCounts=true clears them cleanly", detOk && clrOk);

    // 3. FB_IS_KIND classifies Turing/Ampere generic kind 0x06 (supported, non-compressible) & 0x08 (compressible)!
    bool k6Sup = false, k6Comp = true, k8Comp = false;
    checkBool("FB_IS_KIND differentiates generic kind 0x06 vs compressible kind 0x08",
              nvGa107FbIsKind610(&rm.sess, &rm.core, NV_GA107_IS_KIND_OP_SUPPORTED, 0x06u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &k6Sup) == NV_GSP_RM610_OK && k6Sup &&
              nvGa107FbIsKind610(&rm.sess, &rm.core, NV_GA107_IS_KIND_OP_COMPRESSIBLE, 0x06u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &k6Comp) == NV_GSP_RM610_OK && !k6Comp &&
              nvGa107FbIsKind610(&rm.sess, &rm.core, NV_GA107_IS_KIND_OP_COMPRESSIBLE, 0x08u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &k8Comp) == NV_GSP_RM610_OK && k8Comp);

    // 4. Out-of-range IS_KIND operation (>8) or kind (>0xff) refused!
    checkBool("FB_IS_KIND refuses operation > 8 or kind > 0xff",
              nvGa107FbIsKind610(&rm.sess, &rm.core, 9u, 0x06u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &k6Sup) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FbIsKind610(&rm.sess, &rm.core, 0u, 0x100u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &k6Sup) == NV_GSP_RM610_ERR_ARGUMENT);

    // 5. FB_GET_CBC_BASE_ADDR decodes compression backing store PA & 256B power-of-2 cacheline!
    NVGa107FbCbcBackingInfo610 cbc = {};
    checkBool("FB_GET_CBC_BASE_ADDR decodes PA=0xfe000000, lineSize=256 B & overfetch=2048",
              nvGa107FbQueryCbcBaseAddr610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cbc) == NV_GSP_RM610_OK &&
              cbc.valid && cbc.compCacheLineSize == 256u && cbc.backingStoreStartPA == 0xfe000000ull &&
              cbc.backingStoreChunkOverfetch == 2048u);

    // 6. Zero or non-power-of-two compCacheLineSize fails closed!
    rm.cbcLineSize = 0u;
    const bool zCbc = nvGa107FbQueryCbcBaseAddr610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cbc) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.cbcLineSize = 300u;
    const bool npCbc = nvGa107FbQueryCbcBaseAddr610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cbc) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.cbcLineSize = 256u;
    checkBool("zero or non-power-of-two CBC cacheline size fails closed", zCbc && npCbc);

    // 7. Row-remapper histogram decodes healthy banks (anyBankExhausted == false)!
    NVGa107FbRowRemapHistogram610 hist = {};
    checkBool("healthy row-remapper histogram decodes 60 clean / 4 single-remapped / 0 exhausted",
              nvGa107FbQueryRowRemapperHistogram610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &hist) == NV_GSP_RM610_OK &&
              hist.valid && hist.banksNoRemapped == 60u && hist.banksSingleRemapped == 4u &&
              hist.banksMaxRemapped == 0u && !hist.anyBankExhausted);

    // 8. Non-zero banksMaxRemapped sets anyBankExhausted == true!
    rm.maxRemappedBanks = 1u;
    checkBool("exhausted GDDR6 bank (banksMaxRemapped > 0) sets anyBankExhausted == true",
              nvGa107FbQueryRowRemapperHistogram610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &hist) == NV_GSP_RM610_OK &&
              hist.banksMaxRemapped == 1u && hist.anyBankExhausted);
    rm.maxRemappedBanks = 0u;

    // 9. Carveout regions decode UEFI (4 MiB) + DISPLAY_FRM (16 MiB) = 20 MiB total!
    NVGa107FbCarveoutMap610 cm = {};
    checkBool("FB_GET_CARVEOUT_REGION_INFO decodes 2 carveouts (UEFI 4M + DISPLAY_FRM 16M = 20M)",
              nvGa107FbQueryCarveoutRegions610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cm) == NV_GSP_RM610_OK &&
              cm.valid && cm.numCarveouts == 2u && cm.entries[0].carveoutType == NV_GA107_CARVEOUT_UEFI &&
              cm.entries[1].carveoutType == NV_GA107_CARVEOUT_DISPLAY_FRM &&
              cm.totalCarveoutBytes == (20ull << 20));

    // 10. Zero carveouts accepted cleanly (0 bytes total)!
    rm.carveoutCount = 0u;
    checkBool("zero carveout regions accepted cleanly (totalCarveoutBytes == 0)",
              nvGa107FbQueryCarveoutRegions610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cm) == NV_GSP_RM610_OK &&
              cm.valid && cm.numCarveouts == 0u && cm.totalCarveoutBytes == 0ull);

    // 11. >8 carveout count or unknown carveoutType (>2) fails closed!
    rm.carveoutCount = 9u;
    const bool oCarv = nvGa107FbQueryCarveoutRegions610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cm) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.carveoutCount = 1u; rm.badCarveoutType = 3u;
    const bool tCarv = nvGa107FbQueryCarveoutRegions610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cm) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.carveoutCount = 2u; rm.badCarveoutType = 0u;
    checkBool("numCarveouts > 8 or unknown carveoutType > 2 fails closed", oCarv && tCarv);

    // 12. All 9 IS_KIND operations (0..8) accepted cleanly!
    bool allOps = true;
    for (NVU32 op = 0u; op <= NV_GA107_IS_KIND_OP_ZBC_ALLOWS_4; ++op) {
        if (nvGa107FbIsKind610(&rm.sess, &rm.core, op, 0x06u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &k6Sup) != NV_GSP_RM610_OK)
            allOps = false;
    }
    checkBool("all 9 FB_IS_KIND operations (0..8) dispatch cleanly", allOps);

    // 13. Read-only IO refused across all 5 FB diagnostic RPCs!
    auto roIo = io; roIo.allowWrites = false;
    checkBool("allowWrites=false refused across all 5 FB diagnostic RPCs",
              nvGa107FbQueryCalibrationLockFailures610(&rm.sess, &rm.core, false, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &cal) != NV_GSP_RM610_OK &&
              nvGa107FbIsKind610(&rm.sess, &rm.core, 0u, 0x06u, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &k6Sup) != NV_GSP_RM610_OK &&
              nvGa107FbQueryCbcBaseAddr610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &cbc) != NV_GSP_RM610_OK &&
              nvGa107FbQueryRowRemapperHistogram610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &hist) != NV_GSP_RM610_OK &&
              nvGa107FbQueryCarveoutRegions610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &cm) != NV_GSP_RM610_OK);

    // 14. Unallocated subdevice refused across all 5 FB diagnostic RPCs!
    auto noSub = rm.core; noSub.subdeviceAllocated = false;
    checkBool("unallocated subdevice refused across all 5 FB diagnostic RPCs",
              nvGa107FbQueryCalibrationLockFailures610(&rm.sess, &noSub, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cal) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FbIsKind610(&rm.sess, &noSub, 0u, 0x06u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &k6Sup) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FbQueryCbcBaseAddr610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cbc) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FbQueryRowRemapperHistogram610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &hist) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FbQueryCarveoutRegions610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cm) == NV_GSP_RM610_ERR_ARGUMENT);

    // 15. Null output pointers refused cleanly across all 5 RPCs!
    checkBool("null output pointers refused cleanly across all 5 RPCs",
              nvGa107FbQueryCalibrationLockFailures610(&rm.sess, &rm.core, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FbIsKind610(&rm.sess, &rm.core, 0u, 0x06u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FbQueryCbcBaseAddr610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FbQueryRowRemapperHistogram610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FbQueryCarveoutRegions610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 16. Null session or workspace refused cleanly!
    checkBool("null session or workspace refused cleanly",
              nvGa107FbQueryCbcBaseAddr610(nullptr, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cbc) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FbQueryCarveoutRegions610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, nullptr, &cm) == NV_GSP_RM610_ERR_ARGUMENT);

    // 17. Power-of-two CBC line sizes (64, 128, 256, 512) accepted cleanly!
    bool powOk = true;
    const NVU32 lines[4] = { 64u, 128u, 256u, 512u };
    for (NVU32 i = 0u; i < 4u; ++i) {
        rm.cbcLineSize = lines[i];
        if (nvGa107FbQueryCbcBaseAddr610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cbc) != NV_GSP_RM610_OK)
            powOk = false;
    }
    rm.cbcLineSize = 256u;
    checkBool("power-of-two CBC cacheline sizes (64/128/256/512) accepted cleanly", powOk);

    // 18. 64-bit LE helper accurate!
    const unsigned char b8[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
    checkBool("nvGa107VdGet64 decodes 64-bit LE accurately",
              nvGa107VdGet64(b8) == 0x0807060504030201ull);

    // 19. Single carveout entry (UEFI only, 4 MiB) decoded cleanly!
    rm.carveoutCount = 1u;
    checkBool("single UEFI carveout entry decoded cleanly (4 MiB)",
              nvGa107FbQueryCarveoutRegions610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &cm) == NV_GSP_RM610_OK &&
              cm.numCarveouts == 1u && cm.totalCarveoutBytes == (4ull << 20));
    rm.carveoutCount = 2u;

    // 20. Verified ctrl2080fb.h LP64 wire payload sizes (24/12/32/20/200 B) & command IDs pinned!
    checkBool("verified ctrl2080fb.h LP64 wire sizes & command IDs pinned",
              NV_GA107_FB_CAL_LOCK_PARAMS_BYTES == 24u &&
              NV_GA107_FB_IS_KIND_PARAMS_BYTES == 12u &&
              NV_GA107_FB_CBC_BASE_PARAMS_BYTES == 32u &&
              NV_GA107_FB_ROW_HISTOGRAM_PARAMS_BYTES == 20u &&
              NV_GA107_FB_CARVEOUT_PARAMS_BYTES == 200u &&
              NV2080_CTRL_CMD_FB_GET_CBC_BASE_ADDR_610 == 0x20801343u &&
              NV2080_CTRL_CMD_FB_GET_CARVEOUT_REGION_INFO_610 == 0x20801360u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
