// SPDX-License-Identifier: MIT
// Translate a validated Intel blit or clear into the existing Tiger Lake GPU ABI.
// This code runs in the standalone test. The only shaders it supplies to
// the Stage 4 driver are the two fixed uint kernels below.
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <dlfcn.h>
#include "IntelGtComputePlan.hpp"
#include "IntelGtRenderPlan.hpp"
#include "IntelGtKernels.h"

using namespace IntelGtConnection;

bool executeCompute(const ComputePlan &, unsigned char *const *) { return false; }
bool executeRender(const RenderPlan &, unsigned char *, const unsigned char *const *, const unsigned char *const *) { return false; }

bool transfer(const Transfer &op, const void *src, void *dst) {
    @autoreleasepool {
        static id<MTLDevice> device;
        static id<MTLCommandQueue> queue;
        static id<MTLComputePipelineState> paint,copy;
        static dispatch_once_t once;
        dispatch_once(&once,^{
            void *bundle=dlopen("/Library/GPUBundles/IntelGtMetalDevice.bundle/Contents/MacOS/IntelGtMetalDevice",
                                RTLD_NOW|RTLD_LOCAL);
            if (!bundle) return;
            auto make=reinterpret_cast<id<MTLDevice>(*)(void)>(dlsym(bundle,"IGGTCreateOffscreenClearDevice"));
            if (!make || !(device=make())) return;
            NSString *source=@IGGT_TRANSFER_SOURCE;
            NSError *err=nil;
            id<MTLLibrary> lib=[device newLibraryWithSource:source options:nil error:&err];
            if (!lib) return;
            copy=[device newComputePipelineStateWithFunction:[lib newFunctionWithName:@"transfer"] error:&err];
            paint=[device newComputePipelineStateWithFunction:[lib newFunctionWithName:@"paint"] error:&err];
            queue=[device newCommandQueue];
        });
        const U32 rowBytes=op.rowBytes ? op.rowBytes : op.length;
        const U32 rows=op.rows ? op.rows : 1u;
        const U32 srcPitch=op.srcPitch ? op.srcPitch : rowBytes;
        const U32 dstPitch=op.dstPitch ? op.dstPitch : rowBytes;
        if (!queue || !paint || !copy || !dst || !!src!=!!op.src.id || !rowBytes || !rows || (rowBytes%4))
            return false;
        const auto *srcBytes=static_cast<const unsigned char *>(src);
        auto *dstBytes=static_cast<unsigned char *>(dst);
        auto runChunk=[&](const void *inPtr, void *outPtr, U32 validBytes) -> bool {
            const U32 padded=(validBytes+31u)&~31u;
            id<MTLBuffer> a=[device newBufferWithLength:padded options:MTLResourceStorageModeShared];
            id<MTLBuffer> b=[device newBufferWithLength:padded options:MTLResourceStorageModeShared];
            if (!a.contents || !b.contents) return false;
            if (inPtr) {
                memcpy(a.contents,inPtr,validBytes);
                if (padded>validBytes) memset(static_cast<unsigned char *>(a.contents)+validBytes,0,padded-validBytes);
            }
            id<MTLCommandBuffer> cmd=[queue commandBuffer];
            id<MTLComputeCommandEncoder> enc=[cmd computeCommandEncoder];
            if (!enc) return false;
            [enc setComputePipelineState:inPtr ? copy : paint];
            [enc setBuffer:a offset:0 atIndex:0];
            [enc setBuffer:b offset:0 atIndex:1];
            if (!inPtr) {
                U32 params[]={op.fill,0,0,0};
                [enc setBytes:params length:sizeof(params) atIndex:2];
            }
            [enc dispatchThreads:MTLSizeMake(padded/4,1,1) threadsPerThreadgroup:MTLSizeMake(8,1,1)];
            [enc endEncoding];
            [cmd commit];
            [cmd waitUntilCompleted];
            if (cmd.error || cmd.status!=MTLCommandBufferStatusCompleted) return false;
            memcpy(outPtr,b.contents,validBytes);
            return true;
        };
        const U64 total=U64(rowBytes)*rows;
        if (rows==1 || (dstPitch==rowBytes && (!src || srcPitch==rowBytes))) {
            for (U64 off=0;off<total;) {
                const U32 chunk=(total-off>BlitPlan::MaxBytes) ? U32(BlitPlan::MaxBytes) : U32(total-off);
                if (!runChunk(src ? srcBytes+off : nullptr,dstBytes+off,chunk)) return false;
                off+=chunk;
            }
        } else {
            const U32 rowsPerChunk=BlitPlan::MaxBytes/rowBytes;
            if (!rowsPerChunk) return false;
            unsigned char *tmpIn=src ? static_cast<unsigned char *>(malloc(BlitPlan::MaxBytes)) : nullptr;
            unsigned char *tmpOut=static_cast<unsigned char *>(malloc(BlitPlan::MaxBytes));
            bool ok=(!src || tmpIn) && tmpOut;
            for (U32 y=0;ok && y<rows;) {
                const U32 batchRows=(rows-y>rowsPerChunk) ? rowsPerChunk : (rows-y);
                const U32 batchBytes=batchRows*rowBytes;
                if (src) for (U32 r=0;r<batchRows;++r) memcpy(tmpIn+U64(r)*rowBytes,srcBytes+U64(y+r)*srcPitch,rowBytes);
                ok=runChunk(src ? tmpIn : nullptr,tmpOut,batchBytes);
                if (ok) for (U32 r=0;r<batchRows;++r) memcpy(dstBytes+U64(y+r)*dstPitch,tmpOut+U64(r)*rowBytes,rowBytes);
                y+=batchRows;
            }
            free(tmpIn); free(tmpOut);
            if (!ok) return false;
        }
        printf("IntelGt GPU %s %llu bytes (%ux%u) on %#llx\n",src ? "copy" : "fill",total,rowBytes,rows,device.registryID);
        return true;
    }
}
