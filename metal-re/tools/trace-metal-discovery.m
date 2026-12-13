// Trace IOKit discovery calls in this standalone Metal probe process.
#include <CoreFoundation/CoreFoundation.h>
#include <IOKit/IOKitLib.h>
#include <stdio.h>

#ifdef TRACE_IOKIT
#import <Foundation/Foundation.h>
#include <objc/runtime.h>
#include <dlfcn.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#define INTERPOSE(replacement, original) \
    __attribute__((used,section("__DATA,__interpose"))) \
    static const struct { const void *replacement; const void *original; } \
    pair_##original = { (const void *)&replacement, (const void *)&original };

static void logMatch(const char *operation, CFDictionaryRef match) {
    fprintf(stderr,"[discovery] %s\n",operation);
    if (match) CFShow(match);
}

static CFMutableDictionaryRef traceServiceMatching(const char *name) {
    fprintf(stderr,"[discovery] IOServiceMatching(%s)\n",name ? name : "(null)");
    return IOServiceMatching(name);
}
INTERPOSE(traceServiceMatching, IOServiceMatching)

static kern_return_t traceMatchingServices(mach_port_t port,
                                          CFDictionaryRef match, io_iterator_t *iterator) {
    logMatch("IOServiceGetMatchingServices",match);
    return IOServiceGetMatchingServices(port,match,iterator);
}
INTERPOSE(traceMatchingServices, IOServiceGetMatchingServices)

static io_service_t traceMatchingService(mach_port_t port, CFDictionaryRef match) {
    logMatch("IOServiceGetMatchingService",match);
    return IOServiceGetMatchingService(port,match);
}
INTERPOSE(traceMatchingService, IOServiceGetMatchingService)

static kern_return_t traceMatchingNotification(IONotificationPortRef port, const char *type,
    CFDictionaryRef match, IOServiceMatchingCallback callback, void *refcon,
    io_iterator_t *iterator) {
    logMatch("IOServiceAddMatchingNotification",match);
    return IOServiceAddMatchingNotification(port,type,match,callback,refcon,iterator);
}
INTERPOSE(traceMatchingNotification, IOServiceAddMatchingNotification)

static void logAcceleratorProperty(io_registry_entry_t entry, CFStringRef name) {
    if (!name || !IOObjectConformsTo(entry,"IOAccelerator")) return;
    char key[256];
    if (CFStringGetCString(name,key,sizeof(key),kCFStringEncodingUTF8))
        fprintf(stderr,"[discovery] accelerator property: %s\n",key);
}

// These overrides affect only this standalone process and only the bridge we
// own. The IORegistry and other Metal processes keep their original values.
static CFTypeRef probePluginProperty(io_registry_entry_t entry, CFStringRef name,
                                     CFAllocatorRef allocator) {
    const char *probe=getenv("IGGT_PROBE_PLUGIN_NAME");
    io_name_t serviceClass;
    if (!probe || !name ||
        IOObjectGetClass(entry,serviceClass)!=KERN_SUCCESS ||
        strcmp(serviceClass,"IntelGtAcceleratorBridge")!=0)
        return NULL;
    if (CFEqual(name,CFSTR("MetalPluginName"))) {
        fprintf(stderr,"[discovery] process-local MetalPluginName=%s\n",probe);
        return CFStringCreateWithCString(allocator,probe,kCFStringEncodingUTF8);
    }
    const char *deviceClass=getenv("IGGT_PROBE_PLUGIN_CLASS");
    if (deviceClass && CFEqual(name,CFSTR("MetalPluginClassName"))) {
        fprintf(stderr,"[discovery] process-local MetalPluginClassName=%s\n",deviceClass);
        return CFStringCreateWithCString(allocator,deviceClass,kCFStringEncodingUTF8);
    }
    return NULL;
}

