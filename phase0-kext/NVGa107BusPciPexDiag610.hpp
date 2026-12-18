// SPDX-License-Identifier: MIT
// GA107 610.57.04 PCIe Device/BAR Map Cross-Check & Physical Lane/AER Error
// Telemetry (`ctrl2080bus.h`) over RM_CONTROL (fn = 2):
//   - NV2080_CTRL_CMD_BUS_GET_PCI_INFO          (0x20801801, 16 B): Vendor/Device/SubSys/Rev
//   - NV2080_CTRL_CMD_BUS_GET_PCI_BAR_INFO      (0x20801803, 200 B): BAR0..BAR7 size & offset
//   - NV2080_CTRL_CMD_BUS_GET_PEX_COUNTERS      (0x20801813, 76 B): Replay/LCRC/BadTLP/AER counts
//   - NV2080_CTRL_CMD_BUS_CLEAR_PEX_COUNTERS    (0x20801814, 4 B): Reset PEX error counters
//   - NV2080_CTRL_CMD_BUS_FREEZE_PEX_COUNTERS   (0x20801815, 8 B): Freeze/unfreeze PEX counters
//   - NV2080_CTRL_CMD_BUS_GET_PEX_LANE_COUNTERS (0x20801816, 18 B): Per-lane (0..15) error counts.
//
// All command IDs, LP64 struct sizes, and field offsets verified directly
// against reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/ctrl/ctrl2080/ctrl2080bus.h
// using Clang `-target x86_64-pc-linux-gnu` `_Static_assert`.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_BUS_PCI_PEX_DIAG610_HPP
#define NV_GA107_BUS_PCI_PEX_DIAG610_HPP

#include "NVGspRmBootstrap610.hpp"

// Verified 610.57.04 NV2080 BUS RM_CONTROL command IDs.
#define NV2080_CTRL_CMD_BUS_GET_PCI_INFO_610               0x20801801u
#define NV2080_CTRL_CMD_BUS_GET_PCI_BAR_INFO_610           0x20801803u
#define NV2080_CTRL_CMD_BUS_GET_PEX_COUNTERS_610           0x20801813u
#define NV2080_CTRL_CMD_BUS_CLEAR_PEX_COUNTERS_610         0x20801814u
#define NV2080_CTRL_CMD_BUS_FREEZE_PEX_COUNTERS_610        0x20801815u
#define NV2080_CTRL_CMD_BUS_GET_PEX_LANE_COUNTERS_610      0x20801816u

// Verified LP64 wire payload sizes & limits.
#define NV_GA107_BUS_PCI_INFO_PARAMS_BYTES                 16u
#define NV_GA107_BUS_PCI_BAR_MAX                           8u
#define NV_GA107_BUS_PCI_BAR_ENTRY_BYTES                   24u
#define NV_GA107_BUS_PCI_BAR_INFO_PARAMS_BYTES             200u
#define NV_GA107_BUS_PEX_MAX_COUNTERS                      31u
#define NV_GA107_BUS_PEX_COUNTERS_PARAMS_BYTES             76u
#define NV_GA107_BUS_CLEAR_PEX_PARAMS_BYTES                4u
#define NV_GA107_BUS_FREEZE_PEX_PARAMS_BYTES               8u
#define NV_GA107_BUS_PEX_MAX_LANES                         16u
#define NV_GA107_BUS_PEX_LANE_PARAMS_BYTES                 18u

