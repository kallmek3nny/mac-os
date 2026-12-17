// SPDX-License-Identifier: MIT
// End-to-end 256x256 1 MiB private-PPGTT binary Gen12 3D + TileY depth +
// BCS0 XY_SRC_COPY_BLT scanout-present verification for IntelGtRcs3dHighRes.hpp.
#include "IntelGtRcs3dHighRes.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>

static int gChecks = 0;
static int gFailures = 0;

static void check(bool ok, const char *label)
{
    ++gChecks;
    if (!ok) {
        ++gFailures;
        std::fprintf(stderr, "FAIL: %s\n", label);
    }
}

static IGU32 f32(float v) { IGU32 b = 0u; std::memcpy(&b, &v, 4u); return b; }
static float u32f(IGU32 b) { float v = 0.0f; std::memcpy(&v, &b, 4u); return v; }
static IGU32 c8(float v) { return v <= 0.0f ? 0u : (v >= 1.0f ? 255u : static_cast<IGU32>(v * 255.0f + 0.5f)); }

// Execute binary 256x256 batch + TileY D32_FLOAT depth buffer out of the 1 MiB PPGTT pool.
static bool runHighResPool(std::vector<IGU32> &pool, IGU32 expectedSeq)
{
    auto rd32 = [&](IGU32 va) -> IGU32 { return pool[va / 4u]; };
    IGU32 surfBase = 0, dynBase = 0, vbBase = 0, vbPitch = 0, btiOff = 0;
    IGU32 sfOff = 0, ccOff = 0, scOff = 0, blOff = 0, vsConstAddr = 0, psOff = 0;
    IGU32 depthVa = 0, depthPitch = 0, depthFn = 0;
    bool depthValid = false, depthTest = false, depthWrite = false, scEn = false, sawEnd = false;

    const IGU32 *batch = pool.data() + IG_GTHR_BATCH_VA / 4u;
    IGU32 pc = 0u;
    while (pc < IG_GTHR_BATCH_MAX_DWORDS) {
        const IGU32 w0 = batch[pc];
        if (w0 == (IG_GT_MI_OPCODE_BB_END_I915_0x0A << 23)) { sawEnd = true; break; }
        const IGU32 type = w0 >> 29;
        IGU32 len = 1u;
        if (type == 0u) {
            const IGU32 op = (w0 >> 23) & 0x3Fu;
            len = (op == 0x20u || op == 0x22u) ? ((w0 & 0xFFu) + 2u) : 1u;
            if (op == 0x20u) pool[batch[pc + 1u] / 4u] = batch[pc + 3u];
        } else if (type == 3u) {
            const IGU32 st = (w0 >> 27) & 3u, op = (w0 >> 24) & 7u, sub = (w0 >> 16) & 0xFFu;
            len = ((st == 1u && op == 1u && sub == 0x04u) || (st == 1u && op == 0u && sub == 0x0Bu))
                ? 1u : ((w0 & 0xFFu) + 2u);
            if (st == 0u && op == 1u && sub == 0x01u) { surfBase = batch[pc + 4u] & ~0xFFFu; dynBase = batch[pc + 6u] & ~0xFFFu; }
            else if (st == 3u && op == 0u && sub == 0x08u) { vbPitch = batch[pc + 1u] & 0xFFFu; vbBase = batch[pc + 2u]; }
            else if (st == 3u && op == 0u && sub == 0x05u) { depthValid = ((batch[pc + 1u] >> 29) & 7u) == 1u; depthPitch = (batch[pc + 1u] & 0x3FFFFu) + 1u; depthVa = batch[pc + 2u]; }
            else if (st == 3u && op == 0u && sub == 0x15u) { vsConstAddr = batch[pc + 9u]; }
            else if (st == 3u && op == 0u && sub == 0x21u) { sfOff = batch[pc + 1u]; }
            else if (st == 3u && op == 0u && sub == 0x23u) { ccOff = batch[pc + 1u]; }
            else if (st == 3u && op == 0u && sub == 0x0Fu) { scOff = batch[pc + 1u]; }
            else if (st == 3u && op == 0u && sub == 0x24u) { blOff = batch[pc + 1u] & ~1u; }
            else if (st == 3u && op == 0u && sub == 0x2Au) { btiOff = batch[pc + 1u]; }
            else if (st == 3u && op == 0u && sub == 0x50u) { scEn = (batch[pc + 1u] & 2u) != 0u; }
            else if (st == 3u && op == 0u && sub == 0x4Eu) { depthWrite = (batch[pc + 1u] & 1u) != 0u; depthTest = (batch[pc + 1u] & 2u) != 0u; depthFn = (batch[pc + 1u] >> 5) & 7u; }
            else if (st == 3u && op == 0u && sub == 0x20u) { psOff = batch[pc + 1u]; }
            else if (st == 3u && op == 2u && sub == 0x00u && (batch[pc + 1u] & (1u << 14))) { pool[batch[pc + 2u] / 4u] = batch[pc + 4u]; }
            else if (st == 3u && op == 3u && sub == 0x00u) {
                const IGU32 topo = batch[pc + 1u] & 0x3Fu, vCount = batch[pc + 2u], vStart = batch[pc + 3u];
                const IGU32 rtSurf = surfBase + rd32(surfBase + btiOff);
                const IGU32 rtVa = rd32(rtSurf + 32u), rtW = (rd32(rtSurf + 8u) & 0x3FFFu) + 1u;
                const IGU32 rtH = ((rd32(rtSurf + 8u) >> 16) & 0x3FFFu) + 1u;
                const IGU32 rtPitchDw = ((rd32(rtSurf + 12u) & 0x3FFFFu) + 1u) / 4u;
                const float m00 = u32f(rd32(dynBase + sfOff + 0u)), m11 = u32f(rd32(dynBase + sfOff + 4u));
                const float m30 = u32f(rd32(dynBase + sfOff + 12u)), m31 = u32f(rd32(dynBase + sfOff + 16u));
                const IGU32 scMinX = rd32(dynBase + scOff) & 0xFFFFu, scMinY = rd32(dynBase + scOff) >> 16;
                const IGU32 scMaxX = rd32(dynBase + scOff + 4u) & 0xFFFFu, scMaxY = rd32(dynBase + scOff + 4u) >> 16;
                const IGU32 bEnt = rd32(dynBase + blOff + 4u);
                const bool blendEn = (bEnt >> 31) != 0u;
                float mvp[16];
                for (int k = 0; k < 16; ++k) mvp[k] = u32f(rd32(vsConstAddr + k * 4u));
                (void)ccOff; (void)psOff; (void)depthFn;
                const IGU32 tris = (topo == IGGT_TOPO_TRILIST) ? (vCount / 3u) : (vCount - 2u);
                for (IGU32 t = 0u; t < tris; ++t) {
                    IGU32 vi[3] = {
                        topo == IGGT_TOPO_TRILIST ? vStart + t * 3u : vStart + t,
                        topo == IGGT_TOPO_TRILIST ? vStart + t * 3u + 1u : vStart + t + ((t & 1u) ? 2u : 1u),
                        topo == IGGT_TOPO_TRILIST ? vStart + t * 3u + 2u : vStart + t + ((t & 1u) ? 1u : 2u)
                    };
                    float sx[3], sy[3], sz[3], col[3][4];
                    for (int k = 0; k < 3; ++k) {
                        const IGU32 va = vbBase + vi[k] * vbPitch;
                        const float vx = u32f(rd32(va)), vy = u32f(rd32(va + 4u)), vz = u32f(rd32(va + 8u)), vw = u32f(rd32(va + 12u));
                        for (int a = 0; a < 4; ++a) col[k][a] = u32f(rd32(va + 16u + a * 4u));
                        const float cx = mvp[0]*vx + mvp[4]*vy + mvp[8]*vz + mvp[12]*vw;
                        const float cy = mvp[1]*vx + mvp[5]*vy + mvp[9]*vz + mvp[13]*vw;
                        const float cz = mvp[2]*vx + mvp[6]*vy + mvp[10]*vz + mvp[14]*vw;
                        const float cw = mvp[3]*vx + mvp[7]*vy + mvp[11]*vz + mvp[15]*vw;
                        sx[k] = (cx / cw) * m00 + m30; sy[k] = (cy / cw) * m11 + m31; sz[k] = cz / cw;
                    }
                    auto edge = [](float ax, float ay, float bx, float by, float px, float py) {
                        return (px - ax) * (by - ay) - (py - ay) * (bx - ax);
                    };
                    const float area = edge(sx[0], sy[0], sx[1], sy[1], sx[2], sy[2]);
                    if (std::fabs(area) < 1e-6f) continue;
                    for (IGU32 r = 0u; r < rtH; ++r) {
                        for (IGU32 c = 0u; c < rtW; ++c) {
                            if (scEn && (c < scMinX || c > scMaxX || r < scMinY || r > scMaxY)) continue;
                            const float px = (float)c + 0.5f, py = (float)r + 0.5f;
                            const float w0 = edge(sx[1], sy[1], sx[2], sy[2], px, py) / area;
                            const float w1 = edge(sx[2], sy[2], sx[0], sy[0], px, py) / area;
                            const float w2 = edge(sx[0], sy[0], sx[1], sy[1], px, py) / area;
                            if (w0 < 0.0f || w1 < 0.0f || w2 < 0.0f) continue;
                            const float z = w0 * sz[0] + w1 * sz[1] + w2 * sz[2];
                            // Real Gen12 TileY swizzled depth read/write!
                            const IGU32 dOff = depthVa + igGtGen12TileYOffset32(c, r, depthPitch);
                            if (depthValid && depthTest && !(z < u32f(pool[dOff / 4u]))) continue;
                            if (depthValid && depthWrite) pool[dOff / 4u] = f32(z);
                            float sr = w0*col[0][0] + w1*col[1][0] + w2*col[2][0];
                            float sg = w0*col[0][1] + w1*col[1][1] + w2*col[2][1];
                            float sb = w0*col[0][2] + w1*col[1][2] + w2*col[2][2];
                            float sa = w0*col[0][3] + w1*col[1][3] + w2*col[2][3];
                            const IGU32 pIdx = rtVa / 4u + r * rtPitchDw + c;
                            if (blendEn) {
                                const IGU32 dp = pool[pIdx];
                                const float db = (dp & 0xFFu) / 255.0f, dg = ((dp >> 8) & 0xFFu) / 255.0f, dr = ((dp >> 16) & 0xFFu) / 255.0f;
                                sr = sr * sa + dr * (1.0f - sa); sg = sg * sa + dg * (1.0f - sa); sb = sb * sa + db * (1.0f - sa); sa = 1.0f;
                            }
                            pool[pIdx] = c8(sb) | (c8(sg) << 8) | (c8(sr) << 16) | (c8(sa) << 24);
                        }
                    }
                }
            }
        }
        pc += len;
    }
    return sawEnd && pool[(IG_GTRT_FENCE_VA + IG_GTRT_FLUSH_MARKER) / 4u] == expectedSeq;
}

