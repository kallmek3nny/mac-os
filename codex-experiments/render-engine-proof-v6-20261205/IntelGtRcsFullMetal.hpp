// SPDX-License-Identifier: MIT
// Tiger Lake (12p1) RCS0 render, compute and display packet construction.
// PD[16..27] holds the fixed 24 MiB layout. PD[128..175] is reserved for
// larger texture sets. Both mappings belong to the selected client slot.
#ifndef IntelGtRcsFullMetal_hpp
#define IntelGtRcsFullMetal_hpp

#include "IntelGtRcsFullMetalABI.h"
#include "IntelGtRcs3dHighRes.hpp"

// GPU virtual addresses of the fixed layout.
static const IGU32 IG_GTFM_COLOR_VA      = IGGT_FULL_ARENA_BASE_VA + IGGT_FULL_COLOR_OFFSET;
static const IGU32 IG_GTFM_DEPTH_VA      = IGGT_FULL_ARENA_BASE_VA + IGGT_FULL_DEPTH_OFFSET;
static const IGU32 IG_GTFM_TEX_VA        = IGGT_FULL_ARENA_BASE_VA + IGGT_FULL_TEX_OFFSET;
static const IGU32 IG_GTFM_DATA_VA       = IGGT_FULL_ARENA_BASE_VA + IGGT_FULL_DATA_OFFSET;
static const IGU32 IG_GTFM_CODE_VA       = IGGT_FULL_ARENA_BASE_VA + IGGT_FULL_CODE_OFFSET;
static const IGU32 IG_GTFM_BATCH_VA      = IGGT_FULL_ARENA_BASE_VA + IGGT_FULL_BATCH_OFFSET;
static const IGU32 IG_GTFM_SCRATCH_VA    = IGGT_FULL_ARENA_BASE_VA + IGGT_FULL_SCRATCH_OFFSET;
static const IGU32 IG_GTFM_DYN_VA        = IGGT_FULL_ARENA_BASE_VA + IGGT_FULL_DYN_OFFSET;
static const IGU32 IG_GTFM_UNI_VA        = IGGT_FULL_ARENA_BASE_VA + IGGT_FULL_UNI_OFFSET;
static const IGU32 IG_GTFM_SURF_VA       = IGGT_FULL_ARENA_BASE_VA + IGGT_FULL_SURF_OFFSET;

static const IGU32 IG_GTFM_BATCH_MAX_DWORDS = IGGT_FULL_BATCH_BYTES / sizeof(IGU32);
static const IGU32 IG_GTFM_CLEAR_QUAD_VERT  = 65528u;
static const IGU32 IG_GTFM_PRESENT_QUAD_VERT = 65532u;

// Dynamic state layout inside IG_GTFM_DYN_VA (128 KiB = 0x00000..0x1FFFF):
//   0x00000..0x0003F: Render default COLOR_CALC_STATE (zeroed) / Compute IDD (32B)
//   0x00040..0x0007F: Render CPS_STATE (zeroed) / Compute SAMPLER_STATE[0..3] (64B)
//   0x00080..0x000BF: Dedicated 64B zeroed transparent-black SAMPLER_BORDER_COLOR_STATE
//   0x00100..0x010FF: 64 x 64B BLEND_STATE
//   0x01100..0x018FF: 64 x 32B SCISSOR_RECT
//   0x01900..0x020FF: 64 x 32B SAMPLER_STATE
//   0x02100..0x030FF: 64 x 64B SF_CLIP_VIEWPORT
//   0x03100..0x038FF: 64 x 32B CC_VIEWPORT
//   0x04000..0x041FF: Sub-pass 0 (GPU clear) dynamic state
//   0x04200..0x043FF: Sub-pass 2 (live present) dynamic state
static const IGU32 IG_GTFM_BORDER_COLOR_OFFSET = 0x0080u; // Dedicated 64B zeroed {0,0,0,0} SAMPLER_BORDER_COLOR_STATE (Render + Compute)
static const IGU32 IG_GTFM_CLR_BLEND_OFF    = 0x4000u;
static const IGU32 IG_GTFM_CLR_SFCLIP_OFF   = 0x4040u;
static const IGU32 IG_GTFM_CLR_CCVP_OFF     = 0x4080u;
static const IGU32 IG_GTFM_CLR_SCISSOR_OFF  = 0x40A0u;
static const IGU32 IG_GTFM_PRES_BLEND_OFF   = 0x4200u;
static const IGU32 IG_GTFM_PRES_SFCLIP_OFF  = 0x4240u;
static const IGU32 IG_GTFM_PRES_CCVP_OFF    = 0x4280u;
static const IGU32 IG_GTFM_PRES_SCISSOR_OFF = 0x42A0u;
static const IGU32 IG_GTFM_PRES_SAMPLER_OFF = 0x42C0u;
static const IGU32 IG_GTFM_SAMPLER4_BASE    = 0x5000u; // 64 draws x 64B (4 x 16B SAMPLER_STATE each)
static const IGU32 IG_GTFM_CC_BASE          = 0x6000u; // 64 draws x 64B (per-draw COLOR_CALC_STATE; keeps DYN+0 & +0x80 zeroed)
static const IGU32 IG_GTFM_SAMPLER16_BASE   = 0x8000u; // 64 draws x 256B (16 x 16B SAMPLER_STATE each)

// Uniform layout inside IG_GTFM_UNI_VA (128 KiB):
//   draw d (0..63): offset d * 1536 (0x00000..0x17FFF = 96 KiB):
//     +0..+63:      vsMvpBits[16]
//     +64..+127:    vsParamsBits[16]
//     +128..+1023:  vsParamsExtBits[224] (up to 32 VS GRFs / 1024B)
//     +1024..+1535: psParamsBits[16] + psParamsExtraBits[16] + psParamsExtBits[96] (up to 16 PS GRFs / 512B)
//   0x1F000: identity MVP (64B, shared by Sub-pass 0 clear & Sub-pass 2 present)
static const IGU32 IG_GTFM_UNI_STRIDE       = 1536u;
static const IGU32 IG_GTFM_PS_UNI_OFF       = 1024u;
static const IGU32 IG_GTFM_IDENT_MVP_OFF    = 0x1F000u;

// Surface state layout inside IG_GTFM_SURF_VA (128 KiB):
//   draw d (0..63): offset d * 640:
//     +0..+63:    BTI 0 = RT0 (HD color target)
//     +64..+127:  BTI 1 = TEX0 (primary sampled texture)
//     +128..+191: BTI 2 = SURFTYPE_NULL (safe sink for unused TEX / secondary RT1)
//     +192..+255: BTI 3 = TEX1 (extraTex[0])
//     +256..+319: BTI 4 = TEX2 (extraTex[1])
//     +320..+383: BTI 5 = TEX3 (extraTex[2])
//     +384..+415: BTI[8] = {RT0, TEX0_or_NULL, RT1_or_NULL, TEX1..TEX5}
//     +448..+511: RT1 (or SURFTYPE_NULL when !rt1Enabled)
//     +512..+575: BTI 6 = TEX4 (extraTex[3])
//     +576..+639: BTI 7 = TEX5 (extraTex[4])
//   0x0A000: Sub-pass 0 clear RT0 (+0), RT1 (+64), BTI (+128/+192)
//   0x0A200: Sub-pass 2 present RT0 (+0), TEX0 (+64), BTI (+128)
static const IGU32 IG_GTFM_SURF_STRIDE      = 640u;
static const IGU32 IG_GTFM_CLR_SURF_BASE    = 0xA000u;
static const IGU32 IG_GTFM_PRES_SURF_BASE   = 0xA200u;
static const IGU32 IG_GTFM_PSBUF_SURF_BASE  = 0xA400u; // Up to 368 deduplicated 64B SURFTYPE_BUFFER states (< 64 KiB!)
static const IGU32 IG_GTFM_PSBUF_SURF_LIMIT = 0x10000u;
static_assert(IGGT_FULL_MAX_DRAWS * IG_GTFM_SURF_STRIDE <= IG_GTFM_CLR_SURF_BASE, "draws fit before CLR_SURF");
static_assert(IG_GTFM_PRES_SURF_BASE + 0x200u <= IG_GTFM_PSBUF_SURF_BASE, "PRES fits before PSBUF");
static_assert(IG_GTFM_PSBUF_SURF_LIMIT <= 0x10000u, "BTI pointers must fit 16-bit BINDING_TABLE_STATE");
static_assert(IG_GTFM_PSBUF_SURF_LIMIT <= IGGT_FULL_SURF_BYTES, "SURF heap covers BTI limit");
static_assert(IG_GTFM_PSBUF_SURF_LIMIT - IG_GTFM_PSBUF_SURF_BASE == IGGT_FULL_SURF_BUDGET * 64u,
              "Submission chunking must fit the dynamic surface heap");
static_assert(IGGT_FULL_COLOR_OFFSET + IGGT_FULL_COLOR_BYTES == IGGT_FULL_DEPTH_OFFSET, "COLOR->DEPTH contiguous");
static_assert(IGGT_FULL_DEPTH_OFFSET + IGGT_FULL_DEPTH_BYTES == IGGT_FULL_TEX_OFFSET, "DEPTH->TEX contiguous");
static_assert(IGGT_FULL_TEX_OFFSET + IGGT_FULL_TEX_BYTES == IGGT_FULL_DATA_OFFSET, "TEX->DATA contiguous");
static_assert(IGGT_FULL_DATA_OFFSET + IGGT_FULL_DATA_BYTES == IGGT_FULL_CODE_OFFSET, "DATA->CODE contiguous");
static_assert(IGGT_FULL_CODE_OFFSET + IGGT_FULL_CODE_BYTES == IGGT_FULL_BATCH_OFFSET, "CODE->BATCH contiguous");
static_assert(IGGT_FULL_BATCH_OFFSET + IGGT_FULL_BATCH_BYTES == IGGT_FULL_SCRATCH_OFFSET, "BATCH->SCRATCH contiguous");
static_assert(IGGT_FULL_SCRATCH_OFFSET + IGGT_FULL_SCRATCH_BYTES == IGGT_FULL_DYN_OFFSET, "SCRATCH->DYN contiguous");
static_assert(IGGT_FULL_DYN_OFFSET + IGGT_FULL_DYN_BYTES == IGGT_FULL_UNI_OFFSET, "DYN->UNI contiguous");
static_assert(IGGT_FULL_UNI_OFFSET + IGGT_FULL_UNI_BYTES == IGGT_FULL_SURF_OFFSET, "UNI->SURF contiguous");
static_assert(IGGT_FULL_SURF_OFFSET + IGGT_FULL_SURF_BYTES == IGGT_FULL_LARGE_TEX_OFFSET, "SURF->texture storage");
static_assert(IGGT_FULL_ARENA_PT_COUNT * (1u<<21) == IGGT_FULL_ARENA_BYTES, "complete page tables");
static_assert(IGGT_FULL_HIGH_STENCIL_OFFSET+IGGT_FULL_HIGH_STENCIL_BYTES==IGGT_FULL_ARENA_BYTES,
              "high attachments end at the last mapped page");
static_assert(IGGT_FULL_ARENA_BASE_VA == IGGT_FULL_ARENA_FIRST_PD<<21, "command VA");
static_assert(((IGGT_FULL_LARGE_TEX_VA|IGGT_FULL_LARGE_TEX_OFFSET)&0x1fffffu)==0u &&
              (IGGT_FULL_LARGE_TEX_VA>>21)>=65u &&
              (IGGT_FULL_LARGE_TEX_VA>>21)+(IGGT_FULL_LARGE_TEX_BYTES>>21)<=512u, "private PD window");
static inline IGU32 igGtFullArenaPdIndex(IGU32 k) {
    const IGU32 fixed=IGGT_FULL_LARGE_TEX_OFFSET>>21;
    return k<fixed ? IGGT_FULL_ARENA_FIRST_PD+k : (IGGT_FULL_LARGE_TEX_VA>>21)+(k-fixed);
}

// The bootstrap pool starts out identity mapped. Pages between the fence
// and batch contain the four page-walk structures, which the hardware walks
// by bus address. They must not also be writable data in the client PPGTT.
// Called once during construction, before the first context can use the root.
static const IGU32 IG_GTFM_TABLE_FIRST = IG_GTRT_FENCE_VA/4096u+1u;
static const IGU32 IG_GTFM_TABLE_END = IG_GTRT_BATCH_VA/4096u;
static_assert(IG_GTFM_TABLE_END-IG_GTFM_TABLE_FIRST==4u,"four bootstrap paging structures");
static inline bool igGtFullRemoveTableAliases(volatile IGU64 *leaves, IGU32 count,
                                               IGU64 poolBus) {
    if (!leaves || count!=IG_GTHR_BASE_BYTES/4096u || !poolBus || (poolBus&4095u) ||
        poolBus>~IGU64(0)-(IG_GTHR_BASE_BYTES-1u)) return false;
    // Verify the whole bootstrap layout before editing any entry. A second
    // alias or a partially initialized pool is a construction failure.
    for (IGU32 i=0;i<count;++i) {
        const IGU64 pte=leaves[i];
        if (!(pte&1u) || (pte&~IGU64(4095u))!=poolBus+IGU64(i)*4096u) return false;
    }
    for (IGU32 i=IG_GTFM_TABLE_FIRST;i<IG_GTFM_TABLE_END;++i) leaves[i]=0;
    return true;
}
static inline IGU32 igGtFullComputeTexOffset(IGU32 flags) {
    return (flags&IGGT_FULL_COMPUTE_LARGE_TEX) ? IGGT_FULL_LARGE_TEX_OFFSET :
           (flags&IGGT_FULL_COMPUTE_TEX_EXTENDED) ? IGGT_FULL_COMPUTE_TEX_EXT_OFFSET : IGGT_FULL_TEX_OFFSET;
}
static_assert((IGGT_FULL_SCRATCH_OFFSET & 4095u) == 0u && (IGGT_FULL_SCRATCH_BYTES & 4095u) == 0u, "SCRATCH page-aligned");
static_assert(IGGT_FULL_SCRATCH_BYTES >= 672u * 2048u, "SCRATCH fits 96 EUs x 7 threads @ 2 KiB/thread");
static_assert((IG_GTFM_BORDER_COLOR_OFFSET & ~0x00FFFFC0u) == 0u, "Border color offset must fit DW2[23:6] 64B-aligned");
static_assert(IG_GTFM_BORDER_COLOR_OFFSET >= IG_GTHR_CPS_STATE_OFFSET + 64u &&
              IG_GTFM_BORDER_COLOR_OFFSET + 64u <= IG_GTHR_BLEND_BASE_OFFSET,
              "Border color slot disjoint from CC/CPS/IDD/ComputeSampler and BLEND_STATE");
static_assert(IG_GTFM_SAMPLER16_BASE + IGGT_FULL_MAX_DRAWS * 256u <= IGGT_FULL_DYN_BYTES, "DYN heap fits 64 draws");
static_assert(IG_GTFM_IDENT_MVP_OFF + 64u <= IGGT_FULL_UNI_BYTES, "UNI heap fits ident MVP");

static inline void igGtRcsFullWriteRawBufSurf(IGU32 out[16], IGU32 gpuVa, IGU32 bytes);

// Pure-integer exact IEEE-754 binary32 encoding of (c / 255.0f) for c in [0..255].
static inline IGU32 igGtRcsU8UnormToF32Bits(IGU32 c)
{
    if (c == 0u) return 0x00000000u;
    if (c >= 255u) return 0x3F800000u;
    IGU32 msb = 0u;
    IGU32 t = c;
    while (t > 1u) { t >>= 1; ++msb; }
    const IGU64 num = static_cast<IGU64>(c) << (31u - msb);
    IGU64 q = num / 255ull;
    const IGU64 rem = num % 255ull;
    if (rem * 2ull > 255ull) ++q;
    return ((119u + msb) << 23) | (static_cast<IGU32>(q) & 0x7FFFFFu);
}

// Validate a custom Tiger Lake 12p1 GEN12 shader binary inside the 1 MiB code heap:
// 64B-aligned start (for KernelStartPointer), 16B-aligned non-empty size <= 64 KiB,
// and final 16-byte uncompacted instruction is SEND/SENDC (0x31/0x32) with EOT bit 34 set.
static inline bool igGtRcsFullValidateShader(const IGU32 *codeHeapDwords, IGU32 codeOffset, IGU32 codeBytes)
{
    if (!codeHeapDwords) return false;
    if (codeOffset < IGGT_FULL_CUSTOM_CODE_MIN || (codeOffset & 63u) != 0u) return false;
    if (codeBytes < 16u || codeBytes > IGGT_FULL_MAX_SHADER_BYTES || (codeBytes & 15u) != 0u) return false;
    if (codeOffset > IGGT_FULL_CODE_BYTES || codeBytes > IGGT_FULL_CODE_BYTES - codeOffset) return false;
    const IGU32 lastIdx = (codeOffset + codeBytes - 16u) / sizeof(IGU32);
    const IGU32 dw0 = codeHeapDwords[lastIdx];
    const IGU32 dw1 = codeHeapDwords[lastIdx + 1u];
    const IGU32 op = dw0 & 0x7Fu;
    const bool compacted = ((dw0 >> 29) & 1u) != 0u;
    const bool eot = ((dw1 >> 2) & 1u) != 0u;
    return !compacted && (op == 0x31u || op == 0x32u) && eot;
}

static inline IGU32 igGtRcsFullResolveSurfaceFormat(IGU32 fmt) {
    if (fmt == IGGT_SURF_FMT_RGBA32_FLOAT) return 0x000u;
    return fmt ? fmt : IGGT_SURF_FMT_BGRA8_UNORM;
}

static inline IGU32 igGtRcsFullSurfaceBpp(IGU32 fmt) {
    if (fmt == IGGT_SURF_FMT_RGBA32_FLOAT || fmt == IGGT_SURF_FMT_RGBA32_SINT ||
        fmt == IGGT_SURF_FMT_RGBA32_UINT)
        return 16u;
    const IGU32 f = igGtRcsFullResolveSurfaceFormat(fmt);
    if (f == IGGT_SURF_FMT_BGRA8_UNORM || f == IGGT_SURF_FMT_BGRA8_SRGB ||
        f == IGGT_SURF_FMT_RGB10A2_UNORM || f == IGGT_SURF_FMT_RGBA8_UNORM ||
        f == IGGT_SURF_FMT_RGBA8_SRGB || f == IGGT_SURF_FMT_RGBA8_SINT ||
        f == IGGT_SURF_FMT_RGBA8_UINT || f == IGGT_SURF_FMT_RGBA8_SNORM ||
        f == IGGT_SURF_FMT_RG16_UNORM || f == IGGT_SURF_FMT_RG16_SINT ||
        f == IGGT_SURF_FMT_RG16_UINT || f == IGGT_SURF_FMT_RG16_SNORM ||
        f == IGGT_SURF_FMT_RG16_FLOAT || f == IGGT_SURF_FMT_BGR10A2_UNORM ||
        f == IGGT_SURF_FMT_RG11B10_FLOAT || f == IGGT_SURF_FMT_R32_SINT ||
        f == IGGT_SURF_FMT_R32_UINT || f == IGGT_SURF_FMT_R32_FLOAT ||
        f == IGGT_SURF_FMT_RGB9E5_SHAREDEXP)
        return 4u;
    if (f == IGGT_SURF_FMT_RGBA16_UNORM || f == IGGT_SURF_FMT_RGBA16_SNORM ||
        f == IGGT_SURF_FMT_RGBA16_SINT || f == IGGT_SURF_FMT_RGBA16_UINT ||
        f == IGGT_SURF_FMT_RGBA16_FLOAT || f == IGGT_SURF_FMT_RG32_FLOAT ||
        f == IGGT_SURF_FMT_RG32_SINT || f == IGGT_SURF_FMT_RG32_UINT)
        return 8u;
    if (f == IGGT_SURF_FMT_B5G6R5_UNORM || f == IGGT_SURF_FMT_B5G5R5A1_UNORM ||
        f == IGGT_SURF_FMT_B4G4R4A4_UNORM || f == IGGT_SURF_FMT_RG8_UNORM ||
        f == IGGT_SURF_FMT_RG8_SINT || f == IGGT_SURF_FMT_RG8_UINT ||
        f == IGGT_SURF_FMT_RG8_SNORM || f == IGGT_SURF_FMT_R16_UNORM ||
        f == IGGT_SURF_FMT_R16_SNORM || f == IGGT_SURF_FMT_R16_UINT ||
        f == IGGT_SURF_FMT_R16_SINT || f == IGGT_SURF_FMT_R16_FLOAT)
        return 2u;
    if (f == IGGT_SURF_FMT_R8_UNORM || f == IGGT_SURF_FMT_R8_SNORM ||
        f == IGGT_SURF_FMT_R8_SINT || f == IGGT_SURF_FMT_R8_UINT ||
        f == IGGT_SURF_FMT_A8_UNORM)
        return 1u;
    return 0u;
}

