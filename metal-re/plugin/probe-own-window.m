// SPDX-License-Identifier: MIT
#import "probe-own-window.h"
#import <Foundation/Foundation.h>
#import <ScreenCaptureKit/ScreenCaptureKit.h>
#include <unistd.h>

static BOOL waitFor(dispatch_semaphore_t done) {
    NSDate *limit=[NSDate dateWithTimeIntervalSinceNow:4];
    while (dispatch_semaphore_wait(done,DISPATCH_TIME_NOW)) {
        if (limit.timeIntervalSinceNow<=0) return NO;
        [NSRunLoop.currentRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:0.01]];
    }
    return YES;
}

bool IGGTCaptureOwnWindow(CGWindowID number, size_t width, size_t height, uint8_t *rgba) {
    if (!rgba || !width || !height || width>SIZE_MAX/4/height) return false;
    __block SCWindow *selected=nil;
    dispatch_semaphore_t done=dispatch_semaphore_create(0);
    [SCShareableContent getCurrentProcessShareableContentWithCompletionHandler:^(SCShareableContent *list,NSError *error){
        if (error) fprintf(stderr,"Cannot list own window: %s\n",error.localizedDescription.UTF8String);
        for (SCWindow *w in list.windows) {
            if (w.windowID==number && w.owningApplication.processID==getpid()) selected=w;
        }
        dispatch_semaphore_signal(done);
    }];
    if (!waitFor(done) || !selected) return false;
    SCContentFilter *filter=[[SCContentFilter alloc] initWithDesktopIndependentWindow:selected];
    SCStreamConfiguration *config=[SCStreamConfiguration new];
    config.width=width;
    config.height=height;
    config.ignoreShadowsSingleWindow=YES;
    config.showsCursor=NO;
    config.includeChildWindows=NO;
    // Keep the destination owned by the block until completion, including
    // when a late callback arrives after the caller has timed out.
    NSMutableData *pixels=[NSMutableData dataWithLength:width*height*4];
    if (!pixels) return false;
    __block BOOL finished=NO;
    [SCScreenshotManager captureImageWithFilter:filter configuration:config completionHandler:^(CGImageRef image,NSError *error){
        if (error || !image) fprintf(stderr,"Own-window capture failed: %s\n",error.localizedDescription.UTF8String ?: "empty image");
        else {
            CGColorSpaceRef space=CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
            CGContextRef ctx=CGBitmapContextCreate(pixels.mutableBytes,width,height,8,width*4,space,
                kCGImageAlphaPremultipliedLast|kCGBitmapByteOrder32Big);
            if (ctx) {
                CGContextDrawImage(ctx,CGRectMake(0,0,width,height),image);
                CGContextRelease(ctx);
                finished=YES;
            }
            CGColorSpaceRelease(space);
        }
        dispatch_semaphore_signal(done);
    }];
    if (!waitFor(done) || !finished) return false;
    memcpy(rgba,pixels.bytes,pixels.length);
    return true;
}
