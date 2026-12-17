// SPDX-License-Identifier: MIT
// GA107 Ampere Compute Engine (AMPERE_COMPUTE_B = 0xC7C0, SM 8.6) Extended
// Command Stream Encoders: Inline 256-Byte QMD Upload & Dispatch, Bindless
// Texture & Sampler Pool Binding (49-bit VA), Shader Cache Invalidation,
// Compute GPU Timestamps (16-byte 4-word PTIMER), Conditional Execution,
// and Fenced Execution.
//
// All method offsets and bitfields verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/class/clc7c0.h:
//   SET_INLINE_QMD_ADDRESS_A/B  = 0x0318/0x031c (:491-495, va >> 8 across A/B)
//   LOAD_INLINE_QMD_DATA(0..63) = 0x0320 + i*4 (:497-498)
//   ACTIVATE_PERF_SETTINGS_FOR_COMPUTE_CONTEXT = 0x12a8 (:634-637)
//   INVALIDATE_TEXTURE_HEADER_CACHE = 0x1334 (:645), INVALIDATE_SAMPLER_CACHE_NO_WFI = 0x1424 (:657)
//   SET_RENDER_ENABLE_A/B/C = 0x1550..0x1558 (:668-680, 40-bit VA)
//   SET_TEX_SAMPLER_POOL_A/B/C = 0x155c..0x1564 (:682-689, 49-bit VA!)
//   SET_TEX_HEADER_POOL_A/B/C  = 0x1574..0x157c (:691-698, 49-bit VA!)
//   INVALIDATE_SHADER_CACHES_NO_WFI = 0x1698 (:700-709: INST=bit0, DATA=bit4, CONST=bit12)
//   SET_REPORT_SEMAPHORE_A/B/C/D = 0x1b00..0x1b0c (:732-771, 40-bit VA, 4WORDS=0 / 1WORD=1)
//   SET_BINDLESS_TEXTURE = 0x2608 (:779-780, CB slot 2:0).
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_AMPERE_COMPUTE_EXT610_HPP
#define NV_AMPERE_COMPUTE_EXT610_HPP

#include "NVAmpereCompute610.hpp"

// Verified clc7c0.h extended compute method byte offsets.
#define NV_C7C0_SET_INLINE_QMD_ADDRESS_A              0x0318u
#define NV_C7C0_LOAD_INLINE_QMD_DATA(i)               (0x0320u + (i) * 4u)
#define NV_C7C0_ACTIVATE_PERF_SETTINGS                0x12a8u
#define NV_C7C0_INVALIDATE_TEX_HEADER_CACHE           0x1334u
#define NV_C7C0_INVALIDATE_SAMPLER_CACHE_NO_WFI       0x1424u
#define NV_C7C0_SET_RENDER_ENABLE_A                   0x1550u
#define NV_C7C0_SET_RENDER_ENABLE_C                   0x1558u
#define NV_C7C0_SET_TEX_SAMPLER_POOL_A                0x155cu
#define NV_C7C0_SET_TEX_HEADER_POOL_A                 0x1574u
#define NV_C7C0_INVALIDATE_SHADER_CACHES_NO_WFI       0x1698u
#define NV_C7C0_SET_BINDLESS_TEXTURE                  0x2608u

#define NV_C7C0_INV_SHADER_INST_BIT                   (1u << 0)
#define NV_C7C0_INV_SHADER_DATA_BIT                   (1u << 4)
#define NV_C7C0_INV_SHADER_CONST_BIT                  (1u << 12)
#define NV_C7C0_INV_SHADER_ALL                        (NV_C7C0_INV_SHADER_INST_BIT | NV_C7C0_INV_SHADER_DATA_BIT | NV_C7C0_INV_SHADER_CONST_BIT)

#define NV_C7C0_INLINE_QMD_DWORDS                     64u // 256 bytes = 64 dwords
#define NV_C7C0_STREAM_MAX_DWORDS                     256u
#define NV_C7C0_STREAM_FENCE_RESERVE_DWORDS           7u  // WAIT_FOR_IDLE(2) + REPORT_SEMAPHORE(5)

struct NVAmpereComputeStream610 {
    NVU32 push[NV_C7C0_STREAM_MAX_DWORDS];
    NVU32 count;
    bool finalized;
};

static inline void nvC7c0StreamReset(NVAmpereComputeStream610 *s)
{
    if (!s) return;
    *s = {};
}

static inline bool nvC7c0StreamReserve(const NVAmpereComputeStream610 *s, NVU32 dwords)
{
    if (!s || s->finalized) return false;
    return dwords <= (NV_C7C0_STREAM_MAX_DWORDS - NV_C7C0_STREAM_FENCE_RESERVE_DWORDS) - s->count;
}

// Activate compute context performance settings (0x12a8).
static inline NVGspRm610Status nvC7c0EmitActivatePerfSettings(
    NVAmpereComputeStream610 *s, bool enableAll)
{
    if (!s) return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvC7c0StreamReserve(s, 2u)) return NV_GSP_RM610_ERR_SIZE;
    s->push[s->count++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_ACTIVATE_PERF_SETTINGS, 1u);
    s->push[s->count++] = enableAll ? 1u : 0u;
    return NV_GSP_RM610_OK;
}

