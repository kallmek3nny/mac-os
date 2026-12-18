// SPDX-License-Identifier: MIT
// GA107 610.57.04 Live Silicon Check, Active Engine List (`GET_ENGINES_V2`),
// Harvested GPC / TPC / ZCULL Floorplan Masks, and OEM InfoROM Board Identity
// (`ctrl2080gpu.h`, `cl2080_notification.h`) over RM_CONTROL (fn = 2).
//
// All command IDs, engine constants, LP64 struct sizes, and field offsets
// verified directly against reference/open-gpu-kernel-modules using Clang
// `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - NV2080_CTRL_CMD_GPU_GET_SIMULATION_INFO (0x20800119): 4 B (0 = live silicon)
//   - NV2080_CTRL_CMD_GPU_GET_ENGINES_V2      (0x20800170): 340 B (count@0, list[84]@4)
//       GRAPHICS=1, COPY0..3=9..12, NVDEC0=0x13, NVENC0=0x1b, SW=0x22, SEC2=0x26
//   - NV2080_CTRL_CMD_GPU_GET_FERMI_GPC_INFO  (0x20800137): 4 B (gpcMask@0)
//   - NV2080_CTRL_CMD_GPU_GET_FERMI_TPC_INFO  (0x20800138): 8 B (gpcId@0, tpcMask@4)
//   - NV2080_CTRL_CMD_GPU_GET_FERMI_ZCULL_INFO(0x20800139): 8 B (gpcId@0, zcullMask@4)
//   - NV2080_CTRL_CMD_GPU_GET_OEM_BOARD_INFO  (0x2080013f): 136 B
//       buildDate@0, marketingName[24]@4, serialNumber[16]@28, memMfg@44,
//       memPart[20]@45, memDate[6]@65, productPart[20]@71, boardRev[3]@91,
//       boardType@94, board699[20]@95, board965[20]@115.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_ENGINE_TOPOLOGY_BOARD610_HPP
#define NV_GA107_ENGINE_TOPOLOGY_BOARD610_HPP

#include "NVGspRmBootstrap610.hpp"

// Verified 610.57.04 NV2080 GPU RM_CONTROL command IDs.
#define NV2080_CTRL_CMD_GPU_GET_SIMULATION_INFO_610        0x20800119u
#define NV2080_CTRL_CMD_GPU_GET_FERMI_GPC_INFO_610         0x20800137u
#define NV2080_CTRL_CMD_GPU_GET_FERMI_TPC_INFO_610         0x20800138u
#define NV2080_CTRL_CMD_GPU_GET_FERMI_ZCULL_INFO_610       0x20800139u
#define NV2080_CTRL_CMD_GPU_GET_OEM_BOARD_INFO_610         0x2080013fu
#define NV2080_CTRL_CMD_GPU_GET_ENGINES_V2_610             0x20800170u

// Verified LP64 wire payload sizes & engine IDs.
#define NV_GA107_GPU_MAX_ENGINES                           0x54u // 84
#define NV_GA107_GPU_ENGINES_V2_PARAMS_BYTES               340u
#define NV_GA107_GPU_OEM_BOARD_PARAMS_BYTES                136u
#define NV_GA107_GPU_MAX_GPCS                              16u

#define NV_GA107_SIM_TYPE_NONE                             0u

#define NV_GA107_ENG_GRAPHICS                              0x01u
#define NV_GA107_ENG_COPY0                                 0x09u
#define NV_GA107_ENG_COPY1                                 0x0au
#define NV_GA107_ENG_COPY2                                 0x0bu
#define NV_GA107_ENG_COPY3                                 0x0cu
#define NV_GA107_ENG_NVDEC0                                0x13u
#define NV_GA107_ENG_NVENC0                                0x1bu
#define NV_GA107_ENG_SW                                    0x22u
#define NV_GA107_ENG_SEC2                                  0x26u

