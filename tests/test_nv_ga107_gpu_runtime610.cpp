// SPDX-License-Identifier: MIT
// End-to-end host verification of NVGa107GpuRuntime610.hpp:
//   - Core RM bootstrap + NV01_MEMORY_VIRTUAL (0x70)
//   - Multi-buffer registration (sysmem + vidmem) & GPU VA tracking
//   - Dual Copy-Engine (0xC7B5) + Compute-Engine (0xC7C0 SM 8.6) bring-up
//   - Bounds-checked copy submission, mandatory SM 8.6 context init before QMD
//     compute dispatch, live async GSP event (LOCKDOWN / RC) gating
//   - Quarantine preservation through teardown after a stalled CE submission
//   - Clean full reverse-order teardown of all channels, buffers, virtual VA, & core RM.
#include "NVGa107GpuRuntime610.hpp"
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

static std::vector<unsigned char> buildWireRecord(
    NVU32 function, NVU32 rpcSequence, NVU32 transportSeq, NVU32 rpcResult,
    const std::vector<unsigned char> &payload)
{
    const NVU32 rpcBytes = 32u + static_cast<NVU32>(payload.size());
    const NVU32 totalBytes = 16u + rpcBytes;
    const NVU32 padded = (totalBytes + 4095u) & ~4095u;
    std::vector<unsigned char> out(padded, 0u);
    put32(out.data() + 0u, 0xc0000001u);
    put32(out.data() + 4u, 0x2510de7eu);
    put32(out.data() + 12u, transportSeq);
    put32(out.data() + 16u, 0x03000000u);
    put32(out.data() + 20u, 0x43505256u);
    put32(out.data() + 24u, rpcBytes);
    put32(out.data() + 28u, function);
    put32(out.data() + 32u, rpcResult);
    put32(out.data() + 40u, rpcSequence);
    if (!payload.empty()) std::memcpy(out.data() + 48u, payload.data(), payload.size());
    NVU32 csum = 0u;
    const NVU32 aligned = (totalBytes + 7u) & ~7u;
    for (NVU32 i = 0u; i < aligned; i += 4u) csum ^= get32(out.data() + i);
    put32(out.data() + 8u, csum);
    return out;
}

