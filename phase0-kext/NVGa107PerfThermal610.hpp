// SPDX-License-Identifier: MIT
// GA107 610.57.04 Performance State, Boost, Laptop AC/Battery Power Source,
// and Thermal Sensor Telemetry Controller over RM_CONTROL (fn = 2).
//
// All command IDs, opcodes, flags, and LP64 payload sizes verified directly
// against reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/ctrl/ctrl2080/
// using Clang `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - NV2080_CTRL_CMD_PERF_GET_CURRENT_PSTATE (0x20802068): 4 bytes (currPstate mask)
//   - NV2080_CTRL_CMD_PERF_BOOST              (0x2080200a): 8 bytes (flags, duration)
//   - NV2080_CTRL_CMD_PERF_SET_POWERSTATE     (0x2080205b): 4 bytes (AC=0 / BATTERY=1)
//   - NV2080_CTRL_CMD_PERF_SET_AUX_POWER_STATE(0x20802092): 4 bytes (aux P0..P4)
//   - NV2080_CTRL_CMD_THERMAL_SYSTEM_EXECUTE_V2 (0x20800513): 1432 bytes
//       24 B header + 32 * 44 B NV2080_CTRL_THERMAL_SYSTEM_INSTRUCTION.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct MMIO.

#ifndef NV_GA107_PERF_THERMAL610_HPP
#define NV_GA107_PERF_THERMAL610_HPP

#include "NVGa107GpuRuntime610.hpp"

// Verified 610.57.04 NV2080 Perf & Thermal RM_CONTROL command IDs.
#define NV2080_CTRL_CMD_PERF_BOOST_610                 0x2080200au
#define NV2080_CTRL_CMD_PERF_SET_POWERSTATE_610        0x2080205bu
#define NV2080_CTRL_CMD_PERF_GET_CURRENT_PSTATE_610    0x20802068u
#define NV2080_CTRL_CMD_PERF_SET_AUX_POWER_STATE_610   0x20802092u
#define NV2080_CTRL_CMD_THERMAL_SYSTEM_EXECUTE_V2_610  0x20800513u

// Exact LP64 parameter payload sizes (Clang _Static_assert verified).
#define NV_GA107_PERF_PSTATE_PARAMS_BYTES              4u
#define NV_GA107_PERF_BOOST_PARAMS_BYTES               8u
#define NV_GA107_PERF_POWERSTATE_PARAMS_BYTES          4u
#define NV_GA107_PERF_AUX_POWER_PARAMS_BYTES           4u
#define NV_GA107_THERMAL_INSTR_BYTES                   44u
#define NV_GA107_THERMAL_MAX_INSTR                     32u
#define NV_GA107_THERMAL_EXEC_V2_HEADER_BYTES          24u
#define NV_GA107_THERMAL_EXEC_V2_PARAMS_BYTES          1432u

// Perf boost flags, durations, power sources, and P-state constants (ctrl2080perf.h).
#define NV_GA107_PERF_BOOST_CMD_CLEAR                  0u
#define NV_GA107_PERF_BOOST_CMD_1LEVEL                 1u
#define NV_GA107_PERF_BOOST_CMD_TO_MAX                 2u
#define NV_GA107_PERF_BOOST_FLAG_CUDA                  (1u << 4)
#define NV_GA107_PERF_BOOST_FLAG_ASYNC                 (1u << 5)
#define NV_GA107_PERF_BOOST_DURATION_MAX_SEC           3600u
#define NV_GA107_PERF_BOOST_DURATION_INFINITE          0xffffffffu

#define NV_GA107_POWER_SOURCE_AC                       0u
#define NV_GA107_POWER_SOURCE_BATTERY                  1u
#define NV_GA107_AUX_POWER_STATE_MAX                   4u

