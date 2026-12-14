// SPDX-License-Identifier: MIT
// Offscreen Metal render textures, depth/stencil & sampler states, render
// command encoder, and Tiger Lake BCS/RCS 3D render-pass submission.
#import "IntelGtMetalClear.h"
#import "IntelGtRenderBox.h"
#import "IntelGtMetalCompute.h"
#include "IntelGtTextureTiles.h"
#include "IntelGtBlitABI.h"
#include "IntelGtRcs3dRenderABI.h"
#include "IntelGtRcs3dHighResABI.h"
#include "IntelGtRcsFullMetalABI.h"
#include <math.h>
#include <string.h>

static NSUInteger pixelFormatBytesPerPixel(MTLPixelFormat fmt);

// Intel Tahoe 25G342 Metal.framework. The framework retains the IOSurface
// and resolves the handle's device from the original creation properties.
@interface MTLSharedTextureHandle (IntelGtSurface)
- (instancetype)initWithIOSurface:(IOSurfaceRef)surface label:(NSString *)label;
@end

// Format views share a replaceable snapshot. Render passes retain the actual
// bytes they upload, so replacing the snapshot also invalidates cached uploads.
@interface IGGTTextureStorage : NSObject
@property (atomic, strong) NSData *pixels;
@property (atomic) uint64_t generation;
@property (nonatomic, strong) id<MTLBuffer> buffer;
@property (nonatomic) NSUInteger offset, pitch;
@end
@implementation IGGTTextureStorage
@end

@interface IGGTClearTexture : NSObject {
@public
    IOSurfaceRef _iosurface;
    NSUInteger _surfacePlane;
    uint32_t _surfaceSeed;
    BOOL _surfaceValid;
    BOOL _shareable;
}
@property (nonatomic, strong) id<MTLDevice> device;
@property (nonatomic) NSUInteger width;
@property (nonatomic) NSUInteger height;
@property (nonatomic) NSUInteger storedDepth;
@property (nonatomic) MTLTextureType storedTextureType;
@property (nonatomic) MTLPixelFormat storedPixelFormat;
@property (nonatomic) MTLTextureUsage storedUsage;
@property (nonatomic) MTLStorageMode storedStorageMode;
@property (nonatomic, strong) IGGTTextureStorage *storage;
@property (nonatomic, strong) IGGTClearTexture *parent;
@property (atomic, copy) NSString *label;
@property (atomic, strong) NSData *pixels;
@property (atomic) uint64_t uploadGeneration;
- (BOOL)refreshSurface;
- (BOOL)publishPixels;
@end

@interface IGGTLiveDrawable : NSObject
@property (nonatomic, strong) IGGTClearTexture *texture;
@property (nonatomic) NSUInteger screenX;
@property (nonatomic) NSUInteger screenY;
@property (nonatomic) NSUInteger screenWidth;
@property (nonatomic) NSUInteger screenHeight;
@property (nonatomic) BOOL linearFilter;
@end
@implementation IGGTLiveDrawable
- (void)present {}
- (void)presentAtTime:(CFTimeInterval)t { (void)t; }
- (void)presentAfterMinimumDuration:(CFTimeInterval)d { (void)d; }
- (void)addPresentedHandler:(MTLDrawablePresentedHandler)h { (void)h; }
- (CFTimeInterval)presentedTime { return 0.0; }
- (NSUInteger)drawableID { return 1; }
@end

__attribute__((visibility("default"))) id<MTLDrawable> IGGTNewLiveDrawable(
    id<MTLTexture> texture, NSUInteger screenX, NSUInteger screenY,
    NSUInteger screenWidth, NSUInteger screenHeight, BOOL linearFilter) {
    IGGTClearTexture *known=(IGGTClearTexture *)texture;
    if (![known isKindOfClass:[IGGTClearTexture class]] ||
        known.storedPixelFormat!=MTLPixelFormatBGRA8Unorm ||
        !(known.storedUsage&MTLTextureUsageRenderTarget) ||
        known.width>IGGT_FULL_MAX_WIDTH || known.height>IGGT_FULL_MAX_HEIGHT ||
        (screenX&15u)!=0u || !screenWidth || screenWidth>1920u ||
        !screenHeight || screenHeight>1080u)
        return nil;
    IGGTLiveDrawable *d=[IGGTLiveDrawable new];
    d.texture=known;
    d.screenX=screenX;
    d.screenY=screenY;
    d.screenWidth=screenWidth;
    d.screenHeight=screenHeight;
    d.linearFilter=linearFilter;
    return (id<MTLDrawable>)d;
}

static void copyPixelsSwizzleRB(uint8_t *dst, const uint8_t *src, NSUInteger pixelCount, BOOL swizzleRB) {
    if (!swizzleRB) { memcpy(dst,src,pixelCount*4u); return; }
    for (NSUInteger i=0; i<pixelCount; ++i) {
        const NSUInteger o=i*4u;
        dst[o+0]=src[o+2]; dst[o+1]=src[o+1]; dst[o+2]=src[o+0]; dst[o+3]=src[o+3];
    }
}

static void copyTextureRow(uint8_t *dst, const uint8_t *src, NSUInteger count, MTLPixelFormat fmt) {
    if (fmt==MTLPixelFormatRGBA8Unorm || fmt==MTLPixelFormatRGBA8Unorm_sRGB)
        copyPixelsSwizzleRB(dst,src,count,YES);
    else memcpy(dst,src,count*pixelFormatBytesPerPixel(fmt));
}

@implementation IGGTClearTexture
- (NSData *)pixels { return self.storage.pixels; }
- (void)setPixels:(NSData *)pixels { self.storage.pixels=pixels; }
- (uint64_t)uploadGeneration { return self.storage.generation; }
- (void)setUploadGeneration:(uint64_t)generation { self.storage.generation=generation; }
- (MTLTextureType)textureType { return self.storedTextureType ?: MTLTextureType2D; }
- (MTLPixelFormat)pixelFormat { return self.storedPixelFormat; }
- (MTLStorageMode)storageMode { return self.storedStorageMode; }
- (MTLTextureUsage)usage { return self.storedUsage; }
- (BOOL)isFramebufferOnly { return NO; }
- (NSUInteger)depth { return self.storedDepth ?: 1; }
- (NSUInteger)arrayLength { return 1; }
- (NSUInteger)mipmapLevelCount { return 1; }
- (NSUInteger)sampleCount { return 1; }
- (void)getBytes:(void *)buffer bytesPerRow:(NSUInteger)stride fromRegion:(MTLRegion)region
    mipmapLevel:(NSUInteger)level {
    if (!buffer || level || region.origin.z || region.size.depth!=1 ||
        region.origin.x>self.width || region.origin.y>self.height ||
        region.size.width>self.width-region.origin.x || region.size.height>self.height-region.origin.y ||
        !region.size.width || !region.size.height) return;
    const NSUInteger bpp=pixelFormatBytesPerPixel(self.storedPixelFormat);
    if (!bpp || ![self refreshSurface]) return;
    const NSUInteger rowBytes=region.size.width*bpp;
    if (stride<rowBytes || (region.size.height-1)>(NSUIntegerMax-rowBytes)/stride) return;
    NSData *pixels=self.pixels;
    if (pixels.length<self.width*self.height*bpp) return;
    const uint8_t *source=pixels.bytes;
    for (NSUInteger row=0; row<region.size.height; ++row) {
        const NSUInteger offset=((region.origin.y+row)*self.width+region.origin.x)*bpp;
        copyTextureRow((uint8_t *)buffer+row*stride,source+offset,region.size.width,self.storedPixelFormat);
    }
}
- (void)replaceRegion:(MTLRegion)region mipmapLevel:(NSUInteger)level
            withBytes:(const void *)bytes bytesPerRow:(NSUInteger)stride {
    if (!bytes || level || region.origin.z || region.size.depth!=1 ||
        region.origin.x>self.width || region.origin.y>self.height ||
        region.size.width>self.width-region.origin.x || region.size.height>self.height-region.origin.y ||
        !region.size.width || !region.size.height) return;
    const NSUInteger bpp=pixelFormatBytesPerPixel(self.storedPixelFormat);
    const NSUInteger rowBytes=region.size.width*bpp;
    if (!bpp || stride<rowBytes || (region.size.height-1)>(NSUIntegerMax-rowBytes)/stride) return;
    if (self.storage.buffer) {
        // The backing buffer can be changed directly between calls. Update only
        // the requested rows and leave all other pixels and padding untouched.
        uint8_t *base=(uint8_t *)self.storage.buffer.contents+self.storage.offset;
        for (NSUInteger row=0; row<region.size.height; ++row)
            memmove(base+(region.origin.y+row)*self.storage.pitch+region.origin.x*bpp,
                    (const uint8_t *)bytes+row*stride,rowBytes);
        return;
    }
    if (_iosurface) {
        // Write only the requested rectangle. An older snapshot can contain
        // pixels that another client has already replaced outside this region.
        @synchronized(self) {
            if (IOSurfaceLock(_iosurface,0,NULL)!=kIOReturnSuccess) return;
            uint8_t *base=IOSurfaceGetBaseAddressOfPlane(_iosurface,_surfacePlane);
            const size_t pitch=IOSurfaceGetBytesPerRowOfPlane(_iosurface,_surfacePlane);
            if (base) for (NSUInteger row=0; row<region.size.height; ++row)
                memmove(base+(region.origin.y+row)*pitch+region.origin.x*bpp,
                        (const uint8_t *)bytes+row*stride,rowBytes);
            IOSurfaceUnlock(_iosurface,0,NULL);
            _surfaceValid=NO;
        }
        return;
    }
    NSMutableData *updated=[self.pixels mutableCopy];
    if (updated.length<self.width*self.height*bpp) return;
    uint8_t *dest=updated.mutableBytes;
    const uint8_t *src=(const uint8_t *)bytes;
    for (NSUInteger row=0; row<region.size.height; ++row) {
        const NSUInteger offset=((region.origin.y+row)*self.width+region.origin.x)*bpp;
        copyTextureRow(dest+offset,src+row*stride,region.size.width,self.storedPixelFormat);
    }
    self.pixels=updated;
    self.uploadGeneration+=1u;
}
- (BOOL)refreshSurface {
    if (self.storage.buffer) {
        const NSUInteger rowBytes=self.width*pixelFormatBytesPerPixel(self.storedPixelFormat);
        NSMutableData *fresh=[NSMutableData dataWithLength:rowBytes*self.height];
        if (!fresh) return NO;
        const uint8_t *base=(const uint8_t *)self.storage.buffer.contents+self.storage.offset;
        uint8_t *out=fresh.mutableBytes;
        for (NSUInteger row=0;row<self.height;++row)
            copyTextureRow(out+row*rowBytes,base+row*self.storage.pitch,self.width,self.storedPixelFormat);
        self.pixels=fresh;
        self.uploadGeneration+=1u;
        return YES;
    }
    if (!_iosurface) return YES;
    @synchronized(self) {
        if (_surfaceValid && IOSurfaceGetSeed(_iosurface)==_surfaceSeed) return YES;
        uint32_t seed=0;
        if (IOSurfaceLock(_iosurface,kIOSurfaceLockReadOnly,&seed)!=kIOReturnSuccess) return NO;
        const uint8_t *base=IOSurfaceGetBaseAddressOfPlane(_iosurface,_surfacePlane);
        const size_t pitch=IOSurfaceGetBytesPerRowOfPlane(_iosurface,_surfacePlane);
        const NSUInteger rowBytes=self.width*pixelFormatBytesPerPixel(self.storedPixelFormat);
        NSMutableData *fresh=[NSMutableData dataWithLength:rowBytes*self.height];
        if (base && fresh) {
            uint8_t *out=fresh.mutableBytes;
            for (NSUInteger row=0; row<self.height; ++row)
                copyTextureRow(out+row*rowBytes,base+row*pitch,self.width,self.storedPixelFormat);
        }
        if (IOSurfaceUnlock(_iosurface,kIOSurfaceLockReadOnly,NULL)!=kIOReturnSuccess || !base || !fresh) return NO;
        self.pixels=fresh;
        self.uploadGeneration+=1u;
        _surfaceSeed=seed;
        _surfaceValid=YES;
        return YES;
    }
}
- (BOOL)publishPixels {
    if (self.storage.buffer) {
        NSData *pixels=self.pixels;
        const NSUInteger rowBytes=self.width*pixelFormatBytesPerPixel(self.storedPixelFormat);
        if (pixels.length<rowBytes*self.height) return NO;
        uint8_t *base=(uint8_t *)self.storage.buffer.contents+self.storage.offset;
        const uint8_t *src=pixels.bytes;
        for (NSUInteger row=0;row<self.height;++row)
            copyTextureRow(base+row*self.storage.pitch,src+row*rowBytes,self.width,self.storedPixelFormat);
        return YES;
    }
    if (!_iosurface) return YES;
    @synchronized(self) {
        NSData *pixels=self.pixels;
        const NSUInteger rowBytes=self.width*pixelFormatBytesPerPixel(self.storedPixelFormat);
        if (pixels.length<rowBytes*self.height || IOSurfaceLock(_iosurface,0,NULL)!=kIOReturnSuccess) return NO;
        uint8_t *base=IOSurfaceGetBaseAddressOfPlane(_iosurface,_surfacePlane);
        const size_t pitch=IOSurfaceGetBytesPerRowOfPlane(_iosurface,_surfacePlane);
        const uint8_t *src=pixels.bytes;
        if (base) for (NSUInteger row=0; row<self.height; ++row)
            copyTextureRow(base+row*pitch,src+row*rowBytes,self.width,self.storedPixelFormat);
        _surfaceValid=IOSurfaceUnlock(_iosurface,0,&_surfaceSeed)==kIOReturnSuccess && base;
        return _surfaceValid;
    }
}
- (IOSurfaceRef)iosurface { return _iosurface; }
- (NSUInteger)iosurfacePlane { return _surfacePlane; }
- (BOOL)isDrawable { return _iosurface!=NULL && !_shareable; }
- (BOOL)isCompressed { return NO; }
- (NSUInteger)numFaces { return 1; }
- (NSUInteger)rotation { return 0; }
- (NSUInteger)colorSpaceConversionMatrix { return 0; }
- (NSUInteger)compressionFeedback { return 0; }
- (NSUInteger)compressionFootprint { return 0; }
- (NSUInteger)sparseSurfaceDefaultValue { return 0; }
- (uint32_t)swizzleKey { return 0; }
- (uint64_t)gpuHandle { return (uint64_t)(uintptr_t)self; }
- (void)didModifyData { @synchronized(self) { _surfaceValid=NO; } }
- (MTLPurgeableState)setPurgeableState:(MTLPurgeableState)state { (void)state; return MTLPurgeableStateNonVolatile; }
- (NSUInteger)allocatedSize { return self.pixels.length; }
// MTLResource + MTLResourceSPI
- (MTLResourceOptions)resourceOptions {
    return (self.storedStorageMode==MTLStorageModePrivate) ? MTLResourceStorageModePrivate
         : ((self.storedStorageMode==MTLStorageModeManaged) ? MTLResourceStorageModeManaged : MTLResourceStorageModeShared);
}
- (MTLCPUCacheMode)cpuCacheMode { return MTLCPUCacheModeDefaultCache; }
- (MTLHazardTrackingMode)hazardTrackingMode { return MTLHazardTrackingModeDefault; }
- (id<MTLHeap>)heap { return nil; }
- (NSUInteger)heapOffset { return 0; }
- (BOOL)isAliasable { return NO; }
- (void)makeAliasable {}
- (int)setOwnerWithIdentity:(uint32_t)identity { (void)identity; return 0; }
- (uint64_t)allocationID { return (uint64_t)(uintptr_t)self; }
- (NSUInteger)protectionOptions { return 0; }
- (BOOL)isComplete { return YES; }
- (BOOL)isWriteComplete { return YES; }
- (BOOL)isPurgeable { return NO; }
- (int)responsibleProcess { return 0; }
- (void)setResponsibleProcess:(int)pid { (void)pid; }
- (MTLResourceOptions)unfilteredResourceOptions { return [self resourceOptions]; }
- (void)waitUntilComplete {}
- (BOOL)doesAliasResource:(id<MTLResource>)r { return r==(id<MTLResource>)self; }
- (BOOL)doesAliasAnyResources:(const id<MTLResource> [])r count:(NSUInteger)c { (void)r; (void)c; return NO; }
- (BOOL)doesAliasAllResources:(const id<MTLResource> [])r count:(NSUInteger)c { (void)r; (void)c; return NO; }
// MTLTexture completeness
- (MTLTextureSwizzleChannels)swizzle { return MTLTextureSwizzleChannelsDefault; }
- (MTLTextureCompressionType)compressionType { return MTLTextureCompressionTypeLossless; }
- (BOOL)allowGPUOptimizedContents { return NO; }
- (id<MTLBuffer>)buffer { return self.parent ? nil : self.storage.buffer; }
- (NSUInteger)bufferOffset { return self.parent ? 0 : self.storage.offset; }
- (NSUInteger)bufferBytesPerRow { return self.parent ? 0 : self.storage.pitch; }
- (BOOL)isShareable { return _shareable; }
- (MTLResourceID)gpuResourceID { MTLResourceID rid={ (uint64_t)(uintptr_t)self }; return rid; }
- (id<MTLTexture>)parentTexture { return (id<MTLTexture>)self.parent; }
- (NSUInteger)parentRelativeLevel { return 0; }
- (NSUInteger)parentRelativeSlice { return 0; }
- (id<MTLResource>)rootResource {
    if (self.storage.buffer) return self.storage.buffer;
    IGGTClearTexture *root=self.parent;
    while (root.parent) root=root.parent;
    return (id<MTLResource>)root;
}
- (id<MTLTexture>)remoteStorageTexture { return nil; }
- (NSInteger)sparseTextureTier { return 0; }
- (MTLSharedTextureHandle *)newSharedTextureHandle {
    if (!_shareable || !_iosurface || ![MTLSharedTextureHandle instancesRespondToSelector:
        @selector(initWithIOSurface:label:)]) return nil;
    MTLSharedTextureHandle *handle=[[MTLSharedTextureHandle alloc] initWithIOSurface:_iosurface label:self.label];
    return handle.device.registryID==self.device.registryID ? handle : nil;
}
- (id<MTLTexture>)newRemoteTextureViewForDevice:(id<MTLDevice>)d { (void)d; return nil; }
- (id<MTLTexture>)newTextureViewWithPixelFormat:(MTLPixelFormat)fmt {
    // The UNorm and sRGB variants use the same byte layout internally. A
    // different channel order would require conversion on every view access.
    MTLPixelFormat base=self.storedPixelFormat;
    if (fmt!=base &&
        !((base==MTLPixelFormatBGRA8Unorm && fmt==MTLPixelFormatBGRA8Unorm_sRGB) ||
          (base==MTLPixelFormatBGRA8Unorm_sRGB && fmt==MTLPixelFormatBGRA8Unorm) ||
          (base==MTLPixelFormatRGBA8Unorm && fmt==MTLPixelFormatRGBA8Unorm_sRGB) ||
          (base==MTLPixelFormatRGBA8Unorm_sRGB && fmt==MTLPixelFormatRGBA8Unorm))) return nil;
    IGGTClearTexture *view=[IGGTClearTexture new];
    view.device=self.device; view.width=self.width; view.height=self.height;
    view.storedTextureType=self.textureType; view.storedDepth=self.depth;
    view.storedPixelFormat=fmt; view.storedUsage=self.storedUsage;
    view.storedStorageMode=self.storedStorageMode; view.storage=self.storage; view.parent=self;
    if (_iosurface) { CFRetain(_iosurface); view->_iosurface=_iosurface; view->_surfacePlane=_surfacePlane; }
    return (id<MTLTexture>)view;
}
- (id<MTLTexture>)newTextureViewWithPixelFormat:(MTLPixelFormat)fmt textureType:(MTLTextureType)tt
                                         levels:(NSRange)lv slices:(NSRange)sl {
    if (tt!=self.textureType || lv.location || lv.length!=1 || sl.location || sl.length!=1) return nil;
    return [self newTextureViewWithPixelFormat:fmt];
}
- (id<MTLTexture>)newTextureViewWithPixelFormat:(MTLPixelFormat)fmt textureType:(MTLTextureType)tt
                                         levels:(NSRange)lv slices:(NSRange)sl
                                        swizzle:(MTLTextureSwizzleChannels)sw {
    if (sw.red!=MTLTextureSwizzleRed || sw.green!=MTLTextureSwizzleGreen ||
        sw.blue!=MTLTextureSwizzleBlue || sw.alpha!=MTLTextureSwizzleAlpha) return nil;
    return [self newTextureViewWithPixelFormat:fmt textureType:tt levels:lv slices:sl];
}
- (id<MTLTexture>)newTextureViewWithDescriptor:(MTLTextureViewDescriptor *)desc {
    if (!desc) return nil;
    return [self newTextureViewWithPixelFormat:desc.pixelFormat textureType:desc.textureType
                                       levels:desc.levelRange slices:desc.sliceRange swizzle:desc.swizzle];
}
- (void)getBytes:(void *)bytes bytesPerRow:(NSUInteger)bpr bytesPerImage:(NSUInteger)bpi
      fromRegion:(MTLRegion)region mipmapLevel:(NSUInteger)level slice:(NSUInteger)slice {
    (void)bpi; (void)slice;
    [self getBytes:bytes bytesPerRow:bpr fromRegion:region mipmapLevel:level];
}
- (void)replaceRegion:(MTLRegion)region mipmapLevel:(NSUInteger)level slice:(NSUInteger)slice
            withBytes:(const void *)bytes bytesPerRow:(NSUInteger)bpr bytesPerImage:(NSUInteger)bpi {
    (void)slice; (void)bpi;
    [self replaceRegion:region mipmapLevel:level withBytes:bytes bytesPerRow:bpr];
}
- (void)dealloc { if (_iosurface) CFRelease(_iosurface); }
@end

