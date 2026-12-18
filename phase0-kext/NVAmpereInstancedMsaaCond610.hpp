// SPDX-License-Identifier: MIT
// GA107 Ampere 3D (AMPERE_B = 0xC797) Predicated / Conditional Rendering,
// Hardware Instanced Vertex-Array & Indexed Draws (`baseVertex`/`baseInstance`,
// per-stream instance frequency), Programmable MSAA Sample Locations & Shader
// Exception Control (`clc797.h`).
//
// All method byte offsets and bitfields verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/class/clc797.h
// using Clang `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - NVC797_SET_RENDER_ENABLE_CONTROL                          = 0x030c
//   - NVC797_SET_ANTI_ALIAS_RASTER                              = 0x0fb8
//   - NVC797_SET_ANTI_ALIAS_SAMPLE_POSITIONS(0..3)              = 0x11e0..0x11ec
//   - NVC797_DRAW_VERTEX_ARRAY_BEGIN_END_INSTANCE_FIRST / SUBS  = 0x1214 / 0x1218
//   - NVC797_SET_GLOBAL_BASE_VERTEX_INDEX / INSTANCE_INDEX      = 0x1434 / 0x1438
//   - NVC797_SET_SHADER_EXCEPTIONS                              = 0x1528
//   - NVC797_SET_RENDER_ENABLE_A / B / C                        = 0x1550..0x1558
//   - NVC797_SET_ANTI_ALIAS                                     = 0x15d0
//   - NVC797_DRAW_INDEX_BUFFER{32,16,8}_BEGIN_END_INSTANCE_*    = 0x17e4..0x17f8
//   - NVC797_SET_VERTEX_STREAM_INSTANCE_A(0..15)                = 0x1880..0x18bc
//   - NVC797_SET_RENDER_ENABLE_OVERRIDE                         = 0x1944
//   - NVC797_SET_VERTEX_STREAM_A_FREQUENCY(0..15)               = 0x1c0c + j*16.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_AMPERE_INSTANCED_MSAA_COND610_HPP
#define NV_AMPERE_INSTANCED_MSAA_COND610_HPP

#include "NVAmpere3dState610.hpp"

// Verified clc797.h method byte offsets.
#define NV_C797_SET_RENDER_ENABLE_CONTROL              0x030cu
#define NV_C797_SET_ANTI_ALIAS_RASTER                  0x0fb8u
#define NV_C797_SET_ANTI_ALIAS_SAMPLE_POS_0            0x11e0u
#define NV_C797_DRAW_VA_INST_FIRST                     0x1214u
#define NV_C797_DRAW_VA_INST_SUBSEQUENT                0x1218u
#define NV_C797_SET_GLOBAL_BASE_VERTEX_IDX             0x1434u
#define NV_C797_SET_GLOBAL_BASE_INSTANCE_IDX           0x1438u
#define NV_C797_SET_SHADER_EXCEPTIONS                  0x1528u
#define NV_C797_SET_RENDER_ENABLE_A                    0x1550u
#define NV_C797_SET_ANTI_ALIAS                         0x15d0u
#define NV_C797_DRAW_IB32_INST_FIRST                   0x17e4u
#define NV_C797_DRAW_IB16_INST_FIRST                   0x17e8u
#define NV_C797_DRAW_IB8_INST_FIRST                    0x17ecu
#define NV_C797_DRAW_IB32_INST_SUBSEQUENT              0x17f0u
#define NV_C797_DRAW_IB16_INST_SUBSEQUENT              0x17f4u
#define NV_C797_DRAW_IB8_INST_SUBSEQUENT               0x17f8u
#define NV_C797_SET_VERTEX_STREAM_INST_A_BASE          0x1880u
#define NV_C797_SET_RENDER_ENABLE_OVERRIDE             0x1944u
#define NV_C797_SET_VERTEX_STREAM_A_FREQ_BASE          0x1c0cu

// Verified render-enable modes & overrides.
#define NV_C797_RENDER_ENABLE_FALSE                    0u
#define NV_C797_RENDER_ENABLE_TRUE                     1u
#define NV_C797_RENDER_ENABLE_CONDITIONAL              2u
#define NV_C797_RENDER_ENABLE_IF_EQUAL                 3u
#define NV_C797_RENDER_ENABLE_IF_NOT_EQUAL             4u

#define NV_C797_RENDER_OVERRIDE_USE_ENABLE             0u
#define NV_C797_RENDER_OVERRIDE_ALWAYS                 1u
#define NV_C797_RENDER_OVERRIDE_NEVER                  2u

// Verified MSAA sample count modes (SET_ANTI_ALIAS / SET_ANTI_ALIAS_RASTER).
#define NV_C797_MSAA_1X1                               0u
#define NV_C797_MSAA_2X2                               2u
#define NV_C797_MSAA_4X2_D3D                           4u
#define NV_C797_MSAA_2X1_D3D                           5u
#define NV_C797_MSAA_4X4                               6u

