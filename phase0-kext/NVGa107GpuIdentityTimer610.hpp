// SPDX-License-Identifier: MIT
// GA107 610.57.04 Live GPU Identity, SM 8.6 GPC/TPC/ROP Floorplan & Calibrated
// GPU<->CPU PTIMER Queries over RM_CONTROL (fn = 2).
//
// All command IDs, LP64 struct sizes, and field offsets verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/ctrl/ctrl2080/
//   {ctrl2080gpu.h, ctrl2080tmr.h, ctrl2080gr.h}
// using Clang `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - NV2080_CTRL_CMD_GPU_GET_NAME_STRING       (0x20800110): 68 B  (ascii[64] @ +4)
//   - NV2080_CTRL_CMD_GPU_GET_SHORT_NAME_STRING (0x20800111): 64 B  (ascii[64] @ +0)
//   - NV2080_CTRL_CMD_GPU_GET_GID_INFO          (0x2080014a): 268 B (index @ 0, flags @ 4, length @ 8, data[256] @ 12)
//   - NV2080_CTRL_CMD_TIMER_GET_TIME            (0x20800403): 8 B   (time_nsec @ 0)
//   - NV2080_CTRL_CMD_TIMER_GET_GPU_CPU_TIME_CORRELATION_INFO (0x20800406): 264 B (clkId @ 0, count @ 1, samples[16] @ 8)
//   - NV2080_CTRL_CMD_GR_GET_ROP_INFO           (0x20801213): 12 B  (ropUnitCount, ropOpsFactor, ropOpsCount)
//   - NV2080_CTRL_CMD_GR_GET_GPC_MASK           (0x2080122a): 24 B  (grRouteInfo[16] @ 0, gpcMask @ 16)
//   - NV2080_CTRL_CMD_GR_GET_TPC_MASK           (0x2080122b): 24 B  (grRouteInfo[16] @ 0, gpcId @ 16, tpcMask @ 20).
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_GPU_IDENTITY_TIMER610_HPP
#define NV_GA107_GPU_IDENTITY_TIMER610_HPP

#include "NVGspRmBootstrap610.hpp"

// Verified 610.57.04 NV2080 RM_CONTROL command IDs.
#define NV2080_CTRL_CMD_GPU_GET_NAME_STRING_610             0x20800110u
#define NV2080_CTRL_CMD_GPU_GET_SHORT_NAME_STRING_610       0x20800111u
#define NV2080_CTRL_CMD_GPU_GET_GID_INFO_610                0x2080014au
#define NV2080_CTRL_CMD_TIMER_GET_TIME_610                  0x20800403u
#define NV2080_CTRL_CMD_TIMER_GET_GPU_CPU_CORR_610          0x20800406u
#define NV2080_CTRL_CMD_GR_GET_ROP_INFO_610                 0x20801213u
#define NV2080_CTRL_CMD_GR_GET_GPC_MASK_610                 0x2080122au
#define NV2080_CTRL_CMD_GR_GET_TPC_MASK_610                 0x2080122bu

// Verified LP64 wire payload sizes.
#define NV_GA107_GPU_NAME_MAX_BYTES                         64u
#define NV_GA107_GPU_NAME_PARAMS_BYTES                      68u
#define NV_GA107_GPU_SHORT_NAME_PARAMS_BYTES                64u
#define NV_GA107_GPU_GID_PARAMS_BYTES                       268u
#define NV_GA107_GPU_UUID_BYTES                             16u
#define NV_GA107_GPU_GID_FLAGS_BINARY_SHA1                  0x00000002u

#define NV_GA107_TMR_GET_TIME_PARAMS_BYTES                  8u
#define NV_GA107_TMR_CORR_MAX_SAMPLES                       16u
#define NV_GA107_TMR_CORR_PARAMS_BYTES                      264u
#define NV_GA107_TMR_CLK_ID_OSTIME                          1u
#define NV_GA107_TMR_CLK_ID_TSC                             2u
#define NV_GA107_TMR_CLK_ID_PLATFORM_API                    3u

#define NV_GA107_GR_ROP_INFO_PARAMS_BYTES                   12u
#define NV_GA107_GR_GPC_MASK_PARAMS_BYTES                   24u
#define NV_GA107_GR_TPC_MASK_PARAMS_BYTES                   24u
#define NV_GA107_MAX_GPCS                                   8u

