// SPDX-License-Identifier: MIT
// GA107 Hardware 2D Engine (FERMI_TWOD_A = 0x902D) on GR0 Subchannel 3:
//   - Format-converting 2D copies (BGRA8 <-> RGBA8, FP16, FP32, R10G10B10A2, RGB565, Y8)
//   - Hardware Linear <-> Blocklinear (GOB tiled) format-converting blits
//   - Arbitrary 32.32 fixed-point POINT & BILINEAR stretch blits
//   - Hardware 2D clip rectangle & solid-color rectangle fills
//
// All class IDs, method byte offsets, and bitfields verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/class/cl902d.h
// using Clang `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - FERMI_TWOD_A = 0x902d
//   - SET_DST_FORMAT..SET_DST_OFFSET_LOWER = 0x0200..0x0224 (10 contiguous dwords)
//   - SET_SRC_FORMAT..SET_SRC_DEPTH = 0x0230..0x023c (4 dwords)
//   - TWOD_INVALIDATE_TEXTURE_DATA_CACHE = 0x0240 (L1_AND_L2 = 2)
//   - SET_SRC_PITCH..SET_SRC_OFFSET_LOWER = 0x0244..0x0254 (5 dwords; note 0x240 is NOT src layer!)
//   - SET_CLIP_X0..SET_CLIP_ENABLE = 0x0280..0x0290 (5 dwords)
//   - SET_OPERATION = 0x02ac (SRCCOPY = 3)
//   - RENDER_SOLID_PRIM_MODE..COLOR = 0x0580..0x0588, POINT_SET_X(0)..POINT_Y(1) = 0x0600..0x060c
//   - SET_PIXELS_FROM_MEMORY_SAFE_OVERLAP = 0x0888, SAMPLE_MODE = 0x088c
//   - SET_PIXELS_FROM_MEMORY_DST_X0..PIXELS_FROM_MEMORY_SRC_Y0_INT = 0x08b0..0x08dc (12 dwords).
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_FERMI_2D_BLIT610_HPP
#define NV_FERMI_2D_BLIT610_HPP

#include "NVAmpere3dState610.hpp"
#include "NVAmpereBlocklinear610.hpp"

#define NV_CLASS_FERMI_TWOD_A                         0x0000902du
#define NV_2D_SUBCHANNEL                              3u

// Verified cl902d.h method byte offsets.
#define NV_902D_SET_OBJECT                            0x0000u
#define NV_902D_WAIT_FOR_IDLE                         0x0110u
#define NV_902D_SET_DST_FORMAT                        0x0200u
#define NV_902D_SET_SRC_FORMAT                        0x0230u
#define NV_902D_INVALIDATE_TEXTURE_DATA_CACHE         0x0240u
#define NV_902D_SET_SRC_PITCH                         0x0244u
#define NV_902D_SET_CLIP_X0                           0x0280u
#define NV_902D_SET_OPERATION                         0x02acu
#define NV_902D_RENDER_SOLID_PRIM_MODE                0x0580u
#define NV_902D_RENDER_SOLID_PRIM_POINT_SET_X0        0x0600u
#define NV_902D_SET_PFM_SAFE_OVERLAP                  0x0888u
#define NV_902D_SET_PFM_SAMPLE_MODE                   0x088cu
#define NV_902D_SET_PFM_DST_X0                        0x08b0u

// Verified cl902d.h pixel formats.
#define NV_902D_FMT_A8R8G8B8                          0xcfu // BGRA8_UNORM (macOS/Metal native!)
#define NV_902D_FMT_A8B8G8R8                          0xd5u // RGBA8_UNORM
#define NV_902D_FMT_X8R8G8B8                          0xe6u // BGRX8
#define NV_902D_FMT_X8B8G8R8                          0xf9u // RGBX8
#define NV_902D_FMT_A2B10G10R10                       0xd1u // RGB10A2_UNORM
#define NV_902D_FMT_RF16_GF16_BF16_AF16               0xcau // RGBA16F
#define NV_902D_FMT_RF32_GF32_BF32_AF32               0xc0u // RGBA32F
#define NV_902D_FMT_R5G6B5                            0xe8u // RGB565
#define NV_902D_FMT_Y8                                0xf3u // R8_UNORM