static inline IGU32 igGtRcsFullRtPitchBytes(IGU32 width, IGU32 colorFormat) {
    const IGU32 bpp = igGtRcsFullSurfaceBpp(colorFormat);
    if (!bpp || !width) return 0u;
    const IGU64 row = static_cast<IGU64>(width) * bpp;
    if (width <= 1920u && row <= IGGT_FULL_PITCH_BYTES) return IGGT_FULL_PITCH_BYTES;
    return static_cast<IGU32>((row + 127u) & ~127u);
}

// Compute exact Gen11/Gen12 legacy TileY total rows covering mip levels 0..mipCount-1
// (valignCode from DW0[17:16]: 1=VALIGN4, 2=VALIGN8, 3=VALIGN16).
static inline IGU32 igGtGen12TileYMipTotalRows(IGU32 baseH, IGU32 mipCount, IGU32 valignCode) {
    const IGU32 va = (valignCode == 2u) ? 8u : ((valignCode == 3u) ? 16u : 4u);
    if (mipCount <= 1u) return (baseH + 31u) & ~31u;
    const IGU32 h0 = (baseH + va - 1u) & ~(va - 1u);
    const IGU32 m1h = (baseH >> 1) ? (baseH >> 1) : 1u;
    const IGU32 h1 = (m1h + va - 1u) & ~(va - 1u);
    IGU32 h2Plus = 0u;
    for (IGU32 m = 2u; m < mipCount && m < 15u; ++m) {
        const IGU32 hm = (baseH >> m) ? (baseH >> m) : 1u;
        h2Plus += (hm + va - 1u) & ~(va - 1u);
    }
    const IGU32 total = h0 + ((h1 > h2Plus) ? h1 : h2Plus);
    return (total + 31u) & ~31u;
}

static inline IGU32 igGtRcsFullSurfTotalRows(IGU32 h, IGU32 surfMeta, IGU32 qpitch,
                                             bool isTileY, bool is3d) {
    if (is3d) {
        const IGU32 depth = (surfMeta & 0x80000000u) ? (((surfMeta >> 16) & 0x7FFu) + 1u) : 1u;
        const IGU32 sliceRows = qpitch ? (qpitch * 4u) : h;
        const IGU32 rows = (depth > 1u) ? ((depth - 1u) * sliceRows + h) : h;
        return isTileY ? ((rows + 31u) & ~31u) : rows;
    }
    if (!isTileY) return h;
    const IGU32 minLod = (surfMeta & 0x80000000u) ? ((surfMeta >> 4) & 0xFu) : 0u;
    const IGU32 mips = (surfMeta & 0x80000000u) ? (minLod + (surfMeta & 0xFu) + 1u) : 1u;
    const IGU32 valign = (surfMeta & 0x80000000u) ? ((surfMeta >> 14) & 3u) : 1u;
    return igGtGen12TileYMipTotalRows(h, mips, valign);
}

static inline void igGtRcsFullWriteTexSurf(IGU32 out[16], IGU32 hwFmt, IGU32 w, IGU32 h, IGU32 pitch,
                                           IGU32 gpuVa, IGU32 samplerFlags, IGU32 surfMeta, IGU32 qpitchIn) {
    for (IGU32 i = 0u; i < 16u; ++i) out[i] = 0u;
    const bool is1dArr = (samplerFlags & IGGT_SAMPLER_FLAG_1D_ARRAY) != 0u;
    const bool isTileY = (samplerFlags & IGGT_SAMPLER_FLAG_TILEY) != 0u;
    const bool is3d    = (samplerFlags & IGGT_SAMPLER_FLAG_3D) != 0u;
    const bool metaOk  = (surfMeta & 0x80000000u) != 0u;
    const IGU32 halignRaw = metaOk ? ((surfMeta >> 12) & 3u) : 1u;
    const IGU32 valignRaw = metaOk ? ((surfMeta >> 14) & 3u) : 1u;
    const IGU32 halign = halignRaw ? halignRaw : 1u;
    const IGU32 valign = valignRaw ? valignRaw : 1u;
    const IGU32 tileBits = isTileY ? (3u << 12) : 0u;
    const IGU32 mipCntM1 = metaOk ? (surfMeta & 0xFu) : 0u;
    const IGU32 minLod   = metaOk ? ((surfMeta >> 4) & 0xFu) : 0u;
    const IGU32 mipTail  = metaOk ? ((surfMeta >> 8) & 0xFu) : 1u;
    const IGU32 depthM1  = (is3d && metaOk) ? ((surfMeta >> 16) & 0x7FFu) : 0u;
    const IGU32 scs = (samplerFlags & IGGT_SAMPLER_FLAG_SCS_SET)
        ? (((samplerFlags >> IGGT_SAMPLER_SCS_SHIFT) & 0xFFFu) << 16)
        : ((4u << 25) | (5u << 22) | (6u << 19) | (7u << 16));
    const IGU32 bpp = igGtRcsFullSurfaceBpp(hwFmt ? hwFmt : IGGT_SURF_FMT_RGBA32_FLOAT);
    const IGU32 qpitch = is1dArr
        ? ((bpp != 0u) ? ((pitch / bpp) >> 2) : 0u)
        : (qpitchIn & 0x7FFFu);
    if (is1dArr) {
        out[0] = (0u << 29) | (1u << 28) | (hwFmt << 18) | (valign << 16) | (halign << 14);
        out[2] = w - 1u;
        out[3] = ((h - 1u) << 21) | (pitch - 1u);
    } else if (is3d) {
        out[0] = (2u << 29) | (hwFmt << 18) | (valign << 16) | (halign << 14) | tileBits;
        out[2] = ((h - 1u) << 16) | (w - 1u);
        out[3] = (depthM1 << 21) | (pitch - 1u);
    } else {
        out[0] = (1u << 29) | (hwFmt << 18) | (valign << 16) | (halign << 14) | tileBits | 0x3Fu;
        out[2] = ((h - 1u) << 16) | (w - 1u);
        out[3] = pitch - 1u;
    }
    out[1] = (1u << 31) | (IG_GTRT_WB_MOCS << 24) | (qpitch & 0x7FFFu);
    out[4] = 0u;
    out[5] = (mipTail << 8) | (minLod << 4) | mipCntM1;
    out[6] = 0u;
    out[7] = scs;
    out[8] = gpuVa;
    out[9] = 0u;
}

static inline bool igGtRcsFullAddrModeValid(IGU32 mode) {
    return mode == IGGT_ADDR_WRAP || mode == IGGT_ADDR_MIRROR ||
           mode == IGGT_ADDR_CLAMP || mode == IGGT_ADDR_CLAMP_BORDER;
}

static inline bool igGtRcsFullSamplerFlagsValid(IGU32 flags, bool allowOverride) {
    const IGU32 allowed = IGGT_SAMPLER_FLAG_NON_NORM | IGGT_SAMPLER_FLAG_MIN_SET |
                          IGGT_SAMPLER_FLAG_MIN_LINEAR | IGGT_SAMPLER_FLAG_ADDR_V_SET |
                          IGGT_SAMPLER_ADDR_V_MASK | IGGT_SAMPLER_FLAG_1D_ARRAY |
                          IGGT_SAMPLER_FLAG_TILEY | IGGT_SAMPLER_FLAG_3D |
                          IGGT_SAMPLER_FLAG_SCS_SET | IGGT_SAMPLER_SCS_MASK |
                          (allowOverride ? IGGT_SAMPLER_FLAG_OVERRIDE : 0u);
    if ((flags & ~allowed) != 0u) return false;
    if ((flags & IGGT_SAMPLER_FLAG_1D_ARRAY) != 0u &&
        (flags & (IGGT_SAMPLER_FLAG_TILEY | IGGT_SAMPLER_FLAG_3D)) != 0u)
        return false;
    if ((flags & IGGT_SAMPLER_FLAG_SCS_SET) == 0u && (flags & IGGT_SAMPLER_SCS_MASK) != 0u)
        return false;
    if ((flags & IGGT_SAMPLER_FLAG_ADDR_V_SET) != 0u) {
        const IGU32 addrV = (flags & IGGT_SAMPLER_ADDR_V_MASK) >> IGGT_SAMPLER_ADDR_V_SHIFT;
        if (!igGtRcsFullAddrModeValid(addrV)) return false;
    } else if ((flags & IGGT_SAMPLER_ADDR_V_MASK) != 0u) {
        return false;
    }
    if ((flags & IGGT_SAMPLER_FLAG_MIN_SET) == 0u && (flags & IGGT_SAMPLER_FLAG_MIN_LINEAR) != 0u)
        return false;
    return true;
}

static inline void igGtRcsFullBuildSampler(IGU32 magFilt, IGU32 addrU, IGU32 flags, IGU32 out[4]) {
    const IGU32 minFilt = (flags & IGGT_SAMPLER_FLAG_MIN_SET)
        ? ((flags & IGGT_SAMPLER_FLAG_MIN_LINEAR) ? IGGT_FILTER_LINEAR : IGGT_FILTER_NEAREST)
        : magFilt;
    const IGU32 addrV = (flags & IGGT_SAMPLER_FLAG_ADDR_V_SET)
        ? ((flags & IGGT_SAMPLER_ADDR_V_MASK) >> IGGT_SAMPLER_ADDR_V_SHIFT)
        : addrU;
    const IGU32 linearRound = (magFilt == IGGT_FILTER_LINEAR || minFilt == IGGT_FILTER_LINEAR) ? (0x3Fu << 13) : 0u;
    const IGU32 unormBit = (flags & IGGT_SAMPLER_FLAG_NON_NORM) ? (1u << 10) : 0u;
    out[0] = (2u << 27) | (magFilt << 17) | (minFilt << 14);
    out[1] = 0u;
    out[2] = IG_GTFM_BORDER_COLOR_OFFSET;
    out[3] = linearRound | unormBit | (addrU << 6) | (addrV << 3) | addrU;
}

static inline bool igGtRcsFullBlendFactorValid(IGU32 factor) {
    return igGtRcsBlendFactorValid(factor) ||
           factor == IGGT_BLEND_SRC_ALPHA_SATURATE ||
           factor == IGGT_BLEND_CONST_COLOR || factor == IGGT_BLEND_CONST_ALPHA ||
           factor == IGGT_BLEND_INV_CONST_COLOR || factor == IGGT_BLEND_INV_CONST_ALPHA ||
           factor == IGGT_BLEND_SRC1_COLOR || factor == IGGT_BLEND_SRC1_ALPHA ||
           factor == IGGT_BLEND_INV_SRC1_COLOR || factor == IGGT_BLEND_INV_SRC1_ALPHA;
}

static inline IGU32 igGtRcsFullRt1PitchBytes(IGU32 width, IGU32 rt1Fmt) {
    const IGU32 effFmt = rt1Fmt ? rt1Fmt : IGGT_SURF_FMT_RG16_FLOAT;
    const IGU32 bpp = igGtRcsFullSurfaceBpp(effFmt);
    if (!bpp || !width) return 0u;
    return (width * bpp + 127u) & ~127u;
}

static inline IGU32 igGtRcsFullStencilPitchBytes(IGU32 width) {
    if (!width) return 0u;
    // Gen12 (Tiger Lake) removed W-tiling: S8 stencil is TileY (128 bytes x 32 rows, 1 Bpp).
    return (width + 127u) & ~127u;
}

static inline IGU32 igGtRcsFullStencilBytes(IGU32 width, IGU32 height) {
    return igGtRcsFullStencilPitchBytes(width) * ((height + 31u) & ~31u);
}

static inline bool igGtRcsFullAnyStencilClear(const IgGtFullRenderRequest *req) {
    if ((req->flags & IGGT_FULL_FLAG_STENCIL_ENABLE) == 0u) return false;
    if ((req->flags & IGGT_FULL_FLAG_STENCIL_CLEAR) != 0u) return true;
    for (IGU32 d = 0u; d < req->drawCount && d < IGGT_FULL_MAX_DRAWS; ++d)
        if ((req->draws[d].drawFlags & IGGT_FULL_DRAW_CLEAR_STENCIL) != 0u) return true;
    return false;
}

