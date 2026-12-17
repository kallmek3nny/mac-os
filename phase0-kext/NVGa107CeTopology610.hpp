// SPDX-License-Identifier: MIT
// GA107 610.57.04 Live Copy Engine (COPY0..COPY9) Capability & PCE-to-LCE
// Hardware Topology Discovery + Optimal Async PRIME/Upload/Blocklinear CE
// Selection over RM_CONTROL (fn = 2).
//
// All command IDs, LP64 struct sizes, field offsets, and capability bit masks
// verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/ctrl/ctrl2080/ctrl2080ce.h
// using Clang `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - NV2080_CTRL_CMD_CE_GET_CE_PCE_MASK (0x20802a02): 8 B (ceEngineType@0, pceMask@4)
//   - NV2080_CTRL_CMD_CE_GET_CAPS_V2     (0x20802a03): 8 B (ceEngineType@0, capsTbl[2]@4)
//     capsTbl[0]: GRCE=0x01, SHARED=0x02, SYSMEM_READ=0x04, SYSMEM_WRITE=0x08,
//                 NVLINK_P2P=0x10, SYSMEM=0x20, P2P=0x40, BL_SIZE_GT_64K=0x80
//     capsTbl[1]: NONPIPELINED_BL=0x01, PIPELINED_BL=0x02, CC_SECURE=0x04,
//                 DECOMP=0x08, CC_WORK_SUBMIT=0x10, SCRUB=0x40.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_CE_TOPOLOGY610_HPP
#define NV_GA107_CE_TOPOLOGY610_HPP

#include "NVGspRmBootstrap610.hpp"

// Verified 610.57.04 NV2080 CE RM_CONTROL command IDs & LP64 payload sizes.
#define NV2080_CTRL_CMD_CE_GET_CE_PCE_MASK_610             0x20802a02u
#define NV2080_CTRL_CMD_CE_GET_CAPS_V2_610                 0x20802a03u
#define NV_GA107_CE_PCE_MASK_PARAMS_BYTES                  8u
#define NV_GA107_CE_CAPS_V2_PARAMS_BYTES                   8u

// Verified NV2080_ENGINE_TYPE_COPY0..COPY9 base (same as NV_GSP_ENG610_COPY0 = 0x15).
#define NV_GA107_CE_ENGINE_TYPE_COPY0                      0x15u
#define NV_GA107_CE_MAX_ENGINES                            10u
#define NV_GA107_CE_INVALID_INDEX                          0xffffffffu

// Verified ctrl2080ce.h capsTbl[0] & capsTbl[1] masks.
#define NV_GA107_CE_CAP0_GRCE                              0x01u
#define NV_GA107_CE_CAP0_SHARED                            0x02u
#define NV_GA107_CE_CAP0_SYSMEM_READ                       0x04u
#define NV_GA107_CE_CAP0_SYSMEM_WRITE                      0x08u
#define NV_GA107_CE_CAP0_NVLINK_P2P                        0x10u
#define NV_GA107_CE_CAP0_SYSMEM                            0x20u
#define NV_GA107_CE_CAP0_P2P                               0x40u
#define NV_GA107_CE_CAP0_BL_GT_64K                         0x80u
#define NV_GA107_CE_CAP1_NONPIPELINED_BL                   0x01u
#define NV_GA107_CE_CAP1_PIPELINED_BL                      0x02u
#define NV_GA107_CE_CAP1_DECOMP                            0x08u
#define NV_GA107_CE_CAP1_SCRUB                             0x40u

struct NVGa107CeEngineInfo610 {
    bool present;
    NVU32 copyIndex;      // 0..9
    NVU32 engineType;     // COPY0 + copyIndex
    NVU32 pceMask;
    NVU32 pceCount;
    unsigned char caps0;
    unsigned char caps1;
    bool isGrce;
    bool isShared;
    bool supportsSysmem;
    bool enhancedSysmemRead;
    bool enhancedSysmemWrite;
    bool supportsPipelinedBl;
    bool supportsBlGt64k;
    bool isDecompOnly;
    bool isScrub;
};

