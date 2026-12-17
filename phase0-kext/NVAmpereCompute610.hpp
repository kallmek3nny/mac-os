// SPDX-License-Identifier: MIT
// GA107 Ampere Compute-B (AMPERE_COMPUTE_B = 0xC7C0, SM 8.6) 610.57.04 channel
// bring-up, context-init / I2M inline upload / fenced QMD PCAS launch pushbuffer
// encoders, and callback-driven compute dispatch & semaphore completion runner.
//
// 610.57.04 source anchors (reference/open-gpu-kernel-modules):
//   src/common/sdk/nvidia/inc/class/cl2080_notification.h:284-285:
//     NV2080_ENGINE_TYPE_GRAPHICS / GR0 = 0x00000001.
//   src/common/sdk/nvidia/inc/class/clc7c0.h:
//     AMPERE_COMPUTE_B = 0xC7C0 (:32), SET_OBJECT = 0x0000 (:34),
//     WAIT_FOR_IDLE = 0x0110 (:52),
//     LINE_LENGTH_IN = 0x0180 (:161), LINE_COUNT = 0x0184 (:164),
//     OFFSET_OUT_UPPER = 0x0188 (:167), OFFSET_OUT = 0x018c (:170),
//     LAUNCH_DMA = 0x01b0 (:212), LOAD_INLINE_DATA = 0x01b4 (:245),
//     SET_SHADER_SHARED_MEMORY_WINDOW_A/B = 0x02a0/0x02a4 (:424-428),
//     SEND_PCAS_A = 0x02b4 (:441), SEND_SIGNALING_PCAS2_B = 0x02c0 (:456,
//       PCAS_ACTION_INVALIDATE_PREFETCH_COPY_SCHEDULE = 0xA :466),
//     SET_SHADER_LOCAL_MEMORY_NON_THROTTLED_A/B/C = 0x02e4/0x02e8/0x02ec (:478-485),
//     SET_SPA_VERSION = 0x0310 (:487, SM 8.6 -> (8 << 8) | 6 = 0x0806),
//     SET_SHADER_LOCAL_MEMORY_A/B = 0x0790/0x0794 (:597-601),
//     SET_SHADER_LOCAL_MEMORY_WINDOW_A/B = 0x07b0/0x07b4 (:603-607),
//     SET_REPORT_SEMAPHORE_A/B/C/D = 0x1b00/0x1b04/0x1b08/0x1b0c (:732-753,
//       STRUCTURE_SIZE_ONE_WORD = 1 << 28, OPERATION_RELEASE = 0, FLUSH_DISABLE = 0).
//
// Dependency-free: no IOKit headers, no heap allocation, no direct MMIO.

#ifndef NV_AMPERE_COMPUTE610_HPP
#define NV_AMPERE_COMPUTE610_HPP

#include "NVGspCeSubmitRunner610.hpp"
#include "NVPushbuffer.hpp"

// cl2080_notification.h:284-285; clc7c0.h:32.
#define NV_GSP_RM_ENGINE_TYPE_GR0                      0x00000001u
#define NV_GSP_RM_CLASS_AMPERE_COMPUTE_B               0x0000c7c0u
#define NV_COMPUTE_SUBCHANNEL                          1u

// clc7c0.h method byte offsets.
#define NV_C7C0_SET_OBJECT                             0x0000u
#define NV_C7C0_WAIT_FOR_IDLE                          0x0110u
#define NV_C7C0_LINE_LENGTH_IN                         0x0180u
#define NV_C7C0_LINE_COUNT                             0x0184u
#define NV_C7C0_OFFSET_OUT_UPPER                       0x0188u
#define NV_C7C0_OFFSET_OUT                             0x018cu
#define NV_C7C0_LAUNCH_DMA                             0x01b0u
#define NV_C7C0_LOAD_INLINE_DATA                       0x01b4u
#define NV_C7C0_SET_SHADER_SHARED_MEMORY_WINDOW_A      0x02a0u
#define NV_C7C0_SET_SHADER_SHARED_MEMORY_WINDOW_B      0x02a4u
#define NV_C7C0_SEND_PCAS_A                            0x02b4u
#define NV_C7C0_SEND_SIGNALING_PCAS2_B                 0x02c0u
#define NV_C7C0_SET_SHADER_LOCAL_MEMORY_NON_THROTTLED_A 0x02e4u
#define NV_C7C0_SET_SHADER_LOCAL_MEMORY_NON_THROTTLED_B 0x02e8u
#define NV_C7C0_SET_SHADER_LOCAL_MEMORY_NON_THROTTLED_C 0x02ecu
#define NV_C7C0_SET_SPA_VERSION                        0x0310u
#define NV_C7C0_SET_SHADER_LOCAL_MEMORY_A              0x0790u
#define NV_C7C0_SET_SHADER_LOCAL_MEMORY_B              0x0794u
#define NV_C7C0_SET_SHADER_LOCAL_MEMORY_WINDOW_A       0x07b0u
#define NV_C7C0_SET_SHADER_LOCAL_MEMORY_WINDOW_B       0x07b4u
#define NV_C7C0_SET_REPORT_SEMAPHORE_A                 0x1b00u
#define NV_C7C0_SET_REPORT_SEMAPHORE_B                 0x1b04u
#define NV_C7C0_SET_REPORT_SEMAPHORE_C                 0x1b08u
#define NV_C7C0_SET_REPORT_SEMAPHORE_D                 0x1b0cu

// clc7c0.h field encodings.
#define NV_C7C0_SPA_VERSION_GA107_SM86                 ((8u << 8) | 6u)
#define NV_C7C0_LAUNCH_DMA_I2M_PITCH_FLUSH             (0x1u | (0x1u << 4))
#define NV_C7C0_PCAS2_INVALIDATE_PREFETCH_COPY_SCHED   0x0000000au
#define NV_C7C0_REPORT_SEMAPHORE_RELEASE_ONE_WORD      (1u << 28)

// Address bounds & pushbuffer capacities.
#define NV_C7C0_VA_LIMIT_49                            0x0001ffffffffffffull
#define NV_C7C0_VA_LIMIT_40                            0x000000ffffffffffull
#define NV_C7C0_QMD_ALIGNMENT                          256u
#define NV_C7C0_INIT_PUSH_DWORDS                       17u
#define NV_C7C0_FENCED_INIT_PUSH_DWORDS                22u
#define NV_C7C0_I2M_MAX_INLINE_DWORDS                  128u
#define NV_C7C0_I2M_HEADER_DWORDS                      8u
#define NV_C7C0_QMD_DISPATCH_PUSH_DWORDS               13u