static inline bool igGtRcsFullValidateRenderRequest(const IgGtFullRenderRequest *req,
                                                    const IGU32 *codeHeapDwords)
{
    if (!req) return false;
    if (req->width == 0u || req->width > IGGT_FULL_MAX_COLOR_DIM ||
        req->height == 0u || req->height > IGGT_FULL_MAX_COLOR_DIM)
        return false;
    if (req->loadAction != IGGT_LOAD_ACTION_CLEAR && req->loadAction != IGGT_LOAD_ACTION_LOAD)
        return false;
    const IGU32 allowedFlags = IGGT_RENDER_FLAG_RELEASE_AFTER | IGGT_RENDER_FLAG_DEPTH_ENABLE |
                               IGGT_HIGHRES_FLAG_PRESENT_SCANOUT | IGGT_HIGHRES_FLAG_PRESENT_LINEAR |
                               IGGT_FULL_FLAG_READBACK_COLOR | IGGT_FULL_FLAG_FLUSH_TEX |
                               IGGT_FULL_FLAG_FLUSH_CODE | IGGT_FULL_FLAG_GPU_CLEAR |
                               IGGT_FULL_FLAG_TEX_EXTENDED | IGGT_FULL_FLAG_CLEAR_F32 |
                               IGGT_FULL_FLAG_RT1_ENABLE | IGGT_FULL_FLAG_RT1_CLEAR |
                               IGGT_FULL_FLAG_STENCIL_ENABLE | IGGT_FULL_FLAG_STENCIL_CLEAR |
                               IGGT_FULL_FLAG_READBACK_RT1 | IGGT_FULL_FLAG_RT_TILEY |
                               IGGT_FULL_FLAG_RT1_TILEY | IGGT_FULL_FLAG_HIGH_AUX | IGGT_FULL_FLAG_POOL_COLOR |
                               IGGT_FULL_FLAG_RESIDENT_COLOR;
    if ((req->flags & ~allowedFlags) != 0u) return false;
    if ((req->flags & IGGT_FULL_FLAG_CLEAR_F32) != 0u) {
        for (IGU32 c = 0u; c < 4u; ++c)
            if (!igGtRcsF32BitsFinite(req->clearColorRgbaBits[c])) return false;
    }
    const bool depthEnabled = (req->flags & IGGT_RENDER_FLAG_DEPTH_ENABLE) != 0u;
    const bool texExtended = (req->flags & IGGT_FULL_FLAG_TEX_EXTENDED) != 0u;
    const bool rt1Enabled = (req->flags & IGGT_FULL_FLAG_RT1_ENABLE) != 0u;
    const bool rt1Clear = (req->flags & IGGT_FULL_FLAG_RT1_CLEAR) != 0u;
    const bool readbackRt1 = (req->flags & IGGT_FULL_FLAG_READBACK_RT1) != 0u;
    const bool stencilEnabled = (req->flags & IGGT_FULL_FLAG_STENCIL_ENABLE) != 0u;
    const bool stencilClear = (req->flags & IGGT_FULL_FLAG_STENCIL_CLEAR) != 0u;
    const bool wantPresent = (req->flags & IGGT_HIGHRES_FLAG_PRESENT_SCANOUT) != 0u;
    const bool rtTileY = (req->flags & IGGT_FULL_FLAG_RT_TILEY) != 0u;
    const bool rt1TileY = (req->flags & IGGT_FULL_FLAG_RT1_TILEY) != 0u;
    const bool highAux=(req->flags & IGGT_FULL_FLAG_HIGH_AUX)!=0u;
    if (highAux && (wantPresent || texExtended || req->width>IGGT_FULL_MAX_WIDTH ||
                    req->height>IGGT_FULL_MAX_TALL_HEIGHT || req->texBaseOffset!=IGGT_FULL_LARGE_TEX_OFFSET ||
                    req->texPoolBytesOverride>IGGT_FULL_HIGH_TEX_BYTES)) return false;
    if (depthEnabled && (texExtended || rt1Enabled)) return false;
    if (rt1Clear && (!rt1Enabled || wantPresent)) return false;
    if (readbackRt1 && !rt1Enabled) return false;
    if (rt1TileY && !rt1Enabled) return false;
    if (stencilClear && !stencilEnabled) return false;
    if ((rt1Enabled || stencilEnabled) && texExtended && !req->texBaseOffset) return false;
    const bool residentColor=(req->flags&IGGT_FULL_FLAG_RESIDENT_COLOR)!=0u;
    const bool poolColor=(req->flags & IGGT_FULL_FLAG_POOL_COLOR)!=0u;
    if (residentColor && !poolColor) return false;
    if (poolColor && (wantPresent || texExtended || !req->drawCount ||
                      req->texBaseOffset!=IGGT_FULL_LARGE_TEX_OFFSET || (req->texPoolBytesOverride&4095u) ||
                      !req->rtPitchBytes || (req->rtPitchBytes&127u) ||
                      (req->loadAction==IGGT_LOAD_ACTION_CLEAR && !(req->flags&IGGT_FULL_FLAG_GPU_CLEAR)))) return false;
    if (!rtTileY && ((!poolColor && req->rtPitchBytes != 0u) || req->rtSurfMeta != 0u)) return false;
    if (!rt1TileY && (req->rt1PitchBytes != 0u || req->rt1SurfMeta != 0u)) return false;

    const IGU32 rtBpp = igGtRcsFullSurfaceBpp(req->colorFormat);
    const IGU32 rtPitch = ((rtTileY || poolColor) && req->rtPitchBytes)
        ? req->rtPitchBytes
        : igGtRcsFullRtPitchBytes(req->width, req->colorFormat);
    if (!rtBpp || !rtPitch || rtPitch > 16384u || rtPitch < req->width * rtBpp) return false;
    if (rtTileY && (rtPitch & 127u) != 0u) return false;
    const bool rtMetaOk = rtTileY && ((req->rtSurfMeta & 0x80000000u) != 0u);
    const IGU32 rtLod = rtMetaOk ? (req->rtSurfMeta & 0xFu) : 0u;
    const IGU32 rtMipCntM1 = rtMetaOk ? ((req->rtSurfMeta >> 16) & 0xFu) : 0u;
    const IGU32 rtValign = rtMetaOk ? ((req->rtSurfMeta >> 14) & 3u) : 1u;
    if (rtLod > 14u || rtMipCntM1 > 14u || (wantPresent && rtLod > 0u)) return false;
    if (rtTileY && req->loadAction == IGGT_LOAD_ACTION_CLEAR && (req->flags & IGGT_FULL_FLAG_GPU_CLEAR) == 0u)
        return false; // TileY clear must use GPU clear quad (not linear CPU loop)
    const IGU32 rtTotalMips = (rtMipCntM1 + 1u > rtLod + 1u) ? (rtMipCntM1 + 1u) : (rtLod + 1u);
    const IGU32 rtTotalRows = rtTileY
        ? igGtGen12TileYMipTotalRows(req->height, rtTotalMips, rtValign)
        : req->height;
    const IGU32 effRtW = (req->width >> rtLod) ? (req->width >> rtLod) : 1u;
    const IGU32 effRtH = (req->height >> rtLod) ? (req->height >> rtLod) : 1u;
    const IGU64 colorBytesRaw = static_cast<IGU64>(rtTotalRows) * rtPitch;
    const bool allowLargeColor = (!depthEnabled && !rt1Enabled);
    if (!highAux && !allowLargeColor && (req->width > IGGT_FULL_MAX_WIDTH || req->height > IGGT_FULL_MAX_HEIGHT)) return false;
    if (wantPresent && (req->width > IGGT_FULL_MAX_WIDTH || req->height > IGGT_FULL_MAX_TALL_HEIGHT)) return false;
    // Present-only (0-draw LOAD + PRESENT_SCANOUT) never touches DEPTH or TEX, so full-screen
    // 1920x1080 RGBA16Float (15.82 MiB) can stream straight through COLOR+DEPTH+TEX without CPU f16 conversion!
    const bool presentOnlyHdrPool = (req->drawCount == 0u) &&
                                    (req->loadAction == IGGT_LOAD_ACTION_LOAD) &&
                                    wantPresent &&
                                    !depthEnabled && !rt1Enabled && !stencilEnabled &&
                                    !texExtended && req->texBaseOffset == 0u &&
                                    (req->flags & IGGT_FULL_FLAG_FLUSH_TEX) == 0u &&
                                    req->flushTexBytes == 0u;
    const IGU32 colorLimit = (presentOnlyHdrPool || highAux)
        ? IGGT_FULL_DATA_OFFSET
        : (allowLargeColor ? IGGT_FULL_TEX_OFFSET : IGGT_FULL_COLOR_BYTES);
    if (colorBytesRaw > colorLimit) return false;
    if (poolColor) {
        const IGU32 cap=highAux ? IGGT_FULL_HIGH_TEX_BYTES : IGGT_FULL_LARGE_TEX_BYTES;
        const IGU32 begin=residentColor ? req->residentColorOffset : req->texPoolBytesOverride;
        if (rtLod || rtMipCntM1 || (begin&4095u) || begin>=cap || colorBytesRaw>cap-begin) return false;
        if (residentColor && (rtTileY || begin+colorBytesRaw>req->texPoolBytesOverride ||
            (req->flushTexBytes && req->flushTexOffset<begin+colorBytesRaw &&
             static_cast<IGU64>(req->flushTexOffset)+req->flushTexBytes>begin))) return false;
    }
    auto overlapsColor=[&](IGU32 off,IGU32 pitch,IGU32 rows) {
        return residentColor && off<req->residentColorOffset+colorBytesRaw &&
               off+static_cast<IGU64>(pitch)*rows>req->residentColorOffset;
    };

    const IGU32 colorAlignedEnd = static_cast<IGU32>((colorBytesRaw + 4095ull) & ~4095ull);
    // With no depth/RT1 the unused pages between RT0 and DEPTH are available
    // to a custom texture/stencil pool. The legacy fixed layouts stay unchanged.
    IGU32 reservedDepthEnd = colorAlignedEnd;
    if (texExtended && req->texBaseOffset == 0u && reservedDepthEnd > IGGT_FULL_TEX_EXT_OFFSET)
        return false;
    if (depthEnabled) {
        const IGU32 dPitch = (req->width <= 1920u) ? IGGT_FULL_PITCH_BYTES : ((req->width * 4u + 127u) & ~127u);
        const IGU64 dBytes = static_cast<IGU64>((req->height + 31u) & ~31u) * dPitch;
        if (dBytes > (highAux ? IGGT_FULL_HIGH_AUX_BYTES : IGGT_FULL_DEPTH_BYTES)) return false;
        if (!highAux) reservedDepthEnd = IGGT_FULL_DEPTH_OFFSET + static_cast<IGU32>(dBytes);
    }
    if (rt1Enabled) {
        const IGU32 rt1EffFmtV = req->rt1Format ? req->rt1Format : IGGT_SURF_FMT_RG16_FLOAT;
        const IGU32 rt1BppV = igGtRcsFullSurfaceBpp(rt1EffFmtV);
        const IGU32 rt1Pitch = (rt1TileY && req->rt1PitchBytes)
            ? req->rt1PitchBytes
            : igGtRcsFullRt1PitchBytes(req->width, req->rt1Format);
        if (!rt1BppV || !rt1Pitch || rt1Pitch > 16384u || rt1Pitch < req->width * rt1BppV) return false;
        if (rt1TileY && (rt1Pitch & 127u) != 0u) return false;
        const bool rt1MetaOk = rt1TileY && ((req->rt1SurfMeta & 0x80000000u) != 0u);
        const IGU32 rt1Lod = rt1MetaOk ? (req->rt1SurfMeta & 0xFu) : 0u;
        const IGU32 rt1MipCntM1 = rt1MetaOk ? ((req->rt1SurfMeta >> 16) & 0xFu) : 0u;
        const IGU32 rt1Valign = rt1MetaOk ? ((req->rt1SurfMeta >> 14) & 3u) : 1u;
        if (rt1Lod > 14u || rt1MipCntM1 > 14u) return false;
        const IGU32 rt1TotalMips = (rt1MipCntM1 + 1u > rt1Lod + 1u) ? (rt1MipCntM1 + 1u) : (rt1Lod + 1u);
        const IGU32 rt1Rows = rt1TileY
            ? igGtGen12TileYMipTotalRows(req->height, rt1TotalMips, rt1Valign)
            : req->height;
        const IGU64 rt1Bytes = (static_cast<IGU64>(rt1Rows) * rt1Pitch + 4095ull) & ~4095ull;
        if (!rt1Bytes || rt1Bytes > (highAux ? IGGT_FULL_HIGH_AUX_BYTES : IGGT_FULL_DEPTH_BYTES)) return false;
        if (!highAux) reservedDepthEnd = IGGT_FULL_DEPTH_OFFSET + static_cast<IGU32>(rt1Bytes);
        if (rt1Clear) {
            for (IGU32 c = 0u; c < 4u; ++c)
                if (!igGtRcsF32BitsFinite(req->clearRt1RgbaBits[c])) return false;
        }
    }
    if (stencilEnabled) {
        const IGU32 sPitch = igGtRcsFullStencilPitchBytes(req->width);
        const IGU64 sBytes = igGtRcsFullStencilBytes(req->width, req->height);
        if (!sPitch || !sBytes || (req->stencilOffset & 4095u) != 0u) return false;
        if (highAux) {
            if (req->stencilOffset!=IGGT_FULL_HIGH_STENCIL_OFFSET || sBytes>IGGT_FULL_HIGH_STENCIL_BYTES) return false;
        } else {
            if (req->stencilOffset < reservedDepthEnd || req->stencilOffset > IGGT_FULL_DATA_OFFSET ||
                sBytes > IGGT_FULL_DATA_OFFSET - req->stencilOffset) return false;
            reservedDepthEnd = req->stencilOffset + static_cast<IGU32>(sBytes);
        }
    }

    IGU32 texPoolOff = texExtended ? IGGT_FULL_TEX_EXT_OFFSET : IGGT_FULL_TEX_OFFSET;
    IGU32 texPoolBytes = texExtended ? IGGT_FULL_TEX_EXT_BYTES : IGGT_FULL_TEX_BYTES;
    if (req->texBaseOffset == IGGT_FULL_LARGE_TEX_OFFSET) {
        if (!req->texPoolBytesOverride || req->texPoolBytesOverride>IGGT_FULL_LARGE_TEX_BYTES) return false;
        texPoolBytes=req->texPoolBytesOverride;
    } else if (req->texBaseOffset != 0u) {
        if ((req->texBaseOffset & 4095u) != 0u || req->texBaseOffset < reservedDepthEnd ||
            req->texBaseOffset > IGGT_FULL_DATA_OFFSET ||
            req->texPoolBytesOverride > IGGT_FULL_DATA_OFFSET - req->texBaseOffset)
            return false;
        texPoolOff = req->texBaseOffset;
        texPoolBytes = req->texPoolBytesOverride;
    } else if (reservedDepthEnd > texPoolOff) {
        if (reservedDepthEnd > IGGT_FULL_DATA_OFFSET) return false;
        texPoolOff = reservedDepthEnd;
        texPoolBytes = IGGT_FULL_DATA_OFFSET - reservedDepthEnd;
    }
    const bool extTexRange = texExtended || (req->texBaseOffset != 0u);
    const bool largeTextures=req->texBaseOffset==IGGT_FULL_LARGE_TEX_OFFSET;
    const IGU32 maxTexW = largeTextures ? 16384u : (extTexRange ? IGGT_FULL_EXT_TEX_DIM : IGGT_FULL_MAX_TEX_DIM);
    const IGU32 maxTexH = largeTextures ? 16384u : (extTexRange ? IGGT_FULL_EXT_TEX_DIM : IGGT_FULL_MAX_TEX_DIM);
    if (depthEnabled && !igGtRcsF32BitsInRange(req->clearDepthBits, false, 0)) return false;
    if ((req->flags & IGGT_HIGHRES_FLAG_PRESENT_SCANOUT) != 0u) {
        if ((req->presentX & 15u) != 0u || req->presentWidth == 0u || req->presentWidth > 1920u ||
            req->presentHeight == 0u || req->presentHeight > 1080u)
            return false;
    }
    if (req->flushVertBytes > IGGT_FULL_DATA_BYTES || (req->flushVertBytes & 31u) != 0u) return false;
    if (req->flushTexOffset > texPoolBytes || req->flushTexBytes > texPoolBytes - req->flushTexOffset)
        return false;
    if (req->flushCodeOffset > IGGT_FULL_CODE_BYTES || req->flushCodeBytes > IGGT_FULL_CODE_BYTES - req->flushCodeOffset)
        return false;
    const bool presentOnly = (req->drawCount == 0u) &&
                             (req->loadAction == IGGT_LOAD_ACTION_LOAD) &&
                             ((req->flags & IGGT_HIGHRES_FLAG_PRESENT_SCANOUT) != 0u);
    const bool clearOnlyPass = (req->drawCount == 0u) &&
                               (req->loadAction == IGGT_LOAD_ACTION_CLEAR) &&
                               ((req->flags & IGGT_FULL_FLAG_GPU_CLEAR) != 0u) &&
                               !wantPresent;
    if ((!presentOnly && !clearOnlyPass && req->drawCount == 0u) || req->drawCount > IGGT_FULL_MAX_DRAWS) return false;

    const IGU32 allowedDrawFlags = IGGT_FULL_DRAW_CUSTOM_VS | IGGT_FULL_DRAW_CUSTOM_PS |
                                   IGGT_FULL_DRAW_VS_EXTRA_UNIFORMS | IGGT_FULL_DRAW_PS_PUSH_CONSTANTS |
                                   IGGT_FULL_DRAW_PS_EXTRA_CONSTANTS | IGGT_FULL_DRAW_USE_TEX |
                                   IGGT_FULL_DRAW_RT_READ | IGGT_FULL_DRAW_PS_SIMD16 |
                                   IGGT_FULL_DRAW_PS_KILLS | IGGT_FULL_DRAW_PS_HAS_UAV |
                                   IGGT_FULL_DRAW_RAW_VIEWPORT | IGGT_FULL_DRAW_PS_NATIVE_BTI |
                                   IGGT_FULL_DRAW_NO_PS;
    const IGU32 stencilClearFlags = IGGT_FULL_DRAW_CLEAR_STENCIL | (0xFFu << IGGT_FULL_DRAW_CLEAR_STENCIL_SHIFT);
    for (IGU32 d = 0u; d < req->drawCount; ++d) {
        const IgGtFullDrawCmd &cmd = req->draws[d];
        const bool drawClearsStencil = stencilEnabled && (cmd.drawFlags & IGGT_FULL_DRAW_CLEAR_STENCIL) != 0u;
        if ((cmd.drawFlags & ~(allowedDrawFlags | (drawClearsStencil ? stencilClearFlags : 0u))) != 0u) return false;
        if (cmd.topology < IGGT_TOPO_POINTLIST || cmd.topology > IGGT_TOPO_TRIFAN) return false;
        const IGU32 minVerts = (cmd.topology == IGGT_TOPO_POINTLIST) ? 1u :
                               ((cmd.topology == IGGT_TOPO_LINELIST || cmd.topology == IGGT_TOPO_LINESTRIP) ? 2u : 3u);
        if (cmd.vertexCount < minVerts || cmd.vertexStart >= IGGT_FULL_MAX_VERTICES ||
            cmd.vertexCount > IGGT_FULL_MAX_VERTICES - cmd.vertexStart)
            return false;
        if (cmd.cullMode > IGGT_CULL_BACK || cmd.frontWinding > 1u || cmd.fillMode > IGGT_FILL_WIREFRAME)
            return false;
        if (cmd.depthTestEnable > 1u || cmd.depthWriteEnable > 1u || cmd.depthCompareOp > 7u || cmd.depthClamp > 1u)
            return false;
        if ((cmd.depthTestEnable || cmd.depthWriteEnable) && !depthEnabled) return false;
        if (!igGtRcsF32BitsFinite(cmd.depthBiasBits) ||
            !igGtRcsF32BitsFinite(cmd.depthSlopeBiasBits) ||
            !igGtRcsF32BitsFinite(cmd.depthBiasClampBits))
            return false;
        if (cmd.blendEnable > 1u || cmd.colorWriteDisableMask > 0xFu) return false;
        if (cmd.blendEnable) {
            if (!igGtRcsFullBlendFactorValid(cmd.srcColorFactor) || !igGtRcsFullBlendFactorValid(cmd.dstColorFactor) ||
                !igGtRcsFullBlendFactorValid(cmd.srcAlphaFactor) || !igGtRcsFullBlendFactorValid(cmd.dstAlphaFactor) ||
                cmd.colorBlendOp > 4u || cmd.alphaBlendOp > 4u)
                return false;
            for (IGU32 c = 0u; c < 4u; ++c)
                if (!igGtRcsF32BitsFinite(cmd.blendConstRgbaBits[c])) return false;
        }
        if (cmd.rt1BlendEnable > 1u || cmd.rt1ColorWriteDisableMask > 0xFu) return false;
        if (cmd.rt1BlendEnable) {
            if (!igGtRcsFullBlendFactorValid(cmd.rt1SrcColorFactor) || !igGtRcsFullBlendFactorValid(cmd.rt1DstColorFactor) ||
                !igGtRcsFullBlendFactorValid(cmd.rt1SrcAlphaFactor) || !igGtRcsFullBlendFactorValid(cmd.rt1DstAlphaFactor) ||
                cmd.rt1ColorBlendOp > 4u || cmd.rt1AlphaBlendOp > 4u)
                return false;
        }
        if (cmd.sbeAttrs > 16u || cmd.vsConstGrfs > 32u || cmd.psConstGrfs > 16u ||
            cmd.psComputedDepthMode > 3u) return false;
        if (cmd.psComputedDepthMode != 0u && !depthEnabled) return false;
        if ((cmd.drawFlags & IGGT_FULL_DRAW_PS_PUSH_CONSTANTS) == 0u && cmd.psConstGrfs != 0u) return false;
        if (cmd.vsConstGrfs > 2u && (cmd.drawFlags & IGGT_FULL_DRAW_CUSTOM_VS) == 0u) return false;
        if (cmd.customViewport > 1u) return false;
        const bool rawVp = (cmd.drawFlags & IGGT_FULL_DRAW_RAW_VIEWPORT) != 0u;
        if (rawVp && !cmd.customViewport) return false;
        if (cmd.customViewport) {
            if (!igGtRcsF32BitsInRange(cmd.vpMinDepthBits, false, 0) ||
                !igGtRcsF32BitsInRange(cmd.vpMaxDepthBits, false, 0) ||
                !igGtRcsF32BitsFinite(cmd.vpScaleZBits) ||
                !igGtRcsF32BitsFinite(cmd.vpTransZBits))
                return false;
            if (rawVp) {
                if (!igGtRcsF32BitsFinite(cmd.vpScaleXBits) ||
                    !igGtRcsF32BitsFinite(cmd.vpScaleYBits) ||
                    !igGtRcsF32BitsFinite(cmd.vpTransXBits) ||
                    !igGtRcsF32BitsFinite(cmd.vpTransYBits))
                    return false;
            } else {
                if (cmd.vpWidth == 0u || cmd.vpHeight == 0u ||
                    cmd.vpOriginX >= effRtW || cmd.vpWidth > effRtW - cmd.vpOriginX ||
                    cmd.vpOriginY >= effRtH || cmd.vpHeight > effRtH - cmd.vpOriginY)
                    return false;
            }
        }
        if (cmd.scissorEnable > 1u) return false;
        if (cmd.scissorEnable) {
            if (cmd.scissorMinX > cmd.scissorMaxX || cmd.scissorMaxX >= effRtW ||
                cmd.scissorMinY > cmd.scissorMaxY || cmd.scissorMaxY >= effRtH)
                return false;
        }
        if ((cmd.samplerFilter != IGGT_FILTER_NEAREST && cmd.samplerFilter != IGGT_FILTER_LINEAR) ||
            !igGtRcsFullAddrModeValid(cmd.samplerAddrMode) ||
            !igGtRcsFullSamplerFlagsValid(cmd.samplerFlags, false))
            return false;
        const bool customVs = (cmd.drawFlags & IGGT_FULL_DRAW_CUSTOM_VS) != 0u;
        const bool customPs = (cmd.drawFlags & IGGT_FULL_DRAW_CUSTOM_PS) != 0u;
        const bool useTex = (cmd.drawFlags & IGGT_FULL_DRAW_USE_TEX) != 0u;
        if ((cmd.drawFlags & IGGT_FULL_DRAW_NO_PS) != 0u &&
            (customPs || useTex || !customVs || (cmd.drawFlags & IGGT_FULL_DRAW_RT_READ) != 0u ||
             cmd.psSamplerRawCount != 0u || cmd.psScratchExp != 0u))
            return false;
        if (customVs) {
            if (!igGtRcsFullValidateShader(codeHeapDwords, cmd.vsCodeOffset, cmd.vsCodeBytes)) return false;
        } else if ((cmd.drawFlags & IGGT_FULL_DRAW_VS_EXTRA_UNIFORMS) != 0u) {
            return false; // Built-in MVP VS expects 2 push GRFs, not 4.
        }
        if (customPs) {
            if (!igGtRcsFullValidateShader(codeHeapDwords, cmd.psCodeOffset, cmd.psCodeBytes)) return false;
        } else {
            if (cmd.psMode > IGGT_PS_MODE_LIT_TEXTURE_2D) return false;
            if ((cmd.drawFlags & (IGGT_FULL_DRAW_PS_PUSH_CONSTANTS | IGGT_FULL_DRAW_PS_SIMD16 |
                                  IGGT_FULL_DRAW_PS_KILLS | IGGT_FULL_DRAW_PS_HAS_UAV |
                                  IGGT_FULL_DRAW_PS_NATIVE_BTI)) != 0u ||
                cmd.psComputedDepthMode != 0u) return false;
            if ((cmd.psMode == IGGT_PS_MODE_TEXTURE_2D || cmd.psMode == IGGT_PS_MODE_LIT_TEXTURE_2D) && !useTex)
                return false;
        }
        if (useTex) {
            const IGU32 texBpp = igGtRcsFullSurfaceBpp(cmd.texFormat);
            const bool tex1dArr = (cmd.samplerFlags & IGGT_SAMPLER_FLAG_1D_ARRAY) != 0u;
            const bool texTileY = (cmd.samplerFlags & IGGT_SAMPLER_FLAG_TILEY) != 0u;
            const bool tex3d    = (cmd.samplerFlags & IGGT_SAMPLER_FLAG_3D) != 0u;
            const IGU32 limTexW = tex1dArr ? 16384u : maxTexW;
            const IGU32 limTexP = (largeTextures || tex1dArr) ? 65536u : 16384u;
            const IGU32 pitchMask = texTileY ? 127u : 63u;
            const IGU32 offMask   = texTileY ? 4095u : 63u;
            const IGU32 texRows = igGtRcsFullSurfTotalRows(cmd.texHeight, cmd.texSurfMeta, cmd.texQPitch, texTileY, tex3d);
            if (!texBpp || cmd.texWidth == 0u || cmd.texWidth > limTexW ||
                cmd.texHeight == 0u || cmd.texHeight > maxTexH ||
                cmd.texPitchBytes < cmd.texWidth * texBpp || (cmd.texPitchBytes & pitchMask) != 0u ||
                cmd.texPitchBytes > limTexP || (cmd.texOffset & offMask) != 0u ||
                cmd.texOffset > texPoolBytes || overlapsColor(cmd.texOffset,cmd.texPitchBytes,texRows) ||
                static_cast<IGU64>(cmd.texPitchBytes) * texRows > texPoolBytes - cmd.texOffset)
                return false;
        }
        for (IGU32 et = 0u; et < 15u; ++et) {
            const IgGtFullExtraTex &ex = cmd.extraTex[et];
            if (ex.enabled > 1u) return false;
            if (!igGtRcsFullSamplerFlagsValid(ex.samplerFlags, true)) return false;
            const bool sampOverride = (ex.samplerFlags & IGGT_SAMPLER_FLAG_OVERRIDE) != 0u;
            if (!ex.enabled) {
                if (sampOverride) {
                    if (!customPs) return false;
                    if ((ex.samplerFilter != IGGT_FILTER_NEAREST && ex.samplerFilter != IGGT_FILTER_LINEAR) ||
                        !igGtRcsFullAddrModeValid(ex.samplerAddrMode))
                        return false;
                }
                continue;
            }
            if (!customPs) return false;
            if ((ex.samplerFilter != IGGT_FILTER_NEAREST && ex.samplerFilter != IGGT_FILTER_LINEAR) ||
                !igGtRcsFullAddrModeValid(ex.samplerAddrMode))
                return false;
            const IGU32 exBpp = igGtRcsFullSurfaceBpp(ex.texFormat);
            const bool ex1dArr = (ex.samplerFlags & IGGT_SAMPLER_FLAG_1D_ARRAY) != 0u;
            const bool exTileY = (ex.samplerFlags & IGGT_SAMPLER_FLAG_TILEY) != 0u;
            const bool ex3d    = (ex.samplerFlags & IGGT_SAMPLER_FLAG_3D) != 0u;
            const IGU32 limExW = ex1dArr ? 16384u : maxTexW;
            const IGU32 limExP = (largeTextures || ex1dArr) ? 65536u : 16384u;
            const IGU32 exPitchMask = exTileY ? 127u : 63u;
            const IGU32 exOffMask   = exTileY ? 4095u : 63u;
            const IGU32 exRows = igGtRcsFullSurfTotalRows(ex.texHeight, ex.texSurfMeta, ex.texQPitch, exTileY, ex3d);
            if (!exBpp || ex.texWidth == 0u || ex.texWidth > limExW ||
                ex.texHeight == 0u || ex.texHeight > maxTexH ||
                ex.texPitchBytes < ex.texWidth * exBpp || (ex.texPitchBytes & exPitchMask) != 0u ||
                ex.texPitchBytes > limExP || (ex.texOffset & exOffMask) != 0u ||
                ex.texOffset > texPoolBytes || overlapsColor(ex.texOffset,ex.texPitchBytes,exRows) ||
                static_cast<IGU64>(ex.texPitchBytes) * exRows > texPoolBytes - ex.texOffset)
                return false;
        }
        if (cmd.psSamplerRawCount > 16u || cmd.psScratchExp > 4u || cmd.texBti >= 63u) return false;
        for (IGU32 et = 0u; et < 15u; ++et) if (cmd.extraTexBti[et] >= 63u) return false;
        for (IGU32 pb = 0u; pb < 8u; ++pb) {
            if (cmd.psBufBti[pb] >= 63u) return false;
            if (!cmd.psBufs[pb].gpuVa && !cmd.psBufs[pb].bytes) continue;
            if (!customPs || cmd.psBufs[pb].gpuVa < IG_GTFM_DATA_VA ||
                cmd.psBufs[pb].gpuVa >= IG_GTFM_DATA_VA + IGGT_FULL_DATA_BYTES ||
                cmd.psBufs[pb].bytes < 4u ||
                cmd.psBufs[pb].bytes > (IG_GTFM_DATA_VA + IGGT_FULL_DATA_BYTES) - cmd.psBufs[pb].gpuVa)
                return false;
        }
        for (IGU32 i = 0u; i < 16u; ++i) {
            if (!customVs && !igGtRcsF32BitsFinite(cmd.vsMvpBits[i])) return false;
            if (!customVs && (cmd.drawFlags & IGGT_FULL_DRAW_VS_EXTRA_UNIFORMS) != 0u &&
                !igGtRcsF32BitsFinite(cmd.vsParamsBits[i]))
                return false;
            if (!customPs && (cmd.drawFlags & IGGT_FULL_DRAW_PS_PUSH_CONSTANTS) != 0u &&
                !igGtRcsF32BitsFinite(cmd.psParamsBits[i]))
                return false;
        }
    }
    return true;
}