// Verified compact draw limits & index formats.
#define NV_C797_COMPACT_DRAW_MAX_START                 0xffffu
#define NV_C797_COMPACT_DRAW_MAX_COUNT                 0xfffu
#define NV_C797_COMPACT_DRAW_MAX_TOPOLOGY              0x0eu
#define NV_C797_COMPACT_DRAW_MAX_INSTANCES             64u
#define NV_C797_IDX_FMT_U8                             0u
#define NV_C797_IDX_FMT_U16                            1u
#define NV_C797_IDX_FMT_U32                            2u

struct NVAmpereSamplePos610 {
    NVU32 x4; // 0..15 (1/16 pixel grid)
    NVU32 y4; // 0..15 (1/16 pixel grid)
};

// Emit predicated / conditional rendering state (8 dwords).
static inline NVGspRm610Status nvC797EmitRenderEnablePredicate(
    NVAmpere3dStream610 *s,
    NVU32 mode, NVGspWprU64 predicateGpuVa40,
    bool conditionalLoadConstBuf, NVU32 overrideMode)
{
    if (!s || mode > NV_C797_RENDER_ENABLE_IF_NOT_EQUAL ||
        overrideMode > NV_C797_RENDER_OVERRIDE_NEVER)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (mode >= NV_C797_RENDER_ENABLE_CONDITIONAL &&
        !nvAmpereComputeVa40Valid(predicateGpuVa40, 16u, 16u))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 8u))
        return NV_GSP_RM610_ERR_SIZE;

    const NVGspWprU64 va = (mode >= NV_C797_RENDER_ENABLE_CONDITIONAL) ? predicateGpuVa40 : 0ull;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_RENDER_ENABLE_A, 3u);
    s->push[p++] = static_cast<NVU32>((va >> 32) & 0xffu);
    s->push[p++] = static_cast<NVU32>(va & 0xffffffffull);
    s->push[p++] = mode & 0x7u;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_RENDER_ENABLE_CONTROL, 1u);
    s->push[p++] = conditionalLoadConstBuf ? 1u : 0u;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_RENDER_ENABLE_OVERRIDE, 1u);
    s->push[p++] = overrideMode & 0x3u;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Configure per-vertex-stream (0..15) instancing enable & step frequency divisor (4 dwords).
static inline NVGspRm610Status nvC797EmitVertexStreamInstance(
    NVAmpere3dStream610 *s, NVU32 streamIndex, bool isInstanced, NVU32 frequencyDivisor)
{
    if (!s || streamIndex >= 16u || (isInstanced && frequencyDivisor == 0u))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 4u))
        return NV_GSP_RM610_ERR_SIZE;

    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL,
                              NV_C797_SET_VERTEX_STREAM_INST_A_BASE + streamIndex * 4u, 1u);
    s->push[p++] = isInstanced ? 1u : 0u;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL,
                              NV_C797_SET_VERTEX_STREAM_A_FREQ_BASE + streamIndex * 16u, 1u);
    s->push[p++] = isInstanced ? frequencyDivisor : 0u;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Set global base vertex & base instance indices for subsequent draws (3 dwords).
static inline NVGspRm610Status nvC797EmitGlobalBaseVertexInstance(
    NVAmpere3dStream610 *s, NVU32 baseVertex, NVU32 baseInstance)
{
    if (!s) return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 3u)) return NV_GSP_RM610_ERR_SIZE;

    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_GLOBAL_BASE_VERTEX_IDX, 2u);
    s->push[p++] = baseVertex;
    s->push[p++] = baseInstance;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Emit compact instanced vertex-array draw: FIRST + (instanceCount - 1) * SUBSEQUENT.
