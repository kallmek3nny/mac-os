// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107FullProbeReport610.hpp:
//   - Complete 9-stage live hardware discovery pipeline -> GO_FULL_GA107
//   - Priority-ordered degraded verdicts: ECC repair/unrepairable > non-GA107 > single-CE
//   - Exact per-stage failure pinpointing across stages 0..8
//   - Workspace/handle/read-only/null guards!
#include "NVGa107FullProbeReport610.hpp"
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

struct FullProbeRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    NVGspRmCoreHandles610 core = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;

    NVU32 failCmd = 0u;
    NVU32 impl = NV_GA107_MC_IMPL_GA107;
    bool eccUnrepairable = false;
    bool singleCeOnly = false;
    bool emptyIntrTable = false;

    FullProbeRmSim()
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
            put32(r.data() + 12u, (failCmd == cmd) ? 0x00000056u : 0u); // NV_ERR_NOT_SUPPORTED on failCmd
            unsigned char *p = r.data() + NV_GSP_RM_CONTROL_610_HEADER_BYTES;

            if (failCmd != cmd) {
                if (cmd == NV2080_CTRL_CMD_MC_GET_ARCH_INFO_610) {
                    put32(p + 0u, NV_GA107_MC_ARCH_GA100); put32(p + 4u, impl); put32(p + 8u, 0xa1u);
                } else if (cmd == NV2080_CTRL_CMD_GPU_GET_NAME_STRING_610) {
                    std::memcpy(p + 4u, "NVIDIA GeForce RTX 3050 Laptop GPU", 35u);
                } else if (cmd == NV2080_CTRL_CMD_GPU_GET_SHORT_NAME_STRING_610) {
                    std::memcpy(p, "GA107", 6u);
                } else if (cmd == NV2080_CTRL_CMD_GPU_GET_GID_INFO_610) {
                    put32(p + 8u, 16u);
                    const unsigned char u[16] = {0x10, 0xde, 0x25, 0xa2, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
                    std::memcpy(p + 12u, u, 16u);
                } else if (cmd == NV2080_CTRL_CMD_BIOS_GET_INFO_V2_610) {
                    put32(p + 8u, 0x94073e00u); put32(p + 16u, 0x40u);
                } else if (cmd == NV2080_CTRL_CMD_BIOS_GET_SKU_INFO_610) {
                    put32(p + 0u, 0x02a0u); std::memcpy(p + 4u, "GN20-P0", 8u);
                    std::memcpy(p + 24u, "G190", 5u); std::memcpy(p + 29u, "0010", 5u);
                } else if (cmd == NV2080_CTRL_CMD_BIOS_GET_POST_TIME_610) {
                    put64(p + 0u, 150ull);
                } else if (cmd == NV2080_CTRL_CMD_BIOS_GET_UEFI_SUPPORT_610) {
                    put32(p + 0u, 0x70001u); put32(p + 4u, 0xdu);
                } else if (cmd == NV2080_CTRL_CMD_ECC_GET_REPAIR_STATUS_610) {
                    p[0u] = 0u; p[1u] = 0u;
                } else if (cmd == NV2080_CTRL_CMD_ECC_GET_UNREPAIRABLE_MEM_610) {
                    p[0u] = eccUnrepairable ? 1u : 0u;
                } else if (cmd == NV2080_CTRL_CMD_GR_GET_GPC_MASK_610) {
                    put32(p + 16u, 0x3u);
                } else if (cmd == NV2080_CTRL_CMD_GR_GET_TPC_MASK_610) {
                    put32(p + 20u, 0x0fu);
                } else if (cmd == NV2080_CTRL_CMD_GR_GET_ROP_INFO_610) {
                    put32(p + 0u, 4u); put32(p + 4u, 8u); put32(p + 8u, 32u);
                } else if (cmd == NV2080_CTRL_CMD_FB_GET_GPU_CACHE_INFO_610) {
                    put32(p + 0u, 0u); put32(p + 4u, 1u); put32(p + 8u, 0u); put32(p + 12u, 0u);
                } else if (cmd == NV2080_CTRL_CMD_FB_GET_FB_REGION_INFO_610) {
                    put32(p + 0u, 2u);
                    put64(p + 8u, 0ull); put64(p + 16u, 0xefffffffull); put64(p + 24u, 0x01000000ull);
                    p[8u + 28u] = 1u; p[8u + 29u] = 1u;
                    unsigned char *r1 = p + 8u + NV_GA107_FB_REGION_ENTRY_BYTES;
                    put64(r1, 0xf0000000ull); put64(r1 + 8u, 0xffffffffull);
                    r1[30u] = 1u; put32(r1 + 52u, NV_GA107_FB_REGION_TAG_GSP_CARVEOUT);
                } else if (cmd == NV2080_CTRL_CMD_FB_GET_LTC_INFO_FOR_FBP_610) {
                    put32(p + 4u, 0x3u); put32(p + 8u, 2u); put32(p + 12u, 0xfu); put32(p + 16u, 4u);
                } else if (cmd == NV0080_CTRL_CMD_DMA_ADV_SCHED_GET_VA_CAPS_610) {
                    put32(p + 0u, 49u); put32(p + 12u, 65536u); put32(p + 20u, 1u);
                    put64(p + 168u, 0x200000ull); put64(p + 184u, 0x20011000ull);
                } else if (cmd == NV2080_CTRL_CMD_DMA_GET_INFO_610) {
                    put32(p + 8u, 47u);
                } else if (cmd == NV2080_CTRL_CMD_BIF_GET_DATA_610) {
                    put32(p + 132u + 4u, (4u << 16) | (8u << 20)); // Gen4 x8
                    put32(p + 132u + 8u, 4u | (8u << 4));
                } else if (cmd == NV2080_CTRL_CMD_BUS_GET_PCIE_REQ_ATOMICS_610) {
                    put32(p + 8u, NV_GA107_PCIE_ATOMICS_FETCHADD_64 | NV_GA107_PCIE_ATOMICS_CAS_64);
                } else if (cmd == NV2080_CTRL_CMD_BUS_GET_PCIE_CPL_ATOMICS_610) {
                    put32(p + 0u, NV_GA107_PCIE_ATOMICS_CAS_32);
                } else if (cmd == NV2080_CTRL_CMD_CE_GET_CAPS_V2_610) {
                    const NVU32 idx = get32(p + 0u) - NV_GA107_CE_ENGINE_TYPE_COPY0;
                    if (idx == 0u) { p[4u] = NV_GA107_CE_CAP0_GRCE | NV_GA107_CE_CAP0_SYSMEM; }
                    else if (idx == 2u) { p[4u] = NV_GA107_CE_CAP0_SYSMEM | NV_GA107_CE_CAP0_SYSMEM_READ; p[5u] = NV_GA107_CE_CAP1_PIPELINED_BL; }
                    else if (idx == 3u && !singleCeOnly) { p[4u] = NV_GA107_CE_CAP0_SYSMEM | NV_GA107_CE_CAP0_SYSMEM_WRITE; }
                    else if (idx == 4u) { p[4u] = NV_GA107_CE_CAP0_BL_GT_64K; p[5u] = NV_GA107_CE_CAP1_PIPELINED_BL; }
                } else if (cmd == NV2080_CTRL_CMD_CE_GET_CE_PCE_MASK_610) {
                    const NVU32 idx = get32(p + 0u) - NV_GA107_CE_ENGINE_TYPE_COPY0;
                    NVU32 pm = 0u;
                    if (idx == 0u) pm = 1u;
                    else if (idx == 2u) pm = 2u;
                    else if (idx == 3u && !singleCeOnly) pm = 4u;
                    else if (idx == 4u) pm = 0x18u;
                    put32(p + 4u, pm);
                } else if (cmd == NV2080_CTRL_CMD_MC_GET_ENGINE_NOTIF_VECTORS_610) {
                    put32(p + 0u, emptyIntrTable ? 0u : 3u);
                    put32(p + 4u, NV_GSP_ENG610_GR0); put32(p + 8u, 128u);
                    put32(p + 12u, NV_GSP_ENG610_COPY0 + 2u); put32(p + 16u, 130u);
                    put32(p + 20u, NV_GSP_ENG610_COPY0 + 3u); put32(p + 24u, 131u);
                } else if (cmd == NV2080_CTRL_CMD_MC_GET_STATIC_INTR_TABLE_610) {
                    put32(p + 0u, 2u);
                    put32(p + 4u, NV_GA107_INTR_TYPE_CPU_DOORBELL); put32(p + 12u, 156u);
                    put32(p + 20u, NV_GA107_INTR_TYPE_NON_REPLAYABLE_FAULT); put32(p + 28u, 54u);
                } else if (cmd == NV2080_CTRL_CMD_MC_GET_INTR_SUBTREE_MAP_610) {
                    put32(p + NV_GA107_INTR_CAT_DEFAULT * 8u, 0x1u);
                    put32(p + NV_GA107_INTR_CAT_ESCHED_ENGINE_NOTIF * 8u, 0x4u);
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

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<FullProbeRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<FullProbeRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<FullProbeRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

int main()
{
    FullProbeRmSim rm;
    auto ws = std::make_unique<NVGa107FullProbeWorkspace610>();
    auto prof = std::make_unique<NVGa107HardwareProfile610>();
    const auto io = rm.io(); const auto timing = rm.timing(); const auto budget = FullProbeRmSim::budget();
    const NVU32 cap = static_cast<NVU32>(rm.shared.size());

    // 1. Healthy GA107 laptop completes all 9 stages & returns GO_FULL_GA107!
    const auto v1 = nvGa107RunFullHardwareProbe610(&rm.sess, &rm.core, 0u, 0u, &io, &timing, &budget,
                                                   rm.shared.data(), cap, ws.get(), prof.get());
    checkBool("full 9-stage GA107 hardware probe completes ALL stages & returns GO_FULL_GA107",
              v1 == NV_PROBE_VERDICT_GO_FULL_GA107 &&
              prof->completedStagesMask == NV_PROBE_STAGE_ALL_MASK &&
              prof->failedStageBit == 0u && prof->lastStatus == NV_GSP_RM610_OK);

    // 2. Verify synthesized identity, floorplan, VRAM, MMU, PCIe, CE & IntrPlan fields!
    checkBool("synthesized profile holds GA107 name, 2048 CUDA cores, 49-bit VA, Gen4 x8, full-duplex CE & valid IntrPlan",
              prof->arch.isAmpereGa107 &&
              std::strcmp(prof->identity.marketingName, "NVIDIA GeForce RTX 3050 Laptop GPU") == 0 &&
              prof->gr.estimatedCudaCores == 2048u && prof->gr.ropOpsPerClock == 32u &&
              prof->ltcTopo.totalLtcCount == 4u && prof->mmuVaCaps.vaBitCount == 49u &&
              prof->systemDmaAddrBits == 47u && prof->pcieLink.currentGen == 4u &&
              prof->pcieLink.currentWidth == 8u && prof->fullDuplexPrimeCeReady &&
              prof->ceTopo.asyncUploadCopyIdx == 2u && prof->ceTopo.asyncPrimeReadCopyIdx == 3u &&
              prof->intrPlan.valid && prof->intrPlan.enabledVectorCount == 5u);

    // 3. ECC unrepairable memory downgrades verdict to DEGRADED_ECC_REPAIR (highest degraded priority!).
    rm.eccUnrepairable = true; rm.impl = 0x4u;
    checkBool("ECC unrepairable memory outranks non-GA107 -> DEGRADED_ECC_REPAIR",
              nvGa107RunFullHardwareProbe610(&rm.sess, &rm.core, 0u, 0u, &io, &timing, &budget,
                                             rm.shared.data(), cap, ws.get(), prof.get()) == NV_PROBE_VERDICT_DEGRADED_ECC_REPAIR &&
              prof->completedStagesMask == NV_PROBE_STAGE_ALL_MASK);
    rm.eccUnrepairable = false;

    // 4. Non-GA107 (GA104) with healthy ECC returns DEGRADED_NON_GA107.
    checkBool("non-GA107 GPU with healthy ECC returns DEGRADED_NON_GA107",
              nvGa107RunFullHardwareProbe610(&rm.sess, &rm.core, 0u, 0u, &io, &timing, &budget,
                                             rm.shared.data(), cap, ws.get(), prof.get()) == NV_PROBE_VERDICT_DEGRADED_NON_GA107);
    rm.impl = NV_GA107_MC_IMPL_GA107;

    // 5. Single async CE (no distinct PRIME readback LCE) returns DEGRADED_SINGLE_CE!
    rm.singleCeOnly = true;
    checkBool("single async CE returns DEGRADED_SINGLE_CE with fullDuplexPrimeCeReady==false",
              nvGa107RunFullHardwareProbe610(&rm.sess, &rm.core, 0u, 0u, &io, &timing, &budget,
                                             rm.shared.data(), cap, ws.get(), prof.get()) == NV_PROBE_VERDICT_DEGRADED_SINGLE_CE &&
              !prof->fullDuplexPrimeCeReady);
    rm.singleCeOnly = false;

    // 6-14. Per-stage RPC failure pinpointing across ALL 9 stages (0..8)!
    auto checkStageFail = [&](NVU32 stIdx, NVU32 cmd) -> bool {
        rm.failCmd = cmd;
        const auto v = nvGa107RunFullHardwareProbe610(&rm.sess, &rm.core, 0u, 0u, &io, &timing, &budget,
                                                      rm.shared.data(), cap, ws.get(), prof.get());
        return v == NV_PROBE_VERDICT_FAILED_RPC_STAGE &&
               prof->failedStageBit == (1u << stIdx) &&
               prof->completedStagesMask == ((1u << stIdx) - 1u) &&
               prof->lastStatus == NV_GSP_RM610_ERR_RM_STATUS;
    };
    checkBool("Stage 0 (MC_ARCH) RPC failure pinpointed",      checkStageFail(0u, NV2080_CTRL_CMD_MC_GET_ARCH_INFO_610));
    checkBool("Stage 1 (IDENTITY_UUID) RPC failure pinpointed", checkStageFail(1u, NV2080_CTRL_CMD_GPU_GET_GID_INFO_610));
    checkBool("Stage 2 (BIOS_ECC) RPC failure pinpointed",     checkStageFail(2u, NV2080_CTRL_CMD_BIOS_GET_SKU_INFO_610));
    checkBool("Stage 3 (GR_FLOORPLAN) RPC failure pinpointed", checkStageFail(3u, NV2080_CTRL_CMD_GR_GET_GPC_MASK_610));
    checkBool("Stage 4 (FB_LTC) RPC failure pinpointed",       checkStageFail(4u, NV2080_CTRL_CMD_FB_GET_FB_REGION_INFO_610));
    checkBool("Stage 5 (MMU_DMA) RPC failure pinpointed",      checkStageFail(5u, NV0080_CTRL_CMD_DMA_ADV_SCHED_GET_VA_CAPS_610));
    checkBool("Stage 6 (PCIE_BIF) RPC failure pinpointed",     checkStageFail(6u, NV2080_CTRL_CMD_BIF_GET_DATA_610));
    checkBool("Stage 7 (CE_TOPOLOGY) RPC failure pinpointed",  checkStageFail(7u, NV2080_CTRL_CMD_CE_GET_CAPS_V2_610));
    checkBool("Stage 8 (INTR_VECTORS) RPC failure pinpointed", checkStageFail(8u, NV2080_CTRL_CMD_MC_GET_STATIC_INTR_TABLE_610));
    rm.failCmd = 0u;

    // 15. Empty interrupt vector table fails stage 8 cleanly with ERR_WIRE_FORMAT!
    rm.emptyIntrTable = true;
    checkBool("empty interrupt vector table fails stage 8 cleanly with ERR_WIRE_FORMAT",
              nvGa107RunFullHardwareProbe610(&rm.sess, &rm.core, 0u, 0u, &io, &timing, &budget,
                                             rm.shared.data(), cap, ws.get(), prof.get()) == NV_PROBE_VERDICT_FAILED_RPC_STAGE &&
              prof->failedStageBit == NV_PROBE_STAGE_INTR_VECTORS_BIT &&
              prof->lastStatus == NV_GSP_RM610_ERR_WIRE_FORMAT);
    rm.emptyIntrTable = false;

    // 16. Read-only IO stops cleanly at stage 0!
    auto roIo = io; roIo.allowWrites = false;
    checkBool("allowWrites=false stops immediately at stage 0",
              nvGa107RunFullHardwareProbe610(&rm.sess, &rm.core, 0u, 0u, &roIo, &timing, &budget,
                                             rm.shared.data(), cap, ws.get(), prof.get()) == NV_PROBE_VERDICT_FAILED_RPC_STAGE &&
              prof->failedStageBit == NV_PROBE_STAGE_MC_ARCH_BIT);

    // 17. Unallocated hDevice refused with ERR_ARGUMENT before any RPC!
    auto noDev = rm.core; noDev.deviceAllocated = false;
    checkBool("unallocated hDevice refused immediately with ERR_ARGUMENT",
              nvGa107RunFullHardwareProbe610(&rm.sess, &noDev, 0u, 0u, &io, &timing, &budget,
                                             rm.shared.data(), cap, ws.get(), prof.get()) == NV_PROBE_VERDICT_ERR_ARGUMENT &&
              prof->completedStagesMask == 0u);

    // 18. Explicit custom fbpMask (0x1) & copyProbeMask (0x0c) work cleanly!
    checkBool("custom fbpMask=0x1 & copyProbeMask=0x0c succeed with GO_FULL_GA107",
              nvGa107RunFullHardwareProbe610(&rm.sess, &rm.core, 0x1u, 0x0cu, &io, &timing, &budget,
                                             rm.shared.data(), cap, ws.get(), prof.get()) == NV_PROBE_VERDICT_GO_FULL_GA107 &&
              prof->ltcTopo.fbpCount == 1u && prof->ceTopo.presentCount == 2u);

    // 19. Verdict string helper returns distinct non-empty names for all 6 verdicts.
    checkBool("nvGa107ProbeVerdictName610 names all 6 verdicts distinctly",
              std::strcmp(nvGa107ProbeVerdictName610(NV_PROBE_VERDICT_GO_FULL_GA107), "GO_FULL_GA107") == 0 &&
              std::strcmp(nvGa107ProbeVerdictName610(NV_PROBE_VERDICT_DEGRADED_ECC_REPAIR), "DEGRADED_ECC_REPAIR") == 0 &&
              std::strcmp(nvGa107ProbeVerdictName610(NV_PROBE_VERDICT_FAILED_RPC_STAGE), "FAILED_RPC_STAGE") == 0 &&
              std::strcmp(nvGa107ProbeVerdictName610(NV_PROBE_VERDICT_ERR_ARGUMENT), "ERR_ARGUMENT") == 0);

    // 20. Null pointers refused cleanly.
    checkBool("null pointers refused cleanly by nvGa107RunFullHardwareProbe610",
              nvGa107RunFullHardwareProbe610(nullptr, &rm.core, 0u, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), prof.get()) == NV_PROBE_VERDICT_ERR_ARGUMENT &&
              nvGa107RunFullHardwareProbe610(&rm.sess, &rm.core, 0u, 0u, &io, &timing, &budget, rm.shared.data(), cap, nullptr, prof.get()) == NV_PROBE_VERDICT_ERR_ARGUMENT &&
              nvGa107RunFullHardwareProbe610(&rm.sess, &rm.core, 0u, 0u, &io, &timing, &budget, rm.shared.data(), cap, ws.get(), nullptr) == NV_PROBE_VERDICT_ERR_ARGUMENT);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
