// SPDX-License-Identifier: MIT
// GA107 610.57.04 Laptop RTD3 / GC6 Runtime D3 Deep Sleep Entry & Exit, Live
// VBIOS Revision / Board SKU / POST Time / UEFI Support Inspection, and ECC /
// Repair Health Queries over RM_CONTROL (fn = 2).
//
// All command IDs, LP64 struct sizes, and field offsets verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/ctrl/ctrl2080/
//   {ctrl2080power.h, ctrl2080bios.h, ctrl2080ecc.h}
// using Clang `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - NV2080_CTRL_CMD_GC6_ENTRY                     (0x2080270d): 12 B (flavorId@0, stepMask@4, rtd3@8, railCut@9, skipPstate@10)
//   - NV2080_CTRL_CMD_GC6_EXIT                      (0x2080270e): 8 B  (flavorId@0, selfWake@4, rtd3@5, rtd3HotOut@6)
//   - NV2080_CTRL_CMD_BIOS_GET_INFO_V2              (0x20800810): 124 B (listSize@0, 15 * 8 B @ 4)
//   - NV2080_CTRL_CMD_BIOS_GET_SKU_INFO             (0x20800808): 48 B (BoardID@0, chipSKU[9]@4, chipSKUMod[5]@13, skuCfgVer@20, project[5]@24, projectSKU[5]@29, CDP[6]@34, projectSKUMod[2]@40, businessCycle@44)
//   - NV2080_CTRL_CMD_BIOS_GET_POST_TIME            (0x20800809): 8 B  (vbiosPostTime@0 ms)
//   - NV2080_CTRL_CMD_BIOS_GET_UEFI_SUPPORT         (0x2080080b): 8 B  (version@0, flags@4)
//   - NV2080_CTRL_CMD_ECC_GET_REPAIR_STATUS         (0x20803404): 2 B  (tpcRepair@0, chanRepair@1)
//   - NV2080_CTRL_CMD_ECC_GET_UNREPAIRABLE_MEMORY   (0x20803406): 1 B  (bUnrepairableMemory@0).
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_GC6_BIOS610_HPP
#define NV_GA107_GC6_BIOS610_HPP

#include "NVGspRmBootstrap610.hpp"

// Verified 610.57.04 POWER / BIOS / ECC RM_CONTROL command IDs.
#define NV2080_CTRL_CMD_GC6_ENTRY_610                      0x2080270du
#define NV2080_CTRL_CMD_GC6_EXIT_610                       0x2080270eu
#define NV2080_CTRL_CMD_BIOS_GET_SKU_INFO_610              0x20800808u
#define NV2080_CTRL_CMD_BIOS_GET_POST_TIME_610             0x20800809u
#define NV2080_CTRL_CMD_BIOS_GET_UEFI_SUPPORT_610          0x2080080bu
#define NV2080_CTRL_CMD_BIOS_GET_INFO_V2_610               0x20800810u
#define NV2080_CTRL_CMD_ECC_GET_REPAIR_STATUS_610          0x20803404u
#define NV2080_CTRL_CMD_ECC_GET_UNREPAIRABLE_MEM_610       0x20803406u

// Verified LP64 wire payload sizes.
#define NV_GA107_GC6_ENTRY_PARAMS_BYTES                    12u
#define NV_GA107_GC6_EXIT_PARAMS_BYTES                     8u
#define NV_GA107_BIOS_INFO_V2_PARAMS_BYTES                 124u
#define NV_GA107_BIOS_SKU_INFO_PARAMS_BYTES                48u
#define NV_GA107_BIOS_POST_TIME_PARAMS_BYTES               8u
#define NV_GA107_BIOS_UEFI_SUPPORT_PARAMS_BYTES            8u
#define NV_GA107_ECC_REPAIR_STATUS_PARAMS_BYTES            2u
#define NV_GA107_ECC_UNREPAIRABLE_MEM_PARAMS_BYTES         1u

// Verified GC6 flavor & step mask constants.
#define NV_GA107_GC6_FLAVOR_MSHYBRID                       0u
#define NV_GA107_GC6_FLAVOR_OPTIMUS                        1u
#define NV_GA107_GC6_STEP_SR_ENTRY_BIT                     (1u << 0)
#define NV_GA107_GC6_STEP_GPU_OFF_BIT                      (1u << 1)
#define NV_GA107_GC6_STEP_ALL_MASK                         (NV_GA107_GC6_STEP_SR_ENTRY_BIT | NV_GA107_GC6_STEP_GPU_OFF_BIT)

struct NVGa107Gc6State610 {
    bool inGc6;
    NVU32 activeFlavorId;
    bool rtd3CoreRailPowerCut;
    bool lastExitWasRtd3Hot;
    NVU32 entryCount;
    NVU32 exitCount;
};