@interface IGGTDepthStencilState : NSObject
@property (nonatomic, strong) id<MTLDevice> device;
@property (atomic, copy) NSString *label;
@property (nonatomic) BOOL depthTestEnable;
@property (nonatomic) BOOL depthWriteEnable;
@property (nonatomic) unsigned int depthCompareFunc;
@property (nonatomic) BOOL stencilEnabled;
@property (nonatomic) BOOL stencilReplace;
@property (nonatomic) unsigned int stencilCompareFunc;
@end
@implementation IGGTDepthStencilState
@end

@interface IGGTSamplerState : NSObject
@property (nonatomic, strong) id<MTLDevice> device;
@property (atomic, copy) NSString *label;
@property (nonatomic) unsigned int filterMode;
@property (nonatomic) unsigned int addrMode;
@property (nonatomic) BOOL pixelCoordinates;
@property (nonatomic) BOOL clampToZero;
@end
@implementation IGGTSamplerState
@end

static unsigned int floatBits(float value) {
    unsigned int bits=0u;
    memcpy(&bits,&value,sizeof(bits));
    return bits;
}

static BOOL translateCompareFunc(MTLCompareFunction fn, unsigned int *outFn) {
    switch (fn) {
        case MTLCompareFunctionNever: *outFn=IGGT_CMP_NEVER; return YES;
        case MTLCompareFunctionLess: *outFn=IGGT_CMP_LESS; return YES;
        case MTLCompareFunctionEqual: *outFn=IGGT_CMP_EQUAL; return YES;
        case MTLCompareFunctionLessEqual: *outFn=IGGT_CMP_LEQUAL; return YES;
        case MTLCompareFunctionGreater: *outFn=IGGT_CMP_GREATER; return YES;
        case MTLCompareFunctionNotEqual: *outFn=IGGT_CMP_NOTEQUAL; return YES;
        case MTLCompareFunctionGreaterEqual: *outFn=IGGT_CMP_GEQUAL; return YES;
        case MTLCompareFunctionAlways: *outFn=IGGT_CMP_ALWAYS; return YES;
        default: return NO;
    }
}

// Selector 20 can compare and conditionally replace a single D32 value.
// Use an exact binary fraction for each byte, including the initial clear.
static unsigned int stencilDepthBits(uint32_t value) {
    return floatBits((float)(value & 255u) / 256.0f);
}

static BOOL translateStencilFace(MTLStencilDescriptor *face, unsigned int *cmp, BOOL *replace) {
    *cmp=IGGT_CMP_ALWAYS;
    *replace=NO;
    if (!face) return YES;
    if (!translateCompareFunc(face.stencilCompareFunction,cmp) ||
        face.stencilFailureOperation!=MTLStencilOperationKeep ||
        face.depthFailureOperation!=MTLStencilOperationKeep) return NO;
    if (*cmp!=IGGT_CMP_ALWAYS && *cmp!=IGGT_CMP_NEVER && (face.readMask&255u)!=255u) return NO;
    if (face.depthStencilPassOperation==MTLStencilOperationKeep || !(face.writeMask&255u)) return YES;
    if (face.depthStencilPassOperation!=MTLStencilOperationReplace || (face.writeMask&255u)!=255u) return NO;
    *replace=YES;
    return YES;
}

id<MTLDepthStencilState> IGGTNewDepthStencilState(id<MTLDevice> device,
    MTLDepthStencilDescriptor *descriptor) {
    if (!device || !descriptor) return nil;
    unsigned int front,back;
    BOOL writeFront,writeBack;
    if (!translateStencilFace(descriptor.frontFaceStencil,&front,&writeFront) ||
        !translateStencilFace(descriptor.backFaceStencil,&back,&writeBack) ||
        front!=back || writeFront!=writeBack) return nil;
    unsigned int cmp=IGGT_CMP_ALWAYS;
    if (!translateCompareFunc(descriptor.depthCompareFunction,&cmp)) return nil;
    IGGTDepthStencilState *state=[IGGTDepthStencilState new];
    state.device=device;
    state.label=descriptor.label;
    state.depthCompareFunc=cmp;
    state.depthWriteEnable=descriptor.isDepthWriteEnabled;
    state.depthTestEnable=(cmp!=IGGT_CMP_ALWAYS) || descriptor.isDepthWriteEnabled;
    state.stencilEnabled=(front!=IGGT_CMP_ALWAYS) || writeFront;
    if (state.stencilEnabled && state.depthTestEnable) return nil;
    state.stencilCompareFunc=front;
    state.stencilReplace=writeFront;
    return (id<MTLDepthStencilState>)state;
}

static BOOL translateSamplerFilter(MTLSamplerMinMagFilter f, unsigned int *outF) {
    if (f==MTLSamplerMinMagFilterNearest) { *outF=IGGT_FILTER_NEAREST; return YES; }
    if (f==MTLSamplerMinMagFilterLinear) { *outF=IGGT_FILTER_LINEAR; return YES; }
    return NO;
}

static BOOL translateSamplerAddr(MTLSamplerAddressMode m, unsigned int *outM) {
    if (m==MTLSamplerAddressModeRepeat) { *outM=IGGT_ADDR_WRAP; return YES; }
    if (m==MTLSamplerAddressModeMirrorRepeat) { *outM=IGGT_ADDR_MIRROR; return YES; }
    if (m==MTLSamplerAddressModeClampToEdge) { *outM=IGGT_ADDR_CLAMP; return YES; }
    return NO;
}

id<MTLSamplerState> IGGTNewSamplerState(id<MTLDevice> device, MTLSamplerDescriptor *descriptor) {
    if (!device || !descriptor) return nil;
    const BOOL zero=!descriptor.normalizedCoordinates && descriptor.sAddressMode==MTLSamplerAddressModeClampToZero;
    if (descriptor.mipFilter!=MTLSamplerMipFilterNotMipmapped ||
        descriptor.minFilter!=descriptor.magFilter ||
        descriptor.sAddressMode!=descriptor.tAddressMode ||
        descriptor.maxAnisotropy>1 ||
        (!descriptor.normalizedCoordinates && !zero && descriptor.sAddressMode!=MTLSamplerAddressModeClampToEdge) ||
        descriptor.compareFunction!=MTLCompareFunctionNever) return nil;
    unsigned int filter=0u, addr=0u;
    if (!translateSamplerFilter(descriptor.minFilter,&filter) ||
        !translateSamplerAddr(zero ? MTLSamplerAddressModeClampToEdge : descriptor.sAddressMode,&addr)) return nil;
    IGGTSamplerState *state=[IGGTSamplerState new];
    state.device=device;
    state.label=descriptor.label;
    state.filterMode=filter;
    state.addrMode=addr;
    state.pixelCoordinates=!descriptor.normalizedCoordinates;
    state.clampToZero=zero;
    return (id<MTLSamplerState>)state;
}

@interface IGGTClearEncoder : NSObject {
@public
    struct IgGtRenderDrawCmd _draws[IGGT_HIGHRES_MAX_DRAWS];
    struct IgGtRenderVertex3DBits _vertices[IGGT_HIGHRES_MAX_VERTICES];
    struct IgGtFullDrawCmd _fullDraws[IGGT_FULL_MAX_DRAWS];
    unsigned int _drawCount;
    unsigned int _vertexCount;
    unsigned int _mvpBits[16];
    unsigned int _vsParamsBits[16];
    unsigned int _psParamsBits[16];
    BOOL _hasCustomMvp;
    BOOL _hasVsParams;
    BOOL _hasPsParams;
    BOOL _hasCustomShader;
    BOOL _hasMultiTexture;
    unsigned int _cullMode;
    unsigned int _frontCCW;
    BOOL _depthTestEnable;
    BOOL _depthWriteEnable;
    unsigned int _depthCompareFunc;
    uint8_t _frontReference, _backReference;
    BOOL _stencilEnabled;
    BOOL _stencilReplace;
    unsigned int _stencilCompareFunc;
    BOOL _scissorEnable;
    unsigned int _scissorMinX, _scissorMinY, _scissorMaxX, _scissorMaxY;
    BOOL _customViewport;
    unsigned int _vpOriginX, _vpOriginY, _vpWidth, _vpHeight;
    unsigned int _vpMinDepthBits, _vpMaxDepthBits;
    unsigned int _samplerFilter;
    unsigned int _samplerAddrMode;
    unsigned int _fillMode;
    BOOL _depthClipDisable;
    BOOL _depthBiasEnable;
    unsigned int _depthBiasConstantBits;
    unsigned int _depthBiasSlopeBits;
    unsigned int _depthBiasClampBits;
    BOOL _uses3DFeatures;
}
@property (nonatomic, strong) NSMutableData *fullVerticesData;
@property (nonatomic, strong) NSMutableArray *drawTextures;
@property (nonatomic, strong) NSMutableArray *drawPipelines;
@property (nonatomic, strong) IGGTClearTexture *target;
@property (nonatomic, strong) IGGTClearTexture *depthTarget;
@property (nonatomic, strong) IGGTClearTexture *stencilTarget;
@property (nonatomic, strong) IGGTClearTexture *discardRG16;
@property (nonatomic, strong) id<MTLBuffer> maskBuffer;
@property (nonatomic) NSUInteger maskOffset;
@property (nonatomic, strong) id<MTLBuffer> fragmentBuffer;
@property (nonatomic) NSUInteger fragmentOffset;
@property (nonatomic) IGGTRenderBoxKernel pendingInterior;
@property (nonatomic, strong) NSData *pendingShape;
@property (nonatomic, strong) IGGTClearTexture *sampledTexture;
@property (nonatomic, strong) IGGTClearTexture *boundFragmentTexture;
@property (nonatomic, strong) IGGTClearTexture *boundFragmentTexture3;
@property (nonatomic) uint32_t color;
@property (nonatomic) unsigned int loadAction;
@property (nonatomic) unsigned int clearDepthBits;
@property (nonatomic, copy) void (^end)(void);
@property (nonatomic, copy) void (^reject)(NSString *);
@property (atomic, copy) NSString *label;
@property (nonatomic, strong) id<MTLRenderPipelineState> pipeline;
@property (nonatomic, strong) id<MTLBuffer> vertexBuffer;
@property (nonatomic) NSUInteger vertexOffset;
@property (nonatomic, strong) NSData *inlineVertexData;
@property (nonatomic, strong) id<MTLBuffer> vertexBuffer1;
@property (nonatomic) NSUInteger vertexOffset1;
@property (nonatomic, strong) NSData *inlineVertexData1;
@property (nonatomic, strong) id<MTLBuffer> vertexBuffer2;
@property (nonatomic) NSUInteger vertexOffset2;
@property (nonatomic, strong) id<MTLBuffer> vertexBuffer3;
@property (nonatomic) NSUInteger vertexOffset3;
@property (nonatomic) BOOL triangleDrawn;
@property (nonatomic) BOOL ended;
@end

