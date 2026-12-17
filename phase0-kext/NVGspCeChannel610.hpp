// SPDX-License-Identifier: MIT
// Post-GSP_INIT_DONE 610.57.04 GA107 Copy-Engine GPFIFO channel & GPU DMA
// mapping layer bridging NVGspRmBootstrap610.hpp (RM core + TSG) directly into
// NVAmpereChannel.hpp / NVAmpereSubmit.hpp / NVAmpereCopy.hpp.
//
// All sizes and field offsets are Clang x86_64 LP64 verified directly from
// reference/open-gpu-kernel-modules/src/nvidia (610.57.04):
//   inc/kernel/vgpu/rpc_global_enums.h:14,24,25:
//     ALLOC_MEMORY (4), MAP_MEMORY_DMA (14), UNMAP_MEMORY_DMA (15).
//   src/common/sdk/nvidia/inc/alloc/alloc_channel.h:296-349:
//     NV_CHANNEL_ALLOC_PARAMS = 376 B (align 8).
//   src/common/sdk/nvidia/inc/class/{cl003e.h,cl0040.h,cl50a0.h,clc56f.h,clc7b5.h}:
//     NV01_MEMORY_SYSTEM (0x3e), NV01_MEMORY_LOCAL_USER (0x40),
//     NV50_MEMORY_VIRTUAL (0x50a0), AMPERE_CHANNEL_GPFIFO_A (0xc56f),
//     AMPERE_DMA_COPY_B (0xc7b5).
//   src/common/sdk/nvidia/inc/nvos.h: NV_MEMORY_ALLOCATION_PARAMS = 128 B.
//   src/common/sdk/nvidia/inc/ctrl/ctrla06f/ctrla06fgpfifo.h:
//     NVA06F_CTRL_CMD_BIND (0xa06f0104, 4 B), NVA06F_CTRL_CMD_GPFIFO_SCHEDULE (0xa06f0103, 3 B).
//   src/common/sdk/nvidia/inc/ctrl/ctrlc36f.h:79:
//     NVC36F_CTRL_CMD_GPFIFO_GET_WORK_SUBMIT_TOKEN (0xc36f0108, 4 B).
//   generated/g_rpc-structures.h & generated/g_sdk-structures.h:
//     rpc_map_memory_dma_v2C_05 (56 B), rpc_unmap_memory_dma_v2C_05 (48 B).
//
// Dependency-free: no IOKit headers, no heap allocation, no direct MMIO.

#ifndef NV_GSP_CE_CHANNEL610_HPP
#define NV_GSP_CE_CHANNEL610_HPP

#include "NVGspRmBootstrap610.hpp"
#include "NVAmpereChannel.hpp"

// rpc_global_enums.h:14,24,25.
#define NV_GSP_RPC610_FN_ALLOC_MEMORY                4u
#define NV_GSP_RPC610_FN_MAP_MEMORY_DMA              14u
#define NV_GSP_RPC610_FN_UNMAP_MEMORY_DMA            15u

// Memory classes & work-submit token control.
#define NV_GSP_RM_CLASS_MEMORY_SYSTEM                0x0000003eu
#define NV_GSP_RM_CLASS_MEMORY_LOCAL_USER            0x00000040u
#define NV_GSP_RM_CLASS_MEMORY_VIRTUAL               0x000050a0u
#define NV_GSP_RM_CTRL_CMD_GET_WORK_SUBMIT_TOKEN     0xc36f0108u

// Verified 610.57.04 x86_64 LP64 wire sizes.
#define NV_GSP_RM_CHANNEL_ALLOC_PARAMS_BYTES         376u
#define NV_GSP_RM_BIND_PARAMS_BYTES                  4u
#define NV_GSP_RM_WORK_SUBMIT_TOKEN_PARAMS_BYTES     4u
#define NV_GSP_RM_MEMORY_ALLOC_PARAMS_BYTES          128u
#define NV_GSP_RM_MAP_MEMORY_DMA_BYTES               56u
#define NV_GSP_RM_UNMAP_MEMORY_DMA_BYTES             48u

// ---------------------------------------------------------------------------
// 1. Pure 610.57.04 memory, DMA map/unmap, and channel parameter wire codecs
// ---------------------------------------------------------------------------

struct NVGspMemoryAlloc610Params {
    NVU32 owner;
    NVU32 type;
    NVU32 flags;
    NVU32 attr;
    NVU32 attr2;
    NVGspWprU64 size;
    NVGspWprU64 alignment;
    NVGspWprU64 offset;
    NVU32 hVaspace;
};