// Verified ctrl2080bus.h PEX counter mask bits (bits 0..30).
#define NV_GA107_PEX_MASK_VALID_31BITS                     0x7fffffffu
#define NV_GA107_PEX_MASK_RECEIVER_ERR                     (1u << 0)
#define NV_GA107_PEX_MASK_REPLAY_CNT                       (1u << 1)
#define NV_GA107_PEX_MASK_BAD_DLLP                         (1u << 3)
#define NV_GA107_PEX_MASK_BAD_TLP                          (1u << 4)
#define NV_GA107_PEX_MASK_LCRC_ERR                         (1u << 7)
#define NV_GA107_PEX_MASK_RECOVERY_CNT                     (1u << 14)
#define NV_GA107_PEX_MASK_CORE_ERRORS \
    (NV_GA107_PEX_MASK_RECEIVER_ERR | NV_GA107_PEX_MASK_REPLAY_CNT | \
     NV_GA107_PEX_MASK_BAD_DLLP | NV_GA107_PEX_MASK_BAD_TLP | \
     NV_GA107_PEX_MASK_LCRC_ERR | NV_GA107_PEX_MASK_RECOVERY_CNT)

#define NV_GA107_PCI_VENDOR_NVIDIA                         0x10deu

struct NVGa107BusPciInfo610 {
    NVU32 pciDeviceId;
    NVU32 vendorId;
    NVU32 deviceId;
    NVU32 pciSubSystemId;
    NVU32 pciRevisionId;
    NVU32 pciExtDeviceId;
    bool isNvidiaVendor;
    bool valid;
};

struct NVGa107BusBarEntry610 {
    NVU32 flags;
    NVGspWprU64 barSizeBytes;
    NVGspWprU64 barOffset;
};

struct NVGa107BusBarMap610 {
    NVU32 barCount;
    NVGa107BusBarEntry610 bars[NV_GA107_BUS_PCI_BAR_MAX];
    bool bar0Valid16MiB;
    bool valid;
};

struct NVGa107BusPexErrorSnapshot610 {
    NVU32 requestedMask;
    NVU32 totalCorrectableErrors;
    NVU32 correctableErrors;
    NVU32 totalNonFatalErrors;
    NVU32 totalFatalErrors;
    NVU32 totalUnsupportedReqs;
    NVU32 counters[NV_GA107_BUS_PEX_MAX_COUNTERS];
    bool linkHasFatalOrNonFatalErrors;
    bool valid;
};

struct NVGa107BusPexLaneSnapshot610 {
    NVU32 laneErrorStatus;
    NVU32 laneErrorCounts[NV_GA107_BUS_PEX_MAX_LANES];
    NVU32 totalLaneErrors;
    NVU32 worstLaneIndex;
    bool healthy;
    bool valid;
};

static inline NVU32 nvGa107BpGet16(const unsigned char *p)
{
    return static_cast<NVU32>(p[0]) | (static_cast<NVU32>(p[1]) << 8);
}

static inline NVGspWprU64 nvGa107BpGet64(const unsigned char *p)
{
    return static_cast<NVGspWprU64>(nvGspRm610Get32(p + 0u)) |
           (static_cast<NVGspWprU64>(nvGspRm610Get32(p + 4u)) << 32);
}

// Query live PCI vendor/device/subsystem/revision identity via GSP-RM (0x20801801, 16 B).
static inline NVGspRm610Status nvGa107BusQueryPciInfo610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107BusPciInfo610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_BUS_PCI_INFO_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_BUS_PCI_INFO_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_BUS_GET_PCI_INFO_610,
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

    out->pciDeviceId    = nvGspRm610Get32(outBuf + 0u);
    out->pciSubSystemId = nvGspRm610Get32(outBuf + 4u);
    out->pciRevisionId  = nvGspRm610Get32(outBuf + 8u);
    out->pciExtDeviceId = nvGspRm610Get32(outBuf + 12u);
    out->vendorId       = out->pciDeviceId & 0xffffu;
    out->deviceId       = (out->pciDeviceId >> 16) & 0xffffu;
    out->isNvidiaVendor = (out->vendorId == NV_GA107_PCI_VENDOR_NVIDIA);
    if (!out->isNvidiaVendor || !out->deviceId) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Query PCI BAR0..BAR7 size & offset map via GSP-RM (0x20801803, 200 B).
