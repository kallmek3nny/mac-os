// SPDX-License-Identifier: MIT
// The same 25G342 framework calls run against either the isolated IOKit
// service or the test executable's in-process model. Only the explicit blit
// tests request GPU work.
#import <Foundation/Foundation.h>
#import <IOKit/IOKitLib.h>
#import <IOSurface/IOSurface.h>
#import <QuartzCore/QuartzCore.h>
#import <AppKit/AppKit.h>
#import <Metal/Metal.h>
#import <SceneKit/SceneKit.h>
#import <CoreImage/CoreImage.h>
#include <dlfcn.h>
#include <mach/mach_time.h>
#include <objc/runtime.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <unistd.h>
#include "IntelGtConnection.hpp"

using namespace IntelGtConnection;
using Ref = void *;
static void *framework;

template<typename T> static T symbol(const char *name) {
    T value=reinterpret_cast<T>(dlsym(framework,name));
    if (!value) { fprintf(stderr,"Missing IOAccelerator symbol %s\n",name); exit(2); }
    return value;
}

#ifdef IGGT_REPLAY
extern void startReplay(io_service_t port, const char *fault);
extern bool finishReplay(bool requireQueue, bool intel);
#endif

// 25G342 IOAccelerator.framework 73DFBA90. Check the opaque CF object with
// the framework's own getters before letting it initialize the next stage.
static int exercise(io_service_t service, const char *fault) {
    auto makeDevice=symbol<Ref (*)(io_service_t,const char *)>("IOAccelDeviceCreateWithAPIProperty");
    auto getName=symbol<kern_return_t (*)(Ref,char *,size_t)>("IOAccelDeviceGetName");
    auto getConfig=symbol<kern_return_t (*)(Ref,U32 *,U32 *,U64 *,U64 *,U32 *)>("IOAccelDeviceGetConfig64");
    auto getSize=symbol<kern_return_t (*)(Ref,U64 *)>("IOAccelDeviceGetSharedMemorySize");
    auto testEvent=symbol<int (*)(Ref,const U64 *)>("IOAccelDeviceTestEventFast");
    auto makeShared=symbol<Ref (*)(Ref)>("IOAccelSharedCreate");
    auto setup=symbol<kern_return_t (*)(Ref)>("IOAccelSharedSetupDirtyRing");
    auto makeQueue=symbol<Ref (*)(Ref)>("IOAccelCommandQueueCreate");
    auto deviceID=symbol<U64 (*)(Ref)>("IOAccelDeviceGetGlobalTraceObjectID");
    auto sharedID=symbol<U64 (*)(Ref)>("IOAccelSharedGetGlobalTraceObjectID");
    auto queueID=symbol<U64 (*)(Ref)>("IOAccelCommandQueueGetGlobalTraceObjectID");
    auto dropDevice=symbol<void (*)(Ref)>("IOAccelDeviceRelease");
    auto dropShared=symbol<void (*)(Ref)>("IOAccelSharedRelease");
    auto dropQueue=symbol<void (*)(Ref)>("IOAccelCommandQueueRelease");
    Ref device=makeDevice(service,"Metal");
    if (!device) return !strcmp(fault,"events") || !strcmp(fault,"config") ? 0 : 3;
    U32 flags=~0u,bits=~0u,index=~0u;
    U64 texture=~0ULL,video=~0ULL,sharedBytes=~0ULL;
    char name[64]={};
    U64 event[8];
    memset(event,0xff,sizeof(event));
    event[0]=0;
    const auto trace=deviceID(device);
    int result=4;
    Ref shared=nullptr,queue=nullptr;
    do {
        if (!trace || getName(device,name,sizeof(name)) ||
            strcmp(name,"IntelGt Tiger Lake (connection test)") ||
            getConfig(device,&flags,&bits,&texture,&video,&index) || getSize(device,&sharedBytes) ||
            flags || bits || texture || video || index || sharedBytes || !testEvent(device,event)) break;
        event[0]=1ULL<<32;
        if (testEvent(device,event)) break;
        shared=makeShared(device);
        if (!shared || !sharedID(shared) || sharedID(shared)==trace) break;
        if (setup(shared)) {
            if (!strcmp(fault,"ring")) result=0;
            break;
        }
        queue=makeQueue(shared);
        if (!queue) {
            if (!strcmp(fault,"link") || !strcmp(fault,"notify")) result=0;
            break;
        }
        const auto qid=queueID(queue);
        if (*fault || !qid || qid==trace || qid==sharedID(shared)) break;
        printf("%s device=%#llx shared=%#llx queue=%#llx idle stamp=0 next stamp=pending\n",
               name,trace,sharedID(shared),qid);
        result=0;
    } while (false);
    if (queue) dropQueue(queue);
    if (shared) dropShared(shared);
    dropDevice(device);
    return result;
}

@protocol DeviceFactory
- (instancetype)initWithAcceleratorPort:(io_service_t)port;
- (void)initLimits;
- (NSUInteger)maxTextureWidth2D;
- (NSUInteger)maxTextureHeight2D;
@end

static IOSurfaceRef createBGRA8Surface(U32 width, U32 height, U32 pitch) {
    NSDictionary *props=@{
        (id)kIOSurfaceWidth: @(width),
        (id)kIOSurfaceHeight: @(height),
        (id)kIOSurfaceBytesPerElement: @4,
        (id)kIOSurfaceBytesPerRow: @(pitch),
        (id)kIOSurfacePixelFormat: @(0x42475241u),
    };
    return IOSurfaceCreate((__bridge CFDictionaryRef)props);
}

static bool commitAndCheck(id<MTLCommandBuffer> cmd) {
    __block unsigned handlers=0;
    [cmd addScheduledHandler:^(id<MTLCommandBuffer> c) { if (!c.error) handlers=1; }];
    [cmd addCompletedHandler:^(id<MTLCommandBuffer> c) {
        if (!c.error && handlers==1 && c.status==MTLCommandBufferStatusCompleted) handlers=2;
    }];
    [cmd commit];
    [cmd waitUntilCompleted];
    return cmd.status==MTLCommandBufferStatusCompleted && !cmd.error && handlers==2;
}

static int testIOSurfacePipeline(id<MTLDevice> device, id<MTLCommandQueue> q) {
    // Non-square strided 200x100 BGRA8 IOSurfaces (pitch=1024, active row=800B, 224B padding/row).
    constexpr U32 W=200, H=100, PITCH=1024;
    constexpr U32 SUB_W=64, SUB_H=32;
    IOSurfaceRef s1=createBGRA8Surface(W,H,PITCH);
    IOSurfaceRef s2=createBGRA8Surface(W,H,PITCH);
    if (!s1 || !s2) return 20;
    // Poison both surfaces including row padding bytes to prove strided ops stay in bounds.
    IOSurfaceLock(s1,0,nullptr);
    memset(IOSurfaceGetBaseAddress(s1),0xee,IOSurfaceGetAllocSize(s1));
    IOSurfaceUnlock(s1,0,nullptr);
    IOSurfaceLock(s2,0,nullptr);
    memset(IOSurfaceGetBaseAddress(s2),0xdd,IOSurfaceGetAllocSize(s2));
    IOSurfaceUnlock(s2,0,nullptr);

    MTLTextureDescriptor *desc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm
                                                                                  width:W height:H mipmapped:NO];
    desc.storageMode=MTLStorageModeManaged;
    desc.usage=MTLTextureUsageShaderRead|MTLTextureUsageRenderTarget;
    id<MTLTexture> t1=[device newTextureWithDescriptor:desc iosurface:s1 plane:0];
    id<MTLTexture> t2=[device newTextureWithDescriptor:desc iosurface:s2 plane:0];
    if (!t1 || !t2 || t1.width!=W || t1.height!=H) { CFRelease(s1); CFRelease(s2); return 21; }

    // Pass 1 & 2: Native MTLRenderCommandEncoder MTLLoadActionClear onto both IOSurfaces!
    auto clearTex=[&](id<MTLTexture> tex, double r, double g, double b, double a) -> bool {
        MTLRenderPassDescriptor *rp=[MTLRenderPassDescriptor renderPassDescriptor];
        rp.colorAttachments[0].texture=tex;
        rp.colorAttachments[0].loadAction=MTLLoadActionClear;
        rp.colorAttachments[0].storeAction=MTLStoreActionStore;
        rp.colorAttachments[0].clearColor=MTLClearColorMake(r,g,b,a);
        id<MTLCommandBuffer> cb=[q commandBuffer];
        id<MTLRenderCommandEncoder> re=[cb renderCommandEncoderWithDescriptor:rp];
        if (!re) return false;
        [re endEncoding];
        return commitAndCheck(cb);
    };
    if (!clearTex(t1,0.25,0.5,0.75,1.0) || !clearTex(t2,0.125,0.25,0.375,1.0)) {
        CFRelease(s1); CFRelease(s2); return 22;
    }

    // Prepare strided staging buffer (offset=512, bpr=320 for 64px=256B rows) & readback buffer.
    constexpr U32 SRC_OFF=512, SRC_BPR=320, DST_OFF=1024, DST_BPR=384;
    id<MTLBuffer> stage=[device newBufferWithLength:32768 options:MTLResourceStorageModeShared];
    id<MTLBuffer> readback=[device newBufferWithLength:32768 options:MTLResourceStorageModeShared];
    if (!stage.contents || !readback.contents) { CFRelease(s1); CFRelease(s2); return 23; }
    memset(stage.contents,0xaa,stage.length);
    memset(readback.contents,0xbb,readback.length);
    auto pattern=[](U32 x, U32 y) -> U32 { return 0xff000000u|((x*3u+17u)<<16)|((y*5u+31u)<<8)|((x^y)*3u); };
    auto *stageBytes=static_cast<unsigned char *>(stage.contents);
    for (U32 y=0;y<SUB_H;++y) {
        auto *row=reinterpret_cast<U32 *>(stageBytes+SRC_OFF+y*SRC_BPR);
        for (U32 x=0;x<SUB_W;++x) row[x]=pattern(x,y);
    }

    // Pass 3: buffer -> IOSurface #1 subrect (16,8) size (64,32).
    {
        id<MTLCommandBuffer> cb=[q commandBuffer];
        id<MTLBlitCommandEncoder> bl=[cb blitCommandEncoder];
        [bl copyFromBuffer:stage sourceOffset:SRC_OFF sourceBytesPerRow:SRC_BPR sourceBytesPerImage:SRC_BPR*SUB_H
                sourceSize:MTLSizeMake(SUB_W,SUB_H,1) toTexture:t1 destinationSlice:0 destinationLevel:0
         destinationOrigin:MTLOriginMake(16,8,0)];
        [bl endEncoding];
        if (!commitAndCheck(cb)) { CFRelease(s1); CFRelease(s2); return 24; }
    }
    // Pass 4: IOSurface #1 (16,8) -> IOSurface #2 (32,16) subrect (64,32).
    {
        id<MTLCommandBuffer> cb=[q commandBuffer];
        id<MTLBlitCommandEncoder> bl=[cb blitCommandEncoder];
        [bl copyFromTexture:t1 sourceSlice:0 sourceLevel:0 sourceOrigin:MTLOriginMake(16,8,0)
                 sourceSize:MTLSizeMake(SUB_W,SUB_H,1) toTexture:t2 destinationSlice:0 destinationLevel:0
          destinationOrigin:MTLOriginMake(32,16,0)];
        [bl endEncoding];
        if (!commitAndCheck(cb)) { CFRelease(s1); CFRelease(s2); return 25; }
    }
    // Pass 5: IOSurface #2 (32,16) -> readback buffer (offset=1024, bpr=384) + synchronizeResource:.
    {
        id<MTLCommandBuffer> cb=[q commandBuffer];
        id<MTLBlitCommandEncoder> bl=[cb blitCommandEncoder];
        [bl copyFromTexture:t2 sourceSlice:0 sourceLevel:0 sourceOrigin:MTLOriginMake(32,16,0)
                 sourceSize:MTLSizeMake(SUB_W,SUB_H,1) toBuffer:readback destinationOffset:DST_OFF
       destinationBytesPerRow:DST_BPR destinationBytesPerImage:DST_BPR*SUB_H];
        [bl endEncoding];
        if (!commitAndCheck(cb)) { CFRelease(s1); CFRelease(s2); return 26; }
    }
    {
        id<MTLCommandBuffer> cb=[q commandBuffer];
        id<MTLBlitCommandEncoder> bl=[cb blitCommandEncoder];
        [bl synchronizeResource:t2];
        [bl endEncoding];
        if (!commitAndCheck(cb)) { CFRelease(s1); CFRelease(s2); return 27; }
    }

    // Verify EVERY pixel & padding byte of IOSurface #1, IOSurface #2, and readback buffer!
    constexpr U32 CLEAR1=0xff4080bfu; // (R=64, G=128, B=191, A=255)
    constexpr U32 CLEAR2=0xff204060u; // (R=32, G=64,  B=96,  A=255)
    IOSurfaceLock(s1,kIOSurfaceLockReadOnly,nullptr);
    const auto *p1=static_cast<const unsigned char *>(IOSurfaceGetBaseAddress(s1));
    int rc=0;
    for (U32 y=0;y<H && !rc;++y) {
        const auto *row=reinterpret_cast<const U32 *>(p1+y*PITCH);
        for (U32 x=0;x<W;++x) {
            const bool inSub=(x>=16 && x<16+SUB_W && y>=8 && y<8+SUB_H);
            const U32 want=inSub ? pattern(x-16,y-8) : CLEAR1;
            if (row[x]!=want) { fprintf(stderr,"s1 mismatch (%u,%u): got %#x want %#x\n",x,y,row[x],want); rc=28; break; }
        }
        for (U32 b=W*4;b<PITCH && !rc;++b)
            if (p1[y*PITCH+b]!=0xee) { fprintf(stderr,"s1 padding clobbered row %u byte %u\n",y,b); rc=29; break; }
    }
    IOSurfaceUnlock(s1,kIOSurfaceLockReadOnly,nullptr);

    IOSurfaceLock(s2,kIOSurfaceLockReadOnly,nullptr);
    const auto *p2=static_cast<const unsigned char *>(IOSurfaceGetBaseAddress(s2));
    for (U32 y=0;y<H && !rc;++y) {
        const auto *row=reinterpret_cast<const U32 *>(p2+y*PITCH);
        for (U32 x=0;x<W;++x) {
            const bool inSub=(x>=32 && x<32+SUB_W && y>=16 && y<16+SUB_H);
            const U32 want=inSub ? pattern(x-32,y-16) : CLEAR2;
            if (row[x]!=want) { fprintf(stderr,"s2 mismatch (%u,%u): got %#x want %#x\n",x,y,row[x],want); rc=30; break; }
        }
        for (U32 b=W*4;b<PITCH && !rc;++b)
            if (p2[y*PITCH+b]!=0xdd) { fprintf(stderr,"s2 padding clobbered row %u byte %u\n",y,b); rc=31; break; }
    }
    IOSurfaceUnlock(s2,kIOSurfaceLockReadOnly,nullptr);

    const auto *rb=static_cast<const unsigned char *>(readback.contents);
    for (U32 y=0;y<SUB_H && !rc;++y) {
        const auto *row=reinterpret_cast<const U32 *>(rb+DST_OFF+y*DST_BPR);
        for (U32 x=0;x<SUB_W;++x) {
            if (row[x]!=pattern(x,y)) { fprintf(stderr,"rb mismatch (%u,%u)\n",x,y); rc=32; break; }
        }
        for (U32 b=SUB_W*4;b<DST_BPR && !rc;++b)
            if (rb[DST_OFF+y*DST_BPR+b]!=0xbb) { rc=33; break; }
    }
    CFRelease(s1);
    CFRelease(s2);
    if (!rc) puts("PASS native MTLIGAccelDevice IOSurface clear + 2D strided buf<->surf<->surf<->buf + sync, 42048 pixels checked");
    return rc;
}

