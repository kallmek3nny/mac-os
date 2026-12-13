// SPDX-License-Identifier: MIT
// Replay the indexed solid plane captured from NSHostingView.drawingGroup().
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <dlfcn.h>

static id<MTLTexture> target(id<MTLDevice> device, MTLPixelFormat format) {
    MTLTextureDescriptor *d=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:format
        width:384 height:224 mipmapped:NO];
    d.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead;
    return [device newTextureWithDescriptor:d];
}

static int run(id<MTLDevice> device, id<MTLLibrary> lib, BOOL blend) {
    id<MTLCommandQueue> q=[device newCommandQueue];
    NSError *error=nil;
    MTLFunctionConstantValues *values=[MTLFunctionConstantValues new];
    const uint32_t flags[]={66,blend ? 2u : 0u,5200,blend ? 12u : 4u};
    [values setConstantValue:flags type:MTLDataTypeUInt4 atIndex:0];
    MTLRenderPipelineDescriptor *d=[MTLRenderPipelineDescriptor new];
    d.vertexFunction=[lib newFunctionWithName:@"plane__vertex"];
    d.fragmentFunction=[lib newFunctionWithName:@"plane_color_fragment" constantValues:values error:&error];
    d.colorAttachments[0].pixelFormat=MTLPixelFormatBGRA8Unorm;
    if (blend) {
        d.colorAttachments[0].blendingEnabled=YES;
        d.colorAttachments[0].destinationRGBBlendFactor=MTLBlendFactorOneMinusSourceAlpha;
        d.colorAttachments[0].destinationAlphaBlendFactor=MTLBlendFactorOneMinusSourceAlpha;
    }
    d.colorAttachments[1].pixelFormat=MTLPixelFormatRG16Float;
    d.stencilAttachmentPixelFormat=MTLPixelFormatStencil8;
    if (!q || !d.vertexFunction || !d.fragmentFunction) return 2;
    if ([device newRenderPipelineStateWithDescriptor:d error:&error] || !error) return 3;
    d.colorAttachments[1].writeMask=MTLColorWriteMaskNone;
    id<MTLRenderPipelineState> pipe=[device newRenderPipelineStateWithDescriptor:d error:&error];
    if (!pipe) { fprintf(stderr,"%s\n",error.localizedDescription.UTF8String); return 4; }
    MTLRenderPassDescriptor *pass=[MTLRenderPassDescriptor renderPassDescriptor];
    id<MTLTexture> color=target(device,MTLPixelFormatBGRA8Unorm);
    pass.colorAttachments[0].texture=color;
    pass.colorAttachments[0].loadAction=MTLLoadActionClear;
    pass.colorAttachments[0].storeAction=MTLStoreActionStore;
    pass.colorAttachments[0].clearColor=MTLClearColorMake(0,0,1,1);
    pass.colorAttachments[1].texture=target(device,MTLPixelFormatRG16Float);
    pass.colorAttachments[1].loadAction=MTLLoadActionDontCare;
    pass.colorAttachments[1].storeAction=MTLStoreActionStore;
    pass.stencilAttachment.texture=target(device,MTLPixelFormatStencil8);
    pass.stencilAttachment.loadAction=MTLLoadActionDontCare;
    pass.stencilAttachment.storeAction=MTLStoreActionDontCare;
    if (!color || !pass.colorAttachments[1].texture || !pass.stencilAttachment.texture) return 5;
    if ([[q commandBuffer] renderCommandEncoderWithDescriptor:pass]) return 6;
    pass.colorAttachments[1].storeAction=MTLStoreActionDontCare;
    const uint16_t indices[]={1,0,2,3};
    id<MTLBuffer> ib=[device newBufferWithBytes:indices length:sizeof(indices) options:0];
    const float m[]={2,0,0,-2.0f*216/224,-1,1,1};
    const __fp16 rgba[]={blend ? 0.5f : 1,0,0,blend ? 0.5f : 1};
    id<MTLBuffer> buf=[device newBufferWithLength:512 options:0];
    if (!buf || !ib) return 7;
    memcpy((char *)buf.contents+256,m,sizeof(m));
    memcpy((char *)buf.contents+256+sizeof(m),rgba,sizeof(rgba));
    id<MTLCommandBuffer> command=[q commandBuffer];
    id<MTLRenderCommandEncoder> enc=[command renderCommandEncoderWithDescriptor:pass];
    if (!enc) return 8;
    [enc setVertexBuffer:buf offset:256 atIndex:0];
    [enc setFragmentBuffer:buf offset:256 atIndex:0];
    [enc setRenderPipelineState:pipe];
    [enc drawIndexedPrimitives:MTLPrimitiveTypeTriangleStrip indexCount:4 indexType:MTLIndexTypeUInt16
        indexBuffer:ib indexBufferOffset:0];
    [enc endEncoding];
    [command commit];
    [command waitUntilCompleted];
    if (command.status!=MTLCommandBufferStatusCompleted || command.error) {
        fprintf(stderr,"%s\n",command.error.localizedDescription.UTF8String ?: "failed"); return 9;
    }
    uint32_t row[384];
    unsigned errors=0;
    for (unsigned y=0;y<224;++y) {
        [color getBytes:row bytesPerRow:sizeof(row) fromRegion:MTLRegionMake2D(0,y,384,1) mipmapLevel:0];
        for (unsigned x=0;x<384;++x) {
            // UNorm8 quantizes 0.5 to 128, so the inverse alpha is 255-128.
            const uint32_t expected=y>=216 ? 0xff0000ffu : blend ? 0xff80007fu : 0xffff0000u;
            if (row[x]!=expected) {
                if (!errors) fprintf(stderr,"%u,%u expected %#x got %#x\n",x,y,expected,row[x]);
                ++errors;
            }
        }
    }
    printf("RenderBox plane blend=%d pixels=%u errors=%u\n",blend,384*224,errors);
    if (errors || blend) return errors ? 10 : 0;

    // A lone antialiased ring cannot stand in for the whole primitive. An
    // error at endEncoding must suppress even the pending color clear.
    const uint32_t ringFlags[]={325,2,5200,12};
    [values setConstantValue:ringFlags type:MTLDataTypeUInt4 atIndex:0];
    d.vertexFunction=[lib newFunctionWithName:@"primitive__vertex"];
    d.fragmentFunction=[lib newFunctionWithName:@"primitive_color_fragment" constantValues:values error:&error];
    d.colorAttachments[0].blendingEnabled=YES;
    d.colorAttachments[0].destinationRGBBlendFactor=MTLBlendFactorOneMinusSourceAlpha;
    d.colorAttachments[0].destinationAlphaBlendFactor=MTLBlendFactorOneMinusSourceAlpha;
    pipe=[device newRenderPipelineStateWithDescriptor:d error:&error];
    const uint16_t ring[]={4,0,5,1,6,2,7,3,4,0};
    ib=[device newBufferWithBytes:ring length:sizeof(ring) options:0];
    float shape[23]={[0]=1,[3]=-1,[4]=-0.5,[5]=0.5,[9]=16,[10]=16,[11]=16,[16]=384.0f/224};
    memcpy((uint8_t *)shape+84,rgba,sizeof(rgba));
    memcpy(buf.contents,shape,sizeof(shape));
    command=[q commandBuffer];
    enc=[command renderCommandEncoderWithDescriptor:pass];
    if (!pipe || !ib || !enc) return 11;
    [enc setVertexBuffer:buf offset:0 atIndex:0];
    [enc setFragmentBuffer:buf offset:0 atIndex:0];
    [enc setRenderPipelineState:pipe];
    [enc drawIndexedPrimitives:MTLPrimitiveTypeTriangleStrip indexCount:10 indexType:MTLIndexTypeUInt16
        indexBuffer:ib indexBufferOffset:0];
    if (command.error) return 12;
    [enc endEncoding];
    [command commit];
    [command waitUntilCompleted];
    if (command.status!=MTLCommandBufferStatusError || !command.error) return 13;
    uint32_t pixel=0;
    [color getBytes:&pixel bytesPerRow:4 fromRegion:MTLRegionMake2D(0,0,1,1) mipmapLevel:0];
    if (pixel!=0xffff0000u) return 14;
    puts("RenderBox incomplete pair rejected, previous output preserved");
    return 0;
}

int main(int argc, const char **argv) {
    @autoreleasepool {
        id<MTLDevice> device=nil;
        if (argc==1) device=MTLCreateSystemDefaultDevice();
        else if (argc==2) {
            void *h=dlopen(argv[1],RTLD_NOW|RTLD_LOCAL);
            if (!h) return 1;
            id<MTLDevice> (*make)(void)=dlsym(h,"IGGTCreateOffscreenClearDevice");
            if (make) device=make();
        }
        if (![device.name containsString:@"IntelGt"]) return 1;
        NSString *path=@"/System/Library/PrivateFrameworks/RenderBox.framework/Resources/default.metallib";
        id<MTLLibrary> lib=[device newLibraryWithURL:[NSURL fileURLWithPath:path] error:nil];
        if (!lib) return 2;
        int result=run(device,lib,NO);
        return result ?: run(device,lib,YES);
    }
}
