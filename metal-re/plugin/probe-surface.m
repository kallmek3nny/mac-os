// SPDX-License-Identifier: MIT
// A producer and a consumer exchange synthetic pixels via a padded IOSurface.
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#import <IOSurface/IOSurface.h>
#import <CoreVideo/CoreVideo.h>
#import "IntelGtMetalClear.h"
#include <dlfcn.h>
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>
extern char **environ;

enum { W=37, H=19, Pitch=192 };
static const uint32_t initial=0xff13385a, changed=0xff718293, patchPixel=0xff29ba07;

static id<MTLDevice> deviceForTest(const char *image) {
    if (!image) return MTLCreateSystemDefaultDevice();
    void *handle=dlopen(image,RTLD_NOW|RTLD_LOCAL);
    if (!handle) { fprintf(stderr,"%s\n",dlerror()); return nil; }
    id<MTLDevice> (*makeDevice)(void)=dlsym(handle,"IGGTCreateOffscreenClearDevice");
    return makeDevice ? makeDevice() : nil;
}

static id<MTLTexture> texture(id<MTLDevice> dev, IOSurfaceRef surface) {
    MTLTextureDescriptor *desc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm
                                                                                width:W height:H mipmapped:NO];
    desc.usage=MTLTextureUsageShaderRead|MTLTextureUsageRenderTarget;
    desc.storageMode=MTLStorageModeShared;
    return [dev newTextureWithDescriptor:desc iosurface:surface plane:0];
}

static int consume(IOSurfaceRef surface, id<MTLDevice> dev) {
    id<MTLTexture> t=texture(dev,surface);
    if (!t) return 3;
    uint32_t px=0;
    [t getBytes:&px bytesPerRow:4 fromRegion:MTLRegionMake2D(5,4,1,1) mipmapLevel:0];
    printf("consumer pid=%d first read=%#x expected=%#x\n",getpid(),px,initial);
    if (px!=initial) return 4;
    [t replaceRegion:MTLRegionMake2D(5,4,1,1) mipmapLevel:0 withBytes:&changed bytesPerRow:4];
    return 0;
}

static int roundTrip(const char *exe, const char *image, id<MTLDevice> dev) {
    // Only this synthetic test surface is global, to allow an unrelated exec to open it by ID.
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
    NSDictionary *opts=@{(id)kIOSurfaceWidth:@(W),(id)kIOSurfaceHeight:@(H),(id)kIOSurfaceBytesPerElement:@4,
        (id)kIOSurfaceBytesPerRow:@(Pitch),(id)kIOSurfacePixelFormat:@((uint32_t)'BGRA'),(id)kIOSurfaceIsGlobal:@YES};
#pragma clang diagnostic pop
    IOSurfaceRef s=IOSurfaceCreate((__bridge CFDictionaryRef)opts);
    if (!s || IOSurfaceGetBytesPerRow(s)!=Pitch || IOSurfaceLock(s,0,NULL)) return 5;
    uint8_t *base=IOSurfaceGetBaseAddress(s);
    memset(base,0xcd,H*Pitch);
    for (int y=0;y<H;++y) for (int x=0;x<W;++x) ((uint32_t *)(base+y*Pitch))[x]=initial;
    IOSurfaceUnlock(s,0,NULL);
    id<MTLTexture> t=texture(dev,s);
    if (!t) return 6;
    // Populate the producer's cache before the other process writes. A one-time
    // import at construction would otherwise look like coherent shared data.
    uint32_t px=0;
    [t getBytes:&px bytesPerRow:4 fromRegion:MTLRegionMake2D(5,4,1,1) mipmapLevel:0];
    if (px!=initial) return 17;
    char number[32];
    snprintf(number,sizeof(number),"%u",IOSurfaceGetID(s));
    char *args[]={(char *)exe,"--consume",number,(char *)image,NULL};
    pid_t pid=0;
    int result=0;
    if (posix_spawn(&pid,exe,NULL,NULL,args,environ) || waitpid(pid,&result,0)!=pid || !WIFEXITED(result)) return 7;
    if (WEXITSTATUS(result)) return WEXITSTATUS(result);
    px=0;
    [t getBytes:&px bytesPerRow:4 fromRegion:MTLRegionMake2D(5,4,1,1) mipmapLevel:0];
    if (px!=changed) return 8;
    [t replaceRegion:MTLRegionMake2D(6,4,1,1) mipmapLevel:0 withBytes:&patchPixel bytesPerRow:4];
    if (IOSurfaceLock(s,kIOSurfaceLockReadOnly,NULL)) return 9;
    base=IOSurfaceGetBaseAddress(s);
    int errors=0;
    for (int y=0;y<H;++y) {
        for (int x=0;x<W;++x) {
            uint32_t expected=(y==4 && x==5) ? changed : (y==4 && x==6) ? patchPixel : initial;
            errors+=((uint32_t *)(base+y*Pitch))[x]!=expected;
        }
        for (int i=4*W;i<Pitch;++i) errors+=base[y*Pitch+i]!=0xcd;
    }
    IOSurfaceUnlock(s,kIOSurfaceLockReadOnly,NULL);
    CFRelease(s);
    printf("producer pid=%d pixels=%d padding=%d errors=%d\n",getpid(),W*H,(Pitch-4*W)*H,errors);
    return errors ? 10 : 0;
}

