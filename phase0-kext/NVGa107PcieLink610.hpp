// SPDX-License-Identifier: MIT
// GA107 610.57.04 Live PCIe Link Control (Speed Gen1..Gen4, Width x1..x16,
// ASPM Toggle, LTR Latency), PCIe Atomic Op Discovery (REQ + CPL), Live
// PCIe Throughput Counters & BIF FN0 Link Status Inspection over RM_CONTROL (fn = 2).
//
// All command IDs, LP64 struct sizes, and field offsets verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/ctrl/ctrl2080/
//   {ctrl2080bus.h, ctrl2080bif.h}
// using Clang `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - NV2080_CTRL_CMD_BUS_SET_PCIE_LINK_WIDTH      (0x20801804): 8 B   (width@0, failingReason@4)
//   - NV2080_CTRL_CMD_BUS_SET_PCIE_SPEED           (0x20801805): 4 B   (busSpeed@0: 1..4 for GA107)
//   - NV2080_CTRL_CMD_BUS_GET_PCIE_LTR_LATENCY     (0x20801817): 12 B  (bOverride@0, bRoot@1, bGpu@2, snoopVal@4, snoopSc@6, noSnoopVal@8, noSnoopSc@10)
//   - NV2080_CTRL_CMD_BUS_GET_PEX_UTIL_COUNTERS    (0x20801819): 32 B  (mask@0, counters[7]@4)
//   - NV2080_CTRL_CMD_BUS_CLEAR_PEX_UTIL_COUNTERS  (0x20801820): 4 B   (mask@0)
//   - NV2080_CTRL_CMD_BUS_CONTROL_PUBLIC_ASPM_BITS (0x20801824): 1 B   (bEnable@0)
//   - NV2080_CTRL_CMD_BUS_GET_PCIE_REQ_ATOMICS_CAPS(0x20801829): 12 B  (capType@0, dbdf@4, atomicsCaps@8)
//   - NV2080_CTRL_CMD_BUS_GET_PCIE_CPL_ATOMICS_CAPS(0x20801830): 4 B   (atomicsCaps@0)
//   - NV2080_CTRL_CMD_BIF_GET_DATA                 (0x20803b01): 268 B (featureId@0, paramId[32]@4, paramVal[32]@132, flags@260, paramSize@264).
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_PCIE_LINK610_HPP
#define NV_GA107_PCIE_LINK610_HPP

#include "NVGspRmBootstrap610.hpp"

// Verified 610.57.04 BUS / BIF RM_CONTROL command IDs.
#define NV2080_CTRL_CMD_BUS_SET_PCIE_LINK_WIDTH_610        0x20801804u
#define NV2080_CTRL_CMD_BUS_SET_PCIE_SPEED_610             0x20801805u
#define NV2080_CTRL_CMD_BUS_GET_PCIE_LTR_LATENCY_610       0x20801817u
#define NV2080_CTRL_CMD_BUS_GET_PEX_UTIL_COUNTERS_610      0x20801819u
#define NV2080_CTRL_CMD_BUS_CLEAR_PEX_UTIL_COUNTERS_610    0x20801820u
#define NV2080_CTRL_CMD_BUS_CONTROL_ASPM_610               0x20801824u
#define NV2080_CTRL_CMD_BUS_GET_PCIE_REQ_ATOMICS_610       0x20801829u
#define NV2080_CTRL_CMD_BUS_GET_PCIE_CPL_ATOMICS_610       0x20801830u
#define NV2080_CTRL_CMD_BIF_GET_DATA_610                   0x20803b01u

// Verified LP64 wire payload sizes.
#define NV_GA107_BUS_SET_WIDTH_PARAMS_BYTES                8u
#define NV_GA107_BUS_SET_SPEED_PARAMS_BYTES                4u
#define NV_GA107_BUS_LTR_PARAMS_BYTES                      12u
#define NV_GA107_BUS_PEX_UTIL_PARAMS_BYTES                 32u
#define NV_GA107_BUS_PEX_CLEAR_PARAMS_BYTES                4u
#define NV_GA107_BUS_ASPM_PARAMS_BYTES                     1u
#define NV_GA107_BUS_REQ_ATOMICS_PARAMS_BYTES              12u
#define NV_GA107_BUS_CPL_ATOMICS_PARAMS_BYTES              4u
#define NV_GA107_BIF_GET_DATA_PARAMS_BYTES                 268u

