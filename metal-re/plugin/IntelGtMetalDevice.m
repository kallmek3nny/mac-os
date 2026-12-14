// SPDX-License-Identifier: MIT
#import <Foundation/Foundation.h>
#import <IOKit/IOKitLib.h>
#import <Metal/Metal.h>
#include <objc/runtime.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#import "IntelGtMetalCompute.h"
#import "IntelGtMetalClear.h"

static void setPipelineError(NSError **error, NSString *reason) {
    if (error) *error=[NSError errorWithDomain:@"local.nv3050.IntelGtMetal" code:4
                                    userInfo:@{NSLocalizedDescriptionKey:reason}];
}

// This class symbol and the inherited init are available on Intel 25G342.
// No inherited ivar offsets are used.
@interface _MTLDevice : NSObject
- (id<MTLTexture>)newSharedTextureWithHandle:(MTLSharedTextureHandle *)handle;
- (id<MTLSharedEvent>)newSharedEvent;
- (id<MTLSharedEvent>)newSharedEventWithHandle:(MTLSharedEventHandle *)handle;
@end

@interface IntelGtMetalDevice : _MTLDevice <MTLDevice> {
    io_service_t _iggtService;
    uint64_t _iggtRegistryID;
    BOOL _iggtOffscreenClear;
    BOOL _iggtMultiClient;
    BOOL _iggtMetalAssertions;
    __strong id _iggtAcceleratorService;
    __weak id _iggtDeviceWrapper;
}
- (instancetype)initWithAcceleratorPort:(io_service_t)port;
- (instancetype)initWithBackend:(io_service_t)port offscreenClear:(BOOL)offscreenClear;
+ (NSBundle *)bundleForClass;
- (BOOL)computeAvailable;
- (BOOL)renderAvailable;
@end

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wprotocol"
#pragma clang diagnostic ignored "-Wobjc-protocol-property-synthesis"
@implementation IntelGtMetalDevice

+ (void)load {
    Protocol *spi=objc_getProtocol("MTLDeviceSPI");
    if (spi) class_addProtocol(self,spi);
}

+ (NSBundle *)bundleForClass {
    // Resolve the bundle from the class's own image, without recursively
    // invoking NSBundle's class-based lookup.
    return [NSBundle bundleWithIdentifier:@"local.nv3050.IntelGtMetalDevice"];
}

- (instancetype)initWithAcceleratorPort:(io_service_t)port {
    // ARC releases self on every nil return. _MTLDevice's deallocator needs
    // the dispatch objects initialized by its superclass initializer.
    self=[super init];
    if (!self) return nil;
#ifdef IGGT_TEST_NO_METAL
    // The separate SwiftUI reference process must render through software.
    return nil;
#endif
    if (!port) return nil;
    // Tahoe 25G342 RenderBox assumes a usable stencil encoder and the icon
    // service also uses unsupported MPSImage operations. Allow CPU fallback
    // at discovery for the clients observed to crash on those paths.
    const char *process=getprogname();
    static const char *const fallback[]={"loginwindow", "SecurityAgent", "iconservicesagent",
                                         "com.apple.dock.extra", "NotificationCenter", "Spotlight"};
    for (size_t i=0; process && i<sizeof(fallback)/sizeof(fallback[0]); ++i)
        if (!strcmp(process,fallback[i])) return nil;
    const BOOL isBridge=IOObjectConformsTo(port,"IntelGtAcceleratorBridge") ||
                        IOObjectConformsTo(port,"IntelGtAccelBridgeFull");
    if (!isBridge) return nil;

    // Check if parent IntelGtBringup advertises System-Wide Multi-Client Full Metal!
    BOOL multiClient=NO;
    io_registry_entry_t parent=IO_OBJECT_NULL;
    if (IORegistryEntryGetParentEntry(port,kIOServicePlane,&parent)==KERN_SUCCESS && parent) {
        id mc=CFBridgingRelease(IORegistryEntryCreateCFProperty(
            parent,CFSTR(IGGT_FULL_MULTI_CAPABILITY),kCFAllocatorDefault,0));
        multiClient=(mc==(__bridge id)kCFBooleanTrue);
        IOObjectRelease(parent);
    }

    if (!multiClient) {
        // Legacy isolated compute bridge requires explicit env opt-in.
        const char *enabled=getenv("IGGT_EXPERIMENTAL_METAL");
        if (!enabled || strcmp(enabled,"1")!=0) return nil;
    }

    NSNumber *abi=CFBridgingRelease(IORegistryEntryCreateCFProperty(
        port,CFSTR("IntelGtBridgeABI"),kCFAllocatorDefault,0));
    uint64_t registryID=0;
    if (![abi isKindOfClass:[NSNumber class]] || (abi.unsignedIntValue!=1 && abi.unsignedIntValue!=2) ||
        IORegistryEntryGetRegistryEntryID(port,&registryID)!=KERN_SUCCESS ||
        IOObjectRetain(port)!=KERN_SUCCESS) return nil;
    _iggtService=port;
    _iggtRegistryID=registryID;
    _iggtOffscreenClear=multiClient;
    _iggtMultiClient=multiClient;
    if ([self respondsToSelector:@selector(initLimits)])
        [self performSelector:@selector(initLimits)];
    return self;
}