struct NVGa107EngineInventory610 {
    NVU32 engineCount;
    NVU32 engines[NV_GA107_GPU_MAX_ENGINES];
    bool hasGraphics;
    NVU32 copyEngineCount;
    bool hasNvdec0;
    bool hasNvenc0;
    bool hasSec2;
    bool hasSw;
    bool valid;
};

struct NVGa107GpcFloorplan610 {
    NVU32 gpcMask;
    NVU32 tpcMaskPerGpc[NV_GA107_GPU_MAX_GPCS];
    NVU32 zcullMaskPerGpc[NV_GA107_GPU_MAX_GPCS];
    NVU32 totalGpcCount;
    NVU32 totalTpcCount;
    NVU32 totalZcullCount;
    bool valid;
};

struct NVGa107OemBoardInfo610 {
    NVU32 buildDateBcd;
    char marketingName[25];
    char serialNumber[17];
    char memoryManufacturer;
    char productPartNumber[21];
    char boardRevision[4];
    char boardType;
    char board699PartNumber[21];
    bool valid;
};

static inline NVU32 nvGa107TopoPopcount32(NVU32 v)
{
    NVU32 c = 0u;
    while (v != 0u) { c += (v & 1u); v >>= 1; }
    return c;
}

static inline void nvGa107CopySanitizedField(const unsigned char *src, NVU32 srcLen, char *dst)
{
    NVU32 i = 0u;
    for (; i < srcLen; ++i) {
        const unsigned char c = src[i];
        if (c == 0u) break;
        dst[i] = (c >= 0x20u && c <= 0x7eu) ? static_cast<char>(c) : '?';
    }
    dst[i] = '\0';
}

// Query live silicon vs simulation environment (0x20800119, 4 B).
static inline NVGspRm610Status nvGa107GpuQuerySimulationInfo610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVU32 *simTypeOut, bool *isLiveSiliconOut)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !simTypeOut || !isLiveSiliconOut)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *simTypeOut = 0xffffffffu;
    *isLiveSiliconOut = false;

    unsigned char inBuf[4] = {};
    unsigned char outBuf[4] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_GPU_GET_SIMULATION_INFO_610,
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
    *simTypeOut = nvGspRm610Get32(outBuf);
    *isLiveSiliconOut = (*simTypeOut == NV_GA107_SIM_TYPE_NONE);
    return NV_GSP_RM610_OK;
}

