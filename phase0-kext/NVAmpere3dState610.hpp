// SPDX-License-Identifier: MIT
// GA107 Ampere 3D Graphics Engine (AMPERE_B = 0xC797, SM 8.6) full pipeline
// state & indexed-draw command stream builder (depth/stencil, vertex streams,
// index buffers, constant buffers, alpha blend, face culling, TIC/TSC texture
// & sampler pools, and fenced GPFIFO submission).
//
// All method offsets and bitfields verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/class/clc797.h:
//   SET_INDEX_BUFFER_SIZE_A/B = 0x0238/0x023c (:417-421)
//   DRAW_INDEX_BUFFER_BEGIN_END_A/B = 0x0268/0x026c (:472-476)
//   SET_VERTEX_STREAM_SIZE_A/B(j) = 0x0600/0x0604 + j*8 (:844-848)
//   SET_Z_CLEAR_VALUE = 0x0d90 (:1256)
//   SET_ZT_A/B/FORMAT/BLOCK_SIZE = 0x0fe0..0x0fec (:1643-1674, ZF32=0x0A, Z24S8=0x14, Z16=0x13)
//   SET_VERTEX_ATTRIBUTE_A(i) = 0x1160 + i*4 (:2127-2163)
//   SET_ZT_SIZE_A/B/C = 0x1228/0x122c/0x1230 (:2325-2334)
//   SET_DEPTH_TEST = 0x12cc (:2413), SET_DEPTH_WRITE = 0x12e8 (:2454), SET_DEPTH_FUNC = 0x130c (:2480)
//   SET_BLEND_COLOR_OP/SOURCE_COEFF/DEST_COEFF = 0x1340/0x1344/0x1348 (:2559-2613)
//   SET_BLEND_ALPHA_OP/SOURCE_COEFF/DEST_COEFF = 0x134c/0x1350/0x1358 (:2652-2711)
//   SET_BLEND(i) = 0x1360 + i*4 (:2755)
//   INVALIDATE_SAMPLER_CACHE_NO_WFI = 0x1424 (:2922), INVALIDATE_TEXTURE_HEADER_CACHE_NO_WFI = 0x1428 (:2928)
//   SET_ZT_SELECT = 0x1538 (:3050)
//   SET_TEX_SAMPLER_POOL_A/B/C = 0x155c/0x1560/0x1564 (:3075-3082)
//   SET_TEX_HEADER_POOL_A/B/C = 0x1574/0x1578/0x157c (:3092-3099)
//   SET_INDEX_BUFFER_A/B/E = 0x17c8/0x17cc/0x17d8 (:3488-3498, U16=1, U32=2)
//   OGL_SET_CULL/FRONT_FACE/CULL_FACE = 0x1918/0x191c/0x1920 (:3645-3659)
//   SET_VERTEX_STREAM_A_FORMAT/LOCATION_A/B(j) = 0x1c00/0x1c04/0x1c08 + j*16 (:4012-4022)
//   SET_CONSTANT_BUFFER_SELECTOR_A/B/C = 0x2380/0x2384/0x2388 (:4365-4372)
//   BIND_GROUP_CONSTANT_BUFFER(j) = 0x2410 + j*32 (:4392-4396).
//
// Dependency-free: no IOKit headers, no heap allocation, no direct MMIO.

#ifndef NV_AMPERE_3D_STATE610_HPP
#define NV_AMPERE_3D_STATE610_HPP

#include "NVAmpere3d610.hpp"

