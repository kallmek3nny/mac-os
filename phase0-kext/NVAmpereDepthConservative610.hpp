// SPDX-License-Identifier: MIT
// GA107 Ampere 3D (AMPERE_B = 0xC797) Full Layered Depth/Stencil Target (ZT),
// Depth Test / Write / Compare Func / FPU-Free IEEE-754 Depth-Bounds Control,
// and ZCULL Pipeline / Reverse-Z / Subregion / Serialization / ROP-Bypass
// Hardware Encoders (`clc797.h`).
//
// All method byte offsets, depth/stencil format codes, ZCULL subregion format
// codes, and bitfields verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/class/clc797.h
// using Clang `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - NVC797_SET_ZCULL_VISIBLE_PRIM_OPTIMIZATION = 0x02bc
//   - NVC797_SET_ZCULL_ROP_BYPASS                = 0x02e4
//   - NVC797_SET_ZCULL_SUBREGION                 = 0x02e8
//   - NVC797_SET_ZCULL_SUBREGION_ALLOCATION      = 0x02f8
//   - NVC797_ASSIGN_ZCULL_SUBREGIONS             = 0x02fc
//   - NVC797_SET_ZCULL_SERIALIZATION             = 0x0da8
//   - NVC797_SET_ZCULL_DIR_FORMAT                = 0x0dbc
//   - NVC797_SET_POST_Z_PS_IMASK                 = 0x0f1c
//   - NVC797_SET_DEPTH_BOUNDS_MIN / MAX          = 0x0f9c / 0x0fa0
//   - NVC797_SET_ZT_A..SET_ZT_ARRAY_PITCH        = 0x0fe0..0x0ff0
//   - NVC797_SET_ZT_SIZE_A..C                    = 0x1228..0x1230
//   - NVC797_SET_DEPTH_TEST / WRITE / FUNC       = 0x12cc / 0x12e8 / 0x130c
//   - NVC797_SET_ZT_SELECT / SET_ZT_LAYER        = 0x1538 / 0x179c
//   - NVC797_SET_DEPTH_BOUNDS_TEST / Z_COMPRESS  = 0x19bc / 0x19cc.
//
// Dependency-free: no IOKit headers, no heap allocation, no FPU, no direct write32.

#ifndef NV_AMPERE_DEPTH_CONSERVATIVE610_HPP
#define NV_AMPERE_DEPTH_CONSERVATIVE610_HPP

#include "NVAmpere3dState610.hpp"

// Verified clc797.h method byte offsets.
#define NV_C797_ZCULL_VIS_PRIM_OPT                 0x02bcu
#define NV_C797_ZCULL_ROP_BYPASS                   0x02e4u
#define NV_C797_ZCULL_SUBREGION_CTL                0x02e8u
#define NV_C797_ZCULL_SUBREGION_ALLOC              0x02f8u
#define NV_C797_ZCULL_ASSIGN_SUBREGIONS            0x02fcu
#define NV_C797_ZCULL_SERIALIZATION                0x0da8u
#define NV_C797_ZCULL_DIR_FORMAT                   0x0dbcu
#define NV_C797_ZT_POST_Z_PS_IMASK                 0x0f1cu
#define NV_C797_ZT_DEPTH_BOUNDS_MIN                0x0f9cu
#define NV_C797_ZT_FULL_BASE                       0x0fe0u
#define NV_C797_ZT_FULL_SIZE_A                     0x1228u
#define NV_C797_ZT_DEPTH_TEST                      0x12ccu
#define NV_C797_ZT_DEPTH_WRITE                     0x12e8u
#define NV_C797_ZT_DEPTH_FUNC                      0x130cu
#define NV_C797_ZT_FULL_SELECT                     0x1538u
#define NV_C797_ZT_FULL_LAYER                      0x179cu
#define NV_C797_ZT_DEPTH_BOUNDS_TEST               0x19bcu
#define NV_C797_ZT_Z_COMPRESSION                   0x19ccu

