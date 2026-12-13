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

/* 24 MiB per-client shared PPGTT arena mapped at pd[16..27] (VA 0x02000000..0x037FFFFF).
 * Holds full native 1920x1080 BGRA8 color + 1920x1080 TileY D32F depth + textures + shaders! */
#define IGGT_FULL_ARENA_BASE_VA          0x02000000u
#define IGGT_FULL_ARENA_BYTES            (24u * 1024u * 1024u)
#define IGGT_FULL_ARENA_PAGES            6144u
#define IGGT_FULL_ARENA_FIRST_PD         16u
#define IGGT_FULL_ARENA_PT_COUNT         12u
#define IGGT_FULL_MAX_CLIENTS            16u

#define IGGT_FULL_COLOR_OFFSET           0x0000000u /* 8.0 MiB: up to 1920x1080 BGRA8 (pitch 7680) */
#define IGGT_FULL_COLOR_BYTES            0x0800000u
#define IGGT_FULL_DEPTH_OFFSET           0x0800000u /* 8.5 MiB: up to 1920x1080 D32F TileY (pitch 7680, 1088 rows) */
#define IGGT_FULL_DEPTH_BYTES            0x0880000u
#define IGGT_FULL_TEX_OFFSET             0x1080000u /* 3.5 MiB: sampled 2D textures (up to 1024x1024) */
#define IGGT_FULL_TEX_BYTES              0x0380000u
#define IGGT_FULL_DATA_OFFSET            0x1400000u /* 2.0 MiB: vertices (65536x32B) or compute buffers */
#define IGGT_FULL_DATA_BYTES             0x0200000u
#define IGGT_FULL_CODE_OFFSET            0x1600000u /* 1.0 MiB: built-in (0..64K) + custom GEN12 shaders */
#define IGGT_FULL_CODE_BYTES             0x0100000u
#define IGGT_FULL_CUSTOM_CODE_MIN        0x0010000u /* First 64 KiB reserved for kernel built-ins */
#define IGGT_FULL_BATCH_OFFSET           0x1700000u /* 512 KiB: RCS0 command batch */
#define IGGT_FULL_BATCH_BYTES            0x0080000u
#define IGGT_FULL_DYN_OFFSET             0x1780000u /* 256 KiB: dynamic state heap */
#define IGGT_FULL_DYN_BYTES              0x0040000u
#define IGGT_FULL_UNI_OFFSET             0x17C0000u /* 128 KiB: VS/PS/CS uniform buffers */
#define IGGT_FULL_UNI_BYTES              0x0020000u
#define IGGT_FULL_SURF_OFFSET            0x17E0000u /* 128 KiB: RENDER_SURFACE_STATE & binding tables */
#define IGGT_FULL_SURF_BYTES             0x0020000u

#define IGGT_FULL_MAX_WIDTH              1920u
#define IGGT_FULL_MAX_HEIGHT             1080u
#define IGGT_FULL_PITCH_BYTES            7680u /* 1920 * 4 = 60 TileY tiles wide */
#define IGGT_FULL_MAX_TEX_DIM            1024u
#define IGGT_FULL_MAX_VERTICES           65528u /* Verts 65528..65535 reserved for clear + present quads */
#define IGGT_FULL_MAX_DRAWS              64u
#define IGGT_FULL_MAX_SHADER_BYTES       65536u
#define IGGT_FULL_PASS_LIMIT             60000u

/* Render pass flags (extends IGGT_RENDER_FLAG_* / IGGT_HIGHRES_FLAG_*) */
#define IGGT_FULL_FLAG_READBACK_COLOR    0x00000100u /* CLFLUSH color buffer after GPU finishes */
#define IGGT_FULL_FLAG_FLUSH_TEX         0x00000200u /* CLFLUSH dirty texture range before GPU runs */
#define IGGT_FULL_FLAG_FLUSH_CODE        0x00000400u /* CLFLUSH custom shader range before GPU runs */
#define IGGT_FULL_FLAG_GPU_CLEAR         0x00000800u /* Clear color+depth on GPU via Sub-pass 0 quad */

/* Per-draw flags in IgGtFullDrawCmd.drawFlags */
#define IGGT_FULL_DRAW_CUSTOM_VS         0x00000001u
#define IGGT_FULL_DRAW_CUSTOM_PS         0x00000002u
#define IGGT_FULL_DRAW_VS_EXTRA_UNIFORMS 0x00000004u /* Push 4 GRFs (r2..r5): mvp + vsParams */
#define IGGT_FULL_DRAW_PS_PUSH_CONSTANTS 0x00000008u /* Push 2 GRFs (r4..r5): psParams via 3DSTATE_CONSTANT_PS */
#define IGGT_FULL_DRAW_USE_TEX           0x00000010u /* Bind BTI 1 sampled texture */

