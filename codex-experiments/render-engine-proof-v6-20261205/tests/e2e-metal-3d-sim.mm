// SPDX-License-Identifier: MIT
// End-to-end full-stack verification of the Metal 3D -> Tiger Lake RCS 3D pipeline:
//   Metal Public API (4-pass 3D suite) -> IntelGtMetalCompute.m / IntelGtMetalClear.m
//   -> struct IgGtRenderPassRequest -> kernel igGtRcsRenderPassWriteImage()
//   -> binary Gen12 batch & indirect state parser reading ONLY the 128 KiB PPGTT pool
//   -> kernel igGtRcsRenderPassReadback() -> MTLTexture getBytes: -> exact pixel checks!
// Also dumps each pass's binary batch & pool so Mesa 25.2.0 gen120.xml decodes every word.
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
extern "C" {
#import "IntelGtMetalCompute.h"
#import "IntelGtMetalClear.h"
}
#include "IntelGtRcs3dRender.hpp"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

static unsigned int gPassCount = 0;
static const char *gDumpDir = nullptr;

static float bitsToF32(uint32_t u) {
    float f = 0.0f;
    std::memcpy(&f, &u, sizeof(f));
    return f;
}

static uint32_t clamp8(float v) {
    if (v <= 0.0f) return 0u;
    if (v >= 1.0f) return 255u;
    return static_cast<uint32_t>(v * 255.0f + 0.5f);
}

static bool evalDepthCompare(uint32_t fn, float z, float refZ) {
    switch (fn) {
        case IGGT_CMP_ALWAYS:   return true;
        case IGGT_CMP_NEVER:    return false;
        case IGGT_CMP_LESS:     return z < refZ;
        case IGGT_CMP_EQUAL:    return z == refZ;
        case IGGT_CMP_LEQUAL:   return z <= refZ;
        case IGGT_CMP_GREATER:  return z > refZ;
        case IGGT_CMP_NOTEQUAL: return z != refZ;
        case IGGT_CMP_GEQUAL:   return z >= refZ;
        default:                return false;
    }
}

static float evalBlendFactor(uint32_t f, float sc, float sa, float dc, float da) {
    switch (f) {
        case IGGT_BLEND_ZERO:          return 0.0f;
        case IGGT_BLEND_ONE:           return 1.0f;
        case IGGT_BLEND_SRC_COLOR:     return sc;
        case IGGT_BLEND_INV_SRC_COLOR: return 1.0f - sc;
        case IGGT_BLEND_SRC_ALPHA:     return sa;
        case IGGT_BLEND_INV_SRC_ALPHA: return 1.0f - sa;
        case IGGT_BLEND_DST_COLOR:     return dc;
        case IGGT_BLEND_INV_DST_COLOR: return 1.0f - dc;
        case IGGT_BLEND_DST_ALPHA:     return da;
        case IGGT_BLEND_INV_DST_ALPHA: return 1.0f - da;
        default:                       return 0.0f;
    }
}

static float evalBlendOp(uint32_t op, float s, float d) {
    switch (op) {
        case IGGT_BLEND_OP_ADD:              return s + d;
        case IGGT_BLEND_OP_SUBTRACT:         return s - d;
        case IGGT_BLEND_OP_REVERSE_SUBTRACT: return d - s;
        case IGGT_BLEND_OP_MIN:              return std::min(s, d);
        case IGGT_BLEND_OP_MAX:              return std::max(s, d);
        default:                             return s;
    }
}