// All 11 verified clc797.h Depth/Stencil target hardware formats.
#define NV_C797_ZT_FMT_ZF32                        0x0au
#define NV_C797_ZT_FMT_Z16                         0x13u
#define NV_C797_ZT_FMT_Z24S8                       0x14u
#define NV_C797_ZT_FMT_X8Z24                       0x15u
#define NV_C797_ZT_FMT_S8Z24                       0x16u
#define NV_C797_ZT_FMT_S8                          0x17u
#define NV_C797_ZT_FMT_V8Z24                       0x18u
#define NV_C797_ZT_FMT_ZF32_X24S8                  0x19u
#define NV_C797_ZT_FMT_X8Z24_X16V8S8               0x1du
#define NV_C797_ZT_FMT_ZF32_X16V8X8                0x1eu
#define NV_C797_ZT_FMT_ZF32_X16V8S8                0x1fu

// Verified clc797.h ZCULL direction (0..1) and Z-format (0..3).
#define NV_C797_ZCULL_ZDIR_LESS                    0u
#define NV_C797_ZCULL_ZDIR_GREATER                 1u
#define NV_C797_ZCULL_ZFMT_MSB                     0u
#define NV_C797_ZCULL_ZFMT_FP                      1u
#define NV_C797_ZCULL_ZFMT_ZTRICK                  2u
#define NV_C797_ZCULL_ZFMT_ZF32_1                  3u

// Verified clc797.h ZCULL subregion format codes (0..12, and 15 = NONE; 13..14 invalid holes!).
#define NV_C797_ZCULL_SUBREG_FMT_Z_16X16X2_4X4     0x0u
#define NV_C797_ZCULL_SUBREG_FMT_ZS_16X16_4X4      0x1u
#define NV_C797_ZCULL_SUBREG_FMT_Z_4X8_1X1         0xcu
#define NV_C797_ZCULL_SUBREG_FMT_NONE              0xfu

#define NV_C797_ZT_MAX_GOB_LOG2                    5u

struct NVAmpereDepthStencilTargetDesc610 {
    bool enabled;
    NVGspWprU64 gpuVa40;        // 256-byte aligned 40-bit VA
    NVU32 widthPixels;          // 1..32768
    NVU32 heightPixels;         // 1..32768
    NVU32 hwFormat;             // NV_C797_ZT_FMT_*
    NVU32 blockHeightLog2;      // 0..5 (1..32 GOBs tall)
    NVU32 arrayLayers;          // 1..2048
    NVU32 arraySlicePitchBytes; // 256-byte aligned slice stride when arrayLayers > 1
    NVU32 baseLayerOffset;      // 0..2047
    bool enableZCompression;
};

struct NVAmpereDepthBoundsControl610 {
    bool depthTestEnable;
    bool depthWriteEnable;
    NVU32 depthFunc;            // OGL 0x200..0x207 or D3D 1..8
    bool depthBoundsTestEnable;
    NVU32 depthBoundsMinBits;   // FPU-free IEEE-754 float32 bits
    NVU32 depthBoundsMaxBits;   // FPU-free IEEE-754 float32 bits
    bool postZPsImaskEnable;
};

struct NVAmpereZcullPipelineConfig610 {
    bool visiblePrimOptEnable;
    bool ropBypassEnable;
    bool ropBypassNoStall;
    bool ropBypassCullEverything;
    NVU32 ropBypassThreshold;   // 0..15
    bool serializationEnable;
    NVU32 serializationApplied; // 0..3
    NVU32 zdir;                 // 0=LESS, 1=GREATER (Metal Reverse-Z!)
    NVU32 zformat;              // 0..3 (MSB/FP/ZTRICK/ZF32_1)
    bool subregionEnable;
    NVU32 normalizedAliquots;   // 24-bit
    NVU32 subregionId;          // 0..255
    NVU32 subregionAliquots;    // 0..65535
    NVU32 subregionFormat;      // 0..12 or 15 (NONE)
    bool adaptiveAssign;        // false=Static(0), true=Adaptive(1)
};

static inline bool nvC797ZtFormatValid(NVU32 fmt)
{
    switch (fmt) {
    case NV_C797_ZT_FMT_ZF32:
    case NV_C797_ZT_FMT_Z16:
    case NV_C797_ZT_FMT_Z24S8:
    case NV_C797_ZT_FMT_X8Z24:
    case NV_C797_ZT_FMT_S8Z24:
    case NV_C797_ZT_FMT_S8:
    case NV_C797_ZT_FMT_V8Z24:
    case NV_C797_ZT_FMT_ZF32_X24S8:
    case NV_C797_ZT_FMT_X8Z24_X16V8S8:
    case NV_C797_ZT_FMT_ZF32_X16V8X8:
    case NV_C797_ZT_FMT_ZF32_X16V8S8:
        return true;
    default:
        return false;
    }
}

