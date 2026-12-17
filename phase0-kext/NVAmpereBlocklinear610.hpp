// SPDX-License-Identifier: MIT
// GA107 Ampere Hardware Blocklinear (GOB / Tiled) Surface & Mipmap Layout Math,
// Bijective GOB Swizzle Addressing, and Copy-Engine (AMPERE_DMA_COPY_B = 0xC7B5)
// 2D Pitch <-> Blocklinear Hardware Blit / Detile Pushbuffer Encoders.
//
// All method offsets and bitfields verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/class/clc7b5.h:
//   LAUNCH_DMA = 0x0300 (:84-160:
//       SRC_MEMORY_LAYOUT[7]: BLOCKLINEAR=0, PITCH=1
//       DST_MEMORY_LAYOUT[8]: BLOCKLINEAR=0, PITCH=1
//       MULTI_LINE_ENABLE[9]: TRUE=1, DISABLE_PLC[26]=1)
//   OFFSET_IN/OUT = 0x0400..0x040c (:161-168, 49-bit VA)
//   PITCH_IN/OUT = 0x0410/0x0414 (:169-172)
//   LINE_LENGTH_IN/LINE_COUNT = 0x0418/0x041c (:173-176)
//   SET_DST_BLOCK_SIZE..ORIGIN = 0x070c..0x0720 (:229-258:
//       WIDTH[3:0]=0, HEIGHT[7:4]=0..5, DEPTH[11:8]=0..5, GOB_HEIGHT[15:12]=1 (FERMI_8))
//   SET_SRC_BLOCK_SIZE..ORIGIN = 0x0728..0x073c (:259-288).
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_AMPERE_BLOCKLINEAR610_HPP
#define NV_AMPERE_BLOCKLINEAR610_HPP

#include "NVPushbuffer.hpp"
#include "NVGspRmBootstrap610.hpp"

// Ampere GOB physical dimensions (Fermi..Blackwell: 64 bytes wide x 8 rows = 512 bytes).
#define NV_AMPERE_GOB_WIDTH_BYTES                  64u
#define NV_AMPERE_GOB_HEIGHT_ROWS                  8u
#define NV_AMPERE_GOB_BYTES                        512u
#define NV_AMPERE_MAX_GOB_LOG2                     5u   // up to 32 GOBs tall/deep
#define NV_AMPERE_MAX_MIP_LEVELS                   16u

// Verified clc7b5.h 2D & blocklinear method offsets.
#define NV_C7B5_CE_SUBCHANNEL                      4u
#define NV_C7B5_PITCH_IN                           0x0410u
#define NV_C7B5_PITCH_OUT                          0x0414u
#define NV_C7B5_LINE_COUNT                         0x041cu
#define NV_C7B5_SET_DST_BLOCK_SIZE                 0x070cu
#define NV_C7B5_SET_SRC_BLOCK_SIZE                 0x0728u

// Verified clc7b5.h LAUNCH_DMA & BLOCK_SIZE bit encodings.
#define NV_C7B5_LAUNCH_SRC_BLOCKLINEAR             0x00000000u
#define NV_C7B5_LAUNCH_DST_BLOCKLINEAR             0x00000000u
#define NV_C7B5_LAUNCH_MULTI_LINE_TRUE             (1u << 9)
#define NV_C7B5_BLOCK_GOB_HEIGHT_FERMI_8           (1u << 12)

// Pushbuffer dword counts for 2D / blocklinear copies (without trailing fence).
#define NV_C7B5_PITCH_TO_BL_DWORDS                 18u // OFFSETS+PITCH+LINE(9) + DST_BL(7) + LAUNCH(2)
#define NV_C7B5_BL_TO_PITCH_DWORDS                 18u
#define NV_C7B5_PITCH_2D_RECT_DWORDS               11u

