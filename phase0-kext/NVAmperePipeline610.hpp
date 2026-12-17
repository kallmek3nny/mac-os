// SPDX-License-Identifier: MIT
// GA107 Ampere 3D Graphics Engine (AMPERE_B = 0xC797, SM 8.6) Shader Pipeline
// Binding, Shader Local Memory, Inline Constant Buffer Uniform Upload, Cache
// Invalidation, and Complete Textured Render-Pass Pushbuffer Composer & Runner.
//
// All method offsets and bitfields verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/class/clc797.h:
//   WAIT_FOR_IDLE = 0x0110 (:52)
//   SET_SHADER_LOCAL_MEMORY_WINDOW = 0x077c (:879)
//   SET_SHADER_LOCAL_MEMORY_A/B/C/D/E = 0x0790..0x07a0 (:882-895, 40-bit VA)
//   INVALIDATE_SHADER_CACHES_NO_WFI = 0x0da4 (:1275-1284: INST=bit0, DATA=bit4, CONST=bit12)
//   SET_PIPELINE_SHADER(j) = 0x2000 + j*64 (:4233-4243: ENABLE=0:0, TYPE=7:4)
//   SET_PIPELINE_REGISTER_COUNT(j) = 0x200c + j*64 (:4251-4252: 8:0)
//   SET_PIPELINE_BINDING(j) = 0x2010 + j*64 (:4254-4255: GROUP=2:0)
//   SET_PIPELINE_PROGRAM_ADDRESS_A/B(j) = 0x2014/0x2018 + j*64 (:4257-4261, 40-bit VA)
//   SET_PIPELINE_PROGRAM_PREFETCH(j) = 0x201c + j*64 (:4263-4264: 6:0)
//   LOAD_CONSTANT_BUFFER_OFFSET = 0x238c (:4374-4375)
//   LOAD_CONSTANT_BUFFER(i) = 0x2390 + i*4 (:4377-4378).
//
// Dependency-free: no IOKit headers, no heap allocation, no direct MMIO.

#ifndef NV_AMPERE_PIPELINE610_HPP
#define NV_AMPERE_PIPELINE610_HPP

#include "NVAmpere3dState610.hpp"
#include "NVAmpereTexSampler610.hpp"

// Verified clc797.h shader pipeline & inline CB method offsets.
#define NV_C797_SET_SHADER_LOCAL_MEMORY_WINDOW       0x077cu
#define NV_C797_SET_SHADER_LOCAL_MEMORY_A            0x0790u
#define NV_C797_INVALIDATE_SHADER_CACHES_NO_WFI      0x0da4u
#define NV_C797_SET_PIPELINE_SHADER(j)               (0x2000u + (j) * 64u)
#define NV_C797_SET_PIPELINE_REGISTER_COUNT(j)       (0x200cu + (j) * 64u)
#define NV_C797_SET_PIPELINE_BINDING(j)              (0x2010u + (j) * 64u)
#define NV_C797_SET_PIPELINE_PROGRAM_ADDRESS_A(j)    (0x2014u + (j) * 64u)
#define NV_C797_SET_PIPELINE_PROGRAM_PREFETCH(j)     (0x201cu + (j) * 64u)
#define NV_C797_LOAD_CB_OFFSET                       0x238cu
#define NV_C797_LOAD_CB_DATA(i)                      (0x2390u + (i) * 4u)

// Shader stage indices (j == NVC797_SET_PIPELINE_SHADER_TYPE_*).
#define NV_C797_STAGE_VERTEX_A                       0u
#define NV_C797_STAGE_VERTEX_B                       1u
#define NV_C797_STAGE_TESS_INIT                      2u
#define NV_C797_STAGE_TESS_EVAL                      3u
#define NV_C797_STAGE_GEOMETRY                       4u
#define NV_C797_STAGE_PIXEL                          5u
#define NV_C797_STAGE_COUNT                          6u

