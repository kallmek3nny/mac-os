// SPDX-License-Identifier: MIT
// Host-only verification of NVAmpereBlocklinear610.hpp:
//   - Ampere 512B GOB bijective swizzle permutation across all 64x8 = 512 bytes
//   - Multi-mip 2D, 3D, 6-face Cubemap, and BC7 4x4 compressed blocklinear layout math
//   - Automatic hardware mip-level gobHeightLog2 / gobDepthLog2 shrinking
//   - clc7b5.h 18-dword Pitch -> Blocklinear upload & Blocklinear -> Pitch detile encoders
//   - clc7b5.h 11-dword 2D Pitch -> Pitch rect blit & alignment/bounds refusals.
#include "NVAmpereBlocklinear610.hpp"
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
    // 1. Verify intra-GOB swizzle is an EXACT bijection over [0..511]!
    bool seen[512] = {};
    bool bijectionOk = true;
    for (NVU32 y = 0u; y < 8u; ++y) {
        for (NVU32 x = 0u; x < 64u; ++x) {
            const NVU32 off = nvAmpereIntraGobOffset610(x, y);
            if (off >= 512u || seen[off]) bijectionOk = false;
            else seen[off] = true;
        }
    }
    checkBool("nvAmpereIntraGobOffset610 is an exact bijection across all 64x8 = 512 GOB bytes", bijectionOk);

    // 2. Verify known Fermi..Ampere GOB coordinates: (0,0)->0, (16,0)->32, (0,1)->16, (32,0)->256.
    checkBool("intra-GOB swizzle matches exact NVIDIA sector geometry ((0,0)=0, (0,1)=16, (16,0)=32, (32,0)=256)",
              nvAmpereIntraGobOffset610(0u, 0u) == 0u &&
              nvAmpereIntraGobOffset610(0u, 1u) == 16u &&
              nvAmpereIntraGobOffset610(16u, 0u) == 32u &&
              nvAmpereIntraGobOffset610(32u, 0u) == 256u);

    // 3. Hardware mip-level gobHeightLog2 shrinking rule (base = 4 -> 16 GOBs = 128 rows).
    checkBool("gobHeightLog2 shrinks cleanly at mip heights 128, 64, 32, 16, 8, 4, 1",
              nvAmpereShrinkGobHeightLog2(128u, 4u) == 4u &&
              nvAmpereShrinkGobHeightLog2(64u, 4u) == 3u &&
              nvAmpereShrinkGobHeightLog2(32u, 4u) == 2u &&
              nvAmpereShrinkGobHeightLog2(16u, 4u) == 1u &&
              nvAmpereShrinkGobHeightLog2(8u, 4u) == 0u &&
              nvAmpereShrinkGobHeightLog2(1u, 4u) == 0u);

    // 4. 1024x1024 11-mip RGBA8 blocklinear layout!
    NVAmpereBlocklinearLayout610 lay = {};
    checkBool("1024x1024 11-mip RGBA8 blocklinear computes exact mip0=4 MiB, shrunk tail mips, & 512B offsets",
              nvAmpereComputeBlocklinearLayout610(1024u, 1024u, 1u, 1u, 4u, 1u, 11u, 4u, 0u, &lay) &&
              lay.valid && lay.mips[0].sizeBytes == 4ull * 1024ull * 1024ull &&
              lay.mips[0].gobHeightLog2 == 4u &&
              lay.mips[4].heightElements == 64u && lay.mips[4].gobHeightLog2 == 3u &&
              lay.mips[10].heightElements == 1u && lay.mips[10].gobHeightLog2 == 0u &&
              lay.mips[10].sizeBytes == 512ull &&
              (lay.mips[10].offsetBytes & 511ull) == 0ull);

    // 5. 1024x1024 11-mip BC7 (4x4 compressed, 16 B/block) layout!
    NVAmpereBlocklinearLayout610 bc7 = {};
    checkBool("1024x1024 11-mip BC7 4x4 compressed layout computes 256x256 blocks & 1 MiB mip0",
              nvAmpereComputeBlocklinearLayout610(1024u, 1024u, 1u, 1u, 16u, 4u, 11u, 4u, 0u, &bc7) &&
              bc7.valid && bc7.mips[0].widthElements == 256u && bc7.mips[0].heightElements == 256u &&
              bc7.mips[0].sizeBytes == 1024ull * 1024ull && bc7.mips[10].widthElements == 1u);

    // 6. 6-face 512x512 Cubemap aligns layerStrideBytes to base block size (16 GOBs = 8 KiB)!
    NVAmpereBlocklinearLayout610 cube = {};
    checkBool("6-face 512x512 RGBA8 cubemap aligns layerStrideBytes to 8 KiB block & scales totalBytes x6",
              nvAmpereComputeBlocklinearLayout610(512u, 512u, 1u, 6u, 4u, 1u, 10u, 4u, 0u, &cube) &&
              cube.valid && (cube.layerStrideBytes & 8191ull) == 0ull &&
              cube.totalBytes == cube.layerStrideBytes * 6ull);

    // 7. 3D 64x64x32 volume texture shrinks BOTH gobHeightLog2 & gobDepthLog2 across mips!
    NVAmpereBlocklinearLayout610 vol = {};
    checkBool("64x64x32 3D volume shrinks both gobHeightLog2 and gobDepthLog2 down to 1x1x1",
              nvAmpereComputeBlocklinearLayout610(64u, 64u, 32u, 1u, 4u, 1u, 7u, 3u, 3u, &vol) &&
              vol.valid && vol.mips[0].gobDepthLog2 == 3u &&
              vol.mips[4].depthSlices == 2u && vol.mips[4].gobDepthLog2 == 1u &&
              vol.mips[6].depthSlices == 1u && vol.mips[6].gobDepthLog2 == 0u);

    // 8. Pixel addressing inside 2D blocklinear surface stays strictly within mip bounds & monotonic!
    NVGspWprU64 offA = 0, offB = 0;
    checkBool("nvAmpereBlocklinearPixelOffset610 addresses valid coordinates & rejects out-of-bounds",
              nvAmpereBlocklinearPixelOffset610(&lay.mips[0], 0u, 0u, &offA) && offA == 0ull &&
              nvAmpereBlocklinearPixelOffset610(&lay.mips[0], 4092u, 1023u, &offB) &&
              offB < lay.mips[0].sizeBytes &&
              !nvAmpereBlocklinearPixelOffset610(&lay.mips[0], 4096u, 0u, &offB) &&
              !nvAmpereBlocklinearPixelOffset610(&lay.mips[0], 0u, 1024u, &offB));

    // 9. Reject 3D + array combination, bad bpp (3), bad blockDim (2), gobLog2 > 5, mipLevels > 16!
    NVAmpereBlocklinearLayout610 bad = {};
    checkBool("layout rejects 3D+array combo, invalid bpp=3, blockDim=2, gobLog2=6, mipLevels=17",
              !nvAmpereComputeBlocklinearLayout610(64u, 64u, 4u, 2u, 4u, 1u, 1u, 0u, 0u, &bad) &&
              !nvAmpereComputeBlocklinearLayout610(64u, 64u, 1u, 1u, 3u, 1u, 1u, 0u, 0u, &bad) &&
              !nvAmpereComputeBlocklinearLayout610(64u, 64u, 1u, 1u, 4u, 2u, 1u, 0u, 0u, &bad) &&
              !nvAmpereComputeBlocklinearLayout610(64u, 64u, 1u, 1u, 4u, 1u, 1u, 6u, 0u, &bad) &&
              !nvAmpereComputeBlocklinearLayout610(64u, 64u, 1u, 1u, 4u, 1u, 17u, 0u, 0u, &bad));

    // 10. Verify GOB_HEIGHT_FERMI_8 bit (1 << 12) in nvAmperePackCeBlockSize!
    checkBool("nvAmperePackCeBlockSize sets GOB_HEIGHT_FERMI_8 (bit 12) plus height/depth nibbles",
              nvAmperePackCeBlockSize(4u, 2u) == ((4u << 4) | (2u << 8) | NV_C7B5_BLOCK_GOB_HEIGHT_FERMI_8));

    // 11. 18-dword 0xC7B5 Pitch -> Blocklinear upload pushbuffer!
    const NVAmpereBlCopyConfig610 upCfg = {
        0x0001000080000000ull, 1920u * 4u,
        0x0001000090000200ull, 1920u * 4u, 1080u, 1u, 0u, 4u, 0u,
        0u, 0u, 1920u * 4u, 1080u
    };
    NVU32 dw[18] = {};
    checkBool("nvC7b5EmitPitchToBlocklinearCopy emits exact 18-dword SRC_PITCH|DST_BL|MULTI_LINE|FERMI_8 stream",
              nvC7b5EmitPitchToBlocklinearCopy(&upCfg, dw) &&
              dw[0] == nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C7B5_CE_SUBCHANNEL, NV_PB_C7B5_OFFSET_IN_UPPER, 8u) &&
              dw[9] == nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C7B5_CE_SUBCHANNEL, NV_C7B5_SET_DST_BLOCK_SIZE, 6u) &&
              dw[10] == nvAmperePackCeBlockSize(4u, 0u) &&
              dw[16] == nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C7B5_CE_SUBCHANNEL, NV_PB_C7B5_LAUNCH_DMA, 1u) &&
              (dw[17] & NV_PB_C7B5_LAUNCH_SRC_PITCH) != 0u &&
              (dw[17] & NV_PB_C7B5_LAUNCH_DST_PITCH) == 0u &&
              (dw[17] & NV_C7B5_LAUNCH_MULTI_LINE_TRUE) != 0u);

    // 12. 18-dword 0xC7B5 Blocklinear -> Pitch detile pushbuffer (GDDR6 RT -> Tiger Lake scanout)!
    NVU32 detile[18] = {};
    checkBool("nvC7b5EmitBlocklinearToPitchCopy emits exact 18-dword SRC_BL|DST_PITCH|MULTI_LINE|FERMI_8 stream",
              nvC7b5EmitBlocklinearToPitchCopy(&upCfg, detile) &&
              detile[9] == nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C7B5_CE_SUBCHANNEL, NV_C7B5_SET_SRC_BLOCK_SIZE, 6u) &&
              detile[10] == nvAmperePackCeBlockSize(4u, 0u) &&
              (detile[17] & NV_PB_C7B5_LAUNCH_SRC_PITCH) == 0u &&
              (detile[17] & NV_PB_C7B5_LAUNCH_DST_PITCH) != 0u &&
              (detile[17] & NV_C7B5_LAUNCH_MULTI_LINE_TRUE) != 0u);

    // 13. Non-zero sub-rect origin (x=256B, y=100) packs ORIGIN_X | ORIGIN_Y<<16 accurately!
    auto subCfg = upCfg;
    subCfg.blOriginXBytes = 256u; subCfg.blOriginYRows = 100u;
    subCfg.copyRowBytes = 512u; subCfg.copyRowCount = 200u;
    checkBool("sub-rect blocklinear copy packs ORIGIN_X=256 | ORIGIN_Y=100<<16 accurately",
              nvC7b5EmitPitchToBlocklinearCopy(&subCfg, dw) &&
              dw[15] == (256u | (100u << 16)));

    // 14. Sub-rect exceeding blocklinear surface bounds refused!
    auto ovX = subCfg; ovX.blOriginXBytes = 1920u * 4u - 100u;
    auto ovY = subCfg; ovY.blOriginYRows = 1000u;
    checkBool("sub-rect overflowing blWidthBytes or blHeightRows refused",
              !nvC7b5EmitPitchToBlocklinearCopy(&ovX, dw) &&
              !nvC7b5EmitBlocklinearToPitchCopy(&ovY, detile));

    // 15. Misaligned blocklinear VA (<512B GOB) refused!
    auto badAlign = upCfg; badAlign.blGpuVa += 256u;
    checkBool("blocklinear VA misaligned (<512B GOB) refused",
              !nvC7b5EmitPitchToBlocklinearCopy(&badAlign, dw) &&
              !nvC7b5EmitBlocklinearToPitchCopy(&badAlign, detile));

    // 16. Layer >= depth and pitchStride < copyRowBytes refused!
    auto badLayer = upCfg; badLayer.blLayer = 1u;
    auto badPitch = upCfg; badPitch.pitchStrideBytes = upCfg.copyRowBytes - 4u;
    checkBool("blLayer >= blDepth and narrow pitchStride refused",
              !nvC7b5EmitPitchToBlocklinearCopy(&badLayer, dw) &&
              !nvC7b5EmitBlocklinearToPitchCopy(&badPitch, detile));

    // 17. >49-bit GPU VA refused!
    auto va50 = upCfg; va50.blGpuVa = NV_PB_C7B5_DST_VA_LIMIT;
    checkBool(">=49-bit GPU VA refused by 0xC7B5 blocklinear encoders",
              !nvC7b5EmitPitchToBlocklinearCopy(&va50, dw));

    // 18. 11-dword 2D Pitch -> Pitch rect blit encoder!
    NVU32 rect[NV_C7B5_PITCH_2D_RECT_DWORDS] = {};
    checkBool("nvC7b5EmitPitch2dRectCopy emits 11-dword SRC_PITCH|DST_PITCH|MULTI_LINE rect blit",
              nvC7b5EmitPitch2dRectCopy(0x10000000ull, 4096u, 0x20000000ull, 8192u, 1024u, 256u, rect) &&
              rect[5] == 4096u && rect[6] == 8192u && rect[7] == 1024u && rect[8] == 256u &&
              (rect[10] & (NV_PB_C7B5_LAUNCH_SRC_PITCH | NV_PB_C7B5_LAUNCH_DST_PITCH | NV_C7B5_LAUNCH_MULTI_LINE_TRUE)) ==
                  (NV_PB_C7B5_LAUNCH_SRC_PITCH | NV_PB_C7B5_LAUNCH_DST_PITCH | NV_C7B5_LAUNCH_MULTI_LINE_TRUE));

    // 19. Invalid 2D rect blit args (0 rows, narrow stride, zero VA) refused.
    checkBool("invalid 2D rect blit args refused cleanly",
              !nvC7b5EmitPitch2dRectCopy(0x10000000ull, 4096u, 0x20000000ull, 4096u, 1024u, 0u, rect) &&
              !nvC7b5EmitPitch2dRectCopy(0x10000000ull, 512u, 0x20000000ull, 4096u, 1024u, 64u, rect) &&
              !nvC7b5EmitPitch2dRectCopy(0ull, 4096u, 0x20000000ull, 4096u, 1024u, 64u, rect));

    // 20. Null pointer guards across all blocklinear & 2D copy helpers.
    checkBool("null pointers refused cleanly across blocklinear layout & copy helpers",
              !nvAmpereComputeBlocklinearLayout610(64u, 64u, 1u, 1u, 4u, 1u, 1u, 0u, 0u, nullptr) &&
              !nvAmpereBlocklinearPixelOffset610(nullptr, 0u, 0u, &offA) &&
              !nvAmpereBlocklinearPixelOffset610(&lay.mips[0], 0u, 0u, nullptr) &&
              !nvC7b5EmitPitchToBlocklinearCopy(nullptr, dw) &&
              !nvC7b5EmitPitchToBlocklinearCopy(&upCfg, nullptr) &&
              !nvC7b5EmitBlocklinearToPitchCopy(nullptr, detile) &&
              !nvC7b5EmitPitch2dRectCopy(0x10000000ull, 4096u, 0x20000000ull, 4096u, 1024u, 64u, nullptr));

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
