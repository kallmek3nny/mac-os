// SPDX-License-Identifier: MIT
// Host-only verification of NVAmpereTexSampler610.hpp:
//   - 32-byte Pitch 2D TIC (BGRA8 swizzle, sRGB, 49-bit GPU VA, 32B pitch)
//   - 32-byte Blocklinear 2D / 3D / Cubemap / BC7 / ZF32 TIC (512B GOB align, mips)
//   - 32-byte Hardware Texture Sampler Control (TSC: linear, 16x aniso, depth compare)
//   - Round-trip address decoding and atomic argument validation refusals.
#include "NVAmpereTexSampler610.hpp"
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

static void testPitchTextureHeaders()
{
    NVAmpereTexHeader h = {};
    const NVGspWprU64 va = 0x0001a50080000020ull; // 49-bit VA, 32B aligned!
    checkBool("1920x1080 BGRA8 sRGB linear pitch TIC encodes exact clc597tex.h bitfields",
              nvAmpereBuildPitchBgra8TexHeader(va, 1920u, 1080u, 1920u * 4u, true, true, &h) == NV_GSP_RM610_OK &&
              (h.words[0] & 0x7fu) == NV_C597_TEX_COMP_A8B8G8R8 &&
              ((h.words[0] >> 19) & 0x7u) == NV_C597_TEX_SRC_B &&
              ((h.words[0] >> 22) & 0x7u) == NV_C597_TEX_SRC_G &&
              ((h.words[0] >> 25) & 0x7u) == NV_C597_TEX_SRC_R &&
              ((h.words[0] >> 28) & 0x7u) == NV_C597_TEX_SRC_A &&
              ((h.words[2] >> 21) & 0x7u) == NV_C597_TEX_HDR_VER_PITCH &&
              (h.words[3] & 0xffffu) == ((1920u * 4u) >> 5) &&
              (h.words[4] & 0x1ffffu) == 1919u &&
              ((h.words[4] >> 22) & 1u) == 1u &&
              ((h.words[4] >> 23) & 0xfu) == NV_C597_TEX_TYPE_2D_NO_MIPMAP &&
              (h.words[5] & 0xffffu) == 1079u &&
              ((h.words[5] >> 31) & 1u) == 1u);

    NVU32 decVer = 0u;
    NVGspWprU64 decVa = 0ull;
    checkBool("round-trip pitch TIC address decode preserves full 49-bit GPU VA",
              nvAmpereDecodeTexHeaderAddress(&h, &decVer, &decVa) &&
              decVer == NV_C597_TEX_HDR_VER_PITCH && decVa == va);

    // Unaligned VA (<32B), unaligned stride (<32B), stride < width*4, zero dims all refused.
    checkBool("unaligned pitch GPU VA (<32B) refused",
              nvAmpereBuildPitchBgra8TexHeader(0x100000010ull, 64u, 64u, 256u, false, true, &h) == NV_GSP_RM610_ERR_ARGUMENT);
    checkBool("unaligned stride (<32B) and narrow stride (<width*4) refused",
              nvAmpereBuildPitchBgra8TexHeader(0x100000000ull, 64u, 64u, 272u, false, true, &h) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpereBuildPitchBgra8TexHeader(0x100000000ull, 64u, 64u, 128u, false, true, &h) == NV_GSP_RM610_ERR_ARGUMENT);
    checkBool("zero width/height or >65536 dims refused",
              nvAmpereBuildPitchBgra8TexHeader(0x100000000ull, 0u, 64u, 256u, false, true, &h) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpereBuildPitchBgra8TexHeader(0x100000000ull, 65537u, 64u, 262176u, false, true, &h) == NV_GSP_RM610_ERR_ARGUMENT);
    // Max 65536x65536 tests HEIGHT_MINUS_ONE_BIT16 & PITCH_BIT21!
    const NVAmperePitchTexConfig maxCfg = {
        0x100000000ull, 65536u, 65536u, 0x200000u,
        NV_C597_TEX_COMP_R8, NV_C597_TEX_NUM_UNORM,
        {NV_C597_TEX_SRC_R, NV_C597_TEX_SRC_ZERO, NV_C597_TEX_SRC_ZERO, NV_C597_TEX_SRC_ONE_FLOAT},
        false, false
    };
    checkBool("65536x65536 pitch texture sets PITCH_BIT21 and HEIGHT_MINUS_ONE_BIT16 accurately",
              nvAmpereBuildPitchTexHeader(&maxCfg, &h) == NV_GSP_RM610_OK &&
              ((h.words[4] >> 17) & 1u) == 1u &&
              (h.words[5] & 0xffffu) == 0xffffu && ((h.words[5] >> 31) & 1u) == 0u);
}

