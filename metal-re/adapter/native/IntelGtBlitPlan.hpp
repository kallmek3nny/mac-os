// SPDX-License-Identifier: MIT
#pragma once
#include "IntelGtResource.hpp"

namespace IntelGtConnection {
// 25G342 IOAccelCommandQueueSubmitArgs, one pair of command and segment
// buffers. Only the IOAccelerator notification path interprets the cookies.
struct Submission {
    U32 flags,count,commands,segments;
    U64 scheduled,completed;
};
static_assert(sizeof(Submission)==32,"single submission");
// A submission can contain hundreds of empty encoders and synchronization
// records. Bound the scan independently of the draw, transfer and walker arrays.
constexpr U32 MaxSubsegments=1024u;
inline bool validSubsegmentCount(U32 count,U32 bytes) {
    return count && count<=MaxSubsegments && 16u+count*(24u+88u)<=bytes;
}

struct Range { U32 id, offset; };
struct Transfer {
    Range src, dst;
    U32 length, fill;
    U32 rowBytes, rows;
    U32 srcPitch, dstPitch;
    U32 srcTileX, srcTileY;
    U32 dstTileX, dstTileY;
    bool srcIsTileY, dstIsTileY;
    bool srcIsHeapBacking = false, dstIsHeapBacking = false;
    // Each generateMipmapsForTexture draw filters one source rectangle into
    // the next mip. src/dstTileX are byte offsets, src/dstTileY are rows.
    U32 mipWidth=0u, mipHeight=0u, mipFormat=0u;
};
struct BlitPlan {
    enum : U32 { Limit=1024, MaxBytes=128*1024, MaxTransferBytes=16*1024*1024 };
    enum : U32 { MaxList=40+MaxResources*88, MaxCommands=256*1024 };
    U32 count;
    bool isNoOp;
    Transfer ops[Limit];
};

inline U32 readWord(const unsigned char *p) {
    U32 word;
    __builtin_memcpy(&word,p,sizeof(word));
    return word;
}

// Gen11 RENDER_SURFACE_STATE (Mesa gen110.xml): a single 2D layer may
// start at Minimum Array Element (DW4[28:18]) within its backing. QPitch
// (DW1[14:0]) counts groups of four rows. Draws, clears and copies must
// agree on the byte address and apply the layer index exactly once.
inline bool singleLayerOffset(const unsigned char *ss,const ResourceMeta &m,U32 &offset) {
    const U32 dw0=readWord(ss), dw4=readWord(ss+16u);
    const U32 layer=(dw4>>18)&0x7ffu;
    offset=0u;
    if ((dw0>>29)!=1u || !(dw0&(1u<<28)) || !layer) return true;
    const U32 dims=readWord(ss+8u), layout=readWord(ss+12u), lod=readWord(ss+20u);
    const U32 rowCount=(readWord(ss+4u)&0x7fffu)*4u;
    // A sampled view has depth and extent zero. A slice attachment from
    // the same allocation carries the parent's depth and view extent.
    const U32 depth=layout>>21,extent=(dw4>>7)&0x7ffu;
    if (m.isIOSurface || m.mips!=1u || !m.height || !m.width || !m.bpp || layer>=m.depth ||
        depth!=extent || (depth && depth+1u!=m.depth) || (dw4&0x38u) || (lod&0xfee000ffu) ||
        (dims&0x3fffu)+1u!=m.width || ((dims>>16)&0x3fffu)+1u!=m.height ||
        (layout&0x3ffffu)+1u!=m.pitch || m.pitch>MaxTexturePitch ||
        U64(m.width)*m.bpp>m.pitch || formatBpp((dw0>>18)&0x1ffu)!=m.bpp ||
        ((dw0>>12)&3u)!=(m.isTileY ? 3u : 0u) || readWord(ss+32u) || readWord(ss+36u)) return false;
    if (rowCount<m.height) return false;
    const U64 start=U64(layer)*rowCount*m.pitch;
    if (start>m.length || (m.isTileY ? !tileLayerFits(m,U32(start)) : U64(m.height)*m.pitch>m.length-start)) return false;
    offset=U32(start);
    return true;
}

inline float readFloat(const unsigned char *p) {
    float v;
    __builtin_memcpy(&v,p,sizeof(v));
    return v;
}

// Apple IOAccelSegmentResourceDescriptorGroup (88 bytes = up to 6 packed resource lanes):
//   +0x00: uint32_t resource_id[6]
//   +0x18: uint64_t resource_size[6]
//   +0x48: uint16_t resource_flags[6]
//   +0x54: uint16_t next_group (0xFFFF = end of hash bucket chain)
//   +0x56: uint16_t resource_id_count (1..6; legacy synthetic tests leaving 0 -> 1 lane)
// Resource references encode (groupIndex << 3) | laneIndex with laneIndex in 0..5.
inline U32 readU16(const unsigned char *p) {
    return U32(p[0]) | (U32(p[1]) << 8);
}

inline U32 resGroupLaneCount(const unsigned char *entries, U32 group) {
    const U32 raw = readU16(entries + group * 88u + 86u);
    return (raw >= 1u && raw <= 6u) ? raw : 1u;
}

inline bool validResRef(const unsigned char *entries, U32 groupCount, U32 ref) {
    const U32 g = ref >> 3, lane = ref & 7u;
    if (g >= groupCount || lane >= 6u) return false;
    const U32 raw = readU16(entries + g * 88u + 86u);
    if (raw > 6u) return false;
    const U32 maxLanes = raw ? raw : 1u;
    return lane < maxLanes;
}

inline U32 resRefID(const unsigned char *entries, U32 ref) {
    return readWord(entries + (ref >> 3) * 88u + (ref & 7u) * 4u);
}

inline U32 resRefSize(const unsigned char *entries, U32 ref) {
    const U32 off = (ref >> 3) * 88u + 24u + (ref & 7u) * 8u;
    if (readWord(entries + off + 4u)) return 0u;
    return readWord(entries + off);
}

inline U32 resRefFlags(const unsigned char *entries, U32 ref) {
    return readU16(entries + (ref >> 3) * 88u + 72u + (ref & 7u) * 2u);
}

inline U32 floatToUnorm8(float v, bool srgb) {
    if (v<=0.0f) return 0u;
    if (v>=1.0f) return 255u;
    if (srgb) {
        if (v<=0.0031308f) v*=12.92f;
        else {
            // Rational/Newton-free pow(v, 1/2.4) avoided in kernel; use fast
            // IEEE-754 exp2/log2 approximation or exact piecewise? Wait: kernel
            // cannot link libm powf! Implement exact dependency-free pow(x,1/2.4).
            // Compute ln(v) via range reduction to [0.707, 1.414], then exp(ln(v)/2.4).
            int e=0;
            float m=v;
            while (m<0.70710678f) { m*=2.0f; --e; }
            while (m>1.41421356f) { m*=0.5f; ++e; }
            const float t=(m-1.0f)/(m+1.0f);
            const float t2=t*t;
            const float lnM=2.0f*t*(1.0f+t2*(0.33333333f+t2*(0.2f+t2*(0.14285714f+t2*0.11111111f))));
            const float x=(lnM+float(e)*0.69314718f)/2.4f;
            // exp(x) for x in [-6, 0] via range reduction x = k*ln2 + r
            const int k=int(x/0.69314718f-0.5f);
            const float r=x-float(k)*0.69314718f;
            float p=1.0f+r*(1.0f+r*(0.5f+r*(0.16666667f+r*(0.04166667f+r*0.00833333f))));
            for (int i=0;i<-k;++i) p*=0.5f;
            for (int i=0;i<k;++i) p*=2.0f;
            v=1.055f*p-0.055f;
            if (v<0.0f) v=0.0f;
            if (v>1.0f) v=1.0f;
        }
    }
    const U32 q=U32(v*255.0f+0.5f);
    return q>255u ? 255u : q;
}

inline U32 packClearPixel(float r, float g, float b, float a, U32 genFormat) {
    const bool srgb=(genFormat==GenFmtBGRA8sRGB || genFormat==GenFmtRGBA8sRGB);
    const U32 R=floatToUnorm8(r,srgb), G=floatToUnorm8(g,srgb), B=floatToUnorm8(b,srgb), A=floatToUnorm8(a,false);
    if (genFormat==GenFmtRGBA8Unorm || genFormat==GenFmtRGBA8sRGB) return (A<<24)|(B<<16)|(G<<8)|R;
    return (A<<24)|(R<<16)|(G<<8)|B; // BGRA8Unorm / BGRA8Unorm_sRGB
}

inline U32 floatToUnormN(float v, U32 maxN) {
    if (v<=0.0f) return 0u;
    if (v>=1.0f) return maxN;
    const U32 q=U32(v*float(maxN)+0.5f);
    return q>maxN ? maxN : q;
}

inline U32 f32BitsToF16(U32 bits) {
    const U32 sign = (bits >> 16) & 0x8000u;
    const int exp  = static_cast<int>((bits >> 23) & 0xFFu) - 127;
    const U32 mant = bits & 0x7FFFFFu;
    if (exp > 15) return sign | 0x7C00u;
    if (exp < -24) return sign;
    if (exp < -14) {
        const U32 shift = static_cast<U32>(-14 - exp);
        const U32 sig = 0x800000u | mant;
        const U32 half = (sig >> (shift + 13u));
        return sign | (half & 0x3FFu);
    }
    const U32 roundBit = 0x0FFFu + ((mant >> 13) & 1u);
    const U32 mRounded = mant + roundBit;
    const U32 carry = (mRounded >> 23) & 1u;
    const U32 hExp = static_cast<U32>(exp + 15) + carry;
    if (hExp >= 31u) return sign | 0x7C00u;
    return sign | (hExp << 10) | ((mRounded >> 13) & 0x3FFu);
}

inline bool packUniformClearDword(float r, float g, float b, float a,
                                  U32 c0, U32 c1, U32 c2, U32 c3,
                                  U32 genFormat, U32 &outFill) {
    if (genFormat==GenFmtBGRA8Unorm || genFormat==GenFmtBGRA8sRGB ||
        genFormat==GenFmtRGBA8Unorm || genFormat==GenFmtRGBA8sRGB) {
        outFill=packClearPixel(r,g,b,a,genFormat);
        return true;
    }
    if (genFormat==GenFmtR32Float || genFormat==GenFmtR32Uint || genFormat==GenFmtR32Sint) {
        outFill=c0;
        return true;
    }
    if (genFormat==GenFmtR8Uint || genFormat==GenFmtR8Sint) {
        const U32 v=c0 & 0xFFu;
        outFill=v|(v<<8)|(v<<16)|(v<<24);
        return true;
    }
    if (genFormat==GenFmtR16Uint || genFormat==GenFmtR16Sint) {
        const U32 v=c0 & 0xFFFFu;
        outFill=v|(v<<16);
        return true;
    }
    if (genFormat==GenFmtB5G6R5Unorm) {
        const U32 R=floatToUnormN(r,31u), G=floatToUnormN(g,63u), B=floatToUnormN(b,31u);
        const U32 p=(R<<11)|(G<<5)|B;
        outFill=p|(p<<16);
        return true;
    }
    if (genFormat==GenFmtR8Unorm) {
        const U32 R=floatToUnorm8(r,false);
        outFill=R|(R<<8)|(R<<16)|(R<<24);
        return true;
    }
    if (genFormat==GenFmtA8Unorm) {
        const U32 A=floatToUnorm8(a,false);
        outFill=A|(A<<8)|(A<<16)|(A<<24);
        return true;
    }
    if (genFormat==GenFmtRG8Unorm) {
        const U32 R=floatToUnorm8(r,false), G=floatToUnorm8(g,false);
        const U32 rg=R|(G<<8);
        outFill=rg|(rg<<16);
        return true;
    }
    if (genFormat==GenFmtR16Unorm) {
        const U32 R=floatToUnormN(r,65535u);
        outFill=R|(R<<16);
        return true;
    }
    if (genFormat==GenFmtRG16Unorm) {
        const U32 R=floatToUnormN(r,65535u), G=floatToUnormN(g,65535u);
        outFill=R|(G<<16);
        return true;
    }
    if (genFormat==GenFmtR16Float) {
        const U32 R=f32BitsToF16(c0);
        outFill=R|(R<<16);
        return true;
    }
    if (genFormat==GenFmtRG16Float) {
        outFill=f32BitsToF16(c0)|(f32BitsToF16(c1)<<16);
        return true;
    }
    if (genFormat==GenFmtRGB10A2Unorm || genFormat==GenFmtBGR10A2Unorm) {
        const U32 R=floatToUnormN(r,1023u), G=floatToUnormN(g,1023u);
        const U32 B=floatToUnormN(b,1023u), A=floatToUnormN(a,3u);
        outFill=(genFormat==GenFmtRGB10A2Unorm)
            ? ((A<<30)|(B<<20)|(G<<10)|R)
            : ((A<<30)|(R<<20)|(G<<10)|B);
        return true;
    }
    if (genFormat==GenFmtRGBA16Float && c0==0u && c1==0u && c2==0u && c3==0u) {
        outFill=0u;
        return true;
    }
    return false;
}

inline bool isFiniteFloat(float v) {
    U32 bits;
    __builtin_memcpy(&bits,&v,sizeof(bits));
    return (bits&0x7f800000u)!=0x7f800000u;
}

// Validate a 0x10001 sCommandBufferEnd token, including optional trailing 16-bit fence IDs
// appended by AppleIntelICLGraphicsMTLDriver::CommandStreamBlit/Render::commit.
inline bool validBlitEndTok(const unsigned char *cmd, U32 pos, U32 end, U32 &outSz) {
    if (pos + 40u > end) return false;
    if (readWord(cmd + pos) != 0x10001u) return false;
    const U32 sz = readWord(cmd + pos + 4u);
    if (sz < 40u || sz > 512u || (sz & 3u) || pos + sz != end) return false;
    const U32 fCounts = readWord(cmd + pos + 32u);
    const U32 fWait = fCounts & 0xFFFFu, fUpd = fCounts >> 16;
    const U32 tail = ((fWait + fUpd + 1u) / 2u) * 4u;
    if (sz != 40u + tail) return false;
    outSz = sz;
    return true;
}

// Strict verifier for a pure MTLLoadActionClear render pass emitted by the
// 25G342 Intel plug-in (0x10000, 0x10005, 0x10003, 0x10004, 0x10001).
// Rejects any draw pass with custom geometry, extra 3DPRIMITIVEs, or non-RECTLIST topology.
template<class MetaOf, class DriverOf>
bool planRenderClear(const unsigned char *entries, U32 groupCount, const unsigned char *cmd, U32 end,
                     MetaOf metaOf, DriverOf driverOf, BlitPlan &plan, bool append=false) {
    U32 endSz=0u;
    if (end<176u || groupCount<2u || !validBlitEndTok(cmd,136u,end,endSz)) return false;
    auto word=[&](U32 pos, U32 offset) { return readWord(cmd+pos+offset); };
    // Exact 5-token sequence: 0x10000(28), 0x10005(28), 0x10003(32), 0x10004(48), 0x10001(40+fences).
    if (word(0,0)!=0x10000 || word(0,4)!=28 ||
        word(28,0)!=0x10005 || word(28,4)!=28 ||
        word(56,0)!=0x10003 || word(56,4)!=32 ||
        word(88,0)!=0x10004 || word(88,4)!=48) return false;
    for (U32 i=8;i<16;i+=4) if (word(0,i)) return false;
    if (word(0,24)) return false;
    const U32 vbBatchDw=word(28,8), vbCount=word(28,12), vbRef=word(28,16), vbOff=word(28,20), vbLen=word(28,24);
    const U32 rtCount=word(88,16), rtRef=word(88,32);
    const U32 drawEndDw=word(136,8), batchEndDw=word(136,12);
    if (vbCount!=1 || vbLen<vbOff || (vbLen-vbOff)!=96u || (vbOff%4) || rtCount!=1 ||
        !validResRef(entries,groupCount,vbRef) || !validResRef(entries,groupCount,rtRef) ||
        rtRef==0u || rtRef==8u ||
        vbBatchDw+7>=drawEndDw || drawEndDw>=batchEndDw) return false;
    // Resolve target linear or TileY texture (access bit 0x03 = render-target write, including 0x23/0x27 reuse).
    const U32 rtID=resRefID(entries,rtRef), rtAcc=resRefFlags(entries,rtRef), rtSz=resRefSize(entries,rtRef);
    if (!rtID || rtID==resRefID(entries,0u) || rtID==resRefID(entries,8u) || (rtAcc&0x03u)!=0x03u) return false;
    ResourceMeta meta=metaOf(rtID);
    U32 rtBaseOff=0u;
    bool rtIsHeap=false;
    const U32 sshRef=word(56,20), rtSurfOff=word(88,36);
    const U32 sshID=validResRef(entries,groupCount,sshRef) ? resRefID(entries,sshRef) : 0u;
    U32 sshBytes=0u;
    const unsigned char *ssh=sshID ? driverOf(sshID,sshBytes) : nullptr;
    const bool hasState=ssh && !(rtSurfOff&63u) && U64(rtSurfOff)+64u<=sshBytes;
    if (meta.transferable) {
        if (hasState && !singleLayerOffset(ssh+rtSurfOff,meta,rtBaseOff)) return false;
    } else if (!meta.isIOSurface) {
        const U32 instRef=word(56,12), dynRef=word(56,16);
        const U32 instID=validResRef(entries,groupCount,instRef) ? resRefID(entries,instRef) : 0u;
        const U32 dynID =validResRef(entries,groupCount,dynRef)  ? resRefID(entries,dynRef)  : 0u;
        U32 backingLen=0u;
        if (rtID!=instID && rtID!=dynID && rtID!=sshID && hasState &&
            driverOf(rtID,backingLen) && backingLen && backingLen==rtSz) {
            const U32 dw0=readWord(ssh+rtSurfOff+0u), st=dw0>>29;
            const U32 sFmt=(dw0>>18)&0x1FFu, sTile=(dw0>>12)&3u;
            const U32 dw2=readWord(ssh+rtSurfOff+8u), dw3=readWord(ssh+rtSurfOff+12u);
            const U32 ssOffLo=readWord(ssh+rtSurfOff+32u), ssOffHi=readWord(ssh+rtSurfOff+36u);
            const U32 sW=(dw2&0x3FFFu)+1u, sH=((dw2>>16)&0x3FFFu)+1u;
            const U32 sPitch=(dw3&0x3FFFFu)+1u, sBpp=formatBpp(sFmt);
            const bool isTy=(sTile==3u);
            const U64 fullOff=U64(ssOffLo);
            if (st==1u && (sTile==0u || isTy) && ssOffHi==0u && fullOff<=0xFFFFFFFFull &&
                sBpp && supportedLinearFormat(sFmt,sBpp) && sW<=MaxTextureDim && sH<=MaxTextureDim &&
                sPitch>=U64(sW)*sBpp && sPitch<=MaxTexturePitch &&
                (!isTy || ((sPitch&127u)==0u && (fullOff&4095u)==0u))) {
                const U64 needed=isTy ? (U64((sH+31u)&~31u)*sPitch) : (U64(sH)*sPitch);
                if (fullOff<=backingLen && needed<=backingLen-fullOff) {
                    meta={backingLen,sW,sH,sPitch,sBpp,sFmt,true,false,isTy};
                    rtBaseOff=U32(fullOff);
                    rtIsHeap=true;
                }
            }
        }
    }
    if (!meta.transferable || !meta.width || !meta.height || !supportedLinearFormat(meta.genFormat,meta.bpp) ||
        !matchesResourceBytes(meta,rtSz) ||
        U64(meta.width)*meta.bpp>meta.pitch) return false;
    if (packedTileLayer(meta,rtBaseOff)) {
        if (!tileLayerFits(meta,rtBaseOff)) return false;
    } else if (meta.isTileY) {
        if ((meta.pitch & 127u) || (rtBaseOff & 4095u) || rtBaseOff>meta.length ||
            U64((meta.height+31u)&~31u)*meta.pitch>meta.length-rtBaseOff) return false;
    } else {
        if (rtBaseOff>meta.length || U64(meta.height)*meta.pitch>meta.length-rtBaseOff) return false;
    }
    // Validate the batch buffer (slot 0) has RECTLIST topology and a single 3-vertex 3DPRIMITIVE.
    const U32 batchBaseBytes=word(0,16);
    if (batchBaseBytes & 3u) return false;
    const U32 batchID=resRefID(entries,0u);
    U32 batchBytes=0;
    const unsigned char *batchRaw=driverOf(batchID,batchBytes);
    if (!batchRaw || batchBaseBytes>=batchBytes || U64(batchBaseBytes)+(U64(batchEndDw)+1u)*4u>batchBytes) return false;
    const unsigned char *batch=batchRaw+batchBaseBytes;
    if (readWord(batch+vbBatchDw*4)!=0x78080003u ||
        readWord(batch+(vbBatchDw+5)*4)!=0x784b0000u ||
        readWord(batch+(vbBatchDw+6)*4)!=0x0000000fu) return false;
    // Walk 3DPRIMITIVE occurrences across the entire batch [0..batchEndDw].
    U32 primCount=0;
    bool validPrim=false;
    for (U32 dw=0;dw<batchEndDw;++dw) {
        const U32 op=readWord(batch+dw*4);
        if ((op&0xffff0000u)==0x7b000000u) {
            ++primCount;
            if (op==0x7b000008u && dw>vbBatchDw && dw+10<=drawEndDw &&
                readWord(batch+(dw+1)*4)==0u &&
                readWord(batch+(dw+2)*4)==3u &&
                readWord(batch+(dw+3)*4)==0u &&
                readWord(batch+(dw+4)*4)==1u) validPrim=true;
        }
    }
    if (primCount!=1 || !validPrim) return false;
    // Inspect the 3 RECTLIST clear vertices (3 * 32 bytes = 96 bytes) in the driver VB.
    const U32 vbID=resRefID(entries,vbRef);
    U32 vbBytes=0;
    const unsigned char *vb=driverOf(vbID,vbBytes);
    if (!vb || U64(vbOff)+96>vbBytes) return false;
    const unsigned char *v=vb+vbOff;
    const float w=float(meta.width), h=float(meta.height);
    const float expectedPos[3][4]={{w,h,0.0f,1.0f},{0.0f,h,0.0f,1.0f},{0.0f,0.0f,0.0f,1.0f}};
    for (U32 i=0;i<3;++i) {
        for (U32 c=0;c<4;++c)
            if (readFloat(v+i*32+c*4)!=expectedPos[i][c]) return false;
    }
    const U32 c0=readWord(v+16), c1=readWord(v+20), c2=readWord(v+24), c3=readWord(v+28);
    for (U32 i=1;i<3;++i) {
        if (readWord(v+i*32+16)!=c0 || readWord(v+i*32+20)!=c1 ||
            readWord(v+i*32+24)!=c2 || readWord(v+i*32+28)!=c3) return false;
    }
    const float r=readFloat(v+16), g=readFloat(v+20), b=readFloat(v+24), a=readFloat(v+28);
    if (!isFiniteFloat(r) || !isFiniteFloat(g) || !isFiniteFloat(b) || !isFiniteFloat(a)) return false;
    U32 fillDword=0u;
    if (!packUniformClearDword(r,g,b,a,c0,c1,c2,c3,meta.genFormat,fillDword)) return false;
    Transfer op={};
    op.dst={rtID,rtBaseOff};
    op.dstIsHeapBacking=rtIsHeap;
    op.fill=fillDword;
    if (packedTileLayer(meta,rtBaseOff)) {
        const U64 row=U64(meta.width)*meta.bpp;
        if (!row || (row&3u) || row*meta.height>BlitPlan::MaxTransferBytes) return false;
        op.dst.offset=0u;
        op.dstIsTileY=true;
        op.dstTileY=rtBaseOff/meta.pitch;
        op.rowBytes=U32(row); op.dstPitch=meta.pitch;
        op.rows=meta.height; op.length=U32(row)*op.rows;
    } else if (meta.isTileY) {
        // Uniform 32-bit solid pattern is invariant under Intel TileY permutation!
        const U64 total=U64((meta.height+31u)&~31u)*meta.pitch;
        if (!total || total>BlitPlan::MaxTransferBytes || (total%32u)!=0u) return false;
        op.rowBytes=op.dstPitch=op.length=U32(total);
        op.rows=1u;
    } else {
        const U64 rawRowBytes=U64(meta.width)*meta.bpp;
        const U64 rowBytes64=(rawRowBytes+3u)&~U64(3u);
        const U64 total=rowBytes64*meta.height;
        if (!rawRowBytes || rowBytes64>meta.pitch || rowBytes64>MaxTexturePitch ||
            total>BlitPlan::MaxTransferBytes) return false;
        const U32 rowBytes=U32(rowBytes64);
        op.rowBytes=rowBytes;
        op.rows=meta.height;
        op.dstPitch=meta.pitch;
        op.length=U32(total);
        if (meta.pitch==rowBytes && !(total%32u)) {
            op.rowBytes=U32(total);
            op.rows=1u;
            op.dstPitch=U32(total);
        }
    }
    const U32 dstIdx=append ? plan.count : 0u;
    if (dstIdx>=BlitPlan::Limit) return false;
    plan.ops[dstIdx]=op;
    plan.count=dstIdx+1u;
    plan.isNoOp=false;
    return true;
}

// Decode one verified (0x30001(56) + 0x10005(28)) 3D-engine surface copy pair into `outOp`
// (shared by pure-3D planBlit3dSurfaceCopy and mixed 0x30003 + 0x30001 planBlitsSubSegment).
// Returns a bounded generate-mipmap transfer for opType==4.
template<class MetaOf, class DriverOf>
#ifndef _MSC_VER
__attribute__((noinline))
#endif
bool decodeBlit3dSurfaceCopyPair(const unsigned char *entries, U32 groupCount,
                                 const unsigned char *cmd, U32 t30001Off, U32 vbOffTok,
                                 const unsigned char *batch, U32 batchDwords,
                                 U32 batchID, U32 instID, U32 dynID, U32 sshID,
                                 MetaOf metaOf, DriverOf driverOf,
                                 Transfer &outOp, bool &outSkipped, U32 *outFailStep=nullptr) {
    outOp = {};
    outSkipped = false;
    auto bfail = [&](U32 step) -> bool { if (outFailStep) *outFailStep = step; return false; };
    auto word  = [&](U32 pos, U32 offset) { return readWord(cmd + pos + offset); };
    if (word(t30001Off, 0) != 0x30001u || word(t30001Off, 4) != 56u) return bfail(2u);
    if (word(vbOffTok, 0) != 0x10005u || word(vbOffTok, 4) != 28u) return bfail(13u);
    const U32 opType = (word(t30001Off, 52) >> 16) & 0xFFu;
    if (opType > 4u) return bfail(3u | ((opType & 0xFu) << 4));
    const U32 srcRef = word(t30001Off, 32), dstRef = word(t30001Off, 36);
    const U32 srcSshOff = word(t30001Off, 40), dstSshOff = word(t30001Off, 44);
    const U32 vbBatchDw = word(vbOffTok, 8), vbCount = word(vbOffTok, 12), vbRef = word(vbOffTok, 16);
    const U32 vbOff = word(vbOffTok, 20), vbLen = word(vbOffTok, 24);
    if (vbCount != 1u || vbLen < vbOff || (vbLen - vbOff) != 96u || (vbOff % 4u) ||
        !validResRef(entries, groupCount, srcRef) || srcRef == 0u ||
        !validResRef(entries, groupCount, dstRef) || dstRef == 0u ||
        !validResRef(entries, groupCount, vbRef) || U64(vbBatchDw) + 7u >= batchDwords) return bfail(4u);
    if (!batch || readWord(batch + vbBatchDw * 4u) != 0x78080003u) return bfail(8u);
    const U32 srcID = resRefID(entries, srcRef), srcAcc = resRefFlags(entries, srcRef), srcSz = resRefSize(entries, srcRef);
    const U32 dstID = resRefID(entries, dstRef), dstAcc = resRefFlags(entries, dstRef), dstSz = resRefSize(entries, dstRef);
    if (!srcID || !dstID || srcID == resRefID(entries, 0u) || dstID == resRefID(entries, 0u) ||
        !srcAcc || (dstAcc & 1u) == 0u) return bfail(5u);

    U32 sshBytes = 0u;
    const unsigned char *ssh = sshID ? driverOf(sshID, sshBytes) : nullptr;
    auto tryDecodeHeapBuf = [&](U32 id, U32 expectedSz, ResourceMeta &meta, bool &outIsHeap) -> bool {
        if (meta.transferable || meta.isIOSurface) return false;
        if (id == batchID || id == instID || id == dynID || id == sshID) return false;
        U32 backingLen = 0u;
        if (!driverOf(id, backingLen) || !backingLen || backingLen != expectedSz) return false;
        meta = {backingLen, 0u, 0u, 0u, 0u, 0u, true, false, false};
        outIsHeap = true;
        return true;
    };
    auto tryDecodeHeapTex = [&](U32 id, U32 expectedSz, U32 sshOff, ResourceMeta &meta, U32 &outOff, bool &outIsHeap) -> bool {
        if (meta.transferable || meta.isIOSurface || !ssh || U64(sshOff) + 64u > sshBytes) return false;
        if (id == batchID || id == instID || id == dynID || id == sshID) return false;
        U32 backingLen = 0u;
        if (!driverOf(id, backingLen) || !backingLen || backingLen != expectedSz) return false;
        const U32 dw0 = readWord(ssh + sshOff + 0u), st = dw0 >> 29;
        const U32 sFmt = (dw0 >> 18) & 0x1FFu, sTile = (dw0 >> 12) & 3u;
        const U32 dw2 = readWord(ssh + sshOff + 8u), dw3 = readWord(ssh + sshOff + 12u);
        const U32 ssOffLo = readWord(ssh + sshOff + 32u), ssOffHi = readWord(ssh + sshOff + 36u);
        const U32 sW = (dw2 & 0x3FFFu) + 1u, sH = ((dw2 >> 16) & 0x3FFFu) + 1u;
        const U32 sPitch = (dw3 & 0x3FFFFu) + 1u, sBpp = formatBpp(sFmt);
        const bool isTy = (sTile == 3u);
        if (st != 1u || (sTile != 0u && !isTy) || ssOffHi != 0u || !sBpp || !supportedLinearFormat(sFmt, sBpp) ||
            sW > MaxTextureDim || sH > MaxTextureDim || sPitch < U64(sW) * sBpp || sPitch > MaxTexturePitch ||
            (isTy && ((sPitch & 127u) || (ssOffLo & 4095u))) || ssOffLo > backingLen) return false;
        const U64 needed = isTy ? (U64((sH + 31u) & ~31u) * sPitch) : (U64(sH) * sPitch);
        if (needed > backingLen - ssOffLo) return false;
        meta = {backingLen, sW, sH, sPitch, sBpp, sFmt, true, false, isTy};
        outOff = ssOffLo;
        outIsHeap = true;
        return true;
    };

    ResourceMeta srcMeta = metaOf(srcID), dstMeta = metaOf(dstID);
    if (opType==4u) {
        // 25G342: three RECTLIST vertices carry the source LOD at +16 and
        // the destination rectangle in physical pixels. LOD1 is below LOD0;
        // LOD2 and smaller levels stack to its right, sharing the same tiles.
        const auto &m=srcMeta;
        if (srcRef!=dstRef || !m.transferable || m.isIOSurface || !m.isTileY || m.depth!=1u ||
            m.length!=srcSz || !m.width || !m.height || m.mips<2u || m.mips>16u ||
            m.width>MaxTextureDim || m.height>MaxTextureDim || m.pitch>MaxTexturePitch || (m.pitch&127u) ||
            !stage4SurfaceFormatSupported(m.genFormat,m.bpp) || m.width*m.bpp>m.pitch ||
            !ssh || U64(srcSshOff)+64u>sshBytes || U64(dstSshOff)+64u>sshBytes) return bfail(16u);
        const auto *ss=ssh+srcSshOff, *ds=ssh+dstSshOff;
        const U32 s0=readWord(ss), d0=readWord(ds), base=readWord(ss+32u);
        if ((s0>>29)!=1u || (d0>>29)!=1u || ((s0>>12)&3u)!=3u || ((d0>>12)&3u)!=3u ||
            ((s0>>18)&511u)!=m.genFormat || ((d0>>18)&511u)!=m.genFormat ||
            (readWord(ss+12u)&0x3ffffu)+1u!=m.pitch || (readWord(ds+12u)&0x3ffffu)+1u!=m.pitch ||
            readWord(ss+36u) || readWord(ds+36u) || readWord(ds+32u)!=base || (base&4095u) || base>srcSz)
            return bfail(7u);
        U32 vbBytes=0;
        const auto *vb=driverOf(resRefID(entries,vbRef),vbBytes);
        if (!vb || vbLen>vbBytes) return bfail(10u);
        const auto *v=vb+vbOff;
        const float level=readFloat(v+16u);
        if (!(level>=0 && level<15) || level!=float(U32(level)) || readFloat(v+48u)!=level ||
            readFloat(v+80u)!=level || U32(level)+1u>=m.mips) return bfail(11u);
        const U32 lod=U32(level);
        const U32 ha=2u<<((s0>>14)&3u), va=2u<<((s0>>16)&3u);
        U32 x=0,y=0,w=m.width,h=m.height;
        for (U32 k=0;k<lod;++k) {
            if (k==1u) x=(w+ha-1u)&~(ha-1u);
            else y+=(h+va-1u)&~(va-1u);
            w=w>1u ? w/2u : 1u; h=h>1u ? h/2u : 1u;
        }
        const U32 dx=lod==1u ? ((w+ha-1u)&~(ha-1u)) : x;
        const U32 dy=lod==1u ? y : y+((h+va-1u)&~(va-1u));
        const U32 dw=w>1u ? w/2u : 1u, dh=h>1u ? h/2u : 1u;
        if (readFloat(v)!=float(dx+dw) || readFloat(v+4)!=float(dy+dh) ||
            readFloat(v+32)!=float(dx) || readFloat(v+36)!=float(dy+dh) ||
            readFloat(v+64)!=float(dx) || readFloat(v+68)!=float(dy)) return bfail(11u);
        auto fits=[&](U32 right,U32 bottom) {
            return right*m.bpp<=m.pitch && U64((bottom-1u)>>5)*32u*m.pitch+
                   U64((right*m.bpp+127u)>>7)*4096u<=srcSz-base;
        };
        if (!fits(x+w,y+h) || !fits(dx+dw,dy+dh)) return bfail(12u);
        outOp.src=outOp.dst={srcID,base};
        outOp.srcIsTileY=outOp.dstIsTileY=true;
        outOp.srcPitch=outOp.dstPitch=m.pitch;
        outOp.srcTileX=x*m.bpp; outOp.srcTileY=y;
        outOp.dstTileX=dx*m.bpp; outOp.dstTileY=dy;
        outOp.mipWidth=w; outOp.mipHeight=h; outOp.mipFormat=m.genFormat;
        outOp.rowBytes=dw*m.bpp; outOp.rows=dh; outOp.length=outOp.rowBytes*dh;
        return true;
    }
    U32 copyBpp = 0u, srcPitch = 0u, dstPitch = 0u, srcBufOff = 0u, dstBufOff = 0u;
    bool srcIsTileY = false, dstIsTileY = false;
    bool srcIsHeap = false, dstIsHeap = false;
    if (!opType && (!srcMeta.transferable || !dstMeta.transferable)) return bfail(16u);
    if (!srcMeta.transferable) {
        if (opType == 3u || opType == 2u) tryDecodeHeapTex(srcID, srcSz, srcSshOff, srcMeta, srcBufOff, srcIsHeap);
        else tryDecodeHeapBuf(srcID, srcSz, srcMeta, srcIsHeap);
    }
    if (!dstMeta.transferable) {
        if (opType == 3u || opType == 1u) tryDecodeHeapTex(dstID, dstSz, dstSshOff, dstMeta, dstBufOff, dstIsHeap);
        else tryDecodeHeapBuf(dstID, dstSz, dstMeta, dstIsHeap);
    }
    if (!srcMeta.transferable || !dstMeta.transferable ||
        !matchesResourceBytes(srcMeta,srcSz) || !matchesResourceBytes(dstMeta,dstSz)) return bfail(16u);

    auto readTexSshSliceOff = [&](U32 sshOff, const ResourceMeta &tm, U32 &outOff) -> bool {
        if (!ssh || U64(sshOff) + 64u > sshBytes || (readWord(ssh + sshOff + 0u) >> 29) != 1u) return true;
        // Preserve the existing DW8 byte-offset path for ordinary copies.
        // A selected array layer cannot also carry another base offset.
        if (!singleLayerOffset(ssh+sshOff,tm,outOff)) return false;
        if (outOff) return true;
        const U32 lo = readWord(ssh + sshOff + 32u), hi = readWord(ssh + sshOff + 36u);
        if (hi != 0u || lo > tm.length) return false;
        if (tm.isTileY && (lo & 4095u) != 0u) return false;
        outOff = lo;
        return true;
    };
    if (!opType) {
        // Tahoe 25G342 encodes large linear buffer copies as two linear
        // R32G32B32A32_UINT views. DW2 advertises one extra row; the
        // vertices give the actual extent. The operation is the byte at
        // +54. Identical 512 KiB copies on 25G342 have had both 0 and
        // 0xc7a6 at +52. Derive offsets and lengths from the checked views
        // and vertices, independently of that halfword.
        if (!ssh || (srcSshOff&63u) || (dstSshOff&63u) || srcSshOff==dstSshOff ||
            U64(srcSshOff)+64u>sshBytes || U64(dstSshOff)+64u>sshBytes) return bfail(19u);
        copyBpp=formatBpp(GenFmtRGBA32Uint);
        auto linearView=[&](ResourceMeta &m,U32 id,U32 off,U32 &pitch,U32 &base) {
            if (m.width || m.height || m.bpp || m.isTileY || m.isIOSurface || id==batchID ||
                id==dynID || id==instID || id==sshID || id==resRefID(entries,vbRef)) return false;
            const auto *state=ssh+off;
            const U32 dw0=readWord(state),dims=readWord(state+8u);
            if (dw0!=0x20094000u || readWord(state+36u) || (dims&0xc000c000u)) return false;
            m.width=(dims&0x3fffu)+1u;
            m.height=(dims>>16)&0x3fffu;
            pitch=(readWord(state+12u)&0x3ffffu)+1u;
            base=readWord(state+32u);
            return m.height && pitch==m.width*copyBpp && pitch<=MaxTexturePitch && !(base&15u) && base<m.length;
        };
        if (!linearView(srcMeta,srcID,srcSshOff,srcPitch,srcBufOff) ||
            !linearView(dstMeta,dstID,dstSshOff,dstPitch,dstBufOff)) return bfail(18u);
    } else if (opType == 3u) {
        if (!srcMeta.width || !srcMeta.height || !dstMeta.width || !dstMeta.height ||
            !srcMeta.bpp || srcMeta.bpp != dstMeta.bpp) return bfail(17u);
        if (!srcIsHeap && !readTexSshSliceOff(srcSshOff, srcMeta, srcBufOff)) return bfail(7u);
        if (!dstIsHeap && !readTexSshSliceOff(dstSshOff, dstMeta, dstBufOff)) return bfail(7u);
        if (srcMeta.isTileY) {
            if ((srcMeta.pitch & 127u) || (srcBufOff & 4095u) || srcBufOff > srcMeta.length ||
                U64((srcMeta.height + 31u) & ~31u) * srcMeta.pitch > srcMeta.length - srcBufOff) return bfail(7u);
        } else if (srcBufOff > srcMeta.length) return bfail(7u);
        if (dstMeta.isTileY) {
            if ((dstMeta.pitch & 127u) || (dstBufOff & 4095u) || dstBufOff > dstMeta.length ||
                U64((dstMeta.height + 31u) & ~31u) * dstMeta.pitch > dstMeta.length - dstBufOff) return bfail(7u);
        } else if (dstBufOff > dstMeta.length) return bfail(7u);
        copyBpp = srcMeta.bpp;
        srcPitch = srcMeta.pitch; dstPitch = dstMeta.pitch;
        srcIsTileY = srcMeta.isTileY; dstIsTileY = dstMeta.isTileY;
    } else {
        const ResourceMeta &bufMeta = (opType == 1u) ? srcMeta : dstMeta;
        const ResourceMeta &texMeta = (opType == 1u) ? dstMeta : srcMeta;
        const U32 bufSshOff = (opType == 1u) ? srcSshOff : dstSshOff;
        const U32 texSshOff = (opType == 1u) ? dstSshOff : srcSshOff;
        U32 &texOff = (opType == 1u) ? dstBufOff : srcBufOff;
        const bool texIsHeap = (opType == 1u) ? dstIsHeap : srcIsHeap;
        if (bufMeta.isIOSurface || bufMeta.isTileY || bufMeta.width || bufMeta.height ||
            !texMeta.width || !texMeta.height || !texMeta.bpp) return bfail(18u);
        if (!texIsHeap && !readTexSshSliceOff(texSshOff, texMeta, texOff)) return bfail(7u);
        if (texMeta.isTileY) {
            if ((texMeta.pitch & 127u) || (texOff & 4095u) || texOff > texMeta.length ||
                U64((texMeta.height + 31u) & ~31u) * texMeta.pitch > texMeta.length - texOff) return bfail(7u);
        } else if (texOff > texMeta.length) return bfail(7u);
        if (!ssh || U64(bufSshOff) + 64u > sshBytes) return bfail(19u);
        const U32 bufPitch = (readWord(ssh + bufSshOff + 12u) & 0x3FFFFu) + 1u;
        const U32 bufOffLo = readWord(ssh + bufSshOff + 32u);
        const U32 bufOffHi = readWord(ssh + bufSshOff + 36u);
        if (!bufPitch || bufPitch > MaxTexturePitch || bufOffHi != 0u || bufOffLo >= bufMeta.length) return bfail(7u);
        copyBpp = texMeta.bpp;
        if (opType == 1u) {
            srcPitch = bufPitch; srcBufOff = bufOffLo; srcIsTileY = false;
            dstPitch = texMeta.pitch; dstIsTileY = texMeta.isTileY;
        } else {
            srcPitch = texMeta.pitch; srcIsTileY = texMeta.isTileY;
            dstPitch = bufPitch; dstBufOff = bufOffLo; dstIsTileY = false;
        }
    }

    U32 vbBytes = 0u;
    const unsigned char *vb = driverOf(resRefID(entries, vbRef), vbBytes);
    if (!vb || U64(vbOff) + 96u > vbBytes) return bfail(10u);
    const unsigned char *v = vb + vbOff;
    const float dx1 = readFloat(v + 0),  dy1 = readFloat(v + 4),  sx1 = readFloat(v + 24), sy1 = readFloat(v + 28);
    const float dx0 = readFloat(v + 32), dy1b = readFloat(v + 36), sx0 = readFloat(v + 56), sy1b = readFloat(v + 60);
    const float dx0b = readFloat(v + 64), dy0 = readFloat(v + 68), sx0b = readFloat(v + 88), sy0 = readFloat(v + 92);
    if (!isFiniteFloat(dx0) || !isFiniteFloat(dy0) || !isFiniteFloat(dx1) || !isFiniteFloat(dy1) ||
        !isFiniteFloat(sx0) || !isFiniteFloat(sy0) || !isFiniteFloat(sx1) || !isFiniteFloat(sy1) ||
        dx0 != dx0b || dy1 != dy1b || sx0 != sx0b || sy1 != sy1b ||
        dx0 < 0.0f || dy0 < 0.0f || dx1 <= dx0 || dy1 <= dy0 ||
        sx0 < 0.0f || sy0 < 0.0f || sx1 <= sx0 || sy1 <= sy0 ||
        // Bound coordinates before converting floats or multiplying by the
        // vector width. The widest linear row is MaxTexturePitch bytes.
        dx1 > float(MaxTexturePitch) || sx1 > float(MaxTexturePitch) ||
        dy1 > float(MaxTextureDim) || sy1 > float(MaxTextureDim)) return bfail(11u);
    const U32 uDx0 = U32(dx0), uDy0 = U32(dy0), uDx1 = U32(dx1), uDy1 = U32(dy1);
    const U32 uSx0 = U32(sx0), uSy0 = U32(sy0), uSx1 = U32(sx1), uSy1 = U32(sy1);
    if (float(uDx0) != dx0 || float(uDy0) != dy0 || float(uDx1) != dx1 || float(uDy1) != dy1 ||
        float(uSx0) != sx0 || float(uSy0) != sy0 || float(uSx1) != sx1 || float(uSy1) != sy1) return bfail(11u);
    const U32 rawW = uDx1 - uDx0, copyH = uDy1 - uDy0;
    if (rawW != (uSx1 - uSx0) || copyH != (uSy1 - uSy0)) return bfail(11u);
    if (!opType && (uSx1>srcMeta.width || uSy1>srcMeta.height ||
                    uDx1>dstMeta.width || uDy1>dstMeta.height)) return bfail(12u);
    const ResourceMeta &refTex = (opType == 1u) ? dstMeta : srcMeta;
    const U32 refTexSshOff = (opType == 1u) ? dstSshOff : srcSshOff;
    U32 scaleX = 1u;
    if (ssh && U64(refTexSshOff) + 64u <= sshBytes && (readWord(ssh + refTexSshOff + 0u) >> 29) == 1u) {
        const U32 sshFmt = (readWord(ssh + refTexSshOff + 0u) >> 18) & 0x1FFu;
        const U32 sshBpp = formatBpp(sshFmt);
        if (sshBpp > copyBpp && (sshBpp % copyBpp) == 0u) scaleX = sshBpp / copyBpp;
    }
    if (scaleX == 1u && copyBpp == 4u && uDx0 == 0u && uSx0 == 0u && uDy0 == 0u && uSy0 == 0u &&
        (opType != 3u || (srcMeta.width == dstMeta.width && srcMeta.height == dstMeta.height)) &&
        (refTex.width % 4u) == 0u && rawW == refTex.width / 4u && copyH == refTex.height) {
        scaleX = 4u;
    }
    const U32 sx = uSx0 * scaleX, dx = uDx0 * scaleX, copyW = rawW * scaleX;
    const U64 rowBytes = U64(copyW) * copyBpp;
    const U64 total = rowBytes * copyH;
    if (!rowBytes || rowBytes > srcPitch || rowBytes > dstPitch || total > BlitPlan::MaxTransferBytes) return bfail(12u);
    // A 25G342 RECTLIST blit can flatten a 2D array vertically. It uses
    // the padded source or destination Y coordinate instead of DW4. Keep
    // the X bound at the active width and reject any slice crossing.
    auto validRows=[&](const ResourceMeta &m,U32 state,U32 off,U32 y) {
        if (U64(y)+copyH<=m.height) return true;
        if (!m.isTileY || m.isIOSurface || m.mips!=1u || m.depth<2u || off ||
            !ssh || U64(state)+64u>sshBytes || (state&63u)) return false;
        const auto *ss=ssh+state;
        const U32 dw0=readWord(ss),dims=readWord(ss+8u),layout=readWord(ss+12u);
        const U32 w=(dims&0x3fffu)+1u,h=((dims>>16)&0x3fffu)+1u;
        if ((dw0>>28)!=2u || ((dw0>>12)&3u)!=3u || ((dw0>>18)&511u)!=m.genFormat ||
            (layout&0x3ffffu)+1u!=m.pitch || (layout>>21) || readWord(ss+16u) ||
            readWord(ss+32u) || readWord(ss+36u) || w<m.width || w>m.pitch/m.bpp || h%m.depth) return false;
        const U32 stride=h/m.depth;
        return stride>=m.height && stride<=((m.height+31u)&~31u) && !(stride&3u) &&
               U64((h+31u)&~31u)*m.pitch<=m.length && U64(y)+copyH<=h && y%stride+copyH<=m.height;
    };
    if (opType == 3u || opType == 2u) {
        if (sx + copyW > srcMeta.width || !validRows(srcMeta,srcSshOff,srcBufOff,uSy0)) return bfail(12u);
        if (!srcIsTileY) {
            const U64 sStart = U64(srcBufOff) + U64(uSy0) * srcPitch + U64(sx) * copyBpp;
            const U64 sEnd = sStart + U64(copyH - 1u) * srcPitch + rowBytes;
            if (sStart > srcMeta.length || sEnd > srcMeta.length) return bfail(12u);
        }
    } else {
        const U64 bStart = U64(srcBufOff) + U64(uSy0) * srcPitch + U64(sx) * copyBpp;
        const U64 bEnd = bStart + U64(copyH - 1u) * srcPitch + rowBytes;
        if (bStart > srcMeta.length || bEnd > srcMeta.length) return bfail(12u);
    }
    if (opType == 3u || opType == 1u) {
        if (dx + copyW > dstMeta.width || !validRows(dstMeta,dstSshOff,dstBufOff,uDy0)) return bfail(12u);
        if (!dstIsTileY) {
            const U64 dStart = U64(dstBufOff) + U64(uDy0) * dstPitch + U64(dx) * copyBpp;
            const U64 dEnd = dStart + U64(copyH - 1u) * dstPitch + rowBytes;
            if (dStart > dstMeta.length || dEnd > dstMeta.length) return bfail(12u);
        }
    } else {
        const U64 bStart = U64(dstBufOff) + U64(uDy0) * dstPitch + U64(dx) * copyBpp;
        const U64 bEnd = bStart + U64(copyH - 1u) * dstPitch + rowBytes;
        if (bStart > dstMeta.length || bEnd > dstMeta.length) return bfail(12u);
    }
    if (srcID == dstID) {
        if (srcIsTileY && dstIsTileY && srcBufOff == dstBufOff && srcPitch == dstPitch) {
            const bool disjointRect = (dx + copyW <= sx || sx + copyW <= dx ||
                                       uDy0 + copyH <= uSy0 || uSy0 + copyH <= uDy0);
            if (!disjointRect) return bfail(5u);
        } else {
            const U64 sLo = srcIsTileY ? U64(srcBufOff) : (U64(srcBufOff) + U64(uSy0) * srcPitch + U64(sx) * copyBpp);
            const U64 sHi = srcIsTileY ? (U64(srcBufOff) + U64((srcMeta.height + 31u) & ~31u) * srcPitch)
                                       : (sLo + U64(copyH - 1u) * srcPitch + rowBytes);
            const U64 dLo = dstIsTileY ? U64(dstBufOff) : (U64(dstBufOff) + U64(uDy0) * dstPitch + U64(dx) * copyBpp);
            const U64 dHi = dstIsTileY ? (U64(dstBufOff) + U64((dstMeta.height + 31u) & ~31u) * dstPitch)
                                       : (dLo + U64(copyH - 1u) * dstPitch + rowBytes);
            if (!(dHi <= sLo || sHi <= dLo)) return bfail(5u);
        }
    }
    outOp.src = {srcID, srcIsTileY ? srcBufOff : U32(U64(srcBufOff) + U64(uSy0) * srcPitch + U64(sx) * copyBpp)};
    outOp.dst = {dstID, dstIsTileY ? dstBufOff : U32(U64(dstBufOff) + U64(uDy0) * dstPitch + U64(dx) * copyBpp)};
    outOp.length = U32(total);
    outOp.srcTileX = srcIsTileY ? (sx * copyBpp) : 0u;
    outOp.srcTileY = srcIsTileY ? uSy0 : 0u;
    outOp.dstTileX = dstIsTileY ? (dx * copyBpp) : 0u;
    outOp.dstTileY = dstIsTileY ? uDy0 : 0u;
    outOp.srcIsTileY = srcIsTileY;
    outOp.dstIsTileY = dstIsTileY;
    outOp.srcIsHeapBacking = srcIsHeap;
    outOp.dstIsHeapBacking = dstIsHeap;
    if (!outOp.srcIsTileY && !outOp.dstIsTileY &&
        srcPitch == rowBytes && dstPitch == rowBytes && !(total % 32u)) {
        outOp.rowBytes = outOp.srcPitch = outOp.dstPitch = U32(total);
        outOp.rows = 1u;
    } else {
        outOp.rowBytes = U32(rowBytes);
        outOp.rows = copyH;
        outOp.srcPitch = srcPitch;
        outOp.dstPitch = dstPitch;
    }
    return true;
}

// Strict verifier for 1..N 3D-engine surface copies (0x30001) in one blit sub-segment
// (e.g. 1920x1080 BGRA8 copies OR 3-slice 16384x3 R32Float 1DArray ColorSync gamma LUT uploads).
template<class MetaOf, class DriverOf>
bool planBlit3dSurfaceCopy(const unsigned char *entries, U32 groupCount, const unsigned char *cmd, U32 end,
                           MetaOf metaOf, DriverOf driverOf, BlitPlan &plan, U32 *outFailStep=nullptr,
                           bool append=false, U32 fallbackInstID=0u, U32 fallbackDynID=0u, U32 fallbackSshID=0u) {
    auto bfail=[&](U32 step) -> bool { if (outFailStep) *outFailStep=step; return false; };
    const bool compact=(end>=152u && readWord(cmd+28)==0x30001u);
    const U32 firstPairOff=compact ? 28u : 60u;
    if (end<firstPairOff+84u+40u || groupCount<3u) return bfail(1u);
    auto word=[&](U32 pos, U32 offset) { return readWord(cmd+pos+offset); };
    // Exact sequence: 0x10000(28), [0x10003(32)], copyCount * (0x30001(56) + 0x10005(28)), 0x10001(40+fences).
    if (word(0,0)!=0x10000 || word(0,4)!=28 ||
        (!compact && (word(28,0)!=0x10003 || word(28,4)!=32)) ||
        word(firstPairOff,0)!=0x30001 || word(firstPairOff,4)!=56) return bfail(2u);
    U32 copyCount=0u, endOffTok=firstPairOff;
    while (endOffTok+84u+40u<=end && word(endOffTok,0)==0x30001u && word(endOffTok,4)==56u &&
           word(endOffTok+56u,0)==0x10005u && word(endOffTok+56u,4)==28u) {
        ++copyCount;
        endOffTok+=84u;
        if (copyCount>BlitPlan::Limit) return bfail(1u);
    }
    if (!copyCount) return bfail(1u);
    U32 endTokSz=0u;
    if (!validBlitEndTok(cmd,endOffTok,end,endTokSz)) return bfail(13u);
    const U32 batchRef=word(0,12);
    if (word(0,8) || (batchRef && !validResRef(entries,groupCount,batchRef)) || (word(0,24) & ~1u)) return bfail(14u);
    const U32 batchID=resRefID(entries,batchRef);
    const U32 batchBaseBytes=word(0,16);
    if (batchBaseBytes & 3u) return bfail(14u);
    const U32 drawEndDw=word(endOffTok,8), batchEndDw=word(endOffTok,12);
    if (drawEndDw>=batchEndDw) return bfail(4u);

    U32 instID=fallbackInstID, dynID=fallbackDynID, sshID=fallbackSshID;
    if (!compact) {
        const U32 instRef=word(28,12), dynRef=word(28,16), sshRef=word(28,20);
        instID=validResRef(entries,groupCount,instRef) ? resRefID(entries,instRef) : 0u;
        dynID =validResRef(entries,groupCount,dynRef)  ? resRefID(entries,dynRef)  : 0u;
        sshID =validResRef(entries,groupCount,sshRef)  ? resRefID(entries,sshRef)  : 0u;
    }

    // Validate batch buffer (at batchBaseBytes from 0x10000 +16):
    // RECTLIST topology + exact copyCount 3-vertex 3DPRIMITIVE draws.
    U32 batchBytes=0;
    const unsigned char *batchRaw=driverOf(batchID,batchBytes);
    if (!batchRaw || batchBaseBytes>=batchBytes || U64(batchBaseBytes)+(U64(batchEndDw)+1u)*4u>batchBytes) return bfail(8u);
    const unsigned char *batch=batchRaw+batchBaseBytes;
    const U32 firstVbBatchDw=word(firstPairOff+56u,8);
    U32 primCount=0, validPrims=0;
    bool hasRectlist=false;
    for (U32 dw=0;dw<batchEndDw;++dw) {
        const U32 op=readWord(batch+dw*4);
        if (op==0x784b0000u && dw>firstVbBatchDw && dw+1<drawEndDw && readWord(batch+(dw+1)*4)==0x0000000fu)
            hasRectlist=true;
        if ((op&0xffff0000u)==0x7b000000u) {
            ++primCount;
            if (op==0x7b000008u && dw>firstVbBatchDw && dw+10<=drawEndDw &&
                readWord(batch+(dw+1)*4)==0u && readWord(batch+(dw+2)*4)==3u &&
                readWord(batch+(dw+3)*4)==0u && readWord(batch+(dw+4)*4)==1u) ++validPrims;
        }
    }
    if (!hasRectlist || primCount!=copyCount || validPrims!=copyCount) return bfail(9u);

    const U32 savedCount=append ? plan.count : 0u;
    if (savedCount+copyCount>BlitPlan::Limit) return bfail(15u);
    U32 dstIdx=savedCount;
    for (U32 ci=0u; ci<copyCount; ++ci) {
        const U32 t30001Off=firstPairOff+ci*84u;
        const U32 vbOffTok=t30001Off+56u;
        Transfer op={};
        bool skipped=false;
        if (!decodeBlit3dSurfaceCopyPair(entries,groupCount,cmd,t30001Off,vbOffTok,batch,drawEndDw,
                                         batchID,instID,dynID,sshID,metaOf,driverOf,op,skipped,outFailStep))
            return false;
        if (!skipped) plan.ops[dstIdx++]=op;
    }
    plan.count=dstIdx;
    plan.isNoOp=(dstIdx==0u);
    return true;
}

// Decode one validated 0x10000 sub-segment's blit/clear/sync command stream
// (shared by standalone planBlitsEx and Compute/Render+Blit mixed command buffers).
template<class MetaOf, class DriverOf, class VaOf>
bool planBlitsSubSegment(const unsigned char *entries, U32 groupCount, U32 totalRes,
                         const unsigned char *cmd, U32 end,
                         MetaOf metaOf, DriverOf driverOf, VaOf vaOf,
                         BlitPlan &plan, U32 *outFailStep=nullptr,
                         bool append=false, U32 fallbackInstID=0u, U32 fallbackDynID=0u, U32 fallbackSshID=0u,
                         U32 *outFailPos=nullptr) {
    if (outFailStep) *outFailStep=0u;
    if (outFailPos) *outFailPos=0u;
    if (!append) {
        plan.count=0;
        plan.isNoOp=false;
    }
    const U32 startN=append ? plan.count : 0u;
    if (end>BlitPlan::MaxCommands) return false;
    // Empty command buffer commit (e.g. QuartzCore/AppKit fence-only submit: rc>=1, end==0).
    if (!end) {
        if (!append) plan.isNoOp=true;
        return true;
    }
    if (totalRes<2 || end<68) return false;
    // 68+-byte 0x10000 + 0x10001(40+fences) sub-segment: either empty synchronizeResource: (drawDw==0)
    // OR small-buffer inline MI_STORE_DATA_IMM fillBuffer: (<= 1 KiB, drawDw >= 4)!
    U32 syncEndSz=0u;
    if (end>=68u && readWord(cmd)==0x10000 && readWord(cmd+4)==28 &&
        validBlitEndTok(cmd,28u,end,syncEndSz)) {
        const U32 batchBaseBytes = readWord(cmd+16);
        const U32 drawDw = readWord(cmd+36), endDw = readWord(cmd+40);
        if (readWord(cmd+8) || readWord(cmd+12) || (batchBaseBytes & 3u) ||
            readWord(cmd+20) || readWord(cmd+24)) return false;
        if (drawDw == 0u && endDw == 56u && readWord(cmd+44) == 1u &&
            (!readWord(cmd+48) || readWord(cmd+48) == 0x800u)) {
            if (readWord(cmd+52) || readWord(cmd+56) || readWord(cmd+64)) return false;
            if (!append) plan.isNoOp=true;
            return true;
        }
        if (drawDw >= 4u && drawDw <= endDw && totalRes >= 3u) {
            const U32 batchID = resRefID(entries, 0u);
            U32 batchBytes = 0u;
            const unsigned char *batchRaw = batchID ? driverOf(batchID, batchBytes) : nullptr;
            if (!batchRaw || U64(batchBaseBytes) + U64(drawDw) * 4u > batchBytes) return false;
            const unsigned char *batch = batchRaw + batchBaseBytes;
            U32 n = startN;
            U32 o = 0u;
            while (o + 4u <= drawDw * 4u) {
                const U32 hdr = readWord(batch + o);
                if (!hdr) { o += 4u; continue; }
                if (hdr == 0x05000000u) break;
                const U32 ty = hdr >> 29;
                if (ty == 0u && ((hdr >> 23) & 0x3Fu) == 0x20u) {
                    // MI_STORE_DATA_IMM: dw = (hdr & 0x3FFu) + 2u, DW1=addrLo, DW2=addrHi, DW3..=data dwords!
                    const U32 dw = (hdr & 0x3FFu) + 2u;
                    if (dw < 4u || o + dw * 4u > drawDw * 4u) return false;
                    const U64 dstVa = U64(readWord(batch + o + 4u)) | (U64(readWord(batch + o + 8u)) << 32);
                    const U32 fillDw = readWord(batch + o + 12u);
                    const U32 nWords = dw - 3u;
                    for (U32 k = 1u; k < nWords; ++k) {
                        if (readWord(batch + o + 12u + k * 4u) != fillDw) return false;
                    }
                    const U32 fillBytes = nWords * 4u;
                    if (!fillBytes || fillBytes > BlitPlan::MaxTransferBytes || n >= BlitPlan::Limit) return false;
                    U32 dstID = 0u, dstOff = 0u;
                    bool dstIsHeap = false;
                    for (U32 g = 0u; g < groupCount && !dstID; ++g) {
                        const U32 lanes = resGroupLaneCount(entries, g);
                        for (U32 lane = 0u; lane < lanes; ++lane) {
                            const U32 ref = (g << 3) | lane;
                            if (ref == 0u || ref == 8u) continue;
                            const U32 rid = resRefID(entries, ref);
                            const U32 acc = resRefFlags(entries, ref);
                            const U32 rsz = resRefSize(entries, ref);
                            if (!rid || rid == batchID || (acc & 1u) == 0u) continue;
                            const U64 bva = vaOf(rid);
                            if (!bva || dstVa < bva) continue;
                            ResourceMeta m = metaOf(rid);
                            bool isH = false;
                            if (!m.transferable && !m.isIOSurface) {
                                U32 dLen = 0u;
                                if (driverOf(rid, dLen) && dLen && dLen == rsz) {
                                    m = {dLen, 0u, 0u, 0u, 0u, 0u, true, false, false};
                                    isH = true;
                                }
                            }
                            if (!m.transferable || m.isIOSurface || m.isTileY || !m.length || m.length != rsz) continue;
                            const U64 delta = dstVa - bva;
                            if (delta <= m.length && fillBytes <= m.length - delta) {
                                dstID = rid;
                                dstOff = U32(delta);
                                dstIsHeap = isH;
                                break;
                            }
                        }
                    }
                    if (!dstID) return false;
                    Transfer op = {};
                    op.dst = {dstID, dstOff};
                    op.dstIsHeapBacking = dstIsHeap;
                    op.fill = fillDw;
                    op.length = op.rowBytes = op.dstPitch = fillBytes;
                    op.rows = 1u;
                    plan.ops[n++] = op;
                    o += dw * 4u;
                } else if (ty == 3u && (hdr & 0xFFFF0000u) == 0x7A000000u) {
                    // PIPE_CONTROL flush between fills/syncs
                    const U32 dw = (hdr & 0xFFu) + 2u;
                    if (o + dw * 4u > drawDw * 4u) return false;
                    o += dw * 4u;
                } else {
                    return false;
                }
            }
            if (n > startN) {
                plan.count = n;
                plan.isNoOp = false;
                return true;
            }
            return false;
        }
        return false;
    }
    // Check for verified pure MTLLoadActionClear render pass or 1..N 0x30001 3D full-surface/sub-rect/1DArray-slice copies
    // (standalone with 0x10003: 100+N*84+fences bytes OR compact trailing inheriting STATE_BASE_ADDRESS: 68+N*84+fences bytes).
    if (end>=176u && readWord(cmd+28)==0x10005 && validBlitEndTok(cmd,136u,end,syncEndSz))
        return planRenderClear(entries,groupCount,cmd,end,metaOf,driverOf,plan,append);
    if ((end>=156u && readWord(cmd+28)==0x10003u && readWord(cmd+32)==32u &&
         readWord(cmd+60)==0x30001u && readWord(cmd+64)==56u && (((readWord(cmd+112)>>16)&0xFFu)==4u) &&
         validBlitEndTok(cmd,116u,end,syncEndSz)) ||
        (end>=124u && readWord(cmd+28)==0x30001u && readWord(cmd+32)==56u && (((readWord(cmd+80)>>16)&0xFFu)==4u) &&
         validBlitEndTok(cmd,84u,end,syncEndSz))) {
        if (!append) plan.isNoOp=true;
        return true;
    }
    if ((end>=184u && readWord(cmd+28)==0x10003 && readWord(cmd+60)==0x30001) ||
        (end>=152u && readWord(cmd+28)==0x30001))
        return planBlit3dSurfaceCopy(entries,groupCount,cmd,end,metaOf,driverOf,plan,outFailStep,append,
                                     fallbackInstID,fallbackDynID,fallbackSshID);
    if (totalRes<3) return false;
    auto resolveResource=[&](U32 ref, bool write, bool allowTileY, bool allowHeapBuf,
                             U32 &outID, ResourceMeta &outMeta, bool &outIsHeap) {
        outIsHeap=false;
        if (!validResRef(entries,groupCount,ref) || ref==0u || ref==8u) return false;
        const U32 id=resRefID(entries,ref), access=resRefFlags(entries,ref), rsz=resRefSize(entries,ref);
        if (!id || id==resRefID(entries,0u) || id==resRefID(entries,8u) ||
            (!access || (write && (access&1u)==0u))) return false;
        ResourceMeta meta=metaOf(id);
        if (!meta.transferable && allowHeapBuf && !meta.isIOSurface) {
            U32 dLen=0u;
            if (driverOf(id,dLen) && dLen && dLen==rsz) {
                meta={dLen,0u,0u,0u,0u,0u,true,false,false};
                outIsHeap=true;
            }
        }
        if (!meta.transferable || (!allowTileY && meta.isTileY) || !meta.length ||
            !matchesResourceBytes(meta,rsz))
            return false;
        outID=id;
        outMeta=meta;
        return true;
    };
    auto resolve=[&](U32 ref, U32 offset, U32 length, bool write, U32 alignBytes, Range &range, bool &outIsHeap) {
        U32 id=0;
        ResourceMeta meta={};
        if (!length || length>BlitPlan::MaxTransferBytes ||
            (alignBytes>1u && ((length%alignBytes) || (offset%alignBytes))) ||
            !resolveResource(ref,write,false,true,id,meta,outIsHeap) || meta.isIOSurface ||
            offset>meta.length || length>meta.length-offset) return false;
        range={id,offset};
        return true;
    };
    U32 pos=0u;
    auto bfail=[&](U32 step) -> bool {
        if (outFailStep) *outFailStep=step;
        if (outFailPos) *outFailPos=pos;
        return false;
    };
    // The supported blit path has no inline Gen11 batch outside the blit tokens.
    if (readWord(cmd)!=0x10000 || readWord(cmd+4)!=28) return bfail(31u);
    // cmd+12 holds optional batchRef (non-zero when mixed with 0x30001 3D blit pairs);
    // cmd+20 holds Apple's 0x10000 engine/sub-segment flags (e.g. 0x100, 0x10004 in Maps/VectorKit).
    const U32 batchRef=readWord(cmd+12);
    const U32 batchBaseBytes=readWord(cmd+16);
    if (readWord(cmd+8) || (batchRef && !validResRef(entries,groupCount,batchRef)) ||
        (batchBaseBytes & 3u) || (readWord(cmd+24) & ~1u)) return bfail(32u);
    const U32 batchID=resRefID(entries,batchRef);
    U32 curInstID=fallbackInstID, curDynID=fallbackDynID, curSshID=fallbackSshID;
    U32 batchBytes=0u;
    const unsigned char *batchRaw=nullptr;
    bool saw3dBlit=false, sawNoOp=false;
    U32 n=startN;
    pos=28u;
    while (end-pos>=8) {
        auto word=[&](U32 offset) { return readWord(cmd+pos+offset); };
        const U32 token=word(0), size=word(4);
        if (size>end-pos || size<12) return bfail(33u);
        if (token!=0x10001u && token!=0x10003u && token!=0x30001u && word(8)) return bfail(33u);
        if (token==0x10001) {
            U32 endSz=0u;
            if (!validBlitEndTok(cmd,pos,end,endSz) || endSz!=size || (n==startN && !sawNoOp))
                return bfail(34u);
            if (saw3dBlit) {
                const U32 drawEndDw=word(8), batchEndDw=word(12);
                if (drawEndDw>=batchEndDw || !batchRaw || batchBaseBytes>=batchBytes ||
                    U64(batchBaseBytes)+(U64(batchEndDw)+1u)*4u>batchBytes)
                    return bfail(34u);
            } else {
                if (word(8) || (word(12) && word(12) != 56u && (word(12) & 3u)) || word(16)>1u ||
                    (word(20) && word(20)!=0x800u && word(20)!=0x48u && word(20)!=0x8b8u && (word(20) & 3u)) ||
                    word(24) || word(28) || (word(36) && (word(36) & ~0x100FFu)!=0u))
                    return bfail(34u);
            }
            plan.count=n;
            plan.isNoOp=(n==0u);
            return true;
        }
        if (token==0x10003u && size==32u) {
            const U32 instRef=word(12), dynRef=word(16), sshRef=word(20);
            curInstID=validResRef(entries,groupCount,instRef) ? resRefID(entries,instRef) : 0u;
            curDynID =validResRef(entries,groupCount,dynRef)  ? resRefID(entries,dynRef)  : 0u;
            curSshID =validResRef(entries,groupCount,sshRef)  ? resRefID(entries,sshRef)  : 0u;
            saw3dBlit=true;
            pos+=size;
            continue;
        }
        if (token==0x30001u && size==56u) {
            if (n==BlitPlan::Limit) return bfail(35u);
            const bool hasVb=(pos+84u<=end && readWord(cmd+pos+56u)==0x10005u && readWord(cmd+pos+60u)==28u);
            if (!hasVb) return bfail(33u);
            if (!batchRaw) batchRaw=driverOf(batchID,batchBytes);
            if (!batchRaw || batchBaseBytes>=batchBytes) return bfail(39u);
            const U32 availDw=(batchBytes-batchBaseBytes)/4u;
            Transfer op3d={};
            bool skipped=false;
            U32 step3d=0u;
            if (!decodeBlit3dSurfaceCopyPair(entries,groupCount,cmd,pos,pos+56u,batchRaw+batchBaseBytes,availDw,
                                             batchID,curInstID,curDynID,curSshID,metaOf,driverOf,
                                             op3d,skipped,&step3d))
                return bfail(60u + (step3d & 0x1Fu));
            saw3dBlit=true;
            if (skipped) sawNoOp=true;
            else plan.ops[n++]=op3d;
            pos+=84u;
            continue;
        }
        if (n==BlitPlan::Limit) return bfail(35u);
        Transfer op={};
        if (token==0x30002 && size==48) {
            // One contiguous 32-bit fill rectangle, no partial leading row.
            if (word(20)!=16384 || word(28)!=4 || word(32) || word(36) || !word(40) ||
                word(40)>4096 || !word(44) || word(44)>1024 || (word(44)>1 && word(40)!=4096)) return bfail(36u);
            const U64 len=U64(word(40))*word(44)*4;
            if (len>BlitPlan::MaxTransferBytes) return bfail(37u);
            op.fill=word(16);
            op.length=op.rowBytes=op.dstPitch=U32(len);
            op.rows=1;
            if (!resolve(word(12),word(24),op.length,true,4u,op.dst,op.dstIsHeapBacking)) return bfail(38u);
        } else if (token==0x30003 && size==112) {
            // 0x30003 +12 holds 32-bit cross-engine cache-flush/sync/tag flags (e.g. 0x40 WindowServer, 0x3998014d Maps);
            // +20/+24 hold optional sub-segment sync fence/status bits.
            if (word(16) || word(28)) return bfail(41u);
            // Byte +83 (bits[31:24]) is uninitialized stack padding in 25G342 (e.g. 0x2e030303 in Maps);
            // bytes +80/+81/+82 hold srcTile, dstTile, and dir.
            const U32 mode=word(80) & 0x00FFFFFFu;
            if (mode==0) {
                // Linear buffer-to-buffer copy (dword +84 is uninitialized padding in 25G342).
                for (U32 i=88;i<104;i+=4) if (word(i)) return bfail(42u);
                const U32 width=word(104), height=word(108);
                // Bytes +76, +77, and +79 are uninitialized padding in the 25G342 layout;
                // bpp lives in byte +78 ((word(76)>>16)&0xff).
                if (!width || width>4096 || !height || height>4096 || word(72)!=GenFmtR8Uint ||
                    ((word(76)>>16)&0xffu)!=1 || word(44)!=width || word(52)!=width ||
                    word(60)!=width || word(68)!=width || word(48)!=height+1 || word(64)!=height+1) return bfail(43u);
                const U64 len=U64(width)*height;
                if (len>BlitPlan::MaxTransferBytes) return bfail(44u);
                op.length=op.rowBytes=op.srcPitch=op.dstPitch=U32(len);
                op.rows=1;
                if (!resolve(word(32),word(40),op.length,false,1u,op.src,op.srcIsHeapBacking) ||
                    !resolve(word(36),word(56),op.length,true,1u,op.dst,op.dstIsHeapBacking)) return bfail(45u);
                if (op.src.id==op.dst.id &&
                    !(U64(op.dst.offset)+op.length<=op.src.offset || U64(op.src.offset)+op.length<=op.dst.offset))
                    return bfail(46u);
            } else if (((mode & 0xFFFF0000u) == 0x10000u || (mode & 0xFFFF0000u) == 0x20000u ||
                        (mode & 0xFFFF0000u) == 0x30000u) &&
                       ((mode & 0xFFu) == 0u || (mode & 0xFFu) == 3u) &&
                       (((mode >> 8) & 0xFFu) == 0u || ((mode >> 8) & 0xFFu) == 3u)) {
                // 2D buffer<->texture and texture<->texture rectangle copy
                // (Linear IOSurface/buffer textures AND hardware TileY textures:
                //  bits[17:16]=dir (1=buf->tex,2=tex->buf,3=tex->tex), bits[15:8]=dstTile, bits[7:0]=srcTile).
                const U32 dir = mode & 0xFFFF0000u;
                const U32 genFmt=word(72), bpp=(word(76)>>16)&0xffu;
                if (!supportedLinearFormat(genFmt,bpp)) return bfail(47u);
                const U32 srcOff=word(40), srcW=word(44), srcH=word(48), srcPitch=word(52);
                const U32 dstOff=word(56), dstW=word(60), dstH=word(64), dstPitch=word(68);
                const U32 srcX=word(88), srcY=word(92), dstX=word(96), dstY=word(100);
                const U32 copyW=word(104), copyH=word(108);
                if (!copyW || copyW>MaxTextureDim || !copyH || copyH>MaxTextureDim ||
                    !srcW || srcW>MaxTextureDim || !srcH || srcH>MaxTextureDim ||
                    !dstW || dstW>MaxTextureDim || !dstH || dstH>MaxTextureDim ||
                    srcX>srcW || copyW>srcW-srcX || srcY>srcH || copyH>srcH-srcY ||
                    dstX>dstW || copyW>dstW-dstX || dstY>dstH || copyH>dstH-dstY) return bfail(48u);
                const U64 rowBytes=U64(copyW)*bpp;
                const U64 totalBytes=rowBytes*copyH;
                if (!rowBytes || rowBytes>MaxTexturePitch ||
                    totalBytes>BlitPlan::MaxTransferBytes ||
                    srcPitch<U64(srcW)*bpp || srcPitch>MaxTexturePitch ||
                    dstPitch<U64(dstW)*bpp || dstPitch>MaxTexturePitch) return bfail(49u);
                U32 srcID=0, dstID=0;
                ResourceMeta srcMeta={}, dstMeta={};
                if (!resolveResource(word(32),false,true,(dir==0x10000u),srcID,srcMeta,op.srcIsHeapBacking)) return bfail(50u);
                if (!resolveResource(word(36),true,true,(dir==0x20000u),dstID,dstMeta,op.dstIsHeapBacking)) return bfail(51u);
                // 25G342 expresses a mip blit in physical coordinates in the tiled
                // image. E.g. a 128x64 texture with LOD1 at (0,64) reports 128x96.
                // Keep the pitch, allocation, format and rectangle checks for both ends.
                auto matchesImage = [&](const ResourceMeta &m,U32 w,U32 h,U32 pitch) {
                    if (!m.isIOSurface && !m.isTileY) return true;
                    if (w!=m.width || pitch!=m.pitch || bpp!=m.bpp) return false;
                    if (h==m.height) return true;
                    return !m.isIOSurface && m.isTileY && m.mips>1u && h>m.height &&
                           U64((h+31u)&~31u)*pitch<=m.length;
                };
                if (!matchesImage(srcMeta,srcW,srcH,srcPitch)) return bfail(52u);
                if (!matchesImage(dstMeta,dstW,dstH,dstPitch)) return bfail(53u);
                U64 srcStart=0, srcEnd=0, dstStart=0, dstEnd=0;
                if (srcMeta.isTileY) {
                    if ((srcPitch & 127u) || (srcOff & 4095u) || srcOff>srcMeta.length ||
                        U64((srcH+31u)&~31u)*srcPitch>srcMeta.length-srcOff) return bfail(54u);
                    op.src={srcID,srcOff};
                    op.srcIsTileY=true;
                    op.srcTileX=srcX*bpp;
                    op.srcTileY=srcY;
                } else {
                    srcStart=U64(srcOff)+U64(srcY)*srcPitch+U64(srcX)*bpp;
                    srcEnd=srcStart+U64(copyH-1)*srcPitch+rowBytes;
                    if (srcStart>srcMeta.length || srcEnd>srcMeta.length) return bfail(55u);
                    op.src={srcID,U32(srcStart)};
                }
                if (dstMeta.isTileY) {
                    if ((dstPitch & 127u) || (dstOff & 4095u) || dstOff>dstMeta.length ||
                        U64((dstH+31u)&~31u)*dstPitch>dstMeta.length-dstOff) return bfail(56u);
                    op.dst={dstID,dstOff};
                    op.dstIsTileY=true;
                    op.dstTileX=dstX*bpp;
                    op.dstTileY=dstY;
                } else {
                    dstStart=U64(dstOff)+U64(dstY)*dstPitch+U64(dstX)*bpp;
                    dstEnd=dstStart+U64(copyH-1)*dstPitch+rowBytes;
                    if (dstStart>dstMeta.length || dstEnd>dstMeta.length) return bfail(57u);
                    op.dst={dstID,U32(dstStart)};
                }
                if (srcID==dstID) {
                    if (srcMeta.isTileY && dstMeta.isTileY && srcOff==dstOff && srcPitch==dstPitch) {
                        // Exact identity self-copy (Maps/VectorKit cache-sync blit) is a no-op!
                        if (dstX==srcX && dstY==srcY) { sawNoOp=true; pos+=size; continue; }
                        const bool disjointRect=(dstX+copyW<=srcX || srcX+copyW<=dstX ||
                                                 dstY+copyH<=srcY || srcY+copyH<=dstY);
                        // Overlapping same-TileY copy (e.g. Maps/VectorKit 39x1 row shift srcX=0->dstX=38) is
                        // atomic when the entire rect fits in one linear bounce chunk (<= BlitPlan::MaxBytes).
                        if (!disjointRect && totalBytes>BlitPlan::MaxBytes) return bfail(58u);
                    } else if (srcMeta.isTileY || dstMeta.isTileY) {
                        const U64 sLo=srcMeta.isTileY ? U64(srcOff) : srcStart;
                        const U64 sHi=srcMeta.isTileY ? (U64(srcOff)+U64((srcH+31u)&~31u)*srcPitch) : srcEnd;
                        const U64 dLo=dstMeta.isTileY ? U64(dstOff) : dstStart;
                        const U64 dHi=dstMeta.isTileY ? (U64(dstOff)+U64((dstH+31u)&~31u)*dstPitch) : dstEnd;
                        if (!(dHi<=sLo || sHi<=dLo)) return bfail(58u);
                    } else if (dstStart==srcStart && dstPitch==srcPitch) {
                        sawNoOp=true; pos+=size; continue;
                    } else if (!(dstEnd<=srcStart || srcEnd<=dstStart)) {
                        return bfail(59u);
                    }
                }
                op.length=U32(totalBytes);
                if (!op.srcIsTileY && !op.dstIsTileY && srcPitch==rowBytes && dstPitch==rowBytes && !(totalBytes%32)) {
                    op.rowBytes=op.srcPitch=op.dstPitch=U32(totalBytes);
                    op.rows=1;
                } else {
                    op.rowBytes=U32(rowBytes);
                    op.rows=copyH;
                    op.srcPitch=srcPitch;
                    op.dstPitch=dstPitch;
                }
            } else return bfail(40u);
        } else return bfail(39u);
        plan.ops[n++]=op;
        pos+=size;
    }
    return false;
}

// Minimal-header pre-filter for Work::prepare: inspects at most 4 dwords from
// cmd to reject Compute (0x40000) and Render CBs before copying bulk bytes.
inline bool isPlausibleBlitSubCmd(const unsigned char *cmd, U32 end) {
    if (end == 0u) return true;
    if (end < 68u || end > BlitPlan::MaxCommands) return false;
    const U32 tok0 = readWord(cmd);
    const U32 sz0  = readWord(cmd + 4u);
    const U32 tok1 = readWord(cmd + 28u);
    if (tok0 != 0x10000u || sz0 != 28u) {
        if ((end >= 156u && tok1 == 0x10003u && readWord(cmd + 60u) == 0x30001u) ||
            (end >= 124u && tok1 == 0x30001u))
            return true;
        return false;
    }
    U32 tmpEndSz = 0u;
    if ((tok1 & 0xFFFF0000u) == 0x30000u) return true; // 0x30000..0x30005 blit tokens
    if (tok1 == 0x10001u) return validBlitEndTok(cmd, 28u, end, tmpEndSz); // 68+B sync or inline MI_STORE_DATA_IMM fill
    if (tok1 == 0x10005u) return end >= 176u && validBlitEndTok(cmd, 136u, end, tmpEndSz); // 176+B pure MTLLoadActionClear
    if (tok1 == 0x10003u) return end >= 156u && (readWord(cmd + 60u) & 0xFFFF0000u) == 0x30000u;
    return false;
}

// Scan a sub-segment's token stream for 0x10003 (STATE_BASE_ADDRESS) so trailing
// compact 0x30001 blit sub-segments (including ModeMixed slices) inherit inst/dyn/ssh IDs.
inline void scanSubSegmentStateBase(const unsigned char *entries, U32 groupCount,
                                    const unsigned char *cmd, U32 end,
                                    U32 &curInstID, U32 &curDynID, U32 &curSshID) {
    if (end < 60u || readWord(cmd) != 0x10000u || readWord(cmd + 4u) != 28u) return;
    for (U32 pos = 28u; pos + 8u <= end; ) {
        const U32 tok = readWord(cmd + pos), sz = readWord(cmd + pos + 4u);
        if (sz < 12u || sz > end - pos || (sz & 3u)) break;
        if (tok == 0x10003u && sz == 32u) {
            const U32 instRef = readWord(cmd + pos + 12u);
            const U32 dynRef  = readWord(cmd + pos + 16u);
            const U32 sshRef  = readWord(cmd + pos + 20u);
            if (validResRef(entries, groupCount, instRef)) curInstID = resRefID(entries, instRef);
            if (validResRef(entries, groupCount, dynRef))  curDynID  = resRefID(entries, dynRef);
            if (validResRef(entries, groupCount, sshRef))  curSshID  = resRefID(entries, sshRef);
        }
        pos += sz;
    }
}

// Based on the Intel plug-in's v2 segment list, with 88-byte 6-lane resource groups.
// Resolve each use against an owned buffer or IOSurface texture. Driver buffers are never written.
// Optional subBegin/subEnd (0, 0 = all sub-segments) slices a range for ModeMixed CBs.
template<class MetaOf, class DriverOf, class VaOf>
bool planBlitsExVa(const void *list, U64 listBytes, const void *commands,
                   U64 commandBytes, MetaOf metaOf, DriverOf driverOf, VaOf vaOf, BlitPlan &plan,
                   U32 *outFailStep=nullptr, bool allowAnySeq=false,
                   U32 subBegin=0u, U32 subEnd=0u, U32 cmdBase=0u,
                   U32 fallbackInstID=0u, U32 fallbackDynID=0u, U32 fallbackSshID=0u) {
    if (outFailStep) *outFailStep=0u;
    plan.count=0;
    plan.isNoOp=false;
    if (!list || !commands || listBytes<16) { if (outFailStep) *outFailStep=0x201u; return false; }
    const auto *rawList=static_cast<const unsigned char *>(list);
    const auto *rawCmd=static_cast<const unsigned char *>(commands);
    // Skip optional 24-byte 0x40000001 prefix segment (e.g. QuartzCore/WindowServer event/label segment).
    U32 segOff=0;
    if (listBytes>=40 && readWord(rawList+12)==0x40000001u) segOff=24u;
    const auto *header=rawList+segOff;
    const U64 segBytes=listBytes-segOff;
    if (segBytes<16) { if (outFailStep) *outFailStep=0x202u; return false; }
    const U32 seq=readWord(header), nSub=readWord(header+8), outerFlags=readWord(header+12);
    // Empty 0-subsegment fence/event-only commit (e.g. WindowServer sync/present/event-only CB).
    if (nSub==0u && subBegin==0u && (subEnd==0u || subEnd==~0u) && !readWord(header+4) &&
        ((seq>=2 && (allowAnySeq || !(seq&1)) && (outerFlags==0x80000010u || outerFlags==0x00000010u || outerFlags==0u)) ||
         (segOff==24u && seq==0u && outerFlags==0u))) {
        plan.isNoOp=true;
        return true;
    }
    const U32 totalSegBytes=outerFlags & 0x0FFFFFFFu;
    const U32 outerHi=outerFlags>>28;
    if (segBytes<40 || seq<2 || (!allowAnySeq && (seq&1)) || readWord(header+4) || !validSubsegmentCount(nSub,totalSegBytes) ||
        (outerHi!=8u && outerHi!=0u) || totalSegBytes<40u || totalSegBytes>segBytes) {
        if (outFailStep) *outFailStep=0x203u | ((seq&1u)<<4) | ((totalSegBytes>segBytes ? 1u : 0u)<<5);
        return false;
    }
    const U32 effBegin=subBegin;
    const U32 effEnd=(subEnd==0u || subEnd>nSub) ? nSub : subEnd;
    if (effBegin>=effEnd) {
        if (outFailStep) *outFailStep=0x203u;
        return false;
    }
    const bool sliced=(effBegin>0u || effEnd<nSub);
    U32 curInstID=fallbackInstID, curDynID=fallbackDynID, curSshID=fallbackSshID;
    U32 curSubOff=16u;
    bool anyDecoded=false;
    for (U32 sub=0u; sub<nSub; ++sub) {
        if (curSubOff+24u>totalSegBytes) { if (outFailStep) *outFailStep=0x204u; plan.count=0; plan.isNoOp=false; return false; }
        const unsigned char *sHdr=header+curSubOff;
        const U32 subSeq=readWord(sHdr+0), subPad=readWord(sHdr+4);
        const U32 cmdStart=readWord(sHdr+8), cmdEnd=readWord(sHdr+12);
        const U32 totalRes=readWord(sHdr+16), groupCount=readWord(sHdr+20);
        const bool seqOk=(sub==0u && !allowAnySeq) ? (subSeq==seq+1u) : (subSeq>seq);
        const U32 subBytes=24u+groupCount*88u;
        if (!seqOk || subPad || !groupCount || groupCount>MaxResources ||
            totalRes<groupCount || totalRes>groupCount*6u ||
            curSubOff+subBytes>totalSegBytes ||
            cmdStart>cmdEnd || (cmdStart%4) || (cmdEnd%4)) {
            if (outFailStep) *outFailStep=0x100u | (!seqOk ? 1u : 2u);
            plan.count=0; plan.isNoOp=false; return false;
        }
        if (sub<effBegin || sub>=effEnd) {
            if (sub<effBegin && cmdEnd>cmdStart && cmdStart>=cmdBase && U64(cmdEnd-cmdBase)<=commandBytes)
                scanSubSegmentStateBase(sHdr+24u,groupCount,rawCmd+(cmdStart-cmdBase),cmdEnd-cmdStart,
                                        curInstID,curDynID,curSshID);
            curSubOff+=subBytes;
            continue;
        }
        const U32 subLen=cmdEnd-cmdStart;
        const unsigned char *subCmd=rawCmd;
        if (subLen>0u) {
            if (cmdStart<cmdBase || U64(cmdEnd-cmdBase)>commandBytes) {
                if (outFailStep) *outFailStep=0x102u;
                plan.count=0; plan.isNoOp=false; return false;
            }
            subCmd=rawCmd+(cmdStart-cmdBase);
        } else if (!sliced && cmdBase==0u && !allowAnySeq && cmdEnd>commandBytes) {
            if (outFailStep) *outFailStep=0x102u;
            plan.count=0; plan.isNoOp=false; return false;
        }
        if (!planBlitsSubSegment(sHdr+24u,groupCount,totalRes,subCmd,subLen,
                                 metaOf,driverOf,vaOf,plan,outFailStep,anyDecoded,
                                 curInstID,curDynID,curSshID)) {
            plan.count=0; plan.isNoOp=false; return false;
        }
        if (subLen>0u)
            scanSubSegmentStateBase(sHdr+24u,groupCount,subCmd,subLen,curInstID,curDynID,curSshID);
        anyDecoded=true;
        curSubOff+=subBytes;
    }
    if (curSubOff!=totalSegBytes) { plan.count=0; plan.isNoOp=false; return false; }
    plan.isNoOp=(plan.count==0u);
    return true;
}

template<class MetaOf, class DriverOf>
bool planBlitsEx(const void *list, U64 listBytes, const void *commands,
                 U64 commandBytes, MetaOf metaOf, DriverOf driverOf, BlitPlan &plan,
                 U32 subBegin=0u, U32 subEnd=0u) {
    auto noVa=[](U32)->U64 { return 0ull; };
    return planBlitsExVa(list,listBytes,commands,commandBytes,metaOf,driverOf,noVa,plan,
                         nullptr,false,subBegin,subEnd);
}

// Backward-compatible overload for buffer-only unit tests.
template<class SizeOf> bool planBlits(const void *list, U64 listBytes, const void *commands,
                                     U64 commandBytes, SizeOf sizeOf, BlitPlan &plan,
                                     U32 subBegin=0u, U32 subEnd=0u) {
    auto metaOf=[&](U32 id)->ResourceMeta {
        const U32 sz=U32(sizeOf(id));
        return sz ? ResourceMeta{sz,0,0,0,0,0,true,false,false} : ResourceMeta{};
    };
    auto noDriver=[](U32, U32 &len)->const unsigned char * { len=0; return nullptr; };
    return planBlitsEx(list,listBytes,commands,commandBytes,metaOf,noDriver,plan,subBegin,subEnd);
}

// Copy the mutable lists once before validation. The session lock protects
// handle lifetime, while the producer can still change individual words.
struct Work {
    unsigned char list[BlitPlan::MaxList], commands[BlitPlan::MaxCommands];
    BlitPlan plan;
    U32 lastFailStep=0u;
    template<class Mapping> bool prepare(const Submission &s, const Storage<Mapping> &pool,
                                         U32 subBegin=0u, U32 subEnd=0u) {
        plan.count=0;
        plan.isNoOp=false;
        lastFailStep=0u;
        if (s.count!=1 || !s.scheduled || !s.completed || s.scheduled==s.completed || s.commands==s.segments)
            return false;
        const auto *a=pool.list(s.segments), *b=pool.list(s.commands);
        if (!a || !b || a->bytes<16u) { lastFailStep=0x201u; return false; }

        // Minimal-header pre-check on shared memory BEFORE copying any bulk list/command bytes.
        // Rejects Compute (0x40000) and Render CBs with 0 bytes copied, and copies only the
        // exact segment & command slice needed when the submission is a plausible blit.
        const unsigned char *rawList=a->cpu;
        const unsigned char *rawCmd=b->cpu;
        const U32 segOff=(a->bytes>=40u && readWord(rawList+12u)==0x40000001u) ? 24u : 0u;
        const U64 segAvail=a->bytes-segOff;
        if (segAvail<16u) { lastFailStep=0x202u; return false; }
        const unsigned char *outer=rawList+segOff;
        const U32 seq=readWord(outer), pad4=readWord(outer+4u);
        const U32 nSub=readWord(outer+8u), outerFlags=readWord(outer+12u);

        // Empty 0-subsegment fence/event-only commit: copy only 16 or 40 header bytes.
        if (nSub==0u) {
            if (subBegin!=0u || (subEnd!=0u && subEnd!=~0u) || pad4 ||
                !((seq>=2u && (outerFlags==0x80000010u || outerFlags==0x00000010u || outerFlags==0u)) ||
                  (segOff==24u && seq==0u && outerFlags==0u))) {
                lastFailStep=0x203u;
                return false;
            }
            const U32 hdrBytes=segOff+16u;
            __builtin_memcpy(list,rawList,hdrBytes);
            return planBlitsExVa(list,hdrBytes,commands,0u,
                                 [&](U32 id){ return pool.metaOf(id); },
                                 [&](U32 id, U32 &len){ return pool.driverBytesOf(id,len); },
                                 [&](U32 id){ return pool.vaOf(id); },
                                 plan,&lastFailStep,true);
        }

        const U32 totalSegBytes=outerFlags & 0x0FFFFFFFu;
        const U32 outerHi=outerFlags>>28;
        if (segAvail<40u || seq<2u || pad4 || !validSubsegmentCount(nSub,totalSegBytes) ||
            (outerHi!=8u && outerHi!=0u) || totalSegBytes<40u || totalSegBytes>segAvail) {
            lastFailStep=0x203u | ((seq&1u)<<4) | ((totalSegBytes>segAvail ? 1u : 0u)<<5);
            return false;
        }
        const U32 effBegin=subBegin;
        const U32 effEnd=(subEnd==0u || subEnd>nSub) ? nSub : subEnd;
        if (effBegin>=effEnd) { lastFailStep=0x203u; return false; }

        U32 curSubOff=16u;
        U32 sliceSegStart=0u, sliceSegEnd=0u;
        U32 minCmdStart=~0u, maxCmdEnd=0u;
        bool hasCmdBytes=false;
        bool needsCompactStateBase=false;
        for (U32 sub=0u; sub<nSub; ++sub) {
            if (curSubOff+24u>totalSegBytes) { lastFailStep=0x204u; return false; }
            const unsigned char *sHdr=outer+curSubOff;
            const U32 subSeq=readWord(sHdr+0u), subPad=readWord(sHdr+4u);
            const U32 cmdStart=readWord(sHdr+8u), cmdEnd=readWord(sHdr+12u);
            const U32 totalRes=readWord(sHdr+16u), groupCount=readWord(sHdr+20u);
            const U32 subBytes=24u+groupCount*88u;
            if (subSeq<=seq || subPad || !groupCount || groupCount>MaxResources ||
                totalRes<groupCount || totalRes>groupCount*6u ||
                curSubOff+subBytes>totalSegBytes ||
                cmdStart>cmdEnd || (cmdStart&3u) || (cmdEnd&3u)) {
                lastFailStep=0x100u | ((subSeq<=seq) ? 1u : 2u);
                return false;
            }
            if (sub==effBegin) sliceSegStart=curSubOff;
            if (sub>=effBegin && sub<effEnd) {
                if (cmdEnd>b->bytes) { lastFailStep=0x102u; return false; }
                const U32 subLen=cmdEnd-cmdStart;
                if (!isPlausibleBlitSubCmd(rawCmd+cmdStart,subLen)) return false;
                if (subLen>=152u) needsCompactStateBase=true;
                if (subLen>0u) {
                    if (!hasCmdBytes || cmdStart<minCmdStart) minCmdStart=cmdStart;
                    if (cmdEnd>maxCmdEnd) maxCmdEnd=cmdEnd;
                    hasCmdBytes=true;
                }
                if (sub+1u==effEnd) sliceSegEnd=curSubOff+subBytes;
            }
            curSubOff+=subBytes;
        }
        if (curSubOff!=totalSegBytes) return false;

        U32 fbInst=0u, fbDyn=0u, fbSsh=0u;
        if (needsCompactStateBase && effBegin>0u) {
            U32 scanOff=16u;
            for (U32 sub=0u; sub<effBegin; ++sub) {
                if (scanOff+24u>totalSegBytes) break;
                const unsigned char *sHdr=outer+scanOff;
                const U32 cmdStart=readWord(sHdr+8u), cmdEnd=readWord(sHdr+12u);
                const U32 groupCount=readWord(sHdr+20u);
                if (!groupCount || groupCount>MaxResources) break;
                const U32 subBytes=24u+groupCount*88u;
                if (scanOff+subBytes>totalSegBytes) break;
                if (cmdStart<cmdEnd && !(cmdStart&3u) && !(cmdEnd&3u) && cmdEnd<=b->bytes)
                    scanSubSegmentStateBase(sHdr+24u,groupCount,rawCmd+cmdStart,cmdEnd-cmdStart,
                                            fbInst,fbDyn,fbSsh);
                scanOff+=subBytes;
            }
        }

        const U32 cmdBase=hasCmdBytes ? minCmdStart : 0u;
        const U32 copyCmd=hasCmdBytes ? (maxCmdEnd-minCmdStart) : 0u;
        if (copyCmd>sizeof(commands)) { lastFailStep=0x206u; return false; }
        const bool sliced=(effBegin>0u || effEnd<nSub);
        U32 copyList=0u;
        if (!sliced) {
            copyList=segOff+totalSegBytes;
            if (copyList>sizeof(list)) { lastFailStep=0x205u; return false; }
            __builtin_memcpy(list,rawList,copyList);
        } else {
            if (sliceSegEnd<=sliceSegStart) { lastFailStep=0x205u; return false; }
            const U32 sliceSegBytes=sliceSegEnd-sliceSegStart;
            copyList=16u+sliceSegBytes;
            if (copyList>sizeof(list)) { lastFailStep=0x205u; return false; }
            const U32 synHdr[4]={seq,0u,effEnd-effBegin,(outerHi<<28)|copyList};
            __builtin_memcpy(list,synHdr,16u);
            __builtin_memcpy(list+16u,outer+sliceSegStart,sliceSegBytes);
        }
        if (copyCmd) __builtin_memcpy(commands,rawCmd+cmdBase,copyCmd);
        return planBlitsExVa(list,copyList,commands,copyCmd,
                             [&](U32 id){ return pool.metaOf(id); },
                             [&](U32 id, U32 &len){ return pool.driverBytesOf(id,len); },
                             [&](U32 id){ return pool.vaOf(id); },
                             plan,&lastFailStep,true,0u,0u,cmdBase,fbInst,fbDyn,fbSsh);
    }
    template<class Mapping, class Run> bool run(const Storage<Mapping> &pool, Run transfer) const {
        if (plan.isNoOp && !plan.count) return true;
        for (U32 i=0;i<plan.count;++i) {
            const auto &op=plan.ops[i];
            auto *dst=pool.bytesOf(op.dst.id), *src=pool.bytesOf(op.src.id);
            if (!dst || (op.src.id && !src) ||
                !transfer(op,src ? src+op.src.offset : nullptr,dst+op.dst.offset)) return false;
        }
        return plan.count!=0;
    }
    template<class Mapping, class Run> bool runIO(const Storage<Mapping> &pool, Run transfer) const {
        if (plan.isNoOp && !plan.count) return true;
        auto hasRes=[&](U32 id, bool allowRaw) -> bool {
            if (pool.sizeOf(id)) return true;
            U32 dLen=0u;
            return allowRaw && pool.driverBytesOf(id,dLen) && dLen>0u;
        };
        for (U32 i=0;i<plan.count;++i) {
            const auto &op=plan.ops[i];
            if (!hasRes(op.dst.id,op.dstIsHeapBacking) ||
                (op.src.id && !hasRes(op.src.id,op.srcIsHeapBacking)) ||
                !transfer(op)) return false;
        }
        return plan.count!=0;
    }
};

// IOAccelFenceMachine callback arguments on Tahoe x86_64.
struct Notification {
    U64 words[7];
    Notification(U64 cookie, U64 start, U64 end)
        : words{cookie,0,U32(start),start>>32,U32(end),end>>32,0} {}
};
} // namespace IntelGtConnection