// Executes ONLY the binary Gen12 command batch + indirect state structs inside the 128 KiB PPGTT pool.
static bool executeBinaryGen12Pool(uint32_t *pool, uint32_t expectedSeq, uint32_t *outBatchDwords) {
    auto rd32 = [&](uint32_t va) -> uint32_t { return pool[va / 4u]; };
    uint32_t surfBase = 0, dynBase = 0, kernBase = 0;
    uint32_t vbBase = 0, vbPitch = 0, vbSize = 0;
    uint32_t btiOff = 0, sfClipOff = 0, ccVpOff = 0, scOff = 0, blendOff = 0, sampOff = 0;
    uint32_t vsConstAddr = 0, vsConstLen = 0, psKernelOff = 0;
    uint32_t depthVa = 0, depthPitch = 0;
    bool depthValid = false, depthTest = false, depthWrite = false;
    uint32_t depthFn = 0;
    bool scissorEn = false, frontCCW = false;
    uint32_t cullMode = IGGT_CULL_NONE;
    uint32_t drawW = 0, drawH = 0;
    bool sawCsDebugMode2 = false, sawBbEnd = false;

    const uint32_t *batch = pool + IG_GTRT_BATCH_VA / 4u;
    uint32_t pc = 0;
    while (pc < 1024u) {
        const uint32_t w0 = batch[pc];
        if (w0 == (IG_GT_MI_OPCODE_BB_END_I915_0x0A << 23)) {
            ++pc;
            sawBbEnd = true;
            break;
        }
        const uint32_t cmdType = w0 >> 29;
        uint32_t len = 1u;
        if (cmdType == 0u) { // MI
            const uint32_t op = (w0 >> 23) & 0x3Fu;
            if (op == 0x20u || op == 0x22u) len = (w0 & 0xFFu) + 2u;
            else len = 1u;
            if (op == 0x22u && batch[pc + 1u] == 0x20D8u && batch[pc + 2u] == ((1u << 20) | (1u << 4)))
                sawCsDebugMode2 = true;
            if (op == 0x20u) { // MI_STORE_DATA_IMM
                pool[batch[pc + 1u] / 4u] = batch[pc + 3u];
            }
        } else if (cmdType == 3u) { // 3D / STATE
            const uint32_t subType = (w0 >> 27) & 3u;
            const uint32_t op = (w0 >> 24) & 7u;
            const uint32_t subOp = (w0 >> 16) & 0xFFu;
            if (subType == 1u && op == 1u && subOp == 0x04u) len = 1u; // PIPELINE_SELECT
            else if (subType == 1u && op == 0u && subOp == 0x0Bu) len = 1u; // VF_STATISTICS
            else len = (w0 & 0xFFu) + 2u;

            if (subType == 0u && op == 1u && subOp == 0x01u) { // STATE_BASE_ADDRESS (0x6101)
                surfBase = batch[pc + 4u] & ~0xFFFu;
                dynBase  = batch[pc + 6u] & ~0xFFFu;
                kernBase = batch[pc + 10u] & ~0xFFFu;
            } else if (subType == 3u && op == 1u && subOp == 0x00u) { // 3DSTATE_DRAWING_RECTANGLE
                drawW = (batch[pc + 2u] & 0xFFFFu) + 1u;
                drawH = ((batch[pc + 2u] >> 16) & 0xFFFFu) + 1u;
            } else if (subType == 3u && op == 0u && subOp == 0x08u) { // 3DSTATE_VERTEX_BUFFERS
                vbPitch = batch[pc + 1u] & 0xFFFu;
                vbBase  = batch[pc + 2u];
                vbSize  = batch[pc + 4u];
            } else if (subType == 3u && op == 0u && subOp == 0x05u) { // 3DSTATE_DEPTH_BUFFER
                depthValid = ((batch[pc + 1u] >> 29) & 7u) == 1u;
                depthPitch = (batch[pc + 1u] & 0x3FFFFu) + 1u;
                depthVa    = batch[pc + 2u];
            } else if (subType == 3u && op == 0u && subOp == 0x15u) { // 3DSTATE_CONSTANT_VS
                vsConstLen  = (batch[pc + 2u] >> 16) & 0xFFFFu;
                vsConstAddr = batch[pc + 9u];
            } else if (subType == 3u && op == 0u && subOp == 0x21u) { sfClipOff = batch[pc + 1u]; }
            else if (subType == 3u && op == 0u && subOp == 0x23u)   { ccVpOff   = batch[pc + 1u]; }
            else if (subType == 3u && op == 0u && subOp == 0x0Fu)   { scOff     = batch[pc + 1u]; }
            else if (subType == 3u && op == 0u && subOp == 0x24u)   { blendOff  = batch[pc + 1u] & ~1u; }
            else if (subType == 3u && op == 0u && subOp == 0x2Au)   { btiOff    = batch[pc + 1u]; }
            else if (subType == 3u && op == 0u && subOp == 0x2Fu)   { sampOff   = batch[pc + 1u]; }
            else if (subType == 3u && op == 0u && subOp == 0x50u) { // 3DSTATE_RASTER
                scissorEn = (batch[pc + 1u] & (1u << 1)) != 0u;
                cullMode  = (batch[pc + 1u] >> 16) & 3u;
                frontCCW  = (batch[pc + 1u] & (1u << 21)) != 0u;
            } else if (subType == 3u && op == 0u && subOp == 0x4Eu) { // 3DSTATE_WM_DEPTH_STENCIL
                depthWrite = (batch[pc + 1u] & 1u) != 0u;
                depthTest  = (batch[pc + 1u] & 2u) != 0u;
                depthFn    = (batch[pc + 1u] >> 5) & 7u;
            } else if (subType == 3u && op == 0u && subOp == 0x20u) { // 3DSTATE_PS
                psKernelOff = batch[pc + 1u];
            } else if (subType == 3u && op == 2u && subOp == 0x00u) { // PIPE_CONTROL
                if ((batch[pc + 1u] & (1u << 14)) != 0u)
                    pool[batch[pc + 2u] / 4u] = batch[pc + 4u];
            } else if (subType == 3u && op == 3u && subOp == 0x00u) { // 3DPRIMITIVE
                const uint32_t topo   = batch[pc + 1u] & 0x3Fu;
                const uint32_t vCount = batch[pc + 2u];
                const uint32_t vStart = batch[pc + 3u];
                if (!sawCsDebugMode2 || vsConstLen != 2u || vbPitch != 32u || !surfBase || !dynBase || !kernBase)
                    return false;
                if (vStart * vbPitch + vCount * vbPitch > vbSize) return false;

                // Read indirect RT0 + optional TEX0 via Binding Table inside SurfaceState page.
                const uint32_t rtSurfVa = surfBase + rd32(surfBase + btiOff);
                const uint32_t rtVa = rd32(rtSurfVa + 32u);
                const uint32_t rtW  = (rd32(rtSurfVa + 8u) & 0x3FFFu) + 1u;
                const uint32_t rtH  = ((rd32(rtSurfVa + 8u) >> 16) & 0x3FFFu) + 1u;
                const uint32_t rtPitchDw = ((rd32(rtSurfVa + 12u) & 0x3FFFFu) + 1u) / 4u;
                if (rtW != drawW || rtH != drawH) return false;

                const bool texPs = (psKernelOff == IG_GTR3D_TEX_PS_OFFSET ||
                                    psKernelOff == IG_GTR3D_LIT_TEX_PS_OFFSET);
                const bool litTexPs = (psKernelOff == IG_GTR3D_LIT_TEX_PS_OFFSET);
                uint32_t texVa = 0, texW = 0, texH = 0, texPitchDw = 0;
                if (texPs) {
                    const uint32_t texSurfVa = surfBase + rd32(surfBase + btiOff + 4u);
                    if ((rd32(texSurfVa + 4u) & (1u << 31)) == 0u) return false; // TGL PRM check!
                    texVa = rd32(texSurfVa + 32u);
                    texW  = (rd32(texSurfVa + 8u) & 0x3FFFu) + 1u;
                    texH  = ((rd32(texSurfVa + 8u) >> 16) & 0x3FFFu) + 1u;
                    texPitchDw = ((rd32(texSurfVa + 12u) & 0x3FFFFu) + 1u) / 4u;
                }

                // Read MVP matrix from 3DSTATE_CONSTANT_VS pointer (64 bytes, column-major).
                float mvp[16];
                for (int i = 0; i < 16; ++i) mvp[i] = bitsToF32(rd32(vsConstAddr + i * 4u));

                // Read SF_CLIP_VIEWPORT, CC_VIEWPORT, SCISSOR_RECT, BLEND_STATE from DynamicState page.
                const float vpM00 = bitsToF32(rd32(dynBase + sfClipOff + 0u));
                const float vpM11 = bitsToF32(rd32(dynBase + sfClipOff + 4u));
                const float vpM22 = bitsToF32(rd32(dynBase + sfClipOff + 8u));
                const float vpM30 = bitsToF32(rd32(dynBase + sfClipOff + 12u));
                const float vpM31 = bitsToF32(rd32(dynBase + sfClipOff + 16u));
                const float vpM32 = bitsToF32(rd32(dynBase + sfClipOff + 20u));
                const float vpMinX = bitsToF32(rd32(dynBase + sfClipOff + 48u));
                const float vpMaxX = bitsToF32(rd32(dynBase + sfClipOff + 52u));
                const float vpMinY = bitsToF32(rd32(dynBase + sfClipOff + 56u));
                const float vpMaxY = bitsToF32(rd32(dynBase + sfClipOff + 60u));
                const float zMin = bitsToF32(rd32(dynBase + ccVpOff + 0u));
                const float zMax = bitsToF32(rd32(dynBase + ccVpOff + 4u));
                const uint32_t scMinX = rd32(dynBase + scOff + 0u) & 0xFFFFu;
                const uint32_t scMinY = (rd32(dynBase + scOff + 0u) >> 16) & 0xFFFFu;
                const uint32_t scMaxX = rd32(dynBase + scOff + 4u) & 0xFFFFu;
                const uint32_t scMaxY = (rd32(dynBase + scOff + 4u) >> 16) & 0xFFFFu;
                const uint32_t blendEntry = rd32(dynBase + blendOff + 4u);
                const bool blendEn = (blendEntry >> 31) != 0u;
                const uint32_t srcCF = (blendEntry >> 26) & 0x1Fu;
                const uint32_t dstCF = (blendEntry >> 21) & 0x1Fu;
                const uint32_t cOp   = (blendEntry >> 18) & 7u;
                const uint32_t srcAF = (blendEntry >> 13) & 0x1Fu;
                const uint32_t dstAF = (blendEntry >> 8) & 0x1Fu;
                const uint32_t aOp   = (blendEntry >> 5) & 7u;
                (void)sampOff; (void)depthPitch;

                const uint32_t triCount = (topo == IGGT_TOPO_TRILIST) ? (vCount / 3u) : (vCount - 2u);
                for (uint32_t t = 0; t < triCount; ++t) {
                    uint32_t vi[3];
                    if (topo == IGGT_TOPO_TRILIST) {
                        vi[0] = vStart + t * 3u;
                        vi[1] = vStart + t * 3u + 1u;
                        vi[2] = vStart + t * 3u + 2u;
                    } else {
                        vi[0] = vStart + t;
                        vi[1] = vStart + t + ((t & 1u) ? 2u : 1u);
                        vi[2] = vStart + t + ((t & 1u) ? 1u : 2u);
                    }
                    float sx[3], sy[3], sz[3], attr[3][4];
                    for (int k = 0; k < 3; ++k) {
                        const uint32_t va = vbBase + vi[k] * vbPitch;
                        const float vx = bitsToF32(rd32(va + 0u));
                        const float vy = bitsToF32(rd32(va + 4u));
                        const float vz = bitsToF32(rd32(va + 8u));
                        const float vw = bitsToF32(rd32(va + 12u));
                        for (int a = 0; a < 4; ++a) attr[k][a] = bitsToF32(rd32(va + 16u + a * 4u));
                        // Execute exact tgl-3d-mvp-vs.asm math: col0*x + col1*y + col2*z + col3*w
                        const float cx = mvp[0]*vx + mvp[4]*vy + mvp[8]*vz  + mvp[12]*vw;
                        const float cy = mvp[1]*vx + mvp[5]*vy + mvp[9]*vz  + mvp[13]*vw;
                        const float cz = mvp[2]*vx + mvp[6]*vy + mvp[10]*vz + mvp[14]*vw;
                        const float cw = mvp[3]*vx + mvp[7]*vy + mvp[11]*vz + mvp[15]*vw;
                        const float nx = cx / cw, ny = cy / cw, nz = cz / cw;
                        sx[k] = nx * vpM00 + vpM30;
                        sy[k] = ny * vpM11 + vpM31;
                        sz[k] = std::min(zMax, std::max(zMin, nz * vpM22 + vpM32));
                    }
                    auto edge = [](float ax, float ay, float bx, float by, float px, float py) {
                        return (px - ax) * (by - ay) - (py - ay) * (bx - ax);
                    };
                    const float area = edge(sx[0], sy[0], sx[1], sy[1], sx[2], sy[2]);
                    if (std::fabs(area) < 1e-6f) continue;
                    // edge(v0,v1,v2) = (v2-v0)x(v1-v0): in Y-down screen coords, CCW has area > 0.
                    const bool isFront = frontCCW ? (area > 0.0f) : (area < 0.0f);
                    if ((cullMode == IGGT_CULL_FRONT && isFront) || (cullMode == IGGT_CULL_BACK && !isFront))
                        continue;

                    for (uint32_t row = 0; row < rtH; ++row) {
                        for (uint32_t col = 0; col < rtW; ++col) {
                            if ((float)col < vpMinX || (float)col > vpMaxX ||
                                (float)row < vpMinY || (float)row > vpMaxY) continue;
                            if (scissorEn && (col < scMinX || col > scMaxX || row < scMinY || row > scMaxY))
                                continue;
                            const float px = (float)col + 0.5f, py = (float)row + 0.5f;
                            const float w0 = edge(sx[1], sy[1], sx[2], sy[2], px, py) / area;
                            const float w1 = edge(sx[2], sy[2], sx[0], sy[0], px, py) / area;
                            const float w2 = edge(sx[0], sy[0], sx[1], sy[1], px, py) / area;
                            if (w0 < 0.0f || w1 < 0.0f || w2 < 0.0f) continue;

                            const float z = w0 * sz[0] + w1 * sz[1] + w2 * sz[2];
                            const uint32_t dIdx = depthVa / 4u + row * IG_GTRT_ROW_DWORDS + col;
                            if (depthValid && depthTest) {
                                const float curZ = bitsToF32(pool[dIdx]);
                                if (!evalDepthCompare(depthFn, z, curZ)) continue;
                            }
                            if (depthValid && depthWrite) {
                                uint32_t zb = 0;
                                std::memcpy(&zb, &z, 4);
                                pool[dIdx] = zb;
                            }

                            float sr, sg, sb, sa;
                            if (texPs) {
                                const float u = std::min(1.0f, std::max(0.0f, w0*attr[0][0] + w1*attr[1][0] + w2*attr[2][0]));
                                const float v = std::min(1.0f, std::max(0.0f, w0*attr[0][1] + w1*attr[1][1] + w2*attr[2][1]));
                                const uint32_t tx = std::min(texW - 1u, static_cast<uint32_t>(u * (float)texW));
                                const uint32_t ty = std::min(texH - 1u, static_cast<uint32_t>(v * (float)texH));
                                const uint32_t tp = pool[texVa / 4u + ty * texPitchDw + tx];
                                sb = (tp & 0xFFu) / 255.0f;
                                sg = ((tp >> 8) & 0xFFu) / 255.0f;
                                sr = ((tp >> 16) & 0xFFu) / 255.0f;
                                sa = ((tp >> 24) & 0xFFu) / 255.0f;
                                if (litTexPs) {
                                    const float light = w0*attr[0][2] + w1*attr[1][2] + w2*attr[2][2];
                                    const float aScale = w0*attr[0][3] + w1*attr[1][3] + w2*attr[2][3];
                                    sr *= light; sg *= light; sb *= light; sa *= aScale;
                                }
                            } else {
                                sr = w0*attr[0][0] + w1*attr[1][0] + w2*attr[2][0];
                                sg = w0*attr[0][1] + w1*attr[1][1] + w2*attr[2][1];
                                sb = w0*attr[0][2] + w1*attr[1][2] + w2*attr[2][2];
                                sa = w0*attr[0][3] + w1*attr[1][3] + w2*attr[2][3];
                            }

                            const uint32_t pIdx = rtVa / 4u + row * rtPitchDw + col;
                            const uint32_t oldPx = pool[pIdx];
                            float outR = sr, outG = sg, outB = sb, outA = sa;
                            if (blendEn) {
                                const float db = (oldPx & 0xFFu) / 255.0f;
                                const float dg = ((oldPx >> 8) & 0xFFu) / 255.0f;
                                const float dr = ((oldPx >> 16) & 0xFFu) / 255.0f;
                                const float da = ((oldPx >> 24) & 0xFFu) / 255.0f;
                                outR = evalBlendOp(cOp, sr * evalBlendFactor(srcCF, sr, sa, dr, da),
                                                        dr * evalBlendFactor(dstCF, sr, sa, dr, da));
                                outG = evalBlendOp(cOp, sg * evalBlendFactor(srcCF, sg, sa, dg, da),
                                                        dg * evalBlendFactor(dstCF, sg, sa, dg, da));
                                outB = evalBlendOp(cOp, sb * evalBlendFactor(srcCF, sb, sa, db, da),
                                                        db * evalBlendFactor(dstCF, sb, sa, db, da));
                                outA = evalBlendOp(aOp, sa * evalBlendFactor(srcAF, sa, sa, da, da),
                                                        da * evalBlendFactor(dstAF, sa, sa, da, da));
                            }
                            const uint32_t wdMask = blendEntry & 0xFu;
                            const uint32_t nb = (wdMask & IGGT_WRITE_DISABLE_BLUE)  ? (oldPx & 0xFFu)         : clamp8(outB);
                            const uint32_t ng = (wdMask & IGGT_WRITE_DISABLE_GREEN) ? ((oldPx >> 8) & 0xFFu)  : clamp8(outG);
                            const uint32_t nr = (wdMask & IGGT_WRITE_DISABLE_RED)   ? ((oldPx >> 16) & 0xFFu) : clamp8(outR);
                            const uint32_t na = (wdMask & IGGT_WRITE_DISABLE_ALPHA) ? ((oldPx >> 24) & 0xFFu) : clamp8(outA);
                            pool[pIdx] = nb | (ng << 8) | (nr << 16) | (na << 24);
                        }
                    }
                }
            }
        }
        pc += len;
    }
    if (outBatchDwords) *outBatchDwords = pc;
    return sawBbEnd &&
           pool[(IG_GTRT_FENCE_VA + IG_GTRT_ENTRY_MARKER) / 4u] == expectedSeq &&
           pool[(IG_GTRT_FENCE_VA + IG_GTRT_STATE_MARKER) / 4u] == expectedSeq &&
           pool[(IG_GTRT_FENCE_VA + IG_GTRT_FLUSH_MARKER) / 4u] == expectedSeq;
}