// Verified cl902d.h memory layout, operation, cache, primitive, and sample mode enums.
#define NV_902D_LAYOUT_BLOCKLINEAR                    0u
#define NV_902D_LAYOUT_PITCH                          1u

#define NV_902D_OP_SRCCOPY                            3u
#define NV_902D_INV_TEX_CACHE_L1_AND_L2               2u
#define NV_902D_PRIM_MODE_RECTS                       4u

#define NV_902D_SAMPLE_ORIGIN_CENTER                  0u
#define NV_902D_SAMPLE_ORIGIN_CORNER                  1u
#define NV_902D_SAMPLE_FILTER_POINT                   (0u << 4)
#define NV_902D_SAMPLE_FILTER_BILINEAR                (1u << 4)

#define NV_902D_MAX_SURFACE_DIM                       65536u

struct NVFermi2dSurface610 {
    NVGspWprU64 gpuVa;
    NVU32 width;
    NVU32 height;
    NVU32 pitchBytes;       // required when !blocklinear
    NVU32 format;           // NV_902D_FMT_*
    bool blocklinear;
    NVU32 blockHeightLog2;  // 0..5 (1..32 GOBs) when blocklinear
    NVU32 blockDepthLog2;   // 0..5 (1..32 GOBs) when blocklinear
    NVU32 depth;            // >= 1 (typically 1 for 2D)
    NVU32 layer;            // 0 .. depth-1 (dst only)
};

struct NVFermi2dBlitRect610 {
    NVU32 srcX;
    NVU32 srcY;
    NVU32 srcW;
    NVU32 srcH;
    NVU32 dstX;
    NVU32 dstY;
    NVU32 dstW;
    NVU32 dstH;
    bool bilinearFilter;
};

static inline NVU32 nvFermi2dFormatBpp(NVU32 fmt)
{
    switch (fmt) {
    case NV_902D_FMT_Y8:                  return 1u;
    case NV_902D_FMT_R5G6B5:              return 2u;
    case NV_902D_FMT_A8R8G8B8:
    case NV_902D_FMT_A8B8G8R8:
    case NV_902D_FMT_X8R8G8B8:
    case NV_902D_FMT_X8B8G8R8:
    case NV_902D_FMT_A2B10G10R10:         return 4u;
    case NV_902D_FMT_RF16_GF16_BF16_AF16: return 8u;
    case NV_902D_FMT_RF32_GF32_BF32_AF32: return 16u;
    default:                              return 0u;
    }
}

static inline bool nvFermi2dSurfaceValid(const NVFermi2dSurface610 *surf)
{
    if (!surf) return false;
    const NVU32 bpp = nvFermi2dFormatBpp(surf->format);
    if (!bpp || !surf->width || !surf->height ||
        surf->width > NV_902D_MAX_SURFACE_DIM || surf->height > NV_902D_MAX_SURFACE_DIM)
        return false;
    const NVU32 depth = surf->depth ? surf->depth : 1u;
    if (surf->layer >= depth) return false;

    if (surf->blocklinear) {
        if (surf->blockHeightLog2 > NV_AMPERE_MAX_GOB_LOG2 ||
            surf->blockDepthLog2 > NV_AMPERE_MAX_GOB_LOG2)
            return false;
        NVAmpereBlocklinearLayout610 lay = {};
        if (!nvAmpereComputeBlocklinearLayout610(
                surf->width, surf->height, depth, 1u, bpp, 1u, 1u,
                surf->blockHeightLog2, surf->blockDepthLog2, &lay))
            return false;
        return lay.totalBytes != 0ull && nvAmpereComputeVa40Valid(surf->gpuVa, lay.totalBytes, 512u);
    }
    const NVGspWprU64 minPitch = static_cast<NVGspWprU64>(surf->width) * bpp;
    if (surf->pitchBytes < minPitch || (surf->pitchBytes & 0x3fu) != 0u) return false;
    const NVGspWprU64 totalBytes = static_cast<NVGspWprU64>(surf->pitchBytes) * surf->height;
    return nvAmpereComputeVa40Valid(surf->gpuVa, totalBytes, 64u);
}