// INVALIDATE_SHADER_CACHES_NO_WFI bits.
#define NV_C797_INV_SHADER_INST_BIT                  (1u << 0)
#define NV_C797_INV_SHADER_DATA_BIT                  (1u << 4)
#define NV_C797_INV_SHADER_CONST_BIT                 (1u << 12)
#define NV_C797_INV_SHADER_ALL                       (NV_C797_INV_SHADER_INST_BIT | NV_C797_INV_SHADER_DATA_BIT | NV_C797_INV_SHADER_CONST_BIT)

#define NV_C797_MAX_INLINE_CB_DWORDS                 16u

struct NVAmpereShaderStageConfig610 {
    NVU32 stage;             // NV_C797_STAGE_VERTEX_B (1) .. NV_C797_STAGE_PIXEL (5)
    bool enable;
    NVGspWprU64 sphGpuVa;    // 40-bit VA, 64-byte aligned (required when enable == true)
    NVU32 registerCount;     // 1..255 (required when enable == true)
    NVU32 bindGroup;         // 0..4 (0=VS, 4=PS)
    NVU32 prefetchBlocks;    // 0..127 (0 = hardware default)
};

struct NVAmpereLocalMemConfig610 {
    NVU32 windowBase32;        // 32-bit local memory aperture base (e.g. 0x01000000)
    NVGspWprU64 bufferGpuVa;   // 40-bit VA, 256-byte aligned
    NVGspWprU64 sizeBytes;     // multiple of 256 B, < 256 GiB (38-bit)
    NVU32 defaultPerWarpBytes; // <= 0x3ffffffu
};

struct NVAmpereInlineCbUpload610 {
    NVGspWprU64 cbGpuVa;       // 40-bit VA, 256-byte aligned
    NVU32 cbSizeBytes;         // multiple of 256 B, <= 65536
    NVU32 byteOffset;          // multiple of 4 B, < cbSizeBytes
    NVU32 dwordCount;          // 1..16
    NVU32 dwords[NV_C797_MAX_INLINE_CB_DWORDS];
};

struct NVAmpere3dAttrDesc610 {
    NVU32 attrIdx;
    NVU32 streamIdx;
    NVU32 byteOffset;
    NVU32 compWidthCode;
    NVU32 numTypeCode;
};

struct NVAmpereTexturedRenderPass610 {
    NVAmpere3dColorTarget rt0;
    bool hasDepthTarget;
    NVAmpere3dDepthTarget zt;

    bool depthTestEnable;
    bool depthWriteEnable;
    NVU32 depthFunc;

    bool blendEnable;
    NVU32 blendSrcCoeff;
    NVU32 blendDstCoeff;
    bool cullEnable;
    NVU32 frontFace;
    NVU32 cullFace;

    bool hasLocalMemory;
    NVAmpereLocalMemConfig610 localMem;

    NVAmpereShaderStageConfig610 vs;
    NVAmpereShaderStageConfig610 ps;

    NVGspWprU64 ticPoolGpuVa;
    NVU32 ticMaxIndex;
    NVGspWprU64 tscPoolGpuVa;
    NVU32 tscMaxIndex;

    bool hasInlineVsUniforms;
    NVAmpereInlineCbUpload610 vsUniforms;
    NVGspWprU64 vsCbGpuVa;
    NVU32 vsCbBytes;
    NVGspWprU64 psCbGpuVa;
    NVU32 psCbBytes;

    NVGspWprU64 vbGpuVa;
    NVGspWprU64 vbBytes;
    NVU32 vbStrideBytes;
    NVU32 attrCount;
    NVAmpere3dAttrDesc610 attrs[4];

    NVGspWprU64 ibGpuVa;
    NVGspWprU64 ibBytes;
    NVU32 indexSizeCode;
    NVU32 primitiveOp;
    NVU32 firstIndex;
    NVU32 indexCount;
};