static inline bool igGtRcsFullWriteRenderImage(IGU32 *basePool, IGU32 baseBytes,
                                               IGU32 *arena, IGU32 arenaBytes,
                                               const IgGtFullRenderRequest *req,
                                               const IgGtRcsScanoutPresentSpec *present,
                                               IGU32 sequence, IGU32 l3Allocation,
                                               IGU32 *outBatchDwords)
{
    if (outBatchDwords) *outBatchDwords = 0u;
    if (!basePool || baseBytes < IG_GTHR_BASE_BYTES ||
        !arena || arenaBytes < IGGT_FULL_ARENA_BYTES ||
        !sequence || !igGtRcsTriangleL3Ready(l3Allocation))
        return false;
    const IGU32 *codeHeap = arena + IGGT_FULL_CODE_OFFSET / sizeof(IGU32);
    if (!igGtRcsFullValidateRenderRequest(req, codeHeap)) return false;

    const bool doPresent = (req->flags & IGGT_HIGHRES_FLAG_PRESENT_SCANOUT) != 0u;
    if (doPresent) {
        if (!present || !present->dstGpuAddr || (present->dstGpuAddr & 63ull) != 0ull ||
            present->dstPitchBytes < present->dstWidth * 4u || (present->dstPitchBytes & 63u) != 0u ||
            present->dstWidth == 0u || present->dstWidth > 1920u ||
            present->dstHeight == 0u || present->dstHeight > 1080u)
            return false;
    }

    auto *arenaBytesPtr = reinterpret_cast<unsigned char *>(arena);
    auto arenaDw = [&](IGU32 off) -> IGU32 * { return arena + off / sizeof(IGU32); };
    auto zeroDw = [](IGU32 *p, IGU32 n) { for (IGU32 i = 0u; i < n; ++i) p[i] = 0u; };

    // Zero only the 4 fence checkpoint dwords (16B vs 4096B of UC pool!) + 256B DYN header (CC + CPS + 64B border color @ +0x80).
    basePool[(IG_GTRT_FENCE_VA + IG_GTRT_FLUSH_MARKER) / 4u] = 0u;
    basePool[(IG_GTRT_FENCE_VA + IG_GTRT_ENTRY_MARKER) / 4u] = 0u;
    basePool[(IG_GTRT_FENCE_VA + IG_GTRT_STATE_MARKER) / 4u] = 0u;
    basePool[IG_GTRT_FENCE_VA / 4u + 1u] = 0u;
    zeroDw(arenaDw(IGGT_FULL_DYN_OFFSET), 64u);

    // Install built-in verified Tiger Lake 12p1 shaders at CODE_OFFSET + 0..0x0FFF.
    unsigned char *codeBytesPtr = arenaBytesPtr + IGGT_FULL_CODE_OFFSET;
    igGtRcsTriangleCopyRecord(codeBytesPtr, IG_GTR3D_MVP_VS_OFFSET, IG_GTR3D_MVP_VS);
    igGtRcsTriangleCopyRecord(codeBytesPtr, IG_GTR3D_RGB_PS_OFFSET, IG_GTRT_RGB_PS);
    igGtRcsTriangleCopyRecord(codeBytesPtr, IG_GTR3D_TEX_PS_OFFSET, IG_GTR3D_TEX_PS);
    igGtRcsTriangleCopyRecord(codeBytesPtr, IG_GTR3D_LIT_TEX_PS_OFFSET, IG_GTR3D_LIT_TEX_PS);

    const bool depthEnabled = (req->flags & IGGT_RENDER_FLAG_DEPTH_ENABLE) != 0u;
    const bool rt1Enabled = (req->flags & IGGT_FULL_FLAG_RT1_ENABLE) != 0u;
    const bool rt1Clear = rt1Enabled && ((req->flags & IGGT_FULL_FLAG_RT1_CLEAR) != 0u);
    const bool stencilEnabled = (req->flags & IGGT_FULL_FLAG_STENCIL_ENABLE) != 0u;
    const bool stencilClear = stencilEnabled && ((req->flags & IGGT_FULL_FLAG_STENCIL_CLEAR) != 0u);
    const bool gpuClear = (req->loadAction == IGGT_LOAD_ACTION_CLEAR) &&
                          ((req->flags & IGGT_FULL_FLAG_GPU_CLEAR) != 0u);
    const bool rtTileY = (req->flags & IGGT_FULL_FLAG_RT_TILEY) != 0u;
    const bool rt1TileY = rt1Enabled && ((req->flags & IGGT_FULL_FLAG_RT1_TILEY) != 0u);
    const bool highAux=(req->flags & IGGT_FULL_FLAG_HIGH_AUX)!=0u;
    const IGU32 auxVa=highAux ? IGGT_FULL_HIGH_AUX_VA : IG_GTFM_DEPTH_VA;
    const bool poolColor=(req->flags & IGGT_FULL_FLAG_POOL_COLOR)!=0u;
    const IGU32 colorVa=poolColor ? IGGT_FULL_LARGE_TEX_VA+(igGtFullColorOffset(req)-IGGT_FULL_LARGE_TEX_OFFSET) : IG_GTFM_COLOR_VA;

    const IGU32 rtPitch = ((rtTileY || poolColor) && req->rtPitchBytes)
        ? req->rtPitchBytes
        : igGtRcsFullRtPitchBytes(req->width, req->colorFormat);
    const bool rtMetaOk = rtTileY && ((req->rtSurfMeta & 0x80000000u) != 0u);
    const IGU32 rtLod = rtMetaOk ? (req->rtSurfMeta & 0xFu) : 0u;
    const IGU32 rtMipTail = rtMetaOk ? ((req->rtSurfMeta >> 8) & 0xFu) : 1u;
    const IGU32 rtHalignRaw = rtMetaOk ? ((req->rtSurfMeta >> 12) & 3u) : 1u;
    const IGU32 rtValignRaw = rtMetaOk ? ((req->rtSurfMeta >> 14) & 3u) : 1u;
    const IGU32 rtHalign = rtHalignRaw ? rtHalignRaw : 1u;
    const IGU32 rtValign = rtValignRaw ? rtValignRaw : 1u;
    const IGU32 effRtW = (req->width >> rtLod) ? (req->width >> rtLod) : 1u;
    const IGU32 effRtH = (req->height >> rtLod) ? (req->height >> rtLod) : 1u;

    const IGU32 rt1EffFmt = req->rt1Format ? req->rt1Format : IGGT_SURF_FMT_RG16_FLOAT;
    const IGU32 rt1Pitch = rt1Enabled
        ? ((rt1TileY && req->rt1PitchBytes) ? req->rt1PitchBytes : igGtRcsFullRt1PitchBytes(req->width, rt1EffFmt))
        : 0u;
    const bool rt1MetaOk = rt1TileY && ((req->rt1SurfMeta & 0x80000000u) != 0u);
    const IGU32 rt1Lod = rt1MetaOk ? (req->rt1SurfMeta & 0xFu) : 0u;
    const IGU32 rt1MipTail = rt1MetaOk ? ((req->rt1SurfMeta >> 8) & 0xFu) : 1u;
    const IGU32 rt1HalignRaw = rt1MetaOk ? ((req->rt1SurfMeta >> 12) & 3u) : 1u;
    const IGU32 rt1ValignRaw = rt1MetaOk ? ((req->rt1SurfMeta >> 14) & 3u) : 1u;
    const IGU32 rt1Halign = rt1HalignRaw ? rt1HalignRaw : 1u;
    const IGU32 rt1Valign = rt1ValignRaw ? rt1ValignRaw : 1u;
    const IGU32 stencilPitch = stencilEnabled ? igGtRcsFullStencilPitchBytes(req->width) : 0u;
    const IGU32 depthPitch = (req->width <= 1920u) ? IGGT_FULL_PITCH_BYTES : ((req->width * 4u + 127u) & ~127u);
    // If CPU clear requested (non-GPU clear), clear active rect directly in arena.
    if (req->loadAction == IGGT_LOAD_ACTION_CLEAR && !gpuClear) {
        IGU32 *color = arenaDw(IGGT_FULL_COLOR_OFFSET);
        const IGU32 rowDw = rtPitch / 4u;
        for (IGU32 r = 0u; r < req->height; ++r)
            for (IGU32 c = 0u; c < req->width; ++c)
                color[r * rowDw + c] = req->clearColor;
        if (depthEnabled) {
            IGU32 *depth = arenaDw(igGtFullAuxOffset(req->flags));
            const IGU32 alignedRows = (req->height + 31u) & ~31u;
            const IGU32 depthDw = alignedRows * (depthPitch / 4u);
            for (IGU32 i = 0u; i < depthDw; ++i) depth[i] = req->clearDepthBits;
        }
    }
    // Stencil is cleared by a GPU draw, never by the CPU: stencil lines left in the GPU caches by an
    // earlier pass would otherwise hide a CPU fill.
    const bool anyStencilClear = igGtRcsFullAnyStencilClear(req);

    // Shared identity MVP for Sub-pass 0 clear & Sub-pass 2 live present.
    unsigned char *uniPtr = arenaBytesPtr + IGGT_FULL_UNI_OFFSET;
    unsigned char *dynPtr = arenaBytesPtr + IGGT_FULL_DYN_OFFSET;
    unsigned char *surfPtr = arenaBytesPtr + IGGT_FULL_SURF_OFFSET;
    unsigned char *dataPtr = arenaBytesPtr + IGGT_FULL_DATA_OFFSET;

    const IGU32 identMvp[16] = {
        0x3F800000u, 0u, 0u, 0u, 0u, 0x3F800000u, 0u, 0u,
        0u, 0u, 0x3F800000u, 0u, 0u, 0u, 0u, 0x3F800000u,
    };
    igGtRcsTriangleCopyRecord(uniPtr, IG_GTFM_IDENT_MVP_OFF, identMvp);

    const IGU32 bgra8Unorm = IGGT_SURF_FMT_BGRA8_UNORM;
    const IGU32 rtFormat = igGtRcsFullResolveSurfaceFormat(req->colorFormat);
    const IGU32 rtSurface[16] = {
        (1u << 29) | (rtFormat << 18) | (rtValign << 16) | (rtHalign << 14) | (rtTileY ? (3u << 12) : 0u) | 0x3Fu,
        (1u << 31) | (IG_GTRT_WB_MOCS << 24),
        ((req->height - 1u) << 16) | (req->width - 1u),
        rtPitch - 1u,
        0u, (rtMipTail << 8) | rtLod, 0u,
        (4u << 25) | (5u << 22) | (6u << 19) | (7u << 16),
        colorVa, 0u,
    };
    const IGU32 rt1FormatHw = igGtRcsFullResolveSurfaceFormat(rt1EffFmt);
    const IGU32 rt1Surface[16] = {
        (1u << 29) | (rt1FormatHw << 18) | (rt1Valign << 16) | (rt1Halign << 14) | (rt1TileY ? (3u << 12) : 0u) | 0x3Fu,
        (1u << 31) | (IG_GTRT_WB_MOCS << 24),
        ((req->height - 1u) << 16) | (req->width - 1u),
        rt1Enabled ? (rt1Pitch - 1u) : 0u,
        0u, (rt1MipTail << 8) | rt1Lod, 0u,
        (4u << 25) | (5u << 22) | (6u << 19) | (7u << 16),
        auxVa, 0u,
    };

    // Sub-pass 0 GPU clear state + full-screen quad vertices (RT0: 65528..65531, RT1: 65532..65535).
    if (gpuClear || rt1Clear || anyStencilClear) {
        const IGU32 cSfClip[16] = {
            igGtRcsSmallU32ToF32Bits(effRtW, true, false),
            igGtRcsSmallU32ToF32Bits(effRtH, true, true),
            0x3F800000u,
            igGtRcsViewportTranslateBits(0u, effRtW),
            igGtRcsViewportTranslateBits(0u, effRtH),
            0u,
            0u, 0u, 0xBF800000u, 0x3F800000u, 0xBF800000u, 0x3F800000u,
            0u, igGtRcsSmallU32ToF32Bits(effRtW - 1u, false, false),
            0u, igGtRcsSmallU32ToF32Bits(effRtH - 1u, false, false),
        };
        const IGU32 cCcVp[2] = {0u, 0x3F800000u};
        const IGU32 cScissor[2] = {0u, ((effRtH - 1u) << 16) | (effRtW - 1u)};
        const IGU32 cBlend[3] = {0u, 0u, (2u << 2) | (1u << 1) | 1u};
        igGtRcsTriangleCopyRecord(dynPtr, IG_GTFM_CLR_SFCLIP_OFF, cSfClip);
        igGtRcsTriangleCopyRecord(dynPtr, IG_GTFM_CLR_CCVP_OFF, cCcVp);
        igGtRcsTriangleCopyRecord(dynPtr, IG_GTFM_CLR_SCISSOR_OFF, cScissor);
        igGtRcsTriangleCopyRecord(dynPtr, IG_GTFM_CLR_BLEND_OFF, cBlend);
    }
    if (gpuClear || anyStencilClear) {
        igGtRcsTriangleCopyRecord(surfPtr, IG_GTFM_CLR_SURF_BASE, rtSurface);
        const IGU32 clrBti[2] = {IG_GTFM_CLR_SURF_BASE, 0u};
        igGtRcsTriangleCopyRecord(surfPtr, IG_GTFM_CLR_SURF_BASE + 128u, clrBti);

        // Exact linear RGBA binary32 floats (when IGGT_FULL_FLAG_CLEAR_F32) or BGRA8 -> f32 fallback.
        const bool useF32Clear = (req->flags & IGGT_FULL_FLAG_CLEAR_F32) != 0u;
        const IGU32 rBits = useF32Clear ? req->clearColorRgbaBits[0] : igGtRcsU8UnormToF32Bits((req->clearColor >> 16) & 0xFFu);
        const IGU32 gBits = useF32Clear ? req->clearColorRgbaBits[1] : igGtRcsU8UnormToF32Bits((req->clearColor >> 8) & 0xFFu);
        const IGU32 bBits = useF32Clear ? req->clearColorRgbaBits[2] : igGtRcsU8UnormToF32Bits(req->clearColor & 0xFFu);
        const IGU32 aBits = useF32Clear ? req->clearColorRgbaBits[3] : igGtRcsU8UnormToF32Bits((req->clearColor >> 24) & 0xFFu);
        const IGU32 zBits = depthEnabled ? req->clearDepthBits : 0u;
        const IgGtRenderVertex3DBits clrQuad[4] = {
            {0xBF800000u, 0xBF800000u, zBits, 0x3F800000u, rBits, gBits, bBits, aBits},
            {0x3F800000u, 0xBF800000u, zBits, 0x3F800000u, rBits, gBits, bBits, aBits},
            {0xBF800000u, 0x3F800000u, zBits, 0x3F800000u, rBits, gBits, bBits, aBits},
            {0x3F800000u, 0x3F800000u, zBits, 0x3F800000u, rBits, gBits, bBits, aBits},
        };
        igGtRcsTriangleCopyRecord(dataPtr, IG_GTFM_CLEAR_QUAD_VERT * sizeof(IgGtRenderVertex3DBits), clrQuad);
    }
    if (rt1Clear) {
        igGtRcsTriangleCopyRecord(surfPtr, IG_GTFM_CLR_SURF_BASE + 64u, rt1Surface);
        const IGU32 clrRt1Bti[2] = {IG_GTFM_CLR_SURF_BASE + 64u, 0u};
        igGtRcsTriangleCopyRecord(surfPtr, IG_GTFM_CLR_SURF_BASE + 192u, clrRt1Bti);
        const IGU32 r1 = req->clearRt1RgbaBits[0], g1 = req->clearRt1RgbaBits[1];
        const IGU32 b1 = req->clearRt1RgbaBits[2], a1 = req->clearRt1RgbaBits[3];
        const IgGtRenderVertex3DBits clrRt1Quad[4] = {
            {0xBF800000u, 0xBF800000u, 0u, 0x3F800000u, r1, g1, b1, a1},
            {0x3F800000u, 0xBF800000u, 0u, 0x3F800000u, r1, g1, b1, a1},
            {0xBF800000u, 0x3F800000u, 0u, 0x3F800000u, r1, g1, b1, a1},
            {0x3F800000u, 0x3F800000u, 0u, 0x3F800000u, r1, g1, b1, a1},
        };
        igGtRcsTriangleCopyRecord(dataPtr, IG_GTFM_PRESENT_QUAD_VERT * sizeof(IgGtRenderVertex3DBits), clrRt1Quad);
    }

    // Populate per-draw surfaces, uniforms, and dynamic state.
    const IGU32 drawTexBaseVa = req->texBaseOffset==IGGT_FULL_LARGE_TEX_OFFSET ? IGGT_FULL_LARGE_TEX_VA : req->texBaseOffset
        ? (IGGT_FULL_ARENA_BASE_VA + req->texBaseOffset)
        : ((req->flags & IGGT_FULL_FLAG_TEX_EXTENDED) ? IG_GTFM_DEPTH_VA : IG_GTFM_TEX_VA);
    IGU32 psBufSurfCursor = IG_GTFM_PSBUF_SURF_BASE;
    struct PsBufSurfCacheEnt { IGU32 va; IGU32 bytes; IGU32 off; };
    PsBufSurfCacheEnt psBufCache[32] = {};
    IGU32 psBufCacheCnt = 0u;
    struct ExtraTexSurfCacheEnt { IGU32 dw0, dw1, dw2, dw3, dw5, dw7, dw8, off; };
    ExtraTexSurfCacheEnt extraTexCache[32] = {};
    IGU32 extraTexCacheCnt = 0u;
    IGU32 drawBtiPtr[IGGT_FULL_MAX_DRAWS] = {};
    for (IGU32 d = 0u; d < req->drawCount; ++d) {
        const IgGtFullDrawCmd &cmd = req->draws[d];
        const bool useTex = (cmd.drawFlags & IGGT_FULL_DRAW_USE_TEX) != 0u;
        const IGU32 sBase = d * IG_GTFM_SURF_STRIDE;
        igGtRcsTriangleCopyRecord(surfPtr, sBase, rtSurface);
        if (useTex) {
            const IGU32 drawTexFmt = igGtRcsFullResolveSurfaceFormat(cmd.texFormat);
            IGU32 texSurf[16];
            igGtRcsFullWriteTexSurf(texSurf, drawTexFmt, cmd.texWidth, cmd.texHeight, cmd.texPitchBytes,
                                    drawTexBaseVa + cmd.texOffset, cmd.samplerFlags,
                                    cmd.texSurfMeta, cmd.texQPitch);
            igGtRcsTriangleCopyRecord(surfPtr, sBase + 64u, texSurf);
        }
        const IGU32 nullSurf[16] = {7u << 29}; // SURFTYPE_NULL for unused RT1 (BTI 2) / unused tex slots
        igGtRcsTriangleCopyRecord(surfPtr, sBase + 128u, nullSurf);
        igGtRcsTriangleCopyRecord(surfPtr, sBase + 448u, rt1Enabled ? rt1Surface : nullSurf);
        IGU32 bti[16] = {
            sBase,
            useTex ? (sBase + 64u) : (sBase + 128u),
            rt1Enabled ? (sBase + 448u) : (sBase + 128u),
            sBase + 128u,
            sBase + 128u,
            sBase + 128u,
            sBase + 128u,
            sBase + 128u,
            sBase + 128u,
            sBase + 128u,
            sBase + 128u,
            sBase + 128u,
            sBase + 128u,
            sBase + 128u,
            sBase + 128u,
            sBase + 128u,
        };
        IGU32 extraTexSurfOffs[15] = {};
        bool hasHighExtraTex = false;
        for (IGU32 et = 0u; et < 15u; ++et) {
            if (!cmd.extraTex[et].enabled) continue;
            const IgGtFullExtraTex &ex = cmd.extraTex[et];
            const IGU32 exFmt = igGtRcsFullResolveSurfaceFormat(ex.texFormat);
            IGU32 exSurf[16];
            igGtRcsFullWriteTexSurf(exSurf, exFmt, ex.texWidth, ex.texHeight, ex.texPitchBytes,
                                    drawTexBaseVa + ex.texOffset, ex.samplerFlags,
                                    ex.texSurfMeta, ex.texQPitch);
            IGU32 exOff = 0u;
            if (et < 5u) {
                exOff = (et < 3u) ? (sBase + 192u + et * 64u) : (sBase + 512u + (et - 3u) * 64u);
                igGtRcsTriangleCopyRecord(surfPtr, exOff, exSurf);
                bti[3u + et] = exOff;
            } else {
                hasHighExtraTex = true;
                for (IGU32 ci = 0u; ci < extraTexCacheCnt; ++ci) {
                    const auto &ce = extraTexCache[ci];
                    if (ce.dw0 == exSurf[0] && ce.dw1 == exSurf[1] && ce.dw2 == exSurf[2] &&
                        ce.dw3 == exSurf[3] && ce.dw5 == exSurf[5] && ce.dw7 == exSurf[7] && ce.dw8 == exSurf[8]) {
                        exOff = ce.off;
                        break;
                    }
                }
                if (!exOff) {
                    if (psBufSurfCursor + 64u > IG_GTFM_PSBUF_SURF_LIMIT) return false;
                    exOff = psBufSurfCursor;
                    psBufSurfCursor += 64u;
                    igGtRcsTriangleCopyRecord(surfPtr, exOff, exSurf);
                    if (extraTexCacheCnt < 32u)
                        extraTexCache[extraTexCacheCnt++] = {exSurf[0], exSurf[1], exSurf[2], exSurf[3], exSurf[5], exSurf[7], exSurf[8], exOff};
                }
            }
            extraTexSurfOffs[et] = exOff;
        }
        bool hasAnyPsBuf = false;
        bool hasCustomBti = (cmd.texBti != 0u) || hasHighExtraTex;
        for (IGU32 et = 0u; et < 15u; ++et) if (cmd.extraTexBti[et] != 0u) hasCustomBti = true;
        IGU32 psBufSurfOffs[8] = {};
        for (IGU32 pb = 0u; pb < 8u; ++pb) {
            if (cmd.psBufBti[pb] != 0u) hasCustomBti = true;
            if (!cmd.psBufs[pb].gpuVa || !cmd.psBufs[pb].bytes) continue;
            hasAnyPsBuf = true;
            IGU32 bOff = 0u;
            for (IGU32 ci = 0u; ci < psBufCacheCnt; ++ci) {
                if (psBufCache[ci].va == cmd.psBufs[pb].gpuVa && psBufCache[ci].bytes == cmd.psBufs[pb].bytes) {
                    bOff = psBufCache[ci].off;
                    break;
                }
            }
            if (!bOff) {
                if (psBufSurfCursor + 64u > IG_GTFM_PSBUF_SURF_LIMIT) return false;
                IGU32 bufSurf[16];
                igGtRcsFullWriteRawBufSurf(bufSurf, cmd.psBufs[pb].gpuVa, cmd.psBufs[pb].bytes);
                bOff = psBufSurfCursor;
                psBufSurfCursor += 64u;
                igGtRcsTriangleCopyRecord(surfPtr, bOff, bufSurf);
                if (psBufCacheCnt < 32u)
                    psBufCache[psBufCacheCnt++] = {cmd.psBufs[pb].gpuVa, cmd.psBufs[pb].bytes, bOff};
            }
            psBufSurfOffs[pb] = bOff;
            bti[8u + pb] = bOff;
        }
        const bool psKillsBti  = (cmd.drawFlags & IGGT_FULL_DRAW_PS_KILLS) != 0u;
        const bool psNativeBti = (cmd.drawFlags & IGGT_FULL_DRAW_PS_NATIVE_BTI) != 0u;
        const bool needBti64 = psNativeBti || psKillsBti || hasAnyPsBuf || hasCustomBti || (cmd.psCodeBytes > 32768u) ||
                               (cmd.psSamplerRawCount > 0u) || (cmd.psScratchExp > 0u);
        if (needBti64) {
            if (psBufSurfCursor + 256u > IG_GTFM_PSBUF_SURF_LIMIT) return false;
            IGU32 *bti64 = arenaDw(IGGT_FULL_SURF_OFFSET + psBufSurfCursor);
            for (IGU32 bi = 0u; bi < 64u; ++bi) bti64[bi] = sBase + 128u; // SURFTYPE_NULL default (incl. BTI 16 & 63!)
            bti64[0] = sBase;
            if (rt1Enabled) {
                bti64[1] = sBase + 448u;
                bti64[2] = sBase + 448u;
            }
            if (useTex) {
                const IGU32 tBti = cmd.texBti ? cmd.texBti : 1u;
                if (!(rt1Enabled && tBti == 2u)) bti64[tBti] = sBase + 64u;
            }
            for (IGU32 et = 0u; et < 15u; ++et) {
                if (!cmd.extraTex[et].enabled || !extraTexSurfOffs[et]) continue;
                const IGU32 eBti = cmd.extraTexBti[et] ? cmd.extraTexBti[et] : (3u + et);
                if (eBti < 63u && !(rt1Enabled && eBti == 2u)) bti64[eBti] = extraTexSurfOffs[et];
            }
            for (IGU32 pb = 0u; pb < 8u; ++pb) {
                if (!psBufSurfOffs[pb]) continue;
                const IGU32 pBti = cmd.psBufBti[pb] ? cmd.psBufBti[pb] : (8u + pb);
                if (!(rt1Enabled && pBti == 2u)) bti64[pBti] = psBufSurfOffs[pb];
            }
            drawBtiPtr[d] = psBufSurfCursor;
            psBufSurfCursor += 256u;
        } else {
            drawBtiPtr[d] = sBase + 384u;
            igGtRcsTriangleCopyRecord(surfPtr, sBase + 384u, bti);
        }

        const IGU32 uBase = d * IG_GTFM_UNI_STRIDE;
        igGtRcsTriangleCopyRecord(uniPtr, uBase + 0u, cmd.vsMvpBits);
        if ((cmd.drawFlags & IGGT_FULL_DRAW_VS_EXTRA_UNIFORMS) != 0u || cmd.vsConstGrfs > 2u)
            igGtRcsTriangleCopyRecord(uniPtr, uBase + 64u, cmd.vsParamsBits);
        if (cmd.vsConstGrfs > 4u)
            igGtRcsTriangleCopyRecord(uniPtr, uBase + 128u, cmd.vsParamsExtBits);
        if ((cmd.drawFlags & IGGT_FULL_DRAW_PS_PUSH_CONSTANTS) != 0u) {
            igGtRcsTriangleCopyRecord(uniPtr, uBase + IG_GTFM_PS_UNI_OFF + 0u, cmd.psParamsBits);
            if ((cmd.drawFlags & IGGT_FULL_DRAW_PS_EXTRA_CONSTANTS) != 0u || cmd.psConstGrfs > 2u)
                igGtRcsTriangleCopyRecord(uniPtr, uBase + IG_GTFM_PS_UNI_OFF + 64u, cmd.psParamsExtraBits);
            if (cmd.psConstGrfs > 4u)
                igGtRcsTriangleCopyRecord(uniPtr, uBase + IG_GTFM_PS_UNI_OFF + 128u, cmd.psParamsExtBits);
        }

        const bool rawVp = cmd.customViewport && ((cmd.drawFlags & IGGT_FULL_DRAW_RAW_VIEWPORT) != 0u);
        const IGU32 vpOx = (cmd.customViewport && !rawVp) ? cmd.vpOriginX : 0u;
        const IGU32 vpOy = (cmd.customViewport && !rawVp) ? cmd.vpOriginY : 0u;
        const IGU32 vpW = (cmd.customViewport && !rawVp) ? cmd.vpWidth : effRtW;
        const IGU32 vpH = (cmd.customViewport && !rawVp) ? cmd.vpHeight : effRtH;
        const bool hasCustomZ = cmd.customViewport && (cmd.vpScaleZBits != 0u || cmd.vpTransZBits != 0u);
        const IGU32 sfClipVp[16] = {
            rawVp ? cmd.vpScaleXBits : igGtRcsSmallU32ToF32Bits(vpW, true, false),
            rawVp ? cmd.vpScaleYBits : igGtRcsSmallU32ToF32Bits(vpH, true, true),
            hasCustomZ ? cmd.vpScaleZBits : 0x3F800000u,
            rawVp ? cmd.vpTransXBits : igGtRcsViewportTranslateBits(vpOx, vpW),
            rawVp ? cmd.vpTransYBits : igGtRcsViewportTranslateBits(vpOy, vpH),
            hasCustomZ ? cmd.vpTransZBits : 0u,
            0u, 0u, 0xBF800000u, 0x3F800000u, 0xBF800000u, 0x3F800000u,
            igGtRcsSmallU32ToF32Bits(vpOx, false, false),
            igGtRcsSmallU32ToF32Bits(vpOx + vpW - 1u, false, false),
            igGtRcsSmallU32ToF32Bits(vpOy, false, false),
            igGtRcsSmallU32ToF32Bits(vpOy + vpH - 1u, false, false),
        };
        igGtRcsTriangleCopyRecord(dynPtr, IG_GTHR_SFCLIP_BASE_OFFSET + d * 64u, sfClipVp);

        const IGU32 ccState[6] = {
            0u, 0u,
            cmd.blendConstRgbaBits[0], cmd.blendConstRgbaBits[1],
            cmd.blendConstRgbaBits[2], cmd.blendConstRgbaBits[3],
        };
        igGtRcsTriangleCopyRecord(dynPtr, IG_GTFM_CC_BASE + d * 64u, ccState);

        const IGU32 ccVp[2] = {
            cmd.customViewport ? cmd.vpMinDepthBits : 0u,
            cmd.customViewport ? cmd.vpMaxDepthBits : 0x3F800000u,
        };
        igGtRcsTriangleCopyRecord(dynPtr, IG_GTHR_CCVP_BASE_OFFSET + d * 32u, ccVp);

        const IGU32 scMinX = cmd.scissorEnable ? cmd.scissorMinX : 0u;
        const IGU32 scMinY = cmd.scissorEnable ? cmd.scissorMinY : 0u;
        const IGU32 scMaxX = cmd.scissorEnable ? cmd.scissorMaxX : (effRtW - 1u);
        const IGU32 scMaxY = cmd.scissorEnable ? cmd.scissorMaxY : (effRtH - 1u);
        const IGU32 scissor[2] = {(scMinY << 16) | scMinX, (scMaxY << 16) | scMaxX};
        igGtRcsTriangleCopyRecord(dynPtr, IG_GTHR_SCISSOR_BASE_OFFSET + d * 32u, scissor);

        const bool indepAlpha0 = cmd.blendEnable &&
            (cmd.srcAlphaFactor != cmd.srcColorFactor || cmd.dstAlphaFactor != cmd.dstColorFactor ||
             cmd.alphaBlendOp != cmd.colorBlendOp);
        const bool indepAlpha1 = rt1Enabled && cmd.rt1BlendEnable &&
            (cmd.rt1SrcAlphaFactor != cmd.rt1SrcColorFactor || cmd.rt1DstAlphaFactor != cmd.rt1DstColorFactor ||
             cmd.rt1AlphaBlendOp != cmd.rt1ColorBlendOp);
        const bool indepAlpha = indepAlpha0 || indepAlpha1;
        const IGU32 blendEntryDw0 = (cmd.colorWriteDisableMask & 0xFu) | (cmd.blendEnable
            ? ((1u << 31) | (cmd.srcColorFactor << 26) | (cmd.dstColorFactor << 21) |
               (cmd.colorBlendOp << 18) | (cmd.srcAlphaFactor << 13) |
               (cmd.dstAlphaFactor << 8) | (cmd.alphaBlendOp << 5))
            : 0u);
        const IGU32 blendEntry1Dw0 = rt1Enabled
            ? ((cmd.rt1ColorWriteDisableMask & 0xFu) | (cmd.rt1BlendEnable
                ? ((1u << 31) | (cmd.rt1SrcColorFactor << 26) | (cmd.rt1DstColorFactor << 21) |
                   (cmd.rt1ColorBlendOp << 18) | (cmd.rt1SrcAlphaFactor << 13) |
                   (cmd.rt1DstAlphaFactor << 8) | (cmd.rt1AlphaBlendOp << 5))
                : 0u))
            : 0u;
        const IGU32 entryDw1 = (2u << 2) | (1u << 1) | 1u;
        const IGU32 blendState[7] = {
            indepAlpha ? (1u << 30) : 0u,
            blendEntryDw0,
            entryDw1,
            blendEntry1Dw0,
            entryDw1,
            blendEntry1Dw0,
            entryDw1,
        };
        igGtRcsTriangleCopyRecord(dynPtr, IG_GTHR_BLEND_BASE_OFFSET + d * 64u, blendState);

        IGU32 sampler[4] = {};
        igGtRcsFullBuildSampler(cmd.samplerFilter, cmd.samplerAddrMode, cmd.samplerFlags, sampler);
        igGtRcsTriangleCopyRecord(dynPtr, IG_GTHR_SAMPLER_BASE_OFFSET + d * 32u, sampler);
        igGtRcsTriangleCopyRecord(dynPtr, IG_GTFM_SAMPLER4_BASE + d * 64u + 0u, sampler);
        for (IGU32 et = 0u; et < 3u; ++et) {
            if (cmd.extraTex[et].enabled || (cmd.extraTex[et].samplerFlags & IGGT_SAMPLER_FLAG_OVERRIDE)) {
                IGU32 eSamp[4] = {};
                igGtRcsFullBuildSampler(cmd.extraTex[et].samplerFilter,
                                        cmd.extraTex[et].samplerAddrMode,
                                        cmd.extraTex[et].samplerFlags, eSamp);
                igGtRcsTriangleCopyRecord(dynPtr, IG_GTFM_SAMPLER4_BASE + d * 64u + (1u + et) * 16u, eSamp);
            } else {
                igGtRcsTriangleCopyRecord(dynPtr, IG_GTFM_SAMPLER4_BASE + d * 64u + (1u + et) * 16u, sampler);
            }
        }
        if (cmd.psSamplerRawCount > 0u) {
            for (IGU32 si = 0u; si < 16u; ++si) {
                IGU32 rawS[4] = {sampler[0], sampler[1], IG_GTFM_BORDER_COLOR_OFFSET, sampler[3]};
                if (si < cmd.psSamplerRawCount) {
                    rawS[0] = cmd.psSamplerRaw[si][0];
                    rawS[1] = cmd.psSamplerRaw[si][1];
                    // Preserve DW2[3:0] (LodClampMagnificationMode, SrgbDecode, ReturnFilterWeight*),
                    // clear reserved DW2[31:24]/DW2[5:4], and point IndirectStatePointer DW2[23:6] at
                    // dedicated zeroed 64B transparent-black SAMPLER_BORDER_COLOR_STATE (DYN+0x80).
                    rawS[2] = (cmd.psSamplerRaw[si][2] & 0x0000000Fu) | IG_GTFM_BORDER_COLOR_OFFSET;
                    rawS[3] = cmd.psSamplerRaw[si][3];
                }
                igGtRcsTriangleCopyRecord(dynPtr, IG_GTFM_SAMPLER16_BASE + d * 256u + si * 16u, rawS);
            }
        }
    }

    // Sub-pass 2 live eDP scanout present state + vertices (65532..65535).
    if (doPresent) {
        const IGU32 presentRt[16] = {
            (1u << 29) | (bgra8Unorm << 18) | (1u << 16) | (1u << 14) | 0x3Fu,
            (1u << 31) | (IG_GTRT_UC_MOCS << 24),
            ((present->dstHeight - 1u) << 16) | (present->dstWidth - 1u),
            present->dstPitchBytes - 1u,
            0u, 1u << 8, 0u,
            (4u << 25) | (5u << 22) | (6u << 19) | (7u << 16),
            static_cast<IGU32>(present->dstGpuAddr),
            static_cast<IGU32>(present->dstGpuAddr >> 32),
        };
        const IGU32 presentTex[16] = {
            (1u << 29) | (rtFormat << 18) | (rtValign << 16) | (rtHalign << 14) | (rtTileY ? (3u << 12) : 0u) | 0x3Fu,
            (1u << 31) | (IG_GTRT_WB_MOCS << 24),
            ((req->height - 1u) << 16) | (req->width - 1u),
            rtPitch - 1u,
            0u, (rtMipTail << 8), 0u,
            (4u << 25) | (5u << 22) | (6u << 19) | (7u << 16),
            IG_GTFM_COLOR_VA, 0u,
        };
        const IGU32 pBti[2] = {IG_GTFM_PRES_SURF_BASE, IG_GTFM_PRES_SURF_BASE + 64u};
        igGtRcsTriangleCopyRecord(surfPtr, IG_GTFM_PRES_SURF_BASE, presentRt);
        igGtRcsTriangleCopyRecord(surfPtr, IG_GTFM_PRES_SURF_BASE + 64u, presentTex);
        igGtRcsTriangleCopyRecord(surfPtr, IG_GTFM_PRES_SURF_BASE + 128u, pBti);

        const IGU32 pSfClip[16] = {
            igGtRcsSmallU32ToF32Bits(present->dstWidth, true, false),
            igGtRcsSmallU32ToF32Bits(present->dstHeight, true, true),
            0x3F800000u,
            igGtRcsViewportTranslateBits(0u, present->dstWidth),
            igGtRcsViewportTranslateBits(0u, present->dstHeight),
            0u,
            0u, 0u, 0xBF800000u, 0x3F800000u, 0xBF800000u, 0x3F800000u,
            0u, igGtRcsSmallU32ToF32Bits(present->dstWidth - 1u, false, false),
            0u, igGtRcsSmallU32ToF32Bits(present->dstHeight - 1u, false, false),
        };
        const IGU32 pCcVp[2] = {0u, 0x3F800000u};
        const IGU32 pScissor[2] = {0u, ((present->dstHeight - 1u) << 16) | (present->dstWidth - 1u)};
        const IGU32 pBlend[3] = {0u, 0u, (2u << 2) | (1u << 1) | 1u};
        const IGU32 pFilter = present->linearFilter ? IGGT_FILTER_LINEAR : IGGT_FILTER_NEAREST;
        const IGU32 pRound = present->linearFilter ? (0x3Fu << 13) : 0u;
        const IGU32 pSamp[4] = {
            (2u << 27) | (pFilter << 17) | (pFilter << 14), 0u, IG_GTFM_BORDER_COLOR_OFFSET,
            pRound | (IGGT_ADDR_CLAMP << 6) | (IGGT_ADDR_CLAMP << 3) | IGGT_ADDR_CLAMP,
        };
        igGtRcsTriangleCopyRecord(dynPtr, IG_GTFM_PRES_SFCLIP_OFF, pSfClip);
        igGtRcsTriangleCopyRecord(dynPtr, IG_GTFM_PRES_CCVP_OFF, pCcVp);
        igGtRcsTriangleCopyRecord(dynPtr, IG_GTFM_PRES_SCISSOR_OFF, pScissor);
        igGtRcsTriangleCopyRecord(dynPtr, IG_GTFM_PRES_BLEND_OFF, pBlend);
        igGtRcsTriangleCopyRecord(dynPtr, IG_GTFM_PRES_SAMPLER_OFF, pSamp);

        const IgGtRenderVertex3DBits pQuad[4] = {
            {0xBF800000u, 0xBF800000u, 0u, 0x3F800000u, 0u, 0x3F800000u, 0u, 0x3F800000u},
            {0x3F800000u, 0xBF800000u, 0u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0u, 0x3F800000u},
            {0xBF800000u, 0x3F800000u, 0u, 0x3F800000u, 0u, 0u, 0u, 0x3F800000u},
            {0x3F800000u, 0x3F800000u, 0u, 0x3F800000u, 0x3F800000u, 0u, 0u, 0x3F800000u},
        };
        igGtRcsTriangleCopyRecord(dataPtr, IG_GTFM_PRESENT_QUAD_VERT * sizeof(IgGtRenderVertex3DBits), pQuad);
    }

    // Compose RCS0 3D batch straight into IG_GTFM_BATCH_VA using the exact
    // silicon-proven Tiger Lake preamble and 3D state setup from IntelGtRcs3dHighRes.hpp.
    IGU32 *batchDst = arenaDw(IGGT_FULL_BATCH_OFFSET);
    IgGtRcs3dRenderBatchWriter w = {batchDst, IG_GTFM_BATCH_MAX_DWORDS, 0u, false};
    const IGU32 pc = IG_GTR3D_PIPE_CONTROL_HEADER_I915_0x7A000004;
    const IGU32 stall = IG_GTR3D_PIPE_CONTROL_CS_STALL_I915_0x00100000;
    const IGU32 hdc = IG_GTR3D_PIPE_CONTROL_HDC_FLUSH_I915_0x00000200;
    const IGU32 rtFlush = 1u << 12;
    const IGU32 dcFlush = 1u << 5;
    const IGU32 depthStall = 1u << 13;
    const IGU32 depthFlush = 1u;
    const IGU32 readCaches = (1u << 11) | (1u << 10) | (1u << 4) | (1u << 3) | (1u << 2);
    const IGU32 store = (0x20u << 23) | 2u;

    const IGU32 entry[] = {store, IG_GTRT_FENCE_VA + IG_GTRT_ENTRY_MARKER, 0u, sequence};
    const IGU32 drain[] = {pc | hdc, stall | rtFlush | dcFlush | depthStall | depthFlush, 0u, 0u, 0u, 0u};
    const IGU32 invalidate[] = {pc | (1u << 10), readCaches, 0u, 0u, 0u, 0u};
    IGU32 preamble[IG_GTR3D_PREAMBLE_DWORDS];
    if (!igGtRcs3dPreambleSucceeded(
            igGtRcs3dWritePreamble(preamble, IG_GTR3D_PREAMBLE_DWORDS, 0)))
        return false;
    const IGU32 csDebugMode2[] = {0x11000001u, 0x000020D8u, (1u << 20) | (1u << 4)};
    const IGU32 baseFlags = (IG_GTRT_WB_MOCS << 4) | 1u;
    const IGU32 stateBase[] = {
        0x61010014u, IG_GTFM_SCRATCH_VA | baseFlags, 0u, IG_GTRT_WB_MOCS << 16,
        IG_GTFM_SURF_VA | baseFlags, 0u,
        IG_GTFM_DYN_VA | baseFlags, 0u,
        IG_GTFM_UNI_VA | baseFlags, 0u,
        IG_GTFM_CODE_VA | baseFlags, 0u,
        ((IGGT_FULL_SCRATCH_BYTES / 4096u) << 12) | 1u,
        ((IGGT_FULL_DYN_BYTES / 4096u) << 12) | 1u,
        ((IGGT_FULL_UNI_BYTES / 4096u) << 12) | 1u,
        ((IGGT_FULL_CODE_BYTES / 4096u) << 12) | 1u,
        IG_GTFM_SURF_VA | baseFlags, 0u,
        ((IGGT_FULL_SURF_BYTES / 4096u) - 1u) << 12,
        baseFlags, 0u, 0u,
    };
    const IGU32 urbStart = (4u << 10) | (4u << 21);
    const IGU32 urb[] = {
        0x78580001u, urbStart | 5u, 64u | (64u << 16),
        0x78590001u, urbStart, 0u,
        0x785A0001u, urbStart, 0u,
        0x785B0001u, urbStart, 0u,
    };
    const IGU32 inactiveStages[] = {
        0x781B0007u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u,
        0x781C0003u, 0u, 0u, 0u, 0u,
        0x781D0009u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u,
        0x781E0003u, 0u, 0u, 0u, 0u,
        0x78110008u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u,
        0x786C0004u, 0u, 0u, 0u, 0u, 0u,
    };
    // Push constant URB allocation: VS = 8 KiB @ 0, PS = 8 KiB @ 8 KiB (total 16 KiB <= 32 KiB urbStart!).
    const IGU32 pushAlloc[] = {
        0x79120000u, 8u,
        0x79130000u, 0u,
        0x79140000u, 0u,
        0x79150000u, 0u,
        0x79160000u, (8u << 16) | 8u,
        0x786D1E00u, IG_GTRT_WB_MOCS,
    };
    const IGU32 drawingRect[] = {
        0x79000002u, 0u, ((effRtH - 1u) << 16) | (effRtW - 1u), 0u,
    };
    const IGU32 vertexBuffer[] = {
        0x78080003u,
        (1u << 25) | (IG_GTRT_WB_MOCS << 16) | (1u << 14) | sizeof(IgGtRenderVertex3DBits),
        IG_GTFM_DATA_VA, 0u, IGGT_FULL_DATA_BYTES,
    };
    const IGU32 vertexElements[] = {
        0x78090003u,
        (1u << 25) | 0u,
        (1u << 28) | (1u << 24) | (1u << 20) | (1u << 16),
        (1u << 25) | 16u,
        (1u << 28) | (1u << 24) | (1u << 20) | (1u << 16),
    };
    const IGU32 compPacking[] = {0x78550003u, 0xFFu, 0u, 0u, 0u};
    const IGU32 vertexFetch[] = {
        0x780C0200u, 0u, 0x784A0000u, 0u, 0x78560001u, 0u, 0u,
        0x78490001u, 0u, 0u, 0x78490001u, 1u, 0u,
    };
    const IGU32 clipSfFixed[] = {
        0x78120002u, 1u << 18, (1u << 31) | (1u << 30) | (1u << 26), 0u,
        0x78130002u, 1u << 1, 1u << 29, 8u,
        0x780D0000u, 0u,
        0x78180000u, 1u,
        0x78520003u, 0u, 0u, 0u, 0u,
        0x781F0004u, (3u << 28) | (4u << 22) | (1u << 21) | (2u << 11) | (1u << 5),
        0u, 0u, 0xFFFFFFFFu, 0xFFFFFFFFu,
        0x78510009u, (1u << 16) | 0u, (3u << 16) | 2u, (5u << 16) | 4u, (7u << 16) | 6u,
        (9u << 16) | 8u, (11u << 16) | 10u, (13u << 16) | 12u, (15u << 16) | 14u, 0u, 0u,
        0x78140000u, 1u << 11,
    };
    const IGU32 depthBuffer[] = {
        0x78050006u,
        depthEnabled ? ((1u << 29) | (1u << 28) | (1u << 24) | (depthPitch - 1u))
                     : ((7u << 29) | (1u << 24)),
        depthEnabled ? auxVa : 0u,
        0u,
        (depthEnabled || stencilEnabled) ? (((req->height - 1u) << 17) | ((req->width - 1u) << 1)) : 0u,
        IG_GTRT_WB_MOCS,
        depthEnabled ? (15u << 26) : 0u,
        depthEnabled ? igGtGen12DepthQPitch(req->height) : 0u,
    };
    const IGU32 staticDepthAux[] = {
        0x78060006u,
        stencilEnabled ? ((1u << 29) | (1u << 28) | (stencilPitch - 1u)) : (7u << 29),
        stencilEnabled ? (highAux ? IGGT_FULL_HIGH_STENCIL_VA : IGGT_FULL_ARENA_BASE_VA + req->stencilOffset) : 0u,
        0u,
        stencilEnabled ? (((req->height - 1u) << 17) | ((req->width - 1u) << 1)) : 0u,
        IG_GTRT_WB_MOCS,
        stencilEnabled ? (15u << 26) : 0u,
        stencilEnabled ? igGtGen12DepthQPitch(req->height) : 0u,
        0x78070003u, IG_GTRT_WB_MOCS << 25, 0u, 0u, 0u,
        0x78040001u, 0u, 0u,
        0x78710002u, 0u, 0u, 0u,
        0x78220000u, IG_GTHR_CPS_STATE_OFFSET,
        0x780E0000u, IG_GTHR_COLOR_CALC_OFFSET | 1u,
        store, IG_GTRT_FENCE_VA + IG_GTRT_STATE_MARKER, 0u, sequence,
    };

    const IGU32 sbaStall[] = {pc, stall, 0u, 0u, 0u, 0u};
    w.append(entry);
    w.append(drain);
    w.append(invalidate);
    w.append(preamble);
    w.append(csDebugMode2);
    w.append(stateBase);
    w.append(sbaStall);
    w.append(urb);
    w.append(inactiveStages);
    w.append(pushAlloc);
    w.append(drawingRect);
    w.append(vertexBuffer);
    w.append(vertexElements);
    w.append(compPacking);
    w.append(vertexFetch);
    w.append(clipSfFixed);
    w.append(depthBuffer);
    w.append(staticDepthAux);

    // Sub-pass 0: GPU full-screen clear quad (clears color + depth in <0.15ms, zero CPU clflush!).
    if (gpuClear) {
        const IGU32 clrBtiPkt[] = {0x782A0000u, IG_GTFM_CLR_SURF_BASE + 128u};
        const IGU32 clrMvpPkt[] = {
            0x78150009u | (IG_GTRT_WB_MOCS << 8),
            0u, 2u << 16, 0u, 0u, 0u, 0u, 0u, 0u,
            IG_GTFM_UNI_VA + IG_GTFM_IDENT_MVP_OFF, 0u,
        };
        const IGU32 clrVsPkt[] = {
            0x78100007u, IG_GTR3D_MVP_VS_OFFSET, 0u, 0u, 0u, 0u,
            (2u << 20) | (1u << 11), (545u << 22) | (1u << 2) | 1u, 0u,
        };
        const IGU32 clrConstPsOff[] = {0x78170009u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u};
        const IGU32 clrDsDw1 = depthEnabled
            ? ((IGGT_CMP_ALWAYS << 5) | (1u << 1) | 1u)
            : 0u;
        const IGU32 clrState[] = {
            0x78210000u, IG_GTFM_CLR_SFCLIP_OFF,
            0x78230000u, IG_GTFM_CLR_CCVP_OFF,
            0x780F0000u, IG_GTFM_CLR_SCISSOR_OFF,
            0x78500003u, (IGGT_CULL_NONE << 16), 0u, 0u, 0u,
            0x784E0002u, clrDsDw1, 0u, 0u,
            0x78240000u, IG_GTFM_CLR_BLEND_OFF | 1u,
            0x784D0000u, 1u << 30,
            0x7820000Au, IG_GTR3D_RGB_PS_OFFSET, 0u, (1u << 30) | (1u << 18),
            0u, 0u, (63u << 23) | 1u, 4u << 16, 0u, 0u, 0u, 0u,
            0x784F0000u, (1u << 31) | (1u << 8),
            0x784B0000u, IGGT_TOPO_TRISTRIP,
            0x7B000005u, IGGT_TOPO_TRISTRIP, 4u, IG_GTFM_CLEAR_QUAD_VERT, 1u, 0u, 0u,
            pc | hdc, (1u << 28) | stall | rtFlush | dcFlush | depthStall | depthFlush, 0u, 0u, 0u, 0u,
            pc | (1u << 10), readCaches, 0u, 0u, 0u, 0u,
        };
        w.append(clrBtiPkt);
        w.append(clrMvpPkt);
        w.append(clrVsPkt);
        w.append(clrConstPsOff);
        w.append(clrState);
    }
    if (rt1Clear) {
        const IGU32 clrRt1BtiPkt[] = {0x782A0000u, IG_GTFM_CLR_SURF_BASE + 192u};
        const IGU32 clrRt1MvpPkt[] = {
            0x78150009u | (IG_GTRT_WB_MOCS << 8),
            0u, 2u << 16, 0u, 0u, 0u, 0u, 0u, 0u,
            IG_GTFM_UNI_VA + IG_GTFM_IDENT_MVP_OFF, 0u,
        };
        const IGU32 clrRt1VsPkt[] = {
            0x78100007u, IG_GTR3D_MVP_VS_OFFSET, 0u, 0u, 0u, 0u,
            (2u << 20) | (1u << 11), (545u << 22) | (1u << 2) | 1u, 0u,
        };
        const IGU32 clrRt1ConstPsOff[] = {0x78170009u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u};
        const IGU32 clrRt1State[] = {
            0x78210000u, IG_GTFM_CLR_SFCLIP_OFF,
            0x78230000u, IG_GTFM_CLR_CCVP_OFF,
            0x780F0000u, IG_GTFM_CLR_SCISSOR_OFF,
            0x78500003u, (IGGT_CULL_NONE << 16), 0u, 0u, 0u,
            0x784E0002u, 0u, 0u, 0u,
            0x78240000u, IG_GTFM_CLR_BLEND_OFF | 1u,
            0x784D0000u, 1u << 30,
            0x7820000Au, IG_GTR3D_RGB_PS_OFFSET, 0u, (1u << 30) | (1u << 18),
            0u, 0u, (63u << 23) | 1u, 4u << 16, 0u, 0u, 0u, 0u,
            0x784F0000u, (1u << 31) | (1u << 8),
            0x784B0000u, IGGT_TOPO_TRISTRIP,
            0x7B000005u, IGGT_TOPO_TRISTRIP, 4u, IG_GTFM_PRESENT_QUAD_VERT, 1u, 0u, 0u,
            pc | hdc, (1u << 28) | stall | rtFlush | dcFlush | depthStall | depthFlush, 0u, 0u, 0u, 0u,
            pc | (1u << 10), readCaches, 0u, 0u, 0u, 0u,
        };
        w.append(clrRt1BtiPkt);
        w.append(clrRt1MvpPkt);
        w.append(clrRt1VsPkt);
        w.append(clrRt1ConstPsOff);
        w.append(clrRt1State);
    }

    // Full-target stencil REPLACE with no pixel shader (same 3DSTATE_WM_DEPTH_STENCIL words Apple emits).
    auto emitStencilClear = [&](IGU32 value) {
        const IGU32 stClear[] = {
            0x78150009u | (IG_GTRT_WB_MOCS << 8),
            0u, 2u << 16, 0u, 0u, 0u, 0u, 0u, 0u,
            IG_GTFM_UNI_VA + IG_GTFM_IDENT_MVP_OFF, 0u,
            0x78100007u, IG_GTR3D_MVP_VS_OFFSET, 0u, 0u, 0u, 0u,
            (2u << 20) | (1u << 11), (545u << 22) | (1u << 2) | 1u, 0u,
            0x781F0004u, (3u << 28) | (4u << 22) | (1u << 21) | (2u << 11) | (1u << 5),
            0u, 0u, 0xFFFFFFFFu, 0xFFFFFFFFu,
            0x78170009u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u,
            0x78210000u, IG_GTFM_CLR_SFCLIP_OFF,
            0x78230000u, IG_GTFM_CLR_CCVP_OFF,
            0x780F0000u, IG_GTFM_CLR_SCISSOR_OFF,
            0x78500003u, (IGGT_CULL_NONE << 16), 0u, 0u, 0u,
            0x784E0002u, 0x4900000Cu, 0x00FF0000u, (value & 0xFFu) << 8,
            0x784D0000u, 0u,
            0x7820000Au, IG_GTR3D_RGB_PS_OFFSET, 0u, 0u, 0u, 0u, 63u << 23, 0u, 0u, 0u, 0u, 0u,
            0x784F0000u, 0u,
            0x784B0000u, IGGT_TOPO_TRISTRIP,
            0x7B000005u, IGGT_TOPO_TRISTRIP, 4u, IG_GTFM_CLEAR_QUAD_VERT, 1u, 0u, 0u,
            pc | hdc, (1u << 28) | stall | depthStall | depthFlush, 0u, 0u, 0u, 0u,
        };
        w.append(stClear);
    };
    if (stencilClear) emitStencilClear(req->clearStencil);

    // Sub-pass 1: 1..64 programmable draws.
    for (IGU32 d = 0u; d < req->drawCount; ++d) {
        const IgGtFullDrawCmd &cmd = req->draws[d];
        if ((cmd.drawFlags & IGGT_FULL_DRAW_CLEAR_STENCIL) != 0u)
            emitStencilClear(cmd.drawFlags >> IGGT_FULL_DRAW_CLEAR_STENCIL_SHIFT);
        const bool customVs = (cmd.drawFlags & IGGT_FULL_DRAW_CUSTOM_VS) != 0u;
        const bool customPs = (cmd.drawFlags & IGGT_FULL_DRAW_CUSTOM_PS) != 0u;
        const bool vsExtra = (cmd.drawFlags & IGGT_FULL_DRAW_VS_EXTRA_UNIFORMS) != 0u;
        const bool psPush = (cmd.drawFlags & IGGT_FULL_DRAW_PS_PUSH_CONSTANTS) != 0u;
        const bool useTex = (cmd.drawFlags & IGGT_FULL_DRAW_USE_TEX) != 0u;
        bool anyExtraTex = false;
        bool anyHighExtraTex = false;
        for (IGU32 et = 0u; et < 15u; ++et) {
            if (cmd.extraTex[et].enabled) {
                anyExtraTex = true;
                if (et >= 5u) anyHighExtraTex = true;
            }
        }
        const bool needRtReadSync = (cmd.drawFlags & IGGT_FULL_DRAW_RT_READ) != 0u;
        if (needRtReadSync) {
            // Coherent inter-draw Gen12 TileCache + RT + DC + Depth flush (Wa_1409600907:tgl) + L3 RO invalidate!
            const IGU32 rtReadFlush[] = {
                pc | hdc, (1u << 28) | stall | rtFlush | dcFlush | depthStall | depthFlush, 0u, 0u, 0u, 0u,
                pc | (1u << 10), readCaches, 0u, 0u, 0u, 0u,
            };
            w.append(rtReadFlush);
        }

        const IGU32 vsKernel = customVs ? cmd.vsCodeOffset : IG_GTR3D_MVP_VS_OFFSET;
        const IGU32 psKernel = customPs ? cmd.psCodeOffset
            : ((cmd.psMode == IGGT_PS_MODE_TEXTURE_2D) ? IG_GTR3D_TEX_PS_OFFSET
               : ((cmd.psMode == IGGT_PS_MODE_LIT_TEXTURE_2D) ? IG_GTR3D_LIT_TEX_PS_OFFSET : IG_GTR3D_RGB_PS_OFFSET));

        const IGU32 btiPkt[] = {0x782A0000u, drawBtiPtr[d]};
        const bool psSimd16 = customPs && ((cmd.drawFlags & IGGT_FULL_DRAW_PS_SIMD16) != 0u);
        const bool psKills  = customPs && ((cmd.drawFlags & IGGT_FULL_DRAW_PS_KILLS) != 0u);
        const bool psHasUav = customPs && ((cmd.drawFlags & IGGT_FULL_DRAW_PS_HAS_UAV) != 0u);
        bool anyPsBuf = false;
        bool anyCustomBti = (cmd.texBti != 0u) || anyHighExtraTex;
        for (IGU32 et = 0u; et < 15u; ++et) if (cmd.extraTexBti[et] != 0u) anyCustomBti = true;
        for (IGU32 pb = 0u; pb < 8u; ++pb) {
            if (cmd.psBufBti[pb] != 0u) anyCustomBti = true;
            if (cmd.psBufs[pb].gpuVa && cmd.psBufs[pb].bytes) anyPsBuf = true;
        }
        const bool psNativeBti = customPs && ((cmd.drawFlags & IGGT_FULL_DRAW_PS_NATIVE_BTI) != 0u);
        const IGU32 psSampEnc = (cmd.psSamplerRawCount > 4u) ? 4u
                              : ((useTex || anyExtraTex || cmd.psSamplerRawCount > 0u) ? 1u : 0u);
        const bool needBti64 = psNativeBti || psKills || anyPsBuf || anyCustomBti || (cmd.psCodeBytes > 32768u) ||
                               (cmd.psSamplerRawCount > 0u) || (cmd.psScratchExp > 0u);
        const IGU32 psBtiCnt = needBti64 ? 64u : 8u;
        const IGU32 psSamplerPtr = cmd.psSamplerRawCount
            ? (IG_GTFM_SAMPLER16_BASE + d * 256u)
            : (IG_GTFM_SAMPLER4_BASE + d * 64u);
        const IGU32 vsBtiSampPkt[] = {
            0x78260000u, drawBtiPtr[d], // 3DSTATE_BINDING_TABLE_POINTERS_VS (Wave 133: hardware VS texture sampling!)
            0x782B0000u, psSamplerPtr,  // 3DSTATE_SAMPLER_STATE_POINTERS_VS
        };
        const IGU32 vsConstLen = cmd.vsConstGrfs ? cmd.vsConstGrfs : (vsExtra ? 4u : 2u);
        const IGU32 constVs[] = {
            0x78150009u | (IG_GTRT_WB_MOCS << 8),
            0u, vsConstLen << 16, 0u, 0u, 0u, 0u, 0u, 0u,
            IG_GTFM_UNI_VA + d * IG_GTFM_UNI_STRIDE, 0u,
        };
        const IGU32 sbeAttrs = cmd.sbeAttrs ? cmd.sbeAttrs : 4u;
        const IGU32 sbeReadLen = (sbeAttrs + 1u) / 2u;
        const IGU32 vsOutLen = (sbeReadLen < 2u) ? 2u : sbeReadLen;
        const IGU32 vsDw3 = customVs ? (((psSampEnc ? psSampEnc : 1u) << 27) | (psBtiCnt << 18)) : 0u;
        const IGU32 vsDw8 = customVs ? ((1u << 21) | (vsOutLen << 16)) : 0u;
        const IGU32 vsPkt[] = {
            0x78100007u, vsKernel, 0u, vsDw3, 0u, 0u,
            (2u << 20) | (1u << 11),
            (545u << 22) | (1u << 2) | 1u,
            vsDw8,
        };
        const IGU32 sbePkt[] = {
            0x781F0004u, (3u << 28) | (sbeAttrs << 22) | (1u << 21) | (sbeReadLen << 11) | (1u << 5),
            cmd.sbePointSpriteMask, cmd.sbeConstInterpMask, 0xFFFFFFFFu, 0xFFFFFFFFu,
        };
        w.append(btiPkt);
        w.append(vsBtiSampPkt);
        w.append(constVs);
        w.append(vsPkt);
        w.append(sbePkt);

        if (psPush) {
            const IGU32 psConstLen = cmd.psConstGrfs
                ? cmd.psConstGrfs
                : ((cmd.drawFlags & IGGT_FULL_DRAW_PS_EXTRA_CONSTANTS) ? 4u : 2u);
            const IGU32 constPs[] = {
                0x78170009u | (IG_GTRT_WB_MOCS << 8),
                0u, psConstLen << 16, 0u, 0u, 0u, 0u, 0u, 0u,
                IG_GTFM_UNI_VA + d * IG_GTFM_UNI_STRIDE + IG_GTFM_PS_UNI_OFF, 0u,
            };
            w.append(constPs);
        } else {
            const IGU32 constPsOff[] = {0x78170009u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u};
            w.append(constPsOff);
        }

        const IGU32 hasBias = (cmd.depthBiasBits != 0u || cmd.depthSlopeBiasBits != 0u) ? 1u : 0u;
        const IGU32 zClipBits = cmd.depthClamp ? 0u : ((1u << 26) | 1u);
        const IGU32 fillBits = (cmd.fillMode << 5) | (cmd.fillMode << 3);
        const IGU32 biasBits = hasBias ? ((1u << 9) | (1u << 8)) : 0u;
        const IGU32 rasterDw1 = zClipBits | (cmd.frontWinding << 21) | (cmd.cullMode << 16) |
                                biasBits | fillBits | (cmd.scissorEnable << 1);
        const IGU32 depthStencilDw1 =
            ((cmd.depthCompareOp << 5) | (cmd.depthTestEnable << 1) | cmd.depthWriteEnable) |
            (stencilEnabled ? (cmd.stencilDw1 & ~0x000000E3u) : 0u);
        const IGU32 depthStencilDw2 = stencilEnabled ? cmd.stencilDw2 : 0u;
        const IGU32 depthStencilDw3 = stencilEnabled ? cmd.stencilDw3 : 0u;
        const bool indepAlpha = (cmd.blendEnable &&
            (cmd.srcAlphaFactor != cmd.srcColorFactor || cmd.dstAlphaFactor != cmd.dstColorFactor ||
             cmd.alphaBlendOp != cmd.colorBlendOp)) ||
            (rt1Enabled && cmd.rt1BlendEnable &&
            (cmd.rt1SrcAlphaFactor != cmd.rt1SrcColorFactor || cmd.rt1DstAlphaFactor != cmd.rt1DstColorFactor ||
             cmd.rt1AlphaBlendOp != cmd.rt1ColorBlendOp));
        const bool noPs = (cmd.drawFlags & IGGT_FULL_DRAW_NO_PS) != 0u;
        const IGU32 psBlendDw1 = noPs ? 0u : (1u << 30) | (indepAlpha ? (1u << 7) : 0u) |
            (cmd.blendEnable ? ((1u << 29) | (cmd.srcAlphaFactor << 24) |
                                (cmd.dstAlphaFactor << 19) | (cmd.srcColorFactor << 14) |
                                (cmd.dstColorFactor << 9)) : 0u);
        const IGU32 psScratchBits = cmd.psScratchExp ? ((cmd.psScratchExp - 1u) & 0xFu) : 0u;
        const IGU32 psDw3 = (1u << 30) | (psSampEnc << 27) | (psBtiCnt << 18);
        // Gen12 3DSTATE_PS DW4[3:0] = PerThreadScratchSpace (1024 << enc); DW4[31:10]/DW5 = ScratchSpaceBasePointer (0 -> GeneralStateBase = IG_GTFM_SCRATCH_VA).
        const IGU32 psDw4 = psScratchBits;
        IGU32 maxThreadsPerPsd = 63u;
        if (cmd.psScratchExp > 0u) {
            const IGU32 perThreadBytes = 1024u << psScratchBits;
            // Bound concurrent PSD threads across up to 6 Tiger Lake DSS/PSDs (and >= 2*PSD) so
            // hardware scratch slots never exceed GeneralStateBufferSize (IGGT_FULL_SCRATCH_BYTES) or clobber siblings!
            const IGU32 maxSlotThreads = IGGT_FULL_SCRATCH_BYTES / (6u * perThreadBytes);
            if (maxSlotThreads == 0u) return false;
            if (maxSlotThreads - 1u < maxThreadsPerPsd)
                maxThreadsPerPsd = maxSlotThreads - 1u;
        }
        const IGU32 psDw6 = (maxThreadsPerPsd << 23) | (psPush ? (1u << 11) : 0u) |
                            (noPs ? 0u : (psSimd16 ? (1u << 1) : 1u));
        const IGU32 psDw7 = (psSimd16 ? 7u : 4u) << 16;
        const IGU32 psExtraDw1 = noPs ? 0u : (1u << 31) | (psKills ? (1u << 28) : 0u) |
                                 ((cmd.psComputedDepthMode & 3u) << 26) |
                                 (1u << 8) | (psHasUav ? (1u << 2) : 0u);

        const IGU32 drawState[] = {
            0x78210000u, IG_GTHR_SFCLIP_BASE_OFFSET + d * 64u,
            0x78230000u, IG_GTHR_CCVP_BASE_OFFSET + d * 32u,
            0x780F0000u, IG_GTHR_SCISSOR_BASE_OFFSET + d * 32u,
            0x780E0000u, (IG_GTFM_CC_BASE + d * 64u) | 1u,
            0x78500003u, rasterDw1, cmd.depthBiasBits, cmd.depthSlopeBiasBits, cmd.depthBiasClampBits,
            0x784E0002u, depthStencilDw1, depthStencilDw2, depthStencilDw3,
            0x78240000u, (IG_GTHR_BLEND_BASE_OFFSET + d * 64u) | 1u,
            0x784D0000u, psBlendDw1,
            0x782F0000u, psSamplerPtr,
            0x7820000Au, psKernel, 0u, psDw3, psDw4, 0u, psDw6, psDw7, 0u, 0u, 0u, 0u,
            0x784F0000u, psExtraDw1,
            0x784B0000u, cmd.topology,
            0x7B000005u, cmd.topology, cmd.vertexCount, cmd.vertexStart, 1u, 0u, 0u,
        };
        w.append(drawState);
    }

    // Sub-pass 2: Optional direct hardware-scaled live present onto 1920x1080 eDP!
    if (doPresent) {
        const IGU32 syncSubpass[] = {
            pc | hdc, stall | rtFlush | dcFlush | depthStall | depthFlush, 0u, 0u, 0u, 0u,
            pc | (1u << 10), readCaches, 0u, 0u, 0u, 0u,
        };
        const IGU32 nullDepth[] = {
            0x78050006u, (7u << 29) | (1u << 24), 0u, 0u, 0u, IG_GTRT_WB_MOCS, 0u, 0u,
            0x784E0002u, 0u, 0u, 0u,
        };
        const IGU32 presentDrawRect[] = {
            0x79000002u, 0u, ((present->dstHeight - 1u) << 16) | (present->dstWidth - 1u), 0u,
        };
        const IGU32 presentBti[] = {0x782A0000u, IG_GTFM_PRES_SURF_BASE + 128u};
        const IGU32 presentMvp[] = {
            0x78150009u | (IG_GTRT_WB_MOCS << 8),
            0u, 2u << 16, 0u, 0u, 0u, 0u, 0u, 0u,
            IG_GTFM_UNI_VA + IG_GTFM_IDENT_MVP_OFF, 0u,
        };
        const IGU32 presentVs[] = {
            0x78100007u, IG_GTR3D_MVP_VS_OFFSET, 0u, 0u, 0u, 0u,
            (2u << 20) | (1u << 11), (545u << 22) | (1u << 2) | 1u, 0u,
        };
        const IGU32 presentConstPsOff[] = {0x78170009u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u};
        const IGU32 presentSbe[] = {
            0x781F0004u, (3u << 28) | (4u << 22) | (1u << 21) | (2u << 11) | (1u << 5),
            0u, 0u, 0xFFFFFFFFu, 0xFFFFFFFFu,
        };
        const IGU32 presentState[] = {
            0x78210000u, IG_GTFM_PRES_SFCLIP_OFF,
            0x78230000u, IG_GTFM_PRES_CCVP_OFF,
            0x780F0000u, IG_GTFM_PRES_SCISSOR_OFF,
            0x78500003u, (1u << 26) | (IGGT_CULL_NONE << 16) | 1u, 0u, 0u, 0u,
            0x78240000u, IG_GTFM_PRES_BLEND_OFF | 1u,
            0x784D0000u, 1u << 30,
            0x782F0000u, IG_GTFM_PRES_SAMPLER_OFF,
            0x7820000Au, IG_GTR3D_TEX_PS_OFFSET, 0u, (1u << 30) | (1u << 27) | (2u << 18),
            0u, 0u, (63u << 23) | 1u, 4u << 16, 0u, 0u, 0u, 0u,
            0x784F0000u, (1u << 31) | (1u << 8),
            0x784B0000u, IGGT_TOPO_TRISTRIP,
            0x7B000005u, IGGT_TOPO_TRISTRIP, 4u, IG_GTFM_PRESENT_QUAD_VERT, 1u, 0u, 0u,
        };
        w.append(syncSubpass);
        w.append(nullDepth);
        w.append(presentDrawRect);
        w.append(presentBti);
        w.append(presentMvp);
        w.append(presentVs);
        w.append(presentSbe);
        w.append(presentConstPsOff);
        w.append(presentState);
    }

    const IGU32 finalFlush[] = {
        pc | hdc, (1u << 28) | (1u << 30) | stall | (1u << 14) | depthStall | rtFlush | (1u << 7) | dcFlush | depthFlush,
        IG_GTRT_FENCE_VA + IG_GTRT_FLUSH_MARKER, 0u, sequence, 0u,
        IG_GT_MI_OPCODE_BB_END_I915_0x0A << 23,
    };
    w.append(finalFlush);
    if (w.overflowed) return false;
    if (outBatchDwords) *outBatchDwords = w.count;
    return true;
}