struct NVGa107BiosSummary610 {
    NVU32 vbiosRevision;
    NVU32 vbiosOemRevision;
    NVU32 boardId;
    NVU32 skuConfigVersion;
    NVU32 businessCycle;
    char chipSku[9];
    char project[5];
    char projectSku[5];
    NVGspWprU64 postTimeMs;
    NVU32 uefiVersion;
    bool uefiPresent;
    bool uefiRunning;
    bool efiInit;
    bool valid;
};

struct NVGa107EccHealth610 {
    bool tpcRepairPending;
    bool channelRepairPending;
    bool unrepairableMemory;
    bool memoryHealthy;
    bool valid;
};

static inline void nvGa107CopyAsciiFixed(const unsigned char *src, char *dst, NVU32 dstCap)
{
    NVU32 i = 0u;
    for (; i + 1u < dstCap; ++i) {
        const unsigned char c = src[i];
        if (c == 0u) break;
        dst[i] = (c >= 0x20u && c <= 0x7eu) ? static_cast<char>(c) : '?';
    }
    dst[i] = '\0';
}

// Enter laptop RTD3 / GC6 deep sleep (0x2080270d): refuses if active clients > 0,
// any client is quarantined, or GPU is already in GC6!
static inline NVGspRm610Status nvGa107Gc6Enter610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    NVGa107Gc6State610 *gc6,
    NVU32 activeClientCount, bool anyClientQuarantined,
    NVU32 flavorId, NVU32 stepMask, bool isRtd3, bool cutCoreRail,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated || !gc6 ||
        flavorId > NV_GA107_GC6_FLAVOR_OPTIMUS ||
        !stepMask || (stepMask & ~NV_GA107_GC6_STEP_ALL_MASK) != 0u ||
        !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (gc6->inGc6 || activeClientCount > 0u || anyClientQuarantined)
        return NV_GSP_RM610_ERR_GPU_UNHEALTHY;

    unsigned char inBuf[NV_GA107_GC6_ENTRY_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_GC6_ENTRY_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, flavorId);
    nvGspRm610Put32(inBuf + 4u, stepMask);
    inBuf[8u] = isRtd3 ? 1u : 0u;
    inBuf[9u] = (isRtd3 && cutCoreRail) ? 1u : 0u;
    inBuf[10u] = 0u;

    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_GC6_ENTRY_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    const auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;

    gc6->inGc6 = true;
    gc6->activeFlavorId = flavorId;
    gc6->rtd3CoreRailPowerCut = (isRtd3 && cutCoreRail);
    ++gc6->entryCount;
    return NV_GSP_RM610_OK;
}

// Exit laptop RTD3 / GC6 deep sleep (0x2080270e): refuses if GPU is not in GC6!
static inline NVGspRm610Status nvGa107Gc6Exit610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    NVGa107Gc6State610 *gc6, bool isGpuSelfWake, bool isRtd3,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated || !gc6 ||
        !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!gc6->inGc6) return NV_GSP_RM610_ERR_GPU_UNHEALTHY;

    unsigned char inBuf[NV_GA107_GC6_EXIT_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_GC6_EXIT_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, gc6->activeFlavorId);
    inBuf[4u] = isGpuSelfWake ? 1u : 0u;
    inBuf[5u] = isRtd3 ? 1u : 0u;

    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_GC6_EXIT_610,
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

    gc6->inGc6 = false;
    gc6->lastExitWasRtd3Hot = (outBuf[6u] != 0u);
    ++gc6->exitCount;
    return NV_GSP_RM610_OK;
}

