// SPDX-License-Identifier: MIT
// Full-stack userspace-to-kernel integration verification of:
//   tools/nv3050-client.hpp (NVGa107Client SDK)
//     -> phase0-kext/NVGa107UserClientFull610.hpp (all 18 selectors 0..17)
//     -> phase0-kext/NVGa107PerfThermal610.hpp (P8->P0 boost, AC power, thermal)
//     -> phase0-kext/NVAmperePipeline610.hpp + NVAmpereTexSampler610.hpp (textured 3D pass)
//     -> phase0-kext/NVGa107SharedOffload610.hpp (PRIME Intel scanout flip)
//     -> phase0-kext/NVGa107ChannelRecovery610.hpp (real 3D hang -> MMU fault -> recovery -> quarantine lift!)
//     -> phase0-kext/NVGa107PowerQuiesce610.hpp (clean S3 sleep quiesce after live recovery!).
#include "NVGa107PowerQuiesce610.hpp"
#include "NVGa107UserClientFull610.hpp"
#include "../tools/nv3050-client.hpp"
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

struct FullRmSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session initSess = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;
    NVGspWprU64 nextVa = 0x0010000000ull;
    NVU32 pstateMask = 0x100u; // P8
    NVU32 powerSource = NV_GA107_POWER_SOURCE_BATTERY;
    NVU32 auxPower = 2u;
    NVU32 rcErrors = 0u;
    signed int tempC = 51;

    FullRmSim()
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
            } else if (fn == NV_GSP_RPC610_FN_UNLOADING_GUEST_DRIVER) {
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, {}));
            } else if (fn == NV_GSP_RPC610_FN_GSP_RM_CONTROL) {
                const NVU32 cmd = get32(r.data() + 8u);
                put32(r.data() + 12u, 0u);
                unsigned char *p = r.data() + NV_GSP_RM_CONTROL_610_HEADER_BYTES;
                if (cmd == NV2080_CTRL_CMD_PERF_GET_CURRENT_PSTATE_610) {
                    put32(p, pstateMask);
                } else if (cmd == NV2080_CTRL_CMD_PERF_BOOST_610) {
                    const NVU32 bc = get32(p) & 0x3u;
                    pstateMask = (bc == NV_GA107_PERF_BOOST_CMD_TO_MAX) ? 0x0001u : 0x0100u;
                } else if (cmd == NV2080_CTRL_CMD_PERF_SET_POWERSTATE_610) {
                    powerSource = get32(p);
                } else if (cmd == NV2080_CTRL_CMD_PERF_SET_AUX_POWER_STATE_610) {
                    auxPower = get32(p);
                } else if (cmd == NV2080_CTRL_CMD_THERMAL_SYSTEM_EXECUTE_V2_610) {
                    for (NVU32 i = 0u; i < 4u; ++i) {
                        unsigned char *ins = p + 24u + i * 44u;
                        const NVU32 op = get32(ins + 8u);
                        put32(ins + 0u, 0u); put32(ins + 4u, 1u);
                        if (op == NV_GA107_THERMAL_OP_SENSORS_AVAILABLE) put32(ins + 12u, 2u);
                        else if (op == NV_GA107_THERMAL_OP_SENSOR_TARGET) put32(ins + 16u, NV_GA107_THERMAL_TARGET_GPU);
                        else if (op == NV_GA107_THERMAL_OP_SENSOR_READING_RANGE) {
                            put32(ins + 16u, static_cast<NVU32>(-5)); put32(ins + 20u, 105u);
                        } else if (op == NV_GA107_THERMAL_OP_SENSOR_READING) {
                            put32(ins + 16u, static_cast<NVU32>(tempC));
                        }
                    }
                    put32(p + 16u, 4u);
                } else if (cmd == NV2080_CTRL_CMD_RC_GET_ERROR_COUNT_610) {
                    put32(p, rcErrors);
                } else if (cmd == NV2080_CTRL_CMD_RC_GET_WATCHDOG_INFO_610) {
                    put32(p, NV_GA107_RC_WATCHDOG_RUNNING_BIT | NV_GA107_RC_WATCHDOG_INITIALIZED_BIT);
                } else if (cmd == NV906F_CTRL_CMD_GET_MMU_FAULT_INFO_610) {
                    put32(p + 0u, 0x00000012u);
                    put32(p + 4u, 0x34567000u);
                    put32(p + 8u, 2u);
                    std::memcpy(p + 12u, "FAULT_PTE", 10u);
                }
                enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
            }
        }
    }

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<FullRmSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<FullRmSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<FullRmSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