// Ampere SM 8.6 (GA107): 2 SMs per TPC, 128 FP32 CUDA cores per SM.
#define NV_GA107_SM86_SMS_PER_TPC                           2u
#define NV_GA107_SM86_FP32_CORES_PER_SM                     128u

struct NVGa107GpuIdentity610 {
    char marketingName[NV_GA107_GPU_NAME_MAX_BYTES];
    char shortName[NV_GA107_GPU_NAME_MAX_BYTES];
    unsigned char uuid[NV_GA107_GPU_UUID_BYTES];
    char uuidString[41]; // "GPU-xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx\0"
    NVGspWprU64 derivedRegistryId;
    bool namesValid;
    bool uuidValid;
};

struct NVGa107TimeSample610 {
    NVGspWprU64 cpuTime;
    NVGspWprU64 gpuTimeNs;
};

struct NVGa107TimerCorrelation610 {
    NVU32 sampleCount;
    NVGa107TimeSample610 samples[NV_GA107_TMR_CORR_MAX_SAMPLES];
    NVGa107TimeSample610 bestSample; // Lowest-jitter consecutive-delta pair
    NVGspWprU64 minCpuDelta;
    bool valid;
};

struct NVGa107GrFloorplan610 {
    NVU32 gpcMask;
    NVU32 gpcCount;
    NVU32 tpcMasks[NV_GA107_MAX_GPCS];
    NVU32 totalTpcCount;
    NVU32 estimatedSm86Count;
    NVU32 estimatedCudaCores;
    NVU32 ropUnitCount;
    NVU32 ropOpsFactor;
    NVU32 ropOpsPerClock;
    bool valid;
};

static inline NVU32 nvGa107Popcount32(NVU32 v)
{
    NVU32 c = 0u;
    while (v) { c += (v & 1u); v >>= 1; }
    return c;
}

static inline void nvGa107SanitizeAscii64(const unsigned char *src, char dst[NV_GA107_GPU_NAME_MAX_BYTES])
{
    NVU32 i = 0u;
    for (; i + 1u < NV_GA107_GPU_NAME_MAX_BYTES; ++i) {
        const unsigned char ch = src[i];
        if (ch == 0u) break;
        dst[i] = (ch >= 0x20u && ch <= 0x7eu) ? static_cast<char>(ch) : '?';
    }
    dst[i] = '\0';
}

static inline void nvGa107FormatGpuUuid(const unsigned char u[NV_GA107_GPU_UUID_BYTES], char out[41])
{
    static const char kHex[17] = "0123456789abcdef";
    out[0] = 'G'; out[1] = 'P'; out[2] = 'U'; out[3] = '-';
    NVU32 pos = 4u;
    for (NVU32 i = 0u; i < NV_GA107_GPU_UUID_BYTES; ++i) {
        if (i == 4u || i == 6u || i == 8u || i == 10u) out[pos++] = '-';
        out[pos++] = kHex[(u[i] >> 4) & 0xfu];
        out[pos++] = kHex[u[i] & 0xfu];
    }
    out[pos] = '\0';
}

// Query marketing name (0x20800110) and short name (0x20800111) from GSP-RM.
static inline NVGspRm610Status nvGa107QueryGpuNameStrings610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107GpuIdentity610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char nameIn[NV_GA107_GPU_NAME_PARAMS_BYTES] = {};
    unsigned char nameOut[NV_GA107_GPU_NAME_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req1 = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_GPU_GET_NAME_STRING_610,
        NV_GSP_RM_RPC_FLAGS_NONE, nameIn, sizeof(nameIn)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req1, nameOut, sizeof(nameOut), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(nameOut)) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    nvGa107SanitizeAscii64(nameOut + 4u, out->marketingName);

    unsigned char shortIn[NV_GA107_GPU_SHORT_NAME_PARAMS_BYTES] = {};
    unsigned char shortOut[NV_GA107_GPU_SHORT_NAME_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req2 = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_GPU_GET_SHORT_NAME_STRING_610,
        NV_GSP_RM_RPC_FLAGS_NONE, shortIn, sizeof(shortIn)
    };
    st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req2, shortOut, sizeof(shortOut), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(shortOut)) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    nvGa107SanitizeAscii64(shortOut, out->shortName);

    out->namesValid = (out->marketingName[0] != '\0');
    return out->namesValid ? NV_GSP_RM610_OK : NV_GSP_RM610_ERR_WIRE_FORMAT;
}

