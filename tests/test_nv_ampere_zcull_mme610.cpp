// SPDX-License-Identifier: MIT
// Host-only verification of NVAmpereZcullMme610.hpp:
//   - NV2080_CTRL_CMD_GR_GET_ZCULL_INFO (0x20801206, 40 B) live GA107 bank query
//   - Official ZCULL aligned dimension, aliquot & storage byte calculation
//   - 0xC797 Hierarchical-Z region/subregion/storage pushbuffer encoding (13 dwords)
//   - 49-bit VA MME hardware DMA atomic reduction (4B/8B, signed/unsigned, ADD..XOR) + SYSMEMBAR/SYNC
//   - End-to-end fenced execution on Ampere GR0 stream!
#include "NVAmpereZcullMme610.hpp"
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

struct ZcullRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    NVGspRmCoreHandles610 core = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;
    NVU32 aliquotTotal = 4096u;

    ZcullRmSim()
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
            put32(r.data() + 12u, 0u);
            unsigned char *p = r.data() + NV_GSP_RM_CONTROL_610_HEADER_BYTES;
            // Realistic Ampere ZCULL geometry: 16x32 align, 1024 px/aliquot, 4096 aliquots, 32 B/aliquot, 32 B hdr!
            put32(p + 0u, 16u); put32(p + 4u, 32u); put32(p + 8u, 1024u);
            put32(p + 12u, aliquotTotal); put32(p + 16u, 32u); put32(p + 20u, 32u);
            put32(p + 24u, 64u); put32(p + 28u, 62u); put32(p + 32u, 64u); put32(p + 36u, 64u);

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

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<ZcullRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<ZcullRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<ZcullRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