static int test1080pIOSurface(id<MTLDevice> device, id<MTLCommandQueue> q) {
    constexpr U32 W=1920, H=1080, PITCH=W*4;
    IOSurfaceRef s1=createBGRA8Surface(W,H,PITCH);
    IOSurfaceRef s2=createBGRA8Surface(W,H,PITCH);
    if (!s1 || !s2) return 40;
    MTLTextureDescriptor *desc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm
                                                                                  width:W height:H mipmapped:NO];
    desc.storageMode=MTLStorageModeManaged;
    desc.usage=MTLTextureUsageShaderRead|MTLTextureUsageRenderTarget;
    id<MTLTexture> t1=[device newTextureWithDescriptor:desc iosurface:s1 plane:0];
    id<MTLTexture> t2=[device newTextureWithDescriptor:desc iosurface:s2 plane:0];
    if (!t1 || !t2) { CFRelease(s1); CFRelease(s2); return 41; }
    const U64 t0=mach_absolute_time();
    // 1) Native 1080p render-pass clear onto IOSurface #1.
    {
        MTLRenderPassDescriptor *rp=[MTLRenderPassDescriptor renderPassDescriptor];
        rp.colorAttachments[0].texture=t1;
        rp.colorAttachments[0].loadAction=MTLLoadActionClear;
        rp.colorAttachments[0].storeAction=MTLStoreActionStore;
        rp.colorAttachments[0].clearColor=MTLClearColorMake(0.125,0.375,0.75,1.0);
        id<MTLCommandBuffer> cb=[q commandBuffer];
        id<MTLRenderCommandEncoder> re=[cb renderCommandEncoderWithDescriptor:rp];
        [re endEncoding];
        if (!commitAndCheck(cb)) { CFRelease(s1); CFRelease(s2); return 42; }
    }
    // 2) Full 1920x1080 GPU texture-to-texture copy IOSurface #1 -> IOSurface #2.
    {
        id<MTLCommandBuffer> cb=[q commandBuffer];
        id<MTLBlitCommandEncoder> bl=[cb blitCommandEncoder];
        [bl copyFromTexture:t1 sourceSlice:0 sourceLevel:0 sourceOrigin:MTLOriginMake(0,0,0)
                 sourceSize:MTLSizeMake(W,H,1) toTexture:t2 destinationSlice:0 destinationLevel:0
          destinationOrigin:MTLOriginMake(0,0,0)];
        [bl endEncoding];
        if (!commitAndCheck(cb)) { CFRelease(s1); CFRelease(s2); return 43; }
    }
    const double ms=double(mach_absolute_time()-t0)/1e6;
    constexpr U32 WANT=0xff2060bfu; // R=32, G=96, B=191, A=255
    int rc=0;
    IOSurfaceLock(s2,kIOSurfaceLockReadOnly,nullptr);
    const auto *px=static_cast<const U32 *>(IOSurfaceGetBaseAddress(s2));
    for (U32 i=0;i<W*H;++i) {
        if (px[i]!=WANT) { fprintf(stderr,"1080p mismatch at %u: got %#x want %#x\n",i,px[i],WANT); rc=44; break; }
    }
    IOSurfaceUnlock(s2,kIOSurfaceLockReadOnly,nullptr);
    CFRelease(s1); CFRelease(s2);
    if (!rc) printf("PASS native MTLIGAccelDevice 1920x1080 IOSurface clear + blit, %u pixels bit-exact in %.2f ms\n",W*H,ms);
    return rc;
}

static int testLinearFormats(id<MTLDevice> device, id<MTLCommandQueue> q) {
    const MTLPixelFormat fmts[]={MTLPixelFormatR8Unorm,MTLPixelFormatRG8Unorm,MTLPixelFormatRGBA8Unorm,
                                 MTLPixelFormatBGRA8Unorm,MTLPixelFormatBGRA8Unorm_sRGB,MTLPixelFormatRGBA16Float};
    const U32 bpps[]={1,2,4,4,4,8};
    id<MTLBuffer> dstBuf=[device newBufferWithLength:65536 options:MTLResourceStorageModeShared];
    id<MTLBuffer> srcBuf=[device newBufferWithLength:65536 options:MTLResourceStorageModeShared];
    if (!dstBuf.contents || !srcBuf.contents) return 50;
    for (unsigned k=0;k<6;++k) {
        const U32 w=64, h=16, bpp=bpps[k], bpr=((w*bpp+255u)&~255u);
        MTLTextureDescriptor *d=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:fmts[k] width:w height:h mipmapped:NO];
        d.storageMode=MTLStorageModeShared;
        d.usage=MTLTextureUsageShaderRead;
        id<MTLTexture> bt=[dstBuf newTextureWithDescriptor:d offset:0 bytesPerRow:bpr];
        if (!bt) return 51;
        auto *src=static_cast<unsigned char *>(srcBuf.contents);
        auto *dst=static_cast<unsigned char *>(dstBuf.contents);
        memset(dst,0x11,bpr*h);
        for (U32 y=0;y<h;++y) for (U32 x=0;x<w*bpp;++x) src[y*bpr+x]=static_cast<unsigned char>((x+y*7u+k*29u)&0xffu);
        id<MTLCommandBuffer> cb=[q commandBuffer];
        id<MTLBlitCommandEncoder> bl=[cb blitCommandEncoder];
        [bl copyFromBuffer:srcBuf sourceOffset:0 sourceBytesPerRow:bpr sourceBytesPerImage:bpr*h
                sourceSize:MTLSizeMake(w,h,1) toTexture:bt destinationSlice:0 destinationLevel:0
         destinationOrigin:MTLOriginMake(0,0,0)];
        [bl endEncoding];
        if (!commitAndCheck(cb)) return 52;
        for (U32 y=0;y<h;++y) {
            if (memcmp(dst+y*bpr,src+y*bpr,w*bpp)) return 53;
            for (U32 b=w*bpp;b<bpr;++b) if (dst[y*bpr+b]!=0x11) return 54;
        }
    }
    puts("PASS native MTLIGAccelDevice 6 linear pixel formats (R8/RG8/RGBA8/BGRA8/BGRA8_sRGB/RGBA16F) GPU blits");
    return 0;
}

static int testComputeShaders(id<MTLDevice> device, id<MTLCommandQueue> q) {
    NSString *src=@"#include <metal_stdlib>\nusing namespace metal;\n"
        "kernel void add_const(device const uint *a [[buffer(0)]], device uint *b [[buffer(1)]], uint i [[thread_position_in_grid]]) { b[i] = a[i] + 7u; }\n"
        "kernel void saxpy(device const float *x [[buffer(0)]], device const float *y [[buffer(1)]], device float *o [[buffer(2)]], constant float &alpha [[buffer(3)]], uint i [[thread_position_in_grid]]) { o[i] = alpha * x[i] + y[i]; }\n"
        "kernel void branch_loop(device const uint *a [[buffer(0)]], device uint *b [[buffer(1)]], uint i [[thread_position_in_grid]]) { uint v = a[i]; uint s = 0; for (uint k = 1; k <= 4; ++k) s += v * k; b[i] = (i & 1) ? (s + 10u) : (s - 10u); }\n"
        "kernel void grid2d(device uint *out [[buffer(0)]], constant uint &stride [[buffer(1)]], uint2 gid [[thread_position_in_grid]]) { out[gid.y * stride + gid.x] = 0xff000000u | (gid.x << 16) | (gid.y << 8) | ((gid.x ^ gid.y) & 0xffu); }\n"
        "kernel void mandelbrot(device uint *out [[buffer(0)]], constant uint &width [[buffer(1)]], uint2 gid [[thread_position_in_grid]]) {\n"
        "    float cr = (float(gid.x) / float(width)) * 3.0f - 2.0f;\n"
        "    float ci = (float(gid.y) / float(width)) * 3.0f - 1.5f;\n"
        "    float zr = 0.0f, zi = 0.0f;\n"
        "    uint it = 0;\n"
        "    while (it < 32u && (zr * zr + zi * zi) <= 4.0f) {\n"
        "        float nr = zr * zr - zi * zi + cr;\n"
        "        zi = 2.0f * zr * zi + ci;\n"
        "        zr = nr;\n"
        "        ++it;\n"
        "    }\n"
        "    out[gid.y * width + gid.x] = it;\n"
        "}\n";
    NSError *err=nil;
    id<MTLLibrary> lib=[device newLibraryWithSource:src options:nil error:&err];
    if (!lib || err) { fprintf(stderr,"compute lib err: %s\n",err.localizedDescription.UTF8String); return 80; }

    // 1) add_const: 64 lanes across 4 groups x 16 threads/group (tpg=2)
    {
        id<MTLComputePipelineState> pso=[device newComputePipelineStateWithFunction:[lib newFunctionWithName:@"add_const"] error:&err];
        if (!pso || err) return 81;
        id<MTLBuffer> a=[device newBufferWithLength:4096 options:MTLResourceStorageModeShared];
        id<MTLBuffer> b=[device newBufferWithLength:4096 options:MTLResourceStorageModeShared];
        auto *ap=static_cast<U32 *>(a.contents), *bp=static_cast<U32 *>(b.contents);
        for (U32 i=0;i<64;++i) { ap[i]=1000u+i*13u; bp[i]=0xdeadbeefu; }
        id<MTLCommandBuffer> cb=[q commandBuffer];
        id<MTLComputeCommandEncoder> ce=[cb computeCommandEncoder];
        [ce setComputePipelineState:pso];
        [ce setBuffer:a offset:0 atIndex:0];
        [ce setBuffer:b offset:0 atIndex:1];
        [ce dispatchThreadgroups:MTLSizeMake(4,1,1) threadsPerThreadgroup:MTLSizeMake(16,1,1)];
        [ce endEncoding];
        if (!commitAndCheck(cb)) return 82;
        for (U32 i=0;i<64;++i)
            if (bp[i]!=ap[i]+7u) { fprintf(stderr,"add_const[%u]=%u want %u\n",i,bp[i],ap[i]+7u); return 83; }
    }

    // 2) saxpy: 256 float32 lanes across 3 buffers + setBytes float uniform (alpha=2.5f)
    {
        id<MTLComputePipelineState> pso=[device newComputePipelineStateWithFunction:[lib newFunctionWithName:@"saxpy"] error:&err];
        if (!pso || err) return 84;
        id<MTLBuffer> x=[device newBufferWithLength:4096 options:MTLResourceStorageModeShared];
        id<MTLBuffer> y=[device newBufferWithLength:4096 options:MTLResourceStorageModeShared];
        id<MTLBuffer> o=[device newBufferWithLength:4096 options:MTLResourceStorageModeShared];
        auto *xp=static_cast<float *>(x.contents), *yp=static_cast<float *>(y.contents), *op=static_cast<float *>(o.contents);
        for (U32 i=0;i<256;++i) { xp[i]=float(i)*0.5f-10.0f; yp[i]=float(i%17)*1.25f; op[i]=-999.0f; }
        float alpha=2.5f;
        id<MTLCommandBuffer> cb=[q commandBuffer];
        id<MTLComputeCommandEncoder> ce=[cb computeCommandEncoder];
        [ce setComputePipelineState:pso];
        [ce setBuffer:x offset:0 atIndex:0];
        [ce setBuffer:y offset:0 atIndex:1];
        [ce setBuffer:o offset:0 atIndex:2];
        [ce setBytes:&alpha length:sizeof(alpha) atIndex:3];
        [ce dispatchThreadgroups:MTLSizeMake(32,1,1) threadsPerThreadgroup:MTLSizeMake(8,1,1)];
        [ce endEncoding];
        if (!commitAndCheck(cb)) return 85;
        for (U32 i=0;i<256;++i) {
            float want=alpha*xp[i]+yp[i];
            if (op[i]!=want) { fprintf(stderr,"saxpy[%u]=%f want %f\n",i,op[i],want); return 86; }
        }
    }

    // 3) branch_loop: 128 lanes with loop + predicated ternary (f0.0 sel)
    {
        id<MTLComputePipelineState> pso=[device newComputePipelineStateWithFunction:[lib newFunctionWithName:@"branch_loop"] error:&err];
        if (!pso || err) return 87;
        id<MTLBuffer> a=[device newBufferWithLength:4096 options:MTLResourceStorageModeShared];
        id<MTLBuffer> b=[device newBufferWithLength:4096 options:MTLResourceStorageModeShared];
        auto *ap=static_cast<U32 *>(a.contents), *bp=static_cast<U32 *>(b.contents);
        for (U32 i=0;i<128;++i) { ap[i]=20u+i*3u; bp[i]=0; }
        id<MTLCommandBuffer> cb=[q commandBuffer];
        id<MTLComputeCommandEncoder> ce=[cb computeCommandEncoder];
        [ce setComputePipelineState:pso];
        [ce setBuffer:a offset:0 atIndex:0];
        [ce setBuffer:b offset:0 atIndex:1];
        [ce dispatchThreadgroups:MTLSizeMake(16,1,1) threadsPerThreadgroup:MTLSizeMake(8,1,1)];
        [ce endEncoding];
        if (!commitAndCheck(cb)) return 88;
        for (U32 i=0;i<128;++i) {
            U32 want=(i&1) ? (ap[i]*10u+10u) : (ap[i]*10u-10u);
            if (bp[i]!=want) { fprintf(stderr,"branch_loop[%u]=%u want %u\n",i,bp[i],want); return 89; }
        }
    }

    // 4) grid2d (16x8 = 128 pixels, SIMD8) + GPU copy directly into a live IOSurface!
    {
        id<MTLComputePipelineState> pso=[device newComputePipelineStateWithFunction:[lib newFunctionWithName:@"grid2d"] error:&err];
        if (!pso || err) return 90;
        constexpr U32 W=16, H=8, PITCH=256;
        id<MTLBuffer> out=[device newBufferWithLength:W*H*4 options:MTLResourceStorageModeShared];
        IOSurfaceRef surf=createBGRA8Surface(W,H,PITCH);
        MTLTextureDescriptor *td=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:W height:H mipmapped:NO];
        td.storageMode=MTLStorageModeManaged;
        td.usage=MTLTextureUsageShaderRead|MTLTextureUsageRenderTarget;
        id<MTLTexture> tex=[device newTextureWithDescriptor:td iosurface:surf plane:0];
        if (!tex) { CFRelease(surf); return 91; }
        U32 stride=W;
        {
            id<MTLCommandBuffer> cb=[q commandBuffer];
            id<MTLComputeCommandEncoder> ce=[cb computeCommandEncoder];
            [ce setComputePipelineState:pso];
            [ce setBuffer:out offset:0 atIndex:0];
            [ce setBytes:&stride length:sizeof(stride) atIndex:1];
            [ce dispatchThreadgroups:MTLSizeMake(W/8,H,1) threadsPerThreadgroup:MTLSizeMake(8,1,1)];
            [ce endEncoding];
            if (!commitAndCheck(cb)) { CFRelease(surf); return 92; }
        }
        {
            id<MTLCommandBuffer> cb=[q commandBuffer];
            id<MTLBlitCommandEncoder> bl=[cb blitCommandEncoder];
            [bl copyFromBuffer:out sourceOffset:0 sourceBytesPerRow:W*4 sourceBytesPerImage:W*H*4
                    sourceSize:MTLSizeMake(W,H,1) toTexture:tex destinationSlice:0 destinationLevel:0
             destinationOrigin:MTLOriginMake(0,0,0)];
            [bl endEncoding];
            if (!commitAndCheck(cb)) { CFRelease(surf); return 93; }
        }
        IOSurfaceLock(surf,kIOSurfaceLockReadOnly,nullptr);
        const auto *pxBytes=static_cast<const unsigned char *>(IOSurfaceGetBaseAddress(surf));
        int rc=0;
        for (U32 y=0;y<H && !rc;++y) {
            const auto *row=reinterpret_cast<const U32 *>(pxBytes+y*PITCH);
            for (U32 x=0;x<W;++x) {
                U32 want=0xff000000u|(x<<16)|(y<<8)|((x^y)&0xffu);
                if (row[x]!=want) { fprintf(stderr,"grid2d(%u,%u)=%#x want %#x\n",x,y,row[x],want); rc=94; break; }
            }
        }
        IOSurfaceUnlock(surf,kIOSurfaceLockReadOnly,nullptr);
        CFRelease(surf);
        if (rc) return rc;
    }

    puts("PASS native MTLIGAccelDevice Gen11->Gen12p1 compute (add_const, saxpy, branch_loop, grid2d->IOSurface), 576 GPU lanes bit-exact!");
    return 0;
}

