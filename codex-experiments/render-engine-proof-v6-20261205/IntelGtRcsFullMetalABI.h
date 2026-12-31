/* SPDX-License-Identifier: MIT */
/* Shared userspace/kernel ABI for Tiger Lake Full Metal (16 MiB shared PPGTT
 * arena in pd[16..23], 1280x720 HD 3D + live 1920x1080 eDP scanout present,
 * custom compiled Tiger Lake 12p1 VS/PS/CS shaders, fragment push constants,
 * and unified compute + render on one Metal device). */
#ifndef IntelGtRcsFullMetalABI_h
#define IntelGtRcsFullMetalABI_h

#include "IntelGtRcs3dHighResABI.h"

#define IGGT_FULL_RENDER_SELECTOR        20u
#define IGGT_FULL_COMPUTE_SELECTOR       21u
#define IGGT_FULL_ARENA_MEMORY_TYPE      2u

#define IGGT_FULL_METAL_CAPABILITY       "GTRcsFullMetalSupported"
#define IGGT_FULL_COMPUTE_CAPABILITY     "GTRcsFullComputeSupported"
#define IGGT_FULL_MULTI_CAPABILITY       "GTRcsFullMetalMultiClient"

/* Fixed 24 MiB command/attachment layout at PD[16..27]. Additional private
 * texture pages follow in CPU memory, but use a disjoint GPU address range
 * above the scanout and presentation windows. Existing shader VAs stay fixed. */
#define IGGT_FULL_ARENA_BASE_VA          0x02000000u
#define IGGT_FULL_LARGE_TEX_OFFSET       (24u * 1024u * 1024u)
/* 3840x2160 RGBA16F plus R16 and half-resolution RG16 planes take
 * 91,238,400 bytes before padding. Keep a 2 MiB-aligned PD span. */
#define IGGT_FULL_LARGE_TEX_BYTES        (96u * 1024u * 1024u)
#define IGGT_FULL_LARGE_TEX_VA           0x10000000u
#define IGGT_FULL_ARENA_BYTES            (IGGT_FULL_LARGE_TEX_OFFSET + IGGT_FULL_LARGE_TEX_BYTES)
#define IGGT_FULL_ARENA_PAGES            (IGGT_FULL_ARENA_BYTES / 4096u)
#define IGGT_FULL_ARENA_FIRST_PD         16u
#define IGGT_FULL_ARENA_PT_COUNT         (IGGT_FULL_ARENA_PAGES / 512u)
#define IGGT_FULL_MAX_CLIENTS            16u

#define IGGT_FULL_COLOR_OFFSET           0x0000000u /* 8.0 MiB: up to 1920x1080 BGRA8 (pitch 7680) */
#define IGGT_FULL_COLOR_BYTES            0x0800000u
#define IGGT_FULL_DEPTH_OFFSET           0x0800000u /* 8.5 MiB: up to 1920x1080 D32F TileY (pitch 7680, 1088 rows) */
#define IGGT_FULL_DEPTH_BYTES            0x0880000u
#define IGGT_FULL_TEX_OFFSET             0x1080000u /* 2.5 MiB: sampled 2D textures (11.0 MiB with TEX_EXTENDED) */
#define IGGT_FULL_TEX_BYTES              0x0280000u
#define IGGT_FULL_DATA_OFFSET            0x1300000u /* 2.0 MiB: vertices (65536x32B) or compute buffers */
#define IGGT_FULL_DATA_BYTES             0x0200000u
#define IGGT_FULL_CODE_OFFSET            0x1500000u /* 1.0 MiB: built-in (0..64K) + custom GEN12 shaders */
#define IGGT_FULL_CODE_BYTES             0x0100000u
#define IGGT_FULL_CUSTOM_CODE_MIN        0x0010000u /* First 64 KiB reserved for kernel built-ins */
#define IGGT_FULL_BATCH_OFFSET           0x1600000u /* 128 KiB: RCS0 command batch (32768 dwords) */
#define IGGT_FULL_BATCH_BYTES            0x0020000u
#define IGGT_FULL_SCRATCH_OFFSET         0x1620000u /* 1.5 MiB: per-thread PS scratch space (BTI 0xFF A32; fits 96 EUs x 7 = 672 threads @ 2 KiB/thread) */
#define IGGT_FULL_SCRATCH_BYTES          0x0180000u
#define IGGT_FULL_DYN_OFFSET             0x17A0000u /* 128 KiB: dynamic state heap (<= 48 KiB used: 0x0000..0xBFFF) */
#define IGGT_FULL_DYN_BYTES              0x0020000u
#define IGGT_FULL_UNI_OFFSET             0x17C0000u /* 128 KiB: VS/PS/CS uniform buffers */
#define IGGT_FULL_UNI_BYTES              0x0020000u
#define IGGT_FULL_SURF_OFFSET            0x17E0000u /* 128 KiB: RENDER_SURFACE_STATE & binding tables */
#define IGGT_FULL_SURF_BYTES             0x0020000u

