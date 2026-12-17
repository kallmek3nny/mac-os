// SPDX-License-Identifier: MIT
// GA107 Ampere (AMPERE_B = 0xC797 / AMPERE_COMPUTE_B = 0xC7C0) Hardware
// Texture Header (TIC, 32 B / 8 dwords) and Texture Sampler (TSC, 32 B / 8 dwords)
// Descriptor Encoders & Round-Trip Validators.
//
// All bit positions and enum constants verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/class/clc597tex.h:
//   Pitch TIC (HEADER_VERSION = 2):
//     word[0]: COMPONENTS(6:0), R/G/B/A_DATA_TYPE(9:7..18:16), X/Y/Z/W_SOURCE(21:19..30:28)
//     word[1]: ADDRESS_BITS31TO5 (MW 63:37 -> 32B aligned)
//     word[2]: ADDRESS_BITS48TO32 (MW 80:64), HEADER_VERSION (MW 87:85)
//     word[3]: PITCH_BITS20TO5 (MW 111:96), LOD_ANISO/ISO_QUALITY (MW 113..114),
//              DEPTH_TEXTURE (MW 123), MAX_MIP_LEVEL (MW 127:124)
//     word[4]: WIDTH_MINUS_ONE (MW 144:128), PITCH_BIT21 (MW 145),
//              HEIGHT_MINUS_ONE_BIT16 (MW 146), S_R_G_B_CONVERSION (MW 150),
//              TEXTURE_TYPE (MW 154:151), BORDER_SIZE (MW 159:157)
//     word[5]: HEIGHT_MINUS_ONE (MW 175:160), DEPTH_MINUS_ONE (MW 189:176),
//              NORMALIZED_COORDS (MW 191)
//   Blocklinear TIC (HEADER_VERSION = 3):
//     word[1]: ADDRESS_BITS31TO9 (MW 63:41 -> 512B GOB aligned)
//     word[3]: GOBS_PER_BLOCK_HEIGHT (MW 101:99), GOBS_PER_BLOCK_DEPTH (MW 104:102),
//              MAX_MIP_LEVEL (MW 127:124)
//   Sampler TSC (NVC597_TEXSAMP0..7):
//     word[0]: ADDRESS_U/V/P (2:0..8:6), DEPTH_COMPARE (9), DEPTH_COMPARE_FUNC (12:10),
//              S_R_G_B_CONVERSION (13), MAX_ANISOTROPY (22:20)
//     word[1]: MAG_FILTER (2:0), MIN_FILTER (5:4), MIP_FILTER (7:6),
//              FLOAT_COORD_NORMALIZATION (25)
//     word[2]: MIN_LOD_CLAMP (11:0), MAX_LOD_CLAMP (23:12)
//     word[4..7]: BORDER_COLOR_R/G/B/A (31:0).
//
// Dependency-free: no IOKit headers, no heap allocation, no direct MMIO.

#ifndef NV_AMPERE_TEX_SAMPLER610_HPP
#define NV_AMPERE_TEX_SAMPLER610_HPP

#include "NVAmpereCompute610.hpp"

#define NV_C597_TIC_DWORDS                         8u
#define NV_C597_TSC_DWORDS                         8u
#define NV_C597_TIC_BYTES                          32u
#define NV_C597_TSC_BYTES                          32u

// clc597tex.h component sizes.
#define NV_C597_TEX_COMP_R32G32B32A32              0x01u
#define NV_C597_TEX_COMP_R16G16B16A16              0x03u
#define NV_C597_TEX_COMP_R32G32                    0x04u
#define NV_C597_TEX_COMP_X8B8G8R8                  0x07u
#define NV_C597_TEX_COMP_A8B8G8R8                  0x08u
#define NV_C597_TEX_COMP_A2B10G10R10               0x09u
#define NV_C597_TEX_COMP_R32                       0x0fu
#define NV_C597_TEX_COMP_BC7U                      0x17u
#define NV_C597_TEX_COMP_R8                        0x1du
#define NV_C597_TEX_COMP_DXT1                      0x24u
#define NV_C597_TEX_COMP_DXT45                     0x26u
#define NV_C597_TEX_COMP_Z24S8                     0x29u
#define NV_C597_TEX_COMP_ZF32                      0x2fu