- (instancetype)initWithBackend:(io_service_t)port offscreenClear:(BOOL)offscreenClear {
    self=[super init];
    if (!self || !port || !IOObjectConformsTo(port,"IntelGtBringup")) return nil;
    id compute=CFBridgingRelease(IORegistryEntryCreateCFProperty(
        port,CFSTR("GTRcsComputeClientRequested"),kCFAllocatorDefault,0));
    id multi=CFBridgingRelease(IORegistryEntryCreateCFProperty(
        port,CFSTR(IGGT_FULL_MULTI_CAPABILITY),kCFAllocatorDefault,0));
    id stage=CFBridgingRelease(IORegistryEntryCreateCFProperty(port,CFSTR("GTBringupStage"),kCFAllocatorDefault,0));
    id runtime=CFBridgingRelease(IORegistryEntryCreateCFProperty(
        port,CFSTR("GTExperimentalRuntimeRequested"),kCFAllocatorDefault,0));
    uint64_t registryID=0;
    const BOOL isMulti=(multi==(__bridge id)kCFBooleanTrue);
    const BOOL validStage=[@3 isEqual:stage] || (offscreenClear && [@4 isEqual:stage]);
    if ((!isMulti && ((compute==(__bridge id)kCFBooleanTrue)==offscreenClear)) || !validStage ||
        runtime!=(__bridge id)kCFBooleanTrue ||
        IORegistryEntryGetRegistryEntryID(port,&registryID)!=KERN_SUCCESS ||
        IOObjectRetain(port)!=KERN_SUCCESS) return nil;
    _iggtService=port;
    _iggtRegistryID=registryID;
    _iggtOffscreenClear=offscreenClear;
    _iggtMultiClient=isMulti;
    if ([self respondsToSelector:@selector(initLimits)])
        [self performSelector:@selector(initLimits)];
    return self;
}

- (void)dealloc {
    if (_iggtService) IOObjectRelease(_iggtService);
}

- (id)backendProperty:(CFStringRef)key {
    if (!_iggtService) return nil;
    if (IOObjectConformsTo(_iggtService,"IntelGtBringup"))
        return CFBridgingRelease(IORegistryEntryCreateCFProperty(_iggtService,key,kCFAllocatorDefault,0));
    io_registry_entry_t backend=IO_OBJECT_NULL;
    if (IORegistryEntryGetParentEntry(_iggtService,kIOServicePlane,&backend)!=KERN_SUCCESS)
        return nil;
    id value=CFBridgingRelease(IORegistryEntryCreateCFProperty(backend,key,kCFAllocatorDefault,0));
    IOObjectRelease(backend);
    return value;
}

- (BOOL)computeAvailable {
    if (_iggtOffscreenClear) return NO;
    if (!_iggtMultiClient && geteuid()!=0) return NO;
    id state=[self backendProperty:CFSTR("GTExperimentalRuntimeState")];
    return [@"open" isEqual:state] || [@"compute-idle" isEqual:state];
}

- (BOOL)clearAvailable {
    if (!_iggtOffscreenClear) return NO;
    if (!_iggtMultiClient && geteuid()!=0) return NO;
    id state=[self backendProperty:CFSTR("GTExperimentalRuntimeState")];
    return [@"open" isEqual:state] || [@"render-idle" isEqual:state];
}

- (BOOL)renderAvailable { return [self clearAvailable]; }

- (unsigned)computeCapabilities {
    unsigned capabilities=0;
    if ([self backendProperty:CFSTR(IGGT_COMPUTE_LANES_CAPABILITY)]==(__bridge id)kCFBooleanTrue)
        capabilities|=IGGT_METAL_COUNTED_SQUARE;
    if ([self backendProperty:CFSTR(IGGT_COMPUTE_ABS_CAPABILITY)]==(__bridge id)kCFBooleanTrue)
        capabilities|=IGGT_METAL_ABSOLUTE;
    return capabilities;
}

