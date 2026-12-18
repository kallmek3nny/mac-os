// SPDX-License-Identifier: MIT
// GA107 Ampere 3D (AMPERE_B = 0xC797) Full 6-Stage Pipeline Shader Binding
// (Vertex-A/Vertex-B/Tess-Init/Tess-Eval/Geometry/Pixel with 40-bit VA,
// Register Count, Binding Group & Prefetch Blocks), 3D Shader Cache Barriers,
// FP32 NaN/Shader Control, Layered Render-Target Selection & MME Macro Loader
// + Shadow RAM Control (`clc797.h`).
//
// All method byte offsets and bitfields verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/class/clc797.h
// using Clang `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - NVC797_LOAD_MME_INSTRUCTION_RAM_POINTER / RAM  = 0x0114 / 0x0118
//   - NVC797_LOAD_MME_START_ADDRESS_RAM_POINTER / RAM= 0x011c / 0x0120
//   - NVC797_SET_MME_SHADOW_RAM_CONTROL              = 0x0124 (mode 1:0 = 0..3)
//   - NVC797_INVALIDATE_SHADER_CACHES                = 0x021c
//   - NVC797_SET_SHADER_CACHE_CONTROL                = 0x0d94 (ICACHE_PREFETCH 0:0)
//   - NVC797_INVALIDATE_SHADER_CACHES_NO_WFI         = 0x0da4
//   - NVC797_SET_RT_LAYER                            = 0x15cc (V 15:0, GS_SELECTS 16:16)
//   - NVC797_SET_SHADER_BASED_CULL                   = 0x162c (BEFORE_FETCH 0:0, BATCH 1:1)
//   - NVC797_SET_SHADER_CONTROL                      = 0x1690 (PARTIAL 0:0, NAN 1:1, F2I_NAN 2:2)
//   - NVC797_SET_PIPELINE_SHADER(0..5)               = 0x2000 + j*64
//       REGISTER_COUNT(+0x0c), BINDING(+0x10), PROGRAM_ADDRESS_A/B(+0x14/+0x18), PREFETCH(+0x1c)
//   - NVC797_SET_MME_SHADOW_SCRATCH(0..255)          = 0x3400 + i*4.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_AMPERE_3D_SHADER_CACHE_MME610_HPP
#define NV_AMPERE_3D_SHADER_CACHE_MME610_HPP

#include "NVAmpere3dState610.hpp"

// Verified clc797.h method byte offsets (distinct from NVAmpere3d610.hpp).
#define NV_C797_LOAD_MME_INSTR_RAM_PTR                 0x0114u
#define NV_C797_LOAD_MME_INSTR_RAM                     0x0118u
#define NV_C797_LOAD_MME_START_ADDR_PTR                0x011cu
#define NV_C797_LOAD_MME_START_ADDR_RAM                0x0120u
#define NV_C797_SET_MME_SHADOW_RAM_CTRL                0x0124u
#define NV_C797_INVALIDATE_3D_SHADER_CACHES            0x021cu
#define NV_C797_SET_3D_SHADER_CACHE_CTRL               0x0d94u
#define NV_C797_INVALIDATE_3D_SHADER_NO_WFI            0x0da4u
#define NV_C797_SET_RT_LAYER                           0x15ccu
#define NV_C797_SET_SHADER_BASED_CULL                  0x162cu
#define NV_C797_SET_SHADER_CONTROL                     0x1690u
#define NV_C797_SET_PIPELINE_BINDING(j)                (0x2010u + (j) * 64u)
#define NV_C797_SET_PIPELINE_PREFETCH(j)               (0x201cu + (j) * 64u)
#define NV_C797_SET_MME_SHADOW_SCRATCH(i)              (0x3400u + (i) * 4u)

// Verified shader stage indices (0..5) & hardware register / prefetch / MME limits.
#define NV_C797_PIPE_STAGE_VERTEX_A                    0u // VERTEX_CULL_BEFORE_FETCH
#define NV_C797_PIPE_STAGE_VERTEX_B                    1u // VERTEX
#define NV_C797_PIPE_STAGE_TESS_INIT                   2u // TCS / Hull
#define NV_C797_PIPE_STAGE_TESS_EVAL                   3u // TES / Domain
#define NV_C797_PIPE_STAGE_GEOMETRY                    4u // GS
#define NV_C797_PIPE_STAGE_PIXEL                       5u // FS / Fragment
#define NV_C797_PIPE_STAGE_MAX                         5u