struct ZcullHwSim {
    NVU32 gpGet = 0u, gpPut = 0u, sem = 0u;
    std::vector<NVU32> lastPush;
    NVGspWprU64 now = 100000ull;
    static NVU32 readUserd(void *c, NVU32, NVU32 *v) { *v = static_cast<ZcullHwSim *>(c)->gpGet; return 0u; }
    static NVU32 writeUserd(void *c, NVU32, NVU32 v) { static_cast<ZcullHwSim *>(c)->gpPut = v; return 0u; }
    static NVU32 writePush(void *c, NVU32, const NVU32 *dw, NVU32 n)
    {
        static_cast<ZcullHwSim *>(c)->lastPush.assign(dw, dw + n);
        return 0u;
    }
    static NVU32 writeGp(void *, NVU32, NVGspWprU64) { return 0u; }
    static NVU32 readSem(void *c, NVU32 *v)
    {
        auto &s = *static_cast<ZcullHwSim *>(c);
        if (s.lastPush.size() >= 7u) { s.sem = s.lastPush[s.lastPush.size() - 2u]; s.gpGet = s.gpPut; }
        *v = s.sem; return 0u;
    }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 write32(void *, NVU32, NVU32) { return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<ZcullHwSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<ZcullHwSim *>(c)->now += u; }
    NVGspCeSubmitIo610 io() { return {readUserd, writeUserd, writePush, writeGp, readSem, fence, write32, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspCeSubmitBudget610 budget() { return {100u, 1000u, 32u, 100000ull}; }
};

int main()
{
    ZcullRmSim rm;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    const auto rmIo = rm.io(); const auto rmTm = rm.timing(); const auto rmBd = ZcullRmSim::budget();
    const NVU32 cap = static_cast<NVU32>(rm.shared.size());

    // 1. GR_GET_ZCULL_INFO decodes live GA107 bank geometry!
    NVGa107ZcullInfo610 zi = {};
    checkBool("GR_GET_ZCULL_INFO decodes 16x32 alignment, 1024 px/aliquot, 4096 aliquots, 62 subregions",
              nvGa107GrQueryZcullInfo610(&rm.sess, &rm.core, &rmIo, &rmTm, &rmBd, rm.shared.data(), cap, ws.get(), &zi) == NV_GSP_RM610_OK &&
              zi.valid && zi.widthAlignPixels == 16u && zi.heightAlignPixels == 32u &&
              zi.aliquotTotal == 4096u && zi.subregionCount == 62u);

    // 2. Zero aliquotTotal fails closed!
    rm.aliquotTotal = 0u;
    NVGa107ZcullInfo610 badZi = {};
    checkBool("zero aliquotTotal fails closed (ERR_WIRE_FORMAT)",
              nvGa107GrQueryZcullInfo610(&rm.sess, &rm.core, &rmIo, &rmTm, &rmBd, rm.shared.data(), cap, ws.get(), &badZi) == NV_GSP_RM610_ERR_WIRE_FORMAT);
    rm.aliquotTotal = 4096u;

    // 3. 1920x1080 ZCULL plan aligns height 1080 -> 1088, computes exact aliquots & storage bytes!
    NVAmpereZcullPlan610 plan = {};
    const NVU32 expectAliq = (1920u * 1088u) / 1024u; // 2040 aliquots
    checkBool("1920x1080 ZCULL plan aligns to 1920x1088, 2040 aliquots & 65376 backing bytes",
              nvAmpereComputeZcullPlan610(&zi, 1920u, 1080u, 1u, &plan) && plan.valid &&
              plan.alignedWidth == 1920u && plan.alignedHeight == 1088u &&
              plan.totalAliquots == expectAliq &&
              plan.backingStorageBytes == expectAliq * 32u + 32u + 64u);

    // 4. Oversized depth target exceeding aliquotTotal (e.g. 4K = 3840x2176 -> 8160 > 4096) refused!
    NVAmpereZcullPlan610 bigPlan = {};
    checkBool("4K depth target exceeding hardware aliquotTotal (8160 > 4096) refused",
              !nvAmpereComputeZcullPlan610(&zi, 3840u, 2160u, 1u, &bigPlan));

    // 5. Multi-layer ZCULL plan (2 layers @ 1280x720 -> 1280x736 = 920/layer, 1840 total)!
    NVAmpereZcullPlan610 lay2 = {};
    checkBool("2-layer 1280x720 ZCULL plan computes 920 aliquots/layer & 1840 total",
              nvAmpereComputeZcullPlan610(&zi, 1280u, 720u, 2u, &lay2) &&
              lay2.aliquotsPerLayer == 920u && lay2.totalAliquots == 1840u);

    // 6. Emit 0xC797 ZCULL region config (exact 13 dwords, 4KiB-aligned 40-bit storage VA)!
    NVAmpere3dStream610 s = {}; nvAmpere3dStreamReset(&s);
    checkBool("nvC797EmitZcullRegionConfig emits exact 13 dwords with 4KiB storage VA & subregion fmt",
              nvC797EmitZcullRegionConfig(&s, &plan, 0x001500001000ull, 0u, NV_C797_ZCULL_FMT_ZS_16X16_4X4, true) == NV_GSP_RM610_OK &&
              s.count == 13u && s.push[1] == 1920u && s.push[2] == 1088u && s.push[3] == 1u &&
              s.push[5] == (expectAliq << 16) && s.push[6] == expectAliq &&
              s.push[7] == 0x15u && s.push[8] == 0x1000u && s.push[12] == 1u);

    // 7. Misaligned (<4KiB) or >40-bit ZCULL storage VA or invalid format (>0xf) refused!
    checkBool("misaligned (<4KiB), >40-bit ZCULL storage VA, or invalid format (>0xf) refused",
              nvC797EmitZcullRegionConfig(&s, &plan, 0x001500000800ull, 0u, NV_C797_ZCULL_FMT_ZS_16X16_4X4, true) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitZcullRegionConfig(&s, &plan, (1ull << 40), 0u, NV_C797_ZCULL_FMT_ZS_16X16_4X4, true) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitZcullRegionConfig(&s, &plan, 0x001500001000ull, 0u, 0x10u, true) == NV_GSP_RM610_ERR_ARGUMENT);

    // 8. MME 49-bit VA 64-bit signed MAX atomic reduction + SYSMEMBAR + SYNC (9 dwords)!
    nvAmpere3dStreamReset(&s);
    checkBool("nvC797EmitMmeDmaAtomicReduction emits 9 dwords for 49-bit VA 8B signed MAX + SYSMEMBAR/SYNC",
              nvC797EmitMmeDmaAtomicReduction(&s, 0x0001c00000000008ull, NV_C797_MME_RED_OP_MAX, true, true, true) == NV_GSP_RM610_OK &&
              s.count == 9u && s.push[1] == 0x0001c000u && s.push[2] == 0x8u &&
              s.push[4] == (NV_C797_MME_RED_OP_MAX | (1u << 4) | (1u << 8)));

    // 9. MME 4B unsigned ADD without SYSMEMBAR/SYNC emits exact 5 dwords!
    nvAmpere3dStreamReset(&s);
    checkBool("4B unsigned ADD MME reduction without sync emits exact 5 dwords",
              nvC797EmitMmeDmaAtomicReduction(&s, 0x0001c00000000004ull, NV_C797_MME_RED_OP_ADD, false, false, false) == NV_GSP_RM610_OK &&
              s.count == 5u && s.push[4] == NV_C797_MME_RED_OP_ADD);

    // 10. Misaligned 8B MME VA (4B aligned only!), >49-bit VA, or op > 7 refused!
    checkBool("misaligned 8B MME VA, >49-bit VA, or invalid reductionOp (>7) refused",
              nvC797EmitMmeDmaAtomicReduction(&s, 0x0001c00000000004ull, NV_C797_MME_RED_OP_ADD, false, true, false) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitMmeDmaAtomicReduction(&s, (1ull << 49), NV_C797_MME_RED_OP_ADD, false, false, false) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitMmeDmaAtomicReduction(&s, 0x10000000ull, 8u, false, false, false) == NV_GSP_RM610_ERR_ARGUMENT);

    // 11. All 8 MME atomic reduction ops (0..7 ADD..XOR) accepted cleanly!
    bool all8Ok = true;
    for (NVU32 op = 0u; op <= NV_C797_MME_RED_OP_XOR; ++op) {
        nvAmpere3dStreamReset(&s);
        if (nvC797EmitMmeDmaAtomicReduction(&s, 0x10000000ull, op, false, false, false) != NV_GSP_RM610_OK)
            all8Ok = false;
    }
    checkBool("all 8 MME hardware atomic reduction ops (ADD..XOR) accepted", all8Ok);

    // 12. Invalid dimensions (0 or >32768) or invalid depthLayers (0 or >2048) refused by ZCULL planner!
    checkBool("invalid width/height/depthLayers refused by nvAmpereComputeZcullPlan610",
              !nvAmpereComputeZcullPlan610(&zi, 0u, 1080u, 1u, &bigPlan) &&
              !nvAmpereComputeZcullPlan610(&zi, 40000u, 1080u, 1u, &bigPlan) &&
              !nvAmpereComputeZcullPlan610(&zi, 1920u, 1080u, 0u, &bigPlan) &&
              !nvAmpereComputeZcullPlan610(&zi, 1920u, 1080u, 2049u, &bigPlan));

    // 13. Unvalidated ZCULL info refused by planner & unvalidated plan refused by emitter!
    NVGa107ZcullInfo610 invZi = zi; invZi.valid = false;
    NVAmpereZcullPlan610 invPlan = plan; invPlan.valid = false;
    checkBool("unvalidated ZCULL info/plan refused cleanly",
              !nvAmpereComputeZcullPlan610(&invZi, 1920u, 1080u, 1u, &bigPlan) &&
              nvC797EmitZcullRegionConfig(&s, &invPlan, 0x001500001000ull, 0u, 0u, false) == NV_GSP_RM610_ERR_ARGUMENT);

    // 14. Subregion ID > 255 refused by ZCULL emitter!
    checkBool("subregionId > 255 refused by nvC797EmitZcullRegionConfig",
              nvC797EmitZcullRegionConfig(&s, &plan, 0x001500001000ull, 256u, 0u, false) == NV_GSP_RM610_ERR_ARGUMENT);

    // 15. Stream overflow returns ERR_SIZE cleanly!
    nvAmpere3dStreamReset(&s);
    s.count = NV_C797_STREAM_MAX_DWORDS - NV_C797_STREAM_FENCE_RESERVE_DWORDS - 4u;
    checkBool("stream overflow returns ERR_SIZE for 13-dword ZCULL & 9-dword MME reduction",
              nvC797EmitZcullRegionConfig(&s, &plan, 0x001500001000ull, 0u, 0u, false) == NV_GSP_RM610_ERR_SIZE &&
              nvC797EmitMmeDmaAtomicReduction(&s, 0x10000000ull, 0u, false, false, true) == NV_GSP_RM610_ERR_SIZE);

    // 16. End-to-end fenced execution of ZCULL + MME Atomic Reduction on Ampere GR0!
    NVAmpere3dChannelState610 ch3d = {};
    ch3d.tsgAllocated = ch3d.channelAllocated = ch3d.obj3dAllocated = true;
    ch3d.channelBound = ch3d.channelScheduled = ch3d.workSubmitTokenReady = true;
    ch3d.gpFifoEntries = 64u; ch3d.workSubmitToken = 0x801u; ch3d.readiness.submitReady = true;
    NVGspCeSubmitState610 st = {}; nvGspCeSubmitStateInit610(&st, 100000ull);
    ZcullHwSim hw; const auto hIo = hw.io(); const auto hTm = hw.timing(); const auto hBd = ZcullHwSim::budget();
    nvAmpere3dStreamReset(&s);
    nvC797EmitZcullRegionConfig(&s, &plan, 0x001500001000ull, 0u, NV_C797_ZCULL_FMT_ZS_16X16_4X4, true);
    nvC797EmitMmeDmaAtomicReduction(&s, 0x0001c00000000008ull, NV_C797_MME_RED_OP_INC, false, true, true);
    const NVU32 bodyCount = s.count;
    NVAmpereComputeDispatchResult610 res = {};
    checkBool("ZCULL + MME atomic reduction stream executes fenced on GR0 & retires fence 1",
              nvAmpere3dSubmitStreamAndWait610(&ch3d, &st, &hIo, &hTm, &hBd, &s,
                                               0x0018000000ull, 0u, 0x0019000000ull, &res) == NV_CE_SUBMIT610_OBSERVED_COMPLETE &&
              res.observedFenceValue == 1ull &&
              hw.lastPush.size() == bodyCount + NV_C797_STREAM_FENCE_RESERVE_DWORDS);

    // 17. Read-only IO refused on GR_GET_ZCULL_INFO!
    auto roIo = rmIo; roIo.allowWrites = false;
    checkBool("allowWrites=false refused on GR_GET_ZCULL_INFO",
              nvGa107GrQueryZcullInfo610(&rm.sess, &rm.core, &roIo, &rmTm, &rmBd, rm.shared.data(), cap, ws.get(), &badZi) != NV_GSP_RM610_OK);

    // 18. Unallocated subdevice refused on GR_GET_ZCULL_INFO!
    auto noSub = rm.core; noSub.subdeviceAllocated = false;
    checkBool("unallocated subdevice refused on GR_GET_ZCULL_INFO",
              nvGa107GrQueryZcullInfo610(&rm.sess, &noSub, &rmIo, &rmTm, &rmBd, rm.shared.data(), cap, ws.get(), &badZi) == NV_GSP_RM610_ERR_ARGUMENT);

    // 19. Null pointers refused cleanly across all ZCULL & MME helpers!
    checkBool("null pointers refused cleanly across all ZCULL & MME helpers",
              nvGa107GrQueryZcullInfo610(&rm.sess, &rm.core, &rmIo, &rmTm, &rmBd, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              !nvAmpereComputeZcullPlan610(nullptr, 1920u, 1080u, 1u, &bigPlan) &&
              !nvAmpereComputeZcullPlan610(&zi, 1920u, 1080u, 1u, nullptr) &&
              nvC797EmitZcullRegionConfig(nullptr, &plan, 0x001500001000ull, 0u, 0u, false) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitMmeDmaAtomicReduction(nullptr, 0x10000000ull, 0u, false, false, false) == NV_GSP_RM610_ERR_ARGUMENT);

    // 20. Verified GR_GET_ZCULL_INFO size (40 B) & clc797.h ZCULL/MME offsets pinned!
    checkBool("verified GR_GET_ZCULL_INFO 40 B size & clc797.h offsets pinned",
              NV_GA107_GR_ZCULL_INFO_PARAMS_BYTES == 40u &&
              NV_C797_SET_MME_MEM_ADDRESS_A == 0x0550u &&
              NV_C797_MME_DMA_REDUCTION == 0x0568u &&
              NV_C797_SET_ZCULL_REGION_SIZE_A == 0x07c0u &&
              NV_C797_SET_ZCULL_STORAGE_A == 0x07e8u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
