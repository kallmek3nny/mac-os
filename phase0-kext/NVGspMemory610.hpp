// SPDX-License-Identifier: MIT
// GA107 610.57.04 GPU Memory Registration (NV_VGPU_MSG_FUNCTION_ALLOC_MEMORY = 4,
// NV01_MEMORY_LIST_SYSTEM = 0x81 / NV01_MEMORY_LIST_FBMEM = 0x82), Virtual VA
// Context (NV01_MEMORY_VIRTUAL = 0x70), and atomic MAP/UNMAP_MEMORY_DMA helpers.
//
// Clang -target x86_64-pc-linux-gnu -Xclang -fdump-record-layouts verified
// against reference/open-gpu-kernel-modules (610.57.04):
//   rpc_global_enums.h:14         -> NV_VGPU_MSG_FUNCTION_ALLOC_MEMORY = 4
//   class/cl0070.h:32,66-70       -> NV01_MEMORY_VIRTUAL = 0x70,
//     NV_MEMORY_VIRTUAL_ALLOCATION_PARAMS: sizeof=24, align=8
//       offset=+0 (u64), limit=+8 (u64), hVASpace=+16 (u32)
//   class/cl84a0.h:45,47          -> NV01_MEMORY_LIST_SYSTEM = 0x81,
//                                    NV01_MEMORY_LIST_FBMEM  = 0x82
//   nvos.h:192-204                -> NVOS02_FLAGS_{PHYSICALITY,LOCATION,COHERENCY}
//   g_rpc-structures.h:71-83 + sdk-structures.h:209-218 + rpc.c:2273-2328,3441-3484:
//     rpc_alloc_memory_v13_01: sizeof=56, align=8
//       hClient=+0, hDevice=+4, hMemory=+8, hClass=+12, flags=+16,
//       pteAdjust=+20, format=+24, length=+32 (u64), pageCount=+40 (u32),
//       pteDesc=+48 (u32 bitfield: idr[1:0], reserved1[15:2], length[31:16]),
//       pteDesc.pte_pde[]=+56 (u64[pteCount], each = physAddr >> 12).
//
// Dependency-free: no IOKit headers, no heap allocation, no direct MMIO.

#ifndef NV_GSP_MEMORY610_HPP
#define NV_GSP_MEMORY610_HPP

#include "NVGspCeChannel610.hpp"

// 610.57.04 RM class IDs (NV_GSP_RPC610_FN_ALLOC_MEMORY = 4u comes from NVGspCeChannel610.hpp).
#define NV_GSP_RM_CLASS_NV01_MEMORY_VIRTUAL       0x00000070u
#define NV_GSP_RM_CLASS_MEMORY_LIST_SYSTEM        0x00000081u
#define NV_GSP_RM_CLASS_MEMORY_LIST_FBMEM         0x00000082u

// Clang LP64-verified wire sizes.
#define NV_GSP_RM_ALLOC_MEMORY_HDR_BYTES          56u
#define NV_GSP_RM_VIRTUAL_ALLOC_PARAMS_BYTES      24u
#define NV_GSP_RM_PTEDESC_IDR_NONE                0u
#define NV_GSP_RM_PTEDESC_MAX_ENTRIES             0xffffu
#define NV_GSP_RM_PAGE_SHIFT                      12u
#define NV_GSP_RM_PAGE_SIZE                       4096ull

// nvos.h:192-204 NVOS02_FLAGS bitfield values.
#define NV_GSP_OS02_PHYS_CONTIGUOUS               0u
#define NV_GSP_OS02_PHYS_NONCONTIGUOUS            1u
#define NV_GSP_OS02_LOC_PCI                       0u
#define NV_GSP_OS02_LOC_VIDMEM                    2u
#define NV_GSP_OS02_COH_UNCACHED                  0u
#define NV_GSP_OS02_COH_CACHED                    1u
#define NV_GSP_OS02_COH_WRITE_COMBINE             2u

static inline NVU32 nvGspMakeOs02Flags610(bool isVidmem, bool nonContiguous, NVU32 coherency)
{
    const NVU32 phys = (nonContiguous ? NV_GSP_OS02_PHYS_NONCONTIGUOUS : NV_GSP_OS02_PHYS_CONTIGUOUS) << 4;
    const NVU32 loc = (isVidmem ? NV_GSP_OS02_LOC_VIDMEM : NV_GSP_OS02_LOC_PCI) << 8;
    const NVU32 coh = (coherency & 0xfu) << 12;
    return phys | loc | coh;
}

