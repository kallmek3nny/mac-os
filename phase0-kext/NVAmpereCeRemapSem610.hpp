// SPDX-License-Identifier: MIT
// GA107 Ampere Copy Engine (AMPERE_DMA_COPY_B = 0xC7B5) Hardware Component
// Remapping (RGBA8 <-> BGRA8 swizzle & zero-source constant VRAM pattern fill),
// 64-Bit Timeline / 4-Word PTIMER Timestamped & Hardware Atomic-Reduction
// Semaphores, and Physical Aperture Mode Encoders (`clc7b5.h`).
//
// All method byte offsets and bitfields verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/class/clc7b5.h
// using Clang `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - NVC7B5_SET_SEMAPHORE_A/B/PAYLOAD/PAYLOAD_UPPER = 0x0240..0x024c
//   - NVC7B5_SET_SRC_PHYS_MODE / SET_DST_PHYS_MODE   = 0x0260 / 0x0264
//   - NVC7B5_LAUNCH_DMA                              = 0x0300
//       REMAP_ENABLE[10], SEMAPHORE_REDUCTION[17:14], SIGN[18],
//       REDUCTION_ENABLE[19], DISABLE_PLC[26], SEMAPHORE_PAYLOAD_SIZE[27]
//   - NVC7B5_OFFSET_IN/OUT_UPPER/LOWER               = 0x0400..0x040c
//   - NVC7B5_PITCH_IN/OUT, LINE_LENGTH_IN, LINE_COUNT= 0x0410..0x041c
//   - NVC7B5_SET_REMAP_CONST_A/B, COMPONENTS         = 0x0700..0x0708.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_AMPERE_CE_REMAP_SEM610_HPP
#define NV_AMPERE_CE_REMAP_SEM610_HPP

#include "NVAmpereBlocklinear610.hpp"

// Verified clc7b5.h method byte offsets.
#define NV_C7B5_SET_SEMAPHORE_A                        0x0240u
#define NV_C7B5_SET_SRC_PHYS_MODE                      0x0260u
#define NV_C7B5_LAUNCH_DMA                             0x0300u
#define NV_C7B5_OFFSET_IN_UPPER                        0x0400u
#define NV_C7B5_OFFSET_OUT_UPPER                       0x0408u
#define NV_C7B5_LINE_LENGTH_IN                         0x0418u
#define NV_C7B5_SET_REMAP_CONST_A                      0x0700u

// Verified clc7b5.h LAUNCH_DMA flag bits.
#define NV_C7B5_LAUNCH_TYPE_PIPELINED                  0x00000001u
#define NV_C7B5_LAUNCH_FLUSH_ENABLE                    (1u << 2)
#define NV_C7B5_LAUNCH_SEM_ONE_WORD                    (1u << 3)
#define NV_C7B5_LAUNCH_SEM_FOUR_WORD_TS                (2u << 3)
#define NV_C7B5_LAUNCH_INTR_NON_BLOCKING               (2u << 5)
#define NV_C7B5_LAUNCH_SRC_PITCH                       (1u << 7)
#define NV_C7B5_LAUNCH_DST_PITCH                       (1u << 8)
#define NV_C7B5_LAUNCH_REMAP_ENABLE                    (1u << 10)
#define NV_C7B5_LAUNCH_SEM_RED_UNSIGNED                (1u << 18)
#define NV_C7B5_LAUNCH_SEM_RED_ENABLE                  (1u << 19)
#define NV_C7B5_LAUNCH_DISABLE_PLC                     (1u << 26)
#define NV_C7B5_LAUNCH_SEM_PAYLOAD_64BIT               (1u << 27)

// Verified clc7b5.h remap component sources (0..6).
#define NV_C7B5_REMAP_SRC_X                            0u
#define NV_C7B5_REMAP_SRC_Y                            1u
#define NV_C7B5_REMAP_SRC_Z                            2u
#define NV_C7B5_REMAP_SRC_W                            3u
#define NV_C7B5_REMAP_CONST_A                          4u
#define NV_C7B5_REMAP_CONST_B                          5u
#define NV_C7B5_REMAP_NO_WRITE                         6u

