// SPDX-License-Identifier: MIT
// Exercise the public shared-texture and event APIs through a bundled XPC
// service. Pass the handles once and reuse the same resources for every frame.
#import "IntelGtMetalClear.h"
#import "probe-device.h"
#import <objc/runtime.h>
#include <dlfcn.h>
#include <unistd.h>

enum { Frames=3 };
static NSString *const serviceID=@"local.nv3050.Exchange.Consumer";
static NSString *const textureLabel=@"IntelGt shared window";

@protocol Exchange
- (void)consume:(MTLSharedTextureHandle *)texture event:(MTLSharedEventHandle *)event
          reply:(void (^)(int pid, uint64_t registry, int result, unsigned matched))reply;
@end

static id<MTLDevice> openDevice(void) {
#ifdef IGGT_TEST_IMAGE
    const char *expected=IGGT_TEST_IMAGE;
    if (!dlopen(expected,RTLD_NOW|RTLD_LOCAL)) return nil;
#else
    const char *expected="/Library/GPUBundles/IntelGtMetalDevice.bundle/Contents/MacOS/IntelGtMetalDevice";
#endif
    id<MTLDevice> dev=MTLCreateSystemDefaultDevice();
    const char *image=dev ? class_getImageName(dev.class) : NULL;
    return image && !strcmp(image,expected) && dev.registryID && dev.registryID==IGGTBridgeRegistryID() ? dev : nil;
}

static id<MTLRenderPipelineState> pipeline(id<MTLDevice> dev, BOOL textured, MTLPixelFormat format) {
    NSError *error=nil;
    id<MTLLibrary> lib=[dev newLibraryWithSource:IGGT_METAL_RENDER_3D_SOURCE options:nil error:&error];
    MTLRenderPipelineDescriptor *pd=[MTLRenderPipelineDescriptor new];
    pd.vertexFunction=[lib newFunctionWithName:@"iggt_render3d_vertex_main"];
    pd.fragmentFunction=[lib newFunctionWithName:textured ? @"iggt_render3d_texture_fragment_main" :
                                                            @"iggt_render3d_color_fragment_main"];
    pd.colorAttachments[0].pixelFormat=format;
    return [dev newRenderPipelineStateWithDescriptor:pd error:&error];
}

static id<MTLRenderCommandEncoder> begin(id<MTLCommandBuffer> cmd, id<MTLTexture> target,
                                         id<MTLRenderPipelineState> state) {
    MTLRenderPassDescriptor *pass=[MTLRenderPassDescriptor renderPassDescriptor];
    pass.colorAttachments[0].texture=target;
    pass.colorAttachments[0].loadAction=MTLLoadActionClear;
    pass.colorAttachments[0].storeAction=MTLStoreActionStore;
    id<MTLRenderCommandEncoder> enc=[cmd renderCommandEncoderWithDescriptor:pass];
    [enc setRenderPipelineState:state];
    return enc;
}

static BOOL paint(id<MTLCommandBuffer> cmd, id<MTLTexture> window,
                  id<MTLRenderPipelineState> state, unsigned frame) {
    id<MTLRenderCommandEncoder> enc=begin(cmd,window,state);
    if (!enc) return NO;
    for (unsigned i=0;i<2;++i) {
        IGGTRenderVertex3D vertices[4]={};
        for (unsigned j=0;j<4;++j) {
            vertices[j].position[0]=j&1 ? 1 : -1;
            vertices[j].position[1]=j&2 ? 1 : -1;
            vertices[j].position[3]=1;
            vertices[j].attr0[(i+frame)%3]=vertices[j].attr0[3]=1;
        }
        [enc setVertexBytes:vertices length:sizeof(vertices) atIndex:0];
        if (i) [enc setScissorRect:(MTLScissorRect){211+frame*79,123,919,587}];
        [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4];
    }
    [enc endEncoding];
    return YES;
}

