// SPDX-License-Identifier: MIT
// GA107 610.57.04 PCIe Bus/BAR Topology Discovery & PMUMON Live Clock Sampling
// over RM_CONTROL (fn = 2).
//
// All command IDs, indices, and LP64 payload sizes verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/ctrl/ctrl2080/
// using Clang `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - NV2080_CTRL_CMD_BUS_GET_PCI_INFO     (0x20801801): 16 bytes
//   - NV2080_CTRL_CMD_BUS_GET_PCI_BAR_INFO (0x20801803): 200 bytes (pciBarCount @ 0, pciBarInfo[8] @ 8, 24 B each)
//   - NV2080_CTRL_CMD_BUS_GET_INFO_V2      (0x20801823): 420 bytes (count @ 0, 52 * 8 B entries @ 4)
//   - NV2080_CTRL_CMD_CLK_PMUMON_CLK_DOMAINS_GET_SAMPLES (0x20801037): 6024 bytes
//       (24 B super header + 250 * 24 B samples @ 24).
//
// Dependency-free: no IOKit headers, no heap allocation, no direct MMIO.

#ifndef NV_GA107_BUS_CLOCK610_HPP
#define NV_GA107_BUS_CLOCK610_HPP

#include "NVGspRmBootstrap610.hpp"

// Verified 610.57.04 RM_CONTROL command IDs.
#define NV2080_CTRL_CMD_BUS_GET_PCI_INFO_610              0x20801801u
#define NV2080_CTRL_CMD_BUS_GET_PCI_BAR_INFO_610          0x20801803u
#define NV2080_CTRL_CMD_BUS_GET_INFO_V2_610               0x20801823u
#define NV2080_CTRL_CMD_CLK_PMUMON_GET_SAMPLES_610        0x20801037u

// Verified LP64 wire payload sizes.
#define NV_GA107_BUS_PCI_INFO_BYTES                       16u
#define NV_GA107_BUS_MAX_BARS                             8u
#define NV_GA107_BUS_BAR_ENTRY_BYTES                      24u
#define NV_GA107_BUS_PCI_BAR_INFO_BYTES                   200u
#define NV_GA107_BUS_INFO_V2_MAX_ENTRIES                  52u
#define NV_GA107_BUS_INFO_V2_BYTES                        420u
#define NV_GA107_CLK_PMUMON_HEADER_BYTES                  24u
#define NV_GA107_CLK_PMUMON_SAMPLE_BYTES                  24u
#define NV_GA107_CLK_PMUMON_MAX_SAMPLES                   250u
#define NV_GA107_CLK_PMUMON_PARAMS_BYTES                  6024u
#define NV_GA107_CLK_PMUMON_INVALID                       0xffffffffu

// Verified ctrl2080bus.h NV2080_CTRL_BUS_INFO_INDEX_* values.
#define NV_GA107_BUS_INFO_IDX_TYPE                        0x00u
#define NV_GA107_BUS_INFO_IDX_CAPS                        0x02u
#define NV_GA107_BUS_INFO_IDX_PCIE_GPU_LINK_CAPS          0x03u
#define NV_GA107_BUS_INFO_IDX_PCIE_GPU_LINK_CTRL_STATUS   0x07u
#define NV_GA107_BUS_INFO_IDX_COHERENT_DMA_FLAGS          0x0bu

#define NV_GA107_PCI_VENDOR_NVIDIA                        0x10deu

struct NVGa107BusPciInfo610 {
    NVU32 pciDeviceId;    // [31:16] deviceId, [15:0] vendorId (0x10DE)
    NVU32 pciSubSystemId;
    NVU32 pciRevisionId;
    NVU32 pciExtDeviceId;
    NVU32 vendorId;
    NVU32 deviceId;
    bool valid;
};

struct NVGa107BusBarEntry610 {
    NVU32 flags;
    NVU32 barSizeMiB;
    NVGspWprU64 barSizeBytes;
    NVGspWprU64 barOffset;
};

struct NVGa107BusBarTopology610 {
    NVU32 barCount;
    NVGa107BusBarEntry610 bars[NV_GA107_BUS_MAX_BARS];
    NVGspWprU64 bar0SizeBytes;
    NVGspWprU64 bar1SizeBytes;
    bool resizableBar1; // true if BAR1 > 256 MiB
    bool valid;
};

struct NVGa107PcieLinkInfo610 {
    NVU32 busType;
    NVU32 busCaps;
    NVU32 linkCapsRaw;
    NVU32 linkCtrlStatusRaw;
    NVU32 coherentDmaFlags;
    NVU32 maxLinkSpeedGen;   // 1..5 (Gen1..Gen5)
    NVU32 maxLinkWidthLanes; // 1, 2, 4, 8, 16
    NVU32 curLinkSpeedGen;   // 1..5
    NVU32 curLinkWidthLanes; // 1, 2, 4, 8, 16
    bool valid;
};

