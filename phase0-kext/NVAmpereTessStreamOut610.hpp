// SPDX-License-Identifier: MIT
// GA107 Ampere 3D (AMPERE_B = 0xC797) Hardware Tessellation, Transform Feedback
// (Stream-Out Buffers 0..3), 3D Shader Local Memory (Register Spill/Stack),
// User Clip/Cull Planes (0..7), and Provoking Vertex Command Stream Encoders.
//
// All method byte offsets & enums verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/class/clc797.h
// using Clang `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - SET_TESSELLATION_PARAMETERS..LOD_V1 = 0x0320..0x0330, SET_PATCH = 0x0dcc, CUT_HEIGHT = 0x1008
//   - SET_STREAM_OUT_BUFFER_ENABLE(j)..LOAD_WRITE_POINTER(j) = 0x0380+j*32 .. 0x0390+j*32 (j=0..3)
//   - SET_STREAM_OUT_CONTROL_STREAM(j)..STRIDE(j) = 0x0700+j*16 .. 0x0708+j*16 (j=0..3)
//   - SET_STREAM_OUTPUT = 0x0744
//   - SET_SHADER_LOCAL_MEMORY_WINDOW = 0x077c, SET_SHADER_LOCAL_MEMORY_A..E = 0x0790..0x07a0
//   - SET_USER_CLIP_ENABLE = 0x1510, SET_PROVOKING_VERTEX = 0x1684, SET_USER_CLIP_OP = 0x1940.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_AMPERE_TESS_STREAM_OUT610_HPP
#define NV_AMPERE_TESS_STREAM_OUT610_HPP

#include "NVAmpereRasterState610.hpp"

// Verified clc797.h method byte offsets.
#define NV_C797_SET_TESS_PARAMETERS                    0x0320u
#define NV_C797_SET_SO_BUF_ENABLE(j)                   (0x0380u + (j) * 32u)
#define NV_C797_SET_SO_CTRL_STREAM(j)                  (0x0700u + (j) * 16u)
#define NV_C797_SET_STREAM_OUTPUT                      0x0744u
#define NV_C797_SET_SHADER_LMEM_WINDOW                 0x077cu
#define NV_C797_SET_SHADER_LMEM_A                      0x0790u
#define NV_C797_SET_PATCH                              0x0dccu
#define NV_C797_SET_TESS_CUT_HEIGHT                    0x1008u
#define NV_C797_SET_USER_CLIP_ENABLE                   0x1510u
#define NV_C797_SET_PROVOKING_VERTEX                   0x1684u
#define NV_C797_SET_USER_CLIP_OP                       0x1940u

// Verified clc797.h tessellation enums.
#define NV_C797_TESS_DOMAIN_ISOLINE                    0u
#define NV_C797_TESS_DOMAIN_TRIANGLE                   1u
#define NV_C797_TESS_DOMAIN_QUAD                       2u
#define NV_C797_TESS_SPACING_INTEGER                   0u
#define NV_C797_TESS_SPACING_FRAC_ODD                  1u
#define NV_C797_TESS_SPACING_FRAC_EVEN                 2u
#define NV_C797_TESS_OUT_POINTS                        0u
#define NV_C797_TESS_OUT_LINES                         1u
#define NV_C797_TESS_OUT_TRIANGLES_CW                  2u
#define NV_C797_TESS_OUT_TRIANGLES_CCW                 3u

#define NV_C797_SO_MAX_BUFFERS                         4u
#define NV_C797_PROVOKING_FIRST                        0u
#define NV_C797_PROVOKING_LAST                         1u

struct NVAmpereTessConfig610 {
    NVU32 patchSize;          // 1..32 control points
    NVU32 domainType;         // 0..2 (ISOLINE/TRIANGLE/QUAD)
    NVU32 spacing;            // 0..2 (INTEGER/FRAC_ODD/FRAC_EVEN)
    NVU32 outputPrimitives;   // 0..3 (POINTS/LINES/TRI_CW/TRI_CCW)
    NVU32 outerLodFloatBits[4]; // U0, V0, U1, V1 (IEEE-754 finite positive!)
    NVU32 cutHeight;          // 0..31
};

