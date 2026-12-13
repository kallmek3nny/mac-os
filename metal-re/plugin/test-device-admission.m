// SPDX-License-Identifier: MIT
// Exercise real _MTLDevice initialization and ARC teardown on a declined match.
#import <Foundation/Foundation.h>
#import <IOKit/IOKitLib.h>
#import <Metal/Metal.h>
#include <stdlib.h>

@protocol DeviceInit
- (instancetype)initWithAcceleratorPort:(io_service_t)port;
@end

int main(int argc, const char **argv) {
    @autoreleasepool {
        if (argc!=2) return 64;
        NSBundle *bundle=[NSBundle bundleWithPath:[NSString stringWithUTF8String:argv[1]]];
        Class cls=bundle.principalClass;
        io_service_t port=IOServiceGetMatchingService(kIOMainPortDefault,IOServiceMatching("IntelGtAcceleratorBridge"));
        if (!cls || !port) return 1;
        const char *original=getprogname();
        const struct { const char *name; BOOL admitted; } cases[]={
            {"loginwindow",NO},{"SecurityAgent",NO},{"iconservicesagent",NO},
            {"Spotlight",NO},{"com.apple.dock.extra",NO},{"NotificationCenter",NO},
            {"Spotlight-test",YES},{"test-device-admission",YES}
        };
        for (unsigned int i=0; i<sizeof(cases)/sizeof(cases[0]); ++i) {
            setprogname(cases[i].name);
            @autoreleasepool {
                id<MTLDevice> device=(id<MTLDevice>)[(id<DeviceInit>)[cls alloc] initWithAcceleratorPort:port];
                if (cases[i].admitted != (device!=nil)) return 2;
                if (device && !device.registryID) return 3;
            }
            printf("%s discovery and teardown OK\n",cases[i].name);
        }
        setprogname(original);
        IOObjectRelease(port);
    }
    return 0;
}
