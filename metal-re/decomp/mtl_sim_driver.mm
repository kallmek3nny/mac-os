/* Instruction-matching pure-raw Objective-C++ decompilation of 26B131-arm64e
 * MTLSimDriver.bundle (Apple's Metal Simulator client driver: MTLSimDevice,
 * MTLSimFunction, MTLSimBuffer, MTLSimHeap, MTLSimCommandBuffer,
 * MTLSimCommandQueue, MTLSimSharedEvent, MTLSimResource, MTLSimTexture,
 * MTLSimOperation, reply-capture blocks, and BufferRegionIterator).
 */

#define nil ((id)0)
using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using int64_t = long long;
using size_t = unsigned long;
using BOOL = bool;

__attribute__((objc_root_class))
@interface NSObject {
    Class isa;
}
@end

struct MTLSize {
    size_t width;
    size_t height;
    size_t depth;
};

struct MTLSizeAndAlign {
    size_t size;
    size_t align;
};

struct MTLSimPair {
    uint64_t a;
    uint64_t b;
};

struct BufferRegion {
    uint8_t pad[0xd8];
    size_t size;
};

class BufferRegionIterator {
public:
    const BufferRegion *region;
    void *src;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    void *dst;
    uint64_t f30;
    uint64_t f38;
    uint64_t f40;
    int64_t remaining;

    BufferRegionIterator(const BufferRegion &r);
    bool valid() const;
    size_t getSize() const;
    void *getSrc() const;
    void *getDst() const;
};

BufferRegionIterator::BufferRegionIterator(const BufferRegion &r) {
    region = &r; f10 = 0; f30 = 0; remaining = 0;
}
bool BufferRegionIterator::valid() const { return remaining > 0; }
size_t BufferRegionIterator::getSize() const { return region->size; }
void *BufferRegionIterator::getSrc() const { return src; }
void *BufferRegionIterator::getDst() const { return dst; }

using u128_v __attribute__((vector_size(16))) = uint64_t;

extern "C" {
void simd_byref_copy_128(void *dst, const void *src) {
    *(u128_v *)((char *)dst + 0x30) = *(const u128_v *)((const char *)src + 0x30);
}

struct ByrefHdr {
    void *isa;
    struct ByrefHdr *forwarding;
};

struct Block1Byref {
    uint8_t pad[0x20];
    ByrefHdr *byref;
};

void simd_reply_store_u64_18(const Block1Byref *blk, const uint64_t *reply) {
    *(uint64_t *)((char *)blk->byref->forwarding + 0x18) = *reply;
}

void simd_reply_store_u64_30(const Block1Byref *blk, const uint64_t *reply) {
    *(uint64_t *)((char *)blk->byref->forwarding + 0x30) = *reply;
}

void simd_reply_store_bool64_18(const Block1Byref *blk, const uint64_t *reply) {
    *(uint8_t *)((char *)blk->byref->forwarding + 0x18) = (*reply != 0);
}

void simd_reply_store_bool32_18(const Block1Byref *blk, const uint32_t *reply) {
    *(uint8_t *)((char *)blk->byref->forwarding + 0x18) = (*reply != 0);
}

void simd_reply_store_pair_30(const Block1Byref *blk, const uint64_t *reply) {
    uint64_t a = reply[0], b = reply[1];
    *(uint64_t *)((char *)blk->byref->forwarding + 0x30) = a;
    *(uint64_t *)((char *)blk->byref->forwarding + 0x38) = b;
}

void simd_reply_store_sizeinfo(const Block1Byref *blk, const char *reply) {
    char *dst = (char *)blk->byref->forwarding;
    u128_v lo = *(const u128_v *)reply;
    uint64_t hi = *(const uint64_t *)(reply + 0x10);
    *(uint64_t *)(dst + 0x40) = hi;
    *(u128_v *)(dst + 0x30) = lo;
}
}

