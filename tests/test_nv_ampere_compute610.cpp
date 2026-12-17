// SPDX-License-Identifier: MIT
// Host-only verification of NVAmpereCompute610.hpp:
//   - AMPERE_COMPUTE_B (0xC7C0) context-init, I2M inline upload, and fenced QMD
//     PCAS dispatch pushbuffer encoders
//   - 610.57.04 Compute channel bring-up (GR0 TSG -> C56F -> C7C0 -> BIND ->
//     SCHEDULE -> TOKEN -> submitReady) and strict reverse-order teardown
//   - Executable fenced compute QMD dispatch + semaphore completion & quarantine.
#include "NVAmpereCompute610.hpp"
#include <cstdio>
#include <cstring>
#include <memory>
#include <string>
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

static void put32(unsigned char *p, NVU32 v)
{
    for (unsigned i = 0; i < 4; ++i) p[i] = static_cast<unsigned char>(v >> (8u * i));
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

struct ComputeRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session session = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 10000u;
    NVU32 ioCount = 0u;
    NVU32 tokenReply = 0x00000511u;
    NVU32 failAllocClass = 0u;
    std::vector<NVU32> classesOrCmds;
    std::vector<NVU32> freedHandles;

    ComputeRmSim()
    {
        nvGspBuildQueuePlan610(0u, &layout);
        shared.assign(layout.sharedBytes, 0u);
        NVGspBootCompletionResult comp = {};
        comp.status = NV_GSP_COMPLETION_OBSERVED_INIT_DONE;
        comp.stage = NV_GSP_COMPLETION_END;
        comp.clockCalls = 4u;
        comp.lastClockSample = 9000u;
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
        const NVU32 elems = static_cast<NVU32>(raw.size()) / 4096u;
        for (NVU32 e = 0u; e < elems; ++e) {
            const NVU32 slot = (rxProducer + e) % session.rxMessageCount;
            std::memcpy(shared.data() + layout.statusQueueOffset + session.rxEntryOffset + slot * 4096u,
                        raw.data() + e * 4096u, 4096u);
        }
        rxProducer = (rxProducer + elems) % session.rxMessageCount;
        put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
    }

    void processTx()
    {
        const NVU32 hostWp = get32(shared.data() + layout.commandQueueOffset + 16u);
        while (gspTxReadPtr != hostWp) {
            const NVU32 firstOff = layout.commandQueueOffset + session.txEntryOffset + gspTxReadPtr * 4096u;
            const NVU32 rpcBytes = get32(shared.data() + firstOff + 24u);
            const NVU32 elems = (16u + rpcBytes + 4095u) / 4096u;
            std::vector<unsigned char> linear(elems * 4096u, 0u);
            for (NVU32 e = 0u; e < elems; ++e) {
                const NVU32 slot = (gspTxReadPtr + e) % session.txMessageCount;
                std::memcpy(linear.data() + e * 4096u,
                            shared.data() + layout.commandQueueOffset + session.txEntryOffset + slot * 4096u, 4096u);
            }
            gspTxReadPtr = (gspTxReadPtr + elems) % session.txMessageCount;
            put32(shared.data() + layout.statusQueueOffset + session.rxHeaderOffset, gspTxReadPtr);

            const NVU32 fn = get32(linear.data() + 28u);
            const NVU32 seq = get32(linear.data() + 40u);
            const std::vector<unsigned char> payload(linear.data() + 48u, linear.data() + 16u + rpcBytes);
            std::vector<unsigned char> reply = payload;
            if (fn == NV_GSP_RPC610_FN_GSP_RM_ALLOC) {
                const NVU32 hCls = get32(payload.data() + 12u);
                classesOrCmds.push_back(hCls);
                put32(reply.data() + 16u, (failAllocClass && hCls == failAllocClass) ? 0x44u : 0u);
                enqueueRx(buildWireRecord(fn, seq, rxNextTransport++, 0u, reply));
            } else if (fn == NV_GSP_RPC610_FN_GSP_RM_CONTROL) {
                const NVU32 cmd = get32(payload.data() + 8u);
                classesOrCmds.push_back(cmd);
                put32(reply.data() + 12u, 0u);
                if (cmd == NV_GSP_RM_CTRL_CMD_GET_WORK_SUBMIT_TOKEN && reply.size() >= 44u)
                    put32(reply.data() + 40u, tokenReply);
                enqueueRx(buildWireRecord(fn, seq, rxNextTransport++, 0u, reply));
            } else if (fn == NV_GSP_RPC610_FN_FREE) {
                freedHandles.push_back(get32(payload.data() + 8u));
                put32(reply.data() + 12u, 0u);
                enqueueRx(buildWireRecord(fn, seq, rxNextTransport++, 0u, reply));
            }
        }
    }

    static NVU32 write32(void *ctx, NVU32, NVU32) { auto &s = *static_cast<ComputeRmSim *>(ctx); ++s.ioCount; s.processTx(); return 0u; }
    static NVU32 readQueue(void *ctx, const unsigned char *b, NVU32 off, unsigned char *dst, NVU32 n, NVU32 *d) { ++static_cast<ComputeRmSim *>(ctx)->ioCount; std::memcpy(dst, b + off, n); *d = n; return 0u; }
    static NVU32 writeQueue(void *ctx, unsigned char *b, NVU32 off, const unsigned char *src, NVU32 n, NVU32 *d) { ++static_cast<ComputeRmSim *>(ctx)->ioCount; std::memcpy(b + off, src, n); *d = n; return 0u; }
    static NVU32 fence(void *ctx, NVGspBootCompletionFence) { ++static_cast<ComputeRmSim *>(ctx)->ioCount; return 0u; }
    static NVU32 dispatchEvent(void *ctx, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { ++static_cast<ComputeRmSim *>(ctx)->ioCount; return 0u; }
    static NVU32 service(void *ctx, NVGspBootCompletionHealth *h) { ++static_cast<ComputeRmSim *>(ctx)->ioCount; *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *ctx, NVGspWprU64 *out) { *out = static_cast<ComputeRmSim *>(ctx)->now; return true; }
    static void delayUs(void *ctx, NVU32 us) { static_cast<ComputeRmSim *>(ctx)->now += us; }
    NVGspRpc610Io io(bool w = true) { return {write32, readQueue, writeQueue, fence, dispatchEvent, service, this, w}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {100u, 8u, 32u, 2000u, 20000000ull}; }
};

struct ComputeHwSim {
    NVU32 gpGet = 0u, gpPut = 0u, sem = 0u, targetPayload = 0u;
    NVU32 doorbellReg = 0u, doorbellVal = ~0u;
    bool neverComplete = false;
    NVGspWprU64 now = 30000u;
    std::string trace;

    static NVU32 readUserd(void *ctx, NVU32 off, NVU32 *v) { auto &s = *static_cast<ComputeHwSim *>(ctx); s.trace += "R"; if (off != 0x88u) return 1u; *v = s.gpGet; return 0u; }
    static NVU32 writeUserd(void *ctx, NVU32 off, NVU32 v) { auto &s = *static_cast<ComputeHwSim *>(ctx); s.trace += "U"; if (off != 0x8cu) return 1u; s.gpPut = v; return 0u; }
    static NVU32 writePush(void *ctx, NVU32, const NVU32 *dw, NVU32 n)
    {
        auto &s = *static_cast<ComputeHwSim *>(ctx);
        s.trace += "P";
        if (n == NV_C7C0_QMD_DISPATCH_PUSH_DWORDS) s.targetPayload = dw[11];
        else if (n == NV_C7C0_FENCED_INIT_PUSH_DWORDS) s.targetPayload = dw[20];
        return 0u;
    }
    static NVU32 writeGp(void *ctx, NVU32, NVGspWprU64) { static_cast<ComputeHwSim *>(ctx)->trace += "G"; return 0u; }
    static NVU32 readSem(void *ctx, NVU32 *v)
    {
        auto &s = *static_cast<ComputeHwSim *>(ctx);
        s.trace += "M";
        if (!s.neverComplete) { s.sem = s.targetPayload; s.gpGet = s.gpPut; }
        *v = s.sem;
        return 0u;
    }
    static NVU32 fence(void *ctx, NVGspBootCompletionFence k) { static_cast<ComputeHwSim *>(ctx)->trace += (k == NV_GSP_COMPLETION_FENCE_STORE) ? "S" : "F"; return 0u; }
    static NVU32 write32(void *ctx, NVU32 r, NVU32 v) { auto &s = *static_cast<ComputeHwSim *>(ctx); s.trace += "D"; s.doorbellReg = r; s.doorbellVal = v; return 0u; }
    static bool nowUs(void *ctx, NVGspWprU64 *out) { *out = static_cast<ComputeHwSim *>(ctx)->now; return true; }
    static void delayUs(void *ctx, NVU32 us) { static_cast<ComputeHwSim *>(ctx)->now += us; }
    NVGspCeSubmitIo610 io(bool w = true) { return {readUserd, writeUserd, writePush, writeGp, readSem, fence, write32, this, w}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspCeSubmitBudget610 budget() { return {100u, 1000u, 16u, 10000000ull}; }
};

static void testComputeEncoders()
{
    const NVAmpereComputeInitConfig initCfg = {
        0x0000001000000000ull, 0x0000002000000000ull, 0x0000003000000000ull,
        0x100000ull, 16u, 0u
    };
    NVAmpereComputeInitPushPlan initPlan = {};
    checkBool("C7C0 context init push encodes 17 dwords with SM 8.6 SPA version",
              nvAmpereComputePlanInitPush(&initCfg, 0x0000000800000000ull, &initPlan) == NV_GSP_RM610_OK &&
              initPlan.pushDwords == NV_C7C0_INIT_PUSH_DWORDS &&
              initPlan.push[1] == NV_GSP_RM_CLASS_AMPERE_COMPUTE_B &&
              initPlan.push[3] == NV_C7C0_SPA_VERSION_GA107_SM86 &&
              initPlan.push[16] == 16u);

    auto badInit = initCfg;
    badInit.maxSmCount = 0u;
    checkBool("zero maxSmCount refused",
              nvAmpereComputePlanInitPush(&badInit, 0x0000000800000000ull, &initPlan) == NV_GSP_RM610_ERR_ARGUMENT);

    // Inline upload (64-dword = 256-byte QMD upload via LOAD_INLINE_DATA).
    NVU32 qmdWords[64] = {};
    for (NVU32 i = 0u; i < 64u; ++i) qmdWords[i] = 0xa5000000u | i;
    NVAmpereComputeInlineUploadPlan upPlan = {};
    checkBool("C7C0 I2M 256-byte QMD inline upload encodes cleanly",
              nvAmpereComputePlanInlineUpload(0x0000000900000000ull, qmdWords, 64u,
                                              0x0000000800001000ull, &upPlan) == NV_GSP_RM610_OK &&
              upPlan.pushDwords == NV_C7C0_I2M_HEADER_DWORDS + 64u &&
              upPlan.push[1] == 256u && upPlan.push[2] == 1u &&
              upPlan.push[6] == NV_C7C0_LAUNCH_DMA_I2M_PITCH_FLUSH &&
              upPlan.push[8] == 0xa5000000u && upPlan.push[71] == 0xa500003fu);
    checkBool("I2M upload overlapping pushbuffer refused",
              nvAmpereComputePlanInlineUpload(0x0000000800001000ull, qmdWords, 64u,
                                              0x0000000800001000ull, &upPlan) == NV_GSP_RM610_ERR_ARGUMENT);

    // Fenced QMD PCAS dispatch encoder.
    NVAmpereComputeDispatchPlan dispPlan = {};
    checkBool("C7C0 fenced QMD PCAS dispatch encodes 13 dwords + GPFIFO entry",
              nvAmpereComputePlanQmdDispatch(0x0000000900000100ull, 0x0000000800002000ull,
                                             0x0000000a00000000ull, 0x42u, &dispPlan) == NV_GSP_RM610_OK &&
              dispPlan.pushDwords == NV_C7C0_QMD_DISPATCH_PUSH_DWORDS &&
              dispPlan.push[1] == NV_GSP_RM_CLASS_AMPERE_COMPUTE_B &&
              dispPlan.push[3] == 0x09000001u && // qmdGpuVa >> 8
              dispPlan.push[5] == NV_C7C0_PCAS2_INVALIDATE_PREFETCH_COPY_SCHED &&
              dispPlan.push[11] == 0x42u &&
              dispPlan.push[12] == NV_C7C0_REPORT_SEMAPHORE_RELEASE_ONE_WORD);
    checkBool("unaligned QMD GPU VA (<256B aligned) refused",
              nvAmpereComputePlanQmdDispatch(0x0000000900000080ull, 0x0000000800002000ull,
                                             0x0000000a00000000ull, 1u, &dispPlan) == NV_GSP_RM610_ERR_ARGUMENT);
    checkBool("QMD VA overlapping semaphore VA refused",
              nvAmpereComputePlanQmdDispatch(0x0000000900000100ull, 0x0000000800002000ull,
                                             0x0000000900000110ull, 1u, &dispPlan) == NV_GSP_RM610_ERR_ARGUMENT);
}

static void testComputeChannelBringupDispatchAndTeardown()
{
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    NVGspRmCoreHandles610 core = {};
    core.hClient = 0xcaf00001u;
    core.hDevice = 0xcaf00002u;
    core.hSubdevice = 0xcaf00003u;
    core.hVaspace = 0xcaf00004u;
    core.hCopyTsg = 0xcaf00005u;
    core.rootAllocated = core.deviceAllocated = core.subdeviceAllocated = core.vaspaceAllocated = true;

    const NVAmpereComputeChannelConfig610 cfg = {
        0xcaf00031u, 0xcaf00032u, 0xcaf00033u, 0u, 0u, 0xcaf00030u,
        0x0000001000000000ull, 64u, 0ull, 88u,
        true, true, true, true
    };
    const auto rpcBudget = ComputeRmSim::budget();

    // 1. Dry bring-up returns DISABLED with zero IO.
    {
        ComputeRmSim sim;
        const auto ioDry = sim.io(false);
        const auto timing = sim.timing();
        NVAmpereComputeBringupResult610 res = {};
        checkBool("dry compute channel bring-up returns DISABLED with zero IO",
                  nvGspBringupGa107ComputeChannel610(&sim.session, &ioDry, &timing, &rpcBudget,
                                                     sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                                     &core, &cfg, ws.get(), &res) == NV_GSP_RM610_DISABLED &&
                  sim.ioCount == 0u && !res.channel.tsgAllocated);
    }

    // 2. Partial failure at 0xC7C0 leaves TSG + Channel allocated; reverse teardown frees only those 2.
    {
        ComputeRmSim sim;
        sim.failAllocClass = NV_GSP_RM_CLASS_AMPERE_COMPUTE_B;
        const auto io = sim.io(true);
        const auto timing = sim.timing();
        NVAmpereComputeBringupResult610 res = {};
        checkBool("0xC7C0 alloc failure stops cleanly at ALLOC_COMPUTE",
                  nvGspBringupGa107ComputeChannel610(&sim.session, &io, &timing, &rpcBudget,
                                                     sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                                     &core, &cfg, ws.get(), &res) == NV_GSP_RM610_ERR_RM_STATUS &&
                  res.channel.tsgAllocated && res.channel.channelAllocated && !res.channel.computeObjAllocated);
        NVGspRmTeardown610Result td = {};
        checkBool("partial compute teardown frees hChannel then hComputeTsg",
                  nvGspTeardownGa107ComputeChannel610(&sim.session, &io, &timing, &rpcBudget,
                                                      sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                                      &res.channel, ws.get(), &td) == NV_GSP_RM610_OK &&
                  td.freedCount == 2u && td.remainingCount == 0u &&
                  sim.freedHandles.size() == 2u &&
                  sim.freedHandles[0] == cfg.hChannel && sim.freedHandles[1] == cfg.hComputeTsg);
    }

    // 3. Full bring-up -> dry dispatch -> live fenced QMD dispatch -> timeout quarantine -> reverse teardown!
    {
        ComputeRmSim sim;
        const auto io = sim.io(true);
        const auto timing = sim.timing();
        NVAmpereComputeBringupResult610 res = {};
        checkBool("full compute channel bring-up succeeds in exact 6-step OpenRM order",
                  nvGspBringupGa107ComputeChannel610(&sim.session, &io, &timing, &rpcBudget,
                                                     sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                                     &core, &cfg, ws.get(), &res) == NV_GSP_RM610_OK &&
                  res.channel.readiness.submitReady && res.channel.workSubmitToken == sim.tokenReply &&
                  sim.classesOrCmds.size() == 6u &&
                  sim.classesOrCmds[0] == NV_GSP_RM_CLASS_KEPLER_CHANNEL_GROUP_A &&
                  sim.classesOrCmds[1] == NV_GSP_RM_CLASS_AMPERE_CHANNEL_GPFIFO_A &&
                  sim.classesOrCmds[2] == NV_GSP_RM_CLASS_AMPERE_COMPUTE_B &&
                  sim.classesOrCmds[3] == NV_GSP_RM_CTRL_CMD_GPFIFO_BIND &&
                  sim.classesOrCmds[4] == NV_GSP_RM_CTRL_CMD_GPFIFO_SCHEDULE &&
                  sim.classesOrCmds[5] == NV_GSP_RM_CTRL_CMD_GET_WORK_SUBMIT_TOKEN);

        NVGspCeSubmitState610 subState = {};
        nvGspCeSubmitStateInit610(&subState, 20000ull);
        ComputeHwSim hw;
        const auto hwBudget = ComputeHwSim::budget();
        const auto hwTiming = hw.timing();
        const NVAmpereComputeDispatchJob610 job = {
            0x0000000900000100ull, 0x0000000800002000ull, 0u, 0x0000000a00000000ull
        };

        NVAmpereComputeDispatchResult610 dRes = {};
        const auto hwDry = hw.io(false);
        checkBool("dry QMD compute dispatch returns DISABLED with zero IO",
                  nvAmpereComputeSubmitAndWait610(&res.channel, &subState, &hwDry, &hwTiming,
                                                  &hwBudget, &job, &dRes) == NV_CE_SUBMIT610_DISABLED &&
                  hw.trace.empty() && dRes.doorbellBar0Reg == 0x00B80090u);

        const auto hwLive = hw.io(true);
        // Submit one-time fenced C7C0 SM 8.6 context-init pushbuffer first (fence = 1)!
        const NVAmpereComputeInitJob610 initJob = {
            {0x0000001000000000ull, 0x0000002000000000ull, 0x0000003000000000ull, 0x100000ull, 16u, 0u},
            0x0000000800001000ull, 0u, 0x0000000a00000000ull
        };
        checkBool("live fenced C7C0 SM 8.6 context-init executes and completes fence 1",
                  nvAmpereComputeSubmitInitAndWait610(&res.channel, &subState, &hwLive, &hwTiming,
                                                      &hwBudget, &initJob, &dRes) == NV_CE_SUBMIT610_OBSERVED_COMPLETE &&
                  hw.trace == "RPSGSUSDFM" && dRes.observedFenceValue == 1ull && subState.completedJobs == 1ull);

        hw.trace.clear();
        checkBool("live fenced QMD compute dispatch completes fence 2 with exact barrier/doorbell sequence",
                  nvAmpereComputeSubmitAndWait610(&res.channel, &subState, &hwLive, &hwTiming,
                                                  &hwBudget, &job, &dRes) == NV_CE_SUBMIT610_OBSERVED_COMPLETE &&
                  hw.trace == "RPSGSUSDFM" && hw.doorbellReg == 0x00B80090u &&
                  hw.doorbellVal == sim.tokenReply && dRes.observedFenceValue == 2ull &&
                  !subState.obligations.retainTransferBuffers && !subState.faulted);

        // Stalled compute QMD times out, poisons channel, and quarantines all backing.
        hw.neverComplete = true;
        checkBool("stalled compute QMD times out and quarantines backing",
                  nvAmpereComputeSubmitAndWait610(&res.channel, &subState, &hwLive, &hwTiming,
                                                  &hwBudget, &job, &dRes) == NV_CE_SUBMIT610_ERR_TIMEOUT &&
                  subState.faulted && subState.obligations.quarantineChannel &&
                  subState.obligations.quarantineTransferBuffers);
        checkBool("poisoned compute channel refuses subsequent dispatch",
                  nvAmpereComputeSubmitAndWait610(&res.channel, &subState, &hwLive, &hwTiming,
                                                  &hwBudget, &job, &dRes) == NV_CE_SUBMIT610_ERR_FAULTED);

        // Full 3-handle reverse teardown: hComputeObj -> hChannel -> hComputeTsg!
        NVGspRmTeardown610Result td = {};
        checkBool("full compute reverse teardown frees 0xC7C0 -> 0xC56F -> TSG",
                  nvGspTeardownGa107ComputeChannel610(&sim.session, &io, &timing, &rpcBudget,
                                                      sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                                      &res.channel, ws.get(), &td) == NV_GSP_RM610_OK &&
                  td.freedCount == 3u && td.remainingCount == 0u &&
                  sim.freedHandles.size() == 3u &&
                  sim.freedHandles[0] == cfg.hComputeObj &&
                  sim.freedHandles[1] == cfg.hChannel &&
                  sim.freedHandles[2] == cfg.hComputeTsg);
    }
}

static void testExtraEdgeChecks()
{
    // Confirm handle collision with hCopyTsg is refused before IO.
    ComputeRmSim sim;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    NVGspRmCoreHandles610 core = {};
    core.hClient = 1u; core.hDevice = 2u; core.hSubdevice = 3u; core.hVaspace = 4u; core.hCopyTsg = 5u;
    core.rootAllocated = core.deviceAllocated = core.subdeviceAllocated = core.vaspaceAllocated = true;
    NVAmpereComputeChannelConfig610 cfg = {
        5u, 6u, 7u, 0u, 0u, 8u, 0x10000000ull, 64u, 0ull, 1u, true, true, true, true
    };
    const auto io = sim.io(true);
    const auto timing = sim.timing();
    const auto budget = ComputeRmSim::budget();
    NVAmpereComputeBringupResult610 res = {};
    checkBool("compute TSG colliding with core hCopyTsg refused before IO",
              nvGspBringupGa107ComputeChannel610(&sim.session, &io, &timing, &budget,
                                                 sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                                 &core, &cfg, ws.get(), &res) == NV_GSP_RM610_ERR_ARGUMENT &&
              sim.ioCount == 0u);

    // Unready compute channel state refused by submit runner.
    NVGspCeSubmitState610 subState = {};
    nvGspCeSubmitStateInit610(&subState);
    ComputeHwSim hw;
    const auto hwIo = hw.io(true);
    const auto hwTiming = hw.timing();
    const auto hwBudget = ComputeHwSim::budget();
    const NVAmpereComputeDispatchJob610 job = {0x100000000ull, 0x200000000ull, 0u, 0x300000000ull};
    NVAmpereComputeDispatchResult610 dRes = {};
    checkBool("unready compute channel refused with ERR_CHANNEL_NOT_READY",
              nvAmpereComputeSubmitAndWait610(&res.channel, &subState, &hwIo, &hwTiming,
                                              &hwBudget, &job, &dRes) == NV_CE_SUBMIT610_ERR_CHANNEL_NOT_READY);
    checkBool("SPA version SM 8.6 constant matches 0x0806",
              NV_C7C0_SPA_VERSION_GA107_SM86 == 0x0806u);
    checkBool("AMPERE_COMPUTE_B class constant matches 0xC7C0",
              NV_GSP_RM_CLASS_AMPERE_COMPUTE_B == 0x0000c7c0u);
    checkBool("GR0 engine type constant matches 0x1",
              NV_GSP_RM_ENGINE_TYPE_GR0 == 0x00000001u);
}

int main()
{
    testComputeEncoders();
    testComputeChannelBringupDispatchAndTeardown();
    testExtraEdgeChecks();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