// Query 16-byte binary SHA-1 GPU UUID (0x2080014a), format RFC-4122 GPU-... string & derive 64-bit registryID.
static inline NVGspRm610Status nvGa107QueryGpuUuid610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107GpuIdentity610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GA107_GPU_GID_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_GPU_GID_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, 0u);                                // index = 0
    nvGspRm610Put32(inBuf + 4u, NV_GA107_GPU_GID_FLAGS_BINARY_SHA1);// flags = BINARY | SHA1
    nvGspRm610Put32(inBuf + 8u, NV_GA107_GPU_UUID_BYTES);           // length = 16

    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_GPU_GET_GID_INFO_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    const auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(outBuf)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    const NVU32 len = nvGspRm610Get32(outBuf + 8u);
    if (len != NV_GA107_GPU_UUID_BYTES) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    bool anyNonZero = false;
    NVGspWprU64 hi = 0ull, lo = 0ull;
    for (NVU32 i = 0u; i < NV_GA107_GPU_UUID_BYTES; ++i) {
        out->uuid[i] = outBuf[12u + i];
        if (out->uuid[i] != 0u) anyNonZero = true;
        if (i < 8u) hi = (hi << 8) | out->uuid[i];
        else lo = (lo << 8) | out->uuid[i];
    }
    if (!anyNonZero) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    nvGa107FormatGpuUuid(out->uuid, out->uuidString);
    out->derivedRegistryId = 0x10de000000000000ull | ((hi ^ lo) & 0x0000ffffffffffffull);
    out->uuidValid = true;
    return NV_GSP_RM610_OK;
}

// Query live 64-bit GPU PTIMER timestamp in nanoseconds (0x20800403).
static inline NVGspRm610Status nvGa107QueryGpuTimerNs610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGspWprU64 *gpuTimeNsOut)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !gpuTimeNsOut)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *gpuTimeNsOut = 0ull;

    unsigned char inBuf[NV_GA107_TMR_GET_TIME_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_TMR_GET_TIME_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_TIMER_GET_TIME_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    const auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(outBuf)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    const NVU32 lo = nvGspRm610Get32(outBuf + 0u);
    const NVU32 hi = nvGspRm610Get32(outBuf + 4u);
    *gpuTimeNsOut = static_cast<NVGspWprU64>(lo) | (static_cast<NVGspWprU64>(hi) << 32);
    return (*gpuTimeNsOut != 0ull) ? NV_GSP_RM610_OK : NV_GSP_RM610_ERR_WIRE_FORMAT;
}