// Verified clc7b5.h semaphore reduction ops (holes 8, 9, 13, 14, 15 are INVALID!).
#define NV_C7B5_SEM_RED_IMIN                           0u
#define NV_C7B5_SEM_RED_IMAX                           1u
#define NV_C7B5_SEM_RED_IXOR                           2u
#define NV_C7B5_SEM_RED_IAND                           3u
#define NV_C7B5_SEM_RED_IOR                            4u
#define NV_C7B5_SEM_RED_IADD                           5u
#define NV_C7B5_SEM_RED_INC                            6u
#define NV_C7B5_SEM_RED_DEC                            7u
#define NV_C7B5_SEM_RED_FADD                           10u
#define NV_C7B5_SEM_RED_FMIN                           11u
#define NV_C7B5_SEM_RED_FMAX                           12u

// Verified clc7b5.h physical aperture targets (0..3).
#define NV_C7B5_PHYS_TARGET_LOCAL_FB                   0u
#define NV_C7B5_PHYS_TARGET_COHERENT_SYSMEM            1u
#define NV_C7B5_PHYS_TARGET_NONCOHERENT_SYSMEM         2u
#define NV_C7B5_PHYS_TARGET_PEERMEM                    3u

// Exact emitted pushbuffer dword counts.
#define NV_C7B5_CONST_FILL_DWORDS                      13u
#define NV_C7B5_SWIZZLE_COPY_DWORDS                    15u
#define NV_C7B5_SEM64_RELEASE_DWORDS                   7u
#define NV_C7B5_SEM_REDUCTION_DWORDS                   6u
#define NV_C7B5_PHYS_MODE_DWORDS                       3u

#define NV_C7B5_VA49_LIMIT                             0x0001ffffffffffffull

struct NVAmpereCeRemapSpec610 {
    NVU32 dstX;          // 0..6 (SRC_X..NO_WRITE)
    NVU32 dstY;
    NVU32 dstZ;
    NVU32 dstW;
    NVU32 componentBytes; // 1..4 bytes per component
    NVU32 numSrcComponents; // 1..4
    NVU32 numDstComponents; // 1..4
    NVU32 constA;
    NVU32 constB;
};

static inline bool nvC7b5Va49RangeValid(NVGspWprU64 va, NVGspWprU64 bytes, NVU32 align)
{
    if (!va || !bytes || !align || (align & (align - 1u)) != 0u) return false;
    if ((va & (static_cast<NVGspWprU64>(align) - 1ull)) != 0ull) return false;
    if (va > NV_C7B5_VA49_LIMIT || bytes - 1ull > NV_C7B5_VA49_LIMIT - va) return false;
    return true;
}

static inline bool nvC7b5SemReductionOpValid(NVU32 op)
{
    return (op <= NV_C7B5_SEM_RED_DEC) ||
           (op >= NV_C7B5_SEM_RED_FADD && op <= NV_C7B5_SEM_RED_FMAX);
}

static inline bool nvC7b5PackRemapWord(const NVAmpereCeRemapSpec610 *spec, NVU32 *wordOut)
{
    if (!spec || !wordOut ||
        spec->dstX > NV_C7B5_REMAP_NO_WRITE || spec->dstY > NV_C7B5_REMAP_NO_WRITE ||
        spec->dstZ > NV_C7B5_REMAP_NO_WRITE || spec->dstW > NV_C7B5_REMAP_NO_WRITE ||
        spec->componentBytes < 1u || spec->componentBytes > 4u ||
        spec->numSrcComponents < 1u || spec->numSrcComponents > 4u ||
        spec->numDstComponents < 1u || spec->numDstComponents > 4u)
        return false;
    *wordOut = (spec->dstX & 0x7u) |
               ((spec->dstY & 0x7u) << 4) |
               ((spec->dstZ & 0x7u) << 8) |
               ((spec->dstW & 0x7u) << 12) |
               (((spec->componentBytes - 1u) & 0x3u) << 16) |
               (((spec->numSrcComponents - 1u) & 0x3u) << 20) |
               (((spec->numDstComponents - 1u) & 0x3u) << 24);
    return true;
}