static inline NVGspRm610Status nvGspBuildMemoryAllocParams610(
    const NVGspMemoryAlloc610Params &p,
    unsigned char out[NV_GSP_RM_MEMORY_ALLOC_PARAMS_BYTES])
{
    if (!out || !p.size) return NV_GSP_RM610_ERR_ARGUMENT;
    if (p.alignment && (p.alignment & (p.alignment - 1ull)) != 0ull)
        return NV_GSP_RM610_ERR_ARGUMENT;
    for (NVU32 i = 0u; i < NV_GSP_RM_MEMORY_ALLOC_PARAMS_BYTES; ++i) out[i] = 0u;
    nvGspRm610Put32(out + 0u, p.owner);
    nvGspRm610Put32(out + 4u, p.type);
    nvGspRm610Put32(out + 8u, p.flags);
    nvGspRm610Put32(out + 24u, p.attr);
    nvGspRm610Put32(out + 28u, p.attr2);
    nvGspRm610Put64(out + 64u, p.size);
    nvGspRm610Put64(out + 72u, p.alignment);
    nvGspRm610Put64(out + 80u, p.offset);
    nvGspRm610Put32(out + 108u, p.hVaspace);
    return NV_GSP_RM610_OK;
}

struct NVGspMapMemoryDma610Request {
    NVU32 hClient;
    NVU32 hDevice;
    NVU32 hDma;     // target virtual memory / VASpace handle
    NVU32 hMemory;  // backing physical/sysmem handle
    NVGspWprU64 offset;
    NVGspWprU64 length;
    NVU32 flags;
    NVU32 kindOverride;
    NVGspWprU64 dmaOffset;
};

static inline NVGspRm610Status nvGspEncodeMapMemoryDma610(
    const NVGspMapMemoryDma610Request &req, unsigned char *out, NVU32 capacity)
{
    if (!out || !req.hClient || !req.hDevice || !req.hDma || !req.hMemory || !req.length)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (capacity < NV_GSP_RM_MAP_MEMORY_DMA_BYTES) return NV_GSP_RM610_ERR_SIZE;
    if (nvFwsecFrtsAliases(out, NV_GSP_RM_MAP_MEMORY_DMA_BYTES, &req, sizeof(req)))
        return NV_GSP_RM610_ERR_ALIAS;
    for (NVU32 i = 0u; i < NV_GSP_RM_MAP_MEMORY_DMA_BYTES; ++i) out[i] = 0u;
    nvGspRm610Put32(out + 0u, req.hClient);
    nvGspRm610Put32(out + 4u, req.hDevice);
    nvGspRm610Put32(out + 8u, req.hDma);
    nvGspRm610Put32(out + 12u, req.hMemory);
    nvGspRm610Put64(out + 16u, req.offset);
    nvGspRm610Put64(out + 24u, req.length);
    nvGspRm610Put32(out + 32u, req.flags);
    nvGspRm610Put32(out + 36u, req.kindOverride);
    nvGspRm610Put64(out + 40u, req.dmaOffset);
    nvGspRm610Put32(out + 48u, 0u); // status
    return NV_GSP_RM610_OK;
}

static inline NVGspRm610Status nvGspDecodeMapMemoryDmaReply610(
    const unsigned char *raw, NVU32 bytes, NVGspWprU64 *dmaOffsetOut, NVU32 *rmStatusOut)
{
    if (!raw || !dmaOffsetOut || !rmStatusOut) return NV_GSP_RM610_ERR_ARGUMENT;
    if (bytes < NV_GSP_RM_MAP_MEMORY_DMA_BYTES) return NV_GSP_RM610_ERR_SIZE;
    if (nvFwsecFrtsAliases(dmaOffsetOut, sizeof(*dmaOffsetOut), raw, bytes) ||
        nvFwsecFrtsAliases(rmStatusOut, sizeof(*rmStatusOut), raw, bytes) ||
        nvFwsecFrtsAliases(dmaOffsetOut, sizeof(*dmaOffsetOut), rmStatusOut, sizeof(*rmStatusOut)))
        return NV_GSP_RM610_ERR_ALIAS;
    const NVU32 st = nvGspRm610Get32(raw + 48u);
    *rmStatusOut = st;
    if (st != 0u) return NV_GSP_RM610_ERR_RM_STATUS;
    *dmaOffsetOut = nvGspRm610Get64(raw + 40u);
    return NV_GSP_RM610_OK;
}

struct NVGspUnmapMemoryDma610Request {
    NVU32 hClient;
    NVU32 hDevice;
    NVU32 hDma;
    NVU32 hMemory;
    NVU32 flags;
    NVGspWprU64 dmaOffset;
    NVGspWprU64 size;
};