@implementation IGGTClearEncoder
- (instancetype)init {
    if ((self=[super init])) {
        _mvpBits[0]=_mvpBits[5]=_mvpBits[10]=_mvpBits[15]=floatBits(1.0f);
        _cullMode=IGGT_CULL_NONE;
        _frontCCW=0u;
        _depthCompareFunc=IGGT_CMP_ALWAYS;
        _vpMinDepthBits=0u;
        _vpMaxDepthBits=floatBits(1.0f);
        _samplerFilter=IGGT_FILTER_NEAREST;
        _samplerAddrMode=IGGT_ADDR_CLAMP;
        _fullVerticesData=[NSMutableData new];
        _drawTextures=[NSMutableArray new];
        _drawPipelines=[NSMutableArray new];
    }
    return self;
}
- (id<MTLDevice>)device { return self.target.device; }
- (void)endEncoding {
    if (self.pendingInterior) self.reject(@"Incomplete RenderBox edge and interior pair");
    if (self.ended) self.reject(@"Encoder already ended");
    else {
        self.ended=YES;
        self.end();
    }
}
- (void)setRenderPipelineState:(id<MTLRenderPipelineState>)state {
    IGGTRenderPipelineConfig cfg={};
    if (self.ended || !IGGTGetRenderPipelineConfig(state,self.target.device,&cfg)) {
        self.reject(@"Only bounded IntelGt BGRA8 render pipelines are supported");
        return;
    }
    if (!cfg.is3D && self.triangleDrawn && !_uses3DFeatures) {
        self.reject(@"Legacy 2D triangle pipeline supports one draw");
        return;
    }
    if (cfg.expectsDepth && !self.depthTarget) {
        self.reject(@"Pipeline expects Depth32Float attachment absent from render pass");
        return;
    }
    if (cfg.expectsStencil!=(self.stencilTarget!=nil)) {
        self.reject(@"Pipeline and render pass disagree on Stencil8");
        return;
    }
    if (cfg.discardRG16!=(self.discardRG16!=nil)) {
        self.reject(@"Pipeline and pass disagree on discarded RG16Float attachment");
        return;
    }
    if (cfg.is3D) _uses3DFeatures=YES;
    self.pipeline=state;
}
- (void)setDepthStencilState:(id<MTLDepthStencilState>)state {
    IGGTDepthStencilState *known=(IGGTDepthStencilState *)state;
    if (self.ended) { self.reject(@"Encoder already ended"); return; }
    if (!state) {
        _stencilEnabled=NO;
        _depthTestEnable=NO;
        _depthWriteEnable=NO;
        _depthCompareFunc=IGGT_CMP_ALWAYS;
        return;
    }
    if (![known isKindOfClass:[IGGTDepthStencilState class]] || known.device!=self.target.device) {
        self.reject(@"Unsupported or foreign depth-stencil state");
        return;
    }
    if ((known.depthTestEnable || known.depthWriteEnable) && !self.depthTarget) {
        self.reject(@"Depth test/write requires a Depth32Float render-pass attachment");
        return;
    }
    if (known.stencilEnabled && !self.stencilTarget) {
        self.reject(@"Stencil state requires a transient Stencil8 attachment");
        return;
    }
    _stencilEnabled=known.stencilEnabled;
    _stencilReplace=known.stencilReplace;
    _stencilCompareFunc=known.stencilCompareFunc;
    _depthTestEnable=known.depthTestEnable;
    _depthWriteEnable=known.depthWriteEnable;
    _depthCompareFunc=known.depthCompareFunc;
    _uses3DFeatures=YES;
}
- (void)setCullMode:(MTLCullMode)cullMode {
    if (self.ended) { self.reject(@"Encoder already ended"); return; }
    if (cullMode==MTLCullModeNone) _cullMode=IGGT_CULL_NONE;
    else if (cullMode==MTLCullModeFront) { _cullMode=IGGT_CULL_FRONT; _uses3DFeatures=YES; }
    else if (cullMode==MTLCullModeBack) { _cullMode=IGGT_CULL_BACK; _uses3DFeatures=YES; }
    else self.reject(@"Unsupported cull mode");
}
- (void)setFrontFacingWinding:(MTLWinding)winding {
    if (self.ended) { self.reject(@"Encoder already ended"); return; }
    if (winding==MTLWindingClockwise) _frontCCW=0u;
    else if (winding==MTLWindingCounterClockwise) { _frontCCW=1u; _uses3DFeatures=YES; }
    else self.reject(@"Unsupported front-facing winding");
}
- (void)setTriangleFillMode:(MTLTriangleFillMode)fillMode {
    if (self.ended) { self.reject(@"Encoder already ended"); return; }
    if (fillMode==MTLTriangleFillModeFill) _fillMode=IGGT_FILL_SOLID;
    else if (fillMode==MTLTriangleFillModeLines) { _fillMode=IGGT_FILL_WIREFRAME; _uses3DFeatures=YES; }
    else self.reject(@"Unsupported triangle fill mode");
}
- (void)setDepthClipMode:(MTLDepthClipMode)depthClipMode {
    if (self.ended) { self.reject(@"Encoder already ended"); return; }
    if (depthClipMode==MTLDepthClipModeClip) _depthClipDisable=NO;
    else if (depthClipMode==MTLDepthClipModeClamp) { _depthClipDisable=YES; _uses3DFeatures=YES; }
    else self.reject(@"Unsupported depth clip mode");
}
- (void)setDepthBias:(float)depthBias slopeScale:(float)slopeScale clamp:(float)clamp {
    if (self.ended) { self.reject(@"Encoder already ended"); return; }
    if (!isfinite(depthBias) || !isfinite(slopeScale) || !isfinite(clamp)) {
        self.reject(@"Depth bias parameters must be finite");
        return;
    }
    if (depthBias==0.0f && slopeScale==0.0f && clamp==0.0f) {
        _depthBiasEnable=NO;
        _depthBiasConstantBits=0u;
        _depthBiasSlopeBits=0u;
        _depthBiasClampBits=0u;
        return;
    }
    _depthBiasEnable=YES;
    _depthBiasConstantBits=floatBits(depthBias);
    _depthBiasSlopeBits=floatBits(slopeScale);
    _depthBiasClampBits=floatBits(clamp);
    _uses3DFeatures=YES;
}
- (void)setVertexBufferOffset:(NSUInteger)offset atIndex:(NSUInteger)index {
    if (self.ended) { self.reject(@"Encoder already ended"); return; }
    if (index==0) {
        if (!self.vertexBuffer) { self.reject(@"No vertex buffer bound at index 0"); return; }
        [self setVertexBuffer:self.vertexBuffer offset:offset atIndex:0];
        return;
    }
    if (index==1 && self.vertexBuffer1) {
        [self setVertexBuffer:self.vertexBuffer1 offset:offset atIndex:1];
        return;
    }
    if (index==2 && self.vertexBuffer2) { self.vertexOffset2=offset; return; }
    if (index==3 && self.vertexBuffer3) { self.vertexOffset3=offset; return; }
    if (index>3 && index<31) return;
    self.reject(@"setVertexBufferOffset: only supported for index 0..30");
}
- (void)setViewport:(MTLViewport)vp {
    if (self.ended) { self.reject(@"Encoder already ended"); return; }
    if (!isfinite(vp.originX) || !isfinite(vp.originY) || !isfinite(vp.width) || !isfinite(vp.height) ||
        !isfinite(vp.znear) || !isfinite(vp.zfar) ||
        floor(vp.originX)!=vp.originX || floor(vp.originY)!=vp.originY ||
        floor(vp.width)!=vp.width || floor(vp.height)!=vp.height ||
        vp.originX<0.0 || vp.originY<0.0 || vp.width<1.0 || vp.height<1.0 ||
        vp.originX+vp.width>(double)self.target.width ||
        vp.originY+vp.height>(double)self.target.height ||
        vp.znear<0.0 || vp.znear>1.0 || vp.zfar<0.0 || vp.zfar>1.0) {
        self.reject(@"Viewport must have integer bounds within target and depth in [0, 1]");
        return;
    }
    _customViewport=YES;
    _vpOriginX=(unsigned int)vp.originX;
    _vpOriginY=(unsigned int)vp.originY;
    _vpWidth=(unsigned int)vp.width;
    _vpHeight=(unsigned int)vp.height;
    _vpMinDepthBits=floatBits((float)vp.znear);
    _vpMaxDepthBits=floatBits((float)vp.zfar);
    _uses3DFeatures=YES;
}
- (void)setScissorRect:(MTLScissorRect)rect {
    if (self.ended) { self.reject(@"Encoder already ended"); return; }
    if (!rect.width || !rect.height ||
        rect.x>=self.target.width || rect.width>self.target.width-rect.x ||
        rect.y>=self.target.height || rect.height>self.target.height-rect.y) {
        self.reject(@"Scissor rectangle exceeds render target bounds");
        return;
    }
    _scissorEnable=YES;
    _scissorMinX=(unsigned int)rect.x;
    _scissorMinY=(unsigned int)rect.y;
    _scissorMaxX=(unsigned int)(rect.x+rect.width-1u);
    _scissorMaxY=(unsigned int)(rect.y+rect.height-1u);
    _uses3DFeatures=YES;
}
- (void)setVertexBuffer:(id<MTLBuffer>)buffer offset:(NSUInteger)offset atIndex:(NSUInteger)index {
    if (self.ended || !buffer || buffer.device!=self.target.device || offset%sizeof(float) ||
        offset>buffer.length) {
        self.reject(@"Invalid vertex buffer binding");
        return;
    }
    if (index==0) {
        if (buffer.length-offset<24u) {
            self.reject(@"Vertex buffer must hold at least three vertices");
            return;
        }
        self.vertexBuffer=buffer;
        self.vertexOffset=offset;
        self.inlineVertexData=nil;
        return;
    }
    if (index==1) {
        self.vertexBuffer1=buffer;
        self.vertexOffset1=offset;
        self.inlineVertexData1=nil;
        if (self.discardRG16) return; // RenderBox instance records, not an MVP
        IGGTRenderPipelineConfig curCfg={};
        const BOOL isSlot1Verts=(self.vertexBuffer2!=nil) ||
            (self.pipeline && IGGTGetRenderPipelineConfig(self.pipeline,self.target.device,&curCfg) &&
             curCfg.vertexBufferIndex==1u);
        if (isSlot1Verts) { _uses3DFeatures=YES; return; }
        if (buffer.length-offset<sizeof(IGGTRenderUniforms3D) || !buffer.contents) {
            self.reject(@"Uniform buffer at index 1 must hold at least a 64-byte 4x4 MVP matrix");
            return;
        }
        const NSUInteger avail=buffer.length-offset;
        const float *m=(const float *)((const uint8_t *)buffer.contents+offset);
        for (int i=0; i<16; ++i) {
            if (!isfinite(m[i])) { self.reject(@"Non-finite MVP uniform matrix"); return; }
            _mvpBits[i]=floatBits(m[i]);
        }
        if (avail>64u) {
            const NSUInteger extraFloats=(avail-64u)/sizeof(float);
            const NSUInteger count=extraFloats<16u ? extraFloats : 16u;
            memset(_vsParamsBits,0,sizeof(_vsParamsBits));
            for (NSUInteger i=0; i<count; ++i) {
                if (!isfinite(m[16+i])) { self.reject(@"Non-finite VS extra uniform"); return; }
                _vsParamsBits[i]=floatBits(m[16+i]);
            }
            _hasVsParams=YES;
        }
        _hasCustomMvp=YES;
        _uses3DFeatures=YES;
        return;
    }
    if (index==2) { self.vertexBuffer2=buffer; self.vertexOffset2=offset; _uses3DFeatures=YES; return; }
    if (index==3) { self.vertexBuffer3=buffer; self.vertexOffset3=offset; _uses3DFeatures=YES; return; }
    if (index>3 && index<31) return; // Auxiliary framework vertex buffers
    self.reject(@"Only vertex buffer indices 0..30 are supported");
}
- (void)setVertexBytes:(const void *)bytes length:(NSUInteger)length atIndex:(NSUInteger)index {
    if (self.ended || !bytes) {
        self.reject(@"Invalid inline vertex bytes binding");
        return;
    }
    if (index==0) {
        if (length<24u ||
            length>IGGT_FULL_DATA_BYTES) {
            self.reject(@"Inline vertex bytes out of bounds");
            return;
        }
        self.inlineVertexData=[NSData dataWithBytes:bytes length:length];
        self.vertexBuffer=nil;
        self.vertexOffset=0;
        _uses3DFeatures=YES;
        return;
    }
    if (index==1) {
        self.inlineVertexData1=[NSData dataWithBytes:bytes length:length];
        self.vertexBuffer1=nil;
        self.vertexOffset1=0;
        IGGTRenderPipelineConfig curCfg={};
        const BOOL isSlot1Verts=self.pipeline && IGGTGetRenderPipelineConfig(self.pipeline,self.target.device,&curCfg) &&
                                curCfg.vertexBufferIndex==1u;
        if (isSlot1Verts) { _uses3DFeatures=YES; return; }
        if (length<sizeof(IGGTRenderUniforms3D) || length>128u || (length%sizeof(float))!=0) {
            self.reject(@"Vertex uniform bytes at index 1 must be 64..128 bytes");
            return;
        }
        const float *m=(const float *)bytes;
        for (int i=0; i<16; ++i) {
            if (!isfinite(m[i])) { self.reject(@"Non-finite MVP uniform matrix"); return; }
            _mvpBits[i]=floatBits(m[i]);
        }
        if (length>64u) {
            const NSUInteger count=(length-64u)/sizeof(float);
            memset(_vsParamsBits,0,sizeof(_vsParamsBits));
            for (NSUInteger i=0; i<count && i<16u; ++i) {
                if (!isfinite(m[16+i])) { self.reject(@"Non-finite VS extra uniform"); return; }
                _vsParamsBits[i]=floatBits(m[16+i]);
            }
            _hasVsParams=YES;
        }
        _hasCustomMvp=YES;
        _uses3DFeatures=YES;
        return;
    }
    if (index==2) {
        if (!length || length>64u || (length%sizeof(float))!=0) {
            self.reject(@"Vertex params at index 2 must be 4..64 bytes");
            return;
        }
        const float *p=(const float *)bytes;
        const NSUInteger count=length/sizeof(float);
        memset(_vsParamsBits,0,sizeof(_vsParamsBits));
        for (NSUInteger i=0; i<count; ++i) {
            if (!isfinite(p[i])) { self.reject(@"Non-finite VS params"); return; }
            _vsParamsBits[i]=floatBits(p[i]);
        }
        _hasVsParams=YES;
        _uses3DFeatures=YES;
        return;
    }
    self.reject(@"Only vertex byte indices 0, 1, and 2 are supported");
}
- (void)setFragmentBytes:(const void *)bytes length:(NSUInteger)length atIndex:(NSUInteger)index {
    if (self.ended || !bytes || !length) {
        self.reject(@"Fragment uniform bytes must be non-empty");
        return;
    }
    if (index>0) return; // Additional framework uniform slots accepted cleanly
    if (length>4096u || (length%sizeof(float))!=0) {
        self.reject(@"Fragment uniform bytes at index 0 must be 4..4096 bytes");
        return;
    }
    const float *p=(const float *)bytes;
    const NSUInteger totalFloats=length/sizeof(float);
    const NSUInteger count=totalFloats<16u ? totalFloats : 16u;
    memset(_psParamsBits,0,sizeof(_psParamsBits));
    for (NSUInteger i=0; i<count; ++i) {
        if (isfinite(p[i])) _psParamsBits[i]=floatBits(p[i]);
    }
    _hasPsParams=YES;
    _uses3DFeatures=YES;
}
- (void)setFragmentBuffer:(id<MTLBuffer>)buffer offset:(NSUInteger)offset atIndex:(NSUInteger)index {
    if (self.ended || !buffer || buffer.device!=self.target.device || !buffer.contents ||
        offset>=buffer.length || (offset%sizeof(float))!=0) {
        self.reject(@"Invalid fragment uniform buffer binding");
        return;
    }
    if (self.discardRG16) {
        if (index==2) { self.maskBuffer=buffer; self.maskOffset=offset; }
        if (index==0) { self.fragmentBuffer=buffer; self.fragmentOffset=offset; }
        return;
    }
    if (index>0) return; // Auxiliary framework fragment buffers accepted cleanly
    const NSUInteger avail=buffer.length-offset;
    const NSUInteger copyLen=avail>64u ? 64u : (avail & ~3u);
    [self setFragmentBytes:(const uint8_t *)buffer.contents+offset length:copyLen atIndex:0];
}
- (void)setFragmentTexture:(id<MTLTexture>)texture atIndex:(NSUInteger)index {
    if (self.ended) {
        self.reject(@"Encoder already ended");
        return;
    }
    if (index!=0 && index!=3) return; // Auxiliary framework fragment textures accepted cleanly
    if (!texture) {
        if (index==0) self.boundFragmentTexture=nil;
        else self.boundFragmentTexture3=nil;
        return;
    }
    IGGTClearTexture *known=(IGGTClearTexture *)texture;
    const BOOL validTexFmt=(known.storedPixelFormat==MTLPixelFormatBGRA8Unorm ||
                            known.storedPixelFormat==MTLPixelFormatBGRA8Unorm_sRGB ||
                            known.storedPixelFormat==MTLPixelFormatRGBA8Unorm ||
                            known.storedPixelFormat==MTLPixelFormatRGBA8Unorm_sRGB ||
                            known.storedPixelFormat==MTLPixelFormatR8Unorm);
    if (![known isKindOfClass:[IGGTClearTexture class]] || known.device!=self.target.device ||
        !validTexFmt ||
        !(known.storedUsage&MTLTextureUsageShaderRead) ||
        known.width>IGGT_FULL_MAX_WIDTH || known.height>IGGT_FULL_MAX_HEIGHT) {
        self.reject(@"Unsupported or oversized fragment texture");
        return;
    }
    if (index==0) self.boundFragmentTexture=known;
    else self.boundFragmentTexture3=known;
    _uses3DFeatures=YES;
}
- (void)setFragmentSamplerState:(id<MTLSamplerState>)sampler atIndex:(NSUInteger)index {
    if (self.ended) {
        self.reject(@"Encoder already ended");
        return;
    }
    if (index>0) return; // Auxiliary framework samplers accepted cleanly
    if (!sampler) {
        _samplerFilter=IGGT_FILTER_NEAREST;
        _samplerAddrMode=IGGT_ADDR_CLAMP;
        return;
    }
    IGGTSamplerState *known=(IGGTSamplerState *)sampler;
    if (![known isKindOfClass:[IGGTSamplerState class]] || known.device!=self.target.device ||
        known.pixelCoordinates) {
        self.reject(@"Unsupported or foreign fragment sampler state");
        return;
    }
    _samplerFilter=known.filterMode;
    _samplerAddrMode=known.addrMode;
    _uses3DFeatures=YES;
}
- (void)encodeDrawWithType:(MTLPrimitiveType)type
                     count:(NSUInteger)count
                   indexed:(BOOL)indexed
               vertexStart:(NSUInteger)start
               indexBuffer:(id<MTLBuffer>)indexBuffer
         indexBufferOffset:(NSUInteger)indexOffset
                 indexType:(MTLIndexType)indexType instances:(NSUInteger)instances {
    IGGTRenderPipelineConfig cfg={};
    if (self.ended || !self.pipeline || !IGGTGetRenderPipelineConfig(self.pipeline,self.target.device,&cfg)) {
        self.reject(@"Draw requires an active render pipeline");
        return;
    }
    if (cfg.renderBox!=IGGTRBMask && instances!=1) {
        self.reject(@"Only instanceCount == 1 is supported"); return;
    }
    const BOOL useSlot1=(cfg.hasVertexDesc && cfg.vertexBufferIndex==1u);
    const void *srcBytes=useSlot1
        ? (self.inlineVertexData1 ? self.inlineVertexData1.bytes
           : (self.vertexBuffer1 ? ((const uint8_t *)self.vertexBuffer1.contents+self.vertexOffset1) : NULL))
        : (self.inlineVertexData ? self.inlineVertexData.bytes
           : (self.vertexBuffer ? ((const uint8_t *)self.vertexBuffer.contents+self.vertexOffset) : NULL));
    NSUInteger srcLen=useSlot1
        ? (self.inlineVertexData1 ? self.inlineVertexData1.length
           : (self.vertexBuffer1 ? (self.vertexBuffer1.length-self.vertexOffset1) : 0))
        : (self.inlineVertexData ? self.inlineVertexData.length
           : (self.vertexBuffer ? (self.vertexBuffer.length-self.vertexOffset) : 0));
    float qcUvScaleX=1.0f, qcUvScaleY=1.0f, qcUvOffX=0.0f, qcUvOffY=0.0f;
    if (useSlot1) {
        // QuartzCore binds 64-byte column-major MVP matrix at vertex buffer slot 2 (written before draw!),
        // and (scaleU, scaleV, offU, offV) affine texture transform at vertex buffer slot 3!
        const void *mvpSrc=NULL;
        NSUInteger mvpLen=0;
        if (self.vertexBuffer2 && self.vertexBuffer2.contents && self.vertexOffset2<=self.vertexBuffer2.length) {
            mvpSrc=(const uint8_t *)self.vertexBuffer2.contents+self.vertexOffset2;
            mvpLen=self.vertexBuffer2.length-self.vertexOffset2;
        } else if (self.inlineVertexData) {
            mvpSrc=self.inlineVertexData.bytes; mvpLen=self.inlineVertexData.length;
        } else if (self.vertexBuffer && self.vertexBuffer.contents && self.vertexOffset<=self.vertexBuffer.length) {
            mvpSrc=(const uint8_t *)self.vertexBuffer.contents+self.vertexOffset;
            mvpLen=self.vertexBuffer.length-self.vertexOffset;
        }
        if (mvpSrc && mvpLen>=64u) {
            const float *m=(const float *)mvpSrc;
            BOOL allFinite=YES;
            for (int k=0; k<16; ++k) if (!isfinite(m[k])) { allFinite=NO; break; }
            if (allFinite && (m[0]!=0.0f || m[5]!=0.0f || m[15]!=0.0f)) {
                for (int k=0; k<16; ++k) _mvpBits[k]=floatBits(m[k]);
                _hasCustomMvp=YES;
            }
        }
        if (self.vertexBuffer3 && self.vertexBuffer3.contents &&
            self.vertexOffset3+16u<=self.vertexBuffer3.length) {
            const float *tm=(const float *)((const uint8_t *)self.vertexBuffer3.contents+self.vertexOffset3);
            if (isfinite(tm[0]) && isfinite(tm[1]) && tm[0]!=0.0f && tm[1]!=0.0f) {
                qcUvScaleX=tm[0];
                qcUvScaleY=tm[1];
                if (isfinite(tm[2]) && isfinite(tm[3])) {
                    qcUvOffX=tm[2];
                    qcUvOffY=tm[3];
                }
            }
        }
        _uses3DFeatures=YES;
    }
    if (!srcBytes) {
        self.reject(@"Draw requires bound vertex data");
        return;
    }
    if (!indexed && !cfg.is3D && !_uses3DFeatures) {
        if (type!=MTLPrimitiveTypeTriangle || start!=0 || count!=3 || self.triangleDrawn) {
            self.reject(@"Expected one three-vertex triangle draw");
            return;
        }
    }
    unsigned int topo=0u;
    if (type==MTLPrimitiveTypeTriangle) {
        if (count<3 || (count%3)!=0) { self.reject(@"Triangle list vertex count must be a multiple of 3"); return; }
        topo=IGGT_TOPO_TRILIST;
    } else if (type==MTLPrimitiveTypeTriangleStrip) {
        if (count<3) { self.reject(@"Triangle strip requires at least 3 vertices"); return; }
        topo=IGGT_TOPO_TRISTRIP;
        _uses3DFeatures=YES;
    } else {
        self.reject(@"Only Triangle and TriangleStrip primitive types are supported");
        return;
    }
    if (_drawCount>=IGGT_FULL_MAX_DRAWS || count>IGGT_FULL_MAX_VERTICES-_vertexCount) {
        self.reject(@"Render pass exceeded bounded draw or vertex budget");
        return;
    }
    // The built-in affine vertex shader can carry a constant reference in Z.
    // Preserve XY, W and clipping. A programmable VS can ignore the MVP.
    if (_stencilEnabled && (cfg.hasCustomVs || _frontReference!=_backReference ||
        _depthBiasEnable || _vpMinDepthBits!=0u || _vpMaxDepthBits!=floatBits(1.0f) ||
        _mvpBits[3] || _mvpBits[7] || _mvpBits[11] || _mvpBits[15]!=floatBits(1.0f))) {
        self.reject(@"Transient Stencil8 requires a common reference, affine MVP and unbiased depth range");
        return;
    }
    const void *idxBytes=NULL;
    NSUInteger idxStride=0;
    if (indexed) {
        if (!indexBuffer || indexBuffer.device!=self.target.device || !indexBuffer.contents) {
            self.reject(@"Indexed draw requires a valid device-local index buffer");
            return;
        }
        if (indexType==MTLIndexTypeUInt16) idxStride=2u;
        else if (indexType==MTLIndexTypeUInt32) idxStride=4u;
        else { self.reject(@"Unsupported index type"); return; }
        if ((indexOffset%idxStride)!=0u || indexOffset>indexBuffer.length ||
            count>(indexBuffer.length-indexOffset)/idxStride) {
            self.reject(@"Index buffer range exceeds buffer bounds");
            return;
        }
        idxBytes=(const uint8_t *)indexBuffer.contents+indexOffset;
        _uses3DFeatures=YES;
    }
    IGGTRenderBoxDraw rb={};
    __attribute__((objc_precise_lifetime)) NSMutableData *glyphs=nil;
    IGGTClearTexture *maskTexture=nil;
    static const uint16_t quad[]={1,0,2,3}, edge[]={4,0,5,1,6,2,7,3,4,0}, interior[]={5,4,6,7};
    if (cfg.renderBox) {
        const BOOL shape=cfg.renderBox==IGGTRBSolid || cfg.renderBox==IGGTRBGradient;
        const BOOL outline=shape && cfg.blendEnable;
        const uint16_t *expected=outline ? edge : shape ? interior : quad;
        if (!indexed || indexType!=MTLIndexTypeUInt16 || type!=MTLPrimitiveTypeTriangleStrip ||
            count!=(outline ? 10u : 4u) || memcmp(idxBytes,expected,count*sizeof(uint16_t)) ||
            self.fragmentBuffer!=self.vertexBuffer || !self.vertexBuffer || self.fragmentOffset!=self.vertexOffset ||
            _stencilEnabled || _hasCustomMvp || _customViewport || _cullMode!=IGGT_CULL_NONE) {
            self.reject(@"Unsupported RenderBox buffers, indices or render state"); return;
        }
        // Combine the antialiased ring and its opaque interior into one analytic
        // draw. A missing or mismatched second draw rejects the entire command.
        if (self.pendingInterior) {
            if (self.pendingInterior!=cfg.renderBox || outline || self.pendingShape.length>srcLen ||
                memcmp(self.pendingShape.bytes,srcBytes,self.pendingShape.length)) {
                self.reject(@"RenderBox interior does not match preceding edge"); return;
            }
            self.pendingInterior=IGGTRBNone;
            self.pendingShape=nil;
            return;
        }
        if (cfg.renderBox==IGGTRBMask) {
            if (!instances || instances>(IGGT_FULL_MAX_VERTICES-_vertexCount)/6 || !self.vertexBuffer1.contents ||
                !self.maskBuffer.contents || self.vertexOffset1>=self.vertexBuffer1.length || self.maskOffset>=self.maskBuffer.length) {
                self.reject(@"Invalid RenderBox glyph buffers or instance count"); return;
            }
            count=instances*6;
            glyphs=[NSMutableData dataWithLength:count*sizeof(IGGTRenderVertex3D)];
            maskTexture=(IGGTClearTexture *)IGGTPlanRenderBoxGlyphs(self.device,srcBytes,srcLen,
                (const uint8_t *)self.vertexBuffer1.contents+self.vertexOffset1,self.vertexBuffer1.length-self.vertexOffset1,
                instances,(const uint8_t *)self.maskBuffer.contents+self.maskOffset,self.maskBuffer.length-self.maskOffset,
                glyphs.mutableBytes,rb.params);
            if (!maskTexture) { self.reject(@"Unsupported RenderBox glyph mask layout"); return; }
            indexed=NO;
            topo=IGGT_TOPO_TRILIST;
            srcBytes=glyphs.bytes;
            srcLen=glyphs.length;
        } else {
            if ((shape && !outline) || !IGGTPlanRenderBoxQuad(cfg.renderBox,srcBytes,srcLen,
                    self.target.width,self.target.height,&rb)) {
                self.reject(@"Unsupported RenderBox shape or gradient"); return;
            }
            if (outline) {
                rb.params[3]=cfg.continuousCorners ? 1.0f : 0.0f;
                self.pendingShape=[NSData dataWithBytes:srcBytes length:cfg.renderBox==IGGTRBSolid ? 92u : 140u];
                self.pendingInterior=cfg.renderBox;
            }
            srcBytes=rb.quad;
            srcLen=sizeof(rb.quad);
            idxBytes=quad;
            count=4;
        }
    }
    const NSUInteger stride=(cfg.is3D && cfg.hasVertexDesc) ? cfg.vertexStride :
        (cfg.is3D ? sizeof(IGGTRenderVertex3D) : sizeof(IGGTTriangleVertex));
    const NSUInteger availVerts=srcLen/stride;
    if (!indexed && (start>availVerts || count>availVerts-start)) {
        self.reject(@"Draw vertex range exceeds bound vertex buffer");
        return;
    }
    const BOOL drawNeedsTexRaw=(cfg.hasCustomPs ? cfg.psUsesTexture
        : (cfg.psMode==IGGT_PS_MODE_TEXTURE_2D || cfg.psMode==IGGT_PS_MODE_LIT_TEXTURE_2D));
    IGGTClearTexture *activeDrawTex=(useSlot1 && self.boundFragmentTexture3)
        ? self.boundFragmentTexture3 : self.boundFragmentTexture;
    if (maskTexture) activeDrawTex=maskTexture;
    // QuartzCore fc_generic binds a 1x1 zero dummy texture for solid-color tinted glass draws!
    const BOOL isQcDummyTex=useSlot1 && drawNeedsTexRaw && activeDrawTex &&
                            activeDrawTex.width==1 && activeDrawTex.height==1;
    const BOOL drawNeedsTex=drawNeedsTexRaw && !isQcDummyTex;
    if (drawNeedsTex) {
        if (!activeDrawTex) {
            self.reject(@"Textured fragment pipeline requires fragment texture at index 0 or 3");
            return;
        }
        if (self.sampledTexture && self.sampledTexture!=activeDrawTex)
            _hasMultiTexture=YES;
        else
            self.sampledTexture=activeDrawTex;
    }
    if (cfg.hasCustomVs || cfg.hasCustomPs) { _hasCustomShader=YES; _uses3DFeatures=YES; }
    if (_drawCount>0u || start>0u || count!=3u) _uses3DFeatures=YES;

    const unsigned int baseVertex=_vertexCount;
    const NSUInteger oldFullBytes=self.fullVerticesData.length;
    [self.fullVerticesData increaseLengthBy:count*sizeof(struct IgGtRenderVertex3DBits)];
    struct IgGtRenderVertex3DBits *fullVerts=(struct IgGtRenderVertex3DBits *)self.fullVerticesData.mutableBytes;
    for (NSUInteger i=0; i<count; ++i) {
        NSUInteger vIdx=0;
        if (indexed) {
            if (idxStride==2u) {
                uint16_t raw=0;
                memcpy(&raw,(const uint8_t *)idxBytes+i*2u,sizeof(raw));
                vIdx=(NSUInteger)raw;
            } else {
                uint32_t raw=0;
                memcpy(&raw,(const uint8_t *)idxBytes+i*4u,sizeof(raw));
                vIdx=(NSUInteger)raw;
            }
            if (vIdx>=availVerts) {
                _vertexCount=baseVertex;
                self.fullVerticesData.length=oldFullBytes;
                self.reject(@"Vertex index out of bounds of bound vertex buffer");
                return;
            }
        } else {
            vIdx=start+i;
        }
        struct IgGtRenderVertex3DBits dst={};
        if (cfg.is3D && cfg.hasVertexDesc) {
            const uint8_t *vBase=(const uint8_t *)srcBytes+vIdx*stride;
            float pos[4]={0.0f, 0.0f, 0.0f, 1.0f};
            float attr[4]={1.0f, 1.0f, 1.0f, 1.0f};
            memcpy(pos,vBase+cfg.posOffset,cfg.posComponents*sizeof(float));
            if (cfg.attrIsUChar4Norm) {
                const uint8_t *c=vBase+cfg.attrOffset;
                if (cfg.hasCustomPs && cfg.psUsesPushConstants && !drawNeedsTex && cfg.hasUvAttr) {
                    // QuartzCore procedural rounded-corner SDF: pass uv0 in attr0.xy, card RGBA in psParams[0..3]!
                    float uv[2]={0.0f, 0.0f};
                    memcpy(uv,vBase+cfg.uvOffset,sizeof(uv));
                    attr[0]=uv[0]; attr[1]=uv[1]; attr[2]=0.0f; attr[3]=1.0f;
                    if (i==0) {
                        _psParamsBits[0]=floatBits(c[0]/255.0f);
                        _psParamsBits[1]=floatBits(c[1]/255.0f);
                        _psParamsBits[2]=floatBits(c[2]/255.0f);
                        _psParamsBits[3]=floatBits(c[3]/255.0f);
                        _hasPsParams=YES;
                    }
                } else if (drawNeedsTex && cfg.hasUvAttr) {
                    float uv[2]={0.0f, 0.0f};
                    memcpy(uv,vBase+cfg.uvOffset,sizeof(uv));
                    attr[0]=uv[0]*qcUvScaleX+qcUvOffX;
                    attr[1]=uv[1]*qcUvScaleY+qcUvOffY;
                    if ((c[0]==0 && c[1]==0 && c[2]==0 && (c[3]==0 || c[3]==255)) ||
                        (c[0]==255 && c[1]==255 && c[2]==255 && c[3]==255)) {
                        attr[2]=1.0f;
                        attr[3]=1.0f;
                    } else {
                        attr[2]=((float)(c[0]+c[1]+c[2]))/(3.0f*255.0f);
                        attr[3]=((float)c[3])/255.0f;
                    }
                } else {
                    attr[0]=c[0]/255.0f; attr[1]=c[1]/255.0f; attr[2]=c[2]/255.0f; attr[3]=c[3]/255.0f;
                }
            } else if (cfg.attrComponents>0u) {
                attr[0]=0.0f; attr[1]=0.0f; attr[2]=0.0f; attr[3]=1.0f;
                memcpy(attr,vBase+cfg.attrOffset,cfg.attrComponents*sizeof(float));
            }
            for (int k=0; k<4; ++k) {
                if (!isfinite(pos[k]) || !isfinite(attr[k])) {
                    _vertexCount=baseVertex;
                    self.fullVerticesData.length=oldFullBytes;
                    self.reject(@"Non-finite MTLVertexDescriptor vertex attribute");
                    return;
                }
            }
            dst.xBits=floatBits(pos[0]);  dst.yBits=floatBits(pos[1]);
            dst.zBits=floatBits(pos[2]);  dst.wBits=floatBits(pos[3]);
            dst.a0Bits=floatBits(attr[0]); dst.a1Bits=floatBits(attr[1]);
            dst.a2Bits=floatBits(attr[2]); dst.a3Bits=floatBits(attr[3]);
        } else if (cfg.is3D) {
            IGGTRenderVertex3D v={};
            memcpy(&v,(const uint8_t *)srcBytes+vIdx*sizeof(v),sizeof(v));
            for (int k=0; k<4; ++k) {
                if (!isfinite(v.position[k]) || !isfinite(v.attr0[k])) {
                    _vertexCount=baseVertex;
                    self.fullVerticesData.length=oldFullBytes;
                    self.reject(@"Non-finite 3D vertex attribute");
                    return;
                }
            }
            dst.xBits=floatBits(v.position[0]); dst.yBits=floatBits(v.position[1]);
            dst.zBits=floatBits(v.position[2]); dst.wBits=floatBits(v.position[3]);
            dst.a0Bits=floatBits(v.attr0[0]);   dst.a1Bits=floatBits(v.attr0[1]);
            dst.a2Bits=floatBits(v.attr0[2]);   dst.a3Bits=floatBits(v.attr0[3]);
        } else {
            IGGTTriangleVertex v={};
            memcpy(&v,(const uint8_t *)srcBytes+vIdx*sizeof(v),sizeof(v));
            if (!isfinite(v.position[0]) || !isfinite(v.position[1]) ||
                !isfinite(v.color[0]) || !isfinite(v.color[1]) ||
                !isfinite(v.color[2]) || !isfinite(v.color[3])) {
                _vertexCount=baseVertex;
                self.fullVerticesData.length=oldFullBytes;
                self.reject(@"Non-finite 2D vertex attribute");
                return;
            }
            dst.xBits=floatBits(v.position[0]); dst.yBits=floatBits(v.position[1]);
            dst.zBits=0u;                       dst.wBits=floatBits(1.0f);
            dst.a0Bits=floatBits(v.color[0]);   dst.a1Bits=floatBits(v.color[1]);
            dst.a2Bits=floatBits(v.color[2]);   dst.a3Bits=floatBits(v.color[3]);
        }
        if (_stencilEnabled && !_depthClipDisable) {
            float mvp[16], position[4];
            memcpy(mvp,_mvpBits,sizeof(mvp));
            memcpy(position,&dst,sizeof(position));
            const float z=mvp[2]*position[0]+mvp[6]*position[1]+mvp[10]*position[2]+mvp[14]*position[3];
            if (!isfinite(z) || z<0.0f || z>position[3]) {
                _vertexCount=baseVertex;
                self.fullVerticesData.length=oldFullBytes;
                self.reject(@"Transient Stencil8 cannot replace clip-space Z outside the near/far planes");
                return;
            }
        }
        if (_vertexCount<IGGT_HIGHRES_MAX_VERTICES) _vertices[_vertexCount]=dst;
        fullVerts[_vertexCount]=dst;
        ++_vertexCount;
    }

    if (_drawCount<IGGT_HIGHRES_MAX_DRAWS) {
        struct IgGtRenderDrawCmd cmd={};
        cmd.topology=topo;
        cmd.vertexStart=baseVertex;
        cmd.vertexCount=(unsigned int)count;
        cmd.psMode=cfg.psMode;
        cmd.cullMode=_cullMode;
        cmd.frontCCW=_frontCCW;
        cmd.depthTestEnable=_depthTestEnable ? 1u : 0u;
        cmd.depthWriteEnable=_depthWriteEnable ? 1u : 0u;
        cmd.depthCompareFunc=_depthCompareFunc;
        cmd.blendEnable=cfg.blendEnable ? 1u : 0u;
        cmd.srcColorFactor=cfg.srcColorFactor;
        cmd.dstColorFactor=cfg.dstColorFactor;
        cmd.colorBlendOp=cfg.colorBlendOp;
        cmd.srcAlphaFactor=cfg.srcAlphaFactor;
        cmd.dstAlphaFactor=cfg.dstAlphaFactor;
        cmd.alphaBlendOp=cfg.alphaBlendOp;
        cmd.scissorEnable=_scissorEnable ? 1u : 0u;
        cmd.scissorMinX=_scissorMinX;
        cmd.scissorMinY=_scissorMinY;
        cmd.scissorMaxX=_scissorMaxX;
        cmd.scissorMaxY=_scissorMaxY;
        cmd.customViewport=_customViewport ? 1u : 0u;
        cmd.vpOriginX=_vpOriginX;
        cmd.vpOriginY=_vpOriginY;
        cmd.vpWidth=_vpWidth;
        cmd.vpHeight=_vpHeight;
        cmd.vpMinDepthBits=_vpMinDepthBits;
        cmd.vpMaxDepthBits=_vpMaxDepthBits;
        cmd.samplerFilter=_samplerFilter;
        cmd.samplerAddrMode=_samplerAddrMode;
        cmd.fillMode=_fillMode;
        cmd.colorWriteDisableMask=cfg.colorWriteDisableMask;
        cmd.depthClipDisable=_depthClipDisable ? 1u : 0u;
        cmd.depthBiasEnable=_depthBiasEnable ? 1u : 0u;
        cmd.depthBiasConstantBits=_depthBiasConstantBits;
        cmd.depthBiasSlopeBits=_depthBiasSlopeBits;
        cmd.depthBiasClampBits=_depthBiasClampBits;
        memcpy(cmd.mvpBits,_mvpBits,sizeof(cmd.mvpBits));
        _draws[_drawCount]=cmd;
    }

    // Populate Full-Metal draw record (supports custom VS/PS, 4-GRF VS uniforms, 2-GRF PS push constants, multi-tex!)
    struct IgGtFullDrawCmd fcmd={};
    fcmd.vertexStart=baseVertex;
    fcmd.vertexCount=(unsigned int)count;
    fcmd.topology=topo;
    fcmd.cullMode=_cullMode;
    fcmd.frontWinding=_frontCCW;
    fcmd.fillMode=_fillMode;
    fcmd.depthTestEnable=_depthTestEnable ? 1u : 0u;
    fcmd.depthWriteEnable=_depthWriteEnable ? 1u : 0u;
    fcmd.depthCompareOp=_depthCompareFunc;
    fcmd.depthClamp=_depthClipDisable ? 1u : 0u;
    fcmd.depthBiasBits=_depthBiasEnable ? _depthBiasConstantBits : 0u;
    fcmd.depthSlopeBiasBits=_depthBiasEnable ? _depthBiasSlopeBits : 0u;
    fcmd.blendEnable=cfg.blendEnable ? 1u : 0u;
    fcmd.srcColorFactor=cfg.srcColorFactor;
    fcmd.dstColorFactor=cfg.dstColorFactor;
    fcmd.colorBlendOp=cfg.colorBlendOp;
    fcmd.srcAlphaFactor=cfg.srcAlphaFactor;
    fcmd.dstAlphaFactor=cfg.dstAlphaFactor;
    fcmd.alphaBlendOp=cfg.alphaBlendOp;
    fcmd.colorWriteDisableMask=cfg.colorWriteDisableMask;
    if (isQcDummyTex) {
        fcmd.psMode=IGGT_PS_MODE_VERTEX_COLOR;
        if (!fcmd.blendEnable) {
            fcmd.blendEnable=1u;
            fcmd.srcColorFactor=IGGT_BLEND_ONE;
            fcmd.dstColorFactor=IGGT_BLEND_INV_SRC_ALPHA;
            fcmd.colorBlendOp=IGGT_BLEND_OP_ADD;
            fcmd.srcAlphaFactor=IGGT_BLEND_ONE;
            fcmd.dstAlphaFactor=IGGT_BLEND_INV_SRC_ALPHA;
            fcmd.alphaBlendOp=IGGT_BLEND_OP_ADD;
        }
    } else {
        fcmd.psMode=cfg.psMode;
    }
    fcmd.customViewport=_customViewport ? 1u : 0u;
    fcmd.vpOriginX=_vpOriginX;
    fcmd.vpOriginY=_vpOriginY;
    fcmd.vpWidth=_vpWidth;
    fcmd.vpHeight=_vpHeight;
    fcmd.vpMinDepthBits=_vpMinDepthBits;
    fcmd.vpMaxDepthBits=_vpMaxDepthBits;
    fcmd.scissorEnable=_scissorEnable ? 1u : 0u;
    fcmd.scissorMinX=_scissorMinX;
    fcmd.scissorMinY=_scissorMinY;
    fcmd.scissorMaxX=_scissorMaxX;
    fcmd.scissorMaxY=_scissorMaxY;
    fcmd.samplerFilter=_samplerFilter;
    fcmd.samplerAddrMode=_samplerAddrMode;
    if (cfg.hasCustomVs) fcmd.drawFlags|=IGGT_FULL_DRAW_CUSTOM_VS;
    if (cfg.hasCustomPs) fcmd.drawFlags|=IGGT_FULL_DRAW_CUSTOM_PS;
    if (cfg.hasCustomVs && cfg.vsUsesPushConstants) fcmd.drawFlags|=IGGT_FULL_DRAW_VS_EXTRA_UNIFORMS;
    if (cfg.hasCustomPs && cfg.psUsesPushConstants) fcmd.drawFlags|=IGGT_FULL_DRAW_PS_PUSH_CONSTANTS;
    if (drawNeedsTex) fcmd.drawFlags|=IGGT_FULL_DRAW_USE_TEX;
    memcpy(fcmd.vsMvpBits,_mvpBits,sizeof(fcmd.vsMvpBits));
    if (_stencilEnabled) {
        fcmd.depthTestEnable=1u;
        fcmd.depthWriteEnable=_stencilReplace ? 1u : 0u;
        fcmd.depthCompareOp=_stencilCompareFunc;
        fcmd.vsMvpBits[2]=fcmd.vsMvpBits[6]=fcmd.vsMvpBits[10]=0u;
        fcmd.vsMvpBits[14]=stencilDepthBits(_frontReference);
    }
    memcpy(fcmd.vsParamsBits,_vsParamsBits,sizeof(fcmd.vsParamsBits));
    memcpy(fcmd.psParamsBits,_psParamsBits,sizeof(fcmd.psParamsBits));
    if (cfg.renderBox) {
        memcpy(fcmd.psParamsBits,rb.params,sizeof(rb.params));
        fcmd.samplerAddrMode=IGGT_ADDR_CLAMP;
        fcmd.samplerFilter=IGGT_FILTER_NEAREST;
    }
    _fullDraws[_drawCount]=fcmd;
    [self.drawTextures addObject:(drawNeedsTex && activeDrawTex) ? (id)activeDrawTex : [NSNull null]];
    [self.drawPipelines addObject:self.pipeline];
    ++_drawCount;
    self.triangleDrawn=YES;
}
- (void)drawPrimitives:(MTLPrimitiveType)type vertexStart:(NSUInteger)start vertexCount:(NSUInteger)count {
    [self encodeDrawWithType:type count:count indexed:NO vertexStart:start
                 indexBuffer:nil indexBufferOffset:0 indexType:MTLIndexTypeUInt16 instances:1];
}
- (void)drawPrimitives:(MTLPrimitiveType)type vertexStart:(NSUInteger)start vertexCount:(NSUInteger)count
         instanceCount:(NSUInteger)instanceCount {
    if (instanceCount!=1) { self.reject(@"Only instanceCount == 1 is supported"); return; }
    [self drawPrimitives:type vertexStart:start vertexCount:count];
}
- (void)drawIndexedPrimitives:(MTLPrimitiveType)primitiveType
                   indexCount:(NSUInteger)indexCount
                    indexType:(MTLIndexType)indexType
                  indexBuffer:(id<MTLBuffer>)indexBuffer
            indexBufferOffset:(NSUInteger)indexBufferOffset {
    [self encodeDrawWithType:primitiveType count:indexCount indexed:YES vertexStart:0
                 indexBuffer:indexBuffer indexBufferOffset:indexBufferOffset indexType:indexType instances:1];
}
- (void)drawIndexedPrimitives:(MTLPrimitiveType)primitiveType
                   indexCount:(NSUInteger)indexCount
                    indexType:(MTLIndexType)indexType
                  indexBuffer:(id<MTLBuffer>)indexBuffer
            indexBufferOffset:(NSUInteger)indexBufferOffset
                instanceCount:(NSUInteger)instanceCount {
    [self encodeDrawWithType:primitiveType count:indexCount indexed:YES vertexStart:0
                 indexBuffer:indexBuffer indexBufferOffset:indexBufferOffset indexType:indexType instances:instanceCount];
}
- (void)drawPrimitives:(MTLPrimitiveType)type vertexStart:(NSUInteger)start vertexCount:(NSUInteger)count
         instanceCount:(NSUInteger)instanceCount baseInstance:(NSUInteger)baseInstance {
    (void)baseInstance;
    [self drawPrimitives:type vertexStart:start vertexCount:count instanceCount:instanceCount];
}
- (void)drawIndexedPrimitives:(MTLPrimitiveType)primitiveType indexCount:(NSUInteger)indexCount
                    indexType:(MTLIndexType)indexType indexBuffer:(id<MTLBuffer>)indexBuffer
            indexBufferOffset:(NSUInteger)indexBufferOffset instanceCount:(NSUInteger)instanceCount
                   baseVertex:(NSInteger)baseVertex baseInstance:(NSUInteger)baseInstance {
    if (self.discardRG16 && (baseVertex || baseInstance)) { self.reject(@"Unsupported RenderBox base offsets"); return; }
    [self drawIndexedPrimitives:primitiveType indexCount:indexCount indexType:indexType
                    indexBuffer:indexBuffer indexBufferOffset:indexBufferOffset instanceCount:instanceCount];
}
- (void)setVertexBuffers:(const id<MTLBuffer> [])buffers offsets:(const NSUInteger [])offsets withRange:(NSRange)range {
    for (NSUInteger i=0; i<range.length; ++i)
        if (buffers && buffers[i]) [self setVertexBuffer:buffers[i] offset:offsets ? offsets[i] : 0 atIndex:range.location+i];
}
- (void)setFragmentBufferOffset:(NSUInteger)offset atIndex:(NSUInteger)index {
    if (self.discardRG16 && (index==0 || index==2))
        [self setFragmentBuffer:index==0 ? self.fragmentBuffer : self.maskBuffer offset:offset atIndex:index];
}
- (void)setFragmentBuffers:(const id<MTLBuffer> [])buffers offsets:(const NSUInteger [])offsets withRange:(NSRange)range {
    for (NSUInteger i=0; i<range.length; ++i)
        if (buffers && buffers[i]) [self setFragmentBuffer:buffers[i] offset:offsets ? offsets[i] : 0 atIndex:range.location+i];
}
- (void)setFragmentTextures:(const id<MTLTexture> [])textures withRange:(NSRange)range {
    for (NSUInteger i=0; i<range.length; ++i)
        if (textures) [self setFragmentTexture:textures[i] atIndex:range.location+i];
}
- (void)setFragmentSamplerStates:(const id<MTLSamplerState> [])samplers withRange:(NSRange)range {
    for (NSUInteger i=0; i<range.length; ++i)
        if (samplers) [self setFragmentSamplerState:samplers[i] atIndex:range.location+i];
}
- (void)setFragmentSamplerState:(id<MTLSamplerState>)sampler lodMinClamp:(float)lo lodMaxClamp:(float)hi atIndex:(NSUInteger)idx {
    (void)lo; (void)hi; [self setFragmentSamplerState:sampler atIndex:idx];
}
- (void)setScissorRects:(const MTLScissorRect *)rects count:(NSUInteger)count {
    if (rects && count) [self setScissorRect:rects[0]];
}
- (void)setViewports:(const MTLViewport *)viewports count:(NSUInteger)count {
    if (viewports && count) [self setViewport:viewports[0]];
}
- (void)setBlendColorRed:(float)r green:(float)g blue:(float)b alpha:(float)a { (void)r;(void)g;(void)b;(void)a; }
- (void)setStencilReferenceValue:(uint32_t)ref {
    [self setStencilFrontReferenceValue:ref backReferenceValue:ref];
}
- (void)setStencilFrontReferenceValue:(uint32_t)f backReferenceValue:(uint32_t)b {
    if (self.ended) { self.reject(@"Encoder already ended"); return; }
    _frontReference=(uint8_t)f;
    _backReference=(uint8_t)b;
}
- (void)setColorStoreAction:(MTLStoreAction)a atIndex:(NSUInteger)i {
    if (self.discardRG16 && i==1 && a!=MTLStoreActionDontCare) self.reject(@"RG16Float storage is unavailable");
}
- (void)setColorStoreActionOptions:(MTLStoreActionOptions)o atIndex:(NSUInteger)i {
    if (self.discardRG16 && i==1 && o) self.reject(@"RG16Float store options are unavailable");
}
- (void)setDepthStoreAction:(MTLStoreAction)a { (void)a; }
- (void)setDepthStoreActionOptions:(MTLStoreActionOptions)o { (void)o; }
- (void)setStencilStoreAction:(MTLStoreAction)a {
    if (self.stencilTarget && a!=MTLStoreActionDontCare) self.reject(@"Stencil storage is transient");
}
- (void)setStencilStoreActionOptions:(MTLStoreActionOptions)o {
    if (self.stencilTarget && o) self.reject(@"Unsupported stencil store options");
}
- (void)useResource:(id<MTLResource>)r usage:(MTLResourceUsage)u { (void)r;(void)u; }
- (void)useResource:(id<MTLResource>)r usage:(MTLResourceUsage)u stages:(MTLRenderStages)s { (void)r;(void)u;(void)s; }
- (void)useResources:(const id<MTLResource> [])r count:(NSUInteger)c usage:(MTLResourceUsage)u { (void)r;(void)c;(void)u; }
- (void)useResources:(const id<MTLResource> [])r count:(NSUInteger)c usage:(MTLResourceUsage)u stages:(MTLRenderStages)s { (void)r;(void)c;(void)u;(void)s; }
- (void)useHeap:(id<MTLHeap>)h { (void)h; }
- (void)useHeap:(id<MTLHeap>)h stages:(MTLRenderStages)s { (void)h;(void)s; }
- (void)useHeaps:(const id<MTLHeap> [])h count:(NSUInteger)c { (void)h;(void)c; }
- (void)useHeaps:(const id<MTLHeap> [])h count:(NSUInteger)c stages:(MTLRenderStages)s { (void)h;(void)c;(void)s; }
- (void)memoryBarrierWithScope:(MTLBarrierScope)s afterStages:(MTLRenderStages)a beforeStages:(MTLRenderStages)b { (void)s;(void)a;(void)b; }
- (void)memoryBarrierWithResources:(const id<MTLResource> [])r count:(NSUInteger)c afterStages:(MTLRenderStages)a beforeStages:(MTLRenderStages)b { (void)r;(void)c;(void)a;(void)b; }
- (void)pushDebugGroup:(NSString *)s { (void)s; }
- (void)popDebugGroup {}
- (void)insertDebugSignpost:(NSString *)s { (void)s; }
@end

