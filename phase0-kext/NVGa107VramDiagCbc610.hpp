// SPDX-License-Identifier: MIT
// GA107 610.57.04 GDDR6 VRAM Physical Diagnostics & Compression/Carveout Controls
// (`ctrl2080fb.h`) over RM_CONTROL (fn = 2):
//   - NV2080_CTRL_CMD_FB_GET_CALIBRATION_LOCK_FAILED (0x2080130c, 24 B): GDDR6 PHY lock failures
//   - NV2080_CTRL_CMD_FB_IS_KIND                     (0x20801313, 12 B): PTE kind capability probe
//   - NV2080_CTRL_CMD_FB_GET_CBC_BASE_ADDR           (0x20801343, 32 B): Compression Backing Store PA
//   - NV2080_CTRL_CMD_FB_GET_ROW_REMAPPER_HISTOGRAM  (0x20801347, 20 B): GDDR6 bank remap health
//   - NV2080_CTRL_CMD_FB_GET_CARVEOUT_REGION_INFO    (0x20801360, 200 B): Display/UEFI VRAM carveouts.
//
// All command IDs, LP64 struct sizes, and field offsets verified directly
// against reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/ctrl/ctrl2080/ctrl2080fb.h
// using Clang `-target x86_64-pc-linux-gnu` `_Static_assert`.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_VRAM_DIAG_CBC610_HPP
#define NV_GA107_VRAM_DIAG_CBC610_HPP

#include "NVGspRmBootstrap610.hpp"

// Verified 610.57.04 NV2080 FB RM_CONTROL command IDs.
#define NV2080_CTRL_CMD_FB_GET_CAL_LOCK_FAILED_610         0x2080130cu
#define NV2080_CTRL_CMD_FB_IS_KIND_610                     0x20801313u
#define NV2080_CTRL_CMD_FB_GET_CBC_BASE_ADDR_610           0x20801343u
#define NV2080_CTRL_CMD_FB_GET_ROW_REMAP_HISTOGRAM_610     0x20801347u
#define NV2080_CTRL_CMD_FB_GET_CARVEOUT_REGION_INFO_610    0x20801360u

// Verified LP64 wire payload sizes & limits.
#define NV_GA107_FB_CAL_LOCK_PARAMS_BYTES                  24u
#define NV_GA107_FB_IS_KIND_PARAMS_BYTES                   12u
#define NV_GA107_FB_CBC_BASE_PARAMS_BYTES                  32u
#define NV_GA107_FB_ROW_HISTOGRAM_PARAMS_BYTES             20u
#define NV_GA107_FB_CARVEOUT_ENTRY_BYTES                   24u
#define NV_GA107_FB_CARVEOUT_MAX_ENTRIES                   8u
#define NV_GA107_FB_CARVEOUT_PARAMS_BYTES                  200u

// Verified ctrl2080fb.h IS_KIND operations (0..8).
#define NV_GA107_IS_KIND_OP_SUPPORTED                      0u
#define NV_GA107_IS_KIND_OP_COMPRESSIBLE                   1u
#define NV_GA107_IS_KIND_OP_COMPRESSIBLE_1                 2u
#define NV_GA107_IS_KIND_OP_COMPRESSIBLE_2                 3u
#define NV_GA107_IS_KIND_OP_COMPRESSIBLE_4                 4u
#define NV_GA107_IS_KIND_OP_ZBC                            5u
#define NV_GA107_IS_KIND_OP_ZBC_ALLOWS_1                   6u
#define NV_GA107_IS_KIND_OP_ZBC_ALLOWS_2                   7u
#define NV_GA107_IS_KIND_OP_ZBC_ALLOWS_4                   8u

// Verified carveout types (0..2).
#define NV_GA107_CARVEOUT_DISPLAY_FRM                      0u
#define NV_GA107_CARVEOUT_DISPLAY_FRM_RESERVED             1u
#define NV_GA107_CARVEOUT_UEFI                             2u

struct NVGa107FbCalibrationErrors610 {
    NVU32 driveStrengthRiseCount;
    NVU32 driveStrengthFallCount;
    NVU32 driveStrengthTermCount;
    NVU32 slewStrengthRiseCount;
    NVU32 slewStrengthFallCount;
    NVU32 totalFailures;
    bool healthy;
    bool valid;
};

struct NVGa107FbCbcBackingInfo610 {
    NVU32 cbcBaseAddress;
    NVU32 compCacheLineSize;
    NVGspWprU64 backingStoreStartPA;
    NVGspWprU64 backingStoreAllocPA;
    NVU32 backingStoreChunkOverfetch;
    bool valid;
};

struct NVGa107FbRowRemapHistogram610 {
    NVU32 banksNoRemapped;
    NVU32 banksSingleRemapped;
    NVU32 banksMixedRemaining;
    NVU32 banksSingleRemaining;
    NVU32 banksMaxRemapped;
    bool anyBankExhausted;
    bool valid;
};

struct NVGa107FbCarveoutEntry610 {
    NVGspWprU64 base;
    NVGspWprU64 size;
    NVU32 carveoutType;
};

struct NVGa107FbCarveoutMap610 {
    NVU32 numCarveouts;
    NVGa107FbCarveoutEntry610 entries[NV_GA107_FB_CARVEOUT_MAX_ENTRIES];
    NVGspWprU64 totalCarveoutBytes;
    bool valid;
};