// Bind 49-bit VA TIC/TSC pools + bindless CB slot (0..7) and invalidate texture/sampler caches.
static inline NVGspRm610Status nvC7c0EmitTextureAndBindlessPools(
    NVAmpereComputeStream610 *s,
    NVGspWprU64 ticPoolGpuVa, NVU32 ticMaxIndex,
    NVGspWprU64 tscPoolGpuVa, NVU32 tscMaxIndex,
    NVU32 bindlessCbSlot)
{
    if (!s || !ticMaxIndex || ticMaxIndex > 0x3fffffu || !tscMaxIndex || tscMaxIndex > 0xfffffu ||
        bindlessCbSlot > 7u ||
        !nvAmpereComputeVa49Valid(ticPoolGpuVa, static_cast<NVGspWprU64>(ticMaxIndex) * 32ull, 32u) ||
        !nvAmpereComputeVa49Valid(tscPoolGpuVa, static_cast<NVGspWprU64>(tscMaxIndex) * 32ull, 32u))
        return NV_GSP_RM610_ERR_ARGUMENT;
    // TIC(4) + TSC(4) + BINDLESS(2) + INV_SAMPLER(2) + INV_TEX_HDR(2) = 14 dwords
    if (!nvC7c0StreamReserve(s, 14u)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SET_TEX_HEADER_POOL_A, 3u);
    s->push[p++] = static_cast<NVU32>((ticPoolGpuVa >> 32) & 0x1ffffu);
    s->push[p++] = static_cast<NVU32>(ticPoolGpuVa & 0xffffffffull);
    s->push[p++] = ticMaxIndex;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SET_TEX_SAMPLER_POOL_A, 3u);
    s->push[p++] = static_cast<NVU32>((tscPoolGpuVa >> 32) & 0x1ffffu);
    s->push[p++] = static_cast<NVU32>(tscPoolGpuVa & 0xffffffffull);
    s->push[p++] = tscMaxIndex;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SET_BINDLESS_TEXTURE, 1u);
    s->push[p++] = bindlessCbSlot & 0x7u;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_INVALIDATE_SAMPLER_CACHE_NO_WFI, 1u);
    s->push[p++] = 0u; // LINES_ALL
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_INVALIDATE_TEX_HEADER_CACHE, 1u);
    s->push[p++] = 0u; // LINES_ALL
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Invalidate Compute shader instruction/global-data/constant caches (clc7c0.h = 0x1698).
static inline NVGspRm610Status nvC7c0EmitInvalidateShaderCaches(
    NVAmpereComputeStream610 *s, NVU32 cacheMask, bool waitForIdleFirst)
{
    if (!s || !cacheMask || (cacheMask & ~NV_C7C0_INV_SHADER_ALL) != 0u)
        return NV_GSP_RM610_ERR_ARGUMENT;
    const NVU32 need = waitForIdleFirst ? 4u : 2u;
    if (!nvC7c0StreamReserve(s, need)) return NV_GSP_RM610_ERR_SIZE;
    if (waitForIdleFirst) {
        s->push[s->count++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_WAIT_FOR_IDLE, 1u);
        s->push[s->count++] = 0u;
    }
    s->push[s->count++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_INVALIDATE_SHADER_CACHES_NO_WFI, 1u);
    s->push[s->count++] = cacheMask;
    return NV_GSP_RM610_OK;
}

// Inline 256-byte QMD upload & immediate compute launch:
//   SET_INLINE_QMD_ADDRESS_A/B (va >> 8, 3) + LOAD_INLINE_QMD_DATA[0..63] (65) +
//   SEND_PCAS_A (2) + SEND_SIGNALING_PCAS2_B (2) = 72 dwords!
static inline NVGspRm610Status nvC7c0EmitInlineQmdUploadAndDispatch(
    NVAmpereComputeStream610 *s, NVGspWprU64 qmdGpuVa,
    const NVU32 qmdDwords[NV_C7C0_INLINE_QMD_DWORDS])
{
    if (!s || !qmdDwords || !nvAmpereComputeVa40Valid(qmdGpuVa, 256ull, 256u))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvC7c0StreamReserve(s, 72u)) return NV_GSP_RM610_ERR_SIZE;

    const NVGspWprU64 shifted8 = qmdGpuVa >> 8;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SET_INLINE_QMD_ADDRESS_A, 2u);
    s->push[p++] = static_cast<NVU32>(shifted8 >> 32);
    s->push[p++] = static_cast<NVU32>(shifted8 & 0xffffffffull);
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_LOAD_INLINE_QMD_DATA(0u), NV_C7C0_INLINE_QMD_DWORDS);
    for (NVU32 i = 0u; i < NV_C7C0_INLINE_QMD_DWORDS; ++i) s->push[p++] = qmdDwords[i];
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SEND_PCAS_A, 1u);
    s->push[p++] = static_cast<NVU32>(shifted8 & 0xffffffffull);
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SEND_SIGNALING_PCAS2_B, 1u);
    s->push[p++] = NV_C7C0_PCAS2_INVALIDATE_PREFETCH_COPY_SCHED;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Emit 5-dword 16-byte Compute GPU timestamp / report record (STRUCTURE_SIZE_FOUR_WORDS = 0).
