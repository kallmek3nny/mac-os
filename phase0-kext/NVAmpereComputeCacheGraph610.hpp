// SPDX-License-Identifier: MIT
// GA107 Ampere Compute (`AMPERE_COMPUTE_B = 0xC7C0`, `clc7c0.h`) Hardware
// Shader / Texture-Header / Sampler Cache Barriers, 49-Bit VA Compute TIC/TSC
// & Bindless Texture Binding, CWD Reference-Counter & PCAS2 Dependency-Graph
// Dispatch, SKED Cache Control, and Compute MME 49-Bit VA Atomic Reductions.
//
// All method byte offsets and bitfields verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/class/clc7c0.h
// using Clang `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - NVC7C0_INVALIDATE_SHADER_CACHES                    = 0x021c
//       INSTRUCTION[0], LOCKS[1], FLUSH_DATA[2], DATA[4], CONSTANT[12]
//   - NVC7C0_INVALIDATE_TEXTURE_HEADER_CACHE_NO_WFI      = 0x0244
//   - NVC7C0_SET_CWD_REF_COUNTER                         = 0x0248 (SELECT 5:0, VALUE 23:8)
//   - NVC7C0_SEND_PCAS_A                                 = 0x02b4 (QMD_ADDR >> 8)
//   - NVC7C0_SEND_SIGNALING_PCAS2_B                      = 0x02c0 (ACTION 3:0, SELECT 13:8, OFF_M1 23:14)
//   - NVC7C0_SET_SKED_CACHE_CONTROL                      = 0x02cc (IGNORE_VEID 0:0)
//   - NVC7C0_SET_MME_MEM_ADDRESS_A/B                     = 0x0550 / 0x0554 (49-bit VA)
//   - NVC7C0_MME_DMA_REDUCTION / SYSMEMBAR / SYNC        = 0x0568 / 0x056c / 0x0570
//   - NVC7C0_INVALIDATE_SAMPLER_CACHE_NO_WFI             = 0x1424
//   - NVC7C0_SET_TEX_SAMPLER_POOL_A/B/C                  = 0x155c..0x1564 (49-bit VA, maxIdx 19:0)
//   - NVC7C0_SET_TEX_HEADER_POOL_A/B/C                   = 0x1574..0x157c (49-bit VA, maxIdx 21:0)
//   - NVC7C0_SET_BINDLESS_TEXTURE                        = 0x2608 (CB slot 2:0).
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_AMPERE_COMPUTE_CACHE_GRAPH610_HPP
#define NV_AMPERE_COMPUTE_CACHE_GRAPH610_HPP

#include "NVAmpereCompute610.hpp"

// Verified clc7c0.h method byte offsets.
#define NV_C7C0_INVALIDATE_SHADER_CACHES               0x021cu
#define NV_C7C0_INVALIDATE_TEX_HEADER_NO_WFI           0x0244u
#define NV_C7C0_SET_CWD_REF_COUNTER                    0x0248u
#define NV_C7C0_SET_SKED_CACHE_CONTROL                 0x02ccu
#define NV_C7C0_SET_MME_MEM_ADDRESS_A                  0x0550u
#define NV_C7C0_MME_DMA_REDUCTION                      0x0568u
#define NV_C7C0_MME_DMA_SYSMEMBAR                      0x056cu
#define NV_C7C0_MME_DMA_SYNC                           0x0570u
#define NV_C7C0_INVALIDATE_SAMPLER_NO_WFI              0x1424u
#define NV_C7C0_SET_TEX_SAMPLER_POOL_A                 0x155cu
#define NV_C7C0_SET_TEX_HEADER_POOL_A                  0x1574u
#define NV_C7C0_SET_BINDLESS_TEXTURE                   0x2608u

// Verified clc7c0.h shader cache invalidation bitfields.
#define NV_C7C0_INV_CACHE_INSTRUCTION                  (1u << 0)
#define NV_C7C0_INV_CACHE_LOCKS                        (1u << 1)
#define NV_C7C0_INV_CACHE_FLUSH_DATA                   (1u << 2)
#define NV_C7C0_INV_CACHE_DATA                         (1u << 4)
#define NV_C7C0_INV_CACHE_CONSTANT                     (1u << 12)
#define NV_C7C0_INV_CACHE_VALID_MASK \
    (NV_C7C0_INV_CACHE_INSTRUCTION | NV_C7C0_INV_CACHE_LOCKS | \
     NV_C7C0_INV_CACHE_FLUSH_DATA | NV_C7C0_INV_CACHE_DATA | NV_C7C0_INV_CACHE_CONSTANT)

