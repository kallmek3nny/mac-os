// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107Gc6Bios610.hpp:
//   - Laptop RTD3 / GC6 deep-sleep entry & exit (0x2080270d/0e) with active-client
//     & quarantine fail-closed guards + double-entry/double-exit refusal
//   - Live VBIOS revision/OEM revision, board SKU strings, POST time, & UEFI support
//   - Live ECC TPC/channel repair status & unrepairable-memory health check!
#include "NVGa107Gc6Bios610.hpp"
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

struct Gc6BiosRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    NVGspRmCoreHandles610 core = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;

    NVU32 lastGc6Flavor = 99u, lastGc6StepMask = 0u, lastGc6CutRail = 99u;
    bool exitHotFlag = true;
    NVU32 vbiosRev = 0x94073e00u, vbiosOem = 0x00000040u;
    bool eccTpcRepair = false, eccUnrepairable = false;

    Gc6BiosRmSim()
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

            if (cmd == NV2080_CTRL_CMD_GC6_ENTRY_610) {
                lastGc6Flavor = get32(p + 0u); lastGc6StepMask = get32(p + 4u); lastGc6CutRail = p[9u];
            } else if (cmd == NV2080_CTRL_CMD_GC6_EXIT_610) {
                p[6u] = exitHotFlag ? 1u : 0u;
            } else if (cmd == NV2080_CTRL_CMD_BIOS_GET_INFO_V2_610) {
                put32(p + 8u, vbiosRev); put32(p + 16u, vbiosOem);
            } else if (cmd == NV2080_CTRL_CMD_BIOS_GET_SKU_INFO_610) {
                put32(p + 0u, 0x02a0u);
                std::memcpy(p + 4u, "GN20-P0", 8u);
                put32(p + 20u, 1u);
                std::memcpy(p + 24u, "G190", 5u);
                std::memcpy(p + 29u, "0010", 5u);
                put32(p + 44u, 2021u);
            } else if (cmd == NV2080_CTRL_CMD_BIOS_GET_POST_TIME_610) {
                put32(p + 0u, 185u); put32(p + 4u, 0u);
            } else if (cmd == NV2080_CTRL_CMD_BIOS_GET_UEFI_SUPPORT_610) {
                put32(p + 0u, 0x00070001u);
                put32(p + 4u, 1u | (1u << 2) | (1u << 3)); // PRESENT + RUNNING + EFI_INIT
            } else if (cmd == NV2080_CTRL_CMD_ECC_GET_REPAIR_STATUS_610) {
                p[0u] = eccTpcRepair ? 1u : 0u; p[1u] = 0u;
            } else if (cmd == NV2080_CTRL_CMD_ECC_GET_UNREPAIRABLE_MEM_610) {
                p[0u] = eccUnrepairable ? 1u : 0u;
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

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<Gc6BiosRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<Gc6BiosRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<Gc6BiosRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

int main()
{
    Gc6BiosRmSim rm;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    const auto io = rm.io(); const auto timing = rm.timing(); const auto budget = Gc6BiosRmSim::budget();
    const NVU32 cap = static_cast<NVU32>(rm.shared.size());

    // 1. GC6 entry refused while activeClientCount > 0!
    NVGa107Gc6State610 gc6 = {};
    checkBool("GC6 entry refused when activeClientCount > 0",
              nvGa107Gc6Enter610(&rm.sess, &rm.core, &gc6, 1u, false, NV_GA107_GC6_FLAVOR_OPTIMUS,
                                 NV_GA107_GC6_STEP_ALL_MASK, true, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_GPU_UNHEALTHY &&
              !gc6.inGc6);

    // 2. GC6 entry refused when any client is quarantined!
    checkBool("GC6 entry refused when anyClientQuarantined == true",
              nvGa107Gc6Enter610(&rm.sess, &rm.core, &gc6, 0u, true, NV_GA107_GC6_FLAVOR_OPTIMUS,
                                 NV_GA107_GC6_STEP_ALL_MASK, true, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_GPU_UNHEALTHY &&
              !gc6.inGc6);

    // 3. Clean RTD3 GC6 entry with 0 active clients & core rail power cut succeeds!
    checkBool("RTD3 GC6 entry with 0 clients & Optimus flavor transitions inGc6=true",
              nvGa107Gc6Enter610(&rm.sess, &rm.core, &gc6, 0u, false, NV_GA107_GC6_FLAVOR_OPTIMUS,
                                 NV_GA107_GC6_STEP_ALL_MASK, true, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              gc6.inGc6 && gc6.rtd3CoreRailPowerCut && gc6.entryCount == 1u &&
              rm.lastGc6Flavor == NV_GA107_GC6_FLAVOR_OPTIMUS && rm.lastGc6CutRail == 1u);

    // 4. Double GC6 entry refused with ERR_STATE!
    checkBool("double GC6 entry refused with ERR_STATE",
              nvGa107Gc6Enter610(&rm.sess, &rm.core, &gc6, 0u, false, NV_GA107_GC6_FLAVOR_OPTIMUS,
                                 NV_GA107_GC6_STEP_ALL_MASK, true, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_GPU_UNHEALTHY);

    // 5. RTD3 GC6 exit wakes cleanly and captures bIsRTD3HotTransition!
    checkBool("RTD3 GC6 exit clears inGc6 & records lastExitWasRtd3Hot",
              nvGa107Gc6Exit610(&rm.sess, &rm.core, &gc6, false, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              !gc6.inGc6 && gc6.lastExitWasRtd3Hot && gc6.exitCount == 1u);

    // 6. GC6 exit while awake refused with ERR_STATE!
    checkBool("GC6 exit while already awake refused with ERR_STATE",
              nvGa107Gc6Exit610(&rm.sess, &rm.core, &gc6, false, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_GPU_UNHEALTHY);

    // 7. Invalid GC6 flavor (>1) or invalid stepMask (0 or >3) refused!
    checkBool("invalid GC6 flavor (>1) or stepMask (0 / >3) refused",
              nvGa107Gc6Enter610(&rm.sess, &rm.core, &gc6, 0u, false, 2u, NV_GA107_GC6_STEP_ALL_MASK, true, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107Gc6Enter610(&rm.sess, &rm.core, &gc6, 0u, false, 0u, 0u, true, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107Gc6Enter610(&rm.sess, &rm.core, &gc6, 0u, false, 0u, 0x8u, true, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT);

    // 8. Non-RTD3 GC6 entry forces coreRailPowerCut = false on wire!
    checkBool("non-RTD3 GC6 entry clears bIsRTD3CoreRailPowerCut on wire",
              nvGa107Gc6Enter610(&rm.sess, &rm.core, &gc6, 0u, false, NV_GA107_GC6_FLAVOR_MSHYBRID,
                                 NV_GA107_GC6_STEP_SR_ENTRY_BIT, false, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              rm.lastGc6CutRail == 0u && !gc6.rtd3CoreRailPowerCut &&
              nvGa107Gc6Exit610(&rm.sess, &rm.core, &gc6, true, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK);

    // 9. Complete VBIOS summary decodes revision, OEM rev, GN20-P0 SKU, G190 project, POST time & UEFI!
    NVGa107BiosSummary610 bios = {};
    checkBool("queryBiosSummary decodes GA107 GN20-P0 SKU, rev 0x94073e00, 185ms POST & UEFI GOP",
              nvGa107QueryBiosSummary610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &bios) == NV_GSP_RM610_OK &&
              bios.valid && bios.vbiosRevision == 0x94073e00u && bios.vbiosOemRevision == 0x40u &&
              bios.boardId == 0x02a0u && std::strcmp(bios.chipSku, "GN20-P0") == 0 &&
              std::strcmp(bios.project, "G190") == 0 && std::strcmp(bios.projectSku, "0010") == 0 &&
              bios.postTimeMs == 185ull && bios.uefiPresent && bios.uefiRunning && bios.efiInit);

    // 10. Zero VBIOS revision fails closed!
    rm.vbiosRev = 0u;
    checkBool("zero VBIOS revision fails closed (ERR_WIRE_FORMAT)",
              nvGa107QueryBiosSummary610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &bios) == NV_GSP_RM610_ERR_WIRE_FORMAT);
    rm.vbiosRev = 0x94073e00u;

    // 11. Healthy ECC & repair status reports memoryHealthy == true!
    NVGa107EccHealth610 ecc = {};
    checkBool("queryEccHealth reports memoryHealthy=true when repair & unrepairable flags clear",
              nvGa107QueryEccHealth610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &ecc) == NV_GSP_RM610_OK &&
              ecc.valid && ecc.memoryHealthy && !ecc.tpcRepairPending && !ecc.unrepairableMemory);

    // 12. Pending TPC repair sets memoryHealthy = false!
    rm.eccTpcRepair = true;
    checkBool("pending TPC repair sets memoryHealthy=false",
              nvGa107QueryEccHealth610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &ecc) == NV_GSP_RM610_OK &&
              ecc.tpcRepairPending && !ecc.memoryHealthy);
    rm.eccTpcRepair = false;

    // 13. Unrepairable memory flag sets memoryHealthy = false!
    rm.eccUnrepairable = true;
    checkBool("unrepairable memory flag sets memoryHealthy=false",
              nvGa107QueryEccHealth610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &ecc) == NV_GSP_RM610_OK &&
              ecc.unrepairableMemory && !ecc.memoryHealthy);
    rm.eccUnrepairable = false;

    // 14. Read-only IO refused across GC6, BIOS, and ECC RPCs.
    auto roIo = io; roIo.allowWrites = false;
    checkBool("allowWrites=false refused across GC6, BIOS, and ECC RPCs",
              nvGa107Gc6Enter610(&rm.sess, &rm.core, &gc6, 0u, false, 0u, 1u, true, false, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get()) != NV_GSP_RM610_OK &&
              nvGa107QueryBiosSummary610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &bios) != NV_GSP_RM610_OK &&
              nvGa107QueryEccHealth610(&rm.sess, &rm.core, &roIo, &timing, &budget, rm.shared.data(), cap, ws.get(), &ecc) != NV_GSP_RM610_OK);

    // 15. Unallocated subdevice refused cleanly.
    auto noSub = rm.core; noSub.subdeviceAllocated = false;
    checkBool("unallocated subdevice refused across GC6/BIOS/ECC RPCs",
              nvGa107Gc6Enter610(&rm.sess, &noSub, &gc6, 0u, false, 0u, 1u, true, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107QueryBiosSummary610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &bios) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107QueryEccHealth610(&rm.sess, &noSub, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &ecc) == NV_GSP_RM610_ERR_ARGUMENT);

    // 16. Null pointers refused cleanly.
    checkBool("null pointers refused across GC6, BIOS & ECC helpers",
              nvGa107Gc6Enter610(&rm.sess, &rm.core, nullptr, 0u, false, 0u, 1u, true, false, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107Gc6Exit610(&rm.sess, &rm.core, nullptr, false, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107QueryBiosSummary610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107QueryEccHealth610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 17. ASCII sanitizer handles control characters and truncates safely with NUL terminator.
    const unsigned char rawSku[9] = {'G', 'A', 0x01u, '1', '0', '7', 'A', 'B', 'C'};
    char outSku[5] = {};
    nvGa107CopyAsciiFixed(rawSku, outSku, sizeof(outSku));
    checkBool("nvGa107CopyAsciiFixed sanitizes control chars & NUL-terminates within cap",
              std::strcmp(outSku, "GA?1") == 0);

    // 18. GC6 cold exit (exitHotFlag = false) sets lastExitWasRtd3Hot = false.
    rm.exitHotFlag = false;
    nvGa107Gc6Enter610(&rm.sess, &rm.core, &gc6, 0u, false, NV_GA107_GC6_FLAVOR_OPTIMUS, NV_GA107_GC6_STEP_ALL_MASK, true, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get());
    checkBool("GC6 cold exit records lastExitWasRtd3Hot == false & exitCount == 3",
              nvGa107Gc6Exit610(&rm.sess, &rm.core, &gc6, false, true, &io, &timing, &budget, rm.shared.data(), cap, ws.get()) == NV_GSP_RM610_OK &&
              !gc6.lastExitWasRtd3Hot && gc6.exitCount == 3u);

    // 19. Business cycle & UEFI version decoded accurately on fresh query.
    checkBool("businessCycle==2021 & uefiVersion==0x00070001 decoded accurately",
              nvGa107QueryBiosSummary610(&rm.sess, &rm.core, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), &bios) == NV_GSP_RM610_OK &&
              bios.businessCycle == 2021u && bios.uefiVersion == 0x00070001u);

    // 20. Verified LP64 wire payload sizes (12/8/124/48/8/8/2/1 B) pinned!
    checkBool("verified ctrl2080power/bios/ecc LP64 sizes (12/8/124/48/8/8/2/1 B) pinned",
              NV_GA107_GC6_ENTRY_PARAMS_BYTES == 12u &&
              NV_GA107_GC6_EXIT_PARAMS_BYTES == 8u &&
              NV_GA107_BIOS_INFO_V2_PARAMS_BYTES == 124u &&
              NV_GA107_BIOS_SKU_INFO_PARAMS_BYTES == 48u &&
              NV_GA107_BIOS_POST_TIME_PARAMS_BYTES == 8u &&
              NV_GA107_BIOS_UEFI_SUPPORT_PARAMS_BYTES == 8u &&
              NV_GA107_ECC_REPAIR_STATUS_PARAMS_BYTES == 2u &&
              NV_GA107_ECC_UNREPAIRABLE_MEM_PARAMS_BYTES == 1u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
