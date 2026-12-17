// SPDX-License-Identifier: MIT
// GA107 610.57.04 GPU MMU VA-Space Capabilities, Hardware TLB Invalidation,
// System DMA Physical Address Width & Lightweight Device DMA Flush over
// RM_CONTROL (fn = 2).
//
// All command IDs, LP64 struct sizes, and field offsets verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/ctrl/
//   {ctrl0080/ctrl0080dma.h, ctrl2080/ctrl2080dma.h}
// using Clang `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - NV0080_CTRL_CMD_DMA_FLUSH                   (0x00801805): 4 B    (targetUnit @ 0)
//   - NV0080_CTRL_CMD_DMA_ADV_SCHED_GET_VA_CAPS   (0x00801806): 192 B
//       vaBitCount@0, pdeCoverageBitCount@4, bigPageSize@12, dualPageTableSupported@20,
//       idealVRAMPageSize@24, hVASpace@164, vaRangeLo@168, vaSpaceId@176, supportedPageSizeMask@184
//   - NV0080_CTRL_CMD_DMA_INVALIDATE_TLB          (0x0080180c): 8 B    (hVASpace@0, flags@4)
//   - NV0080_CTRL_CMD_DMA_GET_CAPS                (0x0080180d): 12 B   (capsTblSize@0, capsTbl[8]@4)
//   - NV2080_CTRL_CMD_DMA_INVALIDATE_TLB          (0x20802502): 16 B   (hVASpace@12)
//   - NV2080_CTRL_CMD_DMA_GET_INFO                (0x20802503): 2052 B (dmaInfoTblSize@0, entries[256]@4).
//
// Stack-safe: uses caller-owned NVGa107DmaInfoWorkspace610 for the 2052-byte
// DMA_GET_INFO payload so macOS kernel stack frames stay small.
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_MMU_TLB610_HPP
#define NV_GA107_MMU_TLB610_HPP

#include "NVGspRmBootstrap610.hpp"

// Verified 610.57.04 NV0080 / NV2080 DMA & MMU RM_CONTROL command IDs.
#define NV0080_CTRL_CMD_DMA_FLUSH_610                    0x00801805u
#define NV0080_CTRL_CMD_DMA_ADV_SCHED_GET_VA_CAPS_610    0x00801806u
#define NV0080_CTRL_CMD_DMA_INVALIDATE_TLB_610           0x0080180cu
#define NV0080_CTRL_CMD_DMA_GET_CAPS_610                 0x0080180du
#define NV2080_CTRL_CMD_DMA_INVALIDATE_TLB_610           0x20802502u
#define NV2080_CTRL_CMD_DMA_GET_INFO_610                 0x20802503u

// Verified LP64 wire payload sizes.
#define NV_GA107_DMA_FLUSH_PARAMS_BYTES                  4u
#define NV_GA107_DMA_VA_CAPS_PARAMS_BYTES                192u
#define NV_GA107_DMA_INV_TLB_DEV_PARAMS_BYTES            8u
#define NV_GA107_DMA_GET_CAPS_PARAMS_BYTES               12u
#define NV_GA107_DMA_CAPS_TBL_BYTES                      8u
#define NV_GA107_DMA_INV_TLB_SUBDEV_PARAMS_BYTES         16u
#define NV_GA107_DMA_GET_INFO_PARAMS_BYTES               2052u

// Verified NV0080_CTRL_DMA_FLUSH targetUnit flags.
#define NV_GA107_DMA_FLUSH_UNIT_L2                       (1u << 0)
#define NV_GA107_DMA_FLUSH_UNIT_COMPTAG                  (1u << 1)
#define NV_GA107_DMA_FLUSH_UNIT_FB                       (1u << 2)
#define NV_GA107_DMA_FLUSH_UNIT_L2_INV_SYSMEM            (1u << 3)
#define NV_GA107_DMA_FLUSH_UNIT_L2_INV_PEERMEM           (2u << 3)
#define NV_GA107_DMA_FLUSH_UNIT_VALID_MASK               0x0000001fu

#define NV_GA107_DMA_INFO_INDEX_SYS_ADDR_SIZE            0u

// Off-stack workspace for 2052-byte NV2080_CTRL_DMA_GET_INFO_PARAMS.
struct NVGa107DmaInfoWorkspace610 {
    unsigned char inBuf[NV_GA107_DMA_GET_INFO_PARAMS_BYTES];
    unsigned char outBuf[NV_GA107_DMA_GET_INFO_PARAMS_BYTES];
};

struct NVGa107MmuVaCaps610 {
    NVU32 vaBitCount;
    NVU32 pdeCoverageBitCount;
    NVU32 bigPageSize;
    NVU32 idealVramPageSize;
    bool dualPageTableSupported;
    NVGspWprU64 vaRangeLo;
    NVU32 vaSpaceId;
    NVGspWprU64 supportedPageSizeMask;
    bool valid;
};

struct NVGa107DmaCaps610 {
    unsigned char capsTbl[NV_GA107_DMA_CAPS_TBL_BYTES];
    bool valid;
};

