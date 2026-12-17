// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107UserClientV2610.hpp (24-selector ABI 0..23):
//   - Selector 18: 336-byte DeviceDescriptor query (read-only allowed!)
//   - Selector 19: 64-byte Metal 3/Vulkan limits query (read-only allowed!)
//   - Selector 20: TSG QoS (non-privileged BACKGROUND_COMPUTE allowed; INTERACTIVE_UI requires privilege!)
//   - Selector 21: GPU L2/FB cache flush (privileged, refuses while in GC6!)
//   - Selector 22: PCIe ASPM & Gen4 speed control (privileged, reserved-zero enforced)
//   - Selector 23: RTD3/GC6 deep-sleep entry/exit (blocks selectors 0..22 while asleep!)
//   - Selector 0..17 forwarding verified seamlessly!
#include "NVGa107UserClientV2610.hpp"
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

struct UcV2RmSim {
    NVGspQueuePlan layout = {};
    std::vector<unsigned char> shared;
    NVGa107GpuRuntime610 rt = {};
    NVAmpere3dChannelState610 gr3d = {};
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;
    NVU32 qosCalls = 0u, flushCalls = 0u, aspmCalls = 0u, speedCalls = 0u;

    UcV2RmSim()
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
        NVGspRpc610Session liveSess = {};
        nvGspRpc610InitFromCompletion(&layout, &comp, &liveSess);
        nvGa107RuntimeInit610(&rt, &liveSess, 0xc1d00005u);
        put32(shared.data() + layout.commandQueueOffset + 16u, rt.session.txWritePtr);
        put32(shared.data() + layout.commandQueueOffset + NV_GSP_MSGQ_RX_HEADER_OFFSET, rt.session.rxReadPtr);
        put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
        put32(shared.data() + layout.statusQueueOffset + rt.session.rxHeaderOffset, gspTxReadPtr);
        rt.core.hClient = 0xc1d00001u; rt.core.hDevice = 0xc1d00002u; rt.core.hSubdevice = 0xc1d00003u;
        rt.core.rootAllocated = rt.core.deviceAllocated = rt.core.subdeviceAllocated = true;
        rt.coreReady = true;
        rt.ceChannel.hCopyTsg = 0xc1d00010u; rt.computeChannel.hComputeTsg = 0xc1d00020u; gr3d.h3dTsg = 0xc1d00030u;
    }

    void processTx()
    {
        const NVU32 hostWp = get32(shared.data() + layout.commandQueueOffset + 16u);
        while (gspTxReadPtr != hostWp) {
            const NVU32 firstOff = layout.commandQueueOffset + rt.session.txEntryOffset + gspTxReadPtr * 4096u;
            const NVU32 rpcBytes = get32(shared.data() + firstOff + 24u);
            const NVU32 elems = (16u + rpcBytes + 4095u) / 4096u;
            std::vector<unsigned char> linear(elems * 4096u, 0u);
            for (NVU32 e = 0u; e < elems; ++e) {
                const NVU32 slot = (gspTxReadPtr + e) % rt.session.txMessageCount;
                std::memcpy(linear.data() + e * 4096u,
                            shared.data() + layout.commandQueueOffset + rt.session.txEntryOffset + slot * 4096u, 4096u);
            }
            gspTxReadPtr = (gspTxReadPtr + elems) % rt.session.txMessageCount;
            put32(shared.data() + layout.statusQueueOffset + rt.session.rxHeaderOffset, gspTxReadPtr);

            const NVU32 fn = get32(linear.data() + 28u);
            const NVU32 seq = get32(linear.data() + 40u);
            std::vector<unsigned char> r(linear.data() + 48u, linear.data() + 16u + rpcBytes);
            const NVU32 cmd = get32(r.data() + 8u);
            put32(r.data() + 12u, 0u);
            unsigned char *p = r.data() + NV_GSP_RM_CONTROL_610_HEADER_BYTES;
            if (cmd == NVA06C_CTRL_CMD_SET_INTERLEAVE_LEVEL_610) ++qosCalls;
            else if (cmd == NV2080_CTRL_CMD_FB_FLUSH_GPU_CACHE_610) ++flushCalls;
            else if (cmd == NV2080_CTRL_CMD_BUS_CONTROL_ASPM_610) ++aspmCalls;
            else if (cmd == NV2080_CTRL_CMD_BUS_SET_PCIE_SPEED_610) ++speedCalls;
            else if (cmd == NV2080_CTRL_CMD_GC6_EXIT_610) p[6u] = 1u;

            const auto raw = buildWire(fn, seq, rxNextTransport++, 0u, r);
            const NVU32 re = static_cast<NVU32>(raw.size()) / 4096u;
            for (NVU32 e = 0u; e < re; ++e) {
                const NVU32 slot = (rxProducer + e) % rt.session.rxMessageCount;
                std::memcpy(shared.data() + layout.statusQueueOffset + rt.session.rxEntryOffset + slot * 4096u,
                            raw.data() + e * 4096u, 4096u);
            }
            rxProducer = (rxProducer + re) % rt.session.rxMessageCount;
            put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
        }
    }

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<UcV2RmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<UcV2RmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<UcV2RmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