/* Compute dispatch flags */
#define IGGT_FULL_COMPUTE_SIMD16         0x00000100u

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
    unsigned int blendEnable;
    unsigned int srcColorFactor;
    unsigned int dstColorFactor;
    unsigned int colorBlendOp;
    unsigned int srcAlphaFactor;
    unsigned int dstAlphaFactor;
    unsigned int alphaBlendOp;
    unsigned int colorWriteDisableMask;
    unsigned int customViewport;
    unsigned int vpOriginX;
    unsigned int vpOriginY;
    unsigned int vpWidth;
    unsigned int vpHeight;
    unsigned int vpMinDepthBits;
    unsigned int vpMaxDepthBits;
    unsigned int scissorEnable;
    unsigned int scissorMinX;
    unsigned int scissorMinY;
    unsigned int scissorMaxX;
    unsigned int scissorMaxY;
    unsigned int samplerFilter;
    unsigned int samplerAddrMode;
    unsigned int psMode;       /* IGGT_PS_MODE_RGB/TEX/LIT_TEX when !CUSTOM_PS */
    unsigned int drawFlags;    /* IGGT_FULL_DRAW_* */
    unsigned int vsCodeOffset; /* Offset inside IGGT_FULL_CODE_OFFSET [0x10000..0xFFFF0] */
    unsigned int vsCodeBytes;  /* 16..65536, multiple of 16 */
    unsigned int psCodeOffset; /* Offset inside IGGT_FULL_CODE_OFFSET [0x10000..0xFFFF0] */
    unsigned int psCodeBytes;  /* 16..65536, multiple of 16 */
    unsigned int texOffset;    /* Offset inside IGGT_FULL_TEX_OFFSET, multiple of 64 */
    unsigned int texWidth;     /* 1..1024 when USE_TEX */
    unsigned int texHeight;    /* 1..1024 when USE_TEX */
    unsigned int texPitchBytes;/* >= texWidth*4, multiple of 64, <= 4096 */
    unsigned int vsMvpBits[16];
    unsigned int vsParamsBits[16];
    unsigned int psParamsBits[16];
};

struct IgGtFullRenderRequest {
    unsigned int width;          /* 1..1280 */
    unsigned int height;         /* 1..720 */
    unsigned int loadAction;     /* IGGT_LOAD_ACTION_CLEAR or LOAD */
    unsigned int clearColor;     /* BGRA8 */
    unsigned int clearDepthBits; /* binary32 [0.0..1.0] */
    unsigned int flags;          /* IGGT_RENDER_FLAG_* | IGGT_HIGHRES_FLAG_* | IGGT_FULL_FLAG_* */
    unsigned int presentX;       /* Multiple of 16 */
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
};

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

struct IgGtFullComputeRequest {
    unsigned int csCodeOffset;   /* Offset inside CODE arena [0x10000..0xFFFF0] */
    unsigned int csCodeBytes;    /* 16..65536, multiple of 16 */
    unsigned int inBufOffset;    /* Offset inside DATA arena, multiple of 64 */
    unsigned int inBufBytes;     /* 4..2097152, multiple of 4 */
    unsigned int outBufOffset;   /* Offset inside DATA arena, multiple of 64 */
    unsigned int outBufBytes;    /* 4..2097152, multiple of 4 */
    unsigned int groupCountX;    /* 1..4096 */
    unsigned int groupCountY;    /* 1..256 */
    unsigned int threadsPerGroup;/* 1..16 (1 thread = 8 or 16 SIMD lanes) */
    unsigned int flags;          /* IGGT_RENDER_FLAG_RELEASE_AFTER | IGGT_FULL_FLAG_FLUSH_CODE | IGGT_FULL_COMPUTE_SIMD16 */
    unsigned int paramsBits[16]; /* 64 bytes of compute uniforms pushed via CURBE into r1..r2 */
};

struct IgGtFullComputeResponse {
    unsigned int groupsExecuted;
    unsigned int passIndex;
    unsigned int fenceValue;
    unsigned int reserved[5];
};

#endif /* IntelGtRcsFullMetalABI_h */
