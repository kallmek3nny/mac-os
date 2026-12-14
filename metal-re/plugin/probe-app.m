// SPDX-License-Identifier: MIT
// Run the same application with the candidate and the system default plugin.
#import <Foundation/Foundation.h>
#import "probe-device.h"
#import <objc/runtime.h>
#include <dlfcn.h>
#include <math.h>
#include <unistd.h>

static BOOL completed(id<MTLCommandBuffer> command) {
    [command waitUntilCompleted];
    if (command.status==MTLCommandBufferStatusCompleted && !command.error) return YES;
    fprintf(stderr,"Command failed %s\n",command.error.localizedDescription.UTF8String ?: "status");
    return NO;
}

static BOOL waitFor(dispatch_semaphore_t event, int milliseconds) {
    return !dispatch_semaphore_wait(event,dispatch_time(DISPATCH_TIME_NOW,milliseconds*NSEC_PER_MSEC));
}

static int testCapacity(id<MTLDevice> device) {
    id<MTLCommandQueue> q=[device newCommandQueueWithMaxCommandBufferCount:1];
    if (!q || [device newCommandQueueWithMaxCommandBufferCount:0]) return 10;
    dispatch_semaphore_t entered=dispatch_semaphore_create(0), done=dispatch_semaphore_create(0);
    __block id<MTLCommandBuffer> next=nil;
    @autoreleasepool {
        id<MTLCommandBuffer> first=[q commandBuffer];
        [first enqueue];
        if (first.status!=MTLCommandBufferStatusEnqueued) return 11;
        dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED,0),^{
            dispatch_semaphore_signal(entered);
            next=[q commandBuffer];
            dispatch_semaphore_signal(done);
        });
        if (!waitFor(entered,3000) || waitFor(done,100)) return 12;
        [first commit];
        if (!completed(first) || !waitFor(done,3000) || !next) return 13;
    }
    [next commit];
    if (!completed(next)) return 14;
    @autoreleasepool {
        id<MTLCommandBuffer> abandoned=[q commandBuffer];
        [abandoned enqueue];
    }
    id<MTLCommandBuffer> last=[q commandBuffer];
    [last commit];
    if (!completed(last)) return 15;
    puts("Depth-one queue applied backpressure and released completed and abandoned slots");
    return 0;
}

static int testPipeline(id<MTLDevice> device, id<MTLFunction> fn, id<MTLComputePipelineState> *out) {
    MTLComputePipelineDescriptor *desc=[MTLComputePipelineDescriptor new];
    desc.computeFunction=fn;
    dispatch_semaphore_t a=dispatch_semaphore_create(0), b=dispatch_semaphore_create(0);
    __block id<MTLComputePipelineState> fromDescriptor=nil,fromFunction=nil;
    [device newComputePipelineStateWithDescriptor:desc options:0 completionHandler:
        ^(id<MTLComputePipelineState> p, MTLComputePipelineReflection *r, NSError *e) {
            if (!e && !r) fromDescriptor=p;
            dispatch_semaphore_signal(a);
        }];
    desc.supportIndirectCommandBuffers=YES;
    [device newComputePipelineStateWithFunction:fn options:0 completionHandler:
        ^(id<MTLComputePipelineState> p, MTLComputePipelineReflection *r, NSError *e) {
            if (!e && !r) fromFunction=p;
            dispatch_semaphore_signal(b);
        }];
    if (!waitFor(a,5000) || !waitFor(b,5000) || fromDescriptor.device!=device || fromFunction.device!=device) return 20;
    NSError *error=nil;
    if ([device newComputePipelineStateWithFunction:fn options:MTLPipelineOptionFailOnBinaryArchiveMiss
        reflection:NULL error:&error] || !error) return 21;
    *out=fromDescriptor;
    puts("Bundled AIR library, async pipelines and unsupported archive request passed");
    return 0;
}

