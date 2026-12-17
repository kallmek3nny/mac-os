// SPDX-License-Identifier: MIT
// GA107 Ampere 3D Graphics Engine (AMPERE_B = 0xC797, SM 8.6) 610.57.04 channel
// bring-up, linear pitch BGRA8 color-target clear & vertex-array draw pushbuffer
// encoders, and callback-driven fenced 3D submission & semaphore completion runner.
//
// 610.57.04 source anchors (reference/open-gpu-kernel-modules):
//   src/common/sdk/nvidia/inc/class/clc797.h:
//     AMPERE_B = 0xC797 (:32), SET_OBJECT = 0x0000 (:34),
//     WAIT_FOR_IDLE = 0x0110 (:52),
//     DRAW_VERTEX_ARRAY_BEGIN_END_A/B = 0x0270/0x0274 (:478-482),
//     SET_COLOR_TARGET_A/B/WIDTH/HEIGHT/FORMAT/MEMORY/THIRD_DIMENSION(0) =
//       0x0800..0x0818 (:955-1064, FORMAT_V_A8R8G8B8 = 0xCF :985,
//       MEMORY_LAYOUT_PITCH = 1 << 12 :1058),
//     SET_VIEWPORT_SCALE_X/Y/Z(0) = 0x0a00..0x0a08 (:1075-1082),
//     SET_VIEWPORT_OFFSET_X/Y/Z(0) = 0x0a0c..0x0a14 (:1084-1091),
//     SET_COLOR_CLEAR_VALUE(0..3) = 0x0d80..0x0d8c (:1253),
//     SET_SCISSOR_ENABLE/HORIZONTAL/VERTICAL(0) = 0x0e00..0x0e08 (:1495-1506),
//     SET_SURFACE_CLIP_HORIZONTAL/VERTICAL = 0x0ff4/0x0ff8 (:1679-1685),
//     SET_CT_SELECT = 0x121c (:2286),
//     END = 0x1614 (:3318), BEGIN = 0x1618 (:3321, OP_TRIANGLES = 0x4 :3327),
//     SET_VIEWPORT_SCALE_OFFSET = 0x192c (:3666),
//     CLEAR_SURFACE = 0x19d0 (:3854, R/G/B/A = bits 2..5 = 0x3c),
//     SET_REPORT_SEMAPHORE_A/B/C/D = 0x1b00..0x1b0c (:3913-3992,
//       RELEASE_AFTER_ALL_PRECEEDING_WRITES_COMPLETE (1<<4) |
//       PIPELINE_LOCATION_ALL (0xF<<12) | STRUCTURE_SIZE_ONE_WORD (1<<28)),
//     SET_PIPELINE_SHADER(j) = 0x2000+j*64 (:4233, TYPE_VERTEX=1, TYPE_PIXEL=5),
//     SET_PIPELINE_REGISTER_COUNT(j) = 0x200c+j*64 (:4251),
//     SET_PIPELINE_PROGRAM_ADDRESS_A/B(j) = 0x2014/0x2018+j*64 (:4257-4261).
//
// Dependency-free: no IOKit headers, no heap allocation, no direct MMIO.

#ifndef NV_AMPERE_3D610_HPP
#define NV_AMPERE_3D610_HPP

#include "NVAmpereCompute610.hpp"

#define NV_GSP_RM_CLASS_AMPERE_B                    0x0000c797u
#define NV_3D_SUBCHANNEL                            0u

// clc797.h method byte offsets.
#define NV_C797_SET_OBJECT                          0x0000u
#define NV_C797_WAIT_FOR_IDLE                       0x0110u
#define NV_C797_DRAW_VERTEX_ARRAY_BEGIN_END_A       0x0270u
#define NV_C797_DRAW_VERTEX_ARRAY_BEGIN_END_B       0x0274u
#define NV_C797_SET_COLOR_TARGET_A0                 0x0800u
#define NV_C797_SET_COLOR_TARGET_B0                 0x0804u
#define NV_C797_SET_COLOR_TARGET_WIDTH0             0x0808u
#define NV_C797_SET_COLOR_TARGET_HEIGHT0            0x080cu
#define NV_C797_SET_COLOR_TARGET_FORMAT0            0x0810u
#define NV_C797_SET_COLOR_TARGET_MEMORY0            0x0814u
#define NV_C797_SET_COLOR_TARGET_THIRD_DIM0         0x0818u
#define NV_C797_SET_VIEWPORT_SCALE_X0               0x0a00u
#define NV_C797_SET_COLOR_CLEAR_VALUE0              0x0d80u
#define NV_C797_SET_SCISSOR_ENABLE0                 0x0e00u
#define NV_C797_SET_SURFACE_CLIP_HORIZONTAL         0x0ff4u
#define NV_C797_SET_CT_SELECT                       0x121cu
#define NV_C797_END                                 0x1614u
#define NV_C797_BEGIN                               0x1618u
#define NV_C797_SET_VIEWPORT_SCALE_OFFSET           0x192cu
#define NV_C797_CLEAR_SURFACE                       0x19d0u
#define NV_C797_SET_REPORT_SEMAPHORE_A              0x1b00u
#define NV_C797_SET_PIPELINE_SHADER(j)              (0x2000u + (j) * 64u)
#define NV_C797_SET_PIPELINE_REGISTER_COUNT(j)      (0x200cu + (j) * 64u)
#define NV_C797_SET_PIPELINE_PROGRAM_ADDRESS_A(j)   (0x2014u + (j) * 64u)