// Verified clc7c0.h PCAS2 action codes (holes 4, 5, >13 are invalid!).
#define NV_C7C0_PCAS2_ACTION_NOP                       0x0u
#define NV_C7C0_PCAS2_ACTION_INVALIDATE                0x1u
#define NV_C7C0_PCAS2_ACTION_SCHEDULE                  0x2u
#define NV_C7C0_PCAS2_ACTION_INV_COPY_SCHED            0x3u
#define NV_C7C0_PCAS2_ACTION_INC_PUT                   0x6u
#define NV_C7C0_PCAS2_ACTION_DEC_DEPENDENCE            0x7u
#define NV_C7C0_PCAS2_ACTION_PREFETCH                  0x8u
#define NV_C7C0_PCAS2_ACTION_PREFETCH_SCHED            0x9u
#define NV_C7C0_PCAS2_ACTION_INV_PREFETCH_COPY_SCHED   0xau
#define NV_C7C0_PCAS2_ACTION_INV_PREFETCH_COPY_FORCE   0xbu
#define NV_C7C0_PCAS2_ACTION_INC_DEPENDENCE            0xcu
#define NV_C7C0_PCAS2_ACTION_INC_CWD_REF_COUNTER       0xdu

// Verified clc7c0.h pool & reduction limits.
#define NV_C7C0_SAMPLER_POOL_MAX_INDEX                 0xfffffu   // 20-bit
#define NV_C7C0_HEADER_POOL_MAX_INDEX                  0x3fffffu  // 22-bit
#define NV_C7C0_BINDLESS_CB_MAX_SLOT                   7u
#define NV_C7C0_CWD_REF_MAX_SELECT                     63u
#define NV_C7C0_MME_RED_OP_MAX                         7u

// Exact emitted pushbuffer dword counts.
#define NV_C7C0_SHADER_CACHE_INV_DWORDS                2u
#define NV_C7C0_TEX_SAMPLER_INV_DWORDS                 4u
#define NV_C7C0_TEX_POOL_BIND_DWORDS                   10u
#define NV_C7C0_CWD_PCAS2_GRAPH_DWORDS                 8u

static inline bool nvC7c0Pcas2ActionValid(NVU32 action)
{
    return (action <= NV_C7C0_PCAS2_ACTION_INV_COPY_SCHED) ||
           (action >= NV_C7C0_PCAS2_ACTION_INC_PUT && action <= NV_C7C0_PCAS2_ACTION_INC_CWD_REF_COUNTER);
}

// Build 2-dword C7C0 shader/data/constant cache invalidation barrier (MTLBarrierScopeBuffers).
static inline NVGspRm610Status nvC7c0BuildShaderCacheInvalidatePush610(
    NVU32 cacheMask, NVU32 *outPush, NVU32 outCap, NVU32 *outDwords)
{
    if (!outPush || !outDwords || outCap < NV_C7C0_SHADER_CACHE_INV_DWORDS ||
        !cacheMask || (cacheMask & ~NV_C7C0_INV_CACHE_VALID_MASK) != 0u)
        return NV_GSP_RM610_ERR_ARGUMENT;

    outPush[0] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_INVALIDATE_SHADER_CACHES, 1u);
    outPush[1] = cacheMask;
    *outDwords = NV_C7C0_SHADER_CACHE_INV_DWORDS;
    return NV_GSP_RM610_OK;
}

// Build 4-dword C7C0 TIC + TSC cache invalidation (ALL or single 22-bit tagged line, NO_WFI).
static inline NVGspRm610Status nvC7c0BuildTexSamplerCacheInvalidatePush610(
    bool singleLine, NVU32 tag22,
    NVU32 *outPush, NVU32 outCap, NVU32 *outDwords)
{
    if (!outPush || !outDwords || outCap < NV_C7C0_TEX_SAMPLER_INV_DWORDS ||
        (singleLine && tag22 > 0x3fffffu))
        return NV_GSP_RM610_ERR_ARGUMENT;

    const NVU32 word = singleLine ? (1u | ((tag22 & 0x3fffffu) << 4)) : 0u;
    outPush[0] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_INVALIDATE_TEX_HEADER_NO_WFI, 1u);
    outPush[1] = word;
    outPush[2] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_INVALIDATE_SAMPLER_NO_WFI, 1u);
    outPush[3] = word;
    *outDwords = NV_C7C0_TEX_SAMPLER_INV_DWORDS;
    return NV_GSP_RM610_OK;
}

// Build 10-dword C7C0 49-bit VA compute TIC/TSC pool + bindless CB slot binding!
static inline NVGspRm610Status nvC7c0BuildTexSamplerPoolBindPush610(
    NVGspWprU64 samplerPoolVa49, NVU32 samplerMaxIndex,
    NVGspWprU64 headerPoolVa49, NVU32 headerMaxIndex,
    NVU32 bindlessCbSlot,
    NVU32 *outPush, NVU32 outCap, NVU32 *outDwords)
{
    if (!outPush || !outDwords || outCap < NV_C7C0_TEX_POOL_BIND_DWORDS ||
        samplerMaxIndex > NV_C7C0_SAMPLER_POOL_MAX_INDEX ||
        headerMaxIndex > NV_C7C0_HEADER_POOL_MAX_INDEX ||
        bindlessCbSlot > NV_C7C0_BINDLESS_CB_MAX_SLOT ||
        !nvAmpereComputeVa49Valid(samplerPoolVa49, (static_cast<NVGspWprU64>(samplerMaxIndex) + 1ull) * 32ull, 32u) ||
        !nvAmpereComputeVa49Valid(headerPoolVa49, (static_cast<NVGspWprU64>(headerMaxIndex) + 1ull) * 32ull, 32u))
        return NV_GSP_RM610_ERR_ARGUMENT;

    NVU32 p = 0u;
    outPush[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SET_TEX_SAMPLER_POOL_A, 3u);
    outPush[p++] = static_cast<NVU32>((samplerPoolVa49 >> 32) & 0x1ffffu);
    outPush[p++] = static_cast<NVU32>(samplerPoolVa49 & 0xffffffffull);
    outPush[p++] = samplerMaxIndex;
    outPush[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SET_TEX_HEADER_POOL_A, 3u);
    outPush[p++] = static_cast<NVU32>((headerPoolVa49 >> 32) & 0x1ffffu);
    outPush[p++] = static_cast<NVU32>(headerPoolVa49 & 0xffffffffull);
    outPush[p++] = headerMaxIndex;
    outPush[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SET_BINDLESS_TEXTURE, 1u);
    outPush[p++] = bindlessCbSlot & 0x7u;
    *outDwords = p;
    return NV_GSP_RM610_OK;
}