// ---------------------------------------------------------------------------
// 1. Pure wire codecs: ALLOC_MEMORY (fn=4) and NV01_MEMORY_VIRTUAL (0x70)
// ---------------------------------------------------------------------------

struct NVGspAllocMemoryList610Input {
    NVU32 hClient;
    NVU32 hDevice;
    NVU32 hMemory;
    NVU32 hClass;       // NV_GSP_RM_CLASS_MEMORY_LIST_SYSTEM or _FBMEM
    NVU32 flags;        // nvGspMakeOs02Flags610(...)
    NVU32 pteAdjust;    // < 4096
    NVU32 format;       // PTE kind (0 for generic linear pitch)
    NVGspWprU64 length; // byte size > 0
    const NVGspWprU64 *pagePhysAddrs;
    NVU32 pteCount;     // 1 if contiguous, or page count if noncontiguous
};

static inline NVGspRm610Status nvGspBuildAllocMemory610Payload(
    const NVGspAllocMemoryList610Input *in,
    unsigned char *out, NVU32 outCapacity,
    NVU32 *outBytes)
{
    if (!in || !out || !outBytes) return NV_GSP_RM610_ERR_ARGUMENT;
    *outBytes = 0u;
    if (!in->hClient || !in->hDevice || !in->hMemory || !in->length || !in->pagePhysAddrs)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (in->hClass != NV_GSP_RM_CLASS_MEMORY_LIST_SYSTEM &&
        in->hClass != NV_GSP_RM_CLASS_MEMORY_LIST_FBMEM)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (in->pteAdjust >= NV_GSP_RM_PAGE_SIZE)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!in->pteCount || in->pteCount > NV_GSP_RM_PTEDESC_MAX_ENTRIES)
        return NV_GSP_RM610_ERR_ARGUMENT;

    const NVU32 physField = (in->flags >> 4) & 0xfu;
    if (physField == NV_GSP_OS02_PHYS_CONTIGUOUS) {
        if (in->pteCount != 1u) return NV_GSP_RM610_ERR_ARGUMENT;
    } else if (physField == NV_GSP_OS02_PHYS_NONCONTIGUOUS) {
        if (in->length > ~0ull - in->pteAdjust) return NV_GSP_RM610_ERR_ARGUMENT;
        const NVGspWprU64 neededPages = (in->length + in->pteAdjust + NV_GSP_RM_PAGE_SIZE - 1ull) / NV_GSP_RM_PAGE_SIZE;
        if (static_cast<NVGspWprU64>(in->pteCount) < neededPages)
            return NV_GSP_RM610_ERR_ARGUMENT;
    } else {
        return NV_GSP_RM610_ERR_ARGUMENT;
    }

    const NVU32 locField = (in->flags >> 8) & 0xfu;
    if (in->hClass == NV_GSP_RM_CLASS_MEMORY_LIST_SYSTEM && locField != NV_GSP_OS02_LOC_PCI)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (in->hClass == NV_GSP_RM_CLASS_MEMORY_LIST_FBMEM && locField != NV_GSP_OS02_LOC_VIDMEM)
        return NV_GSP_RM610_ERR_ARGUMENT;

    const NVU32 totalBytes = NV_GSP_RM_ALLOC_MEMORY_HDR_BYTES + in->pteCount * 8u;
    if (outCapacity < totalBytes) return NV_GSP_RM610_ERR_SIZE;

    for (NVU32 i = 0u; i < in->pteCount; ++i) {
        if (!in->pagePhysAddrs[i] || (in->pagePhysAddrs[i] & (NV_GSP_RM_PAGE_SIZE - 1ull)) != 0ull)
            return NV_GSP_RM610_ERR_ARGUMENT;
    }

    for (NVU32 i = 0u; i < totalBytes; ++i) out[i] = 0u;
    nvGspRm610Put32(out + 0u, in->hClient);
    nvGspRm610Put32(out + 4u, in->hDevice);
    nvGspRm610Put32(out + 8u, in->hMemory);
    nvGspRm610Put32(out + 12u, in->hClass);
    nvGspRm610Put32(out + 16u, in->flags);
    nvGspRm610Put32(out + 20u, in->pteAdjust);
    nvGspRm610Put32(out + 24u, in->format);
    nvGspRm610Put64(out + 32u, in->length);
    nvGspRm610Put32(out + 40u, in->pteCount);
    // struct pte_desc at +48: idr (bits 1:0) = 0, reserved1 (15:2) = 0, length (31:16) = pteCount.
    nvGspRm610Put32(out + 48u, (NV_GSP_RM_PTEDESC_IDR_NONE & 0x3u) | ((in->pteCount & 0xffffu) << 16));
    for (NVU32 i = 0u; i < in->pteCount; ++i) {
        nvGspRm610Put64(out + NV_GSP_RM_ALLOC_MEMORY_HDR_BYTES + i * 8u,
                        in->pagePhysAddrs[i] >> NV_GSP_RM_PAGE_SHIFT);
    }
    *outBytes = totalBytes;
    return NV_GSP_RM610_OK;
}

