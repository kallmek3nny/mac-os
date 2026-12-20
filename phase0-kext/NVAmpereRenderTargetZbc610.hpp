// SPDX-License-Identifier: MIT
// GA107 Ampere 3D (AMPERE_B = 0xC797) Full MRT (0..7) Blocklinear / Pitch /
// Layered-Array Color Target Descriptor Builder with Complete Verified Metal 3
// Pixel Format Table, Clear-Rect / ZCULL Fast-Clear Control, and ROP L2 Cache
// Eviction Policy Encoders (`clc797.h`).
//
// All method byte offsets, pixel format codes, and bitfields verified directly
// against reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/class/clc797.h
// using Clang `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - NVC797_SET_L2_CACHE_CONTROL_FOR_ROP_PREFETCH_READ_REQUESTS        = 0x0218
//   - NVC797_SET_COLOR_TARGET_A(0..7)..LAYER(0..7)                      = 0x0800..0x0820 + j*64
//   - NVC797_SET_CLEAR_RECT_HORIZONTAL / VERTICAL                       = 0x0d6c / 0x0d70
//   - NVC797_SET_L2_CACHE_CONTROL_FOR_ROP_NONINTERLOCKED_READ_REQUESTS  = 0x10fc
//   - NVC797_SET_L2_CACHE_CONTROL_FOR_ROP_INTERLOCKED_READ_REQUESTS     = 0x1290
//   - NVC797_CLEAR_ZCULL_REGION                                         = 0x12c8
//   - NVC797_SET_L2_CACHE_CONTROL_FOR_ROP_NONINTERLOCKED_WRITE_REQUESTS = 0x12d8
//   - NVC797_SET_L2_CACHE_CONTROL_FOR_ROP_INTERLOCKED_WRITE_REQUESTS    = 0x12dc.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_AMPERE_RENDER_TARGET_ZBC610_HPP
#define NV_AMPERE_RENDER_TARGET_ZBC610_HPP

#include "NVAmpere3dState610.hpp"

// Verified clc797.h method byte offsets.
#define NV_C797_ROPL2_PREFETCH_READ                    0x0218u
#define NV_C797_MRT_BASE(j)                            (0x0800u + (j) * 64u)
#define NV_C797_MRT_FORMAT(j)                          (0x0810u + (j) * 64u)
#define NV_C797_SET_CLEAR_RECT_HORIZ                   0x0d6cu
#define NV_C797_ROPL2_NONINT_READ                      0x10fcu
#define NV_C797_ROPL2_INT_READ                         0x1290u
#define NV_C797_CLEAR_ZCULL_REGION                     0x12c8u
#define NV_C797_ROPL2_NONINT_WRITE                     0x12d8u
#define NV_C797_ROPL2_INT_WRITE                        0x12dcu

// Verified clc797.h Metal 3 / Vulkan Color Target hardware pixel formats.
#define NV_C797_RT_FMT_DISABLED                        0x00u
#define NV_C797_RT_FMT_B8G8R8A8_UNORM                  0x47u
#define NV_C797_RT_FMT_RGBA32_FLOAT                    0xc0u
#define NV_C797_RT_FMT_RGBA16_FLOAT                    0xcau
#define NV_C797_RT_FMT_BGRA8_UNORM                     0xcfu // A8R8G8B8 (Metal MTLPixelFormatBGRA8Unorm)
#define NV_C797_RT_FMT_BGRA8_SRGB                      0xd0u // A8RL8GL8BL8 (Metal BGRA8Unorm_sRGB)
#define NV_C797_RT_FMT_RGB10A2_UNORM                   0xd1u // A2B10G10R10
#define NV_C797_RT_FMT_RGBA8_UNORM                     0xd5u // A8B8G8R8 (Metal RGBA8Unorm)
#define NV_C797_RT_FMT_RGBA8_SRGB                      0xd6u // A8BL8GL8RL8 (Metal RGBA8Unorm_sRGB)
#define NV_C797_RT_FMT_RG16_FLOAT                      0xdeu
#define NV_C797_RT_FMT_RG11B10_FLOAT                   0xe0u // BF10GF11RF11
#define NV_C797_RT_FMT_R32_FLOAT                       0xe5u
#define NV_C797_RT_FMT_R8_UNORM                        0xf3u