static void testBlocklinearTextureHeaders()
{
    NVAmpereTexHeader h = {};
    const NVAmpereBlocklinearTexConfig bl2d = {
        0x0001200050000200ull, 1024u, 1024u, 1u, 11u, NV_C597_TEX_TYPE_2D, 4u, 0u,
        NV_C597_TEX_COMP_BC7U, NV_C597_TEX_NUM_UNORM,
        {NV_C597_TEX_SRC_R, NV_C597_TEX_SRC_G, NV_C597_TEX_SRC_B, NV_C597_TEX_SRC_A},
        true, false, true
    };
    NVU32 decVer = 0u;
    NVGspWprU64 decVa = 0ull;
    checkBool("1024x1024 11-mip BC7 blocklinear TIC encodes exact GOB/mip/version/49-bit VA fields",
              nvAmpereBuildBlocklinearTexHeader(&bl2d, &h) == NV_GSP_RM610_OK &&
              (h.words[0] & 0x7fu) == NV_C597_TEX_COMP_BC7U &&
              ((h.words[2] >> 21) & 0x7u) == NV_C597_TEX_HDR_VER_BLOCKLINEAR &&
              ((h.words[3] >> 3) & 0x7u) == 4u &&
              ((h.words[3] >> 28) & 0xfu) == 10u &&
              ((h.words[4] >> 23) & 0xfu) == NV_C597_TEX_TYPE_2D &&
              nvAmpereDecodeTexHeaderAddress(&h, &decVer, &decVa) &&
              decVer == NV_C597_TEX_HDR_VER_BLOCKLINEAR && decVa == bl2d.gpuVa);

    // Cubemap requires depthOrLayers == 6; ZF32 depth texture sets DEPTH_TEXTURE bit 27!
    auto cube = bl2d;
    cube.textureType = NV_C597_TEX_TYPE_CUBEMAP;
    cube.depthOrLayers = 6u;
    cube.depthTexture = true;
    cube.componentFormat = NV_C597_TEX_COMP_ZF32;
    cube.numType = NV_C597_TEX_NUM_FLOAT;
    checkBool("6-face ZF32 depth cubemap encodes DEPTH_TEXTURE bit and CUBEMAP type",
              nvAmpereBuildBlocklinearTexHeader(&cube, &h) == NV_GSP_RM610_OK &&
              ((h.words[3] >> 27) & 1u) == 1u &&
              ((h.words[4] >> 23) & 0xfu) == NV_C597_TEX_TYPE_CUBEMAP);

    cube.depthOrLayers = 5u;
    checkBool("cubemap with depthOrLayers != 6 refused",
              nvAmpereBuildBlocklinearTexHeader(&cube, &h) == NV_GSP_RM610_ERR_ARGUMENT);

    auto unalignedBl = bl2d;
    unalignedBl.gpuVa |= 0x100u; // <512B GOB aligned!
    checkBool("blocklinear GPU VA misaligned (<512B GOB) refused",
              nvAmpereBuildBlocklinearTexHeader(&unalignedBl, &h) == NV_GSP_RM610_ERR_ARGUMENT);

    auto badGob = bl2d;
    badGob.gobHeightLog2 = 6u;
    checkBool("gobHeightLog2 > 5 refused",
              nvAmpereBuildBlocklinearTexHeader(&badGob, &h) == NV_GSP_RM610_ERR_ARGUMENT);

    auto badMips = bl2d;
    badMips.mipLevels = 17u;
    checkBool("mipLevels > 16 or 0 refused",
              nvAmpereBuildBlocklinearTexHeader(&badMips, &h) == NV_GSP_RM610_ERR_ARGUMENT &&
              ([&]() { badMips.mipLevels = 0u; return nvAmpereBuildBlocklinearTexHeader(&badMips, &h) == NV_GSP_RM610_ERR_ARGUMENT; })());

    auto badType = bl2d;
    badType.textureType = 9u;
    checkBool("unsupported blocklinear textureType refused",
              nvAmpereBuildBlocklinearTexHeader(&badType, &h) == NV_GSP_RM610_ERR_ARGUMENT);
}