// clc797.h field encodings.
#define NV_C797_COLOR_FORMAT_A8R8G8B8               0x000000cfu
#define NV_C797_COLOR_FORMAT_X8R8G8B8               0x000000e6u
#define NV_C797_COLOR_MEMORY_LAYOUT_PITCH           (1u << 12)
#define NV_C797_CLEAR_SURFACE_RGBA_MRT0             ((1u << 2) | (1u << 3) | (1u << 4) | (1u << 5))
#define NV_C797_BEGIN_OP_POINTS                     0x00000000u
#define NV_C797_BEGIN_OP_LINES                      0x00000001u
#define NV_C797_BEGIN_OP_TRIANGLES                  0x00000004u
#define NV_C797_BEGIN_OP_TRIANGLE_STRIP             0x00000005u
#define NV_C797_SHADER_STAGE_VERTEX                 1u
#define NV_C797_SHADER_STAGE_PIXEL                  5u
#define NV_C797_PIPELINE_SHADER_ENABLE_VERTEX       (1u | (1u << 4))
#define NV_C797_PIPELINE_SHADER_ENABLE_PIXEL        (1u | (5u << 4))
// OPERATION_RELEASE (0) | FLUSH_DISABLE_FALSE (0) |
// RELEASE_AFTER_ALL_PRECEEDING_WRITES_COMPLETE (1<<4) |
// PIPELINE_LOCATION_ALL (0xF<<12) | STRUCTURE_SIZE_ONE_WORD (1<<28).
#define NV_C797_REPORT_SEMAPHORE_RELEASE_ALL_WRITES ((1u << 4) | (0xfu << 12) | (1u << 28))

#define NV_C797_MAX_DIM                             16384u
#define NV_C797_CLEAR_PUSH_DWORDS                   33u
#define NV_C797_DRAW_PUSH_DWORDS                    54u

// ---------------------------------------------------------------------------
// 1. Pure AMPERE_B (0xC797) 3D Clear & Draw Pushbuffer Encoders
// ---------------------------------------------------------------------------

struct NVAmpere3dColorTarget {
    NVGspWprU64 gpuVa;       // 40-bit GPU VA, 64-byte aligned for pitch RT
    NVU32 width;             // 1..16384
    NVU32 height;            // 1..16384
    NVU32 strideBytes;       // >= width * 4, multiple of 64
    NVU32 format;            // NV_C797_COLOR_FORMAT_A8R8G8B8 or X8R8G8B8
};

struct NVAmpere3dClearPlan {
    NVU32 push[NV_C797_CLEAR_PUSH_DWORDS];
    NVU32 pushDwords;
    NVU32 pushBytes;
    NVGspWprU64 pushGpuVa;
    NVGspWprU64 fenceGpuVa;
    NVU32 fencePayload;
    NVGspWprU64 gpfifoEntry;
};

static inline bool nvAmpere3dTargetValid(const NVAmpere3dColorTarget &rt, NVGspWprU64 *bytesOut)
{
    if (!rt.width || !rt.height || rt.width > NV_C797_MAX_DIM || rt.height > NV_C797_MAX_DIM)
        return false;
    if (rt.format != NV_C797_COLOR_FORMAT_A8R8G8B8 && rt.format != NV_C797_COLOR_FORMAT_X8R8G8B8)
        return false;
    if ((rt.strideBytes & 63u) != 0u || rt.strideBytes < rt.width * 4u)
        return false;
    const NVGspWprU64 total = static_cast<NVGspWprU64>(rt.strideBytes) *
                              static_cast<NVGspWprU64>(rt.height);
    if (!nvAmpereComputeVa40Valid(rt.gpuVa, total, 64u)) return false;
    if (bytesOut) *bytesOut = total;
    return true;
}

static inline NVU32 nvAmpere3dEmitColorTargetAndClip(
    const NVAmpere3dColorTarget &rt, NVU32 *push, NVU32 p)
{
    // SET_OBJECT = AMPERE_B (2 dwords)
    push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_OBJECT, 1u);
    push[p++] = NV_GSP_RM_CLASS_AMPERE_B;
    // SET_COLOR_TARGET_A0..THIRD_DIM0 (8 dwords: header + 7 words; pitch mode uses strideBytes in WIDTH!)
    push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_COLOR_TARGET_A0, 7u);
    push[p++] = static_cast<NVU32>((rt.gpuVa >> 32) & 0xffu);
    push[p++] = static_cast<NVU32>(rt.gpuVa & 0xffffffffull);
    push[p++] = rt.strideBytes;
    push[p++] = rt.height;
    push[p++] = rt.format;
    push[p++] = NV_C797_COLOR_MEMORY_LAYOUT_PITCH;
    push[p++] = 1u;
    // SET_CT_SELECT: target_count=1, target0=0 (2 dwords)
    push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_CT_SELECT, 1u);
    push[p++] = 1u;
    // SET_SURFACE_CLIP_HORIZONTAL & VERTICAL (3 dwords)
    push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_SURFACE_CLIP_HORIZONTAL, 2u);
    push[p++] = (rt.width << 16);
    push[p++] = (rt.height << 16);
    // SET_SCISSOR_ENABLE0, HORIZONTAL0, VERTICAL0 (4 dwords)
    push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_SCISSOR_ENABLE0, 3u);
    push[p++] = 1u;
    push[p++] = (rt.width << 16);
    push[p++] = (rt.height << 16);
    return p; // 19 dwords emitted
}

