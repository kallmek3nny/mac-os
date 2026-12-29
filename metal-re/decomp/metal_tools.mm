/* Instruction-matching pure-raw Objective-C++ decompilation of 26B131-arm64e
 * MetalTools.framework (Apple's Metal validation/debug/capture wrapper layer:
 * MTLLegacySVTileThreadgroup, MTLToolsPerfCounterMailbox, MTLSamplerDescriptorHashMap,
 * MTLToolsDevice, MTL4TransformTypeStride, AttachmentDescriptorSimple,
 * GPUDebug/LegacySV image & reporting data, and wrapper accessors).
 */

#define nil ((id)0)
using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;
using BOOL = bool;

__attribute__((objc_root_class))
@interface NSObject {
    Class isa;
}
@end

extern "C" {
struct TileEntry {
    uint32_t offset;
    uint32_t length;
};

struct LegacySVTileTG {
    TileEntry entries[31]; /* +0x00..+0xf4 */
    uint32_t f_f8;         /* +0xf8 */
    uint32_t maxEnd;       /* +0xfc */
    uint8_t dirty;         /* +0x100 */
};

uint64_t mt_tile_tg_setup_entries(LegacySVTileTG *self, uint32_t *maskPtr) {
    uint32_t mask = *maskPtr;
    if (!mask)
        return 0;
    uint32_t maxEnd = 0;
    do {
        uint32_t bit = (uint32_t)__builtin_ctz(mask);
        mask &= ~(1U << bit);
        uint32_t end = self->entries[bit].offset + self->entries[bit].length;
        if (end > maxEnd)
            maxEnd = end;
    } while (mask);
    *maskPtr = 0;
    self->f_f8 = 0;
    self->maxEnd = maxEnd;
    return (maxEnd + 0xfU) & ~0xfU;
}

void mt_tile_tg_set_length(LegacySVTileTG *self, size_t len, size_t off, size_t idx) {
    self->dirty = 1;
    self->entries[idx].offset = (uint32_t)off;
    self->entries[idx].length = (uint32_t)len;
}

size_t mt_transform_type_stride(uint64_t ty) {
    if (ty == 0) return 0x30;
    if (ty == 1) return 0x40;
    return 0;
}

void mt_attachment_desc_simple_ctor(void *self) {
    __builtin_memset(self, 0, 0x30);
    *(uint64_t *)((char *)self + 0x30) = 4;
}

void mt_sampler_hashmap_ctor(void *self) {
    __builtin_memset(self, 0, 0x20);
    *(float *)((char *)self + 0x20) = 1.0f;
    *(uint32_t *)((char *)self + 0x28) = 0;
}

void mt_sv_image_data_cxx_construct(void *self) {
    *(uint64_t *)((char *)self + 0x18) = 0x32aaaba7ULL;
    __builtin_memset((char *)self + 0x20, 0, 0x38);
    *(uint64_t *)((char *)self + 0x80) = 0;
    *(uint64_t *)((char *)self + 0x88) = 0;
}

void mt_gpu_debug_retained_cxx_construct(void *self) {
    *(uint64_t *)((char *)self + 0x08) = 0;
    *(uint64_t *)((char *)self + 0x10) = 0;
    *(uint64_t *)((char *)self + 0x18) = 0;
    __builtin_memset((char *)self + 0x40, 0, 0x20);
    *(float *)((char *)self + 0x60) = 1.0f;
}
}

@interface GPUDebugResourceInfo : NSObject
@end
@implementation GPUDebugResourceInfo
- (uint64_t)label { return *(const uint64_t *)((const char *)self + 0x8); }
- (uint64_t)stacktrace { return *(const uint64_t *)((const char *)self + 0x10); }
@end