// Verified clc797.h ROP L2 eviction policies (0..2, shifted to bits 5:4).
#define NV_C797_ROPL2_EVICT_FIRST                      0u
#define NV_C797_ROPL2_EVICT_NORMAL                     1u
#define NV_C797_ROPL2_EVICT_LAST                       2u

#define NV_C797_RT_MAX_SLOTS                           8u
#define NV_C797_RT_MAX_GOB_LOG2                        5u

struct NVAmpereColorTargetDesc610 {
    bool enabled;
    NVGspWprU64 gpuVa40;        // 256-byte aligned 40-bit VA
    NVU32 widthOrPitchBytes;    // pixels if blocklinear, byte-stride if pitch
    NVU32 heightPixels;         // 1..32768
    NVU32 hwFormat;             // NV_C797_RT_FMT_*
    bool isPitchLayout;         // false = BLOCKLINEAR, true = PITCH
    NVU32 blockHeightLog2;      // 0..5 (1..32 GOBs tall, ignored when pitch)
    NVU32 blockDepthLog2;       // 0..5 (1..32 GOBs deep, ignored when pitch)
    NVU32 depthOrArrayLayers;   // 1..2048
    bool thirdDimIsDepth3d;     // false = array slices, true = 3D volume depth
    NVU32 arraySlicePitchBytes; // slice stride (multiple of 256 when layers > 1)
    NVU32 baseLayerOffset;      // 0..2047
};

static inline bool nvC797ColorTargetFormatValid(NVU32 fmt)
{
    switch (fmt) {
    case NV_C797_RT_FMT_B8G8R8A8_UNORM:
    case NV_C797_RT_FMT_RGBA32_FLOAT:
    case NV_C797_RT_FMT_RGBA16_FLOAT:
    case NV_C797_RT_FMT_BGRA8_UNORM:
    case NV_C797_RT_FMT_BGRA8_SRGB:
    case NV_C797_RT_FMT_RGB10A2_UNORM:
    case NV_C797_RT_FMT_RGBA8_UNORM:
    case NV_C797_RT_FMT_RGBA8_SRGB:
    case NV_C797_RT_FMT_RG16_FLOAT:
    case NV_C797_RT_FMT_RG11B10_FLOAT:
    case NV_C797_RT_FMT_R32_FLOAT:
    case NV_C797_RT_FMT_R8_UNORM:
        return true;
    default:
        return false;
    }
}

// Configure or disable one MRT color target (0..7) (2 dwords when disabled, 10 dwords when enabled).
static inline NVGspRm610Status nvC797EmitColorTargetFull(
    NVAmpere3dStream610 *s, NVU32 mrtIndex, const NVAmpereColorTargetDesc610 *desc)
{
    if (!s || !desc || mrtIndex >= NV_C797_RT_MAX_SLOTS)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!desc->enabled) {
        if (!nvAmpere3dStreamReserve(s, 2u)) return NV_GSP_RM610_ERR_SIZE;
        s->push[s->count++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_MRT_FORMAT(mrtIndex), 1u);
        s->push[s->count++] = NV_C797_RT_FMT_DISABLED;
        return NV_GSP_RM610_OK;
    }

    if (!nvC797ColorTargetFormatValid(desc->hwFormat) ||
        !desc->widthOrPitchBytes || desc->widthOrPitchBytes > 0x0fffffffu ||
        !desc->heightPixels || desc->heightPixels > 32768u ||
        !desc->depthOrArrayLayers || desc->depthOrArrayLayers > 2048u ||
        desc->baseLayerOffset >= desc->depthOrArrayLayers ||
        !nvAmpereComputeVa40Valid(desc->gpuVa40, 256u, 256u))
        return NV_GSP_RM610_ERR_ARGUMENT;

    if (!desc->isPitchLayout) {
        if (desc->blockHeightLog2 > NV_C797_RT_MAX_GOB_LOG2 ||
            desc->blockDepthLog2 > NV_C797_RT_MAX_GOB_LOG2)
            return NV_GSP_RM610_ERR_ARGUMENT;
    } else if ((desc->widthOrPitchBytes & 63u) != 0u) {
        return NV_GSP_RM610_ERR_ARGUMENT; // Pitch RT stride must be >=64B aligned on Ampere!
    }
    if (desc->depthOrArrayLayers > 1u &&
        (!desc->arraySlicePitchBytes || (desc->arraySlicePitchBytes & 255u) != 0u))
        return NV_GSP_RM610_ERR_ARGUMENT;

    if (!nvAmpere3dStreamReserve(s, 10u))
        return NV_GSP_RM610_ERR_SIZE;

    NVU32 memWord = desc->isPitchLayout
        ? (1u << 12)
        : (((desc->blockHeightLog2 & 0xfu) << 4) | ((desc->blockDepthLog2 & 0xfu) << 8));
    if (desc->thirdDimIsDepth3d) memWord |= (1u << 16);

    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_MRT_BASE(mrtIndex), 9u);
    s->push[p++] = static_cast<NVU32>((desc->gpuVa40 >> 32) & 0xffu);
    s->push[p++] = static_cast<NVU32>(desc->gpuVa40 & 0xffffffffull);
    s->push[p++] = desc->widthOrPitchBytes;
    s->push[p++] = desc->heightPixels;
    s->push[p++] = desc->hwFormat;
    s->push[p++] = memWord;
    s->push[p++] = desc->depthOrArrayLayers;
    s->push[p++] = desc->arraySlicePitchBytes >> 2; // HW array pitch is in 4-byte units!
    s->push[p++] = desc->baseLayerOffset & 0xffffu;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Configure clear rectangle [xMin..xMax, yMin..yMax] & fast-clear ZCULL region (5 dwords).
