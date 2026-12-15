// SPDX-License-Identifier: MIT
// The same 25G342 framework calls run against either the isolated IOKit
// service or the test executable's in-process model. No Metal work is sent.
#import <Foundation/Foundation.h>
#import <IOKit/IOKitLib.h>
#import <Metal/Metal.h>
#include <dlfcn.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <unistd.h>
#include "IntelGtConnection.hpp"

using namespace IntelGtConnection;
using Ref = void *;
static void *framework;

template<typename T> static T symbol(const char *name) {
    T value=reinterpret_cast<T>(dlsym(framework,name));
    if (!value) { fprintf(stderr,"Missing IOAccelerator symbol %s\n",name); exit(2); }
    return value;
}

#ifdef IGGT_REPLAY
extern void startReplay(io_service_t port, const char *fault);
extern bool finishReplay(bool requireQueue);
#endif

// 25G342 IOAccelerator.framework 73DFBA90. Check the opaque CF object with
// the framework's own getters before letting it initialize the next stage.
static int exercise(io_service_t service, const char *fault) {
    auto makeDevice=symbol<Ref (*)(io_service_t,const char *)>("IOAccelDeviceCreateWithAPIProperty");
    auto getName=symbol<kern_return_t (*)(Ref,char *,size_t)>("IOAccelDeviceGetName");
    auto getConfig=symbol<kern_return_t (*)(Ref,U32 *,U32 *,U64 *,U64 *,U32 *)>("IOAccelDeviceGetConfig64");
    auto getSize=symbol<kern_return_t (*)(Ref,U64 *)>("IOAccelDeviceGetSharedMemorySize");
    auto testEvent=symbol<int (*)(Ref,const U64 *)>("IOAccelDeviceTestEventFast");
    auto makeShared=symbol<Ref (*)(Ref)>("IOAccelSharedCreate");
    auto setup=symbol<kern_return_t (*)(Ref)>("IOAccelSharedSetupDirtyRing");
    auto makeQueue=symbol<Ref (*)(Ref)>("IOAccelCommandQueueCreate");
    auto deviceID=symbol<U64 (*)(Ref)>("IOAccelDeviceGetGlobalTraceObjectID");
    auto sharedID=symbol<U64 (*)(Ref)>("IOAccelSharedGetGlobalTraceObjectID");
    auto queueID=symbol<U64 (*)(Ref)>("IOAccelCommandQueueGetGlobalTraceObjectID");
    auto dropDevice=symbol<void (*)(Ref)>("IOAccelDeviceRelease");
    auto dropShared=symbol<void (*)(Ref)>("IOAccelSharedRelease");
    auto dropQueue=symbol<void (*)(Ref)>("IOAccelCommandQueueRelease");
    Ref device=makeDevice(service,"Metal");
    if (!device) return !strcmp(fault,"events") || !strcmp(fault,"config") ? 0 : 3;
    U32 flags=~0u,bits=~0u,index=~0u;
    U64 texture=~0ULL,video=~0ULL,sharedBytes=~0ULL;
    char name[64]={};
    U64 event[8];
    memset(event,0xff,sizeof(event));
    event[0]=0;
    const auto trace=deviceID(device);
    int result=4;
    Ref shared=nullptr,queue=nullptr;
    do {
        if (!trace || getName(device,name,sizeof(name)) ||
            strcmp(name,"IntelGt Tiger Lake (connection test)") ||
            getConfig(device,&flags,&bits,&texture,&video,&index) || getSize(device,&sharedBytes) ||
            flags || bits || texture || video || index || sharedBytes || !testEvent(device,event)) break;
        event[0]=1ULL<<32;
        if (testEvent(device,event)) break;
        shared=makeShared(device);
        if (!shared || !sharedID(shared) || sharedID(shared)==trace) break;
        if (setup(shared)) {
            if (!strcmp(fault,"ring")) result=0;
            break;
        }
        queue=makeQueue(shared);
        if (!queue) {
            if (!strcmp(fault,"link") || !strcmp(fault,"notify")) result=0;
            break;
        }
        const auto qid=queueID(queue);
        if (*fault || !qid || qid==trace || qid==sharedID(shared)) break;
        printf("%s device=%#llx shared=%#llx queue=%#llx idle stamp=0 next stamp=pending\n",
               name,trace,sharedID(shared),qid);
        result=0;
    } while (false);
    if (queue) dropQueue(queue);
    if (shared) dropShared(shared);
    dropDevice(device);
    return result;
}

@protocol DeviceFactory
- (instancetype)initWithAcceleratorPort:(io_service_t)port;
@end

static int intelDevice(io_service_t port) {
    NSBundle *bundle=[NSBundle bundleWithPath:@"/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle"];
    NSError *error=nil;
    if (![bundle loadAndReturnError:&error]) { fprintf(stderr,"%s\n",error.localizedDescription.UTF8String); return 5; }
    Class cls=bundle.principalClass;
    if (![NSStringFromClass(cls) isEqual:@"MTLIGAccelDevice"] ||
        ![cls instancesRespondToSelector:@selector(initWithAcceleratorPort:)]) return 6;
    id<MTLDevice> device=(id<MTLDevice>)[(id<DeviceFactory>)[cls alloc] initWithAcceleratorPort:port];
    printf("Ice Lake factory returned %s\n",device ? NSStringFromClass(device.class).UTF8String : "nil");
    return device ? 0 : 7;
}

int main(int argc, const char **argv) {
    @autoreleasepool {
        setbuf(stdout,nullptr);
        if (geteuid()==0 || argc>2 || (argc==2 && strcmp(argv[1],"--icl"))) return 64;
        alarm(20);
        framework=dlopen("/System/Library/PrivateFrameworks/IOAccelerator.framework/IOAccelerator",RTLD_NOW|RTLD_LOCAL);
        if (!framework) { fprintf(stderr,"%s\n",dlerror()); return 1; }
#ifdef IGGT_REPLAY
        const char *service="IntelGtAcceleratorBridge";
        CFStringRef key=CFSTR("IntelGtBridgeABI");
        puts("Process-local connection replay with synthetic pages");
#else
        const char *service="IntelGtNativeTest";
        CFStringRef key=CFSTR("IntelGtNativeTestABI");
        puts("Live isolated IOKit service");
#endif
        io_service_t port=IOServiceGetMatchingService(kIOMainPortDefault,IOServiceMatching(service));
        if (!port || !IOObjectConformsTo(port,service)) { fprintf(stderr,"No %s\n",service); return 1; }
        id abi=CFBridgingRelease(IORegistryEntryCreateCFProperty(port,key,kCFAllocatorDefault,0));
        if (![@1 isEqual:abi]) { IOObjectRelease(port); return 1; }
        int result=0;
#ifdef IGGT_REPLAY
        const char *cases[]={"","events","config","ring","link","notify",""};
        for (auto fault : cases) {
            startReplay(port,fault);
            @autoreleasepool { result=argc==2 ? intelDevice(port) : exercise(port,fault); }
            if (!finishReplay(argc==1 && !*fault)) return 8;
            if (result || argc==2) break;
        }
#else
        result=argc==2 ? intelDevice(port) : exercise(port,"");
#endif
        IOObjectRelease(port);
        return result;
    }
}