// Build 8-dword C7C0 CWD reference counter + SKED cache control + PCAS2 dependency-graph dispatch!
static inline NVGspRm610Status nvC7c0BuildCwdPcas2GraphActionPush610(
    NVU32 refCounterSelect, NVU32 refCounterValue16,
    bool skedIgnoreVeid,
    NVGspWprU64 qmdGpuVa40, NVU32 pcas2Action, NVU32 pcas2Select6, NVU32 offsetMinusOne10,
    NVU32 *outPush, NVU32 outCap, NVU32 *outDwords)
{
    if (!outPush || !outDwords || outCap < NV_C7C0_CWD_PCAS2_GRAPH_DWORDS ||
        refCounterSelect > NV_C7C0_CWD_REF_MAX_SELECT || refCounterValue16 > 0xffffu ||
        !nvC7c0Pcas2ActionValid(pcas2Action) ||
        pcas2Select6 > NV_C7C0_CWD_REF_MAX_SELECT || offsetMinusOne10 > 0x3ffu ||
        !nvAmpereComputeVa40Valid(qmdGpuVa40, NV_C7C0_QMD_ALIGNMENT, NV_C7C0_QMD_ALIGNMENT))
        return NV_GSP_RM610_ERR_ARGUMENT;

    NVU32 p = 0u;
    outPush[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SET_CWD_REF_COUNTER, 1u);
    outPush[p++] = (refCounterSelect & 0x3fu) | ((refCounterValue16 & 0xffffu) << 8);
    outPush[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SET_SKED_CACHE_CONTROL, 1u);
    outPush[p++] = skedIgnoreVeid ? 1u : 0u;
    outPush[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SEND_PCAS_A, 1u);
    outPush[p++] = static_cast<NVU32>((qmdGpuVa40 >> 8) & 0xffffffffull);
    outPush[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SEND_SIGNALING_PCAS2_B, 1u);
    outPush[p++] = (pcas2Action & 0xfu) | ((pcas2Select6 & 0x3fu) << 8) | ((offsetMinusOne10 & 0x3ffu) << 14);
    *outDwords = p;
    return NV_GSP_RM610_OK;
}

// Build 5- or 9-dword C7C0 compute-queue 49-bit VA MME hardware atomic reduction + optional SYSMEMBAR/SYNC!
static inline NVGspRm610Status nvC7c0BuildMmeAtomicReductionPush610(
    NVGspWprU64 targetGpuVa49, NVU32 reductionOp, bool signedFormat, bool eightBytes,
    bool emitSysmemBarAndSync,
    NVU32 *outPush, NVU32 outCap, NVU32 *outDwords)
{
    const NVU32 bytes = eightBytes ? 8u : 4u;
    const NVU32 need = emitSysmemBarAndSync ? 9u : 5u;
    if (!outPush || !outDwords || outCap < need || reductionOp > NV_C7C0_MME_RED_OP_MAX ||
        !nvAmpereComputeVa49Valid(targetGpuVa49, bytes, bytes))
        return NV_GSP_RM610_ERR_ARGUMENT;

    NVU32 p = 0u;
    outPush[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_SET_MME_MEM_ADDRESS_A, 2u);
    outPush[p++] = static_cast<NVU32>((targetGpuVa49 >> 32) & 0x1ffffu);
    outPush[p++] = static_cast<NVU32>(targetGpuVa49 & 0xffffffffull);
    outPush[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_MME_DMA_REDUCTION, 1u);
    outPush[p++] = (reductionOp & 0x7u) | (signedFormat ? (1u << 4) : 0u) | (eightBytes ? (1u << 8) : 0u);
    if (emitSysmemBarAndSync) {
        outPush[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_MME_DMA_SYSMEMBAR, 1u);
        outPush[p++] = 0u;
        outPush[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_COMPUTE_SUBCHANNEL, NV_C7C0_MME_DMA_SYNC, 1u);
        outPush[p++] = 0u;
    }
    *outDwords = p;
    return NV_GSP_RM610_OK;
}

#endif // NV_AMPERE_COMPUTE_CACHE_GRAPH610_HPP