// clc597tex.h data types & swizzle sources.
#define NV_C597_TEX_NUM_SNORM                      0x01u
#define NV_C597_TEX_NUM_UNORM                      0x02u
#define NV_C597_TEX_NUM_SINT                       0x03u
#define NV_C597_TEX_NUM_UINT                       0x04u
#define NV_C597_TEX_NUM_FLOAT                      0x07u

#define NV_C597_TEX_SRC_ZERO                       0x00u
#define NV_C597_TEX_SRC_R                          0x02u
#define NV_C597_TEX_SRC_G                          0x03u
#define NV_C597_TEX_SRC_B                          0x04u
#define NV_C597_TEX_SRC_A                          0x05u
#define NV_C597_TEX_SRC_ONE_INT                    0x06u
#define NV_C597_TEX_SRC_ONE_FLOAT                  0x07u

// Header versions & texture types.
#define NV_C597_TEX_HDR_VER_PITCH                  0x02u
#define NV_C597_TEX_HDR_VER_BLOCKLINEAR            0x03u
#define NV_C597_TEX_TYPE_1D                        0x00u
#define NV_C597_TEX_TYPE_2D                        0x01u
#define NV_C597_TEX_TYPE_3D                        0x02u
#define NV_C597_TEX_TYPE_CUBEMAP                   0x03u
#define NV_C597_TEX_TYPE_2D_ARRAY                  0x05u
#define NV_C597_TEX_TYPE_2D_NO_MIPMAP              0x07u
#define NV_C597_TEX_BORDER_SAMPLER_COLOR           0x07u

// Sampler address modes, filters, anisotropy, & depth compare.
#define NV_C597_SAMP_ADDR_WRAP                     0x00u
#define NV_C597_SAMP_ADDR_MIRROR                   0x01u
#define NV_C597_SAMP_ADDR_CLAMP_TO_EDGE            0x02u
#define NV_C597_SAMP_ADDR_BORDER                   0x03u
#define NV_C597_SAMP_MAG_POINT                     0x01u
#define NV_C597_SAMP_MAG_LINEAR                    0x02u
#define NV_C597_SAMP_MIN_POINT                     0x01u
#define NV_C597_SAMP_MIN_LINEAR                    0x02u
#define NV_C597_SAMP_MIN_ANISO                     0x03u
#define NV_C597_SAMP_MIP_NONE                      0x01u
#define NV_C597_SAMP_MIP_POINT                     0x02u
#define NV_C597_SAMP_MIP_LINEAR                    0x03u
#define NV_C597_SAMP_ANISO_1X                      0x00u
#define NV_C597_SAMP_ANISO_4X                      0x02u
#define NV_C597_SAMP_ANISO_8X                      0x04u
#define NV_C597_SAMP_ANISO_16X                     0x07u
#define NV_C597_SAMP_ZC_LEQUAL                     0x03u

struct NVAmpereTexHeader {
    NVU32 words[NV_C597_TIC_DWORDS];
};
static_assert(sizeof(NVAmpereTexHeader) == NV_C597_TIC_BYTES, "TIC size must be 32 bytes");

struct NVAmpereTexSampler {
    NVU32 words[NV_C597_TSC_DWORDS];
};
static_assert(sizeof(NVAmpereTexSampler) == NV_C597_TSC_BYTES, "TSC size must be 32 bytes");

struct NVAmperePitchTexConfig {
    NVGspWprU64 gpuVa;       // 49-bit GPU VA, 32-byte aligned
    NVU32 width;             // 1..65536
    NVU32 height;            // 1..65536
    NVU32 strideBytes;       // multiple of 32, <= 0x3fffe0
    NVU32 componentFormat;   // NV_C597_TEX_COMP_*
    NVU32 numType;           // NV_C597_TEX_NUM_* (applied to R,G,B,A)
    NVU32 swizzle[4];        // X,Y,Z,W -> NV_C597_TEX_SRC_*
    bool srgb;
    bool normalizedCoords;
};