@interface MTLSimBuffer : NSObject
@end
@implementation MTLSimBuffer
- (uint64_t)newRemoteBufferViewForDevice:(uint64_t)a0 { return (uint64_t)0; }
- (uint64_t)_aneIOSurface { return (uint64_t)0; }
- (uint64_t)remoteStorageBuffer { return (uint64_t)0; }
- (uint64_t)sparseBufferTier { return (uint64_t)0; }
@end

@interface MTLSimCommandBuffer : NSObject
@end
@implementation MTLSimCommandBuffer
- (uint64_t)sampledRenderCommandEncoderWithDescriptor:(uint64_t)a0 programInfoBuffer:(uint64_t)a1 capacity:(uint64_t)a2 { return (uint64_t)0; }
- (uint64_t)sampledComputeCommandEncoderWithProgramInfoBuffer:(uint64_t)a0 capacity:(uint64_t)a1 { return (uint64_t)0; }
- (uint64_t)sampledComputeCommandEncoderWithDispatchType:(uint64_t)a0 programInfoBuffer:(uint64_t)a1 capacity:(uint64_t)a2 { return (uint64_t)0; }
- (uint64_t)sampledComputeCommandEncoderWithDescriptor:(uint64_t)a0 programInfoBuffer:(uint64_t)a1 capacity:(uint64_t)a2 { return (uint64_t)0; }
- (uint64_t)sampledBlitCommandEncoder:(uint64_t)a0 capacity:(uint64_t)a1 { return (uint64_t)0; }
- (uint64_t)sampledBlitCommandEncoderWithDescriptor:(uint64_t)a0 programInfoBuffer:(uint64_t)a1 capacity:(uint64_t)a2 { return (uint64_t)0; }
- (uint64_t)sampledAccelerationStructureCommandEncoder:(uint64_t)a0 capacity:(uint64_t)a1 { return (uint64_t)0; }
- (uint64_t)sampledAccelerationStructureCommandEncoderWithDescriptor:(uint64_t)a0 programInfoBuffer:(uint64_t)a1 capacity:(uint64_t)a2 { return (uint64_t)0; }
@end

@interface MTLSimCommandQueue : NSObject
@end
@implementation MTLSimCommandQueue
- (uint32_t)getBackgroundGPUPriority { return (uint32_t)1; }
- (uint32_t)getGPUPriority { return (uint32_t)1; }
- (uint32_t)setBackgroundGPUPriority:(uint64_t)a0 { return (uint32_t)0; }
- (uint32_t)setBackgroundGPUPriority:(uint64_t)a0 offset:(uint64_t)a1 { return (uint32_t)0; }
- (uint32_t)setGPUPriority:(uint64_t)a0 { return (uint32_t)0; }
- (uint32_t)setGPUPriority:(uint64_t)a0 offset:(uint64_t)a1 { return (uint32_t)0; }
- (uint64_t)availableCounters { return (uint64_t)0; }
- (uint32_t)requestCounters:(uint64_t)a0 { return (uint32_t)0; }
@end

