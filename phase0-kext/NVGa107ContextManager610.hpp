// SPDX-License-Identifier: MIT
// GA107 Multi-Client Isolated GPU Context Manager (up to 8 concurrent macOS
// processes):
//   - Partitioned, collision-free RM handle namespaces per client context (0..7)
//   - Per-context isolated 40-bit GPU Virtual Address Space (NVGa107GpuVaAllocator610)
//   - Shared global GDDR6 VRAM pool (NVGa107VramAllocator610) with per-client
//     hard VRAM quota enforcement so one app cannot starve other clients
//   - Per-context fault/quarantine isolation: a GPU hang in Context A NEVER
//     interrupts Context B, and Context A's quarantined VRAM/VA stays pinned
//     across destroy until explicit hardware RC recovery lifts it!
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_CONTEXT_MANAGER610_HPP
#define NV_GA107_CONTEXT_MANAGER610_HPP

#include "NVGa107GpuVaAllocator610.hpp"
#include "NVGa107VramAllocator610.hpp"

#define NV_GA107_CTX_MGR_MAX_CLIENTS              8u
#define NV_GA107_CTX_MAX_BUFFERS                  16u
#define NV_GA107_CTX_HANDLE_PREFIX                0xc2000000u

enum NVGa107CtxMgrStatus610 : NVU32 {
    NV_CTXMGR610_OK               = 0u,
    NV_CTXMGR610_ERR_ARGUMENT     = 1u,
    NV_CTXMGR610_ERR_STATE        = 2u,
    NV_CTXMGR610_ERR_FULL         = 3u,
    NV_CTXMGR610_ERR_NOT_FOUND    = 4u,
    NV_CTXMGR610_ERR_QUOTA        = 5u,
    NV_CTXMGR610_ERR_NO_SPACE     = 6u,
    NV_CTXMGR610_ERR_QUARANTINED  = 7u
};

struct NVGa107ClientHandleSpace610 {
    NVU32 hClient;
    NVU32 hDevice;
    NVU32 hSubdevice;
    NVU32 hVaspace;
    NVU32 hVirtualMem;
    NVU32 hCopyTsg;
    NVU32 hComputeTsg;
    NVU32 h3dTsg;
    NVU32 nextMemHandle;
};

struct NVGa107ClientAllocation610 {
    bool active;
    bool isVram;
    bool quarantined;
    NVGa107GpuVaZone610 zone;
    NVU32 hMemory;
    NVGspWprU64 gpuVa;
    NVGspWprU64 fbBase; // non-zero only when isVram == true (kernel-private!)
    NVGspWprU64 bytes;
};

struct NVGa107ClientContext610 {
    bool active;
    bool faulted;
    NVU32 clientId; // 0..7
    NVU32 processId;
    NVGspWprU64 vramQuotaBytes;
    NVGspWprU64 vramUsedBytes;
    NVGspWprU64 vramQuarantinedBytes;
    NVGa107ClientHandleSpace610 handles;
    NVGa107GpuVaAllocator610 gpuVa;
    NVGa107ClientAllocation610 allocs[NV_GA107_CTX_MAX_BUFFERS];
};

struct NVGa107ContextManager610 {
    bool initialized;
    NVGa107VramAllocator610 *globalVram;
    NVGspWprU64 defaultClientVramQuotaBytes;
    NVU32 activeClientCount;
    NVGa107ClientContext610 clients[NV_GA107_CTX_MGR_MAX_CLIENTS];
};