struct FullRuntimeRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session initSession = {};
    NVGspEventTracker610 *tracker = nullptr;
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000u;
    NVGspWprU64 nextGpuVa = 0x0000000400000000ull; // inside 40-bit QMD/semaphore range!
    NVU32 nextToken = 0x300u;
    bool injectLockdownOnNextRpc = false;
    std::vector<NVU32> freedHandles;

    FullRuntimeRmSim()
    {
        nvGspBuildQueuePlan610(0u, &layout);
        shared.assign(layout.sharedBytes, 0u);
        NVGspBootCompletionResult comp = {};
        comp.status = NV_GSP_COMPLETION_OBSERVED_INIT_DONE;
        comp.stage = NV_GSP_COMPLETION_END;
        comp.clockCalls = 4u;
        comp.lastClockSample = 99000u;
        comp.sentRpcCount = 2u;
        comp.txWritePtr = 2u;
        comp.nextTxTransportSequence = 2u;
        comp.rxMessageCount = (layout.statusQueueBytes - 4096u) / 4096u;
        comp.rxHeaderOffset = 32u;
        comp.rxEntryOffset = 4096u;
        comp.rxReadPtr = 1u;
        comp.nextRxTransportSequence = 1u;
        comp.statusLinked = comp.initDoneObserved = comp.initDoneSuccessful = comp.initDoneConsumed = true;
        nvGspRpc610InitFromCompletion(&layout, &comp, &initSession);
        put32(shared.data() + layout.commandQueueOffset + 16u, initSession.txWritePtr);
        put32(shared.data() + layout.commandQueueOffset + NV_GSP_MSGQ_RX_HEADER_OFFSET, initSession.rxReadPtr);
        put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
        put32(shared.data() + layout.statusQueueOffset + initSession.rxHeaderOffset, gspTxReadPtr);
    }

    void enqueueRx(const std::vector<unsigned char> &raw)
    {
        const NVU32 elems = static_cast<NVU32>(raw.size()) / 4096u;
        for (NVU32 e = 0u; e < elems; ++e) {
            const NVU32 slot = (rxProducer + e) % initSession.rxMessageCount;
            std::memcpy(shared.data() + layout.statusQueueOffset + initSession.rxEntryOffset + slot * 4096u,
                        raw.data() + e * 4096u, 4096u);
        }
        rxProducer = (rxProducer + elems) % initSession.rxMessageCount;
        put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
    }

    void processTx()
    {
        const NVU32 hostWp = get32(shared.data() + layout.commandQueueOffset + 16u);
        while (gspTxReadPtr != hostWp) {
            const NVU32 firstOff = layout.commandQueueOffset + initSession.txEntryOffset + gspTxReadPtr * 4096u;
            const NVU32 rpcBytes = get32(shared.data() + firstOff + 24u);
            const NVU32 elems = (16u + rpcBytes + 4095u) / 4096u;
            std::vector<unsigned char> linear(elems * 4096u, 0u);
            for (NVU32 e = 0u; e < elems; ++e) {
                const NVU32 slot = (gspTxReadPtr + e) % initSession.txMessageCount;
                std::memcpy(linear.data() + e * 4096u,
                            shared.data() + layout.commandQueueOffset + initSession.txEntryOffset + slot * 4096u, 4096u);
            }
            gspTxReadPtr = (gspTxReadPtr + elems) % initSession.txMessageCount;
            put32(shared.data() + layout.statusQueueOffset + initSession.rxHeaderOffset, gspTxReadPtr);

            const NVU32 fn = get32(linear.data() + 28u);
            const NVU32 seq = get32(linear.data() + 40u);
            const std::vector<unsigned char> payload(linear.data() + 48u, linear.data() + 16u + rpcBytes);
            if (injectLockdownOnNextRpc) {
                injectLockdownOnNextRpc = false;
                enqueueRx(buildWireRecord(NV_GSP_EVENT610_GSP_LOCKDOWN_NOTICE, 0u, rxNextTransport++, 0u, {1u}));
            }
            if (fn == NV_GSP_RPC610_FN_GET_GSP_STATIC_INFO) {
                std::vector<unsigned char> cfg(NV_GSP_STATIC_INFO_610_BYTES, 0u);
                put32(cfg.data() + 320u, 1u); // numFBRegions
                put64(cfg.data() + 328u + 0u, 0ull);
                put64(cfg.data() + 328u + 8u, 0x0fffffffull);
                put64(cfg.data() + 1344u, 0x100000000ull); // fb_length (4 GiB)
                std::memcpy(cfg.data() + 1352u, "NVIDIA GeForce RTX 3050 Laptop GPU", 35u);
                std::memcpy(cfg.data() + 1416u, "GA107-M", 8u);
                cfg[1488u] = 1u; // bIsMobile
                put64(cfg.data() + 1504u, 0xf8000000ull); // bar1PdeBase
                put64(cfg.data() + 1512u, 0xf8010000ull); // bar2PdeBase
                cfg[1520u] = 1u; // bVbiosValid
                put32(cfg.data() + 1544u, 0xc1d00001u);
                put32(cfg.data() + 1548u, 0xc1d00002u);
                put32(cfg.data() + 1552u, 0xc1d00003u);
                enqueueRx(buildWireRecord(fn, seq, rxNextTransport++, 0u, cfg));
            } else if (fn == NV_GSP_RPC610_FN_GSP_RM_ALLOC) {
                std::vector<unsigned char> reply = payload;
                put32(reply.data() + 16u, 0u);
                const NVU32 hCls = get32(payload.data() + 12u);
                if (hCls == NV_GSP_RM_CLASS_NV01_MEMORY_VIRTUAL &&
                    reply.size() >= NV_GSP_RM_ALLOC_610_HEADER_BYTES + NV_GSP_RM_VIRTUAL_ALLOC_PARAMS_BYTES)
                    put64(reply.data() + NV_GSP_RM_ALLOC_610_HEADER_BYTES + 8u, 0x000000ffffffffffull);
                enqueueRx(buildWireRecord(fn, seq, rxNextTransport++, 0u, reply));
            } else if (fn == NV_GSP_RPC610_FN_GSP_RM_CONTROL) {
                std::vector<unsigned char> reply = payload;
                put32(reply.data() + 12u, 0u);
                const NVU32 cmd = get32(payload.data() + 8u);
                if (cmd == NV_GSP_RM_CTRL_CMD_GET_WORK_SUBMIT_TOKEN && reply.size() >= 44u)
                    put32(reply.data() + 40u, nextToken++);
                enqueueRx(buildWireRecord(fn, seq, rxNextTransport++, 0u, reply));
            } else if (fn == NV_GSP_RPC610_FN_ALLOC_MEMORY) {
                enqueueRx(buildWireRecord(fn, seq, rxNextTransport++, 0u, {}));
            } else if (fn == NV_GSP_RPC610_FN_MAP_MEMORY_DMA) {
                std::vector<unsigned char> reply = payload;
                const NVGspWprU64 len = get64(payload.data() + 24u);
                const NVGspWprU64 va = nextGpuVa;
                nextGpuVa += ((len + 0xffffull) & ~0xffffull);
                put64(reply.data() + 40u, va);
                put32(reply.data() + 48u, 0u);
                enqueueRx(buildWireRecord(fn, seq, rxNextTransport++, 0u, reply));
            } else if (fn == NV_GSP_RPC610_FN_UNMAP_MEMORY_DMA) {
                std::vector<unsigned char> reply = payload;
                put32(reply.data() + 40u, 0u);
                enqueueRx(buildWireRecord(fn, seq, rxNextTransport++, 0u, reply));
            } else if (fn == NV_GSP_RPC610_FN_FREE) {
                std::vector<unsigned char> reply = payload;
                freedHandles.push_back(get32(payload.data() + 8u));
                put32(reply.data() + 12u, 0u);
                enqueueRx(buildWireRecord(fn, seq, rxNextTransport++, 0u, reply));
            }
        }
    }

    static NVU32 write32(void *ctx, NVU32, NVU32) { static_cast<FullRuntimeRmSim *>(ctx)->processTx(); return 0u; }
    static NVU32 readQueue(void *, const unsigned char *b, NVU32 off, unsigned char *dst, NVU32 n, NVU32 *d) { std::memcpy(dst, b + off, n); *d = n; return 0u; }
    static NVU32 writeQueue(void *, unsigned char *b, NVU32 off, const unsigned char *src, NVU32 n, NVU32 *d) { std::memcpy(b + off, src, n); *d = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 dispatchEvent(void *ctx, const NVGspRpcResponsePlan *plan, const unsigned char *p, NVU32 n)
    {
        auto *tr = static_cast<FullRuntimeRmSim *>(ctx)->tracker;
        return tr ? nvGspEventTracker610Handle(tr, plan, p, n) : 0u;
    }
    static NVU32 service(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *ctx, NVGspWprU64 *out) { *out = static_cast<FullRuntimeRmSim *>(ctx)->now; return true; }
    static void delayUs(void *ctx, NVU32 us) { static_cast<FullRuntimeRmSim *>(ctx)->now += us; }
    NVGspRpc610Io io(bool w = true) { return {write32, readQueue, writeQueue, fence, dispatchEvent, service, this, w}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {100u, 8u, 32u, 2000u, 20000000ull}; }
};