static inline NVGspRm610Status nvGa107BusQueryPciBarInfo610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107BusBarMap610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_BUS_PCI_BAR_INFO_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_BUS_PCI_BAR_INFO_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_BUS_GET_PCI_BAR_INFO_610,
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
    if (!n || n > NV_GA107_BUS_PCI_BAR_MAX) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    out->barCount = n;
    for (NVU32 i = 0u; i < n; ++i) {
        const unsigned char *e = outBuf + 8u + i * NV_GA107_BUS_PCI_BAR_ENTRY_BYTES;
        out->bars[i].flags        = nvGspRm610Get32(e + 0u);
        out->bars[i].barSizeBytes = nvGa107BpGet64(e + 8u);
        out->bars[i].barOffset    = nvGa107BpGet64(e + 16u);
    }
    out->bar0Valid16MiB = (out->bars[0].barSizeBytes >= (16ull << 20));
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Query live PCIe link AER & error counters (0x20801813, 76 B).
static inline NVGspRm610Status nvGa107BusQueryPexCounters610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, NVU32 counterMask,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107BusPexErrorSnapshot610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !counterMask || (counterMask & ~NV_GA107_PEX_MASK_VALID_31BITS) != 0u ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_BUS_PEX_COUNTERS_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_BUS_PEX_COUNTERS_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, counterMask);
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_BUS_GET_PEX_COUNTERS_610,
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

    out->requestedMask          = counterMask;
    out->totalCorrectableErrors = nvGspRm610Get32(outBuf + 4u);
    out->correctableErrors      = nvGa107BpGet16(outBuf + 8u);
    out->totalNonFatalErrors    = outBuf[10u];
    out->totalFatalErrors       = outBuf[11u];
    out->totalUnsupportedReqs   = outBuf[12u];
    for (NVU32 i = 0u; i < NV_GA107_BUS_PEX_MAX_COUNTERS; ++i)
        out->counters[i] = nvGa107BpGet16(outBuf + 14u + i * 2u);
    out->linkHasFatalOrNonFatalErrors = (out->totalFatalErrors > 0u || out->totalNonFatalErrors > 0u);
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Clear selected PCIe error counters (0x20801814, 4 B).
static inline NVGspRm610Status nvGa107BusClearPexCounters610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, NVU32 counterMask,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !counterMask || (counterMask & ~NV_GA107_PEX_MASK_VALID_31BITS) != 0u ||
        !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GA107_BUS_CLEAR_PEX_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_BUS_CLEAR_PEX_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, counterMask);
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_BUS_CLEAR_PEX_COUNTERS_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
}

// Freeze or unfreeze selected PCIe error counters (0x20801815, 8 B).
static inline NVGspRm610Status nvGa107BusFreezePexCounters610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    NVU32 counterMask, bool freeze,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !counterMask || (counterMask & ~NV_GA107_PEX_MASK_VALID_31BITS) != 0u ||
        !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GA107_BUS_FREEZE_PEX_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_BUS_FREEZE_PEX_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, counterMask);
    inBuf[4u] = freeze ? 1u : 0u;
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_BUS_FREEZE_PEX_COUNTERS_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
}

// Query per-lane (lanes 0..15) PCIe error counts & error status mask (0x20801816, 18 B).
static inline NVGspRm610Status nvGa107BusQueryPexLaneCounters610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107BusPexLaneSnapshot610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_BUS_PEX_LANE_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_BUS_PEX_LANE_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_BUS_GET_PEX_LANE_COUNTERS_610,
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

    out->laneErrorStatus = nvGa107BpGet16(outBuf + 0u);
    NVU32 maxVal = 0u;
    for (NVU32 i = 0u; i < NV_GA107_BUS_PEX_MAX_LANES; ++i) {
        const NVU32 v = outBuf[2u + i];
        out->laneErrorCounts[i] = v;
        out->totalLaneErrors += v;
        if (v > maxVal) { maxVal = v; out->worstLaneIndex = i; }
    }
    out->healthy = (out->laneErrorStatus == 0u && out->totalLaneErrors == 0u);
    out->valid = true;
    return NV_GSP_RM610_OK;
}

#endif // NV_GA107_BUS_PCI_PEX_DIAG610_HPP
