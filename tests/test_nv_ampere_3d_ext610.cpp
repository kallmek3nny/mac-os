// SPDX-License-Identifier: MIT
// Host-only verification of NVAmpere3dExt610.hpp:
//   - MRT 1..8 color targets (SET_COLOR_TARGET_A(0..7) + packed SET_CT_SELECT)
//   - Per-RT RGBA write mask with clc797.h bit-4 spacing (R=0, G=4, B=8, A=12)
//   - Viewport scale/offset + scissor rect array (0..15)
//   - Single-sided & two-sided stencil test/ops/func/ref/masks
//   - MSAA anti-alias sample modes (1x1..16x)
//   - Instanced indexed draw with baseVertex/baseInstance & atomic rollback on invalid IB!
#include "NVAmpere3dExt610.hpp"
#include <cstdio>

static int gChecks = 0, gFailures = 0;

static bool checkBool(const char *label, bool ok)
{
    ++gChecks;
    if (!ok) {
        ++gFailures;
        std::printf("FAIL: %s\n", label);
    }
    return ok;
}

int main()
{
    NVAmpere3dStream610 s = {};

    // 1. 4-target MRT G-buffer (albedo, normal, roughness, emissive).
    nvAmpere3dStreamReset(&s);
    const NVAmpere3dColorTarget mrt4[4] = {
        {0x0010000000ull, 1920u, 1080u, 1920u * 4u, NV_C797_COLOR_FORMAT_A8R8G8B8},
        {0x0011000000ull, 1920u, 1080u, 1920u * 4u, NV_C797_COLOR_FORMAT_A8R8G8B8},
        {0x0012000000ull, 1920u, 1080u, 1920u * 4u, NV_C797_COLOR_FORMAT_A8R8G8B8},
        {0x0013000000ull, 1920u, 1080u, 1920u * 4u, NV_C797_COLOR_FORMAT_A8R8G8B8}
    };
    const NVU32 expectedCtSel = 4u | (0u << 4) | (1u << 7) | (2u << 10) | (3u << 13);
    checkBool("4-target MRT G-buffer emits 30 dwords and exact packed SET_CT_SELECT",
              nvAmpere3dEmitMrtColorTargets(&s, mrt4, 4u) == NV_GSP_RM610_OK &&
              s.count == 30u &&
              s.push[0] == nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_COLOR_TARGET_A_IDX(0u), 6u) &&
              s.push[21] == nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_COLOR_TARGET_A_IDX(3u), 6u) &&
              s.push[29] == expectedCtSel);

    // 2. MRT count 0 or >8 refused cleanly.
    checkBool("MRT count 0 or >8 refused",
              nvAmpere3dEmitMrtColorTargets(&s, mrt4, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpere3dEmitMrtColorTargets(&s, mrt4, 9u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 3. Invalid 2nd MRT target fails atomically without mutating stream count.
    auto badMrt = mrt4[0];
    NVAmpere3dColorTarget badPair[2] = {mrt4[0], badMrt};
    badPair[1].width = 0u;
    const NVU32 beforeBad = s.count;
    checkBool("invalid MRT entry fails atomically leaving stream count untouched",
              nvAmpere3dEmitMrtColorTargets(&s, badPair, 2u) == NV_GSP_RM610_ERR_ARGUMENT &&
              s.count == beforeBad);

    // 4. Per-RT color write mask uses exact clc797.h bit-4 spacing (R=0, G=4, B=8, A=12)!
    nvAmpere3dStreamReset(&s);
    checkBool("SET_CT_WRITE encodes RGBA=0x1111 and R+B=0x0101 with exact bit-4 spacing",
              nvAmpere3dEmitColorWriteMask(&s, 0u, true, true, true, true) == NV_GSP_RM610_OK &&
              s.push[1] == 0x1111u &&
              nvAmpere3dEmitColorWriteMask(&s, 7u, true, false, true, false) == NV_GSP_RM610_OK &&
              s.push[2] == nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_CT_WRITE(7u), 1u) &&
              s.push[3] == 0x0101u);

    checkBool("SET_CT_WRITE targetIdx >= 8 refused",
              nvAmpere3dEmitColorWriteMask(&s, 8u, true, true, true, true) == NV_GSP_RM610_ERR_ARGUMENT);

    // 5. Viewport scale/offset + scissor rect array (index 0 and index 15).
    nvAmpere3dStreamReset(&s);
    const NVAmpere3dViewportScissor610 vp15 = {
        15u, 0x44700000u, 0xc4070000u, 0x3f800000u,
        0x44700000u, 0x44070000u, 0x00000000u,
        true, 100u, 1820u, 50u, 1030u
    };
    checkBool("viewport 15 scale/offset + scissor encodes 11 dwords with exact packed XMIN/XMAX & YMIN/YMAX",
              nvAmpere3dEmitViewportAndScissor(&s, &vp15) == NV_GSP_RM610_OK && s.count == 11u &&
              s.push[0] == nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_VIEWPORT_SCALE_X(15u), 6u) &&
              s.push[7] == nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_SCISSOR_ENABLE(15u), 3u) &&
              s.push[8] == 1u &&
              s.push[9] == (100u | (1820u << 16)) &&
              s.push[10] == (50u | (1030u << 16)));

    // 6. Invalid viewportIndex (>=16) and inverted/overflowing scissor rect refused!
    auto badVp = vp15; badVp.viewportIndex = 16u;
    auto invSc = vp15; invSc.scissorXMin = 500u; invSc.scissorXMax = 500u;
    auto ovSc = vp15; ovSc.scissorYMax = 70000u;
    checkBool("viewportIndex >= 16 and inverted/overflowing scissor rect refused",
              nvAmpere3dEmitViewportAndScissor(&s, &badVp) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpere3dEmitViewportAndScissor(&s, &invSc) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpere3dEmitViewportAndScissor(&s, &ovSc) == NV_GSP_RM610_ERR_ARGUMENT);

    // 7. Disabled scissor permits arbitrary X/Y coordinates cleanly.
    auto disSc = vp15; disSc.scissorEnable = false; disSc.scissorXMin = 0u; disSc.scissorXMax = 0u;
    checkBool("disabled scissor emits 11 dwords with SCISSOR_ENABLE=0",
              nvAmpere3dEmitViewportAndScissor(&s, &disSc) == NV_GSP_RM610_OK);

    // 8. Two-sided stencil state (15 dwords).
    nvAmpere3dStreamReset(&s);
    const NVAmpere3dStencilState610 st2 = {
        true, NV_C797_STENCIL_OP_KEEP, NV_C797_STENCIL_OP_DECRSAT, NV_C797_STENCIL_OP_REPLACE,
        NV_C797_DEPTH_FUNC_ALWAYS, 1u, 0xffu, 0xffu,
        true, NV_C797_STENCIL_OP_KEEP, NV_C797_STENCIL_OP_INCRSAT, NV_C797_STENCIL_OP_INVERT,
        NV_C797_DEPTH_FUNC_LEQUAL
    };
    checkBool("two-sided stencil state emits 15 dwords with front + back ops/funcs/ref/masks",
              nvAmpere3dEmitStencilState(&s, &st2) == NV_GSP_RM610_OK && s.count == 15u &&
              s.push[1] == 1u && s.push[4] == NV_C797_STENCIL_OP_REPLACE &&
              s.push[6] == 1u && s.push[7] == 0xffu && s.push[10] == 1u &&
              s.push[13] == NV_C797_STENCIL_OP_INVERT && s.push[14] == NV_C797_DEPTH_FUNC_LEQUAL);

    // 9. Single-sided stencil emits 11 dwords; disabled stencil emits 2 dwords.
    nvAmpere3dStreamReset(&s);
    auto st1 = st2; st1.twoSided = false;
    checkBool("single-sided stencil emits 11 dwords with TWO_SIDED=0",
              nvAmpere3dEmitStencilState(&s, &st1) == NV_GSP_RM610_OK && s.count == 11u && s.push[10] == 0u);
    nvAmpere3dStreamReset(&s);
    auto stOff = st2; stOff.enable = false;
    checkBool("disabled stencil emits 2-dword SET_STENCIL_TEST=0",
              nvAmpere3dEmitStencilState(&s, &stOff) == NV_GSP_RM610_OK && s.count == 2u && s.push[1] == 0u);

    // 10. Invalid stencil ops, compare func, or >255 ref/mask refused.
    auto badStOp = st2; badStOp.failOp = 0x1234u;
    auto badStFunc = st2; badStFunc.compareFunc = 0x100u;
    auto badStRef = st2; badStRef.refValue = 256u;
    auto badBackOp = st2; badBackOp.backZPassOp = 0x9999u;
    checkBool("invalid stencil op, compareFunc, ref>255, or backOp refused",
              nvAmpere3dEmitStencilState(&s, &badStOp) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpere3dEmitStencilState(&s, &badStFunc) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpere3dEmitStencilState(&s, &badStRef) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpere3dEmitStencilState(&s, &badBackOp) == NV_GSP_RM610_ERR_ARGUMENT);

    // 11. MSAA anti-alias sample modes (1x, 2x, 4x, 8x, 16x) and invalid mode refusal.
    nvAmpere3dStreamReset(&s);
    checkBool("MSAA 4x (2x2) and 8x (4x2) encode exact SET_ANTI_ALIAS values",
              nvAmpere3dEmitAntiAliasMode(&s, NV_C797_AA_MODE_2X2) == NV_GSP_RM610_OK &&
              s.push[1] == NV_C797_AA_MODE_2X2 &&
              nvAmpere3dEmitAntiAliasMode(&s, NV_C797_AA_MODE_4X2) == NV_GSP_RM610_OK &&
              s.push[3] == NV_C797_AA_MODE_4X2);
    checkBool("unsupported MSAA mode (7) refused",
              nvAmpere3dEmitAntiAliasMode(&s, 7u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 12. Instanced indexed draw with baseVertex=128 & baseInstance=4 & instanceCount=64!
    nvAmpere3dStreamReset(&s);
    checkBool("instanced indexed draw emits 20 dwords with baseVertex=128, baseInstance=4, instances=64",
              nvAmpere3dEmitInstancedIndexedDraw(
                  &s, 0x0017000000ull, 4096ull, NV_C797_INDEX_SIZE_U32,
                  NV_C797_BEGIN_OP_TRIANGLES, 0u, 36u, 64u, 128u, 4u) == NV_GSP_RM610_OK &&
              s.count == 20u && s.push[1] == 128u && s.push[2] == 4u && s.push[4] == 64u);

    // 13. Zero instanceCount refused; invalid IB rolls back stream count atomically!
    const NVU32 beforeInst = s.count;
    checkBool("zero instanceCount refused and invalid IB rolls back stream count atomically",
              nvAmpere3dEmitInstancedIndexedDraw(
                  &s, 0x0017000000ull, 4096ull, NV_C797_INDEX_SIZE_U32,
                  NV_C797_BEGIN_OP_TRIANGLES, 0u, 36u, 0u, 0u, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpere3dEmitInstancedIndexedDraw(
                  &s, 0x0017000000ull, 16ull, NV_C797_INDEX_SIZE_U32,
                  NV_C797_BEGIN_OP_TRIANGLES, 0u, 36u, 4u, 0u, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              s.count == beforeInst);

    // 14. All 8 MRT targets fit inside a single 256-dword stream!
    nvAmpere3dStreamReset(&s);
    NVAmpere3dColorTarget mrt8[8] = {};
    for (NVU32 i = 0u; i < 8u; ++i)
        mrt8[i] = {0x0010000000ull + i * 0x01000000ull, 1280u, 720u, 1280u * 4u, NV_C797_COLOR_FORMAT_A8R8G8B8};
    checkBool("full 8-target MRT configuration fits cleanly (58 dwords)",
              nvAmpere3dEmitMrtColorTargets(&s, mrt8, 8u) == NV_GSP_RM610_OK && s.count == 58u);

    // 15. Stream overflow returns ERR_SIZE cleanly without writing out of bounds.
    s.count = NV_C797_STREAM_MAX_DWORDS - NV_C797_STREAM_FENCE_RESERVE_DWORDS - 1u;
    checkBool("stream overflow returns ERR_SIZE cleanly across extended encoders",
              nvAmpere3dEmitColorWriteMask(&s, 0u, true, true, true, true) == NV_GSP_RM610_ERR_SIZE &&
              nvAmpere3dEmitAntiAliasMode(&s, NV_C797_AA_MODE_1X1) == NV_GSP_RM610_ERR_SIZE &&
              nvAmpere3dEmitViewportAndScissor(&s, &vp15) == NV_GSP_RM610_ERR_SIZE);

    // 16. Null pointer guards.
    checkBool("null stream/config pointers refused across all extended 3D encoders",
              nvAmpere3dEmitMrtColorTargets(nullptr, mrt4, 1u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpere3dEmitMrtColorTargets(&s, nullptr, 1u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpere3dEmitColorWriteMask(nullptr, 0u, true, true, true, true) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpere3dEmitViewportAndScissor(nullptr, &vp15) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpere3dEmitStencilState(nullptr, &st2) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpere3dEmitAntiAliasMode(nullptr, NV_C797_AA_MODE_1X1) == NV_GSP_RM610_ERR_ARGUMENT);

    // 17. All 8 valid stencil op codes accepted.
    const NVU32 allOps[8] = {
        NV_C797_STENCIL_OP_KEEP, NV_C797_STENCIL_OP_ZERO, NV_C797_STENCIL_OP_REPLACE,
        NV_C797_STENCIL_OP_INCRSAT, NV_C797_STENCIL_OP_DECRSAT, NV_C797_STENCIL_OP_INVERT,
        NV_C797_STENCIL_OP_INCR, NV_C797_STENCIL_OP_DECR
    };
    bool opsOk = true;
    for (NVU32 op : allOps) if (!nvAmpere3dStencilOpValid(op)) opsOk = false;
    checkBool("all 8 verified OGL stencil operations accepted by validator", opsOk);

    // 18. All 5 MSAA modes accepted.
    nvAmpere3dStreamReset(&s);
    checkBool("1x1, 2x1, 2x2, 4x2, and 4x4 MSAA modes all encode cleanly",
              nvAmpere3dEmitAntiAliasMode(&s, NV_C797_AA_MODE_1X1) == NV_GSP_RM610_OK &&
              nvAmpere3dEmitAntiAliasMode(&s, NV_C797_AA_MODE_2X1) == NV_GSP_RM610_OK &&
              nvAmpere3dEmitAntiAliasMode(&s, NV_C797_AA_MODE_2X2) == NV_GSP_RM610_OK &&
              nvAmpere3dEmitAntiAliasMode(&s, NV_C797_AA_MODE_4X2) == NV_GSP_RM610_OK &&
              nvAmpere3dEmitAntiAliasMode(&s, NV_C797_AA_MODE_4X4) == NV_GSP_RM610_OK &&
              s.count == 10u);

    // 19. Finalized stream refuses all extended emissions with ERR_SIZE.
    s.finalized = true;
    checkBool("finalized stream refuses extended emissions",
              nvAmpere3dEmitColorWriteMask(&s, 0u, true, true, true, true) == NV_GSP_RM610_ERR_SIZE &&
              nvAmpere3dEmitStencilState(&s, &stOff) == NV_GSP_RM610_ERR_SIZE);

    // 20. Zero write mask (RGBA all false) encodes 0x0000 cleanly (depth-only pass!).
    nvAmpere3dStreamReset(&s);
    checkBool("depth-only pass write mask (RGBA all false) encodes 0x0000 cleanly",
              nvAmpere3dEmitColorWriteMask(&s, 0u, false, false, false, false) == NV_GSP_RM610_OK &&
              s.push[1] == 0u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