struct FullHwSim {
    NVU32 gpGet = 0u, gpPut = 0u, sem = 0u, targetPayload = 0u;
    bool stall = false;
    NVGspWprU64 now = 500000ull;

    static NVU32 readUserd(void *c, NVU32, NVU32 *v) { *v = static_cast<FullHwSim *>(c)->gpGet; return 0u; }
    static NVU32 writeUserd(void *c, NVU32, NVU32 v) { static_cast<FullHwSim *>(c)->gpPut = v; return 0u; }
    static NVU32 writePush(void *c, NVU32, const NVU32 *dw, NVU32 n)
    {
        auto &s = *static_cast<FullHwSim *>(c);
        if (n == NV_CE_SUBMIT610_FENCED_COPY_DWORDS) s.targetPayload = dw[17];
        else if (n >= 7u) s.targetPayload = dw[n - 2u];
        return 0u;
    }
    static NVU32 writeGp(void *, NVU32, NVGspWprU64) { return 0u; }
    static NVU32 readSem(void *c, NVU32 *v)
    {
        auto &s = *static_cast<FullHwSim *>(c);
        if (!s.stall) { s.sem = s.targetPayload; s.gpGet = s.gpPut; }
        *v = s.sem;
        return 0u;
    }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 write32(void *, NVU32, NVU32) { return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<FullHwSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<FullHwSim *>(c)->now += u; }
    NVGspCeSubmitIo610 io() { return {readUserd, writeUserd, writePush, writeGp, readSem, fence, write32, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspCeSubmitBudget610 budget() { return {100u, 1000u, 32u, 100000ull}; }
};

static NVGa107UcStatus dispatchTrampoline(void *c, NVU32 sel, const void *inB, NVU32 inN, void *outB, NVU32 outN)
{
    return nvGa107UcDispatchFullCall610(static_cast<const NVGa107UcFullDispatchContext610 *>(c),
                                        sel, inB, inN, outB, outN);
}

static void registerHostSlot(NVGa107GpuRuntime610 *rt, NVU32 slot, NVGspWprU64 gpuVa, NVGspWprU64 bytes)
{
    rt->buffers[slot].active = true;
    rt->buffers[slot].quarantined = false;
    rt->buffers[slot].mapping.hClient = rt->core.hClient;
    rt->buffers[slot].mapping.hDevice = rt->core.hDevice;
    rt->buffers[slot].mapping.hDma = rt->hVirtualMem;
    rt->buffers[slot].mapping.hMemory = 0xcaf01000u + slot;
    rt->buffers[slot].mapping.gpuVa = gpuVa;
    rt->buffers[slot].mapping.length = bytes;
    rt->buffers[slot].mapping.memoryAllocated = true;
    rt->buffers[slot].mapping.dmaMapped = true;
}

int main()
{
    // 1. Validate all 18 selector specs (0..17) and reject selector 18.
    bool specsOk = true;
    for (NVU32 sel = 0u; sel < NV_GA107_UC_FULL_SELECTOR_COUNT; ++sel) {
        NVGa107UcSelectorSpec sp = {};
        if (!nvGa107UcLookupFullSelector(sel, &sp) || sp.selector != sel) specsOk = false;
    }
    NVGa107UcSelectorSpec badSp = {};
    checkBool("all 18 selector specs (0..17) valid and selector 18 rejected",
              specsOk && !nvGa107UcLookupFullSelector(18u, &badSp));

    // 2. Privilege enforcement on selectors 15..17 (14 is read-only!).
    NVGa107UcTelemetryOut telOut = {};
    NVGa107UcSetPerfIn perfIn = {};
    NVGa107UcRecoverChannelIn recIn = {};
    NVGa107UcRecoverChannelOut recOut = {};
    NVGa107Uc3dTexturedPassIn passIn = {};
    NVGa107UcSubmitOut subOut = {};
    checkBool("read-only caller permitted on SEL_QUERY_TELEMETRY (14) and refused on selectors 15..17",
              nvGa107UcValidateFullCall(NV_GA107_UC_SEL_QUERY_TELEMETRY, nullptr, 0u, &telOut, sizeof(telOut), false) == NV_GA107_UC_OK &&
              nvGa107UcValidateFullCall(NV_GA107_UC_SEL_SET_PERF_STATE, &perfIn, sizeof(perfIn), nullptr, 0u, false) == NV_GA107_UC_ERR_DISABLED &&
              nvGa107UcValidateFullCall(NV_GA107_UC_SEL_RECOVER_CHANNEL, &recIn, sizeof(recIn), &recOut, sizeof(recOut), false) == NV_GA107_UC_ERR_DISABLED &&
              nvGa107UcValidateFullCall(NV_GA107_UC_SEL_3D_TEXTURED_PASS, &passIn, sizeof(passIn), &subOut, sizeof(subOut), false) == NV_GA107_UC_ERR_DISABLED);

    // 3. Spin up full runtime + VRAM + 3D + CE + Tiger Lake sink + NVGa107Client SDK!
    FullRmSim rm;
    FullHwSim ceHw, gr3dHw;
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
    const auto rmIo = rm.io();
    const auto rmTiming = rm.timing();
    const auto rmBudget = FullRmSim::budget();
    const auto ceIo = ceHw.io(), gr3dIo = gr3dHw.io();
    const auto ceTiming = ceHw.timing(), gr3dTiming = gr3dHw.timing();
    const auto hwBudget = FullHwSim::budget();

    NVGa107UcFullDispatchContext610 ctx = {};
    ctx.ext.base = {rt.get(), &rmIo, &rmTiming, &rmBudget, rm.shared.data(), static_cast<NVU32>(rm.shared.size()),
                    ws.get(), &ceIo, &ceTiming, nullptr, nullptr, &hwBudget, true};
    ctx.ext.extState = &extState;
    ctx.ext.vram = vram.get();
    ctx.ext.gr3dChannel = &ch3d;
    ctx.ext.gr3dSubmit = &st3d;
    ctx.ext.gr3dIo = &gr3dIo;
    ctx.ext.gr3dTiming = &gr3dTiming;
    ctx.ext.kernelIntelSink = &intelSink;
    ctx.mutableGr3dChannel = &ch3d;

    const NVGa107Client client({dispatchTrampoline, &ctx});

    // 4. Userspace SDK queries initial telemetry (P8 + 51 C + 0 RC errors).
    checkBool("NVGa107Client::queryTelemetry reads P8 idle + 51 C + RUNNING watchdog",
              client.queryTelemetry(&telOut) == NV_GA107_UC_OK &&
              telOut.currentPstateLevel == 8u && telOut.gpuTempC == 51 &&
              telOut.thermalRangeValid == 1u && telOut.rcErrorCount == 0u &&
              (telOut.rcWatchdogFlags & NV_GA107_RC_WATCHDOG_RUNNING_BIT) != 0u);

    // 5. Userspace SDK sets AC power + aux P0 + MAX boost -> observes P0!
    checkBool("NVGa107Client::setPowerSource(AC) + boostToMax transitions GA107 to P0",
              client.setPowerSource(NV_GA107_POWER_SOURCE_AC, 0u) == NV_GA107_UC_OK &&
              client.boostToMax(true, 120u) == NV_GA107_UC_OK &&
              client.queryTelemetry(&telOut) == NV_GA107_UC_OK &&
              telOut.currentPstateLevel == 0u && rm.powerSource == NV_GA107_POWER_SOURCE_AC && rm.auxPower == 0u);

    // 6. Allocate GDDR6 RT0 (slot 0) + ZT (slot 1) via SDK, plus host slots 2..11 for shaders/TIC/TSC/CB/VB/IB/push/fence.
    NVGa107UcAllocVidmemOut rtOut = {}, ztOut = {};
    checkBool("NVGa107Client allocates 8 MiB GDDR6 RT0 (slot 0) + 8 MiB GDDR6 ZT (slot 1)",
              client.allocateVramBuffer(8ull * 1024ull * 1024ull, 0x100000ull, NV_GSP_OS02_COH_UNCACHED, &rtOut) == NV_GA107_UC_OK &&
              client.allocateVramBuffer(8ull * 1024ull * 1024ull, 0x100000ull, NV_GSP_OS02_COH_UNCACHED, &ztOut) == NV_GA107_UC_OK &&
              rtOut.slot == 0u && ztOut.slot == 1u && vram->allocatedBytes == 16ull * 1024ull * 1024ull);

    registerHostSlot(rt.get(), 2u, 0x0013000000ull, 4096ull); // VS+PS SPH buffer
    registerHostSlot(rt.get(), 3u, 0x0014000000ull, 4096ull); // TIC pool
    registerHostSlot(rt.get(), 4u, 0x0014010000ull, 4096ull); // TSC pool
    registerHostSlot(rt.get(), 5u, 0x0015000000ull, 4096ull); // VS CB0
    registerHostSlot(rt.get(), 6u, 0x0015010000ull, 4096ull); // PS CB0
    registerHostSlot(rt.get(), 7u, 0x0016000000ull, 4096ull); // VB
    registerHostSlot(rt.get(), 8u, 0x0017000000ull, 4096ull); // IB
    registerHostSlot(rt.get(), 9u, 0x0018000000ull, 8192ull); // Pushbuffer
    registerHostSlot(rt.get(), 10u, 0x0019000000ull, 4096ull); // Fence

    // 7. Submit full shader-driven textured 3D render pass (selector 17) via NVGa107Client!
    passIn = {};
    passIn.rtSlot = rtOut.slot; passIn.width = 1920u; passIn.height = 1080u;
    passIn.strideBytes = 1920u * 4u; passIn.colorFormat = NV_C797_COLOR_FORMAT_A8R8G8B8;
    passIn.ztSlot = ztOut.slot; passIn.ztFormat = NV_C797_ZT_FORMAT_ZF32; passIn.ztBlockHeightLog2 = 0u;
    passIn.depthTestEnable = 1u; passIn.depthWriteEnable = 1u; passIn.depthFunc = NV_C797_DEPTH_FUNC_LEQUAL;
    passIn.blendEnable = 1u; passIn.cullEnable = 1u;
    passIn.vsSphSlot = 2u; passIn.vsSphOffsetBytes = 0x40u; passIn.vsRegCount = 32u;
    passIn.psSphSlot = 2u; passIn.psSphOffsetBytes = 0x400u; passIn.psRegCount = 48u;
    passIn.ticPoolSlot = 3u; passIn.ticMaxIndex = 64u;
    passIn.tscPoolSlot = 4u; passIn.tscMaxIndex = 32u;
    passIn.vsCbSlot = 5u; passIn.vsCbBytes = 256u;
    passIn.psCbSlot = 6u; passIn.psCbBytes = 256u;
    passIn.inlineVsDwordCount = 16u;
    passIn.inlineVsDwords[0] = passIn.inlineVsDwords[5] = passIn.inlineVsDwords[10] = passIn.inlineVsDwords[15] = 0x3f800000u;
    passIn.vbSlot = 7u; passIn.vbStrideBytes = 32u;
    passIn.ibSlot = 8u; passIn.indexSizeCode = NV_C797_INDEX_SIZE_U16;
    passIn.primitiveOp = NV_C797_BEGIN_OP_TRIANGLES; passIn.firstIndex = 0u; passIn.indexCount = 36u;
    passIn.pushSlot = 9u; passIn.pushOffsetBytes = 0u;
    passIn.fenceSlot = 10u; passIn.fenceOffsetBytes = 0u;

    checkBool("NVGa107Client::submitTexturedRenderPass (selector 17) executes and retires hardware fence 1",
              client.submitTexturedRenderPass(passIn, &subOut) == NV_GA107_UC_OK &&
              subOut.observedFenceValue == 1ull && subOut.channelPoisoned == 0u);

    // 8. Offload rendered GDDR6 RT0 to Tiger Lake Intel scanout!
    const NVGa107UcOffloadIn offIn = {rtOut.slot, 9u, 0ull, 0x1000u, 10u, 0x100ull, 1ull, 0u, 0u};
    NVGa107UcOffloadOut offOut = {};
    checkBool("NVGa107Client::offloadToIntel copies GDDR6 RT0 -> Tiger Lake sink & authorizes scanout flip",
              client.offloadToIntel(offIn, &offOut) == NV_GA107_UC_OK && offOut.intelFlipAuthorized == 1u);

    // 9. Inject real 3D GPU hang -> timeout poisons 3D channel & quarantines ALL 11 referenced slots!
    gr3dHw.stall = true;
    rm.rcErrors = 1u;
    checkBool("stalled GPU during textured pass returns ERR_RUNTIME, poisons 3D, & quarantines RT0/ZT/buffers",
              client.submitTexturedRenderPass(passIn, &subOut) == NV_GA107_UC_ERR_RUNTIME &&
              subOut.channelPoisoned == 1u && st3d.faulted &&
              rt->buffers[0].quarantined && rt->buffers[1].quarantined && rt->buffers[9].quarantined);
    gr3dHw.stall = false;

    // 10. Quarantined GDDR6 RT0 cannot be freed BEFORE channel recovery (moves block into quarantinedBytes)!
    checkBool("freeVramBuffer refuses quarantined GDDR6 RT0 before hardware recovery & locks block in quarantinedBytes",
              client.freeVramBuffer(rtOut.slot) == NV_GA107_UC_ERR_RUNTIME &&
              vram->allocatedBytes == 8ull * 1024ull * 1024ull &&
              vram->quarantinedBytes == 8ull * 1024ull * 1024ull);

    // 11. Userspace SDK triggers SEL_RECOVER_CHANNEL (selector 16) -> captures MMU fault,
    //     evicts & resets 3D channel, tears down faulted 3D handles, & lifts buffer quarantine!
    checkBool("NVGa107Client::recoverFaultedChannel (selector 16) captures FAULT_PTE & lifts quarantine on all 11 slots",
              client.recoverFaultedChannel(NV_RECOVERY_ENG_GR3D, NV_GA107_RESET_REASON_MMU_FLT, &recOut) == NV_GA107_UC_OK &&
              recOut.hardwareEvicted == 1u && recOut.channelTornDown == 1u &&
              recOut.bufferQuarantineCleared == 1u && recOut.unquarantinedBuffers == 11u &&
              recOut.mmuFaultValid == 1u && recOut.mmuFaultGpuVa == 0x0000001234567000ull &&
              std::strcmp(recOut.mmuFaultString, "FAULT_PTE") == 0 &&
              !st3d.faulted && !rt->buffers[0].quarantined && !rt->buffers[1].quarantined);

    // 12. Now GDDR6 RT0 + ZT free cleanly back to VRAM allocator, boost clears, & S3 quiesce succeeds!
    checkBool("post-recovery freeVramBuffer returns all 16 MiB GDDR6 VRAM & clearBoost restores P8",
              client.freeVramBuffer(rtOut.slot) == NV_GA107_UC_OK &&
              client.freeVramBuffer(ztOut.slot) == NV_GA107_UC_OK &&
              vram->allocatedBytes == 0ull &&
              client.clearBoost() == NV_GA107_UC_OK &&
              client.queryTelemetry(&telOut) == NV_GA107_UC_OK &&
              telOut.currentPstateLevel == 8u && telOut.rcErrorCount == 1u);

    struct Bar0Suspend {
        static NVU32 rd(void *, NVU32 r, NVU32 *v) { *v = (r == NV_PGSP_FALCON_MAILBOX0_REG) ? NV_GSP_LIBOS_PROCESSOR_SUSPENDED_BIT : 0u; return 0u; }
        static NVU32 wr(void *, NVU32, NVU32) { return 0u; }
    };
    const NVGa107IntrIo610 bar0Io = {Bar0Suspend::rd, Bar0Suspend::wr, nullptr, true};
    const NVGa107QuiesceBudget610 qBudget = {100u, 1000u, 16u, 10000000ull};
    NVGa107BootObligations bootOb = {};
    bootOb.retainWprReferencedBacking = bootOb.retainLibosList =
        bootOb.retainLibosReferencedBacking = bootOb.retainQueueBacking = true;
    NVGa107QuiesceResult610 qRes = {};
    checkBool("post-recovery S3 sleep quiesce suspends GSP cleanly & authorizes boot DMA release!",
              nvGa107GracefulUnloadAndQuiesce610(
                  rt.get(), &ch3d, &st3d, &rmIo, &rmTiming, &rmBudget, &bar0Io, &qBudget,
                  rm.shared.data(), static_cast<NVU32>(rm.shared.size()), ws.get(),
                  NV_GSP_UNLOAD_SUSPEND_S3, &bootOb, &qRes) == NV_QUIESCE610_OK &&
              qRes.gspSuspendObserved && qRes.gspBootBackingReleaseAuthorized);

    // 13. Non-zero reserved fields rejected across selectors 15..17.
    NVGa107UcSetPerfIn badPerf = {}; badPerf.applyMask = NV_GA107_UC_PERF_APPLY_BOOST_BIT; badPerf.reserved0 = 1u;
    NVGa107UcRecoverChannelIn badRec = {0u, 0u, 1u, 0u};
    auto badPass = passIn; badPass.reserved0 = 1u;
    checkBool("non-zero reserved fields rejected across selectors 15..17",
              nvGa107UcDispatchFullCall610(&ctx, NV_GA107_UC_SEL_SET_PERF_STATE, &badPerf, sizeof(badPerf), nullptr, 0u) == NV_GA107_UC_ERR_RESERVED &&
              nvGa107UcDispatchFullCall610(&ctx, NV_GA107_UC_SEL_RECOVER_CHANNEL, &badRec, sizeof(badRec), &recOut, sizeof(recOut)) == NV_GA107_UC_ERR_RESERVED &&
              nvGa107UcDispatchFullCall610(&ctx, NV_GA107_UC_SEL_3D_TEXTURED_PASS, &badPass, sizeof(badPass), &subOut, sizeof(subOut)) == NV_GA107_UC_ERR_RESERVED);

    // 14. Invalid applyMask (0 or unknown bit) & inlineVsDwordCount without vsCbSlot refused.
    NVGa107UcSetPerfIn zeroMask = {};
    NVGa107UcSetPerfIn badBit = {}; badBit.applyMask = 0x80u;
    auto orphanInline = passIn; orphanInline.vsCbSlot = NV_GA107_UC_SLOT_NONE; orphanInline.inlineVsDwordCount = 4u;
    checkBool("zero/unknown perf applyMask and inline uniforms without vsCbSlot refused",
              nvGa107UcDispatchFullCall610(&ctx, NV_GA107_UC_SEL_SET_PERF_STATE, &zeroMask, sizeof(zeroMask), nullptr, 0u) == NV_GA107_UC_ERR_ARGUMENT &&
              nvGa107UcDispatchFullCall610(&ctx, NV_GA107_UC_SEL_SET_PERF_STATE, &badBit, sizeof(badBit), nullptr, 0u) == NV_GA107_UC_ERR_ARGUMENT &&
              nvGa107UcDispatchFullCall610(&ctx, NV_GA107_UC_SEL_3D_TEXTURED_PASS, &orphanInline, sizeof(orphanInline), &subOut, sizeof(subOut)) == NV_GA107_UC_ERR_ARGUMENT);

    // 15. Disconnected NVGa107Client refuses calls safely.
    const NVGa107Client disconnected;
    checkBool("disconnected NVGa107Client reports !isConnected() and refuses calls cleanly",
              !disconnected.isConnected() && disconnected.queryTelemetry(&telOut) == NV_GA107_UC_ERR_ARGUMENT);

    // 16. Wrong buffer sizes rejected by nvGa107UcValidateFullCall.
    checkBool("wrong struct sizes refused on selectors 14..17",
              nvGa107UcValidateFullCall(NV_GA107_UC_SEL_QUERY_TELEMETRY, nullptr, 0u, &telOut, 4u, true) == NV_GA107_UC_ERR_SIZE &&
              nvGa107UcValidateFullCall(NV_GA107_UC_SEL_SET_PERF_STATE, &perfIn, 4u, nullptr, 0u, true) == NV_GA107_UC_ERR_SIZE &&
              nvGa107UcValidateFullCall(NV_GA107_UC_SEL_RECOVER_CHANNEL, &recIn, 4u, &recOut, sizeof(recOut), true) == NV_GA107_UC_ERR_SIZE &&
              nvGa107UcValidateFullCall(NV_GA107_UC_SEL_3D_TEXTURED_PASS, &passIn, 4u, &subOut, sizeof(subOut), true) == NV_GA107_UC_ERR_SIZE);

    // 17. Exact ABI struct sizes pinned (40 / 32 / 16 / 72 / 224 bytes).
    checkBool("all 5 new UserClient ABI structs pinned to exact sizes (40/32/16/72/224 B)",
              sizeof(NVGa107UcTelemetryOut) == 40u &&
              sizeof(NVGa107UcSetPerfIn) == 32u &&
              sizeof(NVGa107UcRecoverChannelIn) == 16u &&
              sizeof(NVGa107UcRecoverChannelOut) == 72u &&
              sizeof(NVGa107Uc3dTexturedPassIn) == 224u);

    // 18. Out-of-range engine/reason in SEL_RECOVER_CHANNEL refused.
    const NVGa107UcRecoverChannelIn badEng = {9u, 0u, 0u, 0u};
    const NVGa107UcRecoverChannelIn badReason = {0u, NV_GA107_RESET_REASON_MAX, 0u, 0u};
    checkBool("out-of-range engine or resetReason refused on SEL_RECOVER_CHANNEL",
              nvGa107UcDispatchFullCall610(&ctx, NV_GA107_UC_SEL_RECOVER_CHANNEL, &badEng, sizeof(badEng), &recOut, sizeof(recOut)) == NV_GA107_UC_ERR_ARGUMENT &&
              nvGa107UcDispatchFullCall610(&ctx, NV_GA107_UC_SEL_RECOVER_CHANNEL, &badReason, sizeof(badReason), &recOut, sizeof(recOut)) == NV_GA107_UC_ERR_ARGUMENT);

    // 19. Null context refused cleanly.
    checkBool("null dispatch context refused cleanly",
              nvGa107UcDispatchFullCall610(nullptr, NV_GA107_UC_SEL_QUERY_TELEMETRY, nullptr, 0u, &telOut, sizeof(telOut)) == NV_GA107_UC_ERR_ARGUMENT);

    // 20. Total selector count constant pinned to 18.
    checkBool("full UserClient ABI exposes exactly 18 selectors (0..17)",
              NV_GA107_UC_FULL_SELECTOR_COUNT == 18u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
