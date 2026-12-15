// SPDX-License-Identifier: MIT
// Translate a validated Intel blit into the existing Tiger Lake GPU ABI.
// This code runs in the standalone test. The only shaders it supplies to
// the Stage 4 driver are the two fixed uint kernels below.
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <dlfcn.h>
#include "IntelGtBlitPlan.hpp"

using namespace IntelGtConnection;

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
            NSString *source=@"#include <metal_stdlib>\nusing namespace metal;\n"
                "kernel void transfer(device const uint *a [[buffer(0)]], device uint *b [[buffer(1)]],"
                " uint i [[thread_position_in_grid]]) { b[i]=a[i]; }\n"
                "kernel void paint(device const uint *a [[buffer(0)]], device uint *b [[buffer(1)]],"
                " constant uint4 *p [[buffer(2)]], uint i [[thread_position_in_grid]]) { b[i]=p[0].x; }";
            NSError *err=nil;
            id<MTLLibrary> lib=[device newLibraryWithSource:source options:nil error:&err];
            if (!lib) return;
            copy=[device newComputePipelineStateWithFunction:[lib newFunctionWithName:@"transfer"] error:&err];
            paint=[device newComputePipelineStateWithFunction:[lib newFunctionWithName:@"paint"] error:&err];
            queue=[device newCommandQueue];
        });
        if (!queue || !paint || !copy || !dst || !!src!=!!op.src.id) return false;
        id<MTLBuffer> a=[device newBufferWithLength:op.length options:MTLResourceStorageModeShared];
        id<MTLBuffer> b=[device newBufferWithLength:op.length options:MTLResourceStorageModeShared];
        if (!a.contents || !b.contents) return false;
        if (src) memcpy(a.contents,src,op.length);
        id<MTLCommandBuffer> cmd=[queue commandBuffer];
        id<MTLComputeCommandEncoder> enc=[cmd computeCommandEncoder];
        if (!enc) return false;
        [enc setComputePipelineState:src ? copy : paint];
        [enc setBuffer:a offset:0 atIndex:0];
        [enc setBuffer:b offset:0 atIndex:1];
        if (!src) {
            U32 params[]={op.fill,0,0,0};
            [enc setBytes:params length:sizeof(params) atIndex:2];
        }
        [enc dispatchThreads:MTLSizeMake(op.length/4,1,1) threadsPerThreadgroup:MTLSizeMake(8,1,1)];
        [enc endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.error || cmd.status!=MTLCommandBufferStatusCompleted) return false;
        memcpy(dst,b.contents,op.length);
        printf("IntelGt GPU %s %u bytes on %#llx\n",src ? "copy" : "fill",op.length,device.registryID);
        return true;
    }
}