static inline NVGspRm610Status nvC797EmitInstancedVertexArrayDraw(
    NVAmpere3dStream610 *s,
    NVU32 startVertex, NVU32 vertexCount, NVU32 topology, NVU32 instanceCount)
{
    if (!s || startVertex > NV_C797_COMPACT_DRAW_MAX_START ||
        !vertexCount || vertexCount > NV_C797_COMPACT_DRAW_MAX_COUNT ||
        topology > NV_C797_COMPACT_DRAW_MAX_TOPOLOGY ||
        !instanceCount || instanceCount > NV_C797_COMPACT_DRAW_MAX_INSTANCES)
        return NV_GSP_RM610_ERR_ARGUMENT;

    const NVU32 need = 2u + ((instanceCount > 1u) ? (1u + (instanceCount - 1u)) : 0u);
    if (!nvAmpere3dStreamReserve(s, need)) return NV_GSP_RM610_ERR_SIZE;

    const NVU32 word = (startVertex & 0xffffu) | ((vertexCount & 0xfffu) << 16) | ((topology & 0xfu) << 28);
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_DRAW_VA_INST_FIRST, 1u);
    s->push[p++] = word;
    if (instanceCount > 1u) {
        s->push[p++] = nvPbHeader(NV_PB_SEC_OP_NON_INC_METHOD, NV_3D_SUBCHANNEL,
                                  NV_C797_DRAW_VA_INST_SUBSEQUENT, instanceCount - 1u);
        for (NVU32 i = 1u; i < instanceCount; ++i)
            s->push[p++] = word;
    }
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Emit compact instanced indexed draw for 8/16/32-bit index buffers.
static inline NVGspRm610Status nvC797EmitInstancedIndexBufferDraw(
    NVAmpere3dStream610 *s, NVU32 indexFmt,
    NVU32 firstIndex, NVU32 indexCount, NVU32 topology, NVU32 instanceCount)
{
    if (!s || indexFmt > NV_C797_IDX_FMT_U32 ||
        firstIndex > NV_C797_COMPACT_DRAW_MAX_START ||
        !indexCount || indexCount > NV_C797_COMPACT_DRAW_MAX_COUNT ||
        topology > NV_C797_COMPACT_DRAW_MAX_TOPOLOGY ||
        !instanceCount || instanceCount > NV_C797_COMPACT_DRAW_MAX_INSTANCES)
        return NV_GSP_RM610_ERR_ARGUMENT;

    const NVU32 need = 2u + ((instanceCount > 1u) ? (1u + (instanceCount - 1u)) : 0u);
    if (!nvAmpere3dStreamReserve(s, need)) return NV_GSP_RM610_ERR_SIZE;

    NVU32 mFirst = NV_C797_DRAW_IB32_INST_FIRST;
    NVU32 mSubs  = NV_C797_DRAW_IB32_INST_SUBSEQUENT;
    if (indexFmt == NV_C797_IDX_FMT_U16) {
        mFirst = NV_C797_DRAW_IB16_INST_FIRST;
        mSubs  = NV_C797_DRAW_IB16_INST_SUBSEQUENT;
    } else if (indexFmt == NV_C797_IDX_FMT_U8) {
        mFirst = NV_C797_DRAW_IB8_INST_FIRST;
        mSubs  = NV_C797_DRAW_IB8_INST_SUBSEQUENT;
    }

    const NVU32 word = (firstIndex & 0xffffu) | ((indexCount & 0xfffu) << 16) | ((topology & 0xfu) << 28);
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, mFirst, 1u);
    s->push[p++] = word;
    if (instanceCount > 1u) {
        s->push[p++] = nvPbHeader(NV_PB_SEC_OP_NON_INC_METHOD, NV_3D_SUBCHANNEL, mSubs, instanceCount - 1u);
        for (NVU32 i = 1u; i < instanceCount; ++i)
            s->push[p++] = word;
    }
    s->count = p;
    return NV_GSP_RM610_OK;
}

static inline bool nvC797MsaaModeValid(NVU32 msaaMode)
{
    return msaaMode == NV_C797_MSAA_1X1 || msaaMode == NV_C797_MSAA_2X2 ||
           msaaMode == NV_C797_MSAA_4X2_D3D || msaaMode == NV_C797_MSAA_2X1_D3D ||
           msaaMode == NV_C797_MSAA_4X4;
}

// Configure MSAA mode (1x/2x/4x/8x/16x) & programmable 4-bit subpixel sample locations (9 dwords).
static inline NVGspRm610Status nvC797EmitMsaaRasterAndSamplePositions(
    NVAmpere3dStream610 *s, NVU32 msaaMode,
    const NVAmpereSamplePos610 positions[16])
{
    if (!s || !positions || !nvC797MsaaModeValid(msaaMode))
        return NV_GSP_RM610_ERR_ARGUMENT;
    for (NVU32 i = 0u; i < 16u; ++i) {
        if (positions[i].x4 > 15u || positions[i].y4 > 15u)
            return NV_GSP_RM610_ERR_ARGUMENT;
    }
    if (!nvAmpere3dStreamReserve(s, 9u))
        return NV_GSP_RM610_ERR_SIZE;

    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_ANTI_ALIAS, 1u);
    s->push[p++] = msaaMode;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_ANTI_ALIAS_RASTER, 1u);
    s->push[p++] = msaaMode;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_ANTI_ALIAS_SAMPLE_POS_0, 4u);
    for (NVU32 w = 0u; w < 4u; ++w) {
        const NVU32 b = w * 4u;
        s->push[p++] = (positions[b + 0u].x4 & 0xfu) |
                       ((positions[b + 0u].y4 & 0xfu) << 4) |
                       ((positions[b + 1u].x4 & 0xfu) << 8) |
                       ((positions[b + 1u].y4 & 0xfu) << 12) |
                       ((positions[b + 2u].x4 & 0xfu) << 16) |
                       ((positions[b + 2u].y4 & 0xfu) << 20) |
                       ((positions[b + 3u].x4 & 0xfu) << 24) |
                       ((positions[b + 3u].y4 & 0xfu) << 28);
    }
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Enable or disable 3D shader exception reporting (2 dwords).
static inline NVGspRm610Status nvC797EmitShaderExceptionsEnable(
    NVAmpere3dStream610 *s, bool enable)
{
    if (!s) return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 2u)) return NV_GSP_RM610_ERR_SIZE;

    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_SHADER_EXCEPTIONS, 1u);
    s->push[p++] = enable ? 1u : 0u;
    s->count = p;
    return NV_GSP_RM610_OK;
}

#endif // NV_AMPERE_INSTANCED_MSAA_COND610_HPP