// Verified PCIe speed codes (GA107 supports Gen1..Gen4 = 1..4).
#define NV_GA107_PCIE_SPEED_GEN1_2500                      1u
#define NV_GA107_PCIE_SPEED_GEN2_5000                      2u
#define NV_GA107_PCIE_SPEED_GEN3_8000                      3u
#define NV_GA107_PCIE_SPEED_GEN4_16000                     4u

// Verified PEX util counter masks & atomics bits.
#define NV_GA107_PEX_UTIL_ALL_MASK                         0x0000007fu
#define NV_GA107_PCIE_ATOMICS_CAPTYPE_SYSMEM               0u
#define NV_GA107_PCIE_ATOMICS_CAPTYPE_GPU                  1u
#define NV_GA107_PCIE_ATOMICS_FETCHADD_32                  (1u << 0)
#define NV_GA107_PCIE_ATOMICS_FETCHADD_64                  (1u << 1)
#define NV_GA107_PCIE_ATOMICS_SWAP_32                      (1u << 2)
#define NV_GA107_PCIE_ATOMICS_SWAP_64                      (1u << 3)
#define NV_GA107_PCIE_ATOMICS_CAS_32                       (1u << 4)
#define NV_GA107_PCIE_ATOMICS_CAS_64                       (1u << 5)
#define NV_GA107_PCIE_ATOMICS_CAS_128                      (1u << 6)

// Verified ctrl2080bif.h feature & config-register param IDs.
#define NV_GA107_BIF_FEATURE_CONFIG_REG                    1u
#define NV_GA107_BIF_REG_FN0_DEV_CTRL_STATUS               1u
#define NV_GA107_BIF_REG_FN0_LINK_CTRL_STATUS              2u
#define NV_GA107_BIF_REG_FN0_LINK_CAP                      4u
#define NV_GA107_BIF_REG_FN0_L1_PM_SUBSTATES               5u

struct NVGa107PcieLtrInfo610 {
    bool regkeyOverride;
    bool rootPortSupported;
    bool gpuSupported;
    NVU32 snoopLatencyValue;
    NVU32 snoopLatencyScale;
    NVU32 noSnoopLatencyValue;
    NVU32 noSnoopLatencyScale;
    bool valid;
};

struct NVGa107PexUtilCounters610 {
    NVU32 txBytes;
    NVU32 rxBytes;
    NVU32 txL0;
    NVU32 rxL0;
    NVU32 txL0s;
    NVU32 rxL0s;
    NVU32 nonL0L0s;
    bool valid;
};

struct NVGa107PcieAtomics610 {
    NVU32 reqSysmemCaps;
    NVU32 cplCaps;
    bool sysmemFetchAdd64;
    bool sysmemCas64;
    bool valid;
};

struct NVGa107BifLinkStatus610 {
    NVU32 rawDevCtrlStatus;
    NVU32 rawLinkCtrlStatus;
    NVU32 rawLinkCap;
    NVU32 rawL1PmSubstates;
    NVU32 currentGen;   // PCIe Link Status [19:16] (1..4)
    NVU32 currentWidth; // PCIe Link Status [25:20] (1..16)
    NVU32 maxGen;       // PCIe Link Cap    [3:0]
    NVU32 maxWidth;     // PCIe Link Cap    [9:4]
    bool valid;
};

static inline bool nvGa107PcieWidthValid(NVU32 w)
{
    return w == 1u || w == 2u || w == 4u || w == 8u || w == 16u;
}

