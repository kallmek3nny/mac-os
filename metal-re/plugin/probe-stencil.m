// SPDX-License-Identifier: MIT
// Compare the installed plugin with an explicit build using the same Metal API.
#import <Foundation/Foundation.h>
#import "IntelGtMetalClear.h"
#include <dlfcn.h>

enum { W=64, H=48 };

static id<MTLDevice> openDevice(const char *image) {
    if (!image) return MTLCreateSystemDefaultDevice();
    void *handle=dlopen(image,RTLD_NOW|RTLD_LOCAL);
    if (!handle) { fprintf(stderr,"%s\n",dlerror()); return nil; }
    id<MTLDevice> (*make)(void)=dlsym(handle,"IGGTCreateOffscreenClearDevice");
    return make ? make() : nil;
}

static id<MTLTexture> texture(id<MTLDevice> device, MTLPixelFormat fmt) {
    MTLTextureDescriptor *desc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:fmt
        width:W height:H mipmapped:NO];
    desc.usage=MTLTextureUsageRenderTarget;
    desc.storageMode=fmt==MTLPixelFormatStencil8 ? MTLStorageModePrivate : MTLStorageModeShared;
    return [device newTextureWithDescriptor:desc];
}

static id<MTLDepthStencilState> stencil(id<MTLDevice> device, MTLCompareFunction cmp, MTLStencilOperation op) {
    MTLStencilDescriptor *face=[MTLStencilDescriptor new];
    face.stencilCompareFunction=cmp;
    face.depthStencilPassOperation=op;
    MTLDepthStencilDescriptor *ds=[MTLDepthStencilDescriptor new];
    ds.frontFaceStencil=face;
    ds.backFaceStencil=face;
    return [device newDepthStencilStateWithDescriptor:ds];
}

static void quad(id<MTLRenderCommandEncoder> enc, float scale, BOOL blue) {
    IGGTRenderVertex3D vertices[4]={
        {{-1,-1,0.75f,1},{0,1,0,1}}, {{1,-1,0.75f,1},{0,1,0,1}},
        {{-1, 1,0.75f,1},{0,1,0,1}}, {{1, 1,0.75f,1},{0,1,0,1}}
    };
    if (blue) for (int i=0;i<4;++i) {
        vertices[i].attr0[1]=0;
        vertices[i].attr0[2]=1;
    }
    const IGGTRenderUniforms3D transform={{scale,0,0,0, 0,scale,0,0, 0,0,1,0, 0,0,0,1}};
    [enc setVertexBytes:vertices length:sizeof(vertices) atIndex:0];
    [enc setVertexBytes:&transform length:sizeof(transform) atIndex:1];
    [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4];
}