@interface GPUDebugRetainedReportingData : NSObject
@end
@implementation GPUDebugRetainedReportingData
- (uint64_t)privateData { return *(const uint64_t *)((const char *)self + 0x20); }
- (void)setPrivateData:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x20)) = a0; }
- (uint64_t)cbAllocations { return *(const uint64_t *)((const char *)self + 0x28); }
- (void)setCbAllocations:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x28)) = a0; }
- (uint64_t)usedPipelineStates { return *(const uint64_t *)((const char *)self + 0x30); }
- (void)setUsedPipelineStates:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x30)) = a0; }
- (uint64_t)preCommitLogs { return *(const uint64_t *)((const char *)self + 0x38); }
- (void)setPreCommitLogs:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x38)) = a0; }
@end

@interface MTLCountersTraceCommandEncoder : NSObject
@end
@implementation MTLCountersTraceCommandEncoder
- (uint64_t)flags { return *(const uint64_t *)((const char *)self + 0x18); }
@end

@interface MTLDebugBufferMarker : NSObject
@end
@implementation MTLDebugBufferMarker
- (uint64_t)label { return *(const uint64_t *)((const char *)self + 0x8); }
@end

@interface MTLDebugRenderTargetAttachmentInfo : NSObject
@end
@implementation MTLDebugRenderTargetAttachmentInfo
- (uint64_t)attachmentTexture { return *(const uint64_t *)((const char *)self + 0x8); }
- (uint64_t)baseResolveTexture { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)baseTexture { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint64_t)renderTargetArrayLength { return *(const uint64_t *)((const char *)self + 0x20); }
- (uint64_t)baseLevelOffset { return *(const uint64_t *)((const char *)self + 0x28); }
- (uint64_t)resolveLevelOffset { return *(const uint64_t *)((const char *)self + 0x30); }
@end

@interface MTLDebugResource : NSObject
@end
@implementation MTLDebugResource
- (uint64_t)baseObject { return *(const uint64_t *)((const char *)self + 0x8); }
@end

@interface MTLGPUDebugAccelerationStructure : NSObject
@end
@implementation MTLGPUDebugAccelerationStructure
- (uint64_t)length { return (uint64_t)0; }
@end

@interface MTLGPUDebugAccelerationStructureErrorLog : NSObject
@end
@implementation MTLGPUDebugAccelerationStructureErrorLog
- (uint64_t)expectedAccelerationStructureType { return *(const uint64_t *)((const char *)self + 0x98); }
- (void)setExpectedAccelerationStructureType:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x98)) = a0; }
- (uint64_t)actualAccelerationStructureType { return *(const uint64_t *)((const char *)self + 0xa0); }
- (void)setActualAccelerationStructureType:(uint64_t)a0 { *((uint64_t *)((char *)self + 0xa0)) = a0; }
- (uint32_t)errorReason { return *(const uint32_t *)((const char *)self + 0x90); }
- (void)setErrorReason:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x90)) = a0; }
@end

@interface MTLGPUDebugBufferErrorLog : NSObject
@end
@implementation MTLGPUDebugBufferErrorLog
- (uint32_t)addressSpace { return *(const uint32_t *)((const char *)self + 0x94); }
- (void)setAddressSpace:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x94)) = a0; }
- (uint64_t)buffer { return *(const uint64_t *)((const char *)self + 0xa0); }
- (void)setBuffer:(uint64_t)a0 { *((uint64_t *)((char *)self + 0xa0)) = a0; }
- (uint8_t)bufferIsResolved { return *(const uint8_t *)((const char *)self + 0x90); }
- (void)setBufferIsResolved:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x90)) = a0; }
- (uint64_t)bufferGPUAddress { return *(const uint64_t *)((const char *)self + 0xa8); }
- (void)setBufferGPUAddress:(uint64_t)a0 { *((uint64_t *)((char *)self + 0xa8)) = a0; }
- (uint64_t)bufferLength { return *(const uint64_t *)((const char *)self + 0xb0); }
- (void)setBufferLength:(uint64_t)a0 { *((uint64_t *)((char *)self + 0xb0)) = a0; }
- (uint64_t)bufferLabel { return *(const uint64_t *)((const char *)self + 0xb8); }
- (uint64_t)offset { return *(const uint64_t *)((const char *)self + 0xc0); }
- (void)setOffset:(uint64_t)a0 { *((uint64_t *)((char *)self + 0xc0)) = a0; }
- (uint32_t)operation { return *(const uint32_t *)((const char *)self + 0x98); }
- (void)setOperation:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x98)) = a0; }
- (uint64_t)gpuAddressAtErrorSite { return *(const uint64_t *)((const char *)self + 0xc8); }
- (void)setGpuAddressAtErrorSite:(uint64_t)a0 { *((uint64_t *)((char *)self + 0xc8)) = a0; }
- (uint64_t)argument { return *(const uint64_t *)((const char *)self + 0xd0); }
- (uint32_t)specifiedUsage { return *(const uint32_t *)((const char *)self + 0x9c); }
- (void)setSpecifiedUsage:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x9c)) = a0; }
@end