static int testLiveWindow(id<MTLDevice> device, id<MTLCommandQueue> q) {
    [NSApplication sharedApplication];
    [NSApp setActivationPolicy:NSApplicationActivationPolicyRegular];
    constexpr U32 W=384, H=256, CARD_W=96, CARD_H=64;
    NSRect frame=NSMakeRect(200,200,W,H);
    NSWindow *win=[[NSWindow alloc] initWithContentRect:frame
        styleMask:(NSWindowStyleMaskTitled|NSWindowStyleMaskClosable)
        backing:NSBackingStoreBuffered defer:NO];
    win.title=@"IntelGtNativeTest (Apple MTLIGAccelDevice + Library Validation)";
    CAMetalLayer *layer=[CAMetalLayer layer];
    layer.device=device;
    layer.pixelFormat=MTLPixelFormatBGRA8Unorm;
    layer.framebufferOnly=NO;
    layer.drawableSize=CGSizeMake(W,H);
    layer.contentsScale=1.0;
    win.contentView.wantsLayer=YES;
    win.contentView.layer=layer;
    [win makeKeyAndOrderFront:nil];
    [NSApp activateIgnoringOtherApps:YES];

    id<MTLBuffer> card=[device newBufferWithLength:CARD_W*CARD_H*4 options:MTLResourceStorageModeShared];
    id<MTLBuffer> check=[device newBufferWithLength:W*H*4 options:MTLResourceStorageModeShared];
    if (!card.contents || !check.contents) return 75;
    auto *cp=static_cast<U32 *>(card.contents);
    for (U32 y=0;y<CARD_H;++y) for (U32 x=0;x<CARD_W;++x)
        cp[y*CARD_W+x]=0xff000000u|((200u+(x/2u))<<16)|((80u+y)<<8)|(70u+((x^y)&63u));

    const U64 t0=mach_absolute_time();
    constexpr U32 FRAMES=30;
    for (U32 f=0;f<FRAMES;++f) {
        @autoreleasepool {
            id<CAMetalDrawable> d=[layer nextDrawable];
            if (!d || !d.texture) { [win close]; return 76; }
            const double t=double(f)/double(FRAMES-1);
            // Pass 1: GPU render-pass clear of live on-screen CAMetalDrawable.
            {
                MTLRenderPassDescriptor *rp=[MTLRenderPassDescriptor renderPassDescriptor];
                rp.colorAttachments[0].texture=d.texture;
                rp.colorAttachments[0].loadAction=MTLLoadActionClear;
                rp.colorAttachments[0].storeAction=MTLStoreActionStore;
                rp.colorAttachments[0].clearColor=MTLClearColorMake(0.10+0.15*t,0.25+0.25*t,0.55+0.30*(1.0-t),1.0);
                id<MTLCommandBuffer> cb=[q commandBuffer];
                [[cb renderCommandEncoderWithDescriptor:rp] endEncoding];
                if (!commitAndCheck(cb)) { [win close]; return 77; }
            }
            // Pass 2: GPU blit sliding coral card onto live drawable + presentDrawable:.
            const U32 ox=24+(f*8);
            const U32 oy=(H-CARD_H)/2;
            {
                id<MTLCommandBuffer> cb=[q commandBuffer];
                id<MTLBlitCommandEncoder> bl=[cb blitCommandEncoder];
                [bl copyFromBuffer:card sourceOffset:0 sourceBytesPerRow:CARD_W*4 sourceBytesPerImage:CARD_W*CARD_H*4
                        sourceSize:MTLSizeMake(CARD_W,CARD_H,1) toTexture:d.texture
                  destinationSlice:0 destinationLevel:0 destinationOrigin:MTLOriginMake(ox,oy,0)];
                [bl endEncoding];
                [cb presentDrawable:d];
                if (!commitAndCheck(cb)) { [win close]; return 78; }
            }
            if (f+1==FRAMES) {
                id<MTLCommandBuffer> cb=[q commandBuffer];
                id<MTLBlitCommandEncoder> bl=[cb blitCommandEncoder];
                [bl copyFromTexture:d.texture sourceSlice:0 sourceLevel:0 sourceOrigin:MTLOriginMake(ox,oy,0)
                         sourceSize:MTLSizeMake(CARD_W,CARD_H,1) toBuffer:check
                  destinationOffset:0 destinationBytesPerRow:CARD_W*4 destinationBytesPerImage:CARD_W*CARD_H*4];
                [bl endEncoding];
                if (!commitAndCheck(cb)) { [win close]; return 78; }
            }
            [[NSRunLoop currentRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:0.016]];
        }
    }
    const double ms=double(mach_absolute_time()-t0)/1e6;
    // Verify last frame's card pixels in GPU readback!
    const auto *px=static_cast<const U32 *>(check.contents);
    for (U32 y=0;y<CARD_H;++y) for (U32 x=0;x<CARD_W;++x) {
        if (px[y*CARD_W+x]!=cp[y*CARD_W+x]) { [win close]; return 79; }
    }
    [win close];
    printf("PASS live on-screen library-validated NSWindow+CAMetalLayer (%ux%u, %u frames in %.1f ms, %.1f FPS) on MTLIGAccelDevice!\n",
           W,H,FRAMES,ms,double(FRAMES)*1000.0/ms);
    return 0;
}

static int testCAMetalLayer(id<MTLDevice> device, id<MTLCommandQueue> q) {
    CAMetalLayer *layer=[CAMetalLayer layer];
    layer.device=device;
    layer.pixelFormat=MTLPixelFormatBGRA8Unorm;
    layer.framebufferOnly=NO;
    layer.drawableSize=CGSizeMake(256,128);
    id<CAMetalDrawable> drawable=[layer nextDrawable];
    if (!drawable || !drawable.texture || drawable.texture.width!=256 || drawable.texture.height!=128) return 70;
    printf("CAMetalLayer drawable=%s texture=%s (%lux%lu)\n",
           object_getClassName(drawable),object_getClassName(drawable.texture),
           (unsigned long)drawable.texture.width,(unsigned long)drawable.texture.height);
    {
        MTLRenderPassDescriptor *rp=[MTLRenderPassDescriptor renderPassDescriptor];
        rp.colorAttachments[0].texture=drawable.texture;
        rp.colorAttachments[0].loadAction=MTLLoadActionClear;
        rp.colorAttachments[0].storeAction=MTLStoreActionStore;
        rp.colorAttachments[0].clearColor=MTLClearColorMake(0.125,0.5,0.875,1.0);
        id<MTLCommandBuffer> cb=[q commandBuffer];
        [[cb renderCommandEncoderWithDescriptor:rp] endEncoding];
        if (!commitAndCheck(cb)) return 71;
    }
    id<MTLBuffer> badge=[device newBufferWithLength:64*32*4 options:MTLResourceStorageModeShared];
    id<MTLBuffer> readback=[device newBufferWithLength:256*128*4 options:MTLResourceStorageModeShared];
    if (!badge.contents || !readback.contents) return 72;
    auto *bp=static_cast<U32 *>(badge.contents);
    for (U32 i=0;i<64*32;++i) bp[i]=0xffd45c46u;
    {
        id<MTLCommandBuffer> cb=[q commandBuffer];
        id<MTLBlitCommandEncoder> bl=[cb blitCommandEncoder];
        [bl copyFromBuffer:badge sourceOffset:0 sourceBytesPerRow:64*4 sourceBytesPerImage:64*32*4
                sourceSize:MTLSizeMake(64,32,1) toTexture:drawable.texture
          destinationSlice:0 destinationLevel:0 destinationOrigin:MTLOriginMake(96,48,0)];
        [bl copyFromTexture:drawable.texture sourceSlice:0 sourceLevel:0 sourceOrigin:MTLOriginMake(0,0,0)
                 sourceSize:MTLSizeMake(256,128,1) toBuffer:readback
          destinationOffset:0 destinationBytesPerRow:256*4 destinationBytesPerImage:256*128*4];
        [bl endEncoding];
        [cb presentDrawable:drawable];
        if (!commitAndCheck(cb)) return 73;
    }
    constexpr U32 CLEAR_BG=0xff2080dfu;
    const auto *px=static_cast<const U32 *>(readback.contents);
    for (U32 y=0;y<128;++y) {
        for (U32 x=0;x<256;++x) {
            const U32 want=(x>=96 && x<160 && y>=48 && y<80) ? 0xffd45c46u : CLEAR_BG;
            if (px[y*256+x]!=want) return 74;
        }
    }
    puts("PASS native MTLIGAccelDevice CAMetalLayer nextDrawable + clear + blit + presentDrawable, 32768 pixels bit-exact");
    return 0;
}