// Additional clc797.h method byte offsets.
#define NV_C797_SET_INDEX_BUFFER_SIZE_A               0x0238u
#define NV_C797_DRAW_INDEX_BUFFER_BEGIN_END_A         0x0268u
#define NV_C797_SET_VERTEX_STREAM_SIZE_A(j)           (0x0600u + (j) * 8u)
#define NV_C797_SET_Z_CLEAR_VALUE                     0x0d90u
#define NV_C797_SET_ZT_A                              0x0fe0u
#define NV_C797_SET_VERTEX_ATTRIBUTE_A(i)             (0x1160u + (i) * 4u)
#define NV_C797_SET_ZT_SIZE_A                         0x1228u
#define NV_C797_SET_DEPTH_TEST                        0x12ccu
#define NV_C797_SET_DEPTH_WRITE                       0x12e8u
#define NV_C797_SET_DEPTH_FUNC                        0x130cu
#define NV_C797_SET_BLEND_COLOR_OP                    0x1340u
#define NV_C797_SET_BLEND_ALPHA_OP                    0x134cu
#define NV_C797_SET_BLEND_ALPHA_DEST_COEFF            0x1358u
#define NV_C797_SET_BLEND(i)                          (0x1360u + (i) * 4u)
#define NV_C797_INVALIDATE_SAMPLER_CACHE_NO_WFI       0x1424u
#define NV_C797_INVALIDATE_TEX_HEADER_CACHE_NO_WFI    0x1428u
#define NV_C797_SET_ZT_SELECT                         0x1538u
#define NV_C797_SET_TEX_SAMPLER_POOL_A                0x155cu
#define NV_C797_SET_TEX_HEADER_POOL_A                 0x1574u
#define NV_C797_SET_INDEX_BUFFER_A                    0x17c8u
#define NV_C797_SET_INDEX_BUFFER_E                    0x17d8u
#define NV_C797_OGL_SET_CULL                          0x1918u
#define NV_C797_SET_VERTEX_STREAM_A_FORMAT(j)         (0x1c00u + (j) * 16u)
#define NV_C797_SET_CB_SELECTOR_A                     0x2380u
#define NV_C797_BIND_GROUP_CB(j)                      (0x2410u + (j) * 32u)

// clc797.h enum encodings.
#define NV_C797_ZT_FORMAT_ZF32                        0x0000000au
#define NV_C797_ZT_FORMAT_Z16                         0x00000013u
#define NV_C797_ZT_FORMAT_Z24S8                       0x00000014u
#define NV_C797_DEPTH_FUNC_LESS                       0x00000201u
#define NV_C797_DEPTH_FUNC_LEQUAL                     0x00000203u
#define NV_C797_DEPTH_FUNC_ALWAYS                     0x00000207u
#define NV_C797_CLEAR_SURFACE_Z_BIT                   (1u << 0)
#define NV_C797_CLEAR_SURFACE_STENCIL_BIT             (1u << 1)
#define NV_C797_BLEND_OP_ADD                          0x00008006u
#define NV_C797_BLEND_COEFF_ZERO                      0x00004000u
#define NV_C797_BLEND_COEFF_ONE                       0x00004001u
#define NV_C797_BLEND_COEFF_SRC_ALPHA                 0x00004302u
#define NV_C797_BLEND_COEFF_ONE_MINUS_SRC_ALPHA       0x00004303u
#define NV_C797_FRONT_FACE_CW                         0x00000900u
#define NV_C797_FRONT_FACE_CCW                        0x00000901u
#define NV_C797_CULL_FACE_FRONT                       0x00000404u
#define NV_C797_CULL_FACE_BACK                        0x00000405u
#define NV_C797_INDEX_SIZE_U16                        0x00000001u
#define NV_C797_INDEX_SIZE_U32                        0x00000002u
#define NV_C797_ATTR_WIDTH_R32G32B32A32               0x01u
#define NV_C797_ATTR_WIDTH_R32G32B32                  0x02u
#define NV_C797_ATTR_WIDTH_R32G32                     0x04u
#define NV_C797_ATTR_NUM_UNORM                        0x02u
#define NV_C797_ATTR_NUM_FLOAT                        0x07u
#define NV_C797_BIND_GROUP_VERTEX                     0u
#define NV_C797_BIND_GROUP_PIXEL                      4u

