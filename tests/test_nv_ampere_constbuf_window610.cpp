// SPDX-License-Identifier: MIT
// Host-only verification of NVAmpereConstBufWindow610.hpp:
//   - Constant buffer selector (256B align, <=64KiB, 40-bit VA) & stage-group bind (VP..FP, slots 0..17)
//   - Inline push-constant upload (1..16 dwords, 4x4 MVP matrix) with byteOffset+size overflow refusal
//   - Window offset, surface clip, Metal upper-left vs OpenGL lower-left origin, color clamp
//   - Per-MRT (0..7) lossless color compression mask & 49-bit VA 3D trap handler
//   - Full fenced execution on Ampere GR0 stream!
#include "NVAmpereConstBufWindow610.hpp"
#include <cstdio>
#include <vector>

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

struct CbWinHwSim {
    NVU32 gpGet = 0u, gpPut = 0u, sem = 0u;
    std::vector<NVU32> lastPush;
    NVGspWprU64 now = 100000ull;
    static NVU32 readUserd(void *c, NVU32, NVU32 *v) { *v = static_cast<CbWinHwSim *>(c)->gpGet; return 0u; }
    static NVU32 writeUserd(void *c, NVU32, NVU32 v) { static_cast<CbWinHwSim *>(c)->gpPut = v; return 0u; }
    static NVU32 writePush(void *c, NVU32, const NVU32 *dw, NVU32 n)
    {
        static_cast<CbWinHwSim *>(c)->lastPush.assign(dw, dw + n);
        return 0u;
    }
    static NVU32 writeGp(void *, NVU32, NVGspWprU64) { return 0u; }
    static NVU32 readSem(void *c, NVU32 *v)
    {
        auto &s = *static_cast<CbWinHwSim *>(c);
        if (s.lastPush.size() >= 7u) { s.sem = s.lastPush[s.lastPush.size() - 2u]; s.gpGet = s.gpPut; }
        *v = s.sem; return 0u;
    }
    static NVU32 fence(void *, NVGspBootCompletionFence) { return 0u; }
    static NVU32 write32(void *, NVU32, NVU32) { return 0u; }
    static bool nowUs(void *c, NVGspWprU64 *o) { *o = static_cast<CbWinHwSim *>(c)->now; return true; }
    static void delayUs(void *c, NVU32 u) { static_cast<CbWinHwSim *>(c)->now += u; }
    NVGspCeSubmitIo610 io() { return {readUserd, writeUserd, writePush, writeGp, readSem, fence, write32, this, true}; }
    NVGspRunTiming timing() { return {nowUs, delayUs, this}; }
    static NVGspCeSubmitBudget610 budget() { return {100u, 1000u, 32u, 100000ull}; }
};