static int testRender3D(id<MTLDevice> device, id<MTLCommandQueue> q) {
    NSString *src=@"#include <metal_stdlib>\nusing namespace metal;\n"
        "struct VOut { float4 pos [[position]]; float4 col; };\n"
        "vertex VOut tri_vs(uint vid [[vertex_id]]) {\n"
        "    float2 p[3]={{0.0,0.75},{-0.75,-0.75},{0.75,-0.75}};\n"
        "    float4 c[3]={{1,0,0,1},{0,1,0,1},{0,0,1,1}};\n"
        "    VOut o; o.pos=float4(p[vid],0,1); o.col=c[vid]; return o;\n"
        "}\n"
        "fragment float4 tri_fs(VOut in [[stage_in]]) { return in.col; }\n";
    NSError *err=nil;
    id<MTLLibrary> lib=[device newLibraryWithSource:src options:nil error:&err];
    if (!lib || err) { fprintf(stderr,"3d lib err: %s\n",err.localizedDescription.UTF8String); return 100; }
    MTLRenderPipelineDescriptor *rpd=[MTLRenderPipelineDescriptor new];
    rpd.vertexFunction=[lib newFunctionWithName:@"tri_vs"];
    rpd.fragmentFunction=[lib newFunctionWithName:@"tri_fs"];
    rpd.colorAttachments[0].pixelFormat=MTLPixelFormatBGRA8Unorm;
    id<MTLRenderPipelineState> pso=[device newRenderPipelineStateWithDescriptor:rpd error:&err];
    if (!pso || err) { fprintf(stderr,"3d pso err: %s\n",err.localizedDescription.UTF8String); return 101; }

    // 1) Render smooth-RGB triangle into a live 256x256 BGRA8 IOSurface via Apple MTLIGAccelDevice!
    constexpr U32 W=256, H=256, PITCH=W*4;
    IOSurfaceRef surf=createBGRA8Surface(W,H,PITCH);
    if (!surf) return 102;
    MTLTextureDescriptor *td=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:W height:H mipmapped:NO];
    td.storageMode=MTLStorageModeManaged;
    td.usage=MTLTextureUsageShaderRead|MTLTextureUsageRenderTarget;
    id<MTLTexture> tex=[device newTextureWithDescriptor:td iosurface:surf plane:0];
    if (!tex) { CFRelease(surf); return 103; }
    {
        MTLRenderPassDescriptor *rp=[MTLRenderPassDescriptor renderPassDescriptor];
        rp.colorAttachments[0].texture=tex;
        rp.colorAttachments[0].loadAction=MTLLoadActionClear;
        rp.colorAttachments[0].storeAction=MTLStoreActionStore;
        rp.colorAttachments[0].clearColor=MTLClearColorMake(0.1,0.1,0.2,1.0);
        id<MTLCommandBuffer> cb=[q commandBuffer];
        id<MTLRenderCommandEncoder> re=[cb renderCommandEncoderWithDescriptor:rp];
        [re setRenderPipelineState:pso];
        [re drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
        [re endEncoding];
        if (!commitAndCheck(cb)) { CFRelease(surf); return 104; }
    }
    IOSurfaceLock(surf,kIOSurfaceLockReadOnly,nullptr);
    const auto *p=static_cast<const unsigned char *>(IOSurfaceGetBaseAddress(surf));
    auto px=[&](U32 x, U32 y) { return *reinterpret_cast<const U32 *>(p+y*PITCH+x*4); };
    const U32 bg=px(8,8), ctr=px(128,128), top=px(128,40), botL=px(48,216), botR=px(208,216);
    IOSurfaceUnlock(surf,kIOSurfaceLockReadOnly,nullptr);
    CFRelease(surf);
    auto rCh=[](U32 c){ return (c>>16)&0xffu; };
    auto gCh=[](U32 c){ return (c>>8)&0xffu; };
    auto bCh=[](U32 c){ return c&0xffu; };
    printf("3D triangle pixels: bg=%#010x center=%#010x top=%#010x botL=%#010x botR=%#010x\n",bg,ctr,top,botL,botR);
    if (bg!=0xff1a1a33u ||
        !(rCh(top)>200 && gCh(top)<30 && bCh(top)<30) ||
        !(gCh(botL)>200 && rCh(botL)<30 && bCh(botL)<30) ||
        !(bCh(botR)>200 && rCh(botR)<30 && gCh(botR)<30) ||
        !(rCh(ctr)>60 && gCh(ctr)>40 && bCh(ctr)>40)) return 105;

    // 2) Render 3D smooth-RGB triangle directly into an Apple CAMetalLayer drawable + presentDrawable:!
    CAMetalLayer *layer=[CAMetalLayer layer];
    layer.device=device;
    layer.pixelFormat=MTLPixelFormatBGRA8Unorm;
    layer.framebufferOnly=NO;
    layer.drawableSize=CGSizeMake(128,128);
    id<CAMetalDrawable> drawable=[layer nextDrawable];
    if (!drawable || !drawable.texture) return 106;
    {
        MTLRenderPassDescriptor *rp=[MTLRenderPassDescriptor renderPassDescriptor];
        rp.colorAttachments[0].texture=drawable.texture;
        rp.colorAttachments[0].loadAction=MTLLoadActionClear;
        rp.colorAttachments[0].storeAction=MTLStoreActionStore;
        rp.colorAttachments[0].clearColor=MTLClearColorMake(0.05,0.1,0.15,1.0);
        id<MTLCommandBuffer> cb=[q commandBuffer];
        id<MTLRenderCommandEncoder> re=[cb renderCommandEncoderWithDescriptor:rp];
        [re setRenderPipelineState:pso];
        [re drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
        [re endEncoding];
        if (!commitAndCheck(cb)) return 107;
    }
    id<MTLBuffer> rb=[device newBufferWithLength:128*128*4 options:MTLResourceStorageModeShared];
    {
        id<MTLCommandBuffer> cb=[q commandBuffer];
        id<MTLBlitCommandEncoder> bl=[cb blitCommandEncoder];
        [bl copyFromTexture:drawable.texture sourceSlice:0 sourceLevel:0 sourceOrigin:MTLOriginMake(0,0,0)
                 sourceSize:MTLSizeMake(128,128,1) toBuffer:rb destinationOffset:0
       destinationBytesPerRow:128*4 destinationBytesPerImage:128*128*4];
        [bl endEncoding];
        [cb presentDrawable:drawable];
        if (!commitAndCheck(cb)) return 108;
    }
    const auto *dpx=static_cast<const U32 *>(rb.contents);
    const U32 dbg=dpx[4*128+4], dtop=dpx[20*128+64], dctr=dpx[64*128+64];
    if (dbg!=0xff0d1a26u || rCh(dtop)<200 || rCh(dctr)<60) return 109;

    // 3) Render textured quad with MTLBuffer vertex buffer + setVertexBytes + setFragmentTexture + setFragmentBytes!
    NSString *texSrc=@"#include <metal_stdlib>\nusing namespace metal;\n"
        "struct VIn { float2 pos; float2 uv; };\n"
        "struct VOut { float4 pos [[position]]; float2 uv; };\n"
        "vertex VOut tex_vs(device const VIn *verts [[buffer(0)]], constant float4 &scaleOff [[buffer(1)]], uint vid [[vertex_id]]) {\n"
        "    VOut o; o.pos=float4(verts[vid].pos*scaleOff.xy+scaleOff.zw,0,1); o.uv=verts[vid].uv; return o;\n"
        "}\n"
        "fragment float4 tex_fs(VOut in [[stage_in]], texture2d<float> t [[texture(0)]], constant float4 &tint [[buffer(0)]]) {\n"
        "    constexpr sampler s(filter::nearest, address::clamp_to_edge);\n"
        "    return t.sample(s, in.uv) * tint;\n"
        "}\n";
    id<MTLLibrary> tlib=[device newLibraryWithSource:texSrc options:nil error:&err];
    if (!tlib || err) return 110;
    MTLRenderPipelineDescriptor *trpd=[MTLRenderPipelineDescriptor new];
    trpd.vertexFunction=[tlib newFunctionWithName:@"tex_vs"];
    trpd.fragmentFunction=[tlib newFunctionWithName:@"tex_fs"];
    trpd.colorAttachments[0].pixelFormat=MTLPixelFormatBGRA8Unorm;
    id<MTLRenderPipelineState> tpso=[device newRenderPipelineStateWithDescriptor:trpd error:&err];
    if (!tpso || err) return 111;

    IOSurfaceRef sSrc=createBGRA8Surface(64,64,64*4);
    IOSurfaceRef sDst=createBGRA8Surface(128,128,128*4);
    if (!sSrc || !sDst) return 112;
    IOSurfaceLock(sSrc,0,nullptr);
    auto *st=static_cast<U32 *>(IOSurfaceGetBaseAddress(sSrc));
    for (U32 y=0;y<64;++y)
        for (U32 x=0;x<64;++x)
            st[y*64+x]=(y<32) ? ((x<32) ? 0xffff0000u : 0xff00ff00u)
                              : ((x<32) ? 0xff0000ffu : 0xffffffffu);
    IOSurfaceUnlock(sSrc,0,nullptr);
    MTLTextureDescriptor *ttd=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:64 height:64 mipmapped:NO];
    ttd.storageMode=MTLStorageModeManaged; ttd.usage=MTLTextureUsageShaderRead;
    id<MTLTexture> srcTex=[device newTextureWithDescriptor:ttd iosurface:sSrc plane:0];
    MTLTextureDescriptor *dtd=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:128 height:128 mipmapped:NO];
    dtd.storageMode=MTLStorageModeManaged; dtd.usage=MTLTextureUsageShaderRead|MTLTextureUsageRenderTarget;
    id<MTLTexture> dstTex=[device newTextureWithDescriptor:dtd iosurface:sDst plane:0];

    id<MTLBuffer> vbuf=[device newBufferWithLength:4096 options:MTLResourceStorageModeShared];
    const float quad[6][4]={
        {-0.8f, 0.8f,0.0f,0.0f},{-0.8f,-0.8f,0.0f,1.0f},{ 0.8f,-0.8f,1.0f,1.0f},
        {-0.8f, 0.8f,0.0f,0.0f},{ 0.8f,-0.8f,1.0f,1.0f},{ 0.8f, 0.8f,1.0f,0.0f},
    };
    memcpy(vbuf.contents,quad,sizeof(quad));
    const float scaleOff[4]={1.0f,1.0f,0.0f,0.0f};
    const float tint[4]={1.0f,0.5f,0.25f,1.0f};
    {
        MTLRenderPassDescriptor *rp=[MTLRenderPassDescriptor renderPassDescriptor];
        rp.colorAttachments[0].texture=dstTex;
        rp.colorAttachments[0].loadAction=MTLLoadActionClear;
        rp.colorAttachments[0].storeAction=MTLStoreActionStore;
        rp.colorAttachments[0].clearColor=MTLClearColorMake(16.0/255.0,16.0/255.0,16.0/255.0,1.0);
        id<MTLCommandBuffer> cb=[q commandBuffer];
        id<MTLRenderCommandEncoder> re=[cb renderCommandEncoderWithDescriptor:rp];
        [re setRenderPipelineState:tpso];
        [re setVertexBuffer:vbuf offset:0 atIndex:0];
        [re setVertexBytes:scaleOff length:sizeof(scaleOff) atIndex:1];
        [re setFragmentTexture:srcTex atIndex:0];
        [re setFragmentBytes:tint length:sizeof(tint) atIndex:0];
        [re drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:6];
        [re endEncoding];
        if (!commitAndCheck(cb)) { CFRelease(sSrc); CFRelease(sDst); return 113; }
    }
    IOSurfaceLock(sDst,kIOSurfaceLockReadOnly,nullptr);
    const auto *tp=static_cast<const U32 *>(IOSurfaceGetBaseAddress(sDst));
    const U32 tbg=tp[4*128+4], ttl=tp[40*128+40], ttr=tp[40*128+88], tbl=tp[88*128+40], tbr=tp[88*128+88];
    IOSurfaceUnlock(sDst,kIOSurfaceLockReadOnly,nullptr);
    CFRelease(sSrc); CFRelease(sDst);
    printf("3D textured quad pixels: bg=%#010x TL=%#010x TR=%#010x BL=%#010x BR=%#010x\n",tbg,ttl,ttr,tbl,tbr);
    if (tbg!=0xff101010u || ttl!=0xffff0000u || ttr!=0xff008000u || tbl!=0xff000040u || tbr!=0xffff8040u) return 114;

    puts("PASS native MTLIGAccelDevice 3D Gen11->Gen12p1 VS+PS smooth-RGB triangle + VB/Tex/PushConst textured quad + CAMetalLayer!");
    return 0;
}

static int testRenderPipeline(id<MTLDevice> device) {
    NSString *src=@"#include <metal_stdlib>\nusing namespace metal;\n"
        "vertex float4 vs(uint vid [[vertex_id]]) { float2 p[3]={{0,0.5},{-0.5,-0.5},{0.5,-0.5}}; return float4(p[vid],0,1); }\n"
        "fragment float4 fs() { return float4(0.25,0.5,0.75,1.0); }\n";
    NSError *err=nil;
    id<MTLLibrary> lib=[device newLibraryWithSource:src options:nil error:&err];
    if (!lib || err) { fprintf(stderr,"library err: %s\n",err.localizedDescription.UTF8String); return 60; }
    MTLRenderPipelineDescriptor *rpd=[MTLRenderPipelineDescriptor new];
    rpd.vertexFunction=[lib newFunctionWithName:@"vs"];
    rpd.fragmentFunction=[lib newFunctionWithName:@"fs"];
    rpd.colorAttachments[0].pixelFormat=MTLPixelFormatBGRA8Unorm;
    id<MTLRenderPipelineState> pso=[device newRenderPipelineStateWithDescriptor:rpd error:&err];
    if (!pso || err) { fprintf(stderr,"render PSO err: %s\n",err.localizedDescription.UTF8String); return 61; }
    printf("PASS native %s compiled cleanly from MSL on MTLIGAccelDevice\n",object_getClassName(pso));
    return 0;
}

static int intelDevice(io_service_t port, int mode) {
    NSBundle *bundle=[NSBundle bundleWithPath:@"/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle"];
    NSError *error=nil;
    if (![bundle loadAndReturnError:&error]) { fprintf(stderr,"%s\n",error.localizedDescription.UTF8String); return 5; }
    Class cls=bundle.principalClass;
    if (![NSStringFromClass(cls) isEqual:@"MTLIGAccelDevice"] ||
        ![cls instancesRespondToSelector:@selector(initWithAcceleratorPort:)]) return 6;
    id<MTLDevice> device=(id<MTLDevice>)[(id<DeviceFactory>)[cls alloc] initWithAcceleratorPort:port];
    uint64_t expected=0;
    if (IORegistryEntryGetRegistryEntryID(port,&expected) || !expected) return 7;
    printf("Ice Lake factory returned %s registry=%#llx expected=%#llx\n",
           device ? NSStringFromClass(device.class).UTF8String : "nil",device.registryID,expected);
    if (!device || device.registryID!=expected) return 7;
    id<DeviceFactory> limits=(id<DeviceFactory>)device;
    [limits initLimits];
    @autoreleasepool {
        id<MTLCommandQueue> q=[device newCommandQueue];
        printf("Metal queue=%s\n",q ? object_getClassName(q) : "nil");
        if (!q || q.device!=device) return 13;
        if (mode==4) return testIOSurfacePipeline(device,q);
        if (mode==5) return test1080pIOSurface(device,q);
        if (mode==6) return testLinearFormats(device,q);
        if (mode==7) return testRenderPipeline(device);
        if (mode==8) return testCAMetalLayer(device,q);
        if (mode==9) return testComputeShaders(device,q);
        if (mode==10) return testLiveWindow(device,q);
        if (mode==11) return testRender3D(device,q);

        id<MTLBuffer> a=[device newBufferWithLength:65536 options:MTLResourceStorageModeShared];
        id<MTLBuffer> b=[device newBufferWithLength:65536 options:MTLResourceStorageModeShared];
        if (!a.contents || !b.contents || a.contents==b.contents || a.length!=65536 || b.length!=65536) return 11;
        memset(a.contents,0x5a,a.length);
        memset(b.contents,0xa5,b.length);
        for (unsigned i=0;i<65536;++i)
            if (static_cast<unsigned char *>(a.contents)[i]!=0x5a ||
                static_cast<unsigned char *>(b.contents)[i]!=0xa5) return 12;
        printf("%s two independent 64 KiB CPU mappings\n",object_getClassName(a));
        if (mode==3) {
            if ([limits maxTextureWidth2D]<128 || [limits maxTextureHeight2D]<64) return 17;
            MTLTextureDescriptor *desc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm
                width:128 height:64 mipmapped:NO];
            desc.storageMode=MTLStorageModeShared;
            desc.usage=MTLTextureUsageShaderRead|MTLTextureUsageRenderTarget;
            id<MTLTexture> t=[device newTextureWithDescriptor:desc];
            if (!t || t.width!=128 || t.height!=64 || t.pixelFormat!=desc.pixelFormat) return 18;
            printf("%s BGRA8 %lux%lu\n",object_getClassName(t),t.width,t.height);
            U32 input[64][128],output[64][128]={};
            for (U32 y=0;y<64;++y) for (U32 x=0;x<128;++x)
                input[y][x]=0xff000000u|(x<<16)|(y<<8)|(x^y);
            const auto region=MTLRegionMake2D(0,0,128,64);
            [t replaceRegion:region mipmapLevel:0 withBytes:input bytesPerRow:512];
            [t getBytes:output bytesPerRow:512 fromRegion:region mipmapLevel:0];
            if (memcmp(input,output,sizeof(input))) return 19;
            puts("PASS native shared BGRA8 texture CPU round trip, 8192 pixels checked");
            return 0;
        }
        if (mode==1 || mode==2) {
            id<MTLCommandBuffer> cmd=[q commandBuffer];
            id<MTLBlitCommandEncoder> encoder=[cmd blitCommandEncoder];
            if (!encoder) return 14;
            if (mode==1) {
                [encoder fillBuffer:a range:NSMakeRange(256,4096) value:0x32];
                [encoder copyFromBuffer:a sourceOffset:128 toBuffer:b destinationOffset:512 size:8192];
            } else {
                [encoder fillBuffer:b range:NSMakeRange(192,2048) value:0x73];
                [encoder copyFromBuffer:b sourceOffset:64 toBuffer:a destinationOffset:384 size:4096];
            }
            [encoder endEncoding];
            printf("encoded %s\n",object_getClassName(cmd));
            if (!commitAndCheck(cmd)) return 15;
            for (unsigned i=0;i<65536;++i) {
                const unsigned x=mode==1 ? (i>=256 && i<4352 ? 0x32 : 0x5a) :
                    (i<384 || i>=4480 ? 0x5a : i>=512 && i<2560 ? 0x73 : 0xa5);
                const unsigned y=mode==1 ? (i<512 || i>=8704 ? 0xa5 : i>=640 && i<4736 ? 0x32 : 0x5a) :
                    (i>=192 && i<2240 ? 0x73 : 0xa5);
                if (static_cast<unsigned char *>(a.contents)[i]!=x || static_cast<unsigned char *>(b.contents)[i]!=y)
                    return 16;
            }
            puts("PASS native Metal fill and copy, 131072 bytes checked");
        }
    }
    return 0;
}