static inline NVGspRm610Status nvAmpere3dEmitShaderStage(
    NVAmpere3dStream610 *s, const NVAmpereShaderStageConfig610 *cfg)
{
    if (!s || !cfg || cfg->stage >= NV_C797_STAGE_COUNT || cfg->bindGroup > 4u ||
        cfg->prefetchBlocks > 127u)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!cfg->enable) {
        if (!nvAmpere3dStreamReserve(s, 2u)) return NV_GSP_RM610_ERR_SIZE;
        s->push[s->count++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL,
                                         NV_C797_SET_PIPELINE_SHADER(cfg->stage), 1u);
        s->push[s->count++] = ((cfg->stage & 0xfu) << 4); // ENABLE_FALSE
        return NV_GSP_RM610_OK;
    }
    if (!cfg->registerCount || cfg->registerCount > 255u ||
        !nvAmpereComputeVa40Valid(cfg->sphGpuVa, 64ull, 64u))
        return NV_GSP_RM610_ERR_ARGUMENT;

    // SHADER(2) + REG_COUNT+BINDING+ADDR_A+ADDR_B+PREFETCH(6) = 8 dwords
    if (!nvAmpere3dStreamReserve(s, 8u)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL,
                              NV_C797_SET_PIPELINE_SHADER(cfg->stage), 1u);
    s->push[p++] = 1u | ((cfg->stage & 0xfu) << 4);
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL,
                              NV_C797_SET_PIPELINE_REGISTER_COUNT(cfg->stage), 5u);
    s->push[p++] = cfg->registerCount & 0x1ffu;
    s->push[p++] = cfg->bindGroup & 0x7u;
    s->push[p++] = static_cast<NVU32>((cfg->sphGpuVa >> 32) & 0xffu);
    s->push[p++] = static_cast<NVU32>(cfg->sphGpuVa & 0xffffffffull);
    s->push[p++] = cfg->prefetchBlocks & 0x7fu;
    s->count = p;
    return NV_GSP_RM610_OK;
}

static inline NVGspRm610Status nvAmpere3dEmitShaderLocalMemory(
    NVAmpere3dStream610 *s, const NVAmpereLocalMemConfig610 *cfg)
{
    if (!s || !cfg || !cfg->sizeBytes || (cfg->sizeBytes & 255ull) != 0ull ||
        cfg->sizeBytes >= (1ull << 38) || cfg->defaultPerWarpBytes > 0x3ffffffu ||
        !nvAmpereComputeVa40Valid(cfg->bufferGpuVa, cfg->sizeBytes, 256u))
        return NV_GSP_RM610_ERR_ARGUMENT;
    // WINDOW(2) + LOCAL_MEMORY_A..E(6) = 8 dwords
    if (!nvAmpere3dStreamReserve(s, 8u)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_SHADER_LOCAL_MEMORY_WINDOW, 1u);
    s->push[p++] = cfg->windowBase32;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_SHADER_LOCAL_MEMORY_A, 5u);
    s->push[p++] = static_cast<NVU32>((cfg->bufferGpuVa >> 32) & 0xffu);
    s->push[p++] = static_cast<NVU32>(cfg->bufferGpuVa & 0xffffffffull);
    s->push[p++] = static_cast<NVU32>((cfg->sizeBytes >> 32) & 0x3fu);
    s->push[p++] = static_cast<NVU32>(cfg->sizeBytes & 0xffffffffull);
    s->push[p++] = cfg->defaultPerWarpBytes & 0x3ffffffu;
    s->count = p;
    return NV_GSP_RM610_OK;
}

static inline NVGspRm610Status nvAmpere3dEmitInlineCbUpload(
    NVAmpere3dStream610 *s, const NVAmpereInlineCbUpload610 *up)
{
    if (!s || !up || !up->dwordCount || up->dwordCount > NV_C797_MAX_INLINE_CB_DWORDS ||
        !up->cbSizeBytes || (up->cbSizeBytes & 255u) != 0u || up->cbSizeBytes > 65536u ||
        (up->byteOffset & 3u) != 0u ||
        up->byteOffset + up->dwordCount * 4u > up->cbSizeBytes ||
        !nvAmpereComputeVa40Valid(up->cbGpuVa, up->cbSizeBytes, 256u))
        return NV_GSP_RM610_ERR_ARGUMENT;

    // SELECTOR_A/B/C + LOAD_CB_OFFSET (5) + LOAD_CB_DATA[0..n-1] (1 + n) = 6 + n dwords
    if (!nvAmpere3dStreamReserve(s, 6u + up->dwordCount)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_CB_SELECTOR_A, 4u);
    s->push[p++] = up->cbSizeBytes & 0x1ffffu;
    s->push[p++] = static_cast<NVU32>((up->cbGpuVa >> 32) & 0xffu);
    s->push[p++] = static_cast<NVU32>(up->cbGpuVa & 0xffffffffull);
    s->push[p++] = up->byteOffset & 0xffffu;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_LOAD_CB_DATA(0u), up->dwordCount);
    for (NVU32 i = 0u; i < up->dwordCount; ++i) s->push[p++] = up->dwords[i];
    s->count = p;
    return NV_GSP_RM610_OK;
}