struct NVAmpereStreamOutBuf610 {
    NVU32 slot;               // 0..3
    bool enable;
    NVGspWprU64 gpuVa;        // 40-bit VA, 4B aligned when enabled
    NVU32 sizeBytes;          // > 0, 4B aligned when enabled
    NVU32 startOffsetBytes;   // < sizeBytes, 4B aligned
    NVU32 streamSelect;       // 0..3
    NVU32 componentCount;     // 1..128 when enabled
    NVU32 strideBytes;        // >= componentCount*4, 4B aligned when enabled
};

// Configure hardware tessellator & patch control-point count (10 dwords).
static inline NVGspRm610Status nvC797EmitTessellationConfig(
    NVAmpere3dStream610 *s, const NVAmpereTessConfig610 *cfg)
{
    if (!s || !cfg || !cfg->patchSize || cfg->patchSize > 32u ||
        cfg->domainType > NV_C797_TESS_DOMAIN_QUAD ||
        cfg->spacing > NV_C797_TESS_SPACING_FRAC_EVEN ||
        cfg->outputPrimitives > NV_C797_TESS_OUT_TRIANGLES_CCW ||
        cfg->cutHeight > 31u)
        return NV_GSP_RM610_ERR_ARGUMENT;
    for (NVU32 i = 0u; i < 4u; ++i) {
        if (!nvC797FloatBitsPositiveFinite(cfg->outerLodFloatBits[i]))
            return NV_GSP_RM610_ERR_ARGUMENT;
    }
    if (!nvAmpere3dStreamReserve(s, 10u)) return NV_GSP_RM610_ERR_SIZE;

    const NVU32 tessParams = (cfg->domainType & 0x3u) |
                             ((cfg->spacing & 0x3u) << 4) |
                             ((cfg->outputPrimitives & 0x3u) << 8);
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_TESS_PARAMETERS, 5u);
    s->push[p++] = tessParams;
    s->push[p++] = cfg->outerLodFloatBits[0];
    s->push[p++] = cfg->outerLodFloatBits[1];
    s->push[p++] = cfg->outerLodFloatBits[2];
    s->push[p++] = cfg->outerLodFloatBits[3];
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_PATCH, 1u);
    s->push[p++] = cfg->patchSize;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_TESS_CUT_HEIGHT, 1u);
    s->push[p++] = cfg->cutHeight;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Configure one Stream-Out / Transform Feedback buffer slot 0..3 (2 or 10 dwords).
static inline NVGspRm610Status nvC797EmitStreamOutBuffer(
    NVAmpere3dStream610 *s, const NVAmpereStreamOutBuf610 *buf)
{
    if (!s || !buf || buf->slot >= NV_C797_SO_MAX_BUFFERS)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!buf->enable) {
        if (!nvAmpere3dStreamReserve(s, 2u)) return NV_GSP_RM610_ERR_SIZE;
        s->push[s->count++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_SO_BUF_ENABLE(buf->slot), 1u);
        s->push[s->count++] = 0u;
        return NV_GSP_RM610_OK;
    }
    if (!buf->sizeBytes || (buf->sizeBytes & 3u) != 0u ||
        buf->startOffsetBytes >= buf->sizeBytes || (buf->startOffsetBytes & 3u) != 0u ||
        buf->streamSelect > 3u || !buf->componentCount || buf->componentCount > 128u ||
        (buf->strideBytes & 3u) != 0u || buf->strideBytes < buf->componentCount * 4u ||
        !nvAmpereComputeVa40Valid(buf->gpuVa, buf->sizeBytes, 4u))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 10u)) return NV_GSP_RM610_ERR_SIZE;

    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_SO_BUF_ENABLE(buf->slot), 5u);
    s->push[p++] = 1u;
    s->push[p++] = static_cast<NVU32>((buf->gpuVa >> 32) & 0xffu);
    s->push[p++] = static_cast<NVU32>(buf->gpuVa & 0xffffffffull);
    s->push[p++] = buf->sizeBytes;
    s->push[p++] = buf->startOffsetBytes;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_SO_CTRL_STREAM(buf->slot), 3u);
    s->push[p++] = buf->streamSelect;
    s->push[p++] = buf->componentCount;
    s->push[p++] = buf->strideBytes;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Toggle master Stream-Out / Transform Feedback enable (2 dwords: 0x0744).
