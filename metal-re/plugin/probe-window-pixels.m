// SPDX-License-Identifier: MIT
// Compare a drawable and the composited contents of this process's own window.
// Neither a completed command nor a callback with presentedTime==0 proves that
// a frame made it into the WindowServer image.
#import <AppKit/AppKit.h>
#import <QuartzCore/CAMetalLayer.h>
#import <QuartzCore/CATransaction.h>
#import <ScreenCaptureKit/ScreenCaptureKit.h>
#import "IntelGtMetalClear.h"

enum { Width=384, Height=216 };

static BOOL draw(id<MTLCommandQueue> queue, id<MTLRenderPipelineState> pipeline,
                 CAMetalLayer *layer, unsigned channel) {
    id<CAMetalDrawable> frame=[layer nextDrawable];
    if (!frame || !frame.texture) return NO;
    MTLRenderPassDescriptor *pass=[MTLRenderPassDescriptor renderPassDescriptor];
    pass.colorAttachments[0].texture=frame.texture;
    pass.colorAttachments[0].loadAction=MTLLoadActionClear;
    pass.colorAttachments[0].storeAction=MTLStoreActionStore;
    pass.colorAttachments[0].clearColor=MTLClearColorMake(0,0,0,1);
    id<MTLCommandBuffer> cmd=[queue commandBuffer];
    id<MTLRenderCommandEncoder> enc=[cmd renderCommandEncoderWithDescriptor:pass];
    if (!enc) return NO;
    IGGTRenderVertex3D quad[4]={};
    for (unsigned i=0;i<4;++i) {
        quad[i].position[0]=i&1 ? 1 : -1;
        quad[i].position[1]=i&2 ? 1 : -1;
        quad[i].position[3]=1;
        quad[i].attr0[channel]=quad[i].attr0[3]=1;
    }
    [enc setRenderPipelineState:pipeline];
    [enc setVertexBytes:quad length:sizeof(quad) atIndex:0];
    [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4];
    [enc endEncoding];
    [cmd presentDrawable:frame];
    [cmd commit];
    [cmd waitUntilCompleted];
    if (cmd.status!=MTLCommandBufferStatusCompleted || cmd.error) {
        fprintf(stderr,"Render failed: %s\n",cmd.error.localizedDescription.UTF8String ?: "incomplete");
        return NO;
    }
    uint32_t pixel=0;
    [frame.texture getBytes:&pixel bytesPerRow:4 fromRegion:MTLRegionMake2D(Width/2,Height/2,1,1) mipmapLevel:0];
    printf("drawable=%#x ",pixel);
    return pixel==(0xff000000u|(0xffu<<(16-8*channel)));
}

static BOOL waitFor(dispatch_semaphore_t done) {
    NSDate *limit=[NSDate dateWithTimeIntervalSinceNow:4];
    while (dispatch_semaphore_wait(done,DISPATCH_TIME_NOW)) {
        if (limit.timeIntervalSinceNow<=0) return NO;
        [NSRunLoop.currentRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:0.01]];
    }
    return YES;
}

static SCWindow *ownWindow(CGWindowID number) {
    __block SCWindow *selected=nil;
    dispatch_semaphore_t done=dispatch_semaphore_create(0);
    [SCShareableContent getCurrentProcessShareableContentWithCompletionHandler:^(SCShareableContent *list,NSError *error){
        if (error) fprintf(stderr,"Cannot list own window: %s\n",error.localizedDescription.UTF8String);
        for (SCWindow *w in list.windows) {
            if (w.windowID==number && w.owningApplication.processID==getpid()) selected=w;
        }
        dispatch_semaphore_signal(done);
    }];
    return waitFor(done) ? selected : nil;
}