static inline NVGspRm610Status nvAmpere3dEmitInvalidateShaderCaches(
    NVAmpere3dStream610 *s, NVU32 cacheMask, bool waitForIdleFirst)
{
    if (!s || !cacheMask || (cacheMask & ~NV_C797_INV_SHADER_ALL) != 0u)
        return NV_GSP_RM610_ERR_ARGUMENT;
    const NVU32 need = waitForIdleFirst ? 4u : 2u;
    if (!nvAmpere3dStreamReserve(s, need)) return NV_GSP_RM610_ERR_SIZE;
    if (waitForIdleFirst) {
        s->push[s->count++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_WAIT_FOR_IDLE, 1u);
        s->push[s->count++] = 0u;
    }
    s->push[s->count++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_INVALIDATE_SHADER_CACHES_NO_WFI, 1u);
    s->push[s->count++] = cacheMask;
    return NV_GSP_RM610_OK;
}

// Compose a full shader-driven textured 3D render pass into an open NVAmpere3dStream610
// (ready for nvAmpere3dSubmitStreamAndWait610 to append WAIT_FOR_IDLE + hardware fence).
static inline NVGspRm610Status nvAmpere3dComposeTexturedRenderPass610(
    const NVAmpereTexturedRenderPass610 *pass, NVAmpere3dStream610 *outStream)
{
    if (!pass || !outStream || !pass->vs.enable || !pass->ps.enable ||
        pass->vs.stage != NV_C797_STAGE_VERTEX_B || pass->ps.stage != NV_C797_STAGE_PIXEL ||
        !pass->attrCount || pass->attrCount > 4u)
        return NV_GSP_RM610_ERR_ARGUMENT;

    nvAmpere3dStreamReset(outStream);
    NVGspRm610Status st = nvAmpere3dStreamBeginColorTarget(outStream, &pass->rt0);
    if (st != NV_GSP_RM610_OK) return st;

    if (pass->hasDepthTarget) {
        st = nvAmpere3dEmitDepthTarget(outStream, &pass->zt);
        if (st != NV_GSP_RM610_OK) return st;
    }
    st = nvAmpere3dEmitDepthState(outStream, pass->depthTestEnable, pass->depthWriteEnable, pass->depthFunc);
    if (st != NV_GSP_RM610_OK) return st;
    st = nvAmpere3dEmitBlendAndCull(outStream, pass->blendEnable, pass->blendSrcCoeff, pass->blendDstCoeff,
                                    pass->cullEnable, pass->frontFace, pass->cullFace);
    if (st != NV_GSP_RM610_OK) return st;

    if (pass->hasLocalMemory) {
        st = nvAmpere3dEmitShaderLocalMemory(outStream, &pass->localMem);
        if (st != NV_GSP_RM610_OK) return st;
    }

    // Disable unused intermediate shader stages (VERTEX_A, TESS_INIT, TESS_EVAL, GEOMETRY).
    const NVU32 disabledStages[4] = {
        NV_C797_STAGE_VERTEX_A, NV_C797_STAGE_TESS_INIT,
        NV_C797_STAGE_TESS_EVAL, NV_C797_STAGE_GEOMETRY
    };
    for (NVU32 i = 0u; i < 4u; ++i) {
        NVAmpereShaderStageConfig610 off = {};
        off.stage = disabledStages[i];
        off.enable = false;
        st = nvAmpere3dEmitShaderStage(outStream, &off);
        if (st != NV_GSP_RM610_OK) return st;
    }
    st = nvAmpere3dEmitShaderStage(outStream, &pass->vs);
    if (st != NV_GSP_RM610_OK) return st;
    st = nvAmpere3dEmitShaderStage(outStream, &pass->ps);
    if (st != NV_GSP_RM610_OK) return st;

    // Bind TIC/TSC texture & sampler pools and invalidate texture/sampler/shader caches.
    st = nvAmpere3dEmitTexturePools(outStream, pass->ticPoolGpuVa, pass->ticMaxIndex,
                                    pass->tscPoolGpuVa, pass->tscMaxIndex);
    if (st != NV_GSP_RM610_OK) return st;

    if (pass->hasInlineVsUniforms) {
        st = nvAmpere3dEmitInlineCbUpload(outStream, &pass->vsUniforms);
        if (st != NV_GSP_RM610_OK) return st;
    }
    if (pass->vsCbBytes) {
        st = nvAmpere3dEmitConstantBuffer(outStream, NV_C797_BIND_GROUP_VERTEX, 0u,
                                          pass->vsCbGpuVa, pass->vsCbBytes);
        if (st != NV_GSP_RM610_OK) return st;
    }
    if (pass->psCbBytes) {
        st = nvAmpere3dEmitConstantBuffer(outStream, NV_C797_BIND_GROUP_PIXEL, 0u,
                                          pass->psCbGpuVa, pass->psCbBytes);
        if (st != NV_GSP_RM610_OK) return st;
    }

    st = nvAmpere3dEmitInvalidateShaderCaches(outStream, NV_C797_INV_SHADER_ALL, false);
    if (st != NV_GSP_RM610_OK) return st;

    st = nvAmpere3dEmitVertexStream(outStream, 0u, pass->vbStrideBytes, pass->vbGpuVa, pass->vbBytes);
    if (st != NV_GSP_RM610_OK) return st;
    for (NVU32 i = 0u; i < pass->attrCount; ++i) {
        st = nvAmpere3dEmitVertexAttribute(outStream, pass->attrs[i].attrIdx, pass->attrs[i].streamIdx,
                                           pass->attrs[i].byteOffset, pass->attrs[i].compWidthCode,
                                           pass->attrs[i].numTypeCode);
        if (st != NV_GSP_RM610_OK) return st;
    }
    return nvAmpere3dEmitIndexedDraw(outStream, pass->ibGpuVa, pass->ibBytes,
                                     pass->indexSizeCode, pass->primitiveOp,
                                     pass->firstIndex, pass->indexCount);
}