#define NV_C797_STREAM_MAX_DWORDS                     256u
#define NV_C797_STREAM_FENCE_RESERVE_DWORDS           7u // WAIT_FOR_IDLE(2) + REPORT_SEMAPHORE(5)

struct NVAmpere3dStream610 {
    NVU32 push[NV_C797_STREAM_MAX_DWORDS];
    NVU32 count;
    bool finalized;
};

static inline void nvAmpere3dStreamReset(NVAmpere3dStream610 *s)
{
    if (!s) return;
    *s = {};
}

static inline bool nvAmpere3dStreamReserve(const NVAmpere3dStream610 *s, NVU32 dwords)
{
    if (!s || s->finalized) return false;
    return dwords <= (NV_C797_STREAM_MAX_DWORDS - NV_C797_STREAM_FENCE_RESERVE_DWORDS) - s->count;
}

static inline NVGspRm610Status nvAmpere3dStreamBeginColorTarget(
    NVAmpere3dStream610 *s, const NVAmpere3dColorTarget *rt)
{
    if (!s || !rt || !nvAmpere3dTargetValid(*rt, nullptr)) return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 19u)) return NV_GSP_RM610_ERR_SIZE;
    s->count = nvAmpere3dEmitColorTargetAndClip(*rt, s->push, s->count);
    return NV_GSP_RM610_OK;
}

struct NVAmpere3dDepthTarget {
    NVGspWprU64 gpuVa; // 40-bit VA, 256-byte aligned
    NVU32 width;
    NVU32 height;
    NVU32 format;      // ZF32, Z16, or Z24S8
    NVU32 blockHeightGobsLog2; // 0..5 (ONE_GOB..THIRTYTWO_GOBS)
};

static inline NVGspRm610Status nvAmpere3dEmitDepthTarget(
    NVAmpere3dStream610 *s, const NVAmpere3dDepthTarget *zt)
{
    if (!s || !zt || !zt->width || !zt->height ||
        zt->width > NV_C797_MAX_DIM || zt->height > NV_C797_MAX_DIM ||
        zt->blockHeightGobsLog2 > 5u)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (zt->format != NV_C797_ZT_FORMAT_ZF32 &&
        zt->format != NV_C797_ZT_FORMAT_Z16 &&
        zt->format != NV_C797_ZT_FORMAT_Z24S8)
        return NV_GSP_RM610_ERR_ARGUMENT;
    const NVU32 bpp = (zt->format == NV_C797_ZT_FORMAT_Z16) ? 2u : 4u;
    const NVGspWprU64 bytes = static_cast<NVGspWprU64>(zt->width) * zt->height * bpp;
    if (!nvAmpereComputeVa40Valid(zt->gpuVa, bytes, 256u)) return NV_GSP_RM610_ERR_ARGUMENT;
    // SET_ZT_A..BLOCK_SIZE(5) + SET_ZT_SIZE_A..C(4) + SET_ZT_SELECT(2) = 11 dwords
    if (!nvAmpere3dStreamReserve(s, 11u)) return NV_GSP_RM610_ERR_SIZE;

    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_ZT_A, 4u);
    s->push[p++] = static_cast<NVU32>((zt->gpuVa >> 32) & 0xffu);
    s->push[p++] = static_cast<NVU32>(zt->gpuVa & 0xffffffffull);
    s->push[p++] = zt->format;
    s->push[p++] = (zt->blockHeightGobsLog2 & 0xfu) << 4;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_ZT_SIZE_A, 3u);
    s->push[p++] = zt->width;
    s->push[p++] = zt->height;
    s->push[p++] = 1u;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_ZT_SELECT, 1u);
    s->push[p++] = 1u;
    s->count = p;
    return NV_GSP_RM610_OK;
}