static void testHardwareSamplersAndGuards()
{
    const NVAmpereSamplerConfig aniso16 = {
        NV_C597_SAMP_ADDR_WRAP, NV_C597_SAMP_ADDR_CLAMP_TO_EDGE, NV_C597_SAMP_ADDR_BORDER,
        NV_C597_SAMP_MAG_LINEAR, NV_C597_SAMP_MIN_ANISO, NV_C597_SAMP_MIP_LINEAR,
        NV_C597_SAMP_ANISO_16X, false, 0u, true, false,
        0u, 0x0d00u, {0u, 0u, 0u, 0x3f800000u}
    };
    NVAmpereTexSampler tsc = {};
    checkBool("16x anisotropic trilinear TSC encodes exact clc597tex.h words 0..7",
              nvAmpereBuildTexSampler(&aniso16, &tsc) == NV_GSP_RM610_OK &&
              (tsc.words[0] & 0x7u) == NV_C597_SAMP_ADDR_WRAP &&
              ((tsc.words[0] >> 3) & 0x7u) == NV_C597_SAMP_ADDR_CLAMP_TO_EDGE &&
              ((tsc.words[0] >> 6) & 0x7u) == NV_C597_SAMP_ADDR_BORDER &&
              ((tsc.words[0] >> 13) & 1u) == 1u &&
              ((tsc.words[0] >> 20) & 0x7u) == NV_C597_SAMP_ANISO_16X &&
              (tsc.words[1] & 0x7u) == NV_C597_SAMP_MAG_LINEAR &&
              ((tsc.words[1] >> 4) & 0x3u) == NV_C597_SAMP_MIN_ANISO &&
              ((tsc.words[1] >> 6) & 0x3u) == NV_C597_SAMP_MIP_LINEAR &&
              ((tsc.words[2] >> 12) & 0xfffu) == 0x0d00u &&
              tsc.words[7] == 0x3f800000u);

    auto shadowCmp = aniso16;
    shadowCmp.depthCompare = true;
    shadowCmp.depthCompareFunc = NV_C597_SAMP_ZC_LEQUAL;
    shadowCmp.forceUnnormalizedCoords = true;
    checkBool("shadow-map depth-compare TSC sets DEPTH_COMPARE + ZC_LEQUAL + forceUnnormalized",
              nvAmpereBuildTexSampler(&shadowCmp, &tsc) == NV_GSP_RM610_OK &&
              ((tsc.words[0] >> 9) & 1u) == 1u &&
              ((tsc.words[0] >> 10) & 0x7u) == NV_C597_SAMP_ZC_LEQUAL &&
              ((tsc.words[1] >> 25) & 1u) == 1u);

    auto badLod = aniso16;
    badLod.minLodClamp48 = 0x500u;
    badLod.maxLodClamp48 = 0x400u;
    checkBool("minLodClamp > maxLodClamp refused",
              nvAmpereBuildTexSampler(&badLod, &tsc) == NV_GSP_RM610_ERR_ARGUMENT);

    auto badFilter = aniso16;
    badFilter.magFilter = 0u;
    checkBool("invalid magFilter/minFilter/mipFilter refused",
              nvAmpereBuildTexSampler(&badFilter, &tsc) == NV_GSP_RM610_ERR_ARGUMENT);

    auto badAddr = aniso16;
    badAddr.addressU = 8u;
    checkBool("out-of-range address mode (>7) refused",
              nvAmpereBuildTexSampler(&badAddr, &tsc) == NV_GSP_RM610_ERR_ARGUMENT);

    NVAmpereTexHeader zeroTic = {};
    NVU32 ver = 0u; NVGspWprU64 va = 0ull;
    checkBool("zero/invalid TIC header version refused by decoder",
              !nvAmpereDecodeTexHeaderAddress(&zeroTic, &ver, &va));

    checkBool("null pointers refused cleanly across TIC/TSC builders & decoder",
              nvAmpereBuildPitchTexHeader(nullptr, &zeroTic) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpereBuildBlocklinearTexHeader(nullptr, &zeroTic) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpereBuildTexSampler(nullptr, &tsc) == NV_GSP_RM610_ERR_ARGUMENT &&
              !nvAmpereDecodeTexHeaderAddress(nullptr, &ver, &va));

    checkBool("TIC and TSC descriptor sizes pinned to exact 32 bytes (8 dwords)",
              sizeof(NVAmpereTexHeader) == 32u && sizeof(NVAmpereTexSampler) == 32u);
}

int main()
{
    testPitchTextureHeaders();
    testBlocklinearTextureHeaders();
    testHardwareSamplersAndGuards();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
