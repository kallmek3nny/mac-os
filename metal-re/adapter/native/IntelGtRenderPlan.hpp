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
    U32 targetSurfMeta;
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
    bool hasRt1;
    U32 rt1ID, rt1Offset, rt1Width, rt1Height, rt1Pitch, rt1Bpp, rt1GenFormat;
    U32 rt1SurfMeta;
    bool rt1IsTileY, rt1IsHeapBacking;
    bool doClearRt1;
    U32 clearRt1RgbaBits[4];
    bool rt1BlendEnable;
    U32 rt1SrcColorFactor, rt1DstColorFactor, rt1SrcAlphaFactor, rt1DstAlphaFactor;
    U32 rt1ColorBlendOp, rt1AlphaBlendOp, rt1ColorWriteDisableMask;
    bool hasStencil;
    bool doClearStencil;
    U32 clearStencil;
    U32 stencilDw1, stencilDw2, stencilDw3;
    U32 vsBytes, psBytes;
    U32 vsBigOff, psBigOff;
    unsigned char vs[MaxShaderBytes];
    unsigned char ps[MaxShaderBytes];
    U32 topology;
    U32 vertexStart, vertexCount;
    U32 instanceCount, startInstance, instSliceBase;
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
    bool noPs; // No fragment function: stencil/depth side effects only, every ps* field is unused
    U32 psComputedDepthMode;
    U32 vsConstGrfs, psConstGrfs;
    U32 vsConstBits[256];
    U32 psConstBits[128];
    U32 vsBufID, vsBufOffset, vsBufBytes, vsBufBti;
    U32 vsExtraBufID[7], vsExtraBufOffset[7], vsExtraBufBytes[7], vsExtraBufBti[7];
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
    bool hasVfCompPacking;
    U32 vfCompPacking0;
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
        U32 surfMeta = 0u;
        U32 qpitch = 0u;
        bool isHeapBacking = false;
    };
    U32 psTexID, psTexOffset, psTexWidth, psTexHeight, psTexPitch, psTexBpp, psTexGenFormat, psTexBti;
    U32 psTexSurfMeta, psTexQPitch;
    bool psTexIsTileY;
    bool psTexIsHeapBacking;
    U32 missingTexDiag;
    U32 samplerFilter, samplerAddrMode, samplerFlags;
    U32 psExtraTexCount;
    ExtraTex psExtraTex[15];
    // Wave 117: raw Apple SAMPLER_STATE[0..15] when draw uses >4 PS samplers (e.g. RenderBox uber_fragment samp 0..12)
    U32 psSamplerRaw[16][4];
    U32 psSamplerRawCount;
    // Wave 119: Apple 3DSTATE_PS DW4[3:0] PerThreadScratchSpace (0 = none, else 1 + enc: 1=1KB, 2=2KB, 3=4KB, 4=8KB/thread)
    unsigned char psScratchEnc;
    // Wave 133: Draw binds >=1 VS sampled texture via 3DSTATE_BINDING_TABLE_POINTERS_VS (e.g. Apple Maps 3D globe/labels!)
    bool hasVsTex;
};

// Gen11 STATE_BASE_ADDRESS uses independent modify bits. Heap pointers in
// 3DSTATE packets are relative to these pages, including on later draws that
// inherit the pointer. A page programmed for an old allocation does not apply
// to a replacement resource referenced by a new relocation.
struct RenderStateBases {
    U64 surface, dynamic, instruction;
    void update(const unsigned char *packet) {
        auto set=[](const unsigned char *p,U64 &address) {
            const U32 lo=readWord(p);
            if (lo&1u) address=(U64(readWord(p+4u))<<32)|(lo&~4095u);
        };
        set(packet+16u,surface); set(packet+24u,dynamic); set(packet+40u,instruction);
    }
    static U32 offset(U64 address,U64 va,U32 length) {
        if (va && address>=va && address-va<length) return U32(address-va);
        return address<ScratchVA && address<length ? U32(address) : 0u;
    }
    template<class Mapping>
    static const unsigned char *view(const Storage<Mapping> &pool,U32 id,U64 address,U32 &length,bool *rebased=nullptr) {
        const auto *base=pool.driverBytesOf(id,length);
        if (!base || !address) return base;
        const U32 off=offset(address,pool.vaOf(id),length);
        if (rebased && off) *rebased=true;
        length-=off;
        return base+off;
    }
};

struct RenderPlan {
    enum : U32 { MaxDraws = 1536 };
    struct StatePatch { U32 batchDw, instID, dynID, surfID; };
    struct RtPatch    { U32 batchDw, rtSlot, surfOff, resOff, rt1Slot, rt1SurfOff, rt1ResOff; };
    struct SurfBind   { U32 batchDw, slot, surfOff, resOff; };
    struct BufPatch   { U32 batchDw, slot, off, len, entryIdx; };
    U32 targetID;
    U32 targetOffset;
    U32 targetSurfMeta;
    U32 width, height, pitch, bpp, genFormat;
    bool targetIsTileY;
    bool targetIsHeapBacking;
    bool doClear;
    bool clearOnly;
    struct ClearOnlyOp {
        U32 targetID, targetOffset, targetSurfMeta;
        U32 width, height, pitch, bpp, genFormat;
        bool targetIsTileY, targetIsHeapBacking;
        U32 clearBgra;
        U32 clearRgbaBits[4];
    };
    U32 clearOnlyCount;
    ClearOnlyOp clearOnlyOps[4];
    bool isNoOp;
    U32 clearBgra;
    U32 clearRgbaBits[4];
    bool hasPreBlit;
    BlitPlan preBlit;
    bool hasPostBlit;
    BlitPlan postBlit;
    struct MsaaResolveOp {
        U32 afterDrawCount;
        U32 srcID, srcOffset;
        U32 dstID, dstOffset;
        U32 width, height, srcPitch, dstPitch, bpp, genFormat;
        bool srcIsTileY, dstIsTileY;
        bool srcIsHeapBacking, dstIsHeapBacking;
    };
    enum : U32 { MaxResolves = 32 };
    U32 resolveCount;
    MsaaResolveOp resolves[MaxResolves];
    U32 drawCount;
    RenderDrawPlan draws[MaxDraws];
    // Heap-resident parser & execution scratch (keeps kernel stack frames well below 2 KiB):
    struct StagedA64  { U32 bid, boff, blen, arenaOff; };
    struct StagedTex {
        RenderDrawPlan::ExtraTex src;
        U32 scale, offset, width, height, pitch, rows;
        bool tileY, exact, rendered;
    };
    struct StagedCode { U64 hLo, hHi; U32 stage, localOff, arenaOff, len, rFlags; };
    StatePatch statePatches[128];
    RtPatch    rtPatches[512];
    struct RtReloc { U32 batchDw, slot, surfOff, resOff; };
    RtReloc    rtRelocs[2048];
    SurfBind   vsBufBinds[2048];
    SurfBind   psConstBinds[2048];
    SurfBind   psTexBinds[2048];
    BufPatch   hwVbPatches[1024];
    BufPatch   ibPatches[1024];
    BufPatch   clearVbs[128];
    U32        parseVsConst[256];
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
    ResourceMeta parsePrevRtMeta, parsePrevRt1Meta, parsePendClrMeta;
    ResourceMeta parseCurRtMeta, parseCurRt1Meta, parseCandRt1Meta, parsePartnerRtMeta;
    U32        parsePendClrRgba[4];
    U32        parsePendClrRt1Rgba[4];
    struct PendingClearEntry {
        bool valid;
        U32 rtID, rtOff, bgra, depthBits;
        bool isHeap;
        ResourceMeta meta;
        U32 rgbaBits[4];
    };
    PendingClearEntry parsePendClears[4];
    U32        execVsBufOffs[MaxDraws];
    U32        execVsExtraBufOffs[MaxDraws][7];
    U32        execVsA64Offs[MaxDraws][RenderDrawPlan::MaxA64Bufs];
    U32        execPsA64Offs[MaxDraws][RenderDrawPlan::MaxA64Bufs];
    U32        execPsBufOffs[MaxDraws][RenderDrawPlan::MaxPsBufs];
    U32        execVsCodeIdx[MaxDraws];
    U32        execPsCodeIdx[MaxDraws];
    U32        execVsCodeOffs[MaxDraws], execVsCodeLens[MaxDraws];
    U32        execPsCodeOffs[MaxDraws], execPsCodeLens[MaxDraws];
    bool       execChunkBreak[MaxDraws];
    U32        execVertexLimit[MaxDraws];
    U32        execAttributeVertices[MaxDraws];
    U32        execPsReplyFlags[MaxDraws];
    StagedA64  execStagedA64[128];
    enum : U32 { MaxStagedTex=128u };
    StagedTex  execStagedTex[MaxStagedTex];
    StagedTex  execOutput;
    enum : U32 { MaxResident=4u };
    struct DirtyRect {
        U32 left, top, right, bottom; // half-open, zero when the owner is current
        void include(U32 x,U32 y,U32 w,U32 h) {
            if (!right || left>x) left=x;
            if (!bottom || top>y) top=y;
            if (right<x+w) right=x+w;
            if (bottom<y+h) bottom=y+h;
        }
    };
    struct Resident {
        U32 id, firstDraw, lastDraw, offset, pitch, bytes;
        DirtyRect dirty;
    };
    Resident resident[MaxResident];
    // One bit per candidate per draw. The mask is indexed by the last draw
    // of a pass and proves when the owning backing must already be current.
    unsigned char residentStores[MaxDraws];
    U32 residentCount, residentEnd, residentReasons;
    // Last large pass sequence: dimensions, counts, byte totals and times
    // only. Neither client handles nor command contents leave the plan.
    struct PassTiming {
        U32 width, height, flags, draws, uploaded, loaded, stored, stagedUs, gpuUs, storeUs;
    };
    enum : U32 { MaxTimings=64u };
    PassTiming timings[MaxTimings];
    struct StoreTiming {
        U32 slot, action, storage, x, y, width, height, rowBytes, rows;
    } stores[MaxTimings];
    struct InputTiming {
        U32 pass, draw, width, height, sourcePitch, pitch, bpp, storage, readUs, format;
    } inputs[MaxTimings];
    // Avoid charging a shared image more than once when reporting bytes reused.
    U32        execLastSamplePass[MaxStagedTex];
    U32        execTexIndices[16];
    StagedCode execStagedCode[512];
    struct CopiedSpan { U32 arenaOff, len; };
    CopiedSpan execCopiedData[128];
    U32        execVsConstRebased[256];
    U32        execPsConstRebased[128];
    unsigned char execVtxLocal[256];
    U32        rejectReason;
    U32        rejectDetail;
    U32        skippedDraws;
    U32        rebasedDraws;
    U32        lastSkipInfo;
    U32        badPsMeta;
    U64        badPsWords;
    U32        badPsDumpLen;
    U32        badPsZeroLen;
    unsigned char badPsDump[512];
    U32        badTok30001;
    U32        badSubInfo;
    U32        badSubCmdLen;
    unsigned char badSubCmdDump[128];
    struct BigShaderEntry { U32 instID, ksp, bigOff, bytes; U64 hashLo, hashHi; };
    BigShaderEntry parseBigShaders[64];
    U32        bigShaderEntryCount;
    U32        bigShaderUsed;
    unsigned char bigShaderPool[2097152u];
    bool valid;
};

inline void zeroDrawPlanMeta(RenderDrawPlan &dr) {
    auto *base = reinterpret_cast<unsigned char *>(&dr);
    const U32 headBytes = U32(reinterpret_cast<unsigned char *>(&dr.vs[0]) - base);
    const U32 tailOff   = U32(reinterpret_cast<unsigned char *>(&dr.topology) - base);
    __builtin_memset(base, 0, headBytes);
    __builtin_memset(base + tailOff, 0, sizeof(dr) - tailOff);
    dr.vfCompPacking0 = 0xFFFFFFFFu;
}

inline U32 planTileYMipTotalRows(U32 baseH, U32 mipCount, U32 valignCode) {
    const U32 va = (valignCode == 2u) ? 8u : ((valignCode == 3u) ? 16u : 4u);
    if (mipCount <= 1u) return (baseH + 31u) & ~31u;
    const U32 h0 = (baseH + va - 1u) & ~(va - 1u);
    const U32 m1h = (baseH >> 1) ? (baseH >> 1) : 1u;
    const U32 h1 = (m1h + va - 1u) & ~(va - 1u);
    U32 h2Plus = 0u;
    for (U32 m = 2u; m < mipCount && m < 15u; ++m) {
        const U32 hm = (baseH >> m) ? (baseH >> m) : 1u;
        h2Plus += (hm + va - 1u) & ~(va - 1u);
    }
    const U32 total = h0 + ((h1 > h2Plus) ? h1 : h2Plus);
    return (total + 31u) & ~31u;
}

inline U32 planSurfTotalRows(U32 h, U32 surfMeta, U32 qpitch, bool isTileY, bool is3d) {
    if (is3d) {
        const U32 depth = (surfMeta & 0x80000000u) ? (((surfMeta >> 16) & 0x7FFu) + 1u) : 1u;
        const U32 sliceRows = qpitch ? (qpitch * 4u) : h;
        const U32 rows = (depth > 1u) ? ((depth - 1u) * sliceRows + h) : h;
        return isTileY ? ((rows + 31u) & ~31u) : rows;
    }
    if (!isTileY) return h;
    const U32 minLod = (surfMeta & 0x80000000u) ? ((surfMeta >> 4) & 0xFu) : 0u;
    const U32 mips = (surfMeta & 0x80000000u) ? (minLod + (surfMeta & 0xFu) + 1u) : 1u;
    const U32 valign = (surfMeta & 0x80000000u) ? ((surfMeta >> 14) & 3u) : 1u;
    return planTileYMipTotalRows(h, mips, valign);
}

inline void hashShaderBytesFast(const unsigned char *data, U32 bytes, U64 &outLo, U64 &outHi) {
    U64 hLo = 0xcbf29ce484222325ULL ^ U64(bytes);
    U64 hHi = 0x84222325cbf29ce4ULL ^ (U64(bytes) * 0x9e3779b97f4a7c15ULL);
    U32 off = 0u;
    while (off + 8u <= bytes) {
        U64 w = 0ull;
        __builtin_memcpy(&w, data + off, 8u);
        hLo ^= w;
        hLo *= 0x100000001b3ULL;
        hHi ^= w + U64(off);
        hHi *= 0x9e3779b97f4a7c15ULL;
        hHi ^= hHi >> 29;
        off += 8u;
    }
    if (off < bytes) {
        U64 tail = 0ull;
        __builtin_memcpy(&tail, data + off, bytes - off);
        hLo ^= tail;
        hLo *= 0x100000001b3ULL;
        hHi ^= tail + U64(off);
        hHi *= 0x9e3779b97f4a7c15ULL;
        hHi ^= hHi >> 29;
    }
    hLo ^= hLo >> 33;
    hLo *= 0xff51afd7ed558ccdULL;
    hLo ^= hLo >> 33;
    hHi ^= hHi >> 33;
    hHi *= 0xc4ceb9fe1a85ec53ULL;
    hHi ^= hHi >> 33;
    outLo = hLo;
    outHi = hHi;
}

inline bool shaderBytesEqual(const unsigned char *a, const unsigned char *b, U32 bytes) {
    U32 off = 0u;
    while (off + 8u <= bytes) {
        U64 wa = 0ull, wb = 0ull;
        __builtin_memcpy(&wa, a + off, 8u);
        __builtin_memcpy(&wb, b + off, 8u);
        if (wa != wb) return false;
        off += 8u;
    }
    while (off < bytes) {
        if (a[off] != b[off]) return false;
        ++off;
    }
    return true;
}