static inline NVGspRm610Status nvAmpere3dEmitDepthState(
    NVAmpere3dStream610 *s, bool testEnable, bool writeEnable, NVU32 depthFunc)
{
    if (!s) return NV_GSP_RM610_ERR_ARGUMENT;
    if (depthFunc < 0x200u || depthFunc > 0x207u) return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 6u)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_DEPTH_TEST, 1u);
    s->push[p++] = testEnable ? 1u : 0u;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_DEPTH_WRITE, 1u);
    s->push[p++] = writeEnable ? 1u : 0u;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_DEPTH_FUNC, 1u);
    s->push[p++] = depthFunc;
    s->count = p;
    return NV_GSP_RM610_OK;
}

static inline NVGspRm610Status nvAmpere3dEmitClearColorAndDepth(
    NVAmpere3dStream610 *s, const NVU32 rgbaFloatBits[4], NVU32 zFloatBits, bool clearColor, bool clearZ)
{
    if (!s || (!clearColor && !clearZ)) return NV_GSP_RM610_ERR_ARGUMENT;
    if (clearColor && !rgbaFloatBits) return NV_GSP_RM610_ERR_ARGUMENT;
    const NVU32 need = (clearColor ? 5u : 0u) + (clearZ ? 2u : 0u) + 2u;
    if (!nvAmpere3dStreamReserve(s, need)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    if (clearColor) {
        s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_COLOR_CLEAR_VALUE0, 4u);
        for (NVU32 i = 0u; i < 4u; ++i) s->push[p++] = rgbaFloatBits[i];
    }
    if (clearZ) {
        s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_Z_CLEAR_VALUE, 1u);
        s->push[p++] = zFloatBits;
    }
    NVU32 mask = (clearColor ? NV_C797_CLEAR_SURFACE_RGBA_MRT0 : 0u) |
                 (clearZ ? NV_C797_CLEAR_SURFACE_Z_BIT : 0u);
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_CLEAR_SURFACE, 1u);
    s->push[p++] = mask;
    s->count = p;
    return NV_GSP_RM610_OK;
}

static inline NVGspRm610Status nvAmpere3dEmitBlendAndCull(
    NVAmpere3dStream610 *s,
    bool blendEnable, NVU32 srcCoeff, NVU32 dstCoeff,
    bool cullEnable, NVU32 frontFace, NVU32 cullFace)
{
    if (!s) return NV_GSP_RM610_ERR_ARGUMENT;
    if (frontFace != NV_C797_FRONT_FACE_CW && frontFace != NV_C797_FRONT_FACE_CCW)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (cullFace != NV_C797_CULL_FACE_FRONT && cullFace != NV_C797_CULL_FACE_BACK)
        return NV_GSP_RM610_ERR_ARGUMENT;
    // SET_BLEND(2) + COLOR_OP..DEST(4) + ALPHA_OP/SRC(3) + ALPHA_DEST(2) + OGL_CULL/FRONT/CULL_FACE(4) = 15 dwords
    if (!nvAmpere3dStreamReserve(s, 15u)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_BLEND(0u), 1u);
    s->push[p++] = blendEnable ? 1u : 0u;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_BLEND_COLOR_OP, 3u);
    s->push[p++] = NV_C797_BLEND_OP_ADD;
    s->push[p++] = srcCoeff;
    s->push[p++] = dstCoeff;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_BLEND_ALPHA_OP, 2u);
    s->push[p++] = NV_C797_BLEND_OP_ADD;
    s->push[p++] = srcCoeff;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_BLEND_ALPHA_DEST_COEFF, 1u);
    s->push[p++] = dstCoeff;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_OGL_SET_CULL, 3u);
    s->push[p++] = cullEnable ? 1u : 0u;
    s->push[p++] = frontFace;
    s->push[p++] = cullFace;
    s->count = p;
    return NV_GSP_RM610_OK;
}