static NSUInteger pixelFormatBytesPerPixel(MTLPixelFormat fmt) {
    switch (fmt) {
        case MTLPixelFormatA8Unorm:
        case MTLPixelFormatR8Unorm:
        case MTLPixelFormatR8Unorm_sRGB:
        case MTLPixelFormatR8Snorm:
        case MTLPixelFormatR8Uint:
        case MTLPixelFormatR8Sint:
        case MTLPixelFormatStencil8: return 1u;
        case MTLPixelFormatR16Unorm:
        case MTLPixelFormatR16Snorm:
        case MTLPixelFormatR16Uint:
        case MTLPixelFormatR16Sint:
        case MTLPixelFormatR16Float:
        case MTLPixelFormatRG8Unorm:
        case MTLPixelFormatRG8Unorm_sRGB:
        case MTLPixelFormatRG8Snorm:
        case MTLPixelFormatRG8Uint:
        case MTLPixelFormatRG8Sint:
        case MTLPixelFormatDepth16Unorm: return 2u;
        case MTLPixelFormatR32Uint:
        case MTLPixelFormatR32Sint:
        case MTLPixelFormatR32Float:
        case MTLPixelFormatRG16Unorm:
        case MTLPixelFormatRG16Float:
        case MTLPixelFormatBGRA8Unorm:
        case MTLPixelFormatBGRA8Unorm_sRGB:
        case MTLPixelFormatRGBA8Unorm:
        case MTLPixelFormatRGBA8Unorm_sRGB:
        case MTLPixelFormatRGBA8Snorm:
        case MTLPixelFormatRGBA8Uint:
        case MTLPixelFormatRGBA8Sint:
        case MTLPixelFormatRGB10A2Unorm:
        case MTLPixelFormatBGR10A2Unorm:
        case MTLPixelFormatBGR10_XR:
        case MTLPixelFormatBGR10_XR_sRGB:
        case MTLPixelFormatDepth32Float:
        case MTLPixelFormatDepth24Unorm_Stencil8:
        case MTLPixelFormatX24_Stencil8: return 4u;
        case MTLPixelFormatRG32Float:
        case MTLPixelFormatRGBA16Unorm:
        case MTLPixelFormatRGBA16Snorm:
        case MTLPixelFormatRGBA16Uint:
        case MTLPixelFormatRGBA16Sint:
        case MTLPixelFormatRGBA16Float:
        case MTLPixelFormatBGRA10_XR:
        case MTLPixelFormatBGRA10_XR_sRGB:
        case MTLPixelFormatDepth32Float_Stencil8:
        case MTLPixelFormatX32_Stencil8: return 8u;
        case MTLPixelFormatRGBA32Uint:
        case MTLPixelFormatRGBA32Sint:
        case MTLPixelFormatRGBA32Float: return 16u;
        default: return 0u;
    }
}