// Compose a 33-dword fenced 3D hardware RGBA color-target clear pushbuffer.
static inline NVGspRm610Status nvAmpere3dPlanClearPass(
    const NVAmpere3dColorTarget *rt,
    const NVU32 clearRgbaFloatBits[4],
    NVGspWprU64 pushGpuVa,
    NVGspWprU64 fenceGpuVa,
    NVU32 fencePayload,
    NVAmpere3dClearPlan *out)
{
    if (!rt || !clearRgbaFloatBits || !out) return NV_GSP_RM610_ERR_ARGUMENT;
    NVGspWprU64 rtBytes = 0ull;
    if (!nvAmpere3dTargetValid(*rt, &rtBytes)) return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpereComputeVa40Valid(fenceGpuVa, 4ull, 4u)) return NV_GSP_RM610_ERR_ARGUMENT;

    const NVU32 totalBytes = NV_C797_CLEAR_PUSH_DWORDS * 4u;
    if (nvGspCeRangesOverlap64(rt->gpuVa, rtBytes, pushGpuVa, totalBytes) ||
        nvGspCeRangesOverlap64(rt->gpuVa, rtBytes, fenceGpuVa, 4ull) ||
        nvGspCeRangesOverlap64(pushGpuVa, totalBytes, fenceGpuVa, 4ull))
        return NV_GSP_RM610_ERR_ARGUMENT;

    NVSubmitU64 gpEntry = 0ull;
    if (nvSubmitGpfifoEntry(pushGpuVa, totalBytes, &gpEntry) != NV_SUBMIT_PLAN_OK)
        return NV_GSP_RM610_ERR_ARGUMENT;

    NVAmpere3dClearPlan staged = {};
    NVU32 p = nvAmpere3dEmitColorTargetAndClip(*rt, staged.push, 0u); // 19 dwords
    // SET_COLOR_CLEAR_VALUE(0..3) (5 dwords)
    staged.push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_COLOR_CLEAR_VALUE0, 4u);
    for (NVU32 i = 0u; i < 4u; ++i) staged.push[p++] = clearRgbaFloatBits[i];
    // CLEAR_SURFACE RGBA MRT0 (2 dwords)
    staged.push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_CLEAR_SURFACE, 1u);
    staged.push[p++] = NV_C797_CLEAR_SURFACE_RGBA_MRT0;
    // WAIT_FOR_IDLE (2 dwords)
    staged.push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_WAIT_FOR_IDLE, 1u);
    staged.push[p++] = 0u;
    // SET_REPORT_SEMAPHORE_A/B/C/D (5 dwords) -> total 19 + 5 + 2 + 2 + 5 = 33 dwords!
    staged.push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_REPORT_SEMAPHORE_A, 4u);
    staged.push[p++] = static_cast<NVU32>((fenceGpuVa >> 32) & 0xffu);
    staged.push[p++] = static_cast<NVU32>(fenceGpuVa & 0xffffffffull);
    staged.push[p++] = fencePayload;
    staged.push[p++] = NV_C797_REPORT_SEMAPHORE_RELEASE_ALL_WRITES;

    staged.pushDwords = p;
    staged.pushBytes = totalBytes;
    staged.pushGpuVa = pushGpuVa;
    staged.fenceGpuVa = fenceGpuVa;
    staged.fencePayload = fencePayload;
    staged.gpfifoEntry = gpEntry;
    *out = staged;
    return NV_GSP_RM610_OK;
}

struct NVAmpere3dDrawConfig {
    NVAmpere3dColorTarget target;
    NVU32 viewportScaleBits[3];  // IEEE-754 float bits for scale X, Y, Z
    NVU32 viewportOffsetBits[3]; // IEEE-754 float bits for offset X, Y, Z
    NVGspWprU64 vertexShaderGpuVa; // 40-bit VA, 256-byte aligned
    NVU32 vertexRegCount;          // 1..255
    NVGspWprU64 pixelShaderGpuVa;  // 40-bit VA, 256-byte aligned
    NVU32 pixelRegCount;           // 1..255
    NVU32 primitiveOp;             // NV_C797_BEGIN_OP_*
    NVU32 firstVertex;
    NVU32 vertexCount;
};

struct NVAmpere3dDrawPlan {
    NVU32 push[NV_C797_DRAW_PUSH_DWORDS];
    NVU32 pushDwords;
    NVU32 pushBytes;
    NVGspWprU64 pushGpuVa;
    NVGspWprU64 fenceGpuVa;
    NVU32 fencePayload;
    NVGspWprU64 gpfifoEntry;
};

