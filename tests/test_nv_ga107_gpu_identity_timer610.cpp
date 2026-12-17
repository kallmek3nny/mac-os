// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107GpuIdentityTimer610.hpp:
//   - GPU marketing & short name strings (0x20800110/11) with ASCII sanitization
//   - 16-byte SHA-1 GPU UUID (0x2080014a), RFC-4122 GPU-... formatting, & registryID
//   - 64-bit GPU PTIMER (0x20800403) & lowest-jitter GPU<->CPU time correlation (0x20800406)
//   - Live GA107 SM 8.6 GPC/TPC/ROP floorplan (2 GPCs, 8 TPCs -> 16 SMs -> 2048 CUDA cores, 32 ROPs)!
#include "NVGa107GpuIdentityTimer610.hpp"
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

struct IdTimerRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    NVGspRmCoreHandles610 core = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;

    bool emptyName = false, badCtrlCharName = false;
    bool zeroUuid = false;
    NVU32 uuidLen = 16u;
    NVGspWprU64 ptimerNs = 987654321000ull;
    bool nonMonotonicCorr = false;
    NVU32 gpcMask = 0x3u;       // GA107 mobile: 2 GPCs
    NVU32 tpcMask0 = 0x0fu;     // 4 TPCs in GPC0 -> 8 SMs
    NVU32 tpcMask1 = 0x0fu;     // 4 TPCs in GPC1 -> 8 SMs (total 16 SMs = 2048 CUDA cores!)
    NVU32 ropUnits = 4u, ropFactor = 8u;

    IdTimerRmSim()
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
            const NVU32 cmd = get32(r.data() + 8u);
            put32(r.data() + 12u, 0u);
            unsigned char *p = r.data() + NV_GSP_RM_CONTROL_610_HEADER_BYTES;

            if (cmd == NV2080_CTRL_CMD_GPU_GET_NAME_STRING_610) {
                const char *nm = emptyName ? "" : (badCtrlCharName ? "RTX\x07 3050" : "NVIDIA GeForce RTX 3050 Laptop GPU");
                std::memcpy(p + 4u, nm, std::strlen(nm) + 1u);
            } else if (cmd == NV2080_CTRL_CMD_GPU_GET_SHORT_NAME_STRING_610) {
                const char *sn = "GA107";
                std::memcpy(p, sn, std::strlen(sn) + 1u);
            } else if (cmd == NV2080_CTRL_CMD_GPU_GET_GID_INFO_610) {
                put32(p + 8u, uuidLen);
                if (!zeroUuid) {
                    const unsigned char u[16] = {0x10, 0xde, 0x25, 0xa2, 0xaa, 0xbb, 0xcc, 0xdd,
                                                 0x01, 0x23, 0x45, 0x67, 0x89, 0xab, 0xcd, 0xef};
                    std::memcpy(p + 12u, u, 16u);
                }
            } else if (cmd == NV2080_CTRL_CMD_TIMER_GET_TIME_610) {
                put32(p + 0u, static_cast<NVU32>(ptimerNs & 0xffffffffull));
                put32(p + 4u, static_cast<NVU32>(ptimerNs >> 32));
            } else if (cmd == NV2080_CTRL_CMD_TIMER_GET_GPU_CPU_CORR_610) {
                const NVU32 reqCnt = p[1u];
                // Sample deltas: 500, 120 (lowest jitter at i=2!), 900, 300...
                const NVGspWprU64 cpus[4] = {10000ull, 10500ull, 10620ull, nonMonotonicCorr ? 10500ull : 11520ull};
                const NVGspWprU64 gpus[4] = {900000ull, 900512ull, 900640ull, 901536ull};
                for (NVU32 i = 0u; i < reqCnt && i < 4u; ++i) {
                    unsigned char *s = p + 8u + i * 16u;
                    put32(s + 0u, static_cast<NVU32>(cpus[i] & 0xffffffffull));
                    put32(s + 4u, static_cast<NVU32>(cpus[i] >> 32));
                    put32(s + 8u, static_cast<NVU32>(gpus[i] & 0xffffffffull));
                    put32(s + 12u, static_cast<NVU32>(gpus[i] >> 32));
                }
            } else if (cmd == NV2080_CTRL_CMD_GR_GET_GPC_MASK_610) {
                put32(p + 16u, gpcMask);
            } else if (cmd == NV2080_CTRL_CMD_GR_GET_TPC_MASK_610) {
                const NVU32 gid = get32(p + 16u);
                put32(p + 20u, gid == 0u ? tpcMask0 : tpcMask1);
            } else if (cmd == NV2080_CTRL_CMD_GR_GET_ROP_INFO_610) {
                put32(p + 0u, ropUnits);
                put32(p + 4u, ropFactor);
                put32(p + 8u, ropUnits * ropFactor);
            }
            enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
        }
    }

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<IdTimerRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<IdTimerRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<IdTimerRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