@interface MTLGPUDebugDevice : NSObject
@end
@implementation MTLGPUDebugDevice
- (uint32_t)supportsPipelineLibraries { return (uint32_t)0; }
- (uint32_t)supportsBinaryArchives { return (uint32_t)0; }
- (uint32_t)supportsRenderFromICBs { return (uint32_t)1; }
- (uint64_t)newBufferWithLength:(uint64_t)a0 options:(uint64_t)a1 gpuAddress:(uint64_t)a2 { return (uint64_t)0; }
- (uint64_t)newBufferWithBytes:(uint64_t)a0 length:(uint64_t)a1 options:(uint64_t)a2 gpuAddress:(uint64_t)a3 { return (uint64_t)0; }
- (uint64_t)newBufferWithBytesNoCopy:(uint64_t)a0 length:(uint64_t)a1 options:(uint64_t)a2 gpuAddress:(uint64_t)a3 deallocator:(uint64_t)a4 { return (uint64_t)0; }
- (uint64_t)newArgumentEncoderWithLayout:(uint64_t)a0 { return (uint64_t)0; }
- (uint32_t)supportsStackOverflowErrorCode { return (uint32_t)0; }
- (uint32_t)supportsForkJoin { return (uint32_t)0; }
- (uint32_t)supportsGlobalVariableBindings { return (uint32_t)1; }
- (uint32_t)supportsRayTracingPerPrimitiveData { return (uint32_t)1; }
@end

@interface MTLGPUDebugFormattedErrorLog : NSObject
@end
@implementation MTLGPUDebugFormattedErrorLog
- (uint64_t)formattedMessage { return *(const uint64_t *)((const char *)self + 0x90); }
@end

@interface MTLGPUDebugGPULog : NSObject
@end
@implementation MTLGPUDebugGPULog
- (uint64_t)resourceDescription { return *(const uint64_t *)((const char *)self + 0x8); }
- (uint64_t)image { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)errorStackTrace { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint64_t)allocationStackTraceAddresses { return *(const uint64_t *)((const char *)self + 0x20); }
- (uint64_t)allocationStackTrace { return *(const uint64_t *)((const char *)self + 0x28); }
- (uint64_t)commandDescription { return *(const uint64_t *)((const char *)self + 0x30); }
- (uint64_t)type { return *(const uint64_t *)((const char *)self + 0x38); }
- (void)setType:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x38)) = a0; }
- (uint64_t)encoderLabel { return *(const uint64_t *)((const char *)self + 0x40); }
- (uint64_t)function { return *(const uint64_t *)((const char *)self + 0x48); }
- (uint64_t)functionType { return *(const uint64_t *)((const char *)self + 0x50); }
- (void)setFunctionType:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x50)) = a0; }
- (uint64_t)functionName { return *(const uint64_t *)((const char *)self + 0x58); }
- (uint64_t)debugLocation { return *(const uint64_t *)((const char *)self + 0x60); }
- (uint64_t)pipelineIdentifier { return *(const uint64_t *)((const char *)self + 0x68); }
- (uint64_t)computePipeline { return *(const uint64_t *)((const char *)self + 0x70); }
- (uint64_t)renderPipeline { return *(const uint64_t *)((const char *)self + 0x78); }
- (uint64_t)metalVersion { return *(const uint64_t *)((const char *)self + 0x80); }
- (void)setMetalVersion:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x80)) = a0; }
- (uint64_t)resourceType { return *(const uint64_t *)((const char *)self + 0x88); }
- (void)setResourceType:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x88)) = a0; }
@end