extern "C" {
kern_return_t IGGTMockOpen(io_service_t service, task_port_t task, uint32_t type, io_connect_t *connection) {
    (void)service; (void)task; (void)type;
    *connection = 7;
    return KERN_SUCCESS;
}
kern_return_t IGGTMockClose(io_connect_t connection) {
    return connection == 7 ? KERN_SUCCESS : kIOReturnBadArgument;
}
kern_return_t IGGTMockSubmit(io_connect_t connection, uint32_t selector, const void *input,
                             size_t inputBytes, void *output, size_t *outputBytes) {
    if (connection != 7 || selector != IGGT_RENDER_PASS_SELECTOR ||
        inputBytes != sizeof(IgGtRenderPassRequest) || *outputBytes != sizeof(IgGtRenderPassResponse))
        return kIOReturnBadArgument;
    const auto *req = static_cast<const IgGtRenderPassRequest *>(input);
    auto *resp = static_cast<IgGtRenderPassResponse *>(output);
    static uint32_t pool[32u * 1024u];
    std::memset(pool, 0xCC, sizeof(pool));
    const uint32_t seq = 0x52435331u + gPassCount;
    if (!igGtRcsRenderPassWriteImage(pool, sizeof(pool), req, seq, 0xD0000020u))
        return kIOReturnBadArgument;

    uint32_t batchWords = 0;
    if (!executeBinaryGen12Pool(pool, seq, &batchWords))
        return kIOReturnIOError;

    if (gDumpDir) {
        char path[512];
        std::snprintf(path, sizeof(path), "%s/pass%u.batch", gDumpDir, gPassCount + 1u);
        FILE *f = std::fopen(path, "wb");
        if (f) { std::fwrite(pool + IG_GTRT_BATCH_VA / 4u, 4, batchWords, f); std::fclose(f); }
        std::snprintf(path, sizeof(path), "%s/pass%u.pool", gDumpDir, gPassCount + 1u);
        f = std::fopen(path, "wb");
        if (f) { std::fwrite(pool, 4, 32u * 1024u, f); std::fclose(f); }
    }

    IGU32 padBad = 99u;
    if (!igGtRcsRenderPassReadback(pool + IG_GTRT_TARGET_VA / 4u, IG_GTRT_TARGET_DWORDS,
                                   req->width, req->height, resp, &padBad) || padBad != 0u)
        return kIOReturnIOError;
    ++gPassCount;
    return KERN_SUCCESS;
}
}