static inline NVGspRm610Status nvGspEncodeUnmapMemoryDma610(
    const NVGspUnmapMemoryDma610Request &req, unsigned char *out, NVU32 capacity)
{
    if (!out || !req.hClient || !req.hDevice || !req.hDma || !req.hMemory)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (capacity < NV_GSP_RM_UNMAP_MEMORY_DMA_BYTES) return NV_GSP_RM610_ERR_SIZE;
    if (nvFwsecFrtsAliases(out, NV_GSP_RM_UNMAP_MEMORY_DMA_BYTES, &req, sizeof(req)))
        return NV_GSP_RM610_ERR_ALIAS;
    for (NVU32 i = 0u; i < NV_GSP_RM_UNMAP_MEMORY_DMA_BYTES; ++i) out[i] = 0u;
    nvGspRm610Put32(out + 0u, req.hClient);
    nvGspRm610Put32(out + 4u, req.hDevice);
    nvGspRm610Put32(out + 8u, req.hDma);
    nvGspRm610Put32(out + 12u, req.hMemory);
    nvGspRm610Put32(out + 16u, req.flags);
    nvGspRm610Put64(out + 24u, req.dmaOffset);
    nvGspRm610Put64(out + 32u, req.size);
    nvGspRm610Put32(out + 40u, 0u); // status
    return NV_GSP_RM610_OK;
}

static inline NVGspRm610Status nvGspDecodeUnmapMemoryDmaReply610(
    const unsigned char *raw, NVU32 bytes, NVU32 *rmStatusOut)
{
    if (!raw || !rmStatusOut) return NV_GSP_RM610_ERR_ARGUMENT;
    if (bytes < NV_GSP_RM_UNMAP_MEMORY_DMA_BYTES) return NV_GSP_RM610_ERR_SIZE;
    if (nvFwsecFrtsAliases(rmStatusOut, sizeof(*rmStatusOut), raw, bytes))
        return NV_GSP_RM610_ERR_ALIAS;
    const NVU32 st = nvGspRm610Get32(raw + 40u);
    *rmStatusOut = st;
    return st == 0u ? NV_GSP_RM610_OK : NV_GSP_RM610_ERR_RM_STATUS;
}

struct NVGspChannelAlloc610Input {
    NVU32 hObjectError;
    NVU32 hObjectBuffer;
    NVGspWprU64 gpFifoOffset;
    NVU32 gpFifoEntries;
    NVU32 flags;
    NVU32 hVaspace;
    NVU32 hUserdMemory;
    NVGspWprU64 userdOffset;
    NVU32 engineType;
    NVU32 subDeviceId;
    NVU32 hPhysChannelGroup;
    NVU32 processId;
};

static inline NVGspRm610Status nvGspBuildChannelAllocParams610(
    const NVGspChannelAlloc610Input &in,
    unsigned char out[NV_GSP_RM_CHANNEL_ALLOC_PARAMS_BYTES])
{
    if (!out || !in.hVaspace || !in.engineType || !in.gpFifoOffset ||
        (in.gpFifoOffset & 7ull) != 0ull || !in.hUserdMemory ||
        (in.userdOffset & 0xffull) != 0ull)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (in.gpFifoEntries < NV_RM_GPFIFO_ENTRIES_MIN ||
        in.gpFifoEntries > NV_RM_GPFIFO_ENTRIES_MAX ||
        !nvRmPowerOfTwo(in.gpFifoEntries))
        return NV_GSP_RM610_ERR_ARGUMENT;
    for (NVU32 i = 0u; i < NV_GSP_RM_CHANNEL_ALLOC_PARAMS_BYTES; ++i) out[i] = 0u;
    nvGspRm610Put32(out + 0u, in.hObjectError);
    nvGspRm610Put32(out + 4u, in.hObjectBuffer);
    nvGspRm610Put64(out + 8u, in.gpFifoOffset);
    nvGspRm610Put32(out + 16u, in.gpFifoEntries);
    nvGspRm610Put32(out + 20u, in.flags);
    nvGspRm610Put32(out + 28u, in.hVaspace);
    nvGspRm610Put32(out + 36u, in.hUserdMemory); // hUserdMemory[0]
    nvGspRm610Put64(out + 72u, in.userdOffset);  // userdOffset[0]
    nvGspRm610Put32(out + 136u, in.engineType);
    nvGspRm610Put32(out + 144u, in.subDeviceId);
    nvGspRm610Put32(out + 248u, in.hPhysChannelGroup);
    nvGspRm610Put32(out + 304u, in.processId);
    return NV_GSP_RM610_OK;
}

static inline NVGspRm610Status nvGspBuildChannelBindParams610(
    NVU32 engineType, unsigned char out[NV_GSP_RM_BIND_PARAMS_BYTES])
{
    if (!out || !engineType) return NV_GSP_RM610_ERR_ARGUMENT;
    nvGspRm610Put32(out, engineType);
    return NV_GSP_RM610_OK;
}

static inline NVGspRm610Status nvGspParseWorkSubmitTokenReply610(
    const unsigned char *raw, NVU32 bytes, NVU32 *tokenOut)
{
    if (!raw || !tokenOut) return NV_GSP_RM610_ERR_ARGUMENT;
    if (bytes < NV_GSP_RM_WORK_SUBMIT_TOKEN_PARAMS_BYTES) return NV_GSP_RM610_ERR_SIZE;
    *tokenOut = nvGspRm610Get32(raw);
    return NV_GSP_RM610_OK;
}