@interface MTLGPUDebugImageData : NSObject
@end
@implementation MTLGPUDebugImageData
- (uint64_t)loadedImageName { return *(const uint64_t *)((const char *)self + 0x90); }
- (uint64_t)functionType { return *(const uint64_t *)((const char *)self + 0xb0); }
- (uint64_t)debugInstrumentationData { return *(const uint64_t *)((const char *)self + 0x98); }
- (uint32_t)imageType { return *(const uint32_t *)((const char *)self + 0xa0); }
@end

@interface MTLGPUDebugIndirectCommandBuffer : NSObject
@end
@implementation MTLGPUDebugIndirectCommandBuffer
- (uint64_t)length { return (uint64_t)0; }
@end

@interface MTLGPUDebugIntersectionFunctionTable : NSObject
@end
@implementation MTLGPUDebugIntersectionFunctionTable
- (uint64_t)length { return (uint64_t)0; }
@end

@interface MTLGPUDebugNonShaderErrorLog : NSObject
@end
@implementation MTLGPUDebugNonShaderErrorLog
- (uint64_t)resourceID { return *(const uint64_t *)((const char *)self + 0xa0); }
@end

@interface MTLGPUDebugSynchronizedBiMap : NSObject
@end
@implementation MTLGPUDebugSynchronizedBiMap
- (uint64_t)indexToString { return *(const uint64_t *)((const char *)self + 0xb0); }
- (void)setIndexToString:(uint64_t)a0 { *((uint64_t *)((char *)self + 0xb0)) = a0; }
- (uint64_t)stringToIndex { return *(const uint64_t *)((const char *)self + 0xb8); }
- (void)setStringToIndex:(uint64_t)a0 { *((uint64_t *)((char *)self + 0xb8)) = a0; }
@end

@interface MTLGPUDebugSynchronizedResourceDictionary : NSObject
@end
@implementation MTLGPUDebugSynchronizedResourceDictionary
- (uint64_t)entries { return *(const uint64_t *)((const char *)self + 0x8); }
@end

@interface MTLGPUDebugTexture : NSObject
@end
@implementation MTLGPUDebugTexture
- (uint64_t)length { return (uint64_t)0; }
- (uint64_t)handleForOffset:(uint64_t)a0 { return (uint64_t)0; }
@end

@interface MTLGPUDebugTextureErrorLog : NSObject
@end
@implementation MTLGPUDebugTextureErrorLog
- (uint32_t)errorReason { return *(const uint32_t *)((const char *)self + 0x94); }
- (void)setErrorReason:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x94)) = a0; }
- (uint8_t)expectedTextureType { return *(const uint8_t *)((const char *)self + 0x90); }
- (void)setExpectedTextureType:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x90)) = a0; }
- (uint8_t)actualTextureType { return *(const uint8_t *)((const char *)self + 0x91); }
- (void)setActualTextureType:(uint8_t)a0 { *((uint8_t *)((char *)self + 0x91)) = a0; }
@end

@interface MTLGPUDebugVisibleFunctionTable : NSObject
@end
@implementation MTLGPUDebugVisibleFunctionTable
- (uint64_t)length { return (uint64_t)0; }
@end

@interface MTLLegacySVAccelerationStructure : NSObject
@end
@implementation MTLLegacySVAccelerationStructure
- (uint64_t)length { return (uint64_t)0; }
@end

@interface MTLLegacySVAccelerationStructureErrorLog : NSObject
@end
@implementation MTLLegacySVAccelerationStructureErrorLog
- (uint64_t)functionName { return *(const uint64_t *)((const char *)self + 0x48); }
- (uint64_t)expectedAccelerationStructureType { return *(const uint64_t *)((const char *)self + 0x50); }
- (void)setExpectedAccelerationStructureType:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x50)) = a0; }
- (uint64_t)actualAccelerationStructureType { return *(const uint64_t *)((const char *)self + 0x58); }
- (void)setActualAccelerationStructureType:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x58)) = a0; }
@end