BOOL IGGTValidTextureTransfer(id<MTLTexture> texture, MTLOrigin origin, MTLSize size,
                              NSUInteger stride, NSUInteger offset, NSUInteger length) {
    if (![(id)texture isKindOfClass:IGGTClearTexture.class] || origin.z || size.depth!=1 ||
        !size.width || !size.height || origin.x>texture.width || size.width>texture.width-origin.x ||
        origin.y>texture.height || size.height>texture.height-origin.y || offset>length) return NO;
    const NSUInteger bpp=pixelFormatBytesPerPixel(texture.pixelFormat);
    if (!bpp || size.width>stride/bpp) return NO;
    // Only the last row's actual pixels have to fit, not its trailing padding.
    const NSUInteger bytes=size.width*bpp;
    return bytes<=length-offset && size.height-1<=(length-offset-bytes)/stride;
}

id<MTLTexture> IGGTNewClearTexture(id<MTLDevice> device, MTLTextureDescriptor *descriptor) {
    if (!descriptor) return nil;
    const NSUInteger width=descriptor.width, height=descriptor.height;
    const MTLPixelFormat fmt=descriptor.pixelFormat;
    const MTLTextureUsage usage=descriptor.usage;
    const NSUInteger bpp=pixelFormatBytesPerPixel(fmt);
    const BOOL isDepth=(fmt==MTLPixelFormatDepth32Float || fmt==MTLPixelFormatDepth16Unorm ||
                        fmt==MTLPixelFormatStencil8 || fmt==MTLPixelFormatDepth24Unorm_Stencil8 ||
                        fmt==MTLPixelFormatDepth32Float_Stencil8 || fmt==MTLPixelFormatX32_Stencil8 ||
                        fmt==MTLPixelFormatX24_Stencil8);
    const BOOL isColor=(bpp>0 && !isDepth);
    const BOOL fitsRender=(width<=IGGT_FULL_MAX_WIDTH && height<=IGGT_FULL_MAX_HEIGHT);
    const BOOL fitsTex=(width<=IGGT_FULL_MAX_TEX_DIM && height<=IGGT_FULL_MAX_TEX_DIM) ||
        (fitsRender && descriptor.textureType==MTLTextureType2D && descriptor.arrayLength==1 &&
         descriptor.sampleCount==1 && descriptor.mipmapLevelCount==1 && bpp==4);
    const BOOL dimOk=isDepth ? fitsRender :
        (isColor && (((usage==0) || (usage&MTLTextureUsageRenderTarget)) ? fitsRender : fitsTex));
    const BOOL validType=(descriptor.textureType==MTLTextureType2D ||
                          descriptor.textureType==MTLTextureType1D ||
                          descriptor.textureType==MTLTextureType3D ||
                          descriptor.textureType==MTLTextureTypeCube ||
                          descriptor.textureType==MTLTextureType2DArray ||
                          descriptor.textureType==MTLTextureType2DMultisample);
    const NSUInteger depth=descriptor.depth ?: 1u;
    const BOOL depthOk=(descriptor.textureType==MTLTextureType3D) ? (depth>=1u && depth<=256u) : (depth==1u);
    if (!width || !height || !dimOk || (!isColor && !isDepth) || !validType || !depthOk ||
        (descriptor.storageMode!=MTLStorageModeShared &&
         descriptor.storageMode!=MTLStorageModeManaged &&
         descriptor.storageMode!=MTLStorageModePrivate &&
         descriptor.storageMode!=MTLStorageModeMemoryless) ||
        descriptor.sampleCount<1 || descriptor.sampleCount>4 || descriptor.mipmapLevelCount<1 ||
        descriptor.arrayLength<1) return nil;
    IGGTClearTexture *texture=[IGGTClearTexture new];
    texture.device=device;
    texture.width=width;
    texture.height=height;
    texture.storedDepth=depth;
    texture.storedTextureType=descriptor.textureType;
    texture.storedPixelFormat=fmt;
    texture.storedUsage=usage ?: (MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead);
    texture.storedStorageMode=descriptor.storageMode;
    texture.storage=[IGGTTextureStorage new];
    texture.pixels=[NSMutableData dataWithLength:width*height*depth*bpp];
    return texture.pixels ? (id<MTLTexture>)texture : nil;
}

id<MTLTexture> IGGTNewLinearTexture(id<MTLBuffer> buffer, MTLTextureDescriptor *descriptor,
                                    NSUInteger offset, NSUInteger bytesPerRow) {
    if (!buffer.contents || !descriptor || descriptor.textureType!=MTLTextureType2D ||
        descriptor.storageMode!=buffer.storageMode || descriptor.depth!=1 || descriptor.arrayLength!=1 ||
        descriptor.mipmapLevelCount!=1 || descriptor.sampleCount!=1) return nil;
    const NSUInteger alignment=[buffer.device minimumLinearTextureAlignmentForPixelFormat:descriptor.pixelFormat];
    if (!alignment || offset%alignment || bytesPerRow%alignment) return nil;
    id<MTLTexture> texture=IGGTNewClearTexture(buffer.device,descriptor);
    if (!IGGTValidTextureTransfer(texture,MTLOriginMake(0,0,0),MTLSizeMake(descriptor.width,descriptor.height,1),
                                  bytesPerRow,offset,buffer.length)) return nil;
    IGGTTextureStorage *storage=((IGGTClearTexture *)texture).storage;
    storage.buffer=buffer;
    storage.offset=offset;
    storage.pitch=bytesPerRow;
    return texture;
}

BOOL IGGTSharedTextureLayout(MTLTextureDescriptor *d) {
    if (!d || d.textureType!=MTLTextureType2D ||
        (d.pixelFormat!=MTLPixelFormatBGRA8Unorm && d.pixelFormat!=MTLPixelFormatRGBA8Unorm) ||
        !d.width || !d.height || d.width>IGGT_FULL_MAX_WIDTH || d.height>IGGT_FULL_MAX_HEIGHT ||
        d.storageMode!=MTLStorageModePrivate || d.depth!=1 || d.arrayLength!=1 ||
        d.sampleCount!=1 || d.mipmapLevelCount!=1 || d.cpuCacheMode!=MTLCPUCacheModeDefaultCache ||
        d.compressionType!=MTLTextureCompressionTypeLossless || d.hazardTrackingMode==MTLHazardTrackingModeUntracked ||
        (d.usage&~(MTLTextureUsageShaderRead|MTLTextureUsageRenderTarget))) return NO;
    const MTLTextureSwizzleChannels s=d.swizzle;
    return s.red==MTLTextureSwizzleRed && s.green==MTLTextureSwizzleGreen &&
           s.blue==MTLTextureSwizzleBlue && s.alpha==MTLTextureSwizzleAlpha;
}