// ---------------------------------------------------------------------------
// 2. Live MAP_MEMORY_DMA / UNMAP_MEMORY_DMA RPC drivers
// ---------------------------------------------------------------------------

static inline NVGspRm610Status nvGspRmMapMemoryDma610(
    NVGspRpc610Session *session,
    const NVGspRpc610Io *io,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    NVGspRmBootstrap610Workspace *workspace,
    const NVGspMapMemoryDma610Request *request,
    NVGspWprU64 *dmaOffsetOut,
    NVU32 *rmStatusOut,
    NVGspRpc610CallResult *rpcOut)
{
    if (!session || !io || !timing || !budget || !shared || !workspace ||
        !request || !dmaOffsetOut || !rmStatusOut || !rpcOut)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!io->allowWrites) return NV_GSP_RM610_DISABLED;

    const auto enc = nvGspEncodeMapMemoryDma610(*request, workspace->reqBuf, sizeof(workspace->reqBuf));
    if (enc != NV_GSP_RM610_OK) return enc;

    const NVGspRpc610Request rpcReq = {
        NV_GSP_RPC610_FN_MAP_MEMORY_DMA, workspace->reqBuf, NV_GSP_RM_MAP_MEMORY_DMA_BYTES, true, false
    };
    const auto rpcSt = nvGspRpc610Call(
        session, io, timing, budget, shared, sharedCapacity,
        workspace->txScratch, sizeof(workspace->txScratch),
        workspace->rxScratch, sizeof(workspace->rxScratch),
        &rpcReq, workspace->respBuf, sizeof(workspace->respBuf), rpcOut);
    if (rpcSt != NV_GSP_RPC610_OK)
        return rpcSt == NV_GSP_RPC610_DISABLED ? NV_GSP_RM610_DISABLED : NV_GSP_RM610_ERR_RPC_TRANSPORT;

    return nvGspDecodeMapMemoryDmaReply610(workspace->respBuf, rpcOut->responseCopiedBytes,
                                           dmaOffsetOut, rmStatusOut);
}

static inline NVGspRm610Status nvGspRmUnmapMemoryDma610(
    NVGspRpc610Session *session,
    const NVGspRpc610Io *io,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    NVGspRmBootstrap610Workspace *workspace,
    const NVGspUnmapMemoryDma610Request *request,
    NVU32 *rmStatusOut,
    NVGspRpc610CallResult *rpcOut)
{
    if (!session || !io || !timing || !budget || !shared || !workspace ||
        !request || !rmStatusOut || !rpcOut)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!io->allowWrites) return NV_GSP_RM610_DISABLED;

    const auto enc = nvGspEncodeUnmapMemoryDma610(*request, workspace->reqBuf, sizeof(workspace->reqBuf));
    if (enc != NV_GSP_RM610_OK) return enc;

    const NVGspRpc610Request rpcReq = {
        NV_GSP_RPC610_FN_UNMAP_MEMORY_DMA, workspace->reqBuf, NV_GSP_RM_UNMAP_MEMORY_DMA_BYTES, true, false
    };
    const auto rpcSt = nvGspRpc610Call(
        session, io, timing, budget, shared, sharedCapacity,
        workspace->txScratch, sizeof(workspace->txScratch),
        workspace->rxScratch, sizeof(workspace->rxScratch),
        &rpcReq, workspace->respBuf, sizeof(workspace->respBuf), rpcOut);
    if (rpcSt != NV_GSP_RPC610_OK)
        return rpcSt == NV_GSP_RPC610_DISABLED ? NV_GSP_RM610_DISABLED : NV_GSP_RM610_ERR_RPC_TRANSPORT;

    return nvGspDecodeUnmapMemoryDmaReply610(workspace->respBuf, rpcOut->responseCopiedBytes, rmStatusOut);
}

// ---------------------------------------------------------------------------
// 3. Copy-Engine Channel Bring-up, Copy Enqueue Planner, and Teardown
// ---------------------------------------------------------------------------

enum NVGspCeChannel610Stage {
    NV_GSP_CE_CH_STAGE_PREFLIGHT,
    NV_GSP_CE_CH_STAGE_ALLOC_CHANNEL,
    NV_GSP_CE_CH_STAGE_ALLOC_CE,
    NV_GSP_CE_CH_STAGE_BIND,
    NV_GSP_CE_CH_STAGE_SCHEDULE,
    NV_GSP_CE_CH_STAGE_GET_TOKEN,
    NV_GSP_CE_CH_STAGE_EVALUATE_READY,
    NV_GSP_CE_CH_STAGE_COMPLETE
};