static BOOL matchWindow(SCWindow *window, unsigned channel) {
    SCContentFilter *filter=[[SCContentFilter alloc] initWithDesktopIndependentWindow:window];
    SCStreamConfiguration *config=[SCStreamConfiguration new];
    config.width=Width;
    config.height=Height;
    config.ignoreShadowsSingleWindow=YES;
    config.showsCursor=NO;
    config.includeChildWindows=NO;
    __block BOOL match=NO;
    dispatch_semaphore_t done=dispatch_semaphore_create(0);
    [SCScreenshotManager captureImageWithFilter:filter configuration:config completionHandler:^(CGImageRef image,NSError *error){
        if (error || !image) fprintf(stderr,"Own-window capture failed: %s\n",error.localizedDescription.UTF8String ?: "empty image");
        else {
            uint8_t rgba[4]={};
            CGColorSpaceRef space=CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
            CGContextRef ctx=CGBitmapContextCreate(rgba,1,1,8,4,space,kCGImageAlphaPremultipliedLast|kCGBitmapByteOrder32Big);
            if (ctx) {
                CGContextDrawImage(ctx,CGRectMake(0,0,1,1),image);
                printf("window RGB=%u,%u,%u alpha=%u\n",rgba[0],rgba[1],rgba[2],rgba[3]);
                match=rgba[channel]>220 && rgba[(channel+1)%3]<45 && rgba[(channel+2)%3]<45 && rgba[3]>240;
                CGContextRelease(ctx);
            }
            CGColorSpaceRelease(space);
        }
        dispatch_semaphore_signal(done);
    }];
    return waitFor(done) && match;
}

int main(void) {
    @autoreleasepool {
        setbuf(stdout,NULL);
        [NSApplication sharedApplication];
        [NSApp setActivationPolicy:NSApplicationActivationPolicyAccessory];
        id<MTLDevice> device=MTLCreateSystemDefaultDevice();
        if (![device.name containsString:@"IntelGt"]) return 1;
        id<MTLCommandQueue> queue=[device newCommandQueue];
        NSError *err=nil;
        id<MTLLibrary> lib=[device newLibraryWithSource:IGGT_METAL_RENDER_3D_SOURCE options:nil error:&err];
        MTLRenderPipelineDescriptor *p=[MTLRenderPipelineDescriptor new];
        p.vertexFunction=[lib newFunctionWithName:@"iggt_render3d_vertex_main"];
        p.fragmentFunction=[lib newFunctionWithName:@"iggt_render3d_color_fragment_main"];
        p.colorAttachments[0].pixelFormat=MTLPixelFormatBGRA8Unorm;
        id<MTLRenderPipelineState> pipeline=[device newRenderPipelineStateWithDescriptor:p error:&err];
        if (!queue || !pipeline) return 2;
        NSWindow *window=[[NSWindow alloc] initWithContentRect:NSMakeRect(180,160,Width,Height)
            styleMask:NSWindowStyleMaskBorderless backing:NSBackingStoreBuffered defer:NO];
        window.hasShadow=NO;
        window.backgroundColor=NSColor.blackColor;
        CAMetalLayer *layer=[CAMetalLayer layer];
        layer.device=device;
        layer.pixelFormat=MTLPixelFormatBGRA8Unorm;
        layer.framebufferOnly=NO;
        layer.drawableSize=CGSizeMake(Width,Height);
        window.contentView.layer=layer;
        window.contentView.wantsLayer=YES;
        [window orderFrontRegardless];
        [NSApp finishLaunching];
        [NSRunLoop.currentRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:0.25]];
        SCWindow *own=ownWindow((CGWindowID)window.windowNumber);
        if (!own) { fprintf(stderr,"Own window unavailable\n"); return 3; }
        unsigned matches=0;
        for (unsigned c=0;c<3;++c) @autoreleasepool {
            if (!draw(queue,pipeline,layer,c)) return 4;
            [CATransaction flush];
            [NSRunLoop.currentRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:0.35]];
            if (matchWindow(own,c)) ++matches;
        }
        [window orderOut:nil];
        printf("Own window matched %u/3 GPU color changes\n",matches);
        return matches==3 ? 0 : 5;
    }
}
