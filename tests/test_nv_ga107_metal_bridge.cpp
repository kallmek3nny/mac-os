// SPDX-License-Identifier: MIT
// End-to-end verification of tools/nv3050-metal-bridge.hpp (NV3050MetalDevice +
// NV3050RenderPassEncoder) driving NVGa107Client -> NVGa107UserClientFull610 ->
// clc597tex TIC/TSC descriptor pools -> Ampere 0xC797 textured render pass ->
// Tiger Lake PRIME present -> GPU hang recovery -> clean GDDR6 teardown!
#include "../tools/nv3050-metal-bridge.hpp"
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
    p[0] = static_cast<unsigned char>(v & 0xffu);
    p[1] = static_cast<unsigned char>((v >> 8) & 0xffu);
    p[2] = static_cast<unsigned char>((v >> 16) & 0xffu);
    p[3] = static_cast<unsigned char>((v >> 24) & 0xffu);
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

struct MetalRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session initSess = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull, nextVa = 0x0010000000ull;
    NVU32 pstateMask = 0x0100u;

    MetalRmSim()
    {
        nvGspBuildQueuePlan610(0u, &layout);
        shared.assign(layout.sharedBytes, 0u);
        NVGspBootCompletionResult comp = {};
        comp.status = NV_GSP_COMPLETION_OBSERVED_INIT_DONE;
        comp.stage = NV_GSP_COMPLETION_END;
        comp.clockCalls = 4u; comp.lastClockSample = 99000u; comp.sentRpcCount = 2u;
        comp.txWritePtr = 2u; comp.nextTxTransportSequence = 2u;
        comp.rxMessageCount = (layout.statusQueueBytes - 4096u) / 4096u;
        comp.rxHeaderOffset = 32u; comp.rxEntryOffset = 4096u;
        comp.rxReadPtr = 1u; comp.nextRxTransportSequence = 1u;
        comp.statusLinked = comp.initDoneObserved = comp.initDoneSuccessful = comp.initDoneConsumed = true;
        nvGspRpc610InitFromCompletion(&layout, &comp, &initSess);
        put32(shared.data() + layout.commandQueueOffset + 16u, initSess.txWritePtr);
        put32(shared.data() + layout.commandQueueOffset + NV_GSP_MSGQ_RX_HEADER_OFFSET, initSess.rxReadPtr);
        put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
        put32(shared.data() + layout.statusQueueOffset + initSess.rxHeaderOffset, gspTxReadPtr);
    }

    void enqueueRx(const std::vector<unsigned char> &raw)
    {
        const NVU32 elems = static_cast<NVU32>(raw.size()) / 4096u;
        for (NVU32 e = 0u; e < elems; ++e) {
            const NVU32 slot = (rxProducer + e) % initSess.rxMessageCount;
            std::memcpy(shared.data() + layout.statusQueueOffset + initSess.rxEntryOffset + slot * 4096u,
                        raw.data() + e * 4096u, 4096u);
        }
        rxProducer = (rxProducer + elems) % initSess.rxMessageCount;
        put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
    }

    void processTx()
    {
        const NVU32 hostWp = get32(shared.data() + layout.commandQueueOffset + 16u);
        while (gspTxReadPtr != hostWp) {
            const NVU32 firstOff = layout.commandQueueOffset + initSess.txEntryOffset + gspTxReadPtr * 4096u;
            const NVU32 rpcBytes = get32(shared.data() + firstOff + 24u);
            const NVU32 elems = (16u + rpcBytes + 4095u) / 4096u;
            std::vector<unsigned char> linear(elems * 4096u, 0u);
            for (NVU32 e = 0u; e < elems; ++e) {
                const NVU32 slot = (gspTxReadPtr + e) % initSess.txMessageCount;
                std::memcpy(linear.data() + e * 4096u,
                            shared.data() + layout.commandQueueOffset + initSess.txEntryOffset + slot * 4096u, 4096u);
            }
            gspTxReadPtr = (gspTxReadPtr + elems) % initSess.txMessageCount;
            put32(shared.data() + layout.statusQueueOffset + initSess.rxHeaderOffset, gspTxReadPtr);

            const NVU32 fn = get32(linear.data() + 28u);
            const NVU32 seq = get32(linear.data() + 40u);
            std::vector<unsigned char> r(linear.data() + 48u, linear.data() + 16u + rpcBytes);
            if (fn == NV_GSP_RPC610_FN_ALLOC_MEMORY) {
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, {}));
            } else if (fn == NV_GSP_RPC610_FN_MAP_MEMORY_DMA) {
                const NVGspWprU64 len = static_cast<NVGspWprU64>(get32(r.data() + 24u)) |
                                        (static_cast<NVGspWprU64>(get32(r.data() + 28u)) << 32);
                put32(r.data() + 40u, static_cast<NVU32>(nextVa & 0xffffffffull));
                put32(r.data() + 44u, static_cast<NVU32>(nextVa >> 32));
                nextVa += ((len + 0xffffull) & ~0xffffull);
                put32(r.data() + 48u, 0u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            } else if (fn == NV_GSP_RPC610_FN_UNMAP_MEMORY_DMA) {
                put32(r.data() + 40u, 0u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            } else if (fn == NV_GSP_RPC610_FN_FREE) {
                put32(r.data() + 12u, 0u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            } else if (fn == NV_GSP_RPC610_FN_GSP_RM_CONTROL) {
                const NVU32 cmd = get32(r.data() + 8u);
                put32(r.data() + 12u, 0u);
                unsigned char *p = r.data() + NV_GSP_RM_CONTROL_610_HEADER_BYTES;
                if (cmd == NV2080_CTRL_CMD_PERF_BOOST_610) {
                    pstateMask = ((get32(p) & 0x3u) == NV_GA107_PERF_BOOST_CMD_TO_MAX) ? 0x0001u : 0x0100u;
                } else if (cmd == NV906F_CTRL_CMD_GET_MMU_FAULT_INFO_610) {
                    put32(p + 0u, 0x00000010u); put32(p + 4u, 0x00040000u);
                    put32(p + 8u, 2u); std::memcpy(p + 12u, "SHADER_OOB", 11u);
                }
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            }
        }
    }

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<MetalRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<MetalRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<MetalRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

struct MetalHwSim {
    NVU32 gpGet = 0u, gpPut = 0u, sem = 0u, targetPayload = 0u;
    bool stall = false;
    NVGspWprU64 now = 500000ull;
    static NVU32 readUserd(void *c, NVU32, NVU32 *v) { *v = static_cast<MetalHwSim *>(c)->gpGet; return 0u; }
    static NVU32 writeUserd(void *c, NVU32, NVU32 v) { static_cast<MetalHwSim *>(c)->gpPut = v; return 0u; }
    static NVU32 writePush(void *c, NVU32, const NVU32 *dw, NVU32 n)
    {
        auto &s = *static_cast<MetalHwSim *>(c);
        if (n == NV_CE_SUBMIT610_FENCED_COPY_DWORDS) s.targetPayload = dw[17];
        else if (n == NV_C7C0_FENCED_INIT_PUSH_DWORDS) s.targetPayload = dw[20];
        else if (n == NV_C7C0_QMD_DISPATCH_PUSH_DWORDS) s.targetPayload = dw[11];
        else if (n >= 7u) s.targetPayload = dw[n - 2u];
        return 0u;
    }
    static NVU32 writeGp(void *, NVU32, NVGspWprU64) { return 0u; }
    static NVU32 readSem(void *c, NVU32 *v)
    {
        auto &s = *static_cast<MetalHwSim *>(c);
        if (!s.stall) { s.sem = s.targetPayload; s.gpGet = s.gpPut; }
        *v = s.sem;
        return 0u;
    }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 write32(void *, NVU32, NVU32) { return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<MetalHwSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<MetalHwSim *>(c)->now += u; }
    NVGspCeSubmitIo610 io() { return {readUserd, writeUserd, writePush, writeGp, readSem, fence, write32, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspCeSubmitBudget610 budget() { return {100u, 1000u, 32u, 100000ull}; }
};

static NVGa107UcStatus fullTrampoline(void *c, NVU32 sel, const void *inB, NVU32 inN, void *outB, NVU32 outN)
{
    return nvGa107UcDispatchFullCall610(static_cast<const NVGa107UcFullDispatchContext610 *>(c),
                                        sel, inB, inN, outB, outN);
}

static void pinSlot(NVGa107GpuRuntime610 *rt, NVU32 slot, NVGspWprU64 va, NVGspWprU64 bytes)
{
    rt->buffers[slot].active = true;
    rt->buffers[slot].quarantined = false;
    rt->buffers[slot].mapping.hClient = rt->core.hClient;
    rt->buffers[slot].mapping.hDevice = rt->core.hDevice;
    rt->buffers[slot].mapping.hDma = rt->hVirtualMem;
    rt->buffers[slot].mapping.hMemory = 0xcaf02000u + slot;
    rt->buffers[slot].mapping.gpuVa = va;
    rt->buffers[slot].mapping.length = bytes;
    rt->buffers[slot].mapping.memoryAllocated = true;
    rt->buffers[slot].mapping.dmaMapped = true;
}

int main()
{
    MetalRmSim rm;
    MetalHwSim ceHw, compHw, gr3dHw;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    auto rt = std::make_unique<NVGa107GpuRuntime610>();
    auto vram = std::make_unique<NVGa107VramAllocator610>();
    NVGa107UcExtState610 extState = {};

    nvGa107RuntimeInit610(rt.get(), &rm.initSess, 0xcaf00010u);
    rt->coreReady = rt->virtualMemAllocated = true;
    rt->core.hClient = 0xc1d00001u; rt->core.hDevice = 0xc1d00002u; rt->core.hSubdevice = 0xc1d00003u;
    rt->core.rootAllocated = rt->core.deviceAllocated = rt->core.subdeviceAllocated = true;
    rt->ceChannel.hClient = rt->core.hClient; rt->ceChannel.hChannel = 0xcaf00022u; rt->ceChannel.hCopyEngine = 0xcaf00023u;
    rt->ceChannel.channelAllocated = rt->ceChannel.copyEngineAllocated = true;
    rt->ceChannel.channelBound = rt->ceChannel.channelScheduled = rt->ceChannel.workSubmitTokenReady = true;
    rt->ceChannel.gpFifoEntries = 64u; rt->ceChannel.workSubmitToken = 0x501u; rt->ceChannel.readiness.submitReady = true;
    rt->ceChannelReady = true;
    nvGspCeSubmitStateInit610(&rt->ceSubmit, 1000ull);

    rt->computeChannel.hClient = rt->core.hClient; rt->computeChannel.hComputeTsg = 0xcaf00031u;
    rt->computeChannel.hChannel = 0xcaf00032u; rt->computeChannel.hComputeObj = 0xcaf00033u;
    rt->computeChannel.tsgAllocated = rt->computeChannel.channelAllocated = rt->computeChannel.computeObjAllocated = true;
    rt->computeChannel.channelBound = rt->computeChannel.channelScheduled = rt->computeChannel.workSubmitTokenReady = true;
    rt->computeChannel.gpFifoEntries = 64u; rt->computeChannel.workSubmitToken = 0x502u; rt->computeChannel.readiness.submitReady = true;
    rt->computeChannelReady = true;
    nvGspCeSubmitStateInit610(&rt->computeSubmit, 1000ull);

    NVGspStaticInfo610 sInfo = {};
    sInfo.fbLength = 0x100000000ull; sInfo.numFbRegions = 1u;
    sInfo.fbRegions[0] = {0x00100000ull, 0xefffffffull, 100u, 1u, true, true, false};
    nvGa107VramInitFromStaticInfo610(vram.get(), &sInfo);

    NVAmpere3dChannelState610 ch3d = {};
    ch3d.hClient = rt->core.hClient; ch3d.h3dTsg = 0xcaf00041u; ch3d.hChannel = 0xcaf00042u; ch3d.h3dObj = 0xcaf00043u;
    ch3d.tsgAllocated = ch3d.channelAllocated = ch3d.obj3dAllocated = true;
    ch3d.channelBound = ch3d.channelScheduled = ch3d.workSubmitTokenReady = true;
    ch3d.gpFifoEntries = 64u; ch3d.workSubmitToken = 0x503u; ch3d.readiness.submitReady = true;
    NVGspCeSubmitState610 st3d = {};
    nvGspCeSubmitStateInit610(&st3d, 1000ull);

    const NVGa107SharedSinkTarget610 intelSink = {
        0x0000000280000000ull, 8ull * 1024ull * 1024ull,
        1920u, 1080u, 1920u * 4u, 4u, 0xabcdef1234567890ull, 1u, true
    };
    const auto rmIo = rm.io(); const auto rmTiming = rm.timing(); const auto rmBudget = MetalRmSim::budget();
    const auto ceIo = ceHw.io(); const auto compIo = compHw.io(); const auto gr3dIo = gr3dHw.io();
    const auto ceTiming = ceHw.timing(); const auto compTiming = compHw.timing(); const auto gr3dTiming = gr3dHw.timing();
    const auto hwBudget = MetalHwSim::budget();

    NVGa107UcFullDispatchContext610 ctx = {};
    ctx.ext.base = {rt.get(), &rmIo, &rmTiming, &rmBudget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                    ws.get(), &ceIo, &ceTiming, &compIo, &compTiming, &hwBudget, true};
    ctx.ext.extState = &extState; ctx.ext.vram = vram.get();
    ctx.ext.gr3dChannel = &ch3d; ctx.ext.gr3dSubmit = &st3d;
    ctx.ext.gr3dIo = &gr3dIo; ctx.ext.gr3dTiming = &gr3dTiming;
    ctx.ext.kernelIntelSink = &intelSink;
    ctx.mutableGr3dChannel = &ch3d;

    // Pre-pin host slots 2..10 (leaving slots 0..1 free for GDDR6 RT0 & ZT!).
    pinSlot(rt.get(), 2u, 0x0013000000ull, 4096ull); // SPH
    pinSlot(rt.get(), 3u, 0x0014000000ull, 4096ull); // TIC pool
    pinSlot(rt.get(), 4u, 0x0014010000ull, 4096ull); // TSC pool
    pinSlot(rt.get(), 5u, 0x0015000000ull, 4096ull); // VS CB
    pinSlot(rt.get(), 6u, 0x0015010000ull, 4096ull); // PS CB
    pinSlot(rt.get(), 7u, 0x0016000000ull, 4096ull); // VB
    pinSlot(rt.get(), 8u, 0x0017000000ull, 4096ull); // IB
    pinSlot(rt.get(), 9u, 0x0018000000ull, 8192ull); // Push
    pinSlot(rt.get(), 10u, 0x0019000000ull, 4096ull); // Fence

    std::vector<unsigned char> ticPoolMem(4096u, 0u), tscPoolMem(4096u, 0u);
    const NVGa107Client client({fullTrampoline, &ctx});
    NV3050MetalDevice dev;

    // 1. Bad init arguments rejected cleanly.
    checkBool("NV3050MetalDevice rejects disconnected client or null descriptor pools",
              !dev.initialize(NVGa107Client(), 3u, ticPoolMem.data(), 16u, 4u, tscPoolMem.data(), 16u, 9u, 10u) &&
              !dev.initialize(client, 3u, nullptr, 16u, 4u, tscPoolMem.data(), 16u, 9u, 10u) &&
              !dev.initialize(client, 3u, ticPoolMem.data(), 0u, 4u, tscPoolMem.data(), 16u, 9u, 10u));

    // 2. Initialize Metal device bridge cleanly.
    checkBool("NV3050MetalDevice initializes cleanly against live NVGa107Client",
              dev.initialize(client, 3u, ticPoolMem.data(), 64u, 4u, tscPoolMem.data(), 32u, 9u, 10u) &&
              dev.isInitialized());

    // 3. Workload boost transitions P8 -> P0.
    checkBool("beginWorkloadBoost transitions GA107 to P0",
              dev.beginWorkloadBoost(120u) == NV_GA107_UC_OK && rm.pstateMask == 0x0001u);

    // 4. Create 1920x1080 sRGB BGRA8 GDDR6 RT0 -> writes exact clc597tex.h TIC descriptor into TIC pool!
    auto rt0 = dev.createRenderTargetBgra8(1920u, 1080u, true);
    NVAmpereTexHeader decodedTic = {};
    std::memcpy(decodedTic.words, ticPoolMem.data(), NV_C597_TIC_BYTES);
    NVU32 decVer = 0u; NVGspWprU64 decVa = 0ull;
    checkBool("createRenderTargetBgra8 allocates GDDR6 RT0 & populates valid 32-byte TIC descriptor",
              rt0.valid && rt0.hasTic && rt0.ticIndex == 0u && rt0.backing.isVram &&
              dev.ticUsed() == 1u &&
              nvAmpereDecodeTexHeaderAddress(&decodedTic, &decVer, &decVa) &&
              decVer == NV_C597_TEX_HDR_VER_PITCH && decVa == rt0.backing.gpuVa);

    // 5. Create 1920x1080 ZF32 depth target + 16x aniso hardware sampler!
    auto zt0 = dev.createDepthTargetZf32(1920u, 1080u);
    auto samp0 = dev.createLinearSampler(NV_C597_SAMP_ANISO_16X, true);
    NVAmpereTexSampler decodedTsc = {};
    std::memcpy(decodedTsc.words, tscPoolMem.data(), NV_C597_TSC_BYTES);
    checkBool("createDepthTargetZf32 + createLinearSampler(16x aniso) populate GDDR6 ZT & 32-byte TSC",
              zt0.valid && zt0.backing.isVram && samp0.valid && samp0.tscIndex == 0u &&
              ((decodedTsc.words[0] >> 20) & 0x7u) == NV_C597_SAMP_ANISO_16X &&
              ((decodedTsc.words[1] >> 4) & 0x3u) == NV_C597_SAMP_MIN_ANISO);

    // 6. Encode and commit a complete Metal-style textured 3D render pass + present to Tiger Lake!
    NVU32 mvp[16] = {};
    mvp[0] = mvp[5] = mvp[10] = mvp[15] = 0x3f800000u;
    NVGa107UcSubmitOut subOut = {};
    NVGa107UcOffloadOut offOut = {};
    NV3050RenderPassEncoder enc(&dev);
    enc.setRenderTarget(rt0)
       .setDepthTarget(zt0, true, true)
       .setBlendAndCull(true, true)
       .setShaders(2u, 0x40u, 32u, 0x400u, 48u)
       .setConstantBuffers(5u, 256u, 6u, 256u)
       .setUniformMatrix4x4(mvp)
       .setGeometry(7u, 32u, 8u, NV_C797_INDEX_SIZE_U16);
    checkBool("NV3050RenderPassEncoder commits full textured 3D frame (fence 1) & presents to Tiger Lake Intel",
              enc.drawIndexedAndCommit(NV_C797_BEGIN_OP_TRIANGLES, 0u, 36u, &subOut) == NV_GA107_UC_OK &&
              subOut.observedFenceValue == 1ull &&
              enc.presentToIntel(rt0.backing.slot, 1ull, &offOut) == NV_GA107_UC_OK &&
              offOut.intelFlipAuthorized == 1u);

    // 7. Simulated 3D shader hang -> recoverFrom3dHang captures SHADER_OOB & lifts quarantine!
    gr3dHw.stall = true;
    const auto hangSt = enc.drawIndexedAndCommit(NV_C797_BEGIN_OP_TRIANGLES, 0u, 36u, &subOut);
    gr3dHw.stall = false;
    NVGa107UcRecoverChannelOut recOut = {};
    checkBool("GPU hang during render pass recovers via recoverFrom3dHang (SHADER_OOB) & restores VRAM",
              hangSt == NV_GA107_UC_ERR_RUNTIME && subOut.channelPoisoned == 1u &&
              dev.recoverFrom3dHang(&recOut) == NV_GA107_UC_OK &&
              recOut.hardwareEvicted == 1u && recOut.bufferQuarantineCleared == 1u &&
              std::strcmp(recOut.mmuFaultString, "SHADER_OOB") == 0);

    // 8. Clean texture destruction returns 100% of GDDR6 VRAM & endWorkloadBoost returns to P8!
    checkBool("destroyTexture returns all GDDR6 VRAM and endWorkloadBoost restores P8",
              dev.destroyTexture(&rt0) == NV_GA107_UC_OK &&
              dev.destroyTexture(&zt0) == NV_GA107_UC_OK &&
              !rt0.valid && !zt0.valid &&
              vram->allocatedBytes == 0ull && vram->quarantinedBytes == 0ull &&
              dev.endWorkloadBoost() == NV_GA107_UC_OK && rm.pstateMask == 0x0100u);

    // 9. Descriptor pool exhaustion & invalid inputs fail closed!
    NV3050MetalDevice tinyDev;
    tinyDev.initialize(client, 3u, ticPoolMem.data(), 1u, 4u, tscPoolMem.data(), 1u, 9u, 10u);
    auto s1 = tinyDev.createLinearSampler(0u, false);
    auto s2 = tinyDev.createLinearSampler(0u, false);
    checkBool("TSC pool exhaustion and invalid anisotropy (>7) fail closed cleanly",
              s1.valid && !s2.valid && !dev.createLinearSampler(8u, false).valid);

    // 10. Invalid texture dimensions & double destroy refused.
    auto zeroTex = dev.createRenderTargetBgra8(0u, 1080u, false);
    checkBool("zero-dimension RT/ZT creation and double destroyTexture refused",
              !zeroTex.valid && !dev.createDepthTargetZf32(1920u, 0u).valid &&
              dev.destroyTexture(&rt0) == NV_GA107_UC_ERR_ARGUMENT &&
              dev.destroyTexture(nullptr) == NV_GA107_UC_ERR_ARGUMENT);

    // 11. Uninitialized device & encoder refuse calls safely.
    NV3050MetalDevice uninitDev;
    NV3050RenderPassEncoder badEnc(&uninitDev);
    checkBool("uninitialized NV3050MetalDevice refuses workload boost and hang recovery",
              uninitDev.beginWorkloadBoost() == NV_GA107_UC_ERR_ARGUMENT &&
              uninitDev.endWorkloadBoost() == NV_GA107_UC_ERR_ARGUMENT &&
              uninitDev.recoverFrom3dHang(&recOut) == NV_GA107_UC_ERR_ARGUMENT);
    checkBool("uninitialized NV3050RenderPassEncoder refuses draw and present calls",
              badEnc.drawIndexedAndCommit(NV_C797_BEGIN_OP_TRIANGLES, 0u, 3u, &subOut) == NV_GA107_UC_ERR_ARGUMENT &&
              badEnc.presentToIntel(0u, 1ull, &offOut) == NV_GA107_UC_ERR_ARGUMENT);

    // 12. Non-256B-aligned width (1000 px -> 4000 B -> rounded to 4096 B stride) + linear sRGB=false TIC!
    auto rtOdd = dev.createRenderTargetBgra8(1000u, 600u, false);
    NVAmpereTexHeader ticOdd = {};
    std::memcpy(ticOdd.words, ticPoolMem.data() + rtOdd.ticIndex * NV_C597_TIC_BYTES, NV_C597_TIC_BYTES);
    checkBool("non-multiple width (1000 px) rounds BGRA8 stride up to 256B boundary (4096 B)",
              rtOdd.valid && rtOdd.strideBytes == 4096u && rtOdd.ticIndex == 1u);
    checkBool("linear (srgb=false) BGRA8 TIC clears S_R_G_B_CONVERSION bit 22",
              ((ticOdd.words[4] >> 22) & 1u) == 0u && (ticOdd.words[4] & 0x1ffffu) == 999u);
    checkBool("destroying rtOdd returns GDDR6 VRAM to 0",
              dev.destroyTexture(&rtOdd) == NV_GA107_UC_OK && vram->allocatedBytes == 0ull);

    // 13. Linear non-anisotropic sampler sets MIN_LINEAR (not MIN_ANISO) and advances tscIndex!
    auto linSamp = dev.createLinearSampler(0u, false);
    NVAmpereTexSampler tscLin = {};
    std::memcpy(tscLin.words, tscPoolMem.data() + linSamp.tscIndex * NV_C597_TSC_BYTES, NV_C597_TSC_BYTES);
    checkBool("0x aniso linear sampler uses MIN_LINEAR and clears SRGB_CONVERSION bit 13",
              linSamp.valid && linSamp.tscIndex == 1u &&
              ((tscLin.words[1] >> 4) & 0x3u) == NV_C597_SAMP_MIN_LINEAR &&
              ((tscLin.words[0] >> 13) & 1u) == 0u);

    // 14. TIC pool exhaustion refuses further RT creation cleanly without leaking VRAM!
    auto tinyRt0 = tinyDev.createRenderTargetBgra8(256u, 256u, false);
    auto tinyRt1 = tinyDev.createRenderTargetBgra8(256u, 256u, false);
    checkBool("TIC pool exhaustion refuses second RT without leaking GDDR6 VRAM",
              tinyRt0.valid && !tinyRt1.valid && tinyDev.destroyTexture(&tinyRt0) == NV_GA107_UC_OK &&
              vram->allocatedBytes == 0ull);

    // 15. Null output pointers refused by encoder drawIndexedAndCommit & presentToIntel.
    NV3050RenderPassEncoder nullEnc(&dev);
    checkBool("encoder refuses null output pointers on drawIndexedAndCommit and presentToIntel",
              nullEnc.drawIndexedAndCommit(NV_C797_BEGIN_OP_TRIANGLES, 0u, 3u, nullptr) == NV_GA107_UC_ERR_ARGUMENT &&
              nullEnc.presentToIntel(0u, 1ull, nullptr) == NV_GA107_UC_ERR_ARGUMENT);

    // 16. Device accessor methods report exact bound pool/push/fence slot indices.
    checkBool("device accessors report exact TIC/TSC/push/fence slot bindings",
              dev.ticPoolSlot() == 3u && dev.tscPoolSlot() == 4u &&
              dev.pushSlot() == 9u && dev.fenceSlot() == 10u &&
              dev.ticUsed() == 2u && dev.tscUsed() == 2u);

    // 17. Render pass with no depth target (ztSlot == SLOT_NONE) composes & executes cleanly on fresh 3D channel!
    ch3d.tsgAllocated = ch3d.channelAllocated = ch3d.obj3dAllocated = true;
    ch3d.channelBound = ch3d.channelScheduled = ch3d.workSubmitTokenReady = true;
    ch3d.readiness.submitReady = true;
    auto rtNoZ = dev.createRenderTargetBgra8(640u, 480u, true);
    NV3050RenderPassEncoder noZEnc(&dev);
    noZEnc.setRenderTarget(rtNoZ)
          .setBlendAndCull(false, false)
          .setShaders(2u, 0x40u, 24u, 0x400u, 32u)
          .setConstantBuffers(5u, 256u, 6u, 256u)
          .setUniformMatrix4x4(mvp)
          .setGeometry(7u, 32u, 8u, NV_C797_INDEX_SIZE_U16);
    checkBool("depthless 640x480 textured render pass executes on recovered 3D channel & frees cleanly",
              rtNoZ.valid &&
              noZEnc.drawIndexedAndCommit(NV_C797_BEGIN_OP_TRIANGLES, 0u, 6u, &subOut) == NV_GA107_UC_OK &&
              dev.destroyTexture(&rtNoZ) == NV_GA107_UC_OK && vram->allocatedBytes == 0ull);

    // 18. NV3050StagingRing: 64B SPH + 256B QMD sub-allocations, overflow refusal, & frame reset!
    std::vector<unsigned char> stageMem(1024u, 0u);
    NV3050StagingRing ring;
    NVU32 off1 = 0u, off2 = 0u; unsigned char *ptr1 = nullptr, *ptr2 = nullptr;
    checkBool("NV3050StagingRing allocates aligned 64B/256B chunks, refuses overflow, & resets cleanly",
              ring.init(7u, stageMem.data(), static_cast<NVU32>(stageMem.size())) &&
              ring.allocate(48u, 64u, &off1, &ptr1) && off1 == 0u && ptr1 == stageMem.data() &&
              ring.allocate(256u, 256u, &off2, &ptr2) && off2 == 256u && ptr2 == stageMem.data() + 256u &&
              !ring.allocate(1024u, 256u, &off2, &ptr2) &&
              ([&]() { ring.resetFrame(); return ring.usedBytes() == 0u && ring.remainingBytes() == 1024u; })());

    // 19. NV3050BlitEncoder: Copy Engine (0xC7B5) buffer copy & zero-length refusal!
    NV3050BlitEncoder blit(&dev);
    checkBool("NV3050BlitEncoder executes fenced 0xC7B5 buffer copy and refuses 0-byte copy",
              blit.copyBuffer(7u, 0ull, 8u, 0ull, 256u, &subOut) == NV_GA107_UC_OK &&
              subOut.observedFenceValue >= 1ull &&
              blit.copyBuffer(7u, 0ull, 8u, 0ull, 0u, &subOut) == NV_GA107_UC_ERR_ARGUMENT);

    // 20. NV3050ComputeEncoder: SM 8.6 (0xC7C0) context init + QMD kernel dispatch!
    NV3050ComputeEncoder comp(&dev);
    checkBool("NV3050ComputeEncoder initializes SM 8.6 compute context & dispatches fenced 256B-aligned QMD",
              comp.initializeContext(0x0002000000ull, 0x0003000000ull, 0x0004000000ull, 65536ull,
                                     16u, NV_C7C0_SPA_VERSION_GA107_SM86, &subOut) == NV_GA107_UC_OK &&
              subOut.observedFenceValue == 1ull &&
              comp.dispatchQmd(5u, 0ull, &subOut) == NV_GA107_UC_OK &&
              subOut.observedFenceValue == 2ull);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