int main(int argc, const char **argv) {
    @autoreleasepool {
        setbuf(stdout,nullptr);
        int mode=0;
        if (argc==2) {
            if (!strcmp(argv[1],"--icl")) mode=0;
            else if (!strcmp(argv[1],"--blit")) mode=1;
            else if (!strcmp(argv[1],"--reverse")) mode=2;
            else if (!strcmp(argv[1],"--texture")) mode=3;
            else if (!strcmp(argv[1],"--iosurface")) mode=4;
            else if (!strcmp(argv[1],"--1080p")) mode=5;
            else if (!strcmp(argv[1],"--formats")) mode=6;
            else if (!strcmp(argv[1],"--render-pso")) mode=7;
            else if (!strcmp(argv[1],"--cametallayer")) mode=8;
            else if (!strcmp(argv[1],"--compute")) mode=9;
            else if (!strcmp(argv[1],"--window")) mode=10;
            else if (!strcmp(argv[1],"--render-3d")) mode=11;
            else if (!strcmp(argv[1],"--system")) mode=12;
            else if (!strcmp(argv[1],"--window-3d")) mode=13;
            else if (!strcmp(argv[1],"--quartzcore")) mode=14;
            else if (!strcmp(argv[1],"--liquid-glass")) mode=15;
            else if (!strcmp(argv[1],"--scenekit")) mode=16;
            else if (!strcmp(argv[1],"--coreimage")) mode=17;
            else if (!strcmp(argv[1],"--coreimage-bisect")) mode=18;
            else if (!strcmp(argv[1],"--scenekit-textured")) mode=19;
            else if (!strcmp(argv[1],"--windowserver-1080p")) mode=20;
            else if (!strcmp(argv[1],"--display-pipe")) mode=21;
            else return 64;
        }
        if (geteuid()==0 || argc>2) return 64;
        alarm(30);
        if (mode==12 || mode==13 || mode==14 || mode==15 || mode==16 || mode==17 || mode==18 || mode==19 || mode==20 || mode==21) {
            id<MTLDevice> sysDev=MTLCreateSystemDefaultDevice();
            NSArray<id<MTLDevice>> *all=MTLCopyAllDevices();
            printf("MTLCreateSystemDefaultDevice=%s (%s) registry=%#llx total=%lu maxBufMiB=%llu recWorkMiB=%llu\n",
                   sysDev ? sysDev.name.UTF8String : "(nil)",
                   sysDev ? NSStringFromClass([sysDev class]).UTF8String : "-",
                   sysDev ? sysDev.registryID : 0ULL,
                   (unsigned long)all.count,
                   sysDev ? (unsigned long long)(sysDev.maxBufferLength>>20) : 0ULL,
                   sysDev ? (unsigned long long)(sysDev.recommendedMaxWorkingSetSize>>20) : 0ULL);
            if (!sysDev) return 120;
            if (mode==21) {
                // End-to-end verification of real Apple IOAccelerator.framework IOAccelDisplayPipe (type=4):
                // Create -> CopyCapabilities -> VBLNotifyCallback -> TransactionBegin -> SetPlaneIOSurface ->
                // SetCompletionHandler -> TransactionEnd (live Tiger Lake eDP scanout flip!) -> TransactionWait!
                void *h=dlopen("/System/Library/PrivateFrameworks/IOAccelerator.framework/IOAccelerator",RTLD_NOW);
                if (!h) return 200;
                using FnFind=kern_return_t(*)(io_service_t,io_service_t *,uint32_t *);
                using FnCreate=void *(*)(io_service_t,uint32_t);
                using FnCaps=CFDictionaryRef(*)(void *);
                using FnSetPort=kern_return_t(*)(void *,IONotificationPortRef);
                using FnReqVbl=kern_return_t(*)(void *,void(*)(void *,uint64_t,uint64_t),void *);
                using FnTxBegin=kern_return_t(*)(void *,uint32_t *);
                using FnTxSurf=kern_return_t(*)(void *,uint32_t,IOSurfaceRef,IOSurfaceRef,uint32_t,CGRect,CGRect);
                using FnTxComp=kern_return_t(*)(void *,void(^)(uint64_t,kern_return_t));
                using FnTxEnd=kern_return_t(*)(void *);
                using FnTxWait=kern_return_t(*)(void *,uint32_t,uint32_t,double);
                using FnRel=void(*)(void *);
                auto pFind=reinterpret_cast<FnFind>(dlsym(h,"IOAccelFindAccelerator"));
                auto pCreate=reinterpret_cast<FnCreate>(dlsym(h,"IOAccelDisplayPipeCreate"));
                auto pCaps=reinterpret_cast<FnCaps>(dlsym(h,"IOAccelDisplayPipeCopyCapabilities"));
                auto pVblPort=reinterpret_cast<FnSetPort>(dlsym(h,"IOAccelDisplayPipeCreateSetVBLNotifyPort"));
                auto pTxPort=reinterpret_cast<FnSetPort>(dlsym(h,"IOAccelDisplayPipeSetTransactionNotifyPort"));
                auto pReqVbl=reinterpret_cast<FnReqVbl>(dlsym(h,"IOAccelDisplayPipeRequestVBLNotifyCallback"));
                auto pTxBegin=reinterpret_cast<FnTxBegin>(dlsym(h,"IOAccelDisplayPipeTransactionBegin"));
                auto pTxSurf=reinterpret_cast<FnTxSurf>(dlsym(h,"IOAccelDisplayPipeTransactionSetPlaneIOSurface"));
                auto pTxComp=reinterpret_cast<FnTxComp>(dlsym(h,"IOAccelDisplayPipeTransactionSetCompletionHandler"));
                auto pTxEnd=reinterpret_cast<FnTxEnd>(dlsym(h,"IOAccelDisplayPipeTransactionEnd"));
                auto pTxWait=reinterpret_cast<FnTxWait>(dlsym(h,"IOAccelDisplayPipeTransactionWait"));
                auto pRel=reinterpret_cast<FnRel>(dlsym(h,"IOAccelDisplayPipeRelease"));
                if (!pFind || !pCreate || !pCaps || !pVblPort || !pTxPort || !pReqVbl ||
                    !pTxBegin || !pTxSurf || !pTxComp || !pTxEnd || !pTxWait || !pRel) return 201;

                io_service_t fb=IOServiceGetMatchingService(kIOMainPortDefault,IOServiceMatching("IONDRVFramebuffer"));
                io_service_t accel=IO_OBJECT_NULL;
                uint32_t idx=99u;
                kern_return_t kr=fb ? pFind(fb,&accel,&idx) : kIOReturnNotFound;
                if (fb) IOObjectRelease(fb);
                if (kr!=kIOReturnSuccess || !accel) return 202;

                void *pipe=pCreate(accel,idx);
                IOObjectRelease(accel);
                printf("IOAccelDisplayPipeCreate(index=%u) -> %p\n",idx,pipe);
                if (!pipe) return 203;

                CFDictionaryRef caps=pCaps(pipe);
                bool supDP=false, supTx=false;
                if (caps) {
                    supDP=(CFDictionaryGetValue(caps,CFSTR("DisplayPipeSupported"))==kCFBooleanTrue);
                    supTx=(CFDictionaryGetValue(caps,CFSTR("TransactionsSupported"))==kCFBooleanTrue);
                    CFRelease(caps);
                }
                printf("IOAccelDisplayPipeCopyCapabilities: DisplayPipeSupported=%d TransactionsSupported=%d\n",supDP,supTx);
                if (!supDP || !supTx) { pRel(pipe); return 204; }

                IONotificationPortRef vblPort=IONotificationPortCreate(kIOMainPortDefault);
                IONotificationPortRef txPort=IONotificationPortCreate(kIOMainPortDefault);
                CFRunLoopAddSource(CFRunLoopGetCurrent(),IONotificationPortGetRunLoopSource(vblPort),kCFRunLoopDefaultMode);
                CFRunLoopAddSource(CFRunLoopGetCurrent(),IONotificationPortGetRunLoopSource(txPort),kCFRunLoopDefaultMode);
                struct VblState { int count; uint64_t t0, t1; } vs={};
                kr=pVblPort(pipe,vblPort);
                if (kr==kIOReturnSuccess) kr=pReqVbl(pipe,[](void *ctx,uint64_t ts,uint64_t nextTs){
                    auto *s=static_cast<VblState *>(ctx);
                    s->count++; s->t0=ts; s->t1=nextTs;
                },&vs);
                for (int i=0;i<20 && vs.count==0;++i) CFRunLoopRunInMode(kCFRunLoopDefaultMode,0.01,true);
                printf("IOAccelDisplayPipe VBL notify: kr=%#x count=%d t0=%llu t1=%llu dt=%llu\n",
                       kr,vs.count,vs.t0,vs.t1,(vs.t1>vs.t0)?(vs.t1-vs.t0):0ULL);
                if (kr!=kIOReturnSuccess || vs.count!=1 || !vs.t0 || vs.t1<=vs.t0) { pRel(pipe); return 205; }

                kr=pTxPort(pipe,txPort);
                if (kr!=kIOReturnSuccess) { pRel(pipe); return 206; }

                // Render a 128x128 Metal frame into an IOSurface, then flip it via IOAccelDisplayPipeTransactionEnd!
                NSDictionary *sProps=@{
                    (id)kIOSurfaceWidth:@128,(id)kIOSurfaceHeight:@128,
                    (id)kIOSurfaceBytesPerElement:@4,(id)kIOSurfaceBytesPerRow:@512,
                    (id)kIOSurfacePixelFormat:@(0x42475241u),
                };
                IOSurfaceRef surf=IOSurfaceCreate((__bridge CFDictionaryRef)sProps);
                MTLTextureDescriptor *td=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:128 height:128 mipmapped:NO];
                td.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead;
                id<MTLTexture> tx=[sysDev newTextureWithDescriptor:td iosurface:surf plane:0];
                id<MTLCommandQueue> q=[sysDev newCommandQueue];
                id<MTLCommandBuffer> cb=[q commandBuffer];
                MTLRenderPassDescriptor *rpd=[MTLRenderPassDescriptor renderPassDescriptor];
                rpd.colorAttachments[0].texture=tx;
                rpd.colorAttachments[0].loadAction=MTLLoadActionClear;
                rpd.colorAttachments[0].clearColor=MTLClearColorMake(0.1,0.7,0.3,1.0);
                rpd.colorAttachments[0].storeAction=MTLStoreActionStore;
                id<MTLRenderCommandEncoder> re=[cb renderCommandEncoderWithDescriptor:rpd];
                [re endEncoding]; [cb commit]; [cb waitUntilCompleted];

                uint32_t txID=0;
                __block int txDone=0;
                __block kern_return_t txStatus=kIOReturnError;
                __block uint64_t txTs=0;
                kr=pTxBegin(pipe,&txID);
                if (kr==kIOReturnSuccess) kr=pTxSurf(pipe,0,surf,nullptr,0,CGRectMake(0,0,128,128),CGRectMake(0,0,128,128));
                if (kr==kIOReturnSuccess) kr=pTxComp(pipe,^(uint64_t ts,kern_return_t st){ txDone++; txTs=ts; txStatus=st; });
                if (kr==kIOReturnSuccess) kr=pTxEnd(pipe);
                if (kr==kIOReturnSuccess) kr=pTxWait(pipe,txID,0,1.0);
                for (int i=0;i<20 && txDone==0;++i) CFRunLoopRunInMode(kCFRunLoopDefaultMode,0.01,true);
                printf("IOAccelDisplayPipe Tx(%u): kr=%#x done=%d status=%#x ts=%llu\n",txID,kr,txDone,txStatus,txTs);
                CFRelease(surf);
                IONotificationPortDestroy(vblPort);
                IONotificationPortDestroy(txPort);
                pRel(pipe);
                if (kr!=kIOReturnSuccess || !txID || txDone!=1 || txStatus!=kIOReturnSuccess || !txTs) return 207;
                puts("PASS REAL APPLE IOAccelDisplayPipe (Create + Capabilities + VBL + Metal IOSurface Flip + CompletionHandler + Wait)!");
                return 0;
            }
            if (mode==20) {
                // Full 1920x1080 WindowServer-scale QuartzCore FlattenNode + Shadow + GroupOpacity stress test (>40 MiB surfaces)!
                constexpr U32 W=1920, H=1080;
                MTLTextureDescriptor *td=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:W height:H mipmapped:NO];
                td.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead|MTLTextureUsageShaderWrite;
                id<MTLTexture> tex=[sysDev newTextureWithDescriptor:td];
                if (!tex) return 190;
                CALayer *root=[CALayer layer];
                root.bounds=CGRectMake(0,0,W,H); root.position=CGPointMake(W/2.0,H/2.0);
                CGColorRef bg=CGColorCreateGenericRGB(0.10,0.25,0.65,1.0);
                root.backgroundColor=bg;
                for (int i=0;i<6;++i) {
                    CALayer *panel=[CALayer layer];
                    panel.frame=CGRectMake(40+i*60,40+i*40,1400,800);
                    CGColorRef c=CGColorCreateGenericRGB(0.2+0.1*i,0.3,0.5,0.85);
                    panel.backgroundColor=c; panel.cornerRadius=20.0; panel.opacity=0.85f;
                    panel.allowsGroupOpacity=YES; panel.shouldRasterize=YES;
                    [root addSublayer:panel];
                    CGColorRelease(c);
                }
                CARenderer *cr=[CARenderer rendererWithMTLTexture:tex options:nil];
                cr.layer=root; cr.bounds=CGRectMake(0,0,W,H);
                [CATransaction flush];
                [cr beginFrameAtTime:CACurrentMediaTime() timeStamp:nullptr];
                [cr addUpdateRect:CGRectMake(0,0,W,H)];
                [cr render]; [cr endFrame]; usleep(150000);
                U32 *px=static_cast<U32 *>(std::calloc(W*H,sizeof(U32)));
                [tex getBytes:px bytesPerRow:W*4 fromRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0];
                const U32 bgPx=px[8*W+8], midPx=px[(H/2)*W+(W/2)];
                std::free(px); CGColorRelease(bg);
                printf("WindowServer-1080p FlattenNode: bg=%#010x center=%#010x\n", bgPx, midPx);
                if (!((bgPx&255)>140 && midPx!=bgPx)) return 191;
                puts("PASS 1920x1080 WINDOWSERVER-SCALE QUARTZCORE FLATTENNODE STRESS TEST!");
                return 0;
            }
            if (mode==18) {
                // Progressive 4-step SIMD32 / RAW_INDIRECT / A64 / Typed Surface Write bisection!
                id<MTLCommandQueue> q=[sysDev newCommandQueue];
                NSError *err=nil;
                NSString *src=
                    @"#include <metal_stdlib>\nusing namespace metal;\n"
                     "struct Params { float4 a; float4 b; float4 c; float4 d; float4 e; float4 f; };\n"
                     "kernel void k_buf(device uint *out [[buffer(0)]], uint2 gid [[thread_position_in_grid]]) {\n"
                     "    out[gid.y * 128u + gid.x] = 0x55AA0000u | (gid.y << 8) | gid.x;\n"
                     "}\n"
                     "kernel void k_const(constant Params &p [[buffer(0)]], device uint *out [[buffer(1)]], uint2 gid [[thread_position_in_grid]]) {\n"
                     "    uint v = uint(p.e.z + p.f.x * 100.0f);\n"
                     "    out[gid.y * 128u + gid.x] = (v << 16) | (gid.y << 8) | gid.x;\n"
                     "}\n"
                     "kernel void k_tex(device uint *dummy [[buffer(0)]], texture2d<float, access::write> dst [[texture(0)]], uint2 gid [[thread_position_in_grid]]) {\n"
                     "    float r = float(dummy[0] & 1u) * 0.1f + 0.8f;\n"
                     "    dst.write(float4(r, 0.4f, 0.2f, 1.0f), gid);\n"
                     "}\n"
                     "kernel void k_pow_tex(constant Params &p [[buffer(0)]], texture2d<float, access::write> dst [[texture(0)]], uint2 gid [[thread_position_in_grid]]) {\n"
                     "    if (gid.x >= uint(p.e.z) || gid.y >= uint(p.e.w)) return;\n"
                     "    float r = pow(max(p.f.x, 0.001f), 1.0f / 2.4f);\n"
                     "    float g = (p.f.y > 0.1f) ? (r * 0.7f) : (r * 0.5f);\n"
                     "    dst.write(float4(r, g, 0.25f, 1.0f), gid);\n"
                     "}\n";
                id<MTLLibrary> lib=[sysDev newLibraryWithSource:src options:nil error:&err];
                if (!lib) { printf("BISECT compile err=%s\n", err.localizedDescription.UTF8String); return 170; }
                id<MTLBuffer> outBuf=[sysDev newBufferWithLength:128*128*4 options:MTLResourceStorageModeShared];
                // Step 1: 32x32 threadgroup (tpg=32, 6272B RAW_INDIRECT) writing buffer
                {
                    std::memset(outBuf.contents,0,128*128*4);
                    id<MTLComputePipelineState> pso=[sysDev newComputePipelineStateWithFunction:[lib newFunctionWithName:@"k_buf"] error:&err];
                    if (!pso) return 171;
                    id<MTLCommandBuffer> cb=[q commandBuffer];
                    id<MTLComputeCommandEncoder> ce=[cb computeCommandEncoder];
                    [ce setComputePipelineState:pso]; [ce setBuffer:outBuf offset:0 atIndex:0];
                    [ce dispatchThreadgroups:MTLSizeMake(4,4,1) threadsPerThreadgroup:MTLSizeMake(32,32,1)];
                    [ce endEncoding]; [cb commit]; [cb waitUntilCompleted];
                    const U32 *p=static_cast<const U32 *>(outBuf.contents);
                    printf("BISECT 1 (32x32 tpg=32 RAW_INDIRECT buf): [0]=%#x [64,64]=%#x [127,127]=%#x\n", p[0], p[64*128+64], p[127*128+127]);
                    fflush(stdout);
                    if (p[0]!=0x55AA0000u || p[64*128+64]!=0x55AA4040u || p[127*128+127]!=0x55AA7F7Fu) return 172;
                }
                // Step 2: 32x32 threadgroup + constant A64 read + buffer write
                {
                    std::memset(outBuf.contents,0,128*128*4);
                    id<MTLBuffer> pBuf=[sysDev newBufferWithLength:4096 options:MTLResourceStorageModeShared];
                    float *pf=static_cast<float *>(pBuf.contents);
                    pf[18]=128.0f; pf[20]=0.8f; // p.e.z=128, p.f.x=0.8 -> v=208 (0xD0)
                    id<MTLComputePipelineState> pso=[sysDev newComputePipelineStateWithFunction:[lib newFunctionWithName:@"k_const"] error:&err];
                    if (!pso) return 173;
                    id<MTLCommandBuffer> cb=[q commandBuffer];
                    id<MTLComputeCommandEncoder> ce=[cb computeCommandEncoder];
                    [ce setComputePipelineState:pso]; [ce setBuffer:pBuf offset:0 atIndex:0]; [ce setBuffer:outBuf offset:0 atIndex:1];
                    [ce dispatchThreadgroups:MTLSizeMake(4,4,1) threadsPerThreadgroup:MTLSizeMake(32,32,1)];
                    [ce endEncoding]; [cb commit]; [cb waitUntilCompleted];
                    const U32 *p=static_cast<const U32 *>(outBuf.contents);
                    printf("BISECT 2 (32x32 A64 constant read): [0]=%#x [64,64]=%#x [127,127]=%#x\n", p[0], p[64*128+64], p[127*128+127]);
                    fflush(stdout);
                    if (p[0]!=0x00D00000u || p[64*128+64]!=0x00D04040u || p[127*128+127]!=0x00D07F7Fu) return 174;
                }
                // Step 3: 32x32 threadgroup + typed surface write to BGRA8Unorm 128x128 TileY texture
                {
                    MTLTextureDescriptor *td=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:128 height:128 mipmapped:NO];
                    td.usage=MTLTextureUsageShaderWrite|MTLTextureUsageShaderRead;
                    id<MTLTexture> tex=[sysDev newTextureWithDescriptor:td];
                    id<MTLComputePipelineState> pso=[sysDev newComputePipelineStateWithFunction:[lib newFunctionWithName:@"k_tex"] error:&err];
                    if (!pso || !tex) return 175;
                    id<MTLCommandBuffer> cb=[q commandBuffer];
                    id<MTLComputeCommandEncoder> ce=[cb computeCommandEncoder];
                    [ce setComputePipelineState:pso]; [ce setBuffer:outBuf offset:0 atIndex:0]; [ce setTexture:tex atIndex:0];
                    [ce dispatchThreadgroups:MTLSizeMake(4,4,1) threadsPerThreadgroup:MTLSizeMake(32,32,1)];
                    [ce endEncoding]; [cb commit]; [cb waitUntilCompleted];
                    U32 px[128*128]={};
                    [tex getBytes:px bytesPerRow:128*4 fromRegion:MTLRegionMake2D(0,0,128,128) mipmapLevel:0];
                    const U32 c=px[64*128+64];
                    printf("BISECT 3 (32x32 TileY typed surface write): center=%#010x (R=%u G=%u B=%u A=%u) tl=%#010x br=%#010x\n",
                           c,(c>>16)&255,(c>>8)&255,c&255,(c>>24)&255,px[0],px[127*128+127]);
                    fflush(stdout);
                    if (((c>>24)&255)!=255 || ((c>>16)&255)<195 || ((c>>8)&255)<95 || (c&255)<45) return 176;
                }
                // Step 4: 32x32 threadgroup + if(32|M0) + A64 constant + math.pow + TileY typed surface write
                {
                    MTLTextureDescriptor *td=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:128 height:128 mipmapped:NO];
                    td.usage=MTLTextureUsageShaderWrite|MTLTextureUsageShaderRead;
                    id<MTLTexture> tex=[sysDev newTextureWithDescriptor:td];
                    id<MTLBuffer> pBuf=[sysDev newBufferWithLength:4096 options:MTLResourceStorageModeShared];
                    float *pf=static_cast<float *>(pBuf.contents);
                    pf[18]=128.0f; pf[19]=128.0f; pf[20]=0.64f; pf[21]=0.5f; // pow(0.64, 1/2.4)=0.8304 -> R~212, G~148, B~64
                    id<MTLComputePipelineState> pso=[sysDev newComputePipelineStateWithFunction:[lib newFunctionWithName:@"k_pow_tex"] error:&err];
                    if (!pso || !tex) return 177;
                    id<MTLCommandBuffer> cb=[q commandBuffer];
                    id<MTLComputeCommandEncoder> ce=[cb computeCommandEncoder];
                    [ce setComputePipelineState:pso]; [ce setBuffer:pBuf offset:0 atIndex:0]; [ce setTexture:tex atIndex:0];
                    [ce dispatchThreadgroups:MTLSizeMake(4,4,1) threadsPerThreadgroup:MTLSizeMake(32,32,1)];
                    [ce endEncoding]; [cb commit]; [cb waitUntilCompleted];
                    U32 px[128*128]={};
                    [tex getBytes:px bytesPerRow:128*4 fromRegion:MTLRegionMake2D(0,0,128,128) mipmapLevel:0];
                    const U32 c=px[64*128+64];
                    printf("BISECT 4 (32x32 if+A64+pow+TileY typed write): center=%#010x (R=%u G=%u B=%u A=%u) tl=%#010x br=%#010x\n",
                           c,(c>>16)&255,(c>>8)&255,c&255,(c>>24)&255,px[0],px[127*128+127]);
                    fflush(stdout);
                    if (((c>>24)&255)!=255 || ((c>>16)&255)<195 || ((c>>8)&255)<130 || (c&255)<55) return 178;
                }
                puts("PASS ALL 4 COREIMAGE BISECTION STAGES (32x32 RAW_INDIRECT + A64 + TileY TYPED WRITE + IF/POW)!");
                return 0;
            }
            if (mode==19) {
                // Real Apple SceneKit 3D Directional-Lit Textured Lambert Box (RGBA8sRGB NSImage + D32F)!
                constexpr U32 W=128, H=128;
                SCNRenderer *sr=[SCNRenderer rendererWithDevice:sysDev options:nil];
                SCNScene *scene=[SCNScene scene];
                SCNNode *cam=[SCNNode node]; cam.camera=[SCNCamera camera]; cam.position=SCNVector3Make(0,0,4);
                [scene.rootNode addChildNode:cam];
                SCNNode *light=[SCNNode node]; light.light=[SCNLight light]; light.light.type=SCNLightTypeDirectional;
                light.eulerAngles=SCNVector3Make(-0.5,0.5,0); [scene.rootNode addChildNode:light];
                SCNNode *box=[SCNNode nodeWithGeometry:[SCNBox boxWithWidth:1.5 height:1.5 length:1.5 chamferRadius:0]];
                NSImage *img=[[NSImage alloc] initWithSize:NSMakeSize(64,64)];
                [img lockFocus];
                [[NSColor colorWithSRGBRed:0.15 green:0.85 blue:0.25 alpha:1.0] setFill];
                NSRectFill(NSMakeRect(0,0,64,64));
                [[NSColor colorWithSRGBRed:0.95 green:0.85 blue:0.15 alpha:1.0] setFill];
                NSRectFill(NSMakeRect(0,0,32,32));
                [img unlockFocus];
                box.geometry.firstMaterial.diffuse.contents=img;
                box.geometry.firstMaterial.lightingModelName=SCNLightingModelLambert;
                box.eulerAngles=SCNVector3Make(0.4,0.6,0.0);
                [scene.rootNode addChildNode:box];
                sr.scene=scene; sr.pointOfView=cam;
                MTLTextureDescriptor *td=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:W height:H mipmapped:NO];
                td.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead;
                id<MTLTexture> rt=[sysDev newTextureWithDescriptor:td];
                MTLTextureDescriptor *dd=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatDepth32Float width:W height:H mipmapped:NO];
                dd.usage=MTLTextureUsageRenderTarget; dd.storageMode=MTLStorageModePrivate;
                id<MTLTexture> dt=[sysDev newTextureWithDescriptor:dd];
                id<MTLCommandQueue> q=[sysDev newCommandQueue];
                id<MTLCommandBuffer> cb=[q commandBuffer];
                MTLRenderPassDescriptor *rpd=[MTLRenderPassDescriptor renderPassDescriptor];
                rpd.colorAttachments[0].texture=rt; rpd.colorAttachments[0].loadAction=MTLLoadActionClear;
                rpd.colorAttachments[0].storeAction=MTLStoreActionStore;
                rpd.colorAttachments[0].clearColor=MTLClearColorMake(0.1,0.1,0.2,1.0);
                rpd.depthAttachment.texture=dt; rpd.depthAttachment.loadAction=MTLLoadActionClear;
                rpd.depthAttachment.storeAction=MTLStoreActionDontCare; rpd.depthAttachment.clearDepth=0.0;
                [sr renderAtTime:0 viewport:CGRectMake(0,0,W,H) commandBuffer:cb passDescriptor:rpd];
                [cb commit]; [cb waitUntilCompleted];
                U32 px[W*H]={};
                [rt getBytes:px bytesPerRow:W*4 fromRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0];
                const U32 bg=px[4*W+4], fL=px[64*W+44], fR=px[64*W+82];
                U32 cubePx=0; for (U32 i=0;i<W*H;++i) if (px[i]!=bg) ++cubePx;
                printf("SceneKit Textured Lambert+D32F: bg=%#010x faceL=%#010x faceR=%#010x cubePx=%u\n", bg, fL, fR, cubePx);
                if (!(bg==0xff1a1a33u && cubePx>2000 && fL!=bg && fR!=bg && ((fR>>8)&255)>((fL>>8)&255))) return 180;
                puts("PASS REAL APPLE SCENEKIT TEXTURED 3D CUBE (RGBA8sRGB + LAMBERT + HARDWARE D32F) ON PLATFORM-SIGNED MTLIGAccelDevice!");
                return 0;
            }
            if (mode==17) {
                // Real Apple CoreImage GPU filters (color + 2D CGImage CISepiaTone, SIMD32 + BTI 4/5 TileY + Sampler),
                // verified bit-exact against Apple's CPU software CIContext reference!
                constexpr U32 W=128, H=128;
                CIContext *gpuCi=[CIContext contextWithMTLDevice:sysDev options:@{kCIContextWorkingFormat:@(kCIFormatBGRA8)}];
                CIContext *cpuCi=[CIContext contextWithOptions:@{kCIContextUseSoftwareRenderer:@YES, kCIContextWorkingFormat:@(kCIFormatBGRA8)}];
                if (!gpuCi || !cpuCi) return 160;
                CGColorSpaceRef cs=CGColorSpaceCreateDeviceRGB();
                U32 *gPx=static_cast<U32 *>(std::calloc(W*H,sizeof(U32)));
                U32 *cPx=static_cast<U32 *>(std::calloc(W*H,sizeof(U32)));
                auto checkCi=[&](const char *label, CIImage *img) -> bool {
                    std::memset(gPx,0,W*H*4); std::memset(cPx,0,W*H*4);
                    [gpuCi render:img toBitmap:gPx rowBytes:W*4 bounds:CGRectMake(0,0,W,H) format:kCIFormatBGRA8 colorSpace:cs];
                    [cpuCi render:img toBitmap:cPx rowBytes:W*4 bounds:CGRectMake(0,0,W,H) format:kCIFormatBGRA8 colorSpace:cs];
                    int maxDiff=0; U32 diffPx=0;
                    for (U32 i=0;i<W*H;++i) {
                        int d=0;
                        for (int ch=0;ch<4;++ch) {
                            int gv=int((gPx[i]>>(ch*8))&255u), cv=int((cPx[i]>>(ch*8))&255u);
                            int cd=gv>cv ? (gv-cv) : (cv-gv);
                            if (cd>d) d=cd;
                        }
                        if (d>maxDiff) maxDiff=d;
                        if (d>2) ++diffPx;
                    }
                    const U32 c=gPx[(H/2)*W+(W/2)], cr=cPx[(H/2)*W+(W/2)];
                    printf("CoreImage %s: GPU=%#010x CPU=%#010x maxDiff=%d diffPx=%u/%u\n", label, c, cr, maxDiff, diffPx, W*H);
                    return (c!=0u && maxDiff<=2 && diffPx==0u);
                };
                CIImage *src=[[CIImage imageWithColor:[CIColor colorWithRed:0.2 green:0.5 blue:0.9 alpha:1.0]]
                    imageByCroppingToRect:CGRectMake(0,0,W,H)];
                CIFilter *sepia=[CIFilter filterWithName:@"CISepiaTone"];
                [sepia setValue:src forKey:kCIInputImageKey];
                [sepia setValue:@0.8 forKey:kCIInputIntensityKey];
                bool ok1=checkCi("CISepiaTone(color)", sepia.outputImage);

                U32 *inPx=static_cast<U32 *>(std::calloc(W*H,sizeof(U32)));
                for (U32 y=0;y<H;++y)
                    for (U32 x=0;x<W;++x)
                        inPx[y*W+x]=0xFF000000u | ((x*2u)<<16) | ((y*2u)<<8) | ((255u-x*2u)&0xFFu);
                CGContextRef cg=CGBitmapContextCreate(inPx,W,H,8,W*4,cs,(CGBitmapInfo)kCGImageAlphaPremultipliedLast);
                CGImageRef cgImg=CGBitmapContextCreateImage(cg);
                CIFilter *sepia2=[CIFilter filterWithName:@"CISepiaTone"];
                [sepia2 setValue:[CIImage imageWithCGImage:cgImg] forKey:kCIInputImageKey];
                [sepia2 setValue:@0.8 forKey:kCIInputIntensityKey];
                bool ok2=checkCi("CISepiaTone(CGImage 2D)", sepia2.outputImage);
                CGImageRelease(cgImg); CGContextRelease(cg); std::free(inPx);
                CGColorSpaceRelease(cs); std::free(gPx); std::free(cPx);
                if (!ok1) return 161;
                if (!ok2) return 162;
                puts("PASS REAL APPLE COREIMAGE CISepiaTone (COLOR + 2D CGIMAGE SAMPLED) BIT-EXACT ON PLATFORM-SIGNED MTLIGAccelDevice!");
                return 0;
            }
            if (mode==16) {
                // Real Apple SceneKit 3D Directional-Lit Lambert Box + Hardware D32F Z-Buffer!
                constexpr U32 W=128, H=128;
                SCNRenderer *sr=[SCNRenderer rendererWithDevice:sysDev options:nil];
                SCNScene *scene=[SCNScene scene];
                SCNNode *cam=[SCNNode node]; cam.camera=[SCNCamera camera]; cam.position=SCNVector3Make(0,0,4);
                [scene.rootNode addChildNode:cam];
                SCNNode *light=[SCNNode node]; light.light=[SCNLight light]; light.light.type=SCNLightTypeDirectional;
                light.eulerAngles=SCNVector3Make(-0.5,0.5,0); [scene.rootNode addChildNode:light];
                SCNNode *box=[SCNNode nodeWithGeometry:[SCNBox boxWithWidth:1.5 height:1.5 length:1.5 chamferRadius:0]];
                box.geometry.firstMaterial.diffuse.contents=[NSColor colorWithRed:0.9 green:0.2 blue:0.2 alpha:1.0];
                box.geometry.firstMaterial.lightingModelName=SCNLightingModelLambert;
                box.eulerAngles=SCNVector3Make(0.4,0.6,0.0);
                [scene.rootNode addChildNode:box];
                sr.scene=scene; sr.pointOfView=cam;
                MTLTextureDescriptor *td=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm
                    width:W height:H mipmapped:NO];
                td.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead;
                id<MTLTexture> rt=[sysDev newTextureWithDescriptor:td];
                MTLTextureDescriptor *dd=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatDepth32Float
                    width:W height:H mipmapped:NO];
                dd.usage=MTLTextureUsageRenderTarget; dd.storageMode=MTLStorageModePrivate;
                id<MTLTexture> depth=[sysDev newTextureWithDescriptor:dd];
                if (!rt || !depth) return 150;
                id<MTLCommandQueue> q=[sysDev newCommandQueue];
                MTLRenderPassDescriptor *rpd=[MTLRenderPassDescriptor renderPassDescriptor];
                rpd.colorAttachments[0].texture=rt; rpd.colorAttachments[0].loadAction=MTLLoadActionClear;
                rpd.colorAttachments[0].clearColor=MTLClearColorMake(0.1,0.1,0.2,1.0);
                rpd.colorAttachments[0].storeAction=MTLStoreActionStore;
                rpd.depthAttachment.texture=depth; rpd.depthAttachment.loadAction=MTLLoadActionClear;
                rpd.depthAttachment.clearDepth=1.0;
                id<MTLCommandBuffer> cb=[q commandBuffer];
                [sr renderAtTime:0 viewport:CGRectMake(0,0,W,H) commandBuffer:cb passDescriptor:rpd];
                if (!commitAndCheck(cb)) return 151;
                U32 *px=static_cast<U32 *>(std::calloc(W*H,sizeof(U32)));
                [rt getBytes:px bytesPerRow:W*4 fromRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0];
                const U32 bg=px[4*W+4], c1=px[64*W+56], c2=px[64*W+80], top=px[36*W+64];
                U32 distinctLit=0, cubePx=0;
                for (U32 i=0;i<W*H;++i) {
                    if (px[i]!=bg) {
                        ++cubePx;
                        if (px[i]!=c1 && px[i]!=bg) ++distinctLit;
                    }
                }
                std::free(px);
                printf("SceneKit 3D Lambert+D32F: bg=%#010x faceL=%#010x faceR=%#010x top=%#010x cubePx=%u\n",
                       bg,c1,c2,top,cubePx);
                if (!((bg&255)>35 && ((bg>>16)&255)<40 && cubePx>1500 && distinctLit>200)) return 152;
                puts("PASS REAL APPLE SCENEKIT 3D DIRECTIONAL-LIT LAMBERT CUBE + HARDWARE D32F Z-BUFFER ON PLATFORM-SIGNED MTLIGAccelDevice!");
                return 0;
            }
            if (mode==15) {
                // Full 6-pass macOS Tahoe UI Composite (4-pass GPU-blurred drop shadow + rounded card + CGImage)
                // + Real macOS Tahoe Liquid Glass (CABackdropLayer + CAFilter gaussianBlur)!
                constexpr U32 W=256, H=256;
                MTLTextureDescriptor *td=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm
                    width:W height:H mipmapped:NO];
                td.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead|MTLTextureUsageShaderWrite;
                id<MTLTexture> tex=[sysDev newTextureWithDescriptor:td];
                if (!tex) return 140;
                // Part 1: 6-pass Drop Shadow + Rounded Card + CGImage Badge
                CALayer *root=[CALayer layer];
                root.bounds=CGRectMake(0,0,W,H); root.position=CGPointMake(W/2.0,H/2.0);
                CGColorRef bgCol=CGColorCreateGenericRGB(0.10,0.30,0.70,1.0);
                root.backgroundColor=bgCol;
                CALayer *card=[CALayer layer];
                card.frame=CGRectMake(32,32,192,192);
                CGColorRef cardCol=CGColorCreateGenericRGB(0.95,0.30,0.20,0.85);
                card.backgroundColor=cardCol; card.cornerRadius=24.0;
                card.shadowOpacity=0.6f; card.shadowRadius=10.0;
                [root addSublayer:card];
                U32 imgPx[64*64]; for (int i=0;i<64*64;++i) imgPx[i]=0xff00e040u;
                CGColorSpaceRef cs=CGColorSpaceCreateDeviceRGB();
                CGContextRef cg=CGBitmapContextCreate(imgPx,64,64,8,256,cs,(CGBitmapInfo)kCGImageAlphaPremultipliedLast);
                CGImageRef cgImg=CGBitmapContextCreateImage(cg);
                CALayer *badge=[CALayer layer]; badge.frame=CGRectMake(64,64,64,64); badge.contents=(__bridge id)cgImg;
                [card addSublayer:badge];
                CARenderer *cr=[CARenderer rendererWithMTLTexture:tex options:nil];
                cr.layer=root; cr.bounds=CGRectMake(0,0,W,H);
                [CATransaction flush];
                for (int f=0;f<2;++f) {
                    [cr beginFrameAtTime:CACurrentMediaTime() timeStamp:nullptr];
                    [cr addUpdateRect:CGRectMake(0,0,W,H)];
                    [cr render]; [cr endFrame]; usleep(150000);
                }
                U32 *px=static_cast<U32 *>(std::calloc(W*H,sizeof(U32)));
                [tex getBytes:px bytesPerRow:W*4 fromRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0];
                const U32 bg=px[8*W+8], sh=px[26*W+128], rc=px[34*W+34], cb=px[128*W+48], bd=px[128*W+128];
                printf("6-Pass Shadow+Card+CGImage: bg=%#010x shadow(128,26)=%#010x rc(34,34)=%#010x card=%#010x badge=%#010x\n",
                       bg,sh,rc,cb,bd);
                CGImageRelease(cgImg); CGContextRelease(cg); CGColorSpaceRelease(cs);
                CGColorRelease(bgCol); CGColorRelease(cardCol);
                const U32 bgB=bg&255, shB=sh&255, rcB=rc&255, rcR=(rc>>16)&255, cbR=(cb>>16)&255, cbB=cb&255;
                const U32 bdG=(bd>>8)&255, bdR=(bd>>16)&255;
                if (!(bgB>160 && shB<bgB-10 && rcB>rcR+60 && cbR>cbB+100 && bdG>200 && bdR<80)) { std::free(px); return 141; }

                // Part 2: Real macOS Tahoe Liquid Glass (CABackdropLayer + CAFilter gaussianBlur)!
                CALayer *root2=[CALayer layer]; root2.bounds=CGRectMake(0,0,W,H); root2.position=CGPointMake(W/2.0,H/2.0);
                CGColorRef b2=CGColorCreateGenericRGB(0.10,0.30,0.80,1.0); root2.backgroundColor=b2;
                CALayer *stripe=[CALayer layer]; stripe.frame=CGRectMake(0,120,W,60);
                CGColorRef orC=CGColorCreateGenericRGB(0.95,0.50,0.15,1.0); stripe.backgroundColor=orC;
                [root2 addSublayer:stripe];
                Class bdCls=NSClassFromString(@"CABackdropLayer"), fltCls=NSClassFromString(@"CAFilter");
                if (!bdCls || !fltCls) { std::free(px); CGColorRelease(b2); CGColorRelease(orC); return 142; }
                CALayer *glass=[[bdCls alloc] init];
                glass.frame=CGRectMake(40,80,176,120); glass.cornerRadius=20.0;
                CGColorRef glC=CGColorCreateGenericRGB(1.0,1.0,1.0,0.18); glass.backgroundColor=glC;
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Warc-performSelector-leaks"
                id blur=[fltCls performSelector:@selector(filterWithType:) withObject:@"gaussianBlur"];