struct NVGa107CeTopology610 {
    NVGa107CeEngineInfo610 engines[NV_GA107_CE_MAX_ENGINES];
    NVU32 presentMask;
    NVU32 presentCount;
    NVU32 asyncUploadCopyIdx;     // Optimal Host->VRAM async LCE (or INVALID)
    NVU32 asyncPrimeReadCopyIdx;  // Optimal VRAM->Host PRIME readback LCE (prefers distinct LCE!)
    NVU32 blocklinearCopyIdx;     // Optimal VRAM<->VRAM pipelined Blocklinear LCE
    NVU32 grceCopyIdx;            // Synchronous GRCE (if present)
    bool valid;
};

static inline NVU32 nvGa107CePopcount(NVU32 m)
{
    NVU32 c = 0u;
    while (m) { c += (m & 1u); m >>= 1; }
    return c;
}

// Query caps + PCE mask for one COPY[copyIndex] engine (0..9).
static inline NVGspRm610Status nvGa107QueryOneCeEngine610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, NVU32 copyIndex,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107CeEngineInfo610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        copyIndex >= NV_GA107_CE_MAX_ENGINES ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};
    const NVU32 engType = NV_GA107_CE_ENGINE_TYPE_COPY0 + copyIndex;

    // 1. CE_GET_CAPS_V2 (0x20802a03, 8 B).
    unsigned char capIn[NV_GA107_CE_CAPS_V2_PARAMS_BYTES] = {};
    unsigned char capOut[NV_GA107_CE_CAPS_V2_PARAMS_BYTES] = {};
    nvGspRm610Put32(capIn + 0u, engType);
    const NVGspRmControl610Request capReq = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_CE_GET_CAPS_V2_610,
        NV_GSP_RM_RPC_FLAGS_NONE, capIn, sizeof(capIn)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &capReq, capOut, sizeof(capOut), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(capOut)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    // 2. CE_GET_CE_PCE_MASK (0x20802a02, 8 B).
    unsigned char pceIn[NV_GA107_CE_PCE_MASK_PARAMS_BYTES] = {};
    unsigned char pceOut[NV_GA107_CE_PCE_MASK_PARAMS_BYTES] = {};
    nvGspRm610Put32(pceIn + 0u, engType);
    const NVGspRmControl610Request pceReq = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_CE_GET_CE_PCE_MASK_610,
        NV_GSP_RM_RPC_FLAGS_NONE, pceIn, sizeof(pceIn)
    };
    st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &pceReq, pceOut, sizeof(pceOut), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(pceOut)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    const NVU32 pceMask = nvGspRm610Get32(pceOut + 4u);
    const unsigned char c0 = capOut[4u];
    const unsigned char c1 = capOut[5u];

    out->copyIndex = copyIndex;
    out->engineType = engType;
    out->pceMask = pceMask;
    out->pceCount = nvGa107CePopcount(pceMask);
    out->caps0 = c0;
    out->caps1 = c1;
    out->isGrce              = (c0 & NV_GA107_CE_CAP0_GRCE) != 0u;
    out->isShared            = (c0 & NV_GA107_CE_CAP0_SHARED) != 0u;
    out->enhancedSysmemRead  = (c0 & NV_GA107_CE_CAP0_SYSMEM_READ) != 0u;
    out->enhancedSysmemWrite = (c0 & NV_GA107_CE_CAP0_SYSMEM_WRITE) != 0u;
    out->supportsSysmem      = (c0 & NV_GA107_CE_CAP0_SYSMEM) != 0u;
    out->supportsBlGt64k     = (c0 & NV_GA107_CE_CAP0_BL_GT_64K) != 0u;
    out->supportsPipelinedBl = (c1 & NV_GA107_CE_CAP1_PIPELINED_BL) != 0u;
    out->isDecompOnly        = (c1 & NV_GA107_CE_CAP1_DECOMP) != 0u;
    out->isScrub             = (c1 & NV_GA107_CE_CAP1_SCRUB) != 0u;
    out->present             = (out->pceCount > 0u);
    return NV_GSP_RM610_OK;
}