struct NVAmpereMipLevelLayout610 {
    NVU32 widthElements;   // pixels (uncompressed) or 4x4 blocks (BCn)
    NVU32 heightElements;
    NVU32 depthSlices;
    NVU32 gobHeightLog2;   // hardware-shrunk block height log2 (0..5)
    NVU32 gobDepthLog2;    // hardware-shrunk block depth log2 (0..5)
    NVU32 blocksX;
    NVU32 blocksY;
    NVU32 blocksZ;
    NVGspWprU64 offsetBytes;
    NVGspWprU64 sizeBytes;
};

struct NVAmpereBlocklinearLayout610 {
    NVU32 baseWidth;
    NVU32 baseHeight;
    NVU32 baseDepth;
    NVU32 arrayLayers;
    NVU32 bytesPerElement; // bpp (1,2,4,8,16) or compressed block bytes (8 for BC1/4, 16 for BC3/5/7)
    NVU32 blockDimPixels;  // 1 for uncompressed, 4 for BCn
    NVU32 mipLevels;
    NVU32 baseGobHeightLog2;
    NVU32 baseGobDepthLog2;
    NVGspWprU64 layerStrideBytes;
    NVGspWprU64 totalBytes;
    NVAmpereMipLevelLayout610 mips[NV_AMPERE_MAX_MIP_LEVELS];
    bool valid;
};

struct NVAmpereBlCopyConfig610 {
    NVGspWprU64 pitchGpuVa;    // 49-bit VA
    NVU32 pitchStrideBytes;    // >= copyRowBytes
    NVGspWprU64 blGpuVa;       // 49-bit VA, 512-byte GOB aligned
    NVU32 blWidthBytes;        // full blocklinear surface width in bytes
    NVU32 blHeightRows;        // full blocklinear surface height in rows/blocks
    NVU32 blDepth;             // >= 1
    NVU32 blLayer;             // < blDepth
    NVU32 blGobHeightLog2;     // 0..5
    NVU32 blGobDepthLog2;      // 0..5
    NVU32 blOriginXBytes;      // X offset in bytes (<= 65535)
    NVU32 blOriginYRows;       // Y offset in rows (<= 65535)
    NVU32 copyRowBytes;        // bytes copied per row (> 0)
    NVU32 copyRowCount;        // rows copied (> 0)
};

// Hardware mip-level block height shrinking (NVIDIA Ampere TRM / Nouveau / NVK):
// Shrinks gobHeightLog2 while the mip height fits in half the current block height.
static inline NVU32 nvAmpereShrinkGobHeightLog2(NVU32 mipHeightRows, NVU32 baseGobHeightLog2)
{
    NVU32 h = (baseGobHeightLog2 > NV_AMPERE_MAX_GOB_LOG2) ? NV_AMPERE_MAX_GOB_LOG2 : baseGobHeightLog2;
    while (h > 0u && mipHeightRows <= (NV_AMPERE_GOB_HEIGHT_ROWS << (h - 1u))) {
        --h;
    }
    return h;
}

static inline NVU32 nvAmpereShrinkGobDepthLog2(NVU32 mipDepth, NVU32 baseGobDepthLog2)
{
    NVU32 d = (baseGobDepthLog2 > NV_AMPERE_MAX_GOB_LOG2) ? NV_AMPERE_MAX_GOB_LOG2 : baseGobDepthLog2;
    while (d > 0u && mipDepth <= (1u << (d - 1u))) {
        --d;
    }
    return d;
}

static inline NVU32 nvAmperePackCeBlockSize(NVU32 gobHeightLog2, NVU32 gobDepthLog2)
{
    return ((gobHeightLog2 & 0xfu) << 4) |
           ((gobDepthLog2 & 0xfu) << 8) |
           NV_C7B5_BLOCK_GOB_HEIGHT_FERMI_8;
}