#define NV_C797_MAX_SHADER_REGISTERS                   255u
#define NV_C797_MAX_PREFETCH_BLOCKS                    127u
#define NV_C797_MAX_BINDING_GROUP                      7u
#define NV_C797_MME_SHADOW_MODE_TRACK                  0u
#define NV_C797_MME_SHADOW_MODE_TRACK_FILTER           1u
#define NV_C797_MME_SHADOW_MODE_PASSTHROUGH            2u
#define NV_C797_MME_SHADOW_MODE_REPLAY                 3u
#define NV_C797_MME_MAX_MACRO_SLOTS                    256u
#define NV_C797_MME_MAX_INSTR_WORDS                    64u
#define NV_C797_MME_MAX_SCRATCH_REG                    255u

// Verified 3D shader cache invalidation bits.
#define NV_C797_3D_INV_INSTRUCTION                     (1u << 0)
#define NV_C797_3D_INV_LOCKS                           (1u << 1)
#define NV_C797_3D_INV_FLUSH_DATA                      (1u << 2)
#define NV_C797_3D_INV_DATA                            (1u << 4)
#define NV_C797_3D_INV_CONSTANT                        (1u << 12)
#define NV_C797_3D_INV_WFI_MASK \
    (NV_C797_3D_INV_INSTRUCTION | NV_C797_3D_INV_LOCKS | \
     NV_C797_3D_INV_FLUSH_DATA | NV_C797_3D_INV_DATA | NV_C797_3D_INV_CONSTANT)
#define NV_C797_3D_INV_NOWFI_MASK \
    (NV_C797_3D_INV_INSTRUCTION | NV_C797_3D_INV_DATA | NV_C797_3D_INV_CONSTANT)

struct NVAmpere3dPipelineStageDesc610 {
    NVU32 stageIndex;        // 0..5 (VERTEX_A..PIXEL)
    bool enable;
    NVGspWprU64 programVa40; // 256-byte aligned 40-bit shader program GPU VA
    NVU32 registerCount;     // 1..255 when enabled
    NVU32 bindingGroup;      // 0..7
    NVU32 prefetchBlocks;    // 0..127 (64B/256B icache blocks)
};

// Emit complete 0xC797 pipeline shader stage binding (2 dwords when disabled, 8 dwords when enabled).
static inline NVGspRm610Status nvC797EmitPipelineShaderStage(
    NVAmpere3dStream610 *s, const NVAmpere3dPipelineStageDesc610 *desc)
{
    if (!s || !desc || desc->stageIndex > NV_C797_PIPE_STAGE_MAX)
        return NV_GSP_RM610_ERR_ARGUMENT;

    const NVU32 stageWord = (desc->enable ? 1u : 0u) | ((desc->stageIndex & 0xfu) << 4);
    if (!desc->enable) {
        if (!nvAmpere3dStreamReserve(s, 2u)) return NV_GSP_RM610_ERR_SIZE;
        s->push[s->count++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL,
                                         NV_C797_SET_PIPELINE_SHADER(desc->stageIndex), 1u);
        s->push[s->count++] = stageWord;
        return NV_GSP_RM610_OK;
    }

    if (!desc->registerCount || desc->registerCount > NV_C797_MAX_SHADER_REGISTERS ||
        desc->bindingGroup > NV_C797_MAX_BINDING_GROUP ||
        desc->prefetchBlocks > NV_C797_MAX_PREFETCH_BLOCKS ||
        !nvAmpereComputeVa40Valid(desc->programVa40, 256u, 256u))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 8u))
        return NV_GSP_RM610_ERR_SIZE;

    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL,
                              NV_C797_SET_PIPELINE_SHADER(desc->stageIndex), 1u);
    s->push[p++] = stageWord;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL,
                              NV_C797_SET_PIPELINE_REGISTER_COUNT(desc->stageIndex), 5u);
    s->push[p++] = desc->registerCount;
    s->push[p++] = desc->bindingGroup;
    s->push[p++] = static_cast<NVU32>((desc->programVa40 >> 32) & 0xffu);
    s->push[p++] = static_cast<NVU32>(desc->programVa40 & 0xffffffffull);
    s->push[p++] = desc->prefetchBlocks;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Emit 3D shader cache invalidation barrier (WFI or NO_WFI) + icache prefetch control (4 dwords).