id<MTLTexture> IGGTNewClearTextureWithIOSurface(id<MTLDevice> device, MTLTextureDescriptor *descriptor,
    IOSurfaceRef iosurface, NSUInteger plane) {
    if (!iosurface || !descriptor || plane>=MAX((size_t)1,IOSurfaceGetPlaneCount(iosurface)) ||
        descriptor.textureType!=MTLTextureType2D || descriptor.depth!=1 || descriptor.arrayLength!=1 ||
        descriptor.mipmapLevelCount!=1 || descriptor.sampleCount!=1) return nil;
    const NSUInteger bpp=pixelFormatBytesPerPixel(descriptor.pixelFormat);
    if (!bpp || bpp!=IOSurfaceGetBytesPerElementOfPlane(iosurface,plane) ||
        IOSurfaceGetElementWidthOfPlane(iosurface,plane)!=1 || IOSurfaceGetElementHeightOfPlane(iosurface,plane)!=1 ||
        IOSurfaceGetWidthOfPlane(iosurface,plane)<descriptor.width ||
        IOSurfaceGetHeightOfPlane(iosurface,plane)<descriptor.height ||
        IOSurfaceGetBytesPerRowOfPlane(iosurface,plane)/bpp<descriptor.width) return nil;
    BOOL shareable=NO;
    if (descriptor.storageMode==MTLStorageModePrivate && plane==0) {
        id props=CFBridgingRelease(IOSurfaceCopyValue(iosurface,CFSTR("CreationProperties")));
        if ([props isKindOfClass:NSDictionary.class] && [props[@"IntelGtSharedTextureABI"] isEqual:@1]) {
            if (!IGGTSharedTextureLayout(descriptor) || ![props[@"kMetalRegistryID"] isEqual:@(device.registryID)] ||
                IOSurfaceGetPlaneCount(iosurface) || IOSurfaceGetWidth(iosurface)!=descriptor.width ||
                IOSurfaceGetHeight(iosurface)!=descriptor.height ||
                IOSurfaceGetPixelFormat(iosurface)!=(descriptor.pixelFormat==MTLPixelFormatBGRA8Unorm ? 'BGRA' : 'RGBA') ||
                IOSurfaceGetAllocSize(iosurface)/descriptor.height<IOSurfaceGetBytesPerRow(iosurface)) return nil;
            shareable=YES;
        }
    }
    IGGTClearTexture *tex=(IGGTClearTexture *)IGGTNewClearTexture(device,descriptor);
    if (!tex) return nil;
    CFRetain(iosurface);
    tex->_iosurface=iosurface;
    tex->_surfacePlane=plane;
    tex->_shareable=shareable;
    return (id<MTLTexture>)tex;
}

static uint32_t unorm8(double value) {
    if (value<=0.0) return 0;
    if (value>=1.0) return 255;
    return (uint32_t)(value*255.0+0.5);
}

// Selector 20's built-in depth clear also clears color. For Load, reserve
// the first draw and four vertices before checking the user's draw budgets.
static void prependStencilClear(IGGTClearEncoder *encoder) {
    const unsigned int one=floatBits(1.0f), minusOne=floatBits(-1.0f), z=encoder.clearDepthBits;
    const struct IgGtRenderVertex3DBits quad[4]={
        {minusOne,minusOne,z,one,0,0,0,0}, {one,minusOne,z,one,0,0,0,0},
        {minusOne,one,z,one,0,0,0,0}, {one,one,z,one,0,0,0,0}
    };
    struct IgGtFullDrawCmd clear={};
    clear.topology=IGGT_TOPO_TRISTRIP;
    clear.vertexCount=4u;
    clear.cullMode=IGGT_CULL_NONE;
    clear.psMode=IGGT_PS_MODE_VERTEX_COLOR;
    clear.colorWriteDisableMask=IGGT_WRITE_DISABLE_ALL;
    clear.depthTestEnable=clear.depthWriteEnable=1u;
    clear.depthCompareOp=IGGT_CMP_ALWAYS;
    clear.vsMvpBits[0]=clear.vsMvpBits[5]=clear.vsMvpBits[10]=clear.vsMvpBits[15]=one;
    [encoder.fullVerticesData appendBytes:quad length:sizeof(quad)];
    encoder->_vertexCount=4u;
    encoder->_fullDraws[encoder->_drawCount++]=clear;
    [encoder.drawTextures addObject:[NSNull null]];
    [encoder.drawPipelines addObject:[NSNull null]];
}

id<MTLRenderCommandEncoder> IGGTNewClearEncoder(id<MTLDevice> device, MTLRenderPassDescriptor *descriptor,
    void (^end)(void), void (^reject)(NSString *)) {
    if (!descriptor) return nil;
    MTLRenderPassColorAttachmentDescriptor *attachment=descriptor.colorAttachments[0];
    IGGTClearTexture *target=(IGGTClearTexture *)attachment.texture;
    const BOOL validLoad=attachment.loadAction==MTLLoadActionClear ||
        attachment.loadAction==MTLLoadActionLoad || attachment.loadAction==MTLLoadActionDontCare;
    const BOOL validColorFmt=(target.storedPixelFormat==MTLPixelFormatBGRA8Unorm ||
                              target.storedPixelFormat==MTLPixelFormatBGRA8Unorm_sRGB ||
                              target.storedPixelFormat==MTLPixelFormatRGBA8Unorm ||
                              target.storedPixelFormat==MTLPixelFormatRGBA8Unorm_sRGB);
    if (![target isKindOfClass:[IGGTClearTexture class]] || target.device!=device ||
        !validColorFmt ||
        !(target.storedUsage&MTLTextureUsageRenderTarget) ||
        !validLoad || attachment.storeAction!=MTLStoreActionStore ||
        attachment.level || attachment.slice || attachment.depthPlane || attachment.resolveTexture || attachment.storeActionOptions ||
        descriptor.visibilityResultBuffer || descriptor.renderTargetArrayLength>1 ||
        descriptor.threadgroupMemoryLength || descriptor.tileWidth || descriptor.tileHeight ||
        descriptor.imageblockSampleLength || descriptor.rasterizationRateMap ||
        (descriptor.renderTargetWidth && descriptor.renderTargetWidth>target.width) ||
        (descriptor.renderTargetHeight && descriptor.renderTargetHeight>target.height)) return nil;
    MTLRenderPassColorAttachmentDescriptor *aux=descriptor.colorAttachments[1];
    IGGTClearTexture *discard=(IGGTClearTexture *)aux.texture;
    if (discard && (![discard isKindOfClass:IGGTClearTexture.class] || discard.device!=device ||
        discard.pixelFormat!=MTLPixelFormatRG16Float || !(discard.usage&MTLTextureUsageRenderTarget) ||
        discard.textureType!=MTLTextureType2D || discard.width!=target.width || discard.height!=target.height ||
        !descriptor.stencilAttachment.texture || aux.loadAction!=MTLLoadActionDontCare ||
        aux.storeAction!=MTLStoreActionDontCare || aux.storeActionOptions || aux.resolveTexture ||
        aux.level || aux.slice || aux.depthPlane)) return nil;
    for (NSUInteger index=discard ? 2 : 1; index<8; ++index)
        if (descriptor.colorAttachments[index].texture || descriptor.colorAttachments[index].resolveTexture) return nil;
    for (NSUInteger index=0; index<4; ++index)
        if (descriptor.sampleBufferAttachments[index].sampleBuffer) return nil;

    IGGTClearTexture *depthTarget=nil;
    unsigned int clearDepthBits=floatBits(1.0f);
    MTLRenderPassStencilAttachmentDescriptor *stencil=descriptor.stencilAttachment;
    IGGTClearTexture *mask=(IGGTClearTexture *)stencil.texture;
    if (stencil.resolveTexture) return nil;
    if (mask) {
        if (![mask isKindOfClass:[IGGTClearTexture class]] || mask.device!=device ||
            mask.pixelFormat!=MTLPixelFormatStencil8 || !(mask.usage&MTLTextureUsageRenderTarget) ||
            mask.textureType!=MTLTextureType2D || target.textureType!=MTLTextureType2D ||
            mask.width!=target.width || mask.height!=target.height || descriptor.depthAttachment.texture ||
            stencil.level || stencil.slice || stencil.depthPlane || stencil.storeActionOptions ||
            stencil.storeAction!=MTLStoreActionDontCare ||
            (stencil.loadAction!=MTLLoadActionClear && stencil.loadAction!=MTLLoadActionDontCare)) return nil;
        clearDepthBits=stencilDepthBits(stencil.loadAction==MTLLoadActionClear ? stencil.clearStencil : 0u);
    }
    if (descriptor.depthAttachment.texture) {
        MTLRenderPassDepthAttachmentDescriptor *depthAtt=descriptor.depthAttachment;
        depthTarget=(IGGTClearTexture *)depthAtt.texture;
        if (![depthTarget isKindOfClass:[IGGTClearTexture class]] || depthTarget.device!=device ||
            depthTarget.storedPixelFormat!=MTLPixelFormatDepth32Float ||
            depthTarget.width!=target.width || depthTarget.height!=target.height ||
            depthAtt.loadAction!=MTLLoadActionClear ||
            (depthAtt.storeAction!=MTLStoreActionDontCare && depthAtt.storeAction!=MTLStoreActionStore) ||
            !isfinite(depthAtt.clearDepth) || depthAtt.clearDepth<0.0 || depthAtt.clearDepth>1.0)
            return nil;
        clearDepthBits=floatBits((float)depthAtt.clearDepth);
    }

    const MTLClearColor color=attachment.clearColor;
    if (attachment.loadAction==MTLLoadActionClear &&
        (!isfinite(color.red) || !isfinite(color.green) || !isfinite(color.blue) || !isfinite(color.alpha)))
        return nil;
    if (target.width>IGGT_FULL_MAX_WIDTH || target.height>IGGT_FULL_MAX_HEIGHT) return nil;

    IGGTClearEncoder *encoder=[IGGTClearEncoder new];
    encoder.target=target;
    encoder.depthTarget=depthTarget;
    encoder.stencilTarget=mask;
    encoder.discardRG16=discard;
    encoder.loadAction=(attachment.loadAction==MTLLoadActionLoad) ? IGGT_LOAD_ACTION_LOAD : IGGT_LOAD_ACTION_CLEAR;
    encoder.color=(attachment.loadAction==MTLLoadActionDontCare) ? 0xFF000000u :
        (unorm8(color.blue) | unorm8(color.green)<<8 | unorm8(color.red)<<16 | unorm8(color.alpha)<<24);
    encoder.clearDepthBits=clearDepthBits;
    if (mask && encoder.loadAction==IGGT_LOAD_ACTION_LOAD) prependStencilClear(encoder);
    if (depthTarget || mask || attachment.loadAction!=MTLLoadActionClear ||
        target.storedPixelFormat==MTLPixelFormatRGBA8Unorm) encoder->_uses3DFeatures=YES;
    encoder.end=end;
    encoder.reject=reject;
    return (id<MTLRenderCommandEncoder>)encoder;
}

// The full-frame clamp graph clamps coordinates to texel centers before
// sampling. Only in that case is hardware clamp-to-edge equivalent.
BOOL IGGTPlanAffine(IGGTImageKernel kernel, const void *bytes, NSUInteger length,
    id<MTLTexture> input, id<MTLTexture> output, IGGTImagePass *pass) {
    const BOOL rect=kernel==IGGTImageClampRect;
    const unsigned count=rect ? 36 : 32;
    float p[36];
    if (!bytes || !input || !output || length<count*sizeof(float) || !pass) return NO;
    memcpy(p,bytes,count*sizeof(float));
    for (unsigned i=0;i<count;++i) if (!isfinite(p[i])) return NO;
    if (p[0] || p[1] || p[2]!=output.width || fabsf(p[3])!=output.height ||
        fabsf(p[4])!=1 || p[5] || p[7] || p[8] || fabsf(p[9])!=1 || p[11] ||
        p[12] || p[13] || p[14]!=1 || p[15] || p[16]!=1 || p[17]!=1 ||
        p[18]!=p[2] || p[19]!=fabsf(p[3]) || truncf(p[6])!=p[6] || truncf(p[10])!=p[10]) return NO;
    if (rect && (p[20]!=0.5f || p[21]!=0.5f || p[22]!=input.width-0.5f || p[23]!=input.height-0.5f)) return NO;
    const float *src=p+count-12;
    if (src[0]!=1 || src[1] || src[2] || src[3] || src[4] || fabsf(src[5])!=1 ||
        src[6]!=(src[5]<0 ? (float)input.height : 0) || src[7] || src[8] || src[9] || src[10]!=1 || src[11]) return NO;
    *pass=(IGGTImagePass){.sx=p[4], .sy=p[9]*src[5], .tx=p[6], .ty=p[10]*src[5]+src[6]};
    // A negative destination extent requests inverted rows on the intermediate
    // IOSurface. Reflect about the height before applying the two transforms.
    if (p[3]<0) {
        pass->ty+=pass->sy*output.height;
        pass->sy=-pass->sy;
    }
    return fabsf(pass->tx)<=IGGT_FULL_MAX_WIDTH && fabsf(pass->ty)<=IGGT_FULL_MAX_HEIGHT;
}

id<MTLRenderCommandEncoder> IGGTEncodeImagePass(id<MTLDevice> device, id<MTLTexture> input,
    id<MTLTexture> output, id<MTLSamplerState> sampler, id<MTLRenderPipelineState> pipeline,
    IGGTImageKernel kernel, IGGTImagePass pass) {
    IGGTSamplerState *s=(IGGTSamplerState *)sampler;
    if (![(id)input isKindOfClass:IGGTClearTexture.class] || ![(id)output isKindOfClass:IGGTClearTexture.class] ||
        ![s isKindOfClass:IGGTSamplerState.class] || input==output || input.device!=device ||
        output.device!=device || s.device!=device || !s.pixelCoordinates || s.addrMode!=IGGT_ADDR_CLAMP ||
        (s.clampToZero && kernel!=IGGTImageClampRect) ||
        (input.iosurface && input.iosurface==output.iosurface) ||
        input.textureType!=MTLTextureType2D || output.textureType!=MTLTextureType2D ||
        !(input.usage&MTLTextureUsageShaderRead) || !(output.usage&MTLTextureUsageShaderWrite) ||
        input.pixelFormat!=MTLPixelFormatRGBA8Unorm || output.pixelFormat!=input.pixelFormat ||
        output.width>IGGT_FULL_MAX_WIDTH || output.height>IGGT_FULL_MAX_HEIGHT) return nil;
    IGGTRenderVertex3D vertices[4]={};
    for (unsigned i=0;i<4;++i) {
        const float x=(i&1) ? output.width : 0, y=(i&2) ? 0 : output.height;
        const float u=(x*pass.sx+pass.tx)/input.width, v=(y*pass.sy+pass.ty)/input.height;
        if ((kernel==IGGTImageCopy || kernel==IGGTImageClampAlpha) && (u<0 || u>1 || v<0 || v>1)) return nil;
        vertices[i]=(IGGTRenderVertex3D){{(i&1)?1:-1,(i&2)?1:-1,0,1},{u,v,0,1}};
    }
    IGGTClearEncoder *encoder=[IGGTClearEncoder new];
    encoder.target=(IGGTClearTexture *)output;
    encoder.loadAction=IGGT_LOAD_ACTION_CLEAR;
    encoder.clearDepthBits=floatBits(1.0f);
    // Convolution explicitly samples every contributing texel.
    encoder->_samplerFilter=IGGT_FILTER_NEAREST;
    encoder->_samplerAddrMode=IGGT_ADDR_CLAMP;
    __block BOOL failed=NO;
    encoder.reject=^(NSString *reason){ (void)reason; failed=YES; };
    encoder.end=^{};
    [encoder setRenderPipelineState:pipeline];
    [encoder setVertexBytes:vertices length:sizeof(vertices) atIndex:0];
    if (kernel>=IGGTImageDownY) {
        pass.uniforms[0]/=input.width;
        pass.uniforms[1]/=input.height;
        [encoder setFragmentBytes:pass.uniforms length:sizeof(pass.uniforms) atIndex:0];
    }
    [encoder setFragmentTexture:input atIndex:0];
    [encoder drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4];
    [encoder endEncoding];
    return failed || encoder->_drawCount!=1 ? nil : (id<MTLRenderCommandEncoder>)encoder;
}

kern_return_t IGGTSubmitClear(id<MTLRenderCommandEncoder> encoder, io_connect_t connection) {
    IGGTClearEncoder *clear=(IGGTClearEncoder *)encoder;
    IGGTClearTexture *target=clear.target;
    const unsigned int width=(unsigned int)target.width, height=(unsigned int)target.height;
    const struct IgGtFill32Request request={width,height,width*4,width*height*4,clear.color};
    NSMutableData *output=[NSMutableData dataWithLength:sizeof(struct IgGtFill32Response)];
    if (!output) return kIOReturnNoMemory;
    size_t size=output.length;
    const kern_return_t status=IOConnectCallStructMethod(connection,IGGT_FILL32_SELECTOR,&request,sizeof(request),
                                                        output.mutableBytes,&size);
    if (status!=KERN_SUCCESS) return status;
    if (size!=sizeof(struct IgGtFill32Response)) return kIOReturnUnderrun;
    output.length=request.bytes;
    target.pixels=output;
    return KERN_SUCCESS;
}

static uint32_t triangleUnorm8(float value) {
    if (value<=0.0f) return 0u;
    if (value>=1.0f) return 255u;
    return (uint32_t)(value*255.0f+0.5f);
}

static float triangleEdge(float ax, float ay, float bx, float by, float px, float py) {
    return (px-ax)*(by-ay)-(py-ay)*(bx-ax);
}