// Selector 21: programmable compute dispatch.
// Binds BTI 0 = input buffer (inBufOffset..), BTI 1 = output buffer (outBufOffset..),
// pushes 64 bytes of paramsBits[0..15] via GPGPU_WALKER indirect data into r1..r2,
// executes custom validated GEN12 12p1 shader at csCodeOffset!
static inline bool igGtRcsFullValidateComputeRequest(const IgGtFullComputeRequest *req,
                                                     const IGU32 *codeHeapDwords)
{
    static_assert((IGGT_RENDER_FLAG_RELEASE_AFTER + IGGT_FULL_FLAG_FLUSH_CODE +
                   IGGT_FULL_COMPUTE_SIMD16 + IGGT_FULL_COMPUTE_SIMD32 +
                   IGGT_FULL_COMPUTE_BIND_TEX + IGGT_FULL_COMPUTE_RAW_INDIRECT +
                   IGGT_FULL_COMPUTE_TEX_TILEY + IGGT_FULL_COMPUTE_SAMPLER_UNORM +
                   IGGT_FULL_COMPUTE_SAMPLER_NEAREST + IGGT_FULL_COMPUTE_SAMPLER_BORDER +
                   IGGT_FULL_COMPUTE_TEX_EXTENDED + IGGT_FULL_COMPUTE_LARGE_TEX +
                   IGGT_FULL_COMPUTE_SAMPLER_WRAP + IGGT_FULL_COMPUTE_SAMPLER_MIRROR) ==
                  (IGGT_RENDER_FLAG_RELEASE_AFTER | IGGT_FULL_FLAG_FLUSH_CODE |
                   IGGT_FULL_COMPUTE_SIMD16 | IGGT_FULL_COMPUTE_SIMD32 |
                   IGGT_FULL_COMPUTE_BIND_TEX | IGGT_FULL_COMPUTE_RAW_INDIRECT |
                   IGGT_FULL_COMPUTE_TEX_TILEY | IGGT_FULL_COMPUTE_SAMPLER_UNORM |
                   IGGT_FULL_COMPUTE_SAMPLER_NEAREST | IGGT_FULL_COMPUTE_SAMPLER_BORDER |
                   IGGT_FULL_COMPUTE_TEX_EXTENDED | IGGT_FULL_COMPUTE_LARGE_TEX |
                   IGGT_FULL_COMPUTE_SAMPLER_WRAP | IGGT_FULL_COMPUTE_SAMPLER_MIRROR),
                  "Compute dispatch flag bits must be pairwise disjoint");
    if (!req) return false;
    const IGU32 allowed = IGGT_RENDER_FLAG_RELEASE_AFTER | IGGT_FULL_FLAG_FLUSH_CODE |
                          IGGT_FULL_COMPUTE_SIMD16 | IGGT_FULL_COMPUTE_SIMD32 |
                          IGGT_FULL_COMPUTE_BIND_TEX | IGGT_FULL_COMPUTE_RAW_INDIRECT |
                          IGGT_FULL_COMPUTE_TEX_TILEY | IGGT_FULL_COMPUTE_SAMPLER_UNORM |
                          IGGT_FULL_COMPUTE_SAMPLER_NEAREST | IGGT_FULL_COMPUTE_SAMPLER_BORDER |
                          IGGT_FULL_COMPUTE_TEX_EXTENDED | IGGT_FULL_COMPUTE_LARGE_TEX |
                          IGGT_FULL_COMPUTE_SAMPLER_WRAP | IGGT_FULL_COMPUTE_SAMPLER_MIRROR;
    if ((req->flags & ~allowed) != 0u) return false;
    const IGU32 addrFlags = req->flags & (IGGT_FULL_COMPUTE_SAMPLER_BORDER |
                                          IGGT_FULL_COMPUTE_SAMPLER_WRAP |
                                          IGGT_FULL_COMPUTE_SAMPLER_MIRROR);
    if ((addrFlags & (addrFlags - 1u)) != 0u) return false; // mutually exclusive sampler address modes
    if ((req->flags & (IGGT_FULL_COMPUTE_SIMD16 | IGGT_FULL_COMPUTE_SIMD32)) ==
        (IGGT_FULL_COMPUTE_SIMD16 | IGGT_FULL_COMPUTE_SIMD32))
        return false;
    if (!igGtRcsFullValidateShader(codeHeapDwords, req->csCodeOffset, req->csCodeBytes)) return false;
    if ((req->inBufOffset & 63u) != 0u || req->inBufBytes < 4u || (req->inBufBytes & 3u) != 0u ||
        req->inBufOffset > IGGT_FULL_DATA_BYTES || req->inBufBytes > IGGT_FULL_DATA_BYTES - req->inBufOffset)
        return false;
    if ((req->outBufOffset & 63u) != 0u || req->outBufBytes < 4u || (req->outBufBytes & 3u) != 0u ||
        req->outBufOffset > IGGT_FULL_DATA_BYTES || req->outBufBytes > IGGT_FULL_DATA_BYTES - req->outBufOffset)
        return false;
    const IGU32 groupZ = req->groupCountZ ? req->groupCountZ : 1u;
    const IGU32 simdMask = (req->flags & IGGT_FULL_COMPUTE_SIMD32) ? 0xFFFFFFFFu
                         : ((req->flags & IGGT_FULL_COMPUTE_SIMD16) ? 0xFFFFu : 0xFFu);
    if (req->groupCountX == 0u || req->groupCountX > 4096u ||
        req->groupCountY == 0u || req->groupCountY > 2048u ||
        groupZ > IGGT_FULL_COMPUTE_MAX_GROUPS_Z ||
        static_cast<IGU64>(req->groupCountX) * req->groupCountY * groupZ > 4194304ull ||
        req->threadsPerGroup == 0u || req->threadsPerGroup > 128u ||
        req->slmSizeEnc > 7u || req->barrierEnable > 1u ||
        (req->rightExecMask != 0u && (req->rightExecMask & ~simdMask) != 0u))
        return false;
    if (req->threadsPerGroup > 64u) {
        // Must factor cleanly into tw * th == threadsPerGroup with tw <= 64, th <= 64 for GPGPU_WALKER DW4!
        bool factored = false;
        for (IGU32 th = 2u; th <= 64u; ++th) {
            if ((req->threadsPerGroup % th) == 0u && (req->threadsPerGroup / th) <= 64u) {
                factored = true;
                break;
            }
        }
        if (!factored) return false;
    }
    const bool texTileY = (req->flags & IGGT_FULL_COMPUTE_TEX_TILEY) != 0u;
    const bool texExt = (req->flags & IGGT_FULL_COMPUTE_TEX_EXTENDED) != 0u;
    const bool rawIndir = (req->flags & IGGT_FULL_COMPUTE_RAW_INDIRECT) != 0u;
    const IGU32 minTexBti = rawIndir ? 0u : 2u;
    if ((texTileY || texExt) && (req->flags & IGGT_FULL_COMPUTE_BIND_TEX) == 0u) return false;
    const bool largeTextures=(req->flags & IGGT_FULL_COMPUTE_LARGE_TEX)!=0u;
    if (largeTextures && !texExt) return false;
    const IGU32 texPoolBytes = largeTextures ? IGGT_FULL_LARGE_TEX_BYTES : (texExt ? IGGT_FULL_COMPUTE_TEX_EXT_BYTES : IGGT_FULL_TEX_BYTES);
    const IGU32 maxTexW = texExt ? IGGT_FULL_EXT_TEX_DIM : IGGT_FULL_MAX_TEX_DIM;
    const IGU32 maxTexH = texExt ? IGGT_FULL_EXT_TEX_DIM : IGGT_FULL_MAX_TEX_DIM;
    const IGU32 maxTexPitch = texExt ? 32768u : 8192u;
    if ((req->flags & IGGT_FULL_COMPUTE_BIND_TEX) != 0u) {
        const bool hasTexOut = (req->texWidth != 0u || req->texHeight != 0u);
        const bool hasTexIn = (req->texInWidth != 0u || req->texInHeight != 0u);
        const bool hasTexIn2 = (req->texIn2Width != 0u || req->texIn2Height != 0u);
        if (!hasTexOut && !hasTexIn && !hasTexIn2) return false;
        const IGU32 pitchAlign = texTileY ? 127u : 63u;
        if (hasTexOut) {
            const IGU32 bpp = igGtRcsFullSurfaceBpp(req->texFormat);
            const IGU32 texRows = texTileY ? ((req->texHeight + 31u) & ~31u) : req->texHeight;
            if (!bpp || req->texBti < minTexBti || req->texBti > 30u ||
                req->texWidth == 0u || req->texWidth > maxTexW ||
                req->texHeight == 0u || req->texHeight > maxTexH ||
                req->texPitchBytes < req->texWidth * bpp || (req->texPitchBytes & pitchAlign) != 0u ||
                req->texPitchBytes > maxTexPitch || (req->texOffset & 4095u) != 0u ||
                req->texOffset > texPoolBytes ||
                static_cast<IGU64>(req->texPitchBytes) * texRows > texPoolBytes - req->texOffset)
                return false;
        }
        if (hasTexIn) {
            const IGU32 inBpp = igGtRcsFullSurfaceBpp(req->texInFormat);
            const IGU32 inRows = texTileY ? ((req->texInHeight + 31u) & ~31u) : req->texInHeight;
            if (!inBpp || req->texInBti < minTexBti || req->texInBti > 30u ||
                (hasTexOut && req->texInBti == req->texBti) ||
                req->texInWidth == 0u || req->texInWidth > maxTexW ||
                req->texInHeight == 0u || req->texInHeight > maxTexH ||
                req->texInPitchBytes < req->texInWidth * inBpp || (req->texInPitchBytes & pitchAlign) != 0u ||
                req->texInPitchBytes > maxTexPitch || (req->texInOffset & 4095u) != 0u ||
                req->texInOffset > texPoolBytes ||
                static_cast<IGU64>(req->texInPitchBytes) * inRows > texPoolBytes - req->texInOffset)
                return false;
        }
        if (hasTexIn2) {
            const IGU32 in2Bpp = igGtRcsFullSurfaceBpp(req->texIn2Format);
            const IGU32 in2Rows = texTileY ? ((req->texIn2Height + 31u) & ~31u) : req->texIn2Height;
            if (!in2Bpp || req->texIn2Bti < minTexBti || req->texIn2Bti > 30u ||
                (hasTexOut && req->texIn2Bti == req->texBti) ||
                (hasTexIn && req->texIn2Bti == req->texInBti) ||
                req->texIn2Width == 0u || req->texIn2Width > maxTexW ||
                req->texIn2Height == 0u || req->texIn2Height > maxTexH ||
                req->texIn2PitchBytes < req->texIn2Width * in2Bpp || (req->texIn2PitchBytes & pitchAlign) != 0u ||
                req->texIn2PitchBytes > maxTexPitch || (req->texIn2Offset & 4095u) != 0u ||
                req->texIn2Offset > texPoolBytes ||
                static_cast<IGU64>(req->texIn2PitchBytes) * in2Rows > texPoolBytes - req->texIn2Offset)
                return false;
        }
    }
    if ((req->flags & IGGT_FULL_COMPUTE_RAW_INDIRECT) != 0u) {
        if (req->indirectDataBytes < 32u || req->indirectDataBytes > 16384u ||
            (req->indirectDataBytes & 31u) != 0u ||
            req->curbeReadRegs == 0u || req->curbeReadRegs > 32u ||
            req->crossThreadRegs > 32u)
            return false;
    }
    return true;
}

