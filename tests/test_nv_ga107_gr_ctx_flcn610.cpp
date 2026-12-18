// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107GrCtxFlcn610.hpp:
//   - Multi-element 9240 B GR_GET_GLOBAL_SM_ORDER (0x2080121b) off-stack workspace decode
//   - GR_GET_CTX_BUFFER_SIZE (0x20801218) & GR_GET_CURRENT_RESIDENT_CHANNEL (0x2080121c)
//   - FLCN_GET_DMEM_USAGE (0x20803101) with >=85% warning & FLCN_GET_ENGINE_ARCH (0x20803118)!
#include "NVGa107GrCtxFlcn610.hpp"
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

static void put16(unsigned char *p, NVU32 v)
{
    p[0] = static_cast<unsigned char>(v & 0xffu);
    p[1] = static_cast<unsigned char>((v >> 8) & 0xffu);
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

struct GrFlcnRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    NVGspRmCoreHandles610 core = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;

    NVU32 numSm = 20u, numTpc = 10u;
    NVGspWprU64 ctxBufSize = 8ull * 1024ull * 1024ull;
    NVU32 residentCh = 17u;
    NVU32 dmemSz = 65536u, dmemFree = 49152u;
    NVU32 engineArch = NV_GA107_FLCN_ARCH_RISCV;

    GrFlcnRmSim()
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

            if (cmd == NV2080_CTRL_CMD_GR_GET_GLOBAL_SM_ORDER_610) {
                const NVU32 fill = (numSm <= 512u) ? numSm : 20u;
                for (NVU32 i = 0u; i < fill; ++i) {
                    unsigned char *e = p + i * NV_GA107_GR_GLOBAL_SM_ENTRY_BYTES;
                    put16(e + 0u, i / 10u);        // gpcId 0 or 1
                    put16(e + 2u, (i % 10u) / 2u); // localTpcId 0..4
                    put16(e + 4u, i % 2u);         // localSmId 0..1
                    put16(e + 6u, i / 2u);         // globalTpcId 0..9
                    put16(e + 8u, i / 10u);        // virtualGpcId
                }
                put16(p + 9216u, numSm);
                put16(p + 9218u, numTpc);
            } else if (cmd == NV2080_CTRL_CMD_GR_GET_CTX_BUFFER_SIZE_610) {
                put64(p + 8u, ctxBufSize);
            } else if (cmd == NV2080_CTRL_CMD_GR_GET_RESIDENT_CHANNEL_610) {
                put32(p + 0u, residentCh);
            } else if (cmd == NV2080_CTRL_CMD_FLCN_GET_DMEM_USAGE_610) {
                put32(p + 4u, dmemSz); put32(p + 8u, dmemFree);
            } else if (cmd == NV2080_CTRL_CMD_FLCN_GET_ENGINE_ARCH_610) {
                put32(p + 4u, engineArch);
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

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<GrFlcnRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<GrFlcnRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<GrFlcnRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

int main()
{
    GrFlcnRmSim rm;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    auto smWs = std::make_unique<NVGa107GlobalSmOrderWorkspace610>();
    const auto io = rm.io(); const auto timing = rm.timing(); const auto budget = GrFlcnRmSim::budget();
    const NVU32 cap = static_cast<NVU32>(rm.shared.size());

    // 1. Multi-element 9240 B GR_GET_GLOBAL_SM_ORDER decodes 20 GA107 SMs across 2 GPCs / 10 TPCs!
    NVGa107GlobalSmMap610 map = {};
    checkBool("GR_GET_GLOBAL_SM_ORDER (9240 B multi-element RPC) decodes 20 GA107 SMs / 10 TPCs",
              nvGa107GrQueryGlobalSmOrder610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), smWs.get(), &map) == NV_GSP_RM610_OK &&
              map.valid && map.numSm == 20u && map.numTpc == 10u && map.capturedCount == 20u &&
              map.sms[0].gpcId == 0u && map.sms[0].localSmId == 0u &&
              map.sms[19].gpcId == 1u && map.sms[19].localTpcId == 4u && map.sms[19].localSmId == 1u &&
              map.sms[19].globalTpcId == 9u);

    // 2. Large GPU with >64 SMs (e.g. 128 SMs) safely caps capturedCount at 64 while preserving numSm!
    rm.numSm = 128u; rm.numTpc = 64u;
    checkBool("numSm=128 safely caps capturedCount at 64 while reporting full numSm=128",
              nvGa107GrQueryGlobalSmOrder610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), smWs.get(), &map) == NV_GSP_RM610_OK &&
              map.numSm == 128u && map.capturedCount == NV_GA107_GR_CAPTURED_SM_MAX);
    rm.numSm = 20u; rm.numTpc = 10u;

    // 3. Zero numSm, >512 numSm, or zero numTpc fails closed!
    rm.numSm = 0u;
    const bool zSm = nvGa107GrQueryGlobalSmOrder610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), smWs.get(), &map) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.numSm = 513u;
    const bool oSm = nvGa107GrQueryGlobalSmOrder610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), smWs.get(), &map) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.numSm = 20u; rm.numTpc = 0u;
    const bool zTp = nvGa107GrQueryGlobalSmOrder610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), smWs.get(), &map) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.numTpc = 10u;
    checkBool("zero/>512 numSm or zero numTpc fails closed with ERR_WIRE_FORMAT", zSm && oSm && zTp);

    // 4. GR_GET_CTX_BUFFER_SIZE returns 8 MiB context save buffer size!
    NVGspWprU64 ctxSz = 0ull;
    checkBool("GR_GET_CTX_BUFFER_SIZE returns exact 8 MiB for channel handle",
              nvGa107GrQueryCtxBufferSize610(&rm.sess, &rm.core, 0xc1d00050u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &ctxSz) == NV_GSP_RM610_OK &&
              ctxSz == 8ull * 1024ull * 1024ull);

    // 5. Zero totalBufferSize from firmware fails closed; zero hChannel refused!
    rm.ctxBufSize = 0ull;
    const bool zCtx = nvGa107GrQueryCtxBufferSize610(&rm.sess, &rm.core, 0xc1d00050u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &ctxSz) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.ctxBufSize = 8ull * 1024ull * 1024ull;
    const bool zCh = nvGa107GrQueryCtxBufferSize610(&rm.sess, &rm.core, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &ctxSz) == NV_GSP_RM610_ERR_ARGUMENT;
    checkBool("zero totalBufferSize fails closed & zero hChannel refused", zCtx && zCh);

    // 6. GR_GET_CURRENT_RESIDENT_CHANNEL returns live resident chID = 17!
    NVU32 chId = 0xffffffffu;
    checkBool("GR_GET_CURRENT_RESIDENT_CHANNEL returns live chID = 17",
              nvGa107GrQueryCurrentResidentChannel610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &chId) == NV_GSP_RM610_OK &&
              chId == 17u);

    // 7. FLCN_GET_DMEM_USAGE computes 25% utilization without pressure warning!
    NVGa107FlcnDmemUsage610 dm = {};
    checkBool("FLCN_GET_DMEM_USAGE decodes 16/64 KiB (25%) utilization without warning",
              nvGa107FlcnQueryDmemUsage610(&rm.sess, &rm.core, 1u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &dm) == NV_GSP_RM610_OK &&
              dm.valid && dm.heapSizeBytes == 65536u && dm.heapFreeBytes == 49152u &&
              dm.heapUsedBytes == 16384u && dm.utilizationPct == 25u && !dm.highPressureWarning);

    // 8. >=85% DMEM utilization raises highPressureWarning!
    rm.dmemFree = 4096u; // 61440 / 65536 = 93%
    checkBool("93% Falcon DMEM utilization raises highPressureWarning",
              nvGa107FlcnQueryDmemUsage610(&rm.sess, &rm.core, 1u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &dm) == NV_GSP_RM610_OK &&
              dm.utilizationPct == 93u && dm.highPressureWarning);
    rm.dmemFree = 49152u;

    // 9. Bogus DMEM usage (heapSize==0 or heapFree > heapSize) fails closed!
    rm.dmemFree = 70000u;
    const bool overD = nvGa107FlcnQueryDmemUsage610(&rm.sess, &rm.core, 1u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &dm) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.dmemSz = 0u; rm.dmemFree = 0u;
    const bool zeroD = nvGa107FlcnQueryDmemUsage610(&rm.sess, &rm.core, 1u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &dm) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.dmemSz = 65536u; rm.dmemFree = 49152u;
    checkBool("heapFree > heapSize or heapSize == 0 fails closed", overD && zeroD);

    // 10. FLCN_GET_ENGINE_ARCH returns RISCV (2) & FALCON (1) cleanly!
    NVU32 arch = 99u;
    const bool rOk = nvGa107FlcnQueryEngineArch610(&rm.sess, &rm.core, 0x26u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &arch) == NV_GSP_RM610_OK && arch == NV_GA107_FLCN_ARCH_RISCV;
    rm.engineArch = NV_GA107_FLCN_ARCH_FALCON;
    const bool fOk = nvGa107FlcnQueryEngineArch610(&rm.sess, &rm.core, 0x13u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &arch) == NV_GSP_RM610_OK && arch == NV_GA107_FLCN_ARCH_FALCON;
    checkBool("FLCN_GET_ENGINE_ARCH decodes RISCV (2) & FALCON (1)", rOk && fOk);

    // 11. Unknown engineArch (>3) fails closed!
    rm.engineArch = 4u;
    checkBool("unknown engineArch (>3) fails closed with ERR_WIRE_FORMAT",
              nvGa107FlcnQueryEngineArch610(&rm.sess, &rm.core, 0x26u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &arch) == NV_GSP_RM610_ERR_WIRE_FORMAT);
    rm.engineArch = NV_GA107_FLCN_ARCH_RISCV_EB;

    // 12. RISCV_EB (3) & DEFAULT (0) architectures accepted cleanly!
    const bool ebOk = nvGa107FlcnQueryEngineArch610(&rm.sess, &rm.core, 0x26u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &arch) == NV_GSP_RM610_OK && arch == NV_GA107_FLCN_ARCH_RISCV_EB;
    rm.engineArch = NV_GA107_FLCN_ARCH_DEFAULT;
    const bool dfOk = nvGa107FlcnQueryEngineArch610(&rm.sess, &rm.core, 0x26u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &arch) == NV_GSP_RM610_OK && arch == NV_GA107_FLCN_ARCH_DEFAULT;
    checkBool("RISCV_EB (3) & DEFAULT (0) engine arch accepted cleanly", ebOk && dfOk);

    // 13. Read-only IO refused across all 5 GR/FLCN RPCs!
    auto roIo = io; roIo.allowWrites = false;
    checkBool("allowWrites=false refused across all 5 GR & FLCN RPCs",
              nvGa107GrQueryGlobalSmOrder610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), smWs.get(), &map) != NV_GSP_RM610_OK &&
              nvGa107GrQueryCtxBufferSize610(&rm.sess, &rm.core, 0xc1d00050u, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &ctxSz) != NV_GSP_RM610_OK &&
              nvGa107GrQueryCurrentResidentChannel610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &chId) != NV_GSP_RM610_OK &&
              nvGa107FlcnQueryDmemUsage610(&rm.sess, &rm.core, 1u, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &dm) != NV_GSP_RM610_OK &&
              nvGa107FlcnQueryEngineArch610(&rm.sess, &rm.core, 0x26u, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &arch) != NV_GSP_RM610_OK);

    // 14. Unallocated subdevice refused across all 5 RPCs!
    auto noSub = rm.core; noSub.subdeviceAllocated = false;
    checkBool("unallocated subdevice refused across all 5 GR & FLCN RPCs",
              nvGa107GrQueryGlobalSmOrder610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), smWs.get(), &map) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107GrQueryCtxBufferSize610(&rm.sess, &noSub, 0xc1d00050u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &ctxSz) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107GrQueryCurrentResidentChannel610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &chId) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FlcnQueryDmemUsage610(&rm.sess, &noSub, 1u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &dm) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FlcnQueryEngineArch610(&rm.sess, &noSub, 0x26u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &arch) == NV_GSP_RM610_ERR_ARGUMENT);

    // 15. Null output pointers refused cleanly!
    checkBool("null output pointers refused cleanly",
              nvGa107GrQueryGlobalSmOrder610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), smWs.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107GrQueryCtxBufferSize610(&rm.sess, &rm.core, 0xc1d00050u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107GrQueryCurrentResidentChannel610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FlcnQueryDmemUsage610(&rm.sess, &rm.core, 1u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FlcnQueryEngineArch610(&rm.sess, &rm.core, 0x26u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 16. Null off-stack smWs refused cleanly!
    checkBool("null off-stack smWs refused cleanly",
              nvGa107GrQueryGlobalSmOrder610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr, &map) == NV_GSP_RM610_ERR_ARGUMENT);

    // 17. Null session or rmWs refused cleanly!
    checkBool("null session or rmWs refused cleanly",
              nvGa107GrQueryCurrentResidentChannel610(nullptr, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &chId) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107FlcnQueryDmemUsage610(&rm.sess, &rm.core, 1u, &io, &timing, &budget, rm.shared.data(), cap, nullptr, &dm) == NV_GSP_RM610_ERR_ARGUMENT);

    // 18. 100% free DMEM reports 0% utilization & highPressureWarning == false!
    rm.dmemFree = rm.dmemSz;
    checkBool("100% free DMEM reports 0% utilization without warning",
              nvGa107FlcnQueryDmemUsage610(&rm.sess, &rm.core, 2u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &dm) == NV_GSP_RM610_OK &&
              dm.heapUsedBytes == 0u && dm.utilizationPct == 0u && !dm.highPressureWarning);

    // 19. 16-bit LE decode helper accurate!
    const unsigned char b2[2] = { 0x34u, 0x12u };
    checkBool("nvGa107Get16Le decodes 0x1234 accurately", nvGa107Get16Le(b2) == 0x1234u);

    // 20. Verified ctrl2080gr & ctrl2080flcn LP64 wire sizes (16/9240/24/12/8 B) pinned!
    checkBool("verified ctrl2080gr & ctrl2080flcn LP64 wire sizes & command IDs pinned",
              NV_GA107_GR_CTX_BUF_SIZE_PARAMS_BYTES == 16u &&
              NV_GA107_GR_GLOBAL_SM_ORDER_PARAMS_BYTES == 9240u &&
              NV_GA107_GR_RESIDENT_CH_PARAMS_BYTES == 24u &&
              NV_GA107_FLCN_DMEM_USAGE_PARAMS_BYTES == 12u &&
              NV_GA107_FLCN_ENGINE_ARCH_PARAMS_BYTES == 8u &&
              NV2080_CTRL_CMD_GR_GET_GLOBAL_SM_ORDER_610 == 0x2080121bu &&
              NV2080_CTRL_CMD_FLCN_GET_ENGINE_ARCH_610 == 0x20803118u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