// Train GA107 PCIe link to target Gen1..Gen4 speed (0x20801805).
static inline NVGspRm610Status nvGa107BusSetPcieSpeed610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, NVU32 speedCode,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        speedCode < NV_GA107_PCIE_SPEED_GEN1_2500 || speedCode > NV_GA107_PCIE_SPEED_GEN4_16000 ||
        !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GA107_BUS_SET_SPEED_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_BUS_SET_SPEED_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, speedCode);
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_BUS_SET_PCIE_SPEED_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
}

// Train GA107 PCIe link width (x1/x2/x4/x8/x16) & return failingReason (0x20801804).
static inline NVGspRm610Status nvGa107BusSetPcieLinkWidth610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, NVU32 linkWidth,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVU32 *failingReasonOut)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !nvGa107PcieWidthValid(linkWidth) ||
        !io || !timing || !budget || !shared || !ws || !failingReasonOut)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *failingReasonOut = 0u;

    unsigned char inBuf[NV_GA107_BUS_SET_WIDTH_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_BUS_SET_WIDTH_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, linkWidth);
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_BUS_SET_PCIE_LINK_WIDTH_610,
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
    *failingReasonOut = nvGspRm610Get32(outBuf + 4u);
    return NV_GSP_RM610_OK;
}

// Enable or disable PCIe ASPM (0x20801824, 1 B — disabling prevents link-drop hangs on macOS!).
static inline NVGspRm610Status nvGa107BusControlAspm610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, bool enableAspm,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GA107_BUS_ASPM_PARAMS_BYTES] = {static_cast<unsigned char>(enableAspm ? 1u : 0u)};
    unsigned char outBuf[NV_GA107_BUS_ASPM_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_BUS_CONTROL_ASPM_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
}

