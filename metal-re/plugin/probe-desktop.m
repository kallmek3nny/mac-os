// SPDX-License-Identifier: MIT
// Use a generated desktop-sized pattern. No screen access or saved images.
#import "IntelGtMetalClear.h"
#import <QuartzCore/QuartzCore.h>
#include <dlfcn.h>

static id<MTLDevice> openDevice(const char *path) {
    if (!path) return MTLCreateSystemDefaultDevice();
    void *handle=dlopen(path,RTLD_NOW|RTLD_LOCAL);
    if (!handle) { fprintf(stderr,"%s\n",dlerror()); return nil; }
    id<MTLDevice> (*make)(void)=dlsym(handle,"IGGTCreateOffscreenClearDevice");
    return make ? make() : nil;
}

static uint32_t pixel(unsigned x, unsigned y) {
    return 0xff000000 | ((x*11+y*3)&255) | (((y*7+x*2)&255)<<8) | (((x/7+y/23)&255)<<16);
}

static id<MTLTexture> makeTexture(id<MTLDevice> dev, unsigned w, unsigned h, MTLTextureUsage usage) {
    MTLTextureDescriptor *desc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm
        width:w height:h mipmapped:NO];
    desc.usage=usage;
    desc.storageMode=MTLStorageModeShared;
    return [dev newTextureWithDescriptor:desc];
}

static CALayer *imageLayer(unsigned width, unsigned height, unsigned seed) {
    CGColorSpaceRef space=CGColorSpaceCreateDeviceRGB();
    CGContextRef ctx=CGBitmapContextCreate(NULL,width,height,8,width*4,space,
        (CGBitmapInfo)kCGImageAlphaPremultipliedFirst|kCGBitmapByteOrder32Little);
    CGColorSpaceRelease(space);
    if (!ctx) return nil;
    uint32_t *p=CGBitmapContextGetData(ctx);
    for (unsigned y=0;y<height;++y) for (unsigned x=0;x<width;++x) p[y*width+x]=pixel(x+seed,y);
    CGImageRef image=CGBitmapContextCreateImage(ctx);
    CGContextRelease(ctx);
    if (!image) return nil;
    CALayer *layer=[CALayer layer];
    layer.contents=(__bridge id)image;
    layer.bounds=CGRectMake(0,0,width,height);
    CGImageRelease(image);
    return layer;
}

static int composite(id<MTLDevice> dev) {
    enum { W=1920,H=1080,WW=1280,WH=720,Left=217,Top=139 };
    id<MTLTexture> target=makeTexture(dev,W,H,MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead);
    CALayer *root=imageLayer(W,H,0), *window=imageLayer(WW,WH,71);
    if (!target || !root || !window) return 8;
    root.position=CGPointMake(W/2,H/2);
    window.position=CGPointMake(Left+WW/2,Top+WH/2);
    [root addSublayer:window];
    CARenderer *renderer=[CARenderer rendererWithMTLTexture:target options:nil];
    if (!renderer) return 9;
    renderer.layer=root;
    renderer.bounds=root.bounds;
    [CATransaction flush];
    [renderer beginFrameAtTime:CACurrentMediaTime() timeStamp:NULL];
    [renderer addUpdateRect:root.bounds];
    [renderer render];
    [renderer endFrame];
    NSMutableData *data=[NSMutableData dataWithLength:W*H*4];
    uint32_t *p=data.mutableBytes;
    const double deadline=CACurrentMediaTime()+2;
    do {
        usleep(10000);
        [target getBytes:p bytesPerRow:W*4 fromRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0];
    } while (!p[0] && CACurrentMediaTime()<deadline);
    unsigned bad=0;
    for (unsigned y=0;y<H;++y) for (unsigned x=0;x<W;++x) {
        BOOL inside=x>=Left && x<Left+WW && y>=Top && y<Top+WH;
        // Each CGImage starts at its top row. These macOS layer bounds and
        // CARenderer target use a lower-left origin for the image contents.
        uint32_t expected=inside ? pixel(x-Left+71,WH-1-(y-Top)) : pixel(x,H-1-y);
        if (p[y*W+x]!=expected && !bad++) fprintf(stderr,"CA %u,%u got %#x expected %#x\n",x,y,p[y*W+x],expected);
    }
    printf("QuartzCore %ux%u wallpaper + %ux%u window exact pixels %u/%u\n",W,H,WW,WH,W*H-bad,W*H);
    return bad ? 10 : 0;
}