struct NVGspCeChannel610Config {
    NVU32 hChannel;
    NVU32 hCopyEngine;
    NVU32 hObjectError;
    NVU32 hObjectBuffer;
    NVU32 hUserdMemory;
    NVGspWprU64 gpFifoOffset;
    NVU32 gpFifoEntries;
    NVGspWprU64 userdOffset;
    NVU32 ceEngineIndex; // 0..9 -> NV2080_ENGINE_TYPE_COPY0..COPY9
    NVU32 processId;
    bool gpGetMapped;
    bool gpPutMapped;
    bool gpFifoMapped;
    bool workSubmissionMapped;
};

struct NVGspCeChannel610State {
    NVU32 hClient;
    NVU32 hCopyTsg;
    NVU32 hChannel;
    NVU32 hCopyEngine;
    NVU32 ceEngineType;
    NVGspWprU64 gpFifoOffset;
    NVU32 gpFifoEntries;
    NVU32 workSubmitToken;
    bool channelAllocated;
    bool copyEngineAllocated;
    bool channelBound;
    bool channelScheduled;
    bool workSubmitTokenReady;
    NVAmpereChannelReadiness readiness;
};

struct NVGspCeChannel610Result {
    NVGspRm610Status status;
    NVGspCeChannel610Stage stage;
    NVGspRpc610Status lastRpcStatus;
    NVU32 lastRmStatus;
    NVChannelU32 readinessVerdict;
    NVGspCeChannel610State channel;
};

static inline bool nvGspCeChannel610HandlesValid(
    const NVGspRmCoreHandles610 &core, const NVGspCeChannel610Config &cfg)
{
    if (!cfg.hChannel || !cfg.hCopyEngine || cfg.hChannel == cfg.hCopyEngine ||
        !cfg.hUserdMemory || cfg.ceEngineIndex >= 10u)
        return false;
    const NVU32 coreIds[] = {core.hClient, core.hDevice, core.hSubdevice, core.hVaspace, core.hCopyTsg};
    for (NVU32 id : coreIds) {
        if (cfg.hChannel == id || cfg.hCopyEngine == id) return false;
    }
    return true;
}

