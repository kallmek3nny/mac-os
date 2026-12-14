// SPDX-License-Identifier: MIT
// The client exchanges its own images with its bundled service over NSXPC.
// Only the service links Metal. This app presents a completed IOSurface.
#import "IntelGtCompositor.h"
#import "probe-own-window.h"
#import <AppKit/AppKit.h>
#import <QuartzCore/QuartzCore.h>
#include <errno.h>
#include <unistd.h>

static uint32_t primary(unsigned channel, unsigned alpha) {
    return (alpha<<24) | (alpha<<(16-8*(channel%3)));
}

static BOOL fill(IOSurface *surface, unsigned frame, BOOL overlay) {
    if (!surface || [surface lockWithOptions:0 seed:NULL]) return NO;
    for (NSInteger y=0;y<surface.height;++y) {
        uint32_t *row=(uint32_t *)((uint8_t *)surface.baseAddress+y*surface.bytesPerRow);
        for (NSInteger x=0;x<surface.width;++x) {
            if (overlay) {
                unsigned alpha=y<4 ? 0 : x<surface.width/2 ? 128 : 255;
                row[x]=primary(frame+1,alpha);
            } else {
                row[x]=primary(frame+(x<surface.width/2 ? 0 : 2),255);
            }
        }
    }
    return [surface unlockWithOptions:0 seed:NULL]==0;
}

static uint32_t expectedPixel(NSInteger x, NSInteger y, NSInteger width, NSInteger left,
                              NSInteger top, NSInteger w, NSInteger h, unsigned frame) {
    unsigned channel=frame+(x<width/2 ? 0 : 2);
    if (x<left || x>=left+w || y<top+4 || y>=top+h) return primary(channel,255);
    if (x>=left+w/2) return primary(frame+1,255);
    return primary(frame+1,128) | primary(channel,127) | 0xff000000u;
}

static BOOL verify(IOSurface *result, NSInteger width, NSInteger height, NSInteger left,
                   NSInteger top, NSInteger w, NSInteger h, unsigned frame) {
    if (!result || result.width!=width || result.height!=height || result.planeCount ||
        result.pixelFormat!='BGRA' || result.bytesPerElement!=4 || result.bytesPerRow<width*4 ||
        [result lockWithOptions:kIOSurfaceLockReadOnly seed:NULL]) return NO;
    unsigned bad=0;
    for (NSInteger y=0;y<height;++y) {
        const uint32_t *row=(const uint32_t *)((const uint8_t *)result.baseAddress+y*result.bytesPerRow);
        for (NSInteger x=0;x<width;++x) {
            uint32_t expected=expectedPixel(x,y,width,left,top,w,h,frame);
            if (row[x]!=expected && !bad++)
                fprintf(stderr,"Frame %u (%ld,%ld) got %#x expected %#x\n",frame,x,y,row[x],expected);
        }
    }
    if ([result unlockWithOptions:kIOSurfaceLockReadOnly seed:NULL]) return NO;
    if (bad) fprintf(stderr,"%u pixels differ\n",bad);
    return bad==0;
}

static BOOL present(NSWindow *window, IOSurface *result, unsigned frame) {
    [CATransaction begin];
    [CATransaction setDisableActions:YES];
    window.contentView.layer.contents=result;
    [CATransaction commit];
    [CATransaction flush];
    [NSRunLoop.currentRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:0.25]];
    NSMutableData *screen=[NSMutableData dataWithLength:result.width*result.height*4];
    if (!IGGTCaptureOwnWindow((CGWindowID)window.windowNumber,result.width,result.height,screen.mutableBytes)) return NO;
    const uint8_t *rgba=screen.bytes;
    // Backgrounds and the opaque part of the overlay are saturated primaries.
    // Sample well inside each, allowing the display's color transform.
    const NSInteger x[]={10,result.width-10,17+frame*7+result.width/4};
    const NSInteger y[]={10,10,13+result.height/4};
    const unsigned colors[]={frame,frame+2,frame+1};
    for (unsigned i=0;i<3;++i) {
        const uint8_t *pixel=rgba+4*(y[i]*result.width+x[i]);
        unsigned c=colors[i]%3;
        if (pixel[c]<210 || pixel[(c+1)%3]>45 || pixel[(c+2)%3]>45 || pixel[3]<240) {
            fprintf(stderr,"Window sample %u got %u,%u,%u,%u\n",i,pixel[0],pixel[1],pixel[2],pixel[3]);
            return NO;
        }
    }
    return YES;
}