#define IGGT_FULL_MAX_WIDTH              2048u
#define IGGT_FULL_MAX_HEIGHT             1088u
#define IGGT_FULL_MAX_TALL_HEIGHT        2048u /* Color-only/stencil RT0 max height when !DEPTH && !RT1 */
#define IGGT_FULL_PITCH_BYTES            7680u /* Legacy 1920*4 pitch; >7680 row widths use 128B-aligned rtPitch */
#define IGGT_FULL_MAX_TEX_DIM            1024u
#define IGGT_FULL_EXT_TEX_DIM            4096u /* Large sampled textures: still bounded by pitch and actual pool bytes */
#define IGGT_FULL_MAX_COLOR_DIM          4096u /* RT without depth or a second color attachment */
#define IGGT_FULL_SURF_BUDGET            368u  /* 64-byte records in the dynamic part of the surface heap */
#define IGGT_FULL_MAX_VERTICES           65528u /* Verts 65528..65535 reserved for clear + present/RT1-clear quads */
#define IGGT_FULL_MAX_DRAWS              64u
#define IGGT_FULL_MAX_SHADER_BYTES       655360u
#define IGGT_FULL_PASS_LIMIT             60000u

/* Render pass flags (extends IGGT_RENDER_FLAG_* / IGGT_HIGHRES_FLAG_*) */
#define IGGT_FULL_FLAG_READBACK_COLOR    0x00000100u /* CLFLUSH color buffer after GPU finishes */
#define IGGT_FULL_FLAG_FLUSH_TEX         0x00000200u /* CLFLUSH dirty texture range before GPU runs */
#define IGGT_FULL_FLAG_FLUSH_CODE        0x00000400u /* CLFLUSH custom shader range before GPU runs */
#define IGGT_FULL_FLAG_GPU_CLEAR         0x00000800u /* Clear color+depth on GPU via Sub-pass 0 quad */
#define IGGT_FULL_FLAG_TEX_EXTENDED      0x00001000u /* Reuse unused DEPTH+TEX (12 MiB @ 0x0800000) for up to 1920x1080 sampled textures (!DEPTH_ENABLE) */
#define IGGT_FULL_FLAG_CLEAR_F32         0x00002000u /* Use exact IEEE-754 binary32 RGBA clearColorRgbaBits[4] for Sub-pass 0 GPU clear */
#define IGGT_FULL_FLAG_RT1_ENABLE        0x00004000u /* Bind secondary render target RT1 at BTI 2 (in DEPTH region, !DEPTH_ENABLE) */
#define IGGT_FULL_FLAG_RT1_CLEAR         0x00008000u /* Clear RT1 via Sub-pass 0 GPU quad using clearRt1RgbaBits[4] */
#define IGGT_FULL_FLAG_STENCIL_ENABLE    0x00010000u /* Bind 3DSTATE_STENCIL_BUFFER (S8) at stencilOffset */
#define IGGT_FULL_FLAG_STENCIL_CLEAR     0x00020000u /* Clear stencil buffer bytes to (clearStencil & 0xFF) before GPU runs */
#define IGGT_FULL_FLAG_READBACK_RT1      0x00040000u /* CLFLUSH RT1 buffer after GPU finishes */
#define IGGT_FULL_FLAG_RT_TILEY          0x00080000u /* RT0 in COLOR arena uses native hardware TileY (YMAJOR) + mipmap layout */
#define IGGT_FULL_FLAG_RT1_TILEY         0x00100000u /* RT1 in DEPTH arena uses native hardware TileY (YMAJOR) + mipmap layout */
/* Large offscreen pass: reserve the tail of the private texture window for
 * depth or RT1 and a disjoint S8 attachment. No added pages or VA changes. */
#define IGGT_FULL_FLAG_HIGH_AUX          0x04000000u
/* A complete offscreen RT0 may be written directly after the sampled image
 * pool. texPoolBytesOverride is then both the exclusive input limit and the
 * page-aligned start of RT0, relative to the large texture window. */
#define IGGT_FULL_FLAG_POOL_COLOR        0x08000000u
/* Keep a repeated, non-presenting attachment inside a reserved page range.
 * The sampled region can surround, but never intersect, this image. */
#define IGGT_FULL_FLAG_RESIDENT_COLOR    0x10000000u
#define IGGT_FULL_HIGH_AUX_BYTES         (20u * 1024u * 1024u)
#define IGGT_FULL_HIGH_STENCIL_BYTES     (4u * 1024u * 1024u)
#define IGGT_FULL_HIGH_TEX_BYTES         (IGGT_FULL_LARGE_TEX_BYTES - IGGT_FULL_HIGH_AUX_BYTES - IGGT_FULL_HIGH_STENCIL_BYTES)
#define IGGT_FULL_HIGH_AUX_OFFSET        (IGGT_FULL_LARGE_TEX_OFFSET + IGGT_FULL_HIGH_TEX_BYTES)
#define IGGT_FULL_HIGH_AUX_VA            (IGGT_FULL_LARGE_TEX_VA + IGGT_FULL_HIGH_TEX_BYTES)
#define IGGT_FULL_HIGH_STENCIL_OFFSET    (IGGT_FULL_HIGH_AUX_OFFSET + IGGT_FULL_HIGH_AUX_BYTES)
#define IGGT_FULL_HIGH_STENCIL_VA        (IGGT_FULL_HIGH_AUX_VA + IGGT_FULL_HIGH_AUX_BYTES)
static inline unsigned int igGtFullAuxOffset(unsigned int flags) {
    return (flags & IGGT_FULL_FLAG_HIGH_AUX) ? IGGT_FULL_HIGH_AUX_OFFSET : IGGT_FULL_DEPTH_OFFSET;
}
#define IGGT_FULL_TEX_EXT_OFFSET         IGGT_FULL_DEPTH_OFFSET
#define IGGT_FULL_TEX_EXT_BYTES          (IGGT_FULL_DEPTH_BYTES + IGGT_FULL_TEX_BYTES)