static inline NVGspRm610Status nvGspBringupGa107CeChannel610(
    NVGspRpc610Session *session,
    const NVGspRpc610Io *io,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    const NVGspRmCoreHandles610 *core,
    const NVGspCeChannel610Config *cfg,
    NVGspRmBootstrap610Workspace *workspace,
    NVGspCeChannel610Result *out)
{
    if (!out) return NV_GSP_RM610_ERR_ARGUMENT;
    NVGspCeChannel610Result res = {};
    res.stage = NV_GSP_CE_CH_STAGE_PREFLIGHT;
    res.status = NV_GSP_RM610_NOT_ATTEMPTED;
    res.readinessVerdict = NV_CHANNEL_READY_NOT_ATTEMPTED;

    if (!session || !io || !timing || !budget || !shared || !core || !cfg || !workspace) {
        res.status = NV_GSP_RM610_ERR_ARGUMENT;
        *out = res;
        return res.status;
    }
    if (nvFwsecFrtsAliases(workspace, sizeof(*workspace), out, sizeof(*out)) ||
        nvFwsecFrtsAliases(workspace, sizeof(*workspace), session, sizeof(*session)) ||
        nvFwsecFrtsAliases(workspace, sizeof(*workspace), shared, sharedCapacity) ||
        nvFwsecFrtsAliases(out, sizeof(*out), session, sizeof(*session)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), core, sizeof(*core)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), cfg, sizeof(*cfg))) {
        res.status = NV_GSP_RM610_ERR_ALIAS;
        *out = res;
        return res.status;
    }
    if (!core->rootAllocated || !core->deviceAllocated || !core->subdeviceAllocated ||
        !core->vaspaceAllocated || !core->copyTsgAllocated ||
        !nvGspCeChannel610HandlesValid(*core, *cfg)) {
        res.status = NV_GSP_RM610_ERR_ARGUMENT;
        *out = res;
        return res.status;
    }

    const NVU32 ceEngineType = nvGspRm610CopyEngineType(cfg->ceEngineIndex);
    unsigned char chParams[NV_GSP_RM_CHANNEL_ALLOC_PARAMS_BYTES] = {};
    const NVGspChannelAlloc610Input chIn = {
        cfg->hObjectError, cfg->hObjectBuffer, cfg->gpFifoOffset, cfg->gpFifoEntries,
        0u, core->hVaspace, cfg->hUserdMemory, cfg->userdOffset,
        ceEngineType, 0u, core->hCopyTsg, cfg->processId
    };
    const auto buildCh = nvGspBuildChannelAllocParams610(chIn, chParams);
    if (buildCh != NV_GSP_RM610_OK) {
        res.status = buildCh;
        *out = res;
        return res.status;
    }
    if (!session->active || session->faulted) {
        res.status = NV_GSP_RM610_ERR_RPC_TRANSPORT;
        res.lastRpcStatus = session->faulted ? NV_GSP_RPC610_ERR_FAULTED : NV_GSP_RPC610_ERR_SESSION_INACTIVE;
        *out = res;
        return res.status;
    }
    if (!io->allowWrites) {
        res.status = NV_GSP_RM610_DISABLED;
        *out = res;
        return res.status;
    }

    res.channel.hClient = core->hClient;
    res.channel.hCopyTsg = core->hCopyTsg;
    res.channel.hChannel = cfg->hChannel;
    res.channel.hCopyEngine = cfg->hCopyEngine;
    res.channel.ceEngineType = ceEngineType;
    res.channel.gpFifoOffset = cfg->gpFifoOffset;
    res.channel.gpFifoEntries = cfg->gpFifoEntries;

    NVGspRpc610CallResult rpcRes = {};
    NVGspRmAlloc610ReplyHeader allocHdr = {};
    NVGspRmControl610ReplyHeader ctrlHdr = {};

    // 1. Allocate AMPERE_CHANNEL_GPFIFO_A (0xc56f) under hCopyTsg.
    res.stage = NV_GSP_CE_CH_STAGE_ALLOC_CHANNEL;
    const NVGspRmAlloc610Request chReq = {
        core->hClient, core->hCopyTsg, cfg->hChannel, NV_GSP_RM_CLASS_AMPERE_CHANNEL_GPFIFO_A,
        NV_GSP_RM_RPC_FLAGS_NONE, chParams, sizeof(chParams)
    };
    auto st = nvGspRmAlloc610(
        session, io, timing, budget, shared, sharedCapacity,
        workspace->reqBuf, sizeof(workspace->reqBuf),
        workspace->respBuf, sizeof(workspace->respBuf),
        workspace->txScratch, sizeof(workspace->txScratch),
        workspace->rxScratch, sizeof(workspace->rxScratch),
        &chReq, nullptr, 0u, &allocHdr, &rpcRes);
    res.lastRpcStatus = rpcRes.status;
    res.lastRmStatus = allocHdr.status;
    if (st != NV_GSP_RM610_OK) {
        res.status = st;
        *out = res;
        return res.status;
    }
    res.channel.channelAllocated = true;

    // 2. Allocate AMPERE_DMA_COPY_B (0xc7b5) under hChannel.
    res.stage = NV_GSP_CE_CH_STAGE_ALLOC_CE;
    unsigned char ceParams[NV_GSP_RM_CE_ALLOC_PARAMS_BYTES] = {};
    nvGspBuildAllocCopyEngineParams610(ceEngineType, ceParams);
    const NVGspRmAlloc610Request ceReq = {
        core->hClient, cfg->hChannel, cfg->hCopyEngine, NV_GSP_RM_CLASS_AMPERE_DMA_COPY_B,
        NV_GSP_RM_RPC_FLAGS_NONE, ceParams, sizeof(ceParams)
    };
    allocHdr = {};
    st = nvGspRmAlloc610(
        session, io, timing, budget, shared, sharedCapacity,
        workspace->reqBuf, sizeof(workspace->reqBuf),
        workspace->respBuf, sizeof(workspace->respBuf),
        workspace->txScratch, sizeof(workspace->txScratch),
        workspace->rxScratch, sizeof(workspace->rxScratch),
        &ceReq, nullptr, 0u, &allocHdr, &rpcRes);
    res.lastRpcStatus = rpcRes.status;
    res.lastRmStatus = allocHdr.status;
    if (st != NV_GSP_RM610_OK) {
        res.status = st;
        *out = res;
        return res.status;
    }
    res.channel.copyEngineAllocated = true;

    // 3. Bind channel to CE runlist (NVA06F_CTRL_CMD_BIND).
    res.stage = NV_GSP_CE_CH_STAGE_BIND;
    unsigned char bindParams[NV_GSP_RM_BIND_PARAMS_BYTES] = {};
    nvGspBuildChannelBindParams610(ceEngineType, bindParams);
    const NVGspRmControl610Request bindReq = {
        core->hClient, cfg->hChannel, NV_GSP_RM_CTRL_CMD_GPFIFO_BIND,
        NV_GSP_RM_RPC_FLAGS_NONE, bindParams, sizeof(bindParams)
    };
    ctrlHdr = {};
    st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        workspace->reqBuf, sizeof(workspace->reqBuf),
        workspace->respBuf, sizeof(workspace->respBuf),
        workspace->txScratch, sizeof(workspace->txScratch),
        workspace->rxScratch, sizeof(workspace->rxScratch),
        &bindReq, nullptr, 0u, &ctrlHdr, &rpcRes);
    res.lastRpcStatus = rpcRes.status;
    res.lastRmStatus = ctrlHdr.status;
    if (st != NV_GSP_RM610_OK) {
        res.status = st;
        *out = res;
        return res.status;
    }
    res.channel.channelBound = true;

    // 4. Schedule GPFIFO channel (NVA06F_CTRL_CMD_GPFIFO_SCHEDULE).
    res.stage = NV_GSP_CE_CH_STAGE_SCHEDULE;
    unsigned char schedParams[NV_GSP_RM_GPFIFO_SCHEDULE_PARAMS_BYTES] = {};
    nvGspBuildGpfifoScheduleParams610(true, false, false, schedParams);
    const NVGspRmControl610Request schedReq = {
        core->hClient, cfg->hChannel, NV_GSP_RM_CTRL_CMD_GPFIFO_SCHEDULE,
        NV_GSP_RM_RPC_FLAGS_NONE, schedParams, sizeof(schedParams)
    };
    ctrlHdr = {};
    st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        workspace->reqBuf, sizeof(workspace->reqBuf),
        workspace->respBuf, sizeof(workspace->respBuf),
        workspace->txScratch, sizeof(workspace->txScratch),
        workspace->rxScratch, sizeof(workspace->rxScratch),
        &schedReq, nullptr, 0u, &ctrlHdr, &rpcRes);
    res.lastRpcStatus = rpcRes.status;
    res.lastRmStatus = ctrlHdr.status;
    if (st != NV_GSP_RM610_OK) {
        res.status = st;
        *out = res;
        return res.status;
    }
    res.channel.channelScheduled = true;

    // 5. Fetch Ampere usermode work-submit token (NVC36F_CTRL_CMD_GPFIFO_GET_WORK_SUBMIT_TOKEN).
    res.stage = NV_GSP_CE_CH_STAGE_GET_TOKEN;
    unsigned char tokenIn[NV_GSP_RM_WORK_SUBMIT_TOKEN_PARAMS_BYTES] = {};
    unsigned char tokenOut[NV_GSP_RM_WORK_SUBMIT_TOKEN_PARAMS_BYTES] = {};
    const NVGspRmControl610Request tokenReq = {
        core->hClient, cfg->hChannel, NV_GSP_RM_CTRL_CMD_GET_WORK_SUBMIT_TOKEN,
        NV_GSP_RM_RPC_FLAGS_NONE, tokenIn, sizeof(tokenIn)
    };
    ctrlHdr = {};
    st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        workspace->reqBuf, sizeof(workspace->reqBuf),
        workspace->respBuf, sizeof(workspace->respBuf),
        workspace->txScratch, sizeof(workspace->txScratch),
        workspace->rxScratch, sizeof(workspace->rxScratch),
        &tokenReq, tokenOut, sizeof(tokenOut), &ctrlHdr, &rpcRes);
    res.lastRpcStatus = rpcRes.status;
    res.lastRmStatus = ctrlHdr.status;
    if (st != NV_GSP_RM610_OK) {
        res.status = st;
        *out = res;
        return res.status;
    }
    nvGspParseWorkSubmitTokenReply610(tokenOut, sizeof(tokenOut), &res.channel.workSubmitToken);
    res.channel.workSubmitTokenReady = true;

    // 6. Evaluate submit readiness through NVAmpereChannel.hpp.
    res.stage = NV_GSP_CE_CH_STAGE_EVALUATE_READY;
    const NVAmpereChannelEvidence ev = {
        NV_GSP_RM_CLASS_AMPERE_CHANNEL_GPFIFO_A,
        cfg->gpFifoEntries,
        cfg->gpGetMapped,
        cfg->gpPutMapped,
        cfg->gpFifoMapped,
        cfg->workSubmissionMapped,
        res.channel.workSubmitTokenReady
    };
    res.readinessVerdict = nvAmpereEvaluateChannel(ev, &res.channel.readiness);
    if (!nvChannelReadySucceeded(res.readinessVerdict)) {
        res.status = NV_GSP_RM610_ERR_ARGUMENT;
        *out = res;
        return res.status;
    }

    res.stage = NV_GSP_CE_CH_STAGE_COMPLETE;
    res.status = NV_GSP_RM610_OK;
    *out = res;
    return res.status;
}

