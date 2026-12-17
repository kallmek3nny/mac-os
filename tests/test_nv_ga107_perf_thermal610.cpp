// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107PerfThermal610.hpp:
//   - NV2080_CTRL_CMD_PERF_GET_CURRENT_PSTATE (0x20802068) P0/P8 decode & invalid-mask refusal
//   - NV2080_CTRL_CMD_PERF_BOOST (0x2080200a) 1LEVEL/MAX/CLEAR + duration/CUDA flag guards
//   - NV2080_CTRL_CMD_PERF_SET_POWERSTATE (0x2080205b) AC vs Battery + AUX power state (0x20802092)
//   - NV2080_CTRL_CMD_THERMAL_SYSTEM_EXECUTE_V2 (0x20800513) 4-instruction batch telemetry,
//     unexecuted/error instruction refusal, and out-of-range sanity checking.
#include "NVGa107PerfThermal610.hpp"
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

struct PerfThermalSim {
    NVGspQueuePlan layout = {};
    NVGspRpc610Session session = {};
    NVGspRmCoreHandles610 core = {};
    std::vector<unsigned char> shared;
    NVU32 gspTxReadPtr = 2u, rxProducer = 1u, rxNextTransport = 1u;
    NVGspWprU64 now = 100000ull;

    NVU32 currentPstateMask = 0x100u; // P8 idle
    NVU32 lastBoostFlags = 0u, lastBoostDuration = 0u;
    NVU32 powerSource = NV_GA107_POWER_SOURCE_BATTERY;
    NVU32 auxPowerState = 2u;
    signed int gpuTempC = 48;
    signed int tempMinC = -5;
    signed int tempMaxC = 105;
    bool failThermalReading = false;
    bool unexecutedThermalReading = false;

    PerfThermalSim()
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
        nvGspRpc610InitFromCompletion(&layout, &comp, &session);
        put32(shared.data() + layout.commandQueueOffset + 16u, session.txWritePtr);
        put32(shared.data() + layout.commandQueueOffset + NV_GSP_MSGQ_RX_HEADER_OFFSET, session.rxReadPtr);
        put32(shared.data() + layout.statusQueueOffset + 16u, rxProducer);
        put32(shared.data() + layout.statusQueueOffset + session.rxHeaderOffset, gspTxReadPtr);

        core.hClient = 0xc1d00001u;
        core.hDevice = 0xc1d00002u;
        core.hSubdevice = 0xc1d00003u;
        core.rootAllocated = core.deviceAllocated = core.subdeviceAllocated = true;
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
            if (fn != NV_GSP_RPC610_FN_GSP_RM_CONTROL) continue;

            std::vector<unsigned char> r(linear.data() + 48u, linear.data() + 16u + rpcBytes);
            const NVU32 cmd = get32(r.data() + 8u);
            put32(r.data() + 12u, 0u); // NV_OK
            unsigned char *pOut = r.data() + NV_GSP_RM_CONTROL_610_HEADER_BYTES;