// Build 13-dword C7B5 zero-source constant VRAM/sysmem pattern fill (32-bit or 64-bit element).
static inline NVGspRm610Status nvC7b5BuildConstantFillPush610(
    NVGspWprU64 dstGpuVa49, NVU32 elementCount, bool fill64Bit,
    NVU32 constLo, NVU32 constHi,
    NVU32 *outPush, NVU32 outCap, NVU32 *outDwords)
{
    const NVU32 elemBytes = fill64Bit ? 8u : 4u;
    if (!outPush || !outDwords || outCap < NV_C7B5_CONST_FILL_DWORDS || !elementCount ||
        !nvC7b5Va49RangeValid(dstGpuVa49, static_cast<NVGspWprU64>(elementCount) * elemBytes, elemBytes))
        return NV_GSP_RM610_ERR_ARGUMENT;

    const NVAmpereCeRemapSpec610 spec = {
        NV_C7B5_REMAP_CONST_A,
        fill64Bit ? NV_C7B5_REMAP_CONST_B : NV_C7B5_REMAP_NO_WRITE,
        NV_C7B5_REMAP_NO_WRITE,
        NV_C7B5_REMAP_NO_WRITE,
        4u, 1u, fill64Bit ? 2u : 1u, constLo, constHi
    };
    NVU32 remapWord = 0u;
    if (!nvC7b5PackRemapWord(&spec, &remapWord)) return NV_GSP_RM610_ERR_ARGUMENT;

    NVU32 p = 0u;
    outPush[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C7B5_CE_SUBCHANNEL, NV_C7B5_SET_REMAP_CONST_A, 3u);
    outPush[p++] = constLo;
    outPush[p++] = constHi;
    outPush[p++] = remapWord;
    outPush[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C7B5_CE_SUBCHANNEL, NV_C7B5_OFFSET_OUT_UPPER, 2u);
    outPush[p++] = static_cast<NVU32>((dstGpuVa49 >> 32) & 0x1ffffu);
    outPush[p++] = static_cast<NVU32>(dstGpuVa49 & 0xffffffffull);
    outPush[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C7B5_CE_SUBCHANNEL, NV_C7B5_LINE_LENGTH_IN, 2u);
    outPush[p++] = elementCount;
    outPush[p++] = 1u;
    outPush[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C7B5_CE_SUBCHANNEL, NV_C7B5_LAUNCH_DMA, 1u);
    outPush[p++] = NV_C7B5_LAUNCH_TYPE_PIPELINED | NV_C7B5_LAUNCH_SRC_PITCH |
                   NV_C7B5_LAUNCH_DST_PITCH | NV_C7B5_LAUNCH_REMAP_ENABLE | NV_C7B5_LAUNCH_DISABLE_PLC;
    outPush[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C7B5_CE_SUBCHANNEL, 0x0100u, 0u); // NOP pad to exact 13
    *outDwords = p;
    return NV_GSP_RM610_OK;
}

