// SPDX-License-Identifier: MIT
#include "IntelGtRcsTriangleABI.h"
#include "IntelGtBlitABI.h"

#include <CoreFoundation/CoreFoundation.h>
#include <IOKit/IOKitLib.h>
#include <mach/mach.h>
#include <cstdio>
#include <cstring>

static void step(const char *message) {
    std::printf("STEP %s\n", message);
    std::fflush(stdout);
}

int main(int argc, char **argv) {
    if (argc != 2 || (std::strcmp(argv[1], "setup") && std::strcmp(argv[1], "draw"))) {
        std::fputs("Usage: iggt-rcs-triangle setup|draw\n", stderr);
        return 64;
    }
    const uint64_t draw = std::strcmp(argv[1], "draw") == 0;
    step("01 find isolated IntelGtBringup service");
    const auto service = IOServiceGetMatchingService(kIOMainPortDefault,
                                                       IOServiceMatching("IntelGtBringup"));
    if (!service) return 1;
    auto property = IORegistryEntryCreateCFProperty(service, CFSTR("GTRcsTriangleRequested"),
                                                     kCFAllocatorDefault, 0);
    const bool enabled = property == kCFBooleanTrue;
    if (property) CFRelease(property);
    if (!enabled) {
        IOObjectRelease(service);
        std::fputs("An isolated RCS triangle runtime window is required\n", stderr);
        return 1;
    }
    step("02 open administrator user client");
    io_connect_t connection = IO_OBJECT_NULL;
    auto result = IOServiceOpen(service, mach_task_self(), IGGT_CLIENT_TYPE_LEGACY, &connection);
    IOObjectRelease(service);
    if (result == KERN_SUCCESS) {
        step(draw ? "03 submit setup and one GPU draw" : "03 submit setup only");
        result = IOConnectCallScalarMethod(connection, IGGT_TRIANGLE_PROOF_SELECTOR,
                                           &draw, 1, nullptr, nullptr);
        IOServiceClose(connection);
    }
    if (result != KERN_SUCCESS) {
        std::fprintf(stderr, "RCS triangle returned 0x%x\n", static_cast<unsigned>(result));
        return 1;
    }
    step("04 driver verified checkpoints, target, retirement and release");
    std::puts(draw ? "PASS: RCS triangle, 357 exact BGRA8 pixels, 134 red, padding intact" :
                     "PASS: RCS 3D setup retired and released, target untouched");
    return 0;
}
