// SPDX-License-Identifier: MIT
// GA107 610.57.04 Sparse GPU Virtual Address Space (`FERMI_VASPACE_A = 0x90F1`,
// `ctrl90f1.h`) Page-Table Reserve/Release & VAS Heap Telemetry + Per-Channel
// MMU Replayable Fault Method Buffer & Work-Submit-Token Notifier Index
// (`VOLTA/AMPERE_CHANNEL_GPFIFO_A`, `ctrlc36f.h`) over RM_CONTROL (fn = 2).
//
// All command IDs, LP64 struct sizes, and field offsets verified directly
// against reference/open-gpu-kernel-modules using Clang
// `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - NV90F1_CTRL_CMD_VASPACE_RESERVE_ENTRIES          (0x90f10103): 32 B
//       hSubDevice@0, subDeviceId@4, pageSize@8, virtAddrLo@16, virtAddrHi@24
//   - NV90F1_CTRL_CMD_VASPACE_RELEASE_ENTRIES          (0x90f10104): 32 B
//   - NV90F1_CTRL_CMD_VASPACE_GET_HOST_RM_MANAGED_SIZE (0x90f10107): 16 B
//       hSubDevice@0, subDeviceId@4, requiredVaRange@8 (in MiB)
//   - NV90F1_CTRL_CMD_VASPACE_GET_VAS_HEAP_INFO        (0x90f10108): 56 B
//       hSubDevice@0, subDeviceId@4, bytesFree@8, bytesTotal@16,
//       largestFreeOffset@24, largestFreeSize@32, usableBytesFree@40, numFreeBlocks@48
//   - NVC36F_CTRL_CMD_GPFIFO_UPDATE_FAULT_METHOD_BUFFER        (0xc36f0109): 16 B
//       bar2Addr[2]@0
//   - NVC36F_CTRL_CMD_GPFIFO_SET_WORK_SUBMIT_TOKEN_NOTIF_INDEX (0xc36f010a): 4 B
//       index@0.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_VASPACE_FAULT610_HPP
#define NV_GA107_VASPACE_FAULT610_HPP

#include "NVGspRmBootstrap610.hpp"

// Verified 610.57.04 NV90F1 & NVC36F RM_CONTROL command IDs.
#define NV90F1_CTRL_CMD_VASPACE_RESERVE_ENTRIES_610             0x90f10103u
#define NV90F1_CTRL_CMD_VASPACE_RELEASE_ENTRIES_610             0x90f10104u
#define NV90F1_CTRL_CMD_VASPACE_GET_HOST_RM_MANAGED_SIZE_610    0x90f10107u
#define NV90F1_CTRL_CMD_VASPACE_GET_VAS_HEAP_INFO_610           0x90f10108u

#define NVC36F_CTRL_CMD_GPFIFO_UPDATE_FAULT_METHOD_BUFFER_610   0xc36f0109u
#define NVC36F_CTRL_CMD_GPFIFO_SET_WST_NOTIF_INDEX_610          0xc36f010au

// Verified LP64 wire payload sizes.
#define NV_GA107_VAS_RESERVE_PARAMS_BYTES                       32u
#define NV_GA107_VAS_HOST_RM_SIZE_PARAMS_BYTES                  16u
#define NV_GA107_VAS_HEAP_INFO_PARAMS_BYTES                     56u
#define NV_GA107_FAULT_METHOD_BUF_PARAMS_BYTES                  16u
#define NV_GA107_WST_NOTIF_INDEX_PARAMS_BYTES                   4u

// Ampere GA107 supported sparse VA page sizes & 49-bit VA ceiling.
#define NV_GA107_VAS_PAGE_4K                                    (4096ull)
#define NV_GA107_VAS_PAGE_64K                                   (65536ull)
#define NV_GA107_VAS_PAGE_2M                                    (2ull * 1024ull * 1024ull)
#define NV_GA107_VAS_PAGE_512M                                  (512ull * 1024ull * 1024ull)
#define NV_GA107_VAS_MAX_VA_49                                  ((1ull << 49) - 1ull)
#define NV_GA107_WST_NOTIF_INDEX_MAX                            63u