static int consume(id<MTLDevice> dev, MTLSharedTextureHandle *handle, MTLSharedEventHandle *event,
                   unsigned *matched) {
    if (handle.device.registryID!=dev.registryID) return 11;
    id<MTLTexture> window=[dev newSharedTextureWithHandle:handle];
    id<MTLSharedEvent> timeline=[dev newSharedEventWithHandle:event];
    const BOOL bgra=window.pixelFormat==MTLPixelFormatBGRA8Unorm;
    const unsigned w=bgra ? 1920 : 1365, h=bgra ? 1080 : 767;
    if (!timeline || timeline.device || !window.isShareable || window.width!=w || window.height!=h ||
        window.storageMode!=MTLStorageModePrivate || (!bgra && window.pixelFormat!=MTLPixelFormatRGBA8Unorm) ||
        window.usage!=(MTLTextureUsageShaderRead|MTLTextureUsageRenderTarget)) return 12;
    id<MTLCommandQueue> q=[dev newCommandQueue];
    id<MTLRenderPipelineState> state=pipeline(dev,YES,MTLPixelFormatBGRA8Unorm);
    MTLTextureDescriptor *desc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm
        width:w height:h mipmapped:NO];
    desc.storageMode=MTLStorageModeShared;
    desc.usage=MTLTextureUsageRenderTarget;
    id<MTLTexture> output=[dev newTextureWithDescriptor:desc];
    if (!q || !state || !output || output.isShareable || [output newSharedTextureHandle]) return 13;
    const IGGTRenderVertex3D flip[]={
        {{-1,-1,0,1},{1,1,0,1}}, {{1,-1,0,1},{0,1,0,1}},
        {{-1, 1,0,1},{1,0,0,1}}, {{1, 1,0,1},{0,0,0,1}}
    };
    NSMutableData *readback=[NSMutableData dataWithLength:w*h*4];
    for (unsigned f=0;f<Frames;++f) @autoreleasepool {
        id<MTLCommandBuffer> cmd=[q commandBuffer];
        [cmd encodeWaitForEvent:timeline value:2*f+1];
        id<MTLRenderCommandEncoder> enc=begin(cmd,output,state);
        if (!enc) return 14;
        [enc setFragmentTexture:window atIndex:0];
        [enc setVertexBytes:flip length:sizeof(flip) atIndex:0];
        [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4];
        [enc endEncoding];
        [cmd encodeSignalEvent:timeline value:2*f+2];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.error || cmd.status!=MTLCommandBufferStatusCompleted) return 15;
        uint32_t *pixels=readback.mutableBytes;
        memset(pixels,0,readback.length);
        [output getBytes:pixels bytesPerRow:w*4 fromRegion:MTLRegionMake2D(0,0,w,h) mipmapLevel:0];
        for (unsigned y=0;y<h;++y) for (unsigned x=0;x<w;++x) {
            unsigned src=w-1-x, left=211+79*f;
            BOOL inside=src>=left && src<left+919 && y>=123 && y<710;
            uint32_t expected=0xff000000u|(255u<<(16-8*((f+inside)%3)));
            if (pixels[y*w+x]!=expected) return 16;
            ++*matched;
        }
    }
    return 0;
}

@interface Consumer : NSObject <NSXPCListenerDelegate,Exchange>
@property (nonatomic,strong) id<MTLDevice> dev;
@end
@implementation Consumer
- (BOOL)listener:(NSXPCListener *)listener shouldAcceptNewConnection:(NSXPCConnection *)connection {
    (void)listener;
    connection.exportedInterface=[NSXPCInterface interfaceWithProtocol:@protocol(Exchange)];
    connection.exportedObject=self;
    [connection activate];
    return YES;
}
- (void)consume:(MTLSharedTextureHandle *)texture event:(MTLSharedEventHandle *)event
          reply:(void (^)(int,uint64_t,int,unsigned))reply {
    unsigned matched=0;
    int result=self.dev ? consume(self.dev,texture,event,&matched) : 10;
    reply(getpid(),self.dev.registryID,result,matched);
}
@end

