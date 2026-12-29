// SPDX-License-Identifier: MIT
// Cross-check the display lookup against the actual IORegistry bridge. A
// successful default-device lookup alone says nothing about the compositor.
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#import <CoreGraphics/CoreGraphics.h>
#import <CoreGraphics/CGDirectDisplayMetal.h>
#import <CoreVideo/CoreVideo.h>
#import <IOKit/IOKitLib.h>
#import <IOKit/graphics/IOGraphicsInterface.h>
#import <IOKit/graphics/IOFramebufferShared.h>
#include <inttypes.h>
#include <stddef.h>

static uint64_t entryID(io_registry_entry_t entry) {
    uint64_t number = 0;
    if (!entry || IORegistryEntryGetRegistryEntryID(entry, &number) != KERN_SUCCESS) return 0;
    return number;
}

static id property(io_registry_entry_t entry, CFStringRef key) {
    if (!entry) return nil;
    return CFBridgingRelease(IORegistryEntryCreateCFProperty(entry, key, kCFAllocatorDefault, 0));
}

static io_service_t panelFramebuffer(void) {
    io_iterator_t it = IO_OBJECT_NULL;
    if (IOServiceGetMatchingServices(kIOMainPortDefault, IOServiceMatching("IOFramebuffer"), &it)) return 0;
    io_service_t result = 0, candidate;
    while ((candidate = IOIteratorNext(it))) {
        io_name_t name = {};
        if ((IOObjectConformsTo(candidate, "IONDRVFramebuffer") &&
             !IORegistryEntryGetName(candidate, name) &&
             (!strcmp(name, ".Display_boot") || !strcmp(name, "IONDRVFramebuffer"))) ||
            (IOObjectConformsTo(candidate, "IntelGtPanel") && [property(candidate, CFSTR("IGGTPanelABI")) isEqual:@1])) {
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

// A display link can be driven by a software timer on the boot framebuffer.
// Measure its callbacks separately from the refresh rate advertised by IOKit.
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
// Inspect the VBL fields of the existing shared block on the inherited display.
// Only the shared connection is needed. WindowServer owns the framebuffer.
typedef struct {
    io_connect_t connection;
    mach_vm_address_t address;
    mach_vm_size_t size;
    const StdFBShmem_t *shared;
    uint64_t startCount, startTime;
} VBLObservation;

static void beginVBL(io_service_t fb, VBLObservation *vbl) {
    kern_return_t kr = IOServiceOpen(fb, mach_task_self(), kIOFBSharedConnectType, &vbl->connection);
    if (kr != KERN_SUCCESS) { printf("IOFB VBL unavailable: open=%#x\n", kr); return; }
    kr = IOConnectMapMemory64(vbl->connection, kIOFBCursorMemory, mach_task_self(),
                              &vbl->address, &vbl->size, kIOMapAnywhere | kIOMapReadOnly);
    if (kr != KERN_SUCCESS) { printf("IOFB VBL unavailable: map=%#x\n", kr); return; }
    const size_t minimum = offsetof(StdFBShmem_t, vblCount) + sizeof(vbl->shared->vblCount);
    if (!vbl->address || vbl->size < minimum) { puts("IOFB VBL unavailable: short mapping"); return; }
    const StdFBShmem_t *block = (const StdFBShmem_t *)(uintptr_t)vbl->address;
    const int version = block->version & kIOFBShmemVersionMask;
    const int bytes = block->structSize;
    printf("IOFB shared version=%d bytes=%d\n", version, bytes);
    if ((version != kIOFBTenPtOneShmemVersion && version != kIOFBTenPtTwoShmemVersion) ||
        bytes < (int)minimum || (size_t)bytes > vbl->size) {
        puts("IOFB VBL unavailable: unknown shared layout");
        return;
    }
    vbl->shared = block;
    vbl->startTime = CVGetCurrentHostTime();
    vbl->startCount = block->vblCount;
}

static void endVBL(VBLObservation *vbl) {
    if (vbl->shared) {
        uint64_t endCount = vbl->shared->vblCount;
        uint64_t endTime = CVGetCurrentHostTime();
        printf("IOFB VBL start=%" PRIu64 " end=%" PRIu64, vbl->startCount, endCount);
        if (endTime <= vbl->startTime || endCount < vbl->startCount) puts(" discontinuity");
        else {
            double seconds = (endTime - vbl->startTime) / CVGetHostClockFrequency();
            printf(" elapsed=%.3fs", seconds);
            if (endCount == vbl->startCount) puts(" no advance");
            else printf(" counterHz=%.3f\n", (endCount - vbl->startCount) / seconds);
        }
    }
    if (vbl->address) IOConnectUnmapMemory64(vbl->connection, kIOFBCursorMemory, mach_task_self(), vbl->address);
    if (vbl->connection) IOServiceClose(vbl->connection);
}

static void sampleTiming(CGDirectDisplayID display, io_service_t fb, unsigned goal) {
    NSDictionary *config = property(fb, CFSTR("IOFBConfig"));
    if (![config isKindOfClass:NSDictionary.class]) config = nil;
    printf("IOFB0Hz=%s IOFBNeedsRefresh=%s IOFBCurrentPixelClock=%s IOFBCurrentPixelCount=%s\n",
           [config[@"IOFB0Hz"] description].UTF8String ?: "absent",
           [property(fb, CFSTR("IOFBNeedsRefresh")) description].UTF8String ?: "absent",
           [property(fb, CFSTR("IOFBCurrentPixelClock")) description].UTF8String ?: "absent",
           [property(fb, CFSTR("IOFBCurrentPixelCount")) description].UTF8String ?: "absent");
    CVDisplayLinkRef link = NULL;
    CVReturn result = CVDisplayLinkCreateWithCGDisplay(display, &link);
    if (result || !link) { printf("CVDisplayLink create=%d\n", result); return; }
    CVTime nominal = CVDisplayLinkGetNominalOutputVideoRefreshPeriod(link);
    double hz = nominal.timeValue > 0 && nominal.timeScale > 0 && !(nominal.flags & kCVTimeIsIndefinite)
              ? (double)nominal.timeScale / nominal.timeValue : 0;
    dispatch_semaphore_t done = dispatch_semaphore_create(0);
    __block uint64_t first = 0, last = 0;
    __block unsigned count = 0;
    result = CVDisplayLinkSetOutputHandler(link, ^CVReturn(CVDisplayLinkRef sender,
        const CVTimeStamp *now, const CVTimeStamp *output, CVOptionFlags inFlags, CVOptionFlags *outFlags) {
        (void)sender; (void)now; (void)output; (void)inFlags; (void)outFlags;
        if (count < goal) {
            last = CVGetCurrentHostTime();
            if (!count) first = last;
            if (++count == goal) dispatch_semaphore_signal(done);
        }
        return kCVReturnSuccess;
    });
    if (!result) result = CVDisplayLinkStart(link);
    if (result) printf("CVDisplayLink setup=%d nominalHz=%.3f\n", result, hz);
    else {
        VBLObservation vbl = {};
        beginVBL(fb, &vbl);
        long timeout = dispatch_semaphore_wait(done, dispatch_time(DISPATCH_TIME_NOW,
                                               (goal > 61 ? 5 : 3) * NSEC_PER_SEC));
        endVBL(&vbl);
        double actual = CVDisplayLinkGetActualOutputVideoRefreshPeriod(link);
        CVDisplayLinkStop(link);
        double measured = count > 1 && last > first ? (count - 1) * CVGetHostClockFrequency() / (last - first) : 0;
        printf("CVDisplayLink nominalHz=%.3f reportedHz=%.3f callbacks=%u callbackHz=%.3f timeout=%d\n",
               hz, actual > 0 ? 1.0 / actual : 0, count, measured, timeout != 0);
    }
    CVDisplayLinkRelease(link);
}
#pragma clang diagnostic pop

int main(int argc, const char **argv) {
    @autoreleasepool {
        const bool report = argc == 2 && !strcmp(argv[1], "--report");
        const bool panel = argc == 2 && !strcmp(argv[1], "--panel");
        const bool timing = panel || (argc == 2 && !strcmp(argv[1], "--timing"));
        if (argc != 1 && !report && !timing) return 64;
        CGDirectDisplayID display = CGMainDisplayID();
        CGDisplayModeRef mode = CGDisplayCopyDisplayMode(display);
        if (!mode) { fprintf(stderr, "No main display mode\n"); return 1; }
        uint32_t flags = CGDisplayModeGetIOFlags(mode);
        printf("CG display=%u builtIn=%d size=%zux%zu hz=%.3f flags=%#x acceleratorBacked=%d\n",
               display, CGDisplayIsBuiltin(display), CGDisplayModeGetPixelWidth(mode),
               CGDisplayModeGetPixelHeight(mode), CGDisplayModeGetRefreshRate(mode), flags,
               !!(flags & kDisplayModeAcceleratorBackedFlag));
        CGDisplayModeRelease(mode);
        io_service_t fb = panelFramebuffer();
        if (!fb) { fprintf(stderr, "No unique Intel panel or boot framebuffer\n"); return 1; }
        const bool native = IOObjectConformsTo(fb, "IntelGtPanel");
        if (native) {
            printf("IntelGtPanel VBL source=%s delivered=%s missed=%s\n",
                   [property(fb, CFSTR("IGGTPanelVBLState")) description].UTF8String ?: "unavailable",
                   [property(fb, CFSTR("IGGTPanelDelivered")) description].UTF8String ?: "unavailable",
                   [property(fb, CFSTR("IGGTPanelMissed")) description].UTF8String ?: "unavailable");
        }
        io_service_t accel = 0;
        UInt32 idx = UINT32_MAX;
        IOReturn kr = IOAccelFindAccelerator(fb, &accel, &idx);
        id path = property(fb, CFSTR(kIOAccelTypesKey));
        id index = property(fb, CFSTR(kIOAccelIndexKey));
        id revision = property(fb, CFSTR("IOAccelRevision"));
        io_service_t link = IOServiceGetMatchingService(kIOMainPortDefault, IOServiceMatching("IntelGtDisplayLink"));
        io_registry_entry_t bridge = 0;
        if (link) IORegistryEntryGetParentEntry(link, kIOServicePlane, &bridge);
        uint64_t bridgeID = entryID(bridge);
        printf("IOKit fb=%#" PRIx64 " link=%s bridge=%#" PRIx64 " path=%s index=%s revision=%s\n",
               entryID(fb), [property(link, CFSTR("IGGTDisplayLinkState")) description].UTF8String ?: "absent",
               bridgeID, [path description].UTF8String ?: "absent", [index description].UTF8String ?: "absent",
               [revision description].UTF8String ?: "absent");
        printf("IOAccelFindAccelerator kr=%#x accelerator=%#" PRIx64 " index=%u\n", kr, entryID(accel), idx);
        id<MTLDevice> device = MTLCreateSystemDefaultDevice();
        id<MTLDevice> current = CGDirectDisplayCopyCurrentMetalDevice(display);
        printf("Metal devices=%zu default=%#" PRIx64 " currentDisplay=%#" PRIx64 " name=%s\n",
               (size_t)MTLCopyAllDevices().count, device.registryID, current.registryID,
               device.name.UTF8String ?: "nil");
        bool linked = bridgeID && !kr && idx == 0 && bridgeID == entryID(accel) &&
            (IOObjectConformsTo(bridge, "IntelGtAcceleratorBridge") ||
             IOObjectConformsTo(bridge, "IntelGtNativeAccelerator")) &&
            [path isKindOfClass:NSString.class] && [index isEqual:@0];
        bool app = bridgeID && device.registryID == bridgeID;
        bool active = bridgeID && current.registryID == bridgeID;
        printf("RESULT framebufferLink=%d defaultMatches=%d displayMatches=%d\n", linked, app, active);
        // IntelGtPanel publishes counters every 144 callbacks. Observe more
        // than two publication periods, even if the sample begins mid-frame.
        if (timing) sampleTiming(display, fb, panel && native ? 361 : 61);
        if (bridge) IOObjectRelease(bridge);
        if (link) IOObjectRelease(link);
        if (accel) IOObjectRelease(accel);
        IOObjectRelease(fb);
        if (report) return 0;
        if (panel && !native) { fprintf(stderr,"Generic framebuffer active\n"); return 5; }
        return !linked ? 2 : !app ? 3 : !active ? 4 : 0;
    }
}