static inline NVGspRm610Status nvC797EmitStreamOutputEnable(NVAmpere3dStream610 *s, bool enable)
{
    if (!s) return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 2u)) return NV_GSP_RM610_ERR_SIZE;
    s->push[s->count++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_STREAM_OUTPUT, 1u);
    s->push[s->count++] = enable ? 1u : 0u;
    return NV_GSP_RM610_OK;
}

// Bind 3D Shader Local Memory (register spill / stack backing, 8 dwords: 0x077c + 0x0790..0x07a0).
static inline NVGspRm610Status nvC797EmitShaderLocalMemory3d(
    NVAmpere3dStream610 *s,
    NVU32 windowBaseAddress,
    NVGspWprU64 backingGpuVa, NVGspWprU64 backingSizeBytes, NVU32 defaultBytesPerWarp)
{
    if (!s || !backingSizeBytes || (backingSizeBytes >= (1ull << 38)) ||
        (backingSizeBytes & 0xffull) != 0ull ||
        !defaultBytesPerWarp || (defaultBytesPerWarp & 0xffu) != 0u || defaultBytesPerWarp >= (1u << 26) ||
        !nvAmpereComputeVa40Valid(backingGpuVa, backingSizeBytes, 256u))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 8u)) return NV_GSP_RM610_ERR_SIZE;

    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_SHADER_LMEM_WINDOW, 1u);
    s->push[p++] = windowBaseAddress;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_SHADER_LMEM_A, 5u);
    s->push[p++] = static_cast<NVU32>((backingGpuVa >> 32) & 0xffu);
    s->push[p++] = static_cast<NVU32>(backingGpuVa & 0xffffffffull);
    s->push[p++] = static_cast<NVU32>((backingSizeBytes >> 32) & 0x3fu);
    s->push[p++] = static_cast<NVU32>(backingSizeBytes & 0xffffffffull);
    s->push[p++] = defaultBytesPerWarp;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Configure 8 user clip/cull planes (plane i op at bit i*4!) & flat-shading provoking vertex (6 dwords).
static inline NVGspRm610Status nvC797EmitUserClipAndProvokingVertex(
    NVAmpere3dStream610 *s, NVU32 enablePlaneMask8, NVU32 cullOpPlaneMask8, NVU32 provokingVertex)
{
    if (!s || (enablePlaneMask8 & ~0xffu) != 0u || (cullOpPlaneMask8 & ~0xffu) != 0u ||
        provokingVertex > NV_C797_PROVOKING_LAST)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 6u)) return NV_GSP_RM610_ERR_SIZE;

    NVU32 opWord = 0u;
    for (NVU32 i = 0u; i < 8u; ++i) {
        if (cullOpPlaneMask8 & (1u << i)) opWord |= (1u << (i * 4u));
    }
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_USER_CLIP_ENABLE, 1u);
    s->push[p++] = enablePlaneMask8;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_USER_CLIP_OP, 1u);
    s->push[p++] = opWord;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_PROVOKING_VERTEX, 1u);
    s->push[p++] = provokingVertex;
    s->count = p;
    return NV_GSP_RM610_OK;
}

#endif // NV_AMPERE_TESS_STREAM_OUT610_HPP