struct EngineHwSim {
    NVU32 gpGet = 0u, gpPut = 0u, sem = 0u, targetPayload = 0u;
    bool stall = false;
    NVGspWprU64 now = 200000u;

    static NVU32 readUserd(void *ctx, NVU32, NVU32 *v) { *v = static_cast<EngineHwSim *>(ctx)->gpGet; return 0u; }
    static NVU32 writeUserd(void *ctx, NVU32, NVU32 v) { static_cast<EngineHwSim *>(ctx)->gpPut = v; return 0u; }
    static NVU32 writePush(void *ctx, NVU32, const NVU32 *dw, NVU32 n)
    {
        auto &s = *static_cast<EngineHwSim *>(ctx);
        if (n == NV_CE_SUBMIT610_FENCED_COPY_DWORDS) s.targetPayload = dw[17];
        else if (n == NV_C7C0_FENCED_INIT_PUSH_DWORDS) s.targetPayload = dw[20];
        else if (n == NV_C7C0_QMD_DISPATCH_PUSH_DWORDS) s.targetPayload = dw[11];
        return 0u;
    }
    static NVU32 writeGp(void *, NVU32, NVGspWprU64) { return 0u; }
    static NVU32 readSem(void *ctx, NVU32 *v)
    {
        auto &s = *static_cast<EngineHwSim *>(ctx);
        if (!s.stall) { s.sem = s.targetPayload; s.gpGet = s.gpPut; }
        *v = s.sem;
        return 0u;
    }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 write32(void *, NVU32, NVU32) { return 0u; }
    static bool nowUs(void *ctx, NVGspWprU64 *out) { *out = static_cast<EngineHwSim *>(ctx)->now; return true; }
    static void delayUs(void *ctx, NVU32 us) { static_cast<EngineHwSim *>(ctx)->now += us; }
    NVGspCeSubmitIo610 io(bool w = true) { return {readUserd, writeUserd, writePush, writeGp, readSem, fence, write32, this, w}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspCeSubmitBudget610 budget() { return {100u, 1000u, 16u, 10000000ull}; }
};

static void testCleanFullRuntimeLifecycle()
{
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    auto rt = std::make_unique<NVGa107GpuRuntime610>();
    FullRuntimeRmSim rm;
    nvGa107RuntimeInit610(rt.get(), &rm.initSession, 0xcaf00010u);
    rm.tracker = &rt->events;

    const auto rmIo = rm.io(true);
    const auto rmTiming = rm.timing();
    const auto rmBudget = FullRuntimeRmSim::budget();
    const NVGspRmBootstrap610Config coreCfg = {
        0xcaf00001u, 0xcaf00002u, 0xcaf00003u, 0xcaf00004u, 0xcaf00005u,
        7u, "ga107-rt", 0x000000ffffffffffull, 0u, false, true, nullptr
    };
    NVGspRmBootstrap610Result coreRes = {};
    NVU32 virtRmSt = ~0u;
    checkBool("runtime bootstraps core RM + NV01_MEMORY_VIRTUAL (0x70)",
              nvGa107RuntimeBootstrapCore610(rt.get(), &rmIo, &rmTiming, &rmBudget,
                                             rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                                             &coreCfg, ws.get(), &coreRes, &virtRmSt) == NV_RT610_OK &&
              rt->coreReady && rt->virtualMemAllocated && virtRmSt == 0u);

    // Register 5 GPU buffers: src, dst, push, fence, qmd.
    NVU32 srcSlot = 99u, dstSlot = 99u, pushSlot = 99u, fenceSlot = 99u, qmdSlot = 99u;
    NVGspWprU64 srcVa = 0ull, dstVa = 0ull, pushVa = 0ull, fenceVa = 0ull, qmdVa = 0ull;
    NVGspMapToGpuVaResult610 mRes = {};
    const NVGspWprU64 phys[5] = {0x100000000ull, 0x100100000ull, 0x100200000ull, 0x100300000ull, 0x100400000ull};
    const NVU32 sysFlags = nvGspMakeOs02Flags610(false, false, NV_GSP_OS02_COH_CACHED);
    const bool regOk =
        nvGa107RuntimeRegisterBuffer610(rt.get(), &rmIo, &rmTiming, &rmBudget,
            rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws->reqBuf, sizeof(ws->reqBuf),
            ws.get(), NV_GSP_RM_CLASS_MEMORY_LIST_SYSTEM, sysFlags, 0x10000ull, &phys[0], 1u, 0u, 0ull,
            &srcSlot, &srcVa, &mRes) == NV_RT610_OK &&
        nvGa107RuntimeRegisterBuffer610(rt.get(), &rmIo, &rmTiming, &rmBudget,
            rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws->reqBuf, sizeof(ws->reqBuf),
            ws.get(), NV_GSP_RM_CLASS_MEMORY_LIST_SYSTEM, sysFlags, 0x10000ull, &phys[1], 1u, 0u, 0ull,
            &dstSlot, &dstVa, &mRes) == NV_RT610_OK &&
        nvGa107RuntimeRegisterBuffer610(rt.get(), &rmIo, &rmTiming, &rmBudget,
            rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws->reqBuf, sizeof(ws->reqBuf),
            ws.get(), NV_GSP_RM_CLASS_MEMORY_LIST_SYSTEM, sysFlags, 0x10000ull, &phys[2], 1u, 0u, 0ull,
            &pushSlot, &pushVa, &mRes) == NV_RT610_OK &&
        nvGa107RuntimeRegisterBuffer610(rt.get(), &rmIo, &rmTiming, &rmBudget,
            rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws->reqBuf, sizeof(ws->reqBuf),
            ws.get(), NV_GSP_RM_CLASS_MEMORY_LIST_SYSTEM, sysFlags, 0x1000ull, &phys[3], 1u, 0u, 0ull,
            &fenceSlot, &fenceVa, &mRes) == NV_RT610_OK &&
        nvGa107RuntimeRegisterBuffer610(rt.get(), &rmIo, &rmTiming, &rmBudget,
            rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws->reqBuf, sizeof(ws->reqBuf),
            ws.get(), NV_GSP_RM_CLASS_MEMORY_LIST_SYSTEM, sysFlags, 0x1000ull, &phys[4], 1u, 0u, 0ull,
            &qmdSlot, &qmdVa, &mRes) == NV_RT610_OK;
    checkBool("five GPU buffers register cleanly with distinct GPU VAs",
              regOk && srcSlot == 0u && qmdSlot == 4u && srcVa != dstVa && qmdVa != 0ull);

    // Bring up BOTH Copy-Engine (0xC7B5) and Compute-Engine (0xC7C0) channels!
    const NVGspCeChannel610Config ceCfg = {
        0xcaf00021u, 0xcaf00022u, 0u, 0u, rt->buffers[0].mapping.hMemory,
        0x0000000100000000ull, 64u, 0ull, 0u, 7u, true, true, true, true
    };
    NVGspCeChannel610Result ceRes = {};
    checkBool("Copy-Engine (0xC7B5) channel brings up on runtime",
              nvGa107RuntimeBringupCopyChannel610(rt.get(), &rmIo, &rmTiming, &rmBudget,
                  rm.shared.data(), static_cast<NVU32>(rm.shared.size()), &ceCfg, ws.get(), &ceRes) == NV_RT610_OK &&
              rt->ceChannelReady);

    const NVAmpereComputeChannelConfig610 compCfg = {
        0xcaf00031u, 0xcaf00032u, 0xcaf00033u, 0u, 0u, rt->buffers[0].mapping.hMemory,
        0x0000000200000000ull, 64u, 0ull, 7u, true, true, true, true
    };
    NVAmpereComputeBringupResult610 compRes = {};
    checkBool("Compute-Engine (0xC7C0) channel brings up on runtime",
              nvGa107RuntimeBringupComputeChannel610(rt.get(), &rmIo, &rmTiming, &rmBudget,
                  rm.shared.data(), static_cast<NVU32>(rm.shared.size()), &compCfg, ws.get(), &compRes) == NV_RT610_OK &&
              rt->computeChannelReady);

    // Execute Copy-Engine bounds rejection & live buffer-to-buffer copy.
    EngineHwSim ceHw, compHw;
    const auto ceIo = ceHw.io(true), compIo = compHw.io(true);
    const auto ceTiming = ceHw.timing(), compTiming = compHw.timing();
    const auto hwBudget = EngineHwSim::budget();
    NVGspCeSubmitResult610 subRes = {};
    checkBool("out-of-bounds copy offset refused before hardware IO",
              nvGa107RuntimeCopyBuffers610(rt.get(), &ceIo, &ceTiming, &hwBudget,
                  srcSlot, 0xf000ull, dstSlot, 0ull, 0x2000u,
                  pushSlot, 0u, fenceSlot, 0ull, &subRes) == NV_RT610_ERR_BOUNDS);
    checkBool("valid buffer-to-buffer CE copy executes and retires fence 1",
              nvGa107RuntimeCopyBuffers610(rt.get(), &ceIo, &ceTiming, &hwBudget,
                  srcSlot, 0ull, dstSlot, 0ull, 0x4000u,
                  pushSlot, 0u, fenceSlot, 0ull, &subRes) == NV_RT610_OK &&
              subRes.observedFenceValue == 1ull);

    // Compute QMD dispatch BEFORE SM 8.6 context init must be refused!
    NVAmpereComputeDispatchResult610 dispRes = {};
    checkBool("compute QMD dispatch before SM 8.6 context init refused with ERR_STATE",
              nvGa107RuntimeDispatchCompute610(rt.get(), &compIo, &compTiming, &hwBudget,
                  qmdSlot, 0ull, pushSlot, 0x100u, fenceSlot, 0x100ull, &dispRes) == NV_RT610_ERR_STATE);

    // One-time SM 8.6 context init -> followed by QMD compute dispatch!
    const NVAmpereComputeInitConfig initCfg = {
        0x0000001000000000ull, 0x0000002000000000ull, 0x0000003000000000ull, 0x100000ull, 16u, 0u
    };
    checkBool("fenced C7C0 SM 8.6 context init completes fence 1",
              nvGa107RuntimeInitCompute610(rt.get(), &compIo, &compTiming, &hwBudget,
                  &initCfg, pushSlot, 0x200u, fenceSlot, 0x100ull, &dispRes) == NV_RT610_OK &&
              rt->computeContextInitialized && dispRes.observedFenceValue == 1ull);
    checkBool("fenced QMD compute dispatch succeeds after context init (fence 2)",
              nvGa107RuntimeDispatchCompute610(rt.get(), &compIo, &compTiming, &hwBudget,
                  qmdSlot, 0ull, pushSlot, 0x400u, fenceSlot, 0x100ull, &dispRes) == NV_RT610_OK &&
              dispRes.observedFenceValue == 2ull);

    // Interleaved GSP_LOCKDOWN_NOTICE event delivered via live RPC blocks submissions until disengaged!
    rm.injectLockdownOnNextRpc = true;
    NVGspRmTeardown610Result bufTd = {};
    checkBool("unregistering unused buffer delivers interleaved LOCKDOWN event into rt->events",
              nvGa107RuntimeUnregisterBuffer610(rt.get(), &rmIo, &rmTiming, &rmBudget,
                  rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(), qmdSlot, &bufTd) == NV_RT610_OK &&
              rt->events.lockdownEngaged);
    checkBool("active GSP lockdown blocks CE copy with ERR_EVENT_BLOCKED",
              nvGa107RuntimeCopyBuffers610(rt.get(), &ceIo, &ceTiming, &hwBudget,
                  srcSlot, 0ull, dstSlot, 0ull, 0x1000u,
                  pushSlot, 0u, fenceSlot, 0ull, &subRes) == NV_RT610_ERR_EVENT_BLOCKED);
    // Disengage lockdown -> runtime cleanly tears down ALL remaining resources in strict reverse order!
    NVGspRpcResponsePlan unlockPlan = {};
    unlockPlan.function = NV_GSP_EVENT610_GSP_LOCKDOWN_NOTICE;
    const unsigned char unlockByte = 0u;
    nvGspEventTracker610Handle(&rt->events, &unlockPlan, &unlockByte, 1u);
    checkBool("disengaging lockdown restores submission eligibility",
              nvGspEventTracker610SubmissionAllowed(&rt->events));

    NVGa107RuntimeTeardownReport610 tdRep = {};
    checkBool("clean runtime teardown frees 2 channels, 4 buffers, virtual VA, and core RM handles",
              nvGa107RuntimeTeardown610(rt.get(), &rmIo, &rmTiming, &rmBudget,
                  rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(), &tdRep) == NV_RT610_OK &&
              tdRep.freedChannels == 2u && tdRep.pinnedChannels == 0u &&
              tdRep.freedBuffers == 4u && tdRep.pinnedBuffers == 0u &&
              tdRep.virtualMemFreed && tdRep.coreFreed && !rt->coreReady);
    // Verify exact reverse order of the first 5 channel FREE RPCs (after the 1 unregistered buffer).
    checkBool("teardown freed Compute (C7C0->C56F->GR0 TSG) before Copy (C7B5->C56F) before buffers & core",
              rm.freedHandles.size() == 16u &&
              rm.freedHandles[1] == compCfg.hComputeObj &&
              rm.freedHandles[2] == compCfg.hChannel &&
              rm.freedHandles[3] == compCfg.hComputeTsg &&
              rm.freedHandles[4] == ceCfg.hCopyEngine &&
              rm.freedHandles[5] == ceCfg.hChannel &&
              rm.freedHandles[10] == rt->hVirtualMem &&
              rm.freedHandles[15] == coreCfg.hClient);
}

static void testFaultQuarantinePreservedThroughTeardown()
{
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    auto rt = std::make_unique<NVGa107GpuRuntime610>();
    FullRuntimeRmSim rm;
    nvGa107RuntimeInit610(rt.get(), &rm.initSession, 0xcaf00010u);
    rm.tracker = &rt->events;

    const auto rmIo = rm.io(true);
    const auto rmTiming = rm.timing();
    const auto rmBudget = FullRuntimeRmSim::budget();
    const NVGspRmBootstrap610Config coreCfg = {
        0xcaf00001u, 0xcaf00002u, 0xcaf00003u, 0xcaf00004u, 0xcaf00005u,
        7u, "ga107-rt", 0x000000ffffffffffull, 0u, false, true, nullptr
    };
    NVGspRmBootstrap610Result coreRes = {};
    nvGa107RuntimeBootstrapCore610(rt.get(), &rmIo, &rmTiming, &rmBudget,
        rm.shared.data(), static_cast<NVU32>(rm.shared.size()), &coreCfg, ws.get(), &coreRes, nullptr);

    NVU32 slots[5] = {};
    NVGspWprU64 vas[5] = {};
    NVGspMapToGpuVaResult610 mRes = {};
    const NVU32 sysFlags = nvGspMakeOs02Flags610(false, false, NV_GSP_OS02_COH_CACHED);
    for (NVU32 i = 0u; i < 5u; ++i) {
        const NVGspWprU64 p = 0x120000000ull + i * 0x100000ull;
        nvGa107RuntimeRegisterBuffer610(rt.get(), &rmIo, &rmTiming, &rmBudget,
            rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws->reqBuf, sizeof(ws->reqBuf),
            ws.get(), NV_GSP_RM_CLASS_MEMORY_LIST_SYSTEM, sysFlags, 0x10000ull, &p, 1u, 0u, 0ull,
            &slots[i], &vas[i], &mRes);
    }
    const NVGspCeChannel610Config ceCfg = {
        0xcaf00021u, 0xcaf00022u, 0u, 0u, rt->buffers[0].mapping.hMemory,
        0x100000000ull, 64u, 0ull, 0u, 7u, true, true, true, true
    };
    NVGspCeChannel610Result ceRes = {};
    nvGa107RuntimeBringupCopyChannel610(rt.get(), &rmIo, &rmTiming, &rmBudget,
        rm.shared.data(), static_cast<NVU32>(rm.shared.size()), &ceCfg, ws.get(), &ceRes);
    const NVAmpereComputeChannelConfig610 compCfg = {
        0xcaf00031u, 0xcaf00032u, 0xcaf00033u, 0u, 0u, rt->buffers[0].mapping.hMemory,
        0x200000000ull, 64u, 0ull, 7u, true, true, true, true
    };
    NVAmpereComputeBringupResult610 compRes = {};
    nvGa107RuntimeBringupComputeChannel610(rt.get(), &rmIo, &rmTiming, &rmBudget,
        rm.shared.data(), static_cast<NVU32>(rm.shared.size()), &compCfg, ws.get(), &compRes);

    // Stall Copy-Engine -> times out, poisons CE channel AND quarantines slots 0..3 (leaving slot 4 clean!).
    EngineHwSim ceHw;
    ceHw.stall = true;
    const auto ceIo = ceHw.io(true);
    const auto ceTiming = ceHw.timing();
    const auto hwBudget = EngineHwSim::budget();
    NVGspCeSubmitResult610 subRes = {};
    checkBool("stalled CE copy returns ERR_SUBMIT and quarantines all 4 referenced buffer slots",
              nvGa107RuntimeCopyBuffers610(rt.get(), &ceIo, &ceTiming, &hwBudget,
                  slots[0], 0ull, slots[1], 0ull, 0x1000u,
                  slots[2], 0u, slots[3], 0ull, &subRes) == NV_RT610_ERR_SUBMIT &&
              rt->ceSubmit.faulted &&
              rt->buffers[0].quarantined && rt->buffers[1].quarantined &&
              rt->buffers[2].quarantined && rt->buffers[3].quarantined &&
              !rt->buffers[4].quarantined);

    // Attempting to unregister a quarantined buffer must be refused!
    NVGspRmTeardown610Result bufTd = {};
    checkBool("unregistering a quarantined buffer is refused with ERR_QUARANTINED",
              nvGa107RuntimeUnregisterBuffer610(rt.get(), &rmIo, &rmTiming, &rmBudget,
                  rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(), slots[0], &bufTd) == NV_RT610_ERR_QUARANTINED);

    // Runtime teardown frees clean Compute channel & clean slot 4 while PINNING CE channel, slots 0..3, hVirtualMem, & core!
    NVGa107RuntimeTeardownReport610 tdRep = {};
    checkBool("faulted teardown frees clean compute channel & slot 4 while pinning CE + 4 quarantined buffers + core",
              nvGa107RuntimeTeardown610(rt.get(), &rmIo, &rmTiming, &rmBudget,
                  rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(), &tdRep) == NV_RT610_ERR_QUARANTINED &&
              tdRep.freedChannels == 1u && tdRep.pinnedChannels == 1u &&
              tdRep.freedBuffers == 1u && tdRep.pinnedBuffers == 4u &&
              !tdRep.virtualMemFreed && !tdRep.coreFreed);

    // Edge cases: bad slot index, null args, dry teardown, and range overflow helper.
    checkBool("out-of-range buffer slot refused with ERR_BAD_SLOT",
              nvGa107RuntimeUnregisterBuffer610(rt.get(), &rmIo, &rmTiming, &rmBudget,
                  rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(), 99u, &bufTd) == NV_RT610_ERR_BAD_SLOT);
    const auto rmDry = rm.io(false);
    checkBool("dry runtime teardown returns DISABLED cleanly",
              nvGa107RuntimeTeardown610(rt.get(), &rmDry, &rmTiming, &rmBudget,
                  rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(), &tdRep) == NV_RT610_DISABLED);
    checkBool("range helper rejects 0 bytes and 64-bit wraparound",
              !nvGa107RuntimeRangeFits610(4096ull, 0ull, 0ull) &&
              !nvGa107RuntimeRangeFits610(4096ull, ~0ull - 16ull, 32ull) &&
              nvGa107RuntimeRangeFits610(4096ull, 4092ull, 4ull));
    checkBool("uninitialized runtime refuses bootstrap cleanly",
              ([&]() {
                  auto empty = std::make_unique<NVGa107GpuRuntime610>();
                  NVGspRmBootstrap610Result r = {};
                  return nvGa107RuntimeBootstrapCore610(empty.get(), &rmIo, &rmTiming, &rmBudget,
                      rm.shared.data(), static_cast<NVU32>(rm.shared.size()), &coreCfg, ws.get(), &r, nullptr) == NV_RT610_ERR_STATE;
              })());
    checkBool("uninitialized runtime teardown is an OK no-op",
              ([&]() {
                  auto empty = std::make_unique<NVGa107GpuRuntime610>();
                  NVGa107RuntimeTeardownReport610 r = {};
                  return nvGa107RuntimeTeardown610(empty.get(), &rmIo, &rmTiming, &rmBudget,
                      rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(), &r) == NV_RT610_OK;
              })());
}

int main()
{
    testCleanFullRuntimeLifecycle();
    testFaultQuarantinePreservedThroughTeardown();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