static inline void nvGspBuildVirtualMemoryAllocParams610(
    NVGspWprU64 offset, NVGspWprU64 limit, NVU32 hVASpace,
    unsigned char out[NV_GSP_RM_VIRTUAL_ALLOC_PARAMS_BYTES])
{
    for (NVU32 i = 0u; i < NV_GSP_RM_VIRTUAL_ALLOC_PARAMS_BYTES; ++i) out[i] = 0u;
    nvGspRm610Put64(out + 0u, offset);
    nvGspRm610Put64(out + 8u, limit);
    nvGspRm610Put32(out + 16u, hVASpace);
}

static inline bool nvGspParseVirtualMemoryAllocReply610(
    const unsigned char *buf, NVU32 bytes, NVGspWprU64 *outLimit)
{
    if (!buf || !outLimit || bytes < NV_GSP_RM_VIRTUAL_ALLOC_PARAMS_BYTES) return false;
    *outLimit = nvGspRm610Get64(buf + 8u);
    return true;
}

// ---------------------------------------------------------------------------
// 2. Executable 610.57.04 Memory RPCs and atomic GPU VA map/unmap helpers
// ---------------------------------------------------------------------------

static inline NVGspRm610Status nvGspRmAllocMemoryList610(
    NVGspRpc610Session *session,
    const NVGspRpc610Io *io,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    unsigned char *reqBuf, NVU32 reqCapacity,
    NVGspRmBootstrap610Workspace *workspace,
    const NVGspAllocMemoryList610Input *in,
    NVGspRpc610CallResult *outRpc)
{
    if (!session || !io || !timing || !budget || !shared || !reqBuf || !workspace || !in || !outRpc)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!io->allowWrites) return NV_GSP_RM610_DISABLED;

    NVU32 payloadBytes = 0u;
    const auto enc = nvGspBuildAllocMemory610Payload(in, reqBuf, reqCapacity, &payloadBytes);
    if (enc != NV_GSP_RM610_OK) return enc;

    const NVGspRpc610Request rpcReq = {
        NV_GSP_RPC610_FN_ALLOC_MEMORY, reqBuf, payloadBytes, true, false
    };
    const auto st = nvGspRpc610Call(
        session, io, timing, budget, shared, sharedCapacity,
        workspace->txScratch, sizeof(workspace->txScratch),
        workspace->rxScratch, sizeof(workspace->rxScratch),
        &rpcReq, workspace->respBuf, sizeof(workspace->respBuf), outRpc);
    if (st == NV_GSP_RPC610_DISABLED) return NV_GSP_RM610_DISABLED;
    if (st != NV_GSP_RPC610_OK) return NV_GSP_RM610_ERR_RPC_TRANSPORT;
    if (outRpc->rpcResult != 0u) return NV_GSP_RM610_ERR_RM_STATUS;
    return NV_GSP_RM610_OK;
}

static inline NVGspRm610Status nvGspRmAllocVirtualMemory610(
    NVGspRpc610Session *session,
    const NVGspRpc610Io *io,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    NVGspRmBootstrap610Workspace *workspace,
    NVU32 hClient, NVU32 hDevice, NVU32 hVirtualMem, NVU32 hVASpace,
    NVGspWprU64 offset, NVGspWprU64 limit,
    NVGspWprU64 *outLimit,
    NVU32 *outRmStatus,
    NVGspRpc610CallResult *outRpc)
{
    if (!session || !io || !timing || !budget || !shared || !workspace ||
        !hClient || !hDevice || !hVirtualMem || !outRpc)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inParams[NV_GSP_RM_VIRTUAL_ALLOC_PARAMS_BYTES] = {};
    unsigned char outParams[NV_GSP_RM_VIRTUAL_ALLOC_PARAMS_BYTES] = {};
    nvGspBuildVirtualMemoryAllocParams610(offset, limit, hVASpace, inParams);

    const NVGspRmAlloc610Request req = {
        hClient, hDevice, hVirtualMem, NV_GSP_RM_CLASS_NV01_MEMORY_VIRTUAL,
        NV_GSP_RM_RPC_FLAGS_NONE, inParams, sizeof(inParams)
    };
    NVGspRmAlloc610ReplyHeader hdr = {};
    const auto st = nvGspRmAlloc610(
        session, io, timing, budget, shared, sharedCapacity,
        workspace->reqBuf, sizeof(workspace->reqBuf),
        workspace->respBuf, sizeof(workspace->respBuf),
        workspace->txScratch, sizeof(workspace->txScratch),
        workspace->rxScratch, sizeof(workspace->rxScratch),
        &req, outParams, sizeof(outParams), &hdr, outRpc);
    if (outRmStatus) *outRmStatus = hdr.status;
    if (st != NV_GSP_RM610_OK) return st;
    if (outLimit) {
        if (!nvGspParseVirtualMemoryAllocReply610(outParams, sizeof(outParams), outLimit))
            return NV_GSP_RM610_ERR_WIRE_FORMAT;
    }
    return NV_GSP_RM610_OK;
}