/* Extended Gen12 3D_Prim_Topo_Type values (TRILIST=4 and TRISTRIP=5 live in IntelGtRcs3dRenderABI.h) */
#define IGGT_TOPO_POINTLIST              1u
#define IGGT_TOPO_LINELIST               2u
#define IGGT_TOPO_LINESTRIP              3u
#define IGGT_TOPO_TRIFAN                 6u

/* Per-draw flags in IgGtFullDrawCmd.drawFlags */
#define IGGT_FULL_DRAW_CUSTOM_VS         0x00000001u
#define IGGT_FULL_DRAW_CUSTOM_PS         0x00000002u
#define IGGT_FULL_DRAW_VS_EXTRA_UNIFORMS 0x00000004u /* Push 4 GRFs (r2..r5): mvp + vsParams */
#define IGGT_FULL_DRAW_PS_PUSH_CONSTANTS 0x00000008u /* Push 2 GRFs (r4..r5): psParams via 3DSTATE_CONSTANT_PS */
#define IGGT_FULL_DRAW_USE_TEX           0x00000010u /* Bind BTI 1 sampled texture */
#define IGGT_FULL_DRAW_PS_EXTRA_CONSTANTS 0x00000020u /* Push 4 GRFs (r4..r7): psParams + psParamsExtra */
#define IGGT_FULL_DRAW_RT_READ           0x00000040u /* PS uses hdc.rc RT Read (0x044B4100); emit RT cache flush before draw */
#define IGGT_FULL_DRAW_PS_SIMD16         0x00000080u /* Custom PS is SIMD16-only (3DSTATE_PS DW6 bit 1, StartGRF0 = 7) */
#define IGGT_FULL_DRAW_PS_KILLS          0x00000100u /* PS uses discard_fragment() (3DSTATE_PS_EXTRA DW1 bit 25 PixelShaderKillsPixel) */
#define IGGT_FULL_DRAW_PS_HAS_UAV        0x00000200u /* PS writes storage buffer/UAV (3DSTATE_PS_EXTRA DW1 bit 12 PixelShaderHasUAV) */
#define IGGT_FULL_DRAW_RAW_VIEWPORT      0x00000400u /* Use raw binary32 vpScaleX/Y/TransX/Y (negative/oversize/Y-flipped/subpixel viewports) */
#define IGGT_FULL_DRAW_PS_NATIVE_BTI     0x00000800u /* Force 64-entry PS BTI table (BTI 0..62 + BTI 63 SURFTYPE_NULL; never fall back to 8-entry table) */
#define IGGT_FULL_DRAW_NO_PS             0x00001000u /* No fragment shader: PixelShaderValid=0, no color writes; stencil/depth still update */
#define IGGT_FULL_DRAW_CLEAR_STENCIL     0x00002000u /* Clear the whole stencil buffer to drawFlags[31:24] before this draw */
#define IGGT_FULL_DRAW_CLEAR_STENCIL_SHIFT 24u

/* Compute dispatch flags (strictly disjoint from IGGT_RENDER_FLAG_* and IGGT_FULL_FLAG_*) */
#define IGGT_FULL_COMPUTE_SIMD16         0x00000100u
#define IGGT_FULL_COMPUTE_SIMD32         0x00000200u
#define IGGT_FULL_COMPUTE_BIND_TEX       0x00010000u /* Bind 2D RENDER_SURFACE_STATE texture(s) in BTI 2..7 */
#define IGGT_FULL_COMPUTE_RAW_INDIRECT   0x00020000u /* Use caller-staged UNI indirect buffer (per-thread + cross-thread CURBE) */
#define IGGT_FULL_COMPUTE_TEX_TILEY      0x00040000u /* Bound compute 2D texture(s) use hardware TileY (YMAJOR) layout */
#define IGGT_FULL_COMPUTE_SAMPLER_UNORM  0x00080000u /* Compute SAMPLER_STATE DW3 bit 10 NonNormalizedCoordinateEnable (CoreImage 2D CGImage) */
#define IGGT_FULL_COMPUTE_SAMPLER_NEAREST 0x00100000u /* Compute SAMPLER_STATE DW0 NEAREST filter (default LINEAR) */
#define IGGT_FULL_COMPUTE_SAMPLER_BORDER  0x00200000u /* Compute SAMPLER_STATE DW3 CLAMP_BORDER (clamp-to-zero) */
#define IGGT_FULL_COMPUTE_TEX_EXTENDED    0x00400000u /* Reuse unused COLOR+DEPTH+TEX (20 MiB @ 0x0) for up to 1920x1080 compute 2D textures */
#define IGGT_FULL_COMPUTE_SAMPLER_WRAP    0x00800000u /* Compute SAMPLER_STATE DW3 WRAP (repeat) */
#define IGGT_FULL_COMPUTE_SAMPLER_MIRROR  0x01000000u /* Compute SAMPLER_STATE DW3 MIRROR (mirrored_repeat) */
#define IGGT_FULL_COMPUTE_LARGE_TEX      0x02000000u /* Use the private texture window instead of the color region */
#define IGGT_FULL_COMPUTE_TEX_EXT_OFFSET  IGGT_FULL_COLOR_OFFSET
#define IGGT_FULL_COMPUTE_TEX_EXT_BYTES   (IGGT_FULL_COLOR_BYTES + IGGT_FULL_DEPTH_BYTES + IGGT_FULL_TEX_BYTES)