// Compose, finalize with WAIT_FOR_IDLE + 64-bit hardware fence, and submit a
// full shader-driven textured 3D render pass via the audited 610 executor!
static inline NVGspCeSubmit610Status nvAmpere3dSubmitTexturedRenderPass610(
    const NVAmpere3dChannelState610 *ch,
    NVGspCeSubmitState610 *submitState,
    const NVGspCeSubmitIo610 *io,
    const NVGspRunTiming *timing,
    const NVGspCeSubmitBudget610 *budget,
    NVGspWprU64 pushGpuVa, NVU32 pushOffsetBytes, NVGspWprU64 fenceGpuVa,
    const NVAmpereTexturedRenderPass610 *pass,
    NVAmpereComputeDispatchResult610 *out)
{
    if (!pass || !submitState || !out) {
        if (out) *out = {};
        return NV_CE_SUBMIT610_ERR_INPUT;
    }
    NVAmpere3dStream610 stream = {};
    if (nvAmpere3dComposeTexturedRenderPass610(pass, &stream) != NV_GSP_RM610_OK) {
        *out = {};
        out->status = NV_CE_SUBMIT610_ERR_INPUT;
        return NV_CE_SUBMIT610_ERR_INPUT;
    }
    return nvAmpere3dSubmitStreamAndWait610(
        ch, submitState, io, timing, budget, &stream,
        pushGpuVa, pushOffsetBytes, fenceGpuVa, out);
}

#endif // NV_AMPERE_PIPELINE610_HPP