static inline NVGspWprU64 nvGa107VdGet64(const unsigned char *p)
{
    return static_cast<NVGspWprU64>(nvGspRm610Get32(p + 0u)) |
           (static_cast<NVGspWprU64>(nvGspRm610Get32(p + 4u)) << 32);
}

// Query GDDR6 PHY calibration lock failures (0x2080130c, 24 B; resetCounts=true clears counters).
static inline NVGspRm610Status nvGa107FbQueryCalibrationLockFailures610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, bool resetCounts,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107FbCalibrationErrors610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_FB_CAL_LOCK_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_FB_CAL_LOCK_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, resetCounts ? 1u : 0u);
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_FB_GET_CAL_LOCK_FAILED_610,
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

    out->driveStrengthRiseCount = nvGspRm610Get32(outBuf + 4u);
    out->driveStrengthFallCount = nvGspRm610Get32(outBuf + 8u);
    out->driveStrengthTermCount = nvGspRm610Get32(outBuf + 12u);
    out->slewStrengthRiseCount  = nvGspRm610Get32(outBuf + 16u);
    out->slewStrengthFallCount  = nvGspRm610Get32(outBuf + 20u);
    out->totalFailures = out->driveStrengthRiseCount + out->driveStrengthFallCount +
                         out->driveStrengthTermCount + out->slewStrengthRiseCount +
                         out->slewStrengthFallCount;
    out->healthy = (out->totalFailures == 0u);
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Probe GA107 MMU PTE kind support / compressibility / ZBC eligibility (0x20801313, 12 B).
static inline NVGspRm610Status nvGa107FbIsKind610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    NVU32 operation, NVU32 kind,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    bool *resultOut)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        operation > NV_GA107_IS_KIND_OP_ZBC_ALLOWS_4 || kind > 0xffu ||
        !io || !timing || !budget || !shared || !ws || !resultOut)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *resultOut = false;

    unsigned char inBuf[NV_GA107_FB_IS_KIND_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_FB_IS_KIND_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, operation);
    nvGspRm610Put32(inBuf + 4u, kind);
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_FB_IS_KIND_610,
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
    *resultOut = (outBuf[8u] != 0u);
    return NV_GSP_RM610_OK;
}

// Query GDDR6 Compression Bit Backing Store (CBC) base PA & cacheline size (0x20801343, 32 B).
static inline NVGspRm610Status nvGa107FbQueryCbcBaseAddr610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107FbCbcBackingInfo610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_FB_CBC_BASE_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_FB_CBC_BASE_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_FB_GET_CBC_BASE_ADDR_610,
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

    out->cbcBaseAddress             = nvGspRm610Get32(outBuf + 0u);
    out->compCacheLineSize          = nvGspRm610Get32(outBuf + 4u);
    out->backingStoreStartPA        = nvGa107VdGet64(outBuf + 8u);
    out->backingStoreAllocPA        = nvGa107VdGet64(outBuf + 16u);
    out->backingStoreChunkOverfetch = nvGspRm610Get32(outBuf + 24u);
    if (!out->compCacheLineSize || (out->compCacheLineSize & (out->compCacheLineSize - 1u)) != 0u)
        return NV_GSP_RM610_ERR_WIRE_FORMAT;
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Query GDDR6 bank row-remapper degradation histogram (0x20801347, 20 B).
static inline NVGspRm610Status nvGa107FbQueryRowRemapperHistogram610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107FbRowRemapHistogram610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_FB_ROW_HISTOGRAM_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_FB_ROW_HISTOGRAM_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_FB_GET_ROW_REMAP_HISTOGRAM_610,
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

    out->banksNoRemapped      = nvGspRm610Get32(outBuf + 0u);
    out->banksSingleRemapped  = nvGspRm610Get32(outBuf + 4u);
    out->banksMixedRemaining  = nvGspRm610Get32(outBuf + 8u);
    out->banksSingleRemaining = nvGspRm610Get32(outBuf + 12u);
    out->banksMaxRemapped     = nvGspRm610Get32(outBuf + 16u);
    out->anyBankExhausted     = (out->banksMaxRemapped > 0u);
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Query UEFI / Display FRM VRAM carveout regions (0x20801360, 200 B).
static inline NVGspRm610Status nvGa107FbQueryCarveoutRegions610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107FbCarveoutMap610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_FB_CARVEOUT_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_FB_CARVEOUT_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_FB_GET_CARVEOUT_REGION_INFO_610,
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

    const NVU32 n = nvGspRm610Get32(outBuf + 0u);
    if (n > NV_GA107_FB_CARVEOUT_MAX_ENTRIES) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    out->numCarveouts = n;
    for (NVU32 i = 0u; i < n; ++i) {
        const unsigned char *e = outBuf + 8u + i * NV_GA107_FB_CARVEOUT_ENTRY_BYTES;
        out->entries[i].base         = nvGa107VdGet64(e + 0u);
        out->entries[i].size         = nvGa107VdGet64(e + 8u);
        out->entries[i].carveoutType = nvGspRm610Get32(e + 16u);
        if (out->entries[i].carveoutType > NV_GA107_CARVEOUT_UEFI)
            return NV_GSP_RM610_ERR_WIRE_FORMAT;
        out->totalCarveoutBytes += out->entries[i].size;
    }
    out->valid = true;
    return NV_GSP_RM610_OK;
}

#endif // NV_GA107_VRAM_DIAG_CBC610_HPP