// Plan one complete GA107 Ampere Copy-Engine DMA submission (14-dword C7B5
// pushbuffer + GPFIFO slot/entry + newGpPut + workSubmitToken) directly from a
// submit-ready NVGspCeChannel610State. Performs zero hardware writes.
struct NVGspCeCopySubmitPlan610 {
    NVAmpereSubmissionPlan submission;
    NVAmpereRingWritePlan ringWrite;
    NVU32 workSubmitToken;
};

static inline NVGspRm610Status nvGspPlanCeChannelCopy610(
    const NVGspCeChannel610State *channel,
    NVGspWprU64 srcGpuVa,
    NVGspWprU64 dstPeerDma,
    NVU32 copyBytes,
    NVGspWprU64 pushGpuVa,
    NVU32 cpuPut,
    NVU32 gpuGet,
    NVGspCeCopySubmitPlan610 *out)
{
    if (!channel || !out) return NV_GSP_RM610_ERR_ARGUMENT;
    if (!channel->channelAllocated || !channel->copyEngineAllocated ||
        !channel->channelBound || !channel->channelScheduled ||
        !channel->workSubmitTokenReady || !channel->readiness.submitReady)
        return NV_GSP_RM610_ERR_ARGUMENT;

    NVAmpereSubmissionPlan sub = {};
    if (nvAmperePlanCopySubmission(srcGpuVa, dstPeerDma, copyBytes,
                                   pushGpuVa, &sub) != NV_SUBMIT_PLAN_OK)
        return NV_GSP_RM610_ERR_ARGUMENT;

    NVAmpereRingWritePlan ring = {};
    if (nvAmperePlanOneGpfifoWrite(channel->gpFifoEntries, cpuPut, gpuGet,
                                   sub.gpfifoEntry, &ring) != NV_CHANNEL_RING_OK)
        return NV_GSP_RM610_ERR_SIZE;

    NVGspCeCopySubmitPlan610 staged = {};
    staged.submission = sub;
    staged.ringWrite = ring;
    staged.workSubmitToken = channel->workSubmitToken;
    *out = staged;
    return NV_GSP_RM610_OK;
}