/* Extended Gen12 SAMPLER_STATE address mode (WRAP=0, MIRROR=1, CLAMP=2 live in IntelGtRcs3dRenderABI.h) */
#define IGGT_ADDR_CLAMP_BORDER           4u

/* Extended 3D SAMPLER_STATE flags (0 preserves legacy mag==min, tcY==tcX, normalized coords) */
#define IGGT_SAMPLER_FLAG_NON_NORM       0x00000001u /* DW3 bit 10 NonNormalizedCoordinateEnable (coord::pixel) */
#define IGGT_SAMPLER_FLAG_MIN_SET        0x00000002u /* Use IGGT_SAMPLER_FLAG_MIN_LINEAR for minFilter instead of samplerFilter */
#define IGGT_SAMPLER_FLAG_MIN_LINEAR     0x00000004u /* minFilter = LINEAR (else NEAREST) when MIN_SET */
#define IGGT_SAMPLER_FLAG_ADDR_V_SET     0x00000008u /* Use bits [6:4] for tcY (tAddressMode) instead of samplerAddrMode */
#define IGGT_SAMPLER_ADDR_V_SHIFT        4u
#define IGGT_SAMPLER_ADDR_V_MASK         0x00000070u
#define IGGT_SAMPLER_FLAG_OVERRIDE       0x00000100u /* On extraTex[et]: emit SAMPLER_STATE[1+et] even when extraTex[et].enabled==0 */
#define IGGT_SAMPLER_FLAG_1D_ARRAY       0x00000200u /* Bind texture as SURFTYPE_1D SurfaceArray=1 (Depth=texHeight-1, QPitch=(pitch/bpp)>>2) */
#define IGGT_SAMPLER_FLAG_TILEY          0x00000400u /* Sampled texture in TEX arena uses native hardware TileY (4 KiB offset, 128B pitch) */
#define IGGT_SAMPLER_FLAG_3D             0x00000800u /* Sampled texture is SURFTYPE_3D (depth in texSurfMeta[26:16], qpitch in texQPitch) */
#define IGGT_SAMPLER_FLAG_SCS_SET        0x00010000u /* Use bits [31:20] as 12-bit RENDER_SURFACE_STATE DW7 SCS (R:27:25 G:24:22 B:21:19 A:18:16) */
#define IGGT_SAMPLER_SCS_SHIFT           20u
#define IGGT_SAMPLER_SCS_MASK            0xFFF00000u

/* Extended Gen12 3D_Color_Buffer_Blend_Factor values (constant blend color, alpha-saturate, dual-source) */
#define IGGT_BLEND_SRC_ALPHA_SATURATE    6u
#define IGGT_BLEND_CONST_COLOR           7u
#define IGGT_BLEND_CONST_ALPHA           8u
#define IGGT_BLEND_SRC1_COLOR            9u
#define IGGT_BLEND_SRC1_ALPHA            10u
#define IGGT_BLEND_INV_CONST_COLOR       23u
#define IGGT_BLEND_INV_CONST_ALPHA       24u
#define IGGT_BLEND_INV_SRC1_COLOR        25u
#define IGGT_BLEND_INV_SRC1_ALPHA        26u

