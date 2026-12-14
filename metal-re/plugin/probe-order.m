// SPDX-License-Identifier: MIT
// A compositor may reuse its render target after saving an intermediate
// window. Check both snapshots and a compute dispatch on the same timeline.
#import "IntelGtMetalClear.h"
#include <dlfcn.h>

enum { Width=128, Height=64, Pitch=768, Offset=256, Bytes=Pitch*Height+Offset, N=256 };

static id<MTLDevice> openDevice(const char *image) {
    if (!image) return MTLCreateSystemDefaultDevice();
    void *handle=dlopen(image,RTLD_NOW|RTLD_LOCAL);
    if (!handle) { fprintf(stderr,"%s\n",dlerror()); return nil; }
    id<MTLDevice> (*make)(void)=dlsym(handle,"IGGTCreateOffscreenClearDevice");
    return make ? make() : nil;
}

static BOOL draw(id<MTLCommandBuffer> cmd, id<MTLTexture> target, id<MTLRenderPipelineState> pipeline,
                 unsigned channel) {
    MTLRenderPassDescriptor *desc=[MTLRenderPassDescriptor renderPassDescriptor];
    desc.colorAttachments[0].texture=target;
    desc.colorAttachments[0].loadAction=MTLLoadActionClear;
    desc.colorAttachments[0].storeAction=MTLStoreActionStore;
    id<MTLRenderCommandEncoder> encoder=[cmd renderCommandEncoderWithDescriptor:desc];
    if (!encoder) return NO;
    IGGTRenderVertex3D vertices[4]={};
    for (unsigned i=0;i<4;++i) {
        vertices[i].position[0]=i&1 ? 1 : -1;
        vertices[i].position[1]=i&2 ? 1 : -1;
        vertices[i].position[3]=1;
        vertices[i].attr0[channel]=vertices[i].attr0[3]=1;
    }
    [encoder setRenderPipelineState:pipeline];
    [encoder setVertexBytes:vertices length:sizeof(vertices) atIndex:0];
    [encoder drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4];
    [encoder endEncoding];
    return YES;
}

static void copyPixels(id<MTLBlitCommandEncoder> blit, id<MTLTexture> texture, id<MTLBuffer> buffer) {
    [blit copyFromTexture:texture sourceSlice:0 sourceLevel:0 sourceOrigin:MTLOriginMake(0,0,0)
        sourceSize:MTLSizeMake(Width,Height,1) toBuffer:buffer destinationOffset:Offset
        destinationBytesPerRow:Pitch destinationBytesPerImage:0];
}

static unsigned checkPixels(id<MTLBuffer> buffer, uint32_t expected) {
    unsigned errors=0;
    const uint32_t *p=buffer.contents;
    for (unsigned i=0;i<Bytes/4;++i) {
        BOOL inside=i>=Offset/4 && (i-Offset/4)%(Pitch/4)<Width;
        if (p[i]!=(inside ? expected : 0xa5a5a5a5)) ++errors;
    }
    return errors;
}