struct NVAmpereBlocklinearTexConfig {
    NVGspWprU64 gpuVa;       // 49-bit GPU VA, 512-byte GOB aligned
    NVU32 width;             // 1..65536
    NVU32 height;            // 1..65536
    NVU32 depthOrLayers;     // 1..16384 (6 for cubemap)
    NVU32 mipLevels;         // 1..16
    NVU32 textureType;       // NV_C597_TEX_TYPE_2D / 3D / CUBEMAP / 2D_ARRAY
    NVU32 gobHeightLog2;     // 0..5
    NVU32 gobDepthLog2;      // 0..5
    NVU32 componentFormat;
    NVU32 numType;
    NVU32 swizzle[4];
    bool srgb;
    bool depthTexture;
    bool normalizedCoords;
};

struct NVAmpereSamplerConfig {
    NVU32 addressU;          // 0..7
    NVU32 addressV;          // 0..7
    NVU32 addressP;          // 0..7
    NVU32 magFilter;         // MAG_POINT (1) or MAG_LINEAR (2)
    NVU32 minFilter;         // MIN_POINT (1), MIN_LINEAR (2), or MIN_ANISO (3)
    NVU32 mipFilter;         // MIP_NONE (1), MIP_POINT (2), or MIP_LINEAR (3)
    NVU32 maxAnisotropy;     // 0..7
    bool depthCompare;
    NVU32 depthCompareFunc;  // 0..7
    bool srgbConversion;
    bool forceUnnormalizedCoords;
    NVU32 minLodClamp48;     // 12-bit 4.8 fixed point (0..4095)
    NVU32 maxLodClamp48;     // 12-bit 4.8 fixed point (0..4095)
    NVU32 borderRgbaFloatBits[4];
};

static inline bool nvAmpereTexWord0Valid(NVU32 comp, NVU32 numType, const NVU32 swz[4])
{
    if (!comp || comp > 0x7fu || !numType || numType > 7u) return false;
    for (NVU32 i = 0u; i < 4u; ++i)
        if (swz[i] > 7u) return false;
    return true;
}

static inline NVU32 nvAmpereTexBuildWord0(NVU32 comp, NVU32 numType, const NVU32 swz[4])
{
    return (comp & 0x7fu) |
           ((numType & 0x7u) << 7) | ((numType & 0x7u) << 10) |
           ((numType & 0x7u) << 13) | ((numType & 0x7u) << 16) |
           ((swz[0] & 0x7u) << 19) | ((swz[1] & 0x7u) << 22) |
           ((swz[2] & 0x7u) << 25) | ((swz[3] & 0x7u) << 28);
}

// Build a 32-byte Pitch 2D Texture Header (HEADER_VERSION = SELECT_PITCH = 2).
static inline NVGspRm610Status nvAmpereBuildPitchTexHeader(
    const NVAmperePitchTexConfig *cfg, NVAmpereTexHeader *out)
{
    if (!cfg || !out) return NV_GSP_RM610_ERR_ARGUMENT;
    if (!cfg->width || cfg->width > 65536u || !cfg->height || cfg->height > 65536u)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!cfg->strideBytes || (cfg->strideBytes & 31u) != 0u || cfg->strideBytes > 0x3fffe0u)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpereTexWord0Valid(cfg->componentFormat, cfg->numType, cfg->swizzle))
        return NV_GSP_RM610_ERR_ARGUMENT;
    const NVGspWprU64 bytes = static_cast<NVGspWprU64>(cfg->strideBytes) * cfg->height;
    if (!nvAmpereComputeVa49Valid(cfg->gpuVa, bytes, 32u))
        return NV_GSP_RM610_ERR_ARGUMENT;

    const NVU32 wm1 = cfg->width - 1u;
    const NVU32 hm1 = cfg->height - 1u;
    NVAmpereTexHeader h = {};
    h.words[0] = nvAmpereTexBuildWord0(cfg->componentFormat, cfg->numType, cfg->swizzle);
    h.words[1] = static_cast<NVU32>(cfg->gpuVa & 0xffffffe0ull);
    h.words[2] = static_cast<NVU32>((cfg->gpuVa >> 32) & 0x1ffffu) |
                 (NV_C597_TEX_HDR_VER_PITCH << 21);
    h.words[3] = ((cfg->strideBytes >> 5) & 0xffffu) | (1u << 17) | (1u << 18);
    h.words[4] = (wm1 & 0x1ffffu) |
                 (((cfg->strideBytes >> 21) & 1u) << 17) |
                 (((hm1 >> 16) & 1u) << 18) |
                 ((cfg->srgb ? 1u : 0u) << 22) |
                 (NV_C597_TEX_TYPE_2D_NO_MIPMAP << 23) |
                 (NV_C597_TEX_BORDER_SAMPLER_COLOR << 29);
    h.words[5] = (hm1 & 0xffffu) | ((cfg->normalizedCoords ? 1u : 0u) << 31);
    *out = h;
    return NV_GSP_RM610_OK;
}