static int exercise(id<MTLCommandQueue> queue, id<MTLRenderPipelineState> pipeline, unsigned w, unsigned h) {
    id<MTLDevice> dev=queue.device;
    id<MTLTexture> source=makeTexture(dev,w,h,MTLTextureUsageShaderRead);
    id<MTLTexture> target=makeTexture(dev,w,h,MTLTextureUsageRenderTarget);
    id<MTLTexture> badge=makeTexture(dev,2,2,MTLTextureUsageShaderRead);
    if (!source || !target || !badge) {
        fprintf(stderr,"%ux%u allocation failed, source=%d target=%d\n",w,h,!!source,!!target);
        return 3;
    }
    MTLRegion region=MTLRegionMake2D(0,0,w,h);
    NSMutableData *pixels=[NSMutableData dataWithLength:w*h*4];
    uint32_t *p=pixels.mutableBytes;
    for (unsigned y=0;y<h;++y) for (unsigned x=0;x<w;++x) p[y*w+x]=pixel(x,y);
    [source replaceRegion:region mipmapLevel:0 withBytes:p bytesPerRow:w*4];
    const uint32_t solid[]={0xff003377,0xff003377,0xff003377,0xff003377};
    [badge replaceRegion:MTLRegionMake2D(0,0,2,2) mipmapLevel:0 withBytes:solid bytesPerRow:8];
    const IGGTRenderUniforms3D identity={{1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1}};
    for (unsigned step=0;step<4;++step) @autoreleasepool {
        // The second command loads the previous frame, mirrors a clipped region
        // using linear filtering, then draws an overlay across both tile seams.
        // A subsequent repeat-addressed draw must fail without publishing color.
        MTLSamplerDescriptor *sd=[MTLSamplerDescriptor new];
        sd.minFilter=sd.magFilter=step==1 ? MTLSamplerMinMagFilterLinear : MTLSamplerMinMagFilterNearest;
        if (step==2) sd.sAddressMode=sd.tAddressMode=MTLSamplerAddressModeRepeat;
        id<MTLSamplerState> sampler=[dev newSamplerStateWithDescriptor:sd];
        if (!sampler) return 4;
        IGGTRenderVertex3D quad[]={
            {{-1,-1,0,1},{0,1,0,1}}, {{1,-1,0,1},{1,1,0,1}},
            {{-1, 1,0,1},{0,0,0,1}}, {{1, 1,0,1},{1,0,0,1}}
        };
        if (step==1) for (unsigned i=0;i<4;++i) quad[i].attr0[0]=1-quad[i].attr0[0];
        MTLRenderPassDescriptor *pass=[MTLRenderPassDescriptor renderPassDescriptor];
        pass.colorAttachments[0].texture=target;
        pass.colorAttachments[0].loadAction=step==1 ? MTLLoadActionLoad : MTLLoadActionClear;
        pass.colorAttachments[0].storeAction=MTLStoreActionStore;
        id<MTLCommandBuffer> cmd=[queue commandBuffer];
        id<MTLRenderCommandEncoder> enc=[cmd renderCommandEncoderWithDescriptor:pass];
        if (!enc) return 5;
        [enc setRenderPipelineState:pipeline];
        [enc setFragmentSamplerState:sampler atIndex:0];
        [enc setVertexBytes:quad length:sizeof(quad) atIndex:0];
        [enc setVertexBytes:&identity length:sizeof(identity) atIndex:1];
        if (step==1) [enc setScissorRect:(MTLScissorRect){13,7,w-32,h-20}];
        [enc setFragmentTexture:source atIndex:0];
        [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4];
        if (step==1) {
            [enc setFragmentTexture:badge atIndex:0];
            [enc setScissorRect:(MTLScissorRect){w/2-29,h/2-25,55,49}];
            [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4];
        }
        [enc endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (step==2 ? (cmd.status!=MTLCommandBufferStatusError || !cmd.error) :
            (cmd.status!=MTLCommandBufferStatusCompleted || cmd.error)) {
            fprintf(stderr,"step %u status %lu error %s\n",step,(unsigned long)cmd.status,
                    cmd.error.localizedDescription.UTF8String ?: "none");
            return 6;
        }
        memset(p,0,pixels.length);
        [target getBytes:p bytesPerRow:4*w fromRegion:region mipmapLevel:0];
        unsigned bad=0;
        for (unsigned y=0;y<h;++y) for (unsigned x=0;x<w;++x) {
            BOOL clipped=(step==1 || step==2) && x>=13 && x<w-19 && y>=7 && y<h-13;
            BOOL overlay=clipped && x>=w/2-29 && x<w/2+26 && y>=h/2-25 && y<h/2+24;
            uint32_t expected=overlay ? solid[0] : pixel(clipped ? w-1-x : x,y);
            if (p[y*w+x]!=expected && !bad++) fprintf(stderr,"%u,%u got %#x expected %#x\n",x,y,p[y*w+x],expected);
        }
        printf("%ux%u step %u exact pixels %u/%u\n",w,h,step,w*h-bad,w*h);
        if (bad) return 7;
    }
    return 0;
}

int main(int argc, const char **argv) {
    @autoreleasepool {
        setbuf(stdout,NULL);
        if (argc>2) return 64;
        id<MTLDevice> dev=openDevice(argc==2 ? argv[1] : NULL);
        if (![dev.name containsString:@"IntelGt"]) return 1;
        id<MTLCommandQueue> queue=[dev newCommandQueue];
        NSError *error=nil;
        id<MTLLibrary> library=[dev newLibraryWithSource:IGGT_METAL_RENDER_3D_SOURCE options:nil error:&error];
        MTLRenderPipelineDescriptor *pd=[MTLRenderPipelineDescriptor new];
        pd.vertexFunction=[library newFunctionWithName:@"iggt_render3d_vertex_main"];
        pd.fragmentFunction=[library newFunctionWithName:@"iggt_render3d_texture_fragment_main"];
        pd.colorAttachments[0].pixelFormat=MTLPixelFormatBGRA8Unorm;
        id<MTLRenderPipelineState> pipeline=[dev newRenderPipelineStateWithDescriptor:pd error:&error];
        if (!queue || !pipeline) return 2;
        return exercise(queue,pipeline,1920,1080) ?: exercise(queue,pipeline,1365,767) ?:
               exercise(queue,pipeline,1024,1024) ?: composite(dev);
    }
}
