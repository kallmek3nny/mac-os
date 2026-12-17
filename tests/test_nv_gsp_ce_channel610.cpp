// SPDX-License-Identifier: MIT
// Host-only verification of NVGspCeChannel610.hpp:
//   - 610.57.04 memory alloc (128 B), MAP_MEMORY_DMA (56 B), UNMAP_MEMORY_DMA (48 B),
//     NV_CHANNEL_ALLOC_PARAMS (376 B), BIND (4 B), and WORK_SUBMIT_TOKEN (4 B) codecs
//   - Live Copy-Engine channel bring-up (0xc56f -> 0xc7b5 -> BIND -> SCHEDULE -> TOKEN)
//   - Direct handoff into NVAmpereSubmit.hpp + NVAmpereChannel.hpp copy enqueue plan
//   - Partial failure handling and strict reverse-order teardown.
#include "NVGspCeChannel610.hpp"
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

static bool checkStatus(const char *label, NVGspRm610Status got, NVGspRm610Status want)
{
    ++gChecks;
    if (got != want) {
        ++gFailures;
        std::printf("FAIL: %s got=%s want=%s\n", label,
                    nvGspRm610StatusName(got), nvGspRm610StatusName(want));
        return false;
    }
    return true;
}

static NVU32 get32(const unsigned char *p)
{
    return (NVU32)p[0] | ((NVU32)p[1] << 8) | ((NVU32)p[2] << 16) | ((NVU32)p[3] << 24);
}

static NVGspWprU64 get64(const unsigned char *p)
{
    return (NVGspWprU64)get32(p) | ((NVGspWprU64)get32(p + 4u) << 32);
}

static void put32(unsigned char *p, NVU32 v)
{
    for (unsigned i = 0; i < 4; ++i) p[i] = static_cast<unsigned char>(v >> (8u * i));
}