// Compute complete Ampere Blocklinear surface & mipmap chain layout!
static inline bool nvAmpereComputeBlocklinearLayout610(
    NVU32 widthPixels, NVU32 heightPixels, NVU32 depth, NVU32 arrayLayers,
    NVU32 bytesPerElement, NVU32 blockDimPixels, NVU32 mipLevels,
    NVU32 baseGobHeightLog2, NVU32 baseGobDepthLog2,
    NVAmpereBlocklinearLayout610 *out)
{
    if (!out) return false;
    *out = {};
    if (!widthPixels || widthPixels > 65536u || !heightPixels || heightPixels > 65536u ||
        !depth || depth > 16384u || !arrayLayers || arrayLayers > 16384u ||
        !mipLevels || mipLevels > NV_AMPERE_MAX_MIP_LEVELS ||
        baseGobHeightLog2 > NV_AMPERE_MAX_GOB_LOG2 ||
        baseGobDepthLog2 > NV_AMPERE_MAX_GOB_LOG2 ||
        (blockDimPixels != 1u && blockDimPixels != 4u))
        return false;
    if (bytesPerElement != 1u && bytesPerElement != 2u && bytesPerElement != 4u &&
        bytesPerElement != 8u && bytesPerElement != 16u)
        return false;
    if (depth > 1u && arrayLayers > 1u) return false; // 3D textures cannot also be arrays

    NVAmpereBlocklinearLayout610 lay = {};
    lay.baseWidth = widthPixels;
    lay.baseHeight = heightPixels;
    lay.baseDepth = depth;
    lay.arrayLayers = arrayLayers;
    lay.bytesPerElement = bytesPerElement;
    lay.blockDimPixels = blockDimPixels;
    lay.mipLevels = mipLevels;
    lay.baseGobHeightLog2 = baseGobHeightLog2;
    lay.baseGobDepthLog2 = baseGobDepthLog2;

    NVGspWprU64 offset = 0ull;
    for (NVU32 m = 0u; m < mipLevels; ++m) {
        const NVU32 mwPix = (widthPixels >> m) ? (widthPixels >> m) : 1u;
        const NVU32 mhPix = (heightPixels >> m) ? (heightPixels >> m) : 1u;
        const NVU32 md = (depth >> m) ? (depth >> m) : 1u;
        const NVU32 wElem = (mwPix + blockDimPixels - 1u) / blockDimPixels;
        const NVU32 hElem = (mhPix + blockDimPixels - 1u) / blockDimPixels;
        const NVU32 hLog2 = nvAmpereShrinkGobHeightLog2(hElem, baseGobHeightLog2);
        const NVU32 dLog2 = nvAmpereShrinkGobDepthLog2(md, baseGobDepthLog2);

        const NVU32 rowBytes = wElem * bytesPerElement;
        const NVU32 blocksX = (rowBytes + NV_AMPERE_GOB_WIDTH_BYTES - 1u) / NV_AMPERE_GOB_WIDTH_BYTES;
        const NVU32 blockRows = NV_AMPERE_GOB_HEIGHT_ROWS << hLog2;
        const NVU32 blocksY = (hElem + blockRows - 1u) / blockRows;
        const NVU32 blockDepth = 1u << dLog2;
        const NVU32 blocksZ = (md + blockDepth - 1u) / blockDepth;
        const NVGspWprU64 blockBytes = static_cast<NVGspWprU64>(NV_AMPERE_GOB_BYTES) << (hLog2 + dLog2);
        const NVGspWprU64 mipBytes = static_cast<NVGspWprU64>(blocksX) * blocksY * blocksZ * blockBytes;

        lay.mips[m] = {wElem, hElem, md, hLog2, dLog2, blocksX, blocksY, blocksZ, offset, mipBytes};
        offset += mipBytes;
    }

    // Align array/cubemap layer stride up to base block size (at least 512 B GOB).
    const NVGspWprU64 layerAlign = static_cast<NVGspWprU64>(NV_AMPERE_GOB_BYTES) <<
                                   (baseGobHeightLog2 + baseGobDepthLog2);
    lay.layerStrideBytes = (arrayLayers > 1u)
        ? ((offset + layerAlign - 1ull) & ~(layerAlign - 1ull))
        : offset;
    lay.totalBytes = lay.layerStrideBytes * arrayLayers;
    lay.valid = true;
    *out = lay;
    return true;
}