@interface MTLLegacySVBufferErrorLog : NSObject
@end
@implementation MTLLegacySVBufferErrorLog
- (uint32_t)addressSpace { return *(const uint32_t *)((const char *)self + 0x48); }
- (void)setAddressSpace:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x48)) = a0; }
- (uint64_t)buffer { return *(const uint64_t *)((const char *)self + 0x58); }
- (uint64_t)offset { return *(const uint64_t *)((const char *)self + 0x60); }
- (void)setOffset:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x60)) = a0; }
- (uint32_t)operation { return *(const uint32_t *)((const char *)self + 0x4c); }
- (void)setOperation:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x4c)) = a0; }
- (uint64_t)argument { return *(const uint64_t *)((const char *)self + 0x68); }
- (uint32_t)specifiedUsage { return *(const uint32_t *)((const char *)self + 0x50); }
- (void)setSpecifiedUsage:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x50)) = a0; }
@end

@interface MTLLegacySVDevice : NSObject
@end
@implementation MTLLegacySVDevice
- (uint32_t)supportsPipelineLibraries { return (uint32_t)0; }
- (uint32_t)supportsBinaryArchives { return (uint32_t)0; }
- (uint64_t)newBufferWithLength:(uint64_t)a0 options:(uint64_t)a1 gpuAddress:(uint64_t)a2 { return (uint64_t)0; }
- (uint64_t)newBufferWithBytes:(uint64_t)a0 length:(uint64_t)a1 options:(uint64_t)a2 gpuAddress:(uint64_t)a3 { return (uint64_t)0; }
- (uint64_t)newBufferWithBytesNoCopy:(uint64_t)a0 length:(uint64_t)a1 options:(uint64_t)a2 gpuAddress:(uint64_t)a3 deallocator:(uint64_t)a4 { return (uint64_t)0; }
- (uint64_t)newArgumentEncoderWithLayout:(uint64_t)a0 { return (uint64_t)0; }
- (uint32_t)supportsStackOverflowErrorCode { return (uint32_t)0; }
- (uint32_t)supportsForkJoin { return (uint32_t)0; }
- (uint32_t)supportsGlobalVariableBindings { return (uint32_t)1; }
- (uint64_t)newArgumentEncoderWithBufferBinding:(uint64_t)a0 { return (uint64_t)0; }
- (uint32_t)supportsRayTracingPerPrimitiveData { return (uint32_t)1; }
@end

@interface MTLLegacySVGPULog : NSObject
@end
@implementation MTLLegacySVGPULog
- (uint64_t)image { return *(const uint64_t *)((const char *)self + 0x8); }
- (uint64_t)errorStackTrace { return *(const uint64_t *)((const char *)self + 0x10); }
- (uint64_t)callIndex { return *(const uint64_t *)((const char *)self + 0x18); }
- (void)setCallIndex:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x18)) = a0; }
- (uint64_t)type { return *(const uint64_t *)((const char *)self + 0x20); }
- (void)setType:(uint64_t)a0 { *((uint64_t *)((char *)self + 0x20)) = a0; }
- (uint64_t)encoderLabel { return *(const uint64_t *)((const char *)self + 0x28); }
- (uint64_t)function { return *(const uint64_t *)((const char *)self + 0x30); }
- (uint64_t)debugLocation { return *(const uint64_t *)((const char *)self + 0x38); }
- (uint64_t)pipelineIdentifier { return *(const uint64_t *)((const char *)self + 0x40); }
@end

@interface MTLLegacySVImageData : NSObject
@end
@implementation MTLLegacySVImageData
- (uint64_t)loadedImageName { return *(const uint64_t *)((const char *)self + 0x90); }
- (uint64_t)functionType { return *(const uint64_t *)((const char *)self + 0xb0); }
- (uint64_t)debugInstrumentationData { return *(const uint64_t *)((const char *)self + 0x98); }
- (uint32_t)imageType { return *(const uint32_t *)((const char *)self + 0xa0); }
@end

