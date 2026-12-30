// SPDX-License-Identifier: MIT
#pragma once
#include "IntelGtBlitPlan.hpp"
#include "IntelGtRcsFullMetalABI.h"
#include "IntelGtFixedKernels.hpp"

namespace IntelGtConnection {
// Only the two fixed kernels can reach Stage 4. The command stream, resource
// addresses and event records supplied by Metal never enter the GPU arena.
constexpr U32 LaneBytes=8*sizeof(U32);
constexpr U32 CopyCode=IGGT_FULL_CUSTOM_CODE_MIN;
constexpr U32 FillCode=CopyCode+((sizeof(IntelGtKernels::transfer)+63u)&~63u);
static_assert(FillCode+sizeof(IntelGtKernels::paint)<=IGGT_FULL_CODE_BYTES,"fixed code heap");
static_assert(BlitPlan::MaxBytes*2<=IGGT_FULL_DATA_BYTES && BlitPlan::MaxBytes/LaneBytes<=4096,
              "fixed compute limits");

// Fast, strict-aliasing-safe 32-bit pattern fill (bytes must be a multiple of 4).
inline void fillWords32(unsigned char *dst, U32 bytes, U32 fillWord) {
    if ((fillWord & 0xFFu) == ((fillWord >> 8) & 0xFFu) &&
        (fillWord & 0xFFFFu) == (fillWord >> 16)) {
        __builtin_memset(dst, int(fillWord & 0xFFu), bytes);
        return;
    }
    const U64 fill64 = U64(fillWord) | (U64(fillWord) << 32);
    U32 i = 0u;
    for (; i + 8u <= bytes; i += 8u) __builtin_memcpy(dst + i, &fill64, 8u);
    if (i + 4u <= bytes) __builtin_memcpy(dst + i, &fillWord, 4u);
}

// The built-in textured quad uses normalized coordinates. Filter one LOD at
// a time with the hardware sampler, preserving sRGB conversion and float data.
// Even dimensions can be split at exact 2:1 boundaries without filtering seams.
template<class Mapping,class Render>
bool executeMipLevel(const Transfer &op,const Storage<Mapping> &pool,unsigned char *arena,U64 capacity,
                     unsigned char *scratch,U32 scratchCap,IgGtFullRenderRequest &req,Render render) {
    const U32 bpp=formatBpp(op.mipFormat);
    if (!arena || capacity!=IGGT_FULL_ARENA_BYTES || !op.src.id || op.src.id!=op.dst.id ||
        !op.mipWidth || !op.mipHeight || op.mipWidth>MaxTextureDim || op.mipHeight>MaxTextureDim ||
        !stage4SurfaceFormatSupported(op.mipFormat,bpp) || !op.srcIsTileY || !op.dstIsTileY) return false;
    const U32 width=op.mipWidth>1u ? op.mipWidth/2u : 1u, height=op.mipHeight>1u ? op.mipHeight/2u : 1u;
    if (op.rowBytes!=width*bpp || op.rows!=height) return false;
    const U32 maxW=8192u/bpp<2048u ? 8192u/bpp : 2048u;
    if (width>maxW && (op.mipWidth&1u)) return false;
    const U32 fmt=op.mipFormat==GenFmtRGBA32Float ? IGGT_SURF_FMT_RGBA32_FLOAT : op.mipFormat;
    constexpr U32 pos=0x3f800000u, neg=0xbf800000u;
    const U32 quad[32]={neg,neg,0,pos, 0,pos,0,pos, pos,neg,0,pos, pos,pos,0,pos,
                        neg,pos,0,pos, 0,0,0,pos,   pos,pos,0,pos, pos,0,0,pos};
    __builtin_memcpy(arena+IGGT_FULL_DATA_OFFSET,quad,sizeof(quad));
    __builtin_memset(&req,0,__builtin_offsetof(IgGtFullRenderRequest,draws)+sizeof(req.draws[0]));
    __builtin_memset(&req.rt1Format,0,sizeof(req)-__builtin_offsetof(IgGtFullRenderRequest,rt1Format));
    req.drawCount=1u; req.colorFormat=fmt; req.loadAction=IGGT_LOAD_ACTION_CLEAR;
    req.flags=IGGT_FULL_FLAG_GPU_CLEAR|IGGT_FULL_FLAG_READBACK_COLOR|IGGT_FULL_FLAG_FLUSH_TEX;
    req.flushVertBytes=sizeof(quad);
    auto &d=req.draws[0];
    d.vertexCount=4u; d.topology=IGGT_TOPO_TRISTRIP; d.cullMode=IGGT_CULL_NONE;
    d.drawFlags=IGGT_FULL_DRAW_USE_TEX; d.psMode=IGGT_PS_MODE_TEXTURE_2D;
    d.samplerFilter=IGGT_FILTER_LINEAR; d.samplerAddrMode=IGGT_ADDR_CLAMP; d.texFormat=fmt;
    for (U32 i=0;i<16u;i+=5u) d.vsMvpBits[i]=pos;
    for (U32 x=0;x<width;) {
        req.width=width-x<maxW ? width-x : maxW;
        d.texWidth=req.width==width ? op.mipWidth : req.width*2u;
        d.texPitchBytes=(d.texWidth*bpp+63u)&~63u;
        const U32 rtPitch=req.width<=1920u && req.width*bpp<=IGGT_FULL_PITCH_BYTES ? IGGT_FULL_PITCH_BYTES : ((req.width*bpp+127u)&~127u);
        U32 maxH=(IGGT_FULL_DATA_OFFSET-4096u-d.texPitchBytes)/(rtPitch+2u*d.texPitchBytes);
        if (maxH>2048u) maxH=2048u;
        if (!maxH || (height>maxH && (op.mipHeight&1u))) return false;
        for (U32 y=0;y<height;) {
            req.height=height-y<maxH ? height-y : maxH;
            d.texHeight=req.height==height ? op.mipHeight : req.height*2u;
            req.texBaseOffset=(rtPitch*req.height+4095u)&~4095u;
            req.texPoolBytesOverride=IGGT_FULL_DATA_OFFSET-req.texBaseOffset;
            req.flushTexBytes=d.texPitchBytes*d.texHeight;
            if (req.flushTexBytes>req.texPoolBytesOverride ||
                !pool.readTileYRect(op.src.id,op.src.offset,op.srcPitch,op.srcTileX+x*2u*bpp,op.srcTileY+y*2u,
                                    arena+req.texBaseOffset,d.texPitchBytes,d.texWidth*bpp,d.texHeight,scratch,scratchCap) ||
                !render(req) ||
                !pool.writeTileYRect(op.dst.id,op.dst.offset,op.dstPitch,op.dstTileX+x*bpp,op.dstTileY+y,
                                     arena+IGGT_FULL_COLOR_OFFSET,rtPitch,req.width*bpp,req.height,scratch,scratchCap)) return false;
            y+=req.height;
        }
        x+=req.width;
    }
    return true;
}

// Execute any validated 1D or strided 2D transfer/fill in 128 KiB GPU chunks.
// Every output pixel/word is produced on physical Tiger Lake RCS0 silicon.
template<class Submit>
bool executeTransfer(const Transfer &op, const void *source, void *destination,
                     unsigned char *arena, U64 capacity, Submit submit) {
    const U32 rowBytes=op.rowBytes ? op.rowBytes : op.length;
    const U32 rows=op.rows ? op.rows : 1u;
    const U32 srcPitch=op.srcPitch ? op.srcPitch : rowBytes;
    const U32 dstPitch=op.dstPitch ? op.dstPitch : rowBytes;
    if (!arena || capacity!=IGGT_FULL_ARENA_BYTES || !destination || !op.dst.id ||
        !!source!=!!op.src.id || !rowBytes || !rows || (!source && (rowBytes%4)) ||
        dstPitch<rowBytes || (source && srcPitch<rowBytes)) return false;
    const U64 total=U64(rowBytes)*rows;
    if (!total || total>BlitPlan::MaxTransferBytes) return false;
    auto *data=arena+IGGT_FULL_DATA_OFFSET;
    const auto *srcBytes=static_cast<const unsigned char *>(source);
    auto *dstBytes=static_cast<unsigned char *>(destination);
    bool codeUploaded=false;

    auto dispatchChunk=[&](U32 validBytes) -> bool {
        const U32 padded=(validBytes+LaneBytes-1u)&~(LaneBytes-1u);
        if (!padded || padded>BlitPlan::MaxBytes) return false;
        if (source && padded>validBytes) __builtin_memset(data+validBytes,0,padded-validBytes);
        IgGtFullComputeRequest req={};
        req.csCodeOffset=source ? CopyCode : FillCode;
        req.csCodeBytes=source ? sizeof(IntelGtKernels::transfer) : sizeof(IntelGtKernels::paint);
        req.inBufBytes=req.outBufBytes=padded;
        req.outBufOffset=(padded+63u)&~63u;
        req.groupCountX=padded/LaneBytes;
        req.groupCountY=req.threadsPerGroup=1;
        req.paramsBits[0]=op.fill;
        if (!codeUploaded) {
            __builtin_memcpy(arena+IGGT_FULL_CODE_OFFSET+req.csCodeOffset,
                             source ? IntelGtKernels::transfer : IntelGtKernels::paint,req.csCodeBytes);
            req.flags=IGGT_FULL_FLAG_FLUSH_CODE;
            codeUploaded=true;
        }
        IgGtFullComputeResponse response={};
        return submit(req,response) && response.groupsExecuted==req.groupCountX &&
               response.passIndex && response.fenceValue;
    };

    // Contiguous 1D (or tightly-packed 2D) fast path with 128 KiB chunking.
    if (rows==1 || (dstPitch==rowBytes && (!source || srcPitch==rowBytes))) {
        for (U64 off=0;off<total;) {
            const U32 chunk=(total-off>BlitPlan::MaxBytes) ? U32(BlitPlan::MaxBytes) : U32(total-off);
            if (source) __builtin_memcpy(data,srcBytes+off,chunk);
            if (!dispatchChunk(chunk)) return false;
            const U32 padded=(chunk+LaneBytes-1u)&~(LaneBytes-1u);
            __builtin_memcpy(dstBytes+off,data+((padded+63u)&~63u),chunk);
            off+=chunk;
        }
        return true;
    }

    // Strided 2D rectangle path: pack multiple rows into each 128 KiB GPU chunk.
    if (rowBytes>BlitPlan::MaxBytes) return false;
    const U32 rowsPerChunk=BlitPlan::MaxBytes/rowBytes;
    for (U32 y=0;y<rows;) {
        const U32 batchRows=(rows-y>rowsPerChunk) ? rowsPerChunk : (rows-y);
        const U32 batchBytes=batchRows*rowBytes;
        if (source) {
            for (U32 r=0;r<batchRows;++r)
                __builtin_memcpy(data+U64(r)*rowBytes,srcBytes+U64(y+r)*srcPitch,rowBytes);
        }
        if (!dispatchChunk(batchBytes)) return false;
        const U32 padded=(batchBytes+LaneBytes-1u)&~(LaneBytes-1u);
        const unsigned char *out=data+((padded+63u)&~63u);
        for (U32 r=0;r<batchRows;++r)
            __builtin_memcpy(dstBytes+U64(y+r)*dstPitch,out+U64(r)*rowBytes,rowBytes);
        y+=batchRows;
    }
    return true;
}

// Fast unified-memory CPU transfer for in-kernel blits: eliminates 64 sequential
// 128 KiB RCS0 GPU roundtrips on 1080p copies/fills while routing all external
// IOSurface/UserPtr and TileY I/O through Storage<Mapping>'s bounds-checked,
// purged-surface-safe methods (staging in up to 2 MiB IGGT_FULL_DATA_BYTES chunks).
template<class Mapping>
bool executeTransferIOCpu(const Transfer &op, const Storage<Mapping> &pool,
                          unsigned char *arena, U64 capacity,
                          unsigned char *scratch = nullptr, U32 scratchCap = 0u) {
    if (op.mipWidth) return false; // handled by executeMipLevel
    const U32 rowBytes=op.rowBytes ? op.rowBytes : op.length;
    const U32 rows=op.rows ? op.rows : 1u;
    const U32 srcPitch=op.srcPitch ? op.srcPitch : rowBytes;
    const U32 dstPitch=op.dstPitch ? op.dstPitch : rowBytes;
    const bool hasSrc=(op.src.id!=0u);
    const bool anyTileY=(op.srcIsTileY || op.dstIsTileY);
    if (!arena || capacity!=IGGT_FULL_ARENA_BYTES || !op.dst.id || !rowBytes || !rows || (!hasSrc && (rowBytes%4)) ||
        dstPitch<rowBytes || (hasSrc && srcPitch<rowBytes)) return false;
    const U64 total=U64(rowBytes)*rows;
    if (!total || total>BlitPlan::MaxTransferBytes) return false;
    auto *data=arena+IGGT_FULL_DATA_OFFSET;

    const unsigned char *directSrc=nullptr;
    U32 directSrcLen=0u;
    if (hasSrc && !pool.isExternal(op.src.id)) {
        const U32 sz=pool.sizeOf(op.src.id);
        if (sz) { directSrc=pool.bytesOf(op.src.id); directSrcLen=sz; }
        else if (op.srcIsHeapBacking) { directSrc=pool.driverBytesOf(op.src.id,directSrcLen); }
    }
    unsigned char *directDst=nullptr;
    U32 directDstLen=0u;
    if (!pool.isExternal(op.dst.id)) {
        const U32 sz=pool.sizeOf(op.dst.id);
        if (sz) { directDst=pool.bytesOf(op.dst.id); directDstLen=sz; }
    }

    // Contiguous 1D (or tightly-packed 2D) linear path: zero-bounce direct copy/fill
    // when pointers are resident, else 2 MiB chunked streaming through arena DATA.
    if (!anyTileY && (rows==1 || (dstPitch==rowBytes && (!hasSrc || srcPitch==rowBytes)))) {
        if (hasSrc) {
            if (directSrc && op.src.id!=op.dst.id) {
                if (U64(op.src.offset)>directSrcLen || total>directSrcLen-U64(op.src.offset)) return false;
                return pool.writeData(op.dst.id,op.dst.offset,directSrc+op.src.offset,U32(total),op.dstIsHeapBacking);
            }
            for (U64 off=0;off<total;) {
                const U32 chunk=(total-off>IGGT_FULL_DATA_BYTES) ? U32(IGGT_FULL_DATA_BYTES) : U32(total-off);
                if (!pool.readData(op.src.id,U64(op.src.offset)+off,data,chunk,op.srcIsHeapBacking)) return false;
                if (!pool.writeData(op.dst.id,U64(op.dst.offset)+off,data,chunk,op.dstIsHeapBacking)) return false;
                off+=chunk;
            }
            return true;
        }
        if (directDst) {
            if (U64(op.dst.offset)>directDstLen || total>directDstLen-U64(op.dst.offset)) return false;
            fillWords32(directDst+op.dst.offset,U32(total),op.fill);
            return true;
        }
        const U32 firstChunk=(total>IGGT_FULL_DATA_BYTES) ? U32(IGGT_FULL_DATA_BYTES) : U32(total);
        fillWords32(data,firstChunk,op.fill);
        for (U64 off=0;off<total;) {
            const U32 chunk=(total-off>firstChunk) ? firstChunk : U32(total-off);
            if (!pool.writeData(op.dst.id,U64(op.dst.offset)+off,data,chunk,op.dstIsHeapBacking)) return false;
            off+=chunk;
        }
        return true;
    }

    // Strided 2D linear zero-bounce fast paths.
    if (!anyTileY) {
        if (hasSrc && directSrc && op.src.id!=op.dst.id) {
            const U64 srcNeeded=U64(rows-1u)*srcPitch+rowBytes;
            if (U64(op.src.offset)>directSrcLen || srcNeeded>directSrcLen-U64(op.src.offset)) return false;
            return pool.writeRows(op.dst.id,op.dst.offset,dstPitch,
                                  directSrc+op.src.offset,srcPitch,rowBytes,rows,op.dstIsHeapBacking);
        }
        if (!hasSrc && directDst) {
            const U64 dstNeeded=U64(rows-1u)*dstPitch+rowBytes;
            if (U64(op.dst.offset)>directDstLen || dstNeeded>directDstLen-U64(op.dst.offset)) return false;
            for (U32 y=0;y<rows;++y)
                fillWords32(directDst+U64(op.dst.offset)+U64(y)*dstPitch,rowBytes,op.fill);
            return true;
        }
    }

    // TileY / external-source / same-resource 2D path: up to 2 MiB per batch.
    if (rowBytes>IGGT_FULL_DATA_BYTES) return false;
    const U32 rowsPerChunk=IGGT_FULL_DATA_BYTES/rowBytes;
    if (!hasSrc) {
        const U32 fillRows=(rows>rowsPerChunk) ? rowsPerChunk : rows;
        fillWords32(data,fillRows*rowBytes,op.fill);
    }
    for (U32 y=0;y<rows;) {
        const U32 batchRows=(rows-y>rowsPerChunk) ? rowsPerChunk : (rows-y);
        if (hasSrc) {
            const bool rdOk=op.srcIsTileY
                ? pool.readTileYRect(op.src.id,op.src.offset,srcPitch,op.srcTileX,op.srcTileY+y,
                                     data,rowBytes,rowBytes,batchRows,scratch,scratchCap,op.srcIsHeapBacking)
                : pool.readRows(op.src.id,U64(op.src.offset)+U64(y)*srcPitch,srcPitch,
                                data,rowBytes,rowBytes,batchRows,op.srcIsHeapBacking);
            if (!rdOk) return false;
        }
        const bool wrOk=op.dstIsTileY
            ? pool.writeTileYRect(op.dst.id,op.dst.offset,dstPitch,op.dstTileX,op.dstTileY+y,
                                  data,rowBytes,rowBytes,batchRows,scratch,scratchCap,op.dstIsHeapBacking)
            : pool.writeRows(op.dst.id,U64(op.dst.offset)+U64(y)*dstPitch,dstPitch,
                             data,rowBytes,rowBytes,batchRows,op.dstIsHeapBacking);
        if (!wrOk) return false;
        y+=batchRows;
    }
    return true;
}

template<class Mapping, class Submit>
bool executeTransferIO(const Transfer &op, const Storage<Mapping> &pool,
                       unsigned char *arena, U64 capacity, Submit submit,
                       unsigned char *scratch = nullptr, U32 scratchCap = 0u) {
    if (op.mipWidth) return false; // handled by executeMipLevel
#ifdef KERNEL
    (void)submit;
    return executeTransferIOCpu(op,pool,arena,capacity,scratch,scratchCap);
#else
    const U32 rowBytes=op.rowBytes ? op.rowBytes : op.length;
    const U32 rows=op.rows ? op.rows : 1u;
    const U32 srcPitch=op.srcPitch ? op.srcPitch : rowBytes;
    const U32 dstPitch=op.dstPitch ? op.dstPitch : rowBytes;
    const bool hasSrc=(op.src.id!=0u);
    const bool anyTileY=(op.srcIsTileY || op.dstIsTileY);
    if (!arena || capacity!=IGGT_FULL_ARENA_BYTES || !op.dst.id || !rowBytes || !rows || (!hasSrc && (rowBytes%4)) ||
        dstPitch<rowBytes || (hasSrc && srcPitch<rowBytes)) return false;
    const U64 total=U64(rowBytes)*rows;
    if (!total || total>BlitPlan::MaxTransferBytes) return false;
    auto *data=arena+IGGT_FULL_DATA_OFFSET;
    bool codeUploaded=false;

    auto dispatchChunk=[&](U32 validBytes) -> bool {
        const U32 padded=(validBytes+LaneBytes-1u)&~(LaneBytes-1u);
        if (!padded || padded>BlitPlan::MaxBytes) return false;
        if (hasSrc && padded>validBytes) __builtin_memset(data+validBytes,0,padded-validBytes);
        IgGtFullComputeRequest req={};
        req.csCodeOffset=hasSrc ? CopyCode : FillCode;
        req.csCodeBytes=hasSrc ? sizeof(IntelGtKernels::transfer) : sizeof(IntelGtKernels::paint);
        req.inBufBytes=req.outBufBytes=padded;
        req.outBufOffset=(padded+63u)&~63u;
        req.groupCountX=padded/LaneBytes;
        req.groupCountY=req.threadsPerGroup=1;
        req.flags=IGGT_FULL_FLAG_FLUSH_CODE;
        req.paramsBits[0]=op.fill;
        if (!codeUploaded) {
            __builtin_memcpy(arena+IGGT_FULL_CODE_OFFSET+req.csCodeOffset,
                             hasSrc ? IntelGtKernels::transfer : IntelGtKernels::paint,req.csCodeBytes);
            codeUploaded=true;
        }
        IgGtFullComputeResponse response={};
        return submit(req,response) && response.groupsExecuted==req.groupCountX &&
               response.passIndex && response.fenceValue;
    };

    if (!anyTileY && (rows==1 || (dstPitch==rowBytes && (!hasSrc || srcPitch==rowBytes)))) {
        for (U64 off=0;off<total;) {
            const U32 chunk=(total-off>BlitPlan::MaxBytes) ? U32(BlitPlan::MaxBytes) : U32(total-off);
            if (hasSrc && !pool.readData(op.src.id,U64(op.src.offset)+off,data,chunk,op.srcIsHeapBacking)) return false;
            if (!dispatchChunk(chunk)) return false;
            const U32 padded=(chunk+LaneBytes-1u)&~(LaneBytes-1u);
            if (!pool.writeData(op.dst.id,U64(op.dst.offset)+off,data+((padded+63u)&~63u),chunk,op.dstIsHeapBacking)) return false;
            off+=chunk;
        }
        return true;
    }

    if (rowBytes>BlitPlan::MaxBytes) return false;
    const U32 rowsPerChunk=BlitPlan::MaxBytes/rowBytes;
    for (U32 y=0;y<rows;) {
        const U32 batchRows=(rows-y>rowsPerChunk) ? rowsPerChunk : (rows-y);
        const U32 batchBytes=batchRows*rowBytes;
        if (hasSrc) {
            const bool rdOk=op.srcIsTileY
                ? pool.readTileYRect(op.src.id,op.src.offset,srcPitch,op.srcTileX,op.srcTileY+y,
                                     data,rowBytes,rowBytes,batchRows,scratch,scratchCap,op.srcIsHeapBacking)
                : pool.readRows(op.src.id,U64(op.src.offset)+U64(y)*srcPitch,srcPitch,
                                data,rowBytes,rowBytes,batchRows,op.srcIsHeapBacking);
            if (!rdOk) return false;
        }
        if (!dispatchChunk(batchBytes)) return false;
        const U32 padded=(batchBytes+LaneBytes-1u)&~(LaneBytes-1u);
        const unsigned char *out=data+((padded+63u)&~63u);
        const bool wrOk=op.dstIsTileY
            ? pool.writeTileYRect(op.dst.id,op.dst.offset,dstPitch,op.dstTileX,op.dstTileY+y,
                                  out,rowBytes,rowBytes,batchRows,scratch,scratchCap,op.dstIsHeapBacking)
            : pool.writeRows(op.dst.id,U64(op.dst.offset)+U64(y)*dstPitch,dstPitch,
                             out,rowBytes,rowBytes,batchRows,op.dstIsHeapBacking);
        if (!wrOk) return false;
        y+=batchRows;
    }
    return true;
#endif
}
} // namespace IntelGtConnection