// Derive guaranteed collision-free RM handle namespace for context slot 0..7.
static inline NVGa107ClientHandleSpace610 nvGa107MakeClientHandles610(NVU32 clientSlot)
{
    const NVU32 base = NV_GA107_CTX_HANDLE_PREFIX | ((clientSlot & 0x7fu) << 16);
    NVGa107ClientHandleSpace610 h = {};
    h.hClient       = base | 0x0001u;
    h.hDevice       = base | 0x0002u;
    h.hSubdevice    = base | 0x0003u;
    h.hVaspace      = base | 0x0004u;
    h.hVirtualMem   = base | 0x0005u;
    h.hCopyTsg      = base | 0x0010u;
    h.hComputeTsg   = base | 0x0020u;
    h.h3dTsg        = base | 0x0030u;
    h.nextMemHandle = base | 0x1000u;
    return h;
}

static inline NVGa107CtxMgrStatus610 nvGa107CtxMgrInit610(
    NVGa107ContextManager610 *mgr,
    NVGa107VramAllocator610 *globalVram,
    NVGspWprU64 defaultClientVramQuotaBytes)
{
    if (!mgr || !globalVram || !globalVram->initialized || !defaultClientVramQuotaBytes)
        return NV_CTXMGR610_ERR_ARGUMENT;
    *mgr = {};
    mgr->globalVram = globalVram;
    mgr->defaultClientVramQuotaBytes = defaultClientVramQuotaBytes;
    mgr->initialized = true;
    return NV_CTXMGR610_OK;
}

// Create a new isolated per-process GPU context with its own 40-bit VA space & RM handles.
static inline NVGa107CtxMgrStatus610 nvGa107CtxMgrCreateContext610(
    NVGa107ContextManager610 *mgr,
    NVU32 processId,
    NVGspWprU64 customVramQuotaBytes,
    NVU32 *clientIdOut)
{
    if (!mgr || !clientIdOut || !processId) return NV_CTXMGR610_ERR_ARGUMENT;
    *clientIdOut = NV_GA107_CTX_MGR_MAX_CLIENTS;
    if (!mgr->initialized) return NV_CTXMGR610_ERR_STATE;

    NVU32 slot = NV_GA107_CTX_MGR_MAX_CLIENTS;
    for (NVU32 i = 0u; i < NV_GA107_CTX_MGR_MAX_CLIENTS; ++i) {
        if (!mgr->clients[i].active) { slot = i; break; }
    }
    if (slot >= NV_GA107_CTX_MGR_MAX_CLIENTS) return NV_CTXMGR610_ERR_FULL;

    auto &c = mgr->clients[slot];
    c = {};
    if (nvGa107GpuVaInit610(&c.gpuVa) != NV_GPUVA610_OK) return NV_CTXMGR610_ERR_STATE;
    c.active = true;
    c.clientId = slot;
    c.processId = processId;
    c.vramQuotaBytes = customVramQuotaBytes ? customVramQuotaBytes : mgr->defaultClientVramQuotaBytes;
    c.handles = nvGa107MakeClientHandles610(slot);
    ++mgr->activeClientCount;
    *clientIdOut = slot;
    return NV_CTXMGR610_OK;
}

