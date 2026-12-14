// SPDX-License-Identifier: MIT
#import "IntelGtCompositor.h"
#import "IntelGtMetalClear.h"
#import "probe-device.h"
#include <unistd.h>

static BOOL validImage(IOSurface *image) {
    return image && !image.planeCount && image.pixelFormat=='BGRA' && image.bytesPerElement==4 &&
        image.elementWidth==1 && image.elementHeight==1 && image.width>0 && image.height>0 &&
        image.width<=IGGT_FULL_MAX_WIDTH && image.height<=IGGT_FULL_MAX_HEIGHT &&
        image.bytesPerRow>=image.width*4 && image.allocationSize/image.bytesPerRow>=image.height;
}

@interface Renderer : NSObject <NSXPCListenerDelegate, IntelGtCompositor>
@end

@implementation Renderer {
    id<MTLDevice> _device;
    id<MTLCommandQueue> _queue;
    id<MTLRenderPipelineState> _pipeline;
}

- (instancetype)init {
    if (!(self=[super init])) return nil;
    _device=MTLCreateSystemDefaultDevice();
    if (!_device.registryID || _device.registryID!=IGGTBridgeRegistryID()) return nil;
    _queue=[_device newCommandQueueWithMaxCommandBufferCount:2];
    NSError *error=nil;
    id<MTLLibrary> library=[_device newLibraryWithSource:IGGT_METAL_RENDER_3D_SOURCE options:nil error:&error];
    if (!library || !_queue) return nil;
    MTLRenderPipelineDescriptor *desc=[MTLRenderPipelineDescriptor new];
    desc.vertexFunction=[library newFunctionWithName:@"iggt_render3d_vertex_main"];
    desc.fragmentFunction=[library newFunctionWithName:@"iggt_render3d_texture_fragment_main"];
    MTLRenderPipelineColorAttachmentDescriptor *color=desc.colorAttachments[0];
    color.pixelFormat=MTLPixelFormatBGRA8Unorm;
    color.blendingEnabled=YES;
    color.sourceRGBBlendFactor=color.sourceAlphaBlendFactor=MTLBlendFactorOne;
    color.destinationRGBBlendFactor=color.destinationAlphaBlendFactor=MTLBlendFactorOneMinusSourceAlpha;
    _pipeline=[_device newRenderPipelineStateWithDescriptor:desc error:&error];
    if (!_pipeline) return nil;
    return self;
}

- (BOOL)listener:(NSXPCListener *)listener shouldAcceptNewConnection:(NSXPCConnection *)connection {
    (void)listener;
    connection.exportedInterface=[NSXPCInterface interfaceWithProtocol:@protocol(IntelGtCompositor)];
    connection.exportedObject=self;
    [connection activate];
    return YES;
}

- (id<MTLTexture>)textureFor:(IOSurface *)image usage:(MTLTextureUsage)usage {
    MTLTextureDescriptor *d=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm
        width:image.width height:image.height mipmapped:NO];
    d.storageMode=MTLStorageModeShared;
    d.usage=usage;
    return [_device newTextureWithDescriptor:d iosurface:(__bridge IOSurfaceRef)image plane:0];
}

- (void)compose:(IOSurface *)background overlay:(IOSurface *)overlay x:(NSInteger)x y:(NSInteger)y
          reply:(void (^)(IOSurface *, int, uint64_t, int))reply {
    if (!validImage(background) || !validImage(overlay) || x<0 || y<0 ||
        x>background.width-overlay.width || y>background.height-overlay.height) {
        reply(nil,getpid(),_device.registryID,EINVAL);
        return;
    }
    IOSurface *out=IGGTFrame(background.width,background.height);
    id<MTLTexture> dest=[self textureFor:out usage:MTLTextureUsageRenderTarget];
    id<MTLTexture> base=[self textureFor:background usage:MTLTextureUsageShaderRead];
    id<MTLTexture> layer=[self textureFor:overlay usage:MTLTextureUsageShaderRead];
    if (!dest || !base || !layer) { reply(nil,getpid(),_device.registryID,ENOMEM); return; }
    MTLRenderPassDescriptor *pass=[MTLRenderPassDescriptor renderPassDescriptor];
    pass.colorAttachments[0].texture=dest;
    pass.colorAttachments[0].loadAction=MTLLoadActionClear;
    pass.colorAttachments[0].storeAction=MTLStoreActionStore;
    id<MTLCommandBuffer> command=[_queue commandBuffer];
    id<MTLRenderCommandEncoder> enc=[command renderCommandEncoderWithDescriptor:pass];
    if (!enc) { reply(nil,getpid(),_device.registryID,EIO); return; }
    const IGGTRenderVertex3D quad[]={
        {{-1,-1,0,1},{0,1,0,1}}, {{1,-1,0,1},{1,1,0,1}},
        {{-1, 1,0,1},{0,0,0,1}}, {{1, 1,0,1},{1,0,0,1}}
    };
    [enc setRenderPipelineState:_pipeline];
    [enc setVertexBytes:quad length:sizeof(quad) atIndex:0];
    [enc setFragmentTexture:base atIndex:0];
    [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4];
    [enc setViewport:(MTLViewport){x,y,layer.width,layer.height,0,1}];
    [enc setFragmentTexture:layer atIndex:0];
    [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4];
    [enc endEncoding];
    [command addCompletedHandler:^(id<MTLCommandBuffer> completed) {
        BOOL ok=completed.status==MTLCommandBufferStatusCompleted && !completed.error;
        reply(ok ? out : nil,getpid(),self->_device.registryID,ok ? 0 : EIO);
    }];
    [command commit];
}
@end

int main(void) {
    @autoreleasepool {
        __attribute__((objc_precise_lifetime)) Renderer *renderer=[Renderer new];
        if (!renderer) return 1;
        NSXPCListener *listener=[NSXPCListener serviceListener];
        listener.delegate=renderer;
        [listener resume];
        return 2;
    }
}