// ---------------------------------------------------------------------------
// 1. Pure AMPERE_COMPUTE_B (0xC7C0) pushbuffer encoders
// ---------------------------------------------------------------------------

struct NVAmpereComputeInitConfig {
    NVGspWprU64 sharedWindowGpuVa;
    NVGspWprU64 localWindowGpuVa;
    NVGspWprU64 localMemoryGpuVa;
    NVGspWprU64 localMemoryNonThrottledBytes;
    NVU32 maxSmCount;
    NVU32 spaVersion; // defaults to NV_C7C0_SPA_VERSION_GA107_SM86 if 0
};

struct NVAmpereComputeInitPushPlan {
    NVU32 push[NV_C7C0_INIT_PUSH_DWORDS];
    NVU32 pushDwords;
    NVU32 pushBytes;
    NVGspWprU64 pushGpuVa;
    NVGspWprU64 gpfifoEntry;
};

static inline bool nvAmpereComputeVa49Valid(NVGspWprU64 va, NVGspWprU64 bytes, NVU32 align)
{
    if (!va || !bytes || !align || (align & (align - 1u)) != 0u) return false;
    if ((va & (align - 1u)) != 0ull) return false;
    return va <= NV_C7C0_VA_LIMIT_49 && bytes - 1ull <= NV_C7C0_VA_LIMIT_49 - va;
}

static inline bool nvAmpereComputeVa40Valid(NVGspWprU64 va, NVGspWprU64 bytes, NVU32 align)
{
    if (!va || !bytes || !align || (align & (align - 1u)) != 0u) return false;
    if ((va & (align - 1u)) != 0ull) return false;
    return va <= NV_C7C0_VA_LIMIT_40 && bytes - 1ull <= NV_C7C0_VA_LIMIT_40 - va;
}

// Compose the one-time C7C0 compute subchannel initialization stream:
//   SET_OBJECT(0xC7C0) on subchannel 1,
//   SET_SPA_VERSION (SM 8.6),
//   SET_SHADER_SHARED_MEMORY_WINDOW_A/B,
//   SET_SHADER_LOCAL_MEMORY_WINDOW_A/B,
//   SET_SHADER_LOCAL_MEMORY_A/B,
//   SET_SHADER_LOCAL_MEMORY_NON_THROTTLED_A/B/C.
static inline NVGspRm610Status nvAmpereComputePlanInitPush(
    const NVAmpereComputeInitConfig *cfg,
    NVGspWprU64 pushGpuVa,
    NVAmpereComputeInitPushPlan *out)
{
    if (!cfg || !out) return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpereComputeVa49Valid(cfg->sharedWindowGpuVa, 4096ull, 4096u) ||
        !nvAmpereComputeVa49Valid(cfg->localWindowGpuVa, 4096ull, 4096u) ||
        !nvAmpereComputeVa49Valid(cfg->localMemoryGpuVa, 4096ull, 4096u) ||
        cfg->localMemoryNonThrottledBytes > NV_C7C0_VA_LIMIT_40 ||
        !cfg->maxSmCount || cfg->maxSmCount > 0x1ffu)
        return NV_GSP_RM610_ERR_ARGUMENT;

    NVSubmitU64 gpEntry = 0ull;
    if (nvSubmitGpfifoEntry(pushGpuVa, NV_C7C0_INIT_PUSH_DWORDS * 4u, &gpEntry) != NV_SUBMIT_PLAN_OK)
        return NV_GSP_RM610_ERR_ARGUMENT;

    const NVU32 spa = cfg->spaVersion ? cfg->spaVersion : NV_C7C0_SPA_VERSION_GA107_SM86;
    NVAmpereComputeInitPushPlan staged = {};
    NVU32 p = 0u;
    // SET_OBJECT = AMPERE_COMPUTE_B (2 dwords)
    staged.push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SET_OBJECT, 1u);
    staged.push[p++] = NV_GSP_RM_CLASS_AMPERE_COMPUTE_B;
    // SET_SPA_VERSION (2 dwords)
    staged.push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SET_SPA_VERSION, 1u);
    staged.push[p++] = spa & 0xffffu;
    // SET_SHADER_SHARED_MEMORY_WINDOW_A/B (3 dwords)
    staged.push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SET_SHADER_SHARED_MEMORY_WINDOW_A, 2u);
    staged.push[p++] = static_cast<NVU32>((cfg->sharedWindowGpuVa >> 32) & 0x1ffffu);
    staged.push[p++] = static_cast<NVU32>(cfg->sharedWindowGpuVa & 0xffffffffull);
    // SET_SHADER_LOCAL_MEMORY_WINDOW_A/B (3 dwords)
    staged.push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SET_SHADER_LOCAL_MEMORY_WINDOW_A, 2u);
    staged.push[p++] = static_cast<NVU32>((cfg->localWindowGpuVa >> 32) & 0x1ffffu);
    staged.push[p++] = static_cast<NVU32>(cfg->localWindowGpuVa & 0xffffffffull);
    // SET_SHADER_LOCAL_MEMORY_A/B (3 dwords)
    staged.push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SET_SHADER_LOCAL_MEMORY_A, 2u);
    staged.push[p++] = static_cast<NVU32>((cfg->localMemoryGpuVa >> 32) & 0x1ffffu);
    staged.push[p++] = static_cast<NVU32>(cfg->localMemoryGpuVa & 0xffffffffull);
    // SET_SHADER_LOCAL_MEMORY_NON_THROTTLED_A/B/C (4 dwords)
    staged.push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SET_SHADER_LOCAL_MEMORY_NON_THROTTLED_A, 3u);
    staged.push[p++] = static_cast<NVU32>((cfg->localMemoryNonThrottledBytes >> 32) & 0xffu);
    staged.push[p++] = static_cast<NVU32>(cfg->localMemoryNonThrottledBytes & 0xffffffffull);
    staged.push[p++] = cfg->maxSmCount & 0x1ffu;

    staged.pushDwords = p;
    staged.pushBytes = p * 4u;
    staged.pushGpuVa = pushGpuVa;
    staged.gpfifoEntry = gpEntry;
    *out = staged;
    return NV_GSP_RM610_OK;
}

struct NVAmpereComputeFencedInitPushPlan {
    NVU32 push[NV_C7C0_FENCED_INIT_PUSH_DWORDS];
    NVU32 pushDwords;
    NVU32 pushBytes;
    NVGspWprU64 pushGpuVa;
    NVGspWprU64 fenceGpuVa;
    NVU32 fencePayload;
    NVGspWprU64 gpfifoEntry;
};