int main()
{
    IdTimerRmSim rm;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    const auto io = rm.io(); const auto timing = rm.timing(); const auto budget = IdTimerRmSim::budget();
    const NVU32 cap = static_cast<NVU32>(rm.shared.size());

    // 1. GPU marketing name & short name queried cleanly!
    NVGa107GpuIdentity610 id = {};
    checkBool("GPU marketing name & short name decode cleanly via 0x20800110/11",
              nvGa107QueryGpuNameStrings610(&rm.sess, &rm.core, &io, &timing, &budget,
                                            rm.shared.data(), cap, ws.get(), &id) == NV_GSP_RM610_OK &&
              id.namesValid &&
              std::strcmp(id.marketingName, "NVIDIA GeForce RTX 3050 Laptop GPU") == 0 &&
              std::strcmp(id.shortName, "GA107") == 0);

    // 2. Non-printable control bytes sanitized to '?' in marketing name!
    rm.badCtrlCharName = true;
    checkBool("non-printable ASCII control byte sanitized to '?' in GPU name",
              nvGa107QueryGpuNameStrings610(&rm.sess, &rm.core, &io, &timing, &budget,
                                            rm.shared.data(), cap, ws.get(), &id) == NV_GSP_RM610_OK &&
              std::strcmp(id.marketingName, "RTX? 3050") == 0);
    rm.badCtrlCharName = false;

    // 3. Empty marketing name fails closed!
    rm.emptyName = true;
    checkBool("empty GPU marketing name fails closed (ERR_WIRE_FORMAT)",
              nvGa107QueryGpuNameStrings610(&rm.sess, &rm.core, &io, &timing, &budget,
                                            rm.shared.data(), cap, ws.get(), &id) == NV_GSP_RM610_ERR_WIRE_FORMAT);
    rm.emptyName = false;

    // 4. 16-byte SHA-1 GPU UUID formatted as RFC-4122 GPU-... & 0x10de... Metal registryID!
    checkBool("16-byte SHA-1 UUID formats as exact GPU-10de25a2-aabb-ccdd-0123-456789abcdef & 0x10de registryID",
              nvGa107QueryGpuUuid610(&rm.sess, &rm.core, &io, &timing, &budget,
                                     rm.shared.data(), cap, ws.get(), &id) == NV_GSP_RM610_OK &&
              id.uuidValid &&
              std::strcmp(id.uuidString, "GPU-10de25a2-aabb-ccdd-0123-456789abcdef") == 0 &&
              (id.derivedRegistryId >> 48) == 0x10deull);

    // 5. All-zero UUID or wrong length refused!
    rm.zeroUuid = true;
    const bool zeroFail = nvGa107QueryGpuUuid610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &id) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.zeroUuid = false; rm.uuidLen = 8u;
    const bool lenFail = nvGa107QueryGpuUuid610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &id) == NV_GSP_RM610_ERR_WIRE_FORMAT;
    rm.uuidLen = 16u;
    checkBool("all-zero UUID and wrong UUID length (!=16) fail closed", zeroFail && lenFail);

    // 6. Live 64-bit GPU PTIMER timestamp query (0x20800403).
    NVGspWprU64 gpuNs = 0ull;
    checkBool("TIMER_GET_TIME returns exact 64-bit GPU PTIMER nanoseconds",
              nvGa107QueryGpuTimerNs610(&rm.sess, &rm.core, &io, &timing, &budget,
                                        rm.shared.data(), cap, ws.get(), &gpuNs) == NV_GSP_RM610_OK &&
              gpuNs == 987654321000ull);

    // 7. Zero PTIMER timestamp fails closed.
    rm.ptimerNs = 0ull;
    checkBool("zero GPU PTIMER timestamp fails closed (ERR_WIRE_FORMAT)",
              nvGa107QueryGpuTimerNs610(&rm.sess, &rm.core, &io, &timing, &budget,
                                        rm.shared.data(), cap, ws.get(), &gpuNs) == NV_GSP_RM610_ERR_WIRE_FORMAT);
    rm.ptimerNs = 987654321000ull;

    // 8. GPU<->CPU time correlation picks lowest-jitter sample (i=2, delta=120)!
    NVGa107TimerCorrelation610 corr = {};
    checkBool("GPU<->CPU time correlation picks lowest-jitter pair (delta=120, cpu=10620, gpu=900640)",
              nvGa107QueryGpuCpuTimeCorrelation610(&rm.sess, &rm.core, &io, &timing, &budget,
                                                   rm.shared.data(), cap, ws.get(),
                                                   NV_GA107_TMR_CLK_ID_PLATFORM_API, 4u, &corr) == NV_GSP_RM610_OK &&
              corr.valid && corr.sampleCount == 4u && corr.minCpuDelta == 120ull &&
              corr.bestSample.cpuTime == 10620ull && corr.bestSample.gpuTimeNs == 900640ull);

    // 9. Single-sample correlation works cleanly with minCpuDelta == 0.
    checkBool("single-sample GPU<->CPU correlation succeeds with minCpuDelta==0",
              nvGa107QueryGpuCpuTimeCorrelation610(&rm.sess, &rm.core, &io, &timing, &budget,
                                                   rm.shared.data(), cap, ws.get(),
                                                   NV_GA107_TMR_CLK_ID_OSTIME, 1u, &corr) == NV_GSP_RM610_OK &&
              corr.valid && corr.sampleCount == 1u && corr.minCpuDelta == 0ull);

    // 10. Non-monotonic CPU timestamp sample fails closed!
    rm.nonMonotonicCorr = true;
    checkBool("non-monotonic CPU timestamp in correlation array fails closed",
              nvGa107QueryGpuCpuTimeCorrelation610(&rm.sess, &rm.core, &io, &timing, &budget,
                                                   rm.shared.data(), cap, ws.get(),
                                                   NV_GA107_TMR_CLK_ID_TSC, 4u, &corr) == NV_GSP_RM610_ERR_WIRE_FORMAT);
    rm.nonMonotonicCorr = false;

    // 11. Invalid clkId (0 or >3) or sampleCount (0 or >16) refused!
    checkBool("invalid clkId or out-of-range sampleCount refused with ERR_ARGUMENT",
              nvGa107QueryGpuCpuTimeCorrelation610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), 0u, 4u, &corr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107QueryGpuCpuTimeCorrelation610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), 4u, 4u, &corr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107QueryGpuCpuTimeCorrelation610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), 1u, 0u, &corr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107QueryGpuCpuTimeCorrelation610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), 1u, 17u, &corr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 12. Live GA107 SM 8.6 GR floorplan decodes exact 2 GPC / 8 TPC / 16 SM / 2048 CUDA cores / 32 ROPs!
    NVGa107GrFloorplan610 fp = {};
    checkBool("GR floorplan decodes exact RTX 3050 Mobile GA107 (2 GPC, 8 TPC, 16 SM, 2048 CUDA cores, 32 ROPs)",
              nvGa107QueryGrFloorplan610(&rm.sess, &rm.core, &io, &timing, &budget,
                                         rm.shared.data(), cap, ws.get(), &fp) == NV_GSP_RM610_OK &&
              fp.valid && fp.gpcCount == 2u && fp.totalTpcCount == 8u &&
              fp.estimatedSm86Count == 16u && fp.estimatedCudaCores == 2048u &&
              fp.ropUnitCount == 4u && fp.ropOpsPerClock == 32u);

    // 13. Harvested GA107 SKU (e.g. 7 TPCs -> 14 SMs -> 1792 CUDA cores) computed accurately!
    rm.tpcMask1 = 0x07u;
    checkBool("harvested 7-TPC GA107 floorplan computes 14 SMs & 1792 CUDA cores",
              nvGa107QueryGrFloorplan610(&rm.sess, &rm.core, &io, &timing, &budget,
                                         rm.shared.data(), cap, ws.get(), &fp) == NV_GSP_RM610_OK &&
              fp.totalTpcCount == 7u && fp.estimatedSm86Count == 14u && fp.estimatedCudaCores == 1792u);
    rm.tpcMask1 = 0x0fu;

    // 14. Zero GPC mask fails closed!
    rm.gpcMask = 0u;
    checkBool("zero GPC mask fails closed (ERR_WIRE_FORMAT)",
              nvGa107QueryGrFloorplan610(&rm.sess, &rm.core, &io, &timing, &budget,
                                         rm.shared.data(), cap, ws.get(), &fp) == NV_GSP_RM610_ERR_WIRE_FORMAT);
    rm.gpcMask = 0x3u;

    // 15. Zero TPC masks across all enabled GPCs fails closed!
    rm.tpcMask0 = 0u; rm.tpcMask1 = 0u;
    checkBool("zero enabled TPCs fails closed (ERR_WIRE_FORMAT)",
              nvGa107QueryGrFloorplan610(&rm.sess, &rm.core, &io, &timing, &budget,
                                         rm.shared.data(), cap, ws.get(), &fp) == NV_GSP_RM610_ERR_WIRE_FORMAT);
    rm.tpcMask0 = 0x0fu; rm.tpcMask1 = 0x0fu;

    // 16. Zero ROP units fails closed!
    rm.ropUnits = 0u;
    checkBool("zero ROP units fails closed (ERR_WIRE_FORMAT)",
              nvGa107QueryGrFloorplan610(&rm.sess, &rm.core, &io, &timing, &budget,
                                         rm.shared.data(), cap, ws.get(), &fp) == NV_GSP_RM610_ERR_WIRE_FORMAT);
    rm.ropUnits = 4u;

    // 17. Read-only IO refused across all 5 RPC helpers.
    auto roIo = io; roIo.allowWrites = false;
    checkBool("allowWrites=false refused across identity, timer, and floorplan RPCs",
              nvGa107QueryGpuNameStrings610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &id) != NV_GSP_RM610_OK &&
              nvGa107QueryGpuUuid610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &id) != NV_GSP_RM610_OK &&
              nvGa107QueryGpuTimerNs610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &gpuNs) != NV_GSP_RM610_OK &&
              nvGa107QueryGpuCpuTimeCorrelation610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), 1u, 1u, &corr) != NV_GSP_RM610_OK &&
              nvGa107QueryGrFloorplan610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &fp) != NV_GSP_RM610_OK);

    // 18. Unallocated subdevice refused cleanly.
    auto noSub = rm.core; noSub.subdeviceAllocated = false;
    checkBool("unallocated subdevice refused cleanly",
              nvGa107QueryGpuUuid610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &id) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107QueryGrFloorplan610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &fp) == NV_GSP_RM610_ERR_ARGUMENT);

    // 19. Null output pointers refused cleanly.
    checkBool("null output pointers refused across all 5 identity/timer/floorplan queries",
              nvGa107QueryGpuNameStrings610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107QueryGpuUuid610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107QueryGpuTimerNs610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107QueryGpuCpuTimeCorrelation610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), 1u, 1u, nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107QueryGrFloorplan610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 20. Verified LP64 wire sizes (68/64/268/8/264/12/24 B) pinned!
    checkBool("verified LP64 wire payload sizes (68/64/268/8/264/12/24 B) pinned",
              NV_GA107_GPU_NAME_PARAMS_BYTES == 68u &&
              NV_GA107_GPU_SHORT_NAME_PARAMS_BYTES == 64u &&
              NV_GA107_GPU_GID_PARAMS_BYTES == 268u &&
              NV_GA107_TMR_GET_TIME_PARAMS_BYTES == 8u &&
              NV_GA107_TMR_CORR_PARAMS_BYTES == 264u &&
              NV_GA107_GR_ROP_INFO_PARAMS_BYTES == 12u &&
              NV_GA107_GR_GPC_MASK_PARAMS_BYTES == 24u &&
              NV_GA107_GR_TPC_MASK_PARAMS_BYTES == 24u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