static int events(id<MTLCommandQueue> producer, id<MTLRenderPipelineState> pipeline, id<MTLTexture> target) {
    id<MTLDevice> dev=producer.device;
    id<MTLCommandQueue> consumer=[dev newCommandQueue];
    id<MTLSharedEvent> shared=[dev newSharedEvent];
    id<MTLEvent> ready=[dev newEvent];
    id<MTLBuffer> result=[dev newBufferWithLength:Bytes options:MTLResourceStorageModeShared];
    if (!consumer || !shared || !ready || !result || consumer==producer) return 10;
    dispatch_queue_t callbacks=dispatch_queue_create("iggt.probe.events",DISPATCH_QUEUE_SERIAL);
    MTLSharedEventListener *listener=[[MTLSharedEventListener alloc] initWithDispatchQueue:callbacks];
    __block unsigned hits=0;
    __block uint64_t observed=0;
    dispatch_semaphore_t delivered=dispatch_semaphore_create(0);
    [shared notifyListener:listener atValue:7 block:^(id<MTLSharedEvent> e,uint64_t value) {
        if (e.signaledValue>=value) observed=value;
        ++hits;
        dispatch_semaphore_signal(delivered);
    }];
    if (!dispatch_semaphore_wait(delivered,dispatch_time(DISPATCH_TIME_NOW,20*NSEC_PER_MSEC))) {
        fprintf(stderr,"Event listener fired before signal\n"); return 11;
    }
    memset(result.contents,0xa5,Bytes);
    id<MTLCommandBuffer> read=[consumer commandBuffer];
    [read encodeWaitForEvent:ready value:1];
    id<MTLBlitCommandEncoder> copy=[read blitCommandEncoder];
    copyPixels(copy,target,result);
    [copy endEncoding];
    [read encodeSignalEvent:shared value:8];
    if (shared.signaledValue) return 12;
    [read commit];
    [read waitUntilScheduled];
    if ([shared waitUntilSignaledValue:8 timeoutMS:20] || ((uint8_t *)result.contents)[Offset]!=0xa5) return 13;
    id<MTLCommandBuffer> write=[producer commandBuffer];
    if (!draw(write,target,pipeline,1)) return 14;
    [write encodeSignalEvent:ready value:1];
    [write commit];
    if (![shared waitUntilSignaledValue:8 timeoutMS:3000]) return 15;
    [write waitUntilCompleted];
    [read waitUntilCompleted];
    if (write.error || read.error || checkPixels(result,0xff00ff00)) return 16;
    shared.signaledValue=3;
    if (shared.signaledValue!=8) return 17;
    [shared notifyListener:listener atValue:8 block:^(id<MTLSharedEvent> e,uint64_t value) {
        if (value==8 && e.signaledValue>=8) ++hits;
        dispatch_semaphore_signal(delivered);
    }];
    for (unsigned i=0;i<2;++i)
        if (dispatch_semaphore_wait(delivered,dispatch_time(DISPATCH_TIME_NOW,NSEC_PER_SEC))) return 18;
    dispatch_sync(callbacks,^{});
    if (hits!=2 || observed!=7) return 18;
    id<MTLCommandBuffer> signal=[producer commandBuffer];
    [signal encodeSignalEvent:shared value:9];
    [signal commit];
    [signal waitUntilCompleted];
    if (signal.error || shared.signaledValue!=9) return 19;
    id<MTLCommandBuffer> rejected=[producer commandBuffer];
    id<MTLBlitCommandEncoder> active=[rejected blitCommandEncoder];
    [rejected encodeSignalEvent:shared value:10];
    [active endEncoding];
    [rejected commit];
    [rejected waitUntilCompleted];
    if (!rejected.error || shared.signaledValue!=9) return 20;
    puts("Cross-queue event delivered 8192 exact pixels, host wait and both listeners passed");
    return 0;
}