// Thermal System v2 API version, targets, and opcodes (ctrl2080thermal.h).
#define NV_GA107_THERMAL_API_VER                       1u
#define NV_GA107_THERMAL_API_REV                       0u
#define NV_GA107_THERMAL_EXEC_FLAGS_DEFAULT            0u
#define NV_GA107_THERMAL_EXEC_FLAGS_IGNORE_FAIL        1u
#define NV_GA107_THERMAL_TARGET_GPU                    1u
#define NV_GA107_THERMAL_TARGET_MEMORY                 2u
#define NV_GA107_THERMAL_OP_SENSORS_AVAILABLE          0x00000500u
#define NV_GA107_THERMAL_OP_SENSOR_TARGET              0x00000520u
#define NV_GA107_THERMAL_OP_SENSOR_READING_RANGE       0x00000540u
#define NV_GA107_THERMAL_OP_SENSOR_READING             0x00001500u

struct NVGa107ThermalSnapshot610 {
    NVU32 availableSensors;
    NVU32 sensorIndex;
    NVU32 targetType;
    signed int currentTempC;
    signed int minTempC;
    signed int maxTempC;
    bool rangeValid;
    bool valid;
};

struct NVGa107PerfThermalTelemetry610 {
    NVU32 currentPstateMask;
    NVU32 currentPstateLevel; // 0 = P0 (max perf) .. 15 = P15 (deep idle)
    bool pstateValid;
    NVGa107ThermalSnapshot610 thermal;
};

static inline signed int nvGa107GetS32Le(const unsigned char *p)
{
    return static_cast<signed int>(nvGspRm610Get32(p));
}

// Decode a one-hot NV2080_CTRL_PERF_PSTATES_P* bitmask (bit 0 = P0 .. bit 15 = P15).
static inline bool nvGa107DecodePstateMask610(NVU32 mask, NVU32 *levelOut)
{
    if (!levelOut || !mask || mask > 0x8000u || (mask & (mask - 1u)) != 0u) return false;
    NVU32 level = 0u;
    while ((mask & 1u) == 0u) {
        mask >>= 1u;
        ++level;
    }
    *levelOut = level;
    return true;
}

// Query live GA107 P-state via NV2080_CTRL_CMD_PERF_GET_CURRENT_PSTATE (0x20802068).
static inline NVGspRm610Status nvGa107QueryCurrentPstate610(
    NVGspRpc610Session *session,
    const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVU32 *pstateMaskOut, NVU32 *pstateLevelOut)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !pstateMaskOut || !pstateLevelOut)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inParams[NV_GA107_PERF_PSTATE_PARAMS_BYTES] = {};
    unsigned char outParams[NV_GA107_PERF_PSTATE_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_PERF_GET_CURRENT_PSTATE_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inParams, sizeof(inParams)
    };
    NVGspRmControl610ReplyHeader hdr = {};
    NVGspRpc610CallResult rpc = {};
    const auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outParams, sizeof(outParams), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(outParams)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    const NVU32 mask = nvGspRm610Get32(outParams);
    NVU32 level = 0u;
    if (!nvGa107DecodePstateMask610(mask, &level)) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    *pstateMaskOut = mask;
    *pstateLevelOut = level;
    return NV_GSP_RM610_OK;
}

// Request or clear a GA107 P-state clock boost via NV2080_CTRL_CMD_PERF_BOOST (0x2080200a).
static inline NVGspRm610Status nvGa107SetPerfBoost610(
    NVGspRpc610Session *session,
    const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVU32 boostCmd, bool cudaWorkload, NVU32 durationSec)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || boostCmd > NV_GA107_PERF_BOOST_CMD_TO_MAX)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (boostCmd == NV_GA107_PERF_BOOST_CMD_CLEAR) {
        if (durationSec != 0u) return NV_GSP_RM610_ERR_ARGUMENT;
    } else {
        if (!durationSec ||
            (durationSec > NV_GA107_PERF_BOOST_DURATION_MAX_SEC &&
             durationSec != NV_GA107_PERF_BOOST_DURATION_INFINITE))
            return NV_GSP_RM610_ERR_ARGUMENT;
    }

    unsigned char inParams[NV_GA107_PERF_BOOST_PARAMS_BYTES] = {};
    unsigned char outParams[NV_GA107_PERF_BOOST_PARAMS_BYTES] = {};
    const NVU32 flags = (boostCmd & 0x3u) | (cudaWorkload ? NV_GA107_PERF_BOOST_FLAG_CUDA : 0u);
    nvGspRm610Put32(inParams + 0u, flags);
    nvGspRm610Put32(inParams + 4u, durationSec);

    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_PERF_BOOST_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inParams, sizeof(inParams)
    };
    NVGspRmControl610ReplyHeader hdr = {};
    NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outParams, sizeof(outParams), &hdr, &rpc);
}