// Exact Fermi..Ampere intra-GOB 512-byte swizzle offset for (xByte in 0..63, yRow in 0..7):
//   sector = ((x & 0x20) >> 5) << 8 | ((y & 0x6) >> 1) << 6 | ((x & 0x10) >> 4) << 5 |
//            ((y & 0x1) << 4) | (x & 0x0f).
// Bijective permutation of [0..511] matching NVIDIA Tegra/Fermi/Ampere GOB hardware layout!
static inline NVU32 nvAmpereIntraGobOffset610(NVU32 xByte, NVU32 yRow)
{
    const NVU32 x = xByte & 63u;
    const NVU32 y = yRow & 7u;
    return ((x & 0x20u) << 3) |
           ((y & 0x06u) << 5) |
           ((x & 0x10u) << 1) |
           ((y & 0x01u) << 4) |
           (x & 0x0fu);
}

// Compute exact byte offset of (xByte, yRow) inside a 2D Blocklinear mip level!
static inline bool nvAmpereBlocklinearPixelOffset610(
    const NVAmpereMipLevelLayout610 *mip, NVU32 xByte, NVU32 yRow, NVGspWprU64 *byteOffsetOut)
{
    if (!mip || !byteOffsetOut || !mip->blocksX || !mip->blocksY ||
        mip->gobHeightLog2 > NV_AMPERE_MAX_GOB_LOG2)
        return false;
    const NVU32 gobX = xByte / NV_AMPERE_GOB_WIDTH_BYTES;
    const NVU32 blockRows = NV_AMPERE_GOB_HEIGHT_ROWS << mip->gobHeightLog2;
    const NVU32 blockY = yRow / blockRows;
    if (gobX >= mip->blocksX || blockY >= mip->blocksY) return false;

    const NVU32 gobInBlockY = (yRow % blockRows) / NV_AMPERE_GOB_HEIGHT_ROWS;
    const NVU32 blockIndex = blockY * mip->blocksX + gobX;
    const NVGspWprU64 blockBytes = static_cast<NVGspWprU64>(NV_AMPERE_GOB_BYTES) << mip->gobHeightLog2;
    *byteOffsetOut = mip->offsetBytes +
                     static_cast<NVGspWprU64>(blockIndex) * blockBytes +
                     static_cast<NVGspWprU64>(gobInBlockY) * NV_AMPERE_GOB_BYTES +
                     nvAmpereIntraGobOffset610(xByte, yRow);
    return true;
}

static inline bool nvAmpereBlCopyConfigValid(const NVAmpereBlCopyConfig610 *c)
{
    if (!c || !c->copyRowBytes || !c->copyRowCount ||
        c->pitchStrideBytes < c->copyRowBytes ||
        !c->blWidthBytes || !c->blHeightRows || !c->blDepth ||
        c->blLayer >= c->blDepth ||
        c->blGobHeightLog2 > NV_AMPERE_MAX_GOB_LOG2 ||
        c->blGobDepthLog2 > NV_AMPERE_MAX_GOB_LOG2 ||
        c->blOriginXBytes > 0xffffu || c->blOriginYRows > 0xffffu ||
        c->blOriginXBytes + c->copyRowBytes > c->blWidthBytes ||
        c->blOriginYRows + c->copyRowCount > c->blHeightRows)
        return false;
    if (!c->pitchGpuVa || c->pitchGpuVa >= NV_PB_C7B5_SRC_VA_LIMIT ||
        !c->blGpuVa || c->blGpuVa >= NV_PB_C7B5_DST_VA_LIMIT ||
        (c->blGpuVa & (NV_AMPERE_GOB_BYTES - 1ull)) != 0ull)
        return false;
    return true;
}