static inline NVGspRm610Status nvC797Emit3dShaderCacheBarrier(
    NVAmpere3dStream610 *s, NVU32 invalidateMask, bool noWfi, bool enableIcachePrefetch)
{
    const NVU32 allowed = noWfi ? NV_C797_3D_INV_NOWFI_MASK : NV_C797_3D_INV_WFI_MASK;
    if (!s || !invalidateMask || (invalidateMask & ~allowed) != 0u)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 4u))
        return NV_GSP_RM610_ERR_SIZE;

    const NVU32 invMethod = noWfi ? NV_C797_INVALIDATE_3D_SHADER_NO_WFI : NV_C797_INVALIDATE_3D_SHADER_CACHES;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, invMethod, 1u);
    s->push[p++] = invalidateMask;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_3D_SHADER_CACHE_CTRL, 1u);
    s->push[p++] = enableIcachePrefetch ? 1u : 0u;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Configure FP32 NaN/F2I shader behavior, shader-based culling & layered RT slice selection (6 dwords).
static inline NVGspRm610Status nvC797EmitShaderControlAndRtLayer(
    NVAmpere3dStream610 *s,
    bool fp64CompatNan, bool f2iPassIndefinite,
    bool cullBeforeFetch, bool batchCull,
    NVU32 rtLayerIndex16, bool gsSelectsLayer)
{
    if (!s || rtLayerIndex16 > 0xffffu)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 6u))
        return NV_GSP_RM610_ERR_SIZE;

    const NVU32 shCtrl = (fp64CompatNan ? (1u << 1) : 0u) | (f2iPassIndefinite ? (1u << 2) : 0u);
    const NVU32 shCull = (cullBeforeFetch ? 1u : 0u) | (batchCull ? (1u << 1) : 0u);
    const NVU32 rtLay  = (rtLayerIndex16 & 0xffffu) | (gsSelectsLayer ? (1u << 16) : 0u);
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_SHADER_CONTROL, 1u);
    s->push[p++] = shCtrl;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_SHADER_BASED_CULL, 1u);
    s->push[p++] = shCull;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_RT_LAYER, 1u);
    s->push[p++] = rtLay;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Load one Ampere MME macro (e.g. indirect draw macro) into MME instruction RAM & start-address table (6 + N dwords).
static inline NVGspRm610Status nvC797EmitLoadMmeMacro(
    NVAmpere3dStream610 *s,
    NVU32 macroSlot, NVU32 instrRamWordOffset,
    const NVU32 *instrWords, NVU32 wordCount)
{
    if (!s || !instrWords || !wordCount || wordCount > NV_C797_MME_MAX_INSTR_WORDS ||
        macroSlot >= NV_C797_MME_MAX_MACRO_SLOTS || instrRamWordOffset > 0xfffu)
        return NV_GSP_RM610_ERR_ARGUMENT;
    const NVU32 need = 6u + wordCount;
    if (!nvAmpere3dStreamReserve(s, need))
        return NV_GSP_RM610_ERR_SIZE;

    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_LOAD_MME_START_ADDR_PTR, 2u);
    s->push[p++] = macroSlot;
    s->push[p++] = instrRamWordOffset;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_LOAD_MME_INSTR_RAM_PTR, 1u);
    s->push[p++] = instrRamWordOffset;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_NON_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_LOAD_MME_INSTR_RAM, wordCount);
    for (NVU32 i = 0u; i < wordCount; ++i)
        s->push[p++] = instrWords[i];
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Configure MME shadow RAM mode & write one MME shadow scratch register (4 dwords).
static inline NVGspRm610Status nvC797EmitMmeShadowControlAndScratch(
    NVAmpere3dStream610 *s, NVU32 shadowMode, NVU32 scratchIndex, NVU32 scratchValue)
{
    if (!s || shadowMode > NV_C797_MME_SHADOW_MODE_REPLAY || scratchIndex > NV_C797_MME_MAX_SCRATCH_REG)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 4u))
        return NV_GSP_RM610_ERR_SIZE;

    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_MME_SHADOW_RAM_CTRL, 1u);
    s->push[p++] = shadowMode;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_MME_SHADOW_SCRATCH(scratchIndex), 1u);
    s->push[p++] = scratchValue;
    s->count = p;
    return NV_GSP_RM610_OK;
}

#endif // NV_AMPERE_3D_SHADER_CACHE_MME610_HPP