int main()
{
    NVAmpere3dStream610 s = {};
    nvAmpere3dStreamReset(&s);

    // 1. Select 4 KiB 256B-aligned constant buffer emits exact 4 dwords!
    checkBool("nvC797EmitConstBufSelect emits exact 4 dwords for 4 KiB 40-bit CB VA",
              nvC797EmitConstBufSelect(&s, 0x001400002100ull, 4096u) == NV_GSP_RM610_OK &&
              s.count == 4u && s.push[1] == 4096u && s.push[2] == 0x14u && s.push[3] == 0x2100u);

    // 2. CB size 0, >65536, non-256B-aligned, or misaligned/>40-bit VA refused!
    checkBool("invalid CB size (0 / >65536 / unaligned) or bad 40-bit VA refused",
              nvC797EmitConstBufSelect(&s, 0x001400002100ull, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitConstBufSelect(&s, 0x001400002100ull, 65536u + 256u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitConstBufSelect(&s, 0x001400002100ull, 300u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitConstBufSelect(&s, 0x001400002080ull, 256u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitConstBufSelect(&s, (1ull << 40), 256u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 3. Bind CB to Vertex (group 0, slot 0) & Fragment (group 4, slot 17) emits exact method & payload!
    nvAmpere3dStreamReset(&s);
    checkBool("nvC797EmitConstBufBindGroup encodes VP(0,slot 0) & FP(4,slot 17) cleanly",
              nvC797EmitConstBufBindGroup(&s, NV_C797_STAGE_GROUP_VERTEX, 0u, true) == NV_GSP_RM610_OK &&
              nvC797EmitConstBufBindGroup(&s, NV_C797_STAGE_GROUP_FRAGMENT, 17u, true) == NV_GSP_RM610_OK &&
              nvC797EmitConstBufBindGroup(&s, NV_C797_STAGE_GROUP_GEOMETRY, 3u, false) == NV_GSP_RM610_OK &&
              s.count == 6u && s.push[1] == 0x01u && s.push[3] == (0x01u | (17u << 4)) &&
              s.push[5] == (3u << 4));

    // 4. Stage group > 4 or shader slot > 17 refused!
    checkBool("stageGroup > 4 or shaderSlot > 17 refused",
              nvC797EmitConstBufBindGroup(&s, 5u, 0u, true) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitConstBufBindGroup(&s, NV_C797_STAGE_GROUP_VERTEX, 18u, true) == NV_GSP_RM610_ERR_ARGUMENT);

    // 5. Inline upload of 16 dwords (4x4 float MVP matrix) at byteOffset=64 emits exact 22 dwords!
    nvAmpere3dStreamReset(&s);
    NVU32 mvp[16] = {};
    for (NVU32 i = 0u; i < 16u; ++i) mvp[i] = 0x3f800000u + i;
    checkBool("16-dword inline MVP upload emits exact 22 dwords with payload preserved",
              nvC797EmitConstBufInlineUpload(&s, 0x001400002100ull, 4096u, 64u, mvp, 16u) == NV_GSP_RM610_OK &&
              s.count == 22u && s.push[4] == 64u && s.push[6] == 0x3f800000u && s.push[21] == 0x3f80000fu);

    // 6. Inline upload refuses 0 dwords, >16 dwords, misaligned byteOffset, or offset+size overflow!
    checkBool("inline CB upload refuses 0/>16 dwords, unaligned offset, or buffer-end overflow",
              nvC797EmitConstBufInlineUpload(&s, 0x001400002100ull, 256u, 0u, mvp, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitConstBufInlineUpload(&s, 0x001400002100ull, 256u, 0u, mvp, 17u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitConstBufInlineUpload(&s, 0x001400002100ull, 256u, 2u, mvp, 1u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitConstBufInlineUpload(&s, 0x001400002100ull, 256u, 252u, mvp, 2u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 7. Exact end-of-CB boundary upload (offset=252, 1 dword -> 256 <= 256) succeeds!
    nvAmpere3dStreamReset(&s);
    checkBool("exact end-of-CB upload (offset=252, 1 dword in 256B CB) succeeds",
              nvC797EmitConstBufInlineUpload(&s, 0x001400002100ull, 256u, 252u, mvp, 1u) == NV_GSP_RM610_OK &&
              s.count == 7u && s.push[4] == 252u && s.push[6] == mvp[0]);

    // 8. Metal/Vulkan UPPER_LEFT window origin + 1920x1080 surface clip emits exact 10 dwords!
    nvAmpere3dStreamReset(&s);
    const NVAmpereWindowClipConfig610 metalWin = {
        0u, 0u, 0u, 0u, 1920u, 1080u, NV_C797_WINDOW_ORIGIN_UPPER_LEFT, false, true
    };
    checkBool("Metal UPPER_LEFT window & 1920x1080 clip emits 10 dwords cleanly",
              nvC797EmitWindowAndSurfaceClip(&s, &metalWin) == NV_GSP_RM610_OK &&
              s.count == 10u && s.push[4] == (1920u << 16) && s.push[5] == (1080u << 16) &&
              s.push[7] == 0u && s.push[9] == 1u);

    // 9. OpenGL LOWER_LEFT + flipY=true + non-zero offset & scissor encodes exact bits!
    nvAmpere3dStreamReset(&s);
    const NVAmpereWindowClipConfig610 glWin = {
        16u, 32u, 100u, 200u, 640u, 480u, NV_C797_WINDOW_ORIGIN_LOWER_LEFT, true, false
    };
    checkBool("OpenGL LOWER_LEFT + flipY=true + offset/clip encodes exact bits",
              nvC797EmitWindowAndSurfaceClip(&s, &glWin) == NV_GSP_RM610_OK &&
              s.push[1] == 16u && s.push[2] == 32u &&
              s.push[4] == (100u | (640u << 16)) && s.push[5] == (200u | (480u << 16)) &&
              s.push[7] == (1u | (1u << 4)) && s.push[9] == 0u);

    // 10. Invalid window/clip params (0 width/height, >0xffff, bad originMode) refused!
    NVAmpereWindowClipConfig610 badW = metalWin; badW.clipWidth = 0u;
    NVAmpereWindowClipConfig610 badO = metalWin; badO.originMode = 2u;
    NVAmpereWindowClipConfig610 badX = metalWin; badX.windowOffsetX = 0x20000u;
    checkBool("invalid window offset, zero clip dim, or invalid originMode refused",
              nvC797EmitWindowAndSurfaceClip(&s, &badW) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitWindowAndSurfaceClip(&s, &badO) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitWindowAndSurfaceClip(&s, &badX) == NV_GSP_RM610_ERR_ARGUMENT);

    // 11. Per-MRT color compression mask (0xA5 = MRT 0,2,5,7 enabled) emits exact 9 dwords!
    nvAmpere3dStreamReset(&s);
    checkBool("nvC797EmitColorCompressionMask(0xA5) emits exact 9 dwords with matching per-MRT bits",
              nvC797EmitColorCompressionMask(&s, 0xa5u) == NV_GSP_RM610_OK &&
              s.count == 9u && s.push[1] == 1u && s.push[2] == 0u && s.push[3] == 1u &&
              s.push[4] == 0u && s.push[5] == 0u && s.push[6] == 1u && s.push[7] == 0u && s.push[8] == 1u);

    // 12. Color compression mask with bits above bit 7 refused!
    checkBool("color compression mask > 0xff refused",
              nvC797EmitColorCompressionMask(&s, 0x100u) == NV_GSP_RM610_ERR_ARGUMENT);

    // 13. 49-bit VA 3D trap handler (256B aligned) & disable (0) emit exact 3 dwords!
    nvAmpere3dStreamReset(&s);
    checkBool("nvC797Emit3dTrapHandler encodes 49-bit VA & 0-disable cleanly",
              nvC797Emit3dTrapHandler(&s, 0x0001e00000000100ull) == NV_GSP_RM610_OK &&
              nvC797Emit3dTrapHandler(&s, 0ull) == NV_GSP_RM610_OK &&
              s.count == 6u && s.push[1] == 0x0001e000u && s.push[2] == 0x100u &&
              s.push[4] == 0u && s.push[5] == 0u);

    // 14. Misaligned (<256B) or >49-bit 3D trap handler VA refused!
    checkBool("misaligned (<256B) or >49-bit 3D trap handler VA refused",
              nvC797Emit3dTrapHandler(&s, 0x0001e00000000080ull) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797Emit3dTrapHandler(&s, (1ull << 49)) == NV_GSP_RM610_ERR_ARGUMENT);

    // 15. Max 64 KiB constant buffer size accepted cleanly!
    nvAmpere3dStreamReset(&s);
    checkBool("max 65536-byte constant buffer size accepted cleanly",
              nvC797EmitConstBufSelect(&s, 0x001400000000ull, NV_C797_CB_MAX_SIZE_BYTES) == NV_GSP_RM610_OK &&
              s.push[1] == 65536u);

    // 16. Stream overflow returns ERR_SIZE cleanly across all emitters!
    nvAmpere3dStreamReset(&s);
    s.count = NV_C797_STREAM_MAX_DWORDS - NV_C797_STREAM_FENCE_RESERVE_DWORDS - 1u;
    checkBool("stream overflow returns ERR_SIZE across CB/Window/Compression/Trap emitters",
              nvC797EmitConstBufSelect(&s, 0x001400002100ull, 256u) == NV_GSP_RM610_ERR_SIZE &&
              nvC797EmitConstBufBindGroup(&s, 0u, 0u, true) == NV_GSP_RM610_ERR_SIZE &&
              nvC797EmitConstBufInlineUpload(&s, 0x001400002100ull, 256u, 0u, mvp, 1u) == NV_GSP_RM610_ERR_SIZE &&
              nvC797EmitWindowAndSurfaceClip(&s, &metalWin) == NV_GSP_RM610_ERR_SIZE &&
              nvC797EmitColorCompressionMask(&s, 0x01u) == NV_GSP_RM610_ERR_SIZE &&
              nvC797Emit3dTrapHandler(&s, 0ull) == NV_GSP_RM610_ERR_SIZE);

    // 17. All 5 shader stage groups (VP/TCP/TEP/GP/FP) bind cleanly!
    nvAmpere3dStreamReset(&s);
    bool all5 = true;
    for (NVU32 g = 0u; g <= NV_C797_STAGE_GROUP_MAX; ++g) {
        if (nvC797EmitConstBufBindGroup(&s, g, g, true) != NV_GSP_RM610_OK) all5 = false;
    }
    checkBool("all 5 Ampere 3D shader stage groups (0..4) bind cleanly", all5 && s.count == 10u);

    // 18. Full fenced GR0 submission combining MVP inline upload + VP/FP bind + Metal origin + MRT compression!
    NVAmpere3dChannelState610 ch3d = {};
    ch3d.tsgAllocated = ch3d.channelAllocated = ch3d.obj3dAllocated = true;
    ch3d.channelBound = ch3d.channelScheduled = ch3d.workSubmitTokenReady = true;
    ch3d.gpFifoEntries = 64u; ch3d.workSubmitToken = 0x801u; ch3d.readiness.submitReady = true;
    NVGspCeSubmitState610 st = {}; nvGspCeSubmitStateInit610(&st, 100000ull);
    CbWinHwSim hw; const auto hIo = hw.io(); const auto hTm = hw.timing(); const auto hBd = CbWinHwSim::budget();
    nvAmpere3dStreamReset(&s);
    nvC797EmitConstBufInlineUpload(&s, 0x001400002100ull, 4096u, 0u, mvp, 16u);
    nvC797EmitConstBufBindGroup(&s, NV_C797_STAGE_GROUP_VERTEX, 0u, true);
    nvC797EmitConstBufBindGroup(&s, NV_C797_STAGE_GROUP_FRAGMENT, 0u, true);
    nvC797EmitWindowAndSurfaceClip(&s, &metalWin);
    nvC797EmitColorCompressionMask(&s, 0x01u);
    nvC797Emit3dTrapHandler(&s, 0x0001e00000000100ull);
    const NVU32 bodyCount = s.count;
    NVAmpereComputeDispatchResult610 res = {};
    checkBool("full CB+Window+Compression+Trap stream executes fenced on GR0 & retires fence 1",
              nvAmpere3dSubmitStreamAndWait610(&ch3d, &st, &hIo, &hTm, &hBd, &s,
                                               0x0018000000ull, 0u, 0x0019000000ull, &res) == NV_CE_SUBMIT610_OBSERVED_COMPLETE &&
              res.observedFenceValue == 1ull &&
              hw.lastPush.size() == bodyCount + NV_C797_STREAM_FENCE_RESERVE_DWORDS);

    // 19. Null pointers refused across all helpers!
    checkBool("null stream/data/config pointers refused cleanly",
              nvC797EmitConstBufSelect(nullptr, 0x001400002100ull, 256u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitConstBufBindGroup(nullptr, 0u, 0u, true) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitConstBufInlineUpload(&s, 0x001400002100ull, 256u, 0u, nullptr, 1u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitWindowAndSurfaceClip(&s, nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797EmitColorCompressionMask(nullptr, 0u) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC797Emit3dTrapHandler(nullptr, 0ull) == NV_GSP_RM610_ERR_ARGUMENT);

    // 20. Verified clc797.h method byte offsets pinned!
    checkBool("verified clc797.h CB/Window/Compression/Trap method offsets pinned",
              NV_C797_SET_WINDOW_OFFSET_X == 0x0df8u &&
              NV_C797_SET_SURFACE_CLIP_HORIZONTAL == 0x0ff4u &&
              NV_C797_SET_WINDOW_ORIGIN == 0x13acu &&
              NV_C797_SET_COLOR_COMPRESSION_0 == 0x19e0u &&
              NV_C797_SET_CB_SELECTOR_A == 0x2380u &&
              NV_C797_LOAD_CB_0 == 0x2390u &&
              NV_C797_BIND_GROUP_CB_BASE == 0x2410u &&
              NV_C797_SET_3D_TRAP_HANDLER_A == 0x25f8u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
