// SPDX-License-Identifier: MIT
// GA107 Ampere 3D (AMPERE_B = 0xC797) Hierarchical-Z (ZCULL) Hardware Geometry
// Discovery & Region Configuration (`ctrl2080gr.h` + `clc797.h`) + MME 49-Bit
// VA Hardware DMA Atomic Reduction Encoders (`ADD/MIN/MAX/INC/DEC/AND/OR/XOR`).
//
// All command IDs, LP64 sizes, and method byte offsets verified directly against
// reference/open-gpu-kernel-modules using Clang `-target x86_64-pc-linux-gnu`
// `_Static_assert`:
//   - NV2080_CTRL_CMD_GR_GET_ZCULL_INFO (0x20801206): 40 B (10 * NvU32)
//     official size formula: aliquots * zcullRegionByteMultiplier +
//                            zcullRegionHeaderSize + zcullSubregionHeaderSize
//   - NVC797_SET_ZCULL_VISIBLE_PRIM_OPTIMIZATION = 0x02bc
//   - NVC797_SET_ZCULL_SUBREGION_ALLOCATION      = 0x02f8
//   - NVC797_SET_MME_MEM_ADDRESS_A/B             = 0x0550..0x0554 (49-bit VA)
//   - NVC797_MME_DMA_REDUCTION                   = 0x0568 (op 2:0, fmt 5:4, size 8:8)
//   - NVC797_MME_DMA_SYSMEMBAR / SYNC            = 0x056c / 0x0570
//   - NVC797_SET_ZCULL_REGION_SIZE_A/B/C         = 0x07c0..0x07c8
//   - NVC797_SET_ZCULL_REGION_LOCATION / ALIQUOTS= 0x07e0..0x07e4
//   - NVC797_SET_ZCULL_STORAGE_A/B               = 0x07e8..0x07ec (40-bit VA).
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_AMPERE_ZCULL_MME610_HPP
#define NV_AMPERE_ZCULL_MME610_HPP

#include "NVAmpere3dState610.hpp"

// Verified 610.57.04 GR_GET_ZCULL_INFO command & LP64 payload size.
#define NV2080_CTRL_CMD_GR_GET_ZCULL_INFO_610          0x20801206u
#define NV_GA107_GR_ZCULL_INFO_PARAMS_BYTES            40u

// Verified clc797.h ZCULL & MME DMA method byte offsets.
#define NV_C797_SET_ZCULL_VISIBLE_PRIM_OPT             0x02bcu
#define NV_C797_SET_ZCULL_SUBREGION_ALLOC              0x02f8u
#define NV_C797_SET_MME_MEM_ADDRESS_A                  0x0550u
#define NV_C797_MME_DMA_REDUCTION                      0x0568u
#define NV_C797_MME_DMA_SYSMEMBAR                      0x056cu
#define NV_C797_MME_DMA_SYNC                           0x0570u
#define NV_C797_SET_ZCULL_REGION_SIZE_A                0x07c0u
#define NV_C797_SET_ZCULL_REGION_LOCATION              0x07e0u
#define NV_C797_SET_ZCULL_STORAGE_A                    0x07e8u

// Verified clc797.h ZCULL subregion formats & MME reduction ops.
#define NV_C797_ZCULL_FMT_Z_16X16X2_4X4                0x0u
#define NV_C797_ZCULL_FMT_ZS_16X16_4X4                 0x1u
#define NV_C797_ZCULL_FMT_NONE                         0xfu

#define NV_C797_MME_RED_OP_ADD                         0u
#define NV_C797_MME_RED_OP_MIN                         1u
#define NV_C797_MME_RED_OP_MAX                         2u
#define NV_C797_MME_RED_OP_INC                         3u
#define NV_C797_MME_RED_OP_DEC                         4u
#define NV_C797_MME_RED_OP_AND                         5u
#define NV_C797_MME_RED_OP_OR                          6u
#define NV_C797_MME_RED_OP_XOR                         7u