/* Verified Intel Gen12 RENDER_SURFACE_STATE surface formats (0 defaults to BGRA8_UNORM = 0x0C0). */
#define IGGT_SURF_FMT_RGBA32_FLOAT       0x200u /* sentinel -> HW 0x000 R32G32B32A32_FLOAT (16 bpp) */
#define IGGT_SURF_FMT_RGBA32_SINT        0x001u /* 16 bpp */
#define IGGT_SURF_FMT_RGBA32_UINT        0x002u /* 16 bpp */
#define IGGT_SURF_FMT_RGBA16_UNORM       0x080u /* 8 bpp */
#define IGGT_SURF_FMT_RGBA16_SNORM       0x081u /* 8 bpp */
#define IGGT_SURF_FMT_RGBA16_SINT        0x082u /* 8 bpp */
#define IGGT_SURF_FMT_RGBA16_UINT        0x083u /* 8 bpp */
#define IGGT_SURF_FMT_RGBA16_FLOAT       0x084u /* 8 bpp */
#define IGGT_SURF_FMT_RG32_FLOAT         0x085u /* 8 bpp */
#define IGGT_SURF_FMT_RG32_SINT          0x086u /* 8 bpp */
#define IGGT_SURF_FMT_RG32_UINT          0x087u /* 8 bpp */
#define IGGT_SURF_FMT_BGRA8_UNORM        0x0C0u /* 4 bpp */
#define IGGT_SURF_FMT_BGRA8_SRGB         0x0C1u /* 4 bpp */
#define IGGT_SURF_FMT_RGB10A2_UNORM      0x0C2u /* 4 bpp */
#define IGGT_SURF_FMT_RGBA8_UNORM        0x0C7u /* 4 bpp */
#define IGGT_SURF_FMT_RGBA8_SRGB         0x0C8u /* 4 bpp */
#define IGGT_SURF_FMT_RGBA8_SNORM        0x0C9u /* 4 bpp */
#define IGGT_SURF_FMT_RGBA8_SINT         0x0CAu /* 4 bpp */
#define IGGT_SURF_FMT_RGBA8_UINT         0x0CBu /* 4 bpp */
#define IGGT_SURF_FMT_RG16_UNORM         0x0CCu /* 4 bpp */
#define IGGT_SURF_FMT_RG16_SNORM         0x0CDu /* 4 bpp */
#define IGGT_SURF_FMT_RG16_SINT          0x0CEu /* 4 bpp */
#define IGGT_SURF_FMT_RG16_UINT          0x0CFu /* 4 bpp */
#define IGGT_SURF_FMT_RG16_FLOAT         0x0D0u /* 4 bpp */
#define IGGT_SURF_FMT_BGR10A2_UNORM      0x0D1u /* 4 bpp */
#define IGGT_SURF_FMT_RG11B10_FLOAT      0x0D3u /* 4 bpp */
#define IGGT_SURF_FMT_R32_SINT           0x0D6u /* 4 bpp */
#define IGGT_SURF_FMT_R32_UINT           0x0D7u /* 4 bpp */
#define IGGT_SURF_FMT_R32_FLOAT          0x0D8u /* 4 bpp */
#define IGGT_SURF_FMT_RGB9E5_SHAREDEXP   0x0D9u /* 4 bpp */
#define IGGT_SURF_FMT_B5G6R5_UNORM       0x100u /* 2 bpp */
#define IGGT_SURF_FMT_B5G5R5A1_UNORM     0x102u /* 2 bpp */
#define IGGT_SURF_FMT_B4G4R4A4_UNORM     0x104u /* 2 bpp */
#define IGGT_SURF_FMT_RG8_UNORM          0x106u /* 2 bpp */
#define IGGT_SURF_FMT_RG8_SNORM          0x107u /* 2 bpp */
#define IGGT_SURF_FMT_RG8_SINT           0x108u /* 2 bpp */
#define IGGT_SURF_FMT_RG8_UINT           0x109u /* 2 bpp */
#define IGGT_SURF_FMT_R16_UNORM          0x10Au /* 2 bpp */
#define IGGT_SURF_FMT_R16_SNORM          0x10Bu /* 2 bpp */
#define IGGT_SURF_FMT_R16_SINT           0x10Cu /* 2 bpp */
#define IGGT_SURF_FMT_R16_UINT           0x10Du /* 2 bpp */
#define IGGT_SURF_FMT_R16_FLOAT          0x10Eu /* 2 bpp */
#define IGGT_SURF_FMT_R8_UNORM           0x140u /* 1 bpp */
#define IGGT_SURF_FMT_R8_SNORM           0x141u /* 1 bpp */
#define IGGT_SURF_FMT_R8_SINT            0x142u /* 1 bpp */
#define IGGT_SURF_FMT_R8_UINT            0x143u /* 1 bpp */
#define IGGT_SURF_FMT_A8_UNORM           0x144u /* 1 bpp */

struct IgGtFullExtraTex {
    unsigned int enabled;
    unsigned int texOffset;
    unsigned int texWidth;
    unsigned int texHeight;
    unsigned int texPitchBytes;
    unsigned int texFormat;
    unsigned int samplerFilter;
    unsigned int samplerAddrMode;
    unsigned int samplerFlags; /* IGGT_SAMPLER_FLAG_* */
    unsigned int texSurfMeta;  /* Wave 135: [3:0]=mipCount-1, [7:4]=minLod, [11:8]=mipTail, [13:12]=halign, [15:14]=valign, [26:16]=depth-1(3D), [31]=valid */
    unsigned int texQPitch;    /* Wave 135: optional SURFTYPE_3D/1DArray DW1[14:0] SurfaceQPitch (0 = default) */
};

struct IgGtFullBufBind {
    unsigned int gpuVa; /* 0 = unbound; else Arena DATA VA inside [IGGT_FULL_ARENA_BASE_VA+DATA..+DATA_BYTES) */
    unsigned int bytes; /* 4..IGGT_FULL_DATA_BYTES */
};