static int testDispatches(id<MTLDevice> device, id<MTLComputePipelineState> pipeline) {
    enum { N=1024, Padding=16, Stride=N+Padding, Bytes=2*Stride*sizeof(float) };
    MTLCommandQueueDescriptor *descriptor=[MTLCommandQueueDescriptor new];
    descriptor.maxCommandBufferCount=2;
    id<MTLCommandQueue> q=[device newCommandQueueWithDescriptor:descriptor];
    descriptor.maxCommandBufferCount=1;
    id<MTLBuffer> input=[device newBufferWithLength:Bytes options:MTLResourceStorageModeShared];
    id<MTLBuffer> scratch=[device newBufferWithLength:Bytes options:MTLResourceStorageModeShared];
    id<MTLBuffer> result=[device newBufferWithLength:Bytes options:MTLResourceStorageModeShared];
    id<MTLBuffer> uniforms=[device newBufferWithLength:80 options:MTLResourceStorageModeShared];
    const float finalParams[]={0.5f,-4.f,0,0};
    id<MTLBuffer> source=[device newBufferWithBytes:finalParams length:sizeof(finalParams) options:MTLResourceStorageModeShared];
    if (!q || !input || !scratch || !result || !uniforms || !source) return 30;
    float *x=input.contents, *y=scratch.contents, *z=result.contents;
    for (int i=0;i<2*Stride;++i) { x[i]=(i-N)*0.25f; y[i]=z[i]=-12345; }
    memset(uniforms.contents,0,uniforms.length);
    id<MTLCommandBuffer> producer=[q commandBuffer], consumer=[q commandBuffer];
    [producer enqueue];
    [consumer enqueue];
    id<MTLComputeCommandEncoder> enc=[consumer computeCommandEncoder];
    [enc setComputePipelineState:pipeline];
    [enc setBuffer:scratch offset:0 atIndex:0];
    [enc setBuffer:result offset:0 atIndex:1];
    [enc setBuffer:uniforms offset:64 atIndex:2];
    [enc dispatchThreadgroups:MTLSizeMake(N/8,1,1) threadsPerThreadgroup:MTLSizeMake(8,1,1)];
    [enc endEncoding];
    enc=[consumer computeCommandEncoder];
    [enc setComputePipelineState:pipeline];
    [enc setBuffer:scratch offset:Stride*4 atIndex:0];
    [enc setBuffer:result offset:Stride*4 atIndex:1];
    [enc setBytes:finalParams length:sizeof(finalParams) atIndex:2];
    [enc dispatchThreads:MTLSizeMake(N,1,1) threadsPerThreadgroup:MTLSizeMake(8,1,1)];
    [enc endEncoding];
    [consumer commit];
    id<MTLBlitCommandEncoder> blit=[producer blitCommandEncoder];
    [blit copyFromBuffer:source sourceOffset:0 toBuffer:uniforms destinationOffset:64 size:sizeof(finalParams)];
    [blit endEncoding];
    enc=[producer computeCommandEncoder];
    [enc setComputePipelineState:pipeline];
    [enc setBuffer:input offset:0 atIndex:0];
    [enc setBuffer:scratch offset:0 atIndex:1];
    for (int part=0;part<2;++part) {
        if (part) {
            [enc setBufferOffset:Stride*4 atIndex:0];
            [enc setBufferOffset:Stride*4 atIndex:1];
        }
        float params[]={part ? 3.f : 2.f,part ? 1.f : -3.f,0,0};
        [enc setBytes:params length:sizeof(params) atIndex:2];
        [enc dispatchThreads:MTLSizeMake(N,1,1) threadsPerThreadgroup:MTLSizeMake(8,1,1)];
    }
    [enc endEncoding];
    [producer commit];
    if (!completed(producer) || !completed(consumer)) return 31;
    for (int i=0;i<2*Stride;++i) {
        BOOL pad=i%Stride>=N;
        float first=pad ? -12345 : fabsf(x[i])*(i>=Stride ? 3.f : 2.f)+(i>=Stride ? 1.f : -3.f);
        float second=pad ? -12345 : fabsf(first)*0.5f-4.f;
        if (first!=y[i] || second!=z[i]) {
            fprintf(stderr,"Lane %d expected %g/%g got %g/%g\n",i,first,second,y[i],z[i]);
            return 32;
        }
    }
    puts("Four dispatches in reverse-committed buffers produced 4096 exact results with 64 untouched guards");
    // A late encoding error must prevent the earlier operations from publishing.
    id<MTLCommandBuffer> invalid=[q commandBuffer];
    enc=[invalid computeCommandEncoder];
    [enc setComputePipelineState:pipeline];
    [enc setBuffer:input offset:0 atIndex:0];
    [enc setBuffer:result offset:0 atIndex:1];
    [enc setBytes:finalParams length:sizeof(finalParams) atIndex:2];
    [enc dispatchThreads:MTLSizeMake(N,1,1) threadsPerThreadgroup:MTLSizeMake(8,1,1)];
    [enc endEncoding];
    enc=[invalid computeCommandEncoder];
    [enc setComputePipelineState:pipeline];
    [enc dispatchThreads:MTLSizeMake(N,1,1) threadsPerThreadgroup:MTLSizeMake(8,1,1)];
    [enc endEncoding];
    z[0]=1234;
    [invalid commit];
    [invalid waitUntilCompleted];
    if (invalid.status!=MTLCommandBufferStatusError || !invalid.error || z[0]!=1234) return 33;
    puts("Fresh encoder rejected missing bindings without publishing earlier writes");
    return 0;
}

int main(int argc, const char *argv[]) {
    @autoreleasepool {
        alarm(30);
        if (argc>2) return 64;
        const char *path=argc==2 ? argv[1] : "/Library/GPUBundles/IntelGtMetalDevice.bundle/Contents/MacOS/IntelGtMetalDevice";
        id<MTLDevice> d=nil;
        if (argc==2) {
            void *handle=dlopen(path,RTLD_NOW|RTLD_LOCAL);
            if (!handle) { fprintf(stderr,"%s\n",dlerror()); return 1; }
            id<MTLDevice> (*make)(void)=dlsym(handle,"IGGTCreateOffscreenClearDevice");
            if (make) d=make();
        } else d=MTLCreateSystemDefaultDevice();
        const char *image=d ? class_getImageName(d.class) : NULL;
        if (!image || strcmp(image,path) || !d.registryID || (argc==1 && d.registryID!=IGGTBridgeRegistryID())) return 2;
        printf("%s GPU %#llx\n",image,d.registryID);
        id<MTLLibrary> lib=[d newDefaultLibrary];
        id<MTLFunction> fn=[lib newFunctionWithName:@"air_scale_add"];
        if (!fn || fn.functionType!=MTLFunctionTypeKernel) return 3;
        id<MTLComputePipelineState> pipeline=nil;
        int rc=testPipeline(d,fn,&pipeline);
        if (!rc) rc=testCapacity(d);
        if (!rc) rc=testDispatches(d,pipeline);
        return rc;
    }
}
