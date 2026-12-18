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

    auto dispatchChunk=[&](U32 validBytes) -> bool {
        const U32 padded=(validBytes+LaneBytes-1u)&~(LaneBytes-1u);
        if (!padded || padded>BlitPlan::MaxBytes) return false;
        if (source && padded>validBytes) __builtin_memset(data+validBytes,0,padded-validBytes);
        else if (!source) __builtin_memset(data,0,padded);
        IgGtFullComputeRequest req={};
        req.csCodeOffset=source ? CopyCode : FillCode;
        req.csCodeBytes=source ? sizeof(IntelGtKernels::transfer) : sizeof(IntelGtKernels::paint);
        req.inBufBytes=req.outBufBytes=padded;
        req.outBufOffset=(padded+63u)&~63u;
        req.groupCountX=padded/LaneBytes;
        req.groupCountY=req.threadsPerGroup=1;
        req.flags=IGGT_FULL_FLAG_FLUSH_CODE;
        req.paramsBits[0]=op.fill;
        __builtin_memset(data+req.outBufOffset,0,padded);
        __builtin_memcpy(arena+IGGT_FULL_CODE_OFFSET+req.csCodeOffset,
                         source ? IntelGtKernels::transfer : IntelGtKernels::paint,req.csCodeBytes);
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

template<class Mapping, class Submit>
bool executeTransferIO(const Transfer &op, const Storage<Mapping> &pool,
                       unsigned char *arena, U64 capacity, Submit submit,
                       unsigned char *scratch = nullptr, U32 scratchCap = 0u) {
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

    auto dispatchChunk=[&](U32 validBytes) -> bool {
        const U32 padded=(validBytes+LaneBytes-1u)&~(LaneBytes-1u);
        if (!padded || padded>BlitPlan::MaxBytes) return false;
        if (hasSrc && padded>validBytes) __builtin_memset(data+validBytes,0,padded-validBytes);
        else if (!hasSrc) __builtin_memset(data,0,padded);
        IgGtFullComputeRequest req={};
        req.csCodeOffset=hasSrc ? CopyCode : FillCode;
        req.csCodeBytes=hasSrc ? sizeof(IntelGtKernels::transfer) : sizeof(IntelGtKernels::paint);
        req.inBufBytes=req.outBufBytes=padded;
        req.outBufOffset=(padded+63u)&~63u;
        req.groupCountX=padded/LaneBytes;
        req.groupCountY=req.threadsPerGroup=1;
        req.flags=IGGT_FULL_FLAG_FLUSH_CODE;
        req.paramsBits[0]=op.fill;
        __builtin_memset(data+req.outBufOffset,0,padded);
        __builtin_memcpy(arena+IGGT_FULL_CODE_OFFSET+req.csCodeOffset,
                         hasSrc ? IntelGtKernels::transfer : IntelGtKernels::paint,req.csCodeBytes);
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
}
} // namespace IntelGtConnection