static CFTypeRef traceCreateProperty(io_registry_entry_t entry, CFStringRef name,
                                    CFAllocatorRef allocator, IOOptionBits options) {
    logAcceleratorProperty(entry,name);
    CFTypeRef probe=probePluginProperty(entry,name,allocator);
    if (probe) return probe;
    return IORegistryEntryCreateCFProperty(entry,name,allocator,options);
}
INTERPOSE(traceCreateProperty, IORegistryEntryCreateCFProperty)

static CFTypeRef traceSearchProperty(io_registry_entry_t entry, const io_name_t plane,
                                    CFStringRef name, CFAllocatorRef allocator,
                                    IOOptionBits options) {
    logAcceleratorProperty(entry,name);
    CFTypeRef probe=probePluginProperty(entry,name,allocator);
    if (probe) return probe;
    return IORegistryEntrySearchCFProperty(entry,plane,name,allocator,options);
}
INTERPOSE(traceSearchProperty, IORegistryEntrySearchCFProperty)

static kern_return_t traceAllProperties(io_registry_entry_t entry,
                                      CFMutableDictionaryRef *properties,
                                      CFAllocatorRef allocator, IOOptionBits options) {
    if (IOObjectConformsTo(entry,"IOAccelerator"))
        fprintf(stderr,"[discovery] accelerator property dictionary requested\n");
    return IORegistryEntryCreateCFProperties(entry,properties,allocator,options);
}
INTERPOSE(traceAllProperties, IORegistryEntryCreateCFProperties)

static void *probeHandle;
static void *traceDlopen(const char *path, int mode) {
    const char *probe=getenv("IGGT_PROBE_PLUGIN_NAME");
    if (!path || !probe || !strstr(path,probe)) return dlopen(path,mode);
    fprintf(stderr,"[discovery] plugin dlopen: %s\n",path);
    const char *local=getenv("IGGT_PROBE_PLUGIN_BINARY");
    if (local && local[0]=='/') {
        fprintf(stderr,"[discovery] loading local probe binary: %s\n",local);
        probeHandle=dlopen(local,mode);
    } else {
        probeHandle=dlopen(path,mode);
    }
    return probeHandle;
}
INTERPOSE(traceDlopen, dlopen)

static void *traceDlsym(void *handle, const char *symbol) {
    if (probeHandle && handle==probeHandle)
        fprintf(stderr,"[discovery] plugin symbol: %s\n",symbol);
    return dlsym(handle,symbol);
}
INTERPOSE(traceDlsym, dlsym)

static bool isProbePath(const char *path) {
    const char *probe=getenv("IGGT_PROBE_PLUGIN_NAME");
    return probe && path && strstr(path,probe);
}

static bool tracePreflight(const char *path) {
    if (isProbePath(path)) {
        fprintf(stderr,"[discovery] plugin dlopen_preflight: %s\n",path);
        const char *local=getenv("IGGT_PROBE_PLUGIN_BINARY");
        if (local && local[0]=='/') path=local;
    }
    return dlopen_preflight(path);
}
INTERPOSE(tracePreflight, dlopen_preflight)

static int traceStat(const char *path, struct stat *out) {
    if (isProbePath(path)) {
        fprintf(stderr,"[discovery] plugin stat: %s\n",path);
        const char *local=getenv("IGGT_PROBE_PLUGIN_BUNDLE");
        const size_t len=strlen(path);
        if (local && local[0]=='/' && len>=7 && strcmp(path+len-7,".bundle")==0)
            path=local;
    }
    return stat(path,out);
}
INTERPOSE(traceStat, stat)

static int traceAccess(const char *path, int mode) {
    if (isProbePath(path)) fprintf(stderr,"[discovery] plugin access: %s\n",path);
    return access(path,mode);
}
INTERPOSE(traceAccess, access)

static id (*originalBundleWithPath)(id,SEL,NSString *);
static id (*originalBundleWithURL)(id,SEL,NSURL *);
static id (*originalServiceInit)(id,SEL,io_service_t,Class);
static id (*originalDescriptorInit)(id,SEL,io_service_t,Class);