// Compute optimal non-GRCE async Host->VRAM, VRAM->Host PRIME readback (preferring
// a distinct LCE for full-duplex PCIe overlap!), and pipelined Blocklinear CE roles!
static inline bool nvGa107SelectOptimalCopyEngines610(NVGa107CeTopology610 *topo)
{
    if (!topo) return false;
    topo->asyncUploadCopyIdx = NV_GA107_CE_INVALID_INDEX;
    topo->asyncPrimeReadCopyIdx = NV_GA107_CE_INVALID_INDEX;
    topo->blocklinearCopyIdx = NV_GA107_CE_INVALID_INDEX;
    topo->grceCopyIdx = NV_GA107_CE_INVALID_INDEX;
    topo->presentMask = 0u;
    topo->presentCount = 0u;

    NVU32 bestUpScore = 0u, bestBlScore = 0u;
    for (NVU32 i = 0u; i < NV_GA107_CE_MAX_ENGINES; ++i) {
        const auto &e = topo->engines[i];
        if (!e.present || e.pceCount == 0u) continue;
        topo->presentMask |= (1u << i);
        ++topo->presentCount;
        if (e.isGrce && topo->grceCopyIdx == NV_GA107_CE_INVALID_INDEX) topo->grceCopyIdx = i;
        if (e.isDecompOnly) continue; // ctrl2080ce.h: DECOMP CEs do not support async copies!

        if (e.supportsSysmem && !e.isGrce) {
            const NVU32 sc = (e.enhancedSysmemRead ? 100u : 20u) + (e.isShared ? 0u : 10u) + e.pceCount;
            if (sc > bestUpScore) { bestUpScore = sc; topo->asyncUploadCopyIdx = i; }
        }
        if (e.supportsPipelinedBl && !e.isGrce) {
            const NVU32 sc = (e.supportsBlGt64k ? 50u : 20u) + (e.isShared ? 0u : 10u) + e.pceCount;
            if (sc > bestBlScore) { bestBlScore = sc; topo->blocklinearCopyIdx = i; }
        }
    }

    // Second pass for VRAM->Host PRIME readback: prefer enhancedSysmemWrite & distinct LCE from upload!
    NVU32 bestDnScore = 0u;
    for (NVU32 i = 0u; i < NV_GA107_CE_MAX_ENGINES; ++i) {
        const auto &e = topo->engines[i];
        if (!e.present || e.pceCount == 0u || e.isDecompOnly || e.isGrce || !e.supportsSysmem)
            continue;
        const NVU32 sc = (e.enhancedSysmemWrite ? 100u : 20u) +
                         ((i != topo->asyncUploadCopyIdx) ? 40u : 0u) +
                         (e.isShared ? 0u : 10u) + e.pceCount;
        if (sc > bestDnScore) { bestDnScore = sc; topo->asyncPrimeReadCopyIdx = i; }
    }

    // Fallback to GRCE only if no dedicated async LCE exists on this SKU.
    if (topo->asyncUploadCopyIdx == NV_GA107_CE_INVALID_INDEX && topo->grceCopyIdx != NV_GA107_CE_INVALID_INDEX) {
        if (topo->engines[topo->grceCopyIdx].supportsSysmem && !topo->engines[topo->grceCopyIdx].isDecompOnly)
            topo->asyncUploadCopyIdx = topo->grceCopyIdx;
    }
    if (topo->asyncPrimeReadCopyIdx == NV_GA107_CE_INVALID_INDEX)
        topo->asyncPrimeReadCopyIdx = topo->asyncUploadCopyIdx;

    topo->valid = (topo->presentCount > 0u && topo->asyncUploadCopyIdx != NV_GA107_CE_INVALID_INDEX);
    return topo->valid;
}

// Probe a bitmask of candidate COPY[0..9] engines & synthesize complete GA107 CE topology!
static inline NVGspRm610Status nvGa107DiscoverCeTopology610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, NVU32 probeCopyMask,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107CeTopology610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !probeCopyMask || (probeCopyMask & ~((1u << NV_GA107_CE_MAX_ENGINES) - 1u)) != 0u ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    for (NVU32 i = 0u; i < NV_GA107_CE_MAX_ENGINES; ++i) {
        if ((probeCopyMask & (1u << i)) == 0u) continue;
        const auto st = nvGa107QueryOneCeEngine610(
            session, core, i, io, timing, budget, shared, sharedCapacity, ws, &out->engines[i]);
        if (st != NV_GSP_RM610_OK) return st;
    }
    return nvGa107SelectOptimalCopyEngines610(out) ? NV_GSP_RM610_OK : NV_GSP_RM610_ERR_WIRE_FORMAT;
}

#endif // NV_GA107_CE_TOPOLOGY610_HPP