// Strict reverse-order CE channel teardown: hCopyEngine -> hChannel.
static inline NVGspRm610Status nvGspTeardownGa107CeChannel610(
    NVGspRpc610Session *session,
    const NVGspRpc610Io *io,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    NVGspCeChannel610State *channel,
    NVGspRmBootstrap610Workspace *workspace,
    NVGspRmTeardown610Result *out)
{
    if (!out) return NV_GSP_RM610_ERR_ARGUMENT;
    NVGspRmTeardown610Result res = {};
    res.status = NV_GSP_RM610_NOT_ATTEMPTED;
    if (!session || !io || !timing || !budget || !shared || !channel || !workspace) {
        res.status = NV_GSP_RM610_ERR_ARGUMENT;
        *out = res;
        return res.status;
    }
    const NVU32 initialCount = (channel->copyEngineAllocated ? 1u : 0u) +
                               (channel->channelAllocated ? 1u : 0u);
    res.remainingCount = initialCount;
    if (!initialCount) {
        res.status = NV_GSP_RM610_OK;
        *out = res;
        return res.status;
    }
    if (!io->allowWrites) {
        res.status = NV_GSP_RM610_DISABLED;
        *out = res;
        return res.status;
    }
    if (!session->active || session->faulted) {
        res.status = NV_GSP_RM610_ERR_RPC_TRANSPORT;
        res.lastRpcStatus = session->faulted ? NV_GSP_RPC610_ERR_FAULTED : NV_GSP_RPC610_ERR_SESSION_INACTIVE;
        *out = res;
        return res.status;
    }

    struct Slot { NVU32 handle; bool *flag; };
    Slot order[2] = {
        {channel->hCopyEngine, &channel->copyEngineAllocated},
        {channel->hChannel, &channel->channelAllocated}
    };
    NVGspRm610Status firstErr = NV_GSP_RM610_OK;
    for (NVU32 i = 0u; i < 2u; ++i) {
        if (!*order[i].flag) continue;
        NVU32 rmSt = 0u;
        NVGspRpc610CallResult rpcRes = {};
        const auto st = nvGspRmFree610(
            session, io, timing, budget, shared, sharedCapacity,
            workspace->reqBuf, sizeof(workspace->reqBuf),
            workspace->respBuf, sizeof(workspace->respBuf),
            workspace->txScratch, sizeof(workspace->txScratch),
            workspace->rxScratch, sizeof(workspace->rxScratch),
            channel->hClient, order[i].handle, &rmSt, &rpcRes);
        res.lastRpcStatus = rpcRes.status;
        res.lastRmStatus = rmSt;
        if (st == NV_GSP_RM610_OK) {
            *order[i].flag = false;
            ++res.freedCount;
            if (i == 1u) {
                channel->channelBound = false;
                channel->channelScheduled = false;
                channel->workSubmitTokenReady = false;
                channel->readiness = {};
            }
        } else {
            if (firstErr == NV_GSP_RM610_OK) firstErr = st;
            if (session->faulted) break;
        }
    }
    res.remainingCount = (channel->copyEngineAllocated ? 1u : 0u) +
                         (channel->channelAllocated ? 1u : 0u);
    res.status = firstErr;
    *out = res;
    return res.status;
}

#endif // NV_GSP_CE_CHANNEL610_HPP