// Inform GSP-RM of laptop AC vs battery power source via NV2080_CTRL_CMD_PERF_SET_POWERSTATE (0x2080205b).
static inline NVGspRm610Status nvGa107SetPowerSource610(
    NVGspRpc610Session *session,
    const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVU32 powerSource)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws ||
        (powerSource != NV_GA107_POWER_SOURCE_AC && powerSource != NV_GA107_POWER_SOURCE_BATTERY))
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inParams[NV_GA107_PERF_POWERSTATE_PARAMS_BYTES] = {};
    unsigned char outParams[NV_GA107_PERF_POWERSTATE_PARAMS_BYTES] = {};
    nvGspRm610Put32(inParams, powerSource);

    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_PERF_SET_POWERSTATE_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inParams, sizeof(inParams)
    };
    NVGspRmControl610ReplyHeader hdr = {};
    NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outParams, sizeof(outParams), &hdr, &rpc);
}

// Inform GSP-RM of auxiliary laptop power budget state (P0..P4) via 0x20802092.
static inline NVGspRm610Status nvGa107SetAuxPowerState610(
    NVGspRpc610Session *session,
    const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVU32 auxPowerState)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || auxPowerState > NV_GA107_AUX_POWER_STATE_MAX)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inParams[NV_GA107_PERF_AUX_POWER_PARAMS_BYTES] = {};
    unsigned char outParams[NV_GA107_PERF_AUX_POWER_PARAMS_BYTES] = {};
    nvGspRm610Put32(inParams, auxPowerState);

    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_PERF_SET_AUX_POWER_STATE_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inParams, sizeof(inParams)
    };
    NVGspRmControl610ReplyHeader hdr = {};
    NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outParams, sizeof(outParams), &hdr, &rpc);
}

// Helper: populate one 44-byte thermal instruction inside a 1432-byte EXECUTE_V2 buffer.
static inline void nvGa107WriteThermalInstr610(
    unsigned char *execParams, NVU32 idx, NVU32 opcode, NVU32 op0)
{
    unsigned char *ins = execParams + NV_GA107_THERMAL_EXEC_V2_HEADER_BYTES +
                         idx * NV_GA107_THERMAL_INSTR_BYTES;
    nvGspRm610Put32(ins + 0u, 0u);     // result
    nvGspRm610Put32(ins + 4u, 0u);     // executed
    nvGspRm610Put32(ins + 8u, opcode); // opcode
    nvGspRm610Put32(ins + 12u, op0);   // operands[0] (e.g. sensorIndex)
}