static inline bool nvC797ZtDepthFuncValid(NVU32 fn)
{
    return (fn >= 0x200u && fn <= 0x207u) || (fn >= 1u && fn <= 8u);
}

static inline bool nvC797ZtSubregionFormatValid(NVU32 fmt)
{
    return fmt <= NV_C797_ZCULL_SUBREG_FMT_Z_4X8_1X1 || fmt == NV_C797_ZCULL_SUBREG_FMT_NONE;
}

static inline bool nvC797ZtFloatFinite(NVU32 bits)
{
    return ((bits >> 23) & 0xffu) != 0xffu;
}

static inline NVU32 nvC797ZtFloatOrderKey(NVU32 bits)
{
    return (bits & 0x80000000u) ? ~bits : (bits ^ 0x80000000u);
}

static inline bool nvC797ZtFloatLe(NVU32 a, NVU32 b)
{
    if (!nvC797ZtFloatFinite(a) || !nvC797ZtFloatFinite(b)) return false;
    const NVU32 ca = ((a & 0x7fffffffu) == 0u) ? 0u : a;
    const NVU32 cb = ((b & 0x7fffffffu) == 0u) ? 0u : b;
    return nvC797ZtFloatOrderKey(ca) <= nvC797ZtFloatOrderKey(cb);
}

// Configure or disable full layered Depth/Stencil Target + Z-compression (2 dwords disabled, 16 dwords enabled).
static inline NVGspRm610Status nvC797EmitDepthStencilTargetFull(
    NVAmpere3dStream610 *s, const NVAmpereDepthStencilTargetDesc610 *desc)
{
    if (!s || !desc) return NV_GSP_RM610_ERR_ARGUMENT;
    if (!desc->enabled) {
        if (!nvAmpere3dStreamReserve(s, 2u)) return NV_GSP_RM610_ERR_SIZE;
        s->push[s->count++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_ZT_FULL_SELECT, 1u);
        s->push[s->count++] = 0u;
        return NV_GSP_RM610_OK;
    }

    if (!nvC797ZtFormatValid(desc->hwFormat) ||
        !desc->widthPixels || desc->widthPixels > 32768u ||
        !desc->heightPixels || desc->heightPixels > 32768u ||
        desc->blockHeightLog2 > NV_C797_ZT_MAX_GOB_LOG2 ||
        !desc->arrayLayers || desc->arrayLayers > 2048u ||
        desc->baseLayerOffset >= desc->arrayLayers ||
        !nvAmpereComputeVa40Valid(desc->gpuVa40, 256u, 256u))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (desc->arrayLayers > 1u &&
        (!desc->arraySlicePitchBytes || (desc->arraySlicePitchBytes & 255u) != 0u))
        return NV_GSP_RM610_ERR_ARGUMENT;

    if (!nvAmpere3dStreamReserve(s, 16u)) return NV_GSP_RM610_ERR_SIZE;

    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_ZT_FULL_BASE, 5u);
    s->push[p++] = static_cast<NVU32>((desc->gpuVa40 >> 32) & 0xffu);
    s->push[p++] = static_cast<NVU32>(desc->gpuVa40 & 0xffffffffull);
    s->push[p++] = desc->hwFormat;
    s->push[p++] = (desc->blockHeightLog2 & 0xfu) << 4; // width=1 GOB, depth=1 GOB
    s->push[p++] = desc->arraySlicePitchBytes >> 2;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_ZT_FULL_SIZE_A, 3u);
    s->push[p++] = desc->widthPixels;
    s->push[p++] = desc->heightPixels;
    s->push[p++] = (desc->arrayLayers & 0xffffu) | ((desc->arrayLayers == 1u) ? (1u << 16) : 0u);
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_ZT_FULL_SELECT, 1u);
    s->push[p++] = 1u;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_ZT_FULL_LAYER, 1u);
    s->push[p++] = desc->baseLayerOffset & 0xffffu;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_ZT_Z_COMPRESSION, 1u);
    s->push[p++] = desc->enableZCompression ? 1u : 0u;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Configure Depth Test/Write/Func, FPU-free Depth Bounds [min..max], and Post-Z PS IMask (13 dwords).