struct IgGtFullDrawCmd {
    unsigned int vertexStart;
    unsigned int vertexCount;
    unsigned int topology;
    unsigned int cullMode;
    unsigned int frontWinding;
    unsigned int fillMode;
    unsigned int depthTestEnable;
    unsigned int depthWriteEnable;
    unsigned int depthCompareOp;
    unsigned int depthClamp;
    unsigned int depthBiasBits;
    unsigned int depthSlopeBiasBits;
    unsigned int depthBiasClampBits;
    unsigned int blendEnable;
    unsigned int srcColorFactor;
    unsigned int dstColorFactor;
    unsigned int colorBlendOp;
    unsigned int srcAlphaFactor;
    unsigned int dstAlphaFactor;
    unsigned int alphaBlendOp;
    unsigned int colorWriteDisableMask;
    unsigned int blendConstRgbaBits[4]; /* Exact binary32 {r,g,b,a} for COLOR_CALC_STATE constant blend factors */
    unsigned int customViewport;
    unsigned int vpOriginX;
    unsigned int vpOriginY;
    unsigned int vpWidth;
    unsigned int vpHeight;
    unsigned int vpMinDepthBits;
    unsigned int vpMaxDepthBits;
    unsigned int vpScaleZBits;          /* 0 (with vpTransZBits==0) defaults to 1.0f (0x3F800000) */
    unsigned int vpTransZBits;          /* binary32 z_window = vpScaleZ * z_ndc + vpTransZ */
    unsigned int scissorEnable;
    unsigned int scissorMinX;
    unsigned int scissorMinY;
    unsigned int scissorMaxX;
    unsigned int scissorMaxY;
    unsigned int samplerFilter;
    unsigned int samplerAddrMode;
    unsigned int samplerFlags; /* IGGT_SAMPLER_FLAG_* (excluding OVERRIDE) */
    unsigned int psMode;       /* IGGT_PS_MODE_RGB/TEX/LIT_TEX when !CUSTOM_PS */
    unsigned int drawFlags;    /* IGGT_FULL_DRAW_* */
    unsigned int vsCodeOffset; /* Offset inside IGGT_FULL_CODE_OFFSET [0x10000..0xFFFF0] */
    unsigned int vsCodeBytes;  /* 16..65536, multiple of 16 */
    unsigned int psCodeOffset; /* Offset inside IGGT_FULL_CODE_OFFSET [0x10000..0xFFFF0] */
    unsigned int psCodeBytes;  /* 16..65536, multiple of 16 */
    unsigned int texOffset;    /* Offset inside IGGT_FULL_TEX_OFFSET, multiple of 64 */
    unsigned int texWidth;     /* 1..1024 when USE_TEX */
    unsigned int texHeight;    /* 1..1024 when USE_TEX */
    unsigned int texPitchBytes;/* >= texWidth*bpp, multiple of 64, <= 8192 */
    unsigned int texFormat;    /* 0 or IGGT_SURF_FMT_* (0 defaults to BGRA8_UNORM) */
    unsigned int vsMvpBits[16];
    unsigned int vsParamsBits[16];
    unsigned int vsParamsExtBits[224]; /* Optional VS GRFs 4..31 (896B) when vsConstGrfs > 4 (up to 32 GRFs / 1024B total) */
    unsigned int psParamsBits[16];
    unsigned int psParamsExtraBits[16];
    unsigned int psParamsExtBits[96]; /* Optional GRFs 4..15 (384B) when psConstGrfs > 4 (up to 16 GRFs / 512B total) */
    unsigned int sbeAttrs;            /* 0 defaults to 4, else 1..16 SBE interpolated attributes */
    unsigned int vsConstGrfs;         /* 0 uses legacy flag length (2/4), else 1..32 VS push constant GRFs */
    unsigned int psConstGrfs;         /* 0 uses legacy flag length (2/4), else 1..16 PS push constant GRFs */
    struct IgGtFullExtraTex extraTex[15]; /* Optional extra sampled textures (BTI 3..7 legacy, or up to 16 total via bti64!) */
    /* Optional SBE interpolation & PS extra depth/UAV controls (Wave 70, 0-defaulted): */
    unsigned int sbePointSpriteMask;  /* 3DSTATE_SBE DW2 PointSpriteTextureCoordinateEnable ([[point_coord]]) */
    unsigned int sbeConstInterpMask;  /* 3DSTATE_SBE DW3 ConstantInterpolationEnable ([[flat]]) */
    unsigned int psComputedDepthMode; /* 3DSTATE_PS_EXTRA DW1[27:26]: 0=OFF, 1=ON, 2=ON_GE, 3=ON_LE ([[depth(...)]]) */
    /* Optional raw binary32 SF_CLIP_VIEWPORT XY scale/translate (Wave 73, used when IGGT_FULL_DRAW_RAW_VIEWPORT): */
    unsigned int vpScaleXBits;
    unsigned int vpScaleYBits;
    unsigned int vpTransXBits;
    unsigned int vpTransYBits;
    /* Optional MRT1 (RT1 at BTI 2) blend state + 3DSTATE_WM_DEPTH_STENCIL stencil controls (Wave 100, 0-defaulted): */
    unsigned int rt1BlendEnable;
    unsigned int rt1SrcColorFactor;
    unsigned int rt1DstColorFactor;
    unsigned int rt1ColorBlendOp;
    unsigned int rt1SrcAlphaFactor;
    unsigned int rt1DstAlphaFactor;
    unsigned int rt1AlphaBlendOp;
    unsigned int rt1ColorWriteDisableMask;
    unsigned int stencilDw1;          /* 3DSTATE_WM_DEPTH_STENCIL DW1 stencil bits [31:2] (depth bits masked off) */
    unsigned int stencilDw2;          /* 3DSTATE_WM_DEPTH_STENCIL DW2 front/back test & write masks */
    unsigned int stencilDw3;          /* 3DSTATE_WM_DEPTH_STENCIL DW3 front/back reference values */
    /* Wave 117: native hardware BTI 8..15 PS buffer states, up to 16 raw PS samplers, and PS scratch space (0-defaulted): */
    struct IgGtFullBufBind psBufs[8]; /* Optional PS buffer SURFTYPE_BUFFER bindings at Stage 4 BTI 8..15 */
    unsigned int psSamplerRaw[16][4]; /* Optional raw 16B Gen12 SAMPLER_STATE[0..15] when psSamplerRawCount > 0 */
    unsigned int psSamplerRawCount;   /* 0 = legacy 4-sampler path, else 1..16 raw samplers at IG_GTFM_SAMPLER16_BASE */
    unsigned int psScratchExp;        /* 0 = disabled, else (exp+1) in [1..4] (1=1KB, 2=2KB, 3=4KB, 4=8KB/thread) */
    /* Wave 118/119: optional identity Apple BTI indices [1..62] inside 64-entry BTI table (0 = legacy slot, 63 = SURFTYPE_NULL) */
    unsigned int texBti;
    unsigned int extraTexBti[15];
    unsigned int psBufBti[8];
    /* Wave 135: primary sampled texture hardware TileY/mipmap/3D metadata (0-defaulted = legacy linear single-mip) */
    unsigned int texSurfMeta;
    unsigned int texQPitch;
};