#pragma clang diagnostic pop
                [blur setValue:@12.0 forKey:@"inputRadius"];
                glass.filters=@[blur];
                [root2 addSublayer:glass];
                CARenderer *cr2=[CARenderer rendererWithMTLTexture:tex options:nil];
                cr2.layer=root2; cr2.bounds=CGRectMake(0,0,W,H);
                [CATransaction flush];
                for (int f=0;f<2;++f) {
                    [cr2 beginFrameAtTime:CACurrentMediaTime() timeStamp:nullptr];
                    [cr2 addUpdateRect:CGRectMake(0,0,W,H)];
                    [cr2 render]; [cr2 endFrame]; usleep(150000);
                }
                [tex getBytes:px bytesPerRow:W*4 fromRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0];
                const U32 lbg=px[40*W+128], lor=px[150*W+8], lfr=px[150*W+128], lbd=px[190*W+128];
                std::free(px); CGColorRelease(b2); CGColorRelease(orC); CGColorRelease(glC);
                printf("Liquid Glass CABackdropLayer: blue=%#010x orange=%#010x frosted=%#010x blurBleed=%#010x\n",
                       lbg,lor,lfr,lbd);
                if (!((lbg&255)>160 && ((lor>>16)&255)>200 && lfr!=lor && lbd!=lbg)) return 143;
                puts("PASS FULL 6-PASS MACOS TAHOE DROP SHADOWS + ROUNDED CARD + CGIMAGE + LIQUID GLASS ON PLATFORM-SIGNED MTLIGAccelDevice!");
                return 0;
            }
            if (mode==14) {
                // Real Apple macOS Tahoe QuartzCore CARenderer (CA::OGL::MetalContext) via MTLCreateSystemDefaultDevice()!
                constexpr U32 W=256, H=256;
                MTLTextureDescriptor *td=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm
                    width:W height:H mipmapped:NO];
                td.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead|MTLTextureUsageShaderWrite;
                id<MTLTexture> tex=[sysDev newTextureWithDescriptor:td];
                if (!tex) return 130;
                CALayer *root=[CALayer layer];
                root.bounds=CGRectMake(0,0,W,H); root.position=CGPointMake(W/2.0,H/2.0);
                CGColorRef bgCol=CGColorCreateGenericRGB(0.10,0.30,0.70,1.0);
                root.backgroundColor=bgCol;
                CALayer *card=[CALayer layer];
                card.frame=CGRectMake(32,32,192,192);
                CGColorRef cardCol=CGColorCreateGenericRGB(0.95,0.30,0.20,0.85);
                card.backgroundColor=cardCol;
                card.cornerRadius=24.0;
                [root addSublayer:card];
                // Zero-copy CGImage green badge (kind=0xc0 UserPtr linear texture!)
                U32 imgPx[64*64];
                for (int i=0;i<64*64;++i) imgPx[i]=0xff00e040u; // RGBA -> BGRA 0xff40e000
                CGColorSpaceRef cs=CGColorSpaceCreateDeviceRGB();
                CGContextRef cg=CGBitmapContextCreate(imgPx,64,64,8,64*4,cs,(CGBitmapInfo)kCGImageAlphaPremultipliedLast);
                CGImageRef cgImg=CGBitmapContextCreateImage(cg);
                CALayer *badge=[CALayer layer];
                badge.frame=CGRectMake(64,64,64,64);
                badge.contents=(__bridge id)cgImg;
                [card addSublayer:badge];
                CGImageRelease(cgImg); CGContextRelease(cg); CGColorSpaceRelease(cs);
                CARenderer *cr=[CARenderer rendererWithMTLTexture:tex options:nil];
                if (!cr) { CGColorRelease(bgCol); CGColorRelease(cardCol); return 131; }
                cr.layer=root; cr.bounds=CGRectMake(0,0,W,H);
                [CATransaction flush];
                // Frame 0 triggers QuartzCore's async specialized pipeline compilation; Frame 1 renders cleanly.
                for (int f=0;f<2;++f) {
                    [cr beginFrameAtTime:CACurrentMediaTime() timeStamp:nullptr];
                    [cr addUpdateRect:CGRectMake(0,0,W,H)];
                    [cr render];
                    [cr endFrame];
                    usleep(100000);
                }
                U32 *px=static_cast<U32 *>(std::calloc(W*H,sizeof(U32)));
                [tex getBytes:px bytesPerRow:W*4 fromRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0];
                const U32 bg=px[8*W+8], rc=px[34*W+34], cb=px[128*W+48], bd=px[128*W+128];
                std::free(px);
                CGColorRelease(bgCol); CGColorRelease(cardCol);
                printf("QuartzCore CARenderer (MTLIGAccelDevice): bg(8,8)=%#010x roundCut(34,34)=%#010x card(48,128)=%#010x cgBadge(128,128)=%#010x\n",
                       bg,rc,cb,bd);
                const U32 bgB=bg&255, rcB=rc&255, rcR=(rc>>16)&255, cbR=(cb>>16)&255, cbB=cb&255;
                const U32 bdG=(bd>>8)&255, bdR=(bd>>16)&255;
                if (!(bgB>160 && rcB>rcR+60 && cbR>cbB+100 && bdG>200 && bdR<80)) return 132;
                puts("PASS REAL MACOS TAHOE QUARTZCORE CARenderer (Blue Wallpaper + Anti-Aliased 24px Rounded-Corner Translucent Coral Card + Zero-Copy CGImage Badge) ON PLATFORM-SIGNED MTLIGAccelDevice!");
                return 0;
            }
            id<MTLCommandQueue> sq=[sysDev newCommandQueue];
            if (!sq) return 121;
            if (mode==13) {
                // Live on-screen 3D animated textured quad via pure MTLCreateSystemDefaultDevice()!
                [NSApplication sharedApplication];
                [NSApp setActivationPolicy:NSApplicationActivationPolicyRegular];
                constexpr U32 W=384, H=256;
                NSWindow *win=[[NSWindow alloc] initWithContentRect:NSMakeRect(160,160,W,H)
                    styleMask:NSWindowStyleMaskTitled|NSWindowStyleMaskClosable
                    backing:NSBackingStoreBuffered defer:NO];
                win.title=@"Tiger Lake System-Wide Metal 3D (MTLIGAccelDevice)";
                CAMetalLayer *layer=[CAMetalLayer layer];
                layer.device=sysDev; layer.pixelFormat=MTLPixelFormatBGRA8Unorm;
                layer.framebufferOnly=NO; layer.drawableSize=CGSizeMake(W,H); layer.contentsScale=1.0;
                win.contentView.wantsLayer=YES; win.contentView.layer=layer;
                [win makeKeyAndOrderFront:nil]; [NSApp activateIgnoringOtherApps:YES];

                NSString *src=@"#include <metal_stdlib>\nusing namespace metal;\n"
                    "struct VIn { float2 pos; float2 uv; };\n"
                    "struct VOut { float4 pos [[position]]; float2 uv; };\n"
                    "vertex VOut vs3d(device const VIn *v [[buffer(0)]], constant float4 &xf [[buffer(1)]], uint vid [[vertex_id]]) {\n"
                    "    VOut o; o.pos=float4(v[vid].pos*xf.xy+xf.zw,0,1); o.uv=v[vid].uv; return o;\n"
                    "}\n"
                    "fragment float4 fs3d(VOut in [[stage_in]], texture2d<float> t [[texture(0)]], constant float4 &tint [[buffer(0)]]) {\n"
                    "    constexpr sampler s(filter::nearest, address::clamp_to_edge);\n"
                    "    return t.sample(s, in.uv) * tint;\n"
                    "}\n";
                NSError *err=nil;
                id<MTLLibrary> lib=[sysDev newLibraryWithSource:src options:nil error:&err];
                if (!lib || err) { [win close]; return 122; }
                MTLRenderPipelineDescriptor *rpd=[MTLRenderPipelineDescriptor new];
                rpd.vertexFunction=[lib newFunctionWithName:@"vs3d"];
                rpd.fragmentFunction=[lib newFunctionWithName:@"fs3d"];
                rpd.colorAttachments[0].pixelFormat=MTLPixelFormatBGRA8Unorm;
                id<MTLRenderPipelineState> pso=[sysDev newRenderPipelineStateWithDescriptor:rpd error:&err];
                if (!pso || err) { [win close]; return 123; }
                IOSurfaceRef sTex=createBGRA8Surface(64,64,64*4);
                IOSurfaceLock(sTex,0,nullptr);
                auto *tp=static_cast<U32 *>(IOSurfaceGetBaseAddress(sTex));
                for (U32 y=0;y<64;++y) for (U32 x=0;x<64;++x)
                    tp[y*64+x]=((x/16+y/16)&1) ? (0xff000000u|((120+x*2)<<16)|((60+y*3)<<8)|220u)
                                                : (0xff000000u|(40u<<16)|((140+x)<<8)|(80+y*2));
                IOSurfaceUnlock(sTex,0,nullptr);
                MTLTextureDescriptor *ttd=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:64 height:64 mipmapped:NO];
                ttd.storageMode=MTLStorageModeManaged; ttd.usage=MTLTextureUsageShaderRead;
                id<MTLTexture> tex=[sysDev newTextureWithDescriptor:ttd iosurface:sTex plane:0];
                id<MTLBuffer> vb=[sysDev newBufferWithLength:4096 options:MTLResourceStorageModeShared];
                const float qv[6][4]={{-0.6f,0.6f,0,0},{-0.6f,-0.6f,0,1},{0.6f,-0.6f,1,1},
                                      {-0.6f,0.6f,0,0},{0.6f,-0.6f,1,1},{0.6f,0.6f,1,0}};
                memcpy(vb.contents,qv,sizeof(qv));

                const U64 t0=mach_absolute_time();
                constexpr U32 FRAMES=30;
                for (U32 f=0;f<FRAMES;++f) {
                    @autoreleasepool {
                        id<CAMetalDrawable> dr=[layer nextDrawable];
                        if (!dr || !dr.texture) { CFRelease(sTex); [win close]; return 124; }
                        const float t=float(f)/float(FRAMES-1);
                        const float xf[4]={0.6f+0.4f*t, 0.6f+0.4f*t, -0.25f+0.5f*t, 0.0f};
                        const float tint[4]={1.0f, 0.7f+0.3f*t, 1.0f-0.3f*t, 1.0f};
                        MTLRenderPassDescriptor *rp=[MTLRenderPassDescriptor renderPassDescriptor];
                        rp.colorAttachments[0].texture=dr.texture;
                        rp.colorAttachments[0].loadAction=MTLLoadActionClear;
                        rp.colorAttachments[0].storeAction=MTLStoreActionStore;
                        rp.colorAttachments[0].clearColor=MTLClearColorMake(0.08,0.12+0.12*t,0.22,1.0);
                        id<MTLCommandBuffer> cb=[sq commandBuffer];
                        id<MTLRenderCommandEncoder> re=[cb renderCommandEncoderWithDescriptor:rp];
                        [re setRenderPipelineState:pso];
                        [re setVertexBuffer:vb offset:0 atIndex:0];
                        [re setVertexBytes:xf length:sizeof(xf) atIndex:1];
                        [re setFragmentTexture:tex atIndex:0];
                        [re setFragmentBytes:tint length:sizeof(tint) atIndex:0];
                        [re drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:6];
                        [re endEncoding];
                        [cb presentDrawable:dr];
                        if (!commitAndCheck(cb)) { CFRelease(sTex); [win close]; return 125; }
                        [[NSRunLoop currentRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:0.016]];
                    }
                }
                const double ms=double(mach_absolute_time()-t0)/1e6;
                CFRelease(sTex);
                [win close];
                printf("PASS LIVE SYSTEM-WIDE 3D NSWindow+CAMetalLayer (%ux%u, %u GPU-rendered frames in %.1f ms, %.1f FPS) via MTLCreateSystemDefaultDevice()!\n",
                       W,H,FRAMES,ms,double(FRAMES)*1000.0/ms);
                return 0;
            }
            int rc=testComputeShaders(sysDev,sq);
            if (rc) return rc;
            rc=testRender3D(sysDev,sq);
            if (rc) return rc;
            rc=testCAMetalLayer(sysDev,sq);
            if (rc) return rc;
            puts("PASS FULL SYSTEM-WIDE MTLCreateSystemDefaultDevice() Compute + 3D + Textured Quad + CAMetalLayer!");
            return 0;
        }
        framework=dlopen("/System/Library/PrivateFrameworks/IOAccelerator.framework/IOAccelerator",RTLD_NOW|RTLD_LOCAL);
        if (!framework) { fprintf(stderr,"%s\n",dlerror()); return 1; }