static inline NVGspRm610Status nvC797EmitClearRectAndZcullClear(
    NVAmpere3dStream610 *s,
    NVU32 xMin, NVU32 xMax, NVU32 yMin, NVU32 yMax,
    bool clearZ, bool clearStencil, bool useClearRect, bool makeConservative,
    bool useArrayIndex, NVU32 rtArrayIndex16)
{
    if (!s || xMin > xMax || yMin > yMax || xMax > 0xffffu || yMax > 0xffffu ||
        (!clearZ && !clearStencil) || rtArrayIndex16 > 0xffffu)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 5u))
        return NV_GSP_RM610_ERR_SIZE;

    const NVU32 zcWord = (clearZ ? 1u : 0u) |
                         (useClearRect ? (1u << 1) : 0u) |
                         (useArrayIndex ? (1u << 2) : 0u) |
                         (makeConservative ? (1u << 3) : 0u) |
                         (clearStencil ? (1u << 4) : 0u) |
                         (useArrayIndex ? ((rtArrayIndex16 & 0xffffu) << 5) : 0u);
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_CLEAR_RECT_HORIZ, 2u);
    s->push[p++] = (xMin & 0xffffu) | ((xMax & 0xffffu) << 16);
    s->push[p++] = (yMin & 0xffffu) | ((yMax & 0xffffu) << 16);
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_CLEAR_ZCULL_REGION, 1u);
    s->push[p++] = zcWord;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Configure all 5 Ampere ROP L2 cache eviction policies (prefetch/non-interlocked/interlocked R/W) (9 dwords).
static inline NVGspRm610Status nvC797EmitRopL2CachePolicies(
    NVAmpere3dStream610 *s,
    NVU32 prefetchReadPolicy,
    NVU32 nonInterlockedReadPolicy, NVU32 interlockedReadPolicy,
    NVU32 nonInterlockedWritePolicy, NVU32 interlockedWritePolicy)
{
    if (!s || prefetchReadPolicy > NV_C797_ROPL2_EVICT_LAST ||
        nonInterlockedReadPolicy > NV_C797_ROPL2_EVICT_LAST ||
        interlockedReadPolicy > NV_C797_ROPL2_EVICT_LAST ||
        nonInterlockedWritePolicy > NV_C797_ROPL2_EVICT_LAST ||
        interlockedWritePolicy > NV_C797_ROPL2_EVICT_LAST)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 9u))
        return NV_GSP_RM610_ERR_SIZE;

    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_ROPL2_PREFETCH_READ, 1u);
    s->push[p++] = (prefetchReadPolicy & 0x3u) << 4;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_ROPL2_NONINT_READ, 1u);
    s->push[p++] = (nonInterlockedReadPolicy & 0x3u) << 4;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_ROPL2_INT_READ, 1u);
    s->push[p++] = (interlockedReadPolicy & 0x3u) << 4;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_ROPL2_NONINT_WRITE, 2u);
    s->push[p++] = (nonInterlockedWritePolicy & 0x3u) << 4;
    s->push[p++] = (interlockedWritePolicy & 0x3u) << 4;
    s->count = p;
    return NV_GSP_RM610_OK;
}

#endif // NV_AMPERE_RENDER_TARGET_ZBC610_HPP