static inline void igGtRcsFullWriteRawBufSurf(IGU32 out[16], IGU32 gpuVa, IGU32 bytes)
{
    for (IGU32 i = 0u; i < 16u; ++i) out[i] = 0u;
    const IGU32 n1 = bytes - 1u;
    out[0] = 0x87FD4000u; // SURFTYPE_BUFFER (4<<29) | RAW (0x1FF<<18) | VerticalAlign=1 | HAlign=4
    out[1] = IG_GTRT_WB_MOCS << 24;
    out[2] = (n1 & 0x7Fu) | (((n1 >> 7) & 0x3FFFu) << 16);
    out[3] = ((n1 >> 21) & 0x3FFu) << 21;
    out[5] = 0x00004000u;
    out[8] = gpuVa;
    out[9] = 0u;
}

static inline void igGtRcsFullWrite2dTexSurf(IGU32 out[16], IGU32 gpuVa, IGU32 width, IGU32 height,
                                            IGU32 pitchBytes, IGU32 fmt, bool tileY = false)
{
    for (IGU32 i = 0u; i < 16u; ++i) out[i] = 0u;
    const IGU32 resolved = igGtRcsFullResolveSurfaceFormat(fmt);
    const IGU32 qpitch = tileY ? (((height + 3u) & ~3u) / 4u) : 0u;
    out[0] = (1u << 29) | (resolved << 18) | (1u << 16) | (1u << 14) | (tileY ? (3u << 12) : 0u);
    out[1] = (1u << 31) | (IG_GTRT_WB_MOCS << 24) | (qpitch & 0x7FFFu);
    out[2] = ((height - 1u) << 16) | (width - 1u);
    out[3] = pitchBytes - 1u;
    out[5] = 0x00004000u; // CoherencyType=IA_COHERENT, MipTailStartLOD=0 (matches Gen12 typed surface write)
    out[7] = (4u << 25) | (5u << 22) | (6u << 19) | (7u << 16);
    out[8] = gpuVa;
    out[9] = 0u;
}