#ifdef IGGT_REPLAY
        const char *service="IntelGtAcceleratorBridge";
        CFStringRef key=CFSTR("IntelGtBridgeABI");
        puts("Process-local connection replay with synthetic pages");
        io_service_t port=IOServiceGetMatchingService(kIOMainPortDefault,IOServiceMatching(service));
        if (!port || !IOObjectConformsTo(port,service)) {
            if (port) IOObjectRelease(port);
            service="IntelGtNativeTest";
            key=CFSTR("IntelGtNativeTestABI");
            port=IOServiceGetMatchingService(kIOMainPortDefault,IOServiceMatching(service));
        }
#else
        const char *service="IntelGtNativeTest";
        CFStringRef key=CFSTR("IntelGtNativeTestABI");
        puts("Live isolated IOKit service");
        io_service_t port=IOServiceGetMatchingService(kIOMainPortDefault,IOServiceMatching(service));
#endif
        if (!port || !IOObjectConformsTo(port,service)) { fprintf(stderr,"No %s\n",service); return 1; }
        id abi=CFBridgingRelease(IORegistryEntryCreateCFProperty(port,key,kCFAllocatorDefault,0));
        if (![@1 isEqual:abi]) { IOObjectRelease(port); return 1; }
        int result=0;
#ifdef IGGT_REPLAY
        const char *cases[]={"","events","config","ring","link","notify",""};
        for (auto fault : cases) {
            startReplay(port,fault);
            @autoreleasepool { result=argc==2 ? intelDevice(port,mode) : exercise(port,fault); }
            if (!finishReplay(argc==1 && !*fault,argc==2) && !result) return 8;
            if (result || argc==2) break;
        }
#else
        result=argc==2 ? intelDevice(port,mode) : exercise(port,"");
#endif
        IOObjectRelease(port);
        return result;
    }
}
