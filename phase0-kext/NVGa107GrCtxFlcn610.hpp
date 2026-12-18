// SPDX-License-Identifier: MIT
// GA107 610.57.04 GR Global SM-Order Map, GR Context Save Buffer Size, Live
// Resident GR0 Channel Forensics (`ctrl2080gr.h`) + Falcon/RISC-V DMEM Heap
// Pressure & Engine Architecture Discovery (`ctrl2080flcn.h`) over RM_CONTROL.
//
// All command IDs, LP64 struct sizes, and field offsets verified directly
// against reference/open-gpu-kernel-modules using Clang
// `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - NV2080_CTRL_CMD_GR_GET_CTX_BUFFER_SIZE        (0x20801218): 16 B (hChannel@0, totalBufferSize@8)
//   - NV2080_CTRL_CMD_GR_GET_GLOBAL_SM_ORDER        (0x2080121b): 9240 B (off-stack workspace!)
//       globalSmId[512] (18 B each: gpcId@0, localTpcId@2, localSmId@4, globalTpcId@6, virtualGpcId@8),
//       numSm@9216, numTpc@9218, grRouteInfo@9224
//   - NV2080_CTRL_CMD_GR_GET_CURRENT_RESIDENT_CHANNEL (0x2080121c): 24 B (chID@0, grRouteInfo@8)
//   - NV2080_CTRL_CMD_FLCN_GET_DMEM_USAGE           (0x20803101): 12 B (flcnID@0, heapSize@4, heapFree@8)
//   - NV2080_CTRL_CMD_FLCN_GET_ENGINE_ARCH          (0x20803118): 8 B  (engine@0, engineArch@4: 0..3).
//
// Stack-safe: 9240-byte GR_GET_GLOBAL_SM_ORDER payload lives in caller-owned
// NVGa107GlobalSmOrderWorkspace610 off the macOS kernel stack.
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_GR_CTX_FLCN610_HPP
#define NV_GA107_GR_CTX_FLCN610_HPP

#include "NVGspRmBootstrap610.hpp"

// Verified 610.57.04 GR & FLCN RM_CONTROL command IDs.
#define NV2080_CTRL_CMD_GR_GET_CTX_BUFFER_SIZE_610         0x20801218u
#define NV2080_CTRL_CMD_GR_GET_GLOBAL_SM_ORDER_610         0x2080121bu
#define NV2080_CTRL_CMD_GR_GET_RESIDENT_CHANNEL_610        0x2080121cu
#define NV2080_CTRL_CMD_FLCN_GET_DMEM_USAGE_610            0x20803101u
#define NV2080_CTRL_CMD_FLCN_GET_ENGINE_ARCH_610           0x20803118u

// Verified LP64 wire payload sizes & constants.
#define NV_GA107_GR_CTX_BUF_SIZE_PARAMS_BYTES              16u
#define NV_GA107_GR_GLOBAL_SM_ORDER_PARAMS_BYTES           9240u
#define NV_GA107_GR_GLOBAL_SM_MAX_COUNT                    512u
#define NV_GA107_GR_GLOBAL_SM_ENTRY_BYTES                  18u
#define NV_GA107_GR_RESIDENT_CH_PARAMS_BYTES               24u
#define NV_GA107_FLCN_DMEM_USAGE_PARAMS_BYTES              12u
#define NV_GA107_FLCN_ENGINE_ARCH_PARAMS_BYTES             8u

#define NV_GA107_GR_CAPTURED_SM_MAX                        64u
#define NV_GA107_FLCN_DMEM_PRESSURE_WARN_PCT               85u

#define NV_GA107_FLCN_ARCH_DEFAULT                         0u
#define NV_GA107_FLCN_ARCH_FALCON                          1u
#define NV_GA107_FLCN_ARCH_RISCV                           2u
#define NV_GA107_FLCN_ARCH_RISCV_EB                        3u

// Off-stack workspace for 9240-byte multi-element GR_GET_GLOBAL_SM_ORDER RPC!
struct NVGa107GlobalSmOrderWorkspace610 {
    unsigned char inBuf[NV_GA107_GR_GLOBAL_SM_ORDER_PARAMS_BYTES];
    unsigned char outBuf[NV_GA107_GR_GLOBAL_SM_ORDER_PARAMS_BYTES];
};

struct NVGa107SmLocation610 {
    NVU32 gpcId;
    NVU32 localTpcId;
    NVU32 localSmId;
    NVU32 globalTpcId;
    NVU32 virtualGpcId;
};

struct NVGa107GlobalSmMap610 {
    NVU32 numSm;
    NVU32 numTpc;
    NVU32 capturedCount;
    NVGa107SmLocation610 sms[NV_GA107_GR_CAPTURED_SM_MAX];
    bool valid;
};

struct NVGa107FlcnDmemUsage610 {
    NVU32 flcnId;
    NVU32 heapSizeBytes;
    NVU32 heapFreeBytes;
    NVU32 heapUsedBytes;
    NVU32 utilizationPct;
    bool highPressureWarning;
    bool valid;
};

static inline NVU32 nvGa107Get16Le(const unsigned char *p)
{
    return static_cast<NVU32>(p[0]) | (static_cast<NVU32>(p[1]) << 8);
}

