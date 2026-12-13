// SPDX-License-Identifier: MIT
// Cross-check the display lookup against the actual IORegistry bridge. A
// successful default-device lookup alone says nothing about the compositor.
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#import <CoreGraphics/CoreGraphics.h>
#import <CoreGraphics/CGDirectDisplayMetal.h>
#import <IOKit/IOKitLib.h>
#import <IOKit/graphics/IOGraphicsInterface.h>
#include <inttypes.h>

static uint64_t entryID(io_registry_entry_t entry) {
    uint64_t number = 0;
    if (!entry || IORegistryEntryGetRegistryEntryID(entry, &number) != KERN_SUCCESS) return 0;
    return number;
}

static id property(io_registry_entry_t entry, CFStringRef key) {
    if (!entry) return nil;
    return CFBridgingRelease(IORegistryEntryCreateCFProperty(entry, key, kCFAllocatorDefault, 0));
}

static io_service_t bootFramebuffer(void) {
    io_iterator_t it = IO_OBJECT_NULL;
    if (IOServiceGetMatchingServices(kIOMainPortDefault, IOServiceMatching("IONDRVFramebuffer"), &it)) return 0;
    io_service_t result = 0, candidate;
    while ((candidate = IOIteratorNext(it))) {
        io_name_t name = {};
        if (!IORegistryEntryGetName(candidate, name) && !strcmp(name, ".Display_boot")) {
            if (result) {
                IOObjectRelease(candidate);
                IOObjectRelease(result);
                result = 0;
                break;
            }
            result = candidate;
        } else IOObjectRelease(candidate);
    }
    IOObjectRelease(it);
    return result;
}

int main(int argc, const char **argv) {
    @autoreleasepool {
        const bool report = argc == 2 && !strcmp(argv[1], "--report");
        if (argc != 1 && !report) return 64;
        CGDirectDisplayID display = CGMainDisplayID();
        CGDisplayModeRef mode = CGDisplayCopyDisplayMode(display);
        if (!mode) { fprintf(stderr, "No main display mode\n"); return 1; }
        uint32_t flags = CGDisplayModeGetIOFlags(mode);
        printf("CG display=%u builtIn=%d size=%zux%zu hz=%.3f flags=%#x acceleratorBacked=%d\n",
               display, CGDisplayIsBuiltin(display), CGDisplayModeGetPixelWidth(mode),
               CGDisplayModeGetPixelHeight(mode), CGDisplayModeGetRefreshRate(mode), flags,
               !!(flags & kDisplayModeAcceleratorBackedFlag));
        CGDisplayModeRelease(mode);
        io_service_t fb = bootFramebuffer();
        if (!fb) { fprintf(stderr, "No unique .Display_boot\n"); return 1; }
        io_service_t accel = 0;
        UInt32 idx = UINT32_MAX;
        IOReturn kr = IOAccelFindAccelerator(fb, &accel, &idx);
        id path = property(fb, CFSTR(kIOAccelTypesKey));
        id index = property(fb, CFSTR(kIOAccelIndexKey));
        io_service_t link = IOServiceGetMatchingService(kIOMainPortDefault, IOServiceMatching("IntelGtDisplayLink"));
        io_registry_entry_t bridge = 0;
        if (link) IORegistryEntryGetParentEntry(link, kIOServicePlane, &bridge);
        uint64_t bridgeID = entryID(bridge);
        printf("IOKit fb=%#" PRIx64 " link=%s bridge=%#" PRIx64 " path=%s index=%s\n",
               entryID(fb), [property(link, CFSTR("IGGTDisplayLinkState")) description].UTF8String ?: "absent",
               bridgeID, [path description].UTF8String ?: "absent", [index description].UTF8String ?: "absent");
        printf("IOAccelFindAccelerator kr=%#x accelerator=%#" PRIx64 " index=%u\n", kr, entryID(accel), idx);
        id<MTLDevice> device = MTLCreateSystemDefaultDevice();
        id<MTLDevice> current = CGDirectDisplayCopyCurrentMetalDevice(display);
        printf("Metal devices=%zu default=%#" PRIx64 " currentDisplay=%#" PRIx64 " name=%s\n",
               (size_t)MTLCopyAllDevices().count, device.registryID, current.registryID,
               device.name.UTF8String ?: "nil");
        bool linked = bridgeID && !kr && idx == 0 && bridgeID == entryID(accel) &&
            IOObjectConformsTo(bridge, "IntelGtAcceleratorBridge") &&
            [path isKindOfClass:NSString.class] && [index isEqual:@0];
        bool app = bridgeID && device.registryID == bridgeID;
        bool active = bridgeID && current.registryID == bridgeID;
        printf("RESULT framebufferLink=%d defaultMatches=%d displayMatches=%d\n", linked, app, active);
        if (bridge) IOObjectRelease(bridge);
        if (link) IOObjectRelease(link);
        if (accel) IOObjectRelease(accel);
        IOObjectRelease(fb);
        if (report) return 0;
        return !linked ? 2 : !app ? 3 : !active ? 4 : 0;
    }
}