// Allocate FERMI_TWOD_A (0x902D) child object on an existing GR0 channel via RM_ALLOC.
static inline NVGspRm610Status nvFermi2dAllocObject610(
    NVGspRpc610Session *session,
    NVU32 hClient, NVU32 hGrChannel, NVU32 hTwoDObject,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !hClient || !hGrChannel || !hTwoDObject ||
        !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;
    const NVGspRmAlloc610Request req = {
        hClient, hGrChannel, hTwoDObject, NV_CLASS_FERMI_TWOD_A, 0u, nullptr, 0u
    };
    NVGspRmAlloc610ReplyHeader rep = {};
    NVGspRpc610CallResult rpc = {};
    return nvGspRmAlloc610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, nullptr, 0u, &rep, &rpc);
}

// Bind FERMI_TWOD_A (0x902D) onto GR0 subchannel 3 & configure default SRCCOPY + safe overlap (6 dwords).
static inline NVGspRm610Status nvFermi2dEmitBindObject610(NVAmpere3dStream610 *s)
{
    if (!s) return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 6u)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_2D_SUBCHANNEL, NV_902D_SET_OBJECT, 1u);
    s->push[p++] = NV_CLASS_FERMI_TWOD_A;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_2D_SUBCHANNEL, NV_902D_SET_OPERATION, 1u);
    s->push[p++] = NV_902D_OP_SRCCOPY;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_2D_SUBCHANNEL, NV_902D_SET_PFM_SAFE_OVERLAP, 1u);
    s->push[p++] = 1u; // SAFE_OVERLAP_TRUE
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Configure 2D destination surface (11 dwords: 0x0200..0x0224 contiguous).
static inline NVGspRm610Status nvFermi2dEmitSetDstSurface610(
    NVAmpere3dStream610 *s, const NVFermi2dSurface610 *dst)
{
    if (!s || !nvFermi2dSurfaceValid(dst)) return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 11u)) return NV_GSP_RM610_ERR_SIZE;

    const NVU32 depth = dst->depth ? dst->depth : 1u;
    const NVU32 blkSz = dst->blocklinear
        ? ((dst->blockHeightLog2 << 4) | (dst->blockDepthLog2 << 8))
        : 0u;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_2D_SUBCHANNEL, NV_902D_SET_DST_FORMAT, 10u);
    s->push[p++] = dst->format;
    s->push[p++] = dst->blocklinear ? NV_902D_LAYOUT_BLOCKLINEAR : NV_902D_LAYOUT_PITCH;
    s->push[p++] = blkSz;
    s->push[p++] = depth;
    s->push[p++] = dst->layer;
    s->push[p++] = dst->blocklinear ? 0u : dst->pitchBytes;
    s->push[p++] = dst->width;
    s->push[p++] = dst->height;
    s->push[p++] = static_cast<NVU32>((dst->gpuVa >> 32) & 0xffu);
    s->push[p++] = static_cast<NVU32>(dst->gpuVa & 0xffffffffull);
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Configure 2D source surface (11 or 13 dwords; carefully splits around 0x0240 INVALIDATE_TEXTURE_DATA_CACHE!).
static inline NVGspRm610Status nvFermi2dEmitSetSrcSurface610(
    NVAmpere3dStream610 *s, const NVFermi2dSurface610 *src, bool invalidateTexDataCache)
{
    if (!s || !nvFermi2dSurfaceValid(src)) return NV_GSP_RM610_ERR_ARGUMENT;
    const NVU32 need = invalidateTexDataCache ? 13u : 11u;
    if (!nvAmpere3dStreamReserve(s, need)) return NV_GSP_RM610_ERR_SIZE;

    const NVU32 depth = src->depth ? src->depth : 1u;
    const NVU32 blkSz = src->blocklinear
        ? ((src->blockHeightLog2 << 4) | (src->blockDepthLog2 << 8))
        : 0u;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_2D_SUBCHANNEL, NV_902D_SET_SRC_FORMAT, 4u);
    s->push[p++] = src->format;
    s->push[p++] = src->blocklinear ? NV_902D_LAYOUT_BLOCKLINEAR : NV_902D_LAYOUT_PITCH;
    s->push[p++] = blkSz;
    s->push[p++] = depth;
    if (invalidateTexDataCache) {
        s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_2D_SUBCHANNEL, NV_902D_INVALIDATE_TEXTURE_DATA_CACHE, 1u);
        s->push[p++] = NV_902D_INV_TEX_CACHE_L1_AND_L2;
    }
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_2D_SUBCHANNEL, NV_902D_SET_SRC_PITCH, 5u);
    s->push[p++] = src->blocklinear ? 0u : src->pitchBytes;
    s->push[p++] = src->width;
    s->push[p++] = src->height;
    s->push[p++] = static_cast<NVU32>((src->gpuVa >> 32) & 0xffu);
    s->push[p++] = static_cast<NVU32>(src->gpuVa & 0xffffffffull);
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Configure hardware 2D scissor clip rectangle (6 dwords: 0x0280..0x0290).
static inline NVGspRm610Status nvFermi2dEmitClipRect610(
    NVAmpere3dStream610 *s, bool enable, NVU32 x0, NVU32 y0, NVU32 width, NVU32 height)
{
    if (!s) return NV_GSP_RM610_ERR_ARGUMENT;
    if (enable && (!width || !height || width > NV_902D_MAX_SURFACE_DIM || height > NV_902D_MAX_SURFACE_DIM))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 6u)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_2D_SUBCHANNEL, NV_902D_SET_CLIP_X0, 5u);
    s->push[p++] = x0;
    s->push[p++] = y0;
    s->push[p++] = width;
    s->push[p++] = height;
    s->push[p++] = enable ? 1u : 0u;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Emit hardware 2D solid-color rectangle fill (9 dwords: 0x0580..0x0588 + 0x0600..0x060c).
