// Standalone loader fixture. It records Objective-C loads and never creates a Metal device.
#import <Foundation/Foundation.h>
#include <IOKit/IOKitLib.h>
#include <objc/runtime.h>
#include <stdio.h>
#include <stdlib.h>

@interface IntelGtMetalProbe : NSObject
- (instancetype)initWithAcceleratorPort:(io_service_t)port;
@end

static NSBundle *probeBundle(id object, SEL selector) {
    (void)object;
    (void)selector;
    fprintf(stderr,"[fixture] bundleForClass\n");
    const char *path=getenv("IGGT_PROBE_PLUGIN_BUNDLE");
    return path ? [NSBundle bundleWithPath:[NSString stringWithUTF8String:path]] : nil;
}

static id probeDeviceInit(id object, SEL selector, io_service_t port) {
    (void)selector;
    io_name_t serviceClass;
    const kern_return_t status=IOObjectGetClass(port,serviceClass);
    fprintf(stderr,"[fixture] initWithAcceleratorPort: %s (0x%x)\n",
            status==KERN_SUCCESS ? serviceClass : "unknown service",status);
    // A derived Metal object has not had its base initializer called in
    // this fixture. End the one-shot probe before its destructor can run.
    if (getenv("IGGT_PROBE_DEVICE_BASE")) {
        fflush(stderr);
        _Exit(status==KERN_SUCCESS ? 0 : 1);
    }
    [object release];
    return nil;
}

@implementation IntelGtMetalProbe
+ (void)load {
    fprintf(stderr,"[fixture] principal class loaded\n");
    const char *baseName=getenv("IGGT_PROBE_DEVICE_BASE");
    if (!baseName) return;
    Class base=objc_lookUpClass(baseName);
    Class device=base ? objc_allocateClassPair(base,"IntelGtMetalDeviceProbe",0) : Nil;
    if (!device) return;
    if (!class_addMethod(object_getClass(device),@selector(bundleForClass),(IMP)probeBundle,"@16@0:8") ||
        !class_addMethod(device,@selector(initWithAcceleratorPort:),(IMP)probeDeviceInit,"@20@0:8I16")) {
        objc_disposeClassPair(device);
        return;
    }
    objc_registerClassPair(device);
    fprintf(stderr,"[fixture] registered probe subclass of %s\n",baseName);
}
+ (NSBundle *)bundleForClass {
    return probeBundle(self,_cmd);
}
+ (BOOL)resolveClassMethod:(SEL)selector {
    fprintf(stderr,"[fixture] class selector: %s\n",sel_getName(selector));
    return [super resolveClassMethod:selector];
}
+ (BOOL)resolveInstanceMethod:(SEL)selector {
    fprintf(stderr,"[fixture] instance selector: %s\n",sel_getName(selector));
    return [super resolveInstanceMethod:selector];
}
- (instancetype)initWithAcceleratorPort:(io_service_t)port {
    return probeDeviceInit(self,_cmd,port);
}
@end