// Emit 18-dword 0xC7B5 hardware Pitch -> Blocklinear 2D tiled upload pushbuffer!
static inline bool nvC7b5EmitPitchToBlocklinearCopy(
    const NVAmpereBlCopyConfig610 *cfg, NVU32 outDwords[18])
{
    if (!outDwords || !nvAmpereBlCopyConfigValid(cfg)) return false;
    NVU32 p = 0u;
    // OFFSET_IN_U/L, OFFSET_OUT_U/L, PITCH_IN, PITCH_OUT, LINE_LENGTH_IN, LINE_COUNT (9 dwords)
    outDwords[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C7B5_CE_SUBCHANNEL, NV_PB_C7B5_OFFSET_IN_UPPER, 8u);
    outDwords[p++] = static_cast<NVU32>((cfg->pitchGpuVa >> 32) & NV_PB_C7B5_OFFSET_UPPER_MASK);
    outDwords[p++] = static_cast<NVU32>(cfg->pitchGpuVa & 0xffffffffull);
    outDwords[p++] = static_cast<NVU32>((cfg->blGpuVa >> 32) & NV_PB_C7B5_OFFSET_UPPER_MASK);
    outDwords[p++] = static_cast<NVU32>(cfg->blGpuVa & 0xffffffffull);
    outDwords[p++] = cfg->pitchStrideBytes;
    outDwords[p++] = cfg->blWidthBytes;
    outDwords[p++] = cfg->copyRowBytes;
    outDwords[p++] = cfg->copyRowCount;
    // SET_DST_BLOCK_SIZE..ORIGIN (7 dwords)
    outDwords[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C7B5_CE_SUBCHANNEL, NV_C7B5_SET_DST_BLOCK_SIZE, 6u);
    outDwords[p++] = nvAmperePackCeBlockSize(cfg->blGobHeightLog2, cfg->blGobDepthLog2);
    outDwords[p++] = cfg->blWidthBytes;
    outDwords[p++] = cfg->blHeightRows;
    outDwords[p++] = cfg->blDepth;
    outDwords[p++] = cfg->blLayer;
    outDwords[p++] = (cfg->blOriginXBytes & 0xffffu) | ((cfg->blOriginYRows & 0xffffu) << 16);
    // LAUNCH_DMA (2 dwords): SRC=PITCH, DST=BLOCKLINEAR, MULTI_LINE=TRUE!
    outDwords[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C7B5_CE_SUBCHANNEL, NV_PB_C7B5_LAUNCH_DMA, 1u);
    outDwords[p++] = NV_PB_C7B5_LAUNCH_NON_PIPELINED |
                     NV_PB_C7B5_LAUNCH_FLUSH_ENABLE |
                     NV_PB_C7B5_LAUNCH_SRC_PITCH |
                     NV_C7B5_LAUNCH_DST_BLOCKLINEAR |
                     NV_C7B5_LAUNCH_MULTI_LINE_TRUE |
                     NV_PB_C7B5_LAUNCH_DISABLE_PLC;
    return p == 18u;
}