struct NVGa107ZcullInfo610 {
    NVU32 widthAlignPixels;
    NVU32 heightAlignPixels;
    NVU32 pixelSquaresByAliquots;
    NVU32 aliquotTotal;
    NVU32 regionByteMultiplier;
    NVU32 regionHeaderSize;
    NVU32 subregionHeaderSize;
    NVU32 subregionCount;
    NVU32 subregionWidthAlignPixels;
    NVU32 subregionHeightAlignPixels;
    bool valid;
};

struct NVAmpereZcullPlan610 {
    NVU32 alignedWidth;
    NVU32 alignedHeight;
    NVU32 depthLayers;
    NVU32 aliquotsPerLayer;
    NVU32 totalAliquots;
    NVU32 backingStorageBytes;
    bool valid;
};

// Query live GA107 ZCULL bank geometry via GR_GET_ZCULL_INFO (0x20801206, 40 B).
static inline NVGspRm610Status nvGa107GrQueryZcullInfo610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107ZcullInfo610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_GR_ZCULL_INFO_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_GR_ZCULL_INFO_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_GR_GET_ZCULL_INFO_610,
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

    out->widthAlignPixels           = nvGspRm610Get32(outBuf + 0u);
    out->heightAlignPixels          = nvGspRm610Get32(outBuf + 4u);
    out->pixelSquaresByAliquots     = nvGspRm610Get32(outBuf + 8u);
    out->aliquotTotal               = nvGspRm610Get32(outBuf + 12u);
    out->regionByteMultiplier       = nvGspRm610Get32(outBuf + 16u);
    out->regionHeaderSize           = nvGspRm610Get32(outBuf + 20u);
    out->subregionHeaderSize        = nvGspRm610Get32(outBuf + 24u);
    out->subregionCount             = nvGspRm610Get32(outBuf + 28u);
    out->subregionWidthAlignPixels  = nvGspRm610Get32(outBuf + 32u);
    out->subregionHeightAlignPixels = nvGspRm610Get32(outBuf + 36u);
    if (!out->widthAlignPixels || !out->heightAlignPixels ||
        !out->pixelSquaresByAliquots || !out->aliquotTotal || !out->regionByteMultiplier)
        return NV_GSP_RM610_ERR_WIRE_FORMAT;
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Compute ZCULL aligned dimensions, aliquot count & exact backing storage bytes!
static inline bool nvAmpereComputeZcullPlan610(
    const NVGa107ZcullInfo610 *info,
    NVU32 widthPixels, NVU32 heightPixels, NVU32 depthLayers,
    NVAmpereZcullPlan610 *out)
{
    if (!info || !info->valid || !out ||
        !widthPixels || widthPixels > 32768u || !heightPixels || heightPixels > 32768u ||
        !depthLayers || depthLayers > 2048u)
        return false;
    *out = {};

    const NVU32 aw = ((widthPixels + info->widthAlignPixels - 1u) / info->widthAlignPixels) * info->widthAlignPixels;
    const NVU32 ah = ((heightPixels + info->heightAlignPixels - 1u) / info->heightAlignPixels) * info->heightAlignPixels;
    const NVGspWprU64 pixels = static_cast<NVGspWprU64>(aw) * ah;
    const NVGspWprU64 aliqPerLayer64 = (pixels + info->pixelSquaresByAliquots - 1ull) / info->pixelSquaresByAliquots;
    const NVGspWprU64 totalAliq64 = aliqPerLayer64 * depthLayers;
    if (!totalAliq64 || totalAliq64 > info->aliquotTotal || aliqPerLayer64 > 0xffffull)
        return false;

    const NVGspWprU64 bytes64 = totalAliq64 * info->regionByteMultiplier +
                                info->regionHeaderSize + info->subregionHeaderSize;
    if (bytes64 > 0xffffffffull) return false;

    out->alignedWidth = aw;
    out->alignedHeight = ah;
    out->depthLayers = depthLayers;
    out->aliquotsPerLayer = static_cast<NVU32>(aliqPerLayer64);
    out->totalAliquots = static_cast<NVU32>(totalAliq64);
    out->backingStorageBytes = static_cast<NVU32>(bytes64);
    out->valid = true;
    return true;
}

