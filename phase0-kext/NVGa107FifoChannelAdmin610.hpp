// SPDX-License-Identifier: MIT
// GA107 610.57.04 Host / FIFO Channel & Runlist Administration (`ctrl2080fifo.h`)
// over RM_CONTROL (fn = 2):
//   - NV2080_CTRL_CMD_FIFO_GET_PHYSICAL_CHANNEL_COUNT (0x20801108, 8 B)
//   - NV2080_CTRL_CMD_FIFO_GET_CHANNEL_MEM_INFO       (0x2080110c, 112 B)
//       hChannel@0, chMemInfo@8 (inst@0, ramfc@24, methodBuf[2]@48, methodBufCount@96)
//   - NV2080_CTRL_CMD_FIFO_GET_USERD_LOCATION         (0x2080110d, 8 B)
//   - NV2080_CTRL_CMD_FIFO_CONFIG_CTXSW_TIMEOUT       (0x20801110, 8 B: timeout@0, bEnable@4)
//   - NV2080_CTRL_CMD_FIFO_RUNLIST_SET_SCHED_POLICY   (0x20801115, 8 B: flags@0, schedPolicy@4).
//
// All command IDs, LP64 struct sizes, and field offsets verified directly
// against reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/ctrl/ctrl2080/ctrl2080fifo.h
// using Clang `-target x86_64-pc-linux-gnu` `_Static_assert`.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_FIFO_CHANNEL_ADMIN610_HPP
#define NV_GA107_FIFO_CHANNEL_ADMIN610_HPP

#include "NVGspRmBootstrap610.hpp"

// Verified 610.57.04 NV2080 FIFO RM_CONTROL command IDs.
#define NV2080_CTRL_CMD_FIFO_GET_PHYS_CH_COUNT_610         0x20801108u
#define NV2080_CTRL_CMD_FIFO_GET_CH_MEM_INFO_610           0x2080110cu
#define NV2080_CTRL_CMD_FIFO_GET_USERD_LOCATION_610        0x2080110du
#define NV2080_CTRL_CMD_FIFO_CONFIG_CTXSW_TIMEOUT_610      0x20801110u
#define NV2080_CTRL_CMD_FIFO_RUNLIST_SCHED_POLICY_610      0x20801115u

// Verified LP64 wire payload sizes & constants.
#define NV_GA107_FIFO_PHYS_CH_COUNT_PARAMS_BYTES           8u
#define NV_GA107_FIFO_CH_MEM_INFO_PARAMS_BYTES             112u
#define NV_GA107_FIFO_USERD_LOC_PARAMS_BYTES               8u
#define NV_GA107_FIFO_CTXSW_TIMEOUT_PARAMS_BYTES           8u
#define NV_GA107_FIFO_SCHED_POLICY_PARAMS_BYTES            8u
#define NV_GA107_FIFO_MAX_METHOD_BUFS                      2u

// Verified ctrl2080fifo.h channel memory apertures (0..3).
#define NV_GA107_FIFO_MEM_APERTURE_INVALID                 0u
#define NV_GA107_FIFO_MEM_APERTURE_VIDMEM                  1u
#define NV_GA107_FIFO_MEM_APERTURE_SYSMEM_COH              2u
#define NV_GA107_FIFO_MEM_APERTURE_SYSMEM_NCOH             3u

// Verified ctrl2080fifo.h USERD location apertures (0..1) & attributes (0..2).
#define NV_GA107_USERD_APERTURE_VIDMEM                     0u
#define NV_GA107_USERD_APERTURE_SYSMEM                     1u
#define NV_GA107_USERD_ATTR_CACHED                         0u
#define NV_GA107_USERD_ATTR_UNCACHED                       1u
#define NV_GA107_USERD_ATTR_WRITECOMBINED                  2u

// Verified ctrl2080fifo.h runlist scheduling policies (0..2).
#define NV_GA107_RUNLIST_SCHED_DEFAULT                     0u
#define NV_GA107_RUNLIST_SCHED_CHANNEL_INTERLEAVED         1u
#define NV_GA107_RUNLIST_SCHED_CHANNEL_INTERLEAVED_WDDM    2u

struct NVGa107FifoChannelCapacity610 {
    NVU32 maxPhysicalChannels;
    NVU32 channelsInUse;
    NVU32 channelsAvailable;
    bool valid;
};

struct NVGa107FifoMemBlock610 {
    NVU32 aperture;
    NVGspWprU64 physBase;
    NVGspWprU64 sizeBytes;
};

struct NVGa107FifoChannelMemInfo610 {
    NVGa107FifoMemBlock610 instBlock;
    NVGa107FifoMemBlock610 ramfc;
    NVGa107FifoMemBlock610 methodBufs[NV_GA107_FIFO_MAX_METHOD_BUFS];
    NVU32 methodBufCount;
    bool valid;
};

struct NVGa107FifoUserdLocation610 {
    NVU32 aperture;
    NVU32 attribute;
    bool inSysmem;
    bool valid;
};