static int produce(id<MTLDevice> dev, MTLPixelFormat format, unsigned w, unsigned h) {
    MTLTextureDescriptor *desc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:format
        width:w height:h mipmapped:NO];
    desc.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead;
    desc.storageMode=MTLStorageModeShared;
    if ([dev newSharedTextureWithDescriptor:desc]) return 2;
    desc.storageMode=MTLStorageModePrivate;
    desc.mipmapLevelCount=2;
    if ([dev newSharedTextureWithDescriptor:desc]) return 2;
    desc.mipmapLevelCount=1;
    desc.width=IGGT_FULL_MAX_WIDTH+1;
    if ([dev newSharedTextureWithDescriptor:desc]) return 2;
    desc.width=w;
    id<MTLTexture> window=[dev newSharedTextureWithDescriptor:desc];
    window.label=textureLabel;
    MTLSharedTextureHandle *handle=[window newSharedTextureHandle];
    id<MTLSharedEvent> timeline=[dev newSharedEvent];
    MTLSharedEventHandle *event=[timeline newSharedEventHandle];
    if (!window.isShareable || !window.iosurface || IOSurfaceGetPixelFormat(window.iosurface)!=
        (format==MTLPixelFormatBGRA8Unorm ? 'BGRA' : 'RGBA') ||
        ![handle.label isEqual:textureLabel] || handle.device.registryID!=dev.registryID ||
        !event || timeline.device || timeline.signaledValue) return 3;
    id<MTLCommandQueue> q=[dev newCommandQueue];
    id<MTLRenderPipelineState> state=pipeline(dev,NO,format);
    if (!q || !state) return 4;
    NSXPCConnection *connection=[[NSXPCConnection alloc] initWithServiceName:serviceID];
    connection.remoteObjectInterface=[NSXPCInterface interfaceWithProtocol:@protocol(Exchange)];
    [connection activate];
    dispatch_semaphore_t done=dispatch_semaphore_create(0);
    __block int result=5;
    id<Exchange> peer=[connection remoteObjectProxyWithErrorHandler:^(NSError *error) {
        fprintf(stderr,"XPC failed %s\n",error.localizedDescription.UTF8String);
        dispatch_semaphore_signal(done);
    }];
    [peer consume:handle event:event reply:^(int pid,uint64_t registry,int code,unsigned matched) {
        printf("%ux%u %s producer=%d consumer=%d GPU=%#llx result=%d pixels=%u/%u\n",w,h,
               format==MTLPixelFormatBGRA8Unorm ? "BGRA" : "RGBA",getpid(),pid,registry,code,matched,Frames*w*h);
        result=code ?: (pid<=0 || pid==getpid() || registry!=dev.registryID || matched!=Frames*w*h ? 6 : 0);
        dispatch_semaphore_signal(done);
    }];
    for (unsigned f=0;f<Frames;++f) @autoreleasepool {
        id<MTLCommandBuffer> cmd=[q commandBuffer];
        if (f) [cmd encodeWaitForEvent:timeline value:2*f];
        if (!paint(cmd,window,state,f)) { [connection invalidate]; return 7; }
        [cmd encodeSignalEvent:timeline value:2*f+1];
        [cmd commit];
        [cmd waitUntilCompleted];
        if (cmd.error || cmd.status!=MTLCommandBufferStatusCompleted) {
            fprintf(stderr,"Producer frame %u failed %s\n",f,cmd.error.localizedDescription.UTF8String ?: "incomplete");
            [connection invalidate];
            return 8;
        }
    }
    long expired=dispatch_semaphore_wait(done,dispatch_time(DISPATCH_TIME_NOW,12*NSEC_PER_SEC));
    [connection invalidate];
    if (expired || timeline.signaledValue!=Frames*2) return 9;
    return result;
}

int main(void) {
    @autoreleasepool {
        setbuf(stdout,NULL);
        id<MTLDevice> dev=openDevice();
        if ([NSBundle.mainBundle.bundleIdentifier isEqual:serviceID]) {
            __attribute__((objc_precise_lifetime)) Consumer *service=[Consumer new];
            service.dev=dev;
            NSXPCListener *listener=[NSXPCListener serviceListener];
            listener.delegate=service;
            [listener resume];
            return 1;
        }
        if (!dev) return 1;
        @try { return produce(dev,MTLPixelFormatBGRA8Unorm,1920,1080) ?:
                      produce(dev,MTLPixelFormatRGBA8Unorm,1365,767); }
        @catch (NSException *e) { fprintf(stderr,"%s\n",e.reason.UTF8String); return 20; }
    }
}