static inline NVGspRm610Status nvAmpere3dEmitVertexAttribute(
    NVAmpere3dStream610 *s, NVU32 attrIdx, NVU32 streamIdx, NVU32 byteOffset,
    NVU32 compWidthCode, NVU32 numTypeCode)
{
    if (!s || attrIdx >= 32u || streamIdx >= 32u || byteOffset > 0x3fffu ||
        compWidthCode > 0x3fu || !numTypeCode || numTypeCode > 7u)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 2u)) return NV_GSP_RM610_ERR_SIZE;
    const NVU32 val = (streamIdx & 0x1fu) |
                      ((byteOffset & 0x3fffu) << 7) |
                      ((compWidthCode & 0x3fu) << 21) |
                      ((numTypeCode & 0x7u) << 27);
    s->push[s->count++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_VERTEX_ATTRIBUTE_A(attrIdx), 1u);
    s->push[s->count++] = val;
    return NV_GSP_RM610_OK;
}

static inline NVGspRm610Status nvAmpere3dEmitVertexStream(
    NVAmpere3dStream610 *s, NVU32 streamIdx, NVU32 strideBytes,
    NVGspWprU64 bufferGpuVa, NVGspWprU64 bufferSizeBytes)
{
    if (!s || streamIdx >= 32u || !strideBytes || strideBytes > 0xfffu ||
        !nvAmpereComputeVa40Valid(bufferGpuVa, bufferSizeBytes, 4u))
        return NV_GSP_RM610_ERR_ARGUMENT;
    // FORMAT + LOCATION_A/B (4) + SIZE_A/B (3) = 7 dwords
    if (!nvAmpere3dStreamReserve(s, 7u)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_VERTEX_STREAM_A_FORMAT(streamIdx), 3u);
    s->push[p++] = (strideBytes & 0xfffu) | (1u << 12); // ENABLE_TRUE
    s->push[p++] = static_cast<NVU32>((bufferGpuVa >> 32) & 0xffu);
    s->push[p++] = static_cast<NVU32>(bufferGpuVa & 0xffffffffull);
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_VERTEX_STREAM_SIZE_A(streamIdx), 2u);
    s->push[p++] = static_cast<NVU32>((bufferSizeBytes >> 32) & 0xffu);
    s->push[p++] = static_cast<NVU32>(bufferSizeBytes & 0xffffffffull);
    s->count = p;
    return NV_GSP_RM610_OK;
}

static inline NVGspRm610Status nvAmpere3dEmitConstantBuffer(
    NVAmpere3dStream610 *s, NVU32 bindGroup, NVU32 shaderSlot,
    NVGspWprU64 cbGpuVa, NVU32 cbSizeBytes)
{
    if (!s || bindGroup > 4u || shaderSlot >= 16u ||
        !cbSizeBytes || (cbSizeBytes & 255u) != 0u || cbSizeBytes > 65536u ||
        !nvAmpereComputeVa40Valid(cbGpuVa, cbSizeBytes, 256u))
        return NV_GSP_RM610_ERR_ARGUMENT;
    // SELECTOR_A/B/C(4) + BIND_GROUP_CB(2) = 6 dwords
    if (!nvAmpere3dStreamReserve(s, 6u)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_CB_SELECTOR_A, 3u);
    s->push[p++] = cbSizeBytes & 0x1ffffu;
    s->push[p++] = static_cast<NVU32>((cbGpuVa >> 32) & 0xffu);
    s->push[p++] = static_cast<NVU32>(cbGpuVa & 0xffffffffull);
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_BIND_GROUP_CB(bindGroup), 1u);
    s->push[p++] = 1u | ((shaderSlot & 0x1fu) << 4);
    s->count = p;
    return NV_GSP_RM610_OK;
}

