#include <IOKit/IOKitLib.h>
#import <Metal/Metal.h>

static inline uint64_t IGGTBridgeRegistryID(void) {
    io_service_t bridge=IOServiceGetMatchingService(kIOMainPortDefault,
        IOServiceMatching("IntelGtAcceleratorBridge"));
    if (!bridge) return 0;
    uint64_t registryID=0;
    kern_return_t status=IORegistryEntryGetRegistryEntryID(bridge,&registryID);
    IOObjectRelease(bridge);
    return status==KERN_SUCCESS ? registryID : 0;
}