// Convenience builder for a linear pitch macOS BGRA8 (B8G8R8A8_UNORM) texture:
// Uses A8B8G8R8 storage format with X=B, Y=G, Z=R, W=A channel swizzle!
static inline NVGspRm610Status nvAmpereBuildPitchBgra8TexHeader(
    NVGspWprU64 gpuVa, NVU32 width, NVU32 height, NVU32 strideBytes,
    bool srgb, bool normalizedCoords, NVAmpereTexHeader *out)
{
    if (strideBytes < width * 4u) return NV_GSP_RM610_ERR_ARGUMENT;
    const NVAmperePitchTexConfig cfg = {
        gpuVa, width, height, strideBytes,
        NV_C597_TEX_COMP_A8B8G8R8, NV_C597_TEX_NUM_UNORM,
        {NV_C597_TEX_SRC_B, NV_C597_TEX_SRC_G, NV_C597_TEX_SRC_R, NV_C597_TEX_SRC_A},
        srgb, normalizedCoords
    };
    return nvAmpereBuildPitchTexHeader(&cfg, out);
}

// Build a 32-byte Blocklinear 2D / 3D / Cubemap / 2D-Array Texture Header
// (HEADER_VERSION = SELECT_BLOCKLINEAR = 3).
static inline NVGspRm610Status nvAmpereBuildBlocklinearTexHeader(
    const NVAmpereBlocklinearTexConfig *cfg, NVAmpereTexHeader *out)
{
    if (!cfg || !out) return NV_GSP_RM610_ERR_ARGUMENT;
    if (!cfg->width || cfg->width > 65536u || !cfg->height || cfg->height > 65536u ||
        !cfg->depthOrLayers || cfg->depthOrLayers > 16384u ||
        !cfg->mipLevels || cfg->mipLevels > 16u ||
        cfg->gobHeightLog2 > 5u || cfg->gobDepthLog2 > 5u)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (cfg->textureType != NV_C597_TEX_TYPE_2D &&
        cfg->textureType != NV_C597_TEX_TYPE_3D &&
        cfg->textureType != NV_C597_TEX_TYPE_CUBEMAP &&
        cfg->textureType != NV_C597_TEX_TYPE_2D_ARRAY)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (cfg->textureType == NV_C597_TEX_TYPE_CUBEMAP && cfg->depthOrLayers != 6u)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpereTexWord0Valid(cfg->componentFormat, cfg->numType, cfg->swizzle))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpereComputeVa49Valid(cfg->gpuVa, 512ull, 512u))
        return NV_GSP_RM610_ERR_ARGUMENT;

    const NVU32 wm1 = cfg->width - 1u;
    const NVU32 hm1 = cfg->height - 1u;
    const NVU32 dm1 = (cfg->textureType == NV_C597_TEX_TYPE_CUBEMAP) ? 0u : (cfg->depthOrLayers - 1u);
    NVAmpereTexHeader h = {};
    h.words[0] = nvAmpereTexBuildWord0(cfg->componentFormat, cfg->numType, cfg->swizzle);
    h.words[1] = static_cast<NVU32>(cfg->gpuVa & 0xfffffe00ull);
    h.words[2] = static_cast<NVU32>((cfg->gpuVa >> 32) & 0x1ffffu) |
                 (NV_C597_TEX_HDR_VER_BLOCKLINEAR << 21);
    h.words[3] = ((cfg->gobHeightLog2 & 0x7u) << 3) |
                 ((cfg->gobDepthLog2 & 0x7u) << 6) |
                 (1u << 17) | (1u << 18) |
                 ((cfg->depthTexture ? 1u : 0u) << 27) |
                 (((cfg->mipLevels - 1u) & 0xfu) << 28);
    h.words[4] = (wm1 & 0x1ffffu) |
                 (((dm1 >> 14) & 1u) << 17) |
                 (((hm1 >> 16) & 1u) << 18) |
                 ((cfg->srgb ? 1u : 0u) << 22) |
                 ((cfg->textureType & 0xfu) << 23) |
                 (NV_C597_TEX_BORDER_SAMPLER_COLOR << 29);
    h.words[5] = (hm1 & 0xffffu) | ((dm1 & 0x3fffu) << 16) |
                 ((cfg->normalizedCoords ? 1u : 0u) << 31);
    *out = h;
    return NV_GSP_RM610_OK;
}