static inline NVGspRm610Status nvC797EmitDepthControlAndBounds(
    NVAmpere3dStream610 *s, const NVAmpereDepthBoundsControl610 *cfg)
{
    if (!s || !cfg || !nvC797ZtDepthFuncValid(cfg->depthFunc))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (cfg->depthBoundsTestEnable &&
        !nvC797ZtFloatLe(cfg->depthBoundsMinBits, cfg->depthBoundsMaxBits))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 13u)) return NV_GSP_RM610_ERR_SIZE;

    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_ZT_POST_Z_PS_IMASK, 1u);
    s->push[p++] = cfg->postZPsImaskEnable ? 1u : 0u;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_ZT_DEPTH_BOUNDS_MIN, 2u);
    s->push[p++] = cfg->depthBoundsMinBits;
    s->push[p++] = cfg->depthBoundsMaxBits;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_ZT_DEPTH_TEST, 1u);
    s->push[p++] = cfg->depthTestEnable ? 1u : 0u;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_ZT_DEPTH_WRITE, 1u);
    s->push[p++] = cfg->depthWriteEnable ? 1u : 0u;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_ZT_DEPTH_FUNC, 1u);
    s->push[p++] = cfg->depthFunc;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_ZT_DEPTH_BOUNDS_TEST, 1u);
    s->push[p++] = cfg->depthBoundsTestEnable ? 1u : 0u;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Configure ZCULL Direction/Format (supports Metal Reverse-Z), Serialization, ROP-Bypass & Subregions (12 dwords).
static inline NVGspRm610Status nvC797EmitZcullPipelineAndSubregion(
    NVAmpere3dStream610 *s, const NVAmpereZcullPipelineConfig610 *cfg)
{
    if (!s || !cfg ||
        cfg->ropBypassThreshold > 15u ||
        cfg->serializationApplied > 3u ||
        cfg->zdir > NV_C797_ZCULL_ZDIR_GREATER ||
        cfg->zformat > NV_C797_ZCULL_ZFMT_ZF32_1 ||
        cfg->normalizedAliquots > 0x00ffffffu ||
        cfg->subregionId > 0xffu ||
        cfg->subregionAliquots > 0xffffu ||
        !nvC797ZtSubregionFormatValid(cfg->subregionFormat))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 12u)) return NV_GSP_RM610_ERR_SIZE;

    const NVU32 bypassWord = (cfg->ropBypassEnable ? 1u : 0u) |
                             (cfg->ropBypassNoStall ? (1u << 4) : 0u) |
                             (cfg->ropBypassCullEverything ? (1u << 8) : 0u) |
                             ((cfg->ropBypassThreshold & 0xfu) << 12);
    const NVU32 subCtlWord = (cfg->subregionEnable ? 1u : 0u) |
                             ((cfg->normalizedAliquots & 0x00ffffffu) << 4);
    const NVU32 subAllocWord = (cfg->subregionId & 0xffu) |
                               ((cfg->subregionAliquots & 0xffffu) << 8) |
                               ((cfg->subregionFormat & 0xfu) << 24);
    const NVU32 serWord = (cfg->serializationEnable ? 1u : 0u) |
                          ((cfg->serializationApplied & 0x3u) << 4);
    const NVU32 dirFmtWord = (cfg->zdir & 0xffffu) | ((cfg->zformat & 0xffffu) << 16);

    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_ZCULL_VIS_PRIM_OPT, 1u);
    s->push[p++] = cfg->visiblePrimOptEnable ? 1u : 0u;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_ZCULL_ROP_BYPASS, 2u);
    s->push[p++] = bypassWord;
    s->push[p++] = subCtlWord;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_ZCULL_SUBREGION_ALLOC, 2u);
    s->push[p++] = subAllocWord;
    s->push[p++] = cfg->adaptiveAssign ? 1u : 0u;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_ZCULL_SERIALIZATION, 1u);
    s->push[p++] = serWord;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_ZCULL_DIR_FORMAT, 1u);
    s->push[p++] = dirFmtWord;
    s->count = p;
    return NV_GSP_RM610_OK;
}

#endif // NV_AMPERE_DEPTH_CONSERVATIVE610_HPP