// Compose a 54-dword fenced 3D draw pass binding RT0, viewport, vertex/pixel
// shaders, BEGIN -> DRAW_VERTEX_ARRAY -> END -> WAIT_FOR_IDLE -> SEMAPHORE.
static inline NVGspRm610Status nvAmpere3dPlanDrawPass(
    const NVAmpere3dDrawConfig *cfg,
    NVGspWprU64 pushGpuVa,
    NVGspWprU64 fenceGpuVa,
    NVU32 fencePayload,
    NVAmpere3dDrawPlan *out)
{
    if (!cfg || !out) return NV_GSP_RM610_ERR_ARGUMENT;
    NVGspWprU64 rtBytes = 0ull;
    if (!nvAmpere3dTargetValid(cfg->target, &rtBytes)) return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpereComputeVa40Valid(cfg->vertexShaderGpuVa, 256ull, 256u) ||
        !nvAmpereComputeVa40Valid(cfg->pixelShaderGpuVa, 256ull, 256u) ||
        !nvAmpereComputeVa40Valid(fenceGpuVa, 4ull, 4u))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!cfg->vertexRegCount || cfg->vertexRegCount > 255u ||
        !cfg->pixelRegCount || cfg->pixelRegCount > 255u ||
        !cfg->vertexCount || cfg->primitiveOp > 0x0eu)
        return NV_GSP_RM610_ERR_ARGUMENT;

    const NVU32 totalBytes = NV_C797_DRAW_PUSH_DWORDS * 4u;
    if (nvGspCeRangesOverlap64(cfg->target.gpuVa, rtBytes, pushGpuVa, totalBytes) ||
        nvGspCeRangesOverlap64(cfg->target.gpuVa, rtBytes, fenceGpuVa, 4ull) ||
        nvGspCeRangesOverlap64(pushGpuVa, totalBytes, fenceGpuVa, 4ull))
        return NV_GSP_RM610_ERR_ARGUMENT;

    NVSubmitU64 gpEntry = 0ull;
    if (nvSubmitGpfifoEntry(pushGpuVa, totalBytes, &gpEntry) != NV_SUBMIT_PLAN_OK)
        return NV_GSP_RM610_ERR_ARGUMENT;

    NVAmpere3dDrawPlan staged = {};
    NVU32 p = nvAmpere3dEmitColorTargetAndClip(cfg->target, staged.push, 0u); // 19 dwords
    // SET_VIEWPORT_SCALE_OFFSET = TRUE (2 dwords)
    staged.push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_VIEWPORT_SCALE_OFFSET, 1u);
    staged.push[p++] = 1u;
    // SET_VIEWPORT_SCALE_X/Y/Z + OFFSET_X/Y/Z (7 dwords)
    staged.push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_VIEWPORT_SCALE_X0, 6u);
    for (NVU32 i = 0u; i < 3u; ++i) staged.push[p++] = cfg->viewportScaleBits[i];
    for (NVU32 i = 0u; i < 3u; ++i) staged.push[p++] = cfg->viewportOffsetBits[i];
    // Vertex shader stage (j=1): SHADER (2) + REG_COUNT (2) + PROG_ADDR_A/B (3) = 7 dwords
    staged.push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_PIPELINE_SHADER(NV_C797_SHADER_STAGE_VERTEX), 1u);
    staged.push[p++] = NV_C797_PIPELINE_SHADER_ENABLE_VERTEX;
    staged.push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_PIPELINE_REGISTER_COUNT(NV_C797_SHADER_STAGE_VERTEX), 1u);
    staged.push[p++] = cfg->vertexRegCount;
    staged.push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_PIPELINE_PROGRAM_ADDRESS_A(NV_C797_SHADER_STAGE_VERTEX), 2u);
    staged.push[p++] = static_cast<NVU32>((cfg->vertexShaderGpuVa >> 32) & 0xffu);
    staged.push[p++] = static_cast<NVU32>(cfg->vertexShaderGpuVa & 0xffffffffull);
    // Pixel shader stage (j=5): SHADER (2) + REG_COUNT (2) + PROG_ADDR_A/B (3) = 7 dwords
    staged.push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_PIPELINE_SHADER(NV_C797_SHADER_STAGE_PIXEL), 1u);
    staged.push[p++] = NV_C797_PIPELINE_SHADER_ENABLE_PIXEL;
    staged.push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_PIPELINE_REGISTER_COUNT(NV_C797_SHADER_STAGE_PIXEL), 1u);
    staged.push[p++] = cfg->pixelRegCount;
    staged.push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_PIPELINE_PROGRAM_ADDRESS_A(NV_C797_SHADER_STAGE_PIXEL), 2u);
    staged.push[p++] = static_cast<NVU32>((cfg->pixelShaderGpuVa >> 32) & 0xffu);
    staged.push[p++] = static_cast<NVU32>(cfg->pixelShaderGpuVa & 0xffffffffull);
    // BEGIN (2) + DRAW_VERTEX_ARRAY_BEGIN_END_A/B (3) + END (2) = 7 dwords
    staged.push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_BEGIN, 1u);
    staged.push[p++] = cfg->primitiveOp;
    staged.push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_DRAW_VERTEX_ARRAY_BEGIN_END_A, 2u);
    staged.push[p++] = cfg->firstVertex;
    staged.push[p++] = cfg->vertexCount;
    staged.push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_END, 1u);
    staged.push[p++] = 0u;
    // WAIT_FOR_IDLE (2) + SET_REPORT_SEMAPHORE_A/B/C/D (5) = 7 dwords -> total 19+2+7+7+7+7+7? Wait: 19+2+7+7+7+7+5 = 54!
    staged.push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_REPORT_SEMAPHORE_A, 4u);
    staged.push[p++] = static_cast<NVU32>((fenceGpuVa >> 32) & 0xffu);
    staged.push[p++] = static_cast<NVU32>(fenceGpuVa & 0xffffffffull);
    staged.push[p++] = fencePayload;
    staged.push[p++] = NV_C797_REPORT_SEMAPHORE_RELEASE_ALL_WRITES;

    staged.pushDwords = p;
    staged.pushBytes = totalBytes;
    staged.pushGpuVa = pushGpuVa;
    staged.fenceGpuVa = fenceGpuVa;
    staged.fencePayload = fencePayload;
    staged.gpfifoEntry = gpEntry;
    *out = staged;
    return NV_GSP_RM610_OK;
}