// Allocate isolated 40-bit GPU VA (+ optional physical GDDR6 VRAM backed by globalVram
// subject to per-client quota!) for a client context.
static inline NVGa107CtxMgrStatus610 nvGa107CtxMgrAllocBuffer610(
    NVGa107ContextManager610 *mgr,
    NVU32 clientId,
    bool allocateVram,
    NVGa107GpuVaZone610 zone,
    NVGspWprU64 requestedBytes,
    NVGspWprU64 alignmentBytes,
    NVU32 *bufIdxOut,
    NVGspWprU64 *gpuVaOut)
{
    if (!mgr || !bufIdxOut || !gpuVaOut || !requestedBytes) return NV_CTXMGR610_ERR_ARGUMENT;
    *bufIdxOut = NV_GA107_CTX_MAX_BUFFERS;
    *gpuVaOut = 0ull;
    if (!mgr->initialized) return NV_CTXMGR610_ERR_STATE;
    if (clientId >= NV_GA107_CTX_MGR_MAX_CLIENTS || !mgr->clients[clientId].active)
        return NV_CTXMGR610_ERR_NOT_FOUND;

    auto &c = mgr->clients[clientId];
    if (c.faulted) return NV_CTXMGR610_ERR_QUARANTINED;

    NVU32 bIdx = NV_GA107_CTX_MAX_BUFFERS;
    for (NVU32 i = 0u; i < NV_GA107_CTX_MAX_BUFFERS; ++i) {
        if (!c.allocs[i].active) { bIdx = i; break; }
    }
    if (bIdx >= NV_GA107_CTX_MAX_BUFFERS) return NV_CTXMGR610_ERR_FULL;

    const NVGspWprU64 alignedReq = (requestedBytes + 0xffffull) & ~0xffffull;
    if (allocateVram) {
        if (c.vramUsedBytes + c.vramQuarantinedBytes > c.vramQuotaBytes ||
            alignedReq > c.vramQuotaBytes - (c.vramUsedBytes + c.vramQuarantinedBytes))
            return NV_CTXMGR610_ERR_QUOTA;
    }

    NVGspWprU64 va = 0ull, vaBytes = 0ull;
    const auto vaSt = nvGa107GpuVaAlloc610(&c.gpuVa, zone, alignedReq, alignmentBytes, &va, &vaBytes);
    if (vaSt != NV_GPUVA610_OK) return NV_CTXMGR610_ERR_NO_SPACE;

    NVGspWprU64 fbBase = 0ull, fbBytes = 0ull;
    if (allocateVram) {
        const auto vSt = nvGa107VramAllocBlock610(mgr->globalVram, vaBytes, alignmentBytes, &fbBase, &fbBytes);
        if (vSt != NV_VRAM610_OK) {
            (void)nvGa107GpuVaFree610(&c.gpuVa, va);
            return NV_CTXMGR610_ERR_NO_SPACE;
        }
        c.vramUsedBytes += fbBytes;
    }

    c.allocs[bIdx] = {
        true, allocateVram, false, zone,
        c.handles.nextMemHandle++, va, fbBase, allocateVram ? fbBytes : vaBytes
    };
    *bufIdxOut = bIdx;
    *gpuVaOut = va;
    return NV_CTXMGR610_OK;
}

// Free one client buffer; refuses quarantined allocations (fail-closed!).
static inline NVGa107CtxMgrStatus610 nvGa107CtxMgrFreeBuffer610(
    NVGa107ContextManager610 *mgr, NVU32 clientId, NVU32 bufIdx)
{
    if (!mgr) return NV_CTXMGR610_ERR_ARGUMENT;
    if (!mgr->initialized) return NV_CTXMGR610_ERR_STATE;
    if (clientId >= NV_GA107_CTX_MGR_MAX_CLIENTS || !mgr->clients[clientId].active ||
        bufIdx >= NV_GA107_CTX_MAX_BUFFERS || !mgr->clients[clientId].allocs[bufIdx].active)
        return NV_CTXMGR610_ERR_NOT_FOUND;

    auto &c = mgr->clients[clientId];
    auto &a = c.allocs[bufIdx];
    if (a.quarantined) return NV_CTXMGR610_ERR_QUARANTINED;

    if (a.isVram) {
        if (nvGa107VramFreeBlock610(mgr->globalVram, a.fbBase) != NV_VRAM610_OK)
            return NV_CTXMGR610_ERR_QUARANTINED;
        c.vramUsedBytes -= a.bytes;
    }
    (void)nvGa107GpuVaFree610(&c.gpuVa, a.gpuVa);
    a = {};
    return NV_CTXMGR610_OK;
}