// Query live GR global SM-to-GPC/TPC mapping via 9240-byte off-stack multi-element RPC (0x2080121b).
static inline NVGspRm610Status nvGa107GrQueryGlobalSmOrder610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107GlobalSmOrderWorkspace610 *smWs,
    NVGa107GlobalSmMap610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !smWs || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};
    *smWs = {};

    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_GR_GET_GLOBAL_SM_ORDER_610,
        NV_GSP_RM_RPC_FLAGS_NONE, smWs->inBuf, sizeof(smWs->inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    const auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, smWs->outBuf, sizeof(smWs->outBuf), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(smWs->outBuf)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    const NVU32 numSm = nvGa107Get16Le(smWs->outBuf + 9216u);
    const NVU32 numTpc = nvGa107Get16Le(smWs->outBuf + 9218u);
    if (!numSm || numSm > NV_GA107_GR_GLOBAL_SM_MAX_COUNT || !numTpc)
        return NV_GSP_RM610_ERR_WIRE_FORMAT;

    out->numSm = numSm;
    out->numTpc = numTpc;
    const NVU32 capN = (numSm < NV_GA107_GR_CAPTURED_SM_MAX) ? numSm : NV_GA107_GR_CAPTURED_SM_MAX;
    for (NVU32 i = 0u; i < capN; ++i) {
        const unsigned char *e = smWs->outBuf + i * NV_GA107_GR_GLOBAL_SM_ENTRY_BYTES;
        out->sms[i].gpcId        = nvGa107Get16Le(e + 0u);
        out->sms[i].localTpcId   = nvGa107Get16Le(e + 2u);
        out->sms[i].localSmId    = nvGa107Get16Le(e + 4u);
        out->sms[i].globalTpcId  = nvGa107Get16Le(e + 6u);
        out->sms[i].virtualGpcId = nvGa107Get16Le(e + 8u);
    }
    out->capturedCount = capN;
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Query total GR context save buffer bytes for a channel or TSG handle (0x20801218, 16 B).
static inline NVGspRm610Status nvGa107GrQueryCtxBufferSize610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, NVU32 hChannelOrTsg,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGspWprU64 *totalBufferSizeOut)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !hChannelOrTsg || !io || !timing || !budget || !shared || !ws || !totalBufferSizeOut)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *totalBufferSizeOut = 0ull;

    unsigned char inBuf[NV_GA107_GR_CTX_BUF_SIZE_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_GR_CTX_BUF_SIZE_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, hChannelOrTsg);
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_GR_GET_CTX_BUFFER_SIZE_610,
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

    const NVGspWprU64 sz = static_cast<NVGspWprU64>(nvGspRm610Get32(outBuf + 8u)) |
                           (static_cast<NVGspWprU64>(nvGspRm610Get32(outBuf + 12u)) << 32);
    if (!sz) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    *totalBufferSizeOut = sz;
    return NV_GSP_RM610_OK;
}

// Query live hardware-resident GR0 channel ID for hang forensics (0x2080121c, 24 B).
static inline NVGspRm610Status nvGa107GrQueryCurrentResidentChannel610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVU32 *residentChIdOut)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !residentChIdOut)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *residentChIdOut = 0xffffffffu;

    unsigned char inBuf[NV_GA107_GR_RESIDENT_CH_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_GR_RESIDENT_CH_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_GR_GET_RESIDENT_CHANNEL_610,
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
    *residentChIdOut = nvGspRm610Get32(outBuf + 0u);
    return NV_GSP_RM610_OK;
}

// Query Falcon/RISC-V microcontroller DMEM heap size & free bytes (0x20803101, 12 B).
static inline NVGspRm610Status nvGa107FlcnQueryDmemUsage610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, NVU32 flcnId,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107FlcnDmemUsage610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_FLCN_DMEM_USAGE_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_FLCN_DMEM_USAGE_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, flcnId);
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_FLCN_GET_DMEM_USAGE_610,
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

    const NVU32 sz = nvGspRm610Get32(outBuf + 4u);
    const NVU32 fr = nvGspRm610Get32(outBuf + 8u);
    if (!sz || fr > sz) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    out->flcnId = flcnId;
    out->heapSizeBytes = sz;
    out->heapFreeBytes = fr;
    out->heapUsedBytes = sz - fr;
    out->utilizationPct = static_cast<NVU32>((static_cast<NVGspWprU64>(out->heapUsedBytes) * 100ull) / sz);
    out->highPressureWarning = (out->utilizationPct >= NV_GA107_FLCN_DMEM_PRESSURE_WARN_PCT);
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Query Falcon vs RISC-V architecture of an engine microcontroller (0x20803118, 8 B).
static inline NVGspRm610Status nvGa107FlcnQueryEngineArch610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, NVU32 engineType2080,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVU32 *engineArchOut)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !engineArchOut)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *engineArchOut = 0xffffffffu;

    unsigned char inBuf[NV_GA107_FLCN_ENGINE_ARCH_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_FLCN_ENGINE_ARCH_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, engineType2080);
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_FLCN_GET_ENGINE_ARCH_610,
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

    const NVU32 arch = nvGspRm610Get32(outBuf + 4u);
    if (arch > NV_GA107_FLCN_ARCH_RISCV_EB) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    *engineArchOut = arch;
    return NV_GSP_RM610_OK;
}

#endif // NV_GA107_GR_CTX_FLCN610_HPP