static inline NVGspWprU64 nvGa107FaGet64(const unsigned char *p)
{
    return static_cast<NVGspWprU64>(nvGspRm610Get32(p + 0u)) |
           (static_cast<NVGspWprU64>(nvGspRm610Get32(p + 4u)) << 32);
}

static inline bool nvGa107FaDecodeMemBlock(const unsigned char *p, NVGa107FifoMemBlock610 *out)
{
    out->aperture  = nvGspRm610Get32(p + 0u);
    out->physBase  = nvGa107FaGet64(p + 8u);
    out->sizeBytes = nvGa107FaGet64(p + 16u);
    return out->aperture <= NV_GA107_FIFO_MEM_APERTURE_SYSMEM_NCOH;
}

// Query live physical channel capacity & active usage (0x20801108, 8 B).
static inline NVGspRm610Status nvGa107FifoQueryPhysicalChannelCount610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107FifoChannelCapacity610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_FIFO_PHYS_CH_COUNT_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_FIFO_PHYS_CH_COUNT_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_FIFO_GET_PHYS_CH_COUNT_610,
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

    const NVU32 maxCh = nvGspRm610Get32(outBuf + 0u);
    const NVU32 inUse = nvGspRm610Get32(outBuf + 4u);
    if (!maxCh || inUse > maxCh) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    out->maxPhysicalChannels = maxCh;
    out->channelsInUse = inUse;
    out->channelsAvailable = maxCh - inUse;
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Query hardware instance-block, RAMFC & fault method-buffer backing for a channel (0x2080110c, 112 B).
static inline NVGspRm610Status nvGa107FifoQueryChannelMemInfo610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, NVU32 hChannel,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107FifoChannelMemInfo610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !hChannel || !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_FIFO_CH_MEM_INFO_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_FIFO_CH_MEM_INFO_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, hChannel);
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_FIFO_GET_CH_MEM_INFO_610,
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

    const unsigned char *cm = outBuf + 8u;
    const NVU32 mbCnt = nvGspRm610Get32(cm + 96u);
    if (mbCnt > NV_GA107_FIFO_MAX_METHOD_BUFS) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    if (!nvGa107FaDecodeMemBlock(cm + 0u, &out->instBlock) ||
        !nvGa107FaDecodeMemBlock(cm + 24u, &out->ramfc) ||
        out->instBlock.aperture == NV_GA107_FIFO_MEM_APERTURE_INVALID ||
        !out->instBlock.sizeBytes)
        return NV_GSP_RM610_ERR_WIRE_FORMAT;

    for (NVU32 i = 0u; i < mbCnt; ++i) {
        if (!nvGa107FaDecodeMemBlock(cm + 48u + i * 24u, &out->methodBufs[i]))
            return NV_GSP_RM610_ERR_WIRE_FORMAT;
    }
    out->methodBufCount = mbCnt;
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Query USERD doorbell/GPGet/GPPut aperture & caching policy (0x2080110d, 8 B).
static inline NVGspRm610Status nvGa107FifoQueryUserdLocation610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107FifoUserdLocation610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_FIFO_USERD_LOC_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_FIFO_USERD_LOC_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_FIFO_GET_USERD_LOCATION_610,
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

    const NVU32 ap = nvGspRm610Get32(outBuf + 0u);
    const NVU32 at = nvGspRm610Get32(outBuf + 4u);
    if (ap > NV_GA107_USERD_APERTURE_SYSMEM || at > NV_GA107_USERD_ATTR_WRITECOMBINED)
        return NV_GSP_RM610_ERR_WIRE_FORMAT;
    out->aperture = ap;
    out->attribute = at;
    out->inSysmem = (ap == NV_GA107_USERD_APERTURE_SYSMEM);
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Configure hardware GR context-switch timeout watchdog in microseconds (0x20801110, 8 B).
static inline NVGspRm610Status nvGa107FifoConfigCtxswTimeout610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    NVU32 timeoutUs, bool enableTimeout,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        (enableTimeout && timeoutUs == 0u) ||
        !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GA107_FIFO_CTXSW_TIMEOUT_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_FIFO_CTXSW_TIMEOUT_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, timeoutUs);
    inBuf[4u] = enableTimeout ? 1u : 0u;
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_FIFO_CONFIG_CTXSW_TIMEOUT_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
}

// Set or restore hardware runlist scheduling policy (0x20801115, 8 B).
static inline NVGspRm610Status nvGa107FifoSetRunlistSchedPolicy610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    NVU32 schedPolicy, bool restoreDefault,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        schedPolicy > NV_GA107_RUNLIST_SCHED_CHANNEL_INTERLEAVED_WDDM ||
        !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GA107_FIFO_SCHED_POLICY_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_FIFO_SCHED_POLICY_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, restoreDefault ? 1u : 0u);
    nvGspRm610Put32(inBuf + 4u, schedPolicy);
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_FIFO_RUNLIST_SCHED_POLICY_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
}

#endif // NV_GA107_FIFO_CHANNEL_ADMIN610_HPP