@interface MTLLegacySVIndirectCommandBuffer : NSObject
@end
@implementation MTLLegacySVIndirectCommandBuffer
- (uint64_t)length { return (uint64_t)0; }
@end

@interface MTLLegacySVIntersectionFunctionTable : NSObject
@end
@implementation MTLLegacySVIntersectionFunctionTable
- (uint64_t)length { return (uint64_t)0; }
@end

@interface MTLLegacySVStackOverflowErrorLog : NSObject
@end
@implementation MTLLegacySVStackOverflowErrorLog
- (uint64_t)functionName { return *(const uint64_t *)((const char *)self + 0x48); }
@end

@interface MTLLegacySVTexture : NSObject
@end
@implementation MTLLegacySVTexture
- (uint64_t)length { return (uint64_t)0; }
- (uint64_t)handleForOffset:(uint64_t)a0 { return (uint64_t)0; }
@end

@interface MTLLegacySVTextureErrorLog : NSObject
@end
@implementation MTLLegacySVTextureErrorLog
- (uint32_t)errorReason { return *(const uint32_t *)((const char *)self + 0x48); }
- (void)setErrorReason:(uint32_t)a0 { *((uint32_t *)((char *)self + 0x48)) = a0; }
@end

@interface MTLLegacySVTrapErrorLog : NSObject
@end
@implementation MTLLegacySVTrapErrorLog
- (uint64_t)functionName { return *(const uint64_t *)((const char *)self + 0x48); }
@end

@interface MTLLegacySVVisibleFunctionTable : NSObject
@end
@implementation MTLLegacySVVisibleFunctionTable
- (uint64_t)length { return (uint64_t)0; }
@end

@interface MTLToolsComputePipelineState : NSObject
@end
@implementation MTLToolsComputePipelineState
- (uint32_t)shaderValidation { return (uint32_t)2; }
- (uint32_t)shaderValidationState { return (uint32_t)2; }
@end

@interface MTLToolsDevice : NSObject
@end
@implementation MTLToolsDevice
- (uint64_t)debugPipelineOptions:(uint64_t)a0 includePipelinePerfStats:(uint64_t)a1 { uint64_t base = 0x00810003ULL; uint64_t opts = ((uint32_t)a1 != 0) ? (base | 0x40000ULL) : base; return opts | a0; }
@end

@interface MTLToolsObject : NSObject
@end
@implementation MTLToolsObject
- (uint64_t)device { return *(const uint64_t *)((const char *)self + 0x18); }
- (uint64_t)baseObject { return *(const uint64_t *)((const char *)self + 0x10); }
@end

@interface MTLToolsPerfCounterMailbox : NSObject
@end
@implementation MTLToolsPerfCounterMailbox
- (void *)extractDataAndNumSamples:(uint64_t)a0 forRequester:(uint64_t)a1 isLast:(uint64_t)a2 { void **cur = *(void ***)((char *)self + 0x28); void *data = cur[0]; *(void **)a0 = cur[1]; void **nxt = cur + 2; *(void ***)((char *)self + 0x28) = nxt; if (nxt == *(void ***)((char *)self + 0x18)) { *(uint8_t *)a2 = 1; *(void ***)((char *)self + 0x18) = *(void ***)((char *)self + 0x10); *(uint64_t *)((char *)self + 8) = 0; } return data; }
@end

@interface MTLToolsRenderPipelineState : NSObject
@end
@implementation MTLToolsRenderPipelineState
- (uint32_t)shaderValidation { return (uint32_t)2; }
- (uint32_t)shaderValidationState { return (uint32_t)2; }
@end

@interface _MTLToolsTensorAuxiliaryPlane : NSObject
@end
@implementation _MTLToolsTensorAuxiliaryPlane
- (uint64_t)buffer { return *(const uint64_t *)((const char *)self + 0x10); }
@end