static int exercise(NSXPCConnection *connection, NSInteger width, NSInteger height, NSWindow *window) {
    const NSInteger w=width/3,h=height/2,top=13;
    IOSurface *base=IGGTFrame(width,height), *layer=IGGTFrame(w,h), *first=nil;
    if (!base || !layer) return 1;
    int service=0;
    uint64_t registry=0;
    for (int index=-1;index<3;++index) @autoreleasepool {
        unsigned frame=index<0 ? 0u : (unsigned)index;
        if (!fill(base,frame,NO) || !fill(layer,frame,YES)) return 2;
        NSInteger left=index<0 ? width-w+1 : 17+7*frame;
        dispatch_semaphore_t done=dispatch_semaphore_create(0);
        __block IOSurface *result=nil;
        __block int pid=0,code=-1;
        __block uint64_t gpu=0;
        id<IntelGtCompositor> peer=[connection remoteObjectProxyWithErrorHandler:^(NSError *error) {
            fprintf(stderr,"XPC error %s\n",error.localizedDescription.UTF8String);
            dispatch_semaphore_signal(done);
        }];
        [peer compose:base overlay:layer x:left y:top reply:^(IOSurface *output, int renderer, uint64_t device, int status) {
            result=output;
            pid=renderer;
            gpu=device;
            code=status;
            dispatch_semaphore_signal(done);
        }];
        if (dispatch_semaphore_wait(done,dispatch_time(DISPATCH_TIME_NOW,10*NSEC_PER_SEC))) return 3;
        if (pid<=0 || pid==getpid() || pid!=connection.processIdentifier || !gpu) return 4;
        if (index<0) {
            if (code!=EINVAL || result) return 5;
            service=pid;
            registry=gpu;
            continue;
        }
        if (code || !result || pid!=service || gpu!=registry || result.surfaceID==base.surfaceID ||
            result.surfaceID==layer.surfaceID || (first && result.surfaceID==first.surfaceID)) return 6;
        if (!verify(result,width,height,left,top,w,h,frame)) return 7;
        if (!first) first=result;
        if (window && !present(window,result,frame)) return 8;
    }
    if (!verify(first,width,height,17,top,w,h,0)) return 9;
    printf("client=%d renderer=%d GPU=%#llx %ldx%ld frames=3 exact=%ld retained=1 window=%d\n",
           getpid(),service,registry,width,height,3*width*height,window!=nil);
    return 0;
}

int main(int argc, const char *argv[]) {
    @autoreleasepool {
        setbuf(stdout,NULL);
        if (argc>2 || (argc==2 && strcmp(argv[1],"--window"))) return 64;
        NSWindow *window=nil;
        if (argc==2) {
            [NSApplication sharedApplication];
            [NSApp setActivationPolicy:NSApplicationActivationPolicyAccessory];
            window=[[NSWindow alloc] initWithContentRect:NSMakeRect(160,160,384,216)
                styleMask:NSWindowStyleMaskBorderless backing:NSBackingStoreBuffered defer:NO];
            window.hasShadow=NO;
            window.contentView.layer=[CALayer layer];
            window.contentView.wantsLayer=YES;
            [window orderFrontRegardless];
            [NSApp finishLaunching];
        }
        NSXPCConnection *connection=[[NSXPCConnection alloc] initWithServiceName:IGGTCompositorService];
        connection.remoteObjectInterface=[NSXPCInterface interfaceWithProtocol:@protocol(IntelGtCompositor)];
        [connection activate];
        int result=window ? exercise(connection,384,216,window) :
            (exercise(connection,1920,1080,nil) ?: exercise(connection,1365,767,nil));
        [connection invalidate];
        [window orderOut:nil];
        return result;
    }
}