// Compose the one-time C7C0 compute context-init stream followed by a 5-dword
// SET_REPORT_SEMAPHORE_A/B/C/D completion release so the host can confirm the
// GR0 compute context latched before launching QMDs.
static inline NVGspRm610Status nvAmpereComputePlanFencedInitPush(
    const NVAmpereComputeInitConfig *cfg,
    NVGspWprU64 pushGpuVa,
    NVGspWprU64 fenceGpuVa,
    NVU32 fencePayload,
    NVAmpereComputeFencedInitPushPlan *out)
{
    if (!cfg || !out) return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpereComputeVa40Valid(fenceGpuVa, 4ull, 4u))
        return NV_GSP_RM610_ERR_ARGUMENT;
    const NVU32 totalBytes = NV_C7C0_FENCED_INIT_PUSH_DWORDS * 4u;
    if (nvGspCeRangesOverlap64(pushGpuVa, totalBytes, fenceGpuVa, 4ull))
        return NV_GSP_RM610_ERR_ARGUMENT;

    NVAmpereComputeInitPushPlan base = {};
    const auto st = nvAmpereComputePlanInitPush(cfg, pushGpuVa, &base);
    if (st != NV_GSP_RM610_OK) return st;

    NVSubmitU64 gpEntry = 0ull;
    if (nvSubmitGpfifoEntry(pushGpuVa, totalBytes, &gpEntry) != NV_SUBMIT_PLAN_OK)
        return NV_GSP_RM610_ERR_ARGUMENT;

    NVAmpereComputeFencedInitPushPlan staged = {};
    NVU32 p = 0u;
    for (NVU32 i = 0u; i < base.pushDwords; ++i) staged.push[p++] = base.push[i];
    staged.push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SET_REPORT_SEMAPHORE_A, 4u);
    staged.push[p++] = static_cast<NVU32>((fenceGpuVa >> 32) & 0xffu);
    staged.push[p++] = static_cast<NVU32>(fenceGpuVa & 0xffffffffull);
    staged.push[p++] = fencePayload;
    staged.push[p++] = NV_C7C0_REPORT_SEMAPHORE_RELEASE_ONE_WORD;

    staged.pushDwords = p;
    staged.pushBytes = totalBytes;
    staged.pushGpuVa = pushGpuVa;
    staged.fenceGpuVa = fenceGpuVa;
    staged.fencePayload = fencePayload;
    staged.gpfifoEntry = gpEntry;
    *out = staged;
    return NV_GSP_RM610_OK;
}

// Compose a Compute Inline-to-Memory (I2M) upload stream (e.g. writing a
// 256-byte QMD or constant buffer inline through LOAD_INLINE_DATA 0x01b4).
struct NVAmpereComputeInlineUploadPlan {
    NVU32 push[NV_C7C0_I2M_HEADER_DWORDS + NV_C7C0_I2M_MAX_INLINE_DWORDS];
    NVU32 pushDwords;
    NVU32 pushBytes;
    NVGspWprU64 dstGpuVa;
    NVU32 dataBytes;
    NVGspWprU64 pushGpuVa;
    NVGspWprU64 gpfifoEntry;
};

static inline NVGspRm610Status nvAmpereComputePlanInlineUpload(
    NVGspWprU64 dstGpuVa,
    const NVU32 *dataDwords,
    NVU32 dwordCount,
    NVGspWprU64 pushGpuVa,
    NVAmpereComputeInlineUploadPlan *out)
{
    if (!dataDwords || !dwordCount || dwordCount > NV_C7C0_I2M_MAX_INLINE_DWORDS || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    const NVU32 dataBytes = dwordCount * 4u;
    if (!nvAmpereComputeVa49Valid(dstGpuVa, dataBytes, 4u))
        return NV_GSP_RM610_ERR_ARGUMENT;
    const NVU32 totalDwords = NV_C7C0_I2M_HEADER_DWORDS + dwordCount;
    const NVU32 totalBytes = totalDwords * 4u;
    if (nvGspCeRangesOverlap64(dstGpuVa, dataBytes, pushGpuVa, totalBytes))
        return NV_GSP_RM610_ERR_ARGUMENT;

    NVSubmitU64 gpEntry = 0ull;
    if (nvSubmitGpfifoEntry(pushGpuVa, totalBytes, &gpEntry) != NV_SUBMIT_PLAN_OK)
        return NV_GSP_RM610_ERR_ARGUMENT;

    NVAmpereComputeInlineUploadPlan staged = {};
    NVU32 p = 0u;
    // LINE_LENGTH_IN, LINE_COUNT, OFFSET_OUT_UPPER, OFFSET_OUT (5 dwords)
    staged.push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_LINE_LENGTH_IN, 4u);
    staged.push[p++] = dataBytes;
    staged.push[p++] = 1u;
    staged.push[p++] = static_cast<NVU32>((dstGpuVa >> 32) & 0x1ffffu);
    staged.push[p++] = static_cast<NVU32>(dstGpuVa & 0xffffffffull);
    // LAUNCH_DMA (I2M pitch + flush-only) (2 dwords)
    staged.push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_LAUNCH_DMA, 1u);
    staged.push[p++] = NV_C7C0_LAUNCH_DMA_I2M_PITCH_FLUSH;
    // LOAD_INLINE_DATA non-incrementing (1 + dwordCount dwords)
    staged.push[p++] = nvPbHeader(NV_PB_SEC_OP_NON_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_LOAD_INLINE_DATA, dwordCount);
    for (NVU32 i = 0u; i < dwordCount; ++i)
        staged.push[p++] = dataDwords[i];

    staged.pushDwords = p;
    staged.pushBytes = totalBytes;
    staged.dstGpuVa = dstGpuVa;
    staged.dataBytes = dataBytes;
    staged.pushGpuVa = pushGpuVa;
    staged.gpfifoEntry = gpEntry;
    *out = staged;
    return NV_GSP_RM610_OK;
}

// Compose a fenced AMPERE_COMPUTE_B QMD dispatch stream:
//   SET_OBJECT(0xC7C0) -> SEND_PCAS_A(qmdGpuVa >> 8) ->
//   SEND_SIGNALING_PCAS2_B(INVALIDATE_PREFETCH_COPY_SCHEDULE) ->
//   WAIT_FOR_IDLE -> SET_REPORT_SEMAPHORE_A/B/C/D (one-word flush release).
struct NVAmpereComputeDispatchPlan {
    NVU32 push[NV_C7C0_QMD_DISPATCH_PUSH_DWORDS];
    NVU32 pushDwords;
    NVU32 pushBytes;
    NVGspWprU64 qmdGpuVa;
    NVGspWprU64 pushGpuVa;
    NVGspWprU64 fenceGpuVa;
    NVU32 fencePayload;
    NVGspWprU64 gpfifoEntry;
};

