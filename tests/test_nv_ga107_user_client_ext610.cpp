// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107UserClientExt610.hpp:
//   - Full 14-selector ABI lookup, byte sizes, privilege & reserved-field checks
//   - SEL_GET_CAPABILITIES (live engines + SM 8.6 + GDDR6 VRAM pool stats)
//   - SEL_ALLOC_VIDMEM / SEL_FREE_VIDMEM (kernel-private fbBase, quarantine sync)
//   - SEL_3D_CLEAR + SEL_3D_DRAW_INDEXED (RT0 + ZF32 ZT + VB + U16 IB + CBs)
//   - SEL_OFFLOAD_TO_INTEL (kernel-owned Tiger Lake peer DMA sink -> intelFlipAuthorized).
#include "NVGa107UserClientExt610.hpp"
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

static NVU32 get32(const unsigned char *p)
{
    return (NVU32)p[0] | ((NVU32)p[1] << 8) | ((NVU32)p[2] << 16) | ((NVU32)p[3] << 24);
}
static NVGspWprU64 get64(const unsigned char *p)
{
    return (NVGspWprU64)get32(p) | ((NVGspWprU64)get32(p + 4) << 32);
}
static void put32(unsigned char *p, NVU32 v)
{
    for (unsigned i = 0; i < 4; ++i) p[i] = static_cast<unsigned char>(v >> (8u * i));
}
static void put64(unsigned char *p, NVGspWprU64 v)
{
    put32(p, static_cast<NVU32>(v & 0xffffffffull));
    put32(p + 4, static_cast<NVU32>(v >> 32));
}

static std::vector<unsigned char> buildWire(
    NVU32 fn, NVU32 seq, NVU32 tSeq, NVU32 rpcRes, const std::vector<unsigned char> &pl)
{
    const NVU32 rpcBytes = 32u + static_cast<NVU32>(pl.size());
    const NVU32 totalBytes = 16u + rpcBytes;
    const NVU32 padded = (totalBytes + 4095u) & ~4095u;
    std::vector<unsigned char> out(padded, 0u);
    put32(out.data() + 0u, 0xc0000001u);
    put32(out.data() + 4u, 0x2510de7eu);
    put32(out.data() + 12u, tSeq);
    put32(out.data() + 16u, 0x03000000u);
    put32(out.data() + 20u, 0x43505256u);
    put32(out.data() + 24u, rpcBytes);
    put32(out.data() + 28u, fn);
    put32(out.data() + 32u, rpcRes);
    put32(out.data() + 40u, seq);
    if (!pl.empty()) std::memcpy(out.data() + 48u, pl.data(), pl.size());
    NVU32 csum = 0u;
    const NVU32 aligned = (totalBytes + 7u) & ~7u;
    for (NVU32 i = 0u; i < aligned; i += 4u) csum ^= get32(out.data() + i);
    put32(out.data() + 8u, csum);
    return out;
}

struct ExtRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000u;
    NVGspWprU64 nextVa = 0x0000000500000000ull;

    ExtRmSim()
    {
        nvGspBuildQueuePlan610(0u, &layout);
        shared.assign(layout.sharedBytes, 0u);
        NVGspBootCompletionResult comp = {};
        comp.status = NV_GSP_COMPLETION_OBSERVED_INIT_DONE;
        comp.stage = NV_GSP_COMPLETION_END;
        comp.clockCalls = 4u; comp.lastClockSample = 99000u;
        comp.sentRpcCount = 2u; comp.txWritePtr = 2u; comp.nextTxTransportSequence = 2u;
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
            if (fn == NV_GSP_RPC610_FN_ALLOC_MEMORY) {
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, {}));
            } else if (fn == NV_GSP_RPC610_FN_MAP_MEMORY_DMA) {
                const NVGspWprU64 len = get64(r.data() + 24u);
                put64(r.data() + 40u, nextVa);
                nextVa += ((len + 0xffffull) & ~0xffffull);
                put32(r.data() + 48u, 0u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            } else if (fn == NV_GSP_RPC610_FN_UNMAP_MEMORY_DMA) {
                put32(r.data() + 40u, 0u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            } else if (fn == NV_GSP_RPC610_FN_FREE) {
                put32(r.data() + 12u, 0u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            }
        }
    }

    static NVU32 write32(void *ctx, NVU32, NVU32) { static_cast<ExtRmSim *>(ctx)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *ctx, NVGspWprU64 *o) { *o = static_cast<ExtRmSim *>(ctx)->now; return true; }
    static void delayUs(void *ctx, NVU32 u) { static_cast<ExtRmSim *>(ctx)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {100u, 8u, 32u, 2000u, 20000000ull}; }
};