int main()
{
    // 256x256 3-draw scene:
    // Draw 0: Near green center quad (z=0.25)
    // Draw 1: Far red full-screen quad (z=0.75) -> occluded by TileY depth buffer in center!
    // Draw 2: Translucent 50% blue HUD strip scissored to [16..64) x [16..64)
    IgGtRenderVertex3DBits verts[12] = {
        {f32(-0.5f), f32(-0.5f), f32(0.25f), f32(1.0f), f32(0), f32(1), f32(0), f32(1)},
        {f32( 0.5f), f32(-0.5f), f32(0.25f), f32(1.0f), f32(0), f32(1), f32(0), f32(1)},
        {f32(-0.5f), f32( 0.5f), f32(0.25f), f32(1.0f), f32(0), f32(1), f32(0), f32(1)},
        {f32( 0.5f), f32( 0.5f), f32(0.25f), f32(1.0f), f32(0), f32(1), f32(0), f32(1)},
        {f32(-1.0f), f32(-1.0f), f32(0.75f), f32(1.0f), f32(1), f32(0), f32(0), f32(1)},
        {f32( 1.0f), f32(-1.0f), f32(0.75f), f32(1.0f), f32(1), f32(0), f32(0), f32(1)},
        {f32(-1.0f), f32( 1.0f), f32(0.75f), f32(1.0f), f32(1), f32(0), f32(0), f32(1)},
        {f32( 1.0f), f32( 1.0f), f32(0.75f), f32(1.0f), f32(1), f32(0), f32(0), f32(1)},
        {f32(-1.0f), f32(-1.0f), f32(0.10f), f32(1.0f), f32(0), f32(0), f32(1), f32(0.5f)},
        {f32( 1.0f), f32(-1.0f), f32(0.10f), f32(1.0f), f32(0), f32(0), f32(1), f32(0.5f)},
        {f32(-1.0f), f32( 1.0f), f32(0.10f), f32(1.0f), f32(0), f32(0), f32(1), f32(0.5f)},
        {f32( 1.0f), f32( 1.0f), f32(0.10f), f32(1.0f), f32(0), f32(0), f32(1), f32(0.5f)},
    };
    IgGtRenderDrawCmd draws[3] = {};
    for (int d = 0; d < 3; ++d) {
        draws[d].topology = IGGT_TOPO_TRISTRIP;
        draws[d].vertexStart = static_cast<IGU32>(d * 4);
        draws[d].vertexCount = 4u;
        draws[d].cullMode = IGGT_CULL_NONE;
        draws[d].depthTestEnable = 1u;
        draws[d].depthWriteEnable = (d < 2) ? 1u : 0u;
        draws[d].depthCompareFunc = IGGT_CMP_LESS;
        draws[d].mvpBits[0] = draws[d].mvpBits[5] = draws[d].mvpBits[10] = draws[d].mvpBits[15] = f32(1.0f);
    }
    draws[2].blendEnable = 1u;
    draws[2].srcColorFactor = IGGT_BLEND_SRC_ALPHA;
    draws[2].dstColorFactor = IGGT_BLEND_INV_SRC_ALPHA;
    draws[2].srcAlphaFactor = IGGT_BLEND_ONE;
    draws[2].dstAlphaFactor = IGGT_BLEND_INV_SRC_ALPHA;
    draws[2].scissorEnable = 1u;
    draws[2].scissorMinX = 16u; draws[2].scissorMaxX = 63u;
    draws[2].scissorMinY = 16u; draws[2].scissorMaxY = 63u;

    IgGtHighResPassSpec spec = {};
    spec.width = 256u; spec.height = 256u;
    spec.loadAction = IGGT_LOAD_ACTION_CLEAR; spec.clearColor = 0xFF000000u;
    spec.clearDepthBits = f32(1.0f); spec.flags = IGGT_RENDER_FLAG_DEPTH_ENABLE;
    spec.vertexCount = 12u; spec.drawCount = 3u; spec.draws = draws; spec.vertices = verts;

    std::vector<IGU32> pool(IG_GTHR_POOL_BYTES / 4u, 0u);
    check(igGtRcsHighResWriteImage(pool.data(), IG_GTHR_POOL_BYTES, &spec, 0x52435377u, 0xD0000020u),
          "256x256 3-draw pool written");
    check(runHighResPool(pool, 0x52435377u), "256x256 binary Gen12 batch + TileY depth executed");

    // Verify rendered 256x256 color pixels + de-swizzled TileY depth!
    const IGU32 *fb = pool.data() + IG_GTHR_COLOR_VA / 4u;
    check(fb[128u * 256u + 128u] == 0xFF00FF00u, "256x256 center green preserved by TileY depth");
    check(fb[0u] == 0xFFFF0000u && fb[255u * 256u + 255u] == 0xFFFF0000u, "256x256 corners red");
    check(fb[40u * 256u + 24u] == 0xFF800080u, "256x256 scissored HUD blended purple");
    check(fb[10u * 256u + 10u] == 0xFFFF0000u, "256x256 outside scissor untouched red");

    std::vector<IGU32> linDepth(256u * 256u, 0u);
    check(igGtRcsHighResReadbackDepthTileY(pool.data() + IG_GTHR_DEPTH_VA / 4u, 256u * 256u,
                                           256u, 256u, linDepth.data(), 256u * 256u),
          "TileY depth readback ok");
    check(linDepth[128u * 256u + 128u] == f32(0.25f) && linDepth[0u] == f32(0.75f),
          "TileY de-swizzled depth exact (center=0.25f, corner=0.75f)");

    // Execute BCS0 XY_SRC_COPY_BLT present onto a simulated 1920x1080 eDP scanout!
    IGU32 blt[10] = {};
    check(igGtRcsHighResComposePresentBlt(blt, IG_GTHR_COLOR_VA, IG_GTHR_PITCH_BYTES,
                                          0x80000000ull, 1920u * 4u, 832u, 412u,
                                          256u, 256u, 1920u, 1080u),
          "XY_SRC_COPY_BLT present composed");
    std::vector<IGU32> scanout(1920u * 1080u, 0xFF112233u);
    const IGU32 x1 = blt[2] & 0xFFFFu, y1 = blt[2] >> 16;
    const IGU32 x2 = blt[3] & 0xFFFFu, y2 = blt[3] >> 16;
    for (IGU32 y = y1; y < y2; ++y)
        for (IGU32 x = x1; x < x2; ++x)
            scanout[y * 1920u + x] = fb[(y - y1) * 256u + (x - x1)];
    check(scanout[(412u + 128u) * 1920u + (832u + 128u)] == 0xFF00FF00u &&
          scanout[(412u + 40u) * 1920u + (832u + 24u)] == 0xFF800080u &&
          scanout[411u * 1920u + 832u] == 0xFF112233u,
          "1920x1080 scanout BLT present exact and bounded");

    std::printf("%d checks, %d failures\n", gChecks, gFailures);
    return gFailures == 0 ? 0 : 1;
}