// Query complete VBIOS revision, SKU, POST time & UEFI support summary (4 RM_CONTROLs).
static inline NVGspRm610Status nvGa107QueryBiosSummary610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107BiosSummary610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};

    // 1. BIOS_GET_INFO_V2 (0x20800810, 124 B): REVISION(0) & OEM_REVISION(1).
    unsigned char infoIn[NV_GA107_BIOS_INFO_V2_PARAMS_BYTES] = {};
    unsigned char infoOut[NV_GA107_BIOS_INFO_V2_PARAMS_BYTES] = {};
    nvGspRm610Put32(infoIn + 0u, 2u);
    nvGspRm610Put32(infoIn + 4u, 0u);  // INDEX_REVISION
    nvGspRm610Put32(infoIn + 12u, 1u); // INDEX_OEM_REVISION
    const NVGspRmControl610Request r1 = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_BIOS_GET_INFO_V2_610,
        NV_GSP_RM_RPC_FLAGS_NONE, infoIn, sizeof(infoIn)
    };
    auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &r1, infoOut, sizeof(infoOut), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(infoOut)) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    out->vbiosRevision = nvGspRm610Get32(infoOut + 8u);
    out->vbiosOemRevision = nvGspRm610Get32(infoOut + 16u);
    if (!out->vbiosRevision) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    // 2. BIOS_GET_SKU_INFO (0x20800808, 48 B).
    unsigned char skuIn[NV_GA107_BIOS_SKU_INFO_PARAMS_BYTES] = {};
    unsigned char skuOut[NV_GA107_BIOS_SKU_INFO_PARAMS_BYTES] = {};
    const NVGspRmControl610Request r2 = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_BIOS_GET_SKU_INFO_610,
        NV_GSP_RM_RPC_FLAGS_NONE, skuIn, sizeof(skuIn)
    };
    st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &r2, skuOut, sizeof(skuOut), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(skuOut)) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    out->boardId = nvGspRm610Get32(skuOut + 0u);
    nvGa107CopyAsciiFixed(skuOut + 4u, out->chipSku, sizeof(out->chipSku));
    out->skuConfigVersion = nvGspRm610Get32(skuOut + 20u);
    nvGa107CopyAsciiFixed(skuOut + 24u, out->project, sizeof(out->project));
    nvGa107CopyAsciiFixed(skuOut + 29u, out->projectSku, sizeof(out->projectSku));
    out->businessCycle = nvGspRm610Get32(skuOut + 44u);

    // 3. BIOS_GET_POST_TIME (0x20800809, 8 B).
    unsigned char ptIn[NV_GA107_BIOS_POST_TIME_PARAMS_BYTES] = {};
    unsigned char ptOut[NV_GA107_BIOS_POST_TIME_PARAMS_BYTES] = {};
    const NVGspRmControl610Request r3 = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_BIOS_GET_POST_TIME_610,
        NV_GSP_RM_RPC_FLAGS_NONE, ptIn, sizeof(ptIn)
    };
    st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &r3, ptOut, sizeof(ptOut), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(ptOut)) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    out->postTimeMs = static_cast<NVGspWprU64>(nvGspRm610Get32(ptOut + 0u)) |
                      (static_cast<NVGspWprU64>(nvGspRm610Get32(ptOut + 4u)) << 32);

    // 4. BIOS_GET_UEFI_SUPPORT (0x2080080b, 8 B).
    unsigned char uefiIn[NV_GA107_BIOS_UEFI_SUPPORT_PARAMS_BYTES] = {};
    unsigned char uefiOut[NV_GA107_BIOS_UEFI_SUPPORT_PARAMS_BYTES] = {};
    const NVGspRmControl610Request r4 = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_BIOS_GET_UEFI_SUPPORT_610,
        NV_GSP_RM_RPC_FLAGS_NONE, uefiIn, sizeof(uefiIn)
    };
    st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &r4, uefiOut, sizeof(uefiOut), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(uefiOut)) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    out->uefiVersion = nvGspRm610Get32(uefiOut + 0u);
    const NVU32 fl = nvGspRm610Get32(uefiOut + 4u);
    out->uefiPresent = ((fl & 0x3u) == 1u);
    out->uefiRunning = ((fl & (1u << 2)) != 0u);
    out->efiInit     = ((fl & (1u << 3)) != 0u);
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Query live ECC / TPC / Channel repair & unrepairable-memory health (0x20803404 + 0x20803406).
static inline NVGspRm610Status nvGa107QueryEccHealth610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107EccHealth610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};

    unsigned char repIn[NV_GA107_ECC_REPAIR_STATUS_PARAMS_BYTES] = {};
    unsigned char repOut[NV_GA107_ECC_REPAIR_STATUS_PARAMS_BYTES] = {};
    const NVGspRmControl610Request r1 = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_ECC_GET_REPAIR_STATUS_610,
        NV_GSP_RM_RPC_FLAGS_NONE, repIn, sizeof(repIn)
    };
    auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &r1, repOut, sizeof(repOut), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(repOut)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    unsigned char unrIn[NV_GA107_ECC_UNREPAIRABLE_MEM_PARAMS_BYTES] = {};
    unsigned char unrOut[NV_GA107_ECC_UNREPAIRABLE_MEM_PARAMS_BYTES] = {};
    const NVGspRmControl610Request r2 = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_ECC_GET_UNREPAIRABLE_MEM_610,
        NV_GSP_RM_RPC_FLAGS_NONE, unrIn, sizeof(unrIn)
    };
    st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &r2, unrOut, sizeof(unrOut), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(unrOut)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    out->tpcRepairPending = (repOut[0u] != 0u);
    out->channelRepairPending = (repOut[1u] != 0u);
    out->unrepairableMemory = (unrOut[0u] != 0u);
    out->memoryHealthy = !out->tpcRepairPending && !out->channelRepairPending && !out->unrepairableMemory;
    out->valid = true;
    return NV_GSP_RM610_OK;
}

#endif // NV_GA107_GC6_BIOS610_HPP
