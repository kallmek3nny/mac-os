#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <objc/runtime.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#import "IntelGtMetalCompute.h"

static BOOL enableBufferFixture(id object, SEL selector) {
    (void)object;
    (void)selector;
    return YES;
}

int main(int argc, char **argv) {
    if (argc!=2) return 64;
    @autoreleasepool {
        (void)unsetenv("IGGT_EXPERIMENTAL_METAL");
        NSBundle *bundle=[NSBundle bundleWithPath:[NSString stringWithUTF8String:argv[1]]];
        Class deviceClass=bundle.principalClass;
        if (!deviceClass) return 1;
        id<MTLDevice> device=[deviceClass new];
        if (device.location!=MTLDeviceLocationBuiltIn || device.locationNumber!=0 || !device.isHeadless)
            return 2;
        struct IgGtComputeSquareRequest request={0};
        request.inputs[0][0]=-123;
        if ([device newBufferWithBytes:&request length:sizeof(request) options:MTLResourceStorageModeShared])
            return 3;

        // Exercise resource creation without a client, an active window or GPU submission.
        SEL selector=sel_registerName("computeAvailable");
        Method method=class_getInstanceMethod(deviceClass,selector);
        Class fixture=objc_allocateClassPair(deviceClass,"IntelGtBufferFixture",0);
        if (!method || !fixture ||
            !class_addMethod(fixture,selector,(IMP)enableBufferFixture,method_getTypeEncoding(method)))
            return 4;
        objc_registerClassPair(fixture);
        id<MTLDevice> enabled=[fixture new];
        id<MTLBuffer> copy=[enabled newBufferWithBytes:&request length:sizeof(request) options:MTLResourceStorageModeShared];
        if (copy.length!=sizeof(request) || copy.device!=enabled ||
            memcmp(copy.contents,&request,sizeof(request))!=0) return 5;
        request.inputs[0][0]=42;
        if (((const struct IgGtComputeSquareRequest *)copy.contents)->inputs[0][0]!=-123) return 6;
        if ([enabled newBufferWithBytes:&request length:0 options:MTLResourceStorageModeShared] ||
            [enabled newBufferWithBytes:&request length:sizeof(request)+1 options:MTLResourceStorageModeShared] ||
            [enabled newBufferWithBytes:&request length:sizeof(request) options:MTLResourceStorageModePrivate])
            return 7;
        int value=71;
        id<MTLBuffer> small=[enabled newBufferWithBytes:&value length:sizeof(value) options:MTLResourceStorageModeShared];
        if (small.length!=sizeof(value) || *(const int *)small.contents!=71) return 8;
        NSError *error=nil;
        if ([enabled newRenderPipelineStateWithDescriptor:[MTLRenderPipelineDescriptor new] error:&error] || !error)
            return 9;
        error=nil;
        id<MTLLibrary> library=[enabled newLibraryWithSource:IGGT_METAL_SQUARE_SOURCE options:nil error:&error];
        MTLComputePipelineDescriptor *descriptor=[MTLComputePipelineDescriptor new];
        descriptor.computeFunction=[library newFunctionWithName:@"iggt_square"];
        descriptor.maxTotalThreadsPerThreadgroup=IGGT_METAL_THREADGROUP_WIDTH;
        if (![enabled newComputePipelineStateWithDescriptor:descriptor options:0 reflection:NULL error:&error]) {
            fprintf(stderr,"Compute descriptor failed: %s\n",error.localizedDescription.UTF8String ?: "unknown error");
            return 10;
        }
        descriptor.supportIndirectCommandBuffers=YES;
        if ([enabled newComputePipelineStateWithDescriptor:descriptor options:0 reflection:NULL error:&error] || !error)
            return 11;
        puts("PASS: device metadata, copied buffers, compute descriptors, and unsupported render error");
    }
    return 0;
}
