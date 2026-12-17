// SPDX-License-Identifier: MIT
// Host-only verification of NVAmpere3d610.hpp (AMPERE_B = 0xC797, SM 8.6):
//   - Linear pitch BGRA8 color-target clear pass (33 dwords) and vertex-array
//     draw pass (54 dwords) pushbuffer encoders
//   - 610.57.04 3D channel bring-up (GR0 TSG -> C56F -> 0xC797 -> BIND ->
//     SCHEDULE -> TOKEN) & strict reverse teardown
//   - Fenced 3D clear + triangle draw execution, barrier ordering, doorbell, & quarantine.
#include "NVAmpere3d610.hpp"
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

struct Rm3dSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session sess = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 10000u;
    NVU32 token = 0x777u;
    std::vector<NVU32> ops, freed;

    Rm3dSim()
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
            if (fn == NV_GSP_RPC610_FN_GSP_RM_ALLOC) {
                ops.push_back(get32(r.data() + 12u));
                put32(r.data() + 16u, 0u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            } else if (fn == NV_GSP_RPC610_FN_GSP_RM_CONTROL) {
                const NVU32 cmd = get32(r.data() + 8u);
                ops.push_back(cmd);
                put32(r.data() + 12u, 0u);
                if (cmd == NV_GSP_RM_CTRL_CMD_GET_WORK_SUBMIT_TOKEN && r.size() >= 44u)
                    put32(r.data() + 40u, token);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            } else if (fn == NV_GSP_RPC610_FN_FREE) {
                freed.push_back(get32(r.data() + 8u));
                put32(r.data() + 12u, 0u);
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            }
        }
    }

    static NVU32 write32(void *ctx, NVU32, NVU32) { static_cast<Rm3dSim *>(ctx)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *ctx, NVGspWprU64 *o) { *o = static_cast<Rm3dSim *>(ctx)->now; return true; }
    static void delayUs(void *ctx, NVU32 u) { static_cast<Rm3dSim *>(ctx)->now += u; }
    NVGspRpc610Io io(bool w = true) { return {write32, readQ, writeQ, fence, evt, svc, this, w}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {100u, 8u, 32u, 2000u, 20000000ull}; }
};

struct Hw3dSim {
    NVU32 gpGet = 0u, gpPut = 0u, sem = 0u, targetPayload = 0u;
    NVU32 bellReg = 0u, bellVal = ~0u;
    bool stall = false;
    NVGspWprU64 now = 30000u;
    std::string trace;