static inline NVGspRm610Status nvFermi2dEmitSolidRectFill610(
    NVAmpere3dStream610 *s,
    NVU32 colorFormat, NVU32 colorWord,
    NVU32 x, NVU32 y, NVU32 width, NVU32 height)
{
    if (!s || !nvFermi2dFormatBpp(colorFormat) || !width || !height ||
        x > NV_902D_MAX_SURFACE_DIM || y > NV_902D_MAX_SURFACE_DIM ||
        width > NV_902D_MAX_SURFACE_DIM - x || height > NV_902D_MAX_SURFACE_DIM - y)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 9u)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_2D_SUBCHANNEL, NV_902D_RENDER_SOLID_PRIM_MODE, 3u);
    s->push[p++] = NV_902D_PRIM_MODE_RECTS;
    s->push[p++] = colorFormat;
    s->push[p++] = colorWord;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_2D_SUBCHANNEL, NV_902D_RENDER_SOLID_PRIM_POINT_SET_X0, 4u);
    s->push[p++] = x;
    s->push[p++] = y;
    s->push[p++] = x + width;
    s->push[p++] = y + height;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Emit hardware 2D format-converting copy or POINT/BILINEAR stretch blit (15 dwords).
// Uses exact 32.32 unsigned fixed-point stepping (DU_DX = (srcW << 32) / dstW, DV_DY = (srcH << 32) / dstH).
static inline NVGspRm610Status nvFermi2dEmitBlitCopyOrScale610(
    NVAmpere3dStream610 *s,
    const NVFermi2dSurface610 *src,
    const NVFermi2dSurface610 *dst,
    const NVFermi2dBlitRect610 *rect)
{
    if (!s || !src || !dst || !rect ||
        !rect->srcW || !rect->srcH || !rect->dstW || !rect->dstH ||
        rect->srcX > src->width || rect->srcW > src->width - rect->srcX ||
        rect->srcY > src->height || rect->srcH > src->height - rect->srcY ||
        rect->dstX > dst->width || rect->dstW > dst->width - rect->dstX ||
        rect->dstY > dst->height || rect->dstH > dst->height - rect->dstY)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 15u)) return NV_GSP_RM610_ERR_SIZE;

    const NVGspWprU64 duDx = (static_cast<NVGspWprU64>(rect->srcW) << 32) / rect->dstW;
    const NVGspWprU64 dvDy = (static_cast<NVGspWprU64>(rect->srcH) << 32) / rect->dstH;
    const bool isScaling = (rect->srcW != rect->dstW) || (rect->srcH != rect->dstH);
    const bool useBilinear = rect->bilinearFilter && isScaling;

    // For 1:1 point copies, ORIGIN_CORNER + frac=0 gives bit-exact texel sampling;
    // for bilinear scaling, ORIGIN_CENTER + half-step centers the filter tap!
    const NVU32 sampleMode = useBilinear
        ? (NV_902D_SAMPLE_ORIGIN_CENTER | NV_902D_SAMPLE_FILTER_BILINEAR)
        : (NV_902D_SAMPLE_ORIGIN_CORNER | NV_902D_SAMPLE_FILTER_POINT);
    const NVGspWprU64 srcX64 = (static_cast<NVGspWprU64>(rect->srcX) << 32) + (useBilinear ? (duDx >> 1) : 0ull);
    const NVGspWprU64 srcY64 = (static_cast<NVGspWprU64>(rect->srcY) << 32) + (useBilinear ? (dvDy >> 1) : 0ull);

    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_2D_SUBCHANNEL, NV_902D_SET_PFM_SAMPLE_MODE, 1u);
    s->push[p++] = sampleMode;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_2D_SUBCHANNEL, NV_902D_SET_PFM_DST_X0, 12u);
    s->push[p++] = rect->dstX;
    s->push[p++] = rect->dstY;
    s->push[p++] = rect->dstW;
    s->push[p++] = rect->dstH;
    s->push[p++] = static_cast<NVU32>(duDx & 0xffffffffull);  // DU_DX_FRAC (0x8c0)
    s->push[p++] = static_cast<NVU32>(duDx >> 32);            // DU_DX_INT  (0x8c4)
    s->push[p++] = static_cast<NVU32>(dvDy & 0xffffffffull);  // DV_DY_FRAC (0x8c8)
    s->push[p++] = static_cast<NVU32>(dvDy >> 32);            // DV_DY_INT  (0x8cc)
    s->push[p++] = static_cast<NVU32>(srcX64 & 0xffffffffull);// SRC_X0_FRAC(0x8d0)
    s->push[p++] = static_cast<NVU32>(srcX64 >> 32);          // SRC_X0_INT (0x8d4)
    s->push[p++] = static_cast<NVU32>(srcY64 & 0xffffffffull);// SRC_Y0_FRAC(0x8d8)
    s->push[p++] = static_cast<NVU32>(srcY64 >> 32);          // SRC_Y0_INT (0x8dc -> LAUNCH!)
    s->count = p;
    return NV_GSP_RM610_OK;
}

#endif // NV_FERMI_2D_BLIT610_HPP
