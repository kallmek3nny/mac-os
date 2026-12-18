// SPDX-License-Identifier: MIT
// GA107 Ampere 3D (AMPERE_B = 0xC797) Constant Buffer Selector / Inline Upload
// / Shader-Stage Binding, Window Origin & Surface Clip, Per-MRT Color
// Compression, Color Clamp & 49-Bit 3D Trap Handler (`clc797.h`).
//
// All method byte offsets and bitfields verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/class/clc797.h
// using Clang `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - NVC797_SET_WINDOW_OFFSET_X / Y                 = 0x0df8 / 0x0dfc (17b / 18b)
//   - NVC797_SET_SURFACE_CLIP_HORIZONTAL / VERTICAL  = 0x0ff4 / 0x0ff8 (x|w<<16, y|h<<16)
//   - NVC797_SET_WINDOW_ORIGIN                       = 0x13ac (mode 0:0, flipY 4:4)
//   - NVC797_SET_COLOR_COMPRESSION(0..7)             = 0x19e0..0x19fc (enable 0:0)
//   - NVC797_SET_CONSTANT_BUFFER_SELECTOR_A/B/C      = 0x2380..0x2388 (size 16:0, addr40)
//   - NVC797_LOAD_CONSTANT_BUFFER_OFFSET             = 0x238c (offset 15:0)
//   - NVC797_LOAD_CONSTANT_BUFFER(0..15)             = 0x2390..0x23cc
//   - NVC797_BIND_GROUP_CONSTANT_BUFFER(0..4)        = 0x2410 + j*32 (valid 0:0, slot 8:4)
//   - NVC797_SET_TRAP_HANDLER_A / B                  = 0x25f8 / 0x25fc (49-bit VA)
//   - NVC797_SET_COLOR_CLAMP                         = 0x2600 (enable 0:0).
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_AMPERE_CONSTBUF_WINDOW610_HPP
#define NV_AMPERE_CONSTBUF_WINDOW610_HPP

#include "NVAmpere3dState610.hpp"

// Verified clc797.h method byte offsets.
#define NV_C797_SET_WINDOW_OFFSET_X                    0x0df8u
#define NV_C797_SET_WINDOW_OFFSET_Y                    0x0dfcu
#define NV_C797_SET_SURFACE_CLIP_HORIZONTAL            0x0ff4u
#define NV_C797_SET_SURFACE_CLIP_VERTICAL              0x0ff8u
#define NV_C797_SET_WINDOW_ORIGIN                      0x13acu
#define NV_C797_SET_COLOR_COMPRESSION_0                0x19e0u
#define NV_C797_SET_CB_SELECTOR_A                      0x2380u
#define NV_C797_LOAD_CB_OFFSET                         0x238cu
#define NV_C797_LOAD_CB_0                              0x2390u
#define NV_C797_BIND_GROUP_CB_BASE                     0x2410u
#define NV_C797_BIND_GROUP_CB_STRIDE                   32u
#define NV_C797_SET_3D_TRAP_HANDLER_A                  0x25f8u
#define NV_C797_SET_COLOR_CLAMP                        0x2600u

// Verified Ampere constant buffer & pipeline group limits.
#define NV_C797_CB_ALIGN_BYTES                         256u
#define NV_C797_CB_MAX_SIZE_BYTES                      65536u
#define NV_C797_CB_MAX_INLINE_DWORDS                   16u
#define NV_C797_CB_MAX_SHADER_SLOT                     17u

#define NV_C797_STAGE_GROUP_VERTEX                     0u
#define NV_C797_STAGE_GROUP_TESS_CTRL                  1u
#define NV_C797_STAGE_GROUP_TESS_EVAL                  2u
#define NV_C797_STAGE_GROUP_GEOMETRY                   3u
#define NV_C797_STAGE_GROUP_FRAGMENT                   4u
#define NV_C797_STAGE_GROUP_MAX                        4u

#define NV_C797_WINDOW_ORIGIN_UPPER_LEFT               0u
#define NV_C797_WINDOW_ORIGIN_LOWER_LEFT               1u

struct NVAmpereWindowClipConfig610 {
    NVU32 windowOffsetX;
    NVU32 windowOffsetY;
    NVU32 clipX;
    NVU32 clipY;
    NVU32 clipWidth;
    NVU32 clipHeight;
    NVU32 originMode; // 0 = UPPER_LEFT (Metal/Vulkan), 1 = LOWER_LEFT (OpenGL)
    bool flipY;
    bool colorClampEnable;
};

static inline bool nvC797ConstBufDescValid(NVGspWprU64 gpuVa40, NVU32 sizeBytes)
{
    if (!sizeBytes || sizeBytes > NV_C797_CB_MAX_SIZE_BYTES ||
        (sizeBytes & (NV_C797_CB_ALIGN_BYTES - 1u)) != 0u)
        return false;
    return nvAmpereComputeVa40Valid(gpuVa40, sizeBytes, NV_C797_CB_ALIGN_BYTES);
}