inline const RenderPlan::BigShaderEntry *findBigShaderByOff(const RenderPlan &plan, U32 bigOff) {
    if (!bigOff) return nullptr;
    for (U32 bi = 0u; bi < plan.bigShaderEntryCount && bi < 64u; ++bi) {
        if (plan.parseBigShaders[bi].bigOff == bigOff) return &plan.parseBigShaders[bi];
    }
    return nullptr;
}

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
    if (fmt == 0x085u || fmt == GenFmtRG32Sint || fmt == GenFmtRG32Uint ||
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
    if (el.format == 0x085u || el.format == GenFmtRG32Sint || el.format == GenFmtRG32Uint) {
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
    if (el.format == 0x084u) {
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

inline bool measureGen11Shader(const unsigned char *inst, U32 instBytes, U32 ksp,
                               U32 maxBytes, U32 &outBytes) {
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
    outBytes = klen;
    return true;
}

inline bool extractGen11Shader(const unsigned char *inst, U32 instBytes, U32 ksp,
                               unsigned char *dst, U32 maxBytes, U32 &outBytes) {
    if (!measureGen11Shader(inst, instBytes, ksp, maxBytes, outBytes)) return false;
    __builtin_memcpy(dst, inst + ksp, outBytes);
    return true;
}

template<class Mapping>
#ifndef _MSC_VER
__attribute__((noinline))
#endif
bool decodeRtEntryHelper(const Storage<Mapping> &pool, const unsigned char *entries, U32 batchRef,
                         U32 batchID, U32 psBtOff,
                         U32 rslot, U32 rpSurfOff, U32 btIdx,
                         const unsigned char *rtSurf, U32 rtSurfBytes,
                         U32 rtInstID, U32 rtDynID, U32 rtSurfID,
                         bool allowLargeColor, bool hasStencil,
                         U32 &outID, ResourceMeta &outMeta, U32 &outBaseOff, bool &outIsHeap,
                         U32 *outErrDetail) {
    outID = 0u; outMeta = {}; outBaseOff = 0u; outIsHeap = false;
    const U32 rtID = resRefID(entries, rslot);
    const U32 rAcc = resRefFlags(entries, rslot);
    const U32 rSz  = resRefSize(entries, rslot);
    if (!rtID || rtID == resRefID(entries, batchRef)) {
        if (outErrDetail) *outErrDetail = 0x10000u | (rtID & 0xFFFFu);
        return false;
    }
    if ((rAcc & 0x03u) != 0x03u) {
        if (outErrDetail) *outErrDetail = 0x20000u | (rAcc & 0xFFFFu);
        return false;
    }
    U32 rtSsOff = ~0u;
    if (rtSurf) {
        if (rpSurfOff && (rpSurfOff & 63u) == 0u && U64(rpSurfOff) + 64u <= rtSurfBytes)
            rtSsOff = rpSurfOff;
        else if (U64(psBtOff) + (btIdx + 1u) * 4u <= rtSurfBytes) {
            const U32 candSs = readWord(rtSurf + psBtOff + btIdx * 4u);
            if ((candSs & 63u) == 0u && U64(candSs) + 64u <= rtSurfBytes) rtSsOff = candSs;
        }
    }
    ResourceMeta m = pool.metaOf(rtID);
    U32 baseOff = 0u;
    bool isHeap = false;
    const U32 maxRtW = allowLargeColor ? 4096u : 2048u;
    const U32 maxRtH = allowLargeColor ? 4096u : 2048u;
    // Up to 2048 square, high auxiliary pages leave all 19 MiB before
    // vertex DATA available to RT0. Larger dimensions keep the old layout.
    const U64 maxRtBytes=btIdx==0u ? 0x1300000ull : 0x1400000ull;
    auto fitsStencil = [&](U32 w, U32 h, U32 arenaPitch, U32 rows) -> bool {
        if (w<=2048u && h<=2048u) return true;
        if (U64(rows)*arenaPitch>0x1080000ull) return false;
        if (!hasStencil || !allowLargeColor) return true;
        const U64 baseEnd = (U64(rows) * arenaPitch + 4095ull) & ~4095ull;
        const U64 sBytes = U64((w + 127u) & ~127u) * U64((h + 31u) & ~31u);
        return baseEnd <= 0x1300000ull && sBytes <= 0x1300000ull - baseEnd;
    };
    if (m.transferable && m.width && m.height) {
        if (rtSurf && rtSsOff != ~0u) {
            const U32 vdw0 = readWord(rtSurf + rtSsOff + 0u);
            const U32 vdw5 = readWord(rtSurf + rtSsOff + 20u);
            if (!singleLayerOffset(rtSurf+rtSsOff,m,baseOff)) {
                if (outErrDetail) *outErrDetail=0x60003u;
                return false;
            }
            const U32 vFmt = (vdw0 >> 18) & 0x1FFu;
            if ((vdw0 >> 29) == 1u && formatBpp(vFmt) == m.bpp &&
                isRenderSurfaceFormatSupported(vFmt, m.bpp))
                m.genFormat = vFmt;
            if (m.isTileY && (vdw0 >> 29) == 1u) {
                const U32 lod = vdw5 & 0xFu;
                const U32 mipTail = (vdw5 >> 8) & 0xFu;
                const U32 halignRaw = (vdw0 >> 14) & 3u;
                const U32 valignRaw = (vdw0 >> 16) & 3u;
                const U32 halign = halignRaw ? halignRaw : 1u;
                const U32 valign = valignRaw ? valignRaw : 1u;
                U32 mipsM1 = (m.mips > 1u && m.mips <= 15u) ? (m.mips - 1u) : lod;
                if (mipsM1 < lod) mipsM1 = lod;
                if (mipsM1 > 14u) mipsM1 = 14u;
                if (lod <= 14u) {
                    const U32 chkRows = planTileYMipTotalRows(m.height, mipsM1 + 1u, valign);
                    if (U64(chkRows) * m.pitch > m.length - baseOff || U64(chkRows) * m.pitch > maxRtBytes)
                        mipsM1 = lod;
                    m.surfMeta = 0x80000000u | (mipsM1 << 16) | (valign << 14) | (halign << 12) | (mipTail << 8) | lod;
                }
            }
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
            const U32 dw5 = readWord(rtSurf + rtSsOff + 20u);
            const U32 ssOffLo = readWord(rtSurf + rtSsOff + 32u);
            const U32 ssOffHi = readWord(rtSurf + rtSsOff + 36u);
            const U32 sW = (dw2 & 0x3FFFu) + 1u;
            const U32 sH = ((dw2 >> 16) & 0x3FFFu) + 1u;
            const U32 sPitch = (dw3 & 0x3FFFFu) + 1u;
            const U32 sBpp = formatBpp(sFmt);
            const bool isTy = (sTile == 3u);
            const U64 fullOff = U64(ssOffLo);
            const U32 sLod = isTy ? (dw5 & 0xFu) : 0u;
            const U32 sMipTail = isTy ? ((dw5 >> 8) & 0xFu) : 1u;
            const U32 sHalign = ((dw0 >> 14) & 3u) ? ((dw0 >> 14) & 3u) : 1u;
            const U32 sValign = ((dw0 >> 16) & 3u) ? ((dw0 >> 16) & 3u) : 1u;
            const U32 effArenaPitch = isTy ? sPitch
                : ((btIdx == 0u && sW <= 1920u && U64(sW) * sBpp <= 7680u)
                    ? 7680u : U32((U64(sW) * sBpp + 127u) & ~127u));
            const U32 effRows = isTy ? planTileYMipTotalRows(sH, sLod + 1u, sValign) : sH;
            if (st == 1u && (sTile == 0u || isTy) && ssOffHi == 0u && fullOff <= 0xFFFFFFFFull &&
                sBpp && isRenderSurfaceFormatSupported(sFmt, sBpp) && sLod <= 14u &&
                sW <= maxRtW && sH <= maxRtH && effArenaPitch <= 16384u &&
                U64(effRows) * effArenaPitch <= maxRtBytes && fitsStencil(sW, sH, effArenaPitch, effRows) &&
                sPitch >= U64(sW) * sBpp && sPitch <= MaxTexturePitch &&
                (!isTy || ((sPitch & 127u) == 0u && (fullOff & 4095u) == 0u))) {
                const U64 needed = U64(effRows) * sPitch;
                if (fullOff <= backingLen && needed <= backingLen - fullOff) {
                    const U32 sMeta = isTy
                        ? (0x80000000u | (sLod << 16) | (sValign << 14) | (sHalign << 12) | (sMipTail << 8) | sLod)
                        : 0u;
                    m = {backingLen, sW, sH, sPitch, sBpp, sFmt, true, false, isTy, sLod + 1u, 1u, sMeta};
                    baseOff = U32(fullOff);
                    isHeap = true;
                }
            }
        }
    }
    if (!m.transferable || !m.width || !m.height) {
        if (outErrDetail) *outErrDetail = 0x30000u | ((m.transferable ? 1u : 0u) << 8) | (m.bpp & 0xFFu);
        return false;
    }
    if (m.width > maxRtW || m.height > maxRtH) {
        if (outErrDetail) *outErrDetail = 0x70000u | ((m.width & 0xFF0u) << 4) | ((m.height & 0xFF0u) >> 4);
        return false;
    }
    const bool mMetaOk = m.isTileY && ((m.surfMeta & 0x80000000u) != 0u);
    const U32 mLod = mMetaOk ? (m.surfMeta & 0xFu) : 0u;
    const U32 mMipsM1 = mMetaOk ? ((m.surfMeta >> 16) & 0xFu) : 0u;
    const U32 mValign = mMetaOk ? ((m.surfMeta >> 14) & 3u) : 1u;
    const U32 mTotalMips = (mMipsM1 + 1u > mLod + 1u) ? (mMipsM1 + 1u) : (mLod + 1u);
    const U32 mArenaPitch = m.isTileY
        ? m.pitch
        : ((btIdx == 0u && m.width <= 1920u && U64(m.width) * m.bpp <= 7680u)
            ? 7680u : U32((U64(m.width) * m.bpp + 127u) & ~127u));
    const U32 mArenaRows = m.isTileY ? planTileYMipTotalRows(m.height, mTotalMips, mValign) : m.height;
    if (!isRenderSurfaceFormatSupported(m.genFormat, m.bpp) ||
        mArenaPitch > 16384u || U64(mArenaRows) * mArenaPitch > maxRtBytes ||
        !fitsStencil(m.width, m.height, mArenaPitch, mArenaRows) ||
        U64(m.width) * m.bpp > m.pitch) {
        if (outErrDetail) *outErrDetail = 0x40000u | ((m.genFormat & 0x1FFu) << 7) | (m.bpp & 0x7Fu);
        return false;
    }
    if (!matchesResourceBytes(m,rSz)) {
        if (outErrDetail) *outErrDetail = 0x50000u | ((m.width & 0xFFu) << 8) | (m.bpp & 0xFFu);
        return false;
    }
    if (m.isTileY) {
        if (packedTileLayer(m,baseOff) ? !tileLayerFits(m,baseOff) :
            ((m.pitch & 127u) || baseOff > m.length || U64(mArenaRows) * m.pitch > m.length - baseOff)) {
            if (outErrDetail) *outErrDetail = 0x60001u;
            return false;
        }
    } else {
        if (baseOff > m.length || U64(m.height) * m.pitch > m.length - baseOff) {
            if (outErrDetail) *outErrDetail = 0x60002u;
            return false;
        }
    }
    outID = rtID; outMeta = m; outBaseOff = baseOff; outIsHeap = isHeap;
    return true;
}

template<class Mapping>
#ifndef _MSC_VER
__attribute__((noinline))
#endif
bool readPushConstantsHelper(const Storage<Mapping> &pool, const unsigned char *entries, U32 groupCount,
                             const unsigned char *pkt, U32 maxGrfs, U32 *dstWords, U32 &outGrfs,
                             U32 *outErr = nullptr) {
    outGrfs = 0;
    if (outErr) *outErr = 0u;
    __builtin_memset(dstWords, 0, maxGrfs * 32u);
    const U32 dw1 = readWord(pkt + 4), dw2 = readWord(pkt + 8);
    const U32 lens[4] = {dw1 & 0xFFFFu, dw1 >> 16, dw2 & 0xFFFFu, dw2 >> 16};
    U32 grfCursor = 0;
    for (U32 k = 0; k < 4u; ++k) {
        if (!lens[k]) continue;
        if (grfCursor + lens[k] > maxGrfs) {
            if (outErr) *outErr = 0x10000u | ((k & 3u) << 12) | ((grfCursor + lens[k]) & 0xFFFu);
            return false;
        }
        const U64 va = U64(readWord(pkt + 12 + k * 8)) | (U64(readWord(pkt + 16 + k * 8)) << 32);
        const U32 copyBytes = lens[k] * 32u;
        bool found = false;
        for (U32 g = 0; g < groupCount && !found; ++g) {
            const U32 lanes = resGroupLaneCount(entries, g);
            for (U32 lane = 0; lane < lanes; ++lane) {
                const U32 id = resRefID(entries, (g << 3) | lane);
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
        if (!found) {
            if (outErr) *outErr = 0x20000u | ((k & 3u) << 12) | (lens[k] & 0xFFFu);
            return false;
        }
        grfCursor += lens[k];
    }
    outGrfs = grfCursor;
    return true;
}

#ifndef _MSC_VER
__attribute__((noinline))
#endif
static inline void recordPendingClearSlot(RenderPlan::PendingClearEntry *pendClears,
                                   U32 cid, U32 coff, bool cheap, const ResourceMeta &cmeta,
                                   U32 cbgra, U32 r0, U32 g0, U32 b0, U32 a0, U32 cdz) {
    U32 slot = 0u;
    bool found = false;
    const U32 clod = (cmeta.surfMeta & 0x80000000u) ? (cmeta.surfMeta & 0xFu) : 0u;
    for (U32 k = 0u; k < 4u; ++k) {
        const U32 elod = (pendClears[k].meta.surfMeta & 0x80000000u) ? (pendClears[k].meta.surfMeta & 0xFu) : 0u;
        if (pendClears[k].valid && pendClears[k].rtID == cid && pendClears[k].rtOff == coff && elod == clod) {
            slot = k; found = true; break;
        }
    }
    if (!found) {
        for (U32 k = 0u; k < 4u; ++k) {
            if (!pendClears[k].valid) { slot = k; found = true; break; }
        }
    }
    auto &e = pendClears[slot];
    e.valid = true; e.rtID = cid; e.rtOff = coff; e.isHeap = cheap; e.meta = cmeta;
    e.bgra = cbgra; e.depthBits = cdz;
    e.rgbaBits[0] = r0; e.rgbaBits[1] = g0; e.rgbaBits[2] = b0; e.rgbaBits[3] = a0;
}

template<class Mapping>
#ifndef _MSC_VER
__attribute__((noinline))
#endif
bool resolveRtByBtiHelper(const Storage<Mapping> &pool, const unsigned char *entries,
                          U32 batchRef, U32 batchID, U32 psBtOff, U32 drawDw,
                          const RenderPlan::RtReloc *rtRelocs, U32 rtRelocCount,
                          const unsigned char *rtSurf, U32 rtSurfBytes,
                          U32 rtInstID, U32 rtDynID, U32 rtSurfID,
                          bool subHasDepth, bool subHasStencil, U32 prevDrawRtID,
                          ResourceMeta &candMeta, ResourceMeta &partnerMeta,
                          U32 &outRtID, ResourceMeta &outMeta, U32 &outBaseOff, bool &outIsHeap,
                          bool &outHasRt1, U32 &outRt1ID, ResourceMeta &outRt1Meta,
                          U32 &outRt1Off, bool &outRt1IsHeap,
                          U32 *outRt0SurfOff, U32 *outRt1SurfOff, bool *outPromotedRt1,
                          bool &outHandled, U32 *outErrDet) {
    outHandled = false;
    if (outPromotedRt1) *outPromotedRt1 = false;
    if (!rtSurf || !rtRelocCount || U64(psBtOff) + 8u > rtSurfBytes) return true;
    auto valid2dSs = [&](U32 ss) -> bool {
        return ss != 0u && (ss & 63u) == 0u && U64(ss) + 64u <= rtSurfBytes &&
               ((readWord(rtSurf + ss) >> 29) == 1u);
    };
    auto findReloc = [&](U32 ss) -> const RenderPlan::RtReloc * {
        if (!valid2dSs(ss)) return nullptr;
        const RenderPlan::RtReloc *best = nullptr;
        for (U32 i = 0u; i < rtRelocCount; ++i)
            if (rtRelocs[i].batchDw <= drawDw && rtRelocs[i].surfOff == ss) best = &rtRelocs[i];
        return best;
    };
    const U32 bti0Ss = readWord(rtSurf + psBtOff + 0u);
    const U32 bti1Ss = readWord(rtSurf + psBtOff + 4u);
    const RenderPlan::RtReloc *rel0 = findReloc(bti0Ss);
    const RenderPlan::RtReloc *rel1 = findReloc(bti1Ss);
    if (!rel0 && !rel1) return true;
    outHandled = true;
    if (rel0) {
        const bool hasCand1 = (!subHasDepth && rel1 && rel1->surfOff != rel0->surfOff);
        const bool allowLargeColor = !subHasDepth && !hasCand1;
        if (!decodeRtEntryHelper(pool, entries, batchRef, batchID, psBtOff,
                                 rel0->slot, rel0->surfOff, 0u, rtSurf, rtSurfBytes,
                                 rtInstID, rtDynID, rtSurfID, allowLargeColor, subHasStencil,
                                 outRtID, outMeta, outBaseOff, outIsHeap, outErrDet))
            return false;
        if (outRt0SurfOff) *outRt0SurfOff = rel0->surfOff;
        if (hasCand1) {
            U32 cId = 0u, cOff = 0u;
            bool cHeap = false;
            candMeta = {};
            if (decodeRtEntryHelper(pool, entries, batchRef, batchID, psBtOff,
                                    rel1->slot, rel1->surfOff, 1u, rtSurf, rtSurfBytes,
                                    rtInstID, rtDynID, rtSurfID, false, false,
                                    cId, candMeta, cOff, cHeap, nullptr) &&
                candMeta.width == outMeta.width && candMeta.height == outMeta.height &&
                !(cId == outRtID && cOff == outBaseOff)) {
                outHasRt1 = true;
                outRt1ID = cId; outRt1Meta = candMeta; outRt1Off = cOff; outRt1IsHeap = cHeap;
                if (outRt1SurfOff) *outRt1SurfOff = rel1->surfOff;
            }
        }
        return true;
    }
    // BTI 0 is NULL/unbound and BTI 1 is a valid RT (e.g. RenderBox RT1-only clip/mask draw):
    U32 cId = 0u, cOff = 0u;
    bool cHeap = false;
    candMeta = {};
    if (!decodeRtEntryHelper(pool, entries, batchRef, batchID, psBtOff,
                             rel1->slot, rel1->surfOff, 1u, rtSurf, rtSurfBytes,
                             rtInstID, rtDynID, rtSurfID, false, false,
                             cId, candMeta, cOff, cHeap, outErrDet))
        return false;
    if (!subHasDepth) {
        // Pair with a matching-size partner RT0 from this sub (preferring prevDrawRtID, then earlier, then later relocs)
        // so RT1-only clip draws stay in the exact same Stage 4 pass as RT0+RT1 draws!
        for (U32 pass = 0u; pass < 3u; ++pass) {
            for (U32 i = 0u; i < rtRelocCount; ++i) {
                const auto &rr = rtRelocs[i];
                if (rr.surfOff == rel1->surfOff) continue;
                if (pass == 1u && rr.batchDw > drawDw) continue;
                if (pass == 2u && rr.batchDw <= drawDw) continue;
                U32 pId = 0u, pOff = 0u;
                bool pHeap = false;
                partnerMeta = {};
                if (!decodeRtEntryHelper(pool, entries, batchRef, batchID, psBtOff,
                                         rr.slot, rr.surfOff, 0u, rtSurf, rtSurfBytes,
                                         rtInstID, rtDynID, rtSurfID, false, false,
                                         pId, partnerMeta, pOff, pHeap, nullptr))
                    continue;
                if (pId == cId && pOff == cOff) continue;
                if (pass == 0u && (!prevDrawRtID || pId != prevDrawRtID)) continue;
                if (partnerMeta.width == candMeta.width && partnerMeta.height == candMeta.height) {
                    outRtID = pId; outMeta = partnerMeta; outBaseOff = pOff; outIsHeap = pHeap;
                    outHasRt1 = true;
                    outRt1ID = cId; outRt1Meta = candMeta; outRt1Off = cOff; outRt1IsHeap = cHeap;
                    if (outRt0SurfOff) *outRt0SurfOff = rr.surfOff;
                    if (outRt1SurfOff) *outRt1SurfOff = rel1->surfOff;
                    return true;
                }
            }
        }
    }
    outRtID = cId; outMeta = candMeta; outBaseOff = cOff; outIsHeap = cHeap;
    if (outRt0SurfOff) *outRt0SurfOff = rel1->surfOff;
    if (outPromotedRt1) *outPromotedRt1 = true;
    return true;
}

#ifndef _MSC_VER
__attribute__((noinline))
#endif
inline bool parseClearVertsHelper(const unsigned char *v, U32 avail, U32 curVbStride,
                                  float maxClrW, float maxClrH,
                                  bool &outHasColor, U32 outRgbaBits[4],
                                  U32 &outDepthBits, U32 &outBgra) {
    outHasColor = false;
    if (curVbStride != 16u && avail >= 96u) {
        const float x0 = readFloat(v + 64), y0 = readFloat(v + 68);
        const float x1 = readFloat(v + 0),  y1 = readFloat(v + 4);
        const float cz = readFloat(v + 8);
        if (x0 >= 0.0f && y0 >= 0.0f && x1 > x0 && y1 > y0 && x1 <= maxClrW && y1 <= maxClrH &&
            cz >= 0.0f && cz <= 1.0f) {
            const float expPos[3][4] = {{x1, y1, cz, 1.0f}, {x0, y1, cz, 1.0f}, {x0, y0, cz, 1.0f}};
            bool posOk = true;
            for (U32 vi = 0; vi < 3u && posOk; ++vi)
                for (U32 c = 0; c < 4u; ++c)
                    if (readFloat(v + vi * 32u + c * 4u) != expPos[vi][c]) posOk = false;
            const float r = readFloat(v + 16), g = readFloat(v + 20), bl = readFloat(v + 24), a = readFloat(v + 28);
            if (posOk && isFiniteFloat(r) && isFiniteFloat(g) && isFiniteFloat(bl) && isFiniteFloat(a)) {
                outHasColor = true;
                outBgra = packClearPixel(r, g, bl, a, GenFmtBGRA8Unorm);
                outRgbaBits[0] = readWord(v + 16); outRgbaBits[1] = readWord(v + 20);
                outRgbaBits[2] = readWord(v + 24); outRgbaBits[3] = readWord(v + 28);
                outDepthBits = readWord(v + 8);
                return true;
            }
        }
    }
    if (avail >= 48u) {
        const float x0 = readFloat(v + 32), y0 = readFloat(v + 36);
        const float x1 = readFloat(v + 0),  y1 = readFloat(v + 4);
        const float cz = readFloat(v + 8);
        if (x0 >= 0.0f && y0 >= 0.0f && x1 > x0 && y1 > y0 && x1 <= maxClrW && y1 <= maxClrH &&
            cz >= 0.0f && cz <= 1.0f) {
            const float expPos[3][4] = {{x1, y1, cz, 1.0f}, {x0, y1, cz, 1.0f}, {x0, y0, cz, 1.0f}};
            bool posOk = true;
            for (U32 vi = 0; vi < 3u && posOk; ++vi)
                for (U32 c = 0; c < 4u; ++c)
                    if (readFloat(v + vi * 16u + c * 4u) != expPos[vi][c]) posOk = false;
            if (posOk) {
                outDepthBits = readWord(v + 8);
                return true;
            }
        }
    }
    return false;
}

template<class Mapping>
#ifndef _MSC_VER
__attribute__((noinline))
#endif
inline bool scanA64ConstsHelper(const Storage<Mapping> &pool, const unsigned char *entries, U32 groupCount,
                                const U32 *words, U32 grfs,
                                U32 *outID, U32 *outOff, U32 *outBytes, U32 *outQ, U32 &outCnt) {
    for (U32 q = 0; q < grfs * 4u; ++q) {
        const U64 v64 = U64(words[q * 2u]) | (U64(words[q * 2u + 1u]) << 32);
        if (v64 < ScratchVA + Page || v64 >= ScratchVA + ClientVaBytes) continue;
        bool matchedA64 = false;
        for (U32 g = 0; g < groupCount && !matchedA64; ++g) {
            const U32 lanes = resGroupLaneCount(entries, g);
            for (U32 lane = 0; lane < lanes; ++lane) {
                const U32 bid = resRefID(entries, (g << 3) | lane);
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
}

#ifndef _MSC_VER
__attribute__((noinline))
#endif
inline bool extractRenderShaderHelper(RenderPlan &out, const unsigned char *inst, U32 instBytes,
                                      U32 instID, U32 ksp, unsigned char *smallDst,
                                      U32 &outBytes, U32 &outBigOff) {
    // Fast path: reuse already-cached big shader for identical (instID, ksp) without re-scanning 8 KiB!
    for (U32 bi = 0u; bi < out.bigShaderEntryCount && bi < 64u; ++bi) {
        const auto &be = out.parseBigShaders[bi];
        if (be.instID == instID && be.ksp == ksp) {
            outBigOff = be.bigOff;
            outBytes  = be.bytes;
            return true;
        }
    }
    if (extractGen11Shader(inst, instBytes, ksp, smallDst, RenderDrawPlan::MaxShaderBytes, outBytes)) {
        outBigOff = 0u;
        return true;
    }
    U32 klen = 0u;
    if (!measureGen11Shader(inst, instBytes, ksp, 655360u, klen) ||
        klen <= RenderDrawPlan::MaxShaderBytes)
        return false;
    U64 hLo = 0ull, hHi = 0ull;
    hashShaderBytesFast(inst + ksp, klen, hLo, hHi);
    // Cross-instID deduplication: identical big shader bytes in another instID heap reuse the same pool slice!
    for (U32 bi = 0u; bi < out.bigShaderEntryCount && bi < 64u; ++bi) {
        const auto &be = out.parseBigShaders[bi];
        if (be.bytes == klen && be.hashLo == hLo && be.hashHi == hHi &&
            be.bigOff && (be.bigOff - 1u) + klen <= sizeof(out.bigShaderPool) &&
            shaderBytesEqual(out.bigShaderPool + (be.bigOff - 1u), inst + ksp, klen)) {
            outBigOff = be.bigOff;
            outBytes  = klen;
            if (out.bigShaderEntryCount < 64u)
                out.parseBigShaders[out.bigShaderEntryCount++] = {instID, ksp, be.bigOff, klen, hLo, hHi};
            return true;
        }
    }
    const U32 rem = (out.bigShaderUsed <= sizeof(out.bigShaderPool))
        ? (U32(sizeof(out.bigShaderPool)) - out.bigShaderUsed) : 0u;
    if (klen > rem) return false;
    __builtin_memcpy(out.bigShaderPool + out.bigShaderUsed, inst + ksp, klen);
    outBigOff = out.bigShaderUsed + 1u;
    outBytes  = klen;
    if (out.bigShaderEntryCount < 64u)
        out.parseBigShaders[out.bigShaderEntryCount++] = {instID, ksp, outBigOff, klen, hLo, hHi};
    out.bigShaderUsed = (out.bigShaderUsed + klen + 15u) & ~15u;
    return true;
}

#ifndef _MSC_VER
__attribute__((noinline))
#endif
inline U32 recordBadPsDiagHelper(RenderPlan &out, const unsigned char *inst, U32 instBytes,
                                 bool vsOk, U32 vsKsp, U32 psKsp, U32 psKsp2, U32 psDw6Raw) {
    const U32 badKsp = vsOk ? psKsp : vsKsp;
    const U32 diag = ((vsOk ? 1u : 0u) << 28) |
                     ((badKsp >= instBytes ? 1u : 0u) << 27) |
                     (((instBytes >> 12) & 0x7Fu) << 20) |
                     (badKsp & 0xFFFFFu);
    out.badPsMeta = ((psDw6Raw & 0xFFu) << 24) | (psKsp2 & 0xFFFFFFu);
    if (U64(badKsp) + 8u <= instBytes) {
        out.badPsWords = U64(readWord(inst + badKsp)) | (U64(readWord(inst + badKsp + 4u)) << 32);
        const U32 avail = instBytes - badKsp;
        out.badPsDumpLen = (avail < sizeof(out.badPsDump)) ? avail : U32(sizeof(out.badPsDump));
        __builtin_memcpy(out.badPsDump, inst + badKsp, out.badPsDumpLen);
        U32 el = 0u, foundAt = 0u;
        while (badKsp + el + 8u <= instBytes && el < 524288u) {
            const U32 w0 = readWord(inst + badKsp + el);
            if ((w0 >> 29) & 1u) { el += 8u; continue; }
            if (badKsp + el + 16u > instBytes) break;
            if (isGen11Eot(inst + badKsp + el)) { foundAt = el + 16u; break; }
            el += 16u;
        }
        out.badPsZeroLen = foundAt ? (0x80000000u | foundAt)
                                   : (((out.bigShaderUsed >> 10) << 16) | (out.drawCount & 0xFFFFu));
    }
    return diag;
}

template<class Mapping>
#ifndef _MSC_VER
__attribute__((noinline))
#endif
inline bool checkMixedComputeSubHelper(const Storage<Mapping> &pool, const unsigned char *entries, U32 groupCount,
                                       const unsigned char *cmd, U32 end, U32 sub, RenderPlan &out) {
    const U32 cbRef = readWord(cmd + 12u), cbBase = readWord(cmd + 16u);
    U32 cbLenDw = 0u;
    for (U32 tp = 28u; tp + 8u <= end; ) {
        const U32 tk = readWord(cmd + tp), tsz = readWord(cmd + tp + 4u);
        if (tsz < 12u || tsz > end-tp || (tsz % 4)) break;
        if (tk == 0x40001u && tsz >= 28u) { cbLenDw = readWord(cmd + tp + 12u); break; }
        tp += tsz;
    }
    const U32 cbId = validResRef(entries, groupCount, cbRef) ? resRefID(entries, cbRef) : 0u;
    U32 cbBytes = 0u;
    const unsigned char *cbPtr = cbId ? pool.driverBytesOf(cbId, cbBytes) : nullptr;
    if (cbPtr && cbBase < cbBytes && cbLenDw) {
        const U32 cLim = (U64(cbBase) + U64(cbLenDw) * 4u <= cbBytes) ? (cbLenDw * 4u) : (cbBytes - cbBase);
        for (U32 co = 0u; co + 4u <= cLim; co += 4u)
            if ((readWord(cbPtr + cbBase + co) >> 16) == 0x7105u) {
                out.badSubInfo = ((sub & 0xFFu) << 24) | ((cbLenDw & 0xFFFu) << 12) | (end & 0xFFFu);
                const U32 dLen = (end < sizeof(out.badSubCmdDump)) ? end : U32(sizeof(out.badSubCmdDump));
                if (dLen) { __builtin_memcpy(out.badSubCmdDump, cmd, dLen); out.badSubCmdLen = dLen; }
                return false;
            }
    }
    return true;
}

#ifndef _MSC_VER
__attribute__((noinline))
#endif
inline void populateDrawDynStateHelper(RenderDrawPlan &dr, const unsigned char *dyn, U32 dynBytes,
                                       U32 blendStateOff, U32 ccStateOff, U32 sfClipVpOff, U32 ccVpOff,
                                       U32 scissorOff, bool curScissorEn, bool hasRt1, bool promotedRt1,
                                       U32 rtW, U32 rtH) {
    if (dyn && U64(blendStateOff) + (promotedRt1 ? 20u : 12u) <= dynBytes) {
        const U32 bdw0 = readWord(dyn + blendStateOff + 0u);
        const U32 bdw1 = readWord(dyn + blendStateOff + (promotedRt1 ? 12u : 4u));
        dr.colorWriteDisableMask = bdw1 & 0xFu;
        const U32 cop = (bdw1 >> 18) & 7u, aop = (bdw1 >> 5) & 7u;
        dr.colorBlendOp = (cop <= 4u) ? cop : 0u;
        dr.alphaBlendOp = (aop <= 4u) ? aop : 0u;
        const bool bIndep = ((bdw0 >> 30) & 1u) != 0u;
        dr.blendEnable = ((bdw1 >> 31) & 1u) != 0u;
        if (dr.blendEnable) {
            dr.srcColorFactor = (bdw1 >> 26) & 0x1Fu;
            dr.dstColorFactor = (bdw1 >> 21) & 0x1Fu;
            const U32 bSa = (bdw1 >> 13) & 0x1Fu, bDa = (bdw1 >> 8) & 0x1Fu;
            dr.srcAlphaFactor = bIndep ? bSa : dr.srcColorFactor;
            dr.dstAlphaFactor = bIndep ? bDa : dr.dstColorFactor;
        }
        if (hasRt1 && U64(blendStateOff) + 20u <= dynBytes) {
            const U32 b1dw0 = readWord(dyn + blendStateOff + 12u);
            dr.rt1ColorWriteDisableMask = b1dw0 & 0xFu;
            dr.rt1BlendEnable = ((b1dw0 >> 31) & 1u) != 0u;
            if (dr.rt1BlendEnable) {
                dr.rt1SrcColorFactor = (b1dw0 >> 26) & 0x1Fu;
                dr.rt1DstColorFactor = (b1dw0 >> 21) & 0x1Fu;
                const U32 cop1 = (b1dw0 >> 18) & 7u, aop1 = (b1dw0 >> 5) & 7u;
                dr.rt1ColorBlendOp = (cop1 <= 4u) ? cop1 : 0u;
                dr.rt1AlphaBlendOp = (aop1 <= 4u) ? aop1 : 0u;
                const U32 bSa1 = (b1dw0 >> 13) & 0x1Fu, bDa1 = (b1dw0 >> 8) & 0x1Fu;
                dr.rt1SrcAlphaFactor = bIndep ? bSa1 : dr.rt1SrcColorFactor;
                dr.rt1DstAlphaFactor = bIndep ? bDa1 : dr.rt1DstColorFactor;
            }
        }
    }
    if (dyn && U64(ccStateOff) + 24u <= dynBytes) {
        for (U32 ci = 0u; ci < 4u; ++ci) {
            const float bc = readFloat(dyn + ccStateOff + 8u + ci * 4u);
            dr.blendConstRgbaBits[ci] = isFiniteFloat(bc) ? readWord(dyn + ccStateOff + 8u + ci * 4u) : 0u;
        }
    }
    dr.vpMinDepthBits = 0u;
    dr.vpMaxDepthBits = 0x3f800000u;
    dr.vpScaleZBits   = 0x3f800000u;
    dr.vpTransZBits   = 0u;
    if (dyn && U64(sfClipVpOff) + 64u <= dynBytes) {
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
            if (U64(ccVpOff) + 8u <= dynBytes) {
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
                 U32(ox) < rtW && U32(vw) <= rtW - U32(ox) &&
                 U32(oy) < rtH && U32(vh) <= rtH - U32(oy) &&
                 nearEq(fOx, float(ox)) && nearEq(fOy, float(oy)) &&
                 nearEq(fVw, float(vw)) && nearEq(fVh, float(vh)));
            if (exactIntTopDown) {
                if (U32(ox) != 0u || U32(oy) != 0u ||
                    U32(vw) != rtW || U32(vh) != rtH ||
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
    if (curScissorEn && dyn && U64(scissorOff) + 8u <= dynBytes) {
        const U32 s0 = readWord(dyn + scissorOff + 0u);
        const U32 s1 = readWord(dyn + scissorOff + 4u);
        const U32 minX = s0 & 0xFFFFu, minY = s0 >> 16;
        U32 maxX = s1 & 0xFFFFu, maxY = s1 >> 16;
        if (maxX >= rtW)  maxX = rtW - 1u;
        if (maxY >= rtH)  maxY = rtH - 1u;
        if (minX <= maxX && minY <= maxY &&
            (minX > 0u || minY > 0u || maxX + 1u < rtW || maxY + 1u < rtH)) {
            dr.scissorEnable = true;
            dr.scissorMinX   = minX;
            dr.scissorMinY   = minY;
            dr.scissorMaxX   = maxX;
            dr.scissorMaxY   = maxY;
        }
    }
}

#ifndef _MSC_VER
__attribute__((noinline))
#endif
inline void populatePsSamplersHelper(RenderDrawPlan &dr, const unsigned char *dyn, U32 dynBytes,
                                     U32 psSamplerOff, U32 psSamplerCountEnc) {
    if ((!dr.psTexID && psSamplerCountEnc <= 1u) || !dyn || psSamplerOff >= dynBytes) return;
    const U32 available=(dynBytes-psSamplerOff)/16u;
    if (dr.psTexID) {
        // Capture standalone SAMPLER_STATE[1..3] overrides for legacy 4-sampler path
        for (U32 et = dr.psExtraTexCount; et < 3u && 1u+et<available; ++et) {
            const U32 sOff = psSamplerOff + (1u + et) * 16u;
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
    // Wave 117/119/135: Bound raw sampler scan by 3DSTATE_PS DW3[29:27] SamplerCount (maxSamp = enc * 4, clamped to 16)
    // so we NEVER read unrelated dyn heap bytes past Apple's real sampler table!
    // Wave 135: Also preserve raw SAMPLER_STATE[0..3] when <=4 samplers use mip filtering, non-zero Min/MaxLOD/compare,
    // LOD bias / base mip level, or when any bound texture is mipmapped or 3D (e.g. Liquid Glass sample_l/sample_b & Maps mips!).
    const U32 maxSamp = (psSamplerCountEnc >= 4u) ? 16u : (psSamplerCountEnc ? (psSamplerCountEnc * 4u) : (dr.psTexID ? 4u : 0u));
    if (!maxSamp) return;
    bool needRawSmall = false;
    if (dr.psTexID) {
        if ((dr.psTexSurfMeta & 0x800000FFu) > 0x80000000u || (dr.samplerFlags & 0x800u) != 0u) needRawSmall = true;
        for (U32 et = 0u; et < dr.psExtraTexCount && et < 15u && !needRawSmall; ++et) {
            if ((dr.psExtraTex[et].surfMeta & 0x800000FFu) > 0x80000000u ||
                (dr.psExtraTex[et].samplerFlags & 0x800u) != 0u)
                needRawSmall = true;
        }
    }
    U32 maxValid = 0u;
    for (U32 si = 0u; si < maxSamp && si<available; ++si) {
        const U32 sOff = psSamplerOff + si * 16u;
        const U32 sm0 = readWord(dyn + sOff + 0u);
        const U32 sm1 = readWord(dyn + sOff + 4u);
        const U32 sm3 = readWord(dyn + sOff + 12u);
        // Valid Gen11/12 SAMPLER_STATE has SamplerDisable(bit 31)==0 and non-zero DW0/DW3
        // (when psSamplerCountEnc==0 no-prefetch mode, also require LodPreClampMode DW0[28:27] >= 1).
        const bool validEntry = ((sm0 & (1u << 31)) == 0u) && (sm0 != 0u || sm1 != 0u || sm3 != 0u) &&
                                (psSamplerCountEnc > 0u || ((sm0 >> 27) & 3u) >= 1u);
        if (validEntry) {
            maxValid = si + 1u;
            if (((sm0 >> 20) & 3u) != 0u || sm1 != 0u || (sm0 & 0x07C03FFEu) != 0u)
                needRawSmall = true;
        }
    }
    if (maxValid > 4u || (needRawSmall && maxValid > 0u)) {
        dr.psSamplerRawCount = maxValid;
        for (U32 si = 0u; si < maxValid; ++si) {
            const U32 sOff = psSamplerOff + si * 16u;
            dr.psSamplerRaw[si][0] = readWord(dyn + sOff + 0u);
            dr.psSamplerRaw[si][1] = readWord(dyn + sOff + 4u);
            dr.psSamplerRaw[si][2] = readWord(dyn + sOff + 8u) & 0xFu; // preserve DW2[3:0], clear IndirectStatePointer -> Stage 4 DYN+0
            dr.psSamplerRaw[si][3] = readWord(dyn + sOff + 12u);
        }
    }
}

#ifndef _MSC_VER
__attribute__((noinline))
#endif
inline void canonicalSortPsBufsHelper(RenderDrawPlan &dr) {
    U32 nPsb = 0u;
    for (U32 k = 0u; k < RenderDrawPlan::MaxPsBufs; ++k)
        if (dr.psBufID[k]) ++nPsb;
    // Canonicalize PS buffer BTI order for all real Apple shaders (> 32 B) to prevent spurious ShaderCache misses;
    // keep <= 32 B synthetic 1-inst test stubs untouched for test-connection.cpp Case B compatibility.
    if (dr.psBytes <= 32u || nPsb < 2u) return;
    U32 w = 0u;
    for (U32 k = 0u; k < RenderDrawPlan::MaxPsBufs; ++k) {
        if (!dr.psBufID[k]) continue;
        if (w != k) {
            dr.psBufID[w] = dr.psBufID[k]; dr.psBufOffset[w] = dr.psBufOffset[k];
            dr.psBufBytes[w] = dr.psBufBytes[k]; dr.psBufBti[w] = dr.psBufBti[k];
            dr.psBufID[k] = 0u; dr.psBufOffset[k] = 0u; dr.psBufBytes[k] = 0u; dr.psBufBti[k] = 0u;
        }
        ++w;
    }
    for (U32 i = 1u; i < w; ++i) {
        U32 tid = dr.psBufID[i], toff = dr.psBufOffset[i], tby = dr.psBufBytes[i], tbti = dr.psBufBti[i];
        U32 j = i;
        while (j > 0u && dr.psBufBti[j - 1u] > tbti) {
            dr.psBufID[j] = dr.psBufID[j - 1u]; dr.psBufOffset[j] = dr.psBufOffset[j - 1u];
            dr.psBufBytes[j] = dr.psBufBytes[j - 1u]; dr.psBufBti[j] = dr.psBufBti[j - 1u];
            --j;
        }
        dr.psBufID[j] = tid; dr.psBufOffset[j] = toff; dr.psBufBytes[j] = tby; dr.psBufBti[j] = tbti;
    }
}

// Index the 63 usable BTIs once per stage. Keep every alias, in ascending
// slot order, and compare the full offset to resolve bucket collisions.
struct RenderBindingIndex {
    const unsigned char *table;
    unsigned char heads[64], link[63];
    static U32 bucket(U32 off) { return ((off>>6)^(off>>12))&63u; }
    void build(const unsigned char *surf,U32 size,U32 offset,U32 first) {
        __builtin_memset(heads,0xff,sizeof(heads));
        table=nullptr;
        if (!surf || offset>=size) return;
        table=surf+offset;
        const U32 available=(size-offset)/4u;
        for (U32 i=available<63u ? available : 63u;i>first;) {
            --i;
            const U32 off=readWord(table+i*4u);
            // Relocations may carry an opaque surface reference beyond this
            // state slice. Only dereference it after a separate range check.
            if (!off) continue;
            const U32 h=bucket(off);
            link[i]=heads[h]; heads[h]=static_cast<unsigned char>(i);
        }
    }
    U32 match(U32 off,U32 i) const {
        while (i<63u && readWord(table+i*4u)!=off) i=link[i];
        return i;
    }
    U32 first(U32 off) const { return match(off,heads[bucket(off)]); }
    U32 next(U32 off,U32 i) const { return match(off,link[i]); }
};

// SURFTYPE_BUFFER with RAW format encodes byte count minus one in three
// disjoint fields. Other formats count elements and cannot use this shortcut.
inline U32 renderRawRange(const unsigned char *surf,U32 size,U32 offset,U32 cap) {
    if (!surf || offset>size || size-offset<16u) return cap;
    const auto *p=surf+offset;
    const U32 dw0=readWord(p);
    if ((dw0>>29)!=4u || ((dw0>>18)&0x1ffu)!=0x1ffu) return cap;
    const U32 dw2=readWord(p+8u), dw3=readWord(p+12u);
    const U32 bytes=1u+((dw2&127u)|(((dw2>>16)&0x3fffu)<<7)|(((dw3>>21)&0x3ffu)<<21));
    return bytes>=4u && !(bytes&3u) && bytes<cap ? bytes : cap;
}

template<class Mapping>
#ifndef _MSC_VER
__attribute__((noinline))
#endif
inline void bindDrawVsPsBufsHelper(const Storage<Mapping> &pool, const unsigned char *entries,
                                   const unsigned char *surf, U32 surfBytes, U32 vsBtOff, U32 psBtOff,
                                   U32 drawDw,
                                   const RenderPlan::SurfBind *vsBufBinds, U32 vsBufBindCount,
                                   const RenderPlan::SurfBind *psConstBinds, U32 psConstBindCount,
                                   RenderDrawPlan &dr) {
    auto slotID = [&](U32 ref) -> U32 { return resRefID(entries, ref); };
    auto bufSizeAllowHeap = [&](U32 bid) -> U32 {
        U32 sz = pool.sizeOf(bid);
        if (!sz) pool.driverBytesOf(bid, sz);
        return sz;
    };
    RenderBindingIndex index;
    index.build(surf,surfBytes,vsBtOff,0u);
    U64 seenVsBtiMask = 0ull;
    auto tryBindVsBuf = [&](const RenderPlan::SurfBind &b, int pass) {
        if (b.batchDw > drawDw || !surf || !b.surfOff || vsBtOff >= surfBytes) return;
        const U32 first=index.first(b.surfOff);
        if (first>=63u || (b.surfOff<=surfBytes && surfBytes-b.surfOff>=4u && (readWord(surf+b.surfOff)>>29)==1u))
            return;
        const U32 bid = slotID(b.slot);
        const U32 bsz = bufSizeAllowHeap(bid);
        if (!bid || !bsz || b.resOff >= bsz) return;
        U32 avail = bsz - b.resOff;
        const U32 vsCap = renderRawRange(surf,surfBytes,b.surfOff,pool.sizeOf(bid) ? 262144u : 16384u);
        if (avail > vsCap) avail = vsCap;
        for (U32 bti=first;bti<63u;bti=index.next(b.surfOff,bti)) {
            if (seenVsBtiMask & (1ull << bti)) continue;
            if (pass == 0 && bti >= 8u && bti != 0x10u) continue;
            seenVsBtiMask |= (1ull << bti);
            if (!dr.vsBufID) {
                dr.vsBufID     = bid;
                dr.vsBufOffset = b.resOff;
                dr.vsBufBytes  = avail;
                dr.vsBufBti    = bti;
            } else if (dr.vsExtraBufCount < 7u) {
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
    index.build(surf,surfBytes,psBtOff,1u);
    auto tryBindPsBuf = [&](const RenderPlan::SurfBind &cb, bool priorityOnly) {
        if (cb.batchDw > drawDw || !surf || !cb.surfOff || psBtOff >= surfBytes) return;
        const U32 first=index.first(cb.surfOff);
        if (first>=63u || (cb.surfOff<=surfBytes && surfBytes-cb.surfOff>=4u && (readWord(surf+cb.surfOff)>>29)==1u))
            return;
        const U32 cid = slotID(cb.slot);
        U32 csz = pool.sizeOf(cid);
        if (!csz) pool.driverBytesOf(cid, csz);
        if (!cid || !csz || cb.resOff >= csz) return;
        U32 avail = csz - cb.resOff;
        const U32 cap = renderRawRange(surf,surfBytes,cb.surfOff,pool.sizeOf(cid) ? 65536u : 16384u);
        if (avail > cap) avail = cap;
        for (U32 bti=first;bti<63u;bti=index.next(cb.surfOff,bti)) {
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
    canonicalSortPsBufsHelper(dr);
}

template<class Mapping>
#ifndef _MSC_VER
__attribute__((noinline))
#endif
inline void bindDrawPsTexHelper(const Storage<Mapping> &pool, const unsigned char *entries,
                                const unsigned char *surf, U32 surfBytes,
                                const unsigned char *dyn, U32 dynBytes,
                                U32 psBtOff, U32 psSamplerOff, U32 vsBtOff, U32 vsSamplerOff, U32 drawDw,
                                U32 batchID, U32 instID, U32 dynID, U32 surfID,
                                const RenderPlan::SurfBind *psTexBinds, U32 psTexBindCount,
                                const RenderPlan::SurfBind *psConstBinds, U32 psConstBindCount,
                                const RenderPlan::SurfBind *vsBufBinds, U32 vsBufBindCount,
                                RenderDrawPlan &dr) {
    auto slotID = [&](U32 ref) -> U32 { return resRefID(entries, ref); };
    const U32 maxTexW = MaxTextureDim;
    const U32 maxTexH = MaxTextureDim;
    U64 usedTexBtiMask = 0ull;
    U32 totalTexFound = 0u;
    U32 skip13Step = 0u;
    auto scanTexBt = [&](U32 btOff, U32 sampBaseOff, bool isVsStage) {
        if (!surf || btOff >= surfBytes) return;
        RenderBindingIndex index;
        index.build(surf,surfBytes,btOff,1u);
        U32 stageTexIdx = 0u;
        // Wave 134: 3-pass priority up to 16 textures per draw (matching SAMPLER_STATE[0..15] and
        // QuartzCore/WindowServer Liquid Glass 12-texture BTI[25..36] draws):
        //   pass 0: priority BTIs (1, 2, 3, 0x11, 0x12, 0x13)
        //   pass 1: all non-1x1 real textures (e.g. BTI[25] blurred backdrop, BTI[31] glass SDF mask)
        //   pass 2: remaining 1x1 textures (dummy white/black slots)
        for (int pass = 0; pass < 3 && totalTexFound < 16u; ++pass) {
            for (U32 ti = psTexBindCount; ti > 0 && totalTexFound < 16u; --ti) {
                const auto &tb = psTexBinds[ti - 1];
                if (tb.batchDw > drawDw || !tb.surfOff) continue;
                for (U32 bti=index.first(tb.surfOff); bti<63u && totalTexFound<16u; bti=index.next(tb.surfOff,bti)) {
                    if (usedTexBtiMask & (1ull << bti)) continue;
                    if (pass == 0 && bti != 0x01u && bti != 0x02u && bti != 0x03u && bti != 0x11u && bti != 0x12u && bti != 0x13u) continue;
                    const U32 tid = slotID(tb.slot);
                    if (!tid) continue;
                    const ResourceMeta tm = pool.metaOf(tid);
                    U32 tw = 0, th = 0, tpitch = 0, tbpp = 0, tfmt = 0, toff = 0, tScs = 0u;
                    U32 tSurfMeta = 0u, tQPitch = 0u;
                    bool tTileY = false, tHeapBacking = false, tIs1dArr = false, tIs3d = false;
                    if (tm.transferable && tm.width && tm.height) {
                        if (tm.width > maxTexW || tm.height > maxTexH ||
                            !isRenderSurfaceFormatSupported(tm.genFormat, tm.bpp)) {
                            if (bti == 0x13u) skip13Step = 1u;
                            continue;
                        }
                        tw = tm.width; th = tm.height; tpitch = tm.pitch;
                        tbpp = tm.bpp; tfmt = tm.genFormat; tTileY = tm.isTileY;
                        // Honor [MTLTexture newTextureViewWithPixelFormat:swizzle:] same-bpp view format
                        // from SSH DW0, Shader Channel Select (SCS) swizzle from SSH DW7 bits [27:16],
                        // hardware TileY mipmaps from DW0/DW5, SURFTYPE_3D from DW0/DW1/DW3,
                        // and SURFTYPE_1D SurfaceArray=1 (e.g. SkyLight/CoreDisplay RGB gamma LUT)!
                        if (tb.surfOff<=surfBytes && surfBytes-tb.surfOff>=64u) {
                            if (!singleLayerOffset(surf+tb.surfOff,tm,toff)) continue;
                            const U32 vdw0 = readWord(surf + tb.surfOff + 0u);
                            const U32 vdw1 = readWord(surf + tb.surfOff + 4u);
                            const U32 vdw3 = readWord(surf + tb.surfOff + 12u);
                            const U32 vdw5 = readWord(surf + tb.surfOff + 20u);
                            const U32 vdw7 = readWord(surf + tb.surfOff + 28u);
                            const U32 vst = vdw0 >> 29;
                            const U32 vFmt = (vdw0 >> 18) & 0x1FFu;
                            if ((vst == 1u || vst == 0u || vst == 2u || vst == 3u) && formatBpp(vFmt) == tm.bpp &&
                                isRenderSurfaceFormatSupported(vFmt, tm.bpp))
                                tfmt = vFmt;
                            if (vst == 0u && ((vdw0 >> 28) & 1u) != 0u)
                                tIs1dArr = true;
                            tScs = (vdw7 >> 16) & 0xFFFu;
                            const U32 vhalign = ((vdw0 >> 14) & 3u) ? ((vdw0 >> 14) & 3u) : 1u;
                            const U32 vvalign = ((vdw0 >> 16) & 3u) ? ((vdw0 >> 16) & 3u) : 1u;
                            const U32 vmipTail = (vdw5 >> 8) & 0xFu;
                            if (vst == 2u) {
                                const U32 dM1 = (vdw3 >> 21) & 0x7FFu;
                                const U32 qp = vdw1 & 0x7FFFu;
                                const U32 sliceR = qp ? (qp * 4u) : th;
                                const U32 rawR = dM1 ? (dM1 * sliceR + th) : th;
                                const U32 totR = tTileY ? ((rawR + 31u) & ~31u) : rawR;
                                if (U64(totR) * tpitch <= tm.length) {
                                    tIs3d = true;
                                    tQPitch = qp;
                                    tSurfMeta = 0x80000000u | (dM1 << 16) | (vvalign << 14) | (vhalign << 12) | (vmipTail << 8);
                                }
                            } else if (tTileY && vst == 1u) {
                                U32 mipCntM1 = vdw5 & 0xFu;
                                U32 minLod = (vdw5 >> 4) & 0xFu;
                                if (mipCntM1 > 14u || minLod > 14u || minLod + mipCntM1 > 14u) { mipCntM1 = 0u; minLod = 0u; }
                                const U32 totR = planTileYMipTotalRows(th, minLod + mipCntM1 + 1u, vvalign);
                                if (U64(totR) * tpitch > tm.length) { mipCntM1 = 0u; minLod = 0u; }
                                tSurfMeta = 0x80000000u | (vvalign << 14) | (vhalign << 12) | (vmipTail << 8) | (minLod << 4) | mipCntM1;
                            }
                        }
                    } else if (tb.surfOff<=surfBytes && surfBytes-tb.surfOff>=64u && !tm.isIOSurface) {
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
                        const U32 dw5 = readWord(surf + tb.surfOff + 20u);
                        const U32 dw7 = readWord(surf + tb.surfOff + 28u);
                        const U32 ssOffLo = readWord(surf + tb.surfOff + 32u);
                        const U32 ssOffHi = readWord(surf + tb.surfOff + 36u);
                        tScs = (dw7 >> 16) & 0xFFFu;
                        const U32 sFmt = (dw0 >> 18) & 0x1FFu;
                        const U32 sTile = (dw0 >> 12) & 3u;
                        tIs1dArr = (st == 0u && ((dw0 >> 28) & 1u) != 0u);
                        tIs3d = (st == 2u);
                        const U32 sW = (dw2 & 0x3FFFu) + 1u;
                        const U32 sH = tIs1dArr ? (((dw3 >> 21) & 0x7FFu) + 1u)
                                                : ((st == 0u) ? 1u : (((dw2 >> 16) & 0x3FFFu) + 1u));
                        const U32 qp1d = (tIs1dArr && (dw1 & 0x7FFFu)) ? (((dw1 & 0x7FFFu) * 4u) * formatBpp(sFmt)) : 0u;
                        const U32 sPitch = (st == 0u) ? (qp1d >= sW * formatBpp(sFmt) ? qp1d : (sW * formatBpp(sFmt)))
                                                      : ((dw3 & 0x3FFFFu) + 1u);
                        const U32 sBpp = formatBpp(sFmt);
                        const bool isTy = (sTile == 3u && (st == 1u || st == 2u));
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
                        const U32 sHalign = ((dw0 >> 14) & 3u) ? ((dw0 >> 14) & 3u) : 1u;
                        const U32 sValign = ((dw0 >> 16) & 3u) ? ((dw0 >> 16) & 3u) : 1u;
                        const U32 sMipTail = (dw5 >> 8) & 0xFu;
                        U32 sMipCntM1 = (isTy && st == 1u) ? (dw5 & 0xFu) : 0u;
                        U32 sMinLod = (isTy && st == 1u) ? ((dw5 >> 4) & 0xFu) : 0u;
                        if (sMipCntM1 > 14u || sMinLod > 14u || sMinLod + sMipCntM1 > 14u) { sMipCntM1 = 0u; sMinLod = 0u; }
                        const U32 sDepthM1 = tIs3d ? ((dw3 >> 21) & 0x7FFu) : 0u;
                        const U32 sQp = tIs3d ? (dw1 & 0x7FFFu) : 0u;
                        U32 effRows = isTy ? planTileYMipTotalRows(sH, sMinLod + sMipCntM1 + 1u, sValign) : sH;
                        if (tIs3d) {
                            const U32 sliceR = sQp ? (sQp * 4u) : sH;
                            const U32 rawR = sDepthM1 ? (sDepthM1 * sliceR + sH) : sH;
                            effRows = isTy ? ((rawR + 31u) & ~31u) : rawR;
                        }
                        if (isTy && st == 1u && (sMinLod > 0u || sMipCntM1 > 0u) && offOk && U64(effRows) * sPitch > backingLen - fullOff) {
                            sMipCntM1 = 0u; sMinLod = 0u;
                            effRows = (sH + 31u) & ~31u;
                        }
                        const U64 needed = (isTy || tIs3d)
                            ? (U64(effRows) * sPitch)
                            : (U64(sH - 1u) * sPitch + U64(sW) * sBpp);
                        if ((st != 1u && st != 0u && st != 2u) || (sTile != 0u && !isTy) || !offOk ||
                            fullOff > 0xFFFFFFFFull || !sBpp || !isRenderSurfaceFormatSupported(sFmt, sBpp) ||
                            sW > maxTexW || sH > maxTexH || (isTy && (sPitch & 127u) != 0u) ||
                            sPitch < U64(sW) * sBpp || sPitch > MaxTexturePitch ||
                            fullOff > backingLen || needed > backingLen - fullOff) {
                            if (bti == 0x13u) {
                                skip13Step = ((st != 1u && st != 0u && st != 2u) || (sTile != 0u && !isTy)) ? 4u :
                                             (!offOk || fullOff > backingLen) ? 5u :
                                             (!sBpp || !isRenderSurfaceFormatSupported(sFmt, sBpp)) ? 6u :
                                             (sW > maxTexW || sH > maxTexH || sPitch < U64(sW) * sBpp || sPitch > MaxTexturePitch) ? 7u : 8u;
                            }
                            continue;
                        }
                        tw = sW; th = sH; tpitch = sPitch;
                        tbpp = sBpp; tfmt = sFmt; toff = U32(fullOff); tTileY = isTy;
                        if (tIs3d) {
                            tQPitch = sQp;
                            tSurfMeta = 0x80000000u | (sDepthM1 << 16) | (sValign << 14) | (sHalign << 12) | (sMipTail << 8);
                        } else if (isTy) {
                            tSurfMeta = 0x80000000u | (sValign << 14) | (sHalign << 12) | (sMipTail << 8) | (sMinLod << 4) | sMipCntM1;
                        }
                    } else {
                        continue;
                    }
                    if (pass == 1 && tw <= 1u && th <= 1u && !tIs3d) continue;
                    U32 sFilt = 1u, sAddr = 0u, sFlags = 0u;
                    const U64 sOff = U64(sampBaseOff) + stageTexIdx * 16u;
                    if (dyn && sOff + 16u <= dynBytes) {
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
                        sFlags = dr.samplerFlags & ~0xFFF10200u;
                    }
                    if (tIs1dArr) sFlags |= 0x200u; // IGGT_SAMPLER_FLAG_1D_ARRAY
                    if (tIs3d)    sFlags |= 0x800u; // IGGT_SAMPLER_FLAG_3D
                    if (tScs != 0u && tScs != ((4u << 9) | (5u << 6) | (6u << 3) | 7u))
                        sFlags |= 0x00010000u | ((tScs & 0xFFFu) << 20u); // IGGT_SAMPLER_FLAG_SCS_SET
                    usedTexBtiMask |= (1ull << bti);
                    if (isVsStage) dr.hasVsTex = true;
                    if (totalTexFound == 0u) {
                        dr.psTexID             = tid;
                        dr.psTexOffset         = toff;
                        dr.psTexWidth          = tw;
                        dr.psTexHeight         = th;
                        dr.psTexPitch          = tpitch;
                        dr.psTexBpp            = tbpp;
                        dr.psTexGenFormat      = tfmt;
                        dr.psTexBti            = bti;
                        dr.psTexSurfMeta       = tSurfMeta;
                        dr.psTexQPitch         = tQPitch;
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
                        ex.surfMeta            = tSurfMeta;
                        ex.qpitch              = tQPitch;
                    }
                    ++stageTexIdx;
                    ++totalTexFound;
                }
            }
        }
    };
    scanTexBt(psBtOff, psSamplerOff, false);
    if (vsBtOff < surfBytes && vsBtOff != psBtOff)
        scanTexBt(vsBtOff, (vsSamplerOff != ~0u) ? vsSamplerOff : psSamplerOff, true);
    // Diagnostic for any unbound non-null BTI 0x13 in psBtOff (e.g. SkyLight 272B PS)
    if (surf && U64(psBtOff) + 0x13u * 4u + 4u <= surfBytes && !(usedTexBtiMask & (1ull << 0x13u))) {
        const U32 s13 = readWord(surf + psBtOff + 0x13u * 4u);
        if (s13 && U64(s13) + 64u <= surfBytes) {
            const U32 d0 = readWord(surf + s13);
            U32 srcKind = 0u, mtid = 0u;
            for (U32 ti = psTexBindCount; ti > 0; --ti) {
                if (psTexBinds[ti - 1].batchDw <= drawDw && psTexBinds[ti - 1].surfOff == s13) {
                    srcKind = 1u; mtid = slotID(psTexBinds[ti - 1].slot); break;
                }
            }
            if (!srcKind) {
                for (U32 ci = psConstBindCount; ci > 0; --ci) {
                    if (psConstBinds[ci - 1].batchDw <= drawDw && psConstBinds[ci - 1].surfOff == s13) {
                        srcKind = 2u; mtid = slotID(psConstBinds[ci - 1].slot); break;
                    }
                }
            }
            if (!srcKind) {
                for (U32 bi = vsBufBindCount; bi > 0; --bi) {
                    if (vsBufBinds[bi - 1].batchDw <= drawDw && vsBufBinds[bi - 1].surfOff == s13) {
                        srcKind = 3u; mtid = slotID(vsBufBinds[bi - 1].slot); break;
                    }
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
}

template<class Mapping>
#ifndef _MSC_VER
__attribute__((noinline))
#endif
inline bool processClearDrawHelper(const Storage<Mapping> &pool, const unsigned char *entries, U32 groupCount,
                                   U32 drawDw, U32 vStart,
                                   U32 curSurfID, U32 curDynID, const RenderStateBases &bases,
                                   const RenderPlan::StatePatch *statePatches, U32 statePatchCount,
                                   const RenderPlan::BufPatch *clearVbs, U32 clearVbCount,
                                   const RenderPlan::BufPatch *hwVbPatches, U32 hwVbPatchCount,
                                   U32 psBtOff, U32 blendStateOff, bool psHasWriteableRt, bool psFastClearEn,
                                   U32 curVbStride, U64 curVbVa0, U32 curStencilDw1, U32 curStencilDw3,
                                   U32 rtID, U32 rtBaseOff, bool rtIsHeap, const ResourceMeta &rtMeta, U32 rt0SurfOff,
                                   bool hasRt1, U32 rt1ID, U32 rt1BaseOff, bool rt1IsHeap, const ResourceMeta &rt1Meta, U32 rt1SurfOff,
                                   RenderPlan::PendingClearEntry *pendClears,
                                   bool &pendingClear, U32 &pendingClearRtID, U32 &pendingClearRtOff,
                                   bool &pendingClearRtHeap, ResourceMeta &pendingClearMeta,
                                   U32 &pendingClearBgra, U32 *pendingClearRgbaBits,
                                   U32 &curClearDepthBits, bool &pendingClearStencil, U32 &pendingClearStencilVal) {
    auto slotID = [&](U32 ref) -> U32 { return resRefID(entries, ref); };
    auto findPendingClear = [&](U32 cid, U32 coff, U32 clod) -> int {
        for (U32 k = 0u; k < 4u; ++k) {
            const U32 elod = (pendClears[k].meta.surfMeta & 0x80000000u) ? (pendClears[k].meta.surfMeta & 0xFu) : 0u;
            if (pendClears[k].valid && pendClears[k].rtID == cid && pendClears[k].rtOff == coff && elod == clod)
                return int(k);
        }
        return -1;
    };
    const U32 rtClearLod = (rtMeta.surfMeta & 0x80000000u) ? (rtMeta.surfMeta & 0xFu) : 0u;
    const U32 rtClearW = (rtMeta.width >> rtClearLod) ? (rtMeta.width >> rtClearLod) : 1u;
    const U32 rtClearH = (rtMeta.height >> rtClearLod) ? (rtMeta.height >> rtClearLod) : 1u;
    const float w = float(rtClearW), h = float(rtClearH);
    const float maxClrW = (w < 32.0f) ? 32.0f : w;
    const float maxClrH = (h < 32.0f) ? 32.0f : h;
    U32 cSurfID = curSurfID, cDynID = curDynID;
    for (U32 sp = 0; sp < statePatchCount; ++sp) {
        if (statePatches[sp].batchDw <= drawDw) {
            cDynID  = statePatches[sp].dynID;
            cSurfID = statePatches[sp].surfID;
        }
    }
    U32 cSurfBytes = 0u, cDynBytes = 0u;
    const auto *cSurf=RenderStateBases::view(pool,cSurfID,bases.surface,cSurfBytes);
    const auto *cDyn=RenderStateBases::view(pool,cDynID,bases.dynamic,cDynBytes);
    const U32 clrSs0 = (cSurf && U64(psBtOff) + 4u <= cSurfBytes) ? readWord(cSurf + psBtOff) : 0u;
    // Wave 111: Apple emits 32B-stride RECTLIST stencil/depth-only clears with BTI 0 = SURFTYPE_NULL
    // (st == 7) and 3DSTATE_PS_BLEND HasWriteableRT == 0 (psB1 == 0). Never treat those as color clears!
    const bool clrRt0IsNullSurf = (cSurf && clrSs0 && (clrSs0 & 63u) == 0u &&
                                   U64(clrSs0) + 64u <= cSurfBytes &&
                                   (readWord(cSurf + clrSs0) >> 29) == 7u);
    const bool isDepthStencilOnlyClear = (clrRt0IsNullSurf || !psHasWriteableRt);
    // Detect whether this clear RECTLIST targets RT1 rather than RT0 (e.g. RenderBox MRT1 clear).
    bool isRt1ClearDraw = false;
    if (hasRt1 && !isDepthStencilOnlyClear) {
        if (clrSs0 && rt1SurfOff && clrSs0 == rt1SurfOff && clrSs0 != rt0SurfOff)
            isRt1ClearDraw = true;
        if (!isRt1ClearDraw && cDyn && U64(blendStateOff) + 20u <= cDynBytes) {
            const U32 m0 = readWord(cDyn + blendStateOff + 4u) & 0xFu;
            const U32 m1 = readWord(cDyn + blendStateOff + 12u) & 0xFu;
            if (m0 == 0xFu && m1 != 0xFu) isRt1ClearDraw = true;
        }
        if (!isRt1ClearDraw && pendingClear && pendingClearRtID == rtID &&
            pendingClearRtOff == rtBaseOff &&
            findPendingClear(rt1ID, rt1BaseOff, (rt1Meta.surfMeta & 0x80000000u) ? (rt1Meta.surfMeta & 0xFu) : 0u) < 0)
            isRt1ClearDraw = true;
    }
    bool foundClear = false;
    if (curVbStride == 8u) {
        // Wave 111: MUST check 8B-stride (x,y) RECTLIST BEFORE scanning earlier 32B clearVbs!
        // Otherwise mid-pass CCS/HiZ resolves (psFastClearEn == 0) match an earlier 96B clear VB
        // from the start of the pass and wipe RT0 to (0,0,0,0) mid-pass!
        if (psFastClearEn && !isDepthStencilOnlyClear) {
            float r = 0.0f, g = 0.0f, bl = 0.0f, a = 0.0f;
            U32 rBits = 0u, gBits = 0u, bBits = 0u, aBits = 0u;
            if (cSurf) {
                U32 rtSs = clrSs0;
                if (!rtSs || (rtSs & 63u) != 0u || U64(rtSs) + 64u > cSurfBytes)
                    rtSs = isRt1ClearDraw ? rt1SurfOff : rt0SurfOff;
                if ((rtSs & 63u) == 0u && U64(rtSs) + 64u <= cSurfBytes) {
                    const float fr = readFloat(cSurf + rtSs + 48u), fg = readFloat(cSurf + rtSs + 52u);
                    const float fb = readFloat(cSurf + rtSs + 56u), fa = readFloat(cSurf + rtSs + 60u);
                    if (isFiniteFloat(fr) && isFiniteFloat(fg) && isFiniteFloat(fb) && isFiniteFloat(fa)) {
                        r = fr; g = fg; bl = fb; a = fa;
                        rBits = readWord(cSurf + rtSs + 48u); gBits = readWord(cSurf + rtSs + 52u);
                        bBits = readWord(cSurf + rtSs + 56u); aBits = readWord(cSurf + rtSs + 60u);
                    }
                }
            }
            if (isRt1ClearDraw) {
                recordPendingClearSlot(pendClears, rt1ID, rt1BaseOff, rt1IsHeap, rt1Meta,
                                       packClearPixel(r, g, bl, a, GenFmtBGRA8Unorm),
                                       rBits, gBits, bBits, aBits, curClearDepthBits);
            } else {
                pendingClear = true;
                pendingClearRtID = rtID;
                pendingClearRtOff = rtBaseOff;
                pendingClearRtHeap = rtIsHeap;
                pendingClearMeta = rtMeta;
                pendingClearBgra = packClearPixel(r, g, bl, a, GenFmtBGRA8Unorm);
                pendingClearRgbaBits[0] = rBits; pendingClearRgbaBits[1] = gBits;
                pendingClearRgbaBits[2] = bBits; pendingClearRgbaBits[3] = aBits;
                recordPendingClearSlot(pendClears, rtID, rtBaseOff, rtIsHeap, rtMeta, pendingClearBgra,
                                       rBits, gBits, bBits, aBits, curClearDepthBits);
            }
        }
        foundClear = true;
    }
    auto tryClearVerts = [&](const unsigned char *v, U32 avail) -> bool {
        bool hasClr = false;
        U32 rgbaBits[4] = {}, dBits = 0u, bgra = 0u;
        if (!parseClearVertsHelper(v, avail, curVbStride, maxClrW, maxClrH, hasClr, rgbaBits, dBits, bgra))
            return false;
        if (!hasClr || isDepthStencilOnlyClear) {
            curClearDepthBits = dBits;
        } else if (isRt1ClearDraw) {
            recordPendingClearSlot(pendClears, rt1ID, rt1BaseOff, rt1IsHeap, rt1Meta,
                                   bgra, rgbaBits[0], rgbaBits[1], rgbaBits[2], rgbaBits[3], dBits);
        } else {
            pendingClear = true;
            pendingClearRtID = rtID;
            pendingClearRtOff = rtBaseOff;
            pendingClearRtHeap = rtIsHeap;
            pendingClearMeta = rtMeta;
            pendingClearBgra = bgra;
            pendingClearRgbaBits[0] = rgbaBits[0]; pendingClearRgbaBits[1] = rgbaBits[1];
            pendingClearRgbaBits[2] = rgbaBits[2]; pendingClearRgbaBits[3] = rgbaBits[3];
            recordPendingClearSlot(pendClears, rtID, rtBaseOff, rtIsHeap, rtMeta, bgra,
                                   rgbaBits[0], rgbaBits[1], rgbaBits[2], rgbaBits[3], dBits);
        }
        if ((curStencilDw1 & (1u << 2)) != 0u) {
            pendingClearStencil = true;
            pendingClearStencilVal = (curStencilDw3 >> 8) & 0xFFu;
        }
        return true;
    };
    const U32 vStride = (curVbStride == 16u) ? 16u : 32u;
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
    if (!foundClear && curVbVa0 >= ScratchVA + Page && curVbVa0 < ScratchVA + ClientVaBytes) {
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
    return foundClear;
}

template<class Mapping>
#ifndef _MSC_VER
__attribute__((noinline))
#endif
inline bool bindDrawHwVertexHelper(const Storage<Mapping> &pool, const unsigned char *entries,
                                   RenderPlan &out, RenderDrawPlan &dr,
                                   U32 drawDw, U32 flags, U32 topo, U32 vCount, U32 iCount,
                                   U32 batchID, U32 instID, U32 dynID, U32 surfID,
                                   U32 curVbStride, U32 curIbFormat, U32 curVeCount, U32 curVeVbIdx,
                                   const RenderPlan::BufPatch *hwVbPatches, U32 hwVbPatchCount,
                                   const RenderPlan::BufPatch *ibPatches, U32 ibPatchCount,
                                   bool curSgvsVertEn, U32 curSgvsVertElem, U32 curSgvsVertComp,
                                   bool curSgvsInstEn, U32 curSgvsInstElem, U32 curSgvsInstComp,
                                   bool curSgvsBaseVertEn, U32 curSgvsBaseVertElem, U32 curSgvsBaseVertComp,
                                   bool curSgvsBaseInstEn, U32 curSgvsBaseInstElem, U32 curSgvsBaseInstComp,
                                   U32 curVfCompPacking0,
                                   U32 &outFailReason, U32 &outFailDetail) {
    auto slotID = [&](U32 ref) -> U32 { return resRefID(entries, ref); };
    auto bufSizeAllowHeap = [&](U32 bid) -> U32 {
        if (!bid) return 0u;
        U32 sz = pool.sizeOf(bid);
        if (sz) return sz;
        if (bid == batchID || bid == instID || bid == dynID || bid == surfID) return 0u;
        pool.driverBytesOf(bid, sz);
        return sz;
    };
    const auto *curVbStrides   = out.parseVbStrides;
    const auto *curVbPatchSlot = out.parseVbPatchSlot;
    const auto *curVbPatchOff  = out.parseVbPatchOff;
    const auto *curVbHasPatch  = out.parseVbHasPatch;
    const auto *curVeVbIdxs    = out.parseVeVbIdxs;
    const auto *curVe          = out.parseVe;
    const auto *curVfInstEn    = out.parseVfInstEn;
    const auto *curVfStepRate  = out.parseVfStepRate;
    if (curVeCount >= 1u && curVeCount <= RenderDrawPlan::MaxHwElems) {
        bool exactPerVb = true;
        auto *uniqueVbis = out.parseUniqueVbis;
        U32 uniqueVbCnt = 0u;
        auto *tmpVbs = out.parseTmpVbs;
        auto *tmpElems = out.parseTmpElems;
        __builtin_memset(uniqueVbis, 0, sizeof(out.parseUniqueVbis));
        __builtin_memset(tmpVbs, 0, sizeof(out.parseTmpVbs));
        __builtin_memset(static_cast<void *>(tmpElems), 0, sizeof(out.parseTmpElems));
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
                // Pass 0 prefers non-clear-sized VBs; Pass 1 accepts real 96B/192B quad VBs.
                for (int vbPass = 0; vbPass < 2 && !dr.isHwVertexFetch; ++vbPass) {
                    for (U32 vi = hwVbPatchCount; vi > 0; --vi) {
                        const auto &vp = hwVbPatches[vi - 1];
                        const bool isClearBuf = (vp.len >= vp.off && ((vp.len - vp.off) == 96u || (vp.len - vp.off) == 192u));
                        if (vp.batchDw <= drawDw && (vbPass == 1 || !isClearBuf)) {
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
                !bindSgvsSlot(curSgvsBaseInstEn, curSgvsBaseInstElem, curSgvsBaseInstComp)) {
                outFailReason = 31u;
                outFailDetail = (curSgvsInstElem << 16) | (curSgvsVertElem & 0xFFFFu);
                return false;
            }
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
            dr.hasVfCompPacking = (curVfCompPacking0 != 0xFFFFFFFFu);
            dr.vfCompPacking0 = curVfCompPacking0;
            U32 emask = 0u;
            for (U32 ei = 0u; ei < dr.hwElemCount; ++ei) {
                U32 g = dr.hwElems[ei].isSynthetic
                    ? (dr.hwElems[ei].synthGrfs ? dr.hwElems[ei].synthGrfs : 4u)
                    : hwElemGrfCount(dr.hwElems[ei].format);
                if (curVfCompPacking0 != 0xFFFFFFFFu && ei < 8u) {
                    const U32 pBits = (curVfCompPacking0 >> (ei * 4u)) & 0xFu;
                    U32 pCnt = 0u;
                    for (U32 b = 0u; b < 4u; ++b) if (pBits & (1u << b)) ++pCnt;
                    // Wave 135: 3DSTATE_VF_COMPONENT_PACKING defines the exact packed GRF count (0..4),
                    // both shrinking (e.g. Maps Float3 -> xy 2 GRFs) and skipping (0 GRFs encoded as nibble 5u).
                    g = (pCnt == 0u) ? 5u : pCnt;
                } else {
                    if (curSgvsVertEn && curSgvsVertElem == ei && curSgvsVertComp + 1u > g) g = curSgvsVertComp + 1u;
                    if (curSgvsInstEn && curSgvsInstElem == ei && curSgvsInstComp + 1u > g) g = curSgvsInstComp + 1u;
                    if (curSgvsBaseVertEn && curSgvsBaseVertElem == ei && curSgvsBaseVertComp + 1u > g) g = curSgvsBaseVertComp + 1u;
                    if (curSgvsBaseInstEn && curSgvsBaseInstElem == ei && curSgvsBaseInstComp + 1u > g) g = curSgvsBaseInstComp + 1u;
                }
                emask |= (g & 0xFu) << (ei * 4u);
            }
            dr.hwElemMask = emask;
        }
    }
    if (iCount > 1u) {
        if (topo != 1u && topo != 2u && topo != 3u && topo != 4u && topo != 5u) {
            outFailReason = 32u; outFailDetail = topo; return false;
        }
        const U64 perInst = (topo == 5u) ? ((vCount >= 3u) ? U64(vCount - 2u) * 3u : 0ull)
                          : ((topo == 3u) ? ((vCount >= 2u) ? U64(vCount - 1u) * 2u : 0ull)
                                          : U64(vCount));
        if (!perInst || perInst * iCount > 65520ull) {
            outFailReason = 33u; outFailDetail = (iCount << 16) | (vCount & 0xFFFFu); return false;
        }
    }
    if (flags == 0x100u) {
        if (curIbFormat != 1u && curIbFormat != 2u) {
            outFailReason = 34u; outFailDetail = curIbFormat; return false;
        }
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
        if (!foundIb) { outFailReason = 35u; outFailDetail = ibPatchCount; return false; }
    }
    return true;
}

template<class Mapping>
bool planRender(const Submission &s, const Storage<Mapping> &pool, RenderPlan &out,
                U32 subBegin = 0u, U32 subEnd = ~0u) {
    out.valid = false;
    out.targetID = 0;
    out.targetOffset = 0;
    out.targetSurfMeta = 0;
    out.bpp = 0;
    out.targetIsTileY = false;
    out.targetIsHeapBacking = false;
    out.doClear = false;
    out.clearOnly = false;
    out.clearOnlyCount = 0u;
    out.isNoOp = false;
    out.clearBgra = 0;
    __builtin_memset(out.clearRgbaBits, 0, sizeof(out.clearRgbaBits));
    out.hasPreBlit = false;
    out.preBlit.count=0u; out.preBlit.isNoOp=false;
    out.hasPostBlit = false;
    out.postBlit.count=0u; out.postBlit.isNoOp=false;
    out.resolveCount = 0u;
    out.drawCount = 0;
    out.rejectReason = 0u;
    out.rejectDetail = 0u;
    out.skippedDraws = 0u;
    out.rebasedDraws = 0u;
    out.lastSkipInfo = 0u;
    out.badPsMeta = 0u;
    out.badPsWords = 0ull;
    out.badPsDumpLen = 0u;
    out.badPsZeroLen = 0u;
    out.badTok30001 = 0u;
    out.badSubInfo = 0u;
    out.badSubCmdLen = 0u;
    out.bigShaderEntryCount = 0u;
    out.bigShaderUsed = 0u;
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
    if (seq < 2 || readWord(outer + 4) || !validSubsegmentCount(nSub,totalSegBytes) ||
        (outerHi != 8u && outerHi != 0u) || totalSegBytes < 40u || totalSegBytes > segBytes)
        return fail(1u, 0x3000u | ((seq < 2u) ? 0x100u : 0u) | (readWord(outer + 4) ? 0x200u : 0u) |
                        ((outerHi != 8u && outerHi != 0u) ? 0x400u : 0u) |
                        ((totalSegBytes < 40u || totalSegBytes > segBytes) ? 0x800u : 0u) | (nSub & 0xFFu));

    // Persistent state carried across consecutive sub-segments (e.g. QuartzCore/WindowServer multi-pass).
    U32 curInstID = 0u, curDynID = 0u, curSurfID = 0u;
    RenderStateBases bases={};
    U32 batchCursorDw = 0u, prevBatchID = 0u;
    U32 prevDrawRtID = 0u, prevDrawRtOff = 0u, prevDrawRtSurfMeta = 0u;
    bool prevDrawHasRt1 = false;
    U32 prevDrawRt1ID = 0u, prevDrawRt1Off = 0u, prevDrawRt1SurfMeta = 0u;
    U32 prevSubRtID = 0u, prevSubRtOff = 0u;
    bool prevSubRtHeap = false;
    ResourceMeta &prevSubRtMeta = out.parsePrevRtMeta; prevSubRtMeta = {};
    bool prevSubHasRt1 = false, prevSubRt1Heap = false;
    U32 prevSubRt1ID = 0u, prevSubRt1Off = 0u;
    ResourceMeta &prevSubRt1Meta = out.parsePrevRt1Meta; prevSubRt1Meta = {};
    U32 vsKsp = 0, psKsp = 0, psKsp2 = 0, psDw6Raw = 0, topo = 0, vsBtOff = 0, psBtOff = 0;
    U32 sfClipVpOff = ~0u, ccVpOff = ~0u, scissorOff = ~0u, blendStateOff = ~0u, ccStateOff = ~0u, psSamplerOff = ~0u, vsSamplerOff = ~0u;
    bool vsEn = false, psSimd8 = false, psSimd16 = false, psKillsPixel = false, psHasUav = false, psFastClearEn = false;
    bool psPushConstEn = false, psConstSetForDraw = false;
    bool wmForceOff = false, psValid = true;
    U32 psSamplerCountEnc = 0u, psAttrStartGrf2 = 4u;
    unsigned char psScratchEnc = 0u;
    U32 psComputedDepthMode = 0u;
    U32 sbeAttrs = 1u, sbePointSpriteMask = 0u, sbeConstInterpMask = 0u, psAttrStartGrf = 4u;
    U32 cullMode = 1u, frontWinding = 0u, fillMode = 0u;
    bool curScissorEn = false, curDepthClamp = false;
    U32 curDepthBiasBits = 0u, curDepthSlopeBits = 0u, curDepthBiasClampBits = 0u;
    bool blendEn = false, psHasWriteableRt = true;
    U32 srcCol = 0u, dstCol = 0u, srcAlp = 0u, dstAlp = 0u;
    bool curDepthTest = false, curDepthWrite = false;
    U32 curDepthCmp = 0u, curClearDepthBits = 0x3f800000u;
    bool curStencilBufEn = false;
    U32 curStencilDw1 = 0u, curStencilDw2 = 0u, curStencilDw3 = 0u;
    bool pendingClearStencil = false;
    U32 pendingClearStencilVal = 0u;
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
    bool forcePassStartAfterResolve = false;
    U32 pendingClearRtID = 0u, pendingClearRtOff = 0u, pendingClearBgra = 0u;
    bool pendingClearRtHeap = false;
    ResourceMeta &pendingClearMeta = out.parsePendClrMeta; pendingClearMeta = {};
    U32 *pendingClearRgbaBits = out.parsePendClrRgba;
    __builtin_memset(pendingClearRgbaBits, 0, 16u);
    auto *pendClears = out.parsePendClears;
    __builtin_memset(pendClears, 0, sizeof(out.parsePendClears));
    auto findPendingClear = [&](U32 cid, U32 coff, U32 clod) -> int {
        for (U32 k = 0u; k < 4u; ++k) {
            const U32 elod = (pendClears[k].meta.surfMeta & 0x80000000u) ? (pendClears[k].meta.surfMeta & 0xFu) : 0u;
            if (pendClears[k].valid && pendClears[k].rtID == cid && pendClears[k].rtOff == coff && elod == clod)
                return int(k);
        }
        return -1;
    };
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
        if (sub < subBegin || sub >= subEnd) {
            curSubOff += subBytes;
            continue;
        }

        if (end < 68u) return fail(2u, end);
        const unsigned char *cmd = cmdReg->cpu + cmdStart;
        const unsigned char *entries = subHdr + 24u;
        auto validRef = [&](U32 ref) -> bool { return validResRef(entries, groupCount, ref); };
        auto slotID   = [&](U32 ref) -> U32  { return resRefID(entries, ref); };

        if (readWord(cmd) == 0x40000u && readWord(cmd + 4) == 28u && nSub > 1u) {
            if (checkMixedComputeSubHelper(pool, entries, groupCount, cmd, end, sub, out)) {
                curSubOff += subBytes;
                continue;
            }
            return fail(2u, 0x40000u);
        }
        if (readWord(cmd) != 0x10000u || readWord(cmd + 4) != 28u) return fail(2u, readWord(cmd));
        // Detect mixed Blit sub-segments inside a multi-subsegment Render command buffer:
        //   - Pre-render blits (before first render sub-segment) -> out.preBlit (e.g. VB/texture upload)
        //   - Post-render blits (after render sub-segments) -> out.postBlit (e.g. RT readback / copy)
        //   - Strict no-reordering guard: refuses Render after a non-empty postBlit!
        if (nSub > 1u) {
            const U32 endTokSz28 = (end >= 68u) ? readWord(cmd + 32u) : 0u;
            const bool endTok28Ok = (end >= 68u && readWord(cmd + 28u) == 0x10001u &&
                                     endTokSz28 >= 40u && endTokSz28 <= 512u && !(endTokSz28 & 3u) &&
                                     28u + endTokSz28 == end);
            const bool isEmptySync68 = (endTok28Ok && readWord(cmd + 36u) == 0u);
            const bool isInlineFill68 = (!sawRenderSub && totalRes >= 3u && endTok28Ok && readWord(cmd + 36u) >= 4u);
            const bool isFastBlit152 = (end >= 152u && readWord(cmd + 28u) == 0x30001u &&
                                        readWord(cmd + 84u) == 0x10005u && readWord(cmd + 112u) == 0x10001u &&
                                        readWord(cmd + 116u) >= 40u && readWord(cmd + 116u) <= 512u &&
                                        !(readWord(cmd + 116u) & 3u) && 112u + readWord(cmd + 116u) == end);
            const bool isSyncHint116 = (end >= 116u && (readWord(cmd + 28u) == 0x1001eu || readWord(cmd + 28u) == 0x1001fu) &&
                                        readWord(cmd + 32u) == 48u && readWord(cmd + 76u) == 0x10001u &&
                                        readWord(cmd + 80u) >= 40u && readWord(cmd + 80u) <= 512u &&
                                        !(readWord(cmd + 80u) & 3u) && 76u + readWord(cmd + 80u) == end);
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
            bool isExplicitBlitSub = isFastBlit152 ||
                                     (end >= 184u && readWord(cmd + 28u) == 0x10003u && readWord(cmd + 60u) == 0x30001u);
            if (!isExplicitBlitSub && !isEmptySync68 && !isInlineFill68) {
                bool hasBlitTok = false, hasRtTok = false;
                for (U32 tp = 28u; tp + 8u <= end; ) {
                    const U32 tk = readWord(cmd + tp), tsz = readWord(cmd + tp + 4u);
                    if (tsz < 12u || tsz > end-tp || (tsz % 4)) break;
                    if (tk == 0x30002u || tk == 0x30003u || tk == 0x30001u) hasBlitTok = true;
                    if (tk == 0x10004u) hasRtTok = true;
                    tp += tsz;
                }
                isExplicitBlitSub = (hasBlitTok && !hasRtTok);
            }
            if (isSyncHint116) {
                scanSubSegmentStateBase(entries, groupCount, cmd, end, curInstID, curDynID, curSurfID);
                const U32 bRef = readWord(cmd + 12u);
                const U32 bBase = readWord(cmd + 16u);
                const U32 bID = validRef(bRef) ? slotID(bRef) : 0u;
                if (bBase) { batchCursorDw = bBase / 4u; prevBatchID = bID; }
                else if (bID != prevBatchID) { batchCursorDw = 0u; prevBatchID = bID; }
                batchCursorDw += readWord(cmd + 88u);
                curSubOff += subBytes;
                continue;
            }
            if (isExplicitBlitSub || isEmptySync68 || isInlineFill68) {
                BlitPlan &dstBlit = sawRenderSub ? out.postBlit : out.preBlit;
                bool &hasBlitFlag = sawRenderSub ? out.hasPostBlit : out.hasPreBlit;
                const U32 savedCount = dstBlit.count;
                const bool savedNoOp = dstBlit.isNoOp;
                U32 bStep = 0u, bFailPos = 0u;
                if (planBlitsSubSegment(entries, groupCount, totalRes, cmd, end,
                                        [&](U32 id) { return pool.metaOf(id); },
                                        [&](U32 id, U32 &len) { return pool.driverBytesOf(id, len); },
                                        [&](U32 id) { return pool.vaOf(id); },
                                        dstBlit, &bStep, hasBlitFlag, curInstID, curDynID, curSurfID, &bFailPos)) {
                    scanSubSegmentStateBase(entries, groupCount, cmd, end, curInstID, curDynID, curSurfID);
                    if (!dstBlit.isNoOp && dstBlit.count > 0u) {
                        hasBlitFlag = true;
                        if (sawRenderSub) sawNonEmptyPostBlit = true;
                    }
                    curSubOff += subBytes;
                    continue;
                }
                dstBlit.count = savedCount;
                dstBlit.isNoOp = savedNoOp;
                if (isExplicitBlitSub) {
                    out.badSubInfo = ((sub & 0xFFu) << 24) | ((bStep & 0xFFFu) << 12) | (bFailPos & 0xFFFu);
                    const U32 dOff = (bFailPos < end) ? bFailPos : 0u;
                    const U32 dRem = end - dOff;
                    const U32 dLen = (dRem < sizeof(out.badSubCmdDump)) ? dRem : U32(sizeof(out.badSubCmdDump));
                    if (dLen) {
                        __builtin_memcpy(out.badSubCmdDump, cmd + dOff, dLen);
                        out.badSubCmdLen = dLen;
                    }
                    return fail(28u, (sawRenderSub ? 0x20000u : 0x10000u) | ((bStep & 0xFFu) << 8) | (sub & 0xFFu));
                }
            }
        }
        if (sawNonEmptyPostBlit) return fail(28u, 0x31000u | (sub & 0xFFFu));
        sawRenderSub = true;
        U32 batchRef = readWord(cmd + 12u);
        U32 batchBaseBytes = readWord(cmd + 16u);
        if (readWord(cmd + 8u) || (batchRef && !validRef(batchRef)) ||
            (batchBaseBytes & 3u) || (readWord(cmd + 24u) & ~1u))
            return fail(2u, 0x10000u);

        auto *statePatches = out.statePatches; U32 statePatchCount = 0;
        auto *rtPatches    = out.rtPatches;    U32 rtPatchCount    = 0;
        auto *rtRelocs     = out.rtRelocs;     U32 rtRelocCount    = 0;
        auto *vsBufBinds   = out.vsBufBinds;   U32 vsBufBindCount   = 0;
        auto *psConstBinds = out.psConstBinds; U32 psConstBindCount = 0;
        auto *psTexBinds   = out.psTexBinds;   U32 psTexBindCount   = 0;
        auto *hwVbPatches  = out.hwVbPatches;  U32 hwVbPatchCount  = 0;
        auto *ibPatches    = out.ibPatches;    U32 ibPatchCount    = 0;
        auto *clearVbs     = out.clearVbs;     U32 clearVbCount    = 0;

        bool subHasDepth = false, subHasStencil = false;
        struct PendingResolveRef { U32 srcRef, srcLvlSlc, dstRef, dstLvlSlc, genFmt; };
        PendingResolveRef subResolves[8] = {};
        U32 subResolveCount = 0u;
        U32 pos = 28u;
        bool chainDone = false;
        U32 chainSegIdx = 0u;
        while (!chainDone) {
        if (++chainSegIdx > 16u) return fail(3u, 0x1c0000u);
        U32 batchLenDw = 0u;
        U32 nextBatchRef = 0u, nextBatchBaseBytes = 0u;
        bool sawEnd = false, sawChain = false;
        while (pos + 8u <= end) {
            const U32 tok = readWord(cmd + pos), sz = readWord(cmd + pos + 4);
            if (sz < 12u || sz > end-pos || (sz % 4)) return fail(21u, sz);
            const U32 batchDw = readWord(cmd + pos + 8);
            if (tok == 0x10000u && sz == 28u) {
                // Wave 116: mid-subsegment MI_BATCH_BUFFER_START batch-buffer chain token!
                // w3=+12 nextBatchRef, w4=+16 nextBatchBaseBytes, w5=+20 prevBatchEndDw.
                nextBatchRef       = readWord(cmd + pos + 12u);
                nextBatchBaseBytes = readWord(cmd + pos + 16u);
                batchLenDw         = readWord(cmd + pos + 20u);
                if (!validRef(nextBatchRef) || (nextBatchBaseBytes & 3u) || !batchLenDw)
                    return fail(3u, 0x1c0000u);
                pos += sz;
                sawEnd = true;
                sawChain = true;
                break;
            } else if (tok == 0x10003u && sz == 32u) {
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
                U32 rt1Ref = 0u, rt1Surf = 0u, rt1Off = 0u;
                if (rtCount >= 2u) {
                    const U32 candRef = readWord(cmd + pos + 56);
                    if (candRef != 0u && validRef(candRef)) {
                        rt1Ref  = candRef;
                        rt1Surf = readWord(cmd + pos + 60);
                        rt1Off  = readWord(cmd + pos + 64);
                    }
                }
                if (rtPatchCount < 512u)
                    rtPatches[rtPatchCount++] = {batchDw, rtRef, rtSurf, rtOff, rt1Ref, rt1Surf, rt1Off};
                for (U32 rk = 0u; rk < rtCount && rtRelocCount < 2048u; ++rk) {
                    const U32 eRef  = readWord(cmd + pos + 32u + rk * 24u);
                    const U32 eSurf = readWord(cmd + pos + 36u + rk * 24u);
                    const U32 eOff  = readWord(cmd + pos + 40u + rk * 24u);
                    if (eRef != 0u && validRef(eRef))
                        rtRelocs[rtRelocCount++] = {batchDw, eRef, eSurf, eOff};
                }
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
                    if (hwVbPatchCount < 1024u)
                        hwVbPatches[hwVbPatchCount++] = {batchDw, vbRef, vbOff, vbLen, k};
                }
            } else if (tok == 0x10007u && sz == 24u) {
                const U32 ibRef = readWord(cmd + pos + 12);
                const U32 ibLen = readWord(cmd + pos + 16);
                const U32 ibOff = readWord(cmd + pos + 20);
                if (!validRef(ibRef)) return fail(3u, 0x1007u);
                if (ibPatchCount < 1024u)
                    ibPatches[ibPatchCount++] = {batchDw, ibRef, ibOff, ibLen, 0u};
            } else if (tok == 0x1000du && sz >= 32u) {
                const U32 cnt = readWord(cmd + pos + 16) & 0xFFFFu;
                if (!cnt || 20u + cnt * 12u != sz) return fail(24u, (cnt << 16) | (sz & 0xFFFFu));
                for (U32 k = 0; k < cnt; ++k) {
                    const U32 ref     = readWord(cmd + pos + 20u + k * 12u);
                    const U32 surfOff = readWord(cmd + pos + 24u + k * 12u);
                    const U32 resOff  = readWord(cmd + pos + 28u + k * 12u);
                    if (!validRef(ref)) return fail(3u, 0x100du);
                    if (vsBufBindCount < 2048u)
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
                    if (psConstBindCount < 2048u)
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
                    if (psTexBindCount < 2048u)
                        psTexBinds[psTexBindCount++] = {batchDw, ref, surfOff, resOff};
                }
            } else if (tok == 0x1000au && sz == 32u) {
                const U32 sRef = readWord(cmd + pos + 12);
                if (!validRef(sRef)) return fail(3u, 0x100au);
                subHasStencil = true;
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
            } else if (tok == 0x30001u && sz == 56u && (((readWord(cmd + pos + 52) >> 16) & 0xFFu) == 4u)) {
                // Inline generateMipmaps blit token inside a render sub-segment (mip 0 already populated).
            } else if (tok == 0x10001u && sz >= 40u && sz <= 512u && !(sz & 3u)) {
                if (pos + sz != end) return fail(3u, tok);
                batchLenDw = readWord(cmd + pos + 12);
                // Wave 130: Parse AppleIntelICLGraphicsMTLDriver kernel MSAA resolve descriptors
                // embedded in 0x10001 (sCommandBufferEnd):
                //   +24 (dw[6]): resolve mask (bits 0..7 = color0..7 resolves, bit 8 = depth resolve)
                //   +36 (dw[9]): high16 = 0x1 when extended, low16 = count of 24-byte descriptors at +40
                const U32 endMask = readWord(cmd + pos + 24u);
                const U32 endDescHdr = readWord(cmd + pos + 36u);
                const U32 colorResolveMask = endMask & 0xFFu;
                const U32 numDesc = endDescHdr & 0xFFFFu;
                if (colorResolveMask && (endDescHdr >> 16) == 1u && numDesc >= 2u &&
                    40u + numDesc * 24u <= sz) {
                    U32 colorPairs = 0u;
                    for (U32 b = 0u; b < 8u; ++b)
                        if ((colorResolveMask & (1u << b)) != 0u) ++colorPairs;
                    if (colorPairs * 2u <= numDesc) {
                        for (U32 pi = 0u; pi < colorPairs && subResolveCount < 8u; ++pi) {
                            const U32 sOff = pos + 40u + (pi * 2u) * 24u;
                            const U32 dOff = sOff + 24u;
                            const U32 sRef = readWord(cmd + sOff + 8u);
                            const U32 sLS  = readWord(cmd + sOff + 12u);
                            const U32 sFmt = readWord(cmd + sOff + 16u);
                            const U32 dRef = readWord(cmd + dOff + 8u);
                            const U32 dLS  = readWord(cmd + dOff + 12u);
                            const U32 dFmt = readWord(cmd + dOff + 16u);
                            if (sRef != dRef && validRef(sRef) && validRef(dRef) && sFmt == dFmt)
                                subResolves[subResolveCount++] = {sRef, sLS, dRef, dLS, sFmt};
                        }
                    }
                }
                sawEnd = true;
                chainDone = true;
            } else {
                const U32 opHint = (tok == 0x30001u && sz >= 56u) ? ((readWord(cmd + pos + 52) >> 16) & 0xFu) : 0u;
                if (tok == 0x30001u)
                    out.badTok30001 = ((end & 0xFFFFu) << 16) | ((pos & 0xFFu) << 8) | ((readWord(cmd + 28u) & 0xFFu));
                out.badSubInfo = ((sub & 0xFFu) << 24) | ((pos & 0xFFFu) << 12) | (end & 0xFFFu);
                const U32 dOff = (pos >= 32u && pos + 64u <= end) ? (pos - 32u) : 0u;
                const U32 dLen = (end > dOff) ? ((end - dOff < sizeof(out.badSubCmdDump)) ? (end - dOff) : U32(sizeof(out.badSubCmdDump))) : 0u;
                if (dLen) {
                    __builtin_memcpy(out.badSubCmdDump, cmd + dOff, dLen);
                    out.badSubCmdLen = dLen;
                }
                return fail(3u, (opHint << 28) | ((sz & 0xFFFu) << 16) | (tok & 0xFFFFu));
            }
            pos += sz;
        }
        if (!sawEnd)
            return fail(4u, (curInstID?1u:0u)|(curSurfID?2u:0u)|((rtPatchCount||prevSubRtID)?4u:0u)|(sawEnd?8u:0u)|(batchLenDw?16u:0u));
        if (!batchLenDw || (isEmptyTail && !sawChain && !rtPatchCount && !prevSubRtID)) {
            if (statePatchCount) {
                const auto &lastSp = statePatches[statePatchCount - 1u];
                curInstID = lastSp.instID;
                if (lastSp.dynID) curDynID = lastSp.dynID;
                curSurfID = lastSp.surfID;
            }
            const U32 batchID = slotID(batchRef);
            if (batchBaseBytes) { batchCursorDw = batchBaseBytes / 4u; prevBatchID = batchID; }
            else if (batchID && batchID != prevBatchID) { batchCursorDw = 0u; prevBatchID = batchID; }
            batchCursorDw += batchLenDw;
            break;
        }

        const U32 batchID = slotID(batchRef);
        if (batchBaseBytes) { batchCursorDw = batchBaseBytes / 4u; prevBatchID = batchID; }
        else if (batchID != prevBatchID) { batchCursorDw = 0u; prevBatchID = batchID; }
        U32 batchBytes = 0u;
        const unsigned char *batchBase = pool.driverBytesOf(batchID, batchBytes);
        if (batchBase && batchCursorDw && batchLenDw > batchCursorDw &&
            (U64(batchCursorDw) + batchLenDw) * 4u > batchBytes && U64(batchLenDw) * 4u <= batchBytes)
            batchLenDw -= batchCursorDw;
        if (!batchBase || (U64(batchCursorDw) + batchLenDw) * 4u > batchBytes)
            return fail(27u, ((sub & 0xFFu) << 24) | ((batchCursorDw & 0xFFFu) << 12) | (batchLenDw & 0xFFFu));
        const unsigned char *batch = batchBase + U64(batchCursorDw) * 4u;
        const U32 limit = batchLenDw * 4u;

        auto resolveRt = [&](U32 drawDw, U32 &outRtID, ResourceMeta &outMeta,
                             U32 &outBaseOff, bool &outIsHeap,
                             bool &outHasRt1, U32 &outRt1ID, ResourceMeta &outRt1Meta,
                             U32 &outRt1Off, bool &outRt1IsHeap,
                             U32 *outRt0SurfOff = nullptr, U32 *outRt1SurfOff = nullptr,
                             bool *outPromotedRt1 = nullptr) -> bool {
            outBaseOff = 0u; outIsHeap = false;
            outHasRt1 = false; outRt1ID = 0u; outRt1Meta = {}; outRt1Off = 0u; outRt1IsHeap = false;
            if (outRt0SurfOff) *outRt0SurfOff = 0u;
            if (outRt1SurfOff) *outRt1SurfOff = 0u;
            if (outPromotedRt1) *outPromotedRt1 = false;
            if (!rtPatchCount) {
                if (!prevSubRtID) return fail(10u, 0x10000u);
                outRtID = prevSubRtID;
                outMeta = prevSubRtMeta;
                outBaseOff = prevSubRtOff;
                outIsHeap = prevSubRtHeap;
                outHasRt1 = prevSubHasRt1;
                outRt1ID = prevSubRt1ID;
                outRt1Meta = prevSubRt1Meta;
                outRt1Off = prevSubRt1Off;
                outRt1IsHeap = prevSubRt1Heap;
                return true;
            }
            U32 rtSurfID = curSurfID, rtInstID = curInstID, rtDynID = curDynID;
            for (U32 sp = 0; sp < statePatchCount; ++sp) {
                if (statePatches[sp].batchDw <= drawDw) {
                    rtInstID = statePatches[sp].instID;
                    rtDynID  = statePatches[sp].dynID;
                    rtSurfID = statePatches[sp].surfID;
                }
            }
            U32 rtSurfBytes = 0u;
            const auto *rtSurf=RenderStateBases::view(pool,rtSurfID,bases.surface,rtSurfBytes);
            U32 errDet = 0u;
            bool handledByBti = false;
            if (!resolveRtByBtiHelper(pool, entries, batchRef, batchID, psBtOff, drawDw,
                                      rtRelocs, rtRelocCount, rtSurf, rtSurfBytes,
                                      rtInstID, rtDynID, rtSurfID,
                                      subHasDepth, subHasStencil, prevDrawRtID,
                                      out.parseCandRt1Meta, out.parsePartnerRtMeta,
                                      outRtID, outMeta, outBaseOff, outIsHeap,
                                      outHasRt1, outRt1ID, outRt1Meta, outRt1Off, outRt1IsHeap,
                                      outRt0SurfOff, outRt1SurfOff, outPromotedRt1,
                                      handledByBti, &errDet))
                return fail(10u, errDet);
            if (!handledByBti) {
                const RenderPlan::RtPatch *rp = &rtPatches[0];
                for (U32 i = 0; i < rtPatchCount; ++i)
                    if (rtPatches[i].batchDw <= drawDw) rp = &rtPatches[i];
                if (outRt0SurfOff) *outRt0SurfOff = rp->surfOff;
                if (outRt1SurfOff) *outRt1SurfOff = rp->rt1SurfOff;
                const bool allowLargeColor = !subHasDepth && (rp->rt1Slot == 0u);
                if (!decodeRtEntryHelper(pool, entries, batchRef, batchID, psBtOff,
                                         rp->rtSlot, rp->surfOff, 0u, rtSurf, rtSurfBytes,
                                         rtInstID, rtDynID, rtSurfID, allowLargeColor, subHasStencil,
                                         outRtID, outMeta, outBaseOff, outIsHeap, &errDet))
                    return fail(10u, errDet);
                if (!subHasDepth && rp->rt1Slot != 0u) {
                    U32 cId = 0u, cOff = 0u;
                    bool cHeap = false;
                    ResourceMeta &cMeta = out.parseCandRt1Meta; cMeta = {};
                    if (decodeRtEntryHelper(pool, entries, batchRef, batchID, psBtOff,
                                            rp->rt1Slot, rp->rt1SurfOff, 1u, rtSurf, rtSurfBytes,
                                            rtInstID, rtDynID, rtSurfID, false, false,
                                            cId, cMeta, cOff, cHeap, nullptr) &&
                        cMeta.width == outMeta.width && cMeta.height == outMeta.height &&
                        !(cId == outRtID && cOff == outBaseOff)) {
                        outHasRt1 = true;
                        outRt1ID = cId; outRt1Meta = cMeta; outRt1Off = cOff; outRt1IsHeap = cHeap;
                    }
                }
            }
            prevSubRtID = outRtID; prevSubRtMeta = outMeta; prevSubRtOff = outBaseOff; prevSubRtHeap = outIsHeap;
            prevSubHasRt1 = outHasRt1; prevSubRt1ID = outRt1ID; prevSubRt1Meta = outRt1Meta;
            prevSubRt1Off = outRt1Off; prevSubRt1Heap = outRt1IsHeap;
            return true;
        };

        auto readPushConstants = [&](const unsigned char *pkt, U32 maxGrfs, U32 *dstWords, U32 &outGrfs,
                                     U32 *outErr = nullptr) -> bool {
            return readPushConstantsHelper(pool, entries, groupCount, pkt, maxGrfs, dstWords, outGrfs, outErr);
        };

        bool subResolvedRt = false;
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

            if ((hdr & 0xffff0000u)==0x61010000u && dwords>=12u) {
                bases.update(batch+o);
            } else if (hdr == 0x78100007u && dwords >= 9u) {
                vsKsp = readWord(batch + o + 4);
                vsEn  = (readWord(batch + o + 28) & 1u) != 0u;
            } else if (hdr == 0x7820000au && dwords >= 12u) {
                const U32 psDw3 = readWord(batch + o + 12);
                const U32 psDw4 = readWord(batch + o + 16);
                const U32 psDw5 = readWord(batch + o + 20);
                const U32 psDw7 = readWord(batch + o + 28);
                psKsp             = readWord(batch + o + 4);
                psKsp2            = readWord(batch + o + 40);
                psDw6Raw          = readWord(batch + o + 24);
                psSamplerCountEnc = (psDw3 >> 27) & 7u;
                psScratchEnc      = ((psDw4 | psDw5) != 0u) ? static_cast<unsigned char>(1u + (psDw4 & 0xFu)) : 0u;
                psSimd8           = (psDw6Raw & 1u) != 0u;
                psSimd16          = !psSimd8 && ((psDw6Raw & 2u) != 0u);
                psFastClearEn     = ((psDw6Raw >> 8) & 1u) != 0u;
                psPushConstEn     = ((psDw6Raw >> 11) & 1u) != 0u;
                psAttrStartGrf    = (psDw7 >> 16) & 0x7Fu;
                psAttrStartGrf2   = psDw7 & 0x7Fu;
            } else if (hdr == 0x784f0000u && dwords >= 2u) {
                const U32 peDw1 = readWord(batch + o + 4);
                psValid             = (peDw1 >> 31) != 0u;
                psComputedDepthMode = (peDw1 >> 26) & 3u;
                psKillsPixel        = ((peDw1 >> 28) & 1u) != 0u;
                psHasUav            = ((peDw1 >> 2)  & 1u) != 0u;
            } else if (hdr == 0x78140000u && dwords >= 2u) {
                // DW1[20:19] ForceThreadDispatchEnable == 1 (ForceOff). For a pipeline without a fragment
                // function Apple sets only this and leaves the previous draw's 3DSTATE_PS KSP in place.
                wmForceOff = ((readWord(batch + o + 4) >> 19) & 3u) == 1u;
            } else if ((hdr & 0xFFFF00FFu) == 0x78150009u && dwords >= 11u) {
                U32 pcErr = 0u;
                if (!readPushConstants(batch + o, 32u, curVsConst, curVsConstGrfs, &pcErr)) return fail(7u, pcErr);
            } else if ((hdr & 0xFFFF00FFu) == 0x78170009u && dwords >= 11u) {
                if (!readPushConstants(batch + o, 16u, curPsConst, curPsConstGrfs)) {
                    if (nSub == 1u) return fail(8u, 0u);
                    curPsConstGrfs = 99u; // frame-1 multi-pass uber-shader fallback
                }
                psConstSetForDraw = (curPsConstGrfs > 0u);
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
                        if (vp.batchDw == pktDw && vp.entryIdx == bi) {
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
            } else if ((hdr & 0xFFFF00FFu) == 0x78060006u && dwords >= 8u) {
                curStencilBufEn = ((readWord(batch + o + 4) >> 29) & 7u) != 7u;
            } else if ((hdr & 0xFFFF00FFu) == 0x784e0002u && dwords >= 4u) {
                const U32 dw1 = readWord(batch + o + 4);
                const U32 dw2 = readWord(batch + o + 8);
                const U32 dw3 = readWord(batch + o + 12);
                if ((hdr & (1u << 12)) == 0u) {
                    curDepthWrite = (dw1 & 1u) != 0u;
                    curDepthTest  = ((dw1 >> 1) & 1u) != 0u;
                    curDepthCmp   = (dw1 >> 5) & 7u;
                }
                if ((hdr & (1u << 11)) == 0u) {
                    curStencilDw1 = dw1 & ~0x000000E3u;
                }
                if ((hdr & (1u << 10)) == 0u) {
                    curStencilDw2 = (curStencilDw2 & 0xFF00FF00u) | (dw2 & 0x00FF00FFu);
                }
                if ((hdr & (1u << 9)) == 0u) {
                    curStencilDw2 = (curStencilDw2 & 0x00FF00FFu) | (dw2 & 0xFF00FF00u);
                }
                if ((hdr & (1u << 8)) == 0u) {
                    curStencilDw3 = dw3;
                }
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
            } else if (hdr == 0x782b0000u && dwords >= 2u) {
                vsSamplerOff = readWord(batch + o + 4) & ~0x1Fu;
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
                psHasWriteableRt = ((dw1 >> 30) & 1u) != 0u;
                blendEn = ((dw1 >> 29) & 1u) != 0u;
                const bool indepAlpha = ((dw1 >> 7) & 1u) != 0u;
                srcCol  = (dw1 >> 14) & 0x1Fu;
                dstCol  = (dw1 >> 9)  & 0x1Fu;
                const U32 rawSrcAlp = (dw1 >> 24) & 0x1Fu;
                const U32 rawDstAlp = (dw1 >> 19) & 0x1Fu;
                srcAlp  = indepAlpha ? rawSrcAlp : srcCol;
                dstAlp  = indepAlpha ? rawDstAlp : dstCol;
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

                if (!rtPatchCount && !prevSubRtID) {
                    if (subHasDepth || subHasStencil || curStencilBufEn) {
                        if (!vsEn && flags == 0u && topo == 0x0fu && vCount == 3u) {
                            if ((curStencilDw1 & (1u << 2)) != 0u) {
                                pendingClearStencil = true;
                                pendingClearStencilVal = (curStencilDw3 >> 8) & 0xFFu;
                            }
                        } else {
                            ++out.skippedDraws;
                            out.lastSkipInfo = (3u << 28) | ((sub & 0xFFu) << 16) | (vCount & 0xFFFFu);
                            psConstSetForDraw = false;
                        }
                        o += dwords * 4u;
                        continue;
                    }
                    if (!vsEn && flags == 0u && topo == 0x0fu && vCount == 3u && !psHasWriteableRt) {
                        o += dwords * 4u;
                        continue;
                    }
                    return fail(4u, (curInstID?1u:0u)|(curSurfID?2u:0u)|(sawEnd?8u:0u)|(batchLenDw?16u:0u));
                }

                U32 rtID = 0u, rtBaseOff = 0u, rt1ID = 0u, rt1BaseOff = 0u;
                U32 rt0SurfOff = 0u, rt1SurfOff = 0u;
                bool rtIsHeap = false, hasRt1 = false, rt1IsHeap = false, promotedRt1 = false;
                ResourceMeta &rtMeta = out.parseCurRtMeta; rtMeta = {};
                ResourceMeta &rt1Meta = out.parseCurRt1Meta; rt1Meta = {};
                if (!resolveRt(drawDw, rtID, rtMeta, rtBaseOff, rtIsHeap,
                               hasRt1, rt1ID, rt1Meta, rt1BaseOff, rt1IsHeap,
                               &rt0SurfOff, &rt1SurfOff, &promotedRt1)) return false;
                subResolvedRt = true;

                if (!vsEn && flags == 0u && topo == 0x0fu && vCount == 3u) {
                    if (!processClearDrawHelper(pool, entries, groupCount, drawDw, vStart,
                                                curSurfID, curDynID, bases, statePatches, statePatchCount,
                                                clearVbs, clearVbCount, hwVbPatches, hwVbPatchCount,
                                                psBtOff, blendStateOff, psHasWriteableRt, psFastClearEn,
                                                curVbStride, curVbVa0, curStencilDw1, curStencilDw3,
                                                rtID, rtBaseOff, rtIsHeap, rtMeta, rt0SurfOff,
                                                hasRt1, rt1ID, rt1BaseOff, rt1IsHeap, rt1Meta, rt1SurfOff,
                                                pendClears, pendingClear, pendingClearRtID, pendingClearRtOff,
                                                pendingClearRtHeap, pendingClearMeta, pendingClearBgra, pendingClearRgbaBits,
                                                curClearDepthBits, pendingClearStencil, pendingClearStencilVal))
                        return fail(11u, (curVbStride << 16) | (hwVbPatchCount & 0xFFu) | ((vStart & 0xFFu) << 8));
                } else if (vsEn && (psSimd8 || psSimd16 || wmForceOff || !psValid) && vCount <= 65520u && topo >= 1u && topo <= 6u) {
                    const bool noPs = wmForceOff || !psValid;
                    if (out.drawCount >= RenderPlan::MaxDraws) return fail(13u, out.drawCount);
                    U32 instID = curInstID, dynID = curDynID, surfID = curSurfID;
                    for (U32 sp = 0; sp < statePatchCount; ++sp) {
                        if (statePatches[sp].batchDw <= drawDw) {
                            instID = statePatches[sp].instID;
                            dynID  = statePatches[sp].dynID;
                            surfID = statePatches[sp].surfID;
                        }
                    }
                    if (!instID || !surfID)
                        return fail(4u, (instID?1u:0u)|(surfID?2u:0u)|((rtPatchCount||prevSubRtID)?4u:0u)|(sawEnd?8u:0u)|(batchLenDw?16u:0u));
                    U32 instBytes = 0, dynBytes = 0, surfBytes = 0;
                    const unsigned char *inst = pool.driverBytesOf(instID, instBytes);
                    bool rebased=false;
                    const auto *dyn=RenderStateBases::view(pool,dynID,bases.dynamic,dynBytes,&rebased);
                    const auto *surf=RenderStateBases::view(pool,surfID,bases.surface,surfBytes,&rebased);
                    if (!inst || !surf) return fail(29u, (inst ? 1u : 0u) | (surf ? 2u : 0u));
                    const U32 instOffset=RenderStateBases::offset(bases.instruction,pool.vaOf(instID),instBytes);
                    if (instOffset || rebased) ++out.rebasedDraws;

                    const U32 curRtLod = (rtMeta.surfMeta & 0x80000000u) ? (rtMeta.surfMeta & 0xFu) : 0u;
                    const U32 effRtW = (rtMeta.width >> curRtLod) ? (rtMeta.width >> curRtLod) : 1u;
                    const U32 effRtH = (rtMeta.height >> curRtLod) ? (rtMeta.height >> curRtLod) : 1u;
                    // Empty hardware scissor rect discards 100% of fragments; skip cleanly rather than
                    // letting the draw render unclipped! Preserve pendingClear for any subsequent draw.
                    if (curScissorEn && dyn && U64(scissorOff) + 8u <= dynBytes) {
                        const U32 s0 = readWord(dyn + scissorOff + 0u);
                        const U32 s1 = readWord(dyn + scissorOff + 4u);
                        const U32 scMinX = s0 & 0xFFFFu, scMinY = s0 >> 16;
                        const U32 scMaxX = s1 & 0xFFFFu, scMaxY = s1 >> 16;
                        if (scMinX > scMaxX || scMinY > scMaxY ||
                            scMinX >= effRtW || scMinY >= effRtH) {
                            psConstSetForDraw = false;
                            o += dwords * 4u;
                            continue;
                        }
                    }

                    // Honor 3DSTATE_PS DW6[11] PushConstantEnable so stale curPsConstGrfs from an earlier
                    // draw never shifts SBE attributes on draws with PushConstantEnable=0 (preserving legacy
                    // synthetic tests where MaxThreadsPerPsd DW6[31:23]==0 and 0x78170009 was set for this draw).
                    const bool psPushConstEffective =
                        psPushConstEn || ((psDw6Raw >> 23) == 0u && psConstSetForDraw);
                    const U32 drawPsConstGrfs = (psPushConstEffective && !noPs) ? curPsConstGrfs : 0u;
                    const U32 drawSbeAttrs = noPs ? 1u : sbeAttrs; // 3DSTATE_SBE is stale too without a PS

                    if (nSub > 1u && (drawPsConstGrfs > 16u || drawSbeAttrs > 16u)) {
                        ++out.skippedDraws;
                        out.lastSkipInfo = (1u << 28) | ((drawSbeAttrs & 0xFFu) << 16) | (drawPsConstGrfs & 0xFFFFu);
                        psConstSetForDraw = false;
                        o += dwords * 4u;
                        continue;
                    }
                    if (drawSbeAttrs > 16u || drawPsConstGrfs > 16u)
                        return fail(14u, (drawSbeAttrs << 16) | drawPsConstGrfs);
                    auto &dr = out.draws[out.drawCount];
                    zeroDrawPlanMeta(dr);
                    // Keep the allocation-relative KSP in the shader cache key.
                    auto shaderOffset=[&](U32 ksp) { return ksp<instBytes-instOffset ? instOffset+ksp : instBytes; };
                    const U32 vsEntry=shaderOffset(vsKsp), psEntry=shaderOffset(psKsp), altEntry=shaderOffset(psKsp2);
                    const bool vsOk = extractRenderShaderHelper(out, inst, instBytes, instID, vsEntry, dr.vs, dr.vsBytes, dr.vsBigOff);
                    dr.noPs = noPs;
                    bool psOk = vsOk && (noPs || extractRenderShaderHelper(out, inst, instBytes, instID, psEntry, dr.ps, dr.psBytes, dr.psBigOff));
                    bool usedPsKsp2 = false;
                    if (vsOk && !psOk && (psDw6Raw & 2u) && psKsp2 && psKsp2 != psKsp &&
                        extractRenderShaderHelper(out, inst, instBytes, instID, altEntry, dr.ps, dr.psBytes, dr.psBigOff)) {
                        psOk = true;
                        usedPsKsp2 = true;
                    }
                    if (!vsOk || !psOk) {
                        const U32 diag = recordBadPsDiagHelper(out, inst, instBytes, vsOk, vsEntry, psEntry, altEntry, psDw6Raw);
                        if (nSub > 1u) {
                            ++out.skippedDraws;
                            out.lastSkipInfo = (2u << 28) | (diag & 0x0FFFFFFFu);
                            psConstSetForDraw = false;
                            o += dwords * 4u;
                            continue;
                        }
                        return fail(15u, diag);
                    }
                    if (usedPsKsp2) dr.psSimd16 = true;
                    dr.targetID            = rtID;
                    dr.targetOffset        = rtBaseOff;
                    dr.targetSurfMeta      = rtMeta.surfMeta;
                    dr.targetWidth         = rtMeta.width;
                    dr.targetHeight        = rtMeta.height;
                    dr.targetPitch         = rtMeta.pitch;
                    dr.targetBpp           = rtMeta.bpp;
                    dr.targetGenFormat     = rtMeta.genFormat;
                    dr.targetIsTileY       = rtMeta.isTileY;
                    dr.targetIsHeapBacking = rtIsHeap;
                    const U32 rt1Lod = (hasRt1 && (rt1Meta.surfMeta & 0x80000000u)) ? (rt1Meta.surfMeta & 0xFu) : 0u;
                    const int rt0ClrIdx = findPendingClear(rtID, rtBaseOff, curRtLod);
                    const int rt1ClrIdx = hasRt1 ? findPendingClear(rt1ID, rt1BaseOff, rt1Lod) : -1;
                    // One allocation can be rebound as distinct color views.
                    // Stage 4 emits one format and pitch per pass, so grouping
                    // solely by handle would apply the preceding view to both.
                    const auto &previous=out.draws[out.drawCount ? out.drawCount-1u : 0u];
                    dr.passStart           = (out.drawCount == 0u) || forcePassStartAfterResolve ||
                                              (rtID != prevDrawRtID) || (rtBaseOff != prevDrawRtOff) ||
                                              (previous.targetGenFormat!=dr.targetGenFormat) ||
                                              (previous.targetWidth!=dr.targetWidth || previous.targetHeight!=dr.targetHeight) ||
                                              (previous.targetPitch!=dr.targetPitch || previous.targetBpp!=dr.targetBpp) ||
                                              (previous.targetIsTileY!=dr.targetIsTileY) ||
                                              (rtMeta.surfMeta != prevDrawRtSurfMeta) ||
                                              (hasRt1 != prevDrawHasRt1) ||
                                              (hasRt1 && (rt1ID != prevDrawRt1ID || rt1BaseOff != prevDrawRt1Off ||
                                                          previous.rt1Width!=rt1Meta.width || previous.rt1Height!=rt1Meta.height ||
                                                          previous.rt1Bpp!=rt1Meta.bpp ||
                                                          previous.rt1GenFormat!=rt1Meta.genFormat || previous.rt1Pitch!=rt1Meta.pitch ||
                                                          previous.rt1IsTileY!=rt1Meta.isTileY ||
                                                          rt1Meta.surfMeta != prevDrawRt1SurfMeta)) ||
                                             (rt0ClrIdx >= 0) || (rt1ClrIdx >= 0);
                    forcePassStartAfterResolve = false;
                    if (rt0ClrIdx >= 0) {
                        auto &ce = pendClears[rt0ClrIdx];
                        dr.doClear        = true;
                        dr.hasClearRgba   = true;
                        dr.clearBgra      = ce.bgra;
                        __builtin_memcpy(dr.clearRgbaBits, ce.rgbaBits, 16u);
                        dr.clearDepthBits = subHasDepth ? ce.depthBits : curClearDepthBits;
                        ce.valid          = false;
                        if (pendingClearRtID == rtID && pendingClearRtOff == rtBaseOff &&
                            ((pendingClearMeta.surfMeta & 0xFu) == curRtLod))
                            pendingClear = false;
                    } else {
                        dr.clearDepthBits = curClearDepthBits;
                    }
                    dr.hasRt1             = hasRt1;
                    if (hasRt1) {
                        dr.rt1ID            = rt1ID;
                        dr.rt1Offset        = rt1BaseOff;
                        dr.rt1SurfMeta      = rt1Meta.surfMeta;
                        dr.rt1Width         = rt1Meta.width;
                        dr.rt1Height        = rt1Meta.height;
                        dr.rt1Pitch         = rt1Meta.pitch;
                        dr.rt1Bpp           = rt1Meta.bpp;
                        dr.rt1GenFormat     = rt1Meta.genFormat;
                        dr.rt1IsTileY       = rt1Meta.isTileY;
                        dr.rt1IsHeapBacking = rt1IsHeap;
                        if (rt1ClrIdx >= 0) {
                            auto &ce1 = pendClears[rt1ClrIdx];
                            dr.doClearRt1 = true;
                            __builtin_memcpy(dr.clearRt1RgbaBits, ce1.rgbaBits, 16u);
                            ce1.valid = false;
                        }
                    }
                    dr.hasStencil         = (subHasStencil || curStencilBufEn);
                    if (dr.hasStencil) {
                        dr.stencilDw1 = curStencilDw1;
                        dr.stencilDw2 = curStencilDw2;
                        dr.stencilDw3 = curStencilDw3;
                        if (pendingClearStencil) {
                            dr.doClearStencil = true;
                            dr.clearStencil   = pendingClearStencilVal;
                            pendingClearStencil = false;
                        }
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
                    prevDrawRtSurfMeta = rtMeta.surfMeta;
                    prevDrawHasRt1 = hasRt1;
                    prevDrawRt1ID = rt1ID;
                    prevDrawRt1Off = rt1BaseOff;
                    prevDrawRt1SurfMeta = rt1Meta.surfMeta;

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
                    populateDrawDynStateHelper(dr, dyn, dynBytes, blendStateOff, ccStateOff, sfClipVpOff, ccVpOff,
                                               scissorOff, curScissorEn, hasRt1, promotedRt1, effRtW, effRtH);
                    dr.sbeAttrs            = drawSbeAttrs;
                    if (!noPs) {
                        dr.sbePointSpriteMask  = sbePointSpriteMask;
                        dr.sbeConstInterpMask  = sbeConstInterpMask;
                        dr.psAttrStartGrf      = (usedPsKsp2 && psAttrStartGrf2) ? psAttrStartGrf2 : psAttrStartGrf;
                        dr.psSimd16            = psSimd16 || usedPsKsp2;
                        dr.psKillsPixel        = psKillsPixel;
                        dr.psHasUav            = psHasUav;
                        dr.psComputedDepthMode = subHasDepth ? psComputedDepthMode : 0u;
                        dr.psScratchEnc        = psScratchEnc;
                    }
                    dr.vsConstGrfs    = curVsConstGrfs;
                    dr.psConstGrfs    = drawPsConstGrfs;
                    if (curVsConstGrfs && curVsConstGrfs <= 32u)
                        __builtin_memcpy(dr.vsConstBits, curVsConst, curVsConstGrfs * 32u);
                    if (drawPsConstGrfs && drawPsConstGrfs <= 16u)
                        __builtin_memcpy(dr.psConstBits, curPsConst, drawPsConstGrfs * 32u);
                    // Detect any 64-bit client GPU VAs embedded in vsConstBits or psConstBits!
                    if (!scanA64ConstsHelper(pool, entries, groupCount, dr.vsConstBits, curVsConstGrfs,
                                             dr.vsA64BufID, dr.vsA64BufOff, dr.vsA64BufBytes, dr.vsA64ConstQ, dr.vsA64Count) ||
                        !scanA64ConstsHelper(pool, entries, groupCount, dr.psConstBits, drawPsConstGrfs,
                                             dr.psA64BufID, dr.psA64BufOff, dr.psA64BufBytes, dr.psA64ConstQ, dr.psA64Count))
                        return fail(30u, (dr.vsA64Count << 16) | dr.psA64Count);

                    {
                        U32 vfReason = 0u, vfDetail = 0u;
                        if (!bindDrawHwVertexHelper(pool, entries, out, dr,
                                                    drawDw, flags, topo, vCount, iCount,
                                                    batchID, instID, dynID, surfID,
                                                    curVbStride, curIbFormat, curVeCount, curVeVbIdx,
                                                    hwVbPatches, hwVbPatchCount, ibPatches, ibPatchCount,
                                                    curSgvsVertEn, curSgvsVertElem, curSgvsVertComp,
                                                    curSgvsInstEn, curSgvsInstElem, curSgvsInstComp,
                                                    curSgvsBaseVertEn, curSgvsBaseVertElem, curSgvsBaseVertComp,
                                                    curSgvsBaseInstEn, curSgvsBaseInstElem, curSgvsBaseInstComp,
                                                    curVfCompPacking0, vfReason, vfDetail))
                            return fail(vfReason, vfDetail);
                    }
                    bindDrawVsPsBufsHelper(pool, entries, surf, surfBytes, vsBtOff, psBtOff, drawDw,
                                           vsBufBinds, vsBufBindCount, psConstBinds, psConstBindCount, dr);
                    if (noPs) {
                        for (U32 pb = 0u; pb < RenderDrawPlan::MaxPsBufs; ++pb)
                            dr.psBufID[pb] = dr.psBufOffset[pb] = dr.psBufBytes[pb] = dr.psBufBti[pb] = 0u;
                    } else {
                        bindDrawPsTexHelper(pool, entries, surf, surfBytes, dyn, dynBytes,
                                            psBtOff, psSamplerOff, vsBtOff, vsSamplerOff, drawDw,
                                            batchID, instID, dynID, surfID,
                                            psTexBinds, psTexBindCount, psConstBinds, psConstBindCount,
                                            vsBufBinds, vsBufBindCount, dr);
                        populatePsSamplersHelper(dr, dyn, dynBytes,
                                                 (psSamplerOff != ~0u) ? psSamplerOff : vsSamplerOff,
                                                 psSamplerCountEnc);
                    }
                    psConstSetForDraw = false;
                    const U32 firstSliceIdx = out.drawCount;
                    ++out.drawCount;
                    // Wave 124: Split large HW-vertex-fetch draws (e.g. Maps 22k-vert meshes) into <= 768 KiB A64 slices!
                    if (dr.isHwVertexFetch) {
                        const U32 maxSliceVerts = (dr.hwElemCount > 4u) ? 6144u : 12288u;
                        const U32 effInstCnt = dr.instanceCount ? dr.instanceCount : 1u;
                        if (effInstCnt <= 1u && (dr.topology == 4u || dr.topology == 2u || dr.topology == 1u) &&
                            dr.vertexCount > maxSliceVerts) {
                            const U32 totalV = dr.vertexCount;
                            const U32 baseStart = dr.vertexStart;
                            out.draws[firstSliceIdx].vertexCount = maxSliceVerts;
                            for (U32 done = maxSliceVerts; done < totalV; ) {
                                if (out.drawCount >= RenderPlan::MaxDraws) return fail(16u, out.drawCount);
                                const U32 rem = totalV - done;
                                const U32 take = (rem > maxSliceVerts) ? maxSliceVerts : rem;
                                auto &sd = out.draws[out.drawCount++];
                                sd = out.draws[firstSliceIdx];
                                sd.passStart = false;
                                sd.doClear = false;
                                sd.doClearRt1 = false;
                                sd.doClearStencil = false;
                                sd.vertexStart = baseStart + done;
                                sd.vertexCount = take;
                                done += take;
                            }
                        } else if (effInstCnt > 1u) {
                            const U32 perInstEst = (dr.topology == 5u || dr.topology == 6u)
                                ? ((dr.vertexCount >= 3u) ? (dr.vertexCount - 2u) * 3u : dr.vertexCount)
                                : dr.vertexCount;
                            if (perInstEst > 0u && perInstEst <= maxSliceVerts &&
                                U64(perInstEst) * effInstCnt > maxSliceVerts) {
                                const U32 maxInst = maxSliceVerts / perInstEst;
                                out.draws[firstSliceIdx].instanceCount = maxInst;
                                out.draws[firstSliceIdx].instSliceBase = 0u;
                                for (U32 doneI = maxInst; doneI < effInstCnt; ) {
                                    if (out.drawCount >= RenderPlan::MaxDraws) return fail(16u, out.drawCount);
                                    const U32 remI = effInstCnt - doneI;
                                    const U32 takeI = (remI > maxInst) ? maxInst : remI;
                                    auto &sd = out.draws[out.drawCount++];
                                    sd = out.draws[firstSliceIdx];
                                    sd.passStart = false;
                                    sd.doClear = false;
                                    sd.doClearRt1 = false;
                                    sd.doClearStencil = false;
                                    sd.instanceCount = takeI;
                                    sd.instSliceBase = doneI;
                                    doneI += takeI;
                                }
                            }
                        }
                    }
                } else {
                    return fail(12u, (vsEn?1u:0u) | (psSimd8?2u:0u) | (psSimd16?4u:0u) |
                                ((topo & 0xFFu) << 8) | ((vCount & 0xFFFFu) << 16));
                }
            }
            o += dwords * 4u;
        }
        // Preserve 0x10004 rtPatches -> prevSubRtID even on 0-draw sub-segments so a continuation sub-segment
        // with rtPatchCount==0 cleanly inherits this sub-segment's render target!
        if (rtPatchCount && !subResolvedRt) {
            U32 zRtID = 0u, zRtOff = 0u, zRt1ID = 0u, zRt1Off = 0u;
            bool zRtHeap = false, zHasRt1 = false, zRt1Heap = false;
            const U32 savedRr = out.rejectReason, savedRd = out.rejectDetail;
            out.parseCurRtMeta = {};
            out.parseCurRt1Meta = {};
            if (!resolveRt(~0u, zRtID, out.parseCurRtMeta, zRtOff, zRtHeap,
                           zHasRt1, zRt1ID, out.parseCurRt1Meta, zRt1Off, zRt1Heap)) {
                out.rejectReason = savedRr;
                out.rejectDetail = savedRd;
            }
        }
        // Carry the last 0x10003 inst/dyn/surf state forward to subsequent batch segments / sub-segments.
        if (statePatchCount) {
            const auto &lastSp = statePatches[statePatchCount - 1u];
            curInstID = lastSp.instID;
            if (lastSp.dynID) curDynID = lastSp.dynID;
            curSurfID = lastSp.surfID;
        }
        batchCursorDw += batchLenDw;
        if (sawChain) {
            // Clamp carried-over patch batchDw to 0 so bindings from batch 0 remain visible in batch 1!
            for (U32 k = 0u; k < statePatchCount; ++k) statePatches[k].batchDw = 0u;
            for (U32 k = 0u; k < rtPatchCount; ++k)    rtPatches[k].batchDw = 0u;
            for (U32 k = 0u; k < rtRelocCount; ++k)    rtRelocs[k].batchDw = 0u;
            for (U32 k = 0u; k < vsBufBindCount; ++k)  vsBufBinds[k].batchDw = 0u;
            for (U32 k = 0u; k < psConstBindCount; ++k) psConstBinds[k].batchDw = 0u;
            for (U32 k = 0u; k < psTexBindCount; ++k)  psTexBinds[k].batchDw = 0u;
            for (U32 k = 0u; k < hwVbPatchCount; ++k)  hwVbPatches[k].batchDw = 0u;
            for (U32 k = 0u; k < ibPatchCount; ++k)    ibPatches[k].batchDw = 0u;
            clearVbCount = 0u;
            batchRef = nextBatchRef;
            batchBaseBytes = nextBatchBaseBytes;
        }
        } // while (!chainDone)
        for (U32 ri = 0u; ri < subResolveCount && out.resolveCount < RenderPlan::MaxResolves; ++ri) {
            const auto &sr = subResolves[ri];
            if (sr.srcLvlSlc != 0u || sr.dstLvlSlc != 0u) continue;
            const U32 sID = slotID(sr.srcRef);
            const U32 dID = slotID(sr.dstRef);
            if (!sID || !dID || sID == dID) continue;
            const ResourceMeta sMeta = pool.metaOf(sID);
            const ResourceMeta dMeta = pool.metaOf(dID);
            if (!sMeta.transferable || !dMeta.transferable || !sMeta.width || !sMeta.height || !sMeta.pitch ||
                !dMeta.pitch || !sMeta.bpp || sMeta.width != dMeta.width ||
                sMeta.height != dMeta.height || sMeta.bpp != dMeta.bpp) continue;
            const U64 sNeed = sMeta.isTileY ? (U64((sMeta.height + 31u) & ~31u) * sMeta.pitch)
                                            : (U64(sMeta.height - 1u) * sMeta.pitch + U64(sMeta.width) * sMeta.bpp);
            const U64 dNeed = dMeta.isTileY ? (U64((dMeta.height + 31u) & ~31u) * dMeta.pitch)
                                            : (U64(dMeta.height - 1u) * dMeta.pitch + U64(dMeta.width) * dMeta.bpp);
            if (sNeed > sMeta.length || dNeed > dMeta.length) continue;
            out.resolves[out.resolveCount++] = {
                out.drawCount,
                sID, 0u, dID, 0u,
                sMeta.width, sMeta.height, sMeta.pitch, dMeta.pitch, sMeta.bpp, sr.genFmt,
                sMeta.isTileY, dMeta.isTileY, false, false
            };
            forcePassStartAfterResolve = true;
        }
        curSubOff += subBytes;
    }

    if (curSubOff != totalSegBytes) return fail(17u, 0x10000u | out.drawCount);
    if (!sawRenderSub) {
        if (subBegin > 0u || subEnd < nSub) {
            out.isNoOp = true;
            out.valid  = true;
            return true;
        }
        return fail(28u, 0u);
    }
    if (!out.drawCount) {
        U32 cCnt = 0u;
        for (U32 k = 0u; k < 4u; ++k) {
            if (pendClears[k].valid && pendClears[k].rtID && pendClears[k].meta.width && pendClears[k].meta.height) {
                auto &op = out.clearOnlyOps[cCnt++];
                op.targetID            = pendClears[k].rtID;
                op.targetOffset        = pendClears[k].rtOff;
                op.targetSurfMeta      = pendClears[k].meta.surfMeta;
                op.width               = pendClears[k].meta.width;
                op.height              = pendClears[k].meta.height;
                op.pitch               = pendClears[k].meta.pitch;
                op.bpp                 = pendClears[k].meta.bpp;
                op.genFormat           = pendClears[k].meta.genFormat;
                op.targetIsTileY       = pendClears[k].meta.isTileY;
                op.targetIsHeapBacking = pendClears[k].isHeap;
                op.clearBgra           = pendClears[k].bgra;
                __builtin_memcpy(op.clearRgbaBits, pendClears[k].rgbaBits, 16u);
            }
        }
        if (cCnt > 0u) {
            const auto &op0 = out.clearOnlyOps[0];
            out.targetID            = op0.targetID;
            out.targetOffset        = op0.targetOffset;
            out.targetSurfMeta      = op0.targetSurfMeta;
            out.width               = op0.width;
            out.height              = op0.height;
            out.pitch               = op0.pitch;
            out.bpp                 = op0.bpp;
            out.genFormat           = op0.genFormat;
            out.targetIsTileY       = op0.targetIsTileY;
            out.targetIsHeapBacking = op0.targetIsHeapBacking;
            out.doClear             = true;
            out.clearOnly           = true;
            out.clearOnlyCount      = cCnt;
            out.clearBgra           = op0.clearBgra;
            __builtin_memcpy(out.clearRgbaBits, op0.clearRgbaBits, 16u);
            out.valid               = true;
            return true;
        }
        if (pendingClear && pendingClearRtID && pendingClearMeta.width && pendingClearMeta.height) {
            out.targetID            = pendingClearRtID;
            out.targetOffset        = pendingClearRtOff;
            out.targetSurfMeta      = pendingClearMeta.surfMeta;
            out.width               = pendingClearMeta.width;
            out.height              = pendingClearMeta.height;
            out.pitch               = pendingClearMeta.pitch;
            out.bpp                 = pendingClearMeta.bpp;
            out.genFormat           = pendingClearMeta.genFormat;
            out.targetIsTileY       = pendingClearMeta.isTileY;
            out.targetIsHeapBacking = pendingClearRtHeap;
            out.doClear             = true;
            out.clearOnly           = true;
            out.clearOnlyCount      = 0u;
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
    out.targetSurfMeta      = out.draws[0].targetSurfMeta;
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