static inline NVGspRm610Status nvAmpere3dEmitTexturePools(
    NVAmpere3dStream610 *s,
    NVGspWprU64 ticPoolGpuVa, NVU32 ticMaxIndex,
    NVGspWprU64 tscPoolGpuVa, NVU32 tscMaxIndex)
{
    if (!s || !ticMaxIndex || ticMaxIndex > 0x3fffffu || !tscMaxIndex || tscMaxIndex > 0xfffffu ||
        !nvAmpereComputeVa40Valid(ticPoolGpuVa, static_cast<NVGspWprU64>(ticMaxIndex) * 32ull, 32u) ||
        !nvAmpereComputeVa40Valid(tscPoolGpuVa, static_cast<NVGspWprU64>(tscMaxIndex) * 32ull, 32u))
        return NV_GSP_RM610_ERR_ARGUMENT;
    // TIC(4) + TSC(4) + INVALIDATE_SAMPLER & TEX_HEADER(3) = 11 dwords
    if (!nvAmpere3dStreamReserve(s, 11u)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_TEX_HEADER_POOL_A, 3u);
    s->push[p++] = static_cast<NVU32>((ticPoolGpuVa >> 32) & 0xffu);
    s->push[p++] = static_cast<NVU32>(ticPoolGpuVa & 0xffffffffull);
    s->push[p++] = ticMaxIndex;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_TEX_SAMPLER_POOL_A, 3u);
    s->push[p++] = static_cast<NVU32>((tscPoolGpuVa >> 32) & 0xffu);
    s->push[p++] = static_cast<NVU32>(tscPoolGpuVa & 0xffffffffull);
    s->push[p++] = tscMaxIndex;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_INVALIDATE_SAMPLER_CACHE_NO_WFI, 2u);
    s->push[p++] = 0u; // LINES_ALL
    s->push[p++] = 0u; // LINES_ALL
    s->count = p;
    return NV_GSP_RM610_OK;
}

static inline NVGspRm610Status nvAmpere3dEmitIndexedDraw(
    NVAmpere3dStream610 *s,
    NVGspWprU64 indexBufGpuVa, NVGspWprU64 indexBufBytes, NVU32 indexSizeCode,
    NVU32 primitiveOp, NVU32 firstIndex, NVU32 indexCount)
{
    if (!s || (indexSizeCode != NV_C797_INDEX_SIZE_U16 && indexSizeCode != NV_C797_INDEX_SIZE_U32) ||
        !indexCount || primitiveOp > 0x0eu)
        return NV_GSP_RM610_ERR_ARGUMENT;
    const NVU32 elemBytes = (indexSizeCode == NV_C797_INDEX_SIZE_U16) ? 2u : 4u;
    const NVGspWprU64 neededBytes = (static_cast<NVGspWprU64>(firstIndex) + indexCount) * elemBytes;
    if (neededBytes > indexBufBytes || !nvAmpereComputeVa40Valid(indexBufGpuVa, indexBufBytes, elemBytes))
        return NV_GSP_RM610_ERR_ARGUMENT;
    // IB_A/B(3) + IB_SIZE_A/B(3) + IB_E(2) + BEGIN(2) + DRAW_INDEX_A/B(3) + END(2) = 15 dwords
    if (!nvAmpere3dStreamReserve(s, 15u)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_INDEX_BUFFER_A, 2u);
    s->push[p++] = static_cast<NVU32>((indexBufGpuVa >> 32) & 0xffu);
    s->push[p++] = static_cast<NVU32>(indexBufGpuVa & 0xffffffffull);
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_INDEX_BUFFER_SIZE_A, 2u);
    s->push[p++] = static_cast<NVU32>((indexBufBytes >> 32) & 0xffu);
    s->push[p++] = static_cast<NVU32>(indexBufBytes & 0xffffffffull);
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_INDEX_BUFFER_E, 1u);
    s->push[p++] = indexSizeCode;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_BEGIN, 1u);
    s->push[p++] = primitiveOp;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_DRAW_INDEX_BUFFER_BEGIN_END_A, 2u);
    s->push[p++] = firstIndex;
    s->push[p++] = indexCount;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_END, 1u);
    s->push[p++] = 0u;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Finalize any assembled NVAmpere3dStream610 with WAIT_FOR_IDLE +