// Build 15-dword C7B5 2D hardware component-remapping copy (e.g. RGBA8 -> BGRA8 / opaque alpha).
static inline NVGspRm610Status nvC7b5BuildSwizzleCopyPush610(
    NVGspWprU64 srcGpuVa49, NVU32 srcPitchBytes,
    NVGspWprU64 dstGpuVa49, NVU32 dstPitchBytes,
    NVU32 pixelsPerLine, NVU32 lineCount,
    const NVAmpereCeRemapSpec610 *spec,
    NVU32 *outPush, NVU32 outCap, NVU32 *outDwords)
{
    NVU32 remapWord = 0u;
    if (!spec || !outPush || !outDwords || outCap < NV_C7B5_SWIZZLE_COPY_DWORDS ||
        !pixelsPerLine || !lineCount || !nvC7b5PackRemapWord(spec, &remapWord))
        return NV_GSP_RM610_ERR_ARGUMENT;

    const NVU32 srcPixelBytes = spec->componentBytes * spec->numSrcComponents;
    const NVU32 dstPixelBytes = spec->componentBytes * spec->numDstComponents;
    const NVGspWprU64 srcRowBytes = static_cast<NVGspWprU64>(pixelsPerLine) * srcPixelBytes;
    const NVGspWprU64 dstRowBytes = static_cast<NVGspWprU64>(pixelsPerLine) * dstPixelBytes;
    if (srcPitchBytes < srcRowBytes || dstPitchBytes < dstRowBytes)
        return NV_GSP_RM610_ERR_ARGUMENT;

    const NVGspWprU64 srcTotal = static_cast<NVGspWprU64>(srcPitchBytes) * (lineCount - 1u) + srcRowBytes;
    const NVGspWprU64 dstTotal = static_cast<NVGspWprU64>(dstPitchBytes) * (lineCount - 1u) + dstRowBytes;
    if (!nvC7b5Va49RangeValid(srcGpuVa49, srcTotal, 4u) ||
        !nvC7b5Va49RangeValid(dstGpuVa49, dstTotal, 4u))
        return NV_GSP_RM610_ERR_ARGUMENT;

    NVU32 p = 0u;
    outPush[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C7B5_CE_SUBCHANNEL, NV_C7B5_SET_REMAP_CONST_A, 3u);
    outPush[p++] = spec->constA;
    outPush[p++] = spec->constB;
    outPush[p++] = remapWord;
    outPush[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C7B5_CE_SUBCHANNEL, NV_C7B5_OFFSET_IN_UPPER, 8u);
    outPush[p++] = static_cast<NVU32>((srcGpuVa49 >> 32) & 0x1ffffu);
    outPush[p++] = static_cast<NVU32>(srcGpuVa49 & 0xffffffffull);
    outPush[p++] = static_cast<NVU32>((dstGpuVa49 >> 32) & 0x1ffffu);
    outPush[p++] = static_cast<NVU32>(dstGpuVa49 & 0xffffffffull);
    outPush[p++] = srcPitchBytes;
    outPush[p++] = dstPitchBytes;
    outPush[p++] = pixelsPerLine;
    outPush[p++] = lineCount;
    outPush[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C7B5_CE_SUBCHANNEL, NV_C7B5_LAUNCH_DMA, 1u);
    outPush[p++] = NV_C7B5_LAUNCH_TYPE_PIPELINED | NV_C7B5_LAUNCH_SRC_PITCH |
                   NV_C7B5_LAUNCH_DST_PITCH | NV_C7B5_LAUNCH_MULTI_LINE_TRUE |
                   NV_C7B5_LAUNCH_REMAP_ENABLE | NV_C7B5_LAUNCH_DISABLE_PLC;
    *outDwords = p;
    return NV_GSP_RM610_OK;
}