kern_return_t IGGTSubmitTriangle(id<MTLRenderCommandEncoder> encoder, io_connect_t connection) {
    IGGTClearEncoder *triangle=(IGGTClearEncoder *)encoder;
    IGGTTriangleVertex vertices[3]={};
    if (!triangle.triangleDrawn || !triangle.pipeline || !triangle.vertexBuffer ||
        !triangle.vertexBuffer.contents) return kIOReturnBadArgument;
    memcpy(vertices,(const uint8_t *)triangle.vertexBuffer.contents+triangle.vertexOffset,sizeof(vertices));
    for (NSUInteger index=0; index<3; ++index) {
        const IGGTTriangleVertex vertex=vertices[index];
        if (!isfinite(vertex.position[0]) || !isfinite(vertex.position[1]) ||
            vertex.position[0]<-1.0f || vertex.position[0]>1.0f ||
            vertex.position[1]<-1.0f || vertex.position[1]>1.0f) return kIOReturnBadArgument;
        for (NSUInteger channel=0; channel<4; ++channel)
            if (!isfinite(vertex.color[channel]) || vertex.color[channel]<0.0f || vertex.color[channel]>1.0f)
                return kIOReturnBadArgument;
    }
    const float width=(float)triangle.target.width, height=(float)triangle.target.height;
    const float x[3]={
        (vertices[0].position[0]*0.5f+0.5f)*width,
        (vertices[1].position[0]*0.5f+0.5f)*width,
        (vertices[2].position[0]*0.5f+0.5f)*width};
    const float y[3]={
        (1.0f-(vertices[0].position[1]*0.5f+0.5f))*height,
        (1.0f-(vertices[1].position[1]*0.5f+0.5f))*height,
        (1.0f-(vertices[2].position[1]*0.5f+0.5f))*height};
    const float area=triangleEdge(x[0],y[0],x[1],y[1],x[2],y[2]);
    if (fabsf(area)<0.000001f) return kIOReturnBadArgument;
    NSMutableData *pixels=[NSMutableData dataWithLength:triangle.target.width*triangle.target.height*4];
    if (!pixels) return kIOReturnNoMemory;
    const uint32_t clearPixel=triangle.color;
    uint32_t *destination=pixels.mutableBytes;
    for (NSUInteger index=0; index<triangle.target.width*triangle.target.height; ++index) destination[index]=clearPixel;
    for (NSUInteger row=0; row<triangle.target.height; ++row) {
        for (NSUInteger column=0; column<triangle.target.width; ++column) {
            const float px=(float)column+0.5f, py=(float)row+0.5f;
            const float w0=triangleEdge(x[1],y[1],x[2],y[2],px,py)/area;
            const float w1=triangleEdge(x[2],y[2],x[0],y[0],px,py)/area;
            const float w2=triangleEdge(x[0],y[0],x[1],y[1],px,py)/area;
            if (w0<0.0f || w1<0.0f || w2<0.0f) continue;
            const float red=w0*vertices[0].color[0]+w1*vertices[1].color[0]+w2*vertices[2].color[0];
            const float green=w0*vertices[0].color[1]+w1*vertices[1].color[1]+w2*vertices[2].color[1];
            const float blue=w0*vertices[0].color[2]+w1*vertices[1].color[2]+w2*vertices[2].color[2];
            const float alpha=w0*vertices[0].color[3]+w1*vertices[1].color[3]+w2*vertices[2].color[3];
            destination[row*triangle.target.width+column]=triangleUnorm8(blue) |
                triangleUnorm8(green)<<8 | triangleUnorm8(red)<<16 | triangleUnorm8(alpha)<<24;
        }
    }
    NSMutableData *input=[NSMutableData dataWithLength:sizeof(struct IgGtCopy32Request)];
    NSMutableData *output=[NSMutableData dataWithLength:sizeof(struct IgGtCopy32Response)];
    if (!input || !output) return kIOReturnNoMemory;
    struct IgGtCopy32Request *request=input.mutableBytes;
    struct IgGtCopy32Response *response=output.mutableBytes;
    request->width=(unsigned int)triangle.target.width;
    request->height=(unsigned int)triangle.target.height;
    request->pitch=(unsigned int)triangle.target.width*4u;
    request->bytes=request->pitch*request->height;
    memcpy(request->pixels,pixels.bytes,request->bytes);
    size_t outputBytes=sizeof(*response);
    const kern_return_t status=IOConnectCallStructMethod(connection,IGGT_COPY32_SELECTOR,request,
        sizeof(*request),response,&outputBytes);
    if (status!=KERN_SUCCESS) return status;
    if (outputBytes!=sizeof(*response)) return kIOReturnUnderrun;
    triangle.target.pixels=[NSData dataWithBytes:response->pixels length:request->bytes];
    return KERN_SUCCESS;
}

// Hardware-rasterized Tiger Lake RCS 3D triangle path (selector 16).
kern_return_t IGGTSubmitTriangleRcs(id<MTLRenderCommandEncoder> encoder, io_connect_t connection) {
    IGGTClearEncoder *triangle=(IGGTClearEncoder *)encoder;
    IGGTTriangleVertex vertices[3]={};
    if (!triangle.triangleDrawn || !triangle.pipeline || !triangle.vertexBuffer ||
        !triangle.vertexBuffer.contents) return kIOReturnBadArgument;
    const NSUInteger width=triangle.target.width, height=triangle.target.height;
    if (!width || !height || width>IGGT_TRIANGLE_MAX_WIDTH || height>IGGT_TRIANGLE_MAX_HEIGHT ||
        width*height>IGGT_TRIANGLE_MAX_PIXELS) return kIOReturnBadArgument;
    memcpy(vertices,(const uint8_t *)triangle.vertexBuffer.contents+triangle.vertexOffset,sizeof(vertices));
    struct IgGtTriangleDrawRequest request={};
    request.width=(unsigned int)width;
    request.height=(unsigned int)height;
    request.clearColor=triangle.color;
    request.reserved=0u;
    for (NSUInteger index=0; index<3; ++index) {
        const IGGTTriangleVertex vertex=vertices[index];
        if (!isfinite(vertex.position[0]) || !isfinite(vertex.position[1]) ||
            vertex.position[0]<-1.0f || vertex.position[0]>1.0f ||
            vertex.position[1]<-1.0f || vertex.position[1]>1.0f) return kIOReturnBadArgument;
        for (NSUInteger channel=0; channel<4; ++channel)
            if (!isfinite(vertex.color[channel]) || vertex.color[channel]<0.0f || vertex.color[channel]>1.0f)
                return kIOReturnBadArgument;
        request.vertices[index].xBits=floatBits(vertex.position[0]);
        request.vertices[index].yBits=floatBits(vertex.position[1]);
        request.vertices[index].rBits=floatBits(vertex.color[0]);
        request.vertices[index].gBits=floatBits(vertex.color[1]);
        request.vertices[index].bBits=floatBits(vertex.color[2]);
        request.vertices[index].aBits=floatBits(vertex.color[3]);
    }
    struct IgGtTriangleDrawResponse response={};
    size_t outputBytes=sizeof(response);
    const kern_return_t status=IOConnectCallStructMethod(connection,IGGT_TRIANGLE_DRAW_SELECTOR,
        &request,sizeof(request),&response,&outputBytes);
    if (status!=KERN_SUCCESS) return status;
    const unsigned int expectedBytes=(unsigned int)(width*height*4u);
    if (outputBytes!=sizeof(response) || response.width!=request.width || response.height!=request.height ||
        response.pitchBytes!=request.width*4u || response.bytes!=expectedBytes)
        return kIOReturnUnderrun;
    triangle.target.pixels=[NSData dataWithBytes:response.pixels length:response.bytes];
    return KERN_SUCCESS;
}

// Unified Tiger Lake RCS 3D render-pass path (selector 17): multi-draw 3D meshes,
// 4x4 MVP vertex transform, TileY D32_FLOAT depth, alpha blending, custom
// viewport/scissor, LoadActionLoad, and 2D hardware-sampled textures.
kern_return_t IGGTSubmitRenderPassRcs(id<MTLRenderCommandEncoder> encoder, io_connect_t connection,
    BOOL releaseAfter) {
    IGGTClearEncoder *render=(IGGTClearEncoder *)encoder;
    if (!render || !render->_drawCount || render->_drawCount>IGGT_RENDER_MAX_DRAWS ||
        render->_vertexCount<3u || render->_vertexCount>IGGT_RENDER_MAX_VERTICES)
        return kIOReturnBadArgument;
    const NSUInteger width=render.target.width, height=render.target.height;
    if (!width || !height || width>IGGT_RENDER_MAX_WIDTH || height>IGGT_RENDER_MAX_HEIGHT ||
        width*height>IGGT_RENDER_MAX_PIXELS)
        return kIOReturnBadArgument;

    NSMutableData *reqData=[NSMutableData dataWithLength:sizeof(struct IgGtRenderPassRequest)];
    NSMutableData *respData=[NSMutableData dataWithLength:sizeof(struct IgGtRenderPassResponse)];
    if (!reqData || !respData) return kIOReturnNoMemory;

    struct IgGtRenderPassRequest *req=reqData.mutableBytes;
    struct IgGtRenderPassResponse *resp=respData.mutableBytes;
    req->width=(unsigned int)width;
    req->height=(unsigned int)height;
    req->loadAction=render.loadAction;
    req->clearColor=render.color;
    req->clearDepthBits=render.clearDepthBits;
    req->flags=releaseAfter ? IGGT_RENDER_FLAG_RELEASE_AFTER : 0u;
    if (render.depthTarget) req->flags|=IGGT_RENDER_FLAG_DEPTH_ENABLE;
    if (render.sampledTexture) {
        req->flags|=IGGT_RENDER_FLAG_TEX_ENABLE;
        req->texWidth=(unsigned int)render.sampledTexture.width;
        req->texHeight=(unsigned int)render.sampledTexture.height;
        const NSUInteger texBytes=render.sampledTexture.width*render.sampledTexture.height*4u;
        if (render.sampledTexture.pixels.length<texBytes) return kIOReturnBadArgument;
        memcpy(req->texturePixels,render.sampledTexture.pixels.bytes,texBytes);
    }
    if (req->loadAction==IGGT_LOAD_ACTION_LOAD) {
        const NSUInteger pxBytes=width*height*4u;
        if (render.target.pixels.length<pxBytes) return kIOReturnBadArgument;
        memcpy(req->initialPixels,render.target.pixels.bytes,pxBytes);
    }
    req->vertexCount=render->_vertexCount;
    req->drawCount=render->_drawCount;
    memcpy(req->draws,render->_draws,render->_drawCount*sizeof(struct IgGtRenderDrawCmd));
    memcpy(req->vertices,render->_vertices,render->_vertexCount*sizeof(struct IgGtRenderVertex3DBits));

    size_t outputBytes=sizeof(*resp);
    const kern_return_t status=IOConnectCallStructMethod(connection,IGGT_RENDER_PASS_SELECTOR,
        req,sizeof(*req),resp,&outputBytes);
    if (status!=KERN_SUCCESS) return status;
    const unsigned int expectedBytes=(unsigned int)(width*height*4u);
    if (outputBytes!=sizeof(*resp) || resp->width!=req->width || resp->height!=req->height ||
        resp->pitchBytes!=req->width*4u || resp->bytes!=expectedBytes)
        return kIOReturnUnderrun;
    render.target.pixels=[NSData dataWithBytes:resp->pixels length:resp->bytes];
    return KERN_SUCCESS;
}

// High-resolution (up to 256x256) RCS 3D render pass (Selector 18 offscreen
// readback, or Selector 19 high-FPS direct-to-scanout live present).
kern_return_t IGGTSubmitHighResRenderRcs(id<MTLRenderCommandEncoder> encoder, io_connect_t connection,
    id<MTLDrawable> drawable, BOOL releaseAfter) {
    IGGTClearEncoder *render=(IGGTClearEncoder *)encoder;
    if (!render || !render->_drawCount || render->_drawCount>IGGT_HIGHRES_MAX_DRAWS ||
        render->_vertexCount<3u || render->_vertexCount>IGGT_HIGHRES_MAX_VERTICES)
        return kIOReturnBadArgument;
    const NSUInteger width=render.target.width, height=render.target.height;
    if (!width || !height || width>IGGT_HIGHRES_MAX_DIM || height>IGGT_HIGHRES_MAX_DIM)
        return kIOReturnBadArgument;

    IGGTLiveDrawable *live=nil;
    if (drawable) {
        live=(IGGTLiveDrawable *)drawable;
        if (![live isKindOfClass:[IGGTLiveDrawable class]] || live.texture!=render.target)
            return kIOReturnBadArgument;
    }

    NSMutableData *reqData=[NSMutableData dataWithLength:sizeof(struct IgGtHighResPassRequest)];
    if (!reqData) return kIOReturnNoMemory;
    struct IgGtHighResPassRequest *req=reqData.mutableBytes;
    req->width=(unsigned int)width;
    req->height=(unsigned int)height;
    req->loadAction=render.loadAction;
    req->clearColor=render.color;
    req->clearDepthBits=render.clearDepthBits;
    req->flags=releaseAfter ? IGGT_RENDER_FLAG_RELEASE_AFTER : 0u;
    if (render.depthTarget) req->flags|=IGGT_RENDER_FLAG_DEPTH_ENABLE;

    static __weak IGGTClearTexture *lastTex=nil;
    static uint64_t lastTexGen=0u;
    static io_connect_t lastTexConn=0;
    BOOL uploadedNewTex=NO;
    if (render.sampledTexture) {
        if (render.sampledTexture.width>IGGT_HIGHRES_MAX_TEX_DIM ||
            render.sampledTexture.height>IGGT_HIGHRES_MAX_TEX_DIM)
            return kIOReturnBadArgument;
        req->flags|=IGGT_RENDER_FLAG_TEX_ENABLE;
        req->texWidth=(unsigned int)render.sampledTexture.width;
        req->texHeight=(unsigned int)render.sampledTexture.height;
        const BOOL canReuse=(lastTex==render.sampledTexture &&
                             lastTexGen==render.sampledTexture.uploadGeneration &&
                             lastTexConn==connection);
        if (canReuse) {
            req->flags|=IGGT_HIGHRES_FLAG_KEEP_TEXTURE;
        } else {
            const NSUInteger texBytes=render.sampledTexture.width*render.sampledTexture.height*4u;
            if (render.sampledTexture.pixels.length<texBytes) return kIOReturnBadArgument;
            memcpy(req->texturePixels,render.sampledTexture.pixels.bytes,texBytes);
            uploadedNewTex=YES;
        }
    }
    if (live) {
        req->flags|=IGGT_HIGHRES_FLAG_PRESENT_SCANOUT;
        if (live.linearFilter) req->flags|=IGGT_HIGHRES_FLAG_PRESENT_LINEAR;
        req->presentX=(unsigned int)live.screenX;
        req->presentY=(unsigned int)live.screenY;
        req->presentWidth=(unsigned int)live.screenWidth;
        req->presentHeight=(unsigned int)live.screenHeight;
    }
    req->vertexCount=render->_vertexCount;
    req->drawCount=render->_drawCount;
    memcpy(req->draws,render->_draws,render->_drawCount*sizeof(struct IgGtRenderDrawCmd));
    memcpy(req->vertices,render->_vertices,render->_vertexCount*sizeof(struct IgGtRenderVertex3DBits));

    if (live) {
        struct IgGtHighResPresentResponse presResp={};
        size_t outBytes=sizeof(presResp);
        const kern_return_t status=IOConnectCallStructMethod(connection,IGGT_HIGHRES_PRESENT_SELECTOR,
            req,sizeof(*req),&presResp,&outBytes);
        if (status!=KERN_SUCCESS) { lastTex=nil; return status; }
        if (outBytes!=sizeof(presResp) || presResp.presented!=1u) { lastTex=nil; return kIOReturnUnderrun; }
        if (uploadedNewTex) {
            lastTex=render.sampledTexture;
            lastTexGen=render.sampledTexture.uploadGeneration;
            lastTexConn=connection;
        }
        if (releaseAfter) lastTex=nil;
        return KERN_SUCCESS;
    }

    NSMutableData *respData=[NSMutableData dataWithLength:sizeof(struct IgGtHighResPassResponse)];
    if (!respData) return kIOReturnNoMemory;
    struct IgGtHighResPassResponse *resp=respData.mutableBytes;
    size_t outBytes=sizeof(*resp);
    const kern_return_t status=IOConnectCallStructMethod(connection,IGGT_HIGHRES_RENDER_SELECTOR,
        req,sizeof(*req),resp,&outBytes);
    if (status!=KERN_SUCCESS) { lastTex=nil; return status; }
    const unsigned int expectedBytes=(unsigned int)(width*height*4u);
    if (outBytes!=sizeof(*resp) || resp->width!=req->width || resp->height!=req->height ||
        resp->pitchBytes!=req->width*4u || resp->bytes!=expectedBytes) {
        lastTex=nil;
        return kIOReturnUnderrun;
    }
    render.target.pixels=[NSData dataWithBytes:resp->pixels length:resp->bytes];
    if (uploadedNewTex) {
        lastTex=render.sampledTexture;
        lastTexGen=render.sampledTexture.uploadGeneration;
        lastTexConn=connection;
    }
    if (releaseAfter) lastTex=nil;
    return KERN_SUCCESS;
}

// Pack all distinct inputs before touching the mapped arena. Draws in the
// same request are consumed together, so no range may wrap back to zero.
typedef struct {
    IGGTClearTexture *texture;
    NSData *pixels;
    uint32_t offset, pitch;
} IGGTTextureUpload;

typedef struct {
    IGGTTileGrid grid;
    uint32_t slot;
} IGGTDrawTiles;

static kern_return_t planTextures(IGGTClearEncoder *render, IGGTTextureUpload *uploads,
                                  uint32_t *count, struct IgGtFullRenderRequest *req,
                                  IGGTDrawTiles *tiles, BOOL *stream) {
    uint32_t cursor=0;
    *count=0;
    *stream=NO;
    const struct IgGtRenderVertex3DBits *vertices=render.fullVerticesData.bytes;
    if (render.fullVerticesData.length/sizeof(*vertices)<render->_vertexCount) return kIOReturnBadArgument;
    for (uint32_t d=0; d<render->_drawCount; ++d) {
        struct IgGtFullDrawCmd *cmd=&req->draws[d];
        *cmd=render->_fullDraws[d];
        if (!(cmd->drawFlags&IGGT_FULL_DRAW_USE_TEX)) continue;
        IGGTClearTexture *tex=d<render.drawTextures.count ? render.drawTextures[d] : nil;
        if (![tex isKindOfClass:[IGGTClearTexture class]] || !tex.width || !tex.height ||
            tex.width>IGGT_FULL_MAX_WIDTH || tex.height>IGGT_FULL_MAX_HEIGHT) return kIOReturnBadArgument;
        if (!iggtFitsUpload((uint32_t)tex.width,(uint32_t)tex.height)) {
            if (tex.storedTextureType!=MTLTextureType2D || pixelFormatBytesPerPixel(tex.storedPixelFormat)!=4 ||
                cmd->vertexStart>render->_vertexCount || cmd->vertexCount>render->_vertexCount-cmd->vertexStart ||
                !iggtPlanTiles(cmd,vertices+cmd->vertexStart,req->width,req->height,
                               (uint32_t)tex.width,(uint32_t)tex.height,&tiles[d].grid)) return kIOReturnUnsupported;
            *stream=YES;
        }
        uint32_t slot=0;
        while (slot<*count && uploads[slot].texture!=tex) ++slot;
        if (slot==*count) {
            const uint32_t pitch=iggtTexturePitch((uint32_t)tex.width);
            const uint32_t size=pitch*(uint32_t)tex.height;
            if (![tex refreshSurface]) return kIOReturnIOError;
            NSData *pixels=tex.pixels;
            const NSUInteger bpp=tex.storedPixelFormat==MTLPixelFormatR8Unorm ? 1u : 4u;
            if (pixels.length<tex.width*tex.height*bpp) return kIOReturnBadArgument;
            uploads[slot]=(IGGTTextureUpload){tex,pixels,cursor,pitch};
            ++*count;
            cursor+=size;
        }
        tiles[d].slot=slot;
        cmd->texOffset=uploads[slot].offset;
        cmd->texPitchBytes=uploads[slot].pitch;
        cmd->texWidth=(uint32_t)tex.width;
        cmd->texHeight=(uint32_t)tex.height;
    }
    return *stream || cursor<=IGGT_FULL_TEX_BYTES ? KERN_SUCCESS : kIOReturnNoSpace;
}

static void uploadTextureRect(uint8_t *dst, const IGGTTextureUpload *item, uint32_t x, uint32_t y,
                              uint32_t width, uint32_t height, uint32_t pitch) {
    const uint8_t *src=item->pixels.bytes;
    const NSUInteger stride=item->texture.width;
    const BOOL mono=item->texture.storedPixelFormat==MTLPixelFormatR8Unorm;
    for (uint32_t row=0;row<height;++row) {
        uint8_t *out=dst+row*pitch;
        NSUInteger start=(row+y)*stride+x;
        if (mono) {
            for (uint32_t i=0;i<width;++i) memset(out+4*i,src[start+i],4);
        } else memcpy(out,src+4*start,width*4u);
    }
}

