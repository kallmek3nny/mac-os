// SPDX-License-Identifier: MIT
// The same 25G342 framework calls run against either the isolated IOKit
// service or the test executable's in-process model. Only the explicit blit
// tests request GPU work.
#import <Foundation/Foundation.h>
#import <IOKit/IOKitLib.h>
#import <Metal/Metal.h>
#include <dlfcn.h>
#include <objc/runtime.h>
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
extern bool finishReplay(bool requireQueue, bool intel);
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
- (void)initLimits;
- (NSUInteger)maxTextureWidth2D;
- (NSUInteger)maxTextureHeight2D;
@end

static int intelDevice(io_service_t port, int blit) {
    NSBundle *bundle=[NSBundle bundleWithPath:@"/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle"];
    NSError *error=nil;
    if (![bundle loadAndReturnError:&error]) { fprintf(stderr,"%s\n",error.localizedDescription.UTF8String); return 5; }
    Class cls=bundle.principalClass;
    if (![NSStringFromClass(cls) isEqual:@"MTLIGAccelDevice"] ||
        ![cls instancesRespondToSelector:@selector(initWithAcceleratorPort:)]) return 6;
    id<MTLDevice> device=(id<MTLDevice>)[(id<DeviceFactory>)[cls alloc] initWithAcceleratorPort:port];
    uint64_t expected=0;
    if (IORegistryEntryGetRegistryEntryID(port,&expected) || !expected) return 7;
    printf("Ice Lake factory returned %s registry=%#llx expected=%#llx\n",
           device ? NSStringFromClass(device.class).UTF8String : "nil",device.registryID,expected);
    if (!device || device.registryID!=expected) return 7;
    id<DeviceFactory> limits=(id<DeviceFactory>)device;
    [limits initLimits];
    @autoreleasepool {
        id<MTLBuffer> a=[device newBufferWithLength:65536 options:MTLResourceStorageModeShared];
        id<MTLBuffer> b=[device newBufferWithLength:65536 options:MTLResourceStorageModeShared];
        if (!a.contents || !b.contents || a.contents==b.contents || a.length!=65536 || b.length!=65536) return 11;
        memset(a.contents,0x5a,a.length);
        memset(b.contents,0xa5,b.length);
        for (unsigned i=0;i<65536;++i)
            if (static_cast<unsigned char *>(a.contents)[i]!=0x5a ||
                static_cast<unsigned char *>(b.contents)[i]!=0xa5) return 12;
        printf("%s two independent 64 KiB CPU mappings\n",object_getClassName(a));
        id<MTLCommandQueue> q=[device newCommandQueue];
        printf("Metal queue=%s\n",q ? object_getClassName(q) : "nil");
        if (!q || q.device!=device) return 13;
        if (blit==3) {
            if ([limits maxTextureWidth2D]<128 || [limits maxTextureHeight2D]<64) return 17;
            MTLTextureDescriptor *desc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm
                width:128 height:64 mipmapped:NO];
            desc.storageMode=MTLStorageModeShared;
            desc.usage=MTLTextureUsageShaderRead|MTLTextureUsageRenderTarget;
            id<MTLTexture> t=[device newTextureWithDescriptor:desc];
            if (!t || t.width!=128 || t.height!=64 || t.pixelFormat!=desc.pixelFormat) return 18;
            printf("%s BGRA8 %lux%lu\n",object_getClassName(t),t.width,t.height);
            U32 input[64][128],output[64][128]={};
            for (U32 y=0;y<64;++y) for (U32 x=0;x<128;++x)
                input[y][x]=0xff000000u|(x<<16)|(y<<8)|(x^y);
            const auto region=MTLRegionMake2D(0,0,128,64);
            [t replaceRegion:region mipmapLevel:0 withBytes:input bytesPerRow:512];
            [t getBytes:output bytesPerRow:512 fromRegion:region mipmapLevel:0];
            if (memcmp(input,output,sizeof(input))) return 19;
            puts("PASS native shared BGRA8 texture CPU round trip, 8192 pixels checked");
            return 0;
        }
        if (blit) {
            id<MTLCommandBuffer> cmd=[q commandBuffer];
            id<MTLBlitCommandEncoder> encoder=[cmd blitCommandEncoder];
            if (!encoder) return 14;
            if (blit==1) {
                [encoder fillBuffer:a range:NSMakeRange(256,4096) value:0x32];
                [encoder copyFromBuffer:a sourceOffset:128 toBuffer:b destinationOffset:512 size:8192];
            } else {
                [encoder fillBuffer:b range:NSMakeRange(192,2048) value:0x73];
                [encoder copyFromBuffer:b sourceOffset:64 toBuffer:a destinationOffset:384 size:4096];
            }
            [encoder endEncoding];
            __block unsigned handlers=0;
            [cmd addScheduledHandler:^(id<MTLCommandBuffer> c) { if (!c.error) handlers=1; }];
            [cmd addCompletedHandler:^(id<MTLCommandBuffer> c) {
                if (!c.error && handlers==1 && c.status==MTLCommandBufferStatusCompleted) handlers=2;
            }];
            printf("encoded %s\n",object_getClassName(cmd));
            [cmd commit];
            [cmd waitUntilCompleted];
            if (cmd.status!=MTLCommandBufferStatusCompleted || cmd.error || handlers!=2) return 15;
            for (unsigned i=0;i<65536;++i) {
                const unsigned x=blit==1 ? (i>=256 && i<4352 ? 0x32 : 0x5a) :
                    (i<384 || i>=4480 ? 0x5a : i>=512 && i<2560 ? 0x73 : 0xa5);
                const unsigned y=blit==1 ? (i<512 || i>=8704 ? 0xa5 : i>=640 && i<4736 ? 0x32 : 0x5a) :
                    (i>=192 && i<2240 ? 0x73 : 0xa5);
                if (static_cast<unsigned char *>(a.contents)[i]!=x || static_cast<unsigned char *>(b.contents)[i]!=y)
                    return 16;
            }
            puts("PASS native Metal fill and copy, 131072 bytes checked");
        }
    }
    return 0;
}

int main(int argc, const char **argv) {
    @autoreleasepool {
        setbuf(stdout,nullptr);
        const int blit=argc==2 && !strcmp(argv[1],"--blit") ? 1 : argc==2 && !strcmp(argv[1],"--reverse") ? 2 :
                       argc==2 && !strcmp(argv[1],"--texture") ? 3 : 0;
        if (geteuid()==0 || argc>2 || (argc==2 && !blit && strcmp(argv[1],"--icl"))) return 64;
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
            @autoreleasepool { result=argc==2 ? intelDevice(port,blit) : exercise(port,fault); }
            if (!finishReplay(argc==1 && !*fault,argc==2) && !result) return 8;
            if (result || argc==2) break;
        }
#else
        result=argc==2 ? intelDevice(port,blit) : exercise(port,"");
#endif
        IOObjectRelease(port);
        return result;
    }
}