static inline NVGspRm610Status nvC7c0EmitTimestampReport(
    NVAmpereComputeStream610 *s, NVGspWprU64 reportGpuVa, NVU32 tagPayload)
{
    if (!s || !nvAmpereComputeVa40Valid(reportGpuVa, 16ull, 16u))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvC7c0StreamReserve(s, 5u)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SET_REPORT_SEMAPHORE_A, 4u);
    s->push[p++] = static_cast<NVU32>((reportGpuVa >> 32) & 0xffu);
    s->push[p++] = static_cast<NVU32>(reportGpuVa & 0xffffffffull);
    s->push[p++] = tagPayload;
    s->push[p++] = 0u; // OPERATION_RELEASE (0) | STRUCTURE_SIZE_FOUR_WORDS (0)
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Emit Compute conditional execution (SET_RENDER_ENABLE_A/B/C, modes 0..4).
static inline NVGspRm610Status nvC7c0EmitConditionalEnable(
    NVAmpereComputeStream610 *s, NVU32 mode, NVGspWprU64 predicateGpuVa)
{
    if (!s || mode > 4u) return NV_GSP_RM610_ERR_ARGUMENT;
    if (mode <= 1u) {
        if (!nvC7c0StreamReserve(s, 2u)) return NV_GSP_RM610_ERR_SIZE;
        s->push[s->count++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SET_RENDER_ENABLE_C, 1u);
        s->push[s->count++] = mode;
        return NV_GSP_RM610_OK;
    }
    if (!nvAmpereComputeVa40Valid(predicateGpuVa, 16ull, 16u))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvC7c0StreamReserve(s, 4u)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SET_RENDER_ENABLE_A, 3u);
    s->push[p++] = static_cast<NVU32>((predicateGpuVa >> 32) & 0xffu);
    s->push[p++] = static_cast<NVU32>(predicateGpuVa & 0xffffffffull);
    s->push[p++] = mode;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Finalize any assembled NVAmpereComputeStream610 with WAIT_FOR_IDLE + 1-word
// completion semaphore and submit via the audited 610 executor!
static inline NVGspCeSubmit610Status nvC7c0SubmitComputeStreamAndWait610(
    const NVAmpereComputeChannelState610 *channel,
    NVGspCeSubmitState610 *state,
    const NVGspCeSubmitIo610 *io,
    const NVGspRunTiming *timing,
    const NVGspCeSubmitBudget610 *budget,
    NVAmpereComputeStream610 *stream,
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
        stream->count > NV_C7C0_STREAM_MAX_DWORDS - NV_C7C0_STREAM_FENCE_RESERVE_DWORDS) {
        res.status = NV_CE_SUBMIT610_ERR_INPUT;
        *out = res;
        return res.status;
    }

    const auto pre = nvAmpereComputeValidateSubmitPreflight610(channel, state, io, timing, budget);
    if (pre != NV_CE_SUBMIT610_OBSERVED_COMPLETE) { res.status = pre; *out = res; return res.status; }
    if (!nvAmpereComputeVa40Valid(fenceGpuVa, 4ull, 4u)) {
        res.status = NV_CE_SUBMIT610_ERR_PLAN; *out = res; return res.status;
    }
    const NVU32 totalBytes = (stream->count + NV_C7C0_STREAM_FENCE_RESERVE_DWORDS) * 4u;
    if (nvGspCeRangesOverlap64(pushGpuVa, totalBytes, fenceGpuVa, 4ull)) {
        res.status = NV_CE_SUBMIT610_ERR_PLAN; *out = res; return res.status;
    }
    NVSubmitU64 gpEntry = 0ull;
    if (nvSubmitGpfifoEntry(pushGpuVa, totalBytes, &gpEntry) != NV_SUBMIT_PLAN_OK) {
        res.status = NV_CE_SUBMIT610_ERR_PLAN; *out = res; return res.status;
    }

    const NVGspWprU64 targetFence = state->nextFenceValue;
    const NVU32 payload = static_cast<NVU32>(targetFence & 0xffffffffull);
    NVU32 p = stream->count;
    stream->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_WAIT_FOR_IDLE, 1u);
    stream->push[p++] = 0u;
    stream->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SET_REPORT_SEMAPHORE_A, 4u);
    stream->push[p++] = static_cast<NVU32>((fenceGpuVa >> 32) & 0xffu);
    stream->push[p++] = static_cast<NVU32>(fenceGpuVa & 0xffffffffull);
    stream->push[p++] = payload;
    stream->push[p++] = NV_C7C0_REPORT_SEMAPHORE_RELEASE_ONE_WORD;
    stream->count = p;
    stream->finalized = true;

    nvAmpereComputeExecuteFencedPush610(
        channel, state, io, timing, budget,
        stream->push, stream->count, pushOffsetBytes, gpEntry, targetFence, &res);
    *out = res;
    return res.status;
}

#endif // NV_AMPERE_COMPUTE_EXT610_HPP