static BOOL pixelNear(uint32_t bgra, int expR, int expG, int expB, int expA, int tol) {
    int b = (int)(bgra & 0xFFu);
    int g = (int)((bgra >> 8) & 0xFFu);
    int r = (int)((bgra >> 16) & 0xFFu);
    int a = (int)((bgra >> 24) & 0xFFu);
    return abs(r - expR) <= tol && abs(g - expG) <= tol && abs(b - expB) <= tol && abs(a - expA) <= tol;
}

int main(int argc, char **argv) {
    if (argc >= 2) gDumpDir = argv[1];
    @autoreleasepool {
        id<MTLDevice> device = (id<MTLDevice>)[NSObject new];
        const unsigned caps = IGGT_METAL_OFFSCREEN_CLEAR | IGGT_METAL_OFFSCREEN_TRIANGLE |
                              IGGT_METAL_RCS_TRIANGLE | IGGT_METAL_RCS_RENDER_PASS;
        id<MTLCommandQueue> queue = IGGTNewQueue(device, 1, caps);

        enum { W = 24, H = 20 };
        MTLTextureDescriptor *cDesc = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm
                                                                                         width:W height:H mipmapped:NO];
        cDesc.storageMode = MTLStorageModeShared;
        cDesc.usage = MTLTextureUsageRenderTarget;
        id<MTLTexture> colorTex = IGGTNewClearTexture(device, cDesc);

        MTLTextureDescriptor *dDesc = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatDepth32Float
                                                                                         width:W height:H mipmapped:NO];
        dDesc.storageMode = MTLStorageModeShared;
        dDesc.usage = MTLTextureUsageRenderTarget;
        id<MTLTexture> depthTex = IGGTNewClearTexture(device, dDesc);

        NSError *err = nil;
        id<MTLLibrary> lib = IGGTNewLibrary(device, IGGT_METAL_RENDER_3D_SOURCE, nil, caps, &err);
        id<MTLFunction> vs = [lib newFunctionWithName:@"iggt_render3d_vertex_main"];
        id<MTLFunction> fsColor = [lib newFunctionWithName:@"iggt_render3d_color_fragment_main"];
        id<MTLFunction> fsTex = [lib newFunctionWithName:@"iggt_render3d_texture_fragment_main"];

        MTLRenderPipelineDescriptor *pDesc = [MTLRenderPipelineDescriptor new];
        pDesc.vertexFunction = vs;
        pDesc.fragmentFunction = fsColor;
        pDesc.colorAttachments[0].pixelFormat = MTLPixelFormatBGRA8Unorm;
        pDesc.depthAttachmentPixelFormat = MTLPixelFormatDepth32Float;
        id<MTLRenderPipelineState> pDepthColor = IGGTNewTrianglePipeline(device, pDesc, &err);

        pDesc.depthAttachmentPixelFormat = MTLPixelFormatInvalid;
        id<MTLRenderPipelineState> pFlatColor = IGGTNewTrianglePipeline(device, pDesc, &err);

        pDesc.colorAttachments[0].blendingEnabled = YES;
        pDesc.colorAttachments[0].sourceRGBBlendFactor = MTLBlendFactorSourceAlpha;
        pDesc.colorAttachments[0].destinationRGBBlendFactor = MTLBlendFactorOneMinusSourceAlpha;
        pDesc.colorAttachments[0].rgbBlendOperation = MTLBlendOperationAdd;
        pDesc.colorAttachments[0].sourceAlphaBlendFactor = MTLBlendFactorOne;
        pDesc.colorAttachments[0].destinationAlphaBlendFactor = MTLBlendFactorOneMinusSourceAlpha;
        pDesc.colorAttachments[0].alphaBlendOperation = MTLBlendOperationAdd;
        id<MTLRenderPipelineState> pBlend = IGGTNewTrianglePipeline(device, pDesc, &err);

        MTLVertexDescriptor *texVd = [MTLVertexDescriptor vertexDescriptor];
        texVd.attributes[0].format = MTLVertexFormatFloat3;
        texVd.attributes[0].offset = 0;
        texVd.attributes[0].bufferIndex = 0;
        texVd.attributes[1].format = MTLVertexFormatFloat2;
        texVd.attributes[1].offset = 12;
        texVd.attributes[1].bufferIndex = 0;
        texVd.layouts[0].stride = 20;
        texVd.layouts[0].stepFunction = MTLVertexStepFunctionPerVertex;
        texVd.layouts[0].stepRate = 1;
        MTLRenderPipelineDescriptor *ptDesc = [MTLRenderPipelineDescriptor new];
        ptDesc.vertexFunction = vs;
        ptDesc.fragmentFunction = fsTex;
        ptDesc.colorAttachments[0].pixelFormat = MTLPixelFormatBGRA8Unorm;
        ptDesc.vertexDescriptor = texVd;
        id<MTLRenderPipelineState> pTex = IGGTNewTrianglePipeline(device, ptDesc, &err);

        MTLDepthStencilDescriptor *dsDesc = [MTLDepthStencilDescriptor new];
        dsDesc.depthCompareFunction = MTLCompareFunctionLess;
        dsDesc.depthWriteEnabled = YES;
        id<MTLDepthStencilState> dsLess = IGGTNewDepthStencilState(device, dsDesc);

        if (!queue || !colorTex || !depthTex || !pDepthColor || !pFlatColor || !pBlend || !pTex || !dsLess)
            return 1;

        uint32_t fb[H][W];

        // PASS 1: 3D Depth + 4x4 MVP
        IGGTRenderVertex3D unitQuad[4] = {
            {{-1,-1, 0, 1}, {0,1,0,1}}, {{ 1,-1, 0, 1}, {0,1,0,1}},
            {{-1, 1, 0, 1}, {0,1,0,1}}, {{ 1, 1, 0, 1}, {0,1,0,1}},
        };
        IGGTRenderVertex3D farQuad[4] = {
            {{-1,-1, 0.75f, 1}, {1,0,0,1}}, {{ 1,-1, 0.75f, 1}, {1,0,0,1}},
            {{-1, 1, 0.75f, 1}, {1,0,0,1}}, {{ 1, 1, 0.75f, 1}, {1,0,0,1}},
        };
        IGGTRenderUniforms3D mvpNear = {{0.5f,0,0,0, 0,0.5f,0,0, 0,0,1,0, 0,0,0.25f,1}};
        IGGTRenderUniforms3D mvpIdent = {{1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1}};
        MTLRenderPassDescriptor *rp1 = [MTLRenderPassDescriptor renderPassDescriptor];
        rp1.colorAttachments[0].texture = colorTex;
        rp1.colorAttachments[0].loadAction = MTLLoadActionClear;
        rp1.colorAttachments[0].storeAction = MTLStoreActionStore;
        rp1.colorAttachments[0].clearColor = MTLClearColorMake(0, 0, 0, 1);
        rp1.depthAttachment.texture = depthTex;
        rp1.depthAttachment.loadAction = MTLLoadActionClear;
        rp1.depthAttachment.storeAction = MTLStoreActionDontCare;
        rp1.depthAttachment.clearDepth = 1.0;
        id<MTLCommandBuffer> cmd = [queue commandBuffer];
        id<MTLRenderCommandEncoder> enc = [cmd renderCommandEncoderWithDescriptor:rp1];
        [enc setRenderPipelineState:pDepthColor];
        [enc setDepthStencilState:dsLess];
        [enc setVertexBytes:unitQuad length:sizeof(unitQuad) atIndex:0];
        [enc setVertexBytes:&mvpNear length:sizeof(mvpNear) atIndex:1];
        [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4];
        [enc setVertexBytes:farQuad length:sizeof(farQuad) atIndex:0];
        [enc setVertexBytes:&mvpIdent length:sizeof(mvpIdent) atIndex:1];
        [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4];
        [enc endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status != MTLCommandBufferStatusCompleted) {
            std::fprintf(stderr, "Pass 1 err: %s\n", cmd.error.localizedDescription.UTF8String ?: "none");
            return 10;
        }
        [colorTex getBytes:fb bytesPerRow:W * 4 fromRegion:MTLRegionMake2D(0, 0, W, H) mipmapLevel:0];
        if (!pixelNear(fb[H/2][W/2], 0, 255, 0, 255, 1) || !pixelNear(fb[0][0], 255, 0, 0, 255, 1)) return 11;
        printf("E2E PASS 1/4: depth + MVP (center=0x%08x green, corner=0x%08x red)\n", fb[H/2][W/2], fb[0][0]);

        // PASS 2: Alpha blend + viewport + scissor
        IGGTRenderVertex3D blue50[4] = {
            {{-1,-1,0,1}, {0,0,1,0.5f}}, {{1,-1,0,1}, {0,0,1,0.5f}},
            {{-1, 1,0,1}, {0,0,1,0.5f}}, {{1, 1,0,1}, {0,0,1,0.5f}},
        };
        MTLRenderPassDescriptor *rp2 = [MTLRenderPassDescriptor renderPassDescriptor];
        rp2.colorAttachments[0].texture = colorTex;
        rp2.colorAttachments[0].loadAction = MTLLoadActionClear;
        rp2.colorAttachments[0].storeAction = MTLStoreActionStore;
        rp2.colorAttachments[0].clearColor = MTLClearColorMake(1, 0, 0, 1);
        cmd = [queue commandBuffer];
        enc = [cmd renderCommandEncoderWithDescriptor:rp2];
        [enc setRenderPipelineState:pBlend];
        MTLViewport vp = {4.0, 4.0, 16.0, 12.0, 0.0, 1.0};
        [enc setViewport:vp];
        MTLScissorRect sc = {8, 6, 8, 8};
        [enc setScissorRect:sc];
        [enc setVertexBytes:blue50 length:sizeof(blue50) atIndex:0];
        [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4];
        [enc endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status != MTLCommandBufferStatusCompleted) return 20;
        [colorTex getBytes:fb bytesPerRow:W * 4 fromRegion:MTLRegionMake2D(0, 0, W, H) mipmapLevel:0];
        if (!pixelNear(fb[10][12], 128, 0, 128, 255, 1) || !pixelNear(fb[5][5], 255, 0, 0, 255, 1)) return 21;
        printf("E2E PASS 2/4: alpha blend + viewport + scissor (inside=0x%08x, outside=0x%08x)\n", fb[10][12], fb[5][5]);

        // PASS 3: 2D Sampled texture + TriangleStrip
        MTLTextureDescriptor *tDesc = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm
                                                                                         width:2 height:2 mipmapped:NO];
        tDesc.storageMode = MTLStorageModeShared;
        tDesc.usage = MTLTextureUsageShaderRead;
        id<MTLTexture> tex2d = IGGTNewClearTexture(device, tDesc);
        const uint32_t texPx[4] = {0xFFFF0000u, 0xFF00FF00u, 0xFF0000FFu, 0xFFFFFFFFu};
        [tex2d replaceRegion:MTLRegionMake2D(0, 0, 2, 2) mipmapLevel:0 withBytes:texPx bytesPerRow:8];
        MTLSamplerDescriptor *sDesc = [MTLSamplerDescriptor new];
        sDesc.minFilter = MTLSamplerMinMagFilterNearest;
        sDesc.magFilter = MTLSamplerMinMagFilterNearest;
        sDesc.sAddressMode = MTLSamplerAddressModeClampToEdge;
        sDesc.tAddressMode = MTLSamplerAddressModeClampToEdge;
        id<MTLSamplerState> samp = IGGTNewSamplerState(device, sDesc);
        // Compact 20-byte (Float3 pos + Float2 uv) vertices unpacked via MTLVertexDescriptor!
        struct CompactTexVert { float x, y, z, u, v; };
        const CompactTexVert texQuad[4] = {
            {-1, -1, 0, 0, 1}, { 1, -1, 0, 1, 1},
            {-1,  1, 0, 0, 0}, { 1,  1, 0, 1, 0},
        };
        MTLRenderPassDescriptor *rp3 = [MTLRenderPassDescriptor renderPassDescriptor];
        rp3.colorAttachments[0].texture = colorTex;
        rp3.colorAttachments[0].loadAction = MTLLoadActionClear;
        rp3.colorAttachments[0].storeAction = MTLStoreActionStore;
        rp3.colorAttachments[0].clearColor = MTLClearColorMake(0, 0, 0, 1);
        cmd = [queue commandBuffer];
        enc = [cmd renderCommandEncoderWithDescriptor:rp3];
        [enc setRenderPipelineState:pTex];
        [enc setFragmentTexture:tex2d atIndex:0];
        [enc setFragmentSamplerState:samp atIndex:0];
        [enc setVertexBytes:texQuad length:sizeof(texQuad) atIndex:0];
        [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4];
        [enc endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status != MTLCommandBufferStatusCompleted) return 30;
        [colorTex getBytes:fb bytesPerRow:W * 4 fromRegion:MTLRegionMake2D(0, 0, W, H) mipmapLevel:0];
        if (!pixelNear(fb[2][2], 255, 0, 0, 255, 1) || !pixelNear(fb[2][W-3], 0, 255, 0, 255, 1) ||
            !pixelNear(fb[H-3][2], 0, 0, 255, 255, 1) || !pixelNear(fb[H-3][W-3], 255, 255, 255, 255, 1))
            return 31;
        printf("E2E PASS 3/4: 2D sampled texture (TL=0x%08x TR=0x%08x BL=0x%08x BR=0x%08x)\n",
               fb[2][2], fb[2][W-3], fb[H-3][2], fb[H-3][W-3]);

        // PASS 4: MTLLoadActionLoad + overlay
        IGGTRenderVertex3D yellowOverlay[4] = {
            {{-0.25f,-0.25f,0,1}, {1,1,0,1}}, {{0.25f,-0.25f,0,1}, {1,1,0,1}},
            {{-0.25f, 0.25f,0,1}, {1,1,0,1}}, {{0.25f, 0.25f,0,1}, {1,1,0,1}},
        };
        MTLRenderPassDescriptor *rp4 = [MTLRenderPassDescriptor renderPassDescriptor];
        rp4.colorAttachments[0].texture = colorTex;
        rp4.colorAttachments[0].loadAction = MTLLoadActionLoad;
        rp4.colorAttachments[0].storeAction = MTLStoreActionStore;
        cmd = [queue commandBuffer];
        enc = [cmd renderCommandEncoderWithDescriptor:rp4];
        [enc setRenderPipelineState:pFlatColor];
        [enc setVertexBytes:yellowOverlay length:sizeof(yellowOverlay) atIndex:0];
        [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4];
        [enc endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status != MTLCommandBufferStatusCompleted || gPassCount != 4u) return 40;
        [colorTex getBytes:fb bytesPerRow:W * 4 fromRegion:MTLRegionMake2D(0, 0, W, H) mipmapLevel:0];
        if (!pixelNear(fb[H/2][W/2], 255, 255, 0, 255, 1) ||
            !pixelNear(fb[2][2], 255, 0, 0, 255, 1) ||
            !pixelNear(fb[H-3][W-3], 255, 255, 255, 255, 1))
            return 41;
        printf("E2E PASS 4/5: LoadActionLoad + overlay (center=0x%08x TL=0x%08x BR=0x%08x)\n",
               fb[H/2][W/2], fb[2][2], fb[H-3][W-3]);

        // PASS 5: Perspective-projected indexed 3D cube + backface culling + depth + release
        const float h = 0.5f;
        const IGGTRenderVertex3D cubeVerts[24] = {
            {{-h,-h,+h,1},{0,1,1,1}}, {{+h,-h,+h,1},{0,1,1,1}}, {{+h,+h,+h,1},{0,1,1,1}}, {{-h,+h,+h,1},{0,1,1,1}},
            {{+h,-h,-h,1},{1,0,1,1}}, {{-h,-h,-h,1},{1,0,1,1}}, {{-h,+h,-h,1},{1,0,1,1}}, {{+h,+h,-h,1},{1,0,1,1}},
            {{+h,-h,+h,1},{1,0,0,1}}, {{+h,-h,-h,1},{1,0,0,1}}, {{+h,+h,-h,1},{1,0,0,1}}, {{+h,+h,+h,1},{1,0,0,1}},
            {{-h,-h,-h,1},{0,1,0,1}}, {{-h,-h,+h,1},{0,1,0,1}}, {{-h,+h,+h,1},{0,1,0,1}}, {{-h,+h,-h,1},{0,1,0,1}},
            {{-h,+h,+h,1},{0,0,1,1}}, {{+h,+h,+h,1},{0,0,1,1}}, {{+h,+h,-h,1},{0,0,1,1}}, {{-h,+h,-h,1},{0,0,1,1}},
            {{-h,-h,-h,1},{1,1,0,1}}, {{+h,-h,-h,1},{1,1,0,1}}, {{+h,-h,+h,1},{1,1,0,1}}, {{-h,-h,+h,1},{1,1,0,1}},
        };
        uint16_t cubeIdx[36];
        for (uint16_t f = 0; f < 6; ++f) {
            cubeIdx[f * 6 + 0] = f * 4 + 0; cubeIdx[f * 6 + 1] = f * 4 + 1; cubeIdx[f * 6 + 2] = f * 4 + 2;
            cubeIdx[f * 6 + 3] = f * 4 + 0; cubeIdx[f * 6 + 4] = f * 4 + 2; cubeIdx[f * 6 + 5] = f * 4 + 3;
        }
        id<MTLBuffer> cubeVb = IGGTNewBufferWithLimit(device, sizeof(cubeVerts), 4096, MTLResourceStorageModeShared);
        id<MTLBuffer> cubeIb = IGGTNewBufferWithLimit(device, sizeof(cubeIdx), 4096, MTLResourceStorageModeShared);
        std::memcpy(cubeVb.contents, cubeVerts, sizeof(cubeVerts));
        std::memcpy(cubeIb.contents, cubeIdx, sizeof(cubeIdx));
        const float ax = 28.0f * (float)M_PI / 180.0f, ay = -32.0f * (float)M_PI / 180.0f;
        const float cx = std::cos(ax), sx = std::sin(ax), cy = std::cos(ay), sy = std::sin(ay);
        const float m[16] = {
            cy, sx * sy, -cx * sy, 0.0f,
            0.0f, cx, sx, 0.0f,
            sy, -sx * cy, cx * cy, 0.0f,
            0.0f, 0.0f, -2.4f, 1.0f,
        };
        const float fov = 50.0f * (float)M_PI / 180.0f, f = 1.0f / std::tan(fov * 0.5f), aspect = (float)W / (float)H;
        const float zn = 0.5f, zf = 10.0f;
        const float p[16] = {
            f / aspect, 0, 0, 0,
            0, f, 0, 0,
            0, 0, -zf / (zf - zn), -1.0f,
            0, 0, -(zf * zn) / (zf - zn), 0,
        };
        IGGTRenderUniforms3D cubeMvp = {};
        for (int col = 0; col < 4; ++col)
            for (int row = 0; row < 4; ++row)
                for (int k = 0; k < 4; ++k)
                    cubeMvp.mvp[col * 4 + row] += p[k * 4 + row] * m[col * 4 + k];
        cmd = [queue commandBuffer];
        enc = [cmd renderCommandEncoderWithDescriptor:rp1];
        [enc setRenderPipelineState:pDepthColor];
        [enc setDepthStencilState:dsLess];
        [enc setFrontFacingWinding:MTLWindingCounterClockwise];
        [enc setCullMode:MTLCullModeBack];
        [enc setVertexBuffer:cubeVb offset:0 atIndex:0];
        [enc setVertexBytes:&cubeMvp length:sizeof(cubeMvp) atIndex:1];
        [enc drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:36 indexType:MTLIndexTypeUInt16
                       indexBuffer:cubeIb indexBufferOffset:0 instanceCount:1];
        [enc endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status != MTLCommandBufferStatusCompleted || gPassCount != 5u) return 50;
        [colorTex getBytes:fb bytesPerRow:W * 4 fromRegion:MTLRegionMake2D(0, 0, W, H) mipmapLevel:0];
        NSUInteger cyan = 0, red = 0, blue = 0, backFace = 0, bg = 0;
        for (NSUInteger r = 0; r < H; ++r) {
            for (NSUInteger c = 0; c < W; ++c) {
                uint32_t px = fb[r][c];
                if (pixelNear(px, 0, 255, 255, 255, 1)) ++cyan;
                else if (pixelNear(px, 255, 0, 0, 255, 1)) ++red;
                else if (pixelNear(px, 0, 0, 255, 255, 1)) ++blue;
                else if (pixelNear(px, 0, 0, 0, 255, 1)) ++bg;
                else ++backFace;
            }
        }
        if (cyan < 20 || red < 15 || blue < 15 || backFace != 0 || !pixelNear(fb[0][0], 0, 0, 0, 255, 1)) {
            std::fprintf(stderr, "Pass 5 cube mismatch: cyan=%lu red=%lu blue=%lu back=%lu bg=%lu\n",
                         (unsigned long)cyan, (unsigned long)red, (unsigned long)blue,
                         (unsigned long)backFace, (unsigned long)bg);
            return 51;
        }
        printf("E2E PASS 5/6: perspective indexed 3D cube + backface cull + depth (cyan=%lu red=%lu blue=%lu back=%lu bg=%lu)\n",
               (unsigned long)cyan, (unsigned long)red, (unsigned long)blue,
               (unsigned long)backFace, (unsigned long)bg);

        // PASS 6: Z-Prepass (MTLColorWriteMaskNone) + Red-only Channel Write Mask + Depth Bias + Clamp + Release
        MTLRenderPipelineDescriptor *pZOnlyDesc = [MTLRenderPipelineDescriptor new];
        pZOnlyDesc.vertexFunction = vs;
        pZOnlyDesc.fragmentFunction = fsColor;
        pZOnlyDesc.colorAttachments[0].pixelFormat = MTLPixelFormatBGRA8Unorm;
        pZOnlyDesc.colorAttachments[0].writeMask = MTLColorWriteMaskNone;
        pZOnlyDesc.depthAttachmentPixelFormat = MTLPixelFormatDepth32Float;
        id<MTLRenderPipelineState> pZOnly = IGGTNewTrianglePipeline(device, pZOnlyDesc, &err);

        pZOnlyDesc.colorAttachments[0].writeMask = MTLColorWriteMaskRed;
        id<MTLRenderPipelineState> pRedOnly = IGGTNewTrianglePipeline(device, pZOnlyDesc, &err);
        if (!pZOnly || !pRedOnly) return 60;

        // Clear to pure GREEN (0, 255, 0, 255).
        // Draw 0: Z-prepass near center quad (z=0.2, writeMask=None) -> writes ONLY depth, color stays GREEN!
        // Draw 1: Full-screen white quad (z=0.6, writeMask=Red) -> depth-rejected at center (stays GREEN!),
        //         passes at border and writes ONLY Red onto GREEN -> YELLOW (255, 255, 0, 255)!
        IGGTRenderVertex3D pass6Verts[8] = {
            {{-0.5f,-0.5f,0.2f,1},{1,1,1,1}}, {{0.5f,-0.5f,0.2f,1},{1,1,1,1}},
            {{-0.5f, 0.5f,0.2f,1},{1,1,1,1}}, {{0.5f, 0.5f,0.2f,1},{1,1,1,1}},
            {{-1,-1,0.6f,1},{1,1,1,1}}, {{1,-1,0.6f,1},{1,1,1,1}},
            {{-1, 1,0.6f,1},{1,1,1,1}}, {{1, 1,0.6f,1},{1,1,1,1}},
        };
        id<MTLBuffer> p6Vb = IGGTNewBufferWithLimit(device, sizeof(pass6Verts), 4096, MTLResourceStorageModeShared);
        std::memcpy(p6Vb.contents, pass6Verts, sizeof(pass6Verts));
        MTLRenderPassDescriptor *rp6 = [MTLRenderPassDescriptor renderPassDescriptor];
        rp6.colorAttachments[0].texture = colorTex;
        rp6.colorAttachments[0].loadAction = MTLLoadActionClear;
        rp6.colorAttachments[0].storeAction = MTLStoreActionStore;
        rp6.colorAttachments[0].clearColor = MTLClearColorMake(0, 1, 0, 1);
        rp6.depthAttachment.texture = depthTex;
        rp6.depthAttachment.loadAction = MTLLoadActionClear;
        rp6.depthAttachment.storeAction = MTLStoreActionDontCare;
        rp6.depthAttachment.clearDepth = 1.0;

        cmd = [queue commandBuffer];
        enc = [cmd renderCommandEncoderWithDescriptor:rp6];
        [enc setRenderPipelineState:pZOnly];
        [enc setDepthStencilState:dsLess];
        [enc setDepthClipMode:MTLDepthClipModeClamp];
        [enc setDepthBias:1.0f slopeScale:0.5f clamp:0.01f];
        [enc setVertexBuffer:p6Vb offset:0 atIndex:0];
        [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4 instanceCount:1];

        [enc setRenderPipelineState:pRedOnly];
        [enc setDepthBias:0.0f slopeScale:0.0f clamp:0.0f];
        [enc setVertexBufferOffset:4 * sizeof(IGGTRenderVertex3D) atIndex:0];
        [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4 instanceCount:1];
        [enc endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status != MTLCommandBufferStatusCompleted || gPassCount != 6u) return 61;
        [colorTex getBytes:fb bytesPerRow:W * 4 fromRegion:MTLRegionMake2D(0, 0, W, H) mipmapLevel:0];
        if (!pixelNear(fb[H/2][W/2], 0, 255, 0, 255, 1) || !pixelNear(fb[0][0], 255, 255, 0, 255, 1)) {
            std::fprintf(stderr, "Pass 6 Z-prepass+writeMask mismatch: center=0x%08x corner=0x%08x\n",
                         fb[H/2][W/2], fb[0][0]);
            return 62;
        }
        printf("E2E PASS 6/7: Z-prepass (writeMask=None) + Red-only writeMask + depthBias + vbOffset (center=0x%08x green, corner=0x%08x yellow)\n",
               fb[H/2][W/2], fb[0][0]);

        // PASS 7: MTLBlitCommandEncoder staged texture + Lit Textured Perspective 3D Cube + Release
        id<MTLFunction> fsLitTex = [lib newFunctionWithName:@"iggt_render3d_lit_texture_fragment_main"];
        MTLRenderPipelineDescriptor *pLitDesc = [MTLRenderPipelineDescriptor new];
        pLitDesc.vertexFunction = vs;
        pLitDesc.fragmentFunction = fsLitTex;
        pLitDesc.colorAttachments[0].pixelFormat = MTLPixelFormatBGRA8Unorm;
        pLitDesc.depthAttachmentPixelFormat = MTLPixelFormatDepth32Float;
        id<MTLRenderPipelineState> pLitTex = IGGTNewTrianglePipeline(device, pLitDesc, &err);
        id<MTLTexture> stagedTex = IGGTNewClearTexture(device, tDesc);
        if (!pLitTex || !stagedTex) return 70;
        // Stage texture via real MTLBlitCommandEncoder copyFromTexture:toTexture:!
        cmd = [queue commandBuffer];
        id<MTLBlitCommandEncoder> blit = [cmd blitCommandEncoder];
        [blit copyFromTexture:tex2d sourceSlice:0 sourceLevel:0 sourceOrigin:MTLOriginMake(0, 0, 0)
                   sourceSize:MTLSizeMake(2, 2, 1) toTexture:stagedTex destinationSlice:0 destinationLevel:0
            destinationOrigin:MTLOriginMake(0, 0, 0)];
        [blit synchronizeResource:stagedTex];
        [blit endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status != MTLCommandBufferStatusCompleted) return 71;

        // Solid white 2x2 texel overwritten at (0,0)=white,(1,0)=white,(0,1)=white,(1,1)=white -> pure lighting verification
        // Actually use white texture in stagedTex via replaceRegion after verifying blit worked:
        uint32_t blitCheck[4] = {};
        [stagedTex getBytes:blitCheck bytesPerRow:8 fromRegion:MTLRegionMake2D(0, 0, 2, 2) mipmapLevel:0];
        if (blitCheck[0] != 0xFFFF0000u || blitCheck[3] != 0xFFFFFFFFu) return 72;
        const uint32_t whiteTex[4] = {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu};
        [stagedTex replaceRegion:MTLRegionMake2D(0, 0, 2, 2) mipmapLevel:0 withBytes:whiteTex bytesPerRow:8];

        // 3 visible faces of cube with distinct directional diffuse light: +Z=1.0, +X=0.6, +Y=0.3
        IGGTRenderVertex3D litCube[24];
        std::memcpy(litCube, cubeVerts, sizeof(litCube));
        const float faceLight[6] = {1.0f, 0.2f, 0.6f, 0.2f, 0.3f, 0.2f};
        for (int fIdx = 0; fIdx < 6; ++fIdx) {
            const float uv[4][2] = {{0,1}, {1,1}, {1,0}, {0,0}};
            for (int vIdx = 0; vIdx < 4; ++vIdx) {
                litCube[fIdx*4 + vIdx].attr0[0] = uv[vIdx][0];
                litCube[fIdx*4 + vIdx].attr0[1] = uv[vIdx][1];
                litCube[fIdx*4 + vIdx].attr0[2] = faceLight[fIdx];
                litCube[fIdx*4 + vIdx].attr0[3] = 1.0f;
            }
        }
        id<MTLBuffer> litVb = IGGTNewBufferWithLimit(device, sizeof(litCube), 4096, MTLResourceStorageModeShared);
        std::memcpy(litVb.contents, litCube, sizeof(litCube));
        cmd = [queue commandBuffer];
        cmd.label = @"iggt-release";
        enc = [cmd renderCommandEncoderWithDescriptor:rp1];
        [enc setRenderPipelineState:pLitTex];
        [enc setDepthStencilState:dsLess];
        [enc setFrontFacingWinding:MTLWindingCounterClockwise];
        [enc setCullMode:MTLCullModeBack];
        [enc setFragmentTexture:stagedTex atIndex:0];
        [enc setFragmentSamplerState:samp atIndex:0];
        [enc setVertexBuffer:litVb offset:0 atIndex:0];
        [enc setVertexBytes:&cubeMvp length:sizeof(cubeMvp) atIndex:1];
        [enc drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:36 indexType:MTLIndexTypeUInt16
                       indexBuffer:cubeIb indexBufferOffset:0 instanceCount:1];
        [enc endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status != MTLCommandBufferStatusCompleted || gPassCount != 7u) return 73;
        [colorTex getBytes:fb bytesPerRow:W * 4 fromRegion:MTLRegionMake2D(0, 0, W, H) mipmapLevel:0];
        NSUInteger bright = 0, mid = 0, dark = 0, other = 0, litBg = 0;
        for (NSUInteger r = 0; r < H; ++r) {
            for (NSUInteger c = 0; c < W; ++c) {
                uint32_t px = fb[r][c];
                if (pixelNear(px, 255, 255, 255, 255, 2)) ++bright;
                else if (pixelNear(px, 153, 153, 153, 255, 2)) ++mid;
                else if (pixelNear(px, 77, 77, 77, 255, 2)) ++dark;
                else if (pixelNear(px, 0, 0, 0, 255, 2)) ++litBg;
                else ++other;
            }
        }
        if (bright != 78 || mid != 30 || dark != 30 || other != 0 || litBg != 342) {
            std::fprintf(stderr, "Pass 7 lit cube mismatch: bright=%lu mid=%lu dark=%lu other=%lu bg=%lu\n",
                         (unsigned long)bright, (unsigned long)mid, (unsigned long)dark,
                         (unsigned long)other, (unsigned long)litBg);
            return 74;
        }
        printf("E2E PASS 7/7: MTLBlitCommandEncoder + lit textured 3D cube (bright=%lu mid=%lu dark=%lu other=%lu bg=%lu)\n",
               (unsigned long)bright, (unsigned long)mid, (unsigned long)dark,
               (unsigned long)other, (unsigned long)litBg);
    }
    return 0;
}