// SET_REPORT_SEMAPHORE_A/B/C/D and submit via the audited 610 executor!
static inline NVGspCeSubmit610Status nvAmpere3dSubmitStreamAndWait610(
    const NVAmpere3dChannelState610 *channel,
    NVGspCeSubmitState610 *state,
    const NVGspCeSubmitIo610 *io,
    const NVGspRunTiming *timing,
    const NVGspCeSubmitBudget610 *budget,
    NVAmpere3dStream610 *stream,
    NVGspWprU64 pushGpuVa, NVU32 pushOffsetBytes, NVGspWprU64 fenceGpuVa,
    NVAmpereComputeDispatchResult610 *out)
{
    if (!out) return NV_CE_SUBMIT610_ERR_INPUT;
    NVAmpereComputeDispatchResult610 res = {};
    res.status = NV_CE_SUBMIT610_NOT_ATTEMPTED;
    res.stage = NV_CE_SUBMIT610_STAGE_PREFLIGHT;
    res.doorbellBar0Reg = NV_CE_SUBMIT610_DOORBELL_BAR0_REG;
    if (state) res.obligations = state->obligations;
    if (!channel || !stream || stream->finalized || !stream->count ||
        stream->count > NV_C797_STREAM_MAX_DWORDS - NV_C797_STREAM_FENCE_RESERVE_DWORDS) {
        res.status = NV_CE_SUBMIT610_ERR_INPUT;
        *out = res;
        return res.status;
    }

    const auto view = nvAmpere3dToExecChannelView(*channel);
    const auto pre = nvAmpereComputeValidateSubmitPreflight610(&view, state, io, timing, budget);
    if (pre != NV_CE_SUBMIT610_OBSERVED_COMPLETE) { res.status = pre; *out = res; return res.status; }

    if (!nvAmpereComputeVa40Valid(fenceGpuVa, 4ull, 4u)) {
        res.status = NV_CE_SUBMIT610_ERR_PLAN;
        *out = res;
        return res.status;
    }
    const NVU32 totalDwords = stream->count + NV_C797_STREAM_FENCE_RESERVE_DWORDS;
    const NVU32 totalBytes = totalDwords * 4u;
    if (nvGspCeRangesOverlap64(pushGpuVa, totalBytes, fenceGpuVa, 4ull)) {
        res.status = NV_CE_SUBMIT610_ERR_PLAN;
        *out = res;
        return res.status;
    }
    NVSubmitU64 gpEntry = 0ull;
    if (nvSubmitGpfifoEntry(pushGpuVa, totalBytes, &gpEntry) != NV_SUBMIT_PLAN_OK) {
        res.status = NV_CE_SUBMIT610_ERR_PLAN;
        *out = res;
        return res.status;
    }

    const NVGspWprU64 targetFence = state->nextFenceValue;
    const NVU32 payload = static_cast<NVU32>(targetFence & 0xffffffffull);
    NVU32 p = stream->count;
    stream->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_WAIT_FOR_IDLE, 1u);
    stream->push[p++] = 0u;
    stream->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_REPORT_SEMAPHORE_A, 4u);
    stream->push[p++] = static_cast<NVU32>((fenceGpuVa >> 32) & 0xffu);
    stream->push[p++] = static_cast<NVU32>(fenceGpuVa & 0xffffffffull);
    stream->push[p++] = payload;
    stream->push[p++] = NV_C797_REPORT_SEMAPHORE_RELEASE_ALL_WRITES;
    stream->count = p;
    stream->finalized = true;

    nvAmpereComputeExecuteFencedPush610(
        &view, state, io, timing, budget,
        stream->push, stream->count, pushOffsetBytes, gpEntry, targetFence, &res);
    *out = res;
    return res.status;
}

#endif // NV_AMPERE_3D_STATE610_HPP