// Emit 18-dword 0xC7B5 hardware Blocklinear -> Pitch 2D detiling readback/PRIME pushbuffer!
static inline bool nvC7b5EmitBlocklinearToPitchCopy(
    const NVAmpereBlCopyConfig610 *cfg, NVU32 outDwords[18])
{
    if (!outDwords || !nvAmpereBlCopyConfigValid(cfg)) return false;
    NVU32 p = 0u;
    outDwords[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C7B5_CE_SUBCHANNEL, NV_PB_C7B5_OFFSET_IN_UPPER, 8u);
    outDwords[p++] = static_cast<NVU32>((cfg->blGpuVa >> 32) & NV_PB_C7B5_OFFSET_UPPER_MASK);
    outDwords[p++] = static_cast<NVU32>(cfg->blGpuVa & 0xffffffffull);
    outDwords[p++] = static_cast<NVU32>((cfg->pitchGpuVa >> 32) & NV_PB_C7B5_OFFSET_UPPER_MASK);
    outDwords[p++] = static_cast<NVU32>(cfg->pitchGpuVa & 0xffffffffull);
    outDwords[p++] = cfg->blWidthBytes;
    outDwords[p++] = cfg->pitchStrideBytes;
    outDwords[p++] = cfg->copyRowBytes;
    outDwords[p++] = cfg->copyRowCount;
    // SET_SRC_BLOCK_SIZE..ORIGIN (7 dwords)
    outDwords[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C7B5_CE_SUBCHANNEL, NV_C7B5_SET_SRC_BLOCK_SIZE, 6u);
    outDwords[p++] = nvAmperePackCeBlockSize(cfg->blGobHeightLog2, cfg->blGobDepthLog2);
    outDwords[p++] = cfg->blWidthBytes;
    outDwords[p++] = cfg->blHeightRows;
    outDwords[p++] = cfg->blDepth;
    outDwords[p++] = cfg->blLayer;
    outDwords[p++] = (cfg->blOriginXBytes & 0xffffu) | ((cfg->blOriginYRows & 0xffffu) << 16);
    // LAUNCH_DMA (2 dwords): SRC=BLOCKLINEAR, DST=PITCH, MULTI_LINE=TRUE!
    outDwords[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C7B5_CE_SUBCHANNEL, NV_PB_C7B5_LAUNCH_DMA, 1u);
    outDwords[p++] = NV_PB_C7B5_LAUNCH_NON_PIPELINED |
                     NV_PB_C7B5_LAUNCH_FLUSH_ENABLE |
                     NV_C7B5_LAUNCH_SRC_BLOCKLINEAR |
                     NV_PB_C7B5_LAUNCH_DST_PITCH |
                     NV_C7B5_LAUNCH_MULTI_LINE_TRUE |
                     NV_PB_C7B5_LAUNCH_DISABLE_PLC;
    return p == 18u;
}

// Emit 11-dword 0xC7B5 2D rectangular Pitch -> Pitch sub-region blit!
static inline bool nvC7b5EmitPitch2dRectCopy(
    NVGspWprU64 srcGpuVa, NVU32 srcStrideBytes,
    NVGspWprU64 dstGpuVa, NVU32 dstStrideBytes,
    NVU32 copyRowBytes, NVU32 copyRowCount,
    NVU32 outDwords[NV_C7B5_PITCH_2D_RECT_DWORDS])
{
    if (!outDwords || !copyRowBytes || !copyRowCount ||
        srcStrideBytes < copyRowBytes || dstStrideBytes < copyRowBytes ||
        !srcGpuVa || srcGpuVa >= NV_PB_C7B5_SRC_VA_LIMIT ||
        !dstGpuVa || dstGpuVa >= NV_PB_C7B5_DST_VA_LIMIT)
        return false;
    NVU32 p = 0u;
    outDwords[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C7B5_CE_SUBCHANNEL, NV_PB_C7B5_OFFSET_IN_UPPER, 8u);
    outDwords[p++] = static_cast<NVU32>((srcGpuVa >> 32) & NV_PB_C7B5_OFFSET_UPPER_MASK);
    outDwords[p++] = static_cast<NVU32>(srcGpuVa & 0xffffffffull);
    outDwords[p++] = static_cast<NVU32>((dstGpuVa >> 32) & NV_PB_C7B5_OFFSET_UPPER_MASK);
    outDwords[p++] = static_cast<NVU32>(dstGpuVa & 0xffffffffull);
    outDwords[p++] = srcStrideBytes;
    outDwords[p++] = dstStrideBytes;
    outDwords[p++] = copyRowBytes;
    outDwords[p++] = copyRowCount;
    outDwords[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_C7B5_CE_SUBCHANNEL, NV_PB_C7B5_LAUNCH_DMA, 1u);
    outDwords[p++] = NV_PB_C7B5_LAUNCH_NON_PIPELINED |
                     NV_PB_C7B5_LAUNCH_FLUSH_ENABLE |
                     NV_PB_C7B5_LAUNCH_SRC_PITCH |
                     NV_PB_C7B5_LAUNCH_DST_PITCH |
                     NV_C7B5_LAUNCH_MULTI_LINE_TRUE |
                     NV_PB_C7B5_LAUNCH_DISABLE_PLC;
    return p == NV_C7B5_PITCH_2D_RECT_DWORDS;
}

#endif // NV_AMPERE_BLOCKLINEAR610_HPP