// Build a 32-byte Hardware Texture Sampler Control (TSC) descriptor.
static inline NVGspRm610Status nvAmpereBuildTexSampler(
    const NVAmpereSamplerConfig *cfg, NVAmpereTexSampler *out)
{
    if (!cfg || !out) return NV_GSP_RM610_ERR_ARGUMENT;
    if (cfg->addressU > 7u || cfg->addressV > 7u || cfg->addressP > 7u ||
        (cfg->magFilter != NV_C597_SAMP_MAG_POINT && cfg->magFilter != NV_C597_SAMP_MAG_LINEAR) ||
        (cfg->minFilter < NV_C597_SAMP_MIN_POINT || cfg->minFilter > NV_C597_SAMP_MIN_ANISO) ||
        (cfg->mipFilter < NV_C597_SAMP_MIP_NONE || cfg->mipFilter > NV_C597_SAMP_MIP_LINEAR) ||
        cfg->maxAnisotropy > 7u || cfg->depthCompareFunc > 7u ||
        cfg->minLodClamp48 > 0xfffu || cfg->maxLodClamp48 > 0xfffu ||
        cfg->minLodClamp48 > cfg->maxLodClamp48)
        return NV_GSP_RM610_ERR_ARGUMENT;

    NVAmpereTexSampler s = {};
    s.words[0] = (cfg->addressU & 0x7u) |
                 ((cfg->addressV & 0x7u) << 3) |
                 ((cfg->addressP & 0x7u) << 6) |
                 ((cfg->depthCompare ? 1u : 0u) << 9) |
                 ((cfg->depthCompareFunc & 0x7u) << 10) |
                 ((cfg->srgbConversion ? 1u : 0u) << 13) |
                 ((cfg->maxAnisotropy & 0x7u) << 20);
    s.words[1] = (cfg->magFilter & 0x7u) |
                 ((cfg->minFilter & 0x3u) << 4) |
                 ((cfg->mipFilter & 0x3u) << 6) |
                 ((cfg->forceUnnormalizedCoords ? 1u : 0u) << 25);
    s.words[2] = (cfg->minLodClamp48 & 0xfffu) |
                 ((cfg->maxLodClamp48 & 0xfffu) << 12);
    s.words[3] = 0u;
    for (NVU32 i = 0u; i < 4u; ++i) s.words[4u + i] = cfg->borderRgbaFloatBits[i];
    *out = s;
    return NV_GSP_RM610_OK;
}

// Round-trip helper to extract GPU VA and header version from a TIC descriptor.
static inline bool nvAmpereDecodeTexHeaderAddress(
    const NVAmpereTexHeader *h, NVU32 *versionOut, NVGspWprU64 *gpuVaOut)
{
    if (!h || !versionOut || !gpuVaOut) return false;
    const NVU32 ver = (h->words[2] >> 21) & 0x7u;
    if (ver != NV_C597_TEX_HDR_VER_PITCH && ver != NV_C597_TEX_HDR_VER_BLOCKLINEAR)
        return false;
    const NVGspWprU64 hi = static_cast<NVGspWprU64>(h->words[2] & 0x1ffffu) << 32;
    const NVGspWprU64 lo = (ver == NV_C597_TEX_HDR_VER_PITCH)
        ? static_cast<NVGspWprU64>(h->words[1] & 0xffffffe0u)
        : static_cast<NVGspWprU64>(h->words[1] & 0xfffffe00u);
    *versionOut = ver;
    *gpuVaOut = hi | lo;
    return true;
}

#endif // NV_AMPERE_TEX_SAMPLER610_HPP