static uint32_t uploadTextures(IGGTFullArenaState *arena, const IGGTTextureUpload *uploads, uint32_t count) {
    uint32_t dirtyEnd=0;
    for (uint32_t i=0; i<count; ++i) {
        const IGGTTextureUpload *item=&uploads[i];
        IGGTClearTexture *tex=item->texture;
        // Pixel buffers are replaced on writes and IOSurface seed changes.
        // Match the actual snapshot held by this pass, even across queues.
        if (i<arena->textureCount && arena->textureOffsets[i]==item->offset &&
            arena->textures[i]==tex && arena->snapshots[i]==item->pixels) continue;
        uint8_t *dst=arena->arena+IGGT_FULL_TEX_OFFSET+item->offset;
        uploadTextureRect(dst,item,0,0,(uint32_t)tex.width,(uint32_t)tex.height,item->pitch);
        arena->textures[i]=tex;
        arena->snapshots[i]=item->pixels;
        arena->textureOffsets[i]=item->offset;
        dirtyEnd=item->offset+item->pitch*(uint32_t)tex.height;
    }
    arena->textureCount=count;
    return dirtyEnd;
}

static kern_return_t submitFullRequest(io_connect_t connection, const struct IgGtFullRenderRequest *req) {
    struct IgGtFullRenderResponse resp={};
    size_t outBytes=sizeof(resp);
    const kern_return_t status=IOConnectCallStructMethod(connection,IGGT_FULL_RENDER_SELECTOR,
        req,sizeof(*req),&resp,&outBytes);
    if (status!=KERN_SUCCESS) return status;
    if (outBytes!=sizeof(resp) || resp.width!=req->width || resp.height!=req->height ||
        ((req->flags&IGGT_HIGHRES_FLAG_PRESENT_SCANOUT) && resp.presented!=1u)) return kIOReturnUnderrun;
    return KERN_SUCCESS;
}

// Each synchronous request retires before the same upload region is reused.
// Keep color and depth resident. Only the first request may clear and only
// the last may expose the result or release the context.
static kern_return_t streamTiles(io_connect_t connection, IGGTFullArenaState *arena,
    const struct IgGtFullRenderRequest *pass, const IGGTDrawTiles *tiles,
    const IGGTTextureUpload *uploads, const struct IgGtRenderVertex3DBits *vertices) {
    NSMutableData *storage=[NSMutableData dataWithLength:sizeof(*pass)];
    if (!storage) return kIOReturnNoMemory;
    struct IgGtFullRenderRequest *req=storage.mutableBytes;
    memcpy(req,pass,offsetof(struct IgGtFullRenderRequest,draws));
    req->drawCount=1;
    arena->textureCount=0;
    const uint32_t finalFlags=IGGT_FULL_FLAG_READBACK_COLOR|IGGT_RENDER_FLAG_RELEASE_AFTER|
        IGGT_HIGHRES_FLAG_PRESENT_SCANOUT|IGGT_HIGHRES_FLAG_PRESENT_LINEAR;
    for (uint32_t d=0;d<pass->drawCount;++d) {
        const IGGTTileGrid *grid=&tiles[d].grid;
        const uint32_t count=grid->columns*grid->rows ?: 1;
        for (uint32_t i=0;i<count;++i) {
            const BOOL first=!d && !i, last=d+1==pass->drawCount && i+1==count;
            req->flags=pass->flags;
            if (!last) req->flags&=~finalFlags;
            if (!first) {
                req->loadAction=IGGT_LOAD_ACTION_LOAD;
                req->flags&=~(IGGT_FULL_FLAG_GPU_CLEAR|IGGT_FULL_FLAG_FLUSH_CODE);
                req->flushCodeOffset=req->flushCodeBytes=0;
            }
            struct IgGtFullDrawCmd *cmd=&req->draws[0];
            *cmd=pass->draws[d];
            req->flushTexBytes=0;
            if (cmd->drawFlags&IGGT_FULL_DRAW_USE_TEX) {
                const IGGTTextureUpload *item=&uploads[tiles[d].slot];
                uint32_t x=0,y=0;
                if (grid->columns) {
                    const IGGTTileSpan u=grid->x[i%grid->columns],v=grid->y[i/grid->columns];
                    x=u.origin; y=v.origin;
                    cmd->scissorEnable=1;
                    cmd->scissorMinX=u.first; cmd->scissorMaxX=u.last;
                    cmd->scissorMinY=v.first; cmd->scissorMaxY=v.last;
                    struct IgGtRenderVertex3DBits *dst=(void *)(arena->arena+IGGT_FULL_DATA_OFFSET);
                    for (uint32_t j=cmd->vertexStart;j<cmd->vertexStart+cmd->vertexCount;++j) {
                        float uv[2];
                        memcpy(uv,&vertices[j].a0Bits,sizeof(uv));
                        dst[j].a0Bits=floatBits((uv[0]*cmd->texWidth-x)/u.size);
                        dst[j].a1Bits=floatBits((uv[1]*cmd->texHeight-y)/v.size);
                    }
                    cmd->texWidth=u.size; cmd->texHeight=v.size;
                    cmd->texPitchBytes=iggtTexturePitch(u.size);
                }
                cmd->texOffset=0;
                uploadTextureRect(arena->arena+IGGT_FULL_TEX_OFFSET,item,x,y,cmd->texWidth,cmd->texHeight,cmd->texPitchBytes);
                req->flags|=IGGT_FULL_FLAG_FLUSH_TEX;
                req->flushTexBytes=cmd->texPitchBytes*cmd->texHeight;
            }
            const kern_return_t status=submitFullRequest(connection,req);
            if (status!=KERN_SUCCESS) return status;
        }
    }
    return KERN_SUCCESS;
}

// Full Metal, up to 1920x1080 via selector 20.
kern_return_t IGGTSubmitFullRenderRcs(id<MTLRenderCommandEncoder> encoder, io_connect_t connection,
    IGGTFullArenaState *arenaState, id<MTLDrawable> drawable, BOOL releaseAfter) {
    IGGTClearEncoder *render=(IGGTClearEncoder *)encoder;
    if (!render || !arenaState || !arenaState->arena || arenaState->arenaBytes<IGGT_FULL_ARENA_BYTES)
        return kIOReturnBadArgument;
    const NSUInteger width=render.target.width, height=render.target.height;
    if (!width || !height || width>IGGT_FULL_MAX_WIDTH || height>IGGT_FULL_MAX_HEIGHT)
        return kIOReturnBadArgument;
    if (!render->_drawCount) {
        if (render.loadAction==IGGT_LOAD_ACTION_CLEAR) {
            NSMutableData *cleared=[NSMutableData dataWithLength:width*height*4u];
            if (!cleared) return kIOReturnNoMemory;
            uint32_t *px=(uint32_t *)cleared.mutableBytes;
            const NSUInteger total=width*height;
            for (NSUInteger i=0; i<total; ++i) px[i]=render.color;
            render.target.pixels=cleared;
            render.target.uploadGeneration+=1u;
            if (![render.target publishPixels]) return kIOReturnIOError;
        }
        return KERN_SUCCESS;
    }
    if (render->_drawCount>IGGT_FULL_MAX_DRAWS ||
        render->_vertexCount<3u || render->_vertexCount>IGGT_FULL_MAX_VERTICES)
        return kIOReturnBadArgument;

    IGGTLiveDrawable *live=nil;
    if (drawable) {
        live=(IGGTLiveDrawable *)drawable;
        if (![live isKindOfClass:[IGGTLiveDrawable class]] || live.texture!=render.target)
            return kIOReturnBadArgument;
    }

    NSMutableData *reqData=[NSMutableData dataWithLength:sizeof(struct IgGtFullRenderRequest)];
    if (!reqData) return kIOReturnNoMemory;
    struct IgGtFullRenderRequest *req=(struct IgGtFullRenderRequest *)reqData.mutableBytes;
    req->width=(unsigned int)width;
    req->height=(unsigned int)height;
    req->loadAction=render.loadAction;
    req->clearColor=render.color;
    req->clearDepthBits=render.clearDepthBits;
    req->flags=(releaseAfter ? IGGT_RENDER_FLAG_RELEASE_AFTER : 0u) |
               ((render.depthTarget || render.stencilTarget) ? IGGT_RENDER_FLAG_DEPTH_ENABLE : 0u) |
               ((render.loadAction==IGGT_LOAD_ACTION_CLEAR) ? IGGT_FULL_FLAG_GPU_CLEAR : 0u) |
               (live ? 0u : IGGT_FULL_FLAG_READBACK_COLOR);
    if (live) {
        req->flags|=IGGT_HIGHRES_FLAG_PRESENT_SCANOUT;
        if (live.linearFilter) req->flags|=IGGT_HIGHRES_FLAG_PRESENT_LINEAR;
        req->presentX=(unsigned int)live.screenX;
        req->presentY=(unsigned int)live.screenY;
        req->presentWidth=(unsigned int)live.screenWidth;
        req->presentHeight=(unsigned int)live.screenHeight;
    }

    IGGTTextureUpload uploads[IGGT_FULL_MAX_DRAWS]={};
    IGGTDrawTiles tiles[IGGT_FULL_MAX_DRAWS]={};
    BOOL stream=NO;
    uint32_t uploadCount=0;
    const kern_return_t plan=planTextures(render,uploads,&uploadCount,req,tiles,&stream);
    if (plan!=KERN_SUCCESS) return plan;

    // When loadAction == LOAD, upload existing render target pixels into COLOR arena.
    if (render.loadAction==IGGT_LOAD_ACTION_LOAD) {
        if (![render.target refreshSurface]) return kIOReturnIOError;
        NSData *initialPixels=render.target.pixels;
        if (initialPixels.length<width*height*4u) return kIOReturnBadArgument;
        const NSUInteger rowBytes=width*4u;
        const uint8_t *src=initialPixels.bytes;
        uint8_t *dst=arenaState->arena+IGGT_FULL_COLOR_OFFSET;
        for (NSUInteger r=0; r<height; ++r)
            memcpy(dst+r*IGGT_FULL_PITCH_BYTES,src+r*rowBytes,rowBytes);
    }

    // Upload active vertices straight into shared 2 MiB DATA arena.
    const uint32_t vertBytes=render->_vertexCount*(uint32_t)sizeof(struct IgGtRenderVertex3DBits);
    if (vertBytes>IGGT_FULL_DATA_BYTES || render.fullVerticesData.length<vertBytes)
        return kIOReturnBadArgument;
    memcpy(arenaState->arena+IGGT_FULL_DATA_OFFSET,render.fullVerticesData.bytes,vertBytes);
    req->flushVertBytes=vertBytes;

    // Resolve shaders before changing the queue's resident texture slots.
    uint32_t dirtyCodeMin=IGGT_FULL_CODE_BYTES, dirtyCodeMax=0u;

    req->drawCount=render->_drawCount;
    for (unsigned int d=0u; d<render->_drawCount; ++d) {
        struct IgGtFullDrawCmd cmd=req->draws[d];
        IGGTRenderPipelineConfig cfg={};
        if (d<render.drawPipelines.count && render.drawPipelines[d]!=[NSNull null])
            IGGTGetRenderPipelineConfig(render.drawPipelines[d],render.target.device,&cfg);

        if ((cmd.drawFlags&IGGT_FULL_DRAW_CUSTOM_VS) && cfg.vsBinaryBytes && cfg.vsBinaryLength) {
            BOOL up=NO;
            const uint32_t off=IGGTFullArenaUploadShader(arenaState,cfg.vsBinaryBytes,cfg.vsBinaryLength,&up);
            if (!off) return kIOReturnNoSpace;
            cmd.vsCodeOffset=off;
            cmd.vsCodeBytes=cfg.vsBinaryLength;
            if (up) {
                if (off<dirtyCodeMin) dirtyCodeMin=off;
                if (off+cfg.vsBinaryLength>dirtyCodeMax) dirtyCodeMax=off+cfg.vsBinaryLength;
            }
        }
        if ((cmd.drawFlags&IGGT_FULL_DRAW_CUSTOM_PS) && cfg.psBinaryBytes && cfg.psBinaryLength) {
            BOOL up=NO;
            const uint32_t off=IGGTFullArenaUploadShader(arenaState,cfg.psBinaryBytes,cfg.psBinaryLength,&up);
            if (!off) return kIOReturnNoSpace;
            cmd.psCodeOffset=off;
            cmd.psCodeBytes=cfg.psBinaryLength;
            if (up) {
                if (off<dirtyCodeMin) dirtyCodeMin=off;
                if (off+cfg.psBinaryLength>dirtyCodeMax) dirtyCodeMax=off+cfg.psBinaryLength;
            }
        }
        req->draws[d]=cmd;
    }

    if (dirtyCodeMax>dirtyCodeMin) {
        req->flags|=IGGT_FULL_FLAG_FLUSH_CODE;
        req->flushCodeOffset=dirtyCodeMin;
        req->flushCodeBytes=dirtyCodeMax-dirtyCodeMin;
    }
    kern_return_t status;
    if (stream) {
        status=streamTiles(connection,arenaState,req,tiles,uploads,render.fullVerticesData.bytes);
    } else {
        const uint32_t dirtyTexMax=uploadTextures(arenaState,uploads,uploadCount);
        if (dirtyTexMax>0u) {
            req->flags|=IGGT_FULL_FLAG_FLUSH_TEX;
            req->flushTexBytes=dirtyTexMax;
        }
        status=submitFullRequest(connection,req);
    }
    if (releaseAfter || status!=KERN_SUCCESS) arenaState->textureCount=0;
    if (status!=KERN_SUCCESS) return status;
    if (!live) {
        const NSUInteger rowBytes=width*4u;
        NSMutableData *outPixels=[NSMutableData dataWithLength:rowBytes*height];
        if (!outPixels) return kIOReturnNoMemory;
        uint8_t *dst=outPixels.mutableBytes;
        const uint8_t *src=arenaState->arena+IGGT_FULL_COLOR_OFFSET;
        for (NSUInteger r=0; r<height; ++r)
            memcpy(dst+r*rowBytes,src+r*IGGT_FULL_PITCH_BYTES,rowBytes);
        render.target.pixels=outPixels;
        render.target.uploadGeneration+=1u;
        if (![render.target publishPixels]) return kIOReturnIOError;
    }
    return KERN_SUCCESS;
}

kern_return_t IGGTSubmitRender(id<MTLRenderCommandEncoder> encoder, io_connect_t connection) {
    IGGTClearEncoder *render=(IGGTClearEncoder *)encoder;
    if (render->_uses3DFeatures) return kIOReturnUnsupported;
    return render.triangleDrawn ? IGGTSubmitTriangle(encoder,connection) : IGGTSubmitClear(encoder,connection);
}

kern_return_t IGGTSubmitRenderWithArena(id<MTLRenderCommandEncoder> encoder,
    io_connect_t connection, unsigned capabilities, IGGTFullArenaState *arenaState,
    id<MTLDrawable> drawable, BOOL releaseAfter) {
    IGGTClearEncoder *render=(IGGTClearEncoder *)encoder;
    IGGTLiveDrawable *live=(IGGTLiveDrawable *)drawable;
    const BOOL needsFull=
        render.stencilTarget!=nil ||
        render.target.storage.buffer!=nil || render.sampledTexture.storage.buffer!=nil ||
        ((capabilities&IGGT_METAL_RCS_MULTI_CLIENT)!=0u) ||
        render->_hasCustomShader || render->_hasPsParams || render->_hasVsParams || render->_hasMultiTexture ||
        render.target.width>IGGT_HIGHRES_MAX_DIM || render.target.height>IGGT_HIGHRES_MAX_DIM ||
        render->_drawCount>IGGT_HIGHRES_MAX_DRAWS || render->_vertexCount>IGGT_HIGHRES_MAX_VERTICES ||
        (live && [live isKindOfClass:[IGGTLiveDrawable class]] &&
         (live.screenWidth>1024u || live.screenHeight>1024u)) ||
        (render.sampledTexture && (render.sampledTexture.width>IGGT_HIGHRES_MAX_TEX_DIM ||
                                   render.sampledTexture.height>IGGT_HIGHRES_MAX_TEX_DIM));
    if (needsFull) {
        if (!(capabilities&IGGT_METAL_RCS_FULL_METAL) || !arenaState || !arenaState->arena)
            return kIOReturnUnsupported;
        if (drawable && !(capabilities&IGGT_METAL_RCS_LIVE_PRESENT))
            return kIOReturnUnsupported;
        return IGGTSubmitFullRenderRcs(encoder,connection,arenaState,drawable,releaseAfter);
    }
    if (drawable) {
        if (!(capabilities&IGGT_METAL_RCS_LIVE_PRESENT)) return kIOReturnUnsupported;
        return IGGTSubmitHighResRenderRcs(encoder,connection,drawable,releaseAfter);
    }
    if (render->_uses3DFeatures) {
        const BOOL needsHighRes=
            render.target.width>IGGT_RENDER_MAX_WIDTH || render.target.height>IGGT_RENDER_MAX_HEIGHT ||
            render.target.width*render.target.height>IGGT_RENDER_MAX_PIXELS ||
            render->_drawCount>IGGT_RENDER_MAX_DRAWS || render->_vertexCount>IGGT_RENDER_MAX_VERTICES ||
            (render.sampledTexture && (render.sampledTexture.width>IGGT_RENDER_MAX_WIDTH ||
                                       render.sampledTexture.height>IGGT_RENDER_MAX_HEIGHT ||
                                       render.sampledTexture.width*render.sampledTexture.height>IGGT_RENDER_MAX_PIXELS));
        if (needsHighRes) {
            if (!(capabilities&IGGT_METAL_RCS_HIGHRES)) return kIOReturnUnsupported;
            return IGGTSubmitHighResRenderRcs(encoder,connection,nil,releaseAfter);
        }
        if (!(capabilities&IGGT_METAL_RCS_RENDER_PASS)) return kIOReturnUnsupported;
        return IGGTSubmitRenderPassRcs(encoder,connection,releaseAfter);
    }
    if (render.triangleDrawn && (capabilities&IGGT_METAL_RCS_TRIANGLE))
        return IGGTSubmitTriangleRcs(encoder,connection);
    return IGGTSubmitRender(encoder,connection);
}

kern_return_t IGGTSubmitRenderWithDrawable(id<MTLRenderCommandEncoder> encoder,
    io_connect_t connection, unsigned capabilities, id<MTLDrawable> drawable, BOOL releaseAfter) {
    return IGGTSubmitRenderWithArena(encoder,connection,capabilities,NULL,drawable,releaseAfter);
}

kern_return_t IGGTSubmitRenderWithOptions(id<MTLRenderCommandEncoder> encoder,
    io_connect_t connection, unsigned capabilities, BOOL releaseAfter) {
    return IGGTSubmitRenderWithDrawable(encoder,connection,capabilities,nil,releaseAfter);
}

kern_return_t IGGTSubmitRenderWithCapabilities(id<MTLRenderCommandEncoder> encoder,
    io_connect_t connection, unsigned capabilities) {
    return IGGTSubmitRenderWithDrawable(encoder,connection,capabilities,nil,NO);
}