    static NVU32 readUserd(void *ctx, NVU32, NVU32 *v) { auto &s = *static_cast<Hw3dSim *>(ctx); s.trace += "R"; *v = s.gpGet; return 0u; }
    static NVU32 writeUserd(void *ctx, NVU32, NVU32 v) { auto &s = *static_cast<Hw3dSim *>(ctx); s.trace += "U"; s.gpPut = v; return 0u; }
    static NVU32 writePush(void *ctx, NVU32, const NVU32 *dw, NVU32 n)
    {
        auto &s = *static_cast<Hw3dSim *>(ctx);
        s.trace += "P";
        if (n == NV_C797_CLEAR_PUSH_DWORDS) s.targetPayload = dw[31];
        else if (n == NV_C797_DRAW_PUSH_DWORDS) s.targetPayload = dw[52];
        return 0u;
    }
    static NVU32 writeGp(void *ctx, NVU32, NVGspWprU64) { static_cast<Hw3dSim *>(ctx)->trace += "G"; return 0u; }
    static NVU32 readSem(void *ctx, NVU32 *v)
    {
        auto &s = *static_cast<Hw3dSim *>(ctx);
        s.trace += "M";
        if (!s.stall) { s.sem = s.targetPayload; s.gpGet = s.gpPut; }
        *v = s.sem;
        return 0u;
    }
    static NVU32 fence(void *ctx, NVGspBootCompletionFence k) { static_cast<Hw3dSim *>(ctx)->trace += (k == NV_GSP_COMPLETION_FENCE_STORE) ? "S" : "F"; return 0u; }
    static NVU32 write32(void *ctx, NVU32 r, NVU32 v) { auto &s = *static_cast<Hw3dSim *>(ctx); s.trace += "D"; s.bellReg = r; s.bellVal = v; return 0u; }
    static bool nowUs(void *ctx, NVGspWprU64 *o) { *o = static_cast<Hw3dSim *>(ctx)->now; return true; }
    static void delayUs(void *ctx, NVU32 u) { static_cast<Hw3dSim *>(ctx)->now += u; }
    NVGspCeSubmitIo610 io(bool w = true) { return {readUserd, writeUserd, writePush, writeGp, readSem, fence, write32, this, w}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspCeSubmitBudget610 budget() { return {100u, 1000u, 16u, 10000000ull}; }
};

static void test3dEncoders()
{
    const NVAmpere3dColorTarget rt = {0x0000000500000000ull, 1920u, 1080u, 1920u * 4u, NV_C797_COLOR_FORMAT_A8R8G8B8};
    const NVU32 rgba[4] = {0x3e4ccccdu, 0x3ecccccd, 0x3f4ccccdu, 0x3f800000u};
    NVAmpere3dClearPlan cp = {};
    checkBool("1080p linear pitch BGRA8 3D clear encodes exact 33 dwords",
              nvAmpere3dPlanClearPass(&rt, rgba, 0x0000000400000000ull, 0x0000000400010000ull, 0x77u, &cp) == NV_GSP_RM610_OK &&
              cp.pushDwords == NV_C797_CLEAR_PUSH_DWORDS &&
              cp.push[1] == NV_GSP_RM_CLASS_AMPERE_B &&
              cp.push[5] == 1920u * 4u && cp.push[7] == NV_C797_COLOR_FORMAT_A8R8G8B8 &&
              cp.push[8] == NV_C797_COLOR_MEMORY_LAYOUT_PITCH &&
              cp.push[25] == NV_C797_CLEAR_SURFACE_RGBA_MRT0 &&
              cp.push[31] == 0x77u && cp.push[32] == NV_C797_REPORT_SEMAPHORE_RELEASE_ALL_WRITES);

    auto badRt = rt;
    badRt.strideBytes = 1920u * 4u + 4u;
    checkBool("unaligned pitch stride refused by 3D clear encoder",
              nvAmpere3dPlanClearPass(&badRt, rgba, 0x400000000ull, 0x400010000ull, 1u, &cp) == NV_GSP_RM610_ERR_ARGUMENT);
    checkBool("pushbuffer overlapping render target refused",
              nvAmpere3dPlanClearPass(&rt, rgba, 0x500000000ull, 0x400010000ull, 1u, &cp) == NV_GSP_RM610_ERR_ARGUMENT);

    const NVAmpere3dDrawConfig draw = {
        rt, {0x44700000u, 0xc4070000u, 0x3f800000u}, {0x44700000u, 0x44070000u, 0u},
        0x0000000600000100ull, 24u, 0x0000000600001000ull, 32u,
        NV_C797_BEGIN_OP_TRIANGLES, 0u, 3u
    };
    NVAmpere3dDrawPlan dp = {};
    checkBool("1080p 3D triangle draw encodes exact 54 dwords with VS+PS+BEGIN+DRAW+END+SEMAPHORE",
              nvAmpere3dPlanDrawPass(&draw, 0x400000000ull, 0x400010000ull, 0x88u, &dp) == NV_GSP_RM610_OK &&
              dp.pushDwords == NV_C797_DRAW_PUSH_DWORDS &&
              dp.push[1] == NV_GSP_RM_CLASS_AMPERE_B &&
              dp.push[29] == NV_C797_PIPELINE_SHADER_ENABLE_VERTEX &&
              dp.push[36] == NV_C797_PIPELINE_SHADER_ENABLE_PIXEL &&
              dp.push[43] == NV_C797_BEGIN_OP_TRIANGLES &&
              dp.push[46] == 3u &&
              dp.push[52] == 0x88u && dp.push[53] == NV_C797_REPORT_SEMAPHORE_RELEASE_ALL_WRITES);

    auto badShader = draw;
    badShader.vertexShaderGpuVa |= 0x40u; // <256B aligned!
    checkBool("unaligned vertex shader GPU VA (<256B) refused",
              nvAmpere3dPlanDrawPass(&badShader, 0x400000000ull, 0x400010000ull, 1u, &dp) == NV_GSP_RM610_ERR_ARGUMENT);
    auto zeroVerts = draw;
    zeroVerts.vertexCount = 0u;
    checkBool("zero vertexCount refused",
              nvAmpere3dPlanDrawPass(&zeroVerts, 0x400000000ull, 0x400010000ull, 1u, &dp) == NV_GSP_RM610_ERR_ARGUMENT);
}

static void test3dChannelBringupExecutionAndTeardown()
{
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    Rm3dSim rm;
    NVGspRmCoreHandles610 core = {};
    core.hClient = 0xcaf00001u; core.hDevice = 0xcaf00002u;
    core.hSubdevice = 0xcaf00003u; core.hVaspace = 0xcaf00004u; core.hCopyTsg = 0xcaf00005u;
    core.rootAllocated = core.deviceAllocated = core.subdeviceAllocated = core.vaspaceAllocated = true;

    const NVAmpere3dChannelConfig610 cfg = {
        0xcaf00041u, 0xcaf00042u, 0xcaf00043u, 0u, 0u, 0xcaf00040u,
        0x0000001000000000ull, 64u, 0ull, 99u, true, true, true, true
    };
    const auto rmDry = rm.io(false), rmLive = rm.io(true);
    const auto rmTiming = rm.timing();
    const auto rmBudget = Rm3dSim::budget();
    NVAmpere3dBringupResult610 bRes = {};

    checkBool("dry 3D channel bring-up returns DISABLED cleanly",
              nvGspBringupGa107GraphicsChannel610(&rm.sess, &rmDry, &rmTiming, &rmBudget,
                  rm.shared.data(), static_cast<NVU32>(rm.shared.size()), &core, &cfg, ws.get(), &bRes) == NV_GSP_RM610_DISABLED);

    checkBool("live 3D channel bring-up succeeds in exact 6-step order (TSG->C56F->0xC797->BIND->SCHED->TOKEN)",
              nvGspBringupGa107GraphicsChannel610(&rm.sess, &rmLive, &rmTiming, &rmBudget,
                  rm.shared.data(), static_cast<NVU32>(rm.shared.size()), &core, &cfg, ws.get(), &bRes) == NV_GSP_RM610_OK &&
              bRes.channel.readiness.submitReady && bRes.channel.workSubmitToken == rm.token &&
              rm.ops.size() == 6u && rm.ops[2] == NV_GSP_RM_CLASS_AMPERE_B);

    NVGspCeSubmitState610 st3d = {};
    nvGspCeSubmitStateInit610(&st3d, 20000ull);
    Hw3dSim hw;
    const auto hwDry = hw.io(false), hwLive = hw.io(true);
    const auto hwTiming = hw.timing();
    const auto hwBudget = Hw3dSim::budget();
    const NVAmpere3dColorTarget rt = {0x500000000ull, 1920u, 1080u, 1920u * 4u, NV_C797_COLOR_FORMAT_A8R8G8B8};
    const NVU32 rgba[4] = {0u, 0x3f800000u, 0u, 0x3f800000u};
    NVAmpereComputeDispatchResult610 dRes = {};

    checkBool("dry 3D clear submission returns DISABLED with zero hardware IO",
              nvAmpere3dSubmitClearAndWait610(&bRes.channel, &st3d, &hwDry, &hwTiming, &hwBudget,
                  &rt, rgba, 0x400000000ull, 0u, 0x400010000ull, &dRes) == NV_CE_SUBMIT610_DISABLED &&
              hw.trace.empty());

    checkBool("live 3D clear executes with exact barrier/doorbell sequence and retires fence 1",
              nvAmpere3dSubmitClearAndWait610(&bRes.channel, &st3d, &hwLive, &hwTiming, &hwBudget,
                  &rt, rgba, 0x400000000ull, 0u, 0x400010000ull, &dRes) == NV_CE_SUBMIT610_OBSERVED_COMPLETE &&
              hw.trace == "RPSGSUSDFM" && hw.bellReg == 0x00B80090u && hw.bellVal == rm.token &&
              dRes.observedFenceValue == 1ull);

    const NVAmpere3dDrawConfig draw = {
        rt, {0x44700000u, 0xc4070000u, 0x3f800000u}, {0x44700000u, 0x44070000u, 0u},
        0x600000100ull, 24u, 0x600001000ull, 32u, NV_C797_BEGIN_OP_TRIANGLES, 0u, 3u
    };
    hw.trace.clear();
    checkBool("live 3D triangle draw executes and retires fence 2",
              nvAmpere3dSubmitDrawAndWait610(&bRes.channel, &st3d, &hwLive, &hwTiming, &hwBudget,
                  &draw, 0x400000200ull, 0x200u, 0x400010000ull, &dRes) == NV_CE_SUBMIT610_OBSERVED_COMPLETE &&
              hw.trace == "RPSGSUSDFM" && dRes.observedFenceValue == 2ull && st3d.completedJobs == 2u);

    // Stalled 3D draw poisons channel and quarantines backing!
    hw.stall = true;
    checkBool("stalled 3D draw times out and quarantines channel backing",
              nvAmpere3dSubmitDrawAndWait610(&bRes.channel, &st3d, &hwLive, &hwTiming, &hwBudget,
                  &draw, 0x400000400ull, 0x400u, 0x400010000ull, &dRes) == NV_CE_SUBMIT610_ERR_TIMEOUT &&
              st3d.faulted && st3d.obligations.quarantineChannel);
    checkBool("poisoned 3D channel refuses subsequent clear with ERR_FAULTED",
              nvAmpere3dSubmitClearAndWait610(&bRes.channel, &st3d, &hwLive, &hwTiming, &hwBudget,
                  &rt, rgba, 0x400000600ull, 0x600u, 0x400010000ull, &dRes) == NV_CE_SUBMIT610_ERR_FAULTED);

    // Reverse teardown frees 0xC797 -> 0xC56F -> GR0 TSG!
    NVGspRmTeardown610Result td = {};
    checkBool("reverse 3D teardown frees h3dObj -> hChannel -> h3dTsg",
              nvGspTeardownGa107GraphicsChannel610(&rm.sess, &rmLive, &rmTiming, &rmBudget,
                  rm.shared.data(), static_cast<NVU32>(rm.shared.size()), &bRes.channel, ws.get(), &td) == NV_GSP_RM610_OK &&
              td.freedCount == 3u && td.remainingCount == 0u &&
              rm.freed.size() == 3u &&
              rm.freed[0] == cfg.h3dObj && rm.freed[1] == cfg.hChannel && rm.freed[2] == cfg.h3dTsg);

    // Additional edge / constant pins.
    checkBool("AMPERE_B class constant matches 0xC797 and semaphore release matches 0x1000F010",
              NV_GSP_RM_CLASS_AMPERE_B == 0x0000c797u &&
              NV_C797_REPORT_SEMAPHORE_RELEASE_ALL_WRITES == 0x1000f010u);
    checkBool("null output pointer returns ERR_ARGUMENT / ERR_INPUT cleanly",
              nvGspBringupGa107GraphicsChannel610(&rm.sess, &rmLive, &rmTiming, &rmBudget,
                  rm.shared.data(), static_cast<NVU32>(rm.shared.size()), &core, &cfg, ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpere3dSubmitClearAndWait610(&bRes.channel, &st3d, &hwLive, &hwTiming, &hwBudget,
                  &rt, rgba, 0x400000000ull, 0u, 0x400010000ull, nullptr) == NV_CE_SUBMIT610_ERR_INPUT);
    checkBool("empty 3D channel teardown is a clean OK no-op",
              nvGspTeardownGa107GraphicsChannel610(&rm.sess, &rmDry, &rmTiming, &rmBudget,
                  rm.shared.data(), static_cast<NVU32>(rm.shared.size()), &bRes.channel, ws.get(), &td) == NV_GSP_RM610_OK &&
              td.freedCount == 0u && td.remainingCount == 0u);
    checkBool("X8R8G8B8 linear color target accepted and unsupported format refused",
              ([&]() {
                  auto xrgb = rt; xrgb.format = NV_C797_COLOR_FORMAT_X8R8G8B8;
                  auto badFmt = rt; badFmt.format = 0u;
                  return nvAmpere3dTargetValid(xrgb, nullptr) && !nvAmpere3dTargetValid(badFmt, nullptr);
              })());
    checkBool("oversized render target >16384 refused",
              ([&]() {
                  auto big = rt; big.width = 16385u; big.strideBytes = 16385u * 4u + 60u;
                  return !nvAmpere3dTargetValid(big, nullptr);
              })());
    checkBool("null drawCfg refused cleanly with ERR_INPUT",
              nvAmpere3dSubmitDrawAndWait610(&bRes.channel, &st3d, &hwLive, &hwTiming, &hwBudget,
                  nullptr, 0x400000000ull, 0u, 0x400010000ull, &dRes) == NV_CE_SUBMIT610_ERR_INPUT);
    checkBool("unready 3D channel refused cleanly by submit runner",
              nvAmpere3dSubmitClearAndWait610(&bRes.channel, &st3d, &hwLive, &hwTiming, &hwBudget,
                  &rt, rgba, 0x400000000ull, 0u, 0x400010000ull, &dRes) == NV_CE_SUBMIT610_ERR_CHANNEL_NOT_READY);
}

int main()
{
    test3dEncoders();
    test3dChannelBringupExecutionAndTeardown();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