static int linearViews(id<MTLDevice> dev, MTLPixelFormat format) {
    enum { Offset=256, Length=Offset+(H-1)*Pitch+W*4 };
    id<MTLBuffer> backing=[dev newBufferWithLength:Length options:MTLResourceStorageModeShared];
    id<MTLBuffer> shortBuffer=[dev newBufferWithLength:Length-1 options:MTLResourceStorageModeShared];
    if (!backing || !shortBuffer) return 20;
    uint8_t *base=backing.contents;
    memset(base,0xcd,Length);
    MTLTextureDescriptor *desc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:format
                                                    width:W height:H mipmapped:NO];
    desc.usage=MTLTextureUsageShaderRead|MTLTextureUsageRenderTarget|MTLTextureUsagePixelFormatView;
    desc.storageMode=MTLStorageModeShared;
    if ([shortBuffer newTextureWithDescriptor:desc offset:Offset bytesPerRow:Pitch] ||
        [backing newTextureWithDescriptor:desc offset:Offset bytesPerRow:128] ||
        [backing newTextureWithDescriptor:desc offset:Offset+1 bytesPerRow:Pitch] ||
        [backing newTextureWithDescriptor:desc offset:Offset bytesPerRow:NSUIntegerMax-63]) return 21;
    id<MTLTexture> parent=[backing newTextureWithDescriptor:desc offset:Offset bytesPerRow:Pitch];
    if (parent.buffer!=backing || parent.bufferBytesPerRow!=Pitch || parent.bufferOffset!=Offset) return 22;
    const BOOL rgba=format==MTLPixelFormatRGBA8Unorm;
    MTLTextureViewDescriptor *vd=[MTLTextureViewDescriptor new];
    vd.pixelFormat=rgba ? MTLPixelFormatRGBA8Unorm_sRGB : MTLPixelFormatBGRA8Unorm_sRGB;
    id<MTLTexture> srgb=[parent newTextureViewWithDescriptor:vd];
    id<MTLTexture> view=[srgb newTextureViewWithPixelFormat:format];
    if (srgb.parentTexture!=parent || srgb.pixelFormat!=vd.pixelFormat || view.parentTexture!=srgb ||
        [parent newTextureViewWithPixelFormat:MTLPixelFormatR8Unorm] ||
        [parent newTextureViewWithPixelFormat:format textureType:MTLTextureType2D
                                       levels:NSMakeRange(0,2) slices:NSMakeRange(0,1)]) return 23;
    MTLRegion last=MTLRegionMake2D(W-1,H-1,1,1);
    uint32_t read=0;
    [parent replaceRegion:last mipmapLevel:0 withBytes:&initial bytesPerRow:4];
    [view getBytes:&read bytesPerRow:4 fromRegion:last mipmapLevel:0];
    if (read!=initial || memcmp(base+Length-4,&initial,4)) return 24;
    memcpy(base+Length-4,&changed,4);
    [srgb getBytes:&read bytesPerRow:4 fromRegion:last mipmapLevel:0];
    if (read!=changed) return 25;
    id<MTLTexture> plain=[dev newTextureWithDescriptor:desc];
    id<MTLTexture> twin=[plain newTextureViewWithPixelFormat:format];
    [twin replaceRegion:last mipmapLevel:0 withBytes:&patchPixel bytesPerRow:4];
    [plain getBytes:&read bytesPerRow:4 fromRegion:last mipmapLevel:0];
    if (read!=patchPixel) return 26;

    NSError *error=nil;
    id<MTLLibrary> lib=[dev newLibraryWithSource:IGGT_METAL_RENDER_3D_SOURCE options:nil error:&error];
    MTLRenderPipelineDescriptor *pd=[MTLRenderPipelineDescriptor new];
    pd.vertexFunction=[lib newFunctionWithName:@"iggt_render3d_vertex_main"];
    pd.fragmentFunction=[lib newFunctionWithName:@"iggt_render3d_color_fragment_main"];
    pd.colorAttachments[0].pixelFormat=format;
    id<MTLRenderPipelineState> pipeline=[dev newRenderPipelineStateWithDescriptor:pd error:&error];
    id<MTLCommandQueue> queue=[dev newCommandQueue];
    if (!pipeline || !queue) return 27;
    MTLRenderPassDescriptor *pass=[MTLRenderPassDescriptor renderPassDescriptor];
    pass.colorAttachments[0].texture=view;
    pass.colorAttachments[0].loadAction=MTLLoadActionLoad;
    pass.colorAttachments[0].storeAction=MTLStoreActionStore;
    id<MTLCommandBuffer> command=[queue commandBuffer];
    id<MTLRenderCommandEncoder> enc=[command renderCommandEncoderWithDescriptor:pass];
    if (!enc) return 28;
    IGGTRenderVertex3D quad[4]={};
    for (unsigned i=0;i<4;++i) {
        quad[i].position[0]=(i&1) ? 1 : -1;
        quad[i].position[1]=(i&2) ? 1 : -1;
        quad[i].position[3]=quad[i].attr0[0]=quad[i].attr0[3]=1;
    }
    [enc setRenderPipelineState:pipeline];
    [enc setVertexBytes:quad length:sizeof(quad) atIndex:0];
    [enc setScissorRect:(MTLScissorRect){0,0,W-1,H}];
    [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4];
    [enc endEncoding];
    [command commit];
    [command waitUntilCompleted];
    if (command.status!=MTLCommandBufferStatusCompleted || command.error) return 29;
    uint32_t pixels[H][W]={};
    [parent getBytes:pixels bytesPerRow:W*4 fromRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0];
    const uint32_t red=rgba ? 0xff0000ff : 0xffff0000;
    for (unsigned i=0;i<Offset;++i) if (base[i]!=0xcd) return 30;
    for (unsigned y=0;y<H;++y) {
        const uint8_t *row=base+Offset+y*Pitch;
        for (unsigned x=0;x<W;++x) {
            uint32_t expected=x<W-1 ? red : y==H-1 ? changed : 0xcdcdcdcd;
            if (pixels[y][x]!=expected || memcmp(row+x*4,&expected,4)) return 31;
        }
        if (y<H-1) for (unsigned b=W*4;b<Pitch;++b) if (row[b]!=0xcd) return 32;
    }
    printf("%s nested views, backing buffer and scissored draw: %u pixels and %u guard bytes exact\n",
           rgba ? "RGBA" : "BGRA",W*H,Length-W*H*4);
    return 0;
}