@interface MTLSimDevice : NSObject
@end
@implementation MTLSimDevice
- (uint32_t)supportPriorityBand { return (uint32_t)0; }
- (uint64_t)halfFPConfig { return (uint64_t)0; }
- (uint64_t)singleFPConfig { return (uint64_t)0; }
- (uint64_t)doubleFPConfig { return (uint64_t)0; }
- (uint64_t)sharedMemorySize { return (uint64_t)0; }
- (uint64_t)dedicatedMemorySize { return (uint64_t)0; }
- (uint64_t)currentCommandQueueCount { return (uint64_t)0; }
- (uint64_t)commandQueueLimit { return (uint64_t)0; }
- (uint32_t)metalAssertionsEnabled { return (uint32_t)0; }
- (uint64_t)recommendedMaxWorkingSetSize { return (uint64_t)0; }
- (uint32_t)isMagicMipmapSupported { return (uint32_t)0; }
- (uint32_t)supportsPlacementSparse { return (uint32_t)0; }
- (uint64_t)pipelineFlagsWithVertexVariant:(uint64_t)a0 fragmentVariant:(uint64_t)a1 { return (uint64_t)0; }
- (uint32_t)llvmVersion { return (uint32_t)31001; }
- (uint32_t)setResourcesPurgeableState:(uint64_t)a0 newState:(uint64_t)a1 oldState:(uint64_t)a2 count:(uint64_t)a3 { return (uint32_t)0; }
- (uint32_t)supportsRasterizationRateMapWithLayerCount:(uint64_t)a0 { return (uint32_t)0; }
- (uint64_t)newRasterizationRateMapWithDescriptor:(uint64_t)a0 { return (uint64_t)0; }
- (uint64_t)maxRasterizationRateLayerCount { return (uint64_t)0; }
- (uint32_t)featureProfile { return (uint32_t)10000; }
- (uint32_t)maxBufferLength { return (uint32_t)268435456; }
- (uint64_t)newVisibleFunctionTableWithDescriptor:(uint64_t)a0 { return (uint64_t)0; }
- (uint64_t)newIntersectionFunctionTableWithDescriptor:(uint64_t)a0 { return (uint64_t)0; }
- (uint64_t)location { return (uint64_t)-1; }
- (uint64_t)locationNumber { return (uint64_t)-1; }
- (uint64_t)maxTransferRate { return (uint64_t)0; }
- (BOOL)supportsVertexAmplificationCount:(uint64_t)a0 { return a0 == 1; }
- (BOOL)supportsSampleCount:(uint64_t)a0 { return a0 == 1 || a0 == 4; }
- (void *)fragmentFunctionKeyWithRenderPipelineDescriptor:(uint64_t)a0 options:(uint64_t)a1 previousStateVariant:(uint64_t)a2 fragmentKeySize:(uint64_t)a3 { *(uint64_t *)a3 = 0; return nullptr; }
- (void *)vertexFunctionKeyWithRenderPipelineDescriptor:(uint64_t)a0 options:(uint64_t)a1 previousStateVariant:(uint64_t)a2 vertexKeySize:(uint64_t)a3 { *(uint64_t *)a3 = 0; return nullptr; }
- (MTLSize)sparseTileSizeWithTextureType:(uint64_t)a0 pixelFormat:(uint64_t)a1 sampleCount:(uint64_t)a2 { (void)a0; (void)a1; (void)a2; return {0, 0, 0}; }
@end

@interface MTLSimFunction : NSObject
@end
@implementation MTLSimFunction
- (uint32_t)functionRef { return *(const uint32_t *)((const char *)self + 0x10); }
- (uint64_t)newArgumentEncoderWithBufferIndex:(uint64_t)a0 { return (uint64_t)0; }
- (uint64_t)newArgumentEncoderWithBufferIndex:(uint64_t)a0 reflection:(uint64_t)a1 { return (uint64_t)0; }
- (uint64_t)options { return (uint64_t)0; }
- (uint64_t)device { return *(const uint64_t *)((const char *)self + 0x8); }
- (uint64_t)functionType { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint64_t)patchType { return *(const uint64_t *)((const char *)self + 0x28); }
- (uint64_t)patchControlPointCount { return *(const uint64_t *)((const char *)self + 0x30); }
- (uint64_t)vertexAttributes { return *(const uint64_t *)((const char *)self + 0x38); }
- (uint64_t)stageInputAttributes { return *(const uint64_t *)((const char *)self + 0x40); }
- (uint64_t)name { return *(const uint64_t *)((const char *)self + 0x48); }
- (uint64_t)functionConstantsDictionary { return *(const uint64_t *)((const char *)self + 0x50); }
@end

@interface MTLSimHeap : NSObject
@end
@implementation MTLSimHeap
- (uint32_t)serializerResourceRef { return (uint32_t)0; }
- (uint64_t)gpuAddress { return (uint64_t)0; }
- (uint64_t)protectionOptions { return (uint64_t)0; }
@end

@interface MTLSimOperation : NSObject
@end
@implementation MTLSimOperation
- (uint64_t)data { return *(const uint64_t *)((const char *)self + 0x8); }
@end