static int run(id<MTLDevice> device, BOOL inverse) {
    NSError *error=nil;
    id<MTLTexture> color=texture(device,MTLPixelFormatBGRA8Unorm);
    id<MTLTexture> mask=texture(device,MTLPixelFormatStencil8);
    id<MTLLibrary> lib=[device newLibraryWithSource:IGGT_METAL_RENDER_3D_SOURCE options:nil error:&error];
    MTLRenderPipelineDescriptor *pd=[MTLRenderPipelineDescriptor new];
    pd.vertexFunction=[lib newFunctionWithName:@"iggt_render3d_vertex_main"];
    pd.fragmentFunction=[lib newFunctionWithName:@"iggt_render3d_color_fragment_main"];
    pd.colorAttachments[0].pixelFormat=MTLPixelFormatBGRA8Unorm;
    if (!color || !mask || ![device newRenderPipelineStateWithDescriptor:pd error:&error]) {
        fprintf(stderr,"Texture or baseline pipeline failed: %s\n",error.localizedDescription.UTF8String ?: "unknown");
        return 2;
    }
    pd.stencilAttachmentPixelFormat=MTLPixelFormatStencil8;
    id<MTLRenderPipelineState> paint=[device newRenderPipelineStateWithDescriptor:pd error:&error];
    pd.colorAttachments[0].writeMask=MTLColorWriteMaskNone;
    id<MTLRenderPipelineState> write=[device newRenderPipelineStateWithDescriptor:pd error:&error];
    id<MTLDepthStencilState> replace=stencil(device,MTLCompareFunctionAlways,MTLStencilOperationReplace);
    id<MTLDepthStencilState> test=stencil(device,inverse ? MTLCompareFunctionNotEqual : MTLCompareFunctionEqual,
                                        MTLStencilOperationKeep);
    MTLRenderPassDescriptor *pass=[MTLRenderPassDescriptor renderPassDescriptor];
    pass.colorAttachments[0].texture=color;
    pass.colorAttachments[0].loadAction=MTLLoadActionClear;
    pass.colorAttachments[0].clearColor=MTLClearColorMake(1,0,0,1);
    pass.colorAttachments[0].storeAction=MTLStoreActionStore;
    pass.stencilAttachment.texture=mask;
    pass.stencilAttachment.loadAction=MTLLoadActionClear;
    pass.stencilAttachment.clearStencil=3;
    pass.stencilAttachment.storeAction=MTLStoreActionDontCare;
    id<MTLCommandQueue> queue=[device newCommandQueue];
    id<MTLCommandBuffer> cmd=[queue commandBuffer];
    if (!cmd) return 3;
    id<MTLRenderCommandEncoder> enc=[cmd renderCommandEncoderWithDescriptor:pass];
    printf("Stencil8 texture=1 colorPipeline=1 maskPipeline=%d paintPipeline=%d replace=%d test=%d encoder=%d\n",
        write!=nil,paint!=nil,replace!=nil,test!=nil,enc!=nil);
    if (!write || !paint || !replace || !test || !enc) {
        [enc endEncoding];
        fprintf(stderr,"%s\n",(error ?: cmd.error).localizedDescription.UTF8String ?: "Stencil unavailable");
        return 4;
    }
    [enc setRenderPipelineState:write];
    [enc setDepthStencilState:replace];
    [enc setStencilReferenceValue:197];
    quad(enc,0.5f,NO);
    [enc setRenderPipelineState:paint];
    [enc setDepthStencilState:test];
    [enc setStencilFrontReferenceValue:197 backReferenceValue:197];
    quad(enc,1.0f,NO);
    [enc endEncoding];
    [cmd commit];
    [cmd waitUntilCompleted];
    if (cmd.status!=MTLCommandBufferStatusCompleted) {
        fprintf(stderr,"Render failed: %s\n",cmd.error.localizedDescription.UTF8String ?: "unknown");
        return 5;
    }
    uint32_t pixels[H][W]={};
    [color getBytes:pixels bytesPerRow:4*W fromRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0];
    int bad=0;
    for (int y=0;y<H;++y) for (int x=0;x<W;++x) {
        BOOL inside=x>=W/4 && x<3*W/4 && y>=H/4 && y<3*H/4;
        bad+=pixels[y][x]!=((inside!=inverse) ? 0xff00ff00u : 0xffff0000u);
    }
    printf("%s center=%#x corner=%#x exact=%d/%d\n",inverse ? "NotEqual" : "Equal",
           pixels[H/2][W/2],pixels[0][0],W*H-bad,W*H);
    if (bad) return 6;

    // Reuse the same queue and textures. Neither old stencil value (3,197)
    // matches 71. Paint across both old regions and retain both colors outside.
    pass.colorAttachments[0].loadAction=MTLLoadActionLoad;
    pass.stencilAttachment.clearStencil=71;
    id<MTLDepthStencilState> equal=stencil(device,MTLCompareFunctionEqual,MTLStencilOperationKeep);
    cmd=[queue commandBuffer];
    enc=[cmd renderCommandEncoderWithDescriptor:pass];
    if (!enc || !equal) return 7;
    [enc setRenderPipelineState:paint];
    [enc setDepthStencilState:equal];
    [enc setStencilReferenceValue:71];
    [enc setScissorRect:(MTLScissorRect){7,0,19,H}];
    quad(enc,1.0f,YES);
    [enc endEncoding];
    [cmd commit];
    [cmd waitUntilCompleted];
    if (cmd.status!=MTLCommandBufferStatusCompleted) {
        fprintf(stderr,"Color load failed: %s\n",cmd.error.localizedDescription.UTF8String ?: "unknown");
        return 8;
    }
    uint32_t loaded[H][W]={};
    [color getBytes:loaded bytesPerRow:4*W fromRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0];
    int stale=0, changed=0;
    for (int y=0;y<H;++y) for (int x=0;x<W;++x) {
        if (x>=7 && x<26) stale+=loaded[y][x]!=0xff0000ffu;
        else changed+=loaded[y][x]!=pixels[y][x];
    }
    printf("Load color + clear stencil: stripe errors=%d preserved errors=%d exact=%d/%d\n",
           stale,changed,W*H-stale-changed,W*H);
    return stale || changed ? 9 : 0;
}

int main(int argc, const char **argv) {
    @autoreleasepool {
        if (argc>2) return 64;
        id<MTLDevice> device=openDevice(argc==2 ? argv[1] : NULL);
        if (!device) return 1;
        printf("%s %s\n",argc==2 ? "explicit" : "system",device.name.UTF8String);
        int result=run(device,NO);
        return result ?: run(device,YES);
    }
}