// Batch-query live GPU thermal telemetry (sensor count, target, range, & °C reading)
// in one NV2080_CTRL_CMD_THERMAL_SYSTEM_EXECUTE_V2 (0x20800513) RPC call.
static inline NVGspRm610Status nvGa107QueryThermalSensor610(
    NVGspRpc610Session *session,
    const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVU32 sensorIndex, NVGa107ThermalSnapshot610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inParams[NV_GA107_THERMAL_EXEC_V2_PARAMS_BYTES] = {};
    nvGspRm610Put32(inParams + 0u, NV_GA107_THERMAL_API_VER);
    nvGspRm610Put32(inParams + 4u, NV_GA107_THERMAL_API_REV);
    nvGspRm610Put32(inParams + 8u, NV_GA107_THERMAL_INSTR_BYTES);
    nvGspRm610Put32(inParams + 12u, NV_GA107_THERMAL_EXEC_FLAGS_IGNORE_FAIL);
    nvGspRm610Put32(inParams + 16u, 0u);
    nvGspRm610Put32(inParams + 20u, 4u); // 4 instructions

    nvGa107WriteThermalInstr610(inParams, 0u, NV_GA107_THERMAL_OP_SENSORS_AVAILABLE, 0u);
    nvGa107WriteThermalInstr610(inParams, 1u, NV_GA107_THERMAL_OP_SENSOR_TARGET, sensorIndex);
    nvGa107WriteThermalInstr610(inParams, 2u, NV_GA107_THERMAL_OP_SENSOR_READING_RANGE, sensorIndex);
    nvGa107WriteThermalInstr610(inParams, 3u, NV_GA107_THERMAL_OP_SENSOR_READING, sensorIndex);

    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_THERMAL_SYSTEM_EXECUTE_V2_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inParams, sizeof(inParams)
    };
    unsigned char outParams[NV_GA107_THERMAL_EXEC_V2_PARAMS_BYTES] = {};
    NVGspRmControl610ReplyHeader hdr = {};
    NVGspRpc610CallResult rpc = {};
    const auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outParams, sizeof(outParams), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(outParams)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    const unsigned char *i0 = outParams + NV_GA107_THERMAL_EXEC_V2_HEADER_BYTES + 0u * NV_GA107_THERMAL_INSTR_BYTES;
    const unsigned char *i1 = outParams + NV_GA107_THERMAL_EXEC_V2_HEADER_BYTES + 1u * NV_GA107_THERMAL_INSTR_BYTES;
    const unsigned char *i2 = outParams + NV_GA107_THERMAL_EXEC_V2_HEADER_BYTES + 2u * NV_GA107_THERMAL_INSTR_BYTES;
    const unsigned char *i3 = outParams + NV_GA107_THERMAL_EXEC_V2_HEADER_BYTES + 3u * NV_GA107_THERMAL_INSTR_BYTES;

    // Require reading instruction (i3) to have actually executed with NV_OK (0)!
    if (nvGspRm610Get32(i3 + 4u) == 0u || nvGspRm610Get32(i3 + 0u) != 0u)
        return NV_GSP_RM610_ERR_RM_STATUS;

    NVGa107ThermalSnapshot610 snap = {};
    snap.sensorIndex = sensorIndex;
    if (nvGspRm610Get32(i0 + 4u) != 0u && nvGspRm610Get32(i0 + 0u) == 0u)
        snap.availableSensors = nvGspRm610Get32(i0 + 12u);
    if (nvGspRm610Get32(i1 + 4u) != 0u && nvGspRm610Get32(i1 + 0u) == 0u)
        snap.targetType = nvGspRm610Get32(i1 + 16u);
    if (nvGspRm610Get32(i2 + 4u) != 0u && nvGspRm610Get32(i2 + 0u) == 0u) {
        snap.minTempC = nvGa107GetS32Le(i2 + 16u);
        snap.maxTempC = nvGa107GetS32Le(i2 + 20u);
        snap.rangeValid = (snap.minTempC <= snap.maxTempC);
    }
    snap.currentTempC = nvGa107GetS32Le(i3 + 16u);
    if (snap.rangeValid && (snap.currentTempC < snap.minTempC || snap.currentTempC > snap.maxTempC))
        return NV_GSP_RM610_ERR_WIRE_FORMAT;
    snap.valid = true;
    *out = snap;
    return NV_GSP_RM610_OK;
}

// Unified telemetry helper: reads current P-state + GPU core sensor 0 temperature.
static inline NVGspRm610Status nvGa107QueryPerfAndThermal610(
    NVGspRpc610Session *session,
    const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107PerfThermalTelemetry610 *out)
{
    if (!out) return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};
    const auto pst = nvGa107QueryCurrentPstate610(
        session, core, io, timing, budget, shared, sharedCapacity, ws,
        &out->currentPstateMask, &out->currentPstateLevel);
    if (pst != NV_GSP_RM610_OK) return pst;
    out->pstateValid = true;
    return nvGa107QueryThermalSensor610(
        session, core, io, timing, budget, shared, sharedCapacity, ws, 0u, &out->thermal);
}

#endif // NV_GA107_PERF_THERMAL610_HPP
