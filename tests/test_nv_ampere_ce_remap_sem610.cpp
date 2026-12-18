// SPDX-License-Identifier: MIT
// Host-only verification of NVAmpereCeRemapSem610.hpp:
//   - Zero-source 32-bit & 64-bit VRAM constant pattern fill (13 dwords)
//   - 2D RGBA8 -> BGRA8 / opaque-alpha hardware component-remapping copy (15 dwords)
//   - 64-bit timeline semaphore release & 4-word 16B PTIMER timestamped release (7 dwords)
//   - Hardware atomic semaphore reductions (IMIN..DEC, FADD..FMAX) rejecting enum holes 8/9/13/14/15
//   - Physical aperture mode (LOCAL_FB / COHERENT_SYSMEM / NONCOHERENT_SYSMEM / PEERMEM)!
#include "NVAmpereCeRemapSem610.hpp"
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
    NVU32 pb[32] = {};
    NVU32 dw = 0u;

    // 1. 32-bit zero-source constant VRAM pattern fill emits exact 13 dwords!
    checkBool("32-bit C7B5 constant VRAM fill emits exact 13 dwords with REMAP_ENABLE & DISABLE_PLC",
              nvC7b5BuildConstantFillPush610(0x0001a00000100000ull, 1024u, false, 0xdeadbeefu, 0u, pb, 32u, &dw) == NV_GSP_RM610_OK &&
              dw == NV_C7B5_CONST_FILL_DWORDS && pb[1] == 0xdeadbeefu &&
              pb[5] == 0x0001a000u && pb[6] == 0x00100000u && pb[8] == 1024u &&
              (pb[11] & NV_C7B5_LAUNCH_REMAP_ENABLE) != 0u && (pb[11] & NV_C7B5_LAUNCH_DISABLE_PLC) != 0u);

    // 2. 64-bit constant fill sets DST_X=CONST_A, DST_Y=CONST_B, numDst=2 & requires 8B alignment!
    checkBool("64-bit C7B5 constant fill packs CONST_A/CONST_B & refuses 4B-only alignment",
              nvC7b5BuildConstantFillPush610(0x0001a00000100008ull, 512u, true, 0x11223344u, 0x55667788u, pb, 32u, &dw) == NV_GSP_RM610_OK &&
              pb[1] == 0x11223344u && pb[2] == 0x55667788u && ((pb[3] >> 24) & 3u) == 1u &&
              nvC7b5BuildConstantFillPush610(0x0001a00000100004ull, 512u, true, 0u, 0u, pb, 32u, &dw) == NV_GSP_RM610_ERR_ARGUMENT);

    // 3. Zero elementCount or >49-bit VA refused on constant fill!
    checkBool("constant fill refuses zero count, zero VA, or >49-bit VA",
              nvC7b5BuildConstantFillPush610(0x100000ull, 0u, false, 0u, 0u, pb, 32u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7b5BuildConstantFillPush610(0ull, 16u, false, 0u, 0u, pb, 32u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7b5BuildConstantFillPush610((1ull << 49), 16u, false, 0u, 0u, pb, 32u, &dw) == NV_GSP_RM610_ERR_ARGUMENT);

    // 4. 2D RGBA8 -> BGRA8 opaque-alpha (0xFF) PRIME swizzle copy emits exact 15 dwords!
    const NVAmpereCeRemapSpec610 rgbaToBgraOpaque = {
        NV_C7B5_REMAP_SRC_Z, NV_C7B5_REMAP_SRC_Y, NV_C7B5_REMAP_SRC_X, NV_C7B5_REMAP_CONST_A,
        1u, 4u, 4u, 0xffu, 0u
    };
    checkBool("1920x1080 RGBA8 -> BGRA8(A=0xFF) hardware swizzle copy emits exact 15 dwords",
              nvC7b5BuildSwizzleCopyPush610(0x0001000000000000ull, 1920u * 4u,
                                            0x0001000010000000ull, 1920u * 4u,
                                            1920u, 1080u, &rgbaToBgraOpaque, pb, 32u, &dw) == NV_GSP_RM610_OK &&
              dw == NV_C7B5_SWIZZLE_COPY_DWORDS && pb[1] == 0xffu &&
              (pb[3] & 0x7u) == NV_C7B5_REMAP_SRC_Z && ((pb[3] >> 12) & 0x7u) == NV_C7B5_REMAP_CONST_A &&
              pb[11] == 1920u && pb[12] == 1080u && (pb[14] & NV_C7B5_LAUNCH_MULTI_LINE_TRUE) != 0u);

    // 5. Swizzle copy refuses pitch smaller than pixel row bytes!
    checkBool("swizzle copy refuses srcPitch or dstPitch smaller than row bytes",
              nvC7b5BuildSwizzleCopyPush610(0x100000ull, 1920u * 4u - 4u, 0x200000ull, 1920u * 4u,
                                            1920u, 1080u, &rgbaToBgraOpaque, pb, 32u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7b5BuildSwizzleCopyPush610(0x100000ull, 1920u * 4u, 0x200000ull, 1920u * 4u - 4u,
                                            1920u, 1080u, &rgbaToBgraOpaque, pb, 32u, &dw) == NV_GSP_RM610_ERR_ARGUMENT);

    // 6. Invalid remap component source (>6) or componentBytes/numComponents outside 1..4 refused!
    NVAmpereCeRemapSpec610 badSpec = rgbaToBgraOpaque; badSpec.dstX = 7u;
    NVAmpereCeRemapSpec610 badSz = rgbaToBgraOpaque; badSz.componentBytes = 0u;
    NVAmpereCeRemapSpec610 badCnt = rgbaToBgraOpaque; badCnt.numDstComponents = 5u;
    NVU32 rw = 0u;
    checkBool("nvC7b5PackRemapWord refuses out-of-range dst source or component size/count",
              !nvC7b5PackRemapWord(&badSpec, &rw) && !nvC7b5PackRemapWord(&badSz, &rw) &&
              !nvC7b5PackRemapWord(&badCnt, &rw));

    // 7. 64-bit timeline semaphore release (without timestamp) emits exact 7 dwords!
    checkBool("64-bit C7B5 timeline semaphore release encodes payload lo/hi & TWO_WORD bit",
              nvC7b5BuildSem64ReleasePush610(0x0001b00000000008ull, 0x00000005aabbccdduLL,
                                             false, false, pb, 32u, &dw) == NV_GSP_RM610_OK &&
              dw == NV_C7B5_SEM64_RELEASE_DWORDS &&
              pb[3] == 0xaabbccddu && pb[4] == 0x5u &&
              (pb[6] & NV_C7B5_LAUNCH_SEM_PAYLOAD_64BIT) != 0u &&
              (pb[6] & NV_C7B5_LAUNCH_SEM_ONE_WORD) != 0u &&
              (pb[6] & NV_C7B5_LAUNCH_INTR_NON_BLOCKING) == 0u);

    // 8. 4-word 16B PTIMER timestamped 64-bit semaphore release + non-blocking IRQ!
    checkBool("4-word 16B timestamped 64-bit semaphore release sets FOUR_WORD_TS & NON_BLOCKING IRQ",
              nvC7b5BuildSem64ReleasePush610(0x0001b00000000010ull, 0x123456789abcdef0ull,
                                             true, true, pb, 32u, &dw) == NV_GSP_RM610_OK &&
              (pb[6] & NV_C7B5_LAUNCH_SEM_FOUR_WORD_TS) == NV_C7B5_LAUNCH_SEM_FOUR_WORD_TS &&
              (pb[6] & NV_C7B5_LAUNCH_INTR_NON_BLOCKING) == NV_C7B5_LAUNCH_INTR_NON_BLOCKING);

    // 9. Misaligned 8B (for non-TS) or misaligned 16B (for 4-word TS) semaphore VA refused!
    checkBool("misaligned 8B or 16B semaphore VA refused on nvC7b5BuildSem64ReleasePush610",
              nvC7b5BuildSem64ReleasePush610(0x0001b00000000004ull, 1ull, false, false, pb, 32u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7b5BuildSem64ReleasePush610(0x0001b00000000008ull, 1ull, true, false, pb, 32u, &dw) == NV_GSP_RM610_ERR_ARGUMENT);

    // 10. Hardware atomic semaphore reduction (unsigned IADD = 5) emits exact 6 dwords!
    checkBool("C7B5 atomic semaphore unsigned IADD emits exact 6 dwords with RED_ENABLE",
              nvC7b5BuildSemReductionPush610(0x0001b00000000004ull, 7u, NV_C7B5_SEM_RED_IADD, true, pb, 32u, &dw) == NV_GSP_RM610_OK &&
              dw == NV_C7B5_SEM_REDUCTION_DWORDS && pb[3] == 7u &&
              ((pb[5] >> 14) & 0xfu) == NV_C7B5_SEM_RED_IADD &&
              (pb[5] & NV_C7B5_LAUNCH_SEM_RED_UNSIGNED) != 0u &&
              (pb[5] & NV_C7B5_LAUNCH_SEM_RED_ENABLE) != 0u);

    // 11. All 11 valid reduction ops (0..7, 10..12) accepted; all 5 clc7b5.h holes (8,9,13,14,15) & >=16 refused!
    bool opsOk = true;
    for (NVU32 op = 0u; op <= 7u; ++op) if (!nvC7b5SemReductionOpValid(op)) opsOk = false;
    for (NVU32 op = 10u; op <= 12u; ++op) if (!nvC7b5SemReductionOpValid(op)) opsOk = false;
    const bool holesRej = !nvC7b5SemReductionOpValid(8u) && !nvC7b5SemReductionOpValid(9u) &&
                          !nvC7b5SemReductionOpValid(13u) && !nvC7b5SemReductionOpValid(14u) &&
                          !nvC7b5SemReductionOpValid(15u) && !nvC7b5SemReductionOpValid(16u);
    checkBool("all 11 valid C7B5 reduction ops accepted; clc7b5.h invalid holes 8/9/13/14/15 refused",
              opsOk && holesRej);

    // 12. Signed FP32 FMAX reduction (op=12, isUnsigned=false) clears UNSIGNED bit cleanly!
    checkBool("signed FMAX reduction (op=12) clears UNSIGNED bit & encodes exact op",
              nvC7b5BuildSemReductionPush610(0x100000ull, 0x3f800000u, NV_C7B5_SEM_RED_FMAX, false, pb, 32u, &dw) == NV_GSP_RM610_OK &&
              ((pb[5] >> 14) & 0xfu) == NV_C7B5_SEM_RED_FMAX &&
              (pb[5] & NV_C7B5_LAUNCH_SEM_RED_UNSIGNED) == 0u);

    // 13. Misaligned (<4B) VA or invalid op refused by nvC7b5BuildSemReductionPush610!
    checkBool("misaligned VA or hole op=8 refused by nvC7b5BuildSemReductionPush610",
              nvC7b5BuildSemReductionPush610(0x100002ull, 1u, NV_C7B5_SEM_RED_INC, true, pb, 32u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7b5BuildSemReductionPush610(0x100000ull, 1u, 8u, true, pb, 32u, &dw) == NV_GSP_RM610_ERR_ARGUMENT);

    // 14. Physical aperture mode (LOCAL_FB -> COHERENT_SYSMEM) emits exact 3 dwords!
    checkBool("nvC7b5BuildPhysApertureModePush610 encodes LOCAL_FB -> COHERENT_SYSMEM (3 dwords)",
              nvC7b5BuildPhysApertureModePush610(NV_C7B5_PHYS_TARGET_LOCAL_FB,
                                                 NV_C7B5_PHYS_TARGET_COHERENT_SYSMEM, pb, 32u, &dw) == NV_GSP_RM610_OK &&
              dw == NV_C7B5_PHYS_MODE_DWORDS && pb[1] == 0u && pb[2] == 1u);

    // 15. Physical target > 3 refused!
    checkBool("physical aperture target > 3 refused",
              nvC7b5BuildPhysApertureModePush610(4u, 0u, pb, 32u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7b5BuildPhysApertureModePush610(0u, 4u, pb, 32u, &dw) == NV_GSP_RM610_ERR_ARGUMENT);

    // 16. Output pushbuffer capacity too small refused across all 5 builders!
    checkBool("undersized output pushbuffer capacity refused across all 5 builders",
              nvC7b5BuildConstantFillPush610(0x100000ull, 4u, false, 0u, 0u, pb, NV_C7B5_CONST_FILL_DWORDS - 1u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7b5BuildSwizzleCopyPush610(0x100000ull, 16u, 0x200000ull, 16u, 4u, 1u, &rgbaToBgraOpaque, pb, NV_C7B5_SWIZZLE_COPY_DWORDS - 1u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7b5BuildSem64ReleasePush610(0x100000ull, 1ull, false, false, pb, NV_C7B5_SEM64_RELEASE_DWORDS - 1u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7b5BuildSemReductionPush610(0x100000ull, 1u, NV_C7B5_SEM_RED_INC, true, pb, NV_C7B5_SEM_REDUCTION_DWORDS - 1u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7b5BuildPhysApertureModePush610(0u, 1u, pb, NV_C7B5_PHYS_MODE_DWORDS - 1u, &dw) == NV_GSP_RM610_ERR_ARGUMENT);

    // 17. Swizzle copy refuses 0 pixels or 0 lines!
    checkBool("swizzle copy refuses 0 pixelsPerLine or 0 lineCount",
              nvC7b5BuildSwizzleCopyPush610(0x100000ull, 16u, 0x200000ull, 16u, 0u, 1u, &rgbaToBgraOpaque, pb, 32u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7b5BuildSwizzleCopyPush610(0x100000ull, 16u, 0x200000ull, 16u, 4u, 0u, &rgbaToBgraOpaque, pb, 32u, &dw) == NV_GSP_RM610_ERR_ARGUMENT);

    // 18. 49-bit VA upper boundary wrap-around refused cleanly!
    checkBool("49-bit VA range overflow across (1<<49) boundary refused",
              !nvC7b5Va49RangeValid(NV_C7B5_VA49_LIMIT - 3ull, 8u, 4u));

    // 19. Null output / spec pointers refused cleanly!
    checkBool("null output/spec pointers refused cleanly",
              nvC7b5BuildConstantFillPush610(0x100000ull, 4u, false, 0u, 0u, nullptr, 32u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7b5BuildSwizzleCopyPush610(0x100000ull, 16u, 0x200000ull, 16u, 4u, 1u, nullptr, pb, 32u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7b5BuildSem64ReleasePush610(0x100000ull, 1ull, false, false, pb, 32u, nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7b5BuildSemReductionPush610(0x100000ull, 1u, NV_C7B5_SEM_RED_INC, true, nullptr, 32u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7b5BuildPhysApertureModePush610(0u, 1u, pb, 32u, nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 20. Verified clc7b5.h method byte offsets pinned!
    checkBool("verified clc7b5.h remap, semaphore & phys-mode offsets pinned",
              NV_C7B5_SET_SEMAPHORE_A == 0x0240u &&
              NV_C7B5_SET_SRC_PHYS_MODE == 0x0260u &&
              NV_C7B5_LAUNCH_DMA == 0x0300u &&
              NV_C7B5_OFFSET_IN_UPPER == 0x0400u &&
              NV_C7B5_OFFSET_OUT_UPPER == 0x0408u &&
              NV_C7B5_LINE_LENGTH_IN == 0x0418u &&
              NV_C7B5_SET_REMAP_CONST_A == 0x0700u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