struct NVGa107ClkSample610 {
    NVGspWprU64 timestamp;
    NVU32 gpcClkFreqKHz;
    NVU32 dramClkFreqKHz;
    NVU32 nvdClkFreqKHz;
    NVU32 activeGpcClkFreqKHz;
    NVU32 numSamplesObserved;
    bool valid;
};

static inline NVGspWprU64 nvGa107BusGetU64Le(const unsigned char *p)
{
    return static_cast<NVGspWprU64>(nvGspRm610Get32(p)) |
           (static_cast<NVGspWprU64>(nvGspRm610Get32(p + 4u)) << 32);
}

// Query GSP's PCI device/vendor/subsystem/revision view via 0x20801801.
static inline NVGspRm610Status nvGa107QueryBusPciInfo610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107BusPciInfo610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_BUS_PCI_INFO_BYTES] = {};
    unsigned char outBuf[NV_GA107_BUS_PCI_INFO_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_BUS_GET_PCI_INFO_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {};
    NVGspRpc610CallResult rpc = {};
    const auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(outBuf)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    NVGa107BusPciInfo610 info = {};
    info.pciDeviceId = nvGspRm610Get32(outBuf + 0u);
    info.pciSubSystemId = nvGspRm610Get32(outBuf + 4u);
    info.pciRevisionId = nvGspRm610Get32(outBuf + 8u);
    info.pciExtDeviceId = nvGspRm610Get32(outBuf + 12u);
    info.vendorId = info.pciDeviceId & 0xffffu;
    info.deviceId = (info.pciDeviceId >> 16) & 0xffffu;
    if (info.vendorId != NV_GA107_PCI_VENDOR_NVIDIA || !info.deviceId)
        return NV_GSP_RM610_ERR_WIRE_FORMAT;
    info.valid = true;
    *out = info;
    return NV_GSP_RM610_OK;
}

// Query BAR0/BAR1/BAR2 sizes & offsets via NV2080_CTRL_CMD_BUS_GET_PCI_BAR_INFO (0x20801803).
static inline NVGspRm610Status nvGa107QueryBusBarInfo610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107BusBarTopology610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_BUS_PCI_BAR_INFO_BYTES] = {};
    unsigned char outBuf[NV_GA107_BUS_PCI_BAR_INFO_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_BUS_GET_PCI_BAR_INFO_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {};
    NVGspRpc610CallResult rpc = {};
    const auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(outBuf)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    const NVU32 count = nvGspRm610Get32(outBuf + 0u);
    if (!count || count > NV_GA107_BUS_MAX_BARS) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    NVGa107BusBarTopology610 topo = {};
    topo.barCount = count;
    for (NVU32 i = 0u; i < count; ++i) {
        const unsigned char *e = outBuf + 8u + i * NV_GA107_BUS_BAR_ENTRY_BYTES;
        topo.bars[i].flags = nvGspRm610Get32(e + 0u);
        topo.bars[i].barSizeMiB = nvGspRm610Get32(e + 4u);
        topo.bars[i].barSizeBytes = nvGa107BusGetU64Le(e + 8u);
        topo.bars[i].barOffset = nvGa107BusGetU64Le(e + 16u);
    }
    topo.bar0SizeBytes = topo.bars[0].barSizeBytes;
    if (count >= 2u) {
        topo.bar1SizeBytes = topo.bars[1].barSizeBytes;
        topo.resizableBar1 = (topo.bar1SizeBytes > 256ull * 1024ull * 1024ull);
    }
    if (topo.bar0SizeBytes < 16ull * 1024ull * 1024ull)
        return NV_GSP_RM610_ERR_WIRE_FORMAT;
    topo.valid = true;
    *out = topo;
    return NV_GSP_RM610_OK;
}