@interface MTLSimRenderPipelineState : NSObject
@end
@implementation MTLSimRenderPipelineState
- (uint64_t)newFragmentShaderDebugInfo { return (uint64_t)0; }
- (uint64_t)newVertexShaderDebugInfo { return (uint64_t)0; }
- (uint32_t)getFragmentShaderTelemetryID { return (uint32_t)0; }
- (uint32_t)getVertexShaderTelemetryID { return (uint32_t)0; }
- (uint64_t)imageblockSampleLength { return (uint64_t)0; }
- (uint64_t)imageblockMemoryLengthForDimensions:(uint64_t)a0 { return (uint64_t)0; }
@end

@interface MTLSimResource : NSObject
@end
@implementation MTLSimResource
- (uint64_t)device { return *(const uint64_t *)((const char *)self + 0x40); }
- (uint64_t)heap { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint8_t)isAliasable { return *(const uint8_t *)((const char *)self + 0x60); }
- (uint64_t)storageMode { return *(const uint64_t *)((const char *)self + 0x38); }
- (uint64_t)unfilteredResourceOptions { return *(const uint64_t *)((const char *)self + 0x28); }
- (uint32_t)isComplete { return (uint32_t)0; }
- (uint32_t)isWriteComplete { return (uint32_t)0; }
- (uint32_t)isPurgeable { return (uint32_t)0; }
- (void)setHeapOffset:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
- (uint64_t)cpuCacheMode { return *(const uint64_t *)((const char *)self + 0x30); }
- (uint64_t)allocatedSize { return *(const uint64_t *)((const char *)self + 0x68); }
- (uint64_t)allocationID { return *(const uint64_t *)((const char *)self + 0x70); }
- (uint32_t)serializerResourceRef { return *(const uint32_t *)((const char *)self + 0x20); }
- (uint64_t)protectionOptions { return *(const uint64_t *)((const char *)self + 0x78); }
- (uint32_t)responsibleProcess { return *(const uint32_t *)((const char *)self + 0x64); }
- (void)setResponsibleProcess:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x64)) = a0; }
- (uint64_t)setPurgeableState:(uint64_t)a0 { uint64_t cur = *(uint64_t *)((char *)self + 8); if (a0 != 1) *(uint64_t *)((char *)self + 8) = a0; return cur; }
- (uint32_t)setOwnerWithIdentity:(uint32_t)a0 { (void)a0; return 0xe00002c7U; }
@end

@interface MTLSimSharedEvent : NSObject
@end
@implementation MTLSimSharedEvent
- (uint64_t)IOSurfaceSharedEvent { return (uint64_t)0; }
- (uint32_t)supportsRollback { return (uint32_t)0; }
@end

@interface MTLSimSharedEventHandle : NSObject
@end
@implementation MTLSimSharedEventHandle
+ (uint32_t)supportsSecureCoding { return (uint32_t)1; }
@end

@interface MTLSimTexture : NSObject
@end
@implementation MTLSimTexture
- (uint32_t)compressionFeedback { return (uint32_t)2; }
- (uint32_t)setPurgeableState:(uint64_t)a0 { return (uint32_t)4; }
- (uint64_t)newRemoteTextureViewForDevice:(uint64_t)a0 { return (uint64_t)0; }
- (uint64_t)compressionFootprint { return (uint64_t)0; }
- (uint64_t)compressionType { return (uint64_t)0; }
- (uint64_t)colorSpaceConversionMatrix { return (uint64_t)0; }
- (uint32_t)isCompressed { return (uint32_t)0; }
- (uint64_t)gpuHandle { return (uint64_t)0; }
- (uint64_t)gpuResourceID { return (uint64_t)0; }
- (uint64_t)sparseTextureTier { return (uint64_t)0; }
- (uint64_t)sparseSurfaceDefaultValue { return (uint64_t)0; }
- (MTLSimPair)compressionMetadata { return {0, 0}; }
@end