static void put64(unsigned char *p, NVGspWprU64 v)
{
    put32(p, static_cast<NVU32>(v & 0xffffffffull));
    put32(p + 4u, static_cast<NVU32>(v >> 32));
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

struct CeOpLog {
    NVU32 rpcFn;
    NVU32 hClassOrCmd;
    NVU32 hObject;
    std::vector<unsigned char> payload;
};

struct CeServerSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session session = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u;
    NVU32 rxProducer = 1u;
    NVU32 rxNextTransport = 1u;
    NVGspWprU64 now = 20000u;
    NVU32 ioCount = 0u;

    std::vector<CeOpLog> ops;
    std::vector<NVU32> freedHandles;
    NVGspWprU64 mappedGpuVaReply = 0x0000001040000000ull;
    NVU32 workSubmitTokenReply = 0x000001a7u;
    NVU32 failAllocClass = 0u;
    NVU32 failCtrlCmd = 0u;
    NVU32 mapRmStatus = 0u;
    NVU32 unmapRmStatus = 0u;

    CeServerSim()
    {
        nvGspBuildQueuePlan610(0u, &layout);
        shared.assign(layout.sharedBytes, 0u);
        NVGspBootCompletionResult comp = {};
        comp.status = NV_GSP_COMPLETION_OBSERVED_INIT_DONE;
        comp.stage = NV_GSP_COMPLETION_END;
        comp.clockCalls = 4u;
        comp.lastClockSample = 19000u;
        comp.sentRpcCount = 2u;
        comp.txWritePtr = 2u;
        comp.nextTxTransportSequence = 2u;
        comp.rxMessageCount = (layout.statusQueueBytes - 4096u) / 4096u;
        comp.rxHeaderOffset = 32u;
        comp.rxEntryOffset = 4096u;
        comp.rxReadPtr = 1u;
        comp.nextRxTransportSequence = 1u;
        comp.statusLinked = comp.initDoneObserved = comp.initDoneSuccessful = comp.initDoneConsumed = true;
        nvGspRpc610InitFromCompletion(&layout, &comp, &session);
        put32(shared.data() + layout.commandQueueOffset + 16u, session.txWritePtr);
        put32(shared.data() + layout.commandQueueOffset + NV_GSP_MSGQ_RX_HEADER_OFFSET, session.rxReadPtr);
        put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
        put32(shared.data() + layout.statusQueueOffset + session.rxHeaderOffset, gspTxReadPtr);
    }

    void enqueueRx(const std::vector<unsigned char> &raw)
    {
        const NVU32 elements = static_cast<NVU32>(raw.size()) / 4096u;
        for (NVU32 e = 0u; e < elements; ++e) {
            const NVU32 slot = (rxProducer + e) % session.rxMessageCount;
            const NVU32 off = layout.statusQueueOffset + session.rxEntryOffset + slot * 4096u;
            std::memcpy(shared.data() + off, raw.data() + e * 4096u, 4096u);
        }
        rxProducer = (rxProducer + elements) % session.rxMessageCount;
        put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
    }

    void processTx()
    {
        const NVU32 hostWp = get32(shared.data() + layout.commandQueueOffset + 16u);
        while (gspTxReadPtr != hostWp) {
            const NVU32 firstOff = layout.commandQueueOffset + session.txEntryOffset + gspTxReadPtr * 4096u;
            const NVU32 rpcBytes = get32(shared.data() + firstOff + 24u);
            const NVU32 elements = (16u + rpcBytes + 4095u) / 4096u;
            std::vector<unsigned char> linear(elements * 4096u, 0u);
            for (NVU32 e = 0u; e < elements; ++e) {
                const NVU32 slot = (gspTxReadPtr + e) % session.txMessageCount;
                const NVU32 off = layout.commandQueueOffset + session.txEntryOffset + slot * 4096u;
                std::memcpy(linear.data() + e * 4096u, shared.data() + off, 4096u);
            }
            gspTxReadPtr = (gspTxReadPtr + elements) % session.txMessageCount;
            put32(shared.data() + layout.statusQueueOffset + session.rxHeaderOffset, gspTxReadPtr);

            const NVU32 fn = get32(linear.data() + 28u);
            const NVU32 seq = get32(linear.data() + 40u);
            const std::vector<unsigned char> payload(linear.data() + 48u, linear.data() + 16u + rpcBytes);
            std::vector<unsigned char> reply = payload;

            if (fn == NV_GSP_RPC610_FN_GSP_RM_ALLOC) {
                const NVU32 hObj = get32(payload.data() + 8u);
                const NVU32 hCls = get32(payload.data() + 12u);
                ops.push_back({fn, hCls, hObj, payload});
                put32(reply.data() + 16u, (failAllocClass && hCls == failAllocClass) ? 0x22u : 0u);
                enqueueRx(buildWireRecord(fn, seq, rxNextTransport++, 0u, reply));
            } else if (fn == NV_GSP_RPC610_FN_GSP_RM_CONTROL) {
                const NVU32 hObj = get32(payload.data() + 4u);
                const NVU32 cmd = get32(payload.data() + 8u);
                ops.push_back({fn, cmd, hObj, payload});
                put32(reply.data() + 12u, (failCtrlCmd && cmd == failCtrlCmd) ? 0x33u : 0u);
                if (cmd == NV_GSP_RM_CTRL_CMD_GET_WORK_SUBMIT_TOKEN && reply.size() >= 44u)
                    put32(reply.data() + 40u, workSubmitTokenReply);
                enqueueRx(buildWireRecord(fn, seq, rxNextTransport++, 0u, reply));
            } else if (fn == NV_GSP_RPC610_FN_MAP_MEMORY_DMA) {
                ops.push_back({fn, 0u, get32(payload.data() + 12u), payload});
                put64(reply.data() + 40u, mappedGpuVaReply);
                put32(reply.data() + 48u, mapRmStatus);
                enqueueRx(buildWireRecord(fn, seq, rxNextTransport++, 0u, reply));
            } else if (fn == NV_GSP_RPC610_FN_UNMAP_MEMORY_DMA) {
                ops.push_back({fn, 0u, get32(payload.data() + 12u), payload});
                put32(reply.data() + 40u, unmapRmStatus);
                enqueueRx(buildWireRecord(fn, seq, rxNextTransport++, 0u, reply));
            } else if (fn == NV_GSP_RPC610_FN_FREE) {
                const NVU32 hObj = get32(payload.data() + 8u);
                ops.push_back({fn, 0u, hObj, payload});
                freedHandles.push_back(hObj);
                put32(reply.data() + 12u, 0u);
                enqueueRx(buildWireRecord(fn, seq, rxNextTransport++, 0u, reply));
            }
        }
    }

    static NVU32 write32(void *ctx, NVU32, NVU32)
    {
        auto &s = *static_cast<CeServerSim *>(ctx);
        ++s.ioCount;
        s.processTx();
        return 0u;
    }
    static NVU32 readQueue(void *ctx, const unsigned char *b, NVU32 off, unsigned char *dst, NVU32 n, NVU32 *d)
    {
        ++static_cast<CeServerSim *>(ctx)->ioCount;
        std::memcpy(dst, b + off, n);
        *d = n;
        return 0u;
    }
    static NVU32 writeQueue(void *ctx, unsigned char *b, NVU32 off, const unsigned char *src, NVU32 n, NVU32 *d)
    {
        ++static_cast<CeServerSim *>(ctx)->ioCount;
        std::memcpy(b + off, src, n);
        *d = n;
        return 0u;
    }
    static NVU32 fence(void *ctx, NVGspBootCompletionFence) { ++static_cast<CeServerSim *>(ctx)->ioCount; return 0u; }
    static NVU32 dispatchEvent(void *ctx, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { ++static_cast<CeServerSim *>(ctx)->ioCount; return 0u; }
    static NVU32 service(void *ctx, NVGspBootCompletionHealth *h) { ++static_cast<CeServerSim *>(ctx)->ioCount; *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *ctx, NVGspWprU64 *out) { *out = static_cast<CeServerSim *>(ctx)->now; return true; }
    static void delayUs(void *ctx, NVU32 us) { static_cast<CeServerSim *>(ctx)->now += us; }

    NVGspRpc610Io io(bool allowWrites = true) { return {write32, readQueue, writeQueue, fence, dispatchEvent, service, this, allowWrites}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {100u, 8u, 32u, 2000u, 20000000ull}; }
};

static NVGspRmCoreHandles610 makeCoreHandles()
{
    NVGspRmCoreHandles610 c = {};
    c.hClient = 0xcaf00001u;
    c.hDevice = 0xcaf00002u;
    c.hSubdevice = 0xcaf00003u;
    c.hVaspace = 0xcaf00004u;
    c.hCopyTsg = 0xcaf00005u;
    c.rootAllocated = c.deviceAllocated = c.subdeviceAllocated = c.vaspaceAllocated = c.copyTsgAllocated = true;
    return c;
}

static void testCodecsAndMapUnmapDma()
{
    unsigned char memBuf[NV_GSP_RM_MEMORY_ALLOC_PARAMS_BYTES] = {};
    const NVGspMemoryAlloc610Params mp = {0x1234u, 0u, 0x10u, 0x20u, 0x30u, 0x10000ull, 0x1000ull, 0ull, 0xcaf00004u};
    checkStatus("memory alloc params encoder succeeds",
                nvGspBuildMemoryAllocParams610(mp, memBuf), NV_GSP_RM610_OK);
    checkBool("memory alloc params match Clang LP64 NV_MEMORY_ALLOCATION_PARAMS offsets",
              get32(memBuf + 0u) == 0x1234u && get32(memBuf + 8u) == 0x10u &&
              get32(memBuf + 24u) == 0x20u && get32(memBuf + 28u) == 0x30u &&
              get64(memBuf + 64u) == 0x10000ull && get64(memBuf + 72u) == 0x1000ull &&
              get32(memBuf + 108u) == 0xcaf00004u);

    auto badAlign = mp;
    badAlign.alignment = 3000ull;
    checkStatus("non-power-of-two memory alignment refused",
                nvGspBuildMemoryAllocParams610(badAlign, memBuf), NV_GSP_RM610_ERR_ARGUMENT);

    unsigned char chBuf[NV_GSP_RM_CHANNEL_ALLOC_PARAMS_BYTES] = {};
    NVGspChannelAlloc610Input ch = {
        0x10u, 0x20u, 0x0000001000000000ull, 1024u, 0u,
        0xcaf00004u, 0xcaf00010u, 0x2000ull, nvGspRm610CopyEngineType(0u),
        0u, 0xcaf00005u, 77u
    };
    checkStatus("376-byte NV_CHANNEL_ALLOC_PARAMS encodes cleanly",
                nvGspBuildChannelAllocParams610(ch, chBuf), NV_GSP_RM610_OK);
    checkBool("NV_CHANNEL_ALLOC_PARAMS offsets match Clang LP64 layout",
              get64(chBuf + 8u) == 0x0000001000000000ull && get32(chBuf + 16u) == 1024u &&
              get32(chBuf + 28u) == 0xcaf00004u && get32(chBuf + 36u) == 0xcaf00010u &&
              get64(chBuf + 72u) == 0x2000ull && get32(chBuf + 136u) == 0x09u &&
              get32(chBuf + 248u) == 0xcaf00005u && get32(chBuf + 304u) == 77u);

    ch.gpFifoEntries = 300u; // non-power-of-two
    checkStatus("non-power-of-two gpFifoEntries refused",
                nvGspBuildChannelAllocParams610(ch, chBuf), NV_GSP_RM610_ERR_ARGUMENT);

    // Live MAP_MEMORY_DMA and UNMAP_MEMORY_DMA over NVGspRpc610Session.
    CeServerSim sim;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    const auto io = sim.io(true);
    const auto timing = sim.timing();
    const auto budget = CeServerSim::budget();
    const NVGspMapMemoryDma610Request mapReq = {
        0xcaf00001u, 0xcaf00002u, 0xcaf00004u, 0xcaf00020u,
        0ull, 0x10000ull, 0u, 0u, 0ull
    };
    NVGspWprU64 mappedVa = 0ull;
    NVU32 rmSt = ~0u;
    NVGspRpc610CallResult rpcRes = {};
    checkStatus("live MAP_MEMORY_DMA RPC succeeds",
                nvGspRmMapMemoryDma610(&sim.session, &io, &timing, &budget,
                                       sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                       ws.get(), &mapReq, &mappedVa, &rmSt, &rpcRes),
                NV_GSP_RM610_OK);
    checkBool("MAP_MEMORY_DMA returned GSP-assigned GPU VA",
              mappedVa == sim.mappedGpuVaReply && rmSt == 0u &&
              sim.ops.size() == 1u && sim.ops[0].rpcFn == NV_GSP_RPC610_FN_MAP_MEMORY_DMA);

    const NVGspUnmapMemoryDma610Request unmapReq = {
        0xcaf00001u, 0xcaf00002u, 0xcaf00004u, 0xcaf00020u, 0u, mappedVa, 0x10000ull
    };
    checkStatus("live UNMAP_MEMORY_DMA RPC succeeds",
                nvGspRmUnmapMemoryDma610(&sim.session, &io, &timing, &budget,
                                         sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                         ws.get(), &unmapReq, &rmSt, &rpcRes),
                NV_GSP_RM610_OK);
    checkBool("UNMAP_MEMORY_DMA completed cleanly",
              rmSt == 0u && sim.ops.size() == 2u && sim.ops[1].rpcFn == NV_GSP_RPC610_FN_UNMAP_MEMORY_DMA);

    // Dry mode refuses MAP_MEMORY_DMA with zero IO.
    const auto ioDry = sim.io(false);
    const NVU32 before = sim.ioCount;
    checkStatus("dry MAP_MEMORY_DMA returns DISABLED",
                nvGspRmMapMemoryDma610(&sim.session, &ioDry, &timing, &budget,
                                       sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                       ws.get(), &mapReq, &mappedVa, &rmSt, &rpcRes),
                NV_GSP_RM610_DISABLED);
    checkBool("dry MAP_MEMORY_DMA issued zero callbacks", sim.ioCount == before);
}

static void testChannelBringupCopyEnqueueAndTeardown()
{
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    const auto core = makeCoreHandles();
    const auto budget = CeServerSim::budget();
    const NVGspCeChannel610Config cfg = {
        0xcaf00011u, 0xcaf00012u, 0u, 0u, 0xcaf00010u,
        0x0000001000000000ull, 1024u, 0x0ull, 0u, 42u,
        true, true, true, true
    };

    // 1. Missing TSG precondition or duplicate handle refused before IO.
    {
        CeServerSim sim;
        auto badCore = core;
        badCore.copyTsgAllocated = false;
        const auto io = sim.io(true);
        const auto timing = sim.timing();
        NVGspCeChannel610Result res = {};
        checkStatus("missing TSG refused before IO",
                    nvGspBringupGa107CeChannel610(&sim.session, &io, &timing, &budget,
                                                  sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                                  &badCore, &cfg, ws.get(), &res),
                    NV_GSP_RM610_ERR_ARGUMENT);
        auto dupCfg = cfg;
        dupCfg.hChannel = core.hDevice;
        checkStatus("channel handle colliding with core handle refused",
                    nvGspBringupGa107CeChannel610(&sim.session, &io, &timing, &budget,
                                                  sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                                  &core, &dupCfg, ws.get(), &res),
                    NV_GSP_RM610_ERR_ARGUMENT);
        checkBool("preflight refusals made zero callbacks", sim.ioCount == 0u);
    }

    // 2. Dry mode refuses with zero IO.
    {
        CeServerSim sim;
        const auto ioDry = sim.io(false);
        const auto timing = sim.timing();
        NVGspCeChannel610Result res = {};
        checkStatus("dry CE channel bring-up returns DISABLED",
                    nvGspBringupGa107CeChannel610(&sim.session, &ioDry, &timing, &budget,
                                                  sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                                  &core, &cfg, ws.get(), &res),
                    NV_GSP_RM610_DISABLED);
        checkBool("dry bring-up made zero callbacks", sim.ioCount == 0u && !res.channel.channelAllocated);
    }

    // 3. Partial failure at AMPERE_DMA_COPY_B alloc leaves only channel allocated;
    //    teardown frees ONLY hChannel.
    {
        CeServerSim sim;
        sim.failAllocClass = NV_GSP_RM_CLASS_AMPERE_DMA_COPY_B;
        const auto io = sim.io(true);
        const auto timing = sim.timing();
        NVGspCeChannel610Result res = {};
        checkStatus("CE object alloc failure stops at ALLOC_CE",
                    nvGspBringupGa107CeChannel610(&sim.session, &io, &timing, &budget,
                                                  sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                                  &core, &cfg, ws.get(), &res),
                    NV_GSP_RM610_ERR_RM_STATUS);
        checkBool("partial state marks channel allocated and CE not allocated",
                  res.stage == NV_GSP_CE_CH_STAGE_ALLOC_CE &&
                  res.channel.channelAllocated && !res.channel.copyEngineAllocated);

        NVGspRmTeardown610Result td = {};
        checkStatus("partial teardown succeeds",
                    nvGspTeardownGa107CeChannel610(&sim.session, &io, &timing, &budget,
                                                   sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                                   &res.channel, ws.get(), &td),
                    NV_GSP_RM610_OK);
        checkBool("partial teardown freed only hChannel",
                  td.freedCount == 1u && td.remainingCount == 0u &&
                  sim.freedHandles.size() == 1u && sim.freedHandles[0] == cfg.hChannel);
    }

    // 4. Full CE channel bring-up -> NVAmpereSubmit copy enqueue plan -> reverse teardown!
    {
        CeServerSim sim;
        const auto io = sim.io(true);
        const auto timing = sim.timing();
        NVGspCeChannel610Result res = {};
        checkStatus("full GA107 CE channel bring-up succeeds through work-submit token",
                    nvGspBringupGa107CeChannel610(&sim.session, &io, &timing, &budget,
                                                  sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                                  &core, &cfg, ws.get(), &res),
                    NV_GSP_RM610_OK);
        checkBool("exact 5-step OpenRM CE channel bring-up sequence and submitReady handoff",
                  res.stage == NV_GSP_CE_CH_STAGE_COMPLETE &&
                  res.readinessVerdict == NV_CHANNEL_READY_OK &&
                  res.channel.readiness.submitReady &&
                  res.channel.workSubmitToken == sim.workSubmitTokenReply &&
                  sim.ops.size() == 5u &&
                  sim.ops[0].hClassOrCmd == NV_GSP_RM_CLASS_AMPERE_CHANNEL_GPFIFO_A &&
                  sim.ops[1].hClassOrCmd == NV_GSP_RM_CLASS_AMPERE_DMA_COPY_B &&
                  sim.ops[2].hClassOrCmd == NV_GSP_RM_CTRL_CMD_GPFIFO_BIND &&
                  sim.ops[3].hClassOrCmd == NV_GSP_RM_CTRL_CMD_GPFIFO_SCHEDULE &&
                  sim.ops[4].hClassOrCmd == NV_GSP_RM_CTRL_CMD_GET_WORK_SUBMIT_TOKEN);

        // Plan a real 4096-byte Ampere Copy-Engine DMA transfer into coherent sysmem!
        NVGspCeCopySubmitPlan610 plan = {};
        checkStatus("copy enqueue planner bridges CE channel state directly into NVAmpereSubmit",
                    nvGspPlanCeChannelCopy610(&res.channel,
                                              0x0000001010000000ull, // src GPU VA
                                              0x0000001020000000ull, // dst peer/coherent DMA
                                              4096u,
                                              0x0000001030000000ull, // pushbuffer GPU VA
                                              0u, 0u, &plan),
                    NV_GSP_RM610_OK);
        checkBool("copy enqueue plan produced 14-dword C7B5 pushbuffer, GPFIFO slot 0, and token",
                  plan.submission.pushDwords == NV_SUBMIT_COPY_PUSH_DWORDS &&
                  plan.submission.push[1] == NV_GSP_RM_CLASS_AMPERE_DMA_COPY_B &&
                  plan.ringWrite.slot == 0u && plan.ringWrite.newGpPut == 1u &&
                  plan.ringWrite.entry == plan.submission.gpfifoEntry &&
                  plan.workSubmitToken == sim.workSubmitTokenReply);

        // Full ring refusal (cpuPut == 1023, gpuGet == 0 -> sentinel full).
        checkStatus("full GPFIFO ring refused with ERR_SIZE",
                    nvGspPlanCeChannelCopy610(&res.channel,
                                              0x0000001010000000ull,
                                              0x0000001020000000ull,
                                              4096u,
                                              0x0000001030000000ull,
                                              1023u, 0u, &plan),
                    NV_GSP_RM610_ERR_SIZE);

        // Reverse-order teardown: hCopyEngine -> hChannel!
        NVGspRmTeardown610Result td = {};
        checkStatus("full CE channel reverse teardown succeeds",
                    nvGspTeardownGa107CeChannel610(&sim.session, &io, &timing, &budget,
                                                   sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                                   &res.channel, ws.get(), &td),
                    NV_GSP_RM610_OK);
        checkBool("teardown freed hCopyEngine then hChannel and cleared readiness",
                  td.freedCount == 2u && td.remainingCount == 0u &&
                  !res.channel.copyEngineAllocated && !res.channel.channelAllocated &&
                  !res.channel.readiness.submitReady &&
                  sim.freedHandles.size() == 2u &&
                  sim.freedHandles[0] == cfg.hCopyEngine &&
                  sim.freedHandles[1] == cfg.hChannel);
    }
}

int main()
{
    testCodecsAndMapUnmapDma();
    testChannelBringupCopyEnqueueAndTeardown();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