// Query live PCIe link speed/width & coherent DMA caps via BUS_GET_INFO_V2 (0x20801823).
static inline NVGspRm610Status nvGa107QueryPcieLinkInfo610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107PcieLinkInfo610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    static const NVU32 kIdx[5] = {
        NV_GA107_BUS_INFO_IDX_TYPE,
        NV_GA107_BUS_INFO_IDX_CAPS,
        NV_GA107_BUS_INFO_IDX_PCIE_GPU_LINK_CAPS,
        NV_GA107_BUS_INFO_IDX_PCIE_GPU_LINK_CTRL_STATUS,
        NV_GA107_BUS_INFO_IDX_COHERENT_DMA_FLAGS
    };
    unsigned char inBuf[NV_GA107_BUS_INFO_V2_BYTES] = {};
    unsigned char outBuf[NV_GA107_BUS_INFO_V2_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, 5u);
    for (NVU32 i = 0u; i < 5u; ++i) nvGspRm610Put32(inBuf + 4u + i * 8u, kIdx[i]);

    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_BUS_GET_INFO_V2_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {};
    NVGspRpc610CallResult rpc = {};
    const auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(outBuf)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    const NVU32 cnt = nvGspRm610Get32(outBuf + 0u);
    if (cnt < 5u || cnt > NV_GA107_BUS_INFO_V2_MAX_ENTRIES) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    NVGa107PcieLinkInfo610 info = {};
    for (NVU32 i = 0u; i < cnt; ++i) {
        const NVU32 idx = nvGspRm610Get32(outBuf + 4u + i * 8u);
        const NVU32 val = nvGspRm610Get32(outBuf + 8u + i * 8u);
        if (idx == NV_GA107_BUS_INFO_IDX_TYPE) info.busType = val;
        else if (idx == NV_GA107_BUS_INFO_IDX_CAPS) info.busCaps = val;
        else if (idx == NV_GA107_BUS_INFO_IDX_PCIE_GPU_LINK_CAPS) info.linkCapsRaw = val;
        else if (idx == NV_GA107_BUS_INFO_IDX_PCIE_GPU_LINK_CTRL_STATUS) info.linkCtrlStatusRaw = val;
        else if (idx == NV_GA107_BUS_INFO_IDX_COHERENT_DMA_FLAGS) info.coherentDmaFlags = val;
    }
    // PCIe Express Capability Link Capabilities (bits 3:0 speed, 9:4 width) and
    // Link Status in upper 16 bits of Link Control/Status (bits 19:16 speed, 25:20 width).
    info.maxLinkSpeedGen = info.linkCapsRaw & 0xfu;
    info.maxLinkWidthLanes = (info.linkCapsRaw >> 4) & 0x3fu;
    const NVU32 linkStat = (info.linkCtrlStatusRaw >> 16) & 0xffffu;
    info.curLinkSpeedGen = linkStat & 0xfu;
    info.curLinkWidthLanes = (linkStat >> 4) & 0x3fu;
    info.valid = true;
    *out = info;
    return NV_GSP_RM610_OK;
}

// Parse a 6024-byte NV2080_CTRL_CLK_PMUMON_CLK_DOMAINS_GET_SAMPLES_PARAMS reply
// and extract the latest valid live GPU core & GDDR6 memory clock sample.
static inline NVGspRm610Status nvGa107ParseClkPmumonSamples610(
    const unsigned char *raw, NVU32 bytes, NVGa107ClkSample610 *out)
{
    if (!raw || !out) return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};
    if (bytes < NV_GA107_CLK_PMUMON_PARAMS_BYTES) return NV_GSP_RM610_ERR_SIZE;

    const NVU32 numSamples = nvGspRm610Get32(raw + 12u);
    if (!numSamples || numSamples > NV_GA107_CLK_PMUMON_MAX_SAMPLES)
        return NV_GSP_RM610_ERR_WIRE_FORMAT;

    // Walk backward from the most recent sample to find a valid (non-INVALID) reading.
    for (NVU32 idx = numSamples; idx > 0u; --idx) {
        const unsigned char *s = raw + NV_GA107_CLK_PMUMON_HEADER_BYTES +
                                 (idx - 1u) * NV_GA107_CLK_PMUMON_SAMPLE_BYTES;
        const NVU32 gpc = nvGspRm610Get32(s + 8u);
        const NVU32 dram = nvGspRm610Get32(s + 12u);
        if (gpc == NV_GA107_CLK_PMUMON_INVALID || dram == NV_GA107_CLK_PMUMON_INVALID ||
            gpc == 0u || dram == 0u)
            continue;
        NVGa107ClkSample610 c = {};
        c.timestamp = nvGa107BusGetU64Le(s + 0u);
        c.gpcClkFreqKHz = gpc;
        c.dramClkFreqKHz = dram;
        c.nvdClkFreqKHz = nvGspRm610Get32(s + 16u);
        c.activeGpcClkFreqKHz = nvGspRm610Get32(s + 20u);
        c.numSamplesObserved = numSamples;
        c.valid = true;
        *out = c;
        return NV_GSP_RM610_OK;
    }
    return NV_GSP_RM610_ERR_WIRE_FORMAT;
}

#endif // NV_GA107_BUS_CLOCK610_HPP