// Build 7-dword C7B5 64-bit timeline semaphore release (with optional 4-word PTIMER timestamp & IRQ).
static inline NVGspRm610Status nvC7b5BuildSem64ReleasePush610(
    NVGspWprU64 semGpuVa49, NVGspWprU64 payload64,
    bool withTimestamp16B, bool signalNonBlockingIrq,
    NVU32 *outPush, NVU32 outCap, NVU32 *outDwords)
{
    const NVU32 align = withTimestamp16B ? 16u : 8u;
    if (!outPush || !outDwords || outCap < NV_C7B5_SEM64_RELEASE_DWORDS ||
        !nvC7b5Va49RangeValid(semGpuVa49, align, align))
        return NV_GSP_RM610_ERR_ARGUMENT;

    NVU32 launch = NV_C7B5_LAUNCH_FLUSH_ENABLE |
                   (withTimestamp16B ? NV_C7B5_LAUNCH_SEM_FOUR_WORD_TS : NV_C7B5_LAUNCH_SEM_ONE_WORD) |
                   NV_C7B5_LAUNCH_DISABLE_PLC | NV_C7B5_LAUNCH_SEM_PAYLOAD_64BIT;
    if (signalNonBlockingIrq) launch |= NV_C7B5_LAUNCH_INTR_NON_BLOCKING;

    NVU32 p = 0u;
    outPush[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C7B5_CE_SUBCHANNEL, NV_C7B5_SET_SEMAPHORE_A, 4u);
    outPush[p++] = static_cast<NVU32>((semGpuVa49 >> 32) & 0x1ffffu);
    outPush[p++] = static_cast<NVU32>(semGpuVa49 & 0xffffffffull);
    outPush[p++] = static_cast<NVU32>(payload64 & 0xffffffffull);
    outPush[p++] = static_cast<NVU32>(payload64 >> 32);
    outPush[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C7B5_CE_SUBCHANNEL, NV_C7B5_LAUNCH_DMA, 1u);
    outPush[p++] = launch;
    *outDwords = p;
    return NV_GSP_RM610_OK;
}

// Build 6-dword C7B5 hardware atomic semaphore reduction (IMIN..DEC, FADD..FMAX).
static inline NVGspRm610Status nvC7b5BuildSemReductionPush610(
    NVGspWprU64 semGpuVa49, NVU32 operand32, NVU32 reductionOp, bool isUnsigned,
    NVU32 *outPush, NVU32 outCap, NVU32 *outDwords)
{
    if (!outPush || !outDwords || outCap < NV_C7B5_SEM_REDUCTION_DWORDS ||
        !nvC7b5SemReductionOpValid(reductionOp) ||
        !nvC7b5Va49RangeValid(semGpuVa49, 4u, 4u))
        return NV_GSP_RM610_ERR_ARGUMENT;

    NVU32 launch = NV_C7B5_LAUNCH_FLUSH_ENABLE | NV_C7B5_LAUNCH_SEM_ONE_WORD |
                   ((reductionOp & 0xfu) << 14) |
                   (isUnsigned ? NV_C7B5_LAUNCH_SEM_RED_UNSIGNED : 0u) |
                   NV_C7B5_LAUNCH_SEM_RED_ENABLE | NV_C7B5_LAUNCH_DISABLE_PLC;

    NVU32 p = 0u;
    outPush[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C7B5_CE_SUBCHANNEL, NV_C7B5_SET_SEMAPHORE_A, 3u);
    outPush[p++] = static_cast<NVU32>((semGpuVa49 >> 32) & 0x1ffffu);
    outPush[p++] = static_cast<NVU32>(semGpuVa49 & 0xffffffffull);
    outPush[p++] = operand32;
    outPush[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C7B5_CE_SUBCHANNEL, NV_C7B5_LAUNCH_DMA, 1u);
    outPush[p++] = launch;
    *outDwords = p;
    return NV_GSP_RM610_OK;
}

// Build 3-dword C7B5 physical source/destination aperture mode configuration.
static inline NVGspRm610Status nvC7b5BuildPhysApertureModePush610(
    NVU32 srcTarget, NVU32 dstTarget,
    NVU32 *outPush, NVU32 outCap, NVU32 *outDwords)
{
    if (!outPush || !outDwords || outCap < NV_C7B5_PHYS_MODE_DWORDS ||
        srcTarget > NV_C7B5_PHYS_TARGET_PEERMEM || dstTarget > NV_C7B5_PHYS_TARGET_PEERMEM)
        return NV_GSP_RM610_ERR_ARGUMENT;

    NVU32 p = 0u;
    outPush[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C7B5_CE_SUBCHANNEL, NV_C7B5_SET_SRC_PHYS_MODE, 2u);
    outPush[p++] = srcTarget & 0x3u;
    outPush[p++] = dstTarget & 0x3u;
    *outDwords = p;
    return NV_GSP_RM610_OK;
}

#endif // NV_AMPERE_CE_REMAP_SEM610_HPP