// Isolate a faulted process context (e.g. MMU fault or GPU hang): marks ONLY this
// context faulted and quarantines its active VRAM & GPU VA blocks while leaving
// all other client contexts 100% healthy and running!
static inline NVGa107CtxMgrStatus610 nvGa107CtxMgrQuarantineContext610(
    NVGa107ContextManager610 *mgr, NVU32 clientId)
{
    if (!mgr) return NV_CTXMGR610_ERR_ARGUMENT;
    if (!mgr->initialized) return NV_CTXMGR610_ERR_STATE;
    if (clientId >= NV_GA107_CTX_MGR_MAX_CLIENTS || !mgr->clients[clientId].active)
        return NV_CTXMGR610_ERR_NOT_FOUND;

    auto &c = mgr->clients[clientId];
    c.faulted = true;
    for (NVU32 i = 0u; i < NV_GA107_CTX_MAX_BUFFERS; ++i) {
        auto &a = c.allocs[i];
        if (!a.active || a.quarantined) continue;
        a.quarantined = true;
        (void)nvGa107GpuVaQuarantine610(&c.gpuVa, a.gpuVa);
        if (a.isVram) {
            (void)nvGa107VramQuarantineBlock610(mgr->globalVram, a.fbBase);
            c.vramUsedBytes -= a.bytes;
            c.vramQuarantinedBytes += a.bytes;
        }
    }
    return NV_CTXMGR610_OK;
}

// Lift quarantine on a single client context ONLY AFTER hardware RC STOP_CHANNEL +
// RESET_CHANNEL confirmed eviction for that client!
static inline NVGa107CtxMgrStatus610 nvGa107CtxMgrRecoverContext610(
    NVGa107ContextManager610 *mgr, NVU32 clientId)
{
    if (!mgr) return NV_CTXMGR610_ERR_ARGUMENT;
    if (!mgr->initialized) return NV_CTXMGR610_ERR_STATE;
    if (clientId >= NV_GA107_CTX_MGR_MAX_CLIENTS || !mgr->clients[clientId].active)
        return NV_CTXMGR610_ERR_NOT_FOUND;

    auto &c = mgr->clients[clientId];
    for (NVU32 i = 0u; i < NV_GA107_CTX_MAX_BUFFERS; ++i) {
        auto &a = c.allocs[i];
        if (!a.active || !a.quarantined) continue;
        a.quarantined = false;
        (void)nvGa107GpuVaUnquarantine610(&c.gpuVa, a.gpuVa);
        if (a.isVram) {
            (void)nvGa107VramUnquarantineBlock610(mgr->globalVram, a.fbBase);
            c.vramQuarantinedBytes -= a.bytes;
            c.vramUsedBytes += a.bytes;
        }
    }
    c.faulted = false;
    return NV_CTXMGR610_OK;
}

// Destroy a client context on process exit: frees all non-quarantined buffers.
// If any buffer remains quarantined, refuses to release the context slot so
// pinned hardware resources are never leaked/reused prematurely!
static inline NVGa107CtxMgrStatus610 nvGa107CtxMgrDestroyContext610(
    NVGa107ContextManager610 *mgr, NVU32 clientId)
{
    if (!mgr) return NV_CTXMGR610_ERR_ARGUMENT;
    if (!mgr->initialized) return NV_CTXMGR610_ERR_STATE;
    if (clientId >= NV_GA107_CTX_MGR_MAX_CLIENTS || !mgr->clients[clientId].active)
        return NV_CTXMGR610_ERR_NOT_FOUND;

    auto &c = mgr->clients[clientId];
    bool anyPinned = false;
    for (NVU32 i = 0u; i < NV_GA107_CTX_MAX_BUFFERS; ++i) {
        if (!c.allocs[i].active) continue;
        if (c.allocs[i].quarantined) {
            anyPinned = true;
            continue;
        }
        (void)nvGa107CtxMgrFreeBuffer610(mgr, clientId, i);
    }
    if (anyPinned || c.faulted) return NV_CTXMGR610_ERR_QUARANTINED;

    c = {};
    --mgr->activeClientCount;
    return NV_CTXMGR610_OK;
}

#endif // NV_GA107_CONTEXT_MANAGER610_HPP