static int planar(id<MTLDevice> dev) {
    CVPixelBufferRef pb=NULL;
    NSDictionary *attrs=@{(id)kCVPixelBufferIOSurfacePropertiesKey:@{},(id)kCVPixelBufferMetalCompatibilityKey:@YES};
    if (CVPixelBufferCreate(NULL,64,32,kCVPixelFormatType_420YpCbCr8BiPlanarVideoRange,
                            (__bridge CFDictionaryRef)attrs,&pb)) return 11;
    IOSurfaceRef s=CVPixelBufferGetIOSurface(pb);
    if (!s || IOSurfaceGetPlaneCount(s)!=2 || CVPixelBufferLockBaseAddress(pb,0)) return 12;
    memset(CVPixelBufferGetBaseAddressOfPlane(pb,0),0x46,CVPixelBufferGetBytesPerRowOfPlane(pb,0)*32);
    memset(CVPixelBufferGetBaseAddressOfPlane(pb,1),0x75,CVPixelBufferGetBytesPerRowOfPlane(pb,1)*16);
    CVPixelBufferUnlockBaseAddress(pb,0);
    for (size_t p=0;p<2;++p) {
        MTLTextureDescriptor *desc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:p ? MTLPixelFormatRG8Unorm : MTLPixelFormatR8Unorm
                                                 width:64>>p height:32>>p mipmapped:NO];
        desc.usage=MTLTextureUsageShaderRead;
        id<MTLTexture> t=[dev newTextureWithDescriptor:desc iosurface:s plane:p];
        if (!t || t.iosurfacePlane!=p || [dev newTextureWithDescriptor:desc iosurface:s plane:1-p]) return 13;
        uint8_t bytes[4]={0,0,0xaa,0xaa};
        MTLRegion region=MTLRegionMake2D(t.width-1,t.height-1,1,1);
        [t getBytes:bytes bytesPerRow:p+1 fromRegion:region mipmapLevel:0];
        if (bytes[0]!=(p ? 0x75 : 0x46) || bytes[1]!=(p ? 0x75 : 0) || bytes[2]!=0xaa) return 14;
        bytes[0]=0x81; bytes[1]=0x29;
        [t replaceRegion:region mipmapLevel:0 withBytes:bytes bytesPerRow:p+1];
    }
    if (CVPixelBufferLockBaseAddress(pb,kCVPixelBufferLock_ReadOnly)) return 15;
    const uint8_t *y=CVPixelBufferGetBaseAddressOfPlane(pb,0), *uv=CVPixelBufferGetBaseAddressOfPlane(pb,1);
    size_t yo=31*CVPixelBufferGetBytesPerRowOfPlane(pb,0)+63, uvo=15*CVPixelBufferGetBytesPerRowOfPlane(pb,1)+62;
    int ok=y[yo]==0x81 && uv[uvo]==0x81 && uv[uvo+1]==0x29 && y[0]==0x46 && uv[0]==0x75;
    CVPixelBufferUnlockBaseAddress(pb,kCVPixelBufferLock_ReadOnly);
    CVMetalTextureCacheRef cache=NULL;
    if (CVMetalTextureCacheCreate(NULL,NULL,dev,NULL,&cache)) return 18;
    for (size_t p=0;p<2;++p) {
        CVMetalTextureRef wrapped=NULL;
        CVReturn result=CVMetalTextureCacheCreateTextureFromImage(NULL,cache,pb,NULL,
            p ? MTLPixelFormatRG8Unorm : MTLPixelFormatR8Unorm,64>>p,32>>p,p,&wrapped);
        if (result || !wrapped) { fprintf(stderr,"CVMetalTextureCache plane %zu result=%d\n",p,result); return 19; }
        id<MTLTexture> cached=CVMetalTextureGetTexture(wrapped);
        uint8_t bytes[2]={};
        [cached getBytes:bytes bytesPerRow:p+1 fromRegion:MTLRegionMake2D(cached.width-1,cached.height-1,1,1) mipmapLevel:0];
        ok=ok && cached.iosurfacePlane==p && bytes[0]==0x81 && (!p || bytes[1]==0x29);
        CFRelease(wrapped);
    }
    CFRelease(cache);
    CVPixelBufferRelease(pb);
    printf("CoreVideo NV12 luma and chroma planes correct=%d\n",ok);
    return ok ? 0 : 16;
}

int main(int argc, const char **argv) {
    @autoreleasepool {
        if (argc>=3 && !strcmp(argv[1],"--consume")) {
            IOSurfaceRef s=IOSurfaceLookup((IOSurfaceID)strtoul(argv[2],NULL,10));
            if (!s) return 2;
            int result=consume(s,deviceForTest(argc>3 ? argv[3] : NULL));
            CFRelease(s);
            return result;
        }
        const char *image=argc>1 ? argv[1] : NULL;
        id<MTLDevice> dev=deviceForTest(image);
        if (!dev) return 1;
        int interprocess=roundTrip(argv[0],image,dev), planes=planar(dev);
        printf("%s shared surface exchange=%d CoreVideo=%d\n",image ? "explicit plugin" : "system Metal",interprocess,planes);
        if (interprocess || planes) return interprocess ? interprocess : planes;
        int result=linearViews(dev,MTLPixelFormatBGRA8Unorm);
        return result ? result : linearViews(dev,MTLPixelFormatRGBA8Unorm);
    }
}