// Emit 0xC797 Hierarchical-Z (ZCULL) region & backing storage configuration (13 dwords).
static inline NVGspRm610Status nvC797EmitZcullRegionConfig(
    NVAmpere3dStream610 *s,
    const NVAmpereZcullPlan610 *plan,
    NVGspWprU64 storageGpuVa40,
    NVU32 subregionId, NVU32 zcullFormat, bool enableVisiblePrimOpt)
{
    if (!s || !plan || !plan->valid || subregionId > 255u || zcullFormat > NV_C797_ZCULL_FMT_NONE ||
        !nvAmpereComputeVa40Valid(storageGpuVa40, plan->backingStorageBytes, 4096u))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 13u)) return NV_GSP_RM610_ERR_SIZE;

    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_ZCULL_REGION_SIZE_A, 3u);
    s->push[p++] = plan->alignedWidth & 0xffffu;
    s->push[p++] = plan->alignedHeight & 0xffffu;
    s->push[p++] = plan->depthLayers & 0xffffu;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_ZCULL_REGION_LOCATION, 4u);
    s->push[p++] = (plan->totalAliquots & 0xffffu) << 16; // startAliquot=0, count=totalAliquots
    s->push[p++] = plan->aliquotsPerLayer & 0xffffu;
    s->push[p++] = static_cast<NVU32>((storageGpuVa40 >> 32) & 0xffu);
    s->push[p++] = static_cast<NVU32>(storageGpuVa40 & 0xffffffffull);
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_ZCULL_SUBREGION_ALLOC, 1u);
    s->push[p++] = (subregionId & 0xffu) | ((plan->totalAliquots & 0xffffu) << 8) | ((zcullFormat & 0xfu) << 24);
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_ZCULL_VISIBLE_PRIM_OPT, 1u);
    s->push[p++] = enableVisiblePrimOpt ? 1u : 0u;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Emit Ampere MME 49-bit VA Hardware Atomic Reduction (ADD..XOR, 4B or 8B) + optional SYSMEMBAR/SYNC (5 or 9 dwords).
static inline NVGspRm610Status nvC797EmitMmeDmaAtomicReduction(
    NVAmpere3dStream610 *s,
    NVGspWprU64 targetGpuVa49,
    NVU32 reductionOp, bool signedFormat, bool eightBytes,
    bool emitSysmemBarAndSync)
{
    const NVU32 bytes = eightBytes ? 8u : 4u;
    if (!s || reductionOp > NV_C797_MME_RED_OP_XOR ||
        !nvAmpereComputeVa49Valid(targetGpuVa49, bytes, bytes))
        return NV_GSP_RM610_ERR_ARGUMENT;
    const NVU32 need = emitSysmemBarAndSync ? 9u : 5u;
    if (!nvAmpere3dStreamReserve(s, need)) return NV_GSP_RM610_ERR_SIZE;

    const NVU32 redWord = (reductionOp & 0x7u) |
                          (signedFormat ? (1u << 4) : 0u) |
                          (eightBytes ? (1u << 8) : 0u);
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_MME_MEM_ADDRESS_A, 2u);
    s->push[p++] = static_cast<NVU32>((targetGpuVa49 >> 32) & 0x1ffffu);
    s->push[p++] = static_cast<NVU32>(targetGpuVa49 & 0xffffffffull);
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_MME_DMA_REDUCTION, 1u);
    s->push[p++] = redWord;
    if (emitSysmemBarAndSync) {
        s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_MME_DMA_SYSMEMBAR, 1u);
        s->push[p++] = 0u;
        s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_MME_DMA_SYNC, 1u);
        s->push[p++] = 0u;
    }
    s->count = p;
    return NV_GSP_RM610_OK;
}

#endif // NV_AMPERE_ZCULL_MME610_HPP
