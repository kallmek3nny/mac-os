// SPDX-License-Identifier: MIT
// Decode and validate a 25G342 AppleIntelICLGraphicsMTLDriver 3D render pass
// (single- or multi-subsegment IOAccelSegmentListHeader, with optional 24-byte
// 0x40000001 prefix segment) with programmable Gen11 VS + PS shaders, hardware
// vertex/index buffers (0x10005 / 0x10007), variable-length VS storage/constant
// /texture bindings (0x1000d / 0x1000c / 0x10009), multi-heap 0x10003 switches,
// and Linear IOSurface / UserPtr CGImage / TileY render targets & sampled textures.
#pragma once
#include "IntelGtComputePlan.hpp"

namespace IntelGtConnection {

struct HwVertexElem {
    U32 format = 0u;
    U32 offset = 0u;
    U32 vbSlot = 0u;
    bool perInstance = false;
    U32 stepRate = 0u;
    bool isSynthetic = false;
    U32 compCtrl = 0u;
    U32 synthGrfs = 0u;
};

struct HwVertexBuf {
    U32 id, offset, bytes, stride;
};

struct RenderDrawPlan {
    enum : U32 { MaxShaderBytes = 8 * 1024, MaxHwElems = 8, MaxA64Bufs = 8, MaxPsBufs = 8 };
    U32 targetID, targetWidth, targetHeight, targetPitch, targetBpp, targetGenFormat;
    U32 targetOffset;
    bool targetIsTileY;
    bool targetIsHeapBacking;
    bool passStart;
    bool doClear;
    bool hasClearRgba;
    U32 clearBgra;
    U32 clearRgbaBits[4];
    bool hasDepth;
    U32 clearDepthBits;
    bool depthTestEnable, depthWriteEnable;
    U32 depthCompareOp;
    bool depthClamp;
    U32 depthBiasBits, depthSlopeBiasBits, depthBiasClampBits;
    U32 vsBytes, psBytes;
    unsigned char vs[MaxShaderBytes];
    unsigned char ps[MaxShaderBytes];
    U32 topology;
    U32 vertexStart, vertexCount;
    U32 instanceCount, startInstance;
    int baseVertex;
    U32 cullMode, frontWinding, fillMode;
    bool blendEnable;
    U32 srcColorFactor, dstColorFactor, srcAlphaFactor, dstAlphaFactor;
    U32 colorBlendOp, alphaBlendOp, colorWriteDisableMask;
    U32 blendConstRgbaBits[4];
    bool customViewport;
    bool vpRawMatrix;
    U32 vpOriginX, vpOriginY, vpWidth, vpHeight;
    U32 vpMinDepthBits, vpMaxDepthBits;
    U32 vpScaleZBits, vpTransZBits;
    U32 vpScaleXBits, vpScaleYBits, vpTransXBits, vpTransYBits;
    bool scissorEnable;
    U32 scissorMinX, scissorMinY, scissorMaxX, scissorMaxY;
    U32 sbeAttrs;
    U32 sbePointSpriteMask, sbeConstInterpMask;
    U32 psAttrStartGrf;
    bool psSimd16;
    bool psKillsPixel;
    bool psHasUav;
    U32 psComputedDepthMode;
    U32 vsConstGrfs, psConstGrfs;
    U32 vsConstBits[64];
    U32 psConstBits[128];
    U32 vsBufID, vsBufOffset, vsBufBytes, vsBufBti;
    U32 vsExtraBufID[3], vsExtraBufOffset[3], vsExtraBufBytes[3], vsExtraBufBti[3];
    U32 vsExtraBufCount;
    // Optional client A64 buffers referenced via 64-bit GPU VA inside vsConstBits / psConstBits:
    U32 vsA64BufID[MaxA64Bufs], vsA64BufOff[MaxA64Bufs], vsA64BufBytes[MaxA64Bufs], vsA64ConstQ[MaxA64Bufs];
    U32 vsA64Count;
    U32 psA64BufID[MaxA64Bufs], psA64BufOff[MaxA64Bufs], psA64BufBytes[MaxA64Bufs], psA64ConstQ[MaxA64Bufs];
    U32 psA64Count;
    // PS scalar/storage buffers bound in psBtOff (e.g. QuartzCore blur BTI 0x10/0x11, RenderBox BTI 2/8/9/0x11):
    U32 psBufID[MaxPsBufs], psBufOffset[MaxPsBufs], psBufBytes[MaxPsBufs], psBufBti[MaxPsBufs];
    bool isHwVertexFetch;
    U32 hwVbID, hwVbOffset, hwVbBytes, hwVbStride;
    U32 hwVbCount;
    HwVertexBuf hwVbs[MaxHwElems];
    U32 hwElemCount, hwElemMask;
    HwVertexElem hwElems[MaxHwElems];
    bool sgvsVertEn, sgvsInstEn, sgvsBaseVertEn, sgvsBaseInstEn;
    U32 sgvsVertElem, sgvsVertComp;
    U32 sgvsInstElem, sgvsInstComp;
    U32 sgvsBaseVertElem, sgvsBaseVertComp;
    U32 sgvsBaseInstElem, sgvsBaseInstComp;
    bool isIndexed;
    U32 ibID, ibOffset, ibBytes, ibFormat;
    struct ExtraTex {
        U32 id, offset, width, height, pitch, bpp, genFormat, bti;
        bool isTileY;
        U32 samplerFilter, samplerAddrMode, samplerFlags;
        bool isHeapBacking = false;
    };
    U32 psTexID, psTexOffset, psTexWidth, psTexHeight, psTexPitch, psTexBpp, psTexGenFormat, psTexBti;
    bool psTexIsTileY;
    bool psTexIsHeapBacking;
    U32 missingTexDiag;
    U32 samplerFilter, samplerAddrMode, samplerFlags;
    U32 psExtraTexCount;
    ExtraTex psExtraTex[3];
};

struct RenderPlan {
    enum : U32 { MaxDraws = 512 };
    struct StatePatch { U32 batchDw, instID, dynID, surfID; };
    struct RtPatch    { U32 batchDw, rtSlot, surfOff, resOff; };
    struct SurfBind   { U32 batchDw, slot, surfOff, resOff; };
    struct BufPatch   { U32 batchDw, slot, off, len, entryIdx; };
    U32 targetID;
    U32 targetOffset;
    U32 width, height, pitch, bpp, genFormat;
    bool targetIsTileY;
    bool targetIsHeapBacking;
    bool doClear;
    bool clearOnly;
    bool isNoOp;
    U32 clearBgra;
    U32 clearRgbaBits[4];
    bool hasPreBlit;
    BlitPlan preBlit;
    bool hasPostBlit;
    BlitPlan postBlit;
    U32 drawCount;
    RenderDrawPlan draws[MaxDraws];
    // Heap-resident parser & execution scratch (keeps kernel stack frames well below 2 KiB):
    struct StagedA64  { U32 bid, boff, blen, arenaOff; };
    struct StagedTex  { U32 tid, toff, tw, th, tpitch, tbpp, tfmt; bool tTileY; U32 outOff, outW, outH, outPitch; };
    struct StagedCode { U64 hLo, hHi; U32 stage, localOff, arenaOff, len, rFlags; };
    struct EstTexKey  { U32 tid, toff, tw, th, tfmt; };
    StatePatch statePatches[128];
    RtPatch    rtPatches[256];
    SurfBind   vsBufBinds[512];
    SurfBind   psConstBinds[512];
    SurfBind   psTexBinds[512];
    BufPatch   hwVbPatches[128];
    BufPatch   ibPatches[128];
    BufPatch   clearVbs[128];
    U32        parseVsConst[64];
    U32        parsePsConst[128];
    U32        parseVbStrides[32];
    U32        parseVbPatchSlot[32];
    U32        parseVbPatchOff[32];
    bool       parseVbHasPatch[32];
    U32        parseVeVbIdxs[RenderDrawPlan::MaxHwElems];
    HwVertexElem parseVe[RenderDrawPlan::MaxHwElems];
    bool       parseVfInstEn[RenderDrawPlan::MaxHwElems];
    U32        parseVfStepRate[RenderDrawPlan::MaxHwElems];
    U32        parseUniqueVbis[RenderDrawPlan::MaxHwElems];
    HwVertexBuf parseTmpVbs[RenderDrawPlan::MaxHwElems];
    HwVertexElem parseTmpElems[RenderDrawPlan::MaxHwElems];
    U32        execVsBufOffs[MaxDraws];
    U32        execVsExtraBufOffs[MaxDraws][3];
    U32        execVsA64Offs[MaxDraws][RenderDrawPlan::MaxA64Bufs];
    U32        execPsA64Offs[MaxDraws][RenderDrawPlan::MaxA64Bufs];
    U32        execPsBufOffs[MaxDraws][RenderDrawPlan::MaxPsBufs];
    U32        execVsCodeIdx[MaxDraws];
    U32        execPsCodeIdx[MaxDraws];
    U32        execVsCodeOffs[MaxDraws], execVsCodeLens[MaxDraws];
    U32        execPsCodeOffs[MaxDraws], execPsCodeLens[MaxDraws];
    U32        execPsReplyFlags[MaxDraws];
    StagedA64  execStagedA64[128];
    StagedTex  execStagedTex[64];
    StagedCode execStagedCode[256];
    EstTexKey  execEstTex[64];
    struct CopiedSpan { U32 arenaOff, len; };
    CopiedSpan execCopiedData[128];
    U32        execVsConstRebased[64];
    U32        execPsConstRebased[128];
    unsigned char execVtxLocal[256];
    U32        rejectReason;
    U32        rejectDetail;
    bool valid;
};

inline U32 fp16ToF32Bits(unsigned short h) {
    const U32 sign = (U32(h) >> 15) & 1u;
    const U32 exp  = (U32(h) >> 10) & 0x1Fu;
    U32 mant = U32(h) & 0x3FFu;
    if (exp == 0u) {
        if (mant == 0u) return sign << 31;
        U32 e = 113u;
        while ((mant & 0x400u) == 0u) { mant <<= 1; --e; }
        return (sign << 31) | (e << 23) | ((mant & 0x3FFu) << 13);
    }
    if (exp == 31u) return (sign << 31) | (0xFFu << 23) | (mant << 13);
    return (sign << 31) | ((exp + 112u) << 23) | (mant << 13);
}

inline bool isRenderSurfaceFormatSupported(U32 genFormat, U32 bpp) {
    return stage4SurfaceFormatSupported(genFormat, bpp);
}

inline U32 hwElemGrfCount(U32 fmt) {
    if (fmt == 0x040u || fmt == 0x041u || fmt == 0x042u) return 3u;
    if (fmt == 0x085u || fmt == GenFmtRG32Sint ||
        fmt == GenFmtRG16Unorm || fmt == GenFmtRG16Snorm ||
        fmt == GenFmtRG16Sint || fmt == GenFmtRG16Uint ||
        fmt == GenFmtRG16Float || fmt == GenFmtRG8Unorm ||
        fmt == GenFmtRG8Sint || fmt == GenFmtRG8Uint || fmt == GenFmtRG8Snorm)
        return 2u;
    if (fmt == GenFmtR32Float || fmt == GenFmtR32Sint || fmt == GenFmtR32Uint ||
        fmt == GenFmtR16Float || fmt == GenFmtR16Unorm || fmt == GenFmtR16Snorm ||
        fmt == GenFmtR16Uint || fmt == GenFmtR16Sint ||
        fmt == GenFmtR8Unorm || fmt == GenFmtR8Snorm ||
        fmt == GenFmtR8Sint || fmt == GenFmtR8Uint)
        return 1u;
    return 4u;
}

inline U32 f32BitsOf(float v) {
    U32 bits = 0u;
    __builtin_memcpy(&bits, &v, 4u);
    return bits;
}

inline float snorm8ToFloat(signed char v) {
    const float f = float(v) * (1.0f / 127.0f);
    return (f < -1.0f) ? -1.0f : f;
}

inline float snorm16ToFloat(short v) {
    const float f = float(v) * (1.0f / 32767.0f);
    return (f < -1.0f) ? -1.0f : f;
}

inline bool unpackHwElement(const unsigned char *vtx, U32 stride, const HwVertexElem &el, U32 outBits[4]) {
    outBits[0] = 0u; outBits[1] = 0u; outBits[2] = 0u; outBits[3] = 0x3f800000u;
    if (el.format == 0x000u || el.format == GenFmtRGBA32Sint || el.format == GenFmtRGBA32Uint) {
        if (el.offset + 16u > stride) return false;
        __builtin_memcpy(outBits, vtx + el.offset, 16u);
        return true;
    }
    if (el.format == 0x040u || el.format == 0x041u || el.format == 0x042u) {
        if (el.offset + 12u > stride) return false;
        if (el.format != 0x040u) outBits[3] = 1u;
        __builtin_memcpy(outBits, vtx + el.offset, 12u);
        return true;
    }
    if (el.format == 0x085u || el.format == GenFmtRG32Sint) {
        if (el.offset + 8u > stride) return false;
        if (el.format != 0x085u) outBits[3] = 1u;
        __builtin_memcpy(outBits, vtx + el.offset, 8u);
        return true;
    }
    if (el.format == GenFmtRGBA16Unorm) {
        if (el.offset + 8u > stride) return false;
        for (U32 k = 0; k < 4u; ++k) {
            unsigned short u16 = 0;
            __builtin_memcpy(&u16, vtx + el.offset + k * 2u, 2u);
            outBits[k] = f32BitsOf(float(u16) * (1.0f / 65535.0f));
        }
        return true;
    }
    if (el.format == GenFmtRGBA16Snorm) {
        if (el.offset + 8u > stride) return false;
        for (U32 k = 0; k < 4u; ++k) {
            short s16 = 0;
            __builtin_memcpy(&s16, vtx + el.offset + k * 2u, 2u);
            outBits[k] = f32BitsOf(snorm16ToFloat(s16));
        }
        return true;
    }
    if (el.format == GenFmtRGBA16Sint || el.format == GenFmtRGBA16Uint) {
        if (el.offset + 8u > stride) return false;
        for (U32 k = 0; k < 4u; ++k) {
            if (el.format == GenFmtRGBA16Sint) {
                short s16 = 0; __builtin_memcpy(&s16, vtx + el.offset + k * 2u, 2u);
                outBits[k] = static_cast<U32>(static_cast<int>(s16));
            } else {
                unsigned short u16 = 0; __builtin_memcpy(&u16, vtx + el.offset + k * 2u, 2u);
                outBits[k] = static_cast<U32>(u16);
            }
        }
        return true;
    }
    if (el.format == 0x084u || el.format == 0x087u) {
        // R16G16B16A16_FLOAT (4 halfs -> 4 binary32 floats)
        if (el.offset + 8u > stride) return false;
        for (U32 k = 0; k < 4u; ++k) {
            unsigned short h = 0;
            __builtin_memcpy(&h, vtx + el.offset + k * 2u, 2u);
            outBits[k] = fp16ToF32Bits(h);
        }
        return true;
    }
    if (el.format == GenFmtRGB10A2Unorm || el.format == GenFmtBGR10A2Unorm) {
        if (el.offset + 4u > stride) return false;
        const U32 w = readWord(vtx + el.offset);
        const U32 c0 = w & 0x3FFu, c1 = (w >> 10) & 0x3FFu, c2 = (w >> 20) & 0x3FFu, c3 = (w >> 30) & 3u;
        const bool bgr = (el.format == GenFmtBGR10A2Unorm);
        outBits[0] = f32BitsOf(float(bgr ? c2 : c0) * (1.0f / 1023.0f));
        outBits[1] = f32BitsOf(float(c1) * (1.0f / 1023.0f));
        outBits[2] = f32BitsOf(float(bgr ? c0 : c2) * (1.0f / 1023.0f));
        outBits[3] = f32BitsOf(float(c3) * (1.0f / 3.0f));
        return true;
    }
    if (el.format == GenFmtR10G10B10A2Snorm) {
        if (el.offset + 4u > stride) return false;
        const U32 w = readWord(vtx + el.offset);
        auto sn10 = [](U32 u) -> float {
            const int s = (u & 0x200u) ? (static_cast<int>(u) - 1024) : static_cast<int>(u);
            return (s <= -511) ? -1.0f : (float(s) * (1.0f / 511.0f));
        };
        const U32 a2 = (w >> 30) & 3u;
        const float af = (a2 == 1u) ? 1.0f : ((a2 == 2u || a2 == 3u) ? -1.0f : 0.0f);
        outBits[0] = f32BitsOf(sn10(w & 0x3FFu));
        outBits[1] = f32BitsOf(sn10((w >> 10) & 0x3FFu));
        outBits[2] = f32BitsOf(sn10((w >> 20) & 0x3FFu));
        outBits[3] = f32BitsOf(af);
        return true;
    }
    if (el.format == GenFmtRG11B10Float) {
        if (el.offset + 4u > stride) return false;
        const U32 w = readWord(vtx + el.offset);
        const U32 r11 = w & 0x7FFu, g11 = (w >> 11) & 0x7FFu, b10 = (w >> 22) & 0x3FFu;
        outBits[0] = fp16ToF32Bits(static_cast<unsigned short>(((r11 >> 6) << 10) | ((r11 & 0x3Fu) << 4)));
        outBits[1] = fp16ToF32Bits(static_cast<unsigned short>(((g11 >> 6) << 10) | ((g11 & 0x3Fu) << 4)));
        outBits[2] = fp16ToF32Bits(static_cast<unsigned short>(((b10 >> 5) << 10) | ((b10 & 0x1Fu) << 5)));
        return true;
    }
    if (el.format == 0x0c7u || el.format == 0x0c0u) {
        if (el.offset + 4u > stride) return false;
        const unsigned char *c = vtx + el.offset;
        const unsigned char ord[4] = {
            el.format == 0x0c0u ? c[2] : c[0],
            c[1],
            el.format == 0x0c0u ? c[0] : c[2],
            c[3],
        };
        for (U32 k = 0; k < 4u; ++k)
            outBits[k] = f32BitsOf(float(ord[k]) * (1.0f / 255.0f));
        return true;
    }
    if (el.format == GenFmtRGBA8Snorm) {
        if (el.offset + 4u > stride) return false;
        for (U32 k = 0; k < 4u; ++k)
            outBits[k] = f32BitsOf(snorm8ToFloat(static_cast<signed char>(vtx[el.offset + k])));
        return true;
    }
    if (el.format == GenFmtRGBA8Sint || el.format == GenFmtRGBA8Uint) {
        if (el.offset + 4u > stride) return false;
        for (U32 k = 0; k < 4u; ++k) {
            outBits[k] = (el.format == GenFmtRGBA8Sint)
                ? static_cast<U32>(static_cast<int>(static_cast<signed char>(vtx[el.offset + k])))
                : static_cast<U32>(vtx[el.offset + k]);
        }
        return true;
    }
    if (el.format == GenFmtRG16Unorm) {
        if (el.offset + 4u > stride) return false;
        for (U32 k = 0; k < 2u; ++k) {
            unsigned short u16 = 0;
            __builtin_memcpy(&u16, vtx + el.offset + k * 2u, 2u);
            outBits[k] = f32BitsOf(float(u16) * (1.0f / 65535.0f));
        }
        return true;
    }
    if (el.format == GenFmtRG16Snorm) {
        if (el.offset + 4u > stride) return false;
        for (U32 k = 0; k < 2u; ++k) {
            short s16 = 0;
            __builtin_memcpy(&s16, vtx + el.offset + k * 2u, 2u);
            outBits[k] = f32BitsOf(snorm16ToFloat(s16));
        }
        return true;
    }
    if (el.format == GenFmtRG16Sint || el.format == GenFmtRG16Uint) {
        if (el.offset + 4u > stride) return false;
        outBits[3] = 1u;
        for (U32 k = 0; k < 2u; ++k) {
            if (el.format == GenFmtRG16Sint) {
                short s16 = 0; __builtin_memcpy(&s16, vtx + el.offset + k * 2u, 2u);
                outBits[k] = static_cast<U32>(static_cast<int>(s16));
            } else {
                unsigned short u16 = 0; __builtin_memcpy(&u16, vtx + el.offset + k * 2u, 2u);
                outBits[k] = static_cast<U32>(u16);
            }
        }
        return true;
    }
    if (el.format == GenFmtRG16Float) {
        if (el.offset + 4u > stride) return false;
        for (U32 k = 0; k < 2u; ++k) {
            unsigned short h = 0;
            __builtin_memcpy(&h, vtx + el.offset + k * 2u, 2u);
            outBits[k] = fp16ToF32Bits(h);
        }
        return true;
    }
    if (el.format == GenFmtR32Float || el.format == GenFmtR32Sint || el.format == GenFmtR32Uint) {
        if (el.offset + 4u > stride) return false;
        if (el.format != GenFmtR32Float) outBits[3] = 1u;
        __builtin_memcpy(&outBits[0], vtx + el.offset, 4u);
        return true;
    }
    if (el.format == GenFmtR16Float) {
        if (el.offset + 2u > stride) return false;
        unsigned short h = 0;
        __builtin_memcpy(&h, vtx + el.offset, 2u);
        outBits[0] = fp16ToF32Bits(h);
        return true;
    }
    if (el.format == GenFmtR16Unorm) {
        if (el.offset + 2u > stride) return false;
        unsigned short u16 = 0; __builtin_memcpy(&u16, vtx + el.offset, 2u);
        outBits[0] = f32BitsOf(float(u16) * (1.0f / 65535.0f));
        return true;
    }
    if (el.format == GenFmtR16Snorm) {
        if (el.offset + 2u > stride) return false;
        short s16 = 0; __builtin_memcpy(&s16, vtx + el.offset, 2u);
        outBits[0] = f32BitsOf(snorm16ToFloat(s16));
        return true;
    }
    if (el.format == GenFmtR16Sint || el.format == GenFmtR16Uint) {
        if (el.offset + 2u > stride) return false;
        outBits[3] = 1u;
        if (el.format == GenFmtR16Sint) {
            short s16 = 0; __builtin_memcpy(&s16, vtx + el.offset, 2u);
            outBits[0] = static_cast<U32>(static_cast<int>(s16));
        } else {
            unsigned short u16 = 0; __builtin_memcpy(&u16, vtx + el.offset, 2u);
            outBits[0] = static_cast<U32>(u16);
        }
        return true;
    }
    if (el.format == 0x106u) {
        // R8G8_UNORM
        if (el.offset + 2u > stride) return false;
        for (U32 k = 0; k < 2u; ++k)
            outBits[k] = f32BitsOf(float(vtx[el.offset + k]) * (1.0f / 255.0f));
        return true;
    }
    if (el.format == GenFmtRG8Snorm) {
        if (el.offset + 2u > stride) return false;
        for (U32 k = 0; k < 2u; ++k)
            outBits[k] = f32BitsOf(snorm8ToFloat(static_cast<signed char>(vtx[el.offset + k])));
        return true;
    }
    if (el.format == GenFmtRG8Sint || el.format == GenFmtRG8Uint) {
        if (el.offset + 2u > stride) return false;
        outBits[3] = 1u;
        for (U32 k = 0; k < 2u; ++k) {
            outBits[k] = (el.format == GenFmtRG8Sint)
                ? static_cast<U32>(static_cast<int>(static_cast<signed char>(vtx[el.offset + k])))
                : static_cast<U32>(vtx[el.offset + k]);
        }
        return true;
    }
    if (el.format == 0x140u) {
        // R8_UNORM
        if (el.offset + 1u > stride) return false;
        outBits[0] = f32BitsOf(float(vtx[el.offset]) * (1.0f / 255.0f));
        return true;
    }
    if (el.format == GenFmtR8Snorm) {
        if (el.offset + 1u > stride) return false;
        outBits[0] = f32BitsOf(snorm8ToFloat(static_cast<signed char>(vtx[el.offset])));
        return true;
    }
    if (el.format == GenFmtR8Sint || el.format == GenFmtR8Uint) {
        if (el.offset + 1u > stride) return false;
        outBits[3] = 1u;
        outBits[0] = (el.format == GenFmtR8Sint)
            ? static_cast<U32>(static_cast<int>(static_cast<signed char>(vtx[el.offset])))
            : static_cast<U32>(vtx[el.offset]);
        return true;
    }
    return false;
}

inline bool extractGen11Shader(const unsigned char *inst, U32 instBytes, U32 ksp,
                               unsigned char *dst, U32 maxBytes, U32 &outBytes) {
    outBytes = 0;
    if (!inst || ksp >= instBytes || (ksp & 15u)) return false;
    U32 klen = 0;
    bool foundEot = false;
    while (ksp + klen + 8 <= instBytes && klen < maxBytes) {
        const U32 dw0 = readWord(inst + ksp + klen);
        if ((dw0 >> 29) & 1u) {
            klen += 8;
            continue;
        }
        if (ksp + klen + 16 > instBytes) break;
        if (isGen11Eot(inst + ksp + klen)) {
            klen += 16;
            foundEot = true;
            break;
        }
        klen += 16;
    }
    if (!foundEot || klen < 16u || klen > maxBytes) return false;
    __builtin_memcpy(dst, inst + ksp, klen);
    outBytes = klen;
    return true;
}

template<class Mapping>
bool planRender(const Submission &s, const Storage<Mapping> &pool, RenderPlan &out) {
    out.valid = false;
    out.targetID = 0;
    out.targetOffset = 0;
    out.bpp = 0;
    out.targetIsTileY = false;
    out.targetIsHeapBacking = false;
    out.doClear = false;
    out.clearOnly = false;
    out.isNoOp = false;
    out.clearBgra = 0;
    __builtin_memset(out.clearRgbaBits, 0, sizeof(out.clearRgbaBits));
    out.hasPreBlit = false;
    out.preBlit = {};
    out.hasPostBlit = false;
    out.postBlit = {};
    out.drawCount = 0;
    out.rejectReason = 0u;
    out.rejectDetail = 0u;
    auto fail = [&](U32 reason, U32 detail = 0u) -> bool {
        out.rejectReason = reason;
        out.rejectDetail = detail;
        return false;
    };
    if (s.count != 1 || !s.scheduled || !s.completed || s.scheduled == s.completed || s.commands == s.segments)
        return fail(1u, 0x1000u | (s.count & 0xFFu) | (!s.scheduled ? 0x100u : 0u) |
                        (!s.completed ? 0x200u : 0u) | ((s.scheduled == s.completed) ? 0x400u : 0u));
    const auto *listReg = pool.list(s.segments);
    const auto *cmdReg  = pool.list(s.commands);
    if (!listReg || !cmdReg || listReg->bytes < 40 || cmdReg->bytes < 176)
        return fail(1u, 0x2000u | (!listReg ? 1u : 0u) | (!cmdReg ? 2u : 0u));

    U32 segOff = 0u;
    if (listReg->bytes >= 64u && readWord(listReg->cpu + 12) == 0x40000001u) segOff = 24u;
    const unsigned char *outer = listReg->cpu + segOff;
    const U32 segBytes = U32(listReg->bytes - segOff);
    if (segBytes < 40u) return fail(1u, 0x2100u);

    const U32 seq = readWord(outer);
    const U32 nSub = readWord(outer + 8);
    const U32 outerFlags = readWord(outer + 12);
    const U32 totalSegBytes = outerFlags & 0x0FFFFFFFu;
    const U32 outerHi = outerFlags >> 28;
    if (seq < 2 || readWord(outer + 4) || !nSub || nSub > 256u ||
        (outerHi != 8u && outerHi != 0u) || totalSegBytes < 40u || totalSegBytes > segBytes)
        return fail(1u, 0x3000u | ((seq < 2u) ? 0x100u : 0u) | (readWord(outer + 4) ? 0x200u : 0u) |
                        ((outerHi != 8u && outerHi != 0u) ? 0x400u : 0u) |
                        ((totalSegBytes < 40u || totalSegBytes > segBytes) ? 0x800u : 0u) | (nSub & 0xFFu));

    // Persistent state carried across consecutive sub-segments (e.g. QuartzCore/WindowServer multi-pass).
    U32 curInstID = 0u, curDynID = 0u, curSurfID = 0u;
    U32 batchCursorDw = 0u, prevBatchID = 0u;
    U32 prevDrawRtID = 0u, prevDrawRtOff = 0u;
    U32 prevSubRtID = 0u, prevSubRtOff = 0u;
    bool prevSubRtHeap = false;
    ResourceMeta prevSubRtMeta = {};
    U32 vsKsp = 0, psKsp = 0, topo = 0, vsBtOff = 0, psBtOff = 0;
    U32 sfClipVpOff = ~0u, ccVpOff = ~0u, scissorOff = ~0u, blendStateOff = ~0u, ccStateOff = ~0u, psSamplerOff = ~0u;
    bool vsEn = false, psSimd8 = false, psSimd16 = false, psKillsPixel = false, psHasUav = false, psFastClearEn = false;
    U32 psComputedDepthMode = 0u;
    U32 sbeAttrs = 1u, sbePointSpriteMask = 0u, sbeConstInterpMask = 0u, psAttrStartGrf = 4u;
    U32 cullMode = 1u, frontWinding = 0u, fillMode = 0u;
    bool curScissorEn = false, curDepthClamp = false;
    U32 curDepthBiasBits = 0u, curDepthSlopeBits = 0u, curDepthBiasClampBits = 0u;
    bool blendEn = false;
    U32 srcCol = 0u, dstCol = 0u, srcAlp = 0u, dstAlp = 0u;
    bool curDepthTest = false, curDepthWrite = false;
    U32 curDepthCmp = 0u, curClearDepthBits = 0x3f800000u;
    U32 curVsConstGrfs = 0u, curPsConstGrfs = 0u;
    auto *curVsConst = out.parseVsConst;
    auto *curPsConst = out.parsePsConst;
    __builtin_memset(curVsConst, 0, sizeof(out.parseVsConst));
    __builtin_memset(curPsConst, 0, sizeof(out.parsePsConst));
    U32 curVbStride = 0u, curIbFormat = 0u;
    U64 curVbVa0 = 0ull;
    auto *curVbStrides = out.parseVbStrides;
    auto *curVbPatchSlot = out.parseVbPatchSlot; // stores resolved resource IDs so VBs persist across sub-segments!
    auto *curVbPatchOff = out.parseVbPatchOff;
    auto *curVbHasPatch = out.parseVbHasPatch;
    __builtin_memset(curVbStrides, 0, sizeof(out.parseVbStrides));
    __builtin_memset(curVbPatchSlot, 0, sizeof(out.parseVbPatchSlot));
    __builtin_memset(curVbPatchOff, 0, sizeof(out.parseVbPatchOff));
    __builtin_memset(curVbHasPatch, 0, sizeof(out.parseVbHasPatch));
    U32 curVeCount = 0u, curVeVbIdx = 0u;
    auto *curVeVbIdxs   = out.parseVeVbIdxs;
    auto *curVe         = out.parseVe;
    auto *curVfInstEn   = out.parseVfInstEn;
    auto *curVfStepRate = out.parseVfStepRate;
    __builtin_memset(curVeVbIdxs, 0, sizeof(out.parseVeVbIdxs));
    __builtin_memset(curVe, 0, sizeof(out.parseVe));
    __builtin_memset(curVfInstEn, 0, sizeof(out.parseVfInstEn));
    __builtin_memset(curVfStepRate, 0, sizeof(out.parseVfStepRate));
    bool curSgvsVertEn = false, curSgvsInstEn = false, curSgvsBaseVertEn = false, curSgvsBaseInstEn = false;
    U32  curSgvsVertElem = 0u, curSgvsVertComp = 0u;
    U32  curSgvsInstElem = 0u, curSgvsInstComp = 0u;
    U32  curSgvsBaseVertElem = 0u, curSgvsBaseVertComp = 0u;
    U32  curSgvsBaseInstElem = 0u, curSgvsBaseInstComp = 0u;
    U32  curVfCompPacking0 = 0xFFFFFFFFu;
    bool pendingClear = false;
    bool sawRenderSub = false, sawNonEmptyPostBlit = false;
    U32 pendingClearRtID = 0u, pendingClearRtOff = 0u, pendingClearBgra = 0u, pendingClearDepthBits = 0x3f800000u;
    bool pendingClearRtHeap = false;
    ResourceMeta pendingClearMeta = {};
    U32 pendingClearRgbaBits[4] = {};
    U32 curSubOff = 16u;

    for (U32 sub = 0u; sub < nSub; ++sub) {
        if (curSubOff + 24u > totalSegBytes) return fail(20u, sub);
        const unsigned char *subHdr = outer + curSubOff;
        const U32 subSeq     = readWord(subHdr + 0);
        const U32 cmdStart   = readWord(subHdr + 8);
        const U32 cmdEnd     = readWord(subHdr + 12);
        const U32 totalRes   = readWord(subHdr + 16);
        const U32 groupCount = readWord(subHdr + 20);
        const U32 end = cmdEnd - cmdStart;
        const U32 subBytes = 24u + groupCount * 88u;
        const bool isEmptyTail = (nSub > 1u && sub > 0u && end == 68u && groupCount >= 1u && groupCount <= MaxResources);
        if (subSeq <= seq) return fail(2u, 0x10000u | (subSeq & 0xFFFFu));
        if (readWord(subHdr + 4)) return fail(2u, 0x20000u | (readWord(subHdr + 4) & 0xFFFFu));
        if (cmdStart > cmdEnd || cmdEnd > cmdReg->bytes || (cmdStart % 4) || (cmdEnd % 4))
            return fail(2u, 0x30000u | (cmdEnd & 0xFFFFu));
        if (!groupCount || groupCount > MaxResources || totalRes < 2u)
            return fail(2u, 0x40000u | (totalRes & 0xFFFFu));
        if (totalRes < groupCount || totalRes > groupCount * 6u)
            return fail(2u, 0x50000u | ((totalRes & 0xFFu) << 8) | (groupCount & 0xFFu));
        if (curSubOff + subBytes > totalSegBytes) return fail(2u, 0x60000u | (groupCount & 0xFFFFu));

        if (end < 68u) return fail(2u, end);
        const unsigned char *cmd = cmdReg->cpu + cmdStart;
        const unsigned char *entries = subHdr + 24u;
        auto validRef = [&](U32 ref) -> bool { return validResRef(entries, groupCount, ref); };
        auto slotID   = [&](U32 ref) -> U32  { return resRefID(entries, ref); };
        auto slotAcc  = [&](U32 ref) -> U32  { return resRefFlags(entries, ref); };
        auto slotSz   = [&](U32 ref) -> U32  { return resRefSize(entries, ref); };

        if (readWord(cmd) != 0x10000u || readWord(cmd + 4) != 28u) return fail(2u, readWord(cmd));
        // Detect mixed Blit sub-segments inside a multi-subsegment Render command buffer:
        //   - Pre-render blits (before first render sub-segment) -> out.preBlit (e.g. VB/texture upload)
        //   - Post-render blits (after render sub-segments) -> out.postBlit (e.g. RT readback / copy)
        //   - Strict no-reordering guard: refuses Render after a non-empty postBlit!
        if (nSub > 1u) {
            const bool isEmptySync68 = (end == 68u && readWord(cmd + 28) == 0x10001u &&
                                        readWord(cmd + 32) == 40u && readWord(cmd + 36) == 0u);
            const bool isInlineFill68 = (!sawRenderSub && end == 68u && readWord(cmd + 28) == 0x10001u &&
                                         readWord(cmd + 32) == 40u && readWord(cmd + 36) >= 4u);
            const bool isFastBlit152 = (end == 152u && readWord(cmd + 28) == 0x30001u &&
                                        readWord(cmd + 84) == 0x10005u && readWord(cmd + 112) == 0x10001u);
            const bool isSyncHint116 = (end == 116u && (readWord(cmd + 28) == 0x1001eu || readWord(cmd + 28) == 0x1001fu) &&
                                        readWord(cmd + 32) == 48u && readWord(cmd + 76) == 0x10001u &&
                                        readWord(cmd + 80) == 40u);
            if (isEmptySync68 && sawRenderSub) {
                const U32 bRef = readWord(cmd + 12u);
                const U32 bBase = readWord(cmd + 16u);
                const U32 bID = validRef(bRef) ? slotID(bRef) : 0u;
                if (bBase) { batchCursorDw = bBase / 4u; prevBatchID = bID; }
                else if (bID != prevBatchID) { batchCursorDw = 0u; prevBatchID = bID; }
                batchCursorDw += readWord(cmd + 40u);
                curSubOff += subBytes;
                continue;
            }
            bool isBlitSub = isEmptySync68 || isInlineFill68 || isFastBlit152 ||
                             (end == 184u && readWord(cmd + 28) == 0x10003u && readWord(cmd + 60) == 0x30001u);
            if (!isBlitSub) {
                bool hasBlitTok = false, hasRtTok = false;
                for (U32 tp = 28u; tp + 8u <= end; ) {
                    const U32 tk = readWord(cmd + tp), tsz = readWord(cmd + tp + 4u);
                    if (tsz < 12u || tp + tsz > end || (tsz % 4)) break;
                    if (tk == 0x30002u || tk == 0x30003u || tk == 0x30001u) hasBlitTok = true;
                    if (tk == 0x10004u) hasRtTok = true;
                    tp += tsz;
                }
                isBlitSub = (hasBlitTok && !hasRtTok);
            }
            if (isSyncHint116) {
                const U32 bRef = readWord(cmd + 12u);
                const U32 bBase = readWord(cmd + 16u);
                const U32 bID = validRef(bRef) ? slotID(bRef) : 0u;
                if (bBase) { batchCursorDw = bBase / 4u; prevBatchID = bID; }
                else if (bID != prevBatchID) { batchCursorDw = 0u; prevBatchID = bID; }
                batchCursorDw += readWord(cmd + 88u);
                curSubOff += subBytes;
                continue;
            }
            if (isBlitSub) {
                BlitPlan &dstBlit = sawRenderSub ? out.postBlit : out.preBlit;
                bool &hasBlitFlag = sawRenderSub ? out.hasPostBlit : out.hasPreBlit;
                U32 bStep = 0u;
                if (!planBlitsSubSegment(entries, groupCount, totalRes, cmd, end,
                                         [&](U32 id) { return pool.metaOf(id); },
                                         [&](U32 id, U32 &len) { return pool.driverBytesOf(id, len); },
                                         [&](U32 id) { return pool.vaOf(id); },
                                         dstBlit, &bStep, hasBlitFlag, curInstID, curDynID, curSurfID))
                    return fail(28u, (sawRenderSub ? 0x20000u : 0x10000u) | ((bStep & 0xFFu) << 8) | (sub & 0xFFu));
                if (!dstBlit.isNoOp && dstBlit.count > 0u) {
                    hasBlitFlag = true;
                    if (sawRenderSub) sawNonEmptyPostBlit = true;
                }
                curSubOff += subBytes;
                continue;
            }
        }
        if (sawNonEmptyPostBlit) return fail(28u, 0x31000u | (sub & 0xFFFu));
        if (!sawRenderSub && totalRes < 5u) return fail(2u, 0x40000u | (totalRes & 0xFFFFu));
        sawRenderSub = true;
        const U32 batchRef = readWord(cmd + 12u);
        const U32 batchBaseBytes = readWord(cmd + 16u);
        if (readWord(cmd + 8u) || (batchRef && !validRef(batchRef)) ||
            (batchBaseBytes & 3u) || (readWord(cmd + 24u) & ~1u))
            return fail(2u, 0x10000u);

        auto *statePatches = out.statePatches; U32 statePatchCount = 0;
        auto *rtPatches    = out.rtPatches;    U32 rtPatchCount    = 0;
        auto *vsBufBinds   = out.vsBufBinds;   U32 vsBufBindCount   = 0;
        auto *psConstBinds = out.psConstBinds; U32 psConstBindCount = 0;
        auto *psTexBinds   = out.psTexBinds;   U32 psTexBindCount   = 0;
        auto *hwVbPatches  = out.hwVbPatches;  U32 hwVbPatchCount  = 0;
        auto *ibPatches    = out.ibPatches;    U32 ibPatchCount    = 0;
        auto *clearVbs     = out.clearVbs;     U32 clearVbCount    = 0;

        U32 batchLenDw = 0u;
        bool sawEnd = false, subHasDepth = false;
        U32 pos = 28u;
        while (pos + 8u <= end) {
            const U32 tok = readWord(cmd + pos), sz = readWord(cmd + pos + 4);
            if (sz < 12u || pos + sz > end || (sz % 4)) return fail(21u, sz);
            const U32 batchDw = readWord(cmd + pos + 8);
            if (tok == 0x10003u && sz == 32u) {
                const U32 instRef = readWord(cmd + pos + 12);
                const U32 dynRef  = readWord(cmd + pos + 16);
                const U32 surfRef = readWord(cmd + pos + 20);
                if (!validRef(instRef) || !validRef(dynRef) || !validRef(surfRef)) return fail(3u, 0x1003u);
                const U32 iID = slotID(instRef), dID = slotID(dynRef), sID = slotID(surfRef);
                if (!iID || !sID) return fail(22u, sub);
                if (statePatchCount < 128u)
                    statePatches[statePatchCount++] = {batchDw, iID, dID, sID};
                if (!curInstID) { curInstID = iID; curDynID = dID; curSurfID = sID; }
            } else if (tok == 0x10004u && sz >= 48u) {
                const U32 rtCount = readWord(cmd + pos + 16) & 0xFFFFu;
                const U32 rtRef   = readWord(cmd + pos + 32);
                const U32 rtSurf  = readWord(cmd + pos + 36);
                const U32 rtOff   = readWord(cmd + pos + 40);
                if (!rtCount || rtCount > 4u || 24u + rtCount * 24u != sz ||
                    !validRef(rtRef) || rtRef == 0u) return fail(3u, 0x0004u | (rtCount << 16));
                if (rtPatchCount < 256u)
                    rtPatches[rtPatchCount++] = {batchDw, rtRef, rtSurf, rtOff};
            } else if (tok == 0x10005u && sz >= 28u) {
                const U32 vbCnt = readWord(cmd + pos + 12) & 0xFFFFu;
                if (!vbCnt || 16u + vbCnt * 12u != sz) return fail(23u, (vbCnt << 16) | (sz & 0xFFFFu));
                for (U32 k = 0; k < vbCnt; ++k) {
                    const U32 vbRef = readWord(cmd + pos + 16u + k * 12u);
                    const U32 vbOff = readWord(cmd + pos + 20u + k * 12u);
                    const U32 vbLen = readWord(cmd + pos + 24u + k * 12u);
                    if (!validRef(vbRef)) return fail(3u, 0x1005u);
                    if (vbLen >= vbOff && ((vbLen - vbOff) == 96u || (vbLen - vbOff) == 192u) && clearVbCount < 128u)
                        clearVbs[clearVbCount++] = {batchDw, vbRef, vbOff, vbLen, k};
                    if (hwVbPatchCount < 128u)
                        hwVbPatches[hwVbPatchCount++] = {batchDw, vbRef, vbOff, vbLen, k};
                }
            } else if (tok == 0x10007u && sz == 24u) {
                const U32 ibRef = readWord(cmd + pos + 12);
                const U32 ibLen = readWord(cmd + pos + 16);
                const U32 ibOff = readWord(cmd + pos + 20);
                if (!validRef(ibRef)) return fail(3u, 0x1007u);
                if (ibPatchCount < 128u)
                    ibPatches[ibPatchCount++] = {batchDw, ibRef, ibOff, ibLen, 0u};
            } else if (tok == 0x1000du && sz >= 32u) {
                const U32 cnt = readWord(cmd + pos + 16) & 0xFFFFu;
                if (!cnt || 20u + cnt * 12u != sz) return fail(24u, (cnt << 16) | (sz & 0xFFFFu));
                for (U32 k = 0; k < cnt; ++k) {
                    const U32 ref     = readWord(cmd + pos + 20u + k * 12u);
                    const U32 surfOff = readWord(cmd + pos + 24u + k * 12u);
                    const U32 resOff  = readWord(cmd + pos + 28u + k * 12u);
                    if (!validRef(ref)) return fail(3u, 0x100du);
                    if (vsBufBindCount < 512u)
                        vsBufBinds[vsBufBindCount++] = {batchDw, ref, surfOff, resOff};
                }
            } else if (tok == 0x1000cu && sz >= 32u) {
                const U32 cnt = readWord(cmd + pos + 16) & 0xFFFFu;
                if (!cnt || 20u + cnt * 12u != sz) return fail(25u, (cnt << 16) | (sz & 0xFFFFu));
                for (U32 k = 0; k < cnt; ++k) {
                    const U32 ref     = readWord(cmd + pos + 20u + k * 12u);
                    const U32 surfOff = readWord(cmd + pos + 24u + k * 12u);
                    const U32 resOff  = readWord(cmd + pos + 28u + k * 12u);
                    if (!validRef(ref)) return fail(3u, 0x100cu);
                    if (psConstBindCount < 512u)
                        psConstBinds[psConstBindCount++] = {batchDw, ref, surfOff, resOff};
                }
            } else if (tok == 0x10009u && sz >= 48u) {
                const U32 cnt = readWord(cmd + pos + 16) & 0xFFFFu;
                const U32 stride = (cnt && 24u + cnt * 24u == sz) ? 24u :
                                   ((cnt && 24u + cnt * 32u == sz) ? 32u : 0u);
                if (!cnt || !stride) return fail(26u, (cnt << 16) | (sz & 0xFFFFu));
                for (U32 k = 0; k < cnt; ++k) {
                    const U32 ref     = readWord(cmd + pos + 32u + k * stride);
                    const U32 surfOff = readWord(cmd + pos + 36u + k * stride);
                    const U32 resOff  = readWord(cmd + pos + 40u + k * stride);
                    if (!validRef(ref)) return fail(3u, 0x1009u);
                    if (psTexBindCount < 512u)
                        psTexBinds[psTexBindCount++] = {batchDw, ref, surfOff, resOff};
                }
            } else if (tok == 0x1000au && sz == 32u) {
                const U32 sRef = readWord(cmd + pos + 12);
                if (!validRef(sRef)) return fail(3u, 0x100au);
            } else if (tok == 0x1000bu && sz == 24u) {
                const U32 dRef = readWord(cmd + pos + 12);
                if (!validRef(dRef)) return fail(3u, 0x100bu);
                subHasDepth = true;
            } else if (tok == 0x10006u && sz == 40u) {
                const U32 dRef = readWord(cmd + pos + 12);
                if (!validRef(dRef)) return fail(3u, 0x1006u);
                subHasDepth = true;
            } else if (tok == 0x10018u && sz == 20u) {
                const U32 dRef = readWord(cmd + pos + 12);
                if (!validRef(dRef)) return fail(3u, 0x1018u);
            } else if (tok == 0x10014u && sz >= 16u && sz <= 48u) {
                const U32 rRef = readWord(cmd + pos + 12);
                if (!validRef(rRef)) return fail(3u, 0x1014u);
            } else if ((tok == 0x10011u || tok == 0x10012u) && sz >= 20u && sz <= 64u) {
                // GatherPoolAlloc / BindingTablePoolAlloc hints (no-op on Stage 4).
            } else if (tok == 0x10017u && sz >= 16u && sz <= 48u) {
                // SkipDrawIfDepthResourceCleared hint (Stage 4 renders cleanly).
            } else if (tok == 0x1001du && sz >= 64u && sz <= 160u) {
                // IGRenderPass MTLHeap TileY/CCS surface attachment metadata header (Stage 4 resolves RT from 0x10004 SSH).
            } else if ((tok == 0x1001eu || tok == 0x1001fu) && sz >= 16u && sz <= 64u) {
                // QuartzCore / Metal multi-pass barrier / synchronization hint tokens.
            } else if (tok == 0x10020u && sz >= 48u) {
                // ConditionalResolveHiZMulti (48 + count*4 bytes; HiZ resolve is a no-op on Stage 4 linear depth).
                const U32 hizCnt = readWord(cmd + pos + 8);
                if (48u + hizCnt * 4u != sz) return fail(3u, 0x1020u);
            } else if (tok == 0x10001u && sz >= 40u && sz <= 128u) {
                if (pos + sz != end) return fail(3u, tok);
                batchLenDw = readWord(cmd + pos + 12);
                sawEnd = true;
            } else {
                return fail(3u, (tok & 0xFFFFu) | ((sz & 0xFFFFu) << 16));
            }
            pos += sz;
        }
        if (isEmptyTail && sawEnd && !rtPatchCount && (!batchLenDw || !prevSubRtID)) {
            const U32 batchID = slotID(batchRef);
            if (batchBaseBytes) { batchCursorDw = batchBaseBytes / 4u; prevBatchID = batchID; }
            else if (batchID != prevBatchID) { batchCursorDw = 0u; prevBatchID = batchID; }
            batchCursorDw += batchLenDw;
            curSubOff += subBytes;
            continue;
        }
        if (!curInstID || !curSurfID || (!rtPatchCount && !prevSubRtID) || !sawEnd || !batchLenDw)
            return fail(4u, (curInstID?1u:0u)|(curSurfID?2u:0u)|((rtPatchCount||prevSubRtID)?4u:0u)|(sawEnd?8u:0u)|(batchLenDw?16u:0u));

        const U32 batchID = slotID(batchRef);
        if (batchBaseBytes) { batchCursorDw = batchBaseBytes / 4u; prevBatchID = batchID; }
        else if (batchID != prevBatchID) { batchCursorDw = 0u; prevBatchID = batchID; }
        U32 batchBytes = 0u;
        const unsigned char *batchBase = pool.driverBytesOf(batchID, batchBytes);
        if (!batchBase || U64(batchCursorDw + batchLenDw) * 4u > batchBytes)
            return fail(27u, ((sub & 0xFFu) << 24) | ((batchCursorDw & 0xFFFu) << 12) | (batchLenDw & 0xFFFu));
        const unsigned char *batch = batchBase + U64(batchCursorDw) * 4u;
        const U32 limit = batchLenDw * 4u;

        auto resolveRt = [&](U32 drawDw, U32 &outRtID, ResourceMeta &outMeta,
                             U32 &outBaseOff, bool &outIsHeap) -> bool {
            outBaseOff = 0u;
            outIsHeap = false;
            if (!rtPatchCount) {
                if (!prevSubRtID) return fail(10u, 0x10000u);
                outRtID = prevSubRtID;
                outMeta = prevSubRtMeta;
                outBaseOff = prevSubRtOff;
                outIsHeap = prevSubRtHeap;
                return true;
            }
            const RenderPlan::RtPatch *rp = &rtPatches[0];
            for (U32 i = 0; i < rtPatchCount; ++i)
                if (rtPatches[i].batchDw <= drawDw) rp = &rtPatches[i];
            const U32 rslot = rp->rtSlot;
            const U32 rtID = slotID(rslot);
            if (!rtID || rtID == slotID(batchRef))
                return fail(10u, 0x10000u | (rtID & 0xFFFFu));
            if ((slotAcc(rslot) & 0x03u) != 0x03u)
                return fail(10u, 0x20000u | (slotAcc(rslot) & 0xFFFFu));
            // Resolve active surf heap at drawDw for optional MTLTextureView / MTLHeap RT0 SSH decoding.
            U32 rtSurfID = curSurfID, rtInstID = curInstID, rtDynID = curDynID;
            for (U32 sp = 0; sp < statePatchCount; ++sp) {
                if (statePatches[sp].batchDw <= drawDw) {
                    rtInstID = statePatches[sp].instID;
                    rtDynID  = statePatches[sp].dynID;
                    rtSurfID = statePatches[sp].surfID;
                }
            }
            U32 rtSurfBytes = 0u;
            const unsigned char *rtSurf = rtSurfID ? pool.driverBytesOf(rtSurfID, rtSurfBytes) : nullptr;
            U32 rtSsOff = ~0u;
            if (rtSurf) {
                if (rp->surfOff && (rp->surfOff & 63u) == 0u && rp->surfOff + 64u <= rtSurfBytes)
                    rtSsOff = rp->surfOff;
                else if (psBtOff + 4u <= rtSurfBytes) {
                    const U32 candSs = readWord(rtSurf + psBtOff);
                    if ((candSs & 63u) == 0u && candSs + 64u <= rtSurfBytes) rtSsOff = candSs;
                }
            }
            ResourceMeta m = pool.metaOf(rtID);
            U32 baseOff = 0u;
            bool isHeap = false;
            if (m.transferable && m.width && m.height) {
                if (rtSurf && rtSsOff != ~0u) {
                    const U32 vdw0 = readWord(rtSurf + rtSsOff + 0u);
                    const U32 vFmt = (vdw0 >> 18) & 0x1FFu;
                    if ((vdw0 >> 29) == 1u && formatBpp(vFmt) == m.bpp &&
                        isRenderSurfaceFormatSupported(vFmt, m.bpp))
                        m.genFormat = vFmt;
                }
            } else if (!m.transferable && !m.isIOSurface && rtSurf && rtSsOff != ~0u) {
                const bool isState = (rtID == batchID || rtID == rtInstID || rtID == rtDynID ||
                                      rtID == rtSurfID);
                U32 backingLen = 0u;
                if (!isState && pool.driverBytesOf(rtID, backingLen) && backingLen > 0u) {
                    const U32 dw0 = readWord(rtSurf + rtSsOff + 0u);
                    const U32 st = dw0 >> 29;
                    const U32 sFmt = (dw0 >> 18) & 0x1FFu;
                    const U32 sTile = (dw0 >> 12) & 3u;
                    const U32 dw2 = readWord(rtSurf + rtSsOff + 8u);
                    const U32 dw3 = readWord(rtSurf + rtSsOff + 12u);
                    const U32 ssOffLo = readWord(rtSurf + rtSsOff + 32u);
                    const U32 ssOffHi = readWord(rtSurf + rtSsOff + 36u);
                    const U32 sW = (dw2 & 0x3FFFu) + 1u;
                    const U32 sH = ((dw2 >> 16) & 0x3FFFu) + 1u;
                    const U32 sPitch = (dw3 & 0x3FFFFu) + 1u;
                    const U32 sBpp = formatBpp(sFmt);
                    const bool isTy = (sTile == 3u);
                    // 0x10004 +40 is the SSH binding table base (typically 0x10000); the actual MTLHeap
                    // sub-allocation byte offset is already encoded in RENDER_SURFACE_STATE DW8 (ssOffLo)!
                    const U64 fullOff = U64(ssOffLo);
                    if (st == 1u && (sTile == 0u || isTy) && ssOffHi == 0u && fullOff <= 0xFFFFFFFFull &&
                        sBpp && isRenderSurfaceFormatSupported(sFmt, sBpp) &&
                        sW <= 1920u && sH <= 1088u && U64(sW) * sBpp <= 7680u &&
                        sPitch >= U64(sW) * sBpp && sPitch <= MaxTexturePitch &&
                        (!isTy || ((sPitch & 127u) == 0u && (fullOff & 4095u) == 0u))) {
                        const U64 needed = isTy ? (U64((sH + 31u) & ~31u) * sPitch) : (U64(sH) * sPitch);
                        if (fullOff <= backingLen && needed <= backingLen - fullOff) {
                            m = {backingLen, sW, sH, sPitch, sBpp, sFmt, true, false, isTy};
                            baseOff = U32(fullOff);
                            isHeap = true;
                        }
                    }
                }
            }
            if (!m.transferable || !m.width || !m.height)
                return fail(10u, 0x30000u | ((m.transferable ? 1u : 0u) << 8) | (m.bpp & 0xFFu));
            if (m.width > 1920u || m.height > 1088u)
                return fail(10u, 0x70000u | ((m.width & 0xFF0u) << 4) | ((m.height & 0xFF0u) >> 4));
            if (!isRenderSurfaceFormatSupported(m.genFormat, m.bpp) ||
                U64(m.width) * m.bpp > 7680u || U64(m.width) * m.bpp > m.pitch)
                return fail(10u, 0x40000u | ((m.genFormat & 0x1FFu) << 7) | (m.bpp & 0x7Fu));
            if (m.length != slotSz(rslot))
                return fail(10u, 0x50000u | ((m.width & 0xFFu) << 8) | (m.bpp & 0xFFu));
            if (m.isTileY) {
                if ((m.pitch & 127u) || baseOff > m.length || U64((m.height + 31u) & ~31u) * m.pitch > m.length - baseOff)
                    return fail(10u, 0x60001u);
            } else {
                if (baseOff > m.length || U64(m.height) * m.pitch > m.length - baseOff)
                    return fail(10u, 0x60002u);
            }
            outRtID = rtID;
            outMeta = m;
            outBaseOff = baseOff;
            outIsHeap = isHeap;
            prevSubRtID = rtID;
            prevSubRtMeta = m;
            prevSubRtOff = baseOff;
            prevSubRtHeap = isHeap;
            return true;
        };

        auto readPushConstants = [&](const unsigned char *pkt, U32 maxGrfs, U32 *dstWords, U32 &outGrfs) -> bool {
            outGrfs = 0;
            __builtin_memset(dstWords, 0, maxGrfs * 32u);
            const U32 dw1 = readWord(pkt + 4), dw2 = readWord(pkt + 8);
            const U32 lens[4] = {dw1 & 0xFFFFu, dw1 >> 16, dw2 & 0xFFFFu, dw2 >> 16};
            U32 grfCursor = 0;
            for (U32 k = 0; k < 4u; ++k) {
                if (!lens[k]) continue;
                if (grfCursor + lens[k] > maxGrfs) return false;
                const U64 va = U64(readWord(pkt + 12 + k * 8)) | (U64(readWord(pkt + 16 + k * 8)) << 32);
                const U32 copyBytes = lens[k] * 32u;
                bool found = false;
                for (U32 g = 0; g < groupCount && !found; ++g) {
                    const U32 lanes = resGroupLaneCount(entries, g);
                    for (U32 lane = 0; lane < lanes; ++lane) {
                        const U32 id = slotID((g << 3) | lane);
                        const U64 baseVa = pool.vaOf(id);
                        U32 dLen = 0;
                        const unsigned char *dPtr = pool.driverBytesOf(id, dLen);
                        if (baseVa && dPtr && va >= baseVa && (va - baseVa) + copyBytes <= dLen) {
                            __builtin_memcpy(dstWords + grfCursor * 8u, dPtr + (va - baseVa), copyBytes);
                            found = true;
                            break;
                        }
                        if (!dPtr && baseVa && va >= baseVa &&
                            pool.readData(id, va - baseVa, dstWords + grfCursor * 8u, copyBytes)) {
                            found = true;
                            break;
                        }
                    }
                }
                if (!found) return false;
                grfCursor += lens[k];
            }
            outGrfs = grfCursor;
            return true;
        };

        auto findBti = [&](const unsigned char *surf, U32 surfBytes, U32 btOff, U32 targetSurfOff, U32 &outBti) -> bool {
            if (!surf || !targetSurfOff || btOff >= surfBytes) return false;
            for (U32 bti = 0; bti < 32u && btOff + bti * 4u + 4u <= surfBytes; ++bti) {
                if (readWord(surf + btOff + bti * 4u) == targetSurfOff) {
                    outBti = bti;
                    return true;
                }
            }
            return false;
        };

        for (U32 o = 0; o + 4 <= limit; ) {
            const U32 hdr = readWord(batch + o);
            if (hdr == 0u) { o += 4; continue; }
            if (hdr == 0x05000000u) break;
            const U32 type = hdr >> 29;
            U32 dwords = 1u;
            if (type == 0u) {
                const U32 miOp = (hdr >> 23) & 0x3Fu;
                if (miOp < 0x10u) dwords = 1u;
                else if (miOp == 0x1Cu) dwords = (hdr & 0x1Fu) + 2u;               // MI_SEMAPHORE_WAIT
                else if (miOp == 0x1Au || miOp == 0x26u) dwords = (hdr & 0x3Fu) + 2u; // MI_MATH / MI_FLUSH_DW
                else if (miOp == 0x20u) dwords = (hdr & 0x3FFu) + 2u;              // MI_STORE_DATA_IMM
                else dwords = (hdr & 0xFFu) + 2u;
            } else if (type == 3u) {
                dwords = ((hdr & 0xFFFF0000u) == 0x69040000u) ? 1u : ((hdr & 0xFFu) + 2u);
            } else {
                return fail(28u, ((sub & 0xFFu) << 24) | ((hdr >> 24) << 16) | ((o / 4u) & 0xFFFFu));
            }
            if (o + dwords * 4u > limit) break;

            if (hdr == 0x78100007u && dwords >= 9u) {
                vsKsp = readWord(batch + o + 4);
                vsEn  = (readWord(batch + o + 28) & 1u) != 0u;
            } else if (hdr == 0x7820000au && dwords >= 12u) {
                psKsp          = readWord(batch + o + 4);
                const U32 psDw6 = readWord(batch + o + 24);
                psSimd8        = (psDw6 & 1u) != 0u;
                psSimd16       = !psSimd8 && ((psDw6 & 2u) != 0u);
                psFastClearEn  = ((psDw6 >> 8) & 1u) != 0u;
                psAttrStartGrf = (readWord(batch + o + 28) >> 16) & 0x7Fu;
            } else if (hdr == 0x784f0000u && dwords >= 2u) {
                const U32 peDw1 = readWord(batch + o + 4);
                psComputedDepthMode = (peDw1 >> 26) & 3u;
                psKillsPixel        = ((peDw1 >> 25) & 1u) != 0u;
                psHasUav            = ((peDw1 >> 12) & 1u) != 0u;
            } else if ((hdr & 0xFFFF00FFu) == 0x78150009u && dwords >= 11u) {
                if (!readPushConstants(batch + o, 8u, curVsConst, curVsConstGrfs)) return fail(7u, 0u);
            } else if ((hdr & 0xFFFF00FFu) == 0x78170009u && dwords >= 11u) {
                if (!readPushConstants(batch + o, 16u, curPsConst, curPsConstGrfs)) {
                    if (nSub == 1u) return fail(8u, 0u);
                    curPsConstGrfs = 99u; // frame-1 multi-pass uber-shader fallback
                }
            } else if ((hdr & 0xFFFF0000u) == 0x78080000u && dwords >= 5u) {
                const U32 pktDw = o / 4u;
                for (U32 bi = 0; 1u + bi * 4u + 3u < dwords; ++bi) {
                    const U32 vbdw0 = readWord(batch + o + (1u + bi * 4u) * 4u);
                    const U32 vbi = (vbdw0 >> 26) & 0x1Fu;
                    curVbStrides[vbi] = vbdw0 & 0xFFFu;
                    if (bi == 0u) {
                        curVbStride = vbdw0 & 0xFFFu;
                        curVbVa0 = U64(readWord(batch + o + (1u + bi * 4u + 1u) * 4u)) |
                                   (U64(readWord(batch + o + (1u + bi * 4u + 2u) * 4u)) << 32);
                    }
                    for (U32 pi = hwVbPatchCount; pi > 0u; --pi) {
                        const auto &vp = hwVbPatches[pi - 1u];
                        const bool isClearBuf = (vp.len >= vp.off && ((vp.len - vp.off) == 96u || (vp.len - vp.off) == 192u));
                        if (vp.batchDw == pktDw && vp.entryIdx == bi && !isClearBuf) {
                            curVbPatchSlot[vbi] = slotID(vp.slot);
                            curVbPatchOff[vbi]  = vp.off;
                            curVbHasPatch[vbi]  = true;
                            break;
                        }
                    }
                }
            } else if ((hdr & 0xFFFF0000u) == 0x78090000u && dwords >= 3u) {
                curVeCount = 0u;
                curVeVbIdx = 0u;
                bool hasFirstRealVb = false;
                for (U32 ei = 0; 1u + ei * 2u + 1u < dwords && curVeCount < RenderDrawPlan::MaxHwElems; ++ei) {
                    const U32 ve0 = readWord(batch + o + (1u + ei * 2u) * 4u);
                    const U32 ve1 = readWord(batch + o + (1u + ei * 2u + 1u) * 4u);
                    if (ve0 & (1u << 25)) {
                        const U32 evbi = (ve0 >> 26) & 0x1Fu;
                        const U32 c0 = (ve1 >> 28) & 7u, c1 = (ve1 >> 24) & 7u;
                        const U32 c2 = (ve1 >> 20) & 7u, c3 = (ve1 >> 16) & 7u;
                        const bool isSynth = (ve1 != 0u) && (c0 != 1u && c1 != 1u && c2 != 1u && c3 != 1u);
                        U32 sGrfs = 0u;
                        if (isSynth) {
                            if (c3 != 0u) sGrfs = 4u;
                            else if (c2 != 0u) sGrfs = 3u;
                            else if (c1 != 0u) sGrfs = 2u;
                            else if (c0 != 0u) sGrfs = 1u;
                        }
                        if (!isSynth && !hasFirstRealVb) { curVeVbIdx = evbi; hasFirstRealVb = true; }
                        curVeVbIdxs[curVeCount] = evbi;
                        curVe[curVeCount] = {(ve0 >> 16) & 0x1FFu, ve0 & 0xFFFu, 0u,
                                             curVfInstEn[curVeCount], curVfStepRate[curVeCount],
                                             isSynth, (ve1 >> 16) & 0x7FFFu, sGrfs};
                        ++curVeCount;
                    }
                }
            } else if (hdr == 0x78490001u && dwords >= 3u) {
                const U32 dw1 = readWord(batch + o + 4);
                const U32 dw2 = readWord(batch + o + 8);
                const U32 elIdx = dw1 & 0x3Fu;
                if (elIdx < RenderDrawPlan::MaxHwElems) {
                    curVfInstEn[elIdx]   = ((dw1 >> 8) & 1u) != 0u;
                    curVfStepRate[elIdx] = dw2;
                    if (elIdx < curVeCount) {
                        curVe[elIdx].perInstance = curVfInstEn[elIdx];
                        curVe[elIdx].stepRate    = curVfStepRate[elIdx];
                    }
                }
            } else if (hdr == 0x784a0000u && dwords >= 2u) {
                const U32 dw1 = readWord(batch + o + 4);
                curSgvsInstEn   = ((dw1 >> 31) & 1u) != 0u;
                curSgvsInstComp = (dw1 >> 29) & 3u;
                curSgvsInstElem = (dw1 >> 16) & 0x3Fu;
                curSgvsVertEn   = ((dw1 >> 15) & 1u) != 0u;
                curSgvsVertComp = (dw1 >> 13) & 3u;
                curSgvsVertElem = dw1 & 0x3Fu;
            } else if ((hdr == 0x78560000u && dwords >= 2u) || (hdr == 0x78560001u && dwords >= 3u)) {
                // Gen11 3DSTATE_VF_SGVS_2 (3 dwords: 0x78560001, dw1, dw2):
                //   DW1[31] = XP0 (StartInstanceLocation / base_instance) Enable, DW1[30:29] = Comp, DW1[21:16] = Elem
                //   DW1[15] = XP1 (BaseVertexLocation / base_vertex) Enable,      DW1[14:13] = Comp, DW1[5:0]   = Elem
                //   (Also supports legacy 2-dword 0x78560000 test packets where XP0=baseVertex, XP1=baseInstance.)
                const U32 dw1 = readWord(batch + o + 4);
                const bool xp0En   = ((dw1 >> 31) & 1u) != 0u;
                const U32  xp0Comp = (dw1 >> 29) & 3u;
                const U32  xp0Elem = (dw1 >> 16) & 0x3Fu;
                const bool xp1En   = ((dw1 >> 15) & 1u) != 0u;
                const U32  xp1Comp = (dw1 >> 13) & 3u;
                const U32  xp1Elem = dw1 & 0x3Fu;
                if (hdr == 0x78560001u) {
                    curSgvsBaseInstEn   = xp0En;
                    curSgvsBaseInstComp = xp0Comp;
                    curSgvsBaseInstElem = xp0Elem;
                    curSgvsBaseVertEn   = xp1En;
                    curSgvsBaseVertComp = xp1Comp;
                    curSgvsBaseVertElem = xp1Elem;
                } else {
                    curSgvsBaseVertEn   = xp0En;
                    curSgvsBaseVertComp = xp0Comp;
                    curSgvsBaseVertElem = xp0Elem;
                    curSgvsBaseInstEn   = xp1En;
                    curSgvsBaseInstComp = xp1Comp;
                    curSgvsBaseInstElem = xp1Elem;
                }
            } else if (hdr == 0x78550003u && dwords >= 5u) {
                curVfCompPacking0 = readWord(batch + o + 4);
            } else if (hdr == 0x78040001u && dwords >= 3u) {
                curClearDepthBits = readWord(batch + o + 4);
            } else if (hdr == 0x784e0002u && dwords >= 4u) {
                const U32 dw1 = readWord(batch + o + 4);
                curDepthWrite = (dw1 & 1u) != 0u;
                curDepthTest  = ((dw1 >> 1) & 1u) != 0u;
                curDepthCmp   = (dw1 >> 5) & 7u;
            } else if (hdr == 0x780a0003u && dwords >= 5u) {
                curIbFormat = (readWord(batch + o + 4) >> 8) & 3u;
            } else if (hdr == 0x78210000u && dwords >= 2u) {
                sfClipVpOff = readWord(batch + o + 4) & ~0x3Fu;
            } else if (hdr == 0x78230000u && dwords >= 2u) {
                ccVpOff = readWord(batch + o + 4) & ~0x1Fu;
            } else if (hdr == 0x780f0000u && dwords >= 2u) {
                scissorOff = readWord(batch + o + 4) & ~0x1Fu;
            } else if (hdr == 0x780e0000u && dwords >= 2u) {
                ccStateOff = readWord(batch + o + 4) & ~0x3Fu;
            } else if (hdr == 0x78240000u && dwords >= 2u) {
                blendStateOff = readWord(batch + o + 4) & ~0x3Fu;
            } else if (hdr == 0x782f0000u && dwords >= 2u) {
                psSamplerOff = readWord(batch + o + 4) & ~0x1Fu;
            } else if (hdr == 0x78260000u && dwords >= 2u) {
                vsBtOff = readWord(batch + o + 4);
            } else if (hdr == 0x782a0000u && dwords >= 2u) {
                psBtOff = readWord(batch + o + 4);
            } else if (hdr == 0x781f0004u && dwords >= 6u) {
                sbeAttrs           = (readWord(batch + o + 4) >> 22) & 0x3Fu;
                sbePointSpriteMask = readWord(batch + o + 8);
                sbeConstInterpMask = readWord(batch + o + 12);
            } else if (hdr == 0x784b0000u && dwords >= 2u) {
                topo = readWord(batch + o + 4) & 0x3Fu;
            } else if (hdr == 0x78500003u && dwords >= 5u) {
                const U32 dw1 = readWord(batch + o + 4);
                cullMode     = (dw1 >> 16) & 3u;
                frontWinding = (dw1 >> 21) & 1u;
                fillMode     = (dw1 >> 5)  & 3u;
                curScissorEn = ((dw1 >> 1) & 1u) != 0u;
                curDepthClamp = ((dw1 & ((1u << 26) | 1u)) == 0u);
                const bool hasBias = ((dw1 & ((1u << 9) | (1u << 8))) != 0u);
                const float dbC = readFloat(batch + o + 8);
                const float dbS = readFloat(batch + o + 12);
                const float dbM = readFloat(batch + o + 16);
                curDepthBiasBits      = (hasBias && isFiniteFloat(dbC)) ? readWord(batch + o + 8) : 0u;
                curDepthSlopeBits     = (hasBias && isFiniteFloat(dbS)) ? readWord(batch + o + 12) : 0u;
                curDepthBiasClampBits = (hasBias && isFiniteFloat(dbM)) ? readWord(batch + o + 16) : 0u;
            } else if (hdr == 0x784d0000u && dwords >= 2u) {
                const U32 dw1 = readWord(batch + o + 4);
                blendEn = ((dw1 >> 29) & 1u) != 0u;
                const bool indepAlpha = ((dw1 >> 7) & 1u) != 0u;
                srcCol  = (dw1 >> 14) & 0x1Fu;
                dstCol  = (dw1 >> 9)  & 0x1Fu;
                const U32 rawSrcAlp = (dw1 >> 24) & 0x1Fu;
                const U32 rawDstAlp = (dw1 >> 19) & 0x1Fu;
                srcAlp  = (indepAlpha || (rawSrcAlp && rawDstAlp)) ? rawSrcAlp : srcCol;
                dstAlp  = (indepAlpha || (rawSrcAlp && rawDstAlp)) ? rawDstAlp : dstCol;
            } else if (hdr == 0x7b000008u && dwords >= 10u) {
                const U32 drawDw = o / 4u;
                const U32 flags  = readWord(batch + o + 4);
                const U32 vCount = readWord(batch + o + 8);
                const U32 vStart = readWord(batch + o + 12);
                const U32 iCount = readWord(batch + o + 16);
                const U32 iStart = readWord(batch + o + 20);
                const int baseV  = static_cast<int>(readWord(batch + o + 24));
                if ((flags != 0u && flags != 0x100u) || !iCount || iCount > 16384u || !vCount)
                    return fail(9u, (flags << 16) | (iCount & 0xFFFFu));

                U32 rtID = 0u, rtBaseOff = 0u;
                bool rtIsHeap = false;
                ResourceMeta rtMeta = {};
                if (!resolveRt(drawDw, rtID, rtMeta, rtBaseOff, rtIsHeap)) return false;

                if (!vsEn && flags == 0u && topo == 0x0fu && vCount == 3u) {
                    const float w = float(rtMeta.width), h = float(rtMeta.height);
                    auto tryClearVerts = [&](const unsigned char *v, U32 avail) -> bool {
                        if (curVbStride != 16u && avail >= 96u) {
                            const float x0 = readFloat(v + 64), y0 = readFloat(v + 68);
                            const float x1 = readFloat(v + 0),  y1 = readFloat(v + 4);
                            const float cz = readFloat(v + 8);
                            if (x0 >= 0.0f && y0 >= 0.0f && x1 > x0 && y1 > y0 && x1 <= w && y1 <= h &&
                                cz >= 0.0f && cz <= 1.0f) {
                                const float expPos[3][4] = {{x1, y1, cz, 1.0f}, {x0, y1, cz, 1.0f}, {x0, y0, cz, 1.0f}};
                                bool posOk = true;
                                for (U32 vi = 0; vi < 3u && posOk; ++vi)
                                    for (U32 c = 0; c < 4u; ++c)
                                        if (readFloat(v + vi * 32u + c * 4u) != expPos[vi][c]) posOk = false;
                                const float r = readFloat(v + 16), g = readFloat(v + 20), bl = readFloat(v + 24), a = readFloat(v + 28);
                                if (posOk && isFiniteFloat(r) && isFiniteFloat(g) && isFiniteFloat(bl) && isFiniteFloat(a)) {
                                    pendingClear = true;
                                    pendingClearRtID = rtID;
                                    pendingClearRtOff = rtBaseOff;
                                    pendingClearRtHeap = rtIsHeap;
                                    pendingClearMeta = rtMeta;
                                    // Stage 4 GPU clear always expects linear BGRA8 (or exact linear f32 RGBA) and lets
                                    // Tiger Lake's RT hardware perform RGBA swizzle / sRGB encoding / FP16 conversion.
                                    pendingClearBgra = packClearPixel(r, g, bl, a, GenFmtBGRA8Unorm);
                                    pendingClearRgbaBits[0] = readWord(v + 16);
                                    pendingClearRgbaBits[1] = readWord(v + 20);
                                    pendingClearRgbaBits[2] = readWord(v + 24);
                                    pendingClearRgbaBits[3] = readWord(v + 28);
                                    pendingClearDepthBits = readWord(v + 8);
                                    return true;
                                }
                            }
                        }
                        if (avail >= 48u) {
                            // Depth/stencil-only 16B-stride clear RECTLIST (x, y, cz, 1.0f) — preserve color target!
                            const float x0 = readFloat(v + 32), y0 = readFloat(v + 36);
                            const float x1 = readFloat(v + 0),  y1 = readFloat(v + 4);
                            const float cz = readFloat(v + 8);
                            if (x0 >= 0.0f && y0 >= 0.0f && x1 > x0 && y1 > y0 && x1 <= w && y1 <= h &&
                                cz >= 0.0f && cz <= 1.0f) {
                                const float expPos[3][4] = {{x1, y1, cz, 1.0f}, {x0, y1, cz, 1.0f}, {x0, y0, cz, 1.0f}};
                                bool posOk = true;
                                for (U32 vi = 0; vi < 3u && posOk; ++vi)
                                    for (U32 c = 0; c < 4u; ++c)
                                        if (readFloat(v + vi * 16u + c * 4u) != expPos[vi][c]) posOk = false;
                                if (posOk) {
                                    curClearDepthBits = readWord(v + 8);
                                    return true;
                                }
                            }
                        }
                        return false;
                    };
                    const U32 vStride = (curVbStride == 16u) ? 16u : 32u;
                    bool foundClear = false;
                    for (U32 ci = clearVbCount; ci > 0u && !foundClear; --ci) {
                        const auto &cv = clearVbs[ci - 1];
                        if (cv.batchDw > drawDw) continue;
                        U32 vbBytes = 0;
                        const unsigned char *vb = pool.driverBytesOf(slotID(cv.slot), vbBytes);
                        const U64 off = U64(cv.off) + U64(vStart) * vStride;
                        if (vb && off < vbBytes && tryClearVerts(vb + off, U32(vbBytes - off))) foundClear = true;
                    }
                    for (U32 vi = hwVbPatchCount; vi > 0u && !foundClear; --vi) {
                        const auto &vp = hwVbPatches[vi - 1];
                        if (vp.batchDw > drawDw) continue;
                        U32 vbBytes = 0;
                        const unsigned char *vb = pool.driverBytesOf(slotID(vp.slot), vbBytes);
                        const U64 off = U64(vp.off) + U64(vStart) * vStride;
                        if (vb && off < vbBytes && tryClearVerts(vb + off, U32(vbBytes - off))) foundClear = true;
                    }
                    if (!foundClear && curVbVa0 >= ScratchVA + Page && curVbVa0 < ScratchVA + PoolBytes) {
                        auto tryVaId = [&](U32 id) -> bool {
                            const U64 bva = pool.vaOf(id);
                            U32 vbBytes = 0;
                            const unsigned char *vb = pool.driverBytesOf(id, vbBytes);
                            if (bva && vb && curVbVa0 >= bva) {
                                const U64 off = (curVbVa0 - bva) + U64(vStart) * vStride;
                                if (off < vbBytes && tryClearVerts(vb + off, U32(vbBytes - off))) return true;
                            }
                            return false;
                        };
                        if (curDynID && tryVaId(curDynID)) foundClear = true;
                        for (U32 g = 0; g < groupCount && !foundClear; ++g) {
                            const U32 lanes = resGroupLaneCount(entries, g);
                            for (U32 lane = 0; lane < lanes && !foundClear; ++lane) {
                                if (tryVaId(slotID((g << 3) | lane))) foundClear = true;
                            }
                        }
                    }
                    if (!foundClear && curVbStride == 8u) {
                        // Intel Gen11 8B-stride (x,y) RECTLIST: either CCS Fast Color Clear (3DSTATE_PS DW6 bit 8,
                        // clear RGBA in RT SURFACE_STATE DW12..DW15) or CCS/HiZ/stencil resolve (no-op on Stage 4
                        // uncompressed linear RT)!
                        if (psFastClearEn) {
                            float r = 0.0f, g = 0.0f, bl = 0.0f, a = 0.0f;
                            U32 rBits = 0u, gBits = 0u, bBits = 0u, aBits = 0u;
                            U32 surfID = curSurfID;
                            for (U32 sp = 0; sp < statePatchCount; ++sp)
                                if (statePatches[sp].batchDw <= drawDw) surfID = statePatches[sp].surfID;
                            U32 surfBytes = 0;
                            const unsigned char *surf = surfID ? pool.driverBytesOf(surfID, surfBytes) : nullptr;
                            if (surf && psBtOff + 4u <= surfBytes) {
                                const U32 rtSs = readWord(surf + psBtOff);
                                if ((rtSs & 63u) == 0u && rtSs + 64u <= surfBytes) {
                                    const float fr = readFloat(surf + rtSs + 48u), fg = readFloat(surf + rtSs + 52u);
                                    const float fb = readFloat(surf + rtSs + 56u), fa = readFloat(surf + rtSs + 60u);
                                    if (isFiniteFloat(fr) && isFiniteFloat(fg) && isFiniteFloat(fb) && isFiniteFloat(fa)) {
                                        r = fr; g = fg; bl = fb; a = fa;
                                        rBits = readWord(surf + rtSs + 48u); gBits = readWord(surf + rtSs + 52u);
                                        bBits = readWord(surf + rtSs + 56u); aBits = readWord(surf + rtSs + 60u);
                                    }
                                }
                            }
                            pendingClear = true;
                            pendingClearRtID = rtID;
                            pendingClearRtOff = rtBaseOff;
                            pendingClearRtHeap = rtIsHeap;
                            pendingClearMeta = rtMeta;
                            pendingClearBgra = packClearPixel(r, g, bl, a, GenFmtBGRA8Unorm);
                            pendingClearRgbaBits[0] = rBits; pendingClearRgbaBits[1] = gBits;
                            pendingClearRgbaBits[2] = bBits; pendingClearRgbaBits[3] = aBits;
                            pendingClearDepthBits = curClearDepthBits;
                        }
                        foundClear = true;
                    }
                    if (!foundClear) return fail(11u, (curVbStride << 16) | (hwVbPatchCount & 0xFFu) | ((vStart & 0xFFu) << 8));
                } else if (vsEn && (psSimd8 || psSimd16) && vCount <= 65520u && topo >= 1u && topo <= 6u) {
                    if (out.drawCount >= RenderPlan::MaxDraws) return fail(13u, out.drawCount);
                    U32 instID = curInstID, dynID = curDynID, surfID = curSurfID;
                    for (U32 sp = 0; sp < statePatchCount; ++sp) {
                        if (statePatches[sp].batchDw <= drawDw) {
                            instID = statePatches[sp].instID;
                            dynID  = statePatches[sp].dynID;
                            surfID = statePatches[sp].surfID;
                        }
                    }
                    U32 instBytes = 0, dynBytes = 0, surfBytes = 0;
                    const unsigned char *inst = pool.driverBytesOf(instID, instBytes);
                    const unsigned char *dyn  = dynID ? pool.driverBytesOf(dynID, dynBytes) : nullptr;
                    const unsigned char *surf = pool.driverBytesOf(surfID, surfBytes);
                    if (!inst || !surf) return fail(29u, (inst ? 1u : 0u) | (surf ? 2u : 0u));

                    // Empty hardware scissor rect discards 100% of fragments; skip cleanly rather than
                    // letting the draw render unclipped! Preserve pendingClear for any subsequent draw.
                    if (curScissorEn && dyn && scissorOff != ~0u && scissorOff + 8u <= dynBytes) {
                        const U32 s0 = readWord(dyn + scissorOff + 0u);
                        const U32 s1 = readWord(dyn + scissorOff + 4u);
                        const U32 scMinX = s0 & 0xFFFFu, scMinY = s0 >> 16;
                        const U32 scMaxX = s1 & 0xFFFFu, scMaxY = s1 >> 16;
                        if (scMinX > scMaxX || scMinY > scMaxY ||
                            scMinX >= rtMeta.width || scMinY >= rtMeta.height) {
                            o += dwords * 4u;
                            continue;
                        }
                    }

                    if (nSub > 1u && (curPsConstGrfs > 16u || sbeAttrs > 16u)) {
                        o += dwords * 4u;
                        continue;
                    }
                    if (sbeAttrs > 16u || curPsConstGrfs > 16u)
                        return fail(14u, (sbeAttrs << 16) | curPsConstGrfs);
                    auto &dr = out.draws[out.drawCount];
                    __builtin_memset(&dr, 0, sizeof(dr));
                    if (!extractGen11Shader(inst, instBytes, vsKsp, dr.vs, RenderDrawPlan::MaxShaderBytes, dr.vsBytes) ||
                        !extractGen11Shader(inst, instBytes, psKsp, dr.ps, RenderDrawPlan::MaxShaderBytes, dr.psBytes)) {
                        if (nSub > 1u) {
                            o += dwords * 4u;
                            continue;
                        }
                        return fail(15u, psKsp ? psKsp : vsKsp);
                    }
                    dr.targetID            = rtID;
                    dr.targetOffset        = rtBaseOff;
                    dr.targetWidth         = rtMeta.width;
                    dr.targetHeight        = rtMeta.height;
                    dr.targetPitch         = rtMeta.pitch;
                    dr.targetBpp           = rtMeta.bpp;
                    dr.targetGenFormat     = rtMeta.genFormat;
                    dr.targetIsTileY       = rtMeta.isTileY;
                    dr.targetIsHeapBacking = rtIsHeap;
                    dr.passStart           = (out.drawCount == 0u) || (rtID != prevDrawRtID) || (rtBaseOff != prevDrawRtOff) ||
                                             (pendingClear && pendingClearRtID == rtID && pendingClearRtOff == rtBaseOff);
                    if (pendingClear && pendingClearRtID == rtID && pendingClearRtOff == rtBaseOff) {
                        dr.doClear        = true;
                        dr.hasClearRgba   = true;
                        dr.clearBgra      = pendingClearBgra;
                        __builtin_memcpy(dr.clearRgbaBits, pendingClearRgbaBits, 16u);
                        dr.clearDepthBits = subHasDepth ? pendingClearDepthBits : curClearDepthBits;
                        pendingClear      = false;
                    } else {
                        dr.clearDepthBits = curClearDepthBits;
                    }
                    dr.hasDepth           = subHasDepth;
                    dr.depthTestEnable    = subHasDepth && curDepthTest;
                    dr.depthWriteEnable   = subHasDepth && curDepthWrite;
                    dr.depthCompareOp     = curDepthCmp;
                    dr.depthClamp         = curDepthClamp;
                    dr.depthBiasBits      = curDepthBiasBits;
                    dr.depthSlopeBiasBits = curDepthSlopeBits;
                    dr.depthBiasClampBits = curDepthBiasClampBits;
                    prevDrawRtID = rtID;
                    prevDrawRtOff = rtBaseOff;

                    dr.topology       = topo;
                    dr.vertexStart    = vStart;
                    dr.vertexCount    = vCount;
                    dr.instanceCount  = iCount;
                    dr.startInstance  = iStart;
                    dr.baseVertex     = baseV;
                    dr.cullMode       = cullMode;
                    dr.frontWinding   = frontWinding;
                    dr.fillMode       = fillMode;
                    dr.blendEnable    = blendEn;
                    dr.srcColorFactor = srcCol;
                    dr.dstColorFactor = dstCol;
                    dr.srcAlphaFactor = srcAlp;
                    dr.dstAlphaFactor = dstAlp;
                    if (dyn && blendStateOff != ~0u && blendStateOff + 12u <= dynBytes) {
                        const U32 bdw0 = readWord(dyn + blendStateOff + 0u);
                        const U32 bdw1 = readWord(dyn + blendStateOff + 4u);
                        dr.colorWriteDisableMask = bdw1 & 0xFu;
                        const U32 cop = (bdw1 >> 18) & 7u, aop = (bdw1 >> 5) & 7u;
                        dr.colorBlendOp = (cop <= 4u) ? cop : 0u;
                        dr.alphaBlendOp = (aop <= 4u) ? aop : 0u;
                        if (!dr.blendEnable && ((bdw1 >> 31) & 1u) != 0u) {
                            dr.blendEnable    = true;
                            dr.srcColorFactor = (bdw1 >> 26) & 0x1Fu;
                            dr.dstColorFactor = (bdw1 >> 21) & 0x1Fu;
                            const bool bIndep = ((bdw0 >> 30) & 1u) != 0u;
                            const U32 bSa = (bdw1 >> 13) & 0x1Fu, bDa = (bdw1 >> 8) & 0x1Fu;
                            dr.srcAlphaFactor = (bIndep || (bSa && bDa)) ? bSa : dr.srcColorFactor;
                            dr.dstAlphaFactor = (bIndep || (bSa && bDa)) ? bDa : dr.dstColorFactor;
                        }
                    }
                    if (dyn && ccStateOff != ~0u && ccStateOff + 24u <= dynBytes) {
                        for (U32 ci = 0u; ci < 4u; ++ci) {
                            const float bc = readFloat(dyn + ccStateOff + 8u + ci * 4u);
                            dr.blendConstRgbaBits[ci] = isFiniteFloat(bc) ? readWord(dyn + ccStateOff + 8u + ci * 4u) : 0u;
                        }
                    }
                    dr.vpMinDepthBits = 0u;
                    dr.vpMaxDepthBits = 0x3f800000u;
                    dr.vpScaleZBits   = 0x3f800000u;
                    dr.vpTransZBits   = 0u;
                    if (dyn && sfClipVpOff != ~0u && sfClipVpOff + 64u <= dynBytes) {
                        const float m00 = readFloat(dyn + sfClipVpOff + 0u);
                        const float m11 = readFloat(dyn + sfClipVpOff + 4u);
                        const float m22 = readFloat(dyn + sfClipVpOff + 8u);
                        const float m30 = readFloat(dyn + sfClipVpOff + 12u);
                        const float m31 = readFloat(dyn + sfClipVpOff + 16u);
                        const float m32 = readFloat(dyn + sfClipVpOff + 20u);
                        const float am00 = m00 < 0.0f ? -m00 : m00;
                        const float ah   = m11 < 0.0f ? -m11 : m11;
                        if (isFiniteFloat(m00) && isFiniteFloat(m11) && isFiniteFloat(m30) && isFiniteFloat(m31) &&
                            am00 > 0.0f && ah > 0.0f) {
                            U32 minZ = 0u, maxZ = 0x3f800000u;
                            if (ccVpOff != ~0u && ccVpOff + 8u <= dynBytes) {
                                const float z0 = readFloat(dyn + ccVpOff + 0u);
                                const float z1 = readFloat(dyn + ccVpOff + 4u);
                                if (isFiniteFloat(z0) && isFiniteFloat(z1) &&
                                    z0 >= 0.0f && z0 <= 1.0f && z1 >= 0.0f && z1 <= 1.0f) {
                                    minZ = readWord(dyn + ccVpOff + 0u);
                                    maxZ = readWord(dyn + ccVpOff + 4u);
                                }
                            }
                            const U32 szBits = isFiniteFloat(m22) ? readWord(dyn + sfClipVpOff + 8u) : 0x3f800000u;
                            const U32 tzBits = isFiniteFloat(m32) ? readWord(dyn + sfClipVpOff + 20u) : 0u;
                            const float fOx = m30 - m00, fOy = m31 - ah;
                            const float fVw = 2.0f * m00, fVh = 2.0f * ah;
                            const int ox = static_cast<int>(fOx + (fOx >= 0.0f ? 0.5f : -0.5f));
                            const int oy = static_cast<int>(fOy + (fOy >= 0.0f ? 0.5f : -0.5f));
                            const int vw = static_cast<int>(fVw + (fVw >= 0.0f ? 0.5f : -0.5f));
                            const int vh = static_cast<int>(fVh + (fVh >= 0.0f ? 0.5f : -0.5f));
                            auto nearEq = [](float a, float b) -> bool {
                                const float d = a - b;
                                return (d < 0.0f ? -d : d) < 1e-3f;
                            };
                            const bool exactIntTopDown =
                                (m00 > 0.0f && m11 < 0.0f && ox >= 0 && oy >= 0 && vw > 0 && vh > 0 &&
                                 U32(ox) < rtMeta.width && U32(vw) <= rtMeta.width - U32(ox) &&
                                 U32(oy) < rtMeta.height && U32(vh) <= rtMeta.height - U32(oy) &&
                                 nearEq(fOx, float(ox)) && nearEq(fOy, float(oy)) &&
                                 nearEq(fVw, float(vw)) && nearEq(fVh, float(vh)));
                            if (exactIntTopDown) {
                                if (U32(ox) != 0u || U32(oy) != 0u ||
                                    U32(vw) != rtMeta.width || U32(vh) != rtMeta.height ||
                                    minZ != 0u || maxZ != 0x3f800000u ||
                                    szBits != 0x3f800000u || tzBits != 0u) {
                                    dr.customViewport = true;
                                    dr.vpOriginX      = U32(ox);
                                    dr.vpOriginY      = U32(oy);
                                    dr.vpWidth        = U32(vw);
                                    dr.vpHeight       = U32(vh);
                                    dr.vpMinDepthBits = minZ;
                                    dr.vpMaxDepthBits = maxZ;
                                    dr.vpScaleZBits   = szBits;
                                    dr.vpTransZBits   = tzBits;
                                }
                            } else {
                                // Negative-origin, oversize, Y-flipped (m11>0), or subpixel fractional viewport:
                                // preserve exact binary32 SF_CLIP_VIEWPORT matrix verbatim!
                                dr.customViewport = true;
                                dr.vpRawMatrix    = true;
                                dr.vpScaleXBits   = readWord(dyn + sfClipVpOff + 0u);
                                dr.vpScaleYBits   = readWord(dyn + sfClipVpOff + 4u);
                                dr.vpTransXBits   = readWord(dyn + sfClipVpOff + 12u);
                                dr.vpTransYBits   = readWord(dyn + sfClipVpOff + 16u);
                                dr.vpMinDepthBits = minZ;
                                dr.vpMaxDepthBits = maxZ;
                                dr.vpScaleZBits   = szBits;
                                dr.vpTransZBits   = tzBits;
                            }
                        }
                    }
                    if (curScissorEn && dyn && scissorOff != ~0u && scissorOff + 8u <= dynBytes) {
                        const U32 s0 = readWord(dyn + scissorOff + 0u);
                        const U32 s1 = readWord(dyn + scissorOff + 4u);
                        const U32 minX = s0 & 0xFFFFu, minY = s0 >> 16;
                        U32 maxX = s1 & 0xFFFFu, maxY = s1 >> 16;
                        if (maxX >= rtMeta.width)  maxX = rtMeta.width - 1u;
                        if (maxY >= rtMeta.height) maxY = rtMeta.height - 1u;
                        if (minX <= maxX && minY <= maxY &&
                            (minX > 0u || minY > 0u || maxX + 1u < rtMeta.width || maxY + 1u < rtMeta.height)) {
                            dr.scissorEnable = true;
                            dr.scissorMinX   = minX;
                            dr.scissorMinY   = minY;
                            dr.scissorMaxX   = maxX;
                            dr.scissorMaxY   = maxY;
                        }
                    }
                    dr.sbeAttrs            = sbeAttrs;
                    dr.sbePointSpriteMask  = sbePointSpriteMask;
                    dr.sbeConstInterpMask  = sbeConstInterpMask;
                    dr.psAttrStartGrf      = psAttrStartGrf;
                    dr.psSimd16            = psSimd16;
                    dr.psKillsPixel        = psKillsPixel;
                    dr.psHasUav            = psHasUav;
                    dr.psComputedDepthMode = subHasDepth ? psComputedDepthMode : 0u;
                    dr.vsConstGrfs    = curVsConstGrfs;
                    dr.psConstGrfs    = curPsConstGrfs;
                    __builtin_memcpy(dr.vsConstBits, curVsConst, sizeof(out.parseVsConst));
                    __builtin_memcpy(dr.psConstBits, curPsConst, sizeof(out.parsePsConst));
                    // Detect any 64-bit client GPU VAs embedded in vsConstBits or psConstBits!
                    auto scanA64Consts = [&](const U32 *words, U32 grfs,
                                             U32 *outID, U32 *outOff, U32 *outBytes, U32 *outQ, U32 &outCnt) -> bool {
                        for (U32 q = 0; q < grfs * 4u; ++q) {
                            const U64 v64 = U64(words[q * 2u]) | (U64(words[q * 2u + 1u]) << 32);
                            if (v64 < ScratchVA + Page || v64 >= ScratchVA + PoolBytes) continue;
                            bool matchedA64 = false;
                            for (U32 g = 0; g < groupCount && !matchedA64; ++g) {
                                const U32 lanes = resGroupLaneCount(entries, g);
                                for (U32 lane = 0; lane < lanes; ++lane) {
                                    const U32 bid = slotID((g << 3) | lane);
                                    const U64 bva = pool.vaOf(bid);
                                    U32 bsz = pool.sizeOf(bid);
                                    if (!bsz) pool.driverBytesOf(bid, bsz);
                                    if (bid && bva && bsz && v64 >= bva && v64 < bva + bsz) {
                                        if (outCnt >= RenderDrawPlan::MaxA64Bufs) return false;
                                        const U32 relOff = U32(v64 - bva);
                                        const U32 copyOff = (bsz <= 512u * 1024u) ? 0u : (relOff & ~4095u);
                                        U32 copyLen = bsz - copyOff;
                                        if (copyLen > 512u * 1024u) copyLen = 512u * 1024u;
                                        const U32 ai = outCnt++;
                                        outID[ai]    = bid;
                                        outOff[ai]   = copyOff;
                                        outBytes[ai] = copyLen;
                                        outQ[ai]     = q;
                                        matchedA64 = true;
                                        break;
                                    }
                                }
                            }
                        }
                        return true;
                    };
                    if (!scanA64Consts(dr.vsConstBits, curVsConstGrfs,
                                       dr.vsA64BufID, dr.vsA64BufOff, dr.vsA64BufBytes, dr.vsA64ConstQ, dr.vsA64Count) ||
                        !scanA64Consts(dr.psConstBits, curPsConstGrfs,
                                       dr.psA64BufID, dr.psA64BufOff, dr.psA64BufBytes, dr.psA64ConstQ, dr.psA64Count))
                        return fail(30u, (dr.vsA64Count << 16) | dr.psA64Count);

                    auto bufSizeAllowHeap = [&](U32 bid) -> U32 {
                        if (!bid) return 0u;
                        U32 sz = pool.sizeOf(bid);
                        if (sz) return sz;
                        if (bid == batchID || bid == instID || bid == dynID || bid == surfID) return 0u;
                        pool.driverBytesOf(bid, sz);
                        return sz;
                    };
                    if (curVeCount >= 1u && curVeCount <= RenderDrawPlan::MaxHwElems) {
                        bool exactPerVb = true;
                        auto *uniqueVbis = out.parseUniqueVbis;
                        U32 uniqueVbCnt = 0u;
                        auto *tmpVbs = out.parseTmpVbs;
                        auto *tmpElems = out.parseTmpElems;
                        __builtin_memset(uniqueVbis, 0, sizeof(out.parseUniqueVbis));
                        __builtin_memset(tmpVbs, 0, sizeof(out.parseTmpVbs));
                        __builtin_memset(tmpElems, 0, sizeof(out.parseTmpElems));
                        for (U32 ei = 0u; ei < curVeCount; ++ei) {
                            if (curVe[ei].isSynthetic) {
                                tmpElems[ei] = curVe[ei];
                                continue;
                            }
                            const U32 evbi = curVeVbIdxs[ei];
                            const U32 estr = curVbStrides[evbi];
                            if (!curVbHasPatch[evbi] || !estr || estr > 256u) { exactPerVb = false; break; }
                            U32 slotIdx = uniqueVbCnt;
                            for (U32 u = 0u; u < uniqueVbCnt; ++u)
                                if (uniqueVbis[u] == evbi) { slotIdx = u; break; }
                            if (slotIdx == uniqueVbCnt) {
                                const U32 bid = curVbPatchSlot[evbi];
                                const U32 bsz = bufSizeAllowHeap(bid);
                                const U32 boff = curVbPatchOff[evbi];
                                if (!bid || !bsz || boff >= bsz) { exactPerVb = false; break; }
                                uniqueVbis[uniqueVbCnt] = evbi;
                                tmpVbs[uniqueVbCnt++] = {bid, boff, bsz - boff, estr};
                            }
                            tmpElems[ei] = {curVe[ei].format, curVe[ei].offset, slotIdx,
                                            curVfInstEn[ei], curVfStepRate[ei], false, curVe[ei].compCtrl, 0u};
                        }
                        if (exactPerVb && uniqueVbCnt >= 1u) {
                            dr.isHwVertexFetch = true;
                            dr.hwVbCount       = uniqueVbCnt;
                            __builtin_memcpy(dr.hwVbs, tmpVbs, uniqueVbCnt * sizeof(HwVertexBuf));
                            dr.hwVbID          = tmpVbs[0].id;
                            dr.hwVbOffset      = tmpVbs[0].offset;
                            dr.hwVbBytes       = tmpVbs[0].bytes;
                            dr.hwVbStride      = tmpVbs[0].stride;
                            dr.hwElemCount     = curVeCount;
                            __builtin_memcpy(dr.hwElems, tmpElems, curVeCount * sizeof(HwVertexElem));
                        } else {
                            bool allSameVb = true, hasRealVb = false;
                            for (U32 ei = 0u; ei < curVeCount; ++ei) {
                                if (curVe[ei].isSynthetic) continue;
                                hasRealVb = true;
                                if (curVeVbIdxs[ei] != curVeVbIdx) allSameVb = false;
                            }
                            const U32 activeStride = curVbStrides[curVeVbIdx] ? curVbStrides[curVeVbIdx] : curVbStride;
                            if (hasRealVb && allSameVb && activeStride >= 1u && activeStride <= 256u) {
                                for (U32 vi = hwVbPatchCount; vi > 0; --vi) {
                                    const auto &vp = hwVbPatches[vi - 1];
                                    const bool isClearBuf = (vp.len >= vp.off && ((vp.len - vp.off) == 96u || (vp.len - vp.off) == 192u));
                                    if (vp.batchDw <= drawDw && !isClearBuf) {
                                        const U32 bid = slotID(vp.slot);
                                        const U32 bsz = bufSizeAllowHeap(bid);
                                        if (bid && bsz && vp.off < bsz) {
                                            dr.isHwVertexFetch = true;
                                            dr.hwVbCount       = 1u;
                                            dr.hwVbs[0]        = {bid, vp.off, bsz - vp.off, activeStride};
                                            dr.hwVbID          = bid;
                                            dr.hwVbOffset      = vp.off;
                                            dr.hwVbBytes       = bsz - vp.off;
                                            dr.hwVbStride      = activeStride;
                                            dr.hwElemCount     = curVeCount;
                                            __builtin_memcpy(dr.hwElems, curVe, curVeCount * sizeof(HwVertexElem));
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                        if (dr.isHwVertexFetch) {
                            auto bindSgvsSlot = [&](bool en, U32 elem, U32 comp) -> bool {
                                if (!en) return true;
                                if (elem >= RenderDrawPlan::MaxHwElems) return false;
                                while (dr.hwElemCount <= elem) {
                                    dr.hwElems[dr.hwElemCount] = {GenFmtRGBA32Uint, 0u, 0u, false, 0u, true, 0u, 1u};
                                    ++dr.hwElemCount;
                                }
                                if (dr.hwElems[elem].isSynthetic && comp + 1u > dr.hwElems[elem].synthGrfs)
                                    dr.hwElems[elem].synthGrfs = comp + 1u;
                                return true;
                            };
                            if (!bindSgvsSlot(curSgvsVertEn, curSgvsVertElem, curSgvsVertComp) ||
                                !bindSgvsSlot(curSgvsInstEn, curSgvsInstElem, curSgvsInstComp) ||
                                !bindSgvsSlot(curSgvsBaseVertEn, curSgvsBaseVertElem, curSgvsBaseVertComp) ||
                                !bindSgvsSlot(curSgvsBaseInstEn, curSgvsBaseInstElem, curSgvsBaseInstComp))
                                return fail(31u, (curSgvsInstElem << 16) | (curSgvsVertElem & 0xFFFFu));
                            dr.sgvsVertEn       = curSgvsVertEn;
                            dr.sgvsVertElem     = curSgvsVertElem;
                            dr.sgvsVertComp     = curSgvsVertComp;
                            dr.sgvsInstEn       = curSgvsInstEn;
                            dr.sgvsInstElem     = curSgvsInstElem;
                            dr.sgvsInstComp     = curSgvsInstComp;
                            dr.sgvsBaseVertEn   = curSgvsBaseVertEn;
                            dr.sgvsBaseVertElem = curSgvsBaseVertElem;
                            dr.sgvsBaseVertComp = curSgvsBaseVertComp;
                            dr.sgvsBaseInstEn   = curSgvsBaseInstEn;
                            dr.sgvsBaseInstElem = curSgvsBaseInstElem;
                            dr.sgvsBaseInstComp = curSgvsBaseInstComp;
                            U32 emask = 0u;
                            for (U32 ei = 0u; ei < dr.hwElemCount; ++ei) {
                                U32 g = dr.hwElems[ei].isSynthetic
                                    ? (dr.hwElems[ei].synthGrfs ? dr.hwElems[ei].synthGrfs : 4u)
                                    : hwElemGrfCount(dr.hwElems[ei].format);
                                // When 3DSTATE_VF_COMPONENT_PACKING is active (not all-ones), respect exact packed
                                // element GRF count so SGVS components injected into unoccupied slots of a real element
                                // (e.g. float2 pos + XP0/InstanceID in elem 0 Z/W) are NOT truncated from the VS GRF payload!
                                if (curVfCompPacking0 != 0xFFFFFFFFu && ei < 8u) {
                                    const U32 pBits = (curVfCompPacking0 >> (ei * 4u)) & 0xFu;
                                    if (pBits) {
                                        U32 pCnt = 0u;
                                        for (U32 b = 0u; b < 4u; ++b) if (pBits & (1u << b)) ++pCnt;
                                        if (pCnt > g) g = pCnt;
                                    }
                                }
                                if (curSgvsVertEn && curSgvsVertElem == ei && curSgvsVertComp + 1u > g) g = curSgvsVertComp + 1u;
                                if (curSgvsInstEn && curSgvsInstElem == ei && curSgvsInstComp + 1u > g) g = curSgvsInstComp + 1u;
                                if (curSgvsBaseVertEn && curSgvsBaseVertElem == ei && curSgvsBaseVertComp + 1u > g) g = curSgvsBaseVertComp + 1u;
                                if (curSgvsBaseInstEn && curSgvsBaseInstElem == ei && curSgvsBaseInstComp + 1u > g) g = curSgvsBaseInstComp + 1u;
                                emask |= (g & 0xFu) << (ei * 4u);
                            }
                            dr.hwElemMask = emask;
                        }
                    }
                    if (iCount > 1u) {
                        if (topo != 1u && topo != 2u && topo != 3u && topo != 4u && topo != 5u) return fail(32u, topo);
                        const U64 perInst = (topo == 5u) ? ((vCount >= 3u) ? U64(vCount - 2u) * 3u : 0ull)
                                          : ((topo == 3u) ? ((vCount >= 2u) ? U64(vCount - 1u) * 2u : 0ull)
                                                          : U64(vCount));
                        if (!perInst || perInst * iCount > 65520ull)
                            return fail(33u, (iCount << 16) | (vCount & 0xFFFFu));
                    }
                    if (flags == 0x100u) {
                        if (curIbFormat != 1u && curIbFormat != 2u) return fail(34u, curIbFormat);
                        bool foundIb = false;
                        for (U32 ii = ibPatchCount; ii > 0; --ii) {
                            const auto &ip = ibPatches[ii - 1];
                            if (ip.batchDw <= drawDw) {
                                const U32 ibid = slotID(ip.slot);
                                const U32 ibsz = bufSizeAllowHeap(ibid);
                                if (ibid && ibsz && ip.off < ibsz) {
                                    dr.isIndexed = true;
                                    dr.ibID      = ibid;
                                    dr.ibOffset  = ip.off;
                                    dr.ibBytes   = ibsz - ip.off;
                                    dr.ibFormat  = curIbFormat;
                                    foundIb = true;
                                    break;
                                }
                            }
                        }
                        if (!foundIb) return fail(35u, ibPatchCount);
                    }
                    // Match up to 4 VS storage/constant buffers (from BOTH 0x1000d AND 0x1000c!) across ALL
                    // matching BTIs [0..31] in vsBtOff. SkyLight CompositorMetal binds BTI 0/1 via 0x1000d or
                    // setVertexBytes (0x1000c) and BTI 2 (MVP dc0 oword block read) via 0x1000c!
                    U32 seenVsBtiMask = 0u;
                    auto tryBindVsBuf = [&](const RenderPlan::SurfBind &b, int pass) {
                        if (!surf || !b.surfOff || vsBtOff >= surfBytes) return;
                        if (b.surfOff + 4u <= surfBytes && ((readWord(surf + b.surfOff) >> 29) == 1u))
                            return;
                        const U32 bid = slotID(b.slot);
                        const U32 bsz = bufSizeAllowHeap(bid);
                        if (!bid || !bsz || b.resOff >= bsz) return;
                        U32 avail = bsz - b.resOff;
                        if (!pool.sizeOf(bid) && avail > 16384u) avail = 16384u;
                        for (U32 bti = 0u; bti < 32u && vsBtOff + bti * 4u + 4u <= surfBytes; ++bti) {
                            if (readWord(surf + vsBtOff + bti * 4u) != b.surfOff) continue;
                            if (seenVsBtiMask & (1u << bti)) continue;
                            if (pass == 0 && bti != 0u && bti != 1u && bti != 2u && bti != 0x10u) continue;
                            seenVsBtiMask |= (1u << bti);
                            if (!dr.vsBufID) {
                                dr.vsBufID     = bid;
                                dr.vsBufOffset = b.resOff;
                                dr.vsBufBytes  = avail;
                                dr.vsBufBti    = bti;
                            } else if (dr.vsExtraBufCount < 3u) {
                                const U32 ei = dr.vsExtraBufCount++;
                                dr.vsExtraBufID[ei]     = bid;
                                dr.vsExtraBufOffset[ei] = b.resOff;
                                dr.vsExtraBufBytes[ei]  = avail;
                                dr.vsExtraBufBti[ei]    = bti;
                            }
                        }
                    };
                    for (int pass = 0; pass < 2; ++pass) {
                        for (U32 bi = vsBufBindCount; bi > 0; --bi) tryBindVsBuf(vsBufBinds[bi - 1], pass);
                        for (U32 ci = psConstBindCount; ci > 0; --ci) tryBindVsBuf(psConstBinds[ci - 1], pass);
                    }
                    // Resolve up to 4 PS scalar/storage buffers (from 0x1000c and 0x1000d) bound in psBtOff.
                    // Scan ALL matching BTIs in psBtOff (Apple can alias the same SURFACE_STATE at e.g. BTI 2
                    // AND BTI 0x11 in RenderBox 832B!). Priority pass 0 preserves BTI 0x10 / 0x11 / 2;
                    // pass 1 captures any remaining non-2D buffer BTI in [1..31].
                    auto tryBindPsBuf = [&](const RenderPlan::SurfBind &cb, bool priorityOnly) {
                        if (!surf || !cb.surfOff || psBtOff >= surfBytes) return;
                        if (cb.surfOff + 4u <= surfBytes && ((readWord(surf + cb.surfOff) >> 29) == 1u))
                            return;
                        const U32 cid = slotID(cb.slot);
                        U32 csz = pool.sizeOf(cid);
                        if (!csz) pool.driverBytesOf(cid, csz);
                        if (!cid || !csz || cb.resOff >= csz) return;
                        U32 avail = csz - cb.resOff;
                        const U32 cap = pool.sizeOf(cid) ? 65536u : 16384u;
                        if (avail > cap) avail = cap;
                        for (U32 bti = 1u; bti < 32u && psBtOff + bti * 4u + 4u <= surfBytes; ++bti) {
                            if (readWord(surf + psBtOff + bti * 4u) != cb.surfOff) continue;
                            if (priorityOnly && bti != 0x10u && bti != 0x11u && bti != 0x12u && bti != 0x13u &&
                                bti != 0x14u && bti != 2u) continue;
                            bool exists = false;
                            for (U32 k = 0; k < RenderDrawPlan::MaxPsBufs; ++k)
                                if (dr.psBufID[k] && dr.psBufBti[k] == bti) { exists = true; break; }
                            if (exists) continue;
                            U32 slotIdx = RenderDrawPlan::MaxPsBufs;
                            if (bti == 0x10u && !dr.psBufID[0]) slotIdx = 0u;
                            else if (bti == 0x11u && !dr.psBufID[1]) slotIdx = 1u;
                            else {
                                for (U32 k = 0; k < RenderDrawPlan::MaxPsBufs; ++k) {
                                    if (!dr.psBufID[k]) { slotIdx = k; break; }
                                }
                            }
                            if (slotIdx >= RenderDrawPlan::MaxPsBufs) return;
                            dr.psBufID[slotIdx]     = cid;
                            dr.psBufOffset[slotIdx] = cb.resOff;
                            dr.psBufBytes[slotIdx]  = avail;
                            dr.psBufBti[slotIdx]    = bti;
                        }
                    };
                    for (int pass = 0; pass < 2; ++pass) {
                        const bool priorityOnly = (pass == 0);
                        for (U32 ci = psConstBindCount; ci > 0; --ci) tryBindPsBuf(psConstBinds[ci - 1], priorityOnly);
                        for (U32 bi = vsBufBindCount; bi > 0; --bi) tryBindPsBuf(vsBufBinds[bi - 1], priorityOnly);
                    }
                    const U32 maxTexW = MaxTextureDim;
                    const U32 maxTexH = MaxTextureDim;
                    U32 usedTexBtiMask = 0u;
                    U32 totalTexFound = 0u;
                    U32 skip13Step = 0u;
                    for (int pass = 0; pass < 2 && totalTexFound < 4u; ++pass) {
                        for (U32 ti = psTexBindCount; ti > 0 && totalTexFound < 4u; --ti) {
                            const auto &tb = psTexBinds[ti - 1];
                            U32 bti = 0;
                            if (findBti(surf, surfBytes, psBtOff, tb.surfOff, bti)) {
                                if (bti == 0u || bti >= 32u || (usedTexBtiMask & (1u << bti))) continue;
                                if (pass == 0 && bti != 0x01u && bti != 0x02u && bti != 0x11u && bti != 0x12u && bti != 0x13u) continue;
                                const U32 tid = slotID(tb.slot);
                                const ResourceMeta tm = pool.metaOf(tid);
                                if (!tid) continue;
                                U32 tw = 0, th = 0, tpitch = 0, tbpp = 0, tfmt = 0, toff = 0;
                                bool tTileY = false, tHeapBacking = false, tIs1dArr = false;
                                if (tm.transferable && tm.width && tm.height) {
                                    if (tm.width > maxTexW || tm.height > maxTexH ||
                                        !isRenderSurfaceFormatSupported(tm.genFormat, tm.bpp)) {
                                        if (bti == 0x13u) skip13Step = 1u;
                                        continue;
                                    }
                                    tw = tm.width; th = tm.height; tpitch = tm.pitch;
                                    tbpp = tm.bpp; tfmt = tm.genFormat; tTileY = tm.isTileY;
                                    // Honor [MTLTexture newTextureViewWithPixelFormat:] same-bpp view format from SSH DW0
                                    // and detect SURFTYPE_1D SurfaceArray=1 (e.g. SkyLight/CoreDisplay RGB gamma LUT)!
                                    if (tb.surfOff + 64u <= surfBytes) {
                                        const U32 vdw0 = readWord(surf + tb.surfOff + 0u);
                                        const U32 vst = vdw0 >> 29;
                                        const U32 vFmt = (vdw0 >> 18) & 0x1FFu;
                                        if ((vst == 1u || vst == 0u || vst == 3u) && formatBpp(vFmt) == tm.bpp &&
                                            isRenderSurfaceFormatSupported(vFmt, tm.bpp))
                                            tfmt = vFmt;
                                        if (vst == 0u && ((vdw0 >> 28) & 1u) != 0u)
                                            tIs1dArr = true;
                                    }
                                } else if (tb.surfOff + 64u <= surfBytes && !tm.isIOSurface) {
                                    // Buffer-backed linear texture ([MTLBuffer newTextureWithDescriptor:...]) OR
                                    // MTLHeap-backed / standalone DriverStorage texture (!tm.transferable,
                                    // strictly excluding state heaps batch/inst/dyn/surf!).
                                    U32 backingLen = tm.transferable ? tm.length : 0u;
                                    if (!tm.transferable) {
                                        const bool isState = (tid == batchID || tid == instID || tid == dynID ||
                                                              tid == surfID);
                                        if (isState || !pool.driverBytesOf(tid, backingLen) || !backingLen) {
                                            if (bti == 0x13u) skip13Step = isState ? 2u : 3u;
                                            continue;
                                        }
                                        tHeapBacking = true;
                                    }
                                    const U32 dw0 = readWord(surf + tb.surfOff + 0u);
                                    const U32 dw1 = readWord(surf + tb.surfOff + 4u);
                                    const U32 st = dw0 >> 29;
                                    const U32 dw2 = readWord(surf + tb.surfOff + 8u);
                                    const U32 dw3 = readWord(surf + tb.surfOff + 12u);
                                    const U32 ssOffLo = readWord(surf + tb.surfOff + 32u);
                                    const U32 ssOffHi = readWord(surf + tb.surfOff + 36u);
                                    const U32 sFmt = (dw0 >> 18) & 0x1FFu;
                                    const U32 sTile = (dw0 >> 12) & 3u;
                                    tIs1dArr = (st == 0u && ((dw0 >> 28) & 1u) != 0u);
                                    const U32 sW = (dw2 & 0x3FFFu) + 1u;
                                    const U32 sH = tIs1dArr ? (((dw3 >> 21) & 0x7FFu) + 1u)
                                                            : ((st == 0u) ? 1u : (((dw2 >> 16) & 0x3FFFu) + 1u));
                                    const U32 qp1d = (tIs1dArr && (dw1 & 0x7FFFu)) ? (((dw1 & 0x7FFFu) * 4u) * formatBpp(sFmt)) : 0u;
                                    const U32 sPitch = (st == 0u) ? (qp1d >= sW * formatBpp(sFmt) ? qp1d : (sW * formatBpp(sFmt)))
                                                                  : ((dw3 & 0x3FFFFu) + 1u);
                                    const U32 sBpp = formatBpp(sFmt);
                                    const bool isTy = (sTile == 3u && st == 1u);
                                    // Note: for MTLHeap textures, Apple sets BOTH 0x10009 +40 (tb.resOff) AND SSH DW8 (ssOffLo)
                                    // to the same heap sub-allocation offset (e.g. 0x3000) with ssOffHi==0; for standalone
                                    // DriverStorage textures (e.g. SkyLight R32Float 1DArray gamma LUT), Apple pre-populates
                                    // DW8/DW9 with the full 64-bit GPU VA (pool.vaOf(tid) + offset, ssOffHi>=1)!
                                    const U64 ssAddr = (U64(ssOffHi) << 32) | U64(ssOffLo);
                                    const U64 resVa  = pool.vaOf(tid);
                                    U64 fullOff = 0ull;
                                    bool offOk = false;
                                    if (resVa && ssAddr >= resVa && ssAddr - resVa <= backingLen) {
                                        fullOff = ssAddr - resVa;
                                        offOk = true;
                                    } else if (ssOffHi == 0u) {
                                        fullOff = (tb.resOff && ssOffLo && tb.resOff == ssOffLo)
                                            ? U64(ssOffLo)
                                            : (tHeapBacking && ssOffLo ? U64(ssOffLo) : (U64(tb.resOff) + U64(ssOffLo)));
                                        offOk = (fullOff <= backingLen);
                                    }
                                    const U64 needed = isTy
                                        ? (U64((sH + 31u) & ~31u) * sPitch)
                                        : (U64(sH - 1u) * sPitch + U64(sW) * sBpp);
                                    if ((st != 1u && st != 0u) || (sTile != 0u && !isTy) || !offOk ||
                                        fullOff > 0xFFFFFFFFull || !sBpp || !isRenderSurfaceFormatSupported(sFmt, sBpp) ||
                                        sW > maxTexW || sH > maxTexH || (isTy && (sPitch & 127u) != 0u) ||
                                        sPitch < U64(sW) * sBpp || sPitch > MaxTexturePitch ||
                                        fullOff > backingLen || needed > backingLen - fullOff) {
                                        if (bti == 0x13u) {
                                            skip13Step = ((st != 1u && st != 0u) || (sTile != 0u && !isTy)) ? 4u :
                                                         (!offOk || fullOff > backingLen) ? 5u :
                                                         (!sBpp || !isRenderSurfaceFormatSupported(sFmt, sBpp)) ? 6u :
                                                         (sW > maxTexW || sH > maxTexH || sPitch < U64(sW) * sBpp || sPitch > MaxTexturePitch) ? 7u : 8u;
                                        }
                                        continue;
                                    }
                                    tw = sW; th = sH; tpitch = sPitch;
                                    tbpp = sBpp; tfmt = sFmt; toff = U32(fullOff); tTileY = isTy;
                                } else {
                                    continue;
                                }
                                U32 sFilt = 1u, sAddr = 0u, sFlags = 0u;
                                const U32 sOff = (psSamplerOff != ~0u) ? (psSamplerOff + totalTexFound * 16u) : ~0u;
                                if (dyn && sOff != ~0u && sOff + 16u <= dynBytes) {
                                    const U32 sm0 = readWord(dyn + sOff + 0u);
                                    const U32 sm3 = readWord(dyn + sOff + 12u);
                                    const U32 mag = (sm0 >> 17) & 7u;
                                    const U32 min = (sm0 >> 14) & 7u;
                                    const U32 tcx = (sm3 >> 6) & 7u;
                                    const U32 tcy = (sm3 >> 3) & 7u;
                                    sFilt = (mag == 0u) ? 0u : 1u;
                                    const U32 minFilt = (min == 0u) ? 0u : 1u;
                                    sAddr = (tcx == 0u || tcx == 1u || tcx == 2u || tcx == 4u) ? tcx : 2u;
                                    const U32 sAddrV = (tcy == 0u || tcy == 1u || tcy == 2u || tcy == 4u) ? tcy : sAddr;
                                    if ((sm3 & (1u << 10)) != 0u) sFlags |= 0x01u; // IGGT_SAMPLER_FLAG_NON_NORM
                                    if (minFilt != sFilt)
                                        sFlags |= 0x02u | (minFilt ? 0x04u : 0u); // MIN_SET | MIN_LINEAR
                                    if (sAddrV != sAddr)
                                        sFlags |= 0x08u | (sAddrV << 4u); // ADDR_V_SET | addrV
                                } else if (totalTexFound > 0u) {
                                    sFilt = dr.samplerFilter;
                                    sAddr = dr.samplerAddrMode;
                                    sFlags = dr.samplerFlags & ~0x200u;
                                }
                                if (tIs1dArr) sFlags |= 0x200u; // IGGT_SAMPLER_FLAG_1D_ARRAY
                                usedTexBtiMask |= (1u << bti);
                                if (totalTexFound == 0u) {
                                    dr.psTexID             = tid;
                                    dr.psTexOffset         = toff;
                                    dr.psTexWidth          = tw;
                                    dr.psTexHeight         = th;
                                    dr.psTexPitch          = tpitch;
                                    dr.psTexBpp            = tbpp;
                                    dr.psTexGenFormat      = tfmt;
                                    dr.psTexBti            = bti;
                                    dr.psTexIsTileY        = tTileY;
                                    dr.psTexIsHeapBacking  = tHeapBacking;
                                    dr.samplerFilter       = sFilt;
                                    dr.samplerAddrMode     = sAddr;
                                    dr.samplerFlags        = sFlags;
                                } else {
                                    auto &ex = dr.psExtraTex[dr.psExtraTexCount++];
                                    ex.id                  = tid;
                                    ex.offset              = toff;
                                    ex.width               = tw;
                                    ex.height              = th;
                                    ex.pitch               = tpitch;
                                    ex.bpp                 = tbpp;
                                    ex.genFormat           = tfmt;
                                    ex.bti                 = bti;
                                    ex.isTileY             = tTileY;
                                    ex.isHeapBacking       = tHeapBacking;
                                    ex.samplerFilter       = sFilt;
                                    ex.samplerAddrMode     = sAddr;
                                    ex.samplerFlags        = sFlags;
                                }
                                ++totalTexFound;
                            }
                        }
                    }
                    // Diagnostic for any unbound non-null BTI 0x13 in psBtOff (e.g. SkyLight 272B PS)
                    if (surf && psBtOff + 0x13u * 4u + 4u <= surfBytes && !(usedTexBtiMask & (1u << 0x13u))) {
                        const U32 s13 = readWord(surf + psBtOff + 0x13u * 4u);
                        if (s13 && s13 + 64u <= surfBytes) {
                            const U32 d0 = readWord(surf + s13);
                            U32 srcKind = 0u, mtid = 0u;
                            for (U32 ti = psTexBindCount; ti > 0; --ti) {
                                if (psTexBinds[ti - 1].surfOff == s13) { srcKind = 1u; mtid = slotID(psTexBinds[ti - 1].slot); break; }
                            }
                            if (!srcKind) {
                                for (U32 ci = psConstBindCount; ci > 0; --ci) {
                                    if (psConstBinds[ci - 1].surfOff == s13) { srcKind = 2u; mtid = slotID(psConstBinds[ci - 1].slot); break; }
                                }
                            }
                            if (!srcKind) {
                                for (U32 bi = vsBufBindCount; bi > 0; --bi) {
                                    if (vsBufBinds[bi - 1].surfOff == s13) { srcKind = 3u; mtid = slotID(vsBufBinds[bi - 1].slot); break; }
                                }
                            }
                            const ResourceMeta mm = mtid ? pool.metaOf(mtid) : ResourceMeta{};
                            U32 drvL = 0u; if (mtid && !mm.transferable) pool.driverBytesOf(mtid, drvL);
                            dr.missingTexDiag = ((d0 >> 28) << 28) | (((d0 >> 18) & 0x1FFu) << 16) |
                                                ((skip13Step & 0xFu) << 12) | (srcKind << 10) |
                                                ((drvL ? 1u : 0u) << 9) | ((mm.width ? 1u : 0u) << 8) |
                                                (psTexBindCount & 0xFFu);
                        }
                    }
                    // Capture standalone SAMPLER_STATE[1..3] overrides (e.g. multiple constexpr samplers
                    // sampling a single texture/atlas via send.smpl sampIdx 1..3) so Stage 4 programs them!
                    if (dr.psTexID && dyn && psSamplerOff != ~0u) {
                        for (U32 et = dr.psExtraTexCount; et < 3u; ++et) {
                            const U32 sOff = psSamplerOff + (1u + et) * 16u;
                            if (sOff + 16u > dynBytes) break;
                            const U32 sm0 = readWord(dyn + sOff + 0u);
                            const U32 sm1 = readWord(dyn + sOff + 4u);
                            const U32 sm2 = readWord(dyn + sOff + 8u);
                            const U32 sm3 = readWord(dyn + sOff + 12u);
                            if ((sm0 & (1u << 31)) != 0u || (!sm0 && !sm1 && !sm2 && !sm3)) continue;
                            const U32 mag = (sm0 >> 17) & 7u;
                            const U32 min = (sm0 >> 14) & 7u;
                            const U32 tcx = (sm3 >> 6) & 7u;
                            const U32 tcy = (sm3 >> 3) & 7u;
                            const U32 sFilt = (mag == 0u) ? 0u : 1u;
                            const U32 minFilt = (min == 0u) ? 0u : 1u;
                            const U32 sAddr = (tcx == 0u || tcx == 1u || tcx == 2u || tcx == 4u) ? tcx : 2u;
                            const U32 sAddrV = (tcy == 0u || tcy == 1u || tcy == 2u || tcy == 4u) ? tcy : sAddr;
                            U32 sFlags = 0x100u; // IGGT_SAMPLER_FLAG_OVERRIDE
                            if ((sm3 & (1u << 10)) != 0u) sFlags |= 0x01u;
                            if (minFilt != sFilt) sFlags |= 0x02u | (minFilt ? 0x04u : 0u);
                            if (sAddrV != sAddr) sFlags |= 0x08u | (sAddrV << 4u);
                            auto &ex = dr.psExtraTex[et];
                            ex.samplerFilter   = sFilt;
                            ex.samplerAddrMode = sAddr;
                            ex.samplerFlags    = sFlags;
                        }
                    }
                    ++out.drawCount;
                } else {
                    return fail(12u, (vsEn?1u:0u) | (psSimd8?2u:0u) | (psSimd16?4u:0u) |
                                ((topo & 0xFFu) << 8) | ((vCount & 0xFFFFu) << 16));
                }
            }
            o += dwords * 4u;
        }
        // Carry the last 0x10003 inst/dyn/surf state forward to subsequent sub-segments.
        if (statePatchCount) {
            const auto &lastSp = statePatches[statePatchCount - 1u];
            curInstID = lastSp.instID;
            if (lastSp.dynID) curDynID = lastSp.dynID;
            curSurfID = lastSp.surfID;
        }
        batchCursorDw += batchLenDw;
        curSubOff += subBytes;
    }

    if (curSubOff != totalSegBytes) return fail(17u, 0x10000u | out.drawCount);
    if (!sawRenderSub) return fail(28u, 0u);
    if (!out.drawCount) {
        if (pendingClear && pendingClearRtID && pendingClearMeta.width && pendingClearMeta.height) {
            out.targetID            = pendingClearRtID;
            out.targetOffset        = pendingClearRtOff;
            out.width               = pendingClearMeta.width;
            out.height              = pendingClearMeta.height;
            out.pitch               = pendingClearMeta.pitch;
            out.bpp                 = pendingClearMeta.bpp;
            out.genFormat           = pendingClearMeta.genFormat;
            out.targetIsTileY       = pendingClearMeta.isTileY;
            out.targetIsHeapBacking = pendingClearRtHeap;
            out.doClear             = true;
            out.clearOnly           = true;
            out.clearBgra           = pendingClearBgra;
            __builtin_memcpy(out.clearRgbaBits, pendingClearRgbaBits, 16u);
            out.valid               = true;
            return true;
        }
        // Valid 0-draw render pass (e.g. CCS/HiZ resolve-only, depth-only clear, or empty-scissored draws).
        out.isNoOp = true;
        out.valid  = true;
        return true;
    }
    out.targetID            = out.draws[0].targetID;
    out.targetOffset        = out.draws[0].targetOffset;
    out.width               = out.draws[0].targetWidth;
    out.height              = out.draws[0].targetHeight;
    out.pitch               = out.draws[0].targetPitch;
    out.bpp                 = out.draws[0].targetBpp;
    out.genFormat           = out.draws[0].targetGenFormat;
    out.targetIsTileY       = out.draws[0].targetIsTileY;
    out.targetIsHeapBacking = out.draws[0].targetIsHeapBacking;
    out.doClear             = out.draws[0].doClear;
    out.clearBgra           = out.draws[0].clearBgra;
    out.valid               = true;
    return true;
}
} // namespace IntelGtConnection