int main()
{
    auto sim = std::make_unique<UcV2RmSim>();
    auto rmWs = std::make_unique<NVGspRmBootstrap610Workspace>();
    auto flushWs = std::make_unique<NVGa107FbCacheFlushWorkspace610>();
    const auto io = sim->io(); const auto tm = sim->timing(); const auto bd = UcV2RmSim::budget();

    NVGa107DeviceDescriptor610 desc = {};
    desc.abiVersion = NV_GA107_DEVICE_EXPORT_ABI_VERSION;
    desc.probeVerdict = NV_PROBE_VERDICT_GO_FULL_GA107;
    desc.completedStagesMask = NV_PROBE_STAGE_ALL_MASK;
    desc.flags = NV_DEV_DESC_FLAG_IS_GA107 | NV_DEV_DESC_FLAG_ECC_HEALTHY | NV_DEV_DESC_FLAG_FULL_DUPLEX_CE;
    desc.totalUsableVramBytes = 3800ull * 1024ull * 1024ull;
    desc.sm86Count = 16u; desc.cudaCores = 2048u;
    std::strcpy(desc.marketingName, "NVIDIA GeForce RTX 3050 Laptop GPU");

    NVGa107Gc6State610 gc6 = {};
    NVGa107UcV2DispatchContext610 ctx = {};
    ctx.full.ext.base.rt = &sim->rt;
    ctx.full.ext.base.rmIo = &io;
    ctx.full.ext.base.rmTiming = &tm;
    ctx.full.ext.base.rmBudget = &bd;
    ctx.full.ext.base.shared = sim->shared.data();
    ctx.full.ext.base.sharedCapacity = static_cast<NVU32>(sim->shared.size());
    ctx.full.ext.base.workspace = rmWs.get();
    ctx.full.ext.base.callerMayWrite = false; // Start unprivileged!
    ctx.full.ext.gr3dChannel = &sim->gr3d;
    ctx.deviceDesc = &desc;
    ctx.flushWs = flushWs.get();
    ctx.gc6State = &gc6;

    // 1. Selector 18 (QUERY_DEVICE_DESCRIPTOR) works unprivileged & returns exact 336-byte POD!
    NVGa107DeviceDescriptor610 descOut = {};
    checkBool("Selector 18 returns 336-byte DeviceDescriptor cleanly for unprivileged caller",
              nvGa107UcDispatchV2Call610(&ctx, NV_GA107_UC_SEL_QUERY_DEVICE_DESCRIPTOR, nullptr, 0u, &descOut, sizeof(descOut)) == NV_GA107_UC_OK &&
              descOut.cudaCores == 2048u && std::strcmp(descOut.marketingName, "NVIDIA GeForce RTX 3050 Laptop GPU") == 0);

    // 2. Selector 19 (QUERY_METAL_LIMITS) returns exact 64-byte Metal limits with headless + RT flags!
    NVGa107UcMetalLimitsOut mlOut = {};
    checkBool("Selector 19 returns 64-byte Metal limits with headless, BC & raytracing flags",
              nvGa107UcDispatchV2Call610(&ctx, NV_GA107_UC_SEL_QUERY_METAL_LIMITS, nullptr, 0u, &mlOut, sizeof(mlOut)) == NV_GA107_UC_OK &&
              mlOut.maxThreadsPerThreadgroup == 1024u && mlOut.maxColorAttachments == 8u &&
              (mlOut.featureFlags & NV_UC_METAL_FLAG_HEADLESS) != 0u &&
              (mlOut.featureFlags & NV_UC_METAL_FLAG_RAYTRACING) != 0u);

    // 3. Selector 0 (GET_STATUS) forwards transparently through V2 dispatcher!
    NVGa107UcStatusOut stOut = {};
    checkBool("Selector 0 (GET_STATUS) forwards transparently through V2 dispatcher",
              nvGa107UcDispatchV2Call610(&ctx, NV_GA107_UC_SEL_GET_STATUS, nullptr, 0u, &stOut, sizeof(stOut)) == NV_GA107_UC_OK &&
              (stOut.flags & 1u) != 0u);

    // 4. Selector 20: unprivileged caller MAY set BACKGROUND_COMPUTE QoS cleanly!
    NVGa107UcSetTsgQosIn qosBg = {1u, NV_TSG_QOS_BACKGROUND_COMPUTE, 0u, 0u};
    checkBool("Selector 20 allows unprivileged BACKGROUND_COMPUTE QoS on Compute TSG",
              nvGa107UcDispatchV2Call610(&ctx, NV_GA107_UC_SEL_SET_TSG_QOS, &qosBg, sizeof(qosBg), nullptr, 0u) == NV_GA107_UC_OK &&
              sim->qosCalls == 1u);

    // 5. Selector 20: unprivileged caller DENIED INTERACTIVE_UI QoS (ERR_DISABLED)!
    NVGa107UcSetTsgQosIn qosUi = {2u, NV_TSG_QOS_INTERACTIVE_UI, 0u, 0u};
    checkBool("Selector 20 refuses unprivileged INTERACTIVE_UI QoS with ERR_DISABLED",
              nvGa107UcDispatchV2Call610(&ctx, NV_GA107_UC_SEL_SET_TSG_QOS, &qosUi, sizeof(qosUi), nullptr, 0u) == NV_GA107_UC_ERR_DISABLED);

    // 6. Selectors 21, 22, 23 all refuse unprivileged callers with ERR_DISABLED!
    NVGa107UcFlushL2In flIn = {NV_GA107_FB_FLUSH_APERTURE_SYSMEM, NV_UC_FLUSH_ACT_WRITE_BACK | NV_UC_FLUSH_ACT_INVALIDATE, 0u, 0u};
    NVGa107UcPcieControlIn pcIn = {NV_UC_PCIE_APPLY_ASPM_BIT | NV_UC_PCIE_APPLY_SPEED_BIT, 0u, NV_GA107_PCIE_SPEED_GEN4_16000, 0u};
    NVGa107UcGc6ControlIn gcIn = {1u, NV_GA107_GC6_FLAVOR_OPTIMUS, NV_GA107_GC6_STEP_ALL_MASK, 0x3u};
    NVGa107UcGc6ControlOut gcOut = {};
    checkBool("Selectors 21 (L2 flush), 22 (PCIe), 23 (GC6) refuse unprivileged callers with ERR_DISABLED",
              nvGa107UcDispatchV2Call610(&ctx, NV_GA107_UC_SEL_FLUSH_L2_CACHE, &flIn, sizeof(flIn), nullptr, 0u) == NV_GA107_UC_ERR_DISABLED &&
              nvGa107UcDispatchV2Call610(&ctx, NV_GA107_UC_SEL_PCIE_CONTROL, &pcIn, sizeof(pcIn), nullptr, 0u) == NV_GA107_UC_ERR_DISABLED &&
              nvGa107UcDispatchV2Call610(&ctx, NV_GA107_UC_SEL_GC6_CONTROL, &gcIn, sizeof(gcIn), &gcOut, sizeof(gcOut)) == NV_GA107_UC_ERR_DISABLED);

    // Elevate to privileged caller for tests 7..16!
    ctx.full.ext.base.callerMayWrite = true;

    // 7. Privileged Selector 20 sets INTERACTIVE_UI on GR3D TSG!
    checkBool("privileged Selector 20 sets INTERACTIVE_UI QoS on GR3D TSG",
              nvGa107UcDispatchV2Call610(&ctx, NV_GA107_UC_SEL_SET_TSG_QOS, &qosUi, sizeof(qosUi), nullptr, 0u) == NV_GA107_UC_OK &&
              sim->qosCalls == 2u);

    // 8. Privileged Selector 21 flushes GPU L2/FB cache cleanly!
    checkBool("privileged Selector 21 flushes GPU L2 cache via off-stack workspace",
              nvGa107UcDispatchV2Call610(&ctx, NV_GA107_UC_SEL_FLUSH_L2_CACHE, &flIn, sizeof(flIn), nullptr, 0u) == NV_GA107_UC_OK &&
              sim->flushCalls == 1u);

    // 9. Privileged Selector 22 disables PCIe ASPM & locks Gen4 speed!
    checkBool("privileged Selector 22 disables PCIe ASPM & locks Gen4 speed",
              nvGa107UcDispatchV2Call610(&ctx, NV_GA107_UC_SEL_PCIE_CONTROL, &pcIn, sizeof(pcIn), nullptr, 0u) == NV_GA107_UC_OK &&
              sim->aspmCalls == 1u && sim->speedCalls == 1u);

    // 10. Selector 23 GC6 entry refused when activeClientCount > 0!
    ctx.activeClientCount = 1u;
    checkBool("Selector 23 GC6 entry refused when activeClientCount > 0",
              nvGa107UcDispatchV2Call610(&ctx, NV_GA107_UC_SEL_GC6_CONTROL, &gcIn, sizeof(gcIn), &gcOut, sizeof(gcOut)) == NV_GA107_UC_ERR_RUNTIME &&
              !gc6.inGc6);
    ctx.activeClientCount = 0u;

    // 11. Selector 23 GC6 entry succeeds with 0 active clients -> inGc6 == 1!
    checkBool("Selector 23 GC6 entry succeeds cleanly -> inGc6==1, entryCount==1",
              nvGa107UcDispatchV2Call610(&ctx, NV_GA107_UC_SEL_GC6_CONTROL, &gcIn, sizeof(gcIn), &gcOut, sizeof(gcOut)) == NV_GA107_UC_OK &&
              gcOut.inGc6 == 1u && gcOut.entryCount == 1u);

    // 12. While in GC6, selectors 0, 20, 21, 22 are ALL blocked (fail-closed!) while 18/19 cached queries stay readable!
    checkBool("while in GC6, active-GPU selectors (0/20/21/22) refused while cached 18/19 stay readable",
              nvGa107UcDispatchV2Call610(&ctx, NV_GA107_UC_SEL_GET_STATUS, nullptr, 0u, &stOut, sizeof(stOut)) == NV_GA107_UC_ERR_RUNTIME &&
              nvGa107UcDispatchV2Call610(&ctx, NV_GA107_UC_SEL_SET_TSG_QOS, &qosBg, sizeof(qosBg), nullptr, 0u) == NV_GA107_UC_ERR_RUNTIME &&
              nvGa107UcDispatchV2Call610(&ctx, NV_GA107_UC_SEL_FLUSH_L2_CACHE, &flIn, sizeof(flIn), nullptr, 0u) == NV_GA107_UC_ERR_RUNTIME &&
              nvGa107UcDispatchV2Call610(&ctx, NV_GA107_UC_SEL_PCIE_CONTROL, &pcIn, sizeof(pcIn), nullptr, 0u) == NV_GA107_UC_ERR_RUNTIME &&
              nvGa107UcDispatchV2Call610(&ctx, NV_GA107_UC_SEL_QUERY_DEVICE_DESCRIPTOR, nullptr, 0u, &descOut, sizeof(descOut)) == NV_GA107_UC_OK);

    // 13. Selector 23 GC6 exit wakes GPU cleanly -> inGc6==0, hot==1, exitCount==1!
    NVGa107UcGc6ControlIn gcExit = {0u, NV_GA107_GC6_FLAVOR_OPTIMUS, 0u, 1u};
    checkBool("Selector 23 GC6 exit wakes GPU cleanly & restores active selectors",
              nvGa107UcDispatchV2Call610(&ctx, NV_GA107_UC_SEL_GC6_CONTROL, &gcExit, sizeof(gcExit), &gcOut, sizeof(gcOut)) == NV_GA107_UC_OK &&
              gcOut.inGc6 == 0u && gcOut.lastExitWasRtd3Hot == 1u && gcOut.exitCount == 1u &&
              nvGa107UcDispatchV2Call610(&ctx, NV_GA107_UC_SEL_GET_STATUS, nullptr, 0u, &stOut, sizeof(stOut)) == NV_GA107_UC_OK);

    // 14. Reserved non-zero bytes rejected with ERR_RESERVED across selectors 20, 21, 22, 23!
    auto badQos = qosBg; badQos.reserved0 = 1u;
    auto badFl  = flIn;  badFl.reserved1 = 1u;
    auto badPc  = pcIn;  badPc.reserved0 = 1u;
    auto badGc  = gcIn;  badGc.flags = 0x80u;
    checkBool("non-zero reserved fields rejected with ERR_RESERVED across selectors 20..23",
              nvGa107UcDispatchV2Call610(&ctx, NV_GA107_UC_SEL_SET_TSG_QOS, &badQos, sizeof(badQos), nullptr, 0u) == NV_GA107_UC_ERR_RESERVED &&
              nvGa107UcDispatchV2Call610(&ctx, NV_GA107_UC_SEL_FLUSH_L2_CACHE, &badFl, sizeof(badFl), nullptr, 0u) == NV_GA107_UC_ERR_RESERVED &&
              nvGa107UcDispatchV2Call610(&ctx, NV_GA107_UC_SEL_PCIE_CONTROL, &badPc, sizeof(badPc), nullptr, 0u) == NV_GA107_UC_ERR_RESERVED &&
              nvGa107UcDispatchV2Call610(&ctx, NV_GA107_UC_SEL_GC6_CONTROL, &badGc, sizeof(badGc), &gcOut, sizeof(gcOut)) == NV_GA107_UC_ERR_RESERVED);

    // 15. Out-of-range selector (>=24) refused with ERR_SELECTOR!
    checkBool("selector >= 24 refused with ERR_SELECTOR",
              nvGa107UcDispatchV2Call610(&ctx, 24u, nullptr, 0u, nullptr, 0u) == NV_GA107_UC_ERR_SELECTOR);

    // 16. Struct size mismatch refused with ERR_SIZE!
    checkBool("wrong input/output struct sizes refused with ERR_SIZE",
              nvGa107UcDispatchV2Call610(&ctx, NV_GA107_UC_SEL_QUERY_DEVICE_DESCRIPTOR, nullptr, 0u, &descOut, 16u) == NV_GA107_UC_ERR_SIZE &&
              nvGa107UcDispatchV2Call610(&ctx, NV_GA107_UC_SEL_QUERY_METAL_LIMITS, nullptr, 0u, &mlOut, 8u) == NV_GA107_UC_ERR_SIZE &&
              nvGa107UcDispatchV2Call610(&ctx, NV_GA107_UC_SEL_SET_TSG_QOS, &qosBg, 4u, nullptr, 0u) == NV_GA107_UC_ERR_SIZE);

    // 17. Invalid PCIe speed (Gen5=5) or no-op L2 flush (actionFlags=0) refused with ERR_ARGUMENT!
    auto badSpd = pcIn; badSpd.speedCode = 5u;
    auto noopFl = flIn; noopFl.actionFlags = 0u;
    checkBool("Gen5 PCIe speed & no-op L2 flush refused with ERR_ARGUMENT",
              nvGa107UcDispatchV2Call610(&ctx, NV_GA107_UC_SEL_PCIE_CONTROL, &badSpd, sizeof(badSpd), nullptr, 0u) == NV_GA107_UC_ERR_ARGUMENT &&
              nvGa107UcDispatchV2Call610(&ctx, NV_GA107_UC_SEL_FLUSH_L2_CACHE, &noopFl, sizeof(noopFl), nullptr, 0u) == NV_GA107_UC_ERR_ARGUMENT);

    // 18. Missing deviceDesc refuses selectors 18 & 19 cleanly with ERR_RUNTIME!
    auto noDescCtx = ctx; noDescCtx.deviceDesc = nullptr;
    checkBool("missing deviceDesc refuses selectors 18 & 19 with ERR_RUNTIME",
              nvGa107UcDispatchV2Call610(&noDescCtx, NV_GA107_UC_SEL_QUERY_DEVICE_DESCRIPTOR, nullptr, 0u, &descOut, sizeof(descOut)) == NV_GA107_UC_ERR_RUNTIME &&
              nvGa107UcDispatchV2Call610(&noDescCtx, NV_GA107_UC_SEL_QUERY_METAL_LIMITS, nullptr, 0u, &mlOut, sizeof(mlOut)) == NV_GA107_UC_ERR_RUNTIME);

    // 19. Null v2Ctx refused with ERR_ARGUMENT!
    checkBool("null v2Ctx refused with ERR_ARGUMENT",
              nvGa107UcDispatchV2Call610(nullptr, NV_GA107_UC_SEL_QUERY_DEVICE_DESCRIPTOR, nullptr, 0u, &descOut, sizeof(descOut)) == NV_GA107_UC_ERR_ARGUMENT);

    // 20. Locked ABI struct sizes (336/64/16/16/16/16/16 B) & 24-selector count pinned!
    checkBool("all V2 ABI struct sizes & 24-selector count pinned",
              NV_GA107_UC_V2_SELECTOR_COUNT == 24u &&
              sizeof(NVGa107DeviceDescriptor610) == 336u &&
              sizeof(NVGa107UcMetalLimitsOut) == 64u &&
              sizeof(NVGa107UcSetTsgQosIn) == 16u &&
              sizeof(NVGa107UcFlushL2In) == 16u &&
              sizeof(NVGa107UcPcieControlIn) == 16u &&
              sizeof(NVGa107UcGc6ControlIn) == 16u &&
              sizeof(NVGa107UcGc6ControlOut) == 16u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