struct NVGa107VasHeapInfo610 {
    NVGspWprU64 bytesFree;
    NVGspWprU64 bytesTotal;
    NVGspWprU64 largestFreeOffset;
    NVGspWprU64 largestFreeSize;
    NVGspWprU64 usableBytesFree;
    NVU32 numFreeBlocks;
    bool valid;
};

static inline void nvGa107VasPut64(unsigned char *p, NVGspWprU64 v)
{
    nvGspRm610Put32(p + 0u, static_cast<NVU32>(v & 0xffffffffull));
    nvGspRm610Put32(p + 4u, static_cast<NVU32>(v >> 32));
}

static inline NVGspWprU64 nvGa107VasGet64(const unsigned char *p)
{
    return static_cast<NVGspWprU64>(nvGspRm610Get32(p + 0u)) |
           (static_cast<NVGspWprU64>(nvGspRm610Get32(p + 4u)) << 32);
}

static inline bool nvGa107VasPageRangeValid(
    NVGspWprU64 pageSize, NVGspWprU64 virtAddrLo, NVGspWprU64 virtAddrHi)
{
    if (pageSize != NV_GA107_VAS_PAGE_4K && pageSize != NV_GA107_VAS_PAGE_64K &&
        pageSize != NV_GA107_VAS_PAGE_2M && pageSize != NV_GA107_VAS_PAGE_512M)
        return false;
    if (virtAddrLo > virtAddrHi || virtAddrHi > NV_GA107_VAS_MAX_VA_49)
        return false;
    if ((virtAddrLo & (pageSize - 1ull)) != 0ull)
        return false;
    if (((virtAddrHi + 1ull) & (pageSize - 1ull)) != 0ull)
        return false;
    return true;
}

static inline NVGspRm610Status nvGa107VaspaceEntriesOp610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, NVU32 hVaspace,
    NVU32 cmd, NVGspWprU64 pageSize, NVGspWprU64 virtAddrLo, NVGspWprU64 virtAddrHi,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !hVaspace || !nvGa107VasPageRangeValid(pageSize, virtAddrLo, virtAddrHi) ||
        !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GA107_VAS_RESERVE_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_VAS_RESERVE_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, core->hSubdevice);
    nvGa107VasPut64(inBuf + 8u, pageSize);
    nvGa107VasPut64(inBuf + 16u, virtAddrLo);
    nvGa107VasPut64(inBuf + 24u, virtAddrHi);

    const NVGspRmControl610Request req = {
        core->hClient, hVaspace, cmd, NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
}

// Reserve sparse GPU page-table entries across [virtAddrLo, virtAddrHi] (0x90f10103, 32 B).
static inline NVGspRm610Status nvGa107VaspaceReserveEntries610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, NVU32 hVaspace,
    NVGspWprU64 pageSize, NVGspWprU64 virtAddrLo, NVGspWprU64 virtAddrHi,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    return nvGa107VaspaceEntriesOp610(
        session, core, hVaspace, NV90F1_CTRL_CMD_VASPACE_RESERVE_ENTRIES_610,
        pageSize, virtAddrLo, virtAddrHi, io, timing, budget, shared, sharedCapacity, ws);
}

// Release/unlock sparse GPU page-table entries across [virtAddrLo, virtAddrHi] (0x90f10104, 32 B).
static inline NVGspRm610Status nvGa107VaspaceReleaseEntries610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, NVU32 hVaspace,
    NVGspWprU64 pageSize, NVGspWprU64 virtAddrLo, NVGspWprU64 virtAddrHi,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    return nvGa107VaspaceEntriesOp610(
        session, core, hVaspace, NV90F1_CTRL_CMD_VASPACE_RELEASE_ENTRIES_610,
        pageSize, virtAddrLo, virtAddrHi, io, timing, budget, shared, sharedCapacity, ws);
}