// Select active 0xC797 constant buffer (4 dwords: header + SIZE + ADDR_HI + ADDR_LO).
static inline NVGspRm610Status nvC797EmitConstBufSelect(
    NVAmpere3dStream610 *s, NVGspWprU64 gpuVa40, NVU32 sizeBytes)
{
    if (!s || !nvC797ConstBufDescValid(gpuVa40, sizeBytes))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 4u))
        return NV_GSP_RM610_ERR_SIZE;

    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_CB_SELECTOR_A, 3u);
    s->push[p++] = sizeBytes & 0x1ffffu;
    s->push[p++] = static_cast<NVU32>((gpuVa40 >> 32) & 0xffu);
    s->push[p++] = static_cast<NVU32>(gpuVa40 & 0xffffffffull);
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Bind or unbind the selected constant buffer on one 3D shader stage group (0..4) & slot (0..17) (2 dwords).
static inline NVGspRm610Status nvC797EmitConstBufBindGroup(
    NVAmpere3dStream610 *s, NVU32 stageGroup, NVU32 shaderSlot, bool valid)
{
    if (!s || stageGroup > NV_C797_STAGE_GROUP_MAX || shaderSlot > NV_C797_CB_MAX_SHADER_SLOT)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 2u))
        return NV_GSP_RM610_ERR_SIZE;

    const NVU32 method = NV_C797_BIND_GROUP_CB_BASE + stageGroup * NV_C797_BIND_GROUP_CB_STRIDE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, method, 1u);
    s->push[p++] = (valid ? 1u : 0u) | ((shaderSlot & 0x1fu) << 4);
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Inline push-constant upload (1..16 dwords, e.g. 4x4 MVP matrix) directly into a selected CB (6 + dwordCount dwords).
static inline NVGspRm610Status nvC797EmitConstBufInlineUpload(
    NVAmpere3dStream610 *s,
    NVGspWprU64 cbGpuVa40, NVU32 cbSizeBytes,
    NVU32 byteOffset, const NVU32 *dwords, NVU32 dwordCount)
{
    if (!s || !dwords || !dwordCount || dwordCount > NV_C797_CB_MAX_INLINE_DWORDS ||
        !nvC797ConstBufDescValid(cbGpuVa40, cbSizeBytes) ||
        (byteOffset & 3u) != 0u ||
        byteOffset > cbSizeBytes ||
        static_cast<NVGspWprU64>(byteOffset) + static_cast<NVGspWprU64>(dwordCount) * 4ull > cbSizeBytes)
        return NV_GSP_RM610_ERR_ARGUMENT;

    const NVU32 need = 6u + dwordCount;
    if (!nvAmpere3dStreamReserve(s, need))
        return NV_GSP_RM610_ERR_SIZE;

    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_CB_SELECTOR_A, 4u);
    s->push[p++] = cbSizeBytes & 0x1ffffu;
    s->push[p++] = static_cast<NVU32>((cbGpuVa40 >> 32) & 0xffu);
    s->push[p++] = static_cast<NVU32>(cbGpuVa40 & 0xffffffffull);
    s->push[p++] = byteOffset & 0xffffu;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_LOAD_CB_0, dwordCount);
    for (NVU32 i = 0u; i < dwordCount; ++i)
        s->push[p++] = dwords[i];
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Configure window offset, surface clip rectangle, Metal/OpenGL window origin, and color clamp (10 dwords).
static inline NVGspRm610Status nvC797EmitWindowAndSurfaceClip(
    NVAmpere3dStream610 *s, const NVAmpereWindowClipConfig610 *cfg)
{
    if (!s || !cfg ||
        cfg->windowOffsetX > 0x1ffffu || cfg->windowOffsetY > 0x3ffffu ||
        cfg->clipX > 0xffffu || cfg->clipY > 0xffffu ||
        !cfg->clipWidth || cfg->clipWidth > 0xffffu ||
        !cfg->clipHeight || cfg->clipHeight > 0xffffu ||
        cfg->originMode > NV_C797_WINDOW_ORIGIN_LOWER_LEFT)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 10u))
        return NV_GSP_RM610_ERR_SIZE;

    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_WINDOW_OFFSET_X, 2u);
    s->push[p++] = cfg->windowOffsetX & 0x1ffffu;
    s->push[p++] = cfg->windowOffsetY & 0x3ffffu;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_SURFACE_CLIP_HORIZONTAL, 2u);
    s->push[p++] = (cfg->clipX & 0xffffu) | ((cfg->clipWidth & 0xffffu) << 16);
    s->push[p++] = (cfg->clipY & 0xffffu) | ((cfg->clipHeight & 0xffffu) << 16);
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_WINDOW_ORIGIN, 1u);
    s->push[p++] = (cfg->originMode & 1u) | (cfg->flipY ? (1u << 4) : 0u);
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_COLOR_CLAMP, 1u);
    s->push[p++] = cfg->colorClampEnable ? 1u : 0u;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Configure per-MRT (0..7) lossless framebuffer color compression bitmask in one 9-dword burst.
static inline NVGspRm610Status nvC797EmitColorCompressionMask(
    NVAmpere3dStream610 *s, NVU32 mrtEnableMask8)
{
    if (!s || (mrtEnableMask8 & ~0xffu) != 0u)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 9u))
        return NV_GSP_RM610_ERR_SIZE;

    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_COLOR_COMPRESSION_0, 8u);
    for (NVU32 i = 0u; i < 8u; ++i)
        s->push[p++] = (mrtEnableMask8 >> i) & 1u;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Configure 49-bit VA 3D shader exception/debug trap handler (256-byte aligned, or 0 to disable) (3 dwords).
static inline NVGspRm610Status nvC797Emit3dTrapHandler(
    NVAmpere3dStream610 *s, NVGspWprU64 trapHandlerGpuVa49)
{
    if (!s) return NV_GSP_RM610_ERR_ARGUMENT;
    if (trapHandlerGpuVa49 != 0ull &&
        !nvAmpereComputeVa49Valid(trapHandlerGpuVa49, 256u, 256u))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 3u))
        return NV_GSP_RM610_ERR_SIZE;

    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_3D_TRAP_HANDLER_A, 2u);
    s->push[p++] = static_cast<NVU32>((trapHandlerGpuVa49 >> 32) & 0x1ffffu);
    s->push[p++] = static_cast<NVU32>(trapHandlerGpuVa49 & 0xffffffffull);
    s->count = p;
    return NV_GSP_RM610_OK;
}

#endif // NV_AMPERE_CONSTBUF_WINDOW610_HPP