struct NVGspGpuMapping610 {
    NVU32 hClient;
    NVU32 hDevice;
    NVU32 hDma;        // hVirtualMem (NV01_MEMORY_VIRTUAL) or hVaspace
    NVU32 hMemory;
    NVGspWprU64 length;
    NVGspWprU64 gpuVa;
    bool memoryAllocated;
    bool dmaMapped;
};

struct NVGspMapToGpuVaResult610 {
    NVGspRm610Status status;
    NVGspRpc610Status lastRpcStatus;
    NVU32 lastRmStatus;
    bool rollbackAttempted;
    bool rollbackSucceeded;
    NVGspGpuMapping610 mapping;
};

// Atomically register a sysmem or vidmem page list with GSP (ALLOC_MEMORY fn=4)
// and map it into hDma (MAP_MEMORY_DMA fn=14). If MAP_MEMORY_DMA fails and the
// session is still healthy, automatically FREEs hMemory so no handle leaks!
static inline NVGspRm610Status nvGspMapMemoryToGpuVa610(
    NVGspRpc610Session *session,
    const NVGspRpc610Io *io,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    unsigned char *allocReqBuf, NVU32 allocReqCapacity,
    NVGspRmBootstrap610Workspace *workspace,
    const NVGspAllocMemoryList610Input *allocIn,
    NVU32 hDma,
    NVU32 mapFlags,
    NVGspWprU64 requestedGpuVa,
    NVGspMapToGpuVaResult610 *out)
{
    if (!out) return NV_GSP_RM610_ERR_ARGUMENT;
    NVGspMapToGpuVaResult610 res = {};
    res.status = NV_GSP_RM610_NOT_ATTEMPTED;

    if (!session || !io || !timing || !budget || !shared || !allocReqBuf || !workspace ||
        !allocIn || !hDma) {
        res.status = NV_GSP_RM610_ERR_ARGUMENT;
        *out = res;
        return res.status;
    }
    if (!session->active || session->faulted) {
        res.status = NV_GSP_RM610_ERR_RPC_TRANSPORT;
        res.lastRpcStatus = session->faulted ? NV_GSP_RPC610_ERR_FAULTED : NV_GSP_RPC610_ERR_SESSION_INACTIVE;
        *out = res;
        return res.status;
    }

    NVGspRpc610CallResult rpcRes = {};
    auto st = nvGspRmAllocMemoryList610(
        session, io, timing, budget, shared, sharedCapacity,
        allocReqBuf, allocReqCapacity, workspace, allocIn, &rpcRes);
    res.lastRpcStatus = rpcRes.status;
    res.lastRmStatus = rpcRes.rpcResult;
    if (st != NV_GSP_RM610_OK) {
        res.status = st;
        *out = res;
        return res.status;
    }

    res.mapping.hClient = allocIn->hClient;
    res.mapping.hDevice = allocIn->hDevice;
    res.mapping.hDma = hDma;
    res.mapping.hMemory = allocIn->hMemory;
    res.mapping.length = allocIn->length;
    res.mapping.memoryAllocated = true;

    const NVGspMapMemoryDma610Request mapIn = {
        allocIn->hClient, allocIn->hDevice, hDma, allocIn->hMemory,
        0ull, allocIn->length, mapFlags, 0u, requestedGpuVa
    };
    NVGspWprU64 mappedGpuVa = 0ull;
    NVU32 mapRmStatus = 0u;
    st = nvGspRmMapMemoryDma610(
        session, io, timing, budget, shared, sharedCapacity,
        workspace, &mapIn, &mappedGpuVa, &mapRmStatus, &rpcRes);
    res.lastRpcStatus = rpcRes.status;
    res.lastRmStatus = mapRmStatus;
    if (st != NV_GSP_RM610_OK) {
        if (!session->faulted) {
            res.rollbackAttempted = true;
            NVU32 freeRm = 0u;
            NVGspRpc610CallResult freeRpc = {};
            const auto fst = nvGspRmFree610(
                session, io, timing, budget, shared, sharedCapacity,
                workspace->reqBuf, sizeof(workspace->reqBuf),
                workspace->respBuf, sizeof(workspace->respBuf),
                workspace->txScratch, sizeof(workspace->txScratch),
                workspace->rxScratch, sizeof(workspace->rxScratch),
                allocIn->hClient, allocIn->hMemory, &freeRm, &freeRpc);
            if (fst == NV_GSP_RM610_OK) {
                res.rollbackSucceeded = true;
                res.mapping.memoryAllocated = false;
            }
        }
        res.status = st;
        *out = res;
        return res.status;
    }

    res.mapping.gpuVa = mappedGpuVa;
    res.mapping.dmaMapped = true;
    res.status = NV_GSP_RM610_OK;
    *out = res;
    return res.status;
}