// Query extra VA range (MiB) required by Host RM (0x90f10107, 16 B).
static inline NVGspRm610Status nvGa107VaspaceQueryHostRmManagedSize610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, NVU32 hVaspace,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGspWprU64 *requiredVaRangeMiBOut)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !hVaspace || !io || !timing || !budget || !shared || !ws || !requiredVaRangeMiBOut)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *requiredVaRangeMiBOut = 0ull;

    unsigned char inBuf[NV_GA107_VAS_HOST_RM_SIZE_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_VAS_HOST_RM_SIZE_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, core->hSubdevice);
    const NVGspRmControl610Request req = {
        core->hClient, hVaspace, NV90F1_CTRL_CMD_VASPACE_GET_HOST_RM_MANAGED_SIZE_610,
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
    *requiredVaRangeMiBOut = nvGa107VasGet64(outBuf + 8u);
    return NV_GSP_RM610_OK;
}

// Query live GPU VASpace heap telemetry (0x90f10108, 56 B).
static inline NVGspRm610Status nvGa107VaspaceQueryHeapInfo610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, NVU32 hVaspace,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107VasHeapInfo610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !hVaspace || !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_VAS_HEAP_INFO_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_VAS_HEAP_INFO_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, core->hSubdevice);
    const NVGspRmControl610Request req = {
        core->hClient, hVaspace, NV90F1_CTRL_CMD_VASPACE_GET_VAS_HEAP_INFO_610,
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

    out->bytesFree         = nvGa107VasGet64(outBuf + 8u);
    out->bytesTotal        = nvGa107VasGet64(outBuf + 16u);
    out->largestFreeOffset = nvGa107VasGet64(outBuf + 24u);
    out->largestFreeSize   = nvGa107VasGet64(outBuf + 32u);
    out->usableBytesFree   = nvGa107VasGet64(outBuf + 40u);
    out->numFreeBlocks     = nvGspRm610Get32(outBuf + 48u);

    if (!out->bytesTotal || out->bytesFree > out->bytesTotal ||
        out->usableBytesFree > out->bytesFree || out->largestFreeSize > out->bytesFree)
        return NV_GSP_RM610_ERR_WIRE_FORMAT;
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Bind per-channel BAR2 MMU fault replay method buffer(s) (0xc36f0109, 16 B).
static inline NVGspRm610Status nvGa107ChannelUpdateFaultMethodBuffer610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, NVU32 hChannel,
    NVGspWprU64 bar2Runqueue0Addr, NVGspWprU64 bar2Runqueue1Addr,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !core || !core->rootAllocated || !hChannel ||
        !bar2Runqueue0Addr || (bar2Runqueue0Addr & 0xfffu) != 0ull ||
        (bar2Runqueue1Addr != 0ull && (bar2Runqueue1Addr & 0xfffu) != 0ull) ||
        !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GA107_FAULT_METHOD_BUF_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_FAULT_METHOD_BUF_PARAMS_BYTES] = {};
    nvGa107VasPut64(inBuf + 0u, bar2Runqueue0Addr);
    nvGa107VasPut64(inBuf + 8u, bar2Runqueue1Addr);
    const NVGspRmControl610Request req = {
        core->hClient, hChannel, NVC36F_CTRL_CMD_GPFIFO_UPDATE_FAULT_METHOD_BUFFER_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
}

// Configure channel doorbell work-submit-token notifier slot (0xc36f010a, 4 B; forbids slot 0 RC overwrite!).
static inline NVGspRm610Status nvGa107ChannelSetWorkSubmitTokenNotifIndex610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, NVU32 hChannel,
    NVU32 notifIndex,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !core || !core->rootAllocated || !hChannel ||
        notifIndex == 0u || notifIndex > NV_GA107_WST_NOTIF_INDEX_MAX ||
        !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GA107_WST_NOTIF_INDEX_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_WST_NOTIF_INDEX_PARAMS_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, notifIndex);
    const NVGspRmControl610Request req = {
        core->hClient, hChannel, NVC36F_CTRL_CMD_GPFIFO_SET_WST_NOTIF_INDEX_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
}

#endif // NV_GA107_VASPACE_FAULT610_HPP
