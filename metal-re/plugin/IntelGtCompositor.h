// SPDX-License-Identifier: MIT
#import <Foundation/Foundation.h>
#import <IOSurface/IOSurfaceObjC.h>

static NSString *const IGGTCompositorService=@"local.nv3050.SurfaceApp.Compositor";

// Application-scoped service. Surfaces are non-planar premultiplied BGRA8.
// The caller owns the inputs and keeps them stable until the reply. Each
// successful reply transfers a fresh completed frame to the caller.
@protocol IntelGtCompositor
- (void)compose:(IOSurface *)background overlay:(IOSurface *)overlay
              x:(NSInteger)x y:(NSInteger)y
          reply:(void (^)(IOSurface *frame, int rendererPID, uint64_t deviceID, int error))reply;
@end

static inline IOSurface *IGGTFrame(NSInteger width, NSInteger height) {
    return [[IOSurface alloc] initWithProperties:@{
        IOSurfacePropertyKeyWidth:@(width), IOSurfacePropertyKeyHeight:@(height),
        IOSurfacePropertyKeyPixelFormat:@((uint32_t)'BGRA'), IOSurfacePropertyKeyBytesPerElement:@4
    }];
}