struct IgGtFullRenderRequest {
    unsigned int width;          /* 1..2048 */
    unsigned int height;         /* 1..1152 */
    unsigned int colorFormat;    /* 0 or IGGT_SURF_FMT_* (0 defaults to BGRA8_UNORM) */
    unsigned int loadAction;     /* IGGT_LOAD_ACTION_CLEAR or LOAD */
    unsigned int clearColor;           /* Linear BGRA8 fallback */
    unsigned int clearColorRgbaBits[4];/* Exact linear IEEE-754 binary32 {r,g,b,a} when IGGT_FULL_FLAG_CLEAR_F32 */
    unsigned int clearDepthBits;       /* binary32 [0.0..1.0] */
    unsigned int flags;          /* IGGT_RENDER_FLAG_* | IGGT_HIGHRES_FLAG_* | IGGT_FULL_FLAG_* */
    union {
        unsigned int presentX;       /* Multiple of 16 */
        unsigned int residentColorOffset; /* Offscreen only, relative to LARGE_TEX */
    };
    unsigned int presentY;
    unsigned int presentWidth;   /* 1..1920 */
    unsigned int presentHeight;  /* 1..1080 */
    unsigned int flushVertBytes; /* Bytes of DATA arena to CLFLUSH (multiple of 32, <= 2 MiB) */
    unsigned int flushTexOffset; /* Offset inside TEX arena to CLFLUSH */
    unsigned int flushTexBytes;  /* Bytes inside TEX arena to CLFLUSH */
    unsigned int flushCodeOffset;/* Offset inside CODE arena to CLFLUSH */
    unsigned int flushCodeBytes; /* Bytes inside CODE arena to CLFLUSH */
    unsigned int drawCount;      /* 1..64 */
    struct IgGtFullDrawCmd draws[IGGT_FULL_MAX_DRAWS];
    /* Optional MRT1 + Stencil + dynamic TEX sub-pool layout inside DEPTH+TEX (Wave 100, 0-defaulted): */
    unsigned int rt1Format;            /* IGGT_SURF_FMT_* when IGGT_FULL_FLAG_RT1_ENABLE (0 defaults to RG16_FLOAT) */
    unsigned int clearRt1RgbaBits[4];  /* Exact linear binary32 {r,g,b,a} when IGGT_FULL_FLAG_RT1_CLEAR */
    unsigned int stencilOffset;        /* 4 KiB-aligned arena offset for S8 stencil when IGGT_FULL_FLAG_STENCIL_ENABLE */
    unsigned int clearStencil;         /* 0..255 byte value when IGGT_FULL_FLAG_STENCIL_CLEAR */
    unsigned int texBaseOffset;        /* Page-aligned space after attachments, LARGE_TEX_OFFSET, or 0 for legacy */
    unsigned int texPoolBytesOverride; /* Optional TEX pool byte capacity when texBaseOffset != 0 */
    /* Wave 135: optional native hardware TileY + mipmap RT0/RT1 pitch & surface metadata (0-defaulted) */
    unsigned int rtPitchBytes;         /* Explicit RT0 pitch for RT_TILEY or POOL_COLOR */
    unsigned int rtSurfMeta;           /* [3:0]=lod, [11:8]=mipTail, [13:12]=halign, [15:14]=valign, [19:16]=mipCount-1, [31]=valid */
    unsigned int rt1PitchBytes;        /* Explicit RT1 pitch when IGGT_FULL_FLAG_RT1_TILEY (0 = igGtRcsFullRt1PitchBytes) */
    unsigned int rt1SurfMeta;          /* Same packed layout as rtSurfMeta for RT1 */
};