static inline bool igGtRcsFullWriteComputeImage(IGU32 *basePool, IGU32 baseBytes,
                                                IGU32 *arena, IGU32 arenaBytes,
                                                const IgGtFullComputeRequest *req,
                                                IGU32 sequence,
                                                IGU32 *outBatchDwords)
{
    if (outBatchDwords) *outBatchDwords = 0u;
    if (!basePool || baseBytes < IG_GTHR_BASE_BYTES ||
        !arena || arenaBytes < IGGT_FULL_ARENA_BYTES || !sequence)
        return false;
    const IGU32 *codeHeap = arena + IGGT_FULL_CODE_OFFSET / sizeof(IGU32);
    if (!igGtRcsFullValidateComputeRequest(req, codeHeap)) return false;

    auto *arenaBytesPtr = reinterpret_cast<unsigned char *>(arena);
    auto arenaDw = [&](IGU32 off) -> IGU32 * { return arena + off / sizeof(IGU32); };
    auto zeroDw = [](IGU32 *p, IGU32 n) { for (IGU32 i = 0u; i < n; ++i) p[i] = 0u; };

    const bool rawIndirect = (req->flags & IGGT_FULL_COMPUTE_RAW_INDIRECT) != 0u;
    basePool[(IG_GTRT_FENCE_VA + IG_GTRT_FLUSH_MARKER) / 4u] = 0u;
    basePool[(IG_GTRT_FENCE_VA + IG_GTRT_ENTRY_MARKER) / 4u] = 0u;
    basePool[(IG_GTRT_FENCE_VA + IG_GTRT_STATE_MARKER) / 4u] = 0u;
    basePool[IG_GTRT_FENCE_VA / 4u + 1u] = 0u;
    zeroDw(arenaDw(IGGT_FULL_DYN_OFFSET), 64u);
    if (!rawIndirect) zeroDw(arenaDw(IGGT_FULL_UNI_OFFSET), 64u);
    zeroDw(arenaDw(IGGT_FULL_SURF_OFFSET), 192u);

    // Surface states: +0x00 = SURFTYPE_NULL (safe sink for any unbound BTI),
    // BTI 0 = input (+0x40), BTI 1 = output (+0x80),
    // optional compute 2D textures at +0xC0 / +0x100 / +0x180,
    // binding table: 8 entries at +0x140 (BTIs 0..7) OR 31 entries at +0x200 when any BTI >= 8 (e.g. iconservicesagent).
    IGU32 inSurf[16], outSurf[16];
    const IGU32 nullSurf[16] = {7u << 29};
    igGtRcsFullWriteRawBufSurf(inSurf, IG_GTFM_DATA_VA + req->inBufOffset, req->inBufBytes);
    igGtRcsFullWriteRawBufSurf(outSurf, IG_GTFM_DATA_VA + req->outBufOffset, req->outBufBytes);
    IGU32 bti[32] = {};
    bti[0] = 0x40u; bti[1] = 0x80u;
    unsigned char *surfPtr = arenaBytesPtr + IGGT_FULL_SURF_OFFSET;
    igGtRcsTriangleCopyRecord(surfPtr, 0x00u, nullSurf);
    igGtRcsTriangleCopyRecord(surfPtr, 0x40u, inSurf);
    igGtRcsTriangleCopyRecord(surfPtr, 0x80u, outSurf);
    const bool bindTex = (req->flags & IGGT_FULL_COMPUTE_BIND_TEX) != 0u;
    const bool texTileY = (req->flags & IGGT_FULL_COMPUTE_TEX_TILEY) != 0u;
    const IGU32 compTexBaseVa = (req->flags & IGGT_FULL_COMPUTE_LARGE_TEX) ? IGGT_FULL_LARGE_TEX_VA :
                                (req->flags & IGGT_FULL_COMPUTE_TEX_EXTENDED) ? IG_GTFM_COLOR_VA : IG_GTFM_TEX_VA;
    bool useWideBti = false;
    if (bindTex) {
        if (req->texWidth != 0u && req->texHeight != 0u) {
            IGU32 texSurf[16];
            igGtRcsFullWrite2dTexSurf(texSurf, compTexBaseVa + req->texOffset,
                                      req->texWidth, req->texHeight, req->texPitchBytes, req->texFormat, texTileY);
            igGtRcsTriangleCopyRecord(surfPtr, 0xC0u, texSurf);
            bti[req->texBti] = 0xC0u;
            if (req->texBti >= 8u) useWideBti = true;
        }
        if (req->texInWidth != 0u && req->texInHeight != 0u) {
            IGU32 texInSurf[16];
            igGtRcsFullWrite2dTexSurf(texInSurf, compTexBaseVa + req->texInOffset,
                                      req->texInWidth, req->texInHeight, req->texInPitchBytes, req->texInFormat, texTileY);
            igGtRcsTriangleCopyRecord(surfPtr, 0x100u, texInSurf);
            bti[req->texInBti] = 0x100u;
            if (req->texInBti >= 8u) useWideBti = true;
        }
        if (req->texIn2Width != 0u && req->texIn2Height != 0u) {
            IGU32 texIn2Surf[16];
            igGtRcsFullWrite2dTexSurf(texIn2Surf, compTexBaseVa + req->texIn2Offset,
                                      req->texIn2Width, req->texIn2Height, req->texIn2PitchBytes, req->texIn2Format, texTileY);
            igGtRcsTriangleCopyRecord(surfPtr, 0x180u, texIn2Surf);
            bti[req->texIn2Bti] = 0x180u;
            if (req->texIn2Bti >= 8u) useWideBti = true;
        }
    }
    if (useWideBti) {
        igGtRcsTriangleCopyRecord(surfPtr, 0x200u, bti);
    } else {
        IGU32 bti8[8] = {bti[0], bti[1], bti[2], bti[3], bti[4], bti[5], bti[6], bti[7]};
        igGtRcsTriangleCopyRecord(surfPtr, 0x140u, bti8);
    }

    // Indirect / CURBE uniform payload: either caller-staged raw indirect buffer (RAW_INDIRECT)
    // or fixed 64B (2 GRFs) paramsBits -> r1..r2.
    if (!rawIndirect)
        igGtRcsTriangleCopyRecord(arenaBytesPtr + IGGT_FULL_UNI_OFFSET, 0u, req->paramsBits);

    // INTERFACE_DESCRIPTOR_DATA (8 dwords at IG_GTFM_DYN_VA + 0)
    // DW2 = 0x00180000u (DenormMode=1 | ThreadPreemptionDisable=1, matching silicon-proven IntelGtRcsCompute.hpp)
    // Whenever BIND_TEX is active, populate all 4 SAMPLER_STATE slots at DYN_VA + 0x40..0x7F
    // (SamplerCount=1 covers 1..4 samplers, right before the 64B zeroed border color at DYN_VA + 0x80).
    const bool hasComputeSampler = bindTex;
    if (hasComputeSampler) {
        const bool cNearest = (req->flags & IGGT_FULL_COMPUTE_SAMPLER_NEAREST) != 0u;
        const bool cBorder = (req->flags & IGGT_FULL_COMPUTE_SAMPLER_BORDER) != 0u;
        const bool cWrap = (req->flags & IGGT_FULL_COMPUTE_SAMPLER_WRAP) != 0u;
        const bool cMirror = (req->flags & IGGT_FULL_COMPUTE_SAMPLER_MIRROR) != 0u;
        const IGU32 cFilt = cNearest ? IGGT_FILTER_NEAREST : IGGT_FILTER_LINEAR;
        const IGU32 cRound = cNearest ? 0u : (0x3Fu << 13);
        const IGU32 cAddr = cBorder ? IGGT_ADDR_CLAMP_BORDER
                          : (cWrap ? IGGT_ADDR_WRAP
                          : (cMirror ? IGGT_ADDR_MIRROR : IGGT_ADDR_CLAMP));
        const IGU32 unormBit = (req->flags & IGGT_FULL_COMPUTE_SAMPLER_UNORM) ? (1u << 10) : 0u;
        // DW2 = IG_GTFM_BORDER_COLOR_OFFSET (0x80u) points to zeroed 64B transparent-black SAMPLER_BORDER_COLOR_STATE.
        const IGU32 compSampler[4] = {
            (2u << 27) | (cFilt << 17) | (cFilt << 14),
            0u, cBorder ? IG_GTFM_BORDER_COLOR_OFFSET : 0u,
            cRound | unormBit | (cAddr << 6) | (cAddr << 3) | cAddr,
        };
        for (IGU32 si = 0u; si < 4u; ++si)
            igGtRcsTriangleCopyRecord(arenaBytesPtr + IGGT_FULL_DYN_OFFSET, 0x40u + si * 16u, compSampler);
    }
    const IGU32 btiPtr = useWideBti ? 0x200u : 0x140u;
    const IGU32 btiCount = useWideBti ? 31u : (bindTex ? 8u : 2u);
    const IGU32 iddCurbeLen = rawIndirect ? req->curbeReadRegs : 2u;
    const IGU32 iddCrossLen = rawIndirect ? req->crossThreadRegs : 2u;
    const IGU32 walkerIndirectBytes = rawIndirect ? req->indirectDataBytes : 64u;
    const IGU32 iddDw6 = req->threadsPerGroup |
                         ((req->slmSizeEnc & 7u) << 16) |
                         (req->barrierEnable ? (1u << 21) : 0u);
    const IGU32 idd[8] = {
        req->csCodeOffset, 0u, 0x00180000u,
        hasComputeSampler ? (0x40u | (1u << 2)) : 0u,
        btiPtr | btiCount,       // BTI pointer 0x140 (2/8) or 0x200 (31)
        iddCurbeLen << 16,       // ConstantURBEntryReadLength (in GRFs), offset = 0
        iddDw6,                  // NumberOfThreadsInGPGPUThreadGroup | SLMSize | BarrierEnable
        iddCrossLen,             // CrossThreadConstantDataReadLength (in GRFs)
    };
    igGtRcsTriangleCopyRecord(arenaBytesPtr + IGGT_FULL_DYN_OFFSET, 0u, idd);

    const bool simd16 = (req->flags & IGGT_FULL_COMPUTE_SIMD16) != 0u;
    const bool simd32 = (req->flags & IGGT_FULL_COMPUTE_SIMD32) != 0u;
    const IGU32 simdMode = simd32 ? 2u : (simd16 ? 1u : 0u);
    const IGU32 execMask = simd32 ? 0xFFFFFFFFu : (simd16 ? 0xFFFFu : 0xFFu);
    const IGU32 groupZ = req->groupCountZ ? req->groupCountZ : 1u;
    const IGU32 rightMask = req->rightExecMask ? (req->rightExecMask & execMask) : execMask;
    const IGU32 bottomMask = req->bottomExecMask ? req->bottomExecMask : 0xFFFFFFFFu;
    IGU32 *batchDst = arenaDw(IGGT_FULL_BATCH_OFFSET);
    IgGtRcs3dRenderBatchWriter w = {batchDst, IG_GTFM_BATCH_MAX_DWORDS, 0u, false};
    const IGU32 pc = IG_GTR3D_PIPE_CONTROL_HEADER_I915_0x7A000004;
    const IGU32 stall = IG_GTR3D_PIPE_CONTROL_CS_STALL_I915_0x00100000;
    const IGU32 hdc = IG_GTR3D_PIPE_CONTROL_HDC_FLUSH_I915_0x00000200;
    const IGU32 dcFlush = 1u << 5;
    const IGU32 readCaches = (1u << 11) | (1u << 10) | (1u << 4) | (1u << 3) | (1u << 2);

    IGU32 walkerThreadDw4 = req->threadsPerGroup - 1u;
    if (req->threadsPerGroup > 64u) {
        IGU32 th = 2u;
        while (th <= 64u && ((req->threadsPerGroup % th) != 0u || (req->threadsPerGroup / th) > 64u)) ++th;
        const IGU32 tw = req->threadsPerGroup / th;
        walkerThreadDw4 = ((th - 1u) << 8) | (tw - 1u);
    }
    const IGU32 vfeMaxThreadsDw3 = ((req->threadsPerGroup > 112u ? 127u : 111u) << 16) | 0x100u;
    const IGU32 batch[] = {
        (0x20u << 23) | 2u, IG_GTRT_FENCE_VA + IG_GTRT_ENTRY_MARKER, 0u, sequence,
        0x11000001u, 0x00002580u, 0x00060002u,
        pc, stall | (1u << 12) | dcFlush | 1u, 0u, 0u, 0u, 0u,
        pc, readCaches, 0u, 0u, 0u, 0u,
        0x69041312u, // PIPELINE_SELECT: GPGPU (same silicon-proven word as IntelGtRcsCompute.hpp)
        0x11000001u, 0x00007034u, 0x60000321u,
        pc, stall, 0u, 0u, 0u, 0u,
        0x11000001u, 0x0000E404u, 0x00000100u,
        pc, stall | (1u << 12) | dcFlush | 1u, 0u, 0u, 0u, 0u,
        // MEDIA_VFE_STATE (9 dwords: 112/128 threads max, URB size 0x7C0 matching Apple)
        0x70000007u, 0u, 0u, vfeMaxThreadsDw3, 0u, 0x07C00000u, 0u, 0u, 0u,
        pc, stall | (1u << 10) | dcFlush, 0u, 0u, 0u, 0u,
        // Gen12 STATE_BASE_ADDRESS (22 dwords) pointing into Full-Metal Arena (L3+LLC WB MOCS[2]!)
        0x61010014u,
        (IG_GTRT_WB_MOCS << 4) | 1u, 0u, (IG_GTRT_WB_MOCS << 16),
        IG_GTFM_SURF_VA | (IG_GTRT_WB_MOCS << 4) | 1u, 0u,
        IG_GTFM_DYN_VA | (IG_GTRT_WB_MOCS << 4) | 1u, 0u,
        IG_GTFM_UNI_VA | (IG_GTRT_WB_MOCS << 4) | 1u, 0u,
        IG_GTFM_CODE_VA | (IG_GTRT_WB_MOCS << 4) | 1u, 0u,
        0xFFFFF001u,
        ((IGGT_FULL_DYN_BYTES / 4096u) << 12) | 1u,
        ((IGGT_FULL_UNI_BYTES / 4096u) << 12) | 1u,
        ((IGGT_FULL_CODE_BYTES / 4096u) << 12) | 1u,
        IG_GTFM_SURF_VA | (IG_GTRT_WB_MOCS << 4) | 1u, 0u,
        ((IGGT_FULL_SURF_BYTES / 4096u) - 1u) << 12,
        (IG_GTRT_WB_MOCS << 4) | 1u, 0u, 0u,
        pc, stall, 0u, 0u, 0u, 0u,
        // MEDIA_INTERFACE_DESCRIPTOR_LOAD (4 dwords, 1 descriptor = 32B at offset 0)
        0x70020002u, 0u, 32u, 0u,
        (0x20u << 23) | 2u, IG_GTRT_FENCE_VA + IG_GTRT_STATE_MARKER, 0u, sequence,
        // GPGPU_WALKER (15 dwords)
        0x7105000Du,
        0u,                                                    // InterfaceDescriptorOffset = 0
        walkerIndirectBytes,                                   // IndirectDataLength (64B or raw indirect)
        0u,                                                    // IndirectDataStartAddress = 0
        (simdMode << 30) | walkerThreadDw4,
        0u, 0u, req->groupCountX,                              // X start, rsvd, dim
        0u, 0u, req->groupCountY,                              // Y start, rsvd, dim
        0u, groupZ,                                            // Z start, dim
        rightMask,                                             // RightExecutionMask
        bottomMask,                                            // BottomExecutionMask
        // Flush HDC + DC + CS_STALL + write flush checkpoint + MI_BATCH_BUFFER_END
        pc | hdc, (1u << 28) | (1u << 30) | stall | (1u << 14) | (1u << 7) | dcFlush,
        IG_GTRT_FENCE_VA + IG_GTRT_FLUSH_MARKER, 0u, sequence, 0u,
        IG_GT_MI_OPCODE_BB_END_I915_0x0A << 23,
    };
    w.append(batch);
    if (w.overflowed) return false;
    if (outBatchDwords) *outBatchDwords = w.count;
    return true;
}

#endif // IntelGtRcsFullMetal_hpp