// Lightweight device-level L2 / COMPTAG / FB flush (0x00801805, 4 B, targets hDevice).
static inline NVGspRm610Status nvGa107DmaFlushDevice610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, NVU32 targetUnitFlags,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !core || !core->rootAllocated || !core->deviceAllocated ||
        !targetUnitFlags || (targetUnitFlags & ~NV_GA107_DMA_FLUSH_UNIT_VALID_MASK) != 0u ||
        !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GA107_DMA_FLUSH_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_DMA_FLUSH_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, targetUnitFlags);
    const NVGspRmControl610Request req = {
        core->hClient, core->hDevice, NV0080_CTRL_CMD_DMA_FLUSH_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
}

// Query GPU MMU virtual address capabilities (0x00801806, 192 B, targets hDevice).
static inline NVGspRm610Status nvGa107DmaQueryVaCaps610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, NVU32 hVASpace,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107MmuVaCaps610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->deviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_DMA_VA_CAPS_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_DMA_VA_CAPS_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 164u, hVASpace);
    const NVGspRmControl610Request req = {
        core->hClient, core->hDevice, NV0080_CTRL_CMD_DMA_ADV_SCHED_GET_VA_CAPS_610,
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

    out->vaBitCount = nvGspRm610Get32(outBuf + 0u);
    out->pdeCoverageBitCount = nvGspRm610Get32(outBuf + 4u);
    out->bigPageSize = nvGspRm610Get32(outBuf + 12u);
    out->dualPageTableSupported = (nvGspRm610Get32(outBuf + 20u) != 0u);
    out->idealVramPageSize = nvGspRm610Get32(outBuf + 24u);
    out->vaRangeLo = static_cast<NVGspWprU64>(nvGspRm610Get32(outBuf + 168u)) |
                     (static_cast<NVGspWprU64>(nvGspRm610Get32(outBuf + 172u)) << 32);
    out->vaSpaceId = nvGspRm610Get32(outBuf + 176u);
    out->supportedPageSizeMask = static_cast<NVGspWprU64>(nvGspRm610Get32(outBuf + 184u)) |
                                 (static_cast<NVGspWprU64>(nvGspRm610Get32(outBuf + 188u)) << 32);
    if (out->vaBitCount < 40u || out->vaBitCount > 64u || out->bigPageSize < 4096u)
        return NV_GSP_RM610_ERR_WIRE_FORMAT;
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Device-level GPU MMU TLB invalidation for hVASpace or ALL VA spaces (0x0080180c, 8 B).
static inline NVGspRm610Status nvGa107DmaInvalidateTlbDevice610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    NVU32 hVASpace, bool invalidateAll,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !core || !core->rootAllocated || !core->deviceAllocated ||
        (!hVASpace && !invalidateAll) ||
        !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GA107_DMA_INV_TLB_DEV_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_DMA_INV_TLB_DEV_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, hVASpace);
    nvGspRm610Put32(inBuf + 4u, invalidateAll ? 1u : 0u);
    const NVGspRmControl610Request req = {
        core->hClient, core->hDevice, NV0080_CTRL_CMD_DMA_INVALIDATE_TLB_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
}

// Query 8-byte device DMA capabilities table (0x0080180d, 12 B).
static inline NVGspRm610Status nvGa107DmaGetCaps610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107DmaCaps610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->deviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_DMA_GET_CAPS_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_DMA_GET_CAPS_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, NV_GA107_DMA_CAPS_TBL_BYTES);
    const NVGspRmControl610Request req = {
        core->hClient, core->hDevice, NV0080_CTRL_CMD_DMA_GET_CAPS_610,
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
    for (NVU32 i = 0u; i < NV_GA107_DMA_CAPS_TBL_BYTES; ++i) out->capsTbl[i] = outBuf[4u + i];
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Subdevice-level GMMU TLB invalidation for a specific hVASpace (0x20802502, 16 B).
static inline NVGspRm610Status nvGa107DmaInvalidateTlbSubdevice610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, NVU32 hVASpace,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated || !hVASpace ||
        !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GA107_DMA_INV_TLB_SUBDEV_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_DMA_INV_TLB_SUBDEV_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 12u, hVASpace);
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_DMA_INVALIDATE_TLB_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
}

// Query GPU system DMA physical address width in bits (0x20802503, 2052 B, off-stack workspace).
static inline NVGspRm610Status nvGa107DmaQuerySystemAddressBits610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107DmaInfoWorkspace610 *dmaWs, NVU32 *sysAddrBitsOut)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !dmaWs || !sysAddrBitsOut)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *sysAddrBitsOut = 0u;

    *dmaWs = {};
    nvGspRm610Put32(dmaWs->inBuf + 0u, 1u); // dmaInfoTblSize = 1
    nvGspRm610Put32(dmaWs->inBuf + 4u, NV_GA107_DMA_INFO_INDEX_SYS_ADDR_SIZE);
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_DMA_GET_INFO_610,
        NV_GSP_RM_RPC_FLAGS_NONE, dmaWs->inBuf, sizeof(dmaWs->inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    const auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, dmaWs->outBuf, sizeof(dmaWs->outBuf), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(dmaWs->outBuf)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    const NVU32 bits = nvGspRm610Get32(dmaWs->outBuf + 8u); // dmaInfoTbl[0].data @ +8
    if (bits < 32u || bits > 64u) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    *sysAddrBitsOut = bits;
    return NV_GSP_RM610_OK;
}

#endif // NV_GA107_MMU_TLB610_HPP