            if (cmd == NV2080_CTRL_CMD_PERF_GET_CURRENT_PSTATE_610) {
                put32(pOut, currentPstateMask);
            } else if (cmd == NV2080_CTRL_CMD_PERF_BOOST_610) {
                lastBoostFlags = get32(pOut + 0u);
                lastBoostDuration = get32(pOut + 4u);
                const NVU32 bcmd = lastBoostFlags & 0x3u;
                if (bcmd == NV_GA107_PERF_BOOST_CMD_TO_MAX) currentPstateMask = 0x0001u; // P0
                else if (bcmd == NV_GA107_PERF_BOOST_CMD_1LEVEL) currentPstateMask = 0x0004u; // P2
                else currentPstateMask = 0x0100u; // P8
            } else if (cmd == NV2080_CTRL_CMD_PERF_SET_POWERSTATE_610) {
                powerSource = get32(pOut);
            } else if (cmd == NV2080_CTRL_CMD_PERF_SET_AUX_POWER_STATE_610) {
                auxPowerState = get32(pOut);
            } else if (cmd == NV2080_CTRL_CMD_THERMAL_SYSTEM_EXECUTE_V2_610) {
                const NVU32 count = get32(pOut + 20u);
                NVU32 okCount = 0u;
                for (NVU32 i = 0u; i < count && i < NV_GA107_THERMAL_MAX_INSTR; ++i) {
                    unsigned char *ins = pOut + NV_GA107_THERMAL_EXEC_V2_HEADER_BYTES +
                                         i * NV_GA107_THERMAL_INSTR_BYTES;
                    const NVU32 op = get32(ins + 8u);
                    if (op == NV_GA107_THERMAL_OP_SENSORS_AVAILABLE) {
                        put32(ins + 0u, 0u); put32(ins + 4u, 1u); put32(ins + 12u, 2u); ++okCount;
                    } else if (op == NV_GA107_THERMAL_OP_SENSOR_TARGET) {
                        put32(ins + 0u, 0u); put32(ins + 4u, 1u); put32(ins + 16u, NV_GA107_THERMAL_TARGET_GPU); ++okCount;
                    } else if (op == NV_GA107_THERMAL_OP_SENSOR_READING_RANGE) {
                        put32(ins + 0u, 0u); put32(ins + 4u, 1u);
                        put32(ins + 16u, static_cast<NVU32>(tempMinC));
                        put32(ins + 20u, static_cast<NVU32>(tempMaxC)); ++okCount;
                    } else if (op == NV_GA107_THERMAL_OP_SENSOR_READING) {
                        if (unexecutedThermalReading) {
                            put32(ins + 0u, 0u); put32(ins + 4u, 0u);
                        } else if (failThermalReading) {
                            put32(ins + 0u, 0x0000001fu); put32(ins + 4u, 1u);
                        } else {
                            put32(ins + 0u, 0u); put32(ins + 4u, 1u);
                            put32(ins + 16u, static_cast<NVU32>(gpuTempC)); ++okCount;
                        }
                    }
                }
                put32(pOut + 16u, okCount);
            }
            enqueueRx(buildWire(fn, seq, rxNextTransport++, 0u, r));
        }
    }

    static NVU32 write32(void *c, NVU32, NVU32) { static_cast<PerfThermalSim *>(c)->processTx(); return 0u; }
    static NVU32 readQ(void *, const unsigned char *b, NVU32 o, unsigned char *d, NVU32 n, NVU32 *x) { std::memcpy(d, b + o, n); *x = n; return 0u; }
    static NVU32 writeQ(void *, unsigned char *b, NVU32 o, const unsigned char *s, NVU32 n, NVU32 *x) { std::memcpy(b + o, s, n); *x = n; return 0u; }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 evt(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32) { return 0u; }
    static NVU32 svc(void *, NVGspBootCompletionHealth *h) { *h = NV_GSP_COMPLETION_HEALTHY; return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<PerfThermalSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<PerfThermalSim *>(c)->now += u; }
    NVGspRpc610Io io() { return {write32, readQ, writeQ, fence, evt, svc, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspRpc610Budget budget() { return {10u, 10000u, 64u, 16u, 1000000ull}; }
};

int main()
{
    // 1. P-state one-hot decoder checks.
    NVU32 lvl = 99u;
    checkBool("P0 (0x0001) and P8 (0x0100) and P15 (0x8000) decode accurately",
              nvGa107DecodePstateMask610(0x0001u, &lvl) && lvl == 0u &&
              nvGa107DecodePstateMask610(0x0100u, &lvl) && lvl == 8u &&
              nvGa107DecodePstateMask610(0x8000u, &lvl) && lvl == 15u);
    checkBool("zero, multi-bit, and >P15 masks refused by P-state decoder",
              !nvGa107DecodePstateMask610(0u, &lvl) &&
              !nvGa107DecodePstateMask610(0x0003u, &lvl) &&
              !nvGa107DecodePstateMask610(0x10000u, &lvl));

    PerfThermalSim sim;
    auto ws = std::make_unique<NVGspRmBootstrap610Workspace>();
    const auto io = sim.io();
    const auto timing = sim.timing();
    const auto budget = PerfThermalSim::budget();

    // 2. Initial telemetry snapshot reads P8 + 48 C GPU sensor 0.
    NVGa107PerfThermalTelemetry610 tel = {};
    checkBool("unified telemetry query reads P8 idle + 48 C GPU core sensor with valid [-5, 105] range",
              nvGa107QueryPerfAndThermal610(&sim.session, &sim.core, &io, &timing, &budget,
                                            sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                            ws.get(), &tel) == NV_GSP_RM610_OK &&
              tel.pstateValid && tel.currentPstateLevel == 8u && tel.currentPstateMask == 0x100u &&
              tel.thermal.valid && tel.thermal.availableSensors == 2u &&
              tel.thermal.targetType == NV_GA107_THERMAL_TARGET_GPU &&
              tel.thermal.currentTempC == 48 && tel.thermal.rangeValid &&
              tel.thermal.minTempC == -5 && tel.thermal.maxTempC == 105);

    // 3. Laptop AC power source + aux P0 + MAX CUDA perf boost moves GPU to P0!
    checkBool("AC power source + AUX P0 + MAX CUDA boost transitions GA107 from P8 -> P0",
              nvGa107SetPowerSource610(&sim.session, &sim.core, &io, &timing, &budget,
                                       sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                       ws.get(), NV_GA107_POWER_SOURCE_AC) == NV_GSP_RM610_OK &&
              sim.powerSource == NV_GA107_POWER_SOURCE_AC &&
              nvGa107SetAuxPowerState610(&sim.session, &sim.core, &io, &timing, &budget,
                                         sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                         ws.get(), 0u) == NV_GSP_RM610_OK &&
              sim.auxPowerState == 0u &&
              nvGa107SetPerfBoost610(&sim.session, &sim.core, &io, &timing, &budget,
                                     sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                     ws.get(), NV_GA107_PERF_BOOST_CMD_TO_MAX, true, 60u) == NV_GSP_RM610_OK &&
              sim.lastBoostFlags == (NV_GA107_PERF_BOOST_CMD_TO_MAX | NV_GA107_PERF_BOOST_FLAG_CUDA) &&
              sim.lastBoostDuration == 60u);

    NVU32 mask = 0u;
    checkBool("subsequent P-state query observes boosted P0 (0x0001)",
              nvGa107QueryCurrentPstate610(&sim.session, &sim.core, &io, &timing, &budget,
                                           sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                           ws.get(), &mask, &lvl) == NV_GSP_RM610_OK &&
              mask == 0x0001u && lvl == 0u);

    // 4. Infinite boost duration (0xFFFFFFFF) accepted; CLEAR returns to P8.
    checkBool("INFINITE boost duration accepted and CLEAR (duration 0) returns to P8",
              nvGa107SetPerfBoost610(&sim.session, &sim.core, &io, &timing, &budget,
                                     sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                     ws.get(), NV_GA107_PERF_BOOST_CMD_1LEVEL, false,
                                     NV_GA107_PERF_BOOST_DURATION_INFINITE) == NV_GSP_RM610_OK &&
              sim.currentPstateMask == 0x0004u &&
              nvGa107SetPerfBoost610(&sim.session, &sim.core, &io, &timing, &budget,
                                     sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                     ws.get(), NV_GA107_PERF_BOOST_CMD_CLEAR, false, 0u) == NV_GSP_RM610_OK &&
              sim.currentPstateMask == 0x0100u);

    // 5. Argument validation refusals.
    checkBool("CLEAR with nonzero duration, boost with 0 or >3600 duration, and invalid cmd refused",
              nvGa107SetPerfBoost610(&sim.session, &sim.core, &io, &timing, &budget,
                                     sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                     ws.get(), NV_GA107_PERF_BOOST_CMD_CLEAR, false, 10u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107SetPerfBoost610(&sim.session, &sim.core, &io, &timing, &budget,
                                     sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                     ws.get(), NV_GA107_PERF_BOOST_CMD_TO_MAX, false, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107SetPerfBoost610(&sim.session, &sim.core, &io, &timing, &budget,
                                     sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                     ws.get(), NV_GA107_PERF_BOOST_CMD_TO_MAX, false, 3601u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107SetPerfBoost610(&sim.session, &sim.core, &io, &timing, &budget,
                                     sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                     ws.get(), 3u, false, 10u) == NV_GSP_RM610_ERR_ARGUMENT);

    checkBool("invalid powerSource (>1) and auxPowerState (>4) refused",
              nvGa107SetPowerSource610(&sim.session, &sim.core, &io, &timing, &budget,
                                       sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                       ws.get(), 2u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107SetAuxPowerState610(&sim.session, &sim.core, &io, &timing, &budget,
                                         sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                         ws.get(), 5u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 6. Thermal fail-closed checks: unexecuted reading, error status, and out-of-range reading!
    NVGa107ThermalSnapshot610 snap = {};
    sim.unexecutedThermalReading = true;
    checkBool("unexecuted thermal reading instruction fails closed (ERR_RM_STATUS)",
              nvGa107QueryThermalSensor610(&sim.session, &sim.core, &io, &timing, &budget,
                                           sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                           ws.get(), 0u, &snap) == NV_GSP_RM610_ERR_RM_STATUS &&
              !snap.valid);
    sim.unexecutedThermalReading = false;

    sim.failThermalReading = true;
    checkBool("nonzero thermal reading instruction result fails closed (ERR_RM_STATUS)",
              nvGa107QueryThermalSensor610(&sim.session, &sim.core, &io, &timing, &budget,
                                           sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                           ws.get(), 0u, &snap) == NV_GSP_RM610_ERR_RM_STATUS &&
              !snap.valid);
    sim.failThermalReading = false;

    sim.gpuTempC = 250; // outside [-5, 105]!
    checkBool("corrupted out-of-range GPU temperature (250 C > 105 C max) fails closed (ERR_WIRE_FORMAT)",
              nvGa107QueryThermalSensor610(&sim.session, &sim.core, &io, &timing, &budget,
                                           sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                           ws.get(), 0u, &snap) == NV_GSP_RM610_ERR_WIRE_FORMAT &&
              !snap.valid);
    sim.gpuTempC = 63;

    // 7. Corrupted multi-bit P-state reply rejected.
    sim.currentPstateMask = 0x101u;
    checkBool("corrupted multi-bit P-state RPC reply fails closed (ERR_WIRE_FORMAT)",
              nvGa107QueryCurrentPstate610(&sim.session, &sim.core, &io, &timing, &budget,
                                           sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                           ws.get(), &mask, &lvl) == NV_GSP_RM610_ERR_WIRE_FORMAT);
    sim.currentPstateMask = 0x0001u;

    // 8. Negative temperatures (sub-zero bench cooling) decode accurately as signed NvS32.
    sim.gpuTempC = -2;
    checkBool("signed negative temperature (-2 C inside [-5, 105]) decodes accurately",
              nvGa107QueryThermalSensor610(&sim.session, &sim.core, &io, &timing, &budget,
                                           sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                           ws.get(), 0u, &snap) == NV_GSP_RM610_OK &&
              snap.valid && snap.currentTempC == -2);

    // 9. Missing subdevice or null arguments refused cleanly.
    auto noSub = sim.core;
    noSub.subdeviceAllocated = false;
    checkBool("unallocated subdevice refused across perf and thermal RPCs",
              nvGa107QueryCurrentPstate610(&sim.session, &noSub, &io, &timing, &budget,
                                           sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                           ws.get(), &mask, &lvl) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107SetPerfBoost610(&sim.session, &noSub, &io, &timing, &budget,
                                     sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                     ws.get(), NV_GA107_PERF_BOOST_CMD_TO_MAX, false, 10u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107QueryThermalSensor610(&sim.session, &noSub, &io, &timing, &budget,
                                           sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                           ws.get(), 0u, &snap) == NV_GSP_RM610_ERR_ARGUMENT);

    // 10. Battery power source restores cleanly.
    checkBool("battery power source + aux P3 update succeeds",
              nvGa107SetPowerSource610(&sim.session, &sim.core, &io, &timing, &budget,
                                       sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                       ws.get(), NV_GA107_POWER_SOURCE_BATTERY) == NV_GSP_RM610_OK &&
              sim.powerSource == NV_GA107_POWER_SOURCE_BATTERY &&
              nvGa107SetAuxPowerState610(&sim.session, &sim.core, &io, &timing, &budget,
                                         sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                         ws.get(), 3u) == NV_GSP_RM610_OK &&
              sim.auxPowerState == 3u);

    // 11. Exact LP64 wire size constants pinned.
    checkBool("verified LP64 wire sizes (4/8/4/4/44/1432 B) pinned",
              NV_GA107_PERF_PSTATE_PARAMS_BYTES == 4u &&
              NV_GA107_PERF_BOOST_PARAMS_BYTES == 8u &&
              NV_GA107_PERF_POWERSTATE_PARAMS_BYTES == 4u &&
              NV_GA107_PERF_AUX_POWER_PARAMS_BYTES == 4u &&
              NV_GA107_THERMAL_INSTR_BYTES == 44u &&
              NV_GA107_THERMAL_EXEC_V2_PARAMS_BYTES == 1432u);

    // 12. Exhaustive one-hot P0..P15 decoder walk.
    bool all16Ok = true;
    for (NVU32 bit = 0u; bit < 16u; ++bit) {
        NVU32 decoded = 99u;
        if (!nvGa107DecodePstateMask610(1u << bit, &decoded) || decoded != bit) all16Ok = false;
    }
    checkBool("all 16 one-hot P-state masks (P0..P15) decode bijectively", all16Ok);

    // 13. Read-only IO (allowWrites=false) refuses RPC writes without transmitting.
    auto roIo = io;
    roIo.allowWrites = false;
    checkBool("allowWrites=false refuses P-state query, boost, and thermal RPCs",
              nvGa107QueryCurrentPstate610(&sim.session, &sim.core, &roIo, &timing, &budget,
                                           sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                           ws.get(), &mask, &lvl) != NV_GSP_RM610_OK &&
              nvGa107SetPerfBoost610(&sim.session, &sim.core, &roIo, &timing, &budget,
                                     sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                     ws.get(), NV_GA107_PERF_BOOST_CMD_TO_MAX, false, 10u) != NV_GSP_RM610_OK &&
              nvGa107QueryThermalSensor610(&sim.session, &sim.core, &roIo, &timing, &budget,
                                           sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                           ws.get(), 0u, &snap) != NV_GSP_RM610_OK);

    // 14. Null output pointers refused cleanly.
    checkBool("null output pointers refused across telemetry helpers",
              nvGa107QueryCurrentPstate610(&sim.session, &sim.core, &io, &timing, &budget,
                                           sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                           ws.get(), nullptr, &lvl) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107QueryThermalSensor610(&sim.session, &sim.core, &io, &timing, &budget,
                                           sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                           ws.get(), 0u, nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvGa107QueryPerfAndThermal610(&sim.session, &sim.core, &io, &timing, &budget,
                                            sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                            ws.get(), nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 15. Range boundary temperatures (-5 C exact min and +105 C exact max) accepted cleanly.
    sim.gpuTempC = -5;
    const bool minOk = nvGa107QueryThermalSensor610(&sim.session, &sim.core, &io, &timing, &budget,
                                                    sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                                    ws.get(), 0u, &snap) == NV_GSP_RM610_OK &&
                       snap.currentTempC == -5;
    sim.gpuTempC = 105;
    const bool maxOk = nvGa107QueryThermalSensor610(&sim.session, &sim.core, &io, &timing, &budget,
                                                    sim.shared.data(), static_cast<NVU32>(sim.shared.size()),
                                                    ws.get(), 0u, &snap) == NV_GSP_RM610_OK &&
                       snap.currentTempC == 105;
    checkBool("exact inclusive thermal range endpoints (-5 C and +105 C) accepted", minOk && maxOk);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