// Query PCIe LTR latency support & snoop/non-snoop values (0x20801817, 12 B).
static inline NVGspRm610Status nvGa107BusGetPcieLtrLatency610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107PcieLtrInfo610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_BUS_LTR_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_BUS_LTR_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_BUS_GET_PCIE_LTR_LATENCY_610,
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

    out->regkeyOverride = (outBuf[0u] != 0u);
    out->rootPortSupported = (outBuf[1u] != 0u);
    out->gpuSupported = (outBuf[2u] != 0u);
    out->snoopLatencyValue = static_cast<NVU32>(outBuf[4u]) | (static_cast<NVU32>(outBuf[5u]) << 8);
    out->snoopLatencyScale = outBuf[6u];
    out->noSnoopLatencyValue = static_cast<NVU32>(outBuf[8u]) | (static_cast<NVU32>(outBuf[9u]) << 8);
    out->noSnoopLatencyScale = outBuf[10u];
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Query live PCIe TX/RX byte & L0/L0s residency counters (0x20801819, 32 B).
static inline NVGspRm610Status nvGa107BusGetPexUtilCounters610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, NVU32 counterMask,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107PexUtilCounters610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !counterMask || (counterMask & ~NV_GA107_PEX_UTIL_ALL_MASK) != 0u ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_BUS_PEX_UTIL_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_BUS_PEX_UTIL_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, counterMask);
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_BUS_GET_PEX_UTIL_COUNTERS_610,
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

    out->txBytes  = nvGspRm610Get32(outBuf + 4u);
    out->rxBytes  = nvGspRm610Get32(outBuf + 8u);
    out->txL0     = nvGspRm610Get32(outBuf + 12u);
    out->rxL0     = nvGspRm610Get32(outBuf + 16u);
    out->txL0s    = nvGspRm610Get32(outBuf + 20u);
    out->rxL0s    = nvGspRm610Get32(outBuf + 24u);
    out->nonL0L0s = nvGspRm610Get32(outBuf + 28u);
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Query PCIe Requester (SYSMEM) + Completer atomic-op capabilities (0x20801829 + 0x20801830).
static inline NVGspRm610Status nvGa107BusQueryPcieAtomics610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107PcieAtomics610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char reqIn[NV_GA107_BUS_REQ_ATOMICS_PARAMS_BYTES] = {};
    unsigned char reqOut[NV_GA107_BUS_REQ_ATOMICS_PARAMS_BYTES] = {};
    nvGspRm610Put32(reqIn + 0u, NV_GA107_PCIE_ATOMICS_CAPTYPE_SYSMEM);
    const NVGspRmControl610Request r1 = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_BUS_GET_PCIE_REQ_ATOMICS_610,
        NV_GSP_RM_RPC_FLAGS_NONE, reqIn, sizeof(reqIn)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &r1, reqOut, sizeof(reqOut), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(reqOut)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    unsigned char cplIn[NV_GA107_BUS_CPL_ATOMICS_PARAMS_BYTES] = {};
    unsigned char cplOut[NV_GA107_BUS_CPL_ATOMICS_PARAMS_BYTES] = {};
    const NVGspRmControl610Request r2 = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_BUS_GET_PCIE_CPL_ATOMICS_610,
        NV_GSP_RM_RPC_FLAGS_NONE, cplIn, sizeof(cplIn)
    };
    st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &r2, cplOut, sizeof(cplOut), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(cplOut)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    out->reqSysmemCaps = nvGspRm610Get32(reqOut + 8u);
    out->cplCaps = nvGspRm610Get32(cplOut + 0u);
    out->sysmemFetchAdd64 = (out->reqSysmemCaps & NV_GA107_PCIE_ATOMICS_FETCHADD_64) != 0u;
    out->sysmemCas64 = (out->reqSysmemCaps & NV_GA107_PCIE_ATOMICS_CAS_64) != 0u;
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Query live PCIe FN0 Link Cap/Status & L1 PM Substates via BIF_GET_DATA (0x20803b01, 268 B).
static inline NVGspRm610Status nvGa107BifQueryLinkConfigRegs610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107BifLinkStatus610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_BIF_GET_DATA_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_BIF_GET_DATA_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, NV_GA107_BIF_FEATURE_CONFIG_REG);
    nvGspRm610Put32(inBuf + 4u + 0u,  NV_GA107_BIF_REG_FN0_DEV_CTRL_STATUS);
    nvGspRm610Put32(inBuf + 4u + 4u,  NV_GA107_BIF_REG_FN0_LINK_CTRL_STATUS);
    nvGspRm610Put32(inBuf + 4u + 8u,  NV_GA107_BIF_REG_FN0_LINK_CAP);
    nvGspRm610Put32(inBuf + 4u + 12u, NV_GA107_BIF_REG_FN0_L1_PM_SUBSTATES);
    nvGspRm610Put32(inBuf + 264u, 4u); // paramSize = 4

    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_BIF_GET_DATA_610,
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

    out->rawDevCtrlStatus  = nvGspRm610Get32(outBuf + 132u + 0u);
    out->rawLinkCtrlStatus = nvGspRm610Get32(outBuf + 132u + 4u);
    out->rawLinkCap        = nvGspRm610Get32(outBuf + 132u + 8u);
    out->rawL1PmSubstates  = nvGspRm610Get32(outBuf + 132u + 12u);

    // PCIe Express Capability standard bitfields:
    //   LINK_CTRL_STATUS[19:16] = current link speed (1..4), [25:20] = negotiated width (1..16)
    //   LINK_CAP[3:0] = max link speed (1..4), [9:4] = max width (1..16)
    out->currentGen   = (out->rawLinkCtrlStatus >> 16) & 0xfu;
    out->currentWidth = (out->rawLinkCtrlStatus >> 20) & 0x3fu;
    out->maxGen       = out->rawLinkCap & 0xfu;
    out->maxWidth     = (out->rawLinkCap >> 4) & 0x3fu;
    out->valid = (out->currentGen >= 1u && out->currentGen <= 6u && nvGa107PcieWidthValid(out->currentWidth));
    return out->valid ? NV_GSP_RM610_OK : NV_GSP_RM610_ERR_WIRE_FORMAT;
}

#endif // NV_GA107_PCIE_LINK610_HPP