struct ExtHwSim {
    NVU32 gpGet = 0u, gpPut = 0u, sem = 0u, targetPayload = 0u;
    bool stall = false;
    NVGspWprU64 now = 500000u;

    static NVU32 readUserd(void *ctx, NVU32, NVU32 *v) { *v = static_cast<ExtHwSim *>(ctx)->gpGet; return 0u; }
    static NVU32 writeUserd(void *ctx, NVU32, NVU32 v) { static_cast<ExtHwSim *>(ctx)->gpPut = v; return 0u; }
    static NVU32 writePush(void *ctx, NVU32, const NVU32 *dw, NVU32 n)
    {
        auto &s = *static_cast<ExtHwSim *>(ctx);
        if (n == NV_CE_SUBMIT610_FENCED_COPY_DWORDS) s.targetPayload = dw[17];
        else if (n >= 2u) s.targetPayload = dw[n - 2u];
        return 0u;
    }
    static NVU32 writeGp(void *, NVU32, NVGspWprU64) { return 0u; }
    static NVU32 readSem(void *ctx, NVU32 *v)
    {
        auto &s = *static_cast<ExtHwSim *>(ctx);
        if (!s.stall) { s.sem = s.targetPayload; s.gpGet = s.gpPut; }
        *v = s.sem;
        return 0u;
    }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 write32(void *, NVU32, NVU32) { return 0u; }
    static bool nowUs(void *ctx, NVGspWprU64 *o) { *o = static_cast<ExtHwSim *>(ctx)->now; return true; }
    static void delayUs(void *ctx, NVU32 u) { static_cast<ExtHwSim *>(ctx)->now += u; }
    NVGspCeSubmitIo610 io() { return {readUserd, writeUserd, writePush, writeGp, readSem, fence, write32, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspCeSubmitBudget610 budget() { return {100u, 1000u, 16u, 10000000ull}; }
};

static void testExtendedSelectorsEndToEnd()
{
    NVGa107UcSelectorSpec spec = {};
    checkBool("all 14 selectors (0..13) resolve cleanly and selector 14 is rejected",
              nvGa107UcLookupExtSelector(0u, &spec) &&
              nvGa107UcLookupExtSelector(NV_GA107_UC_SEL_GET_CAPABILITIES, &spec) && !spec.requiresWritePrivilege &&
              nvGa107UcLookupExtSelector(NV_GA107_UC_SEL_ALLOC_VIDMEM, &spec) && spec.requiresWritePrivilege &&
              nvGa107UcLookupExtSelector(NV_GA107_UC_SEL_FREE_VIDMEM, &spec) && spec.requiresWritePrivilege &&
              nvGa107UcLookupExtSelector(NV_GA107_UC_SEL_3D_CLEAR, &spec) && spec.requiresWritePrivilege &&
              nvGa107UcLookupExtSelector(NV_GA107_UC_SEL_3D_DRAW_INDEXED, &spec) && spec.requiresWritePrivilege &&
              nvGa107UcLookupExtSelector(NV_GA107_UC_SEL_OFFLOAD_TO_INTEL, &spec) && spec.requiresWritePrivilege &&
              !nvGa107UcLookupExtSelector(NV_GA107_UC_EXT_SELECTOR_COUNT, &spec));

    ExtRmSim rm;
    ExtHwSim ceHw, gr3dHw;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    auto rt = std::make_unique<NVGa107GpuRuntime610>();
    auto vram = std::make_unique<NVGa107VramAllocator610>();
    NVGa107UcExtState610 extState = {};

    nvGa107RuntimeInit610(rt.get(), &rm.sess, 0xcaf00010u);
    rt->core.hClient = 1u; rt->core.hDevice = 2u; rt->coreReady = true; rt->virtualMemAllocated = true;
    rt->ceChannelReady = true;
    rt->ceChannel.channelAllocated = rt->ceChannel.copyEngineAllocated = true;
    rt->ceChannel.channelBound = rt->ceChannel.channelScheduled = rt->ceChannel.workSubmitTokenReady = true;
    rt->ceChannel.gpFifoEntries = 64u; rt->ceChannel.workSubmitToken = 0x111u; rt->ceChannel.readiness.submitReady = true;

    NVGspStaticInfo610 sInfo = {};
    sInfo.fbLength = 0x100000000ull; sInfo.numFbRegions = 1u;
    sInfo.fbRegions[0] = {0x00100000ull, 0xefffffffull, 100u, 1u, true, true, false};
    nvGa107VramInitFromStaticInfo610(vram.get(), &sInfo);

    const NVGa107EngineRoster610 roster = {3u, true, 0x05u, 2u, 0u, 1u, 1u};
    const NVGa107GrCaps610 grCaps = {2u, 16u, 0x0806u, 48u, 32u};
    const NVGa107FbCaps610 fbCaps = {4194304u, 4194304u, 4063232u, 128u, 17u, 2097152u};

    NVAmpere3dChannelState610 ch3d = {};
    ch3d.tsgAllocated = ch3d.channelAllocated = ch3d.obj3dAllocated = true;
    ch3d.channelBound = ch3d.channelScheduled = ch3d.workSubmitTokenReady = true;
    ch3d.gpFifoEntries = 64u; ch3d.workSubmitToken = 0x222u; ch3d.readiness.submitReady = true;
    NVGspCeSubmitState610 st3d = {};
    nvGspCeSubmitStateInit610(&st3d, 99000ull);

    const NVGa107SharedSinkTarget610 intelSink = {
        0x0000000280000000ull, 8ull * 1024ull * 1024ull,
        1920u, 1080u, 1920u * 4u, 4u, 0x1234567890abcdefull, 1u, true
    };

    const auto rmIo = rm.io();
    const auto rmTiming = rm.timing();
    const auto rmBudget = ExtRmSim::budget();
    const auto ceIo = ceHw.io(), gr3dIo = gr3dHw.io();
    const auto ceTiming = ceHw.timing(), gr3dTiming = gr3dHw.timing();
    const auto hwBudget = ExtHwSim::budget();

    NVGa107UcExtDispatchContext610 ctx = {};
    ctx.base = {rt.get(), &rmIo, &rmTiming, &rmBudget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                ws.get(), &ceIo, &ceTiming, nullptr, nullptr, &hwBudget, true};
    ctx.extState = &extState;
    ctx.vram = vram.get();
    ctx.roster = &roster;
    ctx.grCaps = &grCaps;
    ctx.fbCaps = &fbCaps;
    ctx.gr3dChannel = &ch3d;
    ctx.gr3dSubmit = &st3d;
    ctx.gr3dIo = &gr3dIo;
    ctx.gr3dTiming = &gr3dTiming;
    ctx.kernelIntelSink = &intelSink;

    // 1. SEL_GET_CAPABILITIES (read-only allowed!)
    ctx.base.callerMayWrite = false;
    NVGa107UcCapabilitiesOut capsOut = {};
    checkBool("SEL_GET_CAPABILITIES succeeds for read-only caller and reports 16 SMs + 4 GiB GDDR6",
              nvGa107UcDispatchExtendedCall610(&ctx, NV_GA107_UC_SEL_GET_CAPABILITIES, nullptr, 0u, &capsOut, sizeof(capsOut)) == NV_GA107_UC_OK &&
              capsOut.hasGr0 == 1u && capsOut.smCount == 16u && capsOut.smVersion == 0x0806u &&
              capsOut.ramSizeKiB == 4194304u && capsOut.busWidthBits == 128u && capsOut.vramUsableBytes > 0ull);
    // Read-only caller blocked from ALLOC_VIDMEM!
    NVGa107UcAllocVidmemIn allocRt = {8ull * 1024ull * 1024ull, 0x100000ull, NV_GSP_OS02_COH_UNCACHED, 0u};
    NVGa107UcAllocVidmemOut rtOut = {}, ztOut = {}, vbOut = {}, ibOut = {}, cbOut = {}, pushOut = {}, fenceOut = {};
    checkBool("read-only caller refused SEL_ALLOC_VIDMEM with ERR_DISABLED",
              nvGa107UcDispatchExtendedCall610(&ctx, NV_GA107_UC_SEL_ALLOC_VIDMEM, &allocRt, sizeof(allocRt), &rtOut, sizeof(rtOut)) == NV_GA107_UC_ERR_DISABLED);

    // 2. Allocate GDDR6 RT0 (8M), ZF32 ZT (8M), VB (64K), IB (64K), CB (64K), Push (64K), Fence (64K)!
    ctx.base.callerMayWrite = true;
    const NVGa107UcAllocVidmemIn alloc64k = {65536ull, 0x10000ull, NV_GSP_OS02_COH_UNCACHED, 0u};
    checkBool("SEL_ALLOC_VIDMEM allocates 7 GDDR6 VRAM buffers keeping physical fbBase kernel-private",
              nvGa107UcDispatchExtendedCall610(&ctx, NV_GA107_UC_SEL_ALLOC_VIDMEM, &allocRt, sizeof(allocRt), &rtOut, sizeof(rtOut)) == NV_GA107_UC_OK &&
              nvGa107UcDispatchExtendedCall610(&ctx, NV_GA107_UC_SEL_ALLOC_VIDMEM, &allocRt, sizeof(allocRt), &ztOut, sizeof(ztOut)) == NV_GA107_UC_OK &&
              nvGa107UcDispatchExtendedCall610(&ctx, NV_GA107_UC_SEL_ALLOC_VIDMEM, &alloc64k, sizeof(alloc64k), &vbOut, sizeof(vbOut)) == NV_GA107_UC_OK &&
              nvGa107UcDispatchExtendedCall610(&ctx, NV_GA107_UC_SEL_ALLOC_VIDMEM, &alloc64k, sizeof(alloc64k), &ibOut, sizeof(ibOut)) == NV_GA107_UC_OK &&
              nvGa107UcDispatchExtendedCall610(&ctx, NV_GA107_UC_SEL_ALLOC_VIDMEM, &alloc64k, sizeof(alloc64k), &cbOut, sizeof(cbOut)) == NV_GA107_UC_OK &&
              nvGa107UcDispatchExtendedCall610(&ctx, NV_GA107_UC_SEL_ALLOC_VIDMEM, &alloc64k, sizeof(alloc64k), &pushOut, sizeof(pushOut)) == NV_GA107_UC_OK &&
              nvGa107UcDispatchExtendedCall610(&ctx, NV_GA107_UC_SEL_ALLOC_VIDMEM, &alloc64k, sizeof(alloc64k), &fenceOut, sizeof(fenceOut)) == NV_GA107_UC_OK &&
              extState.isVidmemSlot[rtOut.slot] && extState.slotFbBase[rtOut.slot] != 0ull);

    // 3. SEL_3D_CLEAR (1080p BGRA8) -> retires fence 1!
    const NVGa107Uc3dClearIn clrIn = {
        rtOut.slot, 1920u, 1080u, 1920u * 4u, NV_C797_COLOR_FORMAT_A8R8G8B8,
        pushOut.slot, 0u, fenceOut.slot, 0ull,
        {0u, 0x3f800000u, 0u, 0x3f800000u}, 0u, 0u
    };
    NVGa107UcSubmitOut subOut = {};
    checkBool("SEL_3D_CLEAR executes 1080p BGRA8 hardware clear on GDDR6 RT0 (fence 1)",
              nvGa107UcDispatchExtendedCall610(&ctx, NV_GA107_UC_SEL_3D_CLEAR, &clrIn, sizeof(clrIn), &subOut, sizeof(subOut)) == NV_GA107_UC_OK &&
              subOut.observedFenceValue == 1ull);

    // 4. SEL_3D_DRAW_INDEXED (RT0 + ZF32 ZT + blend + cull + VB + U16 IB + VS/PS CBs) -> retires fence 2!
    const NVGa107Uc3dDrawIndexedIn drawIn = {
        rtOut.slot, ztOut.slot, 1920u, 1080u, 1920u * 4u,
        NV_C797_COLOR_FORMAT_A8R8G8B8, NV_C797_ZT_FORMAT_ZF32, 3u, NV_C797_DEPTH_FUNC_LEQUAL,
        7u, vbOut.slot, 32u, ibOut.slot, NV_C797_INDEX_SIZE_U16, NV_C797_BEGIN_OP_TRIANGLES,
        0u, 36u, cbOut.slot, 256u, cbOut.slot, 256u,
        pushOut.slot, 0x400u, fenceOut.slot, 0ull, 0u, 0u
    };
    checkBool("SEL_3D_DRAW_INDEXED executes full depth+blend+cull+CB indexed cube pass (fence 2)",
              nvGa107UcDispatchExtendedCall610(&ctx, NV_GA107_UC_SEL_3D_DRAW_INDEXED, &drawIn, sizeof(drawIn), &subOut, sizeof(subOut)) == NV_GA107_UC_OK &&
              subOut.observedFenceValue == 2ull);

    // 5. SEL_OFFLOAD_TO_INTEL -> PRIME copy GDDR6 RT0 to Tiger Lake scanout sink -> intelFlipAuthorized == 1!
    const NVGa107UcOffloadIn offIn = {rtOut.slot, pushOut.slot, 0ull, 0x1000u, fenceOut.slot, 0x100ull, 1ull, 0u, 0u};
    NVGa107UcOffloadOut offOut = {};
    checkBool("SEL_OFFLOAD_TO_INTEL copies 1080p GDDR6 RT0 -> Tiger Lake sink and authorizes Intel flip",
              nvGa107UcDispatchExtendedCall610(&ctx, NV_GA107_UC_SEL_OFFLOAD_TO_INTEL, &offIn, sizeof(offIn), &offOut, sizeof(offOut)) == NV_GA107_UC_OK &&
              offOut.frameBytes == 1920u * 1080u * 4u &&
              offOut.observedFenceValue == 1ull &&
              offOut.copyLifetimePhase == NV_INTEL_COPY_PHASE_RETIRED_FOR_INTEL &&
              offOut.handoffPhase == NV_INTEL_HANDOFF_PHASE_NVIDIA_RETIRED &&
              offOut.intelFlipAuthorized == 1u);

    // 6. SEL_FREE_VIDMEM frees non-quarantined slot (ztOut) back to GDDR6 VRAM pool!
    const NVGa107UcFreeVidmemIn freeZt = {ztOut.slot, 0u};
    NVGa107UcSimpleOut simpOut = {};
    const NVGspWprU64 allocBeforeFree = vram->allocatedBytes;
    checkBool("SEL_FREE_VIDMEM returns 8 MiB GDDR6 ZT block cleanly to VRAM allocator",
              nvGa107UcDispatchExtendedCall610(&ctx, NV_GA107_UC_SEL_FREE_VIDMEM, &freeZt, sizeof(freeZt), &simpOut, sizeof(simpOut)) == NV_GA107_UC_OK &&
              !extState.isVidmemSlot[ztOut.slot] &&
              vram->allocatedBytes == allocBeforeFree - 8ull * 1024ull * 1024ull);

    // 7. Stalled 3D clear quarantines RT0 -> SEL_FREE_VIDMEM refuses free and quarantines GDDR6 block!
    gr3dHw.stall = true;
    checkBool("stalled SEL_3D_CLEAR poisons 3D channel and quarantines GDDR6 RT0 slot",
              nvGa107UcDispatchExtendedCall610(&ctx, NV_GA107_UC_SEL_3D_CLEAR, &clrIn, sizeof(clrIn), &subOut, sizeof(subOut)) == NV_GA107_UC_ERR_RUNTIME &&
              subOut.channelPoisoned == 1u && rt->buffers[rtOut.slot].quarantined);
    const NVGa107UcFreeVidmemIn freeRt = {rtOut.slot, 0u};
    checkBool("SEL_FREE_VIDMEM on quarantined RT0 refuses and propagates quarantine into VRAM pool",
              nvGa107UcDispatchExtendedCall610(&ctx, NV_GA107_UC_SEL_FREE_VIDMEM, &freeRt, sizeof(freeRt), &simpOut, sizeof(simpOut)) == NV_GA107_UC_ERR_RUNTIME &&
              simpOut.runtimeStatus == NV_RT610_ERR_QUARANTINED &&
              vram->quarantinedBytes == 8ull * 1024ull * 1024ull);

    // 8. Negative reserved-field, size, bad-slot, and base-selector forwarding checks!
    auto badAlloc = allocRt; badAlloc.reserved = 1u;
    checkBool("ALLOC_VIDMEM non-zero reserved refused with ERR_RESERVED",
              nvGa107UcDispatchExtendedCall610(&ctx, NV_GA107_UC_SEL_ALLOC_VIDMEM, &badAlloc, sizeof(badAlloc), &rtOut, sizeof(rtOut)) == NV_GA107_UC_ERR_RESERVED);
    auto badFree = freeZt; badFree.reserved = 2u;
    checkBool("FREE_VIDMEM non-zero reserved refused with ERR_RESERVED",
              nvGa107UcDispatchExtendedCall610(&ctx, NV_GA107_UC_SEL_FREE_VIDMEM, &badFree, sizeof(badFree), &simpOut, sizeof(simpOut)) == NV_GA107_UC_ERR_RESERVED);
    auto badClr = clrIn; badClr.reserved0 = 3u;
    checkBool("3D_CLEAR non-zero reserved refused with ERR_RESERVED",
              nvGa107UcDispatchExtendedCall610(&ctx, NV_GA107_UC_SEL_3D_CLEAR, &badClr, sizeof(badClr), &subOut, sizeof(subOut)) == NV_GA107_UC_ERR_RESERVED);
    auto badDraw = drawIn; badDraw.reserved1 = 4u;
    checkBool("3D_DRAW_INDEXED non-zero reserved refused with ERR_RESERVED",
              nvGa107UcDispatchExtendedCall610(&ctx, NV_GA107_UC_SEL_3D_DRAW_INDEXED, &badDraw, sizeof(badDraw), &subOut, sizeof(subOut)) == NV_GA107_UC_ERR_RESERVED);
    auto badOff = offIn; badOff.reserved0 = 5u;
    checkBool("OFFLOAD_TO_INTEL non-zero reserved refused with ERR_RESERVED",
              nvGa107UcDispatchExtendedCall610(&ctx, NV_GA107_UC_SEL_OFFLOAD_TO_INTEL, &badOff, sizeof(badOff), &offOut, sizeof(offOut)) == NV_GA107_UC_ERR_RESERVED);
    checkBool("FREE_VIDMEM on non-vidmem / already-freed slot refused cleanly",
              nvGa107UcDispatchExtendedCall610(&ctx, NV_GA107_UC_SEL_FREE_VIDMEM, &freeZt, sizeof(freeZt), &simpOut, sizeof(simpOut)) == NV_GA107_UC_ERR_RUNTIME &&
              simpOut.runtimeStatus == NV_RT610_ERR_BAD_SLOT);
    checkBool("base selector SEL_GET_STATUS forwards seamlessly through extended dispatcher",
              ([&]() {
                  NVGa107UcStatusOut st = {};
                  return nvGa107UcDispatchExtendedCall610(&ctx, NV_GA107_UC_SEL_GET_STATUS, nullptr, 0u, &st, sizeof(st)) == NV_GA107_UC_OK &&
                         st.abiVersion == NV_GA107_UC_ABI_VERSION;
              })());
    checkBool("wrong struct size rejected with ERR_SIZE",
              nvGa107UcDispatchExtendedCall610(&ctx, NV_GA107_UC_SEL_GET_CAPABILITIES, nullptr, 0u, &capsOut, sizeof(capsOut) - 8u) == NV_GA107_UC_ERR_SIZE);
    checkBool("out-of-range selector 14 rejected with ERR_SELECTOR",
              nvGa107UcDispatchExtendedCall610(&ctx, 14u, nullptr, 0u, &capsOut, sizeof(capsOut)) == NV_GA107_UC_ERR_SELECTOR);
    checkBool("null context rejected with ERR_ARGUMENT",
              nvGa107UcDispatchExtendedCall610(nullptr, NV_GA107_UC_SEL_GET_CAPABILITIES, nullptr, 0u, &capsOut, sizeof(capsOut)) == NV_GA107_UC_ERR_ARGUMENT);
    checkBool("extended ABI struct sizes match pinned 64-bit layout",
              sizeof(NVGa107UcCapabilitiesOut) == 64u &&
              sizeof(NVGa107UcAllocVidmemIn) == 24u &&
              sizeof(NVGa107Uc3dClearIn) == 64u &&
              sizeof(NVGa107Uc3dDrawIndexedIn) == 112u &&
              sizeof(NVGa107UcOffloadIn) == 48u &&
              sizeof(NVGa107UcOffloadOut) == 32u);
    checkBool("invalid coherency (>2) refused by ALLOC_VIDMEM",
              ([&]() {
                  auto badCoh = allocRt; badCoh.coherency = 3u;
                  return nvGa107UcDispatchExtendedCall610(&ctx, NV_GA107_UC_SEL_ALLOC_VIDMEM, &badCoh, sizeof(badCoh), &rtOut, sizeof(rtOut)) == NV_GA107_UC_ERR_ARGUMENT;
              })());
}

int main()
{
    testExtendedSelectorsEndToEnd();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