int main(int argc, const char **argv) {
    @autoreleasepool {
        if (argc>2) return 64;
        id<MTLDevice> dev=openDevice(argc==2 ? argv[1] : NULL);
        if (![dev.name containsString:@"IntelGt"]) return 1;
        id<MTLCommandQueue> queue=[dev newCommandQueue];
        NSError *error=nil;
        id<MTLLibrary> lib=[dev newLibraryWithSource:IGGT_METAL_RENDER_3D_SOURCE options:nil error:&error];
        MTLRenderPipelineDescriptor *pd=[MTLRenderPipelineDescriptor new];
        pd.vertexFunction=[lib newFunctionWithName:@"iggt_render3d_vertex_main"];
        pd.fragmentFunction=[lib newFunctionWithName:@"iggt_render3d_color_fragment_main"];
        pd.colorAttachments[0].pixelFormat=MTLPixelFormatBGRA8Unorm;
        id<MTLRenderPipelineState> pipeline=[dev newRenderPipelineStateWithDescriptor:pd error:&error];
        NSString *source=@"#include <metal_stdlib>\nusing namespace metal;\n"
            "kernel void transform(device float *a [[buffer(0)]], device float *b [[buffer(1)]],"
            " uint i [[thread_position_in_grid]]) { b[i]=a[i]*2.0+1.0; }";
        id<MTLLibrary> compute=[dev newLibraryWithSource:source options:nil error:&error];
        id<MTLComputePipelineState> kernel=[dev newComputePipelineStateWithFunction:
            [compute newFunctionWithName:@"transform"] error:&error];
        MTLTextureDescriptor *desc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm
            width:Width height:Height mipmapped:NO];
        desc.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead;
        id<MTLTexture> target=[dev newTextureWithDescriptor:desc];
        id<MTLTexture> intermediate=[dev newTextureWithDescriptor:desc];
        id<MTLBuffer> first=[dev newBufferWithLength:Bytes options:MTLResourceStorageModeShared];
        id<MTLBuffer> second=[dev newBufferWithLength:Bytes options:MTLResourceStorageModeShared];
        id<MTLBuffer> input=[dev newBufferWithLength:N*4 options:MTLResourceStorageModeShared];
        id<MTLBuffer> output=[dev newBufferWithLength:N*4 options:MTLResourceStorageModeShared];
        id<MTLBuffer> saved=[dev newBufferWithLength:N*4 options:MTLResourceStorageModeShared];
        if (!queue || !pipeline || !kernel || !target || !intermediate || !first || !second || !input || !output || !saved) {
            fprintf(stderr,"Setup failed %s\n",error.localizedDescription.UTF8String ?: "resource"); return 2;
        }
        memset(first.contents,0xa5,Bytes);
        memset(second.contents,0xa5,Bytes);
        for (unsigned i=0;i<N;++i) ((float *)input.contents)[i]=i;
        id<MTLCommandBuffer> cmd=[queue commandBuffer];
        if (!draw(cmd,target,pipeline,0)) return 3;
        id<MTLBlitCommandEncoder> blit=[cmd blitCommandEncoder];
        [blit copyFromTexture:target sourceSlice:0 sourceLevel:0 sourceOrigin:MTLOriginMake(0,0,0)
            sourceSize:MTLSizeMake(Width,Height,1) toTexture:intermediate destinationSlice:0
            destinationLevel:0 destinationOrigin:MTLOriginMake(0,0,0)];
        [blit endEncoding];
        id<MTLComputeCommandEncoder> ce=[cmd computeCommandEncoder];
        [ce setComputePipelineState:kernel];
        [ce setBuffer:input offset:0 atIndex:0];
        [ce setBuffer:output offset:0 atIndex:1];
        [ce dispatchThreads:MTLSizeMake(N,1,1) threadsPerThreadgroup:MTLSizeMake(8,1,1)];
        [ce endEncoding];
        if (!draw(cmd,target,pipeline,2)) return 4;
        blit=[cmd blitCommandEncoder];
        [blit copyFromBuffer:output sourceOffset:0 toBuffer:saved destinationOffset:0 size:N*4];
        [blit fillBuffer:output range:NSMakeRange(0,N*4) value:0];
        copyPixels(blit,intermediate,first);
        copyPixels(blit,target,second);
        [blit endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.status!=MTLCommandBufferStatusCompleted || cmd.error) {
            fprintf(stderr,"Mixed command failed %s\n",cmd.error.localizedDescription.UTF8String ?: "status"); return 5;
        }
        unsigned red=checkPixels(first,0xffff0000),blue=checkPixels(second,0xff0000ff),bad=0;
        for (unsigned i=0;i<N;++i) if (((float *)saved.contents)[i]!=2*i+1 || ((float *)output.contents)[i]!=0) ++bad;
        printf("Ordered render/blit/compute/render/blit errors red=%u blue=%u compute=%u\n",red,blue,bad);
        if (red || blue || bad) return 6;
        // Check the precise last row with a nonzero offset and padded stride.
        for (unsigned shortBy=0;shortBy<=1;++shortBy) {
            NSUInteger length=Offset+(Height-1)*Pitch+Width*4-shortBy;
            id<MTLBuffer> buffer=[dev newBufferWithLength:length options:MTLResourceStorageModeShared];
            if (!buffer) return 7;
            cmd=[queue commandBuffer];
            blit=[cmd blitCommandEncoder];
            [blit fillBuffer:buffer range:NSMakeRange(0,length) value:0x51];
            copyPixels(blit,target,buffer);
            [blit endEncoding];
            [cmd commit];
            [cmd waitUntilCompleted];
            if (shortBy) {
                if (cmd.status!=MTLCommandBufferStatusError || !cmd.error || ((uint8_t *)buffer.contents)[0]==0x51) return 8;
            } else if (cmd.status!=MTLCommandBufferStatusCompleted || cmd.error ||
                       ((uint32_t *)buffer.contents)[length/4-1]!=0xff0000ff) return 9;
        }
        puts("Padded readback exact last row and short buffer rejection passed");
        return events(queue,pipeline,target);
    }
}