// ---------------------------------------------------------------------------
// 2. 610.57.04 3D Graphics Channel Bring-Up, Teardown & Fenced Runner
// ---------------------------------------------------------------------------

struct NVAmpere3dChannelConfig610 {
    NVU32 h3dTsg;
    NVU32 hChannel;
    NVU32 h3dObj;
    NVU32 hObjectError;
    NVU32 hObjectBuffer;
    NVU32 hUserdMemory;
    NVGspWprU64 gpFifoOffset;
    NVU32 gpFifoEntries;
    NVGspWprU64 userdOffset;
    NVU32 processId;
    bool gpGetMapped;
    bool gpPutMapped;
    bool gpFifoMapped;
    bool workSubmissionMapped;
};

struct NVAmpere3dChannelState610 {
    NVU32 hClient;
    NVU32 h3dTsg;
    NVU32 hChannel;
    NVU32 h3dObj;
    NVGspWprU64 gpFifoOffset;
    NVU32 gpFifoEntries;
    NVU32 workSubmitToken;
    bool tsgAllocated;
    bool channelAllocated;
    bool obj3dAllocated;
    bool channelBound;
    bool channelScheduled;
    bool workSubmitTokenReady;
    NVAmpereChannelReadiness readiness;
};

struct NVAmpere3dBringupResult610 {
    NVGspRm610Status status;
    NVGspRpc610Status lastRpcStatus;
    NVU32 lastRmStatus;
    NVChannelU32 readinessVerdict;
    NVAmpere3dChannelState610 channel;
};