- (unsigned)renderCapabilities {
    unsigned capabilities=0;
    if ([self backendProperty:CFSTR("GTRcsTriangleRequested")]==(__bridge id)kCFBooleanTrue) {
        if ([self backendProperty:CFSTR(IGGT_TRIANGLE_DRAW_CAPABILITY)]==(__bridge id)kCFBooleanTrue)
            capabilities|=IGGT_METAL_RCS_TRIANGLE;
        if ([self backendProperty:CFSTR(IGGT_RENDER_PASS_CAPABILITY)]==(__bridge id)kCFBooleanTrue)
            capabilities|=IGGT_METAL_RCS_RENDER_PASS;
        if ([self backendProperty:CFSTR(IGGT_HIGHRES_RENDER_CAPABILITY)]==(__bridge id)kCFBooleanTrue)
            capabilities|=IGGT_METAL_RCS_HIGHRES;
        if ([self backendProperty:CFSTR(IGGT_LIVE_PRESENT_CAPABILITY)]==(__bridge id)kCFBooleanTrue)
            capabilities|=IGGT_METAL_RCS_LIVE_PRESENT;
        if ([self backendProperty:CFSTR(IGGT_FULL_METAL_CAPABILITY)]==(__bridge id)kCFBooleanTrue)
            capabilities|=IGGT_METAL_RCS_FULL_METAL;
        if ([self backendProperty:CFSTR(IGGT_FULL_COMPUTE_CAPABILITY)]==(__bridge id)kCFBooleanTrue)
            capabilities|=IGGT_METAL_RCS_FULL_COMPUTE;
        if ([self backendProperty:CFSTR(IGGT_FULL_MULTI_CAPABILITY)]==(__bridge id)kCFBooleanTrue)
            capabilities|=IGGT_METAL_RCS_MULTI_CLIENT;
    }
    return capabilities;
}