static bool probePath(NSString *path) {
    const char *probe=getenv("IGGT_PROBE_PLUGIN_NAME");
    const char *value=path.fileSystemRepresentation;
    return probe && value && strstr(value,probe);
}

static id traceBundleWithPath(id receiver, SEL selector, NSString *path) {
    if (probePath(path)) {
        fprintf(stderr,"[discovery] NSBundle path: %s\n",path.fileSystemRepresentation);
        const char *local=getenv("IGGT_PROBE_PLUGIN_BUNDLE");
        if (local && local[0]=='/') path=[NSString stringWithUTF8String:local];
    }
    return originalBundleWithPath(receiver,selector,path);
}

static id traceBundleWithURL(id receiver, SEL selector, NSURL *url) {
    if (probePath(url.path)) {
        fprintf(stderr,"[discovery] NSBundle URL path: %s\n",url.path.fileSystemRepresentation);
        const char *local=getenv("IGGT_PROBE_PLUGIN_BUNDLE");
        if (local && local[0]=='/')
            url=[NSURL fileURLWithPath:[NSString stringWithUTF8String:local]];
    }
    return originalBundleWithURL(receiver,selector,url);
}

static id traceServiceInit(id receiver, SEL selector, io_service_t port, Class deviceClass) {
    fprintf(stderr,"[discovery] accelerator service initializer: port=0x%x class=%s\n",
            port,deviceClass ? class_getName(deviceClass) : "(nil)");
    return originalServiceInit(receiver,selector,port,deviceClass);
}

static id traceDescriptorInit(id receiver, SEL selector, io_service_t port, Class deviceClass) {
    fprintf(stderr,"[discovery] accelerator descriptor initializer: port=0x%x class=%s\n",
            port,deviceClass ? class_getName(deviceClass) : "(nil)");
    return originalDescriptorInit(receiver,selector,port,deviceClass);
}

static Method matchInitializer(const char *name) {
    Class cls=objc_lookUpClass(name);
    Method method=cls ? class_getInstanceMethod(cls,sel_registerName("initWithAcceleratorPort:deviceClass:")) : NULL;
    if (!method) return NULL;
    const char *encoding=method_getTypeEncoding(method);
    fprintf(stderr,"[discovery] %s initializer encoding: %s\n",name,encoding);
    return strcmp(encoding,"@28@0:8I16#20")==0 ? method : NULL;
}

__attribute__((constructor)) static void traceReady(void) {
    fprintf(stderr,"[discovery] IOKit trace loaded\n");
    if (getenv("IGGT_PROBE_PLUGIN_NAME")) {
        Method path=class_getClassMethod([NSBundle class],@selector(bundleWithPath:));
        Method url=class_getClassMethod([NSBundle class],@selector(bundleWithURL:));
        if (path) originalBundleWithPath=(void *)method_setImplementation(path,(IMP)traceBundleWithPath);
        if (url) originalBundleWithURL=(void *)method_setImplementation(url,(IMP)traceBundleWithURL);
        Method service=matchInitializer("MTLIOAccelService");
        Method descriptor=matchInitializer("MTLIOAccelServiceDescriptor");
        if (service) originalServiceInit=(void *)method_setImplementation(service,(IMP)traceServiceInit);
        if (descriptor) originalDescriptorInit=(void *)method_setImplementation(descriptor,(IMP)traceDescriptorInit);
    }
}
#else
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>

int main(void) {
    @autoreleasepool {
        NSArray<id<MTLDevice>> *devices=MTLCopyAllDevices();
        printf("Metal devices: %lu\n",(unsigned long)devices.count);
        for (id<MTLDevice> device in devices) {
            printf("  %s, registry ID 0x%llx\n",device.name.UTF8String,
                   (unsigned long long)device.registryID);
        }
        printf("Default device: %s\n",MTLCreateSystemDefaultDevice().name.UTF8String ?: "none");
    }
    return 0;
}
#endif