static inline NVGspRm610Status nvGspBringupGa107GraphicsChannel610(
    NVGspRpc610Session *session,
    const NVGspRpc610Io *io,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    const NVGspRmCoreHandles610 *core,
    const NVAmpere3dChannelConfig610 *cfg,
    NVGspRmBootstrap610Workspace *workspace,
    NVAmpere3dBringupResult610 *out)
{
    if (!out) return NV_GSP_RM610_ERR_ARGUMENT;
    NVAmpere3dBringupResult610 res = {};
    res.status = NV_GSP_RM610_NOT_ATTEMPTED;
    res.readinessVerdict = NV_CHANNEL_READY_NOT_ATTEMPTED;
    if (!session || !io || !timing || !budget || !shared || !core || !cfg || !workspace) {
        res.status = NV_GSP_RM610_ERR_ARGUMENT;
        *out = res;
        return res.status;
    }
    const NVAmpereComputeChannelConfig610 mirror = {
        cfg->h3dTsg, cfg->hChannel, cfg->h3dObj, cfg->hObjectError, cfg->hObjectBuffer,
        cfg->hUserdMemory, cfg->gpFifoOffset, cfg->gpFifoEntries, cfg->userdOffset,
        cfg->processId, cfg->gpGetMapped, cfg->gpPutMapped, cfg->gpFifoMapped, cfg->workSubmissionMapped
    };
    if (!core->rootAllocated || !core->deviceAllocated || !core->subdeviceAllocated ||
        !core->vaspaceAllocated || !nvAmpereComputeHandlesDistinct(*core, mirror)) {
        res.status = NV_GSP_RM610_ERR_ARGUMENT;
        *out = res;
        return res.status;
    }

    unsigned char chParams[NV_GSP_RM_CHANNEL_ALLOC_PARAMS_BYTES] = {};
    const NVGspChannelAlloc610Input chIn = {
        cfg->hObjectError, cfg->hObjectBuffer, cfg->gpFifoOffset, cfg->gpFifoEntries,
        0u, core->hVaspace, cfg->hUserdMemory, cfg->userdOffset,
        NV_GSP_RM_ENGINE_TYPE_GR0, 0u, cfg->h3dTsg, cfg->processId
    };
    if (nvGspBuildChannelAllocParams610(chIn, chParams) != NV_GSP_RM610_OK) {
        res.status = NV_GSP_RM610_ERR_ARGUMENT;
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
    res.channel.h3dTsg = cfg->h3dTsg;
    res.channel.hChannel = cfg->hChannel;
    res.channel.h3dObj = cfg->h3dObj;
    res.channel.gpFifoOffset = cfg->gpFifoOffset;
    res.channel.gpFifoEntries = cfg->gpFifoEntries;

    NVGspRpc610CallResult rpcRes = {};
    NVGspRmAlloc610ReplyHeader allocHdr = {};
    NVGspRmControl610ReplyHeader ctrlHdr = {};

    // 1. Alloc GR0 TSG under hDevice.
    unsigned char tsgParams[NV_GSP_RM_TSG_ALLOC_PARAMS_BYTES] = {};
    nvGspBuildAllocTsgParams610(0u, 0u, core->hVaspace, NV_GSP_RM_ENGINE_TYPE_GR0, tsgParams);
    const NVGspRmAlloc610Request tsgReq = {
        core->hClient, core->hDevice, cfg->h3dTsg, NV_GSP_RM_CLASS_KEPLER_CHANNEL_GROUP_A,
        NV_GSP_RM_RPC_FLAGS_NONE, tsgParams, sizeof(tsgParams)
    };
    auto st = nvGspRmAlloc610(
        session, io, timing, budget, shared, sharedCapacity,
        workspace->reqBuf, sizeof(workspace->reqBuf), workspace->respBuf, sizeof(workspace->respBuf),
        workspace->txScratch, sizeof(workspace->txScratch), workspace->rxScratch, sizeof(workspace->rxScratch),
        &tsgReq, nullptr, 0u, &allocHdr, &rpcRes);
    res.lastRpcStatus = rpcRes.status; res.lastRmStatus = allocHdr.status;
    if (st != NV_GSP_RM610_OK) { res.status = st; *out = res; return res.status; }
    res.channel.tsgAllocated = true;

    // 2. Alloc AMPERE_CHANNEL_GPFIFO_A (0xC56F) under h3dTsg.
    const NVGspRmAlloc610Request chReq = {
        core->hClient, cfg->h3dTsg, cfg->hChannel, NV_GSP_RM_CLASS_AMPERE_CHANNEL_GPFIFO_A,
        NV_GSP_RM_RPC_FLAGS_NONE, chParams, sizeof(chParams)
    };
    allocHdr = {};
    st = nvGspRmAlloc610(
        session, io, timing, budget, shared, sharedCapacity,
        workspace->reqBuf, sizeof(workspace->reqBuf), workspace->respBuf, sizeof(workspace->respBuf),
        workspace->txScratch, sizeof(workspace->txScratch), workspace->rxScratch, sizeof(workspace->rxScratch),
        &chReq, nullptr, 0u, &allocHdr, &rpcRes);
    res.lastRpcStatus = rpcRes.status; res.lastRmStatus = allocHdr.status;
    if (st != NV_GSP_RM610_OK) { res.status = st; *out = res; return res.status; }
    res.channel.channelAllocated = true;

    // 3. Alloc AMPERE_B (0xC797) 3D object under hChannel.
    const NVGspRmAlloc610Request objReq = {
        core->hClient, cfg->hChannel, cfg->h3dObj, NV_GSP_RM_CLASS_AMPERE_B,
        NV_GSP_RM_RPC_FLAGS_NONE, nullptr, 0u
    };
    allocHdr = {};
    st = nvGspRmAlloc610(
        session, io, timing, budget, shared, sharedCapacity,
        workspace->reqBuf, sizeof(workspace->reqBuf), workspace->respBuf, sizeof(workspace->respBuf),
        workspace->txScratch, sizeof(workspace->txScratch), workspace->rxScratch, sizeof(workspace->rxScratch),
        &objReq, nullptr, 0u, &allocHdr, &rpcRes);
    res.lastRpcStatus = rpcRes.status; res.lastRmStatus = allocHdr.status;
    if (st != NV_GSP_RM610_OK) { res.status = st; *out = res; return res.status; }
    res.channel.obj3dAllocated = true;

    // 4. Bind to GR0 runlist.
    unsigned char bindParams[NV_GSP_RM_BIND_PARAMS_BYTES] = {};
    nvGspBuildChannelBindParams610(NV_GSP_RM_ENGINE_TYPE_GR0, bindParams);
    const NVGspRmControl610Request bindReq = {
        core->hClient, cfg->hChannel, NV_GSP_RM_CTRL_CMD_GPFIFO_BIND,
        NV_GSP_RM_RPC_FLAGS_NONE, bindParams, sizeof(bindParams)
    };
    ctrlHdr = {};
    st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        workspace->reqBuf, sizeof(workspace->reqBuf), workspace->respBuf, sizeof(workspace->respBuf),
        workspace->txScratch, sizeof(workspace->txScratch), workspace->rxScratch, sizeof(workspace->rxScratch),
        &bindReq, nullptr, 0u, &ctrlHdr, &rpcRes);
    res.lastRpcStatus = rpcRes.status; res.lastRmStatus = ctrlHdr.status;
    if (st != NV_GSP_RM610_OK) { res.status = st; *out = res; return res.status; }
    res.channel.channelBound = true;

    // 5. Schedule channel.
    unsigned char schedParams[NV_GSP_RM_GPFIFO_SCHEDULE_PARAMS_BYTES] = {};
    nvGspBuildGpfifoScheduleParams610(true, false, false, schedParams);
    const NVGspRmControl610Request schedReq = {
        core->hClient, cfg->hChannel, NV_GSP_RM_CTRL_CMD_GPFIFO_SCHEDULE,
        NV_GSP_RM_RPC_FLAGS_NONE, schedParams, sizeof(schedParams)
    };
    ctrlHdr = {};
    st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        workspace->reqBuf, sizeof(workspace->reqBuf), workspace->respBuf, sizeof(workspace->respBuf),
        workspace->txScratch, sizeof(workspace->txScratch), workspace->rxScratch, sizeof(workspace->rxScratch),
        &schedReq, nullptr, 0u, &ctrlHdr, &rpcRes);
    res.lastRpcStatus = rpcRes.status; res.lastRmStatus = ctrlHdr.status;
    if (st != NV_GSP_RM610_OK) { res.status = st; *out = res; return res.status; }
    res.channel.channelScheduled = true;

    // 6. Fetch work-submit token.
    unsigned char tokIn[NV_GSP_RM_WORK_SUBMIT_TOKEN_PARAMS_BYTES] = {};
    unsigned char tokOut[NV_GSP_RM_WORK_SUBMIT_TOKEN_PARAMS_BYTES] = {};
    const NVGspRmControl610Request tokReq = {
        core->hClient, cfg->hChannel, NV_GSP_RM_CTRL_CMD_GET_WORK_SUBMIT_TOKEN,
        NV_GSP_RM_RPC_FLAGS_NONE, tokIn, sizeof(tokIn)
    };
    ctrlHdr = {};
    st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        workspace->reqBuf, sizeof(workspace->reqBuf), workspace->respBuf, sizeof(workspace->respBuf),
        workspace->txScratch, sizeof(workspace->txScratch), workspace->rxScratch, sizeof(workspace->rxScratch),
        &tokReq, tokOut, sizeof(tokOut), &ctrlHdr, &rpcRes);
    res.lastRpcStatus = rpcRes.status; res.lastRmStatus = ctrlHdr.status;
    if (st != NV_GSP_RM610_OK) { res.status = st; *out = res; return res.status; }
    nvGspParseWorkSubmitTokenReply610(tokOut, sizeof(tokOut), &res.channel.workSubmitToken);
    res.channel.workSubmitTokenReady = true;

    // 7. Readiness check via NVAmpereChannel.hpp.
    const NVAmpereChannelEvidence ev = {
        NV_GSP_RM_CLASS_AMPERE_CHANNEL_GPFIFO_A, cfg->gpFifoEntries,
        cfg->gpGetMapped, cfg->gpPutMapped, cfg->gpFifoMapped, cfg->workSubmissionMapped,
        res.channel.workSubmitTokenReady
    };
    res.readinessVerdict = nvAmpereEvaluateChannel(ev, &res.channel.readiness);
    if (!nvChannelReadySucceeded(res.readinessVerdict)) {
        res.status = NV_GSP_RM610_ERR_ARGUMENT;
        *out = res;
        return res.status;
    }

    res.status = NV_GSP_RM610_OK;
    *out = res;
    return res.status;
}