// Query correlated GPU<->CPU timestamp samples (0x20800406) & select lowest-jitter sample!
static inline NVGspRm610Status nvGa107QueryGpuCpuTimeCorrelation610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVU32 cpuClkId, NVU32 requestedSamples,
    NVGa107TimerCorrelation610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out ||
        !cpuClkId || cpuClkId > NV_GA107_TMR_CLK_ID_PLATFORM_API ||
        !requestedSamples || requestedSamples > NV_GA107_TMR_CORR_MAX_SAMPLES)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_TMR_CORR_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_TMR_CORR_PARAMS_BYTES] = {};
    inBuf[0u] = static_cast<unsigned char>(cpuClkId);
    inBuf[1u] = static_cast<unsigned char>(requestedSamples);

    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_TIMER_GET_GPU_CPU_CORR_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    const auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(outBuf)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    const NVU32 cnt = outBuf[1u];
    if (!cnt || cnt > requestedSamples) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    out->sampleCount = cnt;
    for (NVU32 i = 0u; i < cnt; ++i) {
        const unsigned char *p = outBuf + 8u + i * 16u;
        const NVGspWprU64 c = static_cast<NVGspWprU64>(nvGspRm610Get32(p + 0u)) |
                              (static_cast<NVGspWprU64>(nvGspRm610Get32(p + 4u)) << 32);
        const NVGspWprU64 g = static_cast<NVGspWprU64>(nvGspRm610Get32(p + 8u)) |
                              (static_cast<NVGspWprU64>(nvGspRm610Get32(p + 12u)) << 32);
        if (!c || !g) return NV_GSP_RM610_ERR_WIRE_FORMAT;
        out->samples[i] = {c, g};
    }

    out->bestSample = out->samples[0];
    out->minCpuDelta = 0xffffffffffffffffull;
    if (cnt == 1u) {
        out->minCpuDelta = 0ull;
    } else {
        for (NVU32 i = 1u; i < cnt; ++i) {
            if (out->samples[i].cpuTime < out->samples[i - 1u].cpuTime ||
                out->samples[i].gpuTimeNs < out->samples[i - 1u].gpuTimeNs)
                return NV_GSP_RM610_ERR_WIRE_FORMAT; // Non-monotonic clock sample!
            const NVGspWprU64 d = out->samples[i].cpuTime - out->samples[i - 1u].cpuTime;
            if (d < out->minCpuDelta) {
                out->minCpuDelta = d;
                out->bestSample = out->samples[i];
            }
        }
    }
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Query live GA107 SM 8.6 GPC/TPC/ROP hardware floorplan (0x2080122a + 0x2080122b + 0x20801213).
static inline NVGspRm610Status nvGa107QueryGrFloorplan610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107GrFloorplan610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    // 1. Query enabled GPC mask (0x2080122a, 24 B).
    unsigned char gpcIn[NV_GA107_GR_GPC_MASK_PARAMS_BYTES] = {};
    unsigned char gpcOut[NV_GA107_GR_GPC_MASK_PARAMS_BYTES] = {};
    const NVGspRmControl610Request gpcReq = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_GR_GET_GPC_MASK_610,
        NV_GSP_RM_RPC_FLAGS_NONE, gpcIn, sizeof(gpcIn)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &gpcReq, gpcOut, sizeof(gpcOut), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(gpcOut)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    out->gpcMask = nvGspRm610Get32(gpcOut + 16u);
    if (!out->gpcMask) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    out->gpcCount = nvGa107Popcount32(out->gpcMask);

    // 2. Query per-GPC TPC mask (0x2080122b, 24 B) for each enabled GPC (0..7).
    for (NVU32 g = 0u; g < NV_GA107_MAX_GPCS; ++g) {
        if ((out->gpcMask & (1u << g)) == 0u) continue;
        unsigned char tpcIn[NV_GA107_GR_TPC_MASK_PARAMS_BYTES] = {};
        unsigned char tpcOut[NV_GA107_GR_TPC_MASK_PARAMS_BYTES] = {};
        nvGspRm610Put32(tpcIn + 16u, g); // gpcId @ +16
        const NVGspRmControl610Request tpcReq = {
            core->hClient, core->hSubdevice, NV2080_CTRL_CMD_GR_GET_TPC_MASK_610,
            NV_GSP_RM_RPC_FLAGS_NONE, tpcIn, sizeof(tpcIn)
        };
        st = nvGspRmControl610(
            session, io, timing, budget, shared, sharedCapacity,
            ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
            ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
            &tpcReq, tpcOut, sizeof(tpcOut), &hdr, &rpc);
        if (st != NV_GSP_RM610_OK) return st;
        if (hdr.paramsSize < sizeof(tpcOut)) return NV_GSP_RM610_ERR_WIRE_FORMAT;
        out->tpcMasks[g] = nvGspRm610Get32(tpcOut + 20u);
        out->totalTpcCount += nvGa107Popcount32(out->tpcMasks[g]);
    }
    if (!out->totalTpcCount) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    out->estimatedSm86Count = out->totalTpcCount * NV_GA107_SM86_SMS_PER_TPC;
    out->estimatedCudaCores = out->estimatedSm86Count * NV_GA107_SM86_FP32_CORES_PER_SM;

    // 3. Query ROP unit/ops info (0x20801213, 12 B).
    unsigned char ropIn[NV_GA107_GR_ROP_INFO_PARAMS_BYTES] = {};
    unsigned char ropOut[NV_GA107_GR_ROP_INFO_PARAMS_BYTES] = {};
    const NVGspRmControl610Request ropReq = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_GR_GET_ROP_INFO_610,
        NV_GSP_RM_RPC_FLAGS_NONE, ropIn, sizeof(ropIn)
    };
    st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &ropReq, ropOut, sizeof(ropOut), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(ropOut)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    out->ropUnitCount = nvGspRm610Get32(ropOut + 0u);
    out->ropOpsFactor = nvGspRm610Get32(ropOut + 4u);
    out->ropOpsPerClock = nvGspRm610Get32(ropOut + 8u);
    out->valid = (out->ropUnitCount > 0u);
    return out->valid ? NV_GSP_RM610_OK : NV_GSP_RM610_ERR_WIRE_FORMAT;
}

#endif // NV_GA107_GPU_IDENTITY_TIMER610_HPP