// Reverse-order GPU memory teardown: UNMAP_MEMORY_DMA -> FREE(hMemory).
static inline NVGspRm610Status nvGspUnmapAndFreeMemory610(
    NVGspRpc610Session *session,
    const NVGspRpc610Io *io,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    NVGspRmBootstrap610Workspace *workspace,
    NVGspGpuMapping610 *mapping,
    NVU32 unmapFlags,
    NVGspRmTeardown610Result *out)
{
    if (!out) return NV_GSP_RM610_ERR_ARGUMENT;
    NVGspRmTeardown610Result res = {};
    res.status = NV_GSP_RM610_NOT_ATTEMPTED;
    if (!session || !io || !timing || !budget || !shared || !workspace || !mapping) {
        res.status = NV_GSP_RM610_ERR_ARGUMENT;
        *out = res;
        return res.status;
    }
    const NVU32 initial = (mapping->dmaMapped ? 1u : 0u) + (mapping->memoryAllocated ? 1u : 0u);
    res.remainingCount = initial;
    if (!initial) { res.status = NV_GSP_RM610_OK; *out = res; return res.status; }
    if (!io->allowWrites) { res.status = NV_GSP_RM610_DISABLED; *out = res; return res.status; }
    if (!session->active || session->faulted) {
        res.status = NV_GSP_RM610_ERR_RPC_TRANSPORT;
        res.lastRpcStatus = session->faulted ? NV_GSP_RPC610_ERR_FAULTED : NV_GSP_RPC610_ERR_SESSION_INACTIVE;
        *out = res;
        return res.status;
    }

    NVGspRm610Status firstErr = NV_GSP_RM610_OK;
    if (mapping->dmaMapped) {
        const NVGspUnmapMemoryDma610Request uIn = {
            mapping->hClient, mapping->hDevice, mapping->hDma, mapping->hMemory,
            unmapFlags, mapping->gpuVa, mapping->length
        };
        NVU32 rmSt = 0u;
        NVGspRpc610CallResult rpcRes = {};
        const auto st = nvGspRmUnmapMemoryDma610(
            session, io, timing, budget, shared, sharedCapacity,
            workspace, &uIn, &rmSt, &rpcRes);
        res.lastRpcStatus = rpcRes.status;
        res.lastRmStatus = rmSt;
        if (st == NV_GSP_RM610_OK) {
            mapping->dmaMapped = false;
            mapping->gpuVa = 0ull;
            ++res.freedCount;
        } else {
            firstErr = st;
        }
    }

    if (mapping->memoryAllocated && !session->faulted) {
        NVU32 rmSt = 0u;
        NVGspRpc610CallResult rpcRes = {};
        const auto st = nvGspRmFree610(
            session, io, timing, budget, shared, sharedCapacity,
            workspace->reqBuf, sizeof(workspace->reqBuf),
            workspace->respBuf, sizeof(workspace->respBuf),
            workspace->txScratch, sizeof(workspace->txScratch),
            workspace->rxScratch, sizeof(workspace->rxScratch),
            mapping->hClient, mapping->hMemory, &rmSt, &rpcRes);
        res.lastRpcStatus = rpcRes.status;
        res.lastRmStatus = rmSt;
        if (st == NV_GSP_RM610_OK) {
            mapping->memoryAllocated = false;
            ++res.freedCount;
        } else if (firstErr == NV_GSP_RM610_OK) {
            firstErr = st;
        }
    }

    res.remainingCount = (mapping->dmaMapped ? 1u : 0u) + (mapping->memoryAllocated ? 1u : 0u);
    res.status = firstErr;
    *out = res;
    return res.status;
}

#endif // NV_GSP_MEMORY610_HPP