// Strict reverse-order 3D channel teardown: h3dObj -> hChannel -> h3dTsg.
static inline NVGspRm610Status nvGspTeardownGa107GraphicsChannel610(
    NVGspRpc610Session *session,
    const NVGspRpc610Io *io,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    NVAmpere3dChannelState610 *channel,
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
    const NVU32 initCnt = (channel->obj3dAllocated ? 1u : 0u) +
                          (channel->channelAllocated ? 1u : 0u) +
                          (channel->tsgAllocated ? 1u : 0u);
    res.remainingCount = initCnt;
    if (!initCnt) { res.status = NV_GSP_RM610_OK; *out = res; return res.status; }
    if (!io->allowWrites) { res.status = NV_GSP_RM610_DISABLED; *out = res; return res.status; }
    if (!session->active || session->faulted) {
        res.status = NV_GSP_RM610_ERR_RPC_TRANSPORT;
        res.lastRpcStatus = session->faulted ? NV_GSP_RPC610_ERR_FAULTED : NV_GSP_RPC610_ERR_SESSION_INACTIVE;
        *out = res;
        return res.status;
    }
    struct Slot { NVU32 handle; bool *flag; };
    Slot order[3] = {
        {channel->h3dObj, &channel->obj3dAllocated},
        {channel->hChannel, &channel->channelAllocated},
        {channel->h3dTsg, &channel->tsgAllocated}
    };
    NVGspRm610Status firstErr = NV_GSP_RM610_OK;
    for (NVU32 i = 0u; i < 3u; ++i) {
        if (!*order[i].flag) continue;
        NVU32 rmSt = 0u;
        NVGspRpc610CallResult rpcRes = {};
        const auto st = nvGspRmFree610(
            session, io, timing, budget, shared, sharedCapacity,
            workspace->reqBuf, sizeof(workspace->reqBuf), workspace->respBuf, sizeof(workspace->respBuf),
            workspace->txScratch, sizeof(workspace->txScratch), workspace->rxScratch, sizeof(workspace->rxScratch),
            channel->hClient, order[i].handle, &rmSt, &rpcRes);
        res.lastRpcStatus = rpcRes.status; res.lastRmStatus = rmSt;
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
    res.remainingCount = (channel->obj3dAllocated ? 1u : 0u) +
                         (channel->channelAllocated ? 1u : 0u) +
                         (channel->tsgAllocated ? 1u : 0u);
    res.status = firstErr;
    *out = res;
    return res.status;
}

static inline NVAmpereComputeChannelState610 nvAmpere3dToExecChannelView(
    const NVAmpere3dChannelState610 &ch)
{
    NVAmpereComputeChannelState610 v = {};
    v.hClient = ch.hClient;
    v.hComputeTsg = ch.h3dTsg;
    v.hChannel = ch.hChannel;
    v.hComputeObj = ch.h3dObj;
    v.gpFifoOffset = ch.gpFifoOffset;
    v.gpFifoEntries = ch.gpFifoEntries;
    v.workSubmitToken = ch.workSubmitToken;
    v.tsgAllocated = ch.tsgAllocated;
    v.channelAllocated = ch.channelAllocated;
    v.computeObjAllocated = ch.obj3dAllocated;
    v.channelBound = ch.channelBound;
    v.channelScheduled = ch.channelScheduled;
    v.workSubmitTokenReady = ch.workSubmitTokenReady;
    v.readiness = ch.readiness;
    return v;
}

// Submit a fenced 3D hardware RGBA clear pass via the shared audited executor.
static inline NVGspCeSubmit610Status nvAmpere3dSubmitClearAndWait610(
    const NVAmpere3dChannelState610 *channel,
    NVGspCeSubmitState610 *state,
    const NVGspCeSubmitIo610 *io,
    const NVGspRunTiming *timing,
    const NVGspCeSubmitBudget610 *budget,
    const NVAmpere3dColorTarget *target,
    const NVU32 clearRgbaFloatBits[4],
    NVGspWprU64 pushGpuVa, NVU32 pushOffsetBytes, NVGspWprU64 fenceGpuVa,
    NVAmpereComputeDispatchResult610 *out)
{
    if (!out) return NV_CE_SUBMIT610_ERR_INPUT;
    NVAmpereComputeDispatchResult610 res = {};
    res.status = NV_CE_SUBMIT610_NOT_ATTEMPTED;
    res.stage = NV_CE_SUBMIT610_STAGE_PREFLIGHT;
    res.doorbellBar0Reg = NV_CE_SUBMIT610_DOORBELL_BAR0_REG;
    if (state) res.obligations = state->obligations;
    if (!channel || !target || !clearRgbaFloatBits) {
        res.status = NV_CE_SUBMIT610_ERR_INPUT;
        *out = res;
        return res.status;
    }

    const auto view = nvAmpere3dToExecChannelView(*channel);
    const auto pre = nvAmpereComputeValidateSubmitPreflight610(&view, state, io, timing, budget);
    if (pre != NV_CE_SUBMIT610_OBSERVED_COMPLETE) { res.status = pre; *out = res; return res.status; }

    const NVGspWprU64 targetFence = state->nextFenceValue;
    NVAmpere3dClearPlan plan = {};
    if (nvAmpere3dPlanClearPass(target, clearRgbaFloatBits, pushGpuVa, fenceGpuVa,
                                static_cast<NVU32>(targetFence & 0xffffffffull), &plan) != NV_GSP_RM610_OK) {
        res.status = NV_CE_SUBMIT610_ERR_PLAN;
        *out = res;
        return res.status;
    }
    nvAmpereComputeExecuteFencedPush610(
        &view, state, io, timing, budget,
        plan.push, plan.pushDwords, pushOffsetBytes, plan.gpfifoEntry, targetFence, &res);
    *out = res;
    return res.status;
}

// Submit a fenced 3D vertex-array draw pass via the shared audited executor.
static inline NVGspCeSubmit610Status nvAmpere3dSubmitDrawAndWait610(
    const NVAmpere3dChannelState610 *channel,
    NVGspCeSubmitState610 *state,
    const NVGspCeSubmitIo610 *io,
    const NVGspRunTiming *timing,
    const NVGspCeSubmitBudget610 *budget,
    const NVAmpere3dDrawConfig *drawCfg,
    NVGspWprU64 pushGpuVa, NVU32 pushOffsetBytes, NVGspWprU64 fenceGpuVa,
    NVAmpereComputeDispatchResult610 *out)
{
    if (!out) return NV_CE_SUBMIT610_ERR_INPUT;
    NVAmpereComputeDispatchResult610 res = {};
    res.status = NV_CE_SUBMIT610_NOT_ATTEMPTED;
    res.stage = NV_CE_SUBMIT610_STAGE_PREFLIGHT;
    res.doorbellBar0Reg = NV_CE_SUBMIT610_DOORBELL_BAR0_REG;
    if (state) res.obligations = state->obligations;
    if (!channel || !drawCfg) {
        res.status = NV_CE_SUBMIT610_ERR_INPUT;
        *out = res;
        return res.status;
    }

    const auto view = nvAmpere3dToExecChannelView(*channel);
    const auto pre = nvAmpereComputeValidateSubmitPreflight610(&view, state, io, timing, budget);
    if (pre != NV_CE_SUBMIT610_OBSERVED_COMPLETE) { res.status = pre; *out = res; return res.status; }

    const NVGspWprU64 targetFence = state->nextFenceValue;
    NVAmpere3dDrawPlan plan = {};
    if (nvAmpere3dPlanDrawPass(drawCfg, pushGpuVa, fenceGpuVa,
                               static_cast<NVU32>(targetFence & 0xffffffffull), &plan) != NV_GSP_RM610_OK) {
        res.status = NV_CE_SUBMIT610_ERR_PLAN;
        *out = res;
        return res.status;
    }
    nvAmpereComputeExecuteFencedPush610(
        &view, state, io, timing, budget,
        plan.push, plan.pushDwords, pushOffsetBytes, plan.gpfifoEntry, targetFence, &res);
    *out = res;
    return res.status;
}

#endif // NV_AMPERE_3D610_HPP