static inline NVGspRm610Status nvAmpereComputePlanQmdDispatch(
    NVGspWprU64 qmdGpuVa,
    NVGspWprU64 pushGpuVa,
    NVGspWprU64 fenceGpuVa,
    NVU32 fencePayload,
    NVAmpereComputeDispatchPlan *out)
{
    if (!out) return NV_GSP_RM610_ERR_ARGUMENT;
    // SEND_PCAS_A takes QMD_ADDRESS_SHIFTED8 (32-bit -> 40-bit VA, 256-byte aligned).
    // SET_REPORT_SEMAPHORE_A takes OFFSET_UPPER bits 7:0 -> 40-bit VA, 4-byte aligned.
    if (!nvAmpereComputeVa40Valid(qmdGpuVa, NV_C7C0_QMD_ALIGNMENT, NV_C7C0_QMD_ALIGNMENT) ||
        !nvAmpereComputeVa40Valid(fenceGpuVa, 4ull, 4u))
        return NV_GSP_RM610_ERR_ARGUMENT;

    const NVU32 totalBytes = NV_C7C0_QMD_DISPATCH_PUSH_DWORDS * 4u;
    if (nvGspCeRangesOverlap64(pushGpuVa, totalBytes, fenceGpuVa, 4ull) ||
        nvGspCeRangesOverlap64(pushGpuVa, totalBytes, qmdGpuVa, NV_C7C0_QMD_ALIGNMENT) ||
        nvGspCeRangesOverlap64(qmdGpuVa, NV_C7C0_QMD_ALIGNMENT, fenceGpuVa, 4ull))
        return NV_GSP_RM610_ERR_ARGUMENT;

    NVSubmitU64 gpEntry = 0ull;
    if (nvSubmitGpfifoEntry(pushGpuVa, totalBytes, &gpEntry) != NV_SUBMIT_PLAN_OK)
        return NV_GSP_RM610_ERR_ARGUMENT;

    NVAmpereComputeDispatchPlan staged = {};
    NVU32 p = 0u;
    // SET_OBJECT = AMPERE_COMPUTE_B (2 dwords)
    staged.push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SET_OBJECT, 1u);
    staged.push[p++] = NV_GSP_RM_CLASS_AMPERE_COMPUTE_B;
    // SEND_PCAS_A (2 dwords)
    staged.push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SEND_PCAS_A, 1u);
    staged.push[p++] = static_cast<NVU32>(qmdGpuVa >> 8);
    // SEND_SIGNALING_PCAS2_B (2 dwords)
    staged.push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SEND_SIGNALING_PCAS2_B, 1u);
    staged.push[p++] = NV_C7C0_PCAS2_INVALIDATE_PREFETCH_COPY_SCHED;
    // WAIT_FOR_IDLE (2 dwords)
    staged.push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_WAIT_FOR_IDLE, 1u);
    staged.push[p++] = 0u;
    // SET_REPORT_SEMAPHORE_A/B/C/D (5 dwords)
    staged.push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SET_REPORT_SEMAPHORE_A, 4u);
    staged.push[p++] = static_cast<NVU32>((fenceGpuVa >> 32) & 0xffu);
    staged.push[p++] = static_cast<NVU32>(fenceGpuVa & 0xffffffffull);
    staged.push[p++] = fencePayload;
    staged.push[p++] = NV_C7C0_REPORT_SEMAPHORE_RELEASE_ONE_WORD;

    staged.pushDwords = p;
    staged.pushBytes = totalBytes;
    staged.qmdGpuVa = qmdGpuVa;
    staged.pushGpuVa = pushGpuVa;
    staged.fenceGpuVa = fenceGpuVa;
    staged.fencePayload = fencePayload;
    staged.gpfifoEntry = gpEntry;
    *out = staged;
    return NV_GSP_RM610_OK;
}

// ---------------------------------------------------------------------------
// 2. 610.57.04 Compute Channel Bring-Up & Reverse-Order Teardown
// ---------------------------------------------------------------------------

enum NVAmpereComputeBringupStage {
    NV_COMPUTE610_STAGE_PREFLIGHT,
    NV_COMPUTE610_STAGE_ALLOC_TSG,
    NV_COMPUTE610_STAGE_ALLOC_CHANNEL,
    NV_COMPUTE610_STAGE_ALLOC_COMPUTE,
    NV_COMPUTE610_STAGE_BIND,
    NV_COMPUTE610_STAGE_SCHEDULE,
    NV_COMPUTE610_STAGE_GET_TOKEN,
    NV_COMPUTE610_STAGE_EVALUATE_READY,
    NV_COMPUTE610_STAGE_COMPLETE
};