- (void)_setAcceleratorService:(id)service { _iggtAcceleratorService=service; }
- (id)acceleratorService { return _iggtAcceleratorService; }
- (void)_setDeviceWrapper:(id)wrapper { _iggtDeviceWrapper=wrapper; }
- (id)_deviceWrapper { return _iggtDeviceWrapper ?: self; }
- (io_service_t)acceleratorPort { return _iggtService; }
- (uint64_t)registryID { return _iggtRegistryID; }
- (NSString *)name { return @"Intel Iris Xe Graphics (Tiger Lake IntelGt)"; }
- (BOOL)isLowPower { return YES; }
- (BOOL)isRemovable { return NO; }
- (BOOL)isHeadless { return ([self renderCapabilities]&IGGT_METAL_RCS_LIVE_PRESENT)==0u; }
- (MTLDeviceLocation)location { return MTLDeviceLocationBuiltIn; }
- (NSUInteger)locationNumber { return 0; }
- (uint64_t)peerGroupID { return 0; }
- (uint32_t)peerIndex { return 0; }
- (uint32_t)peerCount { return 0; }
- (BOOL)hasUnifiedMemory { return YES; }
- (uint64_t)recommendedMaxWorkingSetSize { return 256ull * 1024ull * 1024ull; }
- (NSUInteger)currentAllocatedSize { return 0; }
- (MTLSize)maxThreadsPerThreadgroup { return MTLSizeMake(256,256,64); }
- (NSUInteger)maxThreadgroupMemoryLength { return 32768; }
- (BOOL)supportsShaderBarycentricCoordinates { return NO; }
- (BOOL)supports32BitFloatFiltering { return YES; }
- (BOOL)supports32BitMSAA { return NO; }
- (BOOL)supportsQueryTextureLOD { return NO; }
- (BOOL)supportsBCTextureCompression { return NO; }
- (BOOL)supportsPullModelInterpolation { return NO; }
- (BOOL)supportsDynamicLibraries { return NO; }
- (BOOL)supportsRenderDynamicLibraries { return NO; }
- (BOOL)supportsRaytracing { return NO; }
- (BOOL)supportsFunctionPointers { return NO; }
- (BOOL)areProgrammableSamplePositionsSupported { return NO; }
- (BOOL)areRasterOrderGroupsSupported { return NO; }
- (MTLReadWriteTextureTier)readWriteTextureSupport { return MTLReadWriteTextureTierNone; }
- (MTLArgumentBuffersTier)argumentBuffersSupport { return MTLArgumentBuffersTier1; }
- (NSUInteger)minimumLinearTextureAlignmentForPixelFormat:(MTLPixelFormat)format { (void)format; return 64; }
- (NSUInteger)minimumTextureBufferAlignmentForPixelFormat:(MTLPixelFormat)format { (void)format; return 64; }
- (BOOL)supportsTextureSampleCount:(NSUInteger)sampleCount { return sampleCount==1; }
- (BOOL)supportsSampleCount:(NSUInteger)sampleCount { return sampleCount==1; }
- (BOOL)supportsVertexAmplificationCount:(NSUInteger)count { return count==1; }
- (BOOL)isDepth24Stencil8PixelFormatSupported { return NO; }
- (uint64_t)maxTransferRate { return 0; }
- (unsigned long long)dedicatedMemorySize { return 0; }
- (unsigned long long)sharedMemorySize { return [NSProcessInfo processInfo].physicalMemory; }
- (unsigned long long)singleFPConfig { return 0x3Full; }
- (unsigned long long)doubleFPConfig { return 0; }
- (unsigned long long)halfFPConfig { return 0x3Full; }
- (BOOL)metalAssertionsEnabled { return _iggtMetalAssertions; }
- (void)setMetalAssertionsEnabled:(BOOL)enabled { _iggtMetalAssertions=enabled; }
- (BOOL)supportPriorityBand { return NO; }
- (MTLSize)sparseTileSizeWithTextureType:(MTLTextureType)textureType pixelFormat:(MTLPixelFormat)pixelFormat
                             sampleCount:(NSUInteger)sampleCount {
    (void)textureType; (void)pixelFormat; (void)sampleCount;
    return MTLSizeMake(0,0,0);
}
- (MTLSize)sparseTileSizeWithTextureType:(MTLTextureType)textureType pixelFormat:(MTLPixelFormat)pixelFormat
                             sampleCount:(NSUInteger)sampleCount sparsePageSize:(MTLSparsePageSize)sparsePageSize {
    (void)textureType; (void)pixelFormat; (void)sampleCount; (void)sparsePageSize;
    return MTLSizeMake(0,0,0);
}
- (MTLSizeAndAlign)heapBufferSizeAndAlignWithLength:(NSUInteger)length options:(MTLResourceOptions)options {
    (void)options;
    return (MTLSizeAndAlign){(length+255u)&~255u, 256u};
}
- (MTLSizeAndAlign)heapTextureSizeAndAlignWithDescriptor:(MTLTextureDescriptor *)desc {
    if (!desc) return (MTLSizeAndAlign){0, 256u};
    const NSUInteger bpp=(desc.pixelFormat==MTLPixelFormatRGBA32Float) ? 16u :
                         ((desc.pixelFormat==MTLPixelFormatRGBA16Float) ? 8u : 4u);
    const NSUInteger sz=desc.width*desc.height*bpp;
    return (MTLSizeAndAlign){(sz+255u)&~255u, 256u};
}
- (id<MTLFence>)newFence { return IGGTNewFence(self); }
- (id<MTLEvent>)newEvent { return IGGTNewEvent(self); }
// Tahoe's native shared events provide CPU waits, listener queues and XPC
// handles backed by the same timeline in every participating process.
- (id<MTLSharedEvent>)newSharedEvent { return [super newSharedEvent]; }
- (id<MTLSharedEvent>)newSharedEventWithHandle:(MTLSharedEventHandle *)sharedEventHandle {
    if (![sharedEventHandle isKindOfClass:MTLSharedEventHandle.class]) return nil;
    return [super newSharedEventWithHandle:sharedEventHandle];
}
- (id<MTLHeap>)newHeapWithDescriptor:(MTLHeapDescriptor *)descriptor {
    return IGGTNewHeap(self,descriptor);
}
- (id<MTLIndirectCommandBuffer>)newIndirectCommandBufferWithDescriptor:(MTLIndirectCommandBufferDescriptor *)descriptor
    maxCommandCount:(NSUInteger)maxCount options:(MTLResourceOptions)options {
    (void)descriptor; (void)maxCount; (void)options;
    return nil;
}
- (id)newIndirectCommandBufferWithDescriptor:(id)descriptor maxCount:(NSUInteger)maxCount options:(MTLResourceOptions)options {
    (void)descriptor; (void)maxCount; (void)options;
    return nil;
}
- (id)newIndirectArgumentBufferLayoutWithStructType:(id)structType { (void)structType; return nil; }
- (id)newIndirectComputeCommandEncoderWithBuffer:(id)buffer { (void)buffer; return nil; }
- (id)newIndirectRenderCommandEncoderWithBuffer:(id)buffer { (void)buffer; return nil; }
- (id)newIntersectionFunctionTableWithDescriptor:(id)descriptor { (void)descriptor; return nil; }
- (id)newVisibleFunctionTableWithDescriptor:(id)descriptor { (void)descriptor; return nil; }
- (id)newTiledTextureWithBytesNoCopy:(void *)pointer length:(NSUInteger)length deallocator:(id)deallocator
                          descriptor:(id)descriptor offset:(NSUInteger)offset bytesPerRow:(NSUInteger)bytesPerRow {
    (void)pointer; (void)length; (void)deallocator; (void)descriptor; (void)offset; (void)bytesPerRow;
    return nil;
}
- (id)newTiledTextureWithBytesNoCopy:(void *)pointer length:(NSUInteger)length
                          descriptor:(id)descriptor offset:(NSUInteger)offset bytesPerRow:(NSUInteger)bytesPerRow {
    (void)pointer; (void)length; (void)descriptor; (void)offset; (void)bytesPerRow;
    return nil;
}
- (NSUInteger)featureProfile { return 0; }
- (NSUInteger)maxBufferLength {
    if (_iggtMultiClient)
        return 64u * 1024u * 1024u;
    if ([self renderAvailable]) {
        const unsigned caps=[self renderCapabilities];
        if (caps&IGGT_METAL_RCS_FULL_METAL)
            return IGGT_FULL_DATA_BYTES;
        if (caps&IGGT_METAL_RCS_HIGHRES)
            return sizeof(struct IgGtRenderVertex3DBits)*IGGT_HIGHRES_MAX_VERTICES;
        if (caps&IGGT_METAL_RCS_RENDER_PASS)
            return sizeof(struct IgGtRenderVertex3DBits)*IGGT_RENDER_MAX_VERTICES;
    }
    return ([self computeAvailable] || [self renderAvailable]) ? sizeof(struct IgGtComputeSquareRequest) : 0;
}
- (BOOL)supportsFamily:(MTLGPUFamily)family {
    const unsigned caps=[self renderCapabilities];
    if (_iggtMultiClient || (caps&IGGT_METAL_RCS_FULL_METAL)) {
        if (family==MTLGPUFamilyCommon1 || family==MTLGPUFamilyCommon2 || family==MTLGPUFamilyMac2)
            return YES;
    }
    return NO;
}
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
- (BOOL)supportsFeatureSet:(MTLFeatureSet)featureSet { (void)featureSet; return NO; }
#pragma clang diagnostic pop
- (id<MTLCommandQueue>)newCommandQueue {
    return [self newCommandQueueWithMaxCommandBufferCount:64];
}
- (id<MTLCommandQueue>)newCommandQueueWithDescriptor:(MTLCommandQueueDescriptor *)descriptor {
    if (!descriptor || descriptor.logState) return nil;
    return [self newCommandQueueWithMaxCommandBufferCount:descriptor.maxCommandBufferCount];
}
- (id<MTLCommandQueue>)newCommandQueueWithMaxCommandBufferCount:(NSUInteger)count {
    if (_iggtMultiClient || [self clearAvailable])
        return IGGTNewLimitedQueue(self,_iggtService,
                            IGGT_METAL_OFFSCREEN_CLEAR|[self renderCapabilities]|
                            (_iggtMultiClient ? IGGT_METAL_RCS_MULTI_CLIENT : 0u),count);
    if (![self computeAvailable]) return nil;
    return IGGTNewLimitedQueue(self,_iggtService,[self computeCapabilities],count);
}
- (id<MTLTexture>)newTextureWithDescriptor:(MTLTextureDescriptor *)descriptor {
    return (_iggtMultiClient || [self clearAvailable]) ? IGGTNewClearTexture(self,descriptor) : nil;
}
- (BOOL)supportsSharedTextureHandles {
    return _iggtMultiClient && IOObjectConformsTo(_iggtService,"IntelGtAcceleratorBridge") &&
           [MTLSharedTextureHandle instancesRespondToSelector:NSSelectorFromString(@"initWithIOSurface:label:")];
}
// _MTLDevice adds the Metal descriptor and registry ID to these mutable
// creation properties before allocating the surface and importing its handle.
- (NSMutableDictionary *)copyIOSurfaceSharedTextureProperties:(MTLTextureDescriptor *)desc {
    if (![self supportsSharedTextureHandles] || !IGGTSharedTextureLayout(desc)) return nil;
    const size_t pitch=IOSurfaceAlignProperty(kIOSurfaceBytesPerRow,desc.width*4);
    if (pitch<desc.width*4 || pitch>SIZE_MAX/desc.height) return nil;
    const size_t bytes=IOSurfaceAlignProperty(kIOSurfaceAllocSize,pitch*desc.height);
    if (bytes<pitch*desc.height) return nil;
    const uint32_t format=desc.pixelFormat==MTLPixelFormatBGRA8Unorm ? 'BGRA' : 'RGBA';
    return [@{(id)kIOSurfaceWidth:@(desc.width),(id)kIOSurfaceHeight:@(desc.height),
              (id)kIOSurfaceBytesPerRow:@(pitch),(id)kIOSurfaceBytesPerElement:@4,
              (id)kIOSurfaceAllocSize:@(bytes),(id)kIOSurfacePixelFormat:@(format),
              @"IntelGtSharedTextureABI":@1} mutableCopy];
}
- (id<MTLTexture>)newSharedTextureWithHandle:(MTLSharedTextureHandle *)handle {
    if (![self supportsSharedTextureHandles] || ![handle isKindOfClass:MTLSharedTextureHandle.class] ||
        handle.device.registryID!=self.registryID) return nil;
    id<MTLTexture> texture=[super newSharedTextureWithHandle:handle];
    return texture.isShareable ? texture : nil;
}
- (id<MTLTexture>)newTextureWithDescriptor:(MTLTextureDescriptor *)descriptor
                                 iosurface:(IOSurfaceRef)iosurface plane:(NSUInteger)plane {
    return (_iggtMultiClient || [self clearAvailable]) ? IGGTNewClearTextureWithIOSurface(self,descriptor,iosurface,plane) : nil;
}
- (id<MTLDepthStencilState>)newDepthStencilStateWithDescriptor:(MTLDepthStencilDescriptor *)descriptor {
    return (_iggtMultiClient || [self renderAvailable]) ? IGGTNewDepthStencilState(self,descriptor) : nil;
}
- (id<MTLSamplerState>)newSamplerStateWithDescriptor:(MTLSamplerDescriptor *)descriptor {
    return (_iggtMultiClient || [self renderAvailable]) ? IGGTNewSamplerState(self,descriptor) : nil;
}
- (id<MTLLibrary>)newDefaultLibrary {
    return [self newDefaultLibraryWithBundle:NSBundle.mainBundle error:NULL];
}
- (id<MTLLibrary>)newDefaultLibraryWithBundle:(NSBundle *)bundle error:(NSError **)error {
    NSURL *url=[bundle URLForResource:@"default" withExtension:@"metallib"];
    if (!url) {
        setPipelineError(error,@"No default.metallib in bundle");
        return nil;
    }
    return [self newLibraryWithURL:url error:error];
}
- (id<MTLLibrary>)newLibraryWithData:(dispatch_data_t)data error:(NSError **)error {
    return IGGTNewLibraryWithData(self,data,error);
}
- (id<MTLLibrary>)newLibraryWithStitchedDescriptor:(MTLStitchedLibraryDescriptor *)descriptor
                                             error:(NSError **)error {
    if (!([self renderCapabilities]&IGGT_METAL_RCS_FULL_METAL)) {
        setPipelineError(error,@"Stitching requires the full render backend");
        return nil;
    }
    return IGGTNewStitchedLibrary(self,descriptor,error);
}
- (void)newLibraryWithStitchedDescriptor:(MTLStitchedLibraryDescriptor *)descriptor
                       completionHandler:(MTLNewLibraryCompletionHandler)completionHandler {
    NSError *error=nil;
    id<MTLLibrary> library=[self newLibraryWithStitchedDescriptor:descriptor error:&error];
    if (completionHandler) completionHandler(library,error);
}
- (id<MTLLibrary>)newLibraryWithURL:(NSURL *)url error:(NSError **)error {
    NSData *raw=url ? [NSData dataWithContentsOfURL:url options:0 error:error] : nil;
    if (!raw) return nil;
    dispatch_data_t dd=dispatch_data_create(raw.bytes,raw.length,NULL,DISPATCH_DATA_DESTRUCTOR_DEFAULT);
    return IGGTNewLibraryWithData(self,dd,error);
}
- (id<MTLLibrary>)newLibraryWithFile:(NSString *)filepath error:(NSError **)error {
    return filepath ? [self newLibraryWithURL:[NSURL fileURLWithPath:filepath] error:error] : nil;
}
- (id<MTLBuffer>)newBufferWithLength:(NSUInteger)length options:(MTLResourceOptions)options {
    const NSUInteger limit=[self maxBufferLength];
    return limit ? IGGTNewBufferWithLimit(self,length,limit,options) : nil;
}
- (id<MTLBuffer>)newBufferWithBytes:(const void *)bytes length:(NSUInteger)length options:(MTLResourceOptions)options {
    if (!bytes) return nil;
    // Per Metal spec, Private storage buffers cannot be initialized directly from CPU bytes.
    if ((options & MTLResourceStorageModeMask)==MTLResourceStorageModePrivate) return nil;
    id<MTLBuffer> buffer=[self newBufferWithLength:length options:options];
    if (buffer) memcpy(buffer.contents,bytes,length);
    return buffer;
}
- (id<MTLBuffer>)newBufferWithBytesNoCopy:(void *)pointer length:(NSUInteger)length
                                  options:(MTLResourceOptions)options
                              deallocator:(void (^)(void *, NSUInteger))deallocator {
    const NSUInteger limit=[self maxBufferLength];
    return limit ? IGGTNewBufferWithBytesNoCopy(self,pointer,length,limit,options,deallocator) : nil;
}
- (id<MTLLibrary>)newLibraryWithSource:(NSString *)source options:(MTLCompileOptions *)options error:(NSError **)error {
    if ([self computeAvailable]) return IGGTNewLibrary(self,source,options,[self computeCapabilities],error);
    if (_iggtMultiClient || [self renderAvailable])
        return IGGTNewLibrary(self,source,options,IGGT_METAL_OFFSCREEN_TRIANGLE|[self renderCapabilities],error);
    return nil;
}
- (void)newLibraryWithSource:(NSString *)source options:(MTLCompileOptions *)options
           completionHandler:(MTLNewLibraryCompletionHandler)completionHandler {
    NSError *err=nil;
    id<MTLLibrary> lib=[self newLibraryWithSource:source options:options error:&err];
    if (completionHandler) completionHandler(lib,err);
}
- (id<MTLComputePipelineState>)newComputePipelineStateWithFunction:(id<MTLFunction>)function error:(NSError **)error {
    if ([self computeAvailable] || _iggtMultiClient ||
        ([self renderAvailable] && ([self renderCapabilities]&IGGT_METAL_RCS_FULL_COMPUTE)))
        return IGGTNewPipeline(self,function,error);
    setPipelineError(error,@"The IntelGt compute queue is unavailable");
    return nil;
}
- (id<MTLComputePipelineState>)newComputePipelineStateWithFunction:(id<MTLFunction>)function
    options:(MTLPipelineOption)options reflection:(MTLComputePipelineReflection **)reflection error:(NSError **)error {
    if (reflection) *reflection=nil;
    if (options) {
        setPipelineError(error,@"Compute reflection and binary archives are unavailable");
        return nil;
    }
    return [self newComputePipelineStateWithFunction:function error:error];
}
- (void)newComputePipelineStateWithFunction:(id<MTLFunction>)function
                          completionHandler:(MTLNewComputePipelineStateCompletionHandler)completionHandler {
    if (!completionHandler) return;
    [self newComputePipelineStateWithFunction:function options:MTLPipelineOptionNone
        completionHandler:^(id<MTLComputePipelineState> state, MTLComputePipelineReflection *reflection, NSError *error) {
            (void)reflection;
            completionHandler(state,error);
        }];
}
- (void)newComputePipelineStateWithFunction:(id<MTLFunction>)function options:(MTLPipelineOption)options
     completionHandler:(MTLNewComputePipelineStateWithReflectionCompletionHandler)completionHandler {
    if (!completionHandler) return;
    dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED,0),^{
        NSError *error=nil;
        MTLComputePipelineReflection *reflection=nil;
        id<MTLComputePipelineState> state=[self newComputePipelineStateWithFunction:function options:options
            reflection:&reflection error:&error];
        completionHandler(state,reflection,error);
    });
}
- (void)newComputePipelineStateWithDescriptor:(MTLComputePipelineDescriptor *)descriptor options:(MTLPipelineOption)options
     completionHandler:(MTLNewComputePipelineStateWithReflectionCompletionHandler)completionHandler {
    if (!completionHandler) return;
    MTLComputePipelineDescriptor *snapshot=[descriptor copy];
    dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED,0),^{
        NSError *error=nil;
        MTLComputePipelineReflection *reflection=nil;
        id<MTLComputePipelineState> state=[self newComputePipelineStateWithDescriptor:snapshot options:options
            reflection:&reflection error:&error];
        completionHandler(state,reflection,error);
    });
}
- (id<MTLComputePipelineState>)newComputePipelineStateWithDescriptor:(MTLComputePipelineDescriptor *)descriptor
    options:(MTLPipelineOption)options reflection:(MTLComputePipelineReflection **)reflection error:(NSError **)error {
    if (reflection) *reflection=nil;
    const NSUInteger maxThreads=descriptor.maxTotalThreadsPerThreadgroup;
    MTLLinkedFunctions *linked=descriptor.linkedFunctions;
    MTLStageInputOutputDescriptor *stage=descriptor.stageInputDescriptor;
    if (options || descriptor.supportIndirectCommandBuffers ||
        descriptor.preloadedLibraries.count || descriptor.binaryArchives.count || linked.functions.count ||
        linked.binaryFunctions.count || linked.privateFunctions.count || linked.groups.count ||
        descriptor.supportAddingBinaryFunctions || (maxThreads && maxThreads>256)) {
        setPipelineError(error,@"The IntelGt prototype cannot use these compute pipeline options");
        return nil;
    }
    // Metal creates an empty stage-input descriptor even for plain kernels.
    for (NSUInteger index=0; stage && index<31; ++index) {
        if (stage.attributes[index].format!=MTLAttributeFormatInvalid || stage.layouts[index].stride!=0) {
            setPipelineError(error,@"Stage input attributes and layouts are unavailable on this IntelGt device");
            return nil;
        }
    }
    return [self newComputePipelineStateWithFunction:descriptor.computeFunction error:error];
}
- (id<MTLRenderPipelineState>)newRenderPipelineStateWithDescriptor:(MTLRenderPipelineDescriptor *)descriptor
    error:(NSError **)error {
    if (_iggtMultiClient || [self renderAvailable]) return IGGTNewTrianglePipeline(self,descriptor,error);
    setPipelineError(error,@"The IntelGt render queue is unavailable");
    return nil;
}
- (id<MTLRenderPipelineState>)newRenderPipelineStateWithDescriptor:(MTLRenderPipelineDescriptor *)descriptor
    options:(MTLPipelineOption)options reflection:(MTLRenderPipelineReflection **)reflection error:(NSError **)error {
    (void)options;
    if (reflection) *reflection=nil;
    return [self newRenderPipelineStateWithDescriptor:descriptor error:error];
}
- (void)newRenderPipelineStateWithDescriptor:(MTLRenderPipelineDescriptor *)descriptor
                           completionHandler:(MTLNewRenderPipelineStateCompletionHandler)completionHandler {
    NSError *err=nil;
    id<MTLRenderPipelineState> pso=[self newRenderPipelineStateWithDescriptor:descriptor error:&err];
    if (completionHandler) completionHandler(pso,err);
}
- (void)newRenderPipelineStateWithDescriptor:(MTLRenderPipelineDescriptor *)descriptor
                                     options:(MTLPipelineOption)options
                           completionHandler:(MTLNewRenderPipelineStateWithReflectionCompletionHandler)completionHandler {
    NSError *err=nil;
    MTLRenderPipelineReflection *refl=nil;
    id<MTLRenderPipelineState> pso=[self newRenderPipelineStateWithDescriptor:descriptor options:options reflection:&refl error:&err];
    if (completionHandler) completionHandler(pso,refl,err);
}
@end
#pragma clang diagnostic pop

// Standalone diagnostics load this image explicitly. The direct path carries
// the same Metal objects and uses the backend's normal administrator checks.
static id<MTLDevice> newDirectDevice(BOOL offscreenClear) {
    io_service_t backend=IOServiceGetMatchingService(kIOMainPortDefault,IOServiceMatching("IntelGtBringup"));
    if (!backend) return nil;
    id<MTLDevice> device=[[IntelGtMetalDevice alloc] initWithBackend:backend offscreenClear:offscreenClear];
    IOObjectRelease(backend);
    return device;
}

__attribute__((visibility("default"))) id<MTLDevice> IGGTCreateComputeDevice(void) {
    return newDirectDevice(NO);
}

__attribute__((visibility("default"))) id<MTLDevice> IGGTCreateOffscreenClearDevice(void) {
    return newDirectDevice(YES);
}
