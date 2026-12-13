#import <Foundation/Foundation.h>
#include <stdio.h>
#import "probe-device.h"

int main(void) {
    @autoreleasepool {
        uint64_t expected=IGGTBridgeRegistryID();
        if (!expected) {
            fputs("IntelGtAcceleratorBridge unavailable\n",stderr);
            return 2;
        }

        NSArray<id<MTLDevice>> *devices=MTLCopyAllDevices();
        for (id<MTLDevice> device in devices) {
            if (device.registryID!=expected) continue;
            printf("PASS: %s has Metal registry ID 0x%llx, matching the live bridge\n",
                device.name.UTF8String,(unsigned long long)expected);
            return 0;
        }
        fprintf(stderr,"No Metal device matched bridge registry ID 0x%llx (%lu devices enumerated)\n",
            (unsigned long long)expected,(unsigned long)devices.count);
        return 1;
    }
}