struct NVAmpereComputeChannelConfig610 {
    NVU32 hComputeTsg;
    NVU32 hChannel;
    NVU32 hComputeObj;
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

struct NVAmpereComputeChannelState610 {
    NVU32 hClient;
    NVU32 hComputeTsg;
    NVU32 hChannel;
    NVU32 hComputeObj;
    NVGspWprU64 gpFifoOffset;
    NVU32 gpFifoEntries;
    NVU32 workSubmitToken;
    bool tsgAllocated;
    bool channelAllocated;
    bool computeObjAllocated;
    bool channelBound;
    bool channelScheduled;
    bool workSubmitTokenReady;
    NVAmpereChannelReadiness readiness;
};

struct NVAmpereComputeBringupResult610 {
    NVGspRm610Status status;
    NVAmpereComputeBringupStage stage;
    NVGspRpc610Status lastRpcStatus;
    NVU32 lastRmStatus;
    NVChannelU32 readinessVerdict;
    NVAmpereComputeChannelState610 channel;
};

static inline bool nvAmpereComputeHandlesDistinct(
    const NVGspRmCoreHandles610 &core, const NVAmpereComputeChannelConfig610 &cfg)
{
    const NVU32 ids[] = {
        core.hClient, core.hDevice, core.hSubdevice, core.hVaspace,
        cfg.hComputeTsg, cfg.hChannel, cfg.hComputeObj
    };
    for (NVU32 i = 0u; i < 7u; ++i) {
        if (!ids[i]) return false;
        for (NVU32 j = 0u; j < i; ++j)
            if (ids[i] == ids[j]) return false;
    }
    if (core.hCopyTsg && (cfg.hComputeTsg == core.hCopyTsg || cfg.hChannel == core.hCopyTsg ||
                          cfg.hComputeObj == core.hCopyTsg))
        return false;
    return cfg.hUserdMemory != 0u;
}

static inline NVGspRm610Status nvGspBringupGa107ComputeChannel610(
    NVGspRpc610Session *session,
    const NVGspRpc610Io *io,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    const NVGspRmCoreHandles610 *core,
    const NVAmpereComputeChannelConfig610 *cfg,
    NVGspRmBootstrap610Workspace *workspace,
    NVAmpereComputeBringupResult610 *out)
{
    if (!out) return NV_GSP_RM610_ERR_ARGUMENT;
    NVAmpereComputeBringupResult610 res = {};
    res.stage = NV_COMPUTE610_STAGE_PREFLIGHT;
    res.status = NV_GSP_RM610_NOT_ATTEMPTED;
    res.readinessVerdict = NV_CHANNEL_READY_NOT_ATTEMPTED;

    if (!session || !io || !timing || !budget || !shared || !core || !cfg || !workspace) {
        res.status = NV_GSP_RM610_ERR_ARGUMENT;
        *out = res;
        return res.status;
    }
    if (!core->rootAllocated || !core->deviceAllocated || !core->subdeviceAllocated ||
        !core->vaspaceAllocated || !nvAmpereComputeHandlesDistinct(*core, *cfg)) {
        res.status = NV_GSP_RM610_ERR_ARGUMENT;
        *out = res;
        return res.status;
    }

    unsigned char chParams[NV_GSP_RM_CHANNEL_ALLOC_PARAMS_BYTES] = {};
    const NVGspChannelAlloc610Input chIn = {
        cfg->hObjectError, cfg->hObjectBuffer, cfg->gpFifoOffset, cfg->gpFifoEntries,
        0u, core->hVaspace, cfg->hUserdMemory, cfg->userdOffset,
        NV_GSP_RM_ENGINE_TYPE_GR0, 0u, cfg->hComputeTsg, cfg->processId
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
    res.channel.hComputeTsg = cfg->hComputeTsg;
    res.channel.hChannel = cfg->hChannel;
    res.channel.hComputeObj = cfg->hComputeObj;
    res.channel.gpFifoOffset = cfg->gpFifoOffset;
    res.channel.gpFifoEntries = cfg->gpFifoEntries;

    NVGspRpc610CallResult rpcRes = {};
    NVGspRmAlloc610ReplyHeader allocHdr = {};
    NVGspRmControl610ReplyHeader ctrlHdr = {};

    // 1. Alloc GR0 TSG (KEPLER_CHANNEL_GROUP_A) under hDevice.
    res.stage = NV_COMPUTE610_STAGE_ALLOC_TSG;
    unsigned char tsgParams[NV_GSP_RM_TSG_ALLOC_PARAMS_BYTES] = {};
    nvGspBuildAllocTsgParams610(0u, 0u, core->hVaspace, NV_GSP_RM_ENGINE_TYPE_GR0, tsgParams);
    const NVGspRmAlloc610Request tsgReq = {
        core->hClient, core->hDevice, cfg->hComputeTsg, NV_GSP_RM_CLASS_KEPLER_CHANNEL_GROUP_A,
        NV_GSP_RM_RPC_FLAGS_NONE, tsgParams, sizeof(tsgParams)
    };
    auto st = nvGspRmAlloc610(
        session, io, timing, budget, shared, sharedCapacity,
        workspace->reqBuf, sizeof(workspace->reqBuf),
        workspace->respBuf, sizeof(workspace->respBuf),
        workspace->txScratch, sizeof(workspace->txScratch),
        workspace->rxScratch, sizeof(workspace->rxScratch),
        &tsgReq, nullptr, 0u, &allocHdr, &rpcRes);
    res.lastRpcStatus = rpcRes.status;
    res.lastRmStatus = allocHdr.status;
    if (st != NV_GSP_RM610_OK) { res.status = st; *out = res; return res.status; }
    res.channel.tsgAllocated = true;

    // 2. Alloc AMPERE_CHANNEL_GPFIFO_A (0xC56F) under hComputeTsg.
    res.stage = NV_COMPUTE610_STAGE_ALLOC_CHANNEL;
    const NVGspRmAlloc610Request chReq = {
        core->hClient, cfg->hComputeTsg, cfg->hChannel, NV_GSP_RM_CLASS_AMPERE_CHANNEL_GPFIFO_A,
        NV_GSP_RM_RPC_FLAGS_NONE, chParams, sizeof(chParams)
    };
    allocHdr = {};
    st = nvGspRmAlloc610(
        session, io, timing, budget, shared, sharedCapacity,
        workspace->reqBuf, sizeof(workspace->reqBuf),
        workspace->respBuf, sizeof(workspace->respBuf),
        workspace->txScratch, sizeof(workspace->txScratch),
        workspace->rxScratch, sizeof(workspace->rxScratch),
        &chReq, nullptr, 0u, &allocHdr, &rpcRes);
    res.lastRpcStatus = rpcRes.status;
    res.lastRmStatus = allocHdr.status;
    if (st != NV_GSP_RM610_OK) { res.status = st; *out = res; return res.status; }
    res.channel.channelAllocated = true;

    // 3. Alloc AMPERE_COMPUTE_B (0xC7C0) under hChannel (no alloc params required).
    res.stage = NV_COMPUTE610_STAGE_ALLOC_COMPUTE;
    const NVGspRmAlloc610Request compReq = {
        core->hClient, cfg->hChannel, cfg->hComputeObj, NV_GSP_RM_CLASS_AMPERE_COMPUTE_B,
        NV_GSP_RM_RPC_FLAGS_NONE, nullptr, 0u
    };
    allocHdr = {};
    st = nvGspRmAlloc610(
        session, io, timing, budget, shared, sharedCapacity,
        workspace->reqBuf, sizeof(workspace->reqBuf),
        workspace->respBuf, sizeof(workspace->respBuf),
        workspace->txScratch, sizeof(workspace->txScratch),
        workspace->rxScratch, sizeof(workspace->rxScratch),
        &compReq, nullptr, 0u, &allocHdr, &rpcRes);
    res.lastRpcStatus = rpcRes.status;
    res.lastRmStatus = allocHdr.status;
    if (st != NV_GSP_RM610_OK) { res.status = st; *out = res; return res.status; }
    res.channel.computeObjAllocated = true;

    // 4. Bind channel to GR0 runlist (NVA06F_CTRL_CMD_BIND).
    res.stage = NV_COMPUTE610_STAGE_BIND;
    unsigned char bindParams[NV_GSP_RM_BIND_PARAMS_BYTES] = {};
    nvGspBuildChannelBindParams610(NV_GSP_RM_ENGINE_TYPE_GR0, bindParams);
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
    if (st != NV_GSP_RM610_OK) { res.status = st; *out = res; return res.status; }
    res.channel.channelBound = true;

    // 5. Schedule channel (NVA06F_CTRL_CMD_GPFIFO_SCHEDULE).
    res.stage = NV_COMPUTE610_STAGE_SCHEDULE;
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
    if (st != NV_GSP_RM610_OK) { res.status = st; *out = res; return res.status; }
    res.channel.channelScheduled = true;

    // 6. Fetch usermode work-submit token.
    res.stage = NV_COMPUTE610_STAGE_GET_TOKEN;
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
    if (st != NV_GSP_RM610_OK) { res.status = st; *out = res; return res.status; }
    nvGspParseWorkSubmitTokenReply610(tokenOut, sizeof(tokenOut), &res.channel.workSubmitToken);
    res.channel.workSubmitTokenReady = true;

    // 7. Evaluate readiness through NVAmpereChannel.hpp.
    res.stage = NV_COMPUTE610_STAGE_EVALUATE_READY;
    const NVAmpereChannelEvidence ev = {
        NV_GSP_RM_CLASS_AMPERE_CHANNEL_GPFIFO_A,
        cfg->gpFifoEntries,
        cfg->gpGetMapped, cfg->gpPutMapped, cfg->gpFifoMapped, cfg->workSubmissionMapped,
        res.channel.workSubmitTokenReady
    };
    res.readinessVerdict = nvAmpereEvaluateChannel(ev, &res.channel.readiness);
    if (!nvChannelReadySucceeded(res.readinessVerdict)) {
        res.status = NV_GSP_RM610_ERR_ARGUMENT;
        *out = res;
        return res.status;
    }

    res.stage = NV_COMPUTE610_STAGE_COMPLETE;
    res.status = NV_GSP_RM610_OK;
    *out = res;
    return res.status;
}

// Strict reverse-order compute channel teardown: hComputeObj -> hChannel -> hComputeTsg.
static inline NVGspRm610Status nvGspTeardownGa107ComputeChannel610(
    NVGspRpc610Session *session,
    const NVGspRpc610Io *io,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    NVAmpereComputeChannelState610 *channel,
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
    const NVU32 initialCount = (channel->computeObjAllocated ? 1u : 0u) +
                               (channel->channelAllocated ? 1u : 0u) +
                               (channel->tsgAllocated ? 1u : 0u);
    res.remainingCount = initialCount;
    if (!initialCount) { res.status = NV_GSP_RM610_OK; *out = res; return res.status; }
    if (!io->allowWrites) { res.status = NV_GSP_RM610_DISABLED; *out = res; return res.status; }
    if (!session->active || session->faulted) {
        res.status = NV_GSP_RM610_ERR_RPC_TRANSPORT;
        res.lastRpcStatus = session->faulted ? NV_GSP_RPC610_ERR_FAULTED : NV_GSP_RPC610_ERR_SESSION_INACTIVE;
        *out = res;
        return res.status;
    }

    struct Slot { NVU32 handle; bool *flag; };
    Slot order[3] = {
        {channel->hComputeObj, &channel->computeObjAllocated},
        {channel->hChannel, &channel->channelAllocated},
        {channel->hComputeTsg, &channel->tsgAllocated}
    };
    NVGspRm610Status firstErr = NV_GSP_RM610_OK;
    for (NVU32 i = 0u; i < 3u; ++i) {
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
    res.remainingCount = (channel->computeObjAllocated ? 1u : 0u) +
                         (channel->channelAllocated ? 1u : 0u) +
                         (channel->tsgAllocated ? 1u : 0u);
    res.status = firstErr;
    *out = res;
    return res.status;
}

// ---------------------------------------------------------------------------
// 3. Executable Fenced Compute Context-Init & QMD Dispatch Runner
// ---------------------------------------------------------------------------

struct NVAmpereComputeInitJob610 {
    NVAmpereComputeInitConfig config;
    NVGspWprU64 pushGpuVa;
    NVU32 pushOffsetBytes;
    NVGspWprU64 fenceGpuVa;
};

struct NVAmpereComputeDispatchJob610 {
    NVGspWprU64 qmdGpuVa;
    NVGspWprU64 pushGpuVa;
    NVU32 pushOffsetBytes;
    NVGspWprU64 fenceGpuVa;
};

struct NVAmpereComputeDispatchResult610 {
    NVGspCeSubmit610Status status;
    NVGspCeSubmit610Stage stage;
    NVU32 nativeStatus;
    NVAmpereComputeDispatchPlan plan;
    NVU32 ringSlot;
    NVU32 newGpPut;
    NVU32 doorbellBar0Reg;
    NVU32 workSubmitToken;
    NVGspWprU64 targetFenceValue;
    NVGspWprU64 observedFenceValue;
    NVU32 pollAttempts;
    bool gpPutPublished;
    bool doorbellIssued;
    bool channelPoisoned;
    NVGspCeSubmitObligations610 obligations;
};

static inline NVGspCeSubmit610Status nvAmpereComputeExecuteFencedPush610(
    const NVAmpereComputeChannelState610 *channel,
    NVGspCeSubmitState610 *state,
    const NVGspCeSubmitIo610 *inputIo,
    const NVGspRunTiming *inputTiming,
    const NVGspCeSubmitBudget610 *inputBudget,
    const NVU32 *pushWords,
    NVU32 pushDwords,
    NVU32 pushOffsetBytes,
    NVGspWprU64 gpfifoEntry,
    NVGspWprU64 targetFence,
    NVAmpereComputeDispatchResult610 *res)
{
    const NVGspCeSubmitIo610 io = *inputIo;
    const NVGspRunTiming timing = *inputTiming;
    const NVGspCeSubmitBudget610 budget = *inputBudget;
    res->workSubmitToken = channel->workSubmitToken;
    res->targetFenceValue = targetFence;

    if (!io.allowWrites) {
        res->status = NV_CE_SUBMIT610_DISABLED;
        return res->status;
    }

    NVGspBootPrefixClock clock = {};
    clock.source = timing;
    clock.maxElapsedUs = budget.maxElapsedUs;
    if (state->lastClockSample) {
        clock.monotonic.sampled = true;
        clock.monotonic.previous = state->lastClockSample;
    }
    auto tick = [&]() -> bool {
        NVGspWprU64 now = 0ull;
        return nvGspBootPrefixNow(&clock, &now);
    };
    auto poison = [&]() {
        state->faulted = true;
        state->obligations.retainChannelBacking = true;
        state->obligations.retainPushbuffer = true;
        state->obligations.retainSemaphore = true;
        state->obligations.retainTransferBuffers = true;
        state->obligations.quarantineChannel = true;
        state->obligations.quarantinePushbuffer = true;
        state->obligations.quarantineSemaphore = true;
        state->obligations.quarantineTransferBuffers = true;
        res->channelPoisoned = true;
    };

    do {
        if (!tick()) { res->status = NV_CE_SUBMIT610_ERR_CLOCK; break; }
        res->stage = NV_CE_SUBMIT610_STAGE_READ_GPGET;
        NVU32 gpuGet = ~0u;
        res->nativeStatus = io.readUserd(io.ctx, NV_CE_SUBMIT610_USERD_GPGET_OFFSET, &gpuGet);
        if (res->nativeStatus != 0u) { res->status = NV_CE_SUBMIT610_ERR_IO; break; }
        if (gpuGet >= channel->gpFifoEntries) {
            res->status = NV_CE_SUBMIT610_ERR_GPGET_INVALID;
            poison();
            break;
        }
        state->lastObservedGpuGet = gpuGet;
        NVAmpereRingWritePlan ring = {};
        const NVChannelU32 rv = nvAmperePlanOneGpfifoWrite(
            channel->gpFifoEntries, state->cpuPut, gpuGet, gpfifoEntry, &ring);
        if (rv != NV_CHANNEL_RING_OK) {
            res->status = (rv == NV_CHANNEL_RING_FULL) ? NV_CE_SUBMIT610_ERR_RING_FULL : NV_CE_SUBMIT610_ERR_PLAN;
            break;
        }
        res->ringSlot = ring.slot;
        res->newGpPut = ring.newGpPut;

        res->stage = NV_CE_SUBMIT610_STAGE_WRITE_PUSHBUFFER;
        res->nativeStatus = io.writePushbuffer(io.ctx, pushOffsetBytes, pushWords, pushDwords);
        if (res->nativeStatus != 0u || io.fence(io.ctx, NV_GSP_COMPLETION_FENCE_STORE) != 0u) {
            res->status = NV_CE_SUBMIT610_ERR_IO;
            poison();
            break;
        }

        res->stage = NV_CE_SUBMIT610_STAGE_WRITE_GPFIFO;
        res->nativeStatus = io.writeGpfifoEntry(io.ctx, ring.slot, ring.entry);
        if (res->nativeStatus != 0u || io.fence(io.ctx, NV_GSP_COMPLETION_FENCE_STORE) != 0u) {
            res->status = NV_CE_SUBMIT610_ERR_IO;
            poison();
            break;
        }

        res->stage = NV_CE_SUBMIT610_STAGE_PUBLISH_GPPUT;
        state->obligations.retainChannelBacking = true;
        state->obligations.retainPushbuffer = true;
        state->obligations.retainSemaphore = true;
        state->obligations.retainTransferBuffers = true;
        res->nativeStatus = io.writeUserd(io.ctx, NV_CE_SUBMIT610_USERD_GPPUT_OFFSET, ring.newGpPut);
        if (res->nativeStatus != 0u) { res->status = NV_CE_SUBMIT610_ERR_IO; poison(); break; }
        res->gpPutPublished = true;
        state->cpuPut = ring.newGpPut;
        ++state->nextFenceValue;
        ++state->submittedJobs;
        if (io.fence(io.ctx, NV_GSP_COMPLETION_FENCE_STORE) != 0u) {
            res->status = NV_CE_SUBMIT610_ERR_IO;
            poison();
            break;
        }

        res->stage = NV_CE_SUBMIT610_STAGE_RING_DOORBELL;
        NVGspCeSubmit610Status bellSt = NV_CE_SUBMIT610_NOT_ATTEMPTED;
        res->nativeStatus = nvGspCeRingDoorbell610(io, NV_CE_SUBMIT610_DOORBELL_BAR0_REG,
                                                   channel->workSubmitToken, bellSt);
        if (res->nativeStatus != 0u) {
            res->status = (bellSt != NV_CE_SUBMIT610_NOT_ATTEMPTED) ? bellSt : NV_CE_SUBMIT610_ERR_IO;
            poison();
            break;
        }
        res->doorbellIssued = true;

        res->stage = NV_CE_SUBMIT610_STAGE_WAIT_FENCE;
        if (!tick()) { res->status = NV_CE_SUBMIT610_ERR_CLOCK; poison(); break; }
        const NVGspWprU64 waitStart = clock.last;
        bool completed = false;
        for (NVU32 attempt = 0u; attempt < budget.maxPollAttempts; ++attempt) {
            ++res->pollAttempts;
            if (io.fence(io.ctx, NV_GSP_COMPLETION_FENCE_FULL) != 0u) {
                res->status = NV_CE_SUBMIT610_ERR_IO; poison(); break;
            }
            NVU32 rawSem = 0u;
            res->nativeStatus = io.readSemaphore(io.ctx, &rawSem);
            if (res->nativeStatus != 0u) { res->status = NV_CE_SUBMIT610_ERR_IO; poison(); break; }
            if (!tick()) { res->status = NV_CE_SUBMIT610_ERR_CLOCK; poison(); break; }
            NVFenceU64 ext = 0ull;
            if (nvAmpereFenceExtendCompleted(state->completedFenceValue, rawSem,
                                             channel->gpFifoEntries, &ext) != NV_FENCE_PLAN_OK) {
                res->status = NV_CE_SUBMIT610_ERR_FENCE_JUMP; poison(); break;
            }
            state->completedFenceValue = ext;
            res->observedFenceValue = ext;
            if (ext >= targetFence) { completed = true; break; }
            const NVGspWprU64 waitElapsed = clock.last - waitStart;
            if (waitElapsed >= budget.timeoutUs) {
                res->status = NV_CE_SUBMIT610_ERR_TIMEOUT; poison(); break;
            }
            if (attempt + 1u == budget.maxPollAttempts) {
                res->status = NV_CE_SUBMIT610_ERR_ITERATIONS; poison(); break;
            }
            const NVU32 rem = budget.timeoutUs - static_cast<NVU32>(waitElapsed);
            nvGspBootPrefixDelay(&clock, rem < budget.pollIntervalUs ? rem : budget.pollIntervalUs);
            if (!tick()) { res->status = NV_CE_SUBMIT610_ERR_CLOCK; poison(); break; }
        }
        if (completed) {
            if (!state->obligations.quarantineTransferBuffers)
                state->obligations.retainTransferBuffers = false;
            ++state->completedJobs;
            res->stage = NV_CE_SUBMIT610_STAGE_END;
            res->status = NV_CE_SUBMIT610_OBSERVED_COMPLETE;
        }
    } while (false);

    if (clock.started) state->lastClockSample = clock.last;
    res->obligations = state->obligations;
    return res->status;
}

static inline NVGspCeSubmit610Status nvAmpereComputeValidateSubmitPreflight610(
    const NVAmpereComputeChannelState610 *channel,
    const NVGspCeSubmitState610 *state,
    const NVGspCeSubmitIo610 *inputIo,
    const NVGspRunTiming *inputTiming,
    const NVGspCeSubmitBudget610 *inputBudget)
{
    if (!channel || !state || !inputIo || !inputTiming || !inputBudget)
        return NV_CE_SUBMIT610_ERR_INPUT;
    if (!state->initialized || state->nextFenceValue == 0ull ||
        !channel->tsgAllocated || !channel->channelAllocated || !channel->computeObjAllocated ||
        !channel->channelBound || !channel->channelScheduled ||
        !channel->workSubmitTokenReady || !channel->readiness.submitReady ||
        channel->gpFifoEntries < 2u || state->cpuPut >= channel->gpFifoEntries)
        return NV_CE_SUBMIT610_ERR_CHANNEL_NOT_READY;
    if (state->faulted || state->obligations.quarantineChannel)
        return NV_CE_SUBMIT610_ERR_FAULTED;
    if (!inputIo->readUserd || !inputIo->writeUserd || !inputIo->writePushbuffer ||
        !inputIo->writeGpfifoEntry || !inputIo->readSemaphore || !inputIo->fence ||
        !inputIo->write32 || !inputTiming->nowUs || !inputTiming->delayUs)
        return NV_CE_SUBMIT610_ERR_CALLBACK;
    if (!inputBudget->timeoutUs || !inputBudget->maxElapsedUs || !inputBudget->pollIntervalUs ||
        inputBudget->pollIntervalUs > inputBudget->timeoutUs ||
        !inputBudget->maxPollAttempts || inputBudget->maxPollAttempts > NV_GSP_RUN_MAX_WAIT_ITERATIONS)
        return NV_CE_SUBMIT610_ERR_BUDGET;
    return NV_CE_SUBMIT610_OBSERVED_COMPLETE;
}

static inline NVGspCeSubmit610Status nvAmpereComputeSubmitInitAndWait610(
    const NVAmpereComputeChannelState610 *channel,
    NVGspCeSubmitState610 *state,
    const NVGspCeSubmitIo610 *inputIo,
    const NVGspRunTiming *inputTiming,
    const NVGspCeSubmitBudget610 *inputBudget,
    const NVAmpereComputeInitJob610 *job,
    NVAmpereComputeDispatchResult610 *out)
{
    if (!out) return NV_CE_SUBMIT610_ERR_INPUT;
    NVAmpereComputeDispatchResult610 res = {};
    res.status = NV_CE_SUBMIT610_NOT_ATTEMPTED;
    res.stage = NV_CE_SUBMIT610_STAGE_PREFLIGHT;
    res.doorbellBar0Reg = NV_CE_SUBMIT610_DOORBELL_BAR0_REG;
    if (state) res.obligations = state->obligations;
    if (!job) { res.status = NV_CE_SUBMIT610_ERR_INPUT; *out = res; return res.status; }

    const auto pre = nvAmpereComputeValidateSubmitPreflight610(channel, state, inputIo, inputTiming, inputBudget);
    if (pre != NV_CE_SUBMIT610_OBSERVED_COMPLETE) { res.status = pre; *out = res; return res.status; }

    const NVGspWprU64 targetFence = state->nextFenceValue;
    const NVU32 targetPayload = static_cast<NVU32>(targetFence & 0xffffffffull);
    NVAmpereComputeFencedInitPushPlan initPlan = {};
    if (nvAmpereComputePlanFencedInitPush(&job->config, job->pushGpuVa, job->fenceGpuVa,
                                          targetPayload, &initPlan) != NV_GSP_RM610_OK) {
        res.status = NV_CE_SUBMIT610_ERR_PLAN;
        *out = res;
        return res.status;
    }

    nvAmpereComputeExecuteFencedPush610(
        channel, state, inputIo, inputTiming, inputBudget,
        initPlan.push, initPlan.pushDwords, job->pushOffsetBytes,
        initPlan.gpfifoEntry, targetFence, &res);
    *out = res;
    return res.status;
}

static inline NVGspCeSubmit610Status nvAmpereComputeSubmitAndWait610(
    const NVAmpereComputeChannelState610 *channel,
    NVGspCeSubmitState610 *state,
    const NVGspCeSubmitIo610 *inputIo,
    const NVGspRunTiming *inputTiming,
    const NVGspCeSubmitBudget610 *inputBudget,
    const NVAmpereComputeDispatchJob610 *job,
    NVAmpereComputeDispatchResult610 *out)
{
    if (!out) return NV_CE_SUBMIT610_ERR_INPUT;
    NVAmpereComputeDispatchResult610 res = {};
    res.status = NV_CE_SUBMIT610_NOT_ATTEMPTED;
    res.stage = NV_CE_SUBMIT610_STAGE_PREFLIGHT;
    res.doorbellBar0Reg = NV_CE_SUBMIT610_DOORBELL_BAR0_REG;
    if (state) res.obligations = state->obligations;
    if (!job) { res.status = NV_CE_SUBMIT610_ERR_INPUT; *out = res; return res.status; }

    const auto pre = nvAmpereComputeValidateSubmitPreflight610(channel, state, inputIo, inputTiming, inputBudget);
    if (pre != NV_CE_SUBMIT610_OBSERVED_COMPLETE) { res.status = pre; *out = res; return res.status; }

    const NVGspWprU64 targetFence = state->nextFenceValue;
    const NVU32 targetPayload = static_cast<NVU32>(targetFence & 0xffffffffull);
    if (nvAmpereComputePlanQmdDispatch(job->qmdGpuVa, job->pushGpuVa, job->fenceGpuVa,
                                       targetPayload, &res.plan) != NV_GSP_RM610_OK) {
        res.status = NV_CE_SUBMIT610_ERR_PLAN;
        *out = res;
        return res.status;
    }

    nvAmpereComputeExecuteFencedPush610(
        channel, state, inputIo, inputTiming, inputBudget,
        res.plan.push, res.plan.pushDwords, job->pushOffsetBytes,
        res.plan.gpfifoEntry, targetFence, &res);
    *out = res;
    return res.status;
}

#endif // NV_AMPERE_COMPUTE610_HPP