static inline unsigned int igGtFullColorOffset(const struct IgGtFullRenderRequest *req) {
    if (req->flags & IGGT_FULL_FLAG_RESIDENT_COLOR)
        return IGGT_FULL_LARGE_TEX_OFFSET + req->residentColorOffset;
    return (req->flags & IGGT_FULL_FLAG_POOL_COLOR)
        ? IGGT_FULL_LARGE_TEX_OFFSET + req->texPoolBytesOverride : IGGT_FULL_COLOR_OFFSET;
}

struct IgGtFullRenderResponse {
    unsigned int width;
    unsigned int height;
    unsigned int pitchBytes;
    unsigned int presented;
    unsigned int presentX;
    unsigned int presentY;
    unsigned int presentWidth;
    unsigned int presentHeight;
    unsigned int scanoutWidth;
    unsigned int scanoutHeight;
    unsigned int passIndex;
    unsigned int fenceValue;
};

/* Gen12 inherits GPGPU_WALKER from Mesa gen80.xml: X/Y/Z occupy
 * DW7/DW10/DW12, each a full uint32. Bound Z like X as a driver policy;
 * every shape still shares the 4,194,304-group limit. */
#define IGGT_FULL_COMPUTE_MAX_GROUPS_Z 4096u
struct IgGtFullComputeRequest {
    unsigned int csCodeOffset;   /* Offset inside CODE arena [0x10000..0xFFFF0] */
    unsigned int csCodeBytes;    /* 16..65536, multiple of 16 */
    unsigned int inBufOffset;    /* Offset inside DATA arena, multiple of 64 */
    unsigned int inBufBytes;     /* 4..2097152, multiple of 4 */
    unsigned int outBufOffset;   /* Offset inside DATA arena, multiple of 64 */
    unsigned int outBufBytes;    /* 4..2097152, multiple of 4 */
    unsigned int groupCountX;    /* 1..4096 */
    unsigned int groupCountY;    /* 1..2048 */
    unsigned int threadsPerGroup;/* 1..128 (1 thread = 8, 16, or 32 SIMD lanes) */
    unsigned int flags;          /* IGGT_RENDER_FLAG_RELEASE_AFTER | IGGT_FULL_FLAG_FLUSH_CODE | IGGT_FULL_COMPUTE_* */
    unsigned int paramsBits[16]; /* 64 bytes of compute uniforms pushed via CURBE into r1..r2 */
    /* Optional 2D texture bindings for CoreImage / Metal compute kernels (when IGGT_FULL_COMPUTE_BIND_TEX set): */
    unsigned int texOffset;      /* Primary (output/UAV) 2D texture offset inside TEX arena (multiple of 64) */
    unsigned int texWidth;       /* 1..1024 */
    unsigned int texHeight;      /* 1..1024 */
    unsigned int texPitchBytes;  /* Multiple of 64, <= 8192 */
    unsigned int texFormat;      /* 0 or IGGT_SURF_FMT_* */
    unsigned int texBti;         /* Binding table index (2..7, e.g. CoreImage BTI 4) */
    unsigned int texInOffset;    /* Optional secondary (input) 2D texture offset inside TEX arena */
    unsigned int texInWidth;     /* 0 if unused, else 1..1024 */
    unsigned int texInHeight;    /* 0 if unused, else 1..1024 */
    unsigned int texInPitchBytes;/* Multiple of 64, <= 8192 */
    unsigned int texInFormat;    /* 0 or IGGT_SURF_FMT_* */
    unsigned int texInBti;       /* Binding table index (2..7, distinct from texBti) */
    /* Optional raw GPGPU_WALKER indirect payload in UNI arena (when IGGT_FULL_COMPUTE_RAW_INDIRECT set): */
    unsigned int indirectDataBytes; /* 32..16384, multiple of 32 */
    unsigned int curbeReadRegs;     /* IDD DW5[31:16] ConstantURBEntryReadLength (1..32 GRFs) */
    unsigned int crossThreadRegs;   /* IDD DW7[4:0] CrossThreadConstantDataReadLength (0..32 GRFs) */
    /* Optional tertiary (2nd input/aux) 2D texture binding in TEX/COLOR arena (Wave 40): */
    unsigned int texIn2Offset;
    unsigned int texIn2Width;
    unsigned int texIn2Height;
    unsigned int texIn2PitchBytes;
    unsigned int texIn2Format;
    unsigned int texIn2Bti;
    /* Optional 3D dispatch, threadgroup SLM / barrier (IDD DW6), and tail execution masks (Wave 69): */
    unsigned int groupCountZ;    /* 0 defaults to 1; else 1..IGGT_FULL_COMPUTE_MAX_GROUPS_Z */
    unsigned int slmSizeEnc;     /* IDD DW6[20:16] SharedLocalMemorySize (0=0KB, 1=1KB..7=64KB) */
    unsigned int barrierEnable;  /* IDD DW6[21] BarrierEnable (0 or 1) */
    unsigned int rightExecMask;  /* 0 defaults to full SIMD mask; else GPGPU_WALKER DW13 */
    unsigned int bottomExecMask; /* 0 defaults to 0xFFFFFFFF; else GPGPU_WALKER DW14 */
};

struct IgGtFullComputeResponse {
    unsigned int groupsExecuted;
    unsigned int passIndex;
    unsigned int fenceValue;
    unsigned int reserved[5];
};

#endif /* IntelGtRcsFullMetalABI_h */