// Enumerate all active hardware engines on GA107 via GET_ENGINES_V2 (0x20800170, 340 B).
static inline NVGspRm610Status nvGa107GpuQueryEnginesV2610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107EngineInventory610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_GPU_ENGINES_V2_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_GPU_ENGINES_V2_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_GPU_GET_ENGINES_V2_610,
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

    const NVU32 cnt = nvGspRm610Get32(outBuf + 0u);
    if (!cnt || cnt > NV_GA107_GPU_MAX_ENGINES) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    out->engineCount = cnt;
    for (NVU32 i = 0u; i < cnt; ++i) {
        const NVU32 e = nvGspRm610Get32(outBuf + 4u + i * 4u);
        out->engines[i] = e;
        if (e == NV_GA107_ENG_GRAPHICS) out->hasGraphics = true;
        else if (e >= NV_GA107_ENG_COPY0 && e <= NV_GA107_ENG_COPY3) ++out->copyEngineCount;
        else if (e == NV_GA107_ENG_NVDEC0) out->hasNvdec0 = true;
        else if (e == NV_GA107_ENG_NVENC0) out->hasNvenc0 = true;
        else if (e == NV_GA107_ENG_SEC2) out->hasSec2 = true;
        else if (e == NV_GA107_ENG_SW) out->hasSw = true;
    }
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Discover harvested GPC / per-GPC TPC / per-GPC ZCULL masks (0x20800137 / 0x20800138 / 0x20800139).
static inline NVGspRm610Status nvGa107GpuQueryGpcTpcZcullFloorplan610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107GpcFloorplan610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char gpcIn[4] = {}; unsigned char gpcOut[4] = {};
    const NVGspRmControl610Request gpcReq = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_GPU_GET_FERMI_GPC_INFO_610,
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

    out->gpcMask = nvGspRm610Get32(gpcOut);
    if (out->gpcMask == 0u) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    for (NVU32 g = 0u; g < NV_GA107_GPU_MAX_GPCS; ++g) {
        if ((out->gpcMask & (1u << g)) == 0u) continue;
        ++out->totalGpcCount;

        unsigned char in8[8] = {}; unsigned char out8[8] = {};
        nvGspRm610Put32(in8 + 0u, g);
        const NVGspRmControl610Request tpcReq = {
            core->hClient, core->hSubdevice, NV2080_CTRL_CMD_GPU_GET_FERMI_TPC_INFO_610,
            NV_GSP_RM_RPC_FLAGS_NONE, in8, sizeof(in8)
        };
        st = nvGspRmControl610(
            session, io, timing, budget, shared, sharedCapacity,
            ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
            ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
            &tpcReq, out8, sizeof(out8), &hdr, &rpc);
        if (st != NV_GSP_RM610_OK) return st;
        if (hdr.paramsSize < sizeof(out8)) return NV_GSP_RM610_ERR_WIRE_FORMAT;
        out->tpcMaskPerGpc[g] = nvGspRm610Get32(out8 + 4u);
        out->totalTpcCount += nvGa107TopoPopcount32(out->tpcMaskPerGpc[g]);

        unsigned char zIn[8] = {}; unsigned char zOut[8] = {};
        nvGspRm610Put32(zIn + 0u, g);
        const NVGspRmControl610Request zcReq = {
            core->hClient, core->hSubdevice, NV2080_CTRL_CMD_GPU_GET_FERMI_ZCULL_INFO_610,
            NV_GSP_RM_RPC_FLAGS_NONE, zIn, sizeof(zIn)
        };
        st = nvGspRmControl610(
            session, io, timing, budget, shared, sharedCapacity,
            ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
            ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
            &zcReq, zOut, sizeof(zOut), &hdr, &rpc);
        if (st != NV_GSP_RM610_OK) return st;
        if (hdr.paramsSize < sizeof(zOut)) return NV_GSP_RM610_ERR_WIRE_FORMAT;
        out->zcullMaskPerGpc[g] = nvGspRm610Get32(zOut + 4u);
        out->totalZcullCount += nvGa107TopoPopcount32(out->zcullMaskPerGpc[g]);
    }

    if (out->totalGpcCount == 0u || out->totalTpcCount == 0u)
        return NV_GSP_RM610_ERR_WIRE_FORMAT;
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Query InfoROM OEM Board Identity (0x2080013f, 136 B).
static inline NVGspRm610Status nvGa107GpuQueryOemBoardInfo610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107OemBoardInfo610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_GPU_OEM_BOARD_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_GPU_OEM_BOARD_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_GPU_GET_OEM_BOARD_INFO_610,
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

    out->buildDateBcd = nvGspRm610Get32(outBuf + 0u);
    nvGa107CopySanitizedField(outBuf + 4u, 24u, out->marketingName);
    nvGa107CopySanitizedField(outBuf + 28u, 16u, out->serialNumber);
    out->memoryManufacturer = (outBuf[44u] >= 0x20u && outBuf[44u] <= 0x7eu) ? static_cast<char>(outBuf[44u]) : '?';
    nvGa107CopySanitizedField(outBuf + 71u, 20u, out->productPartNumber);
    nvGa107CopySanitizedField(outBuf + 91u, 3u, out->boardRevision);
    out->boardType = (outBuf[94u] >= 0x20u && outBuf[94u] <= 0x7eu) ? static_cast<char>(outBuf[94u]) : '?';
    nvGa107CopySanitizedField(outBuf + 95u, 20u, out->board699PartNumber);
    out->valid = true;
    return NV_GSP_RM610_OK;
}

#endif // NV_GA107_ENGINE_TOPOLOGY_BOARD610_HPP
