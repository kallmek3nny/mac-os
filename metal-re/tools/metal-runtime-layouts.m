#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#import <objc/runtime.h>
#include <dlfcn.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <sys/sysctl.h>

static bool checkSize(Class cls, size_t expected) {
    size_t actual = cls ? class_getInstanceSize(cls) : 0;
    printf("%s %s instance_size=%zu expected=%zu\n", actual == expected ? "PASS" : "FAIL",
           cls ? class_getName(cls) : "(missing class)", actual, expected);
    return actual == expected;
}

static bool checkIvar(Class cls, const char *name, ptrdiff_t expectedOffset,
                      const char *expectedType) {
    Ivar ivar = cls ? class_getInstanceVariable(cls, name) : NULL;
    ptrdiff_t offset = ivar ? ivar_getOffset(ivar) : -1;
    const char *type = ivar ? ivar_getTypeEncoding(ivar) : "";
    bool pass = offset == expectedOffset && strcmp(type, expectedType) == 0;
    printf("%s %s.%s offset=%td type=%s expected_offset=%td expected_type=%s\n",
           pass ? "PASS" : "FAIL", cls ? class_getName(cls) : "(missing class)", name,
           offset, type, expectedOffset, expectedType);
    return pass;
}

int main(void) {
    @autoreleasepool {
        char build[64] = {0};
        size_t length = sizeof(build);
        if (sysctlbyname("kern.osversion", build, &length, NULL, 0) != 0) {
            perror("kern.osversion");
            return 1;
        }
        bool goldenGate = strcmp(build, "26B131") == 0;
        if (!goldenGate && strcmp(build, "25G83") != 0 && strcmp(build, "25G342") != 0) {
            fprintf(stderr, "No layout expectations for build %s\n", build);
            return 2;
        }
        NSArray<id<MTLDevice>> *devices = MTLCopyAllDevices();
        printf("build=%s metalDeviceCount=%lu defaultDevice=%s\n", build,
               (unsigned long)devices.count, MTLCreateSystemDefaultDevice().name.UTF8String ?: "none");

        Class descriptor = objc_getClass("MTL4CommandQueueDescriptor");
        bool pass = checkSize(descriptor, goldenGate ? 40 : 32);
        pass &= checkIvar(descriptor, "_qosLevel", goldenGate ? 32 : -1, goldenGate ? "Q" : "");
        bool getter = class_getInstanceMethod(descriptor, sel_registerName("qosLevel")) != NULL;
        bool setter = class_getInstanceMethod(descriptor, sel_registerName("setQosLevel:")) != NULL;
        bool accessorsMatch = getter == goldenGate && setter == goldenGate;
        printf("%s descriptor getter=%d setter=%d\n", accessorsMatch ? "PASS" : "FAIL", getter, setter);
        pass &= accessorsMatch;

        Class device = objc_getClass("_MTLDevice");
        bool createTensor = class_getInstanceMethod(
            device, sel_registerName("newTensorWithDescriptor:attachments:error:")) != NULL;
        bool supportsPlanes = class_getInstanceMethod(device, sel_registerName("supportsMultiPlaneTensors")) != NULL;
        bool tensorMethodsMatch = device && createTensor == goldenGate && supportsPlanes == goldenGate;
        printf("%s device create_tensor_with_attachments=%d supports_multi_plane_tensors=%d\n",
               tensorMethodsMatch ? "PASS" : "FAIL", createTensor, supportsPlanes);
        pass &= tensorMethodsMatch;

        const char *iogpu = "/System/Library/PrivateFrameworks/IOGPU.framework/Versions/A/IOGPU";
        void *handle = dlopen(iogpu, RTLD_LAZY | RTLD_LOCAL);
        if (!handle) {
            fprintf(stderr, "FAIL load IOGPU: %s\n", dlerror());
            return 1;
        }
        Class queue = objc_getClass("IOGPUMetal4CommandQueue");
        if (queue) {
            pass &= checkSize(queue, goldenGate ? 224 : 208);
            pass &= checkIvar(queue, "_qosLevel", 144, "i");
            pass &= checkIvar(queue, "_priority", goldenGate ? 200 : -1, goldenGate ? "Q" : "");
            pass &= checkIvar(queue, "_backgroundPriority", goldenGate ? 208 : -1, goldenGate ? "Q" : "");
        } else {
            puts("FAIL IOGPUMetal4CommandQueue class unavailable after loading IOGPU");
            pass = false;
        }
        dlclose(handle);
        return pass ? 0 : 1;
    }
}
