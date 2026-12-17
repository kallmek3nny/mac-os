struct CounterValue {
  unsigned long long f0;
  unsigned int f1;
  unsigned int f2;
};

struct DeserializedBinaryArchiveLayout {
  char f0;
  char f1;
  unsigned long long f2;
  unsigned long long f3;
  char f4;
  unsigned long long f5;
  unsigned long long f6;
  unsigned long long f7;
  unsigned long long f8;
  char f9;
  unsigned long long f10;
  unsigned long long f11;
  char f12;
  MTLLoaderSliceIdentifier f13;
  id f14;
};

struct IOAccelResourceInfo {
  __IOSurface * f0;
  unsigned int /*:56*/ f1;
  unsigned int /*:7*/ f2;
  unsigned int /*:1*/ f3;
  unsigned int f4;
};

struct IOAccelResourceList {
  IOAccelSegmentResourceDescriptorGroup *[256S] f0;
  unsigned long long f1;
  unsigned long long f2;
  unsigned int f3;
  unsigned int f4;
  unsigned int f5;
  unsigned int f6;
  unsigned int f7;
  unsigned int f8;
  unsigned int f9;
  void * /* unknown */ * f10;
  void * f11;
};

struct IndirectArgumentBufferCapabilities {
  unsigned int /*:1*/ f0;
  unsigned int /*:1*/ f1;
  unsigned int /*:1*/ f2;
  unsigned int /*:29*/ f3;
};

struct LogBuffer {
  LogBufferHeader * f0;
  char * f1;
};

struct MTLAddressRange {
  unsigned long long f0;
  unsigned long long f1;
};

struct MTLAttributeFlags {
  ? f0;
};

struct MTLBinaryRequestReply {
  unsigned long long f0;
  id f1;
  ? * f2;
  id f3;
  ? * f4;
  id f5;
  ? * f6;
  id f7;
  ? * f8;
  id f9;
  id f10;
  id f11;
  ? * f12;
  id f13;
  id f14;
};

struct MTLBlitPassDescriptorPrivate {
  id f0;
};

struct MTLBlitPassSampleBufferAttachmentDescriptorPrivate {
  id f0;
  unsigned long long f1;
  unsigned long long f2;
};

struct MTLCompileLibraryRequestData {
  bool f0;
  id f1;
  unsigned int f2;
  id f3;
  id f4;
};

struct MTLCompilerCache {
  void * /* unknown */ * * f0;
  os_unfair_lock_s f1;
  int f2;
  int f3;
};

struct MTLCompilerConnectionManager {
  void * /* unknown */ * * f0;
  int f1;
  bool f2;
  int f3;
};

struct MTLCompilerFunctionRequest {
  void * /* unknown */ * * f0;
  int f1;
  id f2;
  unsigned long long f3;
  unsigned int f4;
  unsigned int f5;
  unsigned int f6;
  unsigned int f7;
  unsigned int f8;
  id f9;
  id f10;
  unsigned int f11;
  unsigned int f12;
  unsigned int f13;
  id f14;
  id f15;
  unsigned long long f16;
  id f17;
  id f18;
  id f19;
  id f20;
  int f21;
  bool f22;
  unsigned int f23;
  bool f24;
  char * f25;
  void * f26;
  id f27;
  unsigned long long f28;
  id f29;
  id f30;
};

struct MTLComputePassDescriptorPrivate {
  unsigned long long f0;
  id f1;
  unsigned int f2;
  char f3;
};

struct MTLComputePassSampleBufferAttachmentDescriptorPrivate {
  id f0;
  unsigned long long f1;
  unsigned long long f2;
};

struct MTLComputePipelineDescriptorPrivate {
  id f0;
  id f1;
  char f2;
  unsigned short f3;
  id f4;
  id f5;
  id f6;
  id f7;
  id f8;
  ? f9;
  id f10;
  char f11;
  long long f12;
  long long f13;
  long long f14;
  char f15;
  unsigned long long f16;
  id f17;
  char f18;
  unsigned int /*:1*/ f19;
  unsigned int /*:1*/ f20;
  unsigned int /*:1*/ f21;
  unsigned int /*:29*/ f22;
  id f23;
  id f24;
  unsigned long long f25;
  char f26;
  unsigned long long f27;
  id f28;
  unsigned long long f29;
};

struct MTLDepthStencilDescriptorPrivate {
  id f0;
  id f1;
  unsigned long long f2;
  char f3;
  id f4;
};

struct MTLHeapDescriptorPrivate {
  unsigned long long f0;
  unsigned long long f1;
  unsigned long long f2;
  long long f3;
  char f4;
  long long f5;
  unsigned long long f6;
  unsigned long long f7;
  unsigned long long f8;
  unsigned long long f9;
};

struct MTLIOAccelCommandBufferResourceInfo {
  unsigned long long f0;
  unsigned int * f1;
  unsigned int * f2;
  unsigned int * f3;
  id f4;
  IOAccelResourceInfo f5;
};

struct MTLIOAccelCommandBufferStorage {
  id f0;
  MTLIOAccelCommandBufferStoragePool * f1;
  ? f2;
  id f3;
  char * f4;
  char * f5;
  char * f6;
  id f7;
  char * f8;
  char * f9;
  IOAccelSegmentListHeader * f10;
  IOAccelSegmentResourceListHeader * f11;
  IOAccelSegmentResourceDescriptorGroup * f12;
  IOAccelResourceList f13;
  id f14;
  id f15;
  unsigned long long f16;
  unsigned long long f17;
  id * f18;
  MTLIOAccelCommandBufferResourceInfo * f19;
  id f20;
  id * f21;
  unsigned int f22;
  unsigned long long f23;
  IOAccelSegmentListShmemHeader * f24;
  IOAccelSegmentKernelCommmandListHeader * f25;
  unsigned int f26;
  unsigned int f27;
  int f28;
  int f29;
  unsigned int f30;
  IOAccelSegmentResourceListHeader * f31;
  IOAccelSegmentResourceDescriptorGroup * f32;
  unsigned int f33;
};

struct MTLIOCommandList {
  MTLIOCommand * f0;
  unsigned long long f1;
  unsigned long long f2;
  unsigned long long f3;
  unsigned int f4;
  os_unfair_lock_s f5;
  bool f6;
  bool f7;
  bool f8;
  id f9;
  id f10;
  id f11;
  id f12;
};

struct MTLIOScratchBufferPrivate {
  ? f0;
  id f1;
  id f2;
  unsigned long long f3;
  unsigned long long f4;
  bool f5;
};

struct MTLLoaderSliceIdentifier {
  int f0;
  int f1;
};

struct MTLMeshRenderPipelineDescriptorPrivate {
  id f0;
  unsigned long long f1;
  unsigned long long f2;
  long long f3;
  unsigned long long f4;
  unsigned long long f5;
  unsigned long long f6;
  ? f7;
  ? f8;
  unsigned int f9;
  unsigned long long f10;
  id f11;
  id f12;
  id f13;
  id f14;
  unsigned long long f15;
  unsigned long long f16;
  unsigned long long f17;
  unsigned long long f18;
  id f19;
  id f20;
  id f21;
  id f22;
  id f23;
  id f24;
  id f25;
  id f26;
  unsigned long long f27;
  id f28;
  id f29;
  id f30;
  id f31;
  id f32;
  id f33;
  unsigned long long f34;
  unsigned long long f35;
  unsigned long long f36;
  id f37;
  unsigned int f38;
  unsigned long long f39;
  long long f40;
  long long f41;
};

struct MTLMotionEstimationPipelineDescriptorPrivate {
  unsigned long long f0;
  unsigned long long f1;
};

struct MTLMotionEstimatorCapabilitiesPrivate {
  unsigned long long f0;
  unsigned long long f1;
  unsigned long long f2;
  unsigned long long f3;
  unsigned long long f4;
  unsigned long long f5;
  unsigned long long f6;
  unsigned long long f7;
  unsigned long long f8;
  unsigned long long f9;
};

struct MTLPipelineBufferDescriptorPrivate {
  ? f0;
};

struct MTLRenderPassAttachmentDescriptorPrivate {
  id f0;
  unsigned long long f1;
  unsigned long long f2;
  unsigned long long f3;
  unsigned long long f4;
  unsigned long long f5;
  unsigned long long f6;
  ? f7;
  double f8;
  unsigned int f9;
  unsigned long long f10;
  id f11;
  unsigned long long f12;
  unsigned long long f13;
  unsigned long long f14;
  unsigned long long f15;
  unsigned long long f16;
  unsigned long long f17;
  char f18;
};

struct MTLRenderPassDescriptorPrivate {
  id f0;
  id f1;
  unsigned long long f2;
  unsigned long long f3;
  unsigned long long f4;
  char f5;
  char f6;
  char f7;
  char f8;
  unsigned long long f9;
  unsigned long long f10;
  unsigned long long f11;
  ? f12;
  unsigned long long f13;
  unsigned long long f14;
  unsigned long long[8{?=ff}] f15;
  id f16;
  id f17;
  char f18;
  id f19;
};

struct MTLRenderPassSampleBufferAttachmentDescriptorPrivate {
  id f0;
  unsigned long long f1;
  unsigned long long f2;
  unsigned long long f3;
  unsigned long long f4;
};

struct MTLRenderPipelineAttachmentDescriptorPrivate {
  ? f0;
};

struct MTLRenderPipelineDescriptorPrivate {
  id f0;
  unsigned long long[8Q] f1;
  unsigned long long f2;
  unsigned long long f3;
  unsigned long long f4;
  char f5;
  unsigned long long f6;
  unsigned long long f7;
  unsigned long long f8;
  unsigned long long f9;
  unsigned long long f10;
  char f11;
  long long f12;
  long long f13;
  long long f14;
  ? f15;
  unsigned long long f16;
  ? f17;
  unsigned long long f18;
  unsigned long long f19;
  ? f20;
  unsigned int f21;
  unsigned int f22;
  unsigned long long f23;
  id f24;
  id f25;
  id f26;
  id f27;
  id f28;
  id f29;
  ? f30;
  ? f31;
  ? f32;
  unsigned long long f33;
  id f34;
  id f35;
  unsigned long long f36;
  unsigned long long f37;
  id f38;
  id f39;
  id f40;
  id f41;
  id f42;
  void * f43;
  void * f44;
  id f45;
  char f46;
  unsigned int f47;
  id f48;
  unsigned long long f49;
  id f50;
  id f51;
  id f52;
  id f53;
  id f54;
  id f55;
  id f56;
  id f57;
  unsigned long long f58;
  unsigned long long f59;
  char f60;
  char f61;
  unsigned long long f62;
  unsigned long long f63;
  char f64;
  char f65;
  id f66;
  unsigned int f67;
  unsigned long long f68;
};

struct MTLResourceID {
  unsigned long long f0;
};

struct MTLResourceStatePassDescriptorPrivate {
  id f0;
};

struct MTLResourceStatePassSampleBufferAttachmentDescriptorPrivate {
  id f0;
  unsigned long long f1;
  unsigned long long f2;
};

struct MTLSamplerDescriptorPrivate {
  ? f0;
  ? f1;
  ? f2;
  ? f3;
  unsigned long long f4;
  id f5;
  unsigned long long f6;
  unsigned long long[4I] f7;
};

struct MTLStencilDescriptorPrivate {
  unsigned long long f0;
  unsigned long long f1;
  unsigned long long f2;
  unsigned long long f3;
  unsigned int f4;
  unsigned int f5;
};

struct MTLTargetDeviceArch {
  unsigned long long f0;
  unsigned int f1;
  char * f2;
};

struct MTLTargetDeviceArchVersion {
  unsigned short f0;
  unsigned char f1;
  unsigned char f2;
};

struct MTLTextureDescriptorPrivate {
  unsigned long long f0;
  unsigned long long f1;
  unsigned long long f2;
  unsigned long long f3;
  unsigned long long f4;
  unsigned long long f5;
  unsigned long long f6;
  unsigned long long f7;
  char f8;
  unsigned long long f9;
  char f10;
  char f11;
  unsigned int f12;
  char f13;
  unsigned long long f14;
  ? f15;
  unsigned long long f16;
  unsigned long long f17;
  char f18;
  char f19;
  unsigned long long f20;
  unsigned long long f21;
  unsigned long long f22;
  long long f23;
  unsigned long long f24;
  unsigned long long f25;
  unsigned long long f26;
  unsigned long long f27;
};

struct MTLTileRenderPipelineDescriptorPrivate {
  id f0;
  ? f1;
  id f2;
  id f3;
  bool f4;
  unsigned long long f5;
  unsigned long long f6;
  id f7;
  unsigned short f8;
  long long f9;
  id f10;
  id f11;
  id f12;
  id f13;
  unsigned long long f14;
  char f15;
  id f16;
  unsigned long long f17;
  id f18;
  long long f19;
  long long f20;
};

struct MTLVRTextureBounds {
  float f0;
  float f1;
  float f2;
  float f3;
};

struct MachOToolsVersion {
  unsigned int f0;
  unsigned int f1;
  unsigned int f2;
  unsigned int f3;
  unsigned int f4;
};

struct MessageHeader {
  unsigned int f0;
  unsigned int f1;
  unsigned int f2;
  bool f3;
  bool f4;
};

struct PipelineKey {
  ? f0;
  unsigned int f1;
  unsigned int f2;
  float f3;
  float f4;
  float f5;
  float f6;
};

struct ScratchBufferOffset {
  id f0;
  unsigned long long f1;
  unsigned long long f2;
};

struct SpecializedFunctionTrackingData {
  void * /* unknown */ * * f0;
  id f1;
  id f2;
};

struct VariantEntry {
  char * f0;
  unsigned long long f1;
  unsigned long long f2;
  unsigned long long f3;
  os_unfair_lock_s f4;
  id f5;
  id f6;
  unsigned long long f7;
  id f8;
  id f9;
};

struct _NSRange {
  unsigned long long f0;
  unsigned long long f1;
};

struct os_unfair_lock_s {
  unsigned int f0;
};

// Generated from /System/Library/Frameworks/Metal.framework/Versions/A/Metal
// image base 0x7ff80d343000, rebuild pointers <sharedRegionStart base=0x7ff800000000>
// Declarations are decoded from the shipped ObjC type encodings, not from
// documentation: argument types, struct layouts and ivar offsets are the
// ones this build actually uses.
#import <Foundation/Foundation.h>

@protocol MTLAccelerationStructure
  // required instance
  - (MTLResourceID)gpuResourceID;
  - (unsigned long long)size;
@end

@protocol MTLAccelerationStructureCommandEncoder
  // required instance
  - (void)useHeaps:(const id *)a0 count:(unsigned long long)a1;
  - (void)buildAccelerationStructure:(id)a0 descriptor:(id)a1 scratchBuffer:(id)a2 scratchBufferOffset:(unsigned long long)a3;
  - (void)copyAccelerationStructure:(id)a0 toAccelerationStructure:(id)a1;
  - (void)copyAndCompactAccelerationStructure:(id)a0 toAccelerationStructure:(id)a1;
  - (void)refitAccelerationStructure:(id)a0 descriptor:(id)a1 destination:(id)a2 scratchBuffer:(id)a3 scratchBufferOffset:(unsigned long long)a4;
  - (void)refitAccelerationStructure:(id)a0 descriptor:(id)a1 destination:(id)a2 scratchBuffer:(id)a3 scratchBufferOffset:(unsigned long long)a4 options:(unsigned long long)a5;
  - (void)sampleCountersInBuffer:(id)a0 atSampleIndex:(unsigned long long)a1 withBarrier:(char)a2;
  - (void)updateFence:(id)a0;
  - (void)useHeap:(id)a0;
  - (void)useResource:(id)a0 usage:(unsigned long long)a1;
  - (void)useResources:(const id *)a0 count:(unsigned long long)a1 usage:(unsigned long long)a2;
  - (void)waitForFence:(id)a0;
  - (void)writeCompactedAccelerationStructureSize:(id)a0 toBuffer:(id)a1 offset:(unsigned long long)a2;
  - (void)writeCompactedAccelerationStructureSize:(id)a0 toBuffer:(id)a1 offset:(unsigned long long)a2 sizeDataType:(unsigned long long)a3;
@end

@protocol MTLAccelerationStructureCommandEncoderSPI
  // required instance
  - (void)serializeAccelerationStructure:(id)a0 toBuffer:(id)a1 serializedBufferOffset:(unsigned long long)a2;
  - (void)deserializeAccelerationStructure:(id)a0 fromBuffer:(id)a1 serializedBufferOffset:(unsigned long long)a2;
  - (void)deserializeAccelerationStructure:(id)a0 primitiveAccelerationStructures:(id)a1 fromBuffer:(id)a2 serializedBufferOffset:(unsigned long long)a3;
  - (void)deserializeInstanceAccelerationStructure:(id)a0 primitiveAccelerationStructures:(id)a1 fromBuffer:(id)a2 serializedBufferOffset:(unsigned long long)a3;
  - (void)deserializePrimitiveAccelerationStructure:(id)a0 fromBuffer:(id)a1 serializedBufferOffset:(unsigned long long)a2;
  - (void)serializeInstanceAccelerationStructure:(id)a0 primitiveAccelerationStructures:(id)a1 toBuffer:(id)a2 serializedBufferOffset:(unsigned long long)a3;
  - (void)serializePrimitiveAccelerationStructure:(id)a0 toBuffer:(id)a1 serializedBufferOffset:(unsigned long long)a2;
  - (void)writeDeserializedAccelerationStructureSize:(id)a0 serializedOffset:(unsigned long long)a1 toBuffer:(id)a2 sizeBufferOffset:(unsigned long long)a3;
  - (void)writeDeserializedPrimitiveAccelerationStructureSizes:(id)a0 serializedOffset:(unsigned long long)a1 toBuffer:(id)a2 sizesBufferOffset:(unsigned long long)a3;
  - (void)writeGeometryOfAccelerationStructure:(id)a0 toBuffer:(id)a1 geometryBufferOffset:(unsigned long long)a2;
  - (void)writeGeometrySizeOfAccelerationStructure:(id)a0 toBuffer:(id)a1 sizeBufferOffset:(unsigned long long)a2;
  - (void)writeSerializedAccelerationStructureSize:(id)a0 toBuffer:(id)a1 sizeBufferOffset:(unsigned long long)a2;
@end

@protocol MTLAccelerationStructureSPI
  // required instance
  - (unsigned long long)uniqueIdentifier;
  - (unsigned long long)accelerationStructureUniqueIdentifier;
  - (id)buffer;
  - (unsigned long long)bufferOffset;
  - (unsigned long long)gpuHandle;
  - (unsigned long long)resourceIndex;
@end

@protocol MTLAllocation
  // required instance
  - (unsigned long long)allocatedSize;
@end

@protocol MTLArgumentCompat
  // required instance
  - (id)name;
  - (long long)type;
  - (char)isActive;
  - (unsigned long long)bufferAlignment;
  - (unsigned long long)textureDataType;
  - (unsigned long long)access;
  - (unsigned long long)arrayLength;
  - (unsigned long long)bufferDataSize;
  - (id)bufferStructType;
  - (unsigned long long)index;
  - (unsigned long long)textureType;
  - (unsigned long long)threadgroupMemoryDataSize;
  - (unsigned long long)bufferDataType;
  - (id)bufferPointerType;
  - (char)isDepthTexture;
  - (unsigned long long)objectPayloadAlignment;
  - (unsigned long long)objectPayloadDataSize;
  - (unsigned long long)threadgroupMemoryAlignment;
@end

@protocol MTLArgumentEncoder
  // required instance
  - (void)setRenderPipelineState:(id)a0 atIndex:(unsigned long long)a1;
  - (unsigned long long)alignment;
  - (void *)constantDataAtIndex:(unsigned long long)a0;
  - (id)device;
  - (unsigned long long)encodedLength;
  - (id)label;
  - (id)newArgumentEncoderForBufferAtIndex:(unsigned long long)a0;
  - (void)setAccelerationStructure:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setArgumentBuffer:(id)a0 offset:(unsigned long long)a1;
  - (void)setArgumentBuffer:(id)a0 startOffset:(unsigned long long)a1 arrayElement:(unsigned long long)a2;
  - (void)setBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 withRange:(_NSRange)a2;
  - (void)setComputePipelineState:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setComputePipelineStates:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setIndirectCommandBuffer:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setIndirectCommandBuffers:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setIntersectionFunctionTable:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setIntersectionFunctionTables:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setLabel:(id)a0;
  - (void)setRenderPipelineStates:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setSamplerState:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setSamplerStates:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setTexture:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setTextures:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setVisibleFunctionTable:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setVisibleFunctionTables:(const id *)a0 withRange:(_NSRange)a1;
@end

@protocol MTLBinaryArchive
  // required instance
  - (char)addLibraryWithDescriptor:(id)a0 error:(id *)a1;
  - (char)addComputePipelineFunctionsWithDescriptor:(id)a0 error:(id *)a1;
  - (char)addFunctionWithDescriptor:(id)a0 library:(id)a1 error:(id *)a2;
  - (char)addMeshRenderPipelineFunctionsWithDescriptor:(id)a0 error:(id *)a1;
  - (char)addRenderPipelineFunctionsWithDescriptor:(id)a0 error:(id *)a1;
  - (char)addTileRenderPipelineFunctionsWithDescriptor:(id)a0 error:(id *)a1;
  - (id)device;
  - (id)label;
  - (char)serializeToURL:(id)a0 error:(id *)a1;
  - (void)setLabel:(id)a0;
@end

@protocol MTLBinaryArchiveSPI
  // required instance
  - (id)keys;
  - (unsigned long long)options;
  - (char)storeComputePipelineDescriptor:(id)a0;
  - (char)addComputePipelineFunctionsWithDescriptor:(id)a0 options:(unsigned long long)a1 error:(id *)a2;
  - (char)addMeshRenderPipelineFunctionsWithDescriptor:(id)a0 options:(unsigned long long)a1 error:(id *)a2;
  - (char)addRenderPipelineFunctionsWithDescriptor:(id)a0 options:(unsigned long long)a1 error:(id *)a2;
  - (char)addTileRenderPipelineFunctionsWithDescriptor:(id)a0 options:(unsigned long long)a1 error:(id *)a2;
  - (id)archiveFunctionIds;
  - (char)enumerateArchivesFromBackingFile:(id /* block */)a0;
  - (char)enumerateArchivesFromPipelineCollection:(id /* block */)a0;
  - (id)formattedDescription:(unsigned long long)a0;
  - (void *)pipelineCollection;
  - (char)recompileToArchiveWithURL:(id)a0 error:(id *)a1;
  - (char)serializeToURL:(id)a0 options:(unsigned long long)a1 error:(id *)a2;
  - (char)storeMeshRenderPipelineDescriptor:(id)a0;
  - (char)storeRenderPipelineDescriptor:(id)a0;
  - (char)storeTileRenderPipelineDescriptor:(id)a0;
@end

@protocol MTLBinding
  // required instance
  - (id)name;
  - (long long)type;
  - (unsigned long long)access;
  - (unsigned long long)index;
  - (char)isArgument;
  - (char)isUsed;
@end

@protocol MTLBuffer
  // required instance
  - (unsigned long long)length;
  - (void)didModifyRange:(_NSRange)a0;
  - (void)addDebugMarker:(id)a0 range:(_NSRange)a1;
  - (void *)contents;
  - (unsigned long long)gpuAddress;
  - (id)newRemoteBufferViewForDevice:(id)a0;
  - (id)newTextureWithDescriptor:(id)a0 offset:(unsigned long long)a1 bytesPerRow:(unsigned long long)a2;
  - (id)remoteStorageBuffer;
  - (void)removeAllDebugMarkers;
@end

@protocol MTLBufferBinding
  // required instance
  - (unsigned long long)bufferAlignment;
  - (unsigned long long)bufferDataSize;
  - (id)bufferStructType;
  - (unsigned long long)bufferDataType;
  - (id)bufferPointerType;
@end

@protocol MTLCaptureScope
  // required instance
  - (id)commandQueue;
  - (id)device;
  - (id)label;
  - (void)setLabel:(id)a0;
  - (void)beginScope;
  - (void)endScope;
@end

@protocol MTLCommandBuffer
  // required instance
  - (id)error;
  - (double)GPUStartTime;
  - (void)enqueue;
  - (double)kernelStartTime;
  - (void)pushDebugGroup:(id)a0;
  - (double)GPUEndTime;
  - (id)accelerationStructureCommandEncoder;
  - (id)accelerationStructureCommandEncoderWithDescriptor:(id)a0;
  - (void)addCompletedHandler:(id /* block */)a0;
  - (void)addScheduledHandler:(id /* block */)a0;
  - (id)blitCommandEncoder;
  - (id)blitCommandEncoderWithDescriptor:(id)a0;
  - (id)commandQueue;
  - (void)commit;
  - (id)computeCommandEncoder;
  - (id)computeCommandEncoderWithDescriptor:(id)a0;
  - (id)computeCommandEncoderWithDispatchType:(unsigned long long)a0;
  - (id)device;
  - (void)encodeSignalEvent:(id)a0 value:(unsigned long long)a1;
  - (void)encodeWaitForEvent:(id)a0 value:(unsigned long long)a1;
  - (unsigned long long)errorOptions;
  - (double)kernelEndTime;
  - (id)label;
  - (id)logs;
  - (id)parallelRenderCommandEncoderWithDescriptor:(id)a0;
  - (void)popDebugGroup;
  - (void)presentDrawable:(id)a0;
  - (void)presentDrawable:(id)a0 afterMinimumDuration:(double)a1;
  - (void)presentDrawable:(id)a0 atTime:(double)a1;
  - (id)renderCommandEncoderWithDescriptor:(id)a0;
  - (id)resourceStateCommandEncoder;
  - (id)resourceStateCommandEncoderWithDescriptor:(id)a0;
  - (char)retainedReferences;
  - (void)setLabel:(id)a0;
  - (unsigned long long)status;
  - (void)useResidencySet:(id)a0;
  - (void)useResidencySets:(const id *)a0 count:(unsigned long long)a1;
  - (void)waitUntilCompleted;
  - (void)waitUntilScheduled;
@end

@protocol MTLCommandBufferEncoderInfo
  // required instance
  - (id)label;
  - (id)debugSignposts;
  - (long long)errorState;
@end

@protocol MTLCommandEncoder
  // required instance
  - (void)pushDebugGroup:(id)a0;
  - (id)device;
  - (void)endEncoding;
  - (void)insertDebugSignpost:(id)a0;
  - (id)label;
  - (void)popDebugGroup;
  - (void)setLabel:(id)a0;
@end

@protocol MTLCommandEncoderSPI
  // required instance
  - (id)endEncodingAndRetrieveProgramAddressTable;
@end

@protocol MTLComputePipelineState
  // required instance
  - (id)device;
  - (id)functionHandleWithFunction:(id)a0;
  - (MTLResourceID)gpuResourceID;
  - (unsigned long long)imageblockMemoryLengthForDimensions:(?)a0;
  - (id)label;
  - (unsigned long long)maxTotalThreadsPerThreadgroup;
  - (id)newComputePipelineStateWithAdditionalBinaryFunctions:(id)a0 error:(id *)a1;
  - (id)newIntersectionFunctionTableWithDescriptor:(id)a0;
  - (id)newVisibleFunctionTableWithDescriptor:(id)a0;
  - (long long)shaderValidation;
  - (unsigned long long)staticThreadgroupMemoryLength;
  - (char)supportIndirectCommandBuffers;
  - (unsigned long long)threadExecutionWidth;
@end

@protocol MTLCounter
  // required instance
  - (id)name;
@end

@protocol MTLCounterSet
  // required instance
  - (id)name;
  - (id)counters;
@end

@protocol MTLDebugCommandEncoder
  // required instance
  - (void)IOLogBytes:(const char *)a0 length:(unsigned long long)a1;
  - (void)IOLog:(id)a0;
  - (void)kprintf:(id)a0;
  - (void)kprintfBytes:(const char *)a0 length:(unsigned long long)a1;
@end

@protocol MTLDepthStencilState
  // required instance
  - (id)device;
  - (id)label;
@end

@protocol MTLDepthStencilStateSPI
  // required instance
  - (char)readsDepth;
  - (char)readsStencil;
  - (char)writesDepth;
  - (char)writesStencil;
@end

@protocol MTLDevice
  // required instance
  - (id)name;
  - (unsigned long long)maxBufferLength;
  - (id)newCommandQueue;
  - (id)newIndirectCommandBufferWithDescriptor:(id)a0 maxCommandCount:(unsigned long long)a1 options:(unsigned long long)a2;
  - (void)newRenderPipelineStateWithDescriptor:(id)a0 options:(unsigned long long)a1 completionHandler:(id /* block */)a2;
  - (char)supportsFamily:(long long)a0;
  - (unsigned long long)maxTransferRate;
  - (id)newComputePipelineStateWithDescriptor:(id)a0 options:(unsigned long long)a1 reflection:(id *)a2 error:(id *)a3;
  - (id)newDynamicLibraryWithURL:(id)a0 error:(id *)a1;
  - (id)newSharedTextureWithDescriptor:(id)a0;
  - (?)accelerationStructureSizesWithDescriptor:(id)a0;
  - (id)architecture;
  - (char)areBarycentricCoordsSupported;
  - (char)areProgrammableSamplePositionsSupported;
  - (char)areRasterOrderGroupsSupported;
  - (unsigned long long)argumentBuffersSupport;
  - (id)counterSets;
  - (unsigned long long)currentAllocatedSize;
  - (void)getDefaultSamplePositions:(? *)a0 count:(unsigned long long)a1;
  - (char)hasUnifiedMemory;
  - (?)heapAccelerationStructureSizeAndAlignWithDescriptor:(id)a0;
  - (?)heapAccelerationStructureSizeAndAlignWithSize:(unsigned long long)a0;
  - (?)heapBufferSizeAndAlignWithLength:(unsigned long long)a0 options:(unsigned long long)a1;
  - (?)heapTextureSizeAndAlignWithDescriptor:(id)a0;
  - (char)isDepth24Stencil8PixelFormatSupported;
  - (char)isHeadless;
  - (char)isLowPower;
  - (char)isRemovable;
  - (unsigned long long)location;
  - (unsigned long long)locationNumber;
  - (unsigned long long)maxArgumentBufferSamplerCount;
  - (unsigned long long)maxThreadgroupMemoryLength;
  - (?)maxThreadsPerThreadgroup;
  - (unsigned long long)maximumConcurrentCompilationTaskCount;
  - (unsigned long long)minimumLinearTextureAlignmentForPixelFormat:(unsigned long long)a0;
  - (unsigned long long)minimumTextureBufferAlignmentForPixelFormat:(unsigned long long)a0;
  - (id)newAccelerationStructureWithDescriptor:(id)a0;
  - (id)newAccelerationStructureWithSize:(unsigned long long)a0;
  - (id)newArgumentEncoderWithArguments:(id)a0;
  - (id)newArgumentEncoderWithBufferBinding:(id)a0;
  - (id)newBinaryArchiveWithDescriptor:(id)a0 error:(id *)a1;
  - (id)newBufferWithBytes:(const void *)a0 length:(unsigned long long)a1 options:(unsigned long long)a2;
  - (id)newBufferWithBytesNoCopy:(void *)a0 length:(unsigned long long)a1 options:(unsigned long long)a2 deallocator:(id /* block */)a3;
  - (id)newBufferWithLength:(unsigned long long)a0 options:(unsigned long long)a1;
  - (id)newCommandQueueWithDescriptor:(id)a0;
  - (id)newCommandQueueWithMaxCommandBufferCount:(unsigned long long)a0;
  - (void)newComputePipelineStateWithDescriptor:(id)a0 options:(unsigned long long)a1 completionHandler:(id /* block */)a2;
  - (void)newComputePipelineStateWithFunction:(id)a0 completionHandler:(id /* block */)a1;
  - (id)newComputePipelineStateWithFunction:(id)a0 error:(id *)a1;
  - (void)newComputePipelineStateWithFunction:(id)a0 options:(unsigned long long)a1 completionHandler:(id /* block */)a2;
  - (id)newComputePipelineStateWithFunction:(id)a0 options:(unsigned long long)a1 reflection:(id *)a2 error:(id *)a3;
  - (id)newCounterSampleBufferWithDescriptor:(id)a0 error:(id *)a1;
  - (id)newDefaultLibrary;
  - (id)newDefaultLibraryWithBundle:(id)a0 error:(id *)a1;
  - (id)newDepthStencilStateWithDescriptor:(id)a0;
  - (id)newDynamicLibrary:(id)a0 error:(id *)a1;
  - (id)newEvent;
  - (id)newFence;
  - (id)newHeapWithDescriptor:(id)a0;
  - (id)newIOCommandQueueWithDescriptor:(id)a0 error:(id *)a1;
  - (id)newIOFileHandleWithURL:(id)a0 compressionMethod:(long long)a1 error:(id *)a2;
  - (id)newIOFileHandleWithURL:(id)a0 error:(id *)a1;
  - (id)newIOHandleWithURL:(id)a0 compressionMethod:(long long)a1 error:(id *)a2;
  - (id)newIOHandleWithURL:(id)a0 error:(id *)a1;
  - (id)newLibraryWithData:(id)a0 error:(id *)a1;
  - (id)newLibraryWithFile:(id)a0 error:(id *)a1;
  - (void)newLibraryWithSource:(id)a0 options:(id)a1 completionHandler:(id /* block */)a2;
  - (id)newLibraryWithSource:(id)a0 options:(id)a1 error:(id *)a2;
  - (void)newLibraryWithStitchedDescriptor:(id)a0 completionHandler:(id /* block */)a1;
  - (id)newLibraryWithStitchedDescriptor:(id)a0 error:(id *)a1;
  - (id)newLibraryWithURL:(id)a0 error:(id *)a1;
  - (id)newLogStateWithDescriptor:(id)a0 error:(id *)a1;
  - (id)newRasterizationRateMapWithDescriptor:(id)a0;
  - (void)newRenderPipelineStateWithDescriptor:(id)a0 completionHandler:(id /* block */)a1;
  - (id)newRenderPipelineStateWithDescriptor:(id)a0 error:(id *)a1;
  - (id)newRenderPipelineStateWithDescriptor:(id)a0 options:(unsigned long long)a1 reflection:(id *)a2 error:(id *)a3;
  - (void)newRenderPipelineStateWithMeshDescriptor:(id)a0 options:(unsigned long long)a1 completionHandler:(id /* block */)a2;
  - (id)newRenderPipelineStateWithMeshDescriptor:(id)a0 options:(unsigned long long)a1 reflection:(id *)a2 error:(id *)a3;
  - (void)newRenderPipelineStateWithTileDescriptor:(id)a0 options:(unsigned long long)a1 completionHandler:(id /* block */)a2;
  - (id)newRenderPipelineStateWithTileDescriptor:(id)a0 options:(unsigned long long)a1 reflection:(id *)a2 error:(id *)a3;
  - (id)newResidencySetWithDescriptor:(id)a0 error:(id *)a1;
  - (id)newSamplerStateWithDescriptor:(id)a0;
  - (id)newSharedEvent;
  - (id)newSharedEventWithHandle:(id)a0;
  - (id)newSharedTextureWithHandle:(id)a0;
  - (id)newTextureWithDescriptor:(id)a0;
  - (id)newTextureWithDescriptor:(id)a0 iosurface:(__IOSurface *)a1 plane:(unsigned long long)a2;
  - (unsigned int)peerCount;
  - (unsigned long long)peerGroupID;
  - (unsigned int)peerIndex;
  - (unsigned long long)readWriteTextureSupport;
  - (unsigned long long)recommendedMaxWorkingSetSize;
  - (unsigned long long)registryID;
  - (void)sampleTimestamps:(unsigned long long *)a0 gpuTimestamp:(unsigned long long *)a1;
  - (void)setShouldMaximizeConcurrentCompilation:(char)a0;
  - (char)shouldMaximizeConcurrentCompilation;
  - (unsigned long long)sparseTileSizeInBytes;
  - (unsigned long long)sparseTileSizeInBytesForSparsePageSize:(long long)a0;
  - (?)sparseTileSizeWithTextureType:(unsigned long long)a0 pixelFormat:(unsigned long long)a1 sampleCount:(unsigned long long)a2;
  - (?)sparseTileSizeWithTextureType:(unsigned long long)a0 pixelFormat:(unsigned long long)a1 sampleCount:(unsigned long long)a2 sparsePageSize:(long long)a3;
  - (char)supports32BitFloatFiltering;
  - (char)supports32BitMSAA;
  - (char)supportsBCTextureCompression;
  - (char)supportsCounterSampling:(unsigned long long)a0;
  - (char)supportsDynamicLibraries;
  - (char)supportsFeatureSet:(unsigned long long)a0;
  - (char)supportsFunctionPointers;
  - (char)supportsFunctionPointersFromRender;
  - (char)supportsPrimitiveMotionBlur;
  - (char)supportsPullModelInterpolation;
  - (char)supportsQueryTextureLOD;
  - (char)supportsRasterizationRateMapWithLayerCount:(unsigned long long)a0;
  - (char)supportsRaytracing;
  - (char)supportsRaytracingFromRender;
  - (char)supportsRenderDynamicLibraries;
  - (char)supportsShaderBarycentricCoordinates;
  - (char)supportsTextureSampleCount:(unsigned long long)a0;
  - (char)supportsVertexAmplificationCount:(unsigned long long)a0;
@end

@protocol MTLDeviceSPI
  // required instance
  - (id)vendorName;
  - (id)GPUBVHBuilder;
  - (char)isBCTextureCompressionSupported;
  - (unsigned long long)maxTileSamplers;
  - (unsigned long long)minConstantBufferAlignmentBytes;
  - (id)newDynamicLibraryFromURL:(id)a0 error:(id *)a1;
  - (char)supportsBGR10A2;
  - (char)supportsInvariantVertexPosition;
  - (char)supportsMemorylessRenderTargets;
  - (char)supportsStreamingCodecSignaling;
  - (char)supportsViewportAndScissorArray;
  - (unsigned int)acceleratorPort;
  - (long long)defaultTextureWriteRoundingMode;
  - (unsigned long long)maxInterpolants;
  - (unsigned long long)maxTileTextures;
  - (id)newDynamicLibraryWithURL:(id)a0 error:(id *)a1;
  - (char)supportsBufferWithAddressRanges;
  - (char)supportsIndirectDrawAndDispatch;
  - (char)supportsLargeFramebufferConfigs;
  - (char)supportsTextureOutOfBoundsReads;
  - (char)supportsWritableArrayOfTextures;
  - (id)_deviceWrapper;
  - (char)_registerInterestNotification;
  - (void)_removeRequested;
  - (void)_setDeviceWrapper:(id)a0;
  - (void)_wasRemoved;
  - (void)allowLibrariesFromOtherPlatforms;
  - (char)areGPUAssertionsEnabled;
  - (char)areWritableHeapsEnabled;
  - (unsigned long long)bufferRobustnessSupport;
  - (unsigned long long)commandBufferErrorOptions;
  - (unsigned long long)commandQueueLimit;
  - (void)compilerPropagatesThreadPriority:(bool)a0;
  - (unsigned long long)currentCommandQueueCount;
  - (long long)currentPerformanceState;
  - (unsigned long long)dedicatedMemorySize;
  - (void)deserializeInstanceAccelerationStructure:(id)a0 fromBytes:(const void *)a1 primitiveAccelerationStructures:(id)a2 withDescriptor:(id)a3;
  - (id)deserializeInstanceAccelerationStructureFromBytes:(void *)a0 primitiveAccelerationStructures:(id)a1 withDescriptor:(id)a2;
  - (void)deserializePrimitiveAccelerationStructure:(id)a0 fromBytes:(const void *)a1 withDescriptor:(id)a2;
  - (id)deserializePrimitiveAccelerationStructureFromBytes:(void *)a0 withDescriptor:(id)a1;
  - (unsigned long long)deviceCreationFlags;
  - (unsigned long long)deviceLinearReadOnlyTextureAlignmentBytes;
  - (unsigned long long)deviceLinearTextureAlignmentBytes;
  - (char)deviceOrFeatureProfileSupportsFeatureSet:(unsigned long long)a0;
  - (char)deviceSupportsFeatureSet:(unsigned long long)a0;
  - (unsigned long long)doubleFPConfig;
  - (id)familyName;
  - (unsigned long long)featureProfile;
  - (MTLCompilerConnectionManager *)getCompilerConnectionManager:(int)a0;
  - (id)getMostCompatibleArchitecture:(id)a0;
  - (unsigned long long)halfFPConfig;
  - (IndirectArgumentBufferCapabilities)indirectArgumentBufferCapabilities;
  - (unsigned long long)iosurfaceReadOnlyTextureAlignmentBytes;
  - (unsigned long long)iosurfaceTextureAlignmentBytes;
  - (char)isAnisoSampleFixSupported;
  - (char)isCompatibleWithAccelerationStructure:(?)a0;
  - (char)isFixedLinePointFillDepthGradientSupported;
  - (char)isFloat32FilteringSupported;
  - (char)isLargeMRTSupported;
  - (char)isMagicMipmapSupported;
  - (char)isMsaa32bSupported;
  - (char)isPlacementHeapSupported;
  - (char)isRTZRoundingSupported;
  - (char)isVendorSliceCompatibleWithDeploymentTarget:(unsigned int)a0 platform:(unsigned int)a1 sdkVersion:(unsigned int)a2 compilerPluginVersion:(unsigned int)a3;
  - (unsigned long long)latestSupportedGenericBVHVersion;
  - (?)libraryCacheStats;
  - (const ? *)limits;
  - (unsigned long long)linearTextureAlignmentBytes;
  - (unsigned long long)linearTextureArrayAlignmentBytes;
  - (unsigned long long)linearTextureArrayAlignmentSlice;
  - (id)loadDynamicLibrariesForComputeDescriptor:(id)a0 error:(id *)a1;
  - (id)loadDynamicLibrariesForComputeDescriptor:(id)a0 options:(unsigned long long)a1 error:(id *)a2;
  - (id)loadDynamicLibrariesForFunction:(id)a0 insertLibraries:(id)a1 error:(id *)a2;
  - (id)loadDynamicLibrariesForFunction:(id)a0 insertLibraries:(id)a1 options:(unsigned long long)a2 error:(id *)a3;
  - (unsigned long long)maxAccelerationStructureLevels;
  - (unsigned long long)maxAccelerationStructureTraversalDepth;
  - (unsigned long long)maxColorAttachments;
  - (unsigned long long)maxComputeAttributes;
  - (unsigned long long)maxComputeBuffers;
  - (unsigned long long)maxComputeInlineDataSize;
  - (unsigned long long)maxComputeLocalMemorySizes;
  - (unsigned long long)maxComputeSamplers;
  - (unsigned long long)maxComputeTextures;
  - (unsigned long long)maxComputeThreadgroupMemory;
  - (unsigned long long)maxComputeThreadgroupMemoryAlignmentBytes;
  - (unsigned long long)maxConcurrentExecutingCompilationTasks;
  - (unsigned long long)maxConstantBufferArguments;
  - (unsigned long long)maxCustomSamplePositions;
  - (unsigned long long)maxFenceInstances;
  - (unsigned long long)maxFragmentBuffers;
  - (unsigned long long)maxFragmentInlineDataSize;
  - (unsigned long long)maxFragmentSamplers;
  - (unsigned long long)maxFragmentTextures;
  - (unsigned long long)maxFramebufferStorageBits;
  - (unsigned long long)maxFunctionConstantIndices;
  - (unsigned long long)maxIOCommandsInFlight;
  - (unsigned long long)maxIndirectBuffers;
  - (unsigned long long)maxIndirectSamplers;
  - (unsigned long long)maxIndirectSamplersPerDevice;
  - (unsigned long long)maxIndirectTextures;
  - (unsigned long long)maxInterpolatedComponents;
  - (float)maxLineWidth;
  - (float)maxPointSize;
  - (unsigned long long)maxPredicatedNestingDepth;
  - (unsigned long long)maxRasterizationRateLayerCount;
  - (unsigned long long)maxTessellationFactor;
  - (unsigned long long)maxTextureBufferWidth;
  - (unsigned long long)maxTextureDepth3D;
  - (unsigned long long)maxTextureDimensionCube;
  - (unsigned long long)maxTextureHeight2D;
  - (unsigned long long)maxTextureHeight3D;
  - (unsigned long long)maxTextureLayers;
  - (unsigned long long)maxTextureWidth1D;
  - (unsigned long long)maxTextureWidth2D;
  - (unsigned long long)maxTextureWidth3D;
  - (unsigned long long)maxTileBuffers;
  - (unsigned long long)maxTileInlineDataSize;
  - (unsigned long long)maxTotalComputeThreadsPerThreadgroup;
  - (unsigned long long)maxVertexAmplificationCount;
  - (unsigned long long)maxVertexAmplificationFactor;
  - (unsigned long long)maxVertexAttributes;
  - (unsigned long long)maxVertexBuffers;
  - (unsigned long long)maxVertexInlineDataSize;
  - (unsigned long long)maxVertexSamplers;
  - (unsigned long long)maxVertexTextures;
  - (unsigned long long)maxViewportCount;
  - (unsigned long long)maxVisibilityQueryOffset;
  - (char)metalAssertionsEnabled;
  - (unsigned long long)minBufferNoCopyAlignmentBytes;
  - (unsigned long long)minLinearTextureAlignmentForPixelFormat:(unsigned long long)a0;
  - (unsigned long long)minLinearTextureBaseAddressAlignmentForDescriptor:(id)a0;
  - (unsigned long long)minLinearTexturePitchAlignmentForDescriptor:(id)a0 mustMatchExactly:(unsigned long long *)a1;
  - (unsigned long long)minTilePixels;
  - (id)motionEstimatorCapabilities;
  - (id)newAccelerationStructureWithBuffer:(id)a0 offset:(unsigned long long)a1;
  - (id)newAccelerationStructureWithBuffer:(id)a0 offset:(unsigned long long)a1 resourceIndex:(unsigned long long)a2;
  - (id)newAccelerationStructureWithSize:(unsigned long long)a0 resourceIndex:(unsigned long long)a1;
  - (id)newAccelerationStructureWithSize:(unsigned long long)a0 withDescriptor:(id)a1;
  - (id)newArgumentEncoderWithLayout:(id)a0;
  - (id)newBinaryArchiveWithDescriptor:(id)a0 error:(id *)a1;
  - (id)newBinaryLibraryWithOptions:(unsigned long long)a0 url:(id)a1 error:(id *)a2;
  - (id)newCommandQueueWithDescriptor:(id)a0;
  - (id)newDynamicLibrary:(id)a0 computeDescriptor:(id)a1 error:(id *)a2;
  - (id)newDynamicLibrary:(id)a0 error:(id *)a1;
  - (id)newDynamicLibraryWithDescriptor:(id)a0 error:(id *)a1;
  - (id)newDynamicLibraryWithURL:(id)a0 options:(unsigned long long)a1 error:(id *)a2;
  - (id)newEventWithOptions:(long long)a0;
  - (id)newIndirectArgumentBufferLayoutWithStructType:(id)a0;
  - (id)newIndirectCommandBufferWithDescriptor:(id)a0 maxCount:(unsigned long long)a1 options:(unsigned long long)a2;
  - (id)newIndirectComputeCommandEncoderWithBuffer:(id)a0;
  - (id)newIndirectRenderCommandEncoderWithBuffer:(id)a0;
  - (id)newIntersectionFunctionTableWithDescriptor:(id)a0;
  - (id)newPerformanceStateAssertion:(long long)a0 error:(id *)a1;
  - (void)newPrecompiledComputePipelineStateWithDescriptor:(id)a0 options:(unsigned long long)a1 pipelineCache:(id)a2 completionHandler:(id /* block */)a3;
  - (void)newPrecompiledRenderPipelineStateWithDescriptor:(id)a0 options:(unsigned long long)a1 pipelineCache:(id)a2 completionHandler:(id /* block */)a3;
  - (id)newProfileWithExecutionSize:(unsigned long long)a0;
  - (id)newRasterizationRateMapWithDescriptor:(id)a0;
  - (void)newRenderPipelineStateWithMeshDescriptor:(id)a0 completionHandler:(id /* block */)a1;
  - (id)newRenderPipelineStateWithMeshDescriptor:(id)a0 error:(id *)a1;
  - (void)newRenderPipelineStateWithMeshDescriptor:(id)a0 options:(unsigned long long)a1 completionHandler:(id /* block */)a2;
  - (id)newRenderPipelineStateWithMeshDescriptor:(id)a0 options:(unsigned long long)a1 reflection:(id *)a2 error:(id *)a3;
  - (id)newSharedEventWithMachPort:(unsigned int)a0;
  - (id)newSharedEventWithOptions:(long long)a0;
  - (id)newTextureWithDescriptor:(id)a0 iosurface:(__IOSurface *)a1 plane:(unsigned long long)a2;
  - (id)newTextureWithDescriptor:(id)a0 iosurface:(__IOSurface *)a1 plane:(unsigned long long)a2 slice:(unsigned long long)a3;
  - (id)newTextureWithSurface:(unsigned long long)a0 buffer:(unsigned long long)a1;
  - (id)newTiledTextureWithBytesNoCopy:(void *)a0 length:(unsigned long long)a1 deallocator:(id /* block */)a2 descriptor:(id)a3 offset:(unsigned long long)a4 bytesPerRow:(unsigned long long)a5;
  - (id)newTiledTextureWithBytesNoCopy:(void *)a0 length:(unsigned long long)a1 descriptor:(id)a2 offset:(unsigned long long)a3 bytesPerRow:(unsigned long long)a4;
  - (id)newVisibleFunctionTableWithDescriptor:(id)a0;
  - (?)pipelineCacheStats;
  - (id)pluginData;
  - (id)productName;
  - (unsigned long long)requiredLinearTextureBytesPerRowForDescriptor:(id)a0;
  - (char)requiresBFloat16Emulation;
  - (char)requiresMeshShaderEmulation;
  - (char)requiresRaytracingEmulation;
  - (unsigned long long)samplerReductionModeSupport;
  - (void)setCommandBufferErrorOptions:(unsigned long long)a0;
  - (char)setCompilerProcessesCount:(int)a0;
  - (void)setGPUAssertionsEnabled:(char)a0;
  - (void)setMetalAssertionsEnabled:(char)a0;
  - (void)setPluginData:(id)a0;
  - (void)setWritableHeapsEnabled:(char)a0;
  - (unsigned long long)sharedMemorySize;
  - (unsigned long long)singleFPConfig;
  - (char)supportPriorityBand;
  - (char)supports2DLinearTexArraySPI;
  - (char)supports32BitFloatFiltering;
  - (char)supports32BitMSAA;
  - (char)supports32bpcMSAATextures;
  - (char)supports3DASTCTextures;
  - (char)supports3DBCTextures;
  - (char)supportsASTCHDRTextureCompression;
  - (char)supportsASTCTextureCompression;
  - (char)supportsAlphaYUVFormats;
  - (char)supportsAnisoSampleFix;
  - (char)supportsArgumentBuffers;
  - (char)supportsArgumentBuffersTier2;
  - (char)supportsArrayOfSamplers;
  - (char)supportsArrayOfTextures;
  - (char)supportsAtomicFloat;
  - (char)supportsAtomicUlongVoidMinMax;
  - (char)supportsBCTextureCompression;
  - (char)supportsBaseVertexInstanceDrawing;
  - (char)supportsBfloat16Buffers;
  - (char)supportsBfloat16Format;
  - (char)supportsBinaryArchives;
  - (char)supportsBinaryLibraries;
  - (char)supportsBlackOrWhiteSamplerBorderColors;
  - (char)supportsBufferBoundsChecking;
  - (char)supportsBufferPrefetchStatistics;
  - (char)supportsBufferWithIOSurface;
  - (char)supportsBufferlessClientStorageTexture;
  - (char)supportsCMPIndirectCommandBuffers;
  - (char)supportsColorSpaceConversionMatrixSelection;
  - (char)supportsCombinedMSAAStoreAndResolveAction;
  - (char)supportsCommandBufferJump;
  - (char)supportsCompressedTextureViewSPI;
  - (char)supportsComputeCompressedTextureWrite;
  - (char)supportsComputeMemoryBarrier;
  - (char)supportsConcurrentComputeDispatch;
  - (char)supportsConditionalLoadStore;
  - (char)supportsCountingOcclusionQuery;
  - (char)supportsCustomBorderColor;
  - (char)supportsDeadlineProfile;
  - (char)supportsDepthClipMode;
  - (char)supportsDepthClipModeClampExtended;
  - (char)supportsDeviceCoherency;
  - (char)supportsDevicePartitioning;
  - (char)supportsDynamicAttributeStride;
  - (char)supportsDynamicControlPointCount;
  - (char)supportsDynamicLibraries;
  - (char)supportsExplicitVisibilityGroups;
  - (char)supportsExtendedSamplerLODBiasRange;
  - (char)supportsExtendedVertexFormats;
  - (char)supportsExtendedXR10Formats;
  - (char)supportsExtendedYUVFormats;
  - (char)supportsFP32TessFactors;
  - (char)supportsFastMathInfNaNPropagation;
  - (char)supportsFillTexture;
  - (char)supportsFixedLinePointFillDepthGradient;
  - (char)supportsFloat16BCubicFiltering;
  - (char)supportsFloat16InfNanFiltering;
  - (char)supportsForceSeamsOnCubemaps;
  - (char)supportsForkJoin;
  - (char)supportsFragmentBufferWrites;
  - (char)supportsFragmentOnlyEncoders;
  - (char)supportsFunctionPointers;
  - (char)supportsFunctionPointersFromMesh;
  - (char)supportsFunctionPointersFromRender;
  - (char)supportsGFXIndirectCommandBuffers;
  - (char)supportsGPUStatistics;
  - (char)supportsGlobalVariableBindingInDylibs;
  - (char)supportsGlobalVariableBindings;
  - (char)supportsGlobalVariableRelocation;
  - (char)supportsGlobalVariableRelocationCompute;
  - (char)supportsGlobalVariableRelocationRender;
  - (char)supportsHeapAccelerationStructureAllocation;
  - (char)supportsHeapWithAddressRanges;
  - (char)supportsIABHashForTools;
  - (char)supportsImageBlockSampleCoverageControl;
  - (char)supportsImageBlocks;
  - (char)supportsIndirectStageInRegion;
  - (char)supportsIndirectTessellation;
  - (char)supportsIndirectTextures;
  - (char)supportsIndirectWritableTextures;
  - (char)supportsInt64;
  - (char)supportsInterchangeTiled;
  - (char)supportsLateEvalEvent;
  - (char)supportsLayeredRendering;
  - (char)supportsLimitedYUVFormats;
  - (char)supportsLinearTexture2DArray;
  - (char)supportsLinearTextureFromSharedBuffer;
  - (char)supportsLossyCompression;
  - (char)supportsMSAADepthResolve;
  - (char)supportsMSAADepthResolveFilter;
  - (char)supportsMSAAStencilResolve;
  - (char)supportsMSAAStencilResolveFilter;
  - (char)supportsMemoryOrderAtomics;
  - (char)supportsMeshRenderDynamicLibraries;
  - (char)supportsMeshShaders;
  - (char)supportsMeshShadersInICB;
  - (char)supportsMipLevelsSmallerThanBlockSize;
  - (char)supportsMirrorClampToEdgeSamplerMode;
  - (char)supportsMutableTier1ArgumentBuffers;
  - (char)supportsNativeHardwareFP16;
  - (char)supportsNonPrivateDepthStencilTextures;
  - (char)supportsNonPrivateMSAATextures;
  - (char)supportsNonSquareTileShaders;
  - (char)supportsNonUniformThreadgroupSize;
  - (char)supportsNonZeroTextureWriteLOD;
  - (char)supportsNorm16BCubicFiltering;
  - (char)supportsOpenCLTextureWriteSwizzles;
  - (char)supportsPacked32TextureBufferWrites;
  - (char)supportsPartialRenderMemoryBarrier;
  - (char)supportsPerPlaneCompression;
  - (char)supportsPerformanceStateAssertion;
  - (char)supportsPipelineLibraries;
  - (char)supportsPlacementHeaps;
  - (char)supportsPostDepthCoverage;
  - (char)supportsPrimitiveMotionBlur;
  - (char)supportsPrimitiveRestartOverride;
  - (char)supportsProgrammableBlending;
  - (char)supportsProgrammableSamplePositions;
  - (char)supportsPublicXR10Formats;
  - (char)supportsPullModelInterpolation;
  - (char)supportsQuadGroup;
  - (char)supportsQuadReduction;
  - (char)supportsQuadShufflesAndBroadcast;
  - (char)supportsQueryTextureLOD;
  - (char)supportsRGBA10A2Gamma;
  - (char)supportsRTZRounding;
  - (char)supportsRasterOrderGroups;
  - (char)supportsRasterOrderGroupsColorAttachment;
  - (char)supportsRasterizationRateMapWithLayerCount:(unsigned long long)a0;
  - (char)supportsRayTracingAccelerationStructureCPUDeserialization;
  - (char)supportsRayTracingBuffersFromTables;
  - (char)supportsRayTracingCurves;
  - (char)supportsRayTracingDirectIntersectionResultAccess;
  - (char)supportsRayTracingExtendedVertexFormats;
  - (char)supportsRayTracingGPUTableUpdateBuffers;
  - (char)supportsRayTracingICBs;
  - (char)supportsRayTracingIndirectInstanceAccelerationStructureBuild;
  - (char)supportsRayTracingMatrixLayout;
  - (char)supportsRayTracingMultiLevelInstancing;
  - (char)supportsRayTracingPerComponentMotionInterpolation;
  - (char)supportsRayTracingPerPrimitiveData;
  - (char)supportsRayTracingTraversalMetrics;
  - (char)supportsRaytracingFromRender;
  - (char)supportsReadWriteBufferArguments;
  - (char)supportsReadWriteTextureArguments;
  - (char)supportsReadWriteTextureArgumentsTier2;
  - (char)supportsReadWriteTextureCubeArguments;
  - (char)supportsRelaxedTextureViewRequirements;
  - (char)supportsRenderDynamicLibraries;
  - (char)supportsRenderMemoryBarrier;
  - (char)supportsRenderPassWithoutRenderTarget;
  - (char)supportsRenderTargetTextureRotation;
  - (char)supportsRenderTextureWrites;
  - (char)supportsRenderToLinearTextures;
  - (char)supportsResourceDetachBacking;
  - (char)supportsResourceHeaps;
  - (char)supportsSIMDGroup;
  - (char)supportsSIMDGroupMatrix;
  - (char)supportsSIMDReduction;
  - (char)supportsSIMDShuffleAndFill;
  - (char)supportsSIMDShufflesAndBroadcast;
  - (char)supportsSRGBwrites;
  - (char)supportsSampleCount:(unsigned long long)a0;
  - (char)supportsSamplerAddressModeClampToHalfBorder;
  - (char)supportsSamplerCompareFunction;
  - (char)supportsSamplerReductionMode;
  - (char)supportsSeparateDepthStencil;
  - (char)supportsSeparateVisibilityAndShadingRate;
  - (char)supportsSetThreadgroupPackingDisabled;
  - (char)supportsShaderBarycentricCoordinates;
  - (char)supportsShaderLODAverage;
  - (char)supportsShaderMinLODClamp;
  - (char)supportsSharedFunctionTables;
  - (char)supportsSharedStorageHeapResources;
  - (char)supportsSharedStorageTextures;
  - (char)supportsSharedTextureHandles;
  - (char)supportsSparseDepthAttachments;
  - (char)supportsSparseHeaps;
  - (char)supportsSparseTextures;
  - (char)supportsStackOverflowErrorCode;
  - (char)supportsStatefulDynamicLibraries;
  - (char)supportsStencilFeedback;
  - (char)supportsTLS;
  - (char)supportsTessellation;
  - (char)supportsTexture2DMultisampleArray;
  - (char)supportsTextureCubeArray;
  - (char)supportsTextureSwizzle;
  - (char)supportsTextureWriteRoundingMode:(long long)a0;
  - (char)supportsTileShaders;
  - (char)supportsUnalignedVertexFetch;
  - (char)supportsVariableRateRasterization;
  - (char)supportsVertexAmplification;
  - (char)supportsVirtualSubstreams;
  - (char)supportsYCBCRFormats;
  - (char)supportsYCBCRFormats12;
  - (char)supportsYCBCRFormatsPQ;
  - (char)supportsYCBCRFormatsXR;
  - (char)supportsYCBCRPackedFormats12;
  - (char)supportsYCBCRPackedFormatsPQ;
  - (char)supportsYCBCRPackedFormatsXR;
  - (id)targetDeviceArchitecture;
  - (const MTLTargetDeviceArch *)targetDeviceInfo;
  - (void)unloadShaderCaches;
  - (char)validateDynamicLibrary:(id)a0 state:(char)a1 error:(id *)a2;
  - (char)validateDynamicLibraryDescriptor:(id)a0 error:(id *)a1;
  - (char)validateDynamicLibraryURL:(id)a0 error:(id *)a1;
@end

@protocol MTLDrawable
  // required instance
  - (void)present;
  - (void)addPresentedHandler:(id /* block */)a0;
  - (unsigned long long)drawableID;
  - (void)presentAfterMinimumDuration:(double)a0;
  - (void)presentAtTime:(double)a0;
  - (double)presentedTime;
@end

@protocol MTLDrawableSPI
  // required instance
  - (unsigned long long)status;
  - (void)addPresentScheduledHandler:(id /* block */)a0;
@end

@protocol MTLDynamicLibrary
  // required instance
  - (id)device;
  - (id)installName;
  - (id)label;
  - (char)serializeToURL:(id)a0 error:(id *)a1;
  - (void)setLabel:(id)a0;
@end

@protocol MTLDynamicLibrarySPI
  // required instance
  - (id)libraryPath;
  - (id)importedSymbols;
  - (void)setRelocations:(id)a0;
  - (id)binaryData;
  - (id)debugInstrumentationData;
  - (id)exportedFunctions;
  - (id)exportedVariables;
  - (id)formattedDescription:(unsigned long long)a0;
  - (id)importedLibraries;
  // libraryUUID  (undecoded encoding 'r^{?=[32C]}16@0:8': ran out of encoding)
  - (id)reflectionData;
  - (id)relocations;
  - (char)serializeToURL:(id)a0 options:(unsigned long long)a1 error:(id *)a2;
  - (void)setDebugInstrumentationData:(id)a0;
  - (char)shaderValidationEnabled;
@end

@protocol MTLEvent
  // required instance
  - (id)device;
  - (id)label;
  - (void)setLabel:(id)a0;
@end

@protocol MTLEventSPI
  // required instance
  - (char)enableBarrier;
  - (void)setEnableBarrier:(char)a0;
  - (char)supportsRollback;
@end

@protocol MTLFence
  // required instance
  - (id)device;
  - (id)label;
  - (void)setLabel:(id)a0;
@end

@protocol MTLFenceSPI
@end

@protocol MTLFunction
  // required instance
  - (id)name;
  - (unsigned long long)options;
  - (id)device;
  - (id)functionConstantsDictionary;
  - (unsigned long long)functionType;
  - (id)label;
  - (id)newArgumentEncoderWithBufferIndex:(unsigned long long)a0;
  - (id)newArgumentEncoderWithBufferIndex:(unsigned long long)a0 reflection:(id *)a1;
  - (long long)patchControlPointCount;
  - (unsigned long long)patchType;
  - (void)setLabel:(id)a0;
  - (id)stageInputAttributes;
  - (id)vertexAttributes;
@end

@protocol MTLFunctionConstantSPI
  // required instance
  - (id)newIndexedConstantArray;
  - (id)newNamedConstantArray;
@end

@protocol MTLFunctionHandle
  // required instance
  - (id)name;
  - (id)device;
  - (unsigned long long)functionType;
@end

@protocol MTLFunctionHandleSPI
@end

@protocol MTLFunctionLogDebugLocation
  // required instance
  - (id)URL;
  - (id)functionName;
  - (unsigned long long)column;
  - (unsigned long long)line;
@end

@protocol MTLFunctionSPI
  // required instance
  - (id)arguments;
  - (id)importedSymbols;
  - (void)setRelocations:(id)a0;
  - (id)bindings;
  // bitCodeHash  (undecoded encoding 'r^{?=[32C]}16@0:8': ran out of encoding)
  - (id)bitcodeData;
  - (id)debugInstrumentationData;
  - (id)filePath;
  - (id)functionHandle;
  - (id)importedLibraries;
  - (long long)lineNumber;
  - (id)newArgumentEncoderWithBufferIndex:(unsigned long long)a0 pipelineLibrary:(id)a1;
  - (id)newArgumentEncoderWithBufferIndex:(unsigned long long)a0 reflection:(id *)a1 binaryArchives:(id)a2;
  - (id)newArgumentEncoderWithBufferIndex:(unsigned long long)a0 reflection:(id *)a1 pipelineLibrary:(id)a2;
  - (id)newFunctionWithPluginData:(id)a0 bitcodeType:(unsigned char)a1;
  - (id)reflectionWithOptions:(unsigned long long)a0;
  - (id)reflectionWithOptions:(unsigned long long)a0 binaryArchives:(id)a1;
  - (void)reflectionWithOptions:(unsigned long long)a0 completionHandler:(id /* block */)a1;
  - (id)reflectionWithOptions:(unsigned long long)a0 pipelineLibrary:(id)a1;
  - (id)relocations;
  - (unsigned long long)renderTargetArrayIndexType;
  - (id)returnType;
  - (id)unpackedFilePath;
@end

@protocol MTLFunctionStitchingAttribute
@end

@protocol MTLFunctionStitchingInputBuiltin
@end

@protocol MTLFunctionStitchingInputNodeSPI
  // required instance
  - (unsigned long long)bindIndex;
  - (id)initWithBindIndex:(unsigned long long)a0;
  - (void)setBindIndex:(unsigned long long)a0;
@end

@protocol MTLFunctionStitchingNode
@end

@protocol MTLIOCommandBuffer
  // required instance
  - (id)error;
  - (void)enqueue;
  - (void)pushDebugGroup:(id)a0;
  - (void)addBarrier;
  - (void)addCompletedHandler:(id /* block */)a0;
  - (void)commit;
  - (void)copyStatusToBuffer:(id)a0 offset:(unsigned long long)a1;
  - (id)label;
  - (void)loadBuffer:(id)a0 offset:(unsigned long long)a1 size:(unsigned long long)a2 sourceHandle:(id)a3 sourceHandleOffset:(unsigned long long)a4;
  - (void)loadBytes:(void *)a0 size:(unsigned long long)a1 sourceHandle:(id)a2 sourceHandleOffset:(unsigned long long)a3;
  - (void)loadTexture:(id)a0 slice:(unsigned long long)a1 level:(unsigned long long)a2 size:(?)a3 sourceBytesPerRow:(unsigned long long)a4 sourceBytesPerImage:(unsigned long long)a5 destinationOrigin:(?)a6 sourceHandle:(id)a7 sourceHandleOffset:(unsigned long long)a8;
  - (void)popDebugGroup;
  - (void)setLabel:(id)a0;
  - (void)signalEvent:(id)a0 value:(unsigned long long)a1;
  - (long long)status;
  - (void)tryCancel;
  - (void)waitForEvent:(id)a0 value:(unsigned long long)a1;
  - (void)waitUntilCompleted;
@end

@protocol MTLIOCommandBufferSPI
  // required instance
  - (void)barrier;
  - (void)encodeSignalEvent:(id)a0 value:(unsigned long long)a1;
  - (void)encodeWaitForEvent:(id)a0 value:(unsigned long long)a1;
  - (unsigned long long)globalTraceObjectID;
@end

@protocol MTLIOCommandQueue
  // required instance
  - (id)commandBuffer;
  - (id)commandBufferWithUnretainedReferences;
  - (void)enqueueBarrier;
  - (id)label;
  - (void)setLabel:(id)a0;
@end

@protocol MTLIOCommandQueueSPI
  // required instance
  - (void)barrier;
  - (id)device;
  - (unsigned long long)globalTraceObjectID;
@end

@protocol MTLIOFileHandle
  // required instance
  - (id)label;
  - (void)setLabel:(id)a0;
@end

@protocol MTLIOHandleSPI
  // required instance
  - (long long)decompress:(void *)a0 size:(unsigned long long)a1 offset:(unsigned long long)a2 stagingBuffer:(void *)a3 stagingBufferSize:(unsigned long long)a4;
  - (unsigned long long)getHandleOffset:(unsigned long long)a0 offset:(unsigned long long)a1;
  - (unsigned long long)globalTraceObjectID;
  - (long long)read:(void *)a0 size:(unsigned long long)a1 offset:(unsigned long long)a2 stagingBuffer:(void *)a3 stagingBufferSize:(unsigned long long)a4;
  - (long long)read:(void *)a0 size:(unsigned long long)a1 offset:(unsigned long long)a2 stagingBuffer:(void *)a3 stagingBufferSize:(unsigned long long)a4 needsDecompress:(char *)a5;
  - (void *)readIntoStagingBuffer:(unsigned long long)a0 offset:(unsigned long long)a1 stagingBuffer:(void *)a2 stagingBufferSize:(unsigned long long)a3;
  - (void *)readIntoStagingBuffer:(unsigned long long)a0 offset:(unsigned long long)a1 stagingBuffer:(void *)a2 stagingBufferSize:(unsigned long long)a3 needsDecompress:(char *)a4;
  - (unsigned long long)stagingBufferSize:(unsigned long long)a0 offset:(unsigned long long)a1;
@end

@protocol MTLIOScratchBuffer
  // required instance
  - (id)buffer;
@end

@protocol MTLIOScratchBufferAllocator
  // required instance
  - (id)newScratchBufferWithMinimumSize:(unsigned long long)a0;
@end

@protocol MTLIndirectComputeCommand
  // required instance
  - (void)setKernelBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)clearBarrier;
  - (void)concurrentDispatchThreadgroups:(?)a0 threadsPerThreadgroup:(?)a1;
  - (void)concurrentDispatchThreads:(?)a0 threadsPerThreadgroup:(?)a1;
  - (void)reset;
  - (void)setBarrier;
  - (void)setComputePipelineState:(id)a0;
  - (void)setImageblockWidth:(unsigned long long)a0 height:(unsigned long long)a1;
  - (void)setKernelBuffer:(id)a0 offset:(unsigned long long)a1 attributeStride:(unsigned long long)a2 atIndex:(unsigned long long)a3;
  - (void)setStageInRegion:(?)a0;
  - (void)setThreadgroupMemoryLength:(unsigned long long)a0 atIndex:(unsigned long long)a1;
@end

@protocol MTLIndirectComputeCommandSPI
  // required instance
  - (id)dispatchThreadgroupsArguments;
  - (id)dispatchThreadsArguments;
  - (unsigned long long)getCommandType;
  - (id)getImageBlockSize;
  - (unsigned long long)getKernelAttributeStrideAtIndex:(unsigned long long)a0;
  - (unsigned long long)getKernelBufferAddressAtIndex:(unsigned long long)a0;
  - (void *)getKernelBufferAtIndex:(unsigned long long)a0;
  - (unsigned long long)getOptimizedStatus;
  - (unsigned long long)getPipelineStateUniqueIdentifier;
  - (?)getStageInRegion;
  - (unsigned long long)getThreadgroupMemoryLengthAtIndex:(unsigned long long)a0;
  - (char)hasBarrier;
@end

@protocol MTLIndirectRenderCommand
  // required instance
  - (void)setObjectBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setVertexBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)clearBarrier;
  - (void)drawIndexedPatches:(unsigned long long)a0 patchStart:(unsigned long long)a1 patchCount:(unsigned long long)a2 patchIndexBuffer:(id)a3 patchIndexBufferOffset:(unsigned long long)a4 controlPointIndexBuffer:(id)a5 controlPointIndexBufferOffset:(unsigned long long)a6 instanceCount:(unsigned long long)a7 baseInstance:(unsigned long long)a8 tessellationFactorBuffer:(id)a9 tessellationFactorBufferOffset:(unsigned long long)a10 tessellationFactorBufferInstanceStride:(unsigned long long)a11;
  - (void)drawIndexedPrimitives:(unsigned long long)a0 indexCount:(unsigned long long)a1 indexType:(unsigned long long)a2 indexBuffer:(id)a3 indexBufferOffset:(unsigned long long)a4 instanceCount:(unsigned long long)a5 baseVertex:(long long)a6 baseInstance:(unsigned long long)a7;
  - (void)drawMeshThreadgroups:(?)a0 threadsPerObjectThreadgroup:(?)a1 threadsPerMeshThreadgroup:(?)a2;
  - (void)drawMeshThreads:(?)a0 threadsPerObjectThreadgroup:(?)a1 threadsPerMeshThreadgroup:(?)a2;
  - (void)drawPatches:(unsigned long long)a0 patchStart:(unsigned long long)a1 patchCount:(unsigned long long)a2 patchIndexBuffer:(id)a3 patchIndexBufferOffset:(unsigned long long)a4 instanceCount:(unsigned long long)a5 baseInstance:(unsigned long long)a6 tessellationFactorBuffer:(id)a7 tessellationFactorBufferOffset:(unsigned long long)a8 tessellationFactorBufferInstanceStride:(unsigned long long)a9;
  - (void)drawPrimitives:(unsigned long long)a0 vertexStart:(unsigned long long)a1 vertexCount:(unsigned long long)a2 instanceCount:(unsigned long long)a3 baseInstance:(unsigned long long)a4;
  - (void)reset;
  - (void)setBarrier;
  - (void)setFragmentBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setMeshBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setObjectThreadgroupMemoryLength:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setRenderPipelineState:(id)a0;
  - (void)setVertexBuffer:(id)a0 offset:(unsigned long long)a1 attributeStride:(unsigned long long)a2 atIndex:(unsigned long long)a3;
@end

@protocol MTLIndirectRenderCommandSPI
  // required instance
  - (void)setObjectBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)clearBarrier;
  - (id)drawArguments;
  - (id)drawIndexedArguments;
  - (id)drawIndexedPatchesArguments;
  - (void)drawMeshThreadgroups:(?)a0 threadsPerObjectThreadgroup:(?)a1 threadsPerMeshThreadgroup:(?)a2;
  - (id)drawMeshThreadgroupsArguments;
  - (void)drawMeshThreads:(?)a0 threadsPerObjectThreadgroup:(?)a1 threadsPerMeshThreadgroup:(?)a2;
  - (id)drawMeshThreadsArguments;
  - (id)drawPatchesArguments;
  - (unsigned long long)getCommandType;
  - (unsigned long long)getFragmentBufferAddressAtIndex:(unsigned long long)a0;
  - (void *)getFragmentBufferAtIndex:(unsigned long long)a0;
  - (unsigned long long)getMeshBufferAddressAtIndex:(unsigned long long)a0;
  - (unsigned long long)getObjectBufferAddressAtIndex:(unsigned long long)a0;
  - (unsigned long long)getObjectThreadgroupMemoryLengthAtIndex:(unsigned long long)a0;
  - (unsigned long long)getOptimizedStatus;
  - (unsigned long long)getPipelineStateUniqueIdentifier;
  - (id)getTessellationFactorArguments;
  - (unsigned long long)getVertexAttributeStrideAtIndex:(unsigned long long)a0;
  - (unsigned long long)getVertexBufferAddressAtIndex:(unsigned long long)a0;
  - (void *)getVertexBufferAtIndex:(unsigned long long)a0;
  - (char)hasBarrier;
  - (void)setBarrier;
  - (void)setMeshBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
@end

@protocol MTLIntersectionFunctionTable
  // required instance
  - (MTLResourceID)gpuResourceID;
  - (void)setBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 withRange:(_NSRange)a2;
  - (void)setFunction:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setFunctions:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setOpaqueCurveIntersectionFunctionWithSignature:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setOpaqueCurveIntersectionFunctionWithSignature:(unsigned long long)a0 withRange:(_NSRange)a1;
  - (void)setOpaqueTriangleIntersectionFunctionWithSignature:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setOpaqueTriangleIntersectionFunctionWithSignature:(unsigned long long)a0 withRange:(_NSRange)a1;
  - (void)setVisibleFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setVisibleFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
@end

@protocol MTLIntersectionFunctionTableSPI
  // required instance
  - (unsigned long long)bufferAddressAtIndex:(unsigned long long)a0;
  - (unsigned long long)gpuHandle;
@end

@protocol MTLLibrary
  // required instance
  - (long long)type;
  - (id)device;
  - (id)functionNames;
  - (id)installName;
  - (id)label;
  - (void)newFunctionWithDescriptor:(id)a0 completionHandler:(id /* block */)a1;
  - (id)newFunctionWithDescriptor:(id)a0 error:(id *)a1;
  - (id)newFunctionWithName:(id)a0;
  - (void)newFunctionWithName:(id)a0 constantValues:(id)a1 completionHandler:(id /* block */)a2;
  - (id)newFunctionWithName:(id)a0 constantValues:(id)a1 error:(id *)a2;
  - (void)newIntersectionFunctionWithDescriptor:(id)a0 completionHandler:(id /* block */)a1;
  - (id)newIntersectionFunctionWithDescriptor:(id)a0 error:(id *)a1;
  - (void)setLabel:(id)a0;
@end

@protocol MTLLibrarySPI
  // required instance
  - (id)bitcodeData;
  - (id)externFunctionNames;
  - (id)libraryIdentifier;
  - (id)newExternFunctionWithName:(id)a0;
  - (id)newFunctionWithDescriptor:(id)a0 destinationArchive:(id)a1 error:(id *)a2;
  - (id)newFunctionWithName:(id)a0 constantValues:(id)a1 functionCache:(id)a2 error:(id *)a3;
  - (void)newFunctionWithName:(id)a0 constantValues:(id)a1 pipelineLibrary:(id)a2 completionHandler:(id /* block */)a3;
  - (id)newFunctionWithName:(id)a0 constantValues:(id)a1 pipelineLibrary:(id)a2 error:(id *)a3;
  - (id)overrideTriple;
  - (char)serializeToURL:(id)a0 error:(id *)a1;
  - (void)setOverrideTriple:(id)a0;
  - (void)setShaderValidationEnabled:(char)a0;
  - (char)shaderValidationEnabled;
@end

@protocol MTLLogState
  // required instance
  - (void)addLogHandler:(id /* block */)a0;
@end

@protocol MTLObjectPayloadBinding
  // required instance
  - (unsigned long long)objectPayloadAlignment;
  - (unsigned long long)objectPayloadDataSize;
@end

@protocol MTLParallelRenderCommandEncoder
  // required instance
  - (id)renderCommandEncoder;
  - (void)setColorStoreAction:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setColorStoreActionOptions:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setDepthStoreAction:(unsigned long long)a0;
  - (void)setDepthStoreActionOptions:(unsigned long long)a0;
  - (void)setStencilStoreAction:(unsigned long long)a0;
  - (void)setStencilStoreActionOptions:(unsigned long long)a0;
@end

@protocol MTLPipelineCache
@end

@protocol MTLPipelineLibrary
@end

@protocol MTLPipelineLibrarySPI
  // required instance
  - (id)device;
  - (char)disableRunTimeCompilation;
  - (id)functionCache;
  - (id)label;
  - (id)metallibPaths;
  - (id)newComputePipelineDescriptorWithName:(id)a0 error:(id *)a1;
  - (id)newComputePipelineStateWithName:(id)a0 options:(unsigned long long)a1 reflection:(id *)a2 error:(id *)a3;
  - (id)newRenderPipelineDescriptorWithName:(id)a0 error:(id *)a1;
  - (id)newRenderPipelineStateWithName:(id)a0 options:(unsigned long long)a1 reflection:(id *)a2 error:(id *)a3;
  - (id)pipelineCache;
  - (id)pipelineNames;
  - (void)setDisableRunTimeCompilation:(char)a0;
  - (void)setLabel:(id)a0;
@end

@protocol MTLPipelineStateBinary
  // required instance
  - (unsigned long long)uniqueIdentifier;
  - (id)binary;
@end

@protocol MTLProgramAddressTable
  // required instance
  - (id)binaryMappingsEncoderInternal;
  - (id)binaryMappingsPerInvocation;
  - (id)encoderInternalBinaries;
@end

@protocol MTLProgramAddressTableMappedBinary
  // required instance
  - (id)type;
  - (unsigned long long)binaryUniqueId;
  - (unsigned long long)mappedAddress;
  - (unsigned long long)mappedSize;
@end

@protocol MTLRasterizationRateMap
  // required instance
  - (void)copyParameterDataToBuffer:(id)a0 offset:(unsigned long long)a1;
  - (id)device;
  - (id)label;
  - (unsigned long long)layerCount;
  - (?)mapPhysicalToScreenCoordinates:(?)a0 forLayer:(unsigned long long)a1;
  - (?)mapScreenToPhysicalCoordinates:(?)a0 forLayer:(unsigned long long)a1;
  - (?)parameterBufferSizeAndAlign;
  - (?)physicalGranularity;
  - (?)physicalSizeForLayer:(unsigned long long)a0;
  - (?)screenSize;
@end

@protocol MTLRasterizationRateMapDescriptorSPI
  // required instance
  - (id)formattedDescription:(unsigned long long)a0;
  - (const id *)layerPointer:(unsigned long long *)a0;
  - (float)minFactor;
  - (unsigned long long)mutability;
  - (id)initWithScreenSize:(?)a0;
  - (void)setMinFactor:(float)a0;
  - (void)setMutability:(unsigned long long)a0;
  - (void)setSkipSampleValidationAndApplySampleAtTileGranularity:(char)a0;
  - (void)setSkipSampleValidationAndInterpolation:(char)a0;
  - (char)skipSampleValidationAndApplySampleAtTileGranularity;
  - (char)skipSampleValidationAndInterpolation;
@end

@protocol MTLRasterizationRateMapSPI
  // required instance
  - (id)formattedDescription:(unsigned long long)a0;
  - (float)minFactor;
  - (unsigned long long)mutability;
  - (void)resetUsingDescriptor:(id)a0;
@end

@protocol MTLRelocation
  // required instance
  - (id)symbolName;
@end

@protocol MTLRenderPipelineState
  // required instance
  - (unsigned long long)maxTotalThreadgroupsPerMeshGrid;
  - (id)device;
  - (id)functionHandleWithFunction:(id)a0 stage:(unsigned long long)a1;
  - (MTLResourceID)gpuResourceID;
  - (unsigned long long)imageblockMemoryLengthForDimensions:(?)a0;
  - (unsigned long long)imageblockSampleLength;
  - (id)label;
  - (unsigned long long)maxTotalThreadsPerMeshThreadgroup;
  - (unsigned long long)maxTotalThreadsPerObjectThreadgroup;
  - (unsigned long long)maxTotalThreadsPerThreadgroup;
  - (unsigned long long)meshThreadExecutionWidth;
  - (id)newIntersectionFunctionTableWithDescriptor:(id)a0 stage:(unsigned long long)a1;
  - (id)newRenderPipelineStateWithAdditionalBinaryFunctions:(id)a0 error:(id *)a1;
  - (id)newVisibleFunctionTableWithDescriptor:(id)a0 stage:(unsigned long long)a1;
  - (unsigned long long)objectThreadExecutionWidth;
  - (long long)shaderValidation;
  - (char)supportIndirectCommandBuffers;
  - (char)threadgroupSizeMatchesTileSize;
@end

@protocol MTLResource
  // required instance
  - (unsigned long long)resourceOptions;
  - (unsigned long long)allocatedSize;
  - (unsigned long long)cpuCacheMode;
  - (id)device;
  - (unsigned long long)hazardTrackingMode;
  - (id)heap;
  - (unsigned long long)heapOffset;
  - (char)isAliasable;
  - (id)label;
  - (void)makeAliasable;
  - (void)setLabel:(id)a0;
  - (int)setOwnerWithIdentity:(unsigned int)a0;
  - (unsigned long long)setPurgeableState:(unsigned long long)a0;
  - (unsigned long long)storageMode;
@end

@protocol MTLResourceSPI
  // required instance
  - (char)isWriteComplete;
  - (unsigned long long)allocationID;
  - (char)doesAliasAllResources:(const id *)a0 count:(unsigned long long)a1;
  - (char)doesAliasAnyResources:(const id *)a0 count:(unsigned long long)a1;
  - (char)doesAliasResource:(id)a0;
  - (char)isComplete;
  - (char)isPurgeable;
  - (unsigned long long)protectionOptions;
  - (int)responsibleProcess;
  - (void)setResponsibleProcess:(int)a0;
  - (unsigned long long)unfilteredResourceOptions;
  - (void)waitUntilComplete;
@end

@protocol MTLSamplerState
  // required instance
  - (id)device;
  - (MTLResourceID)gpuResourceID;
  - (id)label;
@end

@protocol MTLSamplerStateSPI
  // required instance
  - (unsigned long long)pixelFormat;
@end

@protocol MTLSharedEvent
  // required instance
  - (id)newSharedEventHandle;
  - (void)notifyListener:(id)a0 atValue:(unsigned long long)a1 block:(id /* block */)a2;
  - (void)setSignaledValue:(unsigned long long)a0;
  - (unsigned long long)signaledValue;
  - (char)waitUntilSignaledValue:(unsigned long long)a0 timeoutMS:(unsigned long long)a1;
@end

@protocol MTLSharedEventSPI
  // required instance
  - (id)IOSurfaceSharedEvent;
  - (char)supportsRollback;
@end

@protocol MTLTexture
  // required instance
  - (?)swizzle;
  - (long long)compressionType;
  - (char)allowGPUOptimizedContents;
  - (unsigned long long)arrayLength;
  - (id)buffer;
  - (unsigned long long)bufferBytesPerRow;
  - (unsigned long long)bufferOffset;
  - (unsigned long long)depth;
  - (void)getBytes:(void *)a0 bytesPerRow:(unsigned long long)a1 bytesPerImage:(unsigned long long)a2 fromRegion:(?)a3 mipmapLevel:(unsigned long long)a4 slice:(unsigned long long)a5;
  - (void)getBytes:(void *)a0 bytesPerRow:(unsigned long long)a1 fromRegion:(?)a2 mipmapLevel:(unsigned long long)a3;
  - (MTLResourceID)gpuResourceID;
  - (unsigned long long)height;
  - (__IOSurface *)iosurface;
  - (unsigned long long)iosurfacePlane;
  - (char)isFramebufferOnly;
  - (char)isShareable;
  - (unsigned long long)mipmapLevelCount;
  - (id)newRemoteTextureViewForDevice:(id)a0;
  - (id)newSharedTextureHandle;
  - (id)newTextureViewWithPixelFormat:(unsigned long long)a0;
  - (id)newTextureViewWithPixelFormat:(unsigned long long)a0 textureType:(unsigned long long)a1 levels:(_NSRange)a2 slices:(_NSRange)a3;
  - (id)newTextureViewWithPixelFormat:(unsigned long long)a0 textureType:(unsigned long long)a1 levels:(_NSRange)a2 slices:(_NSRange)a3 swizzle:(?)a4;
  - (unsigned long long)parentRelativeLevel;
  - (unsigned long long)parentRelativeSlice;
  - (id)parentTexture;
  - (unsigned long long)pixelFormat;
  - (id)remoteStorageTexture;
  - (void)replaceRegion:(?)a0 mipmapLevel:(unsigned long long)a1 slice:(unsigned long long)a2 withBytes:(const void *)a3 bytesPerRow:(unsigned long long)a4 bytesPerImage:(unsigned long long)a5;
  - (void)replaceRegion:(?)a0 mipmapLevel:(unsigned long long)a1 withBytes:(const void *)a2 bytesPerRow:(unsigned long long)a3;
  - (id)rootResource;
  - (unsigned long long)sampleCount;
  - (unsigned long long)textureType;
  - (unsigned long long)usage;
  - (unsigned long long)width;
@end

@protocol MTLTextureBinding
  // required instance
  - (unsigned long long)textureDataType;
  - (unsigned long long)arrayLength;
  - (unsigned long long)textureType;
  - (char)isDepthTexture;
@end

@protocol MTLTextureImplementation
  // required instance
  - (id)formattedDescription:(unsigned long long)a0;
@end

@protocol MTLTextureSPI
  // required instance
  - (unsigned long long)colorSpaceConversionMatrix;
  - (long long)compressionFeedback;
  - (unsigned long long)compressionFootprint;
  - (void)didModifyData;
  - (unsigned long long)gpuHandle;
  - (__IOSurface *)iosurface;
  - (unsigned long long)iosurfacePlane;
  - (char)isCompressed;
  - (char)isDrawable;
  - (unsigned long long)numFaces;
  - (unsigned long long)rotation;
  - (unsigned int)swizzleKey;
@end

@protocol MTLThreadgroupBinding
  // required instance
  - (unsigned long long)threadgroupMemoryDataSize;
  - (unsigned long long)threadgroupMemoryAlignment;
@end

@protocol MTLVisibleFunctionTable
  // required instance
  - (MTLResourceID)gpuResourceID;
  - (void)setFunction:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setFunctions:(const id *)a0 withRange:(_NSRange)a1;
@end

@protocol MTLVisibleFunctionTableSPI
  // required instance
  - (unsigned long long)bufferAddressAtIndex:(unsigned long long)a0;
  - (unsigned long long)gpuAddress;
  - (unsigned long long)gpuHandle;
  - (void)setBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 withRange:(_NSRange)a2;
  - (void)setValue:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setValue:(unsigned long long)a0 withRange:(_NSRange)a1;
  - (void)setVisibleFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setVisibleFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
@end

@protocol NSCoding
  // required instance
  - (void)encodeWithCoder:(id)a0;
  - (id)initWithCoder:(id)a0;
@end

@protocol NSCopying
  // required instance
  - (id)copyWithZone:(_NSZone *)a0;
@end

@protocol NSObject
  // required instance
  - (oneway void)release;
  - (char)isProxy;
  - (id)autorelease;
  - (Class)class;
  - (char)conformsToProtocol:(id)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (char)isEqual:(id)a0;
  - (char)isKindOfClass:(Class)a0;
  - (char)isMemberOfClass:(Class)a0;
  - (id)performSelector:(SEL)a0;
  - (id)performSelector:(SEL)a0 withObject:(id)a1;
  - (id)performSelector:(SEL)a0 withObject:(id)a1 withObject:(id)a2;
  - (char)respondsToSelector:(SEL)a0;
  - (id)retain;
  - (unsigned long long)retainCount;
  - (id)self;
  - (Class)superclass;
  - (_NSZone *)zone;
@end

@protocol NSSecureCoding
  // required class
  + (char)supportsSecureCoding;
@end

@interface MTLAccelerationStructureAllocationDescriptor : NSObject {
  c _forceResourceIndex;  // offset 8, size 1
  Q _storageMode;  // offset 16, size 8
  Q _resourceIndex;  // offset 24, size 8
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (unsigned long long)resourceIndex;
  - (void)setForceResourceIndex:(char)a0;
  - (void)setResourceIndex:(unsigned long long)a0;
  - (unsigned long long)storageMode;
  - (void)setStorageMode:(unsigned long long)a0;
  - (char)forceResourceIndex;
@end

@interface MTLAccelerationStructureBoundingBoxGeometryDescriptor : MTLAccelerationStructureGeometryDescriptor {
  @"<MTLBuffer>" _boundingBoxBuffer;  // offset 64, size 8
  Q _boundingBoxBufferOffset;  // offset 72, size 8
  Q _boundingBoxStride;  // offset 80, size 8
  Q _boundingBoxCount;  // offset 88, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (id)boundingBoxBuffer;
  - (unsigned long long)boundingBoxBufferOffset;
  - (unsigned long long)boundingBoxCount;
  - (unsigned long long)boundingBoxStride;
  - (void)setBoundingBoxBuffer:(id)a0;
  - (void)setBoundingBoxBufferOffset:(unsigned long long)a0;
  - (void)setBoundingBoxCount:(unsigned long long)a0;
  - (void)setBoundingBoxStride:(unsigned long long)a0;
  + (id)descriptor;
@end

@interface MTLAccelerationStructureCurveGeometryDescriptor : MTLAccelerationStructureGeometryDescriptor {
  @"<MTLBuffer>" _controlPointBuffer;  // offset 64, size 8
  Q _controlPointBufferOffset;  // offset 72, size 8
  Q _controlPointCount;  // offset 80, size 8
  Q _controlPointStride;  // offset 88, size 8
  Q _controlPointFormat;  // offset 96, size 8
  @"<MTLBuffer>" _radiusBuffer;  // offset 104, size 8
  Q _radiusBufferOffset;  // offset 112, size 8
  Q _radiusFormat;  // offset 120, size 8
  Q _radiusStride;  // offset 128, size 8
  @"<MTLBuffer>" _indexBuffer;  // offset 136, size 8
  Q _indexBufferOffset;  // offset 144, size 8
  Q _indexType;  // offset 152, size 8
  Q _segmentCount;  // offset 160, size 8
  Q _segmentControlPointCount;  // offset 168, size 8
  q _curveBasis;  // offset 176, size 8
  q _curveType;  // offset 184, size 8
  q _endCaps;  // offset 192, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (void)setIndexBuffer:(id)a0;
  - (long long)endCaps;
  - (id)controlPointBuffer;
  - (unsigned long long)controlPointBufferOffset;
  - (unsigned long long)controlPointFormat;
  - (unsigned long long)controlPointStride;
  - (long long)curveBasis;
  - (long long)curveType;
  - (id)indexBuffer;
  - (unsigned long long)indexBufferOffset;
  - (unsigned long long)indexType;
  - (id)radiusBuffer;
  - (unsigned long long)radiusBufferOffset;
  - (unsigned long long)radiusFormat;
  - (unsigned long long)radiusStride;
  - (unsigned long long)segmentControlPointCount;
  - (unsigned long long)segmentCount;
  - (void)setControlPointBuffer:(id)a0;
  - (void)setControlPointBufferOffset:(unsigned long long)a0;
  - (void)setRadiusBuffer:(id)a0;
  - (void)setSegmentCount:(unsigned long long)a0;
  - (void)setIndexType:(unsigned long long)a0;
  - (unsigned long long)controlPointCount;
  - (long long)curveEndCaps;
  - (void)setControlPointCount:(unsigned long long)a0;
  - (void)setControlPointFormat:(unsigned long long)a0;
  - (void)setControlPointStride:(unsigned long long)a0;
  - (void)setCurveBasis:(long long)a0;
  - (void)setCurveEndCaps:(long long)a0;
  - (void)setCurveType:(long long)a0;
  - (void)setEndCaps:(long long)a0;
  - (void)setIndexBufferOffset:(unsigned long long)a0;
  - (void)setRadiusBufferOffset:(unsigned long long)a0;
  - (void)setRadiusFormat:(unsigned long long)a0;
  - (void)setRadiusStride:(unsigned long long)a0;
  - (void)setSegmentControlPointCount:(unsigned long long)a0;
  + (id)descriptor;
@end

@interface MTLAccelerationStructureDescriptor : NSObject {
  Q _usage;  // offset 8, size 8
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (char)isEqual:(id)a0;
  - (void)setUsage:(unsigned long long)a0;
  - (unsigned long long)usage;
  - (char)isInstanceDescriptor;
@end

@interface MTLAccelerationStructureGeometryDescriptor : NSObject {
  c _opaque;  // offset 8, size 1
  c _allowDuplicateIntersectionFunctionInvocation;  // offset 9, size 1
  Q _intersectionFunctionTableOffset;  // offset 16, size 8
  @"NSString" _label;  // offset 24, size 8
  @"<MTLBuffer>" _primitiveDataBuffer;  // offset 32, size 8
  Q _primitiveDataBufferOffset;  // offset 40, size 8
  Q _primitiveDataStride;  // offset 48, size 8
  Q _primitiveDataElementSize;  // offset 56, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (unsigned long long)intersectionFunctionTableOffset;
  - (id)label;
  - (id)primitiveDataBuffer;
  - (unsigned long long)primitiveDataBufferOffset;
  - (unsigned long long)primitiveDataElementSize;
  - (unsigned long long)primitiveDataStride;
  - (void)setLabel:(id)a0;
  - (void)setPrimitiveDataBuffer:(id)a0;
  - (void)setOpaque:(char)a0;
  - (char)opaque;
  - (char)allowDuplicateIntersectionFunctionInvocation;
  - (void)setAllowDuplicateIntersectionFunctionInvocation:(char)a0;
  - (void)setIntersectionFunctionTableOffset:(unsigned long long)a0;
  - (void)setPrimitiveDataBufferOffset:(unsigned long long)a0;
  - (void)setPrimitiveDataElementSize:(unsigned long long)a0;
  - (void)setPrimitiveDataStride:(unsigned long long)a0;
@end

@interface MTLAccelerationStructureMotionBoundingBoxGeometryDescriptor : MTLAccelerationStructureGeometryDescriptor {
  @"NSArray" _boundingBoxBuffers;  // offset 64, size 8
  Q _boundingBoxCount;  // offset 72, size 8
  Q _boundingBoxStride;  // offset 80, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (id)boundingBoxBuffers;
  - (unsigned long long)boundingBoxCount;
  - (unsigned long long)boundingBoxStride;
  - (void)setBoundingBoxBuffers:(id)a0;
  - (void)setBoundingBoxCount:(unsigned long long)a0;
  - (void)setBoundingBoxStride:(unsigned long long)a0;
  + (id)descriptor;
@end

@interface MTLAccelerationStructureMotionCurveGeometryDescriptor : MTLAccelerationStructureGeometryDescriptor {
  @"NSArray" _controlPointBuffers;  // offset 64, size 8
  Q _controlPointCount;  // offset 72, size 8
  Q _controlPointStride;  // offset 80, size 8
  Q _controlPointFormat;  // offset 88, size 8
  @"NSArray" _radiusBuffers;  // offset 96, size 8
  Q _radiusFormat;  // offset 104, size 8
  Q _radiusStride;  // offset 112, size 8
  @"<MTLBuffer>" _indexBuffer;  // offset 120, size 8
  Q _indexBufferOffset;  // offset 128, size 8
  Q _indexType;  // offset 136, size 8
  Q _segmentCount;  // offset 144, size 8
  Q _segmentControlPointCount;  // offset 152, size 8
  q _curveBasis;  // offset 160, size 8
  q _curveType;  // offset 168, size 8
  q _endCaps;  // offset 176, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (void)setIndexBuffer:(id)a0;
  - (long long)endCaps;
  - (id)controlPointBuffers;
  - (unsigned long long)controlPointFormat;
  - (unsigned long long)controlPointStride;
  - (long long)curveBasis;
  - (long long)curveType;
  - (id)indexBuffer;
  - (unsigned long long)indexBufferOffset;
  - (unsigned long long)indexType;
  - (id)radiusBuffers;
  - (unsigned long long)radiusFormat;
  - (unsigned long long)radiusStride;
  - (unsigned long long)segmentControlPointCount;
  - (unsigned long long)segmentCount;
  - (void)setSegmentCount:(unsigned long long)a0;
  - (void)setIndexType:(unsigned long long)a0;
  - (unsigned long long)controlPointCount;
  - (long long)curveEndCaps;
  - (void)setControlPointBuffers:(id)a0;
  - (void)setControlPointCount:(unsigned long long)a0;
  - (void)setControlPointFormat:(unsigned long long)a0;
  - (void)setControlPointStride:(unsigned long long)a0;
  - (void)setCurveBasis:(long long)a0;
  - (void)setCurveEndCaps:(long long)a0;
  - (void)setCurveType:(long long)a0;
  - (void)setEndCaps:(long long)a0;
  - (void)setIndexBufferOffset:(unsigned long long)a0;
  - (void)setRadiusBuffers:(id)a0;
  - (void)setRadiusFormat:(unsigned long long)a0;
  - (void)setRadiusStride:(unsigned long long)a0;
  - (void)setSegmentControlPointCount:(unsigned long long)a0;
  + (id)descriptor;
@end

@interface MTLAccelerationStructureMotionTriangleGeometryDescriptor : MTLAccelerationStructureGeometryDescriptor {
  @"NSArray" _vertexBuffers;  // offset 64, size 8
  @"<MTLBuffer>" _indexBuffer;  // offset 72, size 8
  Q _indexBufferOffset;  // offset 80, size 8
  Q _indexType;  // offset 88, size 8
  Q _triangleCount;  // offset 96, size 8
  Q _vertexStride;  // offset 104, size 8
  Q _vertexFormat;  // offset 112, size 8
  @"<MTLBuffer>" _transformationMatrixBuffer;  // offset 120, size 8
  Q _transformationMatrixBufferOffset;  // offset 128, size 8
  q _transformationMatrixLayout;  // offset 136, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (void)setIndexBuffer:(id)a0;
  - (id)indexBuffer;
  - (unsigned long long)indexBufferOffset;
  - (unsigned long long)indexType;
  - (void)setTransformationMatrixBuffer:(id)a0;
  - (id)transformationMatrixBuffer;
  - (unsigned long long)transformationMatrixBufferOffset;
  - (long long)transformationMatrixLayout;
  - (unsigned long long)triangleCount;
  - (id)vertexBuffers;
  - (unsigned long long)vertexFormat;
  - (unsigned long long)vertexStride;
  - (void)setIndexType:(unsigned long long)a0;
  - (void)setIndexBufferOffset:(unsigned long long)a0;
  - (void)setTransformationMatrixBufferOffset:(unsigned long long)a0;
  - (void)setTransformationMatrixLayout:(long long)a0;
  - (void)setTriangleCount:(unsigned long long)a0;
  - (void)setVertexBuffers:(id)a0;
  - (void)setVertexFormat:(unsigned long long)a0;
  - (void)setVertexStride:(unsigned long long)a0;
  + (id)descriptor;
@end

@interface MTLAccelerationStructurePassDescriptor : NSObject {
  @"MTLAccelerationStructurePassSampleBufferAttachmentDescriptorArray" _sampleBufferAttachments;  // offset 8, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (id)sampleBufferAttachments;
  - (id)convertToComputePassDescriptor;
  - (id)convertToComputePassDescriptorWithConcurrentDispatch:(char)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
  + (id)accelerationStructurePassDescriptor;
@end

@interface MTLAccelerationStructurePassDescriptorInternal : MTLAccelerationStructurePassDescriptor {
  c _enableSubstreams;  // offset 16, size 1
}
  - (id)init;
  - (char)enableSubstreams;
  - (void)setEnableSubstreams:(char)a0;
@end

@interface MTLAccelerationStructurePassSampleBufferAttachmentDescriptor : NSObject {
  @"<MTLCounterSampleBuffer>" _sampleBuffer;  // offset 8, size 8
  Q _startOfEncoderSampleIndex;  // offset 16, size 8
  Q _endOfEncoderSampleIndex;  // offset 24, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (unsigned long long)endOfEncoderSampleIndex;
  - (id)sampleBuffer;
  - (void)setSampleBuffer:(id)a0;
  - (unsigned long long)startOfEncoderSampleIndex;
  - (void)setEndOfEncoderSampleIndex:(unsigned long long)a0;
  - (void)setStartOfEncoderSampleIndex:(unsigned long long)a0;
@end

@interface MTLAccelerationStructurePassSampleBufferAttachmentDescriptorArray : NSObject {
  [4@"MTLAccelerationStructurePassSampleBufferAttachmentDescriptor"] _sampleDescriptors;  // offset 8, size 32
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (char)isEqual:(id)a0;
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
  - (void)setObject:(id)a0 atIndexedSubscript:(unsigned long long)a1;
  - (id)_descriptorAtIndex:(unsigned long long)a0;
  - (void)copyFrom:(id)a0 withZone:(_NSZone *)a1;
@end

@interface MTLAccelerationStructureTriangleGeometryDescriptor : MTLAccelerationStructureGeometryDescriptor {
  @"<MTLBuffer>" _vertexBuffer;  // offset 64, size 8
  Q _vertexBufferOffset;  // offset 72, size 8
  Q _vertexStride;  // offset 80, size 8
  @"<MTLBuffer>" _indexBuffer;  // offset 88, size 8
  Q _indexBufferOffset;  // offset 96, size 8
  Q _indexType;  // offset 104, size 8
  Q _triangleCount;  // offset 112, size 8
  Q _vertexFormat;  // offset 120, size 8
  @"<MTLBuffer>" _transformationMatrixBuffer;  // offset 128, size 8
  Q _transformationMatrixBufferOffset;  // offset 136, size 8
  q _transformationMatrixLayout;  // offset 144, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (void)setIndexBuffer:(id)a0;
  - (id)indexBuffer;
  - (unsigned long long)indexBufferOffset;
  - (unsigned long long)indexType;
  - (void)setTransformationMatrixBuffer:(id)a0;
  - (void)setVertexBuffer:(id)a0;
  - (id)transformationMatrixBuffer;
  - (unsigned long long)transformationMatrixBufferOffset;
  - (long long)transformationMatrixLayout;
  - (unsigned long long)triangleCount;
  - (id)vertexBuffer;
  - (unsigned long long)vertexBufferOffset;
  - (unsigned long long)vertexFormat;
  - (unsigned long long)vertexStride;
  - (void)setIndexType:(unsigned long long)a0;
  - (void)setIndexBufferOffset:(unsigned long long)a0;
  - (void)setTransformationMatrixBufferOffset:(unsigned long long)a0;
  - (void)setTransformationMatrixLayout:(long long)a0;
  - (void)setTriangleCount:(unsigned long long)a0;
  - (void)setVertexBufferOffset:(unsigned long long)a0;
  - (void)setVertexFormat:(unsigned long long)a0;
  - (void)setVertexStride:(unsigned long long)a0;
  + (id)descriptor;
@end

@interface MTLAirEntry : NSObject {
  @"NSObject<OS_dispatch_data>" _data;  // offset 8, size 8
  @"NSObject<OS_dispatch_data>" _bitcode;  // offset 16, size 8
  @"NSObject<OS_dispatch_data>" _airScript;  // offset 24, size 8
  @"NSArray" _linkedBitcodes;  // offset 32, size 8
}
  - (void)dealloc;
  - (id)data;
  - (id)initWithData:(id)a0;
  - (id)initWithData:(id)a0 bitcode:(id)a1 airScript:(id)a2;
  - (id)bitcode;
  - (id)airScript;
  - (id)linkedBitcodes;
  - (void)setLinkedBitcodes:(id)a0;
@end

@interface MTLArchitecture : NSObject {
  @"NSString" _name;  // offset 8, size 8
  @"NSString" _revision;  // offset 16, size 8
  i _cpuType;  // offset 24, size 4
  i _cpuSubtype;  // offset 28, size 4
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)name;
  - (int)cpuType;
  - (int)cpuSubtype;
  - (id)revision;
  - (id)initWithCPUType:(int)a0 cpuSubtype:(int)a1;
  - (id)initWithCPUType:(int)a0 cpuSubtype:(int)a1 revision:(id)a2;
@end

@interface MTLArgument : NSObject {
  @"MTLArgument" _bufferIndirectArgumentType;  // offset 8, size 8
  Q _indirectConstantAlignment;  // offset 16, size 8
  Q _indirectConstantDataSize;  // offset 24, size 8
  Q _indirectConstantDataType;  // offset 32, size 8
}
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLArgumentDescriptor : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
  + (id)argumentDescriptor;
@end

@interface MTLArgumentDescriptorInternal : MTLArgumentDescriptor {
  {MTLArgumentDescriptorPrivate="dataType"Q"index"Q"arrayLength"Q"access"Q"textureType"Q"constantBlockAlignment"Q} _private;  // offset 8, size 48
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (void)setArrayLength:(unsigned long long)a0;
  - (void)setTextureType:(unsigned long long)a0;
  - (unsigned long long)access;
  - (unsigned long long)arrayLength;
  - (unsigned long long)constantBlockAlignment;
  - (unsigned long long)dataType;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)index;
  - (void)setAccess:(unsigned long long)a0;
  - (void)setConstantBlockAlignment:(unsigned long long)a0;
  - (void)setDataType:(unsigned long long)a0;
  - (void)setIndex:(unsigned long long)a0;
  - (unsigned long long)textureType;
  + (id)indirectArgumentDescriptor;
@end

@interface MTLArgumentInternal : MTLArgument {
  @"MTLBindingInternal" _binding;  // offset 40, size 8
}
  - (void)dealloc;
  - (id)initWithBinding:(id)a0;
@end

@interface MTLArrayType : MTLType {
}
  - (id)elementArrayType;
  - (id)elementStructType;
  - (id)elementIndirectArgumentType;
  - (id)elementPointerType;
  - (id)elementTextureReferenceType;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLArrayTypeInternal : MTLArrayType {
  Q _dataType;  // offset 8, size 8
  b32 _arrayLength;  // offset 16, size 8
  b32 _stride;  // offset 20, size 8
  @ _details;  // offset 24, size 8
  Q _elementType;  // offset 32, size 8
  Q _pixelFormat;  // offset 40, size 8
  Q _aluType;  // offset 48, size 8
  @"MTLType" _elementTypeInfo;  // offset 56, size 8
  c _isIndirectArgumentBuffer;  // offset 64, size 1
  Q _argumentIndexStride;  // offset 72, size 8
}
  - (void)dealloc;
  - (char)isEqual:(id)a0;
  - (void)setIndirectArgumentIndexStride:(unsigned long long)a0;
  - (unsigned long long)arrayLength;
  - (unsigned long long)dataType;
  - (id)elementArrayType;
  - (id)elementStructType;
  - (unsigned long long)elementType;
  - (unsigned long long)indirectArgumentIndexStride;
  - (id)initWithArrayLength:(unsigned long long)a0 elementType:(unsigned long long)a1 stride:(unsigned long long)a2 pixelFormat:(unsigned long long)a3 aluType:(unsigned long long)a4 details:(id)a5;
  - (unsigned long long)pixelFormat;
  - (unsigned long long)stride;
  - (id)elementTypeDescription;
  - (void)setStride:(unsigned long long)a0;
  - (unsigned long long)aluType;
  - (unsigned long long)argumentIndexStride;
  - (id)elementIndirectArgumentType;
  - (id)elementPointerType;
  - (id)elementTextureReferenceType;
  - (id)formattedDescription:(unsigned long long)a0 withPrintedTypes:(id)a1;
  - (bool)isArrayLayoutThreadSafeWith:(id)a0;
  - (char)isIndirectArgumentBuffer;
  - (void)setArgumentIndexStride:(unsigned long long)a0;
  - (void)setIsIndirectArgumentBuffer:(char)a0;
@end

@interface MTLAttribute : NSObject {
}
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLAttributeDescriptor : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (char)isEqual:(id)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLAttributeDescriptorArray : NSObject {
}
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
  - (void)setObject:(id)a0 atIndexedSubscript:(unsigned long long)a1;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLAttributeDescriptorArrayInternal : MTLAttributeDescriptorArray {
  [31@"MTLAttributeDescriptorInternal"] _descriptors;  // offset 8, size 248
}
  - (void)dealloc;
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
  - (void)setObject:(id)a0 atIndexedSubscript:(unsigned long long)a1;
@end

@interface MTLAttributeDescriptorInternal : MTLAttributeDescriptor {
  Q _vertexFormat;  // offset 8, size 8
  Q _offset;  // offset 16, size 8
  Q _bufferIndex;  // offset 24, size 8
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (void)setBufferIndex:(unsigned long long)a0;
  - (unsigned long long)bufferIndex;
  - (unsigned long long)offset;
  - (void)setOffset:(unsigned long long)a0;
  - (unsigned long long)format;
  - (void)setFormat:(unsigned long long)a0;
@end

@interface MTLAttributeInternal : MTLAttribute {
  C _flags;  // offset 8, size 1
  @"NSString" _name;  // offset 16, size 8
  Q _attributeIndex;  // offset 24, size 8
  Q _attributeType;  // offset 32, size 8
}
  - (void)dealloc;
  - (id)description;
  - (id)name;
  - (char)isActive;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)attributeType;
  - (void)setAttributeType:(unsigned long long)a0;
  - (unsigned long long)attributeIndex;
  - (id)initWithName:(id)a0 attributeIndex:(unsigned long long)a1 attributeType:(unsigned long long)a2 flags:(MTLAttributeFlags)a3;
  - (char)isPatchControlPointData;
  - (char)isPatchData;
@end

@interface MTLBVHBoundingBoxGeometryDescriptor : MTLBVHGeometryDescriptor {
  @"NSArray" _boundingBoxBuffers;  // offset 64, size 8
  Q _boundingBoxStride;  // offset 72, size 8
}
  - (void).cxx_destruct;
  - (id)boundingBoxBuffers;
  - (unsigned long long)boundingBoxStride;
  - (unsigned long long)primitiveType;
  - (void)setBoundingBoxBuffers:(id)a0;
  - (void)setBoundingBoxStride:(unsigned long long)a0;
@end

@interface MTLBVHBuilder : NSObject {
}
  - (id)init;
  - (void)getCapacitiesForDescriptor:(id)a0 fragmentCapacity:(unsigned long long *)a1 fragmentIndexCapacity:(unsigned long long *)a2 innerNodeCapacity:(unsigned long long *)a3 leafNodeCapacity:(unsigned long long *)a4 primitiveDataCapacity:(unsigned long long *)a5;
  - (void)getCapacitiesForDescriptor:(id)a0 fragmentCapacity:(unsigned long long *)a1 innerNodeCapacity:(unsigned long long *)a2 leafNodeCapacity:(unsigned long long *)a3;
  - (void)getCapacitiesForDescriptor:(id)a0 fragmentCapacity:(unsigned long long *)a1 innerNodeCapacity:(unsigned long long *)a2 leafNodeCapacity:(unsigned long long *)a3 primitiveDataCapacity:(unsigned long long *)a4;
  + (bool)useTemporalSplitsForDescriptor:(id)a0;
@end

@interface MTLBVHCurveGeometryDescriptor : MTLBVHGeometryDescriptor {
  @"NSArray" _controlPointBuffers;  // offset 64, size 8
  Q _controlPointStride;  // offset 72, size 8
  @"NSArray" _radiusBuffers;  // offset 80, size 8
  Q _radiusStride;  // offset 88, size 8
  @"<MTLBuffer>" _indexBuffer;  // offset 96, size 8
  Q _indexBufferOffset;  // offset 104, size 8
  Q _indexType;  // offset 112, size 8
  Q _controlPointFormat;  // offset 120, size 8
  Q _radiusFormat;  // offset 128, size 8
  Q _segmentControlPointCount;  // offset 136, size 8
  q _curveType;  // offset 144, size 8
  q _curveBasis;  // offset 152, size 8
  q _curveEndCaps;  // offset 160, size 8
  Q _controlPointCount;  // offset 168, size 8
}
  - (void).cxx_destruct;
  - (void)setIndexBuffer:(id)a0;
  - (id)controlPointBuffers;
  - (unsigned long long)controlPointFormat;
  - (unsigned long long)controlPointStride;
  - (long long)curveBasis;
  - (long long)curveType;
  - (id)indexBuffer;
  - (unsigned long long)indexBufferOffset;
  - (unsigned long long)indexType;
  - (id)radiusBuffers;
  - (unsigned long long)radiusFormat;
  - (unsigned long long)radiusStride;
  - (unsigned long long)segmentControlPointCount;
  - (unsigned long long)primitiveType;
  - (void)setIndexType:(unsigned long long)a0;
  - (unsigned long long)controlPointCount;
  - (long long)curveEndCaps;
  - (void)setControlPointBuffers:(id)a0;
  - (void)setControlPointCount:(unsigned long long)a0;
  - (void)setControlPointFormat:(unsigned long long)a0;
  - (void)setControlPointStride:(unsigned long long)a0;
  - (void)setCurveBasis:(long long)a0;
  - (void)setCurveEndCaps:(long long)a0;
  - (void)setCurveType:(long long)a0;
  - (void)setIndexBufferOffset:(unsigned long long)a0;
  - (void)setRadiusBuffers:(id)a0;
  - (void)setRadiusFormat:(unsigned long long)a0;
  - (void)setRadiusStride:(unsigned long long)a0;
  - (void)setSegmentControlPointCount:(unsigned long long)a0;
@end

@interface MTLBVHDescriptor : NSObject {
  Q _maxDepth;  // offset 8, size 8
  Q _clampedMaxDepth;  // offset 16, size 8
  Q _fragmentCount;  // offset 24, size 8
  Q _primitiveDataSize;  // offset 32, size 8
  @"MTLAccelerationStructureDescriptor" _mtlDescriptor;  // offset 40, size 8
  {PipelineKey=""{?="pipelineIndex"b8"polygonType"b2"minFragmentsPerLeaf"b4"maxFragmentsPerLeaf"b8"indexStride"b4"spatialSplits"b1"useResourceBuffer"b1"primitiveMotion"b1"branchingFactor"b4"motion"b1"useBatching"b1"useChildIndices"b1"vertexFormat"b6"logThreadgroupSize"b4"maxFragmentsPerInnerNode"b8"createLeafNodes"b1"enforceMaxDepth"b1"useTemporalSplits"b1"disallowMixingTemporalSplitsAndLeafNodes"b1"useFastWideBuild"b1"deterministic"b1"fragmentPhase"b1"supportsSIMDReduction"b1"supportsSIMDShuffleAndFill"b1"useFastBestObjectSplit"b1"maxSubKeyframeTemporalSplits"b4"disallowTemporalSplits"b1"rowMajorInstanceMatrix"b1"refitUpdatesOpacityAndFunctionTableOffset"b1}"vertexStride"I"boundingBoxStride"I"minOverlap"f"traversalCost"f"fragmentCost"f"temporalSplitBias"f} _pipelineKey;  // offset 48, size 40
  B _pipelineKeyValid;  // offset 88, size 1
  B _motion;  // offset 89, size 1
  B _useTemporalSplits;  // offset 90, size 1
  B _disallowMixingTemporalSplitsAndLeafNodes;  // offset 91, size 1
  B _useFastBuild;  // offset 92, size 1
  B _deterministic;  // offset 93, size 1
  f _primitiveCost;  // offset 96, size 4
  f _traversalCost;  // offset 100, size 4
  f _motionTraversalCost;  // offset 104, size 4
  f _primitiveMotionStartTime;  // offset 108, size 4
  f _primitiveMotionEndTime;  // offset 112, size 4
  f _temporalSplitBias;  // offset 116, size 4
  f _splitCapacity;  // offset 120, size 4
  f _minOverlap;  // offset 124, size 4
  Q _branchingFactor;  // offset 128, size 8
  Q _minPrimitivesPerLeaf;  // offset 136, size 8
  Q _maxPrimitivesPerLeaf;  // offset 144, size 8
  Q _minPrimitivesPerInnerNode;  // offset 152, size 8
  Q _maxPrimitivesPerInnerNode;  // offset 160, size 8
  @"NSArray" _geometryDescriptors;  // offset 168, size 8
  Q _primitiveKeyframeCount;  // offset 176, size 8
  Q _maxSubKeyframeTemporalSplits;  // offset 184, size 8
  Q _splitHeuristic;  // offset 192, size 8
}
  - (id)init;
  - (void).cxx_destruct;
  - (id)geometryDescriptors;
  - (unsigned long long)maxDepth;
  - (unsigned long long)branchingFactor;
  - (char)primitiveMotion;
  - (unsigned long long)actualMaxDepth;
  - (PipelineKey)cachedPipelineKey;
  - (bool)deterministic;
  - (bool)disallowMixingTemporalSplitsAndLeafNodes;
  - (unsigned long long)fragmentCount;
  - (unsigned long long)maxPrimitivesPerInnerNode;
  - (unsigned long long)maxPrimitivesPerLeaf;
  - (unsigned long long)maxSubKeyframeTemporalSplits;
  - (float)minOverlap;
  - (unsigned long long)minPrimitivesPerInnerNode;
  - (unsigned long long)minPrimitivesPerLeaf;
  - (bool)motion;
  - (float)motionTraversalCost;
  - (float)primitiveCost;
  - (unsigned long long)primitiveDataSize;
  - (unsigned long long)primitiveKeyframeCount;
  - (float)primitiveMotionEndTime;
  - (float)primitiveMotionStartTime;
  - (char)requiresResourceBuffer;
  - (void)setBranchingFactor:(unsigned long long)a0;
  - (void)setDeterministic:(bool)a0;
  - (void)setDisallowMixingTemporalSplitsAndLeafNodes:(bool)a0;
  - (void)setFragmentCount:(unsigned long long)a0;
  - (void)setGeometryDescriptors:(id)a0;
  - (void)setMaxDepth:(unsigned long long)a0;
  - (void)setMaxPrimitivesPerInnerNode:(unsigned long long)a0;
  - (void)setMaxPrimitivesPerLeaf:(unsigned long long)a0;
  - (void)setMaxSubKeyframeTemporalSplits:(unsigned long long)a0;
  - (void)setMinOverlap:(float)a0;
  - (void)setMinPrimitivesPerInnerNode:(unsigned long long)a0;
  - (void)setMinPrimitivesPerLeaf:(unsigned long long)a0;
  - (void)setMotion:(bool)a0;
  - (void)setMotionTraversalCost:(float)a0;
  - (void)setPrimitiveCost:(float)a0;
  - (void)setPrimitiveDataSize:(unsigned long long)a0;
  - (void)setPrimitiveKeyframeCount:(unsigned long long)a0;
  - (void)setPrimitiveMotionEndTime:(float)a0;
  - (void)setPrimitiveMotionStartTime:(float)a0;
  - (void)setSplitCapacity:(float)a0;
  - (void)setSplitHeuristic:(unsigned long long)a0;
  - (void)setTemporalSplitBias:(float)a0;
  - (void)setTraversalCost:(float)a0;
  - (void)setUseFastBuild:(bool)a0;
  - (void)setUseTemporalSplits:(bool)a0;
  - (float)splitCapacity;
  - (unsigned long long)splitHeuristic;
  - (float)temporalSplitBias;
  - (float)traversalCost;
  - (void)updateMaxDepth;
  - (void)updatePipelineKey;
  - (bool)useFastBuild;
  - (bool)useTemporalSplits;
@end

@interface MTLBVHGeometryDescriptor : NSObject {
  Q _primitiveCount;  // offset 8, size 8
  @"<MTLBuffer>" _maskBuffer;  // offset 16, size 8
  Q _maskBufferOffset;  // offset 24, size 8
  @"<MTLBuffer>" _primitiveDataBuffer;  // offset 32, size 8
  Q _primitiveDataBufferOffset;  // offset 40, size 8
  Q _primitiveDataStride;  // offset 48, size 8
  Q _primitiveDataElementSize;  // offset 56, size 8
}
  - (void).cxx_destruct;
  - (id)primitiveDataBuffer;
  - (unsigned long long)primitiveDataBufferOffset;
  - (unsigned long long)primitiveDataElementSize;
  - (unsigned long long)primitiveDataStride;
  - (void)setPrimitiveDataBuffer:(id)a0;
  - (unsigned long long)primitiveType;
  - (id)maskBuffer;
  - (unsigned long long)maskBufferOffset;
  - (unsigned long long)primitiveCount;
  - (void)setMaskBuffer:(id)a0;
  - (void)setMaskBufferOffset:(unsigned long long)a0;
  - (void)setPrimitiveCount:(unsigned long long)a0;
  - (void)setPrimitiveDataBufferOffset:(unsigned long long)a0;
  - (void)setPrimitiveDataElementSize:(unsigned long long)a0;
  - (void)setPrimitiveDataStride:(unsigned long long)a0;
@end

@interface MTLBVHPolygonGeometryDescriptor : MTLBVHGeometryDescriptor {
  Q _polygonType;  // offset 64, size 8
  @"NSArray" _vertexBuffers;  // offset 72, size 8
  Q _vertexStride;  // offset 80, size 8
  @"<MTLBuffer>" _indexBuffer;  // offset 88, size 8
  Q _indexBufferOffset;  // offset 96, size 8
  Q _indexType;  // offset 104, size 8
  Q _vertexFormat;  // offset 112, size 8
  @"<MTLBuffer>" _transformationMatrixBuffer;  // offset 120, size 8
  Q _transformationMatrixOffsetBuffer;  // offset 128, size 8
  q _transformationMatrixLayout;  // offset 136, size 8
}
  - (void).cxx_destruct;
  - (void)setIndexBuffer:(id)a0;
  - (id)indexBuffer;
  - (unsigned long long)indexBufferOffset;
  - (unsigned long long)indexType;
  - (void)setTransformationMatrixBuffer:(id)a0;
  - (id)transformationMatrixBuffer;
  - (unsigned long long)transformationMatrixBufferOffset;
  - (long long)transformationMatrixLayout;
  - (id)vertexBuffers;
  - (unsigned long long)vertexFormat;
  - (unsigned long long)vertexStride;
  - (unsigned long long)primitiveType;
  - (void)setIndexType:(unsigned long long)a0;
  - (void)setPolygonType:(unsigned long long)a0;
  - (unsigned long long)polygonType;
  - (void)setIndexBufferOffset:(unsigned long long)a0;
  - (void)setTransformationMatrixBufferOffset:(unsigned long long)a0;
  - (void)setTransformationMatrixLayout:(long long)a0;
  - (void)setVertexBuffers:(id)a0;
  - (void)setVertexFormat:(unsigned long long)a0;
  - (void)setVertexStride:(unsigned long long)a0;
@end

@interface MTLBinaryArchiveDescriptor : NSObject {
  @"NSURL" _url;  // offset 8, size 8
  Q _options;  // offset 16, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (void)setUrl:(id)a0;
  - (id)url;
  - (unsigned long long)options;
  - (void)setOptions:(unsigned long long)a0;
  - (unsigned long long)writingOptions;
  - (void)setWritingOptions:(unsigned long long)a0;
@end

@interface MTLBinaryEntry : NSObject {
  @"NSObject<OS_dispatch_data>" _data;  // offset 8, size 8
  @"NSArray" _importedLibraries;  // offset 16, size 8
  @"NSArray" _importedSymbols;  // offset 24, size 8
  @"NSArray" _linkedBitcodes;  // offset 32, size 8
  @"NSObject<OS_dispatch_data>" _bitcode;  // offset 40, size 8
  @"NSObject<OS_dispatch_data>" _airScript;  // offset 48, size 8
  @"NSObject<OS_dispatch_data>" _reflectionBlock;  // offset 56, size 8
  i _reflectionFlags;  // offset 64, size 4
  Q _binaryPosition;  // offset 72, size 8
  Q _index;  // offset 80, size 8
}
  - (void)dealloc;
  - (id)description;
  - (id)data;
  - (id)initWithData:(id)a0;
  - (id)importedSymbols;
  - (id)importedLibraries;
  - (unsigned long long)index;
  - (void)setIndex:(unsigned long long)a0;
  - (int)reflectionFlags;
  - (id)bitcode;
  - (id)reflectionBlock;
  - (void)addReflectionWithData:(id)a0 flag:(int)a1;
  - (id)airScript;
  - (unsigned long long)binaryPosition;
  - (id)initWithData:(id)a0 binaryPosition:(unsigned long long)a1;
  - (id)initWithData:(id)a0 importedSymbols:(id)a1 importedLibraries:(id)a2;
  - (id)initWithData:(id)a0 reflectionBlock:(id)a1;
  - (id)initWithData:(id)a0 reflectionBlock:(id)a1 binaryPosition:(unsigned long long)a2;
  - (void)internalInitWithData:(id)a0 reflectionBlock:(id)a1 binaryPosition:(unsigned long long)a2;
  - (id)linkedBitcodes;
  - (void)setAirScript:(id)a0;
  - (void)setBitcode:(id)a0;
  - (void)setLinkedBitcodes:(id)a0;
@end

@interface MTLBinaryKey : NSObject {
  ^v _id;  // offset 8, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (char)isEqual:(id)a0;
  // value  (undecoded encoding 'r^{?=[32C]}16@0:8': ran out of encoding)
  - (id)initWithHash:(const void *)a0;
  - (const void *)getFunctionId;
  - (char)isEqualToKey:(id)a0;
@end

@interface MTLBindingInternal : MTLArgument {
  @"NSString" _name;  // offset 40, size 8
  q _type;  // offset 48, size 8
  Q _access;  // offset 56, size 8
  Q _index;  // offset 64, size 8
  c _isUsed;  // offset 72, size 1
  Q _arrayLength;  // offset 80, size 8
  @"MTLType" _typeInfo;  // offset 88, size 8
  c _argument;  // offset 96, size 1
  c _aliasImplicitImageBlock;  // offset 97, size 1
  c _vertexDescriptorBuffer;  // offset 98, size 1
  Q _builtInType;  // offset 104, size 8
  Q _builtInDataType;  // offset 112, size 8
  Q _imageBlockKind;  // offset 120, size 8
  Q _imageBlockDataSize;  // offset 128, size 8
  @"MTLStructTypeInternal" _imageBlockMasterStructMembers;  // offset 136, size 8
  Q _aliasImplicitImageBlockRenderTarget;  // offset 144, size 8
  Q _threadgroupMemoryDataType;  // offset 152, size 8
  @"MTLStructType" _threadgroupMemoryStructType;  // offset 160, size 8
}
  - (void)dealloc;
  - (id)description;
  - (char)isEqual:(id)a0;
  - (id)name;
  - (long long)type;
  - (char)isActive;
  - (unsigned long long)bufferAlignment;
  - (unsigned long long)builtInDataType;
  - (unsigned long long)textureDataType;
  - (unsigned long long)access;
  - (unsigned long long)arrayLength;
  - (unsigned long long)bufferDataSize;
  - (id)bufferStructType;
  - (unsigned long long)builtInType;
  - (id)dataTypeDescription;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)imageBlockKind;
  - (id)imageBlockMasterStructMembers;
  - (unsigned long long)index;
  - (id)structType;
  - (unsigned long long)textureType;
  - (unsigned long long)threadgroupMemoryDataSize;
  - (unsigned long long)meshVertexCount;
  - (char)aliasImplicitImageBlock;
  - (unsigned long long)aliasImplicitImageBlockRenderTarget;
  - (unsigned long long)bufferDataType;
  - (id)bufferIndirectArgumentType;
  - (id)bufferPointerType;
  - (id)formattedDescription:(unsigned long long)a0 withPrintedTypes:(id)a1;
  - (unsigned long long)imageBlockDataSize;
  - (unsigned long long)indirectConstantAlignment;
  - (unsigned long long)indirectConstantDataSize;
  - (unsigned long long)indirectConstantDataType;
  - (id)initWithName:(id)a0 type:(unsigned long long)a1 access:(unsigned long long)a2 index:(unsigned long long)a3 active:(char)a4 arrayLength:(unsigned long long)a5;
  - (id)initWithName:(id)a0 type:(unsigned long long)a1 access:(unsigned long long)a2 index:(unsigned long long)a3 active:(char)a4 arrayLength:(unsigned long long)a5 typeDescription:(id)a6;
  - (char)isArgument;
  - (char)isDepthTexture;
  - (char)isUsed;
  - (char)isVertexDescriptorBuffer;
  - (unsigned long long)meshPrimitiveCount;
  - (id)meshPrimitiveStruct;
  - (unsigned long long)meshTopologyType;
  - (id)meshVertexStruct;
  - (unsigned long long)objectPayloadAlignment;
  - (unsigned long long)objectPayloadDataSize;
  - (void)setIsArgument:(char)a0;
  - (void)setIsUsed:(char)a0;
  - (unsigned long long)threadgroupMemoryAlignment;
  - (unsigned long long)threadgroupMemoryDataType;
  - (id)threadgroupMemoryStructType;
@end

@interface MTLBlitPassDescriptor : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
  + (id)blitPassDescriptor;
@end

@interface MTLBlitPassDescriptorInternal : MTLBlitPassDescriptor {
  {MTLBlitPassDescriptorPrivate="sampleBufferAttachments"@"MTLBlitPassSampleBufferAttachmentDescriptorArrayInternal"} _private;  // offset 8, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (const MTLBlitPassDescriptorPrivate *)_descriptorPrivate;
  - (id)sampleBufferAttachments;
  + (id)blitPassDescriptor;
@end

@interface MTLBlitPassSampleBufferAttachmentDescriptor : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLBlitPassSampleBufferAttachmentDescriptorArray : NSObject {
}
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
  - (void)setObject:(id)a0 atIndexedSubscript:(unsigned long long)a1;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLBlitPassSampleBufferAttachmentDescriptorArrayInternal : MTLBlitPassSampleBufferAttachmentDescriptorArray {
  [4@"MTLBlitPassSampleBufferAttachmentDescriptorInternal"] _sampleDescriptors;  // offset 8, size 32
}
  - (void)dealloc;
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
  - (void)setObject:(id)a0 atIndexedSubscript:(unsigned long long)a1;
  - (id)_descriptorAtIndex:(unsigned long long)a0;
@end

@interface MTLBlitPassSampleBufferAttachmentDescriptorInternal : MTLBlitPassSampleBufferAttachmentDescriptor {
  {MTLBlitPassSampleBufferAttachmentDescriptorPrivate="sampleBuffer"@"<MTLCounterSampleBuffer>""startOfEncoderSampleIndex"Q"endOfEncoderSampleIndex"Q} _private;  // offset 8, size 24
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (const MTLBlitPassSampleBufferAttachmentDescriptorPrivate *)_descriptorPrivate;
  - (unsigned long long)endOfEncoderSampleIndex;
  - (id)sampleBuffer;
  - (void)setSampleBuffer:(id)a0;
  - (unsigned long long)startOfEncoderSampleIndex;
  - (void)setEndOfEncoderSampleIndex:(unsigned long long)a0;
  - (void)setStartOfEncoderSampleIndex:(unsigned long long)a0;
@end

@interface MTLBufferBindingInternal : MTLBindingInternal {
  b15 _dataType;  // offset 168, size 2
  b1 _vertexDescriptorBuffer;  // offset 169, size 2
  S _alignment;  // offset 170, size 2
  I _dataSize;  // offset 172, size 4
  Q _pixelFormat;  // offset 176, size 8
  Q _aluType;  // offset 184, size 8
}
  - (void)dealloc;
  - (char)isEqual:(id)a0;
  - (void)setAlignment:(unsigned long long)a0;
  - (unsigned long long)bufferAlignment;
  - (unsigned long long)bufferDataSize;
  - (id)bufferStructType;
  - (id)formattedDescription:(unsigned long long)a0;
  - (id)structType;
  - (void)setDataSize:(unsigned long long)a0;
  - (unsigned long long)bufferALUType;
  - (unsigned long long)bufferDataType;
  - (id)bufferIndirectArgumentType;
  - (unsigned long long)bufferPixelFormat;
  - (id)bufferPointerType;
  - (id)initWithName:(id)a0 type:(unsigned long long)a1 access:(unsigned long long)a2 isActive:(char)a3 locationIndex:(unsigned long long)a4 arraySize:(unsigned long long)a5 dataType:(unsigned long long)a6 pixelFormat:(unsigned long long)a7 aluType:(unsigned long long)a8 isConstantBuffer:(char)a9 dataSize:(unsigned long long)a10 alignment:(unsigned long long)a11;
  - (char)isVertexDescriptorBuffer;
  - (void)setStructType:(id)a0;
  - (void)setStructType:(id)a0 doRetain:(char)a1;
  - (void)setVertexDescriptorBuffer:(char)a0;
@end

@interface MTLBufferDescriptor : NSObject {
  c _noCopy;  // offset 8, size 1
  Q _length;  // offset 16, size 8
  ^v _contents;  // offset 24, size 8
  @? _deallocator;  // offset 32, size 8
  Q _alignment;  // offset 40, size 8
  Q _resourceOptions;  // offset 48, size 8
  Q _pinnedGPUAddress;  // offset 56, size 8
  Q _parentGPUAddress;  // offset 64, size 8
  Q _parentGPUSize;  // offset 72, size 8
  Q _pointerTag;  // offset 80, size 8
  @"MTLResourceAddressRangeArray" _addressRanges;  // offset 88, size 8
  ^{__IOSurface=} _iosurface;  // offset 96, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (unsigned long long)length;
  - (void)setLength:(unsigned long long)a0;
  - (void)setAlignment:(unsigned long long)a0;
  - (unsigned long long)resourceOptions;
  - (id)addressRanges;
  - (unsigned long long)alignment;
  - (void *)contents;
  - (unsigned long long)cpuCacheMode;
  - (id /* block */)deallocator;
  - (unsigned long long)hazardTrackingMode;
  - (__IOSurface *)iosurface;
  - (char)noCopy;
  - (unsigned long long)parentGPUAddress;
  - (unsigned long long)parentGPUSize;
  - (void)setParentGPUAddress:(unsigned long long)a0;
  - (void)setParentGPUSize:(unsigned long long)a0;
  - (void)setResourceOptions:(unsigned long long)a0;
  - (unsigned long long)storageMode;
  - (void)setContents:(void *)a0;
  - (void)setStorageMode:(unsigned long long)a0;
  - (void)setCpuCacheMode:(unsigned long long)a0;
  - (void)setHazardTrackingMode:(unsigned long long)a0;
  - (void)setDeallocator:(id /* block */)a0;
  - (unsigned long long)pinnedGPUAddress;
  - (unsigned long long)pointerTag;
  - (void)setAddressRanges:(id)a0;
  - (void)setIosurface:(__IOSurface *)a0;
  - (void)setNoCopy:(char)a0;
  - (void)setPinnedGPUAddress:(unsigned long long)a0;
  - (void)setPointerTag:(unsigned long long)a0;
@end

@interface MTLBufferLayoutDescriptor : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (char)isEqual:(id)a0;
  - (char)isStrideDynamic;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLBufferLayoutDescriptorArray : NSObject {
}
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
  - (void)setObject:(id)a0 atIndexedSubscript:(unsigned long long)a1;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLBufferLayoutDescriptorArrayInternal : MTLBufferLayoutDescriptorArray {
  [31@"MTLBufferLayoutDescriptorInternal"] _descriptors;  // offset 8, size 248
}
  - (void)dealloc;
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
  - (void)setObject:(id)a0 atIndexedSubscript:(unsigned long long)a1;
@end

@interface MTLBufferLayoutDescriptorInternal : MTLBufferLayoutDescriptor {
  Q _stride;  // offset 8, size 8
  Q _stepFunction;  // offset 16, size 8
  Q _instanceStepRate;  // offset 24, size 8
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)init;
  - (unsigned long long)stride;
  - (void)setStepFunction:(unsigned long long)a0;
  - (void)setStride:(unsigned long long)a0;
  - (char)isStrideDynamic;
  - (void)setStepRate:(unsigned long long)a0;
  - (unsigned long long)stepFunction;
  - (unsigned long long)stepRate;
@end

@interface MTLBufferRelocation : NSObject {
  @"NSString" _symbolName;  // offset 8, size 8
  @"<MTLBuffer>" _buffer;  // offset 16, size 8
  Q _offset;  // offset 24, size 8
}
  - (void)dealloc;
  - (id)buffer;
  - (id)initWithSymbolName:(id)a0 buffer:(id)a1 offset:(unsigned long long)a2;
  - (unsigned long long)offset;
  - (id)symbolName;
@end

@interface MTLBuiltInArgument : MTLBindingInternal {
  S _builtInType;  // offset 168, size 2
  S _builtInDataType;  // offset 170, size 2
}
  - (char)isEqual:(id)a0;
  - (unsigned long long)builtInDataType;
  - (unsigned long long)builtInType;
  - (id)formattedDescription:(unsigned long long)a0;
  - (id)initWithName:(id)a0 type:(unsigned long long)a1 access:(unsigned long long)a2 active:(char)a3 index:(unsigned long long)a4 dataType:(unsigned long long)a5 builtInType:(unsigned long long)a6;
@end

@interface MTLBuiltInMeshArgument : MTLBindingInternal {
  S _builtInType;  // offset 168, size 2
  S _builtInDataType;  // offset 170, size 2
  S _meshVertexCount;  // offset 172, size 2
  S _meshPrimitiveCount;  // offset 174, size 2
  S _meshTopologyType;  // offset 176, size 2
  @"MTLStructTypeInternal" _meshVertexStruct;  // offset 184, size 8
  @"MTLStructTypeInternal" _meshPrimitiveStruct;  // offset 192, size 8
}
  - (void)dealloc;
  - (char)isEqual:(id)a0;
  - (unsigned long long)builtInDataType;
  - (unsigned long long)builtInType;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)meshVertexCount;
  - (id)initWithName:(id)a0 type:(unsigned long long)a1 access:(unsigned long long)a2 active:(char)a3 index:(unsigned long long)a4 dataType:(unsigned long long)a5 builtInType:(unsigned long long)a6 meshVertexStructType:(id)a7 meshPrimitiveStructType:(id)a8 meshVertexCount:(unsigned short)a9 meshPrimitiveCount:(unsigned short)a10 meshTopologyType:(unsigned long long)a11;
  - (unsigned long long)meshPrimitiveCount;
  - (id)meshPrimitiveStruct;
  - (unsigned long long)meshTopologyType;
  - (id)meshVertexStruct;
@end

@interface MTLCaptureDescriptor : NSObject {
  @ _captureObject;  // offset 8, size 8
  q _destination;  // offset 16, size 8
  @"NSURL" _outputURL;  // offset 24, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (void)setDestination:(long long)a0;
  - (long long)destination;
  - (void)setCaptureObject:(id)a0;
  - (void)setOutputURL:(id)a0;
  - (id)outputURL;
  - (id)captureObject;
@end

@interface MTLCaptureManager : NSObject {
  c _isCapturing;  // offset 8, size 1
  @"<MTLCaptureScope>" _defaultCaptureScope;  // offset 16, size 8
}
  - (void)dealloc;
  - (char)isCapturing;
  - (id)newCaptureScopeWithCommandQueue:(id)a0;
  - (char)startCaptureWithDescriptor:(id)a0 error:(id *)a1;
  - (void)stopCapture;
  - (char)supportsDestination:(long long)a0;
  - (id)defaultCaptureScope;
  - (id)newCaptureScopeWithDevice:(id)a0;
  - (void)notifyPostPresentHandoffSPI;
  - (void)notifySubmissionForEyeSPI:(unsigned long long)a0 iosurface:(__IOSurface *)a1 bounds:(const MTLVRTextureBounds *)a2 submitFlags:(unsigned long long)a3;
  - (void)setDefaultCaptureScope:(id)a0;
  - (void)startCaptureWithCommandQueue:(id)a0;
  - (void)startCaptureWithDevice:(id)a0;
  - (void)startCaptureWithScope:(id)a0;
  + (id)sharedCaptureManager;
@end

@interface MTLCaptureScope : _MTLObjectWithLabel {
  @"<MTLDevice>" _device;  // offset 24, size 8
  @"<MTLCommandQueue>" _commandQueue;  // offset 32, size 8
}
  - (void)dealloc;
  - (id)commandQueue;
  - (id)device;
  - (void)beginScope;
  - (void)endScope;
  - (id)initWithDevice:(id)a0 commandQueue:(id)a1;
@end

@interface MTLCommandBufferDescriptor : NSObject {
  @"<MTLLogState>" _logState;  // offset 8, size 8
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)logState;
  - (void)setLogState:(id)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLCommandQueueDescriptor : NSObject {
  Q _maxCommandBufferCount;  // offset 8, size 8
  @"<MTLLogState>" _logState;  // offset 16, size 8
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)maxCommandBufferCount;
  - (void)reset;
  - (void)setMaxCommandBufferCount:(unsigned long long)a0;
  - (id)logState;
  - (void)setLogState:(id)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
  + (id)commandQueueDescriptor;
@end

@interface MTLCommandQueueDescriptorInternal : MTLCommandQueueDescriptor {
  Q _maxCommandBufferCount;  // offset 24, size 8
  Q _qosLevel;  // offset 32, size 8
  @"NSObject<OS_dispatch_queue>" _commitQueue;  // offset 40, size 8
  c _commitSynchronously;  // offset 48, size 1
  @"NSObject<OS_dispatch_queue>" _completionQueue;  // offset 56, size 8
  c _disableCrossQueueHazardTracking;  // offset 64, size 1
  c _disableAsyncCompletionDispatch;  // offset 65, size 1
  c _openGLQueue;  // offset 66, size 1
  Q _devicePartition;  // offset 72, size 8
  c _disableIOFencing;  // offset 80, size 1
  c _enableLowLatencySignalSharedEvent;  // offset 81, size 1
  c _enableLowLatencyWaitSharedEvent;  // offset 82, size 1
  c _lockParameterBufferSizeToMax;  // offset 83, size 1
  @"<MTLLogState>" _logState;  // offset 88, size 8
  c _commitsWithQoS;  // offset 96, size 1
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (id)init;
  - (id)completionQueue;
  - (char)disableCrossQueueHazardTracking;
  - (id)commitQueue;
  - (char)commitSynchronously;
  - (char)commitsWithQoS;
  - (id)formattedDescription:(unsigned long long)a0;
  - (char)isOpenGLQueue;
  - (unsigned long long)maxCommandBufferCount;
  - (unsigned long long)qosLevel;
  - (void)setCompletionQueue:(id)a0;
  - (void)setMaxCommandBufferCount:(unsigned long long)a0;
  - (unsigned long long)devicePartition;
  - (void)setCommitQueue:(id)a0;
  - (char)enableLowLatencyWaitSharedEvent;
  - (char)disableAsyncCompletionDispatch;
  - (char)disableIOFencing;
  - (char)enableLowLatencySignalSharedEvent;
  - (char)lockParameterBufferSizeToMax;
  - (id)logState;
  - (void)setCommitSynchronously:(char)a0;
  - (void)setCommitsWithQoS:(char)a0;
  - (void)setDevicePartition:(unsigned long long)a0;
  - (void)setDisableAsyncCompletionDispatch:(char)a0;
  - (void)setDisableCrossQueueHazardTracking:(char)a0;
  - (void)setDisableIOFencing:(char)a0;
  - (void)setEnableLowLatencySignalSharedEvent:(char)a0;
  - (void)setEnableLowLatencyWaitSharedEvent:(char)a0;
  - (void)setIsOpenGLQueue:(char)a0;
  - (void)setLockParameterBufferSizeToMax:(char)a0;
  - (void)setLogState:(id)a0;
  - (void)setQosLevel:(unsigned long long)a0;
@end

@interface MTLCompileFunctionRequestData : NSObject {
  c _sync;  // offset 8, size 1
  @"MTLFunction" _function;  // offset 16, size 8
  Q _functionOptions;  // offset 24, size 8
  Q _pipelineOptions;  // offset 32, size 8
  @"NSObject<OS_dispatch_data>" _frameworkData;  // offset 40, size 8
  @"NSObject<OS_dispatch_data>" _driverKeyData;  // offset 48, size 8
  @"NSObject<OS_dispatch_data>" _airScript;  // offset 56, size 8
  @"NSObject<OS_dispatch_data>" _archiverId;  // offset 64, size 8
  @"<MTLPipelineCache>" _pipelineCache;  // offset 72, size 8
  {?="key"[32C]} _archiveHashKey;  // offset 80, size 32
  @"<MTLBinaryArchive>" _destinationBinaryArchive;  // offset 112, size 8
  @"NSArray" _binaryArchives;  // offset 120, size 8
  @"NSArray" _visibleFunctions;  // offset 128, size 8
  @"NSArray" _privateVisibleFunctions;  // offset 136, size 8
  @"NSDictionary" _visibleFunctionGroups;  // offset 144, size 8
  c _meshShaderEmulatorEnabled;  // offset 152, size 1
  c _emulatorGeneratesVertexShader;  // offset 153, size 1
  c _emulatorLowersFragmentShader;  // offset 154, size 1
  I _emulatorMaxVertexAmplificationCount;  // offset 156, size 4
  I _maxAccelerationStructureTraversalDepth;  // offset 160, size 4
  Q _timeoutInSeconds;  // offset 168, size 8
  @"NSDictionary" _gpuCompilerSPIOptions;  // offset 176, size 8
  {?="key"[32C]} _vendorPluginFunctionId;  // offset 184, size 32
}
  - (void)dealloc;
  - (unsigned long long)pipelineOptions;
  - (id)binaryArchives;
  - (id)function;
  - (id)gpuCompilerSPIOptions;
  - (unsigned int)maxAccelerationStructureTraversalDepth;
  - (id)pipelineCache;
  - (void)setBinaryArchives:(id)a0;
  - (void)setFunction:(id)a0;
  - (void)setGpuCompilerSPIOptions:(id)a0;
  - (void)setPipelineOptions:(unsigned long long)a0;
  - (char)sync;
  - (void)setSync:(char)a0;
  - (unsigned long long)functionOptions;
  - (id)airScript;
  // archiveHashKey  (undecoded encoding '{?=[32C]}16@0:8': ran out of encoding)
  - (id)archiverId;
  - (id)destinationBinaryArchive;
  - (id)driverKeyData;
  - (char)emulatorGeneratesVertexShader;
  - (char)emulatorLowersFragmentShader;
  - (unsigned int)emulatorMaxVertexAmplificationCount;
  - (id)frameworkData;
  - (char)meshShaderEmulatorEnabled;
  - (id)privateVisibleFunctions;
  - (void)setAirScript:(id)a0;
  // setArchiveHashKey:  (undecoded encoding 'v48@0:8{?=[32C]}16': ran out of encoding)
  - (void)setArchiverId:(id)a0;
  - (void)setDestinationBinaryArchive:(id)a0;
  - (void)setDriverKeyData:(id)a0;
  - (void)setEmulatorGeneratesVertexShader:(char)a0;
  - (void)setEmulatorLowersFragmentShader:(char)a0;
  - (void)setEmulatorMaxVertexAmplificationCount:(unsigned int)a0;
  - (void)setFrameworkData:(id)a0;
  - (void)setFunctionOptions:(unsigned long long)a0;
  - (void)setMaxAccelerationStructureTraversalDepth:(unsigned int)a0;
  - (void)setMeshShaderEmulatorEnabled:(char)a0;
  - (void)setPipelineCache:(id)a0;
  - (void)setPrivateVisibleFunctions:(id)a0;
  - (void)setTimeoutInSeconds:(unsigned long long)a0;
  // setVendorPluginFunctionId:  (undecoded encoding 'v48@0:8{?=[32C]}16': ran out of encoding)
  - (void)setVisibleFunctionGroups:(id)a0;
  - (void)setVisibleFunctions:(id)a0;
  - (unsigned long long)timeoutInSeconds;
  // vendorPluginFunctionId  (undecoded encoding '{?=[32C]}16@0:8': ran out of encoding)
  - (id)visibleFunctionGroups;
  - (id)visibleFunctions;
  + (id)newVisibleRequestWithFunction:(id)a0 descriptor:(id)a1;
@end

@interface MTLCompileOptions : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLCompileOptionsInternal : MTLCompileOptions {
  c _userSetLanguageVersion;  // offset 8, size 1
  @"NSDictionary" _preprocessorMacros;  // offset 16, size 8
  q _mathMode;  // offset 24, size 8
  q _mathFloatingPointFunctions;  // offset 32, size 8
  c _framebufferReadEnabled;  // offset 40, size 1
  c _tracingEnabled;  // offset 41, size 1
  c _debuggingEnabled;  // offset 42, size 1
  Q _languageVersion;  // offset 48, size 8
  c _compileTimeStatisticsEnabled;  // offset 56, size 1
  @"NSString" _additionalCompilerArguments;  // offset 64, size 8
  C _sourceLanguage;  // offset 72, size 1
  q _libraryType;  // offset 80, size 8
  @"NSArray" _libraries;  // offset 88, size 8
  @"NSString" _installName;  // offset 96, size 8
  c _preserveInvariance;  // offset 104, size 1
  q _optimizationLevel;  // offset 112, size 8
  q _compileSymbolVisibility;  // offset 120, size 8
  c _allowReferencingUndefinedSymbols;  // offset 128, size 1
  Q _maxTotalThreadsPerThreadgroup;  // offset 136, size 8
  c _enableLogging;  // offset 144, size 1
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (void)setAdditionalCompilerArguments:(id)a0;
  - (id)additionalCompilerArguments;
  - (id)formattedDescription:(unsigned long long)a0;
  - (id)installName;
  - (id)libraries;
  - (unsigned long long)maxTotalThreadsPerThreadgroup;
  - (void)setLibraries:(id)a0;
  - (void)setTracingEnabled:(char)a0;
  - (char)fastMathEnabled;
  - (unsigned long long)languageVersion;
  - (void)setLibraryType:(long long)a0;
  - (void)setInstallName:(id)a0;
  - (char)allowReferencingUndefinedSymbols;
  - (long long)compileSymbolVisibility;
  - (char)compileTimeStatisticsEnabled;
  - (char)debuggingEnabled;
  - (char)enableLogging;
  - (id)exportDictionary;
  - (char)framebufferReadEnabled;
  - (void)importDictionary:(id)a0;
  - (long long)libraryType;
  - (long long)mathFloatingPointFunctions;
  - (long long)mathMode;
  - (long long)optimizationLevel;
  - (id)preprocessorMacros;
  - (char)preserveInvariance;
  - (void)setAllowReferencingUndefinedSymbols:(char)a0;
  - (void)setCompileSymbolVisibility:(long long)a0;
  - (void)setCompileTimeStatisticsEnabled:(char)a0;
  - (void)setDebuggingEnabled:(char)a0;
  - (void)setEnableLogging:(char)a0;
  - (void)setFastMathEnabled:(char)a0;
  - (void)setFramebufferReadEnabled:(char)a0;
  - (void)setLanguageVersion:(unsigned long long)a0;
  - (void)setMathFloatingPointFunctions:(long long)a0;
  - (void)setMathMode:(long long)a0;
  - (void)setMaxTotalThreadsPerThreadgroup:(unsigned long long)a0;
  - (void)setOptimizationLevel:(long long)a0;
  - (void)setPreprocessorMacros:(id)a0;
  - (void)setPreserveInvariance:(char)a0;
  - (void)setSourceLanguage:(unsigned char)a0;
  - (unsigned char)sourceLanguage;
  - (char)tracingEnabled;
@end

@interface MTLCompiler : NSObject {
  @"_MTLDevice" _device;  // offset 8, size 8
  @"NSString" _pluginPath;  // offset 16, size 8
  @"NSObject<OS_dispatch_queue>" _compilerQueue;  // offset 24, size 8
  ^{MTLCompilerConnectionManager=^^?iBi} _compilerConnectionManager;  // offset 32, size 8
  I _compilerId;  // offset 40, size 4
  Q _compilerFlags;  // offset 48, size 8
  {shared_ptr<MTLCompilerCache>="__ptr_"^{MTLCompilerCache}"__cntrl_"^{__shared_weak_count}} _shaderCache;  // offset 56, size 16
}
  - (void)dealloc;
  - (void).cxx_destruct;
  - (id).cxx_construct;
  - (void)allowLibrariesFromOtherPlatforms;
  - (void *)getShaderCacheKeys;
  - (?)libraryCacheStats;
  - (void)newPrecompiledComputePipelineStateWithDescriptor:(id)a0 options:(unsigned long long)a1 pipelineCache:(id)a2 completionHandler:(id /* block */)a3;
  - (void)newPrecompiledRenderPipelineStateWithDescriptor:(id)a0 options:(unsigned long long)a1 pipelineCache:(id)a2 completionHandler:(id /* block */)a3;
  - (?)pipelineCacheStats;
  - (void)unloadShaderCaches;
  - (id)downgradeFunctionRequest:(const MTLCompilerFunctionRequest *)a0 targetLLVMVersion:(unsigned int)a1 frameworkData:(void *)a2 error:(id *)a3;
  // getFunctionId:airScript:vendorPluginFunctionId:bitcodeHashList:  (undecoded encoding '{MTLHashKey={MTLHashMask<4>=QQC}{?=[32C]}{vector<MTLUINT256_t, std::allocator<MTLUINT256_t>>=^{?}^{?}{__compressed_pair<MTLUINT256_t *, std::allocator<MTLUINT256_t>>=^{?}}}}48@0:8@16r^v24^{?=[32C]}32^v40': ran out of encoding)
  - (char)addComputePipelineStateWithDescriptor:(id)a0 destinationBinaryArchive:(id)a1 options:(unsigned long long)a2 error:(id *)a3;
  // addFunctionKeys:function:driverData:frameworkData:compilerOptions:  (undecoded encoding 'v52@0:8^{RequiredFunctionKeys=[8@][8@]}16@24@32@40i48': ran out of encoding)
  - (void)addLegacyCompiledOutput:(id)a0 cachedCompiledOutput:(id)a1 importedSymbols:(id)a2 importedLibraries:(id)a3 hashKey:(id)a4 type:(char)a5 functionCache:(shared_ptr<MultiLevelBinaryCache>)a6;
  - (void)addLegacyCompiledOutput:(id)a0 importedSymbols:(id)a1 importedLibraries:(id)a2 hashKey:(id)a3 type:(char)a4 functionCache:(shared_ptr<MultiLevelBinaryCache>)a5;
  - (char)addMeshRenderPipelineStateWithDescriptor:(id)a0 destinationBinaryArchive:(id)a1 options:(unsigned long long)a2 error:(id *)a3;
  - (char)addRenderPipelineStateWithDescriptor:(id)a0 destinationBinaryArchive:(id)a1 options:(unsigned long long)a2 error:(id *)a3;
  - (char)addTileRenderPipelineStateWithDescriptor:(id)a0 destinationBinaryArchive:(id)a1 options:(unsigned long long)a2 error:(id *)a3;
  - (void)cacheLegacyCompilerData:(void *)a0 cachedData:(void *)a1 hashMap:(void *)a2 libraryData:(void *)a3 functionCache:(shared_ptr<MultiLevelBinaryCache>)a4;
  - (void)compileDynamicLibraryWithDescriptor:(id)a0 computePipelineDescriptor:(id)a1 completionHandler:(id /* block */)a2;
  - (id)compileDynamicLibraryWithDescriptor:(id)a0 computePipelineDescriptor:(id)a1 error:(id *)a2;
  - (void)compileFunction:(id)a0 frameworkData:(id)a1 driverKeyData:(id)a2 options:(unsigned long long)a3 pipelineCache:(id)a4 completionHandler:(id /* block */)a5;
  - (void)compileFunction:(id)a0 frameworkData:(id)a1 driverKeyData:(id)a2 options:(unsigned long long)a3 pipelineCache:(id)a4 sync:(bool)a5 completionHandler:(id /* block */)a6;
  - (void)compileFunction:(id)a0 serializedData:(id)a1 stateData:(id)a2 options:(unsigned long long)a3 completionHandler:(id /* block */)a4;
  - (void)compileFunction:(id)a0 serializedPipelineData:(id)a1 stateData:(id)a2 linkDataSize:(unsigned long long)a3 frameworkLinking:(char)a4 options:(unsigned int)a5 pipelineCache:(id)a6 sync:(bool)a7 completionHandler:(id /* block */)a8;
  - (void)compileFunction:(id)a0 serializedPipelineData:(id)a1 stateData:(id)a2 linkDataSize:(unsigned long long)a3 frameworkLinking:(char)a4 options:(unsigned int)a5 sync:(bool)a6 completionHandler:(id /* block */)a7;
  - (void)compileFunction:(id)a0 visibleFunctions:(id)a1 privateVisibleFunctions:(id)a2 visibleFunctionGroups:(id)a3 frameworkData:(id)a4 driverKeyData:(id)a5 options:(unsigned long long)a6 pipelineCache:(id)a7 sync:(bool)a8 completionHandler:(id /* block */)a9;
  - (void)compileFunction:(id)a0 visibleFunctions:(id)a1 visibleFunctionGroups:(id)a2 frameworkData:(id)a3 driverKeyData:(id)a4 options:(unsigned long long)a5 pipelineCache:(id)a6 sync:(bool)a7 completionHandler:(id /* block */)a8;
  - (void)compileFunctionRequest:(id)a0 completionHandler:(id /* block */)a1;
  - (void)compileFunctionRequestInternal:(id)a0 frameworkLinking:(char)a1 linkDataSize:(unsigned long long)a2 reflectionOnly:(char)a3 completionHandler:(id /* block */)a4;
  - (void)compileLibraryRequest:(MTLCompileLibraryRequestData)a0 completionHandler:(id /* block */)a1;
  - (void)compileRequest:(id)a0 binaryArchives:(id)a1 failOnBinaryArchiveMiss:(bool)a2 pipelineCache:(id)a3 sync:(bool)a4 completionHandler:(id /* block */)a5;
  - (void)compileRequest:(id)a0 binaryArchives:(id)a1 sync:(bool)a2 completionHandler:(id /* block */)a3;
  - (void)compileRequest:(id)a0 completionHandler:(id /* block */)a1;
  - (void)compileRequest:(id)a0 pipelineCache:(id)a1 completionHandler:(id /* block */)a2;
  - (void)compileRequest:(id)a0 pipelineCache:(id)a1 sync:(bool)a2 completionHandler:(id /* block */)a3;
  - (void)compileRequestInternal:(id)a0 binaryArchives:(id)a1 failOnBinaryArchiveMiss:(bool)a2 pipelineCache:(id)a3 sync:(bool)a4 completionHandler:(id /* block */)a5;
  - (void)compileStatelessFunctionRequest:(id)a0 reflectionOnly:(char)a1 completionHandler:(id /* block */)a2;
  - (MTLCompilerConnectionManager *)compilerConnectionManager;
  - (unsigned long long)compilerFlags;
  - (unsigned int)compilerId;
  - (id)compilerQueue;
  - (VariantEntry *)computeVariantEntryWithDescriptor:(id)a0 airDescriptor:(id)a1 options:(unsigned long long)a2 serializedComputeDataDescriptor:(id)a3 asyncCompile:(bool)a4 pipelineCache:(id)a5 destinationBinaryArchive:(id)a6 computeProgram:(MTLProgramObject * *)a7 kernelDriverCompileTimeData:(id *)a8 compileTimeStatistics:(id)a9;
  - (char)copyShaderCacheToPath:(id)a0;
  - (void)createBinaryArchiveAsRecompileTarget:(char)a0 completionHandler:(id /* block */)a1;
  - (void)createBinaryArchiveWithCompletionHanlder:(id /* block */)a0;
  - (id)createErrorMessageWithRequest:(id)a0 key:(id)a1 cacheType:(const char *)a2 itemLookedFor:(const char *)a3;
  - (id)createMeshStageAndLinkPipelineWithFragment:(void *)a0 fragmentVariant:(id)a1 objectFunction:(id)a2 serializedObjectDescriptor:(id)a3 meshFunction:(id)a4 serializedMeshDescriptor:(id)a5 descriptor:(id)a6 airDescriptor:(id)a7 destinationArchive:(id)a8 options:(unsigned long long)a9 reflection:(id *)a10 compileStatistics:(id)a11 fragmentCompileTimeData:(id)a12 pipelineArchiverId:(id)a13 error:(id *)a14 completionHandler:(id /* block */)a15;
  - (id)createVertexStageAndLinkPipelineWithFragment:(void *)a0 fragmentVariant:(id)a1 vertexFunction:(id)a2 serializedVertexDescriptor:(id)a3 descriptor:(id)a4 airDescriptor:(id)a5 destinationArchive:(id)a6 options:(unsigned long long)a7 reflection:(id *)a8 compileStatistics:(id)a9 fragmentCompileTimeData:(id)a10 pipelineArchiverId:(id)a11 error:(id *)a12 completionHandler:(id /* block */)a13;
  - (bool)downgradeRequest:(MTLCompilerFunctionRequest *)a0 frameworkData:(void *)a1 error:(id *)a2;
  - (void)generateMachOWithID:(const char *)a0 binaryEntries:(shared_ptr<std::vector<machOEntry>>)a1 machOSpecializedData:(const void *)a2 machOType:(int)a3 Path:(id)a4 platform:(unsigned long long)a5 bitcodeList:(shared_ptr<std::unordered_map<MTLUINT256_t, NSObject<OS_dispatch_data> *, UnorderedContainerHash, UnorderedContainerHash>>)a6 completionHandler:(id /* block */)a7;
  // getBuiltInFunctionId:  (undecoded encoding '{MTLHashKey={MTLHashMask<4>=QQC}{?=[32C]}{vector<MTLUINT256_t, std::allocator<MTLUINT256_t>>=^{?}^{?}{__compressed_pair<MTLUINT256_t *, std::allocator<MTLUINT256_t>>=^{?}}}}24@0:8^{?=[32C]}16': ran out of encoding)
  - (void *)getDataForScript:(const void *)a0 device:(id)a1 function:(id)a2 functionType:(unsigned long long)a3 compilerOptions:(char * *)a4 compilerOptionsSize:(unsigned long long)a5 compiledNextStageVariant:(id)a6 dataSize:(unsigned long long *)a7;
  // getFunctionId:  (undecoded encoding '{MTLHashKey={MTLHashMask<4>=QQC}{?=[32C]}{vector<MTLUINT256_t, std::allocator<MTLUINT256_t>>=^{?}^{?}{__compressed_pair<MTLUINT256_t *, std::allocator<MTLUINT256_t>>=^{?}}}}24@0:8@16': ran out of encoding)
  // getFunctionId:airScript:vendorPluginFunctionId:  (undecoded encoding '{MTLHashKey={MTLHashMask<4>=QQC}{?=[32C]}{vector<MTLUINT256_t, std::allocator<MTLUINT256_t>>=^{?}^{?}{__compressed_pair<MTLUINT256_t *, std::allocator<MTLUINT256_t>>=^{?}}}}40@0:8@16r^v24^{?=[32C]}32': ran out of encoding)
  - (void *)getFunctionKeyWithRenderPipelineDescriptor:(id)a0 options:(unsigned long long)a1 unfilteredOptions:(unsigned long long)a2 airScript:(const void *)a3 function:(id)a4 functionType:(unsigned long long)a5 compiledNextStageVariant:(id)a6 keySize:(unsigned long long *)a7;
  - (void *)getFunctionKeyWithRenderPipelineDescriptor:(id)a0 options:(unsigned long long)a1 unfilteredOptions:(unsigned long long)a2 airScript:(const void *)a3 function:(id)a4 functionType:(unsigned long long)a5 compiledNextStageVariant:(id)a6 keySize:(unsigned long long *)a7 functionDriverData:(void * *)a8 functionDriverSize:(unsigned long long *)a9;
  // getGPUCompilerHashForScript:type:  (undecoded encoding '{?=[32C]}32@0:8r^v16Q24': ran out of encoding)
  - (void *)getHashForScript:(const void *)a0 device:(id)a1 function:(id)a2 functionType:(unsigned long long)a3 compilerOptions:(char * *)a4 compilerOptionsSize:(unsigned long long)a5 compiledNextStageVariant:(id)a6;
  // getProgramObject:destinationArchive:sourceBinaryArchives:variantKey:requiredKeys:failOnMiss:  (undecoded encoding '^v60@0:8@16@24@32r^{VariantKey=^v^vQQ@^vQ}40r^{RequiredFunctionKeys=[8@][8@]}48c56': ran out of encoding)
  // getProgramObjectForFunction:variantKey:requiredKeys:sourceBinaryArchives:  (undecoded encoding '^v48@0:8@16r^{VariantKey=^v^vQQ@^vQ}24r^{RequiredFunctionKeys=[8@][8@]}32@40': ran out of encoding)
  // hashKeyForLibraryRequest:  (undecoded encoding '{?=[32C]}24@0:8^{MTLCompileLibraryRequestData=B@I@@}16': ran out of encoding)
  // hashKeyForStatelessCompilationRequest:  (undecoded encoding '{?=[32C]}24@0:8@16': ran out of encoding)
  // initWithTargetData:cacheUUID:pluginPath:device:compilerFlags:  (undecoded encoding '@56@0:8@16^{?=[32C]}24@32@40Q48': ran out of encoding)
  - (void)initializeFunctionRequestScriptAndFunctionId:(id)a0 script:(const void *)a1 driverCompilerOptions:(id)a2 compiledNextStageVariant:(id)a3;
  // initializeVendorPluginFunctionId:airScript:driverCompilerOptions:compiledNextStageVariant:vendorPlugin:  (undecoded encoding 'B56@0:8@16r^v24@32@40^{?=[32C]}48': ran out of encoding)
  - (id)newComputePipelineStateWithDescriptor:(id)a0 options:(unsigned long long)a1 reflection:(id *)a2 error:(id *)a3 completionHandler:(id /* block */)a4;
  - (id)newComputePipelineStateWithDescriptorInternal:(id)a0 options:(unsigned long long)a1 pipelineCache:(id)a2 destinationBinaryArchive:(id)a3 reflection:(id *)a4 error:(id *)a5 completionHandler:(id /* block */)a6;
  - (id)newLinkedFunctionsBitcodeFromRequest:(id)a0 hashKey:(void *)a1;
  - (id)newRenderPipelineStateWithDescriptor:(id)a0 options:(unsigned long long)a1 reflection:(id *)a2 error:(id *)a3 completionHandler:(id /* block */)a4;
  - (id)newRenderPipelineStateWithDescriptorInternal:(id)a0 options:(unsigned long long)a1 reflection:(id *)a2 destinationBinaryArchive:(id)a3 error:(id *)a4 completionHandler:(id /* block */)a5;
  - (id)newRenderPipelineStateWithTileDescriptor:(id)a0 options:(unsigned long long)a1 reflection:(id *)a2 error:(id *)a3 completionHandler:(id /* block */)a4;
  - (id)newRenderPipelineStateWithTileDescriptorInternal:(id)a0 options:(unsigned long long)a1 reflection:(id *)a2 destinationBinaryArchive:(id)a3 error:(id *)a4 completionHandler:(id /* block */)a5;
  - (id)pipelineStateWithVariant:(VariantEntry *)a0 descriptor:(id)a1 options:(unsigned long long)a2 computeProgram:(void *)a3 kernelDriverCompileTimeData:(id)a4 serializedComputeDataDescriptor:(id)a5 compileTimeStatistics:(id)a6 reflection:(id *)a7 error:(id *)a8 completionHandler:(id /* block */)a9;
  - (id)pluginPath;
  - (void)reflectionWithFunction:(id)a0 options:(unsigned long long)a1 completionHandler:(id /* block */)a2;
  - (void)reflectionWithFunction:(id)a0 options:(unsigned long long)a1 sync:(char)a2 binaryArchives:(id)a3 completionHandler:(id /* block */)a4;
  - (void)reflectionWithFunction:(id)a0 options:(unsigned long long)a1 sync:(char)a2 completionHandler:(id /* block */)a3;
  - (void)reflectionWithFunction:(id)a0 options:(unsigned long long)a1 sync:(char)a2 pipelineLibrary:(id)a3 binaryArchives:(id)a4 completionHandler:(id /* block */)a5;
  - (void)reflectionWithFunction:(id)a0 options:(unsigned long long)a1 sync:(char)a2 pipelineLibrary:(id)a3 completionHandler:(id /* block */)a4;
  - (void)releaseCompilerOutputBlocks:(void *)a0;
  - (void)releaseCompilerOutputBlocks:(void *)a0 hashMap:(void *)a1;
  - (void)releaseHashMaps:(void *)a0;
  - (id)renderPipelineStateWithTileVariant:(VariantEntry *)a0 descriptor:(id)a1 options:(unsigned long long)a2 tileProgram:(void *)a3 kernelDriverCompileTimeData:(id)a4 serializedTileDataDescriptor:(id)a5 compileTimeStatistics:(id)a6 reflection:(id *)a7 error:(id *)a8 completionHandler:(id /* block */)a9;
  // requiredKeysForFunction:variantKey:frameworkData:compilerOptions:driverCompilerOptions:airScript:archives:compiledNextStageVariant:  (undecoded encoding '{RequiredFunctionKeys=[8@][8@]}76@0:8@16r^{VariantKey=^v^vQQ@^vQ}24@32i40@44r^v52@60@68': ran out of encoding)
  // statelessBackendCompileRequestInternal:sync:compilerHash:reflectionOnly:completionHandler:  (undecoded encoding 'v48@0:8^{MTLCompilerFunctionRequest=^^?i@QIIIII@@III@@Q@@@@iBIB*^v@Q@@}16c24r^{?=[32C]}28c36@?40': ran out of encoding)
  - (VariantEntry *)tileVariantEntryWithDescriptor:(id)a0 airDescriptor:(id)a1 options:(unsigned long long)a2 serializedTileDataDescriptor:(id)a3 asyncCompile:(bool)a4 destinationBinaryArchive:(id)a5 tileProgram:(MTLProgramObject * *)a6 kernelDriverCompileTimeData:(id *)a7 compileTimeStatistics:(id)a8;
  - (char)validateLanguageAndAIRVersionForFunction:(id)a0 completionHandler:(id /* block */)a1;
@end

@interface MTLComputePassDescriptor : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
  + (id)computePassDescriptor;
@end

@interface MTLComputePassDescriptorInternal : MTLComputePassDescriptor {
  {MTLComputePassDescriptorPrivate="dispatchType"Q"sampleBufferAttachments"@"MTLComputePassSampleBufferAttachmentDescriptorArrayInternal""substreamCount"I"allowCommandEncoderCoalescing"c} _private;  // offset 8, size 24
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (const MTLComputePassDescriptorPrivate *)_descriptorPrivate;
  - (unsigned long long)dispatchType;
  - (id)sampleBufferAttachments;
  - (unsigned int)substreamCount;
  - (char)allowCommandEncoderCoalescing;
  - (void)setAllowCommandEncoderCoalescing:(char)a0;
  - (void)setDispatchType:(unsigned long long)a0;
  - (void)setSubstreamCount:(unsigned int)a0;
  + (id)computePassDescriptor;
@end

@interface MTLComputePassSampleBufferAttachmentDescriptor : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLComputePassSampleBufferAttachmentDescriptorArray : NSObject {
}
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
  - (void)setObject:(id)a0 atIndexedSubscript:(unsigned long long)a1;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLComputePassSampleBufferAttachmentDescriptorArrayInternal : MTLComputePassSampleBufferAttachmentDescriptorArray {
  [4@"MTLComputePassSampleBufferAttachmentDescriptorInternal"] _sampleDescriptors;  // offset 8, size 32
}
  - (void)dealloc;
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
  - (void)setObject:(id)a0 atIndexedSubscript:(unsigned long long)a1;
  - (id)_descriptorAtIndex:(unsigned long long)a0;
@end

@interface MTLComputePassSampleBufferAttachmentDescriptorInternal : MTLComputePassSampleBufferAttachmentDescriptor {
  {MTLComputePassSampleBufferAttachmentDescriptorPrivate="sampleBuffer"@"<MTLCounterSampleBuffer>""startOfEncoderSampleIndex"Q"endOfEncoderSampleIndex"Q} _private;  // offset 8, size 24
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (const MTLComputePassSampleBufferAttachmentDescriptorPrivate *)_descriptorPrivate;
  - (unsigned long long)endOfEncoderSampleIndex;
  - (id)sampleBuffer;
  - (void)setSampleBuffer:(id)a0;
  - (unsigned long long)startOfEncoderSampleIndex;
  - (void)setEndOfEncoderSampleIndex:(unsigned long long)a0;
  - (void)setStartOfEncoderSampleIndex:(unsigned long long)a0;
@end

@interface MTLComputePipelineDescriptor : NSObject {
  @"NSArray" _insertLibraries;  // offset 8, size 8
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (void)reset;
  - (id)insertLibraries;
  - (void)setInsertLibraries:(id)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLComputePipelineDescriptorInternal : MTLComputePipelineDescriptor {
  {MTLComputePipelineDescriptorPrivate="label"@"NSString""computeFunction"@"<MTLFunction>""threadGroupSizeIsMultipleOfThreadExecutionWidth"c"maxTotalThreadsPerThreadgroup"S"stageInputDescriptor"@"MTLStageInputOutputDescriptor""driverCompilerOptions"@"NSDictionary""gpuCompilerSPIOptions"@"NSDictionary""buffers"@"MTLPipelineBufferDescriptorArrayInternal""binaryArchives"@"NSArray"""(?="preloadedLibraries"@"NSArray""insertLibraries"@"NSArray")"pipelineLibrary"@"<MTLPipelineLibrary>""supportIndirectCommandBuffers"c"shaderValidation"q"shaderValidationState"q"textureWriteRoundingMode"q"forceResourceIndex"c"resourceIndex"Q"pluginData"@"NSDictionary""needsCustomBorderColorSamplers"c"openGLMode"b1"openCLMode"b1"internalPipeline"b1"reserved"b29"functionPointers"@"NSArray""linkedFunctions"@"MTLLinkedFunctions""maxStackCallDepth"Q"supportAddingBinaryFunctions"c"compilerTimeoutInSeconds"Q"profileControl"@"MTLProfileControl""maxAccelerationStructureTraversalDepth"Q} _private;  // offset 16, size 200
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (id)computeFunction;
  - (id)linkedFunctions;
  - (id)pipelineLibrary;
  - (const MTLComputePipelineDescriptorPrivate *)_descriptorPrivate;
  - (id)binaryArchives;
  - (id)formattedDescription:(unsigned long long)a0;
  - (id)functionPointers;
  - (id)gpuCompilerSPIOptions;
  - (id)label;
  - (unsigned long long)maxAccelerationStructureTraversalDepth;
  - (unsigned long long)maxCallStackDepth;
  - (unsigned long long)maxTotalThreadsPerThreadgroup;
  - (id)newSerializedComputeDataWithFlags:(unsigned long long)a0 options:(unsigned long long)a1;
  - (char)openGLModeEnabled;
  - (id)pluginData;
  - (id)preloadedLibraries;
  - (void)reset;
  - (unsigned long long)resourceIndex;
  - (void)setBinaryArchives:(id)a0;
  - (void)setComputeFunction:(id)a0;
  - (void)setForceResourceIndex:(char)a0;
  - (void)setFunctionPointers:(id)a0;
  - (void)setGpuCompilerSPIOptions:(id)a0;
  - (void)setLabel:(id)a0;
  - (void)setLinkedFunctions:(id)a0;
  - (void)setPipelineLibrary:(id)a0;
  - (void)setPluginData:(id)a0;
  - (void)setPreloadedLibraries:(id)a0;
  - (void)setResourceIndex:(unsigned long long)a0;
  - (void)setSupportIndirectCommandBuffers:(char)a0;
  - (long long)shaderValidation;
  - (long long)shaderValidationState;
  - (id)stageInputDescriptor;
  - (char)supportAddingBinaryFunctions;
  - (char)supportIndirectCommandBuffers;
  - (long long)textureWriteRoundingMode;
  - (char)threadGroupSizeIsMultipleOfThreadExecutionWidth;
  - (id)buffers;
  - (id)insertLibraries;
  - (id)binaryLibraries;
  - (unsigned long long)compilerTimeoutInSeconds;
  - (id)driverCompilerOptions;
  - (id)dynamicLibraries;
  - (char)forceResourceIndex;
  - (char)internalPipeline;
  - (char)needsCustomBorderColorSamplers;
  - (id)newPipelineScript;
  - (id)newSerializedComputeData;
  - (char)openCLModeEnabled;
  - (id)profileControl;
  - (void)setBinaryLibraries:(id)a0;
  - (void)setCompilerTimeoutInSeconds:(unsigned long long)a0;
  - (void)setComputeFunction:(id)a0 withType:(unsigned long long)a1;
  - (void)setDriverCompilerOptions:(id)a0;
  - (void)setDynamicLibraries:(id)a0;
  - (void)setInsertLibraries:(id)a0;
  - (void)setInternalPipeline:(char)a0;
  - (void)setMaxAccelerationStructureTraversalDepth:(unsigned long long)a0;
  - (void)setMaxCallStackDepth:(unsigned long long)a0;
  - (void)setMaxTotalThreadsPerThreadgroup:(unsigned long long)a0;
  - (void)setNeedsCustomBorderColorSamplers:(char)a0;
  - (void)setOpenCLModeEnabled:(char)a0;
  - (void)setOpenGLModeEnabled:(char)a0;
  - (void)setProfileControl:(id)a0;
  - (void)setShaderValidation:(long long)a0;
  - (void)setShaderValidationState:(long long)a0;
  - (void)setStageInputDescriptor:(id)a0;
  - (void)setSupportAddingBinaryFunctions:(char)a0;
  - (void)setTextureWriteFPRoundingMode:(long long)a0;
  - (void)setTextureWriteRoundingMode:(long long)a0;
  - (void)setThreadGroupSizeIsMultipleOfThreadExecutionWidth:(char)a0;
  - (long long)textureWriteFPRoundingMode;
  - (void)validateWithDevice:(id)a0;
  - (char)validateWithDevice:(id)a0 error:(id *)a1;
@end

@interface MTLComputePipelineReflection : NSObject {
}
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLComputePipelineReflectionInternal : MTLComputePipelineReflection {
  @"NSArray" _arguments;  // offset 8, size 8
  @"NSArray" _builtInArguments;  // offset 16, size 8
  @"NSDictionary" _performanceStatistics;  // offset 24, size 8
  {?="kernelRegisterSpill"b1"threadgroupBarrier"b1"deviceMemoryAtomics"b1"threadgroupMemoryAtomics"b1"kernelThreadInvariantRegisterSpill"b1"reserved"b59} _flags;  // offset 32, size 8
  I _traceBufferIndex;  // offset 40, size 4
  @"NSData" _pluginReturnData;  // offset 48, size 8
  @"NSArray" _constantSamplerUniqueIdentifiers;  // offset 56, size 8
  @"NSArray" _constantSamplerDescriptors;  // offset 64, size 8
  @"NSDictionary" _computeResourceBindingIndexRemappingTable;  // offset 72, size 8
  @"NSArray" _bindings;  // offset 80, size 8
}
  - (void)dealloc;
  - (id)description;
  - (id)arguments;
  - (id)bindings;
  - (id)builtInArguments;
  - (id)constantSamplerDescriptors;
  - (id)formattedDescription:(unsigned long long)a0;
  - (id)initWithSerializedData:(id)a0 dynamicLibraries:(id)a1 serializedStageInputDescriptor:(id)a2 device:(id)a3 options:(unsigned long long)a4 flags:(?)a5;
  - (id)initWithSerializedData:(id)a0 serializedStageInputDescriptor:(id)a1 device:(id)a2 options:(unsigned long long)a3 flags:(?)a4;
  - (id)performanceStatistics;
  - (void)setPerformanceStatistics:(id)a0;
  - (?)usageFlags;
  - (id)computeResourceBindingIndexRemappingTable;
  - (id)constantSamplerUniqueIdentifiers;
  - (id)initWithSerializedData:(id)a0 device:(id)a1 options:(unsigned long long)a2 flags:(?)a3;
  - (id)pluginReturnData;
  - (void)setComputeResourceBindingIndexRemappingTable:(id)a0;
  - (void)setConstantSamplerDescriptorsFromBitmasks:(unsigned long long *)a0 count:(unsigned long long)a1;
  - (void)setConstantSamplerDescriptorsFromBitmasks:(unsigned long long *)a0 stride:(unsigned int)a1 count:(unsigned long long)a2;
  - (void)setConstantSamplerUniqueIdentifiers:(id)a0;
  - (unsigned int)traceBufferIndex;
@end

@interface MTLConstantRelocation : NSObject {
  @"NSString" _symbolName;  // offset 8, size 8
  @"NSObject<OS_dispatch_data>" _data;  // offset 16, size 8
}
  - (void)dealloc;
  - (id)data;
  - (id)initWithSymbolName:(id)a0 bytes:(void *)a1 length:(unsigned long long)a2;
  - (id)symbolName;
  - (id)initWithSymbolName:(id)a0 data:(id)a1;
@end

@interface MTLCounterInternal : NSObject {
  @"NSString" _name;  // offset 8, size 8
  @"NSString" _description;  // offset 16, size 8
}
  - (void)dealloc;
  - (id)description;
  - (unsigned long long)hash;
  - (char)isEqual:(id)a0;
  - (id)name;
  - (id)initWithName:(id)a0 description:(id)a1;
@end

@interface MTLCounterSampleBufferDescriptor : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLCounterSampleBufferDescriptorInternal : MTLCounterSampleBufferDescriptor {
  @"<MTLCounterSet>" _counterSet;  // offset 8, size 8
  Q _storageMode;  // offset 16, size 8
  @"NSString" _label;  // offset 24, size 8
  Q _sampleCount;  // offset 32, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (char)isEqual:(id)a0;
  - (void)setSampleCount:(unsigned long long)a0;
  - (id)label;
  - (unsigned long long)sampleCount;
  - (void)setLabel:(id)a0;
  - (unsigned long long)storageMode;
  - (void)setStorageMode:(unsigned long long)a0;
  - (id)counterSet;
  - (void)setCounterSet:(id)a0;
@end

@interface MTLCounterSetInternal : NSObject {
  @"NSString" _name;  // offset 8, size 8
  @"NSString" _description;  // offset 16, size 8
  @"NSArray" _counters;  // offset 24, size 8
}
  - (void)dealloc;
  - (id)description;
  - (unsigned long long)hash;
  - (char)isEqual:(id)a0;
  - (id)name;
  - (id)counters;
  - (id)initWithName:(id)a0 description:(id)a1 counters:(id)a2;
@end

@interface MTLDebugInstrumentationData : NSObject {
  @"NSObject<OS_dispatch_data>" _dataMap;  // offset 8, size 8
  r^v _data;  // offset 16, size 8
  {vector<const __CFString *, std::allocator<const __CFString *>>="__begin_"^^{__CFString}"__end_"^^{__CFString}"__end_cap_"{__compressed_pair<const __CFString **, std::allocator<const __CFString *>>="__value_"^^{__CFString}}} _strings;  // offset 24, size 24
  {vector<MTLDebugLocation *, std::allocator<MTLDebugLocation *>>="__begin_"^@"__end_"^@"__end_cap_"{__compressed_pair<MTLDebugLocation **, std::allocator<MTLDebugLocation *>>="__value_"^@}} _debugLocations;  // offset 48, size 24
  {vector<MTLDebugSubProgram *, std::allocator<MTLDebugSubProgram *>>="__begin_"^@"__end_"^@"__end_cap_"{__compressed_pair<MTLDebugSubProgram **, std::allocator<MTLDebugSubProgram *>>="__value_"^@}} _debugSubPrograms;  // offset 72, size 24
  @"NSData" _globalConstantsData;  // offset 96, size 8
  @"NSObject<OS_dispatch_data>" _userReflectionData;  // offset 104, size 8
  @"NSArray" _linkedDynamicLibraries;  // offset 112, size 8
}
  - (void)dealloc;
  - (void).cxx_destruct;
  - (id)initWithData:(id)a0;
  - (id).cxx_construct;
  - (unsigned int)activeThreadgroupMask;
  - (unsigned long long)bufferAccessMask;
  - (id)debugLocationForID:(unsigned int)a0;
  - (id)globalConstantsData;
  - (char)hasArgumentBufferInstrumentationFailures;
  - (char)hasArgumentLimitsInstrumentationFailures;
  - (char)hasGlobalConstantsInstrumentationFailures;
  - (id)linkedDynamicLibraries;
  - (void)releaseLinkedDynamicLibraries;
  - (id)stringForID:(unsigned int)a0;
  - (unsigned int)threadgroupArgumentOffset;
  - (id)userReflectionData;
  - (id)debugSubProgramForID:(unsigned int)a0;
  - (id)initWithData:(id)a0 linkedDynamicLibraries:(id)a1;
@end

@interface MTLDebugLocation : NSObject {
  @"MTLDebugInstrumentationData" _data;  // offset 8, size 8
  ^{DebugLocation=IIII} _debugLoc;  // offset 16, size 8
}
  - (oneway void)release;
  - (void)dealloc;
  - (id)description;
  - (id)retain;
  - (id)formattedDescription:(unsigned long long)a0;
  - (id)inlinedAt;
  - (id)scope;
  - (unsigned int)column;
  - (unsigned int)line;
  - (oneway void)releaseInternal;
@end

@interface MTLDebugSubProgram : NSObject {
  @"MTLDebugInstrumentationData" _data;  // offset 8, size 8
  ^{DebugSubProgram=III} _debugSubProgram;  // offset 16, size 8
}
  - (oneway void)release;
  - (id)name;
  - (id)retain;
  - (id)filename;
  - (unsigned int)line;
  - (oneway void)releaseInternal;
@end

@interface MTLDepthStencilDescriptor : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLDepthStencilDescriptorInternal : MTLDepthStencilDescriptor {
  {MTLDepthStencilDescriptorPrivate="frontFaceStencil"@"MTLStencilDescriptorInternal""backFaceStencil"@"MTLStencilDescriptorInternal""depthCompareFunction"Q"depthWriteEnabled"c"label"@"NSString"} _private;  // offset 8, size 40
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (id)backFaceStencil;
  - (unsigned long long)depthCompareFunction;
  - (id)formattedDescription:(unsigned long long)a0;
  - (id)frontFaceStencil;
  - (char)isDepthWriteEnabled;
  - (id)label;
  - (void)setDepthCompareFunction:(unsigned long long)a0;
  - (void)setDepthWriteEnabled:(char)a0;
  - (void)setLabel:(id)a0;
  - (const MTLDepthStencilDescriptorPrivate *)depthStencilPrivate;
  - (void)setBackFaceStencil:(id)a0;
  - (void)setFrontFaceStencil:(id)a0;
@end

@interface MTLDeviceFeatureQueries : NSObject {
  c _familySupportsBufferlessClientStorageTexture;  // offset 8, size 1
  c _familySupportsComputeMemoryBarrier;  // offset 9, size 1
  c _familySupportsRenderMemoryBarrier;  // offset 10, size 1
  c _familySupportsPartialRenderMemoryBarrier;  // offset 11, size 1
  c _familySupportsArgumentBuffersTier2;  // offset 12, size 1
  c _familySupportsReadWriteTextureArgumentsTier2;  // offset 13, size 1
  c _familySupportsStreamingCodecSignaling;  // offset 14, size 1
  c _familySupportsProgrammableSamplePositions;  // offset 15, size 1
  c _familySupportsLargeFramebufferConfigs;  // offset 16, size 1
  c _familySupportsCustomBorderColor;  // offset 17, size 1
  c _familySupportsSamplerAddressModeClampToHalfBorder;  // offset 18, size 1
  c _familySupportsBCTextureCompression;  // offset 19, size 1
  c _familySupports3DBCTextures;  // offset 20, size 1
  c _familySupportsRGBA10A2Gamma;  // offset 21, size 1
  c _familySupportsBGR10A2;  // offset 22, size 1
  c _familySupportsPrimitiveRestartOverride;  // offset 23, size 1
  c _familySupportsGlobalVariableRelocation;  // offset 24, size 1
  c _familySupportsGlobalVariableRelocationRender;  // offset 25, size 1
  c _familySupportsGlobalVariableRelocationCompute;  // offset 26, size 1
  c _familySupportsTLS;  // offset 27, size 1
  c _familySupportsGlobalVariableBindings;  // offset 28, size 1
  c _familySupportsGlobalVariableBindingInDylibs;  // offset 29, size 1
  c _familySupports32bpcMSAATextures;  // offset 30, size 1
  c _familySupports32BitMSAA;  // offset 31, size 1
  c _familySupports32BitFloatFiltering;  // offset 32, size 1
  c _familySupportsQueryTextureLOD;  // offset 33, size 1
  c _familySupportsVertexAmplification;  // offset 34, size 1
  c _familySupportsSamplerReductionMode;  // offset 35, size 1
  c _familySupportsPlacementHeaps;  // offset 36, size 1
  c _familySupportsOpenCLTextureWriteSwizzles;  // offset 37, size 1
  c _familySupportsPullModelInterpolation;  // offset 38, size 1
  c _familySupportsInt64;  // offset 39, size 1
  c _familySupportsFixedLinePointFillDepthGradient;  // offset 40, size 1
  c _familySupportsLateEvalEvent;  // offset 41, size 1
  c _familySupportsNonZeroTextureWriteLOD;  // offset 42, size 1
  c _familySupportsSharedTextureHandles;  // offset 43, size 1
  c _familySupportsBufferPrefetchStatistics;  // offset 44, size 1
  c _familySupportsLimitedYUVFormats;  // offset 45, size 1
  c _familySupportsNonPrivateDepthStencilTextures;  // offset 46, size 1
  c _familySupportsNonPrivateMSAATextures;  // offset 47, size 1
  c _familySupportsSharedStorageHeapResources;  // offset 48, size 1
  c _familySupportsSharedStorageTextures;  // offset 49, size 1
  c _familySupportsLinearTextureFromSharedBuffer;  // offset 50, size 1
  c _familySupportsPipelineLibraries;  // offset 51, size 1
  c _familySupportsFragmentOnlyEncoders;  // offset 52, size 1
  c _familySupportsBufferWithIOSurface;  // offset 53, size 1
  c _familySupportsProgrammableBlending;  // offset 54, size 1
  c _familySupportsRenderToLinearTextures;  // offset 55, size 1
  c _familySupportsMemorylessRenderTargets;  // offset 56, size 1
  c _familySupportsFastMathInfNaNPropagation;  // offset 57, size 1
  c _familySupportsInvariantVertexPosition;  // offset 58, size 1
  c _familySupportsShaderLODAverage;  // offset 59, size 1
  c _familySupportsRelaxedTextureViewRequirements;  // offset 60, size 1
  c _familySupportsSeparateDepthStencil;  // offset 61, size 1
  c _familySupportsGPUStatistics;  // offset 62, size 1
  c _familySupportsCompressedTextureViewSPI;  // offset 63, size 1
  c _familySupportsRenderTargetTextureRotation;  // offset 64, size 1
  c _familySupportsDynamicControlPointCount;  // offset 65, size 1
  c _familySupportsIABHashForTools;  // offset 66, size 1
  c _familySupportsBinaryArchives;  // offset 67, size 1
  c _familySupportsBinaryLibraries;  // offset 68, size 1
  c _familySupportsDeadlineProfile;  // offset 69, size 1
  c _familySupportsFillTexture;  // offset 70, size 1
  c _familySupportsSetThreadgroupPackingDisabled;  // offset 71, size 1
  c _familySupportsASTCTextureCompression;  // offset 72, size 1
  c _familySupportsExtendedYUVFormats;  // offset 73, size 1
  c _familySupportsPublicXR10Formats;  // offset 74, size 1
  c _familySupportsSRGBwrites;  // offset 75, size 1
  c _familySupportsDepthClipMode;  // offset 76, size 1
  c _familySupportsResourceHeaps;  // offset 77, size 1
  c _familySupportsArgumentBuffers;  // offset 78, size 1
  c _familySupportsPacked32TextureBufferWrites;  // offset 79, size 1
  c _familySupports3DASTCTextures;  // offset 80, size 1
  c _familySupportsExtendedXR10Formats;  // offset 81, size 1
  c _familySupportsFragmentBufferWrites;  // offset 82, size 1
  c _familySupportsCountingOcclusionQuery;  // offset 83, size 1
  c _familySupportsBaseVertexInstanceDrawing;  // offset 84, size 1
  c _familySupportsIndirectDrawAndDispatch;  // offset 85, size 1
  c _familySupportsTessellation;  // offset 86, size 1
  c _familySupportsReadWriteBufferArguments;  // offset 87, size 1
  c _familySupportsArrayOfTextures;  // offset 88, size 1
  c _familySupportsArrayOfSamplers;  // offset 89, size 1
  c _familySupportsCombinedMSAAStoreAndResolveAction;  // offset 90, size 1
  c _familySupportsMutableTier1ArgumentBuffers;  // offset 91, size 1
  c _familySupportsSamplerCompareFunction;  // offset 92, size 1
  c _familySupportsMSAADepthResolve;  // offset 93, size 1
  c _familySupportsMSAAStencilResolve;  // offset 94, size 1
  c _familySupportsMSAADepthResolveFilter;  // offset 95, size 1
  c _familySupportsGFXIndirectCommandBuffers;  // offset 96, size 1
  c _familySupportsCMPIndirectCommandBuffers;  // offset 97, size 1
  c _familySupportsIndirectStageInRegion;  // offset 98, size 1
  c _familySupportsIndirectTextures;  // offset 99, size 1
  c _familySupportsNorm16BCubicFiltering;  // offset 100, size 1
  c _familySupportsTextureOutOfBoundsReads;  // offset 101, size 1
  c _familySupportsTextureSwizzle;  // offset 102, size 1
  c _familySupportsAlphaYUVFormats;  // offset 103, size 1
  c _familySupportsMemoryOrderAtomics;  // offset 104, size 1
  c _familySupportsQuadGroup;  // offset 105, size 1
  c _familySupportsRenderTextureWrites;  // offset 106, size 1
  c _familySupportsImageBlocks;  // offset 107, size 1
  c _familySupportsTileShaders;  // offset 108, size 1
  c _familySupportsImageBlockSampleCoverageControl;  // offset 109, size 1
  c _familySupportsNativeHardwareFP16;  // offset 110, size 1
  c _familySupportsPostDepthCoverage;  // offset 111, size 1
  c _familySupportsMipLevelsSmallerThanBlockSize;  // offset 112, size 1
  c _familySupportsNonUniformThreadgroupSize;  // offset 113, size 1
  c _familySupportsReadWriteTextureArguments;  // offset 114, size 1
  c _familySupportsReadWriteTextureCubeArguments;  // offset 115, size 1
  c _familySupportsTextureCubeArray;  // offset 116, size 1
  c _familySupportsQuadShufflesAndBroadcast;  // offset 117, size 1
  c _familySupportsConcurrentComputeDispatch;  // offset 118, size 1
  c _familySupportsRenderPassWithoutRenderTarget;  // offset 119, size 1
  c _familySupportsRasterOrderGroups;  // offset 120, size 1
  c _familySupportsRasterOrderGroupsColorAttachment;  // offset 121, size 1
  c _familySupportsDynamicAttributeStride;  // offset 122, size 1
  c _familySupportsLinearTexture2DArray;  // offset 123, size 1
  c _familySupportsNonSquareTileShaders;  // offset 124, size 1
  c _familySupportsSeparateVisibilityAndShadingRate;  // offset 125, size 1
  c _familySupports2DLinearTexArraySPI;  // offset 126, size 1
  c _familySupportsLayeredRendering;  // offset 127, size 1
  c _familySupportsViewportAndScissorArray;  // offset 128, size 1
  c _familySupportsIndirectTessellation;  // offset 129, size 1
  c _familySupportsMSAAStencilResolveFilter;  // offset 130, size 1
  c _familySupportsStencilFeedback;  // offset 131, size 1
  c _familySupportsFP32TessFactors;  // offset 132, size 1
  c _familySupportsUnalignedVertexFetch;  // offset 133, size 1
  c _familySupportsExtendedVertexFormats;  // offset 134, size 1
  c _familySupportsResourceDetachBacking;  // offset 135, size 1
  c _familySupportsBufferWithAddressRanges;  // offset 136, size 1
  c _familySupportsHeapWithAddressRanges;  // offset 137, size 1
  c _familySupportsSIMDGroup;  // offset 138, size 1
  c _familySupportsShaderMinLODClamp;  // offset 139, size 1
  c _familySupportsSIMDShufflesAndBroadcast;  // offset 140, size 1
  c _familySupportsWritableArrayOfTextures;  // offset 141, size 1
  c _familySupportsVariableRateRasterization;  // offset 142, size 1
  c _familySupportsYCBCRFormats;  // offset 143, size 1
  c _familySupportsYCBCRFormatsPQ;  // offset 144, size 1
  c _familySupportsYCBCRFormats12;  // offset 145, size 1
  c _familySupportsYCBCRFormatsXR;  // offset 146, size 1
  c _familySupportsASTCHDRTextureCompression;  // offset 147, size 1
  c _familySupportsSparseTextures;  // offset 148, size 1
  c _familySupportsSparseHeaps;  // offset 149, size 1
  c _familySupportsIndirectWritableTextures;  // offset 150, size 1
  c _familySupportsFunctionPointers;  // offset 151, size 1
  c _familySupportsDynamicLibraries;  // offset 152, size 1
  c _familySupportsStatefulDynamicLibraries;  // offset 153, size 1
  c _familySupportsRenderDynamicLibraries;  // offset 154, size 1
  c _familySupportsFunctionPointersFromRender;  // offset 155, size 1
  c _familySupportsSharedFunctionTables;  // offset 156, size 1
  c _familySupportsRaytracingFromRender;  // offset 157, size 1
  c _familySupportsPrimitiveMotionBlur;  // offset 158, size 1
  c _familySupportsRayTracingExtendedVertexFormats;  // offset 159, size 1
  c _familySupportsHeapAccelerationStructureAllocation;  // offset 160, size 1
  c _familySupportsRayTracingPerPrimitiveData;  // offset 161, size 1
  c _familySupportsRayTracingTraversalMetrics;  // offset 162, size 1
  c _familySupportsRayTracingBuffersFromTables;  // offset 163, size 1
  c _familySupportsRayTracingAccelerationStructureCPUDeserialization;  // offset 164, size 1
  c _familySupportsRayTracingMultiLevelInstancing;  // offset 165, size 1
  c _familySupportsRayTracingIndirectInstanceAccelerationStructureBuild;  // offset 166, size 1
  c _familySupportsRayTracingGPUTableUpdateBuffers;  // offset 167, size 1
  c _familySupportsRayTracingCurves;  // offset 168, size 1
  c _familySupportsShaderBarycentricCoordinates;  // offset 169, size 1
  c _familySupportsBlackOrWhiteSamplerBorderColors;  // offset 170, size 1
  c _familySupportsMirrorClampToEdgeSamplerMode;  // offset 171, size 1
  c _familySupportsSIMDReduction;  // offset 172, size 1
  c _familySupportsDepthClipModeClampExtended;  // offset 173, size 1
  c _familySupportsTexture2DMultisampleArray;  // offset 174, size 1
  c _familySupportsForceSeamsOnCubemaps;  // offset 175, size 1
  c _familySupportsFloat16BCubicFiltering;  // offset 176, size 1
  c _familySupportsFloat16InfNanFiltering;  // offset 177, size 1
  c _familySupportsRTZRounding;  // offset 178, size 1
  c _familySupportsAnisoSampleFix;  // offset 179, size 1
  c _familySupportsYCBCRPackedFormatsPQ;  // offset 180, size 1
  c _familySupportsYCBCRPackedFormats12;  // offset 181, size 1
  c _familySupportsYCBCRPackedFormatsXR;  // offset 182, size 1
  c _familySupportsBufferBoundsChecking;  // offset 183, size 1
  c _familySupportsForkJoin;  // offset 184, size 1
  c _familySupportsDevicePartitioning;  // offset 185, size 1
  c _familySupportsComputeCompressedTextureWrite;  // offset 186, size 1
  c _familySupportsSIMDGroupMatrix;  // offset 187, size 1
  c _familySupportsInterchangeTiled;  // offset 188, size 1
  c _familySupportsQuadReduction;  // offset 189, size 1
  c _familySupportsVirtualSubstreams;  // offset 190, size 1
  c _familySupportsSIMDShuffleAndFill;  // offset 191, size 1
  c _familySupportsBfloat16Format;  // offset 192, size 1
  c _familySupportsSparseDepthAttachments;  // offset 193, size 1
  c _familySupportsAtomicUlongVoidMinMax;  // offset 194, size 1
  c _familySupportsLossyCompression;  // offset 195, size 1
  c _familySupportsAtomicFloat;  // offset 196, size 1
  c _familySupportsMeshShaders;  // offset 197, size 1
  c _familySupportsFunctionPointersFromMesh;  // offset 198, size 1
  c _familySupportsMeshShadersInICB;  // offset 199, size 1
  c _familySupportsMeshRenderDynamicLibraries;  // offset 200, size 1
  c _familySupportsBfloat16Buffers;  // offset 201, size 1
  c _familySupportsCommandBufferJump;  // offset 202, size 1
  c _familySupportsColorSpaceConversionMatrixSelection;  // offset 203, size 1
  c _familySupportsPerPlaneCompression;  // offset 204, size 1
  c _familySupportsConditionalLoadStore;  // offset 205, size 1
  c _familySupportsStackOverflowErrorCode;  // offset 206, size 1
  c _familySupportsRayTracingICBs;  // offset 207, size 1
  c _familySupportsPerformanceStateAssertion;  // offset 208, size 1
  c _familySupportsExplicitVisibilityGroups;  // offset 209, size 1
  c _familySupportsRayTracingMatrixLayout;  // offset 210, size 1
  c _familySupportsRayTracingDirectIntersectionResultAccess;  // offset 211, size 1
  c _familySupportsRayTracingPerComponentMotionInterpolation;  // offset 212, size 1
  c _familySupportsExtendedSamplerLODBiasRange;  // offset 213, size 1
  c _familySupportsDeviceCoherency;  // offset 214, size 1
}
  - (id)initWithDevice:(id)a0;
  - (char)supportsBGR10A2;
  - (char)supportsInvariantVertexPosition;
  - (char)supportsMemorylessRenderTargets;
  - (char)supportsStreamingCodecSignaling;
  - (char)supportsViewportAndScissorArray;
  - (char)supportsBufferWithAddressRanges;
  - (char)supportsIndirectDrawAndDispatch;
  - (char)supportsLargeFramebufferConfigs;
  - (char)supportsTextureOutOfBoundsReads;
  - (char)supportsWritableArrayOfTextures;
  - (char)supports2DLinearTexArraySPI;
  - (char)supports32BitFloatFiltering;
  - (char)supports32BitMSAA;
  - (char)supports32bpcMSAATextures;
  - (char)supports3DASTCTextures;
  - (char)supports3DBCTextures;
  - (char)supportsASTCHDRTextureCompression;
  - (char)supportsASTCTextureCompression;
  - (char)supportsAlphaYUVFormats;
  - (char)supportsAnisoSampleFix;
  - (char)supportsArgumentBuffers;
  - (char)supportsArgumentBuffersTier2;
  - (char)supportsArrayOfSamplers;
  - (char)supportsArrayOfTextures;
  - (char)supportsAtomicFloat;
  - (char)supportsAtomicUlongVoidMinMax;
  - (char)supportsBCTextureCompression;
  - (char)supportsBaseVertexInstanceDrawing;
  - (char)supportsBfloat16Buffers;
  - (char)supportsBfloat16Format;
  - (char)supportsBinaryArchives;
  - (char)supportsBinaryLibraries;
  - (char)supportsBlackOrWhiteSamplerBorderColors;
  - (char)supportsBufferBoundsChecking;
  - (char)supportsBufferPrefetchStatistics;
  - (char)supportsBufferWithIOSurface;
  - (char)supportsBufferlessClientStorageTexture;
  - (char)supportsCMPIndirectCommandBuffers;
  - (char)supportsColorSpaceConversionMatrixSelection;
  - (char)supportsCombinedMSAAStoreAndResolveAction;
  - (char)supportsCommandBufferJump;
  - (char)supportsCompressedTextureViewSPI;
  - (char)supportsComputeCompressedTextureWrite;
  - (char)supportsComputeMemoryBarrier;
  - (char)supportsConcurrentComputeDispatch;
  - (char)supportsConditionalLoadStore;
  - (char)supportsCountingOcclusionQuery;
  - (char)supportsCustomBorderColor;
  - (char)supportsDeadlineProfile;
  - (char)supportsDepthClipMode;
  - (char)supportsDepthClipModeClampExtended;
  - (char)supportsDeviceCoherency;
  - (char)supportsDevicePartitioning;
  - (char)supportsDynamicAttributeStride;
  - (char)supportsDynamicControlPointCount;
  - (char)supportsDynamicLibraries;
  - (char)supportsExplicitVisibilityGroups;
  - (char)supportsExtendedSamplerLODBiasRange;
  - (char)supportsExtendedVertexFormats;
  - (char)supportsExtendedXR10Formats;
  - (char)supportsExtendedYUVFormats;
  - (char)supportsFP32TessFactors;
  - (char)supportsFastMathInfNaNPropagation;
  - (char)supportsFillTexture;
  - (char)supportsFixedLinePointFillDepthGradient;
  - (char)supportsFloat16BCubicFiltering;
  - (char)supportsFloat16InfNanFiltering;
  - (char)supportsForceSeamsOnCubemaps;
  - (char)supportsForkJoin;
  - (char)supportsFragmentBufferWrites;
  - (char)supportsFragmentOnlyEncoders;
  - (char)supportsFunctionPointers;
  - (char)supportsFunctionPointersFromMesh;
  - (char)supportsFunctionPointersFromRender;
  - (char)supportsGFXIndirectCommandBuffers;
  - (char)supportsGPUStatistics;
  - (char)supportsGlobalVariableBindingInDylibs;
  - (char)supportsGlobalVariableBindings;
  - (char)supportsGlobalVariableRelocation;
  - (char)supportsGlobalVariableRelocationCompute;
  - (char)supportsGlobalVariableRelocationRender;
  - (char)supportsHeapAccelerationStructureAllocation;
  - (char)supportsHeapWithAddressRanges;
  - (char)supportsIABHashForTools;
  - (char)supportsImageBlockSampleCoverageControl;
  - (char)supportsImageBlocks;
  - (char)supportsIndirectStageInRegion;
  - (char)supportsIndirectTessellation;
  - (char)supportsIndirectTextures;
  - (char)supportsIndirectWritableTextures;
  - (char)supportsInt64;
  - (char)supportsInterchangeTiled;
  - (char)supportsLateEvalEvent;
  - (char)supportsLayeredRendering;
  - (char)supportsLimitedYUVFormats;
  - (char)supportsLinearTexture2DArray;
  - (char)supportsLinearTextureFromSharedBuffer;
  - (char)supportsLossyCompression;
  - (char)supportsMSAADepthResolve;
  - (char)supportsMSAADepthResolveFilter;
  - (char)supportsMSAAStencilResolve;
  - (char)supportsMSAAStencilResolveFilter;
  - (char)supportsMemoryOrderAtomics;
  - (char)supportsMeshRenderDynamicLibraries;
  - (char)supportsMeshShaders;
  - (char)supportsMeshShadersInICB;
  - (char)supportsMipLevelsSmallerThanBlockSize;
  - (char)supportsMirrorClampToEdgeSamplerMode;
  - (char)supportsMutableTier1ArgumentBuffers;
  - (char)supportsNativeHardwareFP16;
  - (char)supportsNonPrivateDepthStencilTextures;
  - (char)supportsNonPrivateMSAATextures;
  - (char)supportsNonSquareTileShaders;
  - (char)supportsNonUniformThreadgroupSize;
  - (char)supportsNonZeroTextureWriteLOD;
  - (char)supportsNorm16BCubicFiltering;
  - (char)supportsOpenCLTextureWriteSwizzles;
  - (char)supportsPacked32TextureBufferWrites;
  - (char)supportsPartialRenderMemoryBarrier;
  - (char)supportsPerPlaneCompression;
  - (char)supportsPerformanceStateAssertion;
  - (char)supportsPipelineLibraries;
  - (char)supportsPlacementHeaps;
  - (char)supportsPostDepthCoverage;
  - (char)supportsPrimitiveMotionBlur;
  - (char)supportsPrimitiveRestartOverride;
  - (char)supportsProgrammableBlending;
  - (char)supportsProgrammableSamplePositions;
  - (char)supportsPublicXR10Formats;
  - (char)supportsPullModelInterpolation;
  - (char)supportsQuadGroup;
  - (char)supportsQuadReduction;
  - (char)supportsQuadShufflesAndBroadcast;
  - (char)supportsQueryTextureLOD;
  - (char)supportsRGBA10A2Gamma;
  - (char)supportsRTZRounding;
  - (char)supportsRasterOrderGroups;
  - (char)supportsRasterOrderGroupsColorAttachment;
  - (char)supportsRayTracingAccelerationStructureCPUDeserialization;
  - (char)supportsRayTracingBuffersFromTables;
  - (char)supportsRayTracingCurves;
  - (char)supportsRayTracingDirectIntersectionResultAccess;
  - (char)supportsRayTracingExtendedVertexFormats;
  - (char)supportsRayTracingGPUTableUpdateBuffers;
  - (char)supportsRayTracingICBs;
  - (char)supportsRayTracingIndirectInstanceAccelerationStructureBuild;
  - (char)supportsRayTracingMatrixLayout;
  - (char)supportsRayTracingMultiLevelInstancing;
  - (char)supportsRayTracingPerComponentMotionInterpolation;
  - (char)supportsRayTracingPerPrimitiveData;
  - (char)supportsRayTracingTraversalMetrics;
  - (char)supportsRaytracingFromRender;
  - (char)supportsReadWriteBufferArguments;
  - (char)supportsReadWriteTextureArguments;
  - (char)supportsReadWriteTextureArgumentsTier2;
  - (char)supportsReadWriteTextureCubeArguments;
  - (char)supportsRelaxedTextureViewRequirements;
  - (char)supportsRenderDynamicLibraries;
  - (char)supportsRenderMemoryBarrier;
  - (char)supportsRenderPassWithoutRenderTarget;
  - (char)supportsRenderTargetTextureRotation;
  - (char)supportsRenderTextureWrites;
  - (char)supportsRenderToLinearTextures;
  - (char)supportsResourceDetachBacking;
  - (char)supportsResourceHeaps;
  - (char)supportsSIMDGroup;
  - (char)supportsSIMDGroupMatrix;
  - (char)supportsSIMDReduction;
  - (char)supportsSIMDShuffleAndFill;
  - (char)supportsSIMDShufflesAndBroadcast;
  - (char)supportsSRGBwrites;
  - (char)supportsSamplerAddressModeClampToHalfBorder;
  - (char)supportsSamplerCompareFunction;
  - (char)supportsSamplerReductionMode;
  - (char)supportsSeparateDepthStencil;
  - (char)supportsSeparateVisibilityAndShadingRate;
  - (char)supportsSetThreadgroupPackingDisabled;
  - (char)supportsShaderBarycentricCoordinates;
  - (char)supportsShaderLODAverage;
  - (char)supportsShaderMinLODClamp;
  - (char)supportsSharedFunctionTables;
  - (char)supportsSharedStorageHeapResources;
  - (char)supportsSharedStorageTextures;
  - (char)supportsSharedTextureHandles;
  - (char)supportsSparseDepthAttachments;
  - (char)supportsSparseHeaps;
  - (char)supportsSparseTextures;
  - (char)supportsStackOverflowErrorCode;
  - (char)supportsStatefulDynamicLibraries;
  - (char)supportsStencilFeedback;
  - (char)supportsTLS;
  - (char)supportsTessellation;
  - (char)supportsTexture2DMultisampleArray;
  - (char)supportsTextureCubeArray;
  - (char)supportsTextureSwizzle;
  - (char)supportsTileShaders;
  - (char)supportsUnalignedVertexFetch;
  - (char)supportsVariableRateRasterization;
  - (char)supportsVertexAmplification;
  - (char)supportsVirtualSubstreams;
  - (char)supportsYCBCRFormats;
  - (char)supportsYCBCRFormats12;
  - (char)supportsYCBCRFormatsPQ;
  - (char)supportsYCBCRFormatsXR;
  - (char)supportsYCBCRPackedFormats12;
  - (char)supportsYCBCRPackedFormatsPQ;
  - (char)supportsYCBCRPackedFormatsXR;
  - (char)familySupportsCommandBufferJump;
  - (char)familySupportsLimitedYUVFormats;
  - (char)familySupportsPostDepthCoverage;
  - (char)familySupportsRasterOrderGroups;
  - (char)familySupportsShaderMinLODClamp;
  - (char)familySupports32bpcMSAATextures;
  - (char)familySupportsCustomBorderColor;
  - (char)familySupportsPipelineLibraries;
  - (char)familySupportsPublicXR10Formats;
  - (char)familySupportsRayTracingAccelerationStructureCPUDeserialization;
  - (char)familySupportsVirtualSubstreams;
  - (char)familySupports2DLinearTexArraySPI;
  - (char)familySupports32BitFloatFiltering;
  - (char)familySupports32BitMSAA;
  - (char)familySupports3DASTCTextures;
  - (char)familySupports3DBCTextures;
  - (char)familySupportsASTCHDRTextureCompression;
  - (char)familySupportsASTCTextureCompression;
  - (char)familySupportsAlphaYUVFormats;
  - (char)familySupportsAnisoSampleFix;
  - (char)familySupportsArgumentBuffers;
  - (char)familySupportsArgumentBuffersTier2;
  - (char)familySupportsArrayOfSamplers;
  - (char)familySupportsArrayOfTextures;
  - (char)familySupportsAtomicFloat;
  - (char)familySupportsAtomicUlongVoidMinMax;
  - (char)familySupportsBCTextureCompression;
  - (char)familySupportsBGR10A2;
  - (char)familySupportsBaseVertexInstanceDrawing;
  - (char)familySupportsBfloat16Buffers;
  - (char)familySupportsBfloat16Format;
  - (char)familySupportsBinaryArchives;
  - (char)familySupportsBinaryLibraries;
  - (char)familySupportsBlackOrWhiteSamplerBorderColors;
  - (char)familySupportsBufferBoundsChecking;
  - (char)familySupportsBufferPrefetchStatistics;
  - (char)familySupportsBufferWithAddressRanges;
  - (char)familySupportsBufferWithIOSurface;
  - (char)familySupportsBufferlessClientStorageTexture;
  - (char)familySupportsCMPIndirectCommandBuffers;
  - (char)familySupportsColorSpaceConversionMatrixSelection;
  - (char)familySupportsCombinedMSAAStoreAndResolveAction;
  - (char)familySupportsCompressedTextureViewSPI;
  - (char)familySupportsComputeCompressedTextureWrite;
  - (char)familySupportsComputeMemoryBarrier;
  - (char)familySupportsConcurrentComputeDispatch;
  - (char)familySupportsConditionalLoadStore;
  - (char)familySupportsCountingOcclusionQuery;
  - (char)familySupportsDeadlineProfile;
  - (char)familySupportsDepthClipMode;
  - (char)familySupportsDepthClipModeClampExtended;
  - (char)familySupportsDeviceCoherency;
  - (char)familySupportsDevicePartitioning;
  - (char)familySupportsDynamicAttributeStride;
  - (char)familySupportsDynamicControlPointCount;
  - (char)familySupportsDynamicLibraries;
  - (char)familySupportsExplicitVisibilityGroups;
  - (char)familySupportsExtendedSamplerLODBiasRange;
  - (char)familySupportsExtendedVertexFormats;
  - (char)familySupportsExtendedXR10Formats;
  - (char)familySupportsExtendedYUVFormats;
  - (char)familySupportsFP32TessFactors;
  - (char)familySupportsFastMathInfNaNPropagation;
  - (char)familySupportsFillTexture;
  - (char)familySupportsFixedLinePointFillDepthGradient;
  - (char)familySupportsFloat16BCubicFiltering;
  - (char)familySupportsFloat16InfNanFiltering;
  - (char)familySupportsForceSeamsOnCubemaps;
  - (char)familySupportsForkJoin;
  - (char)familySupportsFragmentBufferWrites;
  - (char)familySupportsFragmentOnlyEncoders;
  - (char)familySupportsFunctionPointers;
  - (char)familySupportsFunctionPointersFromMesh;
  - (char)familySupportsFunctionPointersFromRender;
  - (char)familySupportsGFXIndirectCommandBuffers;
  - (char)familySupportsGPUStatistics;
  - (char)familySupportsGlobalVariableBindingInDylibs;
  - (char)familySupportsGlobalVariableBindings;
  - (char)familySupportsGlobalVariableRelocation;
  - (char)familySupportsGlobalVariableRelocationCompute;
  - (char)familySupportsGlobalVariableRelocationRender;
  - (char)familySupportsHeapAccelerationStructureAllocation;
  - (char)familySupportsHeapWithAddressRanges;
  - (char)familySupportsIABHashForTools;
  - (char)familySupportsImageBlockSampleCoverageControl;
  - (char)familySupportsImageBlocks;
  - (char)familySupportsIndirectDrawAndDispatch;
  - (char)familySupportsIndirectStageInRegion;
  - (char)familySupportsIndirectTessellation;
  - (char)familySupportsIndirectTextures;
  - (char)familySupportsIndirectWritableTextures;
  - (char)familySupportsInt64;
  - (char)familySupportsInterchangeTiled;
  - (char)familySupportsInvariantVertexPosition;
  - (char)familySupportsLargeFramebufferConfigs;
  - (char)familySupportsLateEvalEvent;
  - (char)familySupportsLayeredRendering;
  - (char)familySupportsLinearTexture2DArray;
  - (char)familySupportsLinearTextureFromSharedBuffer;
  - (char)familySupportsLossyCompression;
  - (char)familySupportsMSAADepthResolve;
  - (char)familySupportsMSAADepthResolveFilter;
  - (char)familySupportsMSAAStencilResolve;
  - (char)familySupportsMSAAStencilResolveFilter;
  - (char)familySupportsMemoryOrderAtomics;
  - (char)familySupportsMemorylessRenderTargets;
  - (char)familySupportsMeshRenderDynamicLibraries;
  - (char)familySupportsMeshShaders;
  - (char)familySupportsMeshShadersInICB;
  - (char)familySupportsMipLevelsSmallerThanBlockSize;
  - (char)familySupportsMirrorClampToEdgeSamplerMode;
  - (char)familySupportsMutableTier1ArgumentBuffers;
  - (char)familySupportsNativeHardwareFP16;
  - (char)familySupportsNonPrivateDepthStencilTextures;
  - (char)familySupportsNonPrivateMSAATextures;
  - (char)familySupportsNonSquareTileShaders;
  - (char)familySupportsNonUniformThreadgroupSize;
  - (char)familySupportsNonZeroTextureWriteLOD;
  - (char)familySupportsNorm16BCubicFiltering;
  - (char)familySupportsOpenCLTextureWriteSwizzles;
  - (char)familySupportsPacked32TextureBufferWrites;
  - (char)familySupportsPartialRenderMemoryBarrier;
  - (char)familySupportsPerPlaneCompression;
  - (char)familySupportsPerformanceStateAssertion;
  - (char)familySupportsPlacementHeaps;
  - (char)familySupportsPrimitiveMotionBlur;
  - (char)familySupportsPrimitiveRestartOverride;
  - (char)familySupportsProgrammableBlending;
  - (char)familySupportsProgrammableSamplePositions;
  - (char)familySupportsPullModelInterpolation;
  - (char)familySupportsQuadGroup;
  - (char)familySupportsQuadReduction;
  - (char)familySupportsQuadShufflesAndBroadcast;
  - (char)familySupportsQueryTextureLOD;
  - (char)familySupportsRGBA10A2Gamma;
  - (char)familySupportsRTZRounding;
  - (char)familySupportsRasterOrderGroupsColorAttachment;
  - (char)familySupportsRayTracingBuffersFromTables;
  - (char)familySupportsRayTracingCurves;
  - (char)familySupportsRayTracingDirectIntersectionResultAccess;
  - (char)familySupportsRayTracingExtendedVertexFormats;
  - (char)familySupportsRayTracingGPUTableUpdateBuffers;
  - (char)familySupportsRayTracingICBs;
  - (char)familySupportsRayTracingIndirectInstanceAccelerationStructureBuild;
  - (char)familySupportsRayTracingMatrixLayout;
  - (char)familySupportsRayTracingMultiLevelInstancing;
  - (char)familySupportsRayTracingPerComponentMotionInterpolation;
  - (char)familySupportsRayTracingPerPrimitiveData;
  - (char)familySupportsRayTracingTraversalMetrics;
  - (char)familySupportsRaytracingFromRender;
  - (char)familySupportsReadWriteBufferArguments;
  - (char)familySupportsReadWriteTextureArguments;
  - (char)familySupportsReadWriteTextureArgumentsTier2;
  - (char)familySupportsReadWriteTextureCubeArguments;
  - (char)familySupportsRelaxedTextureViewRequirements;
  - (char)familySupportsRenderDynamicLibraries;
  - (char)familySupportsRenderMemoryBarrier;
  - (char)familySupportsRenderPassWithoutRenderTarget;
  - (char)familySupportsRenderTargetTextureRotation;
  - (char)familySupportsRenderTextureWrites;
  - (char)familySupportsRenderToLinearTextures;
  - (char)familySupportsResourceDetachBacking;
  - (char)familySupportsResourceHeaps;
  - (char)familySupportsSIMDGroup;
  - (char)familySupportsSIMDGroupMatrix;
  - (char)familySupportsSIMDReduction;
  - (char)familySupportsSIMDShuffleAndFill;
  - (char)familySupportsSIMDShufflesAndBroadcast;
  - (char)familySupportsSRGBwrites;
  - (char)familySupportsSamplerAddressModeClampToHalfBorder;
  - (char)familySupportsSamplerCompareFunction;
  - (char)familySupportsSamplerReductionMode;
  - (char)familySupportsSeparateDepthStencil;
  - (char)familySupportsSeparateVisibilityAndShadingRate;
  - (char)familySupportsSetThreadgroupPackingDisabled;
  - (char)familySupportsShaderBarycentricCoordinates;
  - (char)familySupportsShaderLODAverage;
  - (char)familySupportsSharedFunctionTables;
  - (char)familySupportsSharedStorageHeapResources;
  - (char)familySupportsSharedStorageTextures;
  - (char)familySupportsSharedTextureHandles;
  - (char)familySupportsSparseDepthAttachments;
  - (char)familySupportsSparseHeaps;
  - (char)familySupportsSparseTextures;
  - (char)familySupportsStackOverflowErrorCode;
  - (char)familySupportsStatefulDynamicLibraries;
  - (char)familySupportsStencilFeedback;
  - (char)familySupportsStreamingCodecSignaling;
  - (char)familySupportsTLS;
  - (char)familySupportsTessellation;
  - (char)familySupportsTexture2DMultisampleArray;
  - (char)familySupportsTextureCubeArray;
  - (char)familySupportsTextureOutOfBoundsReads;
  - (char)familySupportsTextureSwizzle;
  - (char)familySupportsTileShaders;
  - (char)familySupportsUnalignedVertexFetch;
  - (char)familySupportsVariableRateRasterization;
  - (char)familySupportsVertexAmplification;
  - (char)familySupportsViewportAndScissorArray;
  - (char)familySupportsWritableArrayOfTextures;
  - (char)familySupportsYCBCRFormats;
  - (char)familySupportsYCBCRFormats12;
  - (char)familySupportsYCBCRFormatsPQ;
  - (char)familySupportsYCBCRFormatsXR;
  - (char)familySupportsYCBCRPackedFormats12;
  - (char)familySupportsYCBCRPackedFormatsPQ;
  - (char)familySupportsYCBCRPackedFormatsXR;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLDynamicLibraryContainer : NSObject {
  @"MTLLoadedFile" _fileMapping;  // offset 8, size 8
  @"<MTLDevice>" _device;  // offset 16, size 8
  @"NSObject<OS_dispatch_data>" _vendorData;  // offset 24, size 8
  @"NSObject<OS_dispatch_data>" _reflectionData;  // offset 32, size 8
  @"NSArray" _exportedFunctions;  // offset 40, size 8
  @"NSArray" _exportedVariables;  // offset 48, size 8
  @"NSArray" _importedSymbols;  // offset 56, size 8
  @"NSArray" _importedLibraries;  // offset 64, size 8
  @"NSString" _installName;  // offset 72, size 8
  @"NSData" _airData;  // offset 80, size 8
  Q _bitcodeOffset;  // offset 88, size 8
  Q _bitcodeSize;  // offset 96, size 8
  Q _airOffset;  // offset 104, size 8
  Q _airSize;  // offset 112, size 8
  Q _reflectionOffset;  // offset 120, size 8
  Q _reflectionSize;  // offset 128, size 8
  i _airVersion;  // offset 136, size 4
  {?="key"[32C]} _libraryUUID;  // offset 140, size 32
  @"MTLDebugInstrumentationData" _debugInstrumentationData;  // offset 176, size 8
  {os_unfair_lock_s="_os_unfair_lock_opaque"I} _reflectionDataLock;  // offset 184, size 4
}
  - (oneway void)release;
  - (void)dealloc;
  - (id)reflectionData;
  - (char)serializeToURL:(id)a0 options:(unsigned long long)a1 error:(id *)a2;
  - (id)airData;
  - (void)initReflectionData;
  - (id)initWithLibrary:(void *)a0 binaryData:(id)a1 device:(id)a2 error:(id *)a3;
  - (id)initWithURL:(id)a0 device:(id)a1 options:(unsigned long long)a2 error:(id *)a3;
@end

@interface MTLDynamicLibraryDescriptorSPI : NSObject {
  @"NSURL" _url;  // offset 8, size 8
  @"<MTLLibrary>" _library;  // offset 16, size 8
  Q _options;  // offset 24, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (char)isEqual:(id)a0;
  - (void)setUrl:(id)a0;
  - (id)url;
  - (id)library;
  - (unsigned long long)options;
  - (void)setLibrary:(id)a0;
  - (void)setOptions:(unsigned long long)a0;
@end

@interface MTLEmulationIndirectArgumentBufferLayout : _MTLIndirectArgumentBufferLayout {
  Q _stride;  // offset 16, size 8
  Q _alignment;  // offset 24, size 8
  ^v _bufferIndices;  // offset 32, size 8
  ^v _textureIndices;  // offset 40, size 8
  ^v _samplerIndices;  // offset 48, size 8
  ^v _constantIndices;  // offset 56, size 8
  ^v _constantOffsets;  // offset 64, size 8
  ^v _visibleFunctionTableIndices;  // offset 72, size 8
  ^v _intersectionFunctionTableIndices;  // offset 80, size 8
  ^v _primitiveAccelerationStructureIndices;  // offset 88, size 8
  ^v _instanceAccelerationStructureIndices;  // offset 96, size 8
  Q _bufferOffset;  // offset 104, size 8
  Q _textureOffset;  // offset 112, size 8
  Q _samplerOffset;  // offset 120, size 8
  Q _visibleFunctionTableOffset;  // offset 128, size 8
  Q _intersectionFunctionTableOffset;  // offset 136, size 8
  Q _primitiveAccelerationStructureOffset;  // offset 144, size 8
  Q _instanceAccelerationStructureOffset;  // offset 152, size 8
}
  - (void)dealloc;
  - (unsigned long long)alignment;
  - (unsigned long long)encodedLength;
  - (unsigned long long)stride;
  - (char)bufferLayoutMatchesFrontEndLayout;
  - (unsigned long long)constantOffsetAtIndex:(unsigned long long)a0;
  - (unsigned int)hashMask;
  - (unsigned int)hashOffset;
  - (unsigned int)hashSignature;
  - (unsigned int)hashValue;
  - (id)initWithStructType:(id)a0;
  - (unsigned long long)offsetForBuffer:(unsigned long long)a0;
  - (unsigned long long)offsetForConstant:(unsigned long long)a0;
  - (unsigned long long)offsetForInstanceAccelerationStructure:(unsigned long long)a0;
  - (unsigned long long)offsetForIntersectionFunctionTable:(unsigned long long)a0;
  - (unsigned long long)offsetForPrimitiveAccelerationStructure:(unsigned long long)a0;
  - (unsigned long long)offsetForSampler:(unsigned long long)a0;
  - (unsigned long long)offsetForTexture:(unsigned long long)a0;
  - (unsigned long long)offsetForVisibleFunctionTable:(unsigned long long)a0;
  - (unsigned long long)uniqueIdentifierForComputePipelineAtIndex:(unsigned long long)a0 inIndirectArgumentBuffer:(id)a1 atOffset:(unsigned long long)a2;
  - (unsigned long long)uniqueIdentifierForRenderPipelineAtIndex:(unsigned long long)a0 inIndirectArgumentBuffer:(id)a1 atOffset:(unsigned long long)a2;
  - (unsigned long long)uniqueIdentifierForSamplerAtIndex:(unsigned long long)a0 inIndirectArgumentBuffer:(id)a1 atOffset:(unsigned long long)a2;
  - (unsigned long long)uniqueIdentifierForTextureAtIndex:(unsigned long long)a0 inIndirectArgumentBuffer:(id)a1 atOffset:(unsigned long long)a2;
  - (void *)virtualAddressForBufferAtIndex:(unsigned long long)a0 inIndirectArgumentBuffer:(id)a1 atOffset:(unsigned long long)a2;
@end

@interface MTLFunctionConstant : NSObject {
}
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLFunctionConstantInternal : MTLFunctionConstant {
  @"NSString" _name;  // offset 8, size 8
  Q _type;  // offset 16, size 8
  Q _index;  // offset 24, size 8
  c _required;  // offset 32, size 1
}
  - (void)dealloc;
  - (id)description;
  - (id)name;
  - (unsigned long long)type;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)index;
  - (id)initWithName:(id)a0 type:(unsigned long long)a1 index:(unsigned long long)a2 required:(char)a3;
  - (char)required;
@end

@interface MTLFunctionConstantValues : NSObject {
}
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLFunctionConstantValuesInternal : MTLFunctionConstantValues {
  ^v _constantStorage;  // offset 8, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (void)reset;
  - (void)setConstantValue:(const void *)a0 type:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setConstantValue:(const void *)a0 type:(unsigned long long)a1 withName:(id)a2;
  - (id)newConstantScriptForFunction:(id)a0 name:(id)a1 specializedName:(id)a2 errorMessage:(id *)a3;
  - (const void *)constantValueWithFunctionConstant:(id)a0;
  - (id)newIndexedConstantArray;
  - (id)newNamedConstantArray;
  - (void *)serializedConstantDataForFunction:(id)a0 dataSize:(unsigned long long *)a1 errorMessage:(id *)a2;
  - (void)setConstantValues:(const void *)a0 type:(unsigned long long)a1 withRange:(_NSRange)a2;
@end

@interface MTLFunctionDescriptor : NSObject {
  {MTLFunctionDescriptorPrivate="name"@"NSString""specializedName"@"NSString""options"Q"constantValues"@"MTLFunctionConstantValues""binaryArchives"@"NSArray""applyFunctionConstants"c"privateFunctions"@"NSArray"} _private;  // offset 8, size 56
  Q _pipelineOptions;  // offset 64, size 8
  @"NSDictionary" _pluginData;  // offset 72, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (id)name;
  - (void)setName:(id)a0;
  - (unsigned long long)options;
  - (unsigned long long)pipelineOptions;
  - (id)binaryArchives;
  - (id)constantValues;
  - (id)formattedDescription:(unsigned long long)a0;
  - (id)pluginData;
  - (id)privateFunctions;
  - (void)setApplyFunctionConstants:(char)a0;
  - (void)setBinaryArchives:(id)a0;
  - (void)setConstantValues:(id)a0;
  - (void)setPipelineOptions:(unsigned long long)a0;
  - (void)setPluginData:(id)a0;
  - (void)setPrivateFunctions:(id)a0;
  - (void)setOptions:(unsigned long long)a0;
  - (void)setSpecializedName:(id)a0;
  - (id)specializedName;
  - (char)applyFunctionConstants;
  // hashStableWithFunction:  (undecoded encoding '{?=[32C]}24@0:8@16': ran out of encoding)
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
  + (id)functionDescriptor;
@end

@interface MTLFunctionReflection : NSObject {
}
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLFunctionReflectionInternal : MTLFunctionReflection {
  @"NSArray" _builtInArguments;  // offset 8, size 8
  @"NSArray" _arguments;  // offset 16, size 8
  @"NSArray" _bindings;  // offset 24, size 8
  @"NSData" _pluginReturnData;  // offset 32, size 8
  Q _primitiveKind;  // offset 40, size 8
  @"NSArray" _tags;  // offset 48, size 8
}
  - (void)dealloc;
  - (id)arguments;
  - (id)bindings;
  - (id)builtInArguments;
  - (id)tags;
  - (id)initWithArguments:(id *)a0 argumentCount:(unsigned int)a1 builtInArgumentCount:(unsigned int)a2 globalBindings:(id *)a3 globalBindingCount:(unsigned int)a4 pluginReturnData:(id)a5 primitiveKind:(unsigned long long)a6 tags:(id *)a7 tagCount:(unsigned int)a8;
  - (id)initWithDevice:(id)a0 reflectionData:(id)a1 functionType:(unsigned long long)a2 options:(unsigned long long)a3;
  - (id)pluginReturnData;
  - (unsigned long long)primitiveKind;
@end

@interface MTLFunctionStitchingAttributeAlwaysInline : NSObject {
}
  - (id)description;
  - (id)formattedDescription:(unsigned long long)a0;
@end

@interface MTLFunctionStitchingAttributeKernel : NSObject {
}
  - (id)description;
  - (id)formattedDescription:(unsigned long long)a0;
@end

@interface MTLFunctionStitchingBuiltinThreadPositionInGrid : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (char)isEqual:(id)a0;
  - (id)formattedDescription:(unsigned long long)a0;
@end

@interface MTLFunctionStitchingBuiltinThreadPositionInThreadgroup : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (char)isEqual:(id)a0;
  - (id)formattedDescription:(unsigned long long)a0;
@end

@interface MTLFunctionStitchingEarlyReturnNode : MTLFunctionStitchingFunctionNode {
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)formattedDescription:(unsigned long long)a0;
  - (id)condition;
  - (id)initWithCondition:(id)a0 controlDependencies:(id)a1;
  - (void)setCondition:(id)a0;
@end

@interface MTLFunctionStitchingFunctionNode : NSObject {
  @"NSString" _name;  // offset 8, size 8
  @"NSArray" _arguments;  // offset 16, size 8
  @"NSArray" _controlDependencies;  // offset 24, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (id)name;
  - (id)arguments;
  - (void)setName:(id)a0;
  - (void)setArguments:(id)a0;
  - (id)formattedDescription:(unsigned long long)a0;
  - (id)controlDependencies;
  - (id)initWithName:(id)a0 arguments:(id)a1 controlDependencies:(id)a2;
  - (void)setControlDependencies:(id)a0;
@end

@interface MTLFunctionStitchingFunctionNodeSPI : MTLFunctionStitchingFunctionNode {
  c _isEarlyReturn;  // offset 32, size 1
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (char)isEqual:(id)a0;
  - (id)initWithName:(id)a0 arguments:(id)a1 controlDependencies:(id)a2 isEarlyReturn:(char)a3;
  - (char)isEarlyReturn;
  - (void)setIsEarlyReturn:(char)a0;
@end

@interface MTLFunctionStitchingGraph : NSObject {
  @"NSString" _functionName;  // offset 8, size 8
  @"NSArray" _nodes;  // offset 16, size 8
  @"MTLFunctionStitchingFunctionNode" _outputNode;  // offset 24, size 8
  @"NSArray" _attributes;  // offset 32, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (id)init;
  - (void)setAttributes:(id)a0;
  - (id)formattedDescription:(unsigned long long)a0;
  - (id)functionName;
  - (void)setFunctionName:(id)a0;
  - (id)attributes;
  - (id)nodes;
  - (void)setNodes:(id)a0;
  - (id)initWithFunctionName:(id)a0 nodes:(id)a1 outputNode:(id)a2 attributes:(id)a3;
  - (id)outputNode;
  - (void)setOutputNode:(id)a0;
@end

@interface MTLFunctionStitchingGraphSPI : MTLFunctionStitchingGraph {
}
  - (id)copyWithZone:(_NSZone *)a0;
@end

@interface MTLFunctionStitchingInputBuffer : NSObject {
  Q _bindIndex;  // offset 8, size 8
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (char)isEqual:(id)a0;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)bindIndex;
  - (id)initWithBindIndex:(unsigned long long)a0;
  - (void)setBindIndex:(unsigned long long)a0;
@end

@interface MTLFunctionStitchingInputBufferAddress : NSObject {
  c _dereference;  // offset 8, size 1
  Q _bindIndex;  // offset 16, size 8
  Q _byteOffset;  // offset 24, size 8
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (char)isEqual:(id)a0;
  - (id)formattedDescription:(unsigned long long)a0;
  - (void)setDereference:(char)a0;
  - (unsigned long long)bindIndex;
  - (unsigned long long)byteOffset;
  - (char)dereference;
  - (id)initWithBindIndex:(unsigned long long)a0;
  - (id)initWithBindIndex:(unsigned long long)a0 byteOffset:(unsigned long long)a1 dereference:(char)a2;
  - (void)setBindIndex:(unsigned long long)a0;
  - (void)setByteOffset:(unsigned long long)a0;
@end

@interface MTLFunctionStitchingInputImageblock : NSObject {
  Q _bindIndex;  // offset 8, size 8
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (char)isEqual:(id)a0;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)bindIndex;
  - (id)initWithBindIndex:(unsigned long long)a0;
  - (void)setBindIndex:(unsigned long long)a0;
@end

@interface MTLFunctionStitchingInputNode : NSObject {
  Q _argumentIndex;  // offset 8, size 8
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (char)isEqual:(id)a0;
  - (unsigned long long)argumentIndex;
  - (id)formattedDescription:(unsigned long long)a0;
  - (id)initWithArgumentIndex:(unsigned long long)a0;
  - (void)setArgumentIndex:(unsigned long long)a0;
@end

@interface MTLFunctionStitchingInputSampler : NSObject {
  Q _bindIndex;  // offset 8, size 8
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (char)isEqual:(id)a0;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)bindIndex;
  - (id)initWithBindIndex:(unsigned long long)a0;
  - (void)setBindIndex:(unsigned long long)a0;
@end

@interface MTLFunctionStitchingInputTexture : NSObject {
  Q _bindIndex;  // offset 8, size 8
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (char)isEqual:(id)a0;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)bindIndex;
  - (id)initWithBindIndex:(unsigned long long)a0;
  - (void)setBindIndex:(unsigned long long)a0;
@end

@interface MTLFunctionStitchingInputThreadgroup : NSObject {
  Q _bindIndex;  // offset 8, size 8
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (char)isEqual:(id)a0;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)bindIndex;
  - (id)initWithBindIndex:(unsigned long long)a0;
  - (void)setBindIndex:(unsigned long long)a0;
@end

@interface MTLFunctionVariant : NSObject {
  ^v _inputInfo;  // offset 8, size 8
  Q _inputInfoSize;  // offset 16, size 8
  @"NSObject<OS_dispatch_data>" _debugInstrumentationData;  // offset 24, size 8
}
  - (void)dealloc;
  - (id)debugInstrumentationData;
  - (void)setDebugInstrumentationData:(id)a0;
  - (id)initWithCompilerOutput:(id)a0;
  - (const void *)inputInfoAndSize:(unsigned long long *)a0;
  - (const void *)outputInfoAndSize:(unsigned long long *)a0;
  - (void)setInputInfo:(const void *)a0 size:(unsigned long long)a1;
  - (void)setOutputInfo:(const void *)a0 size:(unsigned long long)a1;
@end

@interface MTLGPUBVHBuilder : MTLBVHBuilder {
  @"<MTLDevice>" _device;  // offset 8, size 8
  I _threadgroupSize;  // offset 16, size 4
  I _batchSize;  // offset 20, size 4
  I _batchThreshold;  // offset 24, size 4
  I _binningTGSize;  // offset 28, size 4
  I _spatialBinningTGSize;  // offset 32, size 4
  I _splitTGSize;  // offset 36, size 4
  I _dispatchBinsTGSize;  // offset 40, size 4
  I _dispatchBinsSmallTGSize;  // offset 44, size 4
  c _supportsDispatchThreadsWithIndirectBuffer;  // offset 48, size 1
  @"<MTLLibrary>" _library;  // offset 56, size 8
  {PipelineCache<PipelineKey>="map"{unordered_map<PipelineCache<PipelineKey>::HashKey, PipelineValue, PipelineCache<PipelineKey>::Hasher, std::equal_to<PipelineCache<PipelineKey>::HashKey>, std::allocator<std::pair<const PipelineCache<PipelineKey>::HashKey, PipelineValue>>>="__table_"{__hash_table<std::__hash_value_type<PipelineCache<PipelineKey>::HashKey, PipelineValue>, std::__unordered_map_hasher<PipelineCache<PipelineKey>::HashKey, std::__hash_value_type<PipelineCache<PipelineKey>::HashKey, PipelineValue>, PipelineCache<PipelineKey>::Hasher, std::equal_to<PipelineCache<PipelineKey>::HashKey>>, std::__unordered_map_equal<PipelineCache<PipelineKey>::HashKey, std::__hash_value_type<PipelineCache<PipelineKey>::HashKey, PipelineValue>, std::equal_to<PipelineCache<PipelineKey>::HashKey>, PipelineCache<PipelineKey>::Hasher>, std::allocator<std::__hash_value_type<PipelineCache<PipelineKey>::HashKey, PipelineValue>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<PipelineCache<PipelineKey>::HashKey, PipelineValue>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<PipelineCache<PipelineKey>::HashKey, PipelineValue>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<PipelineCache<PipelineKey>::HashKey, PipelineValue>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<PipelineCache<PipelineKey>::HashKey, PipelineValue>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<PipelineCache<PipelineKey>::HashKey, PipelineValue>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<PipelineCache<PipelineKey>::HashKey, PipelineValue>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<PipelineCache<PipelineKey>::HashKey, PipelineValue>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<PipelineCache<PipelineKey>::HashKey, PipelineValue>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<PipelineCache<PipelineKey>::HashKey, PipelineValue>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<PipelineCache<PipelineKey>::HashKey, std::__hash_value_type<PipelineCache<PipelineKey>::HashKey, PipelineValue>, PipelineCache<PipelineKey>::Hasher, std::equal_to<PipelineCache<PipelineKey>::HashKey>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<PipelineCache<PipelineKey>::HashKey, std::__hash_value_type<PipelineCache<PipelineKey>::HashKey, PipelineValue>, std::equal_to<PipelineCache<PipelineKey>::HashKey>, PipelineCache<PipelineKey>::Hasher>>="__value_"f}}}"baseThreadgroupSize"Q"createPipeline"{function<id<MTLComputePipelineState> (const PipelineKey &)>="__f_"{__value_func<id<MTLComputePipelineState> (const PipelineKey &)>="__buf_"{type="__lx"[32C]}"__f_"^v}}"_supportsSIMDReduction"B"_supportsSIMDShuffleAndFill"B"_useFastBestObjectSplit"B"_pipelineCacheLock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}} _pipelineCache;  // offset 64, size 112
  {?="width"Q"height"Q"depth"Q} _maxThreadsPerThreadgroup;  // offset 176, size 24
  ^{MTLGPUBVHBuilderPipelineInfo=*cc} _pipelineInfos;  // offset 200, size 8
  I KERNEL_INDEX_DISPATCH_BINS;  // offset 208, size 4
  I KERNEL_INDEX_BIN_FRAGMENTS;  // offset 212, size 4
  I KERNEL_INDEX_CLEAR_BATCHES;  // offset 216, size 4
  I KERNEL_INDEX_CREATE_BVH_NODES;  // offset 220, size 4
  I KERNEL_INDEX_FIND_BEST_SPLIT;  // offset 224, size 4
  I KERNEL_INDEX_SPLIT_FRAGMENTS;  // offset 228, size 4
  I KERNEL_INDEX_BIN_FRAGMENTS_SPATIAL;  // offset 232, size 4
  I KERNEL_INDEX_FIND_BEST_SPATIAL_SPLIT;  // offset 236, size 4
  I KERNEL_INDEX_INITIALIZE_QUEUE;  // offset 240, size 4
  I KERNEL_INDEX_INITIALIZE_DEBUG_FRAGMENT_INDICES;  // offset 244, size 4
  I KERNEL_INDEX_INITIALIZE_FRAGMENT_INDICES;  // offset 248, size 4
  I KERNEL_INDEX_INITIALIZE_FRAGMENTS;  // offset 252, size 4
  I KERNEL_INDEX_INITIALIZE_COUNTERS;  // offset 256, size 4
  I KERNEL_INDEX_INITIALIZE_BINNING_COUNTERS;  // offset 260, size 4
  I KERNEL_INDEX_ENQUEUE_LEAF_NODE_SPLITS;  // offset 264, size 4
  I KERNEL_INDEX_GET_POLYGON_FRAGMENTS;  // offset 268, size 4
  I KERNEL_INDEX_GET_BOUNDING_BOX_FRAGMENTS;  // offset 272, size 4
  I KERNEL_INDEX_GET_CURVE_FRAGMENTS;  // offset 276, size 4
  I KERNEL_INDEX_WRITE_BVH_METADATA;  // offset 280, size 4
  I KERNEL_INDEX_SET_COUNTERS;  // offset 284, size 4
  I KERNEL_INDEX_COPY_COUNTERS;  // offset 288, size 4
  I KERNEL_INDEX_DISPATCH_INDIRECT;  // offset 292, size 4
  I KERNEL_INDEX_ENCODE_MTL_BVH_NODE0;  // offset 296, size 4
  I KERNEL_INDEX_ENCODE_MTL_PRIMITIVE_BVH;  // offset 300, size 4
  I KERNEL_INDEX_ENCODE_MTL_INSTANCE_BVH;  // offset 304, size 4
  I KERNEL_INDEX_ENCODE_MTL_PRIMITIVE_BVH_INNER_NODE;  // offset 308, size 4
  I KERNEL_INDEX_ENCODE_MTL_INSTANCE_BVH_INNER_NODE;  // offset 312, size 4
  I KERNEL_INDEX_ENCODE_MTL_TRIANGLE_BVH_LEAF_NODE;  // offset 316, size 4
  I KERNEL_INDEX_ENCODE_MTL_BBOX_BVH_LEAF_NODE;  // offset 320, size 4
  I KERNEL_INDEX_ENCODE_MTL_CURVE_BVH_LEAF_NODE;  // offset 324, size 4
  I KERNEL_INDEX_ENCODE_MTL_CURVE_BVH_CONTROL_POINTS;  // offset 328, size 4
  I KERNEL_INDEX_ENCODE_MTL_INSTANCE_BVH_LEAF_NODE_DEFAULT;  // offset 332, size 4
  I KERNEL_INDEX_ENCODE_MTL_INSTANCE_BVH_LEAF_NODE_USER_ID;  // offset 336, size 4
  I KERNEL_INDEX_ENCODE_MTL_INSTANCE_BVH_LEAF_NODE_INDIRECT;  // offset 340, size 4
  I KERNEL_INDEX_ENCODE_MTL_INSTANCE_BVH_RESOURCE_IDS_DEFAULT;  // offset 344, size 4
  I KERNEL_INDEX_ENCODE_MTL_INSTANCE_BVH_RESOURCE_IDS_USER_ID;  // offset 348, size 4
  I KERNEL_INDEX_ENCODE_MTL_INSTANCE_BVH_RESOURCE_IDS_INDIRECT;  // offset 352, size 4
  I KERNEL_INDEX_GET_COMPACTED_MTL_BVH_SIZE_32;  // offset 356, size 4
  I KERNEL_INDEX_GET_COMPACTED_MTL_BVH_SIZE_64;  // offset 360, size 4
  I KERNEL_INDEX_GET_MTL_BVH_SIZE;  // offset 364, size 4
  I KERNEL_INDEX_GET_MTL_BVH_DEPTH;  // offset 368, size 4
  I KERNEL_INDEX_COPY_AND_COMPACT_MTL_BVH_HEADER;  // offset 372, size 4
  I KERNEL_INDEX_COPY_MTL_BVH_HEADER;  // offset 376, size 4
  I KERNEL_INDEX_COPY_MTL_BVH_INNER_NODES;  // offset 380, size 4
  I KERNEL_INDEX_COPY_MTL_BVH_LEAF_NODES;  // offset 384, size 4
  I KERNEL_INDEX_COPY_MTL_BVH_PRIMITIVES;  // offset 388, size 4
  I KERNEL_INDEX_COPY_MTL_BVH_GEOMETRIES;  // offset 392, size 4
  I KERNEL_INDEX_COPY_MTL_BVH_TRANSFORMS;  // offset 396, size 4
  I KERNEL_INDEX_COPY_MTL_PRIMITIVE_BVHS;  // offset 400, size 4
  I KERNEL_INDEX_COPY_MTL_BVH_CONTROL_POINTS;  // offset 404, size 4
  I KERNEL_INDEX_COPY_MTL_BVH_RESOURCE_IDS;  // offset 408, size 4
  I KERNEL_INDEX_GET_MTL_INSTANCE_BOUNDING_BOXES_DEFAULT;  // offset 412, size 4
  I KERNEL_INDEX_GET_MTL_INSTANCE_BOUNDING_BOXES_USER_ID;  // offset 416, size 4
  I KERNEL_INDEX_GET_MTL_INSTANCE_BOUNDING_BOXES_INDIRECT;  // offset 420, size 4
  I KERNEL_INDEX_COPY;  // offset 424, size 4
  I KERNEL_INDEX_REFIT_TRIANGLE_LEAF_NODE;  // offset 428, size 4
  I KERNEL_INDEX_REFIT_TRIANGLE_LEAF_NODE_IN_PLACE;  // offset 432, size 4
  I KERNEL_INDEX_REFIT_BBOX_LEAF_NODE;  // offset 436, size 4
  I KERNEL_INDEX_REFIT_BBOX_LEAF_NODE_IN_PLACE;  // offset 440, size 4
  I KERNEL_INDEX_REFIT_CURVE_LEAF_NODE;  // offset 444, size 4
  I KERNEL_INDEX_REFIT_CURVE_LEAF_NODE_IN_PLACE;  // offset 448, size 4
  I KERNEL_INDEX_REFIT_CURVE_CONTROL_POINTS;  // offset 452, size 4
  I KERNEL_INDEX_REFIT_CURVE_CONTROL_POINTS_IN_PLACE;  // offset 456, size 4
  I KERNEL_INDEX_REFIT_INSTANCE_LEAF_NODE_DEFAULT;  // offset 460, size 4
  I KERNEL_INDEX_REFIT_INSTANCE_LEAF_NODE_USER_ID;  // offset 464, size 4
  I KERNEL_INDEX_REFIT_INSTANCE_LEAF_NODE_INDIRECT;  // offset 468, size 4
  I KERNEL_INDEX_REFIT_INSTANCE_LEAF_NODE_DEFAULT_IN_PLACE;  // offset 472, size 4
  I KERNEL_INDEX_REFIT_INSTANCE_LEAF_NODE_USER_ID_IN_PLACE;  // offset 476, size 4
  I KERNEL_INDEX_REFIT_INSTANCE_LEAF_NODE_INDIRECT_IN_PLACE;  // offset 480, size 4
  I KERNEL_INDEX_REFIT_INSTANCE_RESOURCE_IDS_DEFAULT;  // offset 484, size 4
  I KERNEL_INDEX_REFIT_INSTANCE_RESOURCE_IDS_USER_ID;  // offset 488, size 4
  I KERNEL_INDEX_REFIT_INSTANCE_RESOURCE_IDS_INDIRECT;  // offset 492, size 4
  I KERNEL_INDEX_REFIT_INSTANCE_RESOURCE_IDS_DEFAULT_IN_PLACE;  // offset 496, size 4
  I KERNEL_INDEX_REFIT_INSTANCE_RESOURCE_IDS_USER_ID_IN_PLACE;  // offset 500, size 4
  I KERNEL_INDEX_REFIT_INSTANCE_RESOURCE_IDS_INDIRECT_IN_PLACE;  // offset 504, size 4
  I KERNEL_INDEX_REFIT_INNER_NODE;  // offset 508, size 4
  I KERNEL_INDEX_REFIT_INNER_NODE_IN_PLACE;  // offset 512, size 4
  I KERNEL_INDEX_REFIT_GEOMETRIES;  // offset 516, size 4
  I KERNEL_INDEX_REFIT_GEOMETRIES_IN_PLACE;  // offset 520, size 4
  I KERNEL_INDEX_GET_SERIALIZED_MTL_BVH_SIZE;  // offset 524, size 4
  I KERNEL_INDEX_GET_SERIALIZED_MTL_BVH_RAW_SIZE;  // offset 528, size 4
  I KERNEL_INDEX_GET_DESERIALIZED_MTL_BVH_SIZE;  // offset 532, size 4
  I KERNEL_INDEX_GET_DESERIALIZED_MTL_PRIMITIVE_BVH_SIZES;  // offset 536, size 4
  I KERNEL_INDEX_WRITE_MTL_BVH_SERIALIZATION_DATA;  // offset 540, size 4
  I KERNEL_INDEX_WRITE_SERIALIZED_MTL_BVH;  // offset 544, size 4
  I KERNEL_INDEX_WRITE_DESERIALIZED_MTL_BVH;  // offset 548, size 4
  I KERNEL_INDEX_GET_GEOMETRY_SIZE;  // offset 552, size 4
  I KERNEL_INDEX_GET_GEOMETRY_PRIMITIVE_COUNT;  // offset 556, size 4
  I KERNEL_INDEX_EXTRACT_MTL_BVH_PRIMITIVES;  // offset 560, size 4
  I KERNEL_INDEX_WRITE_MTL_BVH_SIZES_1_1;  // offset 564, size 4
  I KERNEL_INDEX_EXTRACT_MTL_BVH_HEADER_1_1;  // offset 568, size 4
  I KERNEL_INDEX_EXTRACT_MTL_BVH_INNER_NODES;  // offset 572, size 4
  I KERNEL_INDEX_EXTRACT_MTL_BVH_LEAF_NODES_1_1;  // offset 576, size 4
  I KERNEL_INDEX_EXTRACT_MTL_BVH_PRIMITIVE_NODES;  // offset 580, size 4
  I KERNEL_INDEX_PATCH_SERIALIZED_MTL_BVH;  // offset 584, size 4
  I KERNEL_INDEX_PATCH_DESERIALIZED_MTL_BVH;  // offset 588, size 4
  I KERNEL_INDEX_EXTRACT_MTL_BVH_GEOMETRY;  // offset 592, size 4
  I KERNEL_INDEX_EXTRACT_MTL_BVH_TRANSFORMS;  // offset 596, size 4
  I KERNEL_INDEX_DISPATCH_INDIRECT_64;  // offset 600, size 4
  I KERNEL_INDEX_DISPATCH_BINS_WIDE;  // offset 604, size 4
  I KERNEL_INDEX_MEMCPY_INDIRECT_64;  // offset 608, size 4
  I KERNEL_INDEX_BREADTH_FIRST_LAYOUT_INIT;  // offset 612, size 4
  I KERNEL_INDEX_BREADTH_FIRST_LAYOUT_FINISH_ITERATION;  // offset 616, size 4
  I KERNEL_INDEX_BREADTH_FIRST_LAYOUT_CLASSIFY;  // offset 620, size 4
  I KERNEL_INDEX_BREADTH_FIRST_LAYOUT;  // offset 624, size 4
  I KERNEL_INDEX_PREFIX_SUM;  // offset 628, size 4
  I KERNEL_INDEX_PREFIX_SUM_REDUCE;  // offset 632, size 4
  I KERNEL_INDEX_PREFIX_SUM_ADD;  // offset 636, size 4
  I KERNEL_INDEX_COPY_FRAGMENT_INDICES;  // offset 640, size 4
  I KERNEL_INDEX_WRITE_MTL_BVH_SIZES_1_0;  // offset 644, size 4
  I KERNEL_INDEX_EXTRACT_MTL_BVH_HEADER_1_0;  // offset 648, size 4
  I KERNEL_INDEX_EXTRACT_MTL_BVH_LEAF_NODES_1_0;  // offset 652, size 4
  I KERNEL_INDEX_WRITE_SERIALIZATION_DATA;  // offset 656, size 4
  I KERNEL_INDEX_ENCODE_PRIMITIVE_DATA;  // offset 660, size 4
  I KERNEL_INDEX_REFIT_PRIMITIVE_DATA;  // offset 664, size 4
  I KERNEL_INDEX_REFIT_PRIMITIVE_DATA_IN_PLACE;  // offset 668, size 4
  I KERNEL_INDEX_COPY_PRIMITIVE_DATA;  // offset 672, size 4
  I KERNEL_INDEX_EXTRACT_PRIMITIVE_DATA;  // offset 676, size 4
  I KERNEL_INDEX_WRITE_MTL_BVH_SIZES_1_2;  // offset 680, size 4
  I KERNEL_INDEX_EXTRACT_MTL_BVH_GEOMETRY_1_2;  // offset 684, size 4
  I KERNEL_INDEX_REFIT_HEADER;  // offset 688, size 4
  I KERNEL_INDEX_REFIT_HEADER_IN_PLACE;  // offset 692, size 4
  I KERNEL_INDEX_FINISH_BUILD_ITERATION;  // offset 696, size 4
  I KERNEL_INDEX_THREADGROUP_BREADTH_FIRST_LAYOUT;  // offset 700, size 4
  I KERNEL_INDEX_BIN_FRAGMENTS_TEMPORAL;  // offset 704, size 4
  I KERNEL_INDEX_FIND_BEST_TEMPORAL_SPLIT;  // offset 708, size 4
  I KERNEL_INDEX_EXTRACT_MTL_BVH_LEAF_NODES_1_3;  // offset 712, size 4
  I KERNEL_INDEX_WRITE_MTL_BVH_SIZES_1_3;  // offset 716, size 4
  I KERNEL_INDEX_SPLIT_FRAGMENTS_PREFIX_SUM;  // offset 720, size 4
  I KERNEL_INDEX_ZERO_BUFFER;  // offset 724, size 4
  I KERNEL_INDEX_WRITE_MTL_BVH_SIZES_1_4;  // offset 728, size 4
  I KERNEL_INDEX_WRITE_MTL_BVH_SIZES_1_5;  // offset 732, size 4
  I KERNEL_INDEX_EXTRACT_MTL_BVH_HEADER_1_4;  // offset 736, size 4
  I KERNEL_INDEX_EXTRACT_MTL_BVH_HEADER_1_5;  // offset 740, size 4
  I KERNEL_INDEX_EXTRACT_CONTROL_POINT_DATA;  // offset 744, size 4
  I KERNEL_INDEX_EXTRACT_MTL_BVH_GEOMETRY_1_5;  // offset 748, size 4
}
  - (void)dealloc;
  - (void).cxx_destruct;
  - (id).cxx_construct;
  - (id)initWithDevice:(id)a0;
  - (char)isCompatibleWithAccelerationStructure:(?)a0;
  - (void)dispatchIndirect:(id)a0 indirectBuffer:(id)a1 indirectBufferOffset:(unsigned long long)a2 counterBuffer:(id)a3 counterBufferOffset:(unsigned long long)a4 counterIndex:(unsigned long long)a5 threadgroupDivisor:(unsigned long long)a6 encoder:(id)a7;
  - (bool)useResourceBufferForDescriptor:(id)a0;
  - (unsigned long long)getGenericBVHSizeForDescriptor:(id)a0;
  - (void)addPrefixSumsWithEncoder:(id)a0 inputBuffer:(id)a1 inputBufferOffset:(unsigned long long)a2 reducedBuffer:(id)a3 reducedBufferOffset:(unsigned long long)a4 countBuffer:(id)a5 countBufferOffset:(unsigned long long)a6 capacity:(unsigned long long)a7;
  - (void)buildGenericBVHWithEncoder:(id)a0 descriptor:(id)a1 outputBuffer:(id)a2 outputBufferOffset:(unsigned long long)a3 scratchBuffer:(id)a4 scratchBufferOffset:(unsigned long long)a5;
  - (void)buildGenericBVHWithEncoder:(id)a0 descriptor:(id)a1 outputBuffer:(id)a2 outputBufferOffset:(unsigned long long)a3 scratchBuffer:(id)a4 scratchBufferOffset:(unsigned long long)a5 primitiveCountBuffer:(id)a6 primitiveCountBufferOffset:(unsigned long long)a7;
  - (void)buildWithEncoder:(id)a0 descriptor:(id)a1 scratchBuffer:(id)a2 scratchBufferOffset:(unsigned long long)a3 fragmentBuffer:(id)a4 fragmentBufferOffset:(unsigned long long)a5 fragmentIndexBuffer0:(id)a6 fragmentIndexBuffer0Offset:(unsigned long long)a7 nodeBuffer:(id)a8 nodeBufferOffset:(unsigned long long)a9 childIndexBuffer:(id)a10 childIndexBufferOffset:(unsigned long long)a11 counterBuffer:(id)a12 counterBufferOffset:(unsigned long long)a13 fragmentCountBuffer:(id)a14 fragmentCountBufferOffset:(unsigned long long)a15 boundsMinBuffer:(id)a16 boundsMinBufferOffset:(unsigned long long)a17 boundsMaxBuffer:(id)a18 boundsMaxBufferOffset:(unsigned long long)a19 boundsEndMinBuffer:(id)a20 boundsEndMinBufferOffset:(unsigned long long)a21 boundsEndMaxBuffer:(id)a22 boundsEndMaxBufferOffset:(unsigned long long)a23 boundsEndTimeBuffer:(id)a24 boundsEndTimeBufferOffset:(unsigned long long)a25 boundsStartTimeBuffer:(id)a26 boundsStartTimeBufferOffset:(unsigned long long)a27 scratchBufferOffsets:(ScratchBufferOffset *)a28;
  - (void)copyAndCompactMTLSWBVHWithEncoder:(id)a0 sourceBuffer:(id)a1 sourceBufferOffset:(unsigned long long)a2 toBuffer:(id)a3 destinationBufferOffset:(unsigned long long)a4 destinationMTLResourceID:(MTLResourceID)a5 destinationAccelerationStructureUniqueIdentifier:(unsigned long long)a6;
  - (void)copyAndCompactMTLSWBVHWithEncoder:(id)a0 sourceBuffer:(id)a1 sourceBufferOffset:(unsigned long long)a2 toBuffer:(id)a3 destinationBufferOffset:(unsigned long long)a4 destinationMTLResourceID:(MTLResourceID)a5 destinationUniqueIdentifier:(unsigned long long)a6;
  - (void)copyFromBuffer:(id)a0 sourceBufferOffset:(unsigned long long)a1 toBuffer:(id)a2 destinationBufferOffset:(unsigned long long)a3 length:(unsigned long long)a4 encoder:(id)a5;
  - (void)copyMTLSWBVHWithEncoder:(id)a0 sourceBuffer:(id)a1 sourceBufferOffset:(unsigned long long)a2 toBuffer:(id)a3 destinationBufferOffset:(unsigned long long)a4 destinationMTLResourceID:(MTLResourceID)a5 destinationAccelerationStructureUniqueIdentifier:(unsigned long long)a6;
  - (void)copyMTLSWBVHWithEncoder:(id)a0 sourceBuffer:(id)a1 sourceBufferOffset:(unsigned long long)a2 toBuffer:(id)a3 destinationBufferOffset:(unsigned long long)a4 destinationMTLResourceID:(MTLResourceID)a5 destinationAccelerationStructureUniqueIdentifier:(unsigned long long)a6 compact:(char)a7 copyVertexData:(char)a8 copyPerPrimitiveData:(char)a9;
  - (void)copyMTLSWBVHWithEncoder:(id)a0 sourceBuffer:(id)a1 sourceBufferOffset:(unsigned long long)a2 toBuffer:(id)a3 destinationBufferOffset:(unsigned long long)a4 destinationMTLResourceID:(MTLResourceID)a5 destinationUniqueIdentifier:(unsigned long long)a6;
  - (void)copyMTLSWBVHWithEncoder:(id)a0 sourceBuffer:(id)a1 sourceBufferOffset:(unsigned long long)a2 toBuffer:(id)a3 destinationBufferOffset:(unsigned long long)a4 destinationMTLResourceID:(MTLResourceID)a5 destinationUniqueIdentifier:(unsigned long long)a6 compact:(char)a7 copyVertexData:(char)a8 copyPerPrimitiveData:(char)a9;
  - (void)dispatchIndirect64:(id)a0 indirectBuffer:(id)a1 indirectBufferOffset:(unsigned long long)a2 threadCountBuffer:(id)a3 threadCountBufferOffset:(unsigned long long)a4 threadCountIndex:(unsigned long long)a5 threadgroupDivisor:(unsigned long long)a6 encoder:(id)a7;
  - (void)dispatchIndirect:(id)a0 counterBuffer:(id)a1 counterBufferOffset:(unsigned long long)a2 counterIndex:(unsigned long long)a3 threadgroupSize:(unsigned long long)a4 encoder:(id)a5;
  - (void)dispatchIndirect:(id)a0 counterBuffer:(id)a1 counterBufferOffset:(unsigned long long)a2 threadgroupSize:(unsigned long long)a3 encoder:(id)a4;
  - (void)dispatchIndirect:(id)a0 indirectBuffer:(id)a1 indirectBufferOffset:(unsigned long long)a2 counterBuffer:(id)a3 counterBufferOffset:(unsigned long long)a4 counterIndex:(unsigned long long)a5 threadgroupDivisor:(unsigned long long)a6 threadgroupSize:(unsigned long long)a7 encoder:(id)a8;
  - (void)dispatchIndirect:(id)a0 indirectBuffer:(id)a1 indirectBufferOffset:(unsigned long long)a2 threadCountBuffer:(id)a3 threadCountBufferOffset:(unsigned long long)a4 threadCountIndex:(unsigned long long)a5 threadgroupDivisor:(unsigned long long)a6 encoder:(id)a7;
  - (void)dispatchIndirect:(id)a0 indirectBuffer:(id)a1 indirectBufferOffset:(unsigned long long)a2 threadCountBuffer:(id)a3 threadCountBufferOffset:(unsigned long long)a4 threadCountIndex:(unsigned long long)a5 threadgroupDivisor:(unsigned long long)a6 threadgroupSize:(unsigned long long)a7 encoder:(id)a8;
  - (void)encodeMTLSWBVHWithEncoder:(id)a0 descriptor:(id)a1 bvhDescriptor:(id)a2 outputBuffer:(id)a3 outputBufferOffset:(unsigned long long)a4 genericBVHBuffer:(id)a5 genericBVHBufferOffset:(unsigned long long)a6 scratchBuffer:(id)a7 scratchBufferOffset:(unsigned long long)a8 accelerationStructureUniqueIdentifier:(unsigned long long)a9;
  - (void)encodeMTLSWBVHWithEncoder:(id)a0 descriptor:(id)a1 bvhDescriptor:(id)a2 outputBuffer:(id)a3 outputBufferOffset:(unsigned long long)a4 genericBVHBuffer:(id)a5 genericBVHBufferOffset:(unsigned long long)a6 scratchBuffer:(id)a7 scratchBufferOffset:(unsigned long long)a8 gpuResourceID:(MTLResourceID)a9 accelerationStructureUniqueIdentifier:(unsigned long long)a10;
  - (void)encodeMTLSWBVHWithEncoder:(id)a0 descriptor:(id)a1 bvhDescriptor:(id)a2 outputBuffer:(id)a3 outputBufferOffset:(unsigned long long)a4 genericBVHBuffer:(id)a5 genericBVHBufferOffset:(unsigned long long)a6 scratchBuffer:(id)a7 scratchBufferOffset:(unsigned long long)a8 uniqueIdentifier:(unsigned long long)a9;
  - (void)fastIndirectGPUMemcpyWithEncoder:(id)a0 indirectBuffer:(id)a1 indirectBufferOffset:(unsigned long long)a2 srcBuffer:(id)a3 srcBufferOffset:(unsigned long long)a4 dstBuffer:(id)a5 dstBufferOffset:(unsigned long long)a6 lengthBuffer:(id)a7 lengthOffset:(unsigned long long)a8 retainedResources:(id)a9;
  - (unsigned long long)fragmentScratchSizeForDescriptor:(id)a0;
  - (unsigned long long)fragmentTotalThreadgroupCountForDescriptor:(id)a0;
  - (void)getBoundingBoxFragmentsWithEncoder:(id)a0 descriptor:(id)a1 outputBuffer:(id)a2 outputBufferOffset:(unsigned long long)a3 primitiveCountBuffer:(id)a4 primitiveCountBufferOffset:(unsigned long long)a5 fragmentBuffer:(id)a6 fragmentBufferOffset:(unsigned long long)a7 fragmentCountBuffer:(id)a8 fragmentCountBufferOffset:(unsigned long long)a9 boundsMinBuffer:(id)a10 boundsMinBufferOffset:(unsigned long long)a11 boundsMaxBuffer:(id)a12 boundsMaxBufferOffset:(unsigned long long)a13 boundsEndMinBuffer:(id)a14 boundsEndMinBufferOffset:(unsigned long long)a15 boundsEndMaxBuffer:(id)a16 boundsEndMaxBufferOffset:(unsigned long long)a17 boundsEndTimeBuffer:(id)a18 boundsEndTimeBufferOffset:(unsigned long long)a19 boundsStartTimeBuffer:(id)a20 boundsStartTimeBufferOffset:(unsigned long long)a21 fragmentScratchBuffer:(id)a22 fragmentScratchBufferOffset:(unsigned long long)a23;
  - (unsigned long long)getBuildScratchBufferSizeForDescriptor:(id)a0;
  - (void)getCurveFragmentsWithEncoder:(id)a0 descriptor:(id)a1 outputBuffer:(id)a2 outputBufferOffset:(unsigned long long)a3 primitiveCountBuffer:(id)a4 primitiveCountBufferOffset:(unsigned long long)a5 fragmentBuffer:(id)a6 fragmentBufferOffset:(unsigned long long)a7 fragmentCountBuffer:(id)a8 fragmentCountBufferOffset:(unsigned long long)a9 boundsMinBuffer:(id)a10 boundsMinBufferOffset:(unsigned long long)a11 boundsMaxBuffer:(id)a12 boundsMaxBufferOffset:(unsigned long long)a13 boundsEndMinBuffer:(id)a14 boundsEndMinBufferOffset:(unsigned long long)a15 boundsEndMaxBuffer:(id)a16 boundsEndMaxBufferOffset:(unsigned long long)a17 boundsEndTimeBuffer:(id)a18 boundsEndTimeBufferOffset:(unsigned long long)a19 boundsStartTimeBuffer:(id)a20 boundsStartTimeBufferOffset:(unsigned long long)a21;
  - (unsigned long long)getEncodeMTLSWBVHScratchBufferSizeForDescriptor:(id)a0 bvhDescriptor:(id)a1;
  - (unsigned long long)getGenericBVHSizeForDescriptor:(id)a0 nodeOffset:(unsigned long long *)a1 fragmentOffset:(unsigned long long *)a2 fragmentIndexOffset:(unsigned long long *)a3 childIndexOffset:(unsigned long long *)a4;
  - (void)getMTLInstanceBoundingBoxesWithEncoder:(id)a0 descriptor:(id)a1 boundingBoxBuffer:(id)a2 boundingBoxBufferOffset:(unsigned long long)a3;
  - (?)getMTLSWBVHSizeAndOffsetsForDescriptor:(id)a0 bvhDescriptor:(id)a1;
  - (unsigned long long)getMTLSWBVHSizeForDescriptor:(id)a0 bvhDescriptor:(id)a1;
  - (unsigned long long)getMTLSWBVHSizeForDescriptor:(id)a0 bvhDescriptor:(id)a1 refitDataOffset:(unsigned long long *)a2 innerNodeOffset:(unsigned long long *)a3 leafNodeOffset:(unsigned long long *)a4 primitiveOffset:(unsigned long long *)a5 controlPointOffset:(unsigned long long *)a6 primitiveRefitDataOffset:(unsigned long long *)a7 geometryOffset:(unsigned long long *)a8 primitiveBVHOffset:(unsigned long long *)a9 transformOffset:(unsigned long long *)a10 instancedResourceIDsOffset:(unsigned long long *)a11;
  - (void)getPolygonFragmentsWithEncoder:(id)a0 descriptor:(id)a1 outputBuffer:(id)a2 outputBufferOffset:(unsigned long long)a3 primitiveCountBuffer:(id)a4 primitiveCountBufferOffset:(unsigned long long)a5 fragmentBuffer:(id)a6 fragmentBufferOffset:(unsigned long long)a7 fragmentCountBuffer:(id)a8 fragmentCountBufferOffset:(unsigned long long)a9 boundsMinBuffer:(id)a10 boundsMinBufferOffset:(unsigned long long)a11 boundsMaxBuffer:(id)a12 boundsMaxBufferOffset:(unsigned long long)a13 boundsEndMinBuffer:(id)a14 boundsEndMinBufferOffset:(unsigned long long)a15 boundsEndMaxBuffer:(id)a16 boundsEndMaxBufferOffset:(unsigned long long)a17 boundsEndTimeBuffer:(id)a18 boundsEndTimeBufferOffset:(unsigned long long)a19 boundsStartTimeBuffer:(id)a20 boundsStartTimeBufferOffset:(unsigned long long)a21;
  - (unsigned long long)getRefitScratchBufferSizeForDescriptor:(id)a0 bvhDescriptor:(id)a1;
  - (void)initPipelinesWithDevice:(id)a0;
  - (void)initializeCounterBuffer:(id)a0 counterBuffer:(id)a1 counterBufferOffset:(unsigned long long)a2;
  - (void)layoutNodesBreadthFirstWithEncoder:(id)a0 descriptor:(id)a1 BVHBuffer:(id)a2 BVHBufferOffset:(unsigned long long)a3 counterBuffer:(id)a4 counterBufferOffset:(unsigned long long)a5 nodeMappingBuffer:(id)a6 nodeMappingBufferOffset:(unsigned long long)a7 levelOffsetsBuffer:(id)a8 levelOffsetsBufferOffset:(unsigned long long)a9 levelCountsBuffer:(id)a10 levelCountsBufferOffset:(unsigned long long)a11 scratchBuffer:(id)a12 scratchBufferOffset:(unsigned long long)a13;
  - (unsigned long long)maxDepthForDescriptor:(id)a0;
  - (id)newGeometryBufferWithGeometryDescriptors:(id)a0 retainedResources:(id)a1;
  - (id)newIndirectBufferWithCapacity:(unsigned long long)a0 withRetainedResources:(id)a1 indirectBufferStride:(unsigned long long *)a2;
  - (id)newInstanceBufferWithBVHs:(id)a0 retainedResources:(id)a1 encoder:(id)a2;
  - (id)newInstanceBufferWithBVHs:(id)a0 retainedResources:(id)a1 encoder:(id)a2 encodedStride:(unsigned long long *)a3;
  - (id)newPrimitiveCountBufferWithEncoder:(id)a0 descriptor:(id)a1 retainedResources:(id)a2;
  - (id)newResourceBufferWithDescriptor:(id)a0 retainedResources:(id)a1;
  - (id)newResourceIDsBufferWithBVHs:(id)a0 retainedResources:(id)a1 encoder:(id)a2;
  - (void)prefixSumWithEncoder:(id)a0 inputBuffer:(id)a1 inputBufferOffset:(unsigned long long)a2 reducedBuffer:(id)a3 reducedBufferOffset:(unsigned long long)a4 scratchBuffer:(id)a5 scratchBufferOffset:(unsigned long long)a6 countBuffer:(id)a7 countBufferOffset:(unsigned long long)a8 capacity:(unsigned long long)a9;
  - (void)refitMTLSWBVHWithEncoder:(id)a0 descriptor:(id)a1 bvhDescriptor:(id)a2 sourceBuffer:(id)a3 sourceBufferOffset:(unsigned long long)a4 destinationBuffer:(id)a5 destinationBufferOffset:(unsigned long long)a6 destinationMTLResourceID:(MTLResourceID)a7 destinationAccelerationStructureUniqueIdentifier:(unsigned long long)a8 scratchBuffer:(id)a9 scratchBufferOffset:(unsigned long long)a10;
  - (void)refitMTLSWBVHWithEncoder:(id)a0 descriptor:(id)a1 bvhDescriptor:(id)a2 sourceBuffer:(id)a3 sourceBufferOffset:(unsigned long long)a4 destinationBuffer:(id)a5 destinationBufferOffset:(unsigned long long)a6 destinationMTLResourceID:(MTLResourceID)a7 destinationAccelerationStructureUniqueIdentifier:(unsigned long long)a8 scratchBuffer:(id)a9 scratchBufferOffset:(unsigned long long)a10 options:(unsigned long long)a11;
  - (void)refitMTLSWBVHWithEncoder:(id)a0 descriptor:(id)a1 bvhDescriptor:(id)a2 sourceBuffer:(id)a3 sourceBufferOffset:(unsigned long long)a4 destinationBuffer:(id)a5 destinationBufferOffset:(unsigned long long)a6 destinationMTLResourceID:(MTLResourceID)a7 destinationUniqueIdentifier:(unsigned long long)a8 scratchBuffer:(id)a9 scratchBufferOffset:(unsigned long long)a10;
  - (void)refitMTLSWBVHWithEncoder:(id)a0 descriptor:(id)a1 bvhDescriptor:(id)a2 sourceBuffer:(id)a3 sourceBufferOffset:(unsigned long long)a4 destinationBuffer:(id)a5 destinationBufferOffset:(unsigned long long)a6 destinationMTLResourceID:(MTLResourceID)a7 destinationUniqueIdentifier:(unsigned long long)a8 scratchBuffer:(id)a9 scratchBufferOffset:(unsigned long long)a10 options:(unsigned long long)a11;
  - (void)refitPrimitiveData:(id)a0 inPlace:(bool)a1 bvhDescriptor:(id)a2;
  - (void)refitVertexDataWithEncoder:(id)a0 descriptor:(id)a1 bvhDescriptor:(id)a2 inPlace:(char)a3 sourceBuffer:(id)a4 sourceBufferOffset:(unsigned long long)a5 scratchBuffer:(id)a6 scratchBufferOffset:(unsigned long long)a7 retainedResources:(id)a8 innerNodeCapacity:(unsigned long long)a9 leafNodeCapacity:(unsigned long long)a10;
  - (id)retainedResourcesArrayWithEncoder:(id)a0;
  - (void)setCounters:(const CounterValue *)a0 numCounters:(unsigned long long)a1 encoder:(id)a2;
  - (void)setGeometryBufferWithGeometryDescriptors:(id)a0 retainedResources:(id)a1 onEncoder:(id)a2 atIndex:(unsigned long long)a3;
  - (void)setResourceBufferWithDescriptor:(id)a0 retainedResources:(id)a1 onEncoder:(id)a2 atIndex:(unsigned long long)a3;
  - (void)threadgroupPrefixSumWithEncoder:(id)a0 inputBuffer:(id)a1 inputBufferOffset:(unsigned long long)a2 reducedBuffer:(id)a3 reducedBufferOffset:(unsigned long long)a4 countBuffer:(id)a5 countBufferOffset:(unsigned long long)a6 capacity:(unsigned long long)a7;
  - (bool)useSpatialSplitsForDescriptor:(id)a0;
  - (void)writeAccelerationStructureSerializationDataWithEncoder:(id)a0 BVHBuffer:(id)a1 BVHBufferOffset:(unsigned long long)a2 toBuffer:(id)a3 offset:(unsigned long long)a4;
  - (void)writeBVHHeaderWithEncoder:(id)a0 descriptor:(id)a1 tmpCounterBuffer:(id)a2 tmpCounterBufferOffset:(unsigned long long)a3 nodeBuffer:(id)a4 nodeBufferOffset:(unsigned long long)a5 headerBuffer:(id)a6 headerBufferOffset:(unsigned long long)a7 nodeOffset:(unsigned long long)a8 fragmentOffset:(unsigned long long)a9 fragmentIndexOffset:(unsigned long long)a10 childIndexOffset:(unsigned long long)a11 size:(unsigned long long)a12;
  - (void)writeCompactedMTLSWBVHSizeWithEncoder:(id)a0 BVHBuffer:(id)a1 BVHBufferOffset:(unsigned long long)a2 toBuffer:(id)a3 sizeBufferOffset:(unsigned long long)a4 sizeDataType:(unsigned long long)a5;
  - (void)writeDeserializedMTLSWBVHSizeWithEncoder:(id)a0 serializedBuffer:(id)a1 serializedBufferOffset:(unsigned long long)a2 toBuffer:(id)a3 sizeBufferOffset:(unsigned long long)a4;
  - (void)writeDeserializedMTLSWBVHWithEncoder:(id)a0 BVHBuffer:(id)a1 BVHBufferOffset:(unsigned long long)a2 primitiveAccelerationStructures:(id)a3 fromBuffer:(id)a4 serializedBufferOffset:(unsigned long long)a5 accelerationStructureMTLResourceID:(MTLResourceID)a6 accelerationStructureUniqueIdentifier:(unsigned long long)a7;
  - (void)writeDeserializedMTLSWBVHWithEncoder:(id)a0 BVHBuffer:(id)a1 BVHBufferOffset:(unsigned long long)a2 primitiveAccelerationStructures:(id)a3 fromBuffer:(id)a4 serializedBufferOffset:(unsigned long long)a5 accelerationStructureMTLResourceID:(MTLResourceID)a6 uniqueIdentifier:(unsigned long long)a7;
  - (void)writeDeserializedMTLSWPrimitiveBVHSizesWithEncoder:(id)a0 serializedBuffer:(id)a1 serializedBufferOffset:(unsigned long long)a2 toBuffer:(id)a3 sizesBufferOffset:(unsigned long long)a4;
  - (void)writeGenericBVHStructureSizesWithEncoder:(id)a0 BVHBuffer:(id)a1 BVHBufferOffset:(unsigned long long)a2 toBuffer:(id)a3 sizesBufferOffset:(unsigned long long)a4;
  - (char)writeGenericBVHStructureSizesWithEncoder:(id)a0 version:(unsigned long long)a1 BVHBuffer:(id)a2 BVHBufferOffset:(unsigned long long)a3 toBuffer:(id)a4 sizesBufferOffset:(unsigned long long)a5;
  - (void)writeGenericBVHStructureWithEncoder:(id)a0 BVHBuffer:(id)a1 BVHBufferOffset:(unsigned long long)a2 header:(id)a3 headerBufferOffset:(unsigned long long)a4 innerNodes:(id)a5 innerNodeBufferOffset:(unsigned long long)a6 leafNodes:(id)a7 leafNodeBufferOffset:(unsigned long long)a8 primitives:(id)a9 primitiveBufferOffset:(unsigned long long)a10 geometry:(id)a11 geometryOffset:(unsigned long long)a12 instanceTransform:(id)a13 instanceTransformOffset:(unsigned long long)a14 controlPoints:(id)a15 controlPointBufferOffset:(unsigned long long)a16;
  - (char)writeGenericBVHStructureWithEncoder:(id)a0 BVHBuffer:(id)a1 BVHBufferOffset:(unsigned long long)a2 into:(id)a3;
  - (void)writeMTLSWBVHAccelerationStructureDepthWithEncoder:(id)a0 BVHBuffer:(id)a1 BVHBufferOffset:(unsigned long long)a2 toBuffer:(id)a3 sizeBufferOffset:(unsigned long long)a4;
  - (void)writeMTLSWBVHSizeWithEncoder:(id)a0 BVHBuffer:(id)a1 BVHBufferOffset:(unsigned long long)a2 toBuffer:(id)a3 sizeBufferOffset:(unsigned long long)a4;
  - (void)writeSerializationDataWithEncoder:(id)a0 BVHBuffer:(id)a1 BVHBufferOffset:(unsigned long long)a2 toBuffer:(id)a3 destinationBufferOffset:(unsigned long long)a4;
  - (void)writeSerializedGeometryPrimitiveCountWithEncoder:(id)a0 BVHBuffer:(id)a1 BVHBufferOffset:(unsigned long long)a2 toBuffer:(id)a3 countBufferOffset:(unsigned long long)a4;
  - (void)writeSerializedGeometrySizeWithEncoder:(id)a0 BVHBuffer:(id)a1 BVHBufferOffset:(unsigned long long)a2 toBuffer:(id)a3 sizeBufferOffset:(unsigned long long)a4;
  - (void)writeSerializedGeometryWithEncoder:(id)a0 BVHBuffer:(id)a1 BVHBufferOffset:(unsigned long long)a2 toBuffer:(id)a3 geometryBufferOffset:(unsigned long long)a4;
  - (void)writeSerializedMTLSWBVHRawSizeWithEncoder:(id)a0 BVHBuffer:(id)a1 BVHBufferOffset:(unsigned long long)a2 toBuffer:(id)a3 sizeBufferOffset:(unsigned long long)a4;
  - (void)writeSerializedMTLSWBVHSizeWithEncoder:(id)a0 BVHBuffer:(id)a1 BVHBufferOffset:(unsigned long long)a2 toBuffer:(id)a3 sizeBufferOffset:(unsigned long long)a4;
  - (void)writeSerializedMTLSWBVHWithEncoder:(id)a0 BVHBuffer:(id)a1 BVHBufferOffset:(unsigned long long)a2 primitiveAccelerationStructures:(id)a3 toBuffer:(id)a4 serializedBufferOffset:(unsigned long long)a5;
  + (char)supportsDevice:(id)a0;
  + (unsigned long long)breadthFirstLayoutScratchBufferSizeWithLeafNodeCapacity:(unsigned long long)a0;
  + (unsigned long long)getMaxAccelerationStructureTraversalDepth:(unsigned long long)a0;
  + (unsigned long long)prefixSumScratchBufferSizeWithCapacity:(unsigned long long)a0;
@end

@interface MTLGenericBVHBufferSizesSPI : NSObject {
  Q _version;  // offset 8, size 8
  Q _headerBufferSize;  // offset 16, size 8
  Q _innerNodeBufferSize;  // offset 24, size 8
  Q _leafNodeBufferSize;  // offset 32, size 8
  Q _primitiveBufferSize;  // offset 40, size 8
  Q _geometryBufferSize;  // offset 48, size 8
  Q _instanceTransformBufferSize;  // offset 56, size 8
  Q _perPrimitiveDataBufferSize;  // offset 64, size 8
  Q _controlPointBufferSize;  // offset 72, size 8
}
  - (unsigned long long)version;
  - (id)initWithVersion:(unsigned long long)a0;
  - (void)setInstanceTransformBufferSize:(unsigned long long)a0;
  - (unsigned long long)controlPointBufferSize;
  - (unsigned long long)geometryBufferSize;
  - (unsigned long long)headerBufferSize;
  - (unsigned long long)innerNodeBufferSize;
  - (unsigned long long)instanceTransformBufferSize;
  - (unsigned long long)leafNodeBufferSize;
  - (unsigned long long)perPrimitiveDataBufferSize;
  - (unsigned long long)primitiveBufferSize;
  - (void)setControlPointBufferSize:(unsigned long long)a0;
  - (void)setGeometryBufferSize:(unsigned long long)a0;
  - (void)setHeaderBufferSize:(unsigned long long)a0;
  - (void)setInnerNodeBufferSize:(unsigned long long)a0;
  - (void)setLeafNodeBufferSize:(unsigned long long)a0;
  - (void)setPerPrimitiveDataBufferSize:(unsigned long long)a0;
  - (void)setPrimitiveBufferSize:(unsigned long long)a0;
@end

@interface MTLGenericBVHBuffersSPI : NSObject {
  Q _version;  // offset 8, size 8
  @"<MTLBuffer>" _headerBuffer;  // offset 16, size 8
  Q _headerBufferOffset;  // offset 24, size 8
  @"<MTLBuffer>" _innerNodeBuffer;  // offset 32, size 8
  Q _innerNodeBufferOffset;  // offset 40, size 8
  @"<MTLBuffer>" _leafNodeBuffer;  // offset 48, size 8
  Q _leafNodeBufferOffset;  // offset 56, size 8
  @"<MTLBuffer>" _primitiveBuffer;  // offset 64, size 8
  Q _primitiveBufferOffset;  // offset 72, size 8
  @"<MTLBuffer>" _geometryBuffer;  // offset 80, size 8
  Q _geometryBufferOffset;  // offset 88, size 8
  @"<MTLBuffer>" _instanceTransformBuffer;  // offset 96, size 8
  Q _instanceTransformBufferOffset;  // offset 104, size 8
  @"<MTLBuffer>" _perPrimitiveDataBuffer;  // offset 112, size 8
  Q _perPrimitiveDataBufferOffset;  // offset 120, size 8
  @"<MTLBuffer>" _controlPointBuffer;  // offset 128, size 8
  Q _controlPointBufferOffset;  // offset 136, size 8
}
  - (id)init;
  - (unsigned long long)version;
  - (id)primitiveBuffer;
  - (id)innerNodeBuffer;
  - (id)controlPointBuffer;
  - (unsigned long long)controlPointBufferOffset;
  - (id)geometryBuffer;
  - (unsigned long long)geometryBufferOffset;
  - (id)headerBuffer;
  - (unsigned long long)headerBufferOffset;
  - (id)initWithVersion:(unsigned long long)a0;
  - (unsigned long long)innerNodeBufferOffset;
  - (id)instanceTransformBuffer;
  - (unsigned long long)instanceTransformBufferOffset;
  - (id)leafNodeBuffer;
  - (unsigned long long)leafNodeBufferOffset;
  - (id)perPrimitiveDataBuffer;
  - (unsigned long long)perPrimitiveDataBufferOffset;
  - (unsigned long long)primitiveBufferOffset;
  - (void)setControlPointBuffer:(id)a0;
  - (void)setControlPointBufferOffset:(unsigned long long)a0;
  - (void)setGeometryBuffer:(id)a0;
  - (void)setGeometryBufferOffset:(unsigned long long)a0;
  - (void)setHeaderBuffer:(id)a0;
  - (void)setHeaderBufferOffset:(unsigned long long)a0;
  - (void)setInnerNodeBuffer:(id)a0;
  - (void)setInnerNodeBufferOffset:(unsigned long long)a0;
  - (void)setInstanceTransformBuffer:(id)a0;
  - (void)setInstanceTransformBufferOffset:(unsigned long long)a0;
  - (void)setLeafNodeBuffer:(id)a0;
  - (void)setLeafNodeBufferOffset:(unsigned long long)a0;
  - (void)setPerPrimitiveDataBuffer:(id)a0;
  - (void)setPerPrimitiveDataBufferOffset:(unsigned long long)a0;
  - (void)setPrimitiveBuffer:(id)a0;
  - (void)setPrimitiveBufferOffset:(unsigned long long)a0;
@end

@interface MTLHeapDescriptor : NSObject {
  q _sparsePageSize;  // offset 8, size 8
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (void)setSparsePageSize:(long long)a0;
  - (long long)sparsePageSize;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLHeapDescriptorInternal : MTLHeapDescriptor {
  ^{MTLHeapDescriptorPrivate=QQQqcqQQQQ} _private;  // offset 16, size 8
  @"MTLResourceAddressRangeArray" _addressRanges;  // offset 24, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (void)setType:(long long)a0;
  - (long long)type;
  - (void)setSize:(unsigned long long)a0;
  - (unsigned long long)resourceOptions;
  - (id)addressRanges;
  - (unsigned long long)cpuCacheMode;
  - (const MTLHeapDescriptorPrivate *)descriptorPrivate;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)hazardTrackingMode;
  - (unsigned long long)memoryPoolId;
  - (unsigned long long)protectionOptions;
  - (void)setProtectionOptions:(unsigned long long)a0;
  - (void)setResourceOptions:(unsigned long long)a0;
  - (unsigned long long)size;
  - (unsigned long long)storageMode;
  - (void)setStorageMode:(unsigned long long)a0;
  - (void)setCpuCacheMode:(unsigned long long)a0;
  - (void)setHazardTrackingMode:(unsigned long long)a0;
  - (char)sparsePageAccessCountersEnabled;
  - (unsigned long long)pinnedGPUAddress;
  - (void)setAddressRanges:(id)a0;
  - (void)setMemoryPoolId:(unsigned long long)a0;
  - (void)setPinnedGPUAddress:(unsigned long long)a0;
  - (void)setSparsePageAccessCountersEnabled:(char)a0;
  - (void)setSparsePageSize:(long long)a0;
  - (long long)sparsePageSize;
  - (char)validateWithDevice:(id)a0;
@end

@interface MTLIOAccelAccelerationStructure : MTLIOAccelResource {
  @"MTLIOAccelBuffer<MTLBuffer>" _buffer;  // offset 320, size 8
  Q _bufferOffset;  // offset 328, size 8
  Q _resourceIndex;  // offset 336, size 8
  @"MTLAccelerationStructureDescriptor" _descriptor;  // offset 344, size 8
}
  - (void)dealloc;
  - (unsigned long long)uniqueIdentifier;
  - (id)buffer;
  - (unsigned long long)bufferOffset;
  - (id)descriptor;
  - (unsigned long long)gpuHandle;
  - (MTLResourceID)gpuResourceID;
  - (unsigned long long)resourceIndex;
  - (void)setDescriptor:(id)a0;
  - (unsigned long long)size;
  - (void)copyPropertiesFromBuffer:(id)a0;
  - (id)initWithBuffer:(id)a0 offset:(unsigned long long)a1;
  - (id)initWithBuffer:(id)a0 offset:(unsigned long long)a1 resourceIndex:(unsigned long long)a2;
@end

@interface MTLIOAccelBlitCommandEncoder : MTLIOAccelCommandEncoder {
}
  - (void)synchronizeTexture:(id)a0 slice:(unsigned long long)a1 level:(unsigned long long)a2;
  - (void)copyFromTexture:(id)a0 sourceSlice:(unsigned long long)a1 sourceLevel:(unsigned long long)a2 toTexture:(id)a3 destinationSlice:(unsigned long long)a4 destinationLevel:(unsigned long long)a5 sliceCount:(unsigned long long)a6 levelCount:(unsigned long long)a7;
  - (void)copyFromTexture:(id)a0 toTexture:(id)a1;
  - (void)copyIndirectCommandBuffer:(id)a0 sourceRange:(_NSRange)a1 destination:(id)a2 destinationIndex:(unsigned long long)a3;
  - (void)fillBuffer:(id)a0 range:(_NSRange)a1 pattern4:(unsigned int)a2;
  - (void)fillTexture:(id)a0 level:(unsigned long long)a1 slice:(unsigned long long)a2 region:(?)a3 bytes:(const void *)a4 length:(unsigned long long)a5;
  - (void)fillTexture:(id)a0 level:(unsigned long long)a1 slice:(unsigned long long)a2 region:(?)a3 color:(?)a4;
  - (void)fillTexture:(id)a0 level:(unsigned long long)a1 slice:(unsigned long long)a2 region:(?)a3 color:(?)a4 pixelFormat:(unsigned long long)a5;
  - (void)optimizeContentsForCPUAccess:(id)a0;
  - (void)optimizeContentsForCPUAccess:(id)a0 slice:(unsigned long long)a1 level:(unsigned long long)a2;
  - (void)optimizeContentsForGPUAccess:(id)a0;
  - (void)optimizeContentsForGPUAccess:(id)a0 slice:(unsigned long long)a1 level:(unsigned long long)a2;
  - (void)optimizeIndirectCommandBuffer:(id)a0 withRange:(_NSRange)a1;
  - (void)resetCommandsInBuffer:(id)a0 withRange:(_NSRange)a1;
  - (void)resolveCounters:(id)a0 inRange:(_NSRange)a1 destinationBuffer:(id)a2 destinationOffset:(unsigned long long)a3;
  - (void)sampleCountersInBuffer:(id)a0 atSampleIndex:(unsigned long long)a1 withBarrier:(char)a2;
  - (void)synchronizeResource:(id)a0;
  - (void)updateFence:(id)a0;
  - (void)waitForFence:(id)a0;
  - (unsigned long long)getType;
@end

@interface MTLIOAccelBuffer : MTLIOAccelResource {
  ^v _pointer;  // offset 320, size 8
  @? _deallocator;  // offset 328, size 8
  @"MTLIOAccelBuffer" _masterBuffer;  // offset 336, size 8
  s _masterHeapIndex;  // offset 344, size 2
  s _masterBufferIndex;  // offset 346, size 2
  Q _masterBufferOffset;  // offset 352, size 8
  Q _length;  // offset 360, size 8
  ^{__IOSurface=} _iosurface;  // offset 368, size 8
}
  - (void)dealloc;
  - (id)description;
  - (unsigned long long)length;
  - (void)didModifyRange:(_NSRange)a0;
  - (__IOSurface *)_aneIOSurface;
  - (void)addDebugMarker:(id)a0 range:(_NSRange)a1;
  - (unsigned long long)allocatedSize;
  - (void *)contents;
  - (id)formattedDescription:(unsigned long long)a0;
  - (__IOSurface *)iosurface;
  - (id)newLinearTextureWithDescriptor:(id)a0 offset:(unsigned long long)a1 bytesPerRow:(unsigned long long)a2 bytesPerImage:(unsigned long long)a3;
  - (id)newRemoteBufferViewForDevice:(id)a0;
  - (id)remoteStorageBuffer;
  - (void)removeAllDebugMarkers;
  - (int)setOwnerWithIdentity:(unsigned int)a0;
  - (__CFArray *)copyAnnotations;
  - (id)initStandinWithDevice:(id)a0 bytesNoCopy:(void *)a1 length:(unsigned long long)a2 deallocator:(id /* block */)a3;
  // initWithDevice:iosurface:args:argsSize:  (undecoded encoding '@44@0:8@16^{__IOSurface=}24^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}32I40': ran out of encoding)
  // initWithDevice:pointer:length:options:sysMemSize:vidMemSize:args:argsSize:deallocator:  (undecoded encoding '@84@0:8@16^v24Q32Q40Q48Q56^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}64I72@?76': ran out of encoding)
  // initWithDevice:pointer:length:options:sysMemSize:vidMemSize:gpuAddress:args:argsSize:deallocator:  (undecoded encoding '@92@0:8@16^v24Q32Q40Q48Q56Q64^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}72I80@?84': ran out of encoding)
  // initWithDevice:remoteStorageBuffer:args:argsSize:  (undecoded encoding '@44@0:8@16@24^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}32I40': ran out of encoding)
  - (id)initWithHeap:(id)a0 resource:(id)a1 offset:(unsigned long long)a2 length:(unsigned long long)a3;
  // initWithMasterBuffer:heapIndex:bufferIndex:bufferOffset:length:args:argsSize:  (undecoded encoding '@60@0:8@16s24s28Q32Q40^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}48I56': ran out of encoding)
@end

@interface MTLIOAccelCommandBuffer : _MTLCommandBuffer {
  @"MTLIOAccelDevice<MTLDevice>" _device;  // offset 672, size 8
  ^{MTLIOAccelCommandBufferStorage=@^{MTLIOAccelCommandBufferStoragePool}{?=^{MTLIOAccelCommandBufferStorage}^^{MTLIOAccelCommandBufferStorage}}@***@**^{IOAccelSegmentListHeader}^{IOAccelSegmentResourceListHeader}^{IOAccelSegmentResourceDescriptorGroup}{IOAccelResourceList=[256S]^{IOAccelSegmentResourceDescriptorGroup}QQIIIIIII^?^v}@@QQ^@^{MTLIOAccelCommandBufferResourceInfo}@^@IQ^{IOAccelSegmentListShmemHeader}^{IOAccelSegmentKernelCommmandListHeader}IIiiI^{IOAccelSegmentResourceListHeader}^{IOAccelSegmentResourceDescriptorGroup}I} _storage;  // offset 680, size 8
  ^Q _submitToHardwareTimeStampPointer;  // offset 688, size 8
  Q _protectionOptions;  // offset 696, size 8
  ^v _scheduledCallbackBlockPtr;  // offset 704, size 8
  ^v _completedCallbackBlockPtr;  // offset 712, size 8
  @"NSObject<OS_dispatch_semaphore>" _commitAndResetSem;  // offset 720, size 8
  @"NSMutableSet" _purgedResources;  // offset 728, size 8
}
  - (void)dealloc;
  - (void)pushDebugGroup:(id)a0;
  - (void)doCorruptCBSPI:(int)a0;
  - (void)addPurgedHeap:(id)a0;
  - (void)addPurgedResource:(id)a0;
  - (void)commit;
  - (id)device;
  - (void)encodeConditionalAbortEvent:(id)a0;
  - (void)encodeSignalEvent:(id)a0 value:(unsigned long long)a1;
  - (void)encodeWaitForEvent:(id)a0 value:(unsigned long long)a1;
  - (void)encodeWaitForEvent:(id)a0 value:(unsigned long long)a1 timeout:(unsigned int)a2;
  - (void)popDebugGroup;
  - (unsigned long long)protectionOptions;
  - (void)setLabel:(id)a0;
  - (void)setProtectionOptions:(unsigned long long)a0;
  - (void)setResponsibleTaskIDs:(const unsigned int *)a0 count:(unsigned int)a1;
  - (void)validate;
  - (void)_debugBytes:(const char *)a0 length:(unsigned long long)a1 output_type:(unsigned int)a2;
  - (void)growSegmentList;
  - (void)_encodePurgedResources;
  - (void *)_reserveKernelCommandBufferSpace:(unsigned long long)a0;
  - (id)akPrivateResourceList;
  - (id)akResourceList;
  - (void)allocCommandBufferResourceAtIndex:(unsigned int)a0;
  - (void)beginSegment:(void *)a0;
  - (MTLIOAccelCommandBufferResourceInfo *)commandBufferResourceInfo;
  - (MTLIOAccelCommandBufferStorage *)commandBufferStorage;
  - (void)commitAndReset;
  - (void)commitEncoder;
  - (void)didCompleteWithStartTime:(unsigned long long)a0 endTime:(unsigned long long)a1 error:(id)a2;
  - (void)encodeSubmitSleepMS:(unsigned int)a0;
  - (void)endCurrentSegment;
  - (void)getCurrentKernelCommandBufferPointer:(void * *)a0 end:(void * *)a1;
  - (void)getCurrentKernelCommandBufferStart:(void * *)a0 current:(void * *)a1 end:(void * *)a2;
  // getSegmentListHeader  (undecoded encoding '^{IOAccelSegmentListHeader=QII[0{IOAccelSegmentResourceListHeader=QIIII[0{IOAccelSegmentResourceDescriptorGroup=[6I][6Q][6S]SS}]}]}16@0:8': unsupported encoding '}')
  - (char)getSegmentListLockedPeerIndex:(unsigned int *)a0;
  - (void)getSegmentListPointerStart:(void * *)a0 current:(void * *)a1 end:(void * *)a2;
  - (void)growKernelCommandBuffer:(unsigned long long)a0;
  - (id)initWithQueue:(id)a0 retainedReferences:(char)a1;
  - (id)initWithQueue:(id)a0 retainedReferences:(char)a1 synchronousDebugMode:(char)a2;
  - (IOAccelResourceList *)ioAccelResourceList;
  - (void)kernelCommandCollectTimeStamp;
  - (void)kprintfBytes:(const char *)a0 length:(unsigned long long)a1;
  - (void)setCurrentCommandEncoder:(id)a0;
  - (void)setCurrentKernelCommandBufferPointer:(void *)a0;
  - (void)setCurrentSegmentListPointer:(void *)a0;
  - (void)setSegmentListLockedPeerIndex:(unsigned int)a0;
@end

@interface MTLIOAccelCommandEncoder : _MTLCommandEncoder {
}
  - (void)pushDebugGroup:(id)a0;
  - (void)endEncoding;
  - (unsigned long long)globalTraceObjectID;
  - (void)popDebugGroup;
  - (void)setLabel:(id)a0;
  - (id)initWithCommandBuffer:(id)a0;
@end

@interface MTLIOAccelCommandQueue : _MTLCommandQueue {
  ^{__IOAccelCommandQueue=} _commandQueue;  // offset 680, size 8
  @"MTLIOAccelDevice<MTLDevice>" _device;  // offset 688, size 8
  Q _priority;  // offset 696, size 8
  Q _backgroundPriority;  // offset 704, size 8
}
  - (void)dealloc;
  - (char)setGPUPriority:(unsigned long long)a0;
  - (id)device;
  - (unsigned long long)getBackgroundGPUPriority;
  - (unsigned long long)getGPUPriority;
  - (char)setBackgroundGPUPriority:(unsigned long long)a0;
  - (char)setBackgroundGPUPriority:(unsigned long long)a0 offset:(unsigned short)a1;
  - (void)setCompletionQueue:(id)a0;
  - (char)setGPUPriority:(unsigned long long)a0 offset:(unsigned short)a1;
  - (void)setLabel:(id)a0;
  - (id)initWithDevice:(id)a0 descriptor:(id)a1;
  - (char)_setGPUPriority:(unsigned long long)a0 backgroundPriority:(unsigned long long)a1;
  - (void)submitCommandBuffers:(const id *)a0 count:(unsigned long long)a1;
@end

@interface MTLIOAccelComputeCommandEncoder : MTLIOAccelCommandEncoder {
}
  - (void)useHeaps:(const id *)a0 count:(unsigned long long)a1;
  - (void)executeCommandsInBuffer:(id)a0 indirectBuffer:(id)a1 indirectBufferOffset:(unsigned long long)a2;
  - (void)executeCommandsInBuffer:(id)a0 withRange:(_NSRange)a1;
  - (void)memoryBarrierWithResources:(const id *)a0 count:(unsigned long long)a1;
  - (void)memoryBarrierWithScope:(unsigned long long)a0;
  - (void)sampleCountersInBuffer:(id)a0 atSampleIndex:(unsigned long long)a1 withBarrier:(char)a2;
  - (void)setIntersectionFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setIntersectionFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (void)setVisibleFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setVisibleFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (void)updateFence:(id)a0;
  - (void)useHeap:(id)a0;
  - (void)useResource:(id)a0 usage:(unsigned long long)a1;
  - (void)useResources:(const id *)a0 count:(unsigned long long)a1 usage:(unsigned long long)a2;
  - (void)waitForFence:(id)a0;
  - (unsigned long long)getType;
  - (void)setEmulationTextures:(const id *)a0 withRange:(_NSRange)a1;
  - (void)bindEmulationArguments;
  - (void *)getBufferContentsAtIndex:(unsigned long long)a0;
  - (id)getComputePipelineState;
  - (void)setEmulationBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 withRange:(_NSRange)a2;
  - (void)setEmulationSamplerStates:(const id *)a0 withRange:(_NSRange)a1;
@end

@interface MTLIOAccelDebugCommandEncoder : _MTLDebugCommandEncoder {
  ^v _kernelCommandBufferCurrent;  // offset 120, size 8
  ^v _kernelCommandBufferEnd;  // offset 128, size 8
  ^{IOAccelResourceList=[256S]^{IOAccelSegmentResourceDescriptorGroup}QQIIIIIII^?^v} _resourceList;  // offset 136, size 8
  @"MTLResourceList" _api_resourceList;  // offset 144, size 8
}
  - (void)dealloc;
  - (void)endEncoding;
  - (void)IOLogBytes:(const char *)a0 length:(unsigned long long)a1;
  - (void)IOLogResource:(unsigned int)a0 length:(unsigned int)a1;
  - (void)addAPIResource:(id)a0;
  - (unsigned int)addDebugResourceListInfo:(IOAccelResourceInfo *)a0 flag:(unsigned int)a1;
  - (void)debugBytes:(const char *)a0 length:(unsigned long long)a1 output_type:(unsigned int)a2;
  - (void)debugResourceBytes:(unsigned int)a0 length:(unsigned long long)a1 output_type:(unsigned int)a2;
  - (id)initWithCommandBuffer:(id)a0;
  - (void)kprintfBytes:(const char *)a0 length:(unsigned long long)a1;
  - (void)kprintfResource:(unsigned int)a0 length:(unsigned int)a1;
  - (void *)reserveKernelCommandBufferSpace:(unsigned long long)a0;
  - (void)restartDebugPass;
@end

@interface MTLIOAccelDevice : _MTLDevice {
  ^{__IOAccelDevice=} _deviceRef;  // offset 656, size 8
  ^{__IOAccelShared=} _sharedRef;  // offset 664, size 8
  I _acceleratorPort;  // offset 672, size 4
  @"MTLIOAccelService" _acceleratorService;  // offset 680, size 8
  {?="segmentListShmemPool"@"MTLIOAccelDeviceShmemPool""kernelCommandShmemPool"@"MTLIOAccelDeviceShmemPool""hwResourcePools"^@"hwResourcePoolCount"I"akResourceListPool"@"MTLResourceListPool""akPrivateResourceListPool"@"MTLResourceListPool"} _storageCreateParams;  // offset 688, size 48
  ^{MTLIOAccelCommandBufferStoragePool={storageQueue=^{MTLIOAccelCommandBufferStorage}^^{MTLIOAccelCommandBufferStorage}}{os_unfair_lock_s=I}iAi@} _commandBufferStoragePool;  // offset 736, size 8
  I _configBits;  // offset 744, size 4
  I _deviceBits;  // offset 748, size 4
  Q _textureRam;  // offset 752, size 8
  Q _videoRam;  // offset 760, size 8
  Q _sharedMemorySize;  // offset 768, size 8
  I _accelID;  // offset 776, size 4
  Ai _numCommandBuffers;  // offset 780, size 4
  Q _segmentByteThreshold;  // offset 784, size 8
  Q _peerGroupID;  // offset 792, size 8
  I _peerIndex;  // offset 800, size 4
  I _peerCount;  // offset 804, size 4
  I _peerMask;  // offset 808, size 4
  @"NSLock" _peerConnectionsLock;  // offset 816, size 8
  [4{?="device"@"MTLIOAccelDevice""refCount"i}] _peerConnections;  // offset 824, size 64
  [16{MTLIOAccelBufferHeap="buffers"[64@"MTLIOAccelBuffer"]"allocators"[64{MTLRangeAllocator="elements"^{MTLRangeAllocatorElement}"numElements"I"capacity"Q"capacityIncrement"Q"defaultAlignmentMask"Q}]"allocations"[64I]"count"I}] _bufferHeaps;  // offset 888, size 53376
  @"NSObject<OS_dispatch_queue>" _device_dispatch_queue;  // offset 54264, size 8
  @"NSObject<OS_dispatch_queue>" _device_pool_cleanup_queue;  // offset 54272, size 8
  @"NSObject<OS_dispatch_source>" _device_pool_cleanup_source;  // offset 54280, size 8
  B _device_pool_cleanup_scheduled;  // offset 54288, size 1
  I _fenceAllocatedCount;  // offset 54292, size 4
  I _fenceMaximumCount;  // offset 54296, size 4
  I _fenceBitmapSearchStart;  // offset 54300, size 4
  I _fenceBitmapCount;  // offset 54304, size 4
  ^Q _fenceAllocationBitmap;  // offset 54312, size 8
  # _bufferClass;  // offset 54320, size 8
  Q _registryID;  // offset 54328, size 8
  Q _location;  // offset 54336, size 8
  Q _locationNumber;  // offset 54344, size 8
  Q _maxTransferRate;  // offset 54352, size 8
  @"<MTLDeviceSPI>" _deviceWrapper;  // offset 54360, size 8
}
  - (void)dealloc;
  - (void).cxx_destruct;
  - (unsigned long long)maxBufferLength;
  - (id)newIndirectCommandBufferWithDescriptor:(id)a0 maxCommandCount:(unsigned long long)a1 options:(unsigned long long)a2;
  - (unsigned int)acceleratorPort;
  - (unsigned long long)maxTransferRate;
  - (id)_deviceWrapper;
  - (void)_setDeviceWrapper:(id)a0;
  - (unsigned long long)currentAllocatedSize;
  - (unsigned long long)dedicatedMemorySize;
  - (int)getSurfaceMode:(unsigned long long *)a0 width:(unsigned int *)a1 height:(unsigned int *)a2 forId:(unsigned int)a3;
  - (char)hasUnifiedMemory;
  - (id)indirectArgumentBufferDecodingData;
  - (char)isHeadless;
  - (char)isLowPower;
  - (char)isRemovable;
  - (unsigned long long)location;
  - (unsigned long long)locationNumber;
  - (id)newAccelerationStructureWithBuffer:(id)a0 offset:(unsigned long long)a1;
  - (id)newAccelerationStructureWithBuffer:(id)a0 offset:(unsigned long long)a1 resourceIndex:(unsigned long long)a2;
  - (id)newAccelerationStructureWithSize:(unsigned long long)a0;
  - (id)newAccelerationStructureWithSize:(unsigned long long)a0 resourceIndex:(unsigned long long)a1;
  - (id)newAccelerationStructureWithSize:(unsigned long long)a0 withDescriptor:(id)a1;
  - (id)newArgumentEncoderWithLayout:(id)a0;
  - (id)newCommandQueueWithDescriptor:(id)a0;
  - (id)newEvent;
  - (id)newEventWithOptions:(long long)a0;
  - (id)newFence;
  - (id)newGLDrawable;
  - (id)newIOCommandQueueWithDescriptor:(id)a0 error:(id *)a1;
  - (id)newIOFileHandleWithURL:(id)a0 compressionMethod:(long long)a1 error:(id *)a2;
  - (id)newIOFileHandleWithURL:(id)a0 error:(id *)a1;
  - (id)newIOHandleWithURL:(id)a0 compressionMethod:(long long)a1 error:(id *)a2;
  - (id)newIOHandleWithURL:(id)a0 compressionType:(long long)a1 error:(id *)a2;
  - (id)newIOHandleWithURL:(id)a0 error:(id *)a1;
  - (id)newIndirectArgumentBufferLayoutWithStructType:(id)a0;
  - (id)newIndirectArgumentEncoderWithLayout:(id)a0;
  - (id)newIntersectionFunctionTableWithDescriptor:(id)a0;
  - (id)newTiledTextureWithBytesNoCopy:(void *)a0 length:(unsigned long long)a1 deallocator:(id /* block */)a2 descriptor:(id)a3 offset:(unsigned long long)a4 bytesPerRow:(unsigned long long)a5;
  - (id)newTiledTextureWithBytesNoCopy:(void *)a0 length:(unsigned long long)a1 descriptor:(id)a2 offset:(unsigned long long)a3 bytesPerRow:(unsigned long long)a4;
  - (id)newUncachedIOFileHandleWithURL:(id)a0 compressionMethod:(long long)a1 error:(id *)a2;
  - (id)newUncachedIOFileHandleWithURL:(id)a0 error:(id *)a1;
  - (id)newUncachedIOHandleWithURL:(id)a0 compressionType:(long long)a1 error:(id *)a2;
  - (id)newUncachedIOHandleWithURL:(id)a0 error:(id *)a1;
  - (unsigned int)peerCount;
  - (unsigned long long)peerGroupID;
  - (unsigned int)peerIndex;
  - (unsigned long long)recommendedMaxWorkingSetSize;
  - (unsigned long long)registryID;
  - (void)setIndirectArgumentBufferDecodingData:(id)a0;
  - (unsigned long long)sharedMemorySize;
  - (char)supportPriorityBand;
  - (char)supportsVertexAmplification;
  - (char)supportsVertexAmplificationCount:(unsigned long long)a0;
  - (id)memoryInfo;
  - (id *)hwResourcePools;
  - (void)deallocBufferSubData:(id)a0 heapIndex:(short)a1 bufferIndex:(short)a2 bufferOffset:(unsigned long long)a3 length:(unsigned long long)a4;
  - (void)_addResource:(id)a0;
  - (void)_purgeDevice;
  - (void)_removeResource:(id)a0;
  - (void)_setAcceleratorService:(id)a0;
  - (id)akPrivateResourceListPool;
  - (id)akResourceListPool;
  - (id)allocBufferSubDataWithLength:(unsigned long long)a0 options:(unsigned long long)a1 alignment:(unsigned long long)a2 heapIndex:(short *)a3 bufferIndex:(short *)a4 bufferOffset:(unsigned long long *)a5;
  - (Class)bufferClass;
  - (__IOAccelDevice *)deviceRef;
  - (void)getBuiltInGPUProperties:(unsigned long long *)a0 transferRate:(unsigned long long *)a1;
  - (void)getExternalGPUProperties:(unsigned long long *)a0 transferRate:(unsigned long long *)a1;
  - (void)getSlottedGPUProperties:(unsigned long long *)a0 transferRate:(unsigned long long *)a1;
  - (short)heapIndexWithOptions:(unsigned long long)a0;
  - (unsigned int)hwResourcePoolCount;
  - (id)initWithAcceleratorPort:(unsigned int)a0;
  - (unsigned int)initialKernelCommandShmemSize;
  - (unsigned int)initialSegmentListShmemSize;
  - (char)isBuiltIn;
  - (char)isSlotted;
  - (void)kickCleanupQueue;
  - (char)lazyInitialize;
  - (int)numCommandBuffers;
  - (void)releaseFenceIndex:(unsigned int)a0;
  - (void)releasePeerConnection:(id)a0;
  - (char)retainPeerConnection:(id)a0;
  - (void)setComputePipelineStateCommandShmemSize:(unsigned int)a0;
  - (void)setHwResourcePool:(id *)a0 count:(int)a1;
  - (void)setSegmentListShmemSize:(unsigned int)a0;
  - (__IOAccelShared *)sharedRef;
  - (char)supportLazyInitialization;
  - (void)updateGPUSelectionProperties;
  - (void)updateResourcePoolPurgeability;
@end

@interface MTLIOAccelDeviceShmem : NSObject {
  {_MTLIOAccelDeviceShmemPrivate="pool"@"MTLIOAccelDeviceShmemPool""entry"{?="tqe_next"@"MTLIOAccelDeviceShmem""tqe_prev"^@}"time_added"Q} _priv;  // offset 8, size 32
  @"MTLIOAccelDevice" _device;  // offset 40, size 8
  I _shmemID;  // offset 48, size 4
  I _shmemSize;  // offset 52, size 4
  ^v _virtualAddress;  // offset 56, size 8
  B purgeable;  // offset 64, size 1
}
  - (void)dealloc;
  - (void *)virtualAddress;
  - (unsigned int)shmemID;
  - (id)initWithDevice:(id)a0 shmemSize:(unsigned int)a1;
  - (unsigned int)shmemSize;
@end

@interface MTLIOAccelDeviceShmemPool : NSObject {
  {_MTLIOAccelDeviceShmemPoolPrivate="queue"{shmemPoolQueue="tqh_first"@"MTLIOAccelDeviceShmem""tqh_last"^@}"lock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}"count"i"shmemClass"#"device"@"MTLIOAccelDevice""shmemSize"I} _priv;  // offset 8, size 48
}
  - (void)dealloc;
  - (void)purge;
  - (int)availableCount;
  - (id)initWithDevice:(id)a0 resourceClass:(Class)a1 shmemSize:(unsigned int)a2 options:(id)a3;
  - (void)prune;
  - (void)setShmemSize:(unsigned int)a0;
  - (unsigned int)shmemSize;
@end

@interface MTLIOAccelFence : _MTLFence {
  @"MTLIOAccelDevice<MTLDevice>" _device;  // offset 24, size 8
  I _fenceIndex;  // offset 32, size 4
}
  - (void)dealloc;
  - (id)device;
  - (id)initWithDevice:(id)a0 fenceIndex:(unsigned int)a1;
@end

@interface MTLIOAccelGLDrawable : NSObject {
  ^{__IOAccelGLDrawable=} _drawableRef;  // offset 8, size 8
  {IOAccelDrawableSurfaceConfig="window_mode"Q"width"i"height"i"sfc_width"i"sfc_height"i"config_bits"I"status_bits"I"texture_ram"Q} _surfaceConfig;  // offset 16, size 40
}
  - (void)dealloc;
  - (id)initWithDevice:(id)a0;
  - (int)clearDrawable;
  - (unsigned int)height;
  - (id)lookupIOSurfaceAtIndex:(unsigned long long)a0;
  - (int)setDrawableSurface:(unsigned int)a0 mode:(unsigned long long)a1 colorDepthMode:(unsigned int)a2 face:(unsigned int)a3 level:(unsigned int)a4 volatile:(unsigned int)a5 fixedSource:(unsigned int)a6 scaleOptions:(unsigned int)a7 scaledWidth:(unsigned int)a8 scaledHeight:(unsigned int)a9;
  - (int)setSwapInterval:(int)a0 limit:(int)a1;
  - (int)setSwapRectX:(unsigned int)a0 y:(unsigned int)a1 w:(unsigned int)a2 h:(unsigned int)a3;
  - (unsigned int)surfaceHeight;
  - (unsigned int)surfaceWidth;
  - (unsigned int)width;
  - (unsigned long long)windowMode;
@end

@interface MTLIOAccelHeap : _MTLHeap {
  @"MTLIOAccelResource" _resource;  // offset 56, size 8
  @"MTLIOAccelDevice<MTLDevice>" _device;  // offset 64, size 8
  {MTLRangeAllocator="elements"^{MTLRangeAllocatorElement}"numElements"I"capacity"Q"capacityIncrement"Q"defaultAlignmentMask"Q} _allocator;  // offset 72, size 40
  {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} _mutex;  // offset 112, size 64
  Q _size;  // offset 176, size 8
}
  - (void)dealloc;
  - (unsigned long long)currentAllocatedSize;
  - (id)device;
  - (unsigned long long)gpuAddress;
  - (unsigned long long)maxAvailableSizeWithAlignment:(unsigned long long)a0;
  - (id)newAccelerationStructureWithDescriptor:(id)a0;
  - (id)newAccelerationStructureWithDescriptor:(id)a0 offset:(unsigned long long)a1;
  - (id)newAccelerationStructureWithSize:(unsigned long long)a0;
  - (id)newAccelerationStructureWithSize:(unsigned long long)a0 offset:(unsigned long long)a1;
  - (id)newAccelerationStructureWithSize:(unsigned long long)a0 offset:(unsigned long long)a1 resourceIndex:(unsigned long long)a2;
  - (id)newAccelerationStructureWithSize:(unsigned long long)a0 resourceIndex:(unsigned long long)a1;
  - (unsigned long long)protectionOptions;
  - (unsigned long long)setPurgeableState:(unsigned long long)a0;
  - (unsigned long long)size;
  - (unsigned long long)usedSize;
  - (void)unpinMemoryAtOffset:(unsigned long long)a0 withLength:(unsigned long long)a1;
  - (void)deallocHeapSubResource;
  // initWithDevice:size:options:args:argsSize:  (undecoded encoding '@52@0:8@16Q24Q32^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}40I48': ran out of encoding)
  // initWithDevice:size:options:args:argsSize:desc:  (undecoded encoding '@60@0:8@16Q24Q32^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}40I48@52': ran out of encoding)
  - (id)newSubResourceAtOffset:(unsigned long long)a0 withLength:(unsigned long long)a1 alignment:(unsigned long long)a2 options:(unsigned long long)a3;
  - (id)newSubResourceWithLength:(unsigned long long)a0 alignment:(unsigned long long)a1 options:(unsigned long long)a2 offset:(unsigned long long *)a3;
@end

@interface MTLIOAccelIOCommandBuffer : _MTLIOCommandBuffer {
}
  - (void)setLabel:(id)a0;
  - (id)initWithQueue:(id)a0;
  - (id)initWithQueue:(id)a0 resourceList:(id)a1 retained:(char)a2;
@end

@interface MTLIOAccelIOCommandQueue : _MTLIOCommandQueue {
}
  - (id)commandBuffer;
  - (id)commandBufferWithUnretainedReferences;
  - (void)setLabel:(id)a0;
  - (id)initWithDevice:(id)a0 descriptor:(id)a1;
@end

@interface MTLIOAccelIOHandleCompressed : _MTLIOHandleCompressed {
}
  - (void)setLabel:(id)a0;
  - (id)initWithDevice:(id)a0 path:(const char *)a1 compressionType:(long long)a2 error:(id *)a3 uncached:(char)a4;
@end

@interface MTLIOAccelIOHandleRaw : _MTLIOHandleRaw {
}
  - (void)setLabel:(id)a0;
  - (id)initWithDevice:(id)a0 path:(const char *)a1 error:(id *)a2 uncached:(char)a3;
@end

@interface MTLIOAccelIndirectArgumentEncoder : _MTLIndirectArgumentEncoder {
}
  - (void *)constantDataAtIndex:(unsigned long long)a0;
  - (unsigned long long)encodedLength;
  - (void)setBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 withRange:(_NSRange)a2;
  - (void)setIndirectCommandBuffer:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setIndirectCommandBuffers:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setIntersectionFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setIntersectionFunctionTable:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setIntersectionFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (void)setIntersectionFunctionTables:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setSamplerState:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setSamplerStates:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setTexture:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setTextures:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setVisibleFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setVisibleFunctionTable:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setVisibleFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (void)setVisibleFunctionTables:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setIndirectArgumentBuffer:(id)a0 offset:(unsigned long long)a1;
@end

@interface MTLIOAccelIndirectCommandBuffer : MTLIOAccelResource {
  @"MTLIOAccelBuffer" _privateICBuffer;  // offset 320, size 8
  Q _maxCommandCount;  // offset 328, size 8
  Q _commandBufferType;  // offset 336, size 8
  @"<MTLIndirectComputeCommandEncoder>" _privateIndirectComputeEncoder;  // offset 344, size 8
  @"<MTLIndirectRenderCommandEncoder>" _privateIndirectRenderEncoder;  // offset 352, size 8
  @"MTLIndirectCommandBufferDescriptor" _descriptor;  // offset 360, size 8
  {MTLIndirectCommandBufferHeader="headerSize"Q"commandTypes"I"inheritPipelineState"c"inheritBuffers"c"maxVertexBufferBindCount"C"maxFragmentBufferBindCount"C"maxKernelBufferBindCount"C"maxObjectBufferBindCount"C"maxMeshBufferBindCount"C"supportRayTracing"c"supportDynamicAttributeStride"c"maxKernelThreadgroupMemoryBindCount"C"maxObjectThreadgroupMemoryBindCount"C"size"Q} _internalHeader;  // offset 368, size 32
}
  - (void)dealloc;
  - (unsigned long long)uniqueIdentifier;
  - (char)isWriteComplete;
  - (void)resetWithRange:(_NSRange)a0;
  - (id)descriptor;
  - (char)doesAliasAllResources:(const id *)a0 count:(unsigned long long)a1;
  - (char)doesAliasAnyResources:(const id *)a0 count:(unsigned long long)a1;
  - (char)doesAliasResource:(id)a0;
  - (void)getHeader:(void * *)a0 headerSize:(unsigned long long *)a1;
  - (unsigned long long)gpuHandle;
  - (MTLResourceID)gpuResourceID;
  - (id)indirectComputeCommandAtIndex:(unsigned long long)a0;
  - (id)indirectRenderCommandAtIndex:(unsigned long long)a0;
  - (char)isAliasable;
  - (char)isComplete;
  - (void)makeAliasable;
  - (unsigned long long)setPurgeableState:(unsigned long long)a0;
  - (unsigned long long)size;
  - (unsigned long long)storageMode;
  - (void)waitUntilComplete;
  - (id)privateICBuffer;
  - (unsigned long long)commandBufferType;
  - (id)initWithBuffer:(id)a0 descriptor:(id)a1 maxCommandCount:(unsigned long long)a2;
@end

@interface MTLIOAccelIndirectComputeCommand : _MTLIndirectComputeCommand {
}
@end

@interface MTLIOAccelIndirectRenderCommand : _MTLIndirectRenderCommand {
}
@end

@interface MTLIOAccelIntersectionFunctionTable : MTLIOAccelResource {
  @"MTLIOAccelVisibleFunctionTable<MTLVisibleFunctionTableSPI>" _visibleFunctionTable;  // offset 320, size 8
}
  - (void)dealloc;
  - (unsigned long long)uniqueIdentifier;
  - (unsigned long long)bufferAddressAtIndex:(unsigned long long)a0;
  - (id)globalBuffer;
  - (unsigned long long)globalBufferOffset;
  - (unsigned long long)gpuHandle;
  - (MTLResourceID)gpuResourceID;
  - (unsigned long long)resourceIndex;
  - (void)setBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 withRange:(_NSRange)a2;
  - (void)setFunction:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setFunctions:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setGlobalBuffer:(id)a0;
  - (void)setGlobalBufferOffset:(unsigned long long)a0;
  - (void)setOpaqueCurveIntersectionFunctionWithSignature:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setOpaqueCurveIntersectionFunctionWithSignature:(unsigned long long)a0 withRange:(_NSRange)a1;
  - (void)setOpaqueTriangleIntersectionFunctionWithSignature:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setOpaqueTriangleIntersectionFunctionWithSignature:(unsigned long long)a0 withRange:(_NSRange)a1;
  - (void)setVisibleFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setVisibleFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (id)initWithVisibleFunctionTable:(id)a0;
  - (id)visibleFunctionTable;
@end

@interface MTLIOAccelParallelRenderCommandEncoder : _MTLParallelRenderCommandEncoder {
}
  - (void)pushDebugGroup:(id)a0;
  - (char)separateCommits;
  - (void)endEncoding;
  - (char)isMemorylessRender;
  - (void)popDebugGroup;
  - (void)setLabel:(id)a0;
  - (void)setSeparateCommits:(char)a0;
  - (unsigned long long)getType;
  - (id)initWithCommandBuffer:(id)a0 renderPassDescriptor:(id)a1;
@end

@interface MTLIOAccelPooledResource : MTLIOAccelResource {
  {_MTLIOAccelResourcePrivate="pool"@"MTLIOAccelResourcePool""entry"{?="tqe_next"@"MTLIOAccelPooledResource""tqe_prev"^@}"time_added"Q"pool_generation"I} _priv;  // offset 320, size 40
}
@end

@interface MTLIOAccelRenderCommandEncoder : MTLIOAccelCommandEncoder {
}
  - (void)useHeap:(id)a0 stages:(unsigned long long)a1;
  - (void)setDepthCleared;
  - (void)useHeaps:(const id *)a0 count:(unsigned long long)a1;
  - (void)executeCommandsInBuffer:(id)a0 indirectBuffer:(id)a1 indirectBufferOffset:(unsigned long long)a2;
  - (void)executeCommandsInBuffer:(id)a0 withRange:(_NSRange)a1;
  - (char)isMemorylessRender;
  - (void)memoryBarrierWithResources:(const id *)a0 count:(unsigned long long)a1 afterStages:(unsigned long long)a2 beforeStages:(unsigned long long)a3;
  - (void)memoryBarrierWithScope:(unsigned long long)a0 afterStages:(unsigned long long)a1 beforeStages:(unsigned long long)a2;
  - (void)sampleCountersInBuffer:(id)a0 atSampleIndex:(unsigned long long)a1 withBarrier:(char)a2;
  - (void)setColorStoreAction:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setColorStoreActionOptions:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setDepthClipModeSPI:(unsigned long long)a0;
  - (void)setDepthStoreAction:(unsigned long long)a0;
  - (void)setDepthStoreActionOptions:(unsigned long long)a0;
  - (void)setFragmentIntersectionFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setFragmentIntersectionFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (void)setFragmentTexture:(id)a0 atTextureIndex:(unsigned long long)a1 samplerState:(id)a2 atSamplerIndex:(unsigned long long)a3;
  - (void)setFragmentVisibleFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setFragmentVisibleFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (void)setMeshAccelerationStructure:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setMeshIntersectionFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setMeshIntersectionFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (void)setObjectAccelerationStructure:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setObjectIntersectionFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setObjectIntersectionFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (void)setStencilCleared;
  - (void)setStencilStoreAction:(unsigned long long)a0;
  - (void)setStencilStoreActionOptions:(unsigned long long)a0;
  - (void)setTileIntersectionFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setTileIntersectionFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (void)setTileVisibleFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setTileVisibleFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (void)setVertexAmplificationCount:(unsigned long long)a0 viewMappings:(const ? *)a1;
  - (void)setVertexIntersectionFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setVertexIntersectionFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (void)setVertexVisibleFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setVertexVisibleFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (void)textureBarrier;
  - (void)updateFence:(id)a0 afterStages:(unsigned long long)a1;
  - (void)useHeap:(id)a0;
  - (void)useHeaps:(const id *)a0 count:(unsigned long long)a1 stages:(unsigned long long)a2;
  - (void)useResource:(id)a0 usage:(unsigned long long)a1;
  - (void)useResource:(id)a0 usage:(unsigned long long)a1 stages:(unsigned long long)a2;
  - (void)useResources:(const id *)a0 count:(unsigned long long)a1 usage:(unsigned long long)a2;
  - (void)useResources:(const id *)a0 count:(unsigned long long)a1 usage:(unsigned long long)a2 stages:(unsigned long long)a3;
  - (void)waitForFence:(id)a0 beforeStages:(unsigned long long)a1;
  - (unsigned long long)getType;
  - (void *)getVertexBufferContentsAtIndex:(unsigned long long)a0;
  - (void)bindEmulationArguments;
  - (void *)getFragmentBufferContentsAtIndex:(unsigned long long)a0;
  - (id)getRenderPipelineState;
  - (id)initWithCommandBuffer:(id)a0 descriptor:(id)a1;
  - (void)setEmulationFragmentBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 withRange:(_NSRange)a2;
  - (void)setEmulationFragmentSamplerStates:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setEmulationFragmentTextures:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setEmulationVertexBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 withRange:(_NSRange)a2;
  - (void)setEmulationVertexSamplerStates:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setEmulationVertexTextures:(const id *)a0 withRange:(_NSRange)a1;
@end

@interface MTLIOAccelResource : _MTLResource {
  {_MTLIOAccelResource="vendor"(?="reserved"[4Q])"info"{IOAccelResourceInfo="iosurface"^{__IOSurface}"resourceSize"b56"iosurfaceField"b7"isRemote"b1"resourceID"I}"sharedAllocationUniqueId"Q"cachedAllocationUniqueId"Q"gpuAddress"Q"device"@"MTLIOAccelDevice<MTLDevice>""label"@"NSString""globalTraceObjectID"Q"labelTraceID"Q"resourceRef"^{__IOAccelResource}"clientSharedRO"^{IOAccelClientSharedRO}"clientSharedRW"^{IOAccelClientSharedRW}"virtualAddress"^v"options"Q"storageMode"Q"cpuCacheMode"Q"responsibleProcess"i"purgeableState"Q"purgeableAllowed"c"sharedAllocationInfo"@"MTLResourceAllocationInfo""cachedAllocationInfo"@"MTLResourceAllocationInfo""heap"@"MTLIOAccelHeap""resource"@"MTLIOAccelResource""offset"Q"length"Q"pinned"c"labelLock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}"remoteStorageResource"@"MTLIOAccelResource"} _res;  // offset 32, size 256
  @"MTLIOAccelResource" next;  // offset 288, size 8
  @"MTLIOAccelResource" prev;  // offset 296, size 8
  Q uniqueId;  // offset 304, size 8
  @"MTLIOAccelDevice<MTLDevice>" weakDevice;  // offset 312, size 8
}
  - (void)dealloc;
  - (void).cxx_destruct;
  - (unsigned long long)resourceOptions;
  - (char)isWriteComplete;
  - (unsigned long long)allocatedSize;
  - (unsigned long long)allocationID;
  - (unsigned long long)cpuCacheMode;
  - (id)device;
  - (char)doesAliasAllResources:(const id *)a0 count:(unsigned long long)a1;
  - (char)doesAliasAnyResources:(const id *)a0 count:(unsigned long long)a1;
  - (char)doesAliasResource:(id)a0;
  - (unsigned long long)gpuAddress;
  - (unsigned long long)gpuHandle;
  - (unsigned long long)hazardTrackingMode;
  - (id)heap;
  - (unsigned long long)heapOffset;
  - (char)isAliasable;
  - (char)isComplete;
  - (char)isPurgeable;
  - (id)label;
  - (void)makeAliasable;
  - (unsigned long long)protectionOptions;
  - (int)responsibleProcess;
  - (void)setLabel:(id)a0;
  - (int)setOwnerWithIdentity:(unsigned int)a0;
  - (unsigned long long)setPurgeableState:(unsigned long long)a0;
  - (void)setResponsibleProcess:(int)a0;
  - (unsigned long long)storageMode;
  - (unsigned long long)unfilteredResourceOptions;
  - (void)waitUntilComplete;
  - (id)initWithResource:(id)a0;
  - (void *)virtualAddress;
  - (__CFArray *)copyAnnotations;
  - (void)annotateResource:(__CFDictionary *)a0;
  - (__CFDictionary *)copyAnnotationDictionary:(unsigned long long)a0 obj_key_name:(__CFString *)a1 obj_dict:(__CFDictionary *)a2;
  - (id)initMemoryless:(id)a0 descriptor:(id)a1;
  - (id)initStandinWithDevice:(id)a0;
  // initWithDevice:options:args:argsSize:  (undecoded encoding '@44@0:8@16Q24^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}32I40': ran out of encoding)
  // initWithDevice:remoteStorageResource:options:args:argsSize:  (undecoded encoding '@52@0:8@16@24Q32^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}40I48': ran out of encoding)
  - (void)releaseStrongDevice;
  - (unsigned int)resourceID;
  - (__IOAccelResource *)resourceRef;
  - (unsigned long long)resourceSize;
  - (id)retainedLabel;
  - (id)weakDevice;
@end

@interface MTLIOAccelResourcePool : NSObject {
  {_MTLIOAccelResourcePoolPrivate="volatileQueue"{_MTLIOAccelResourceQueue="tqh_first"@"MTLIOAccelPooledResource""tqh_last"^@}"nonvolatileQueue"{_MTLIOAccelResourceQueue="tqh_first"@"MTLIOAccelPooledResource""tqh_last"^@}"lock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}"count"i} _priv;  // offset 8, size 40
  # _resourceClass;  // offset 48, size 8
  @"MTLIOAccelDevice<MTLDevice>" _device;  // offset 56, size 8
  ^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}} _resourceArgs;  // offset 64, size 8
  I _resourceArgsSize;  // offset 72, size 4
  Q age_to_purge;  // offset 80, size 8
  I generation;  // offset 88, size 4
}
  - (void)dealloc;
  - (void)purge;
  - (int)availableCount;
  // initWithDevice:resourceClass:resourceArgs:resourceArgsSize:options:  (undecoded encoding '@52@0:8@16#24r^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}32I40@44': ran out of encoding)
  - (void)purgeWithLock;
  // resourceArgs  (undecoded encoding '^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}16@0:8': ran out of encoding)
  - (unsigned int)resourceArgsSize;
  // setResourceArgs:resourceArgsSize:  (undecoded encoding 'v28@0:8r^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}16I24': ran out of encoding)
  - (bool)updateResourcePurgeability;
@end

@interface MTLIOAccelResourceStateCommandEncoder : MTLIOAccelCommandEncoder {
}
  - (void)updateTextureMappings:(id)a0 mode:(unsigned long long)a1 regions:(const ? *)a2 mipLevels:(const unsigned long long *)a3 slices:(const unsigned long long *)a4 numRegions:(unsigned long long)a5;
  - (void)moveTextureMappingsFromTexture:(id)a0 sourceSlice:(unsigned long long)a1 sourceLevel:(unsigned long long)a2 sourceOrigin:(?)a3 sourceSize:(?)a4 toTexture:(id)a5 destinationSlice:(unsigned long long)a6 destinationLevel:(unsigned long long)a7 destinationOrigin:(?)a8;
  - (void)updateTextureMapping:(id)a0 mode:(unsigned long long)a1 indirectBuffer:(id)a2 indirectBufferOffset:(unsigned long long)a3;
  - (void)updateTextureMapping:(id)a0 mode:(unsigned long long)a1 region:(?)a2 mipLevel:(unsigned long long)a3 slice:(unsigned long long)a4;
  - (unsigned long long)getType;
@end

@interface MTLIOAccelService : NSObject {
  I _acceleratorPort;  // offset 8, size 4
  ^{IONotificationPort=} _notifyPort;  // offset 16, size 8
  I _notifyObject;  // offset 24, size 4
  @"MTLIOAccelDevice<MTLDeviceSPI>" _weakDevice;  // offset 32, size 8
  # _deviceClass;  // offset 40, size 8
  Q _registryID;  // offset 48, size 8
}
  - (void)dealloc;
  - (void).cxx_destruct;
  - (unsigned int)acceleratorPort;
  - (unsigned long long)registryID;
  - (void)_safeEjectCancelled;
  - (void)_safeEjectRequested;
  - (void)_wasTerminated;
  - (id)initWithAcceleratorPort:(unsigned int)a0 deviceClass:(Class)a1;
  - (id)weakDevice;
@end

@interface MTLIOAccelServiceDescriptor : NSObject {
  I _acceleratorPort;  // offset 8, size 4
  # _deviceClass;  // offset 16, size 8
}
  - (void)dealloc;
  - (unsigned int)acceleratorPort;
  - (Class)deviceClass;
  - (id)initWithAcceleratorPort:(unsigned int)a0 deviceClass:(Class)a1;
@end

@interface MTLIOAccelServiceGlobalContext : NSObject {
  @"NSMutableArray" _pendingCreateAccelServiceRequests;  // offset 8, size 8
  @"NSObject<OS_dispatch_queue>" _deviceNotifyQueue;  // offset 16, size 8
  ^{IONotificationPort=} _deviceNotifyPort;  // offset 24, size 8
  I _deviceNotifyIter;  // offset 32, size 4
  @"NSMutableArray" _acceleratorServiceArray;  // offset 40, size 8
  @"NSMutableDictionary" _acceleratorServicesByRegistryID;  // offset 48, size 8
}
  - (void)dealloc;
  - (id)init;
  - (id)acceleratorServicesByRegistryID;
  - (id)acceleratorServiceArray;
  - (id)deviceNotifyQueue;
  - (void)invalidateNotificationPort;
  - (void)processPendingCreateIOAccelServiceRequests;
  - (void)registerService:(unsigned int)a0 deviceClass:(Class)a1;
@end

@interface MTLIOAccelTexture : MTLIOAccelResource {
  @"MTLIOAccelTexture" _parentTexture;  // offset 320, size 8
  Q _parentRelativeLevel;  // offset 328, size 8
  Q _parentRelativeSlice;  // offset 336, size 8
  @"MTLIOAccelBuffer" _buffer;  // offset 344, size 8
  I _swizzle;  // offset 352, size 4
  c _writeSwizzleEnabled;  // offset 356, size 1
  c _isCompressed;  // offset 357, size 1
  @"MTLIOAccelBuffer" _masterBuffer;  // offset 360, size 8
  ^{__IOSurface=} _iosurface;  // offset 368, size 8
  Q _iosurfacePlane;  // offset 376, size 8
  Q _textureType;  // offset 384, size 8
  Q _pixelFormat;  // offset 392, size 8
  Q _usage;  // offset 400, size 8
  Q _rotation;  // offset 408, size 8
  Q _width;  // offset 416, size 8
  Q _height;  // offset 424, size 8
  Q _depth;  // offset 432, size 8
  Q _mipmapLevelCount;  // offset 440, size 8
  Q _sampleCount;  // offset 448, size 8
  Q _arrayLength;  // offset 456, size 8
  Q _numFaces;  // offset 464, size 8
  c _shareable;  // offset 472, size 1
  c _framebufferOnly;  // offset 473, size 1
  c _isDrawable;  // offset 474, size 1
  c _rootResourceIsSuballocatedBuffer;  // offset 475, size 1
  s _masterHeapIndex;  // offset 476, size 2
  s _masterBufferIndex;  // offset 478, size 2
  Q _masterBufferOffset;  // offset 480, size 8
  Q _length;  // offset 488, size 8
  Q _bufferOffset;  // offset 496, size 8
  Q _bufferBytesPerRow;  // offset 504, size 8
  ^v _pointer;  // offset 512, size 8
  @? _deallocator;  // offset 520, size 8
  c _allowGPUOptimizedContents;  // offset 528, size 1
}
  - (void)dealloc;
  - (id)description;
  - (unsigned long long)uniqueIdentifier;
  - (?)swizzle;
  - (unsigned long long)allocatedSize;
  - (char)allowGPUOptimizedContents;
  - (unsigned long long)arrayLength;
  - (id)buffer;
  - (unsigned long long)bufferBytesPerRow;
  - (unsigned long long)bufferOffset;
  - (long long)compressionFeedback;
  - (void)copyFromPixels:(const void *)a0 rowBytes:(unsigned long long)a1 imageBytes:(unsigned long long)a2 toSlice:(unsigned long long)a3 mipmapLevel:(unsigned long long)a4 origin:(?)a5 size:(?)a6;
  - (void)copyFromSlice:(unsigned long long)a0 mipmapLevel:(unsigned long long)a1 origin:(?)a2 size:(?)a3 toPixels:(void *)a4 rowBytes:(unsigned long long)a5 imageBytes:(unsigned long long)a6;
  - (unsigned long long)depth;
  - (void)didModifyData;
  - (id)formattedDescription:(unsigned long long)a0;
  - (void)getBytes:(void *)a0 bytesPerRow:(unsigned long long)a1 fromRegion:(?)a2 mipmapLevel:(unsigned long long)a3;
  - (unsigned long long)gpuHandle;
  - (MTLResourceID)gpuResourceID;
  - (unsigned long long)hazardTrackingMode;
  - (unsigned long long)height;
  - (__IOSurface *)iosurface;
  - (unsigned long long)iosurfacePlane;
  - (char)isAliasable;
  - (char)isCompressed;
  - (char)isDrawable;
  - (char)isFramebufferOnly;
  - (char)isShareable;
  - (char)isSparse;
  - (void)makeAliasable;
  - (unsigned long long)mipmapLevelCount;
  - (id)newRemoteTextureViewForDevice:(id)a0;
  - (id)newSharedTextureHandle;
  - (unsigned long long)numFaces;
  - (unsigned long long)parentRelativeLevel;
  - (unsigned long long)parentRelativeSlice;
  - (id)parentTexture;
  - (unsigned long long)pixelFormat;
  - (id)remoteStorageTexture;
  - (void)replaceRegion:(?)a0 mipmapLevel:(unsigned long long)a1 withBytes:(const void *)a2 bytesPerRow:(unsigned long long)a3;
  - (id)rootResource;
  - (unsigned long long)rotation;
  - (unsigned long long)sampleCount;
  - (int)setOwnerWithIdentity:(unsigned int)a0;
  - (unsigned int)swizzleKey;
  - (unsigned long long)textureType;
  - (unsigned long long)usage;
  - (unsigned long long)width;
  - (__CFArray *)copyAnnotations;
  - (id)initWithBuffer:(id)a0 descriptor:(id)a1 offset:(unsigned long long)a2 bytesPerRow:(unsigned long long)a3;
  // initWithBuffer:descriptor:sysMemOffset:sysMemRowBytes:vidMemSize:vidMemRowBytes:args:argsSize:  (undecoded encoding '@76@0:8@16@24Q32Q40Q48Q56^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}64I72': ran out of encoding)
  // initWithBuffer:descriptor:sysMemOffset:sysMemRowBytes:vidMemSize:vidMemRowBytes:args:argsSize:isStrideTexture:  (undecoded encoding '@80@0:8@16@24Q32Q40Q48Q56^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}64I72c76': ran out of encoding)
  - (id)initWithCompressedTexture:(id)a0 pixelFormat:(unsigned long long)a1 textureType:(unsigned long long)a2 level:(unsigned long long)a3 slice:(unsigned long long)a4;
  // initWithDevice:descriptor:iosurface:plane:field:args:argsSize:  (undecoded encoding '@60@0:8@16@24^{__IOSurface=}32I40I44^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}48I56': ran out of encoding)
  // initWithDevice:descriptor:sysMemPointer:sysMemSize:sysMemLength:sysMemRowBytes:args:argsSize:deallocator:  (undecoded encoding '@84@0:8@16@24^v32Q40Q48Q56^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}64I72@?76': ran out of encoding)
  // initWithDevice:descriptor:sysMemSize:sysMemRowBytes:vidMemSize:vidMemRowBytes:args:argsSize:  (undecoded encoding '@76@0:8@16@24Q32Q40Q48Q56^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}64I72': ran out of encoding)
  // initWithDevice:remoteStorageTexture:args:argsSize:  (undecoded encoding '@44@0:8@16@24^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}32I40': ran out of encoding)
  // initWithDevice:surface:buffer:args:argsSize:returnData:returnDataSize:  (undecoded encoding '@56@0:8@16I24I28^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}32I40^{IOAccelGetResourceInfoReturnData=ISSQQQCCCCCC[2C]I[0Q]}44I52': ran out of encoding)
  - (id)initWithHeap:(id)a0 resource:(id)a1 offset:(unsigned long long)a2 length:(unsigned long long)a3 device:(id)a4 descriptor:(id)a5;
  // initWithMasterBuffer:heapIndex:bufferIndex:bufferOffset:length:descriptor:sysMemRowBytes:vidMemSize:vidMemRowBytes:args:argsSize:  (undecoded encoding '@92@0:8@16s24s28Q32Q40@48Q56Q64Q72^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}80I88': ran out of encoding)
  - (id)initWithTexture:(id)a0 pixelFormat:(unsigned long long)a1;
  - (id)initWithTexture:(id)a0 pixelFormat:(unsigned long long)a1 textureType:(unsigned long long)a2 levels:(_NSRange)a3 slices:(_NSRange)a4;
  - (id)initWithTexture:(id)a0 pixelFormat:(unsigned long long)a1 textureType:(unsigned long long)a2 levels:(_NSRange)a3 slices:(_NSRange)a4 swizzle:(?)a5;
  - (id)initWithTextureInternal:(id)a0 pixelFormat:(unsigned long long)a1 textureType:(unsigned long long)a2 levels:(_NSRange)a3 slices:(_NSRange)a4 swizzle:(?)a5 compressedView:(char)a6;
  - (char)rootResourceIsSuballocatedBuffer;
  // initNewTextureDataWithDevice:descriptor:sysMemSize:sysMemRowBytes:vidMemSize:vidMemRowBytes:args:  (undecoded encoding 'v72@0:8@16@24Q32Q40Q48Q56^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}64': ran out of encoding)
@end

@interface MTLIOAccelTextureLayout : NSObject {
}
  - (id)initWithDevice:(id)a0 descriptor:(id)a1;
@end

@interface MTLIOAccelVisibleFunctionTable : MTLIOAccelResource {
}
  - (unsigned long long)bufferAddressAtIndex:(unsigned long long)a0;
  - (id)globalBuffer;
  - (unsigned long long)globalBufferOffset;
  - (unsigned long long)gpuAddress;
  - (unsigned long long)gpuHandle;
  - (MTLResourceID)gpuResourceID;
  - (void)setBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 withRange:(_NSRange)a2;
  - (void)setFunction:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setFunctions:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setGlobalBuffer:(id)a0;
  - (void)setGlobalBufferOffset:(unsigned long long)a0;
  - (void)setValue:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setValue:(unsigned long long)a0 withRange:(_NSRange)a1;
  - (void)setVisibleFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setVisibleFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
@end

@interface MTLIOCommandQueueDescriptor : NSObject {
  Q _maxCommandBufferCount;  // offset 8, size 8
  q _priority;  // offset 16, size 8
  @"<MTLIOScratchBufferAllocator>" _scratchBufferAllocator;  // offset 24, size 8
  q _type;  // offset 32, size 8
  Q _maxWorkerThreads;  // offset 40, size 8
  Q _maxCommandsInFlight;  // offset 48, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (void)setType:(long long)a0;
  - (long long)type;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)maxCommandBufferCount;
  - (long long)priority;
  - (id)scratchBufferAllocator;
  - (void)setMaxCommandBufferCount:(unsigned long long)a0;
  - (void)setScratchBufferAllocator:(id)a0;
  - (void)setPriority:(long long)a0;
  - (unsigned long long)maxCommandsInFlight;
  - (unsigned long long)maxWorkerThreads;
  - (void)setMaxCommandsInFlight:(unsigned long long)a0;
  - (void)setMaxWorkerThreads:(unsigned long long)a0;
@end

@interface MTLIOCompressor : NSObject {
  ^v context;  // offset 8, size 8
}
  - (void)dealloc;
  - (long long)close;
  - (void)appendData:(id)a0;
  - (id)initWithType:(long long)a0 dst:(id)a1 chunkSize:(unsigned long long)a2;
@end

@interface MTLIOMemoryInfo : NSObject {
  ^v memlist_key;  // offset 8, size 8
  @"MTLIOAccelResource" fResourceListHead;  // offset 16, size 8
  {os_unfair_lock_s="_os_unfair_lock_opaque"I} _memoryInfoLock;  // offset 24, size 4
}
  - (void)dealloc;
  - (id)init;
  - (void)lock;
  - (void)unlock;
  - (void)shutdown;
  - (void *)addDataSource:(id /* block */)a0;
  - (void)addResourceToList:(id)a0;
  - (__CFArray *)annotationList;
  - (void)removeDataSource:(void *)a0;
  - (void)removeResourceFromList:(id)a0;
  + (id)initialize;
@end

@interface MTLImageBlockArgument : MTLBindingInternal {
  Q _kind;  // offset 168, size 8
  I _dataSize;  // offset 176, size 4
  @"MTLStructTypeInternal" _masterStructMembers;  // offset 184, size 8
  B _aliasImplicitImageBlock;  // offset 192, size 1
  I _aliasImplicitImageBlockRenderTarget;  // offset 196, size 4
}
  - (void)dealloc;
  - (char)isEqual:(id)a0;
  - (unsigned long long)imageBlockKind;
  - (id)imageBlockMasterStructMembers;
  - (char)aliasImplicitImageBlock;
  - (unsigned long long)aliasImplicitImageBlockRenderTarget;
  - (unsigned long long)imageBlockDataSize;
  - (id)initWithName:(id)a0 type:(unsigned long long)a1 access:(unsigned long long)a2 isActive:(char)a3 index:(unsigned long long)a4 kind:(unsigned long long)a5 dataSize:(unsigned int)a6 masterStructMembers:(id)a7 aliasImplicitImageBlock:(bool)a8 aliasImplicitImageBlockRenderTarget:(unsigned int)a9;
  - (void)setStructType:(id)a0;
@end

@interface MTLImageBlockDataArgument : MTLBindingInternal {
  I _dataSize;  // offset 168, size 4
  @"MTLStructTypeInternal" _masterStructMembers;  // offset 176, size 8
  B _aliasImplicitImageBlock;  // offset 184, size 1
  I _aliasImplicitImageBlockRenderTarget;  // offset 188, size 4
}
  - (void)dealloc;
  - (char)isEqual:(id)a0;
  - (id)imageBlockMasterStructMembers;
  - (char)aliasImplicitImageBlock;
  - (unsigned long long)aliasImplicitImageBlockRenderTarget;
  - (unsigned long long)imageBlockDataSize;
  - (id)initWithName:(id)a0 type:(unsigned long long)a1 access:(unsigned long long)a2 isActive:(char)a3 index:(unsigned long long)a4 dataSize:(unsigned int)a5 masterStructMembers:(id)a6 aliasImplicitImageBlock:(bool)a7 aliasImplicitImageBlockRenderTarget:(unsigned int)a8;
  - (void)setStructType:(id)a0;
@end

@interface MTLIndexedConstantValue : NSObject {
  Q _index;  // offset 8, size 8
  Q _dataType;  // offset 16, size 8
  * _data;  // offset 24, size 8
}
  - (void)dealloc;
  - (id)description;
  - (void *)data;
  - (unsigned long long)dataType;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)index;
  - (id)describe;
  - (id)initWithValue:(const void *)a0 type:(unsigned long long)a1 index:(unsigned long long)a2;
@end

@interface MTLIndirectArgumentDescriptor : MTLArgumentDescriptor {
}
  - (id)copyWithZone:(_NSZone *)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
  + (id)indirectArgumentDescriptor;
@end

@interface MTLIndirectArgumentDescriptorInternal : MTLIndirectArgumentDescriptor {
  {MTLArgumentDescriptorPrivate="dataType"Q"index"Q"arrayLength"Q"access"Q"textureType"Q"constantBlockAlignment"Q} _private;  // offset 8, size 48
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (void)setArrayLength:(unsigned long long)a0;
  - (void)setTextureType:(unsigned long long)a0;
  - (unsigned long long)access;
  - (unsigned long long)arrayLength;
  - (unsigned long long)constantBlockAlignment;
  - (unsigned long long)dataType;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)index;
  - (void)setAccess:(unsigned long long)a0;
  - (void)setConstantBlockAlignment:(unsigned long long)a0;
  - (void)setDataType:(unsigned long long)a0;
  - (void)setIndex:(unsigned long long)a0;
  - (unsigned long long)textureType;
  + (id)indirectArgumentDescriptor;
@end

@interface MTLIndirectCommandBufferDescriptor : NSObject {
  {MTLIndirectCommandBufferDescriptorState="commandTypes"Q"inheritPipelineState"c"inheritBuffers"c"maxVertexBufferBindCount"Q"maxFragmentBufferBindCount"Q"maxKernelBufferBindCount"Q"maxKernelThreadgroupMemoryBindCount"Q"maxObjectBufferBindCount"Q"maxMeshBufferBindCount"Q"maxObjectThreadgroupMemoryBindCount"Q"supportRayTracing"c"supportDynamicAttributeStride"c"resourceIndex"Q} _state;  // offset 8, size 88
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (unsigned long long)commandTypes;
  - (char)inheritBuffers;
  - (char)inheritPipelineState;
  - (unsigned long long)maxFragmentBufferBindCount;
  - (unsigned long long)maxKernelBufferBindCount;
  - (unsigned long long)maxKernelThreadgroupMemoryBindCount;
  - (unsigned long long)maxMeshBufferBindCount;
  - (unsigned long long)maxObjectBufferBindCount;
  - (unsigned long long)maxObjectThreadgroupMemoryBindCount;
  - (unsigned long long)maxVertexBufferBindCount;
  - (unsigned long long)resourceIndex;
  - (void)setInheritBuffers:(char)a0;
  - (void)setMaxFragmentBufferBindCount:(unsigned long long)a0;
  - (void)setMaxKernelBufferBindCount:(unsigned long long)a0;
  - (void)setMaxVertexBufferBindCount:(unsigned long long)a0;
  - (void)setResourceIndex:(unsigned long long)a0;
  - (char)supportDynamicAttributeStride;
  - (char)supportRayTracing;
  - (void)setCommandTypes:(unsigned long long)a0;
  - (void)setInheritPipelineState:(char)a0;
  - (void)setMaxKernelThreadgroupMemoryBindCount:(unsigned long long)a0;
  - (void)setMaxMeshBufferBindCount:(unsigned long long)a0;
  - (void)setMaxObjectBufferBindCount:(unsigned long long)a0;
  - (void)setMaxObjectThreadgroupMemoryBindCount:(unsigned long long)a0;
  - (void)setSupportDynamicAttributeStride:(char)a0;
  - (void)setSupportRayTracing:(char)a0;
@end

@interface MTLIndirectCommandBufferDescriptorInternal : MTLIndirectCommandBufferDescriptor {
}
@end

@interface MTLIndirectConstantArgument : MTLBindingInternal {
  S _dataType;  // offset 168, size 2
  S _alignment;  // offset 170, size 2
  S _dataSize;  // offset 172, size 2
  Q _pixelFormat;  // offset 176, size 8
  Q _aluType;  // offset 184, size 8
}
  - (void)dealloc;
  - (char)isEqual:(id)a0;
  - (id)initWithName:(id)a0 type:(unsigned long long)a1 access:(unsigned long long)a2 isActive:(char)a3 locationIndex:(unsigned long long)a4 dataType:(unsigned long long)a5 pixelFormat:(unsigned long long)a6 aluType:(unsigned long long)a7 dataSize:(unsigned long long)a8 alignment:(unsigned long long)a9;
  - (unsigned long long)bufferALUType;
  - (unsigned long long)bufferPixelFormat;
  - (id)formattedDescription:(unsigned long long)a0 withPrintedTypes:(id)a1;
  - (unsigned long long)indirectConstantAlignment;
  - (unsigned long long)indirectConstantDataSize;
  - (unsigned long long)indirectConstantDataType;
@end

@interface MTLIndirectInstanceAccelerationStructureDescriptor : MTLAccelerationStructureDescriptor {
  c _overriddenInstanceDescriptorStride;  // offset 16, size 1
  Q _instanceDescriptorStride;  // offset 24, size 8
  @"<MTLBuffer>" _instanceDescriptorBuffer;  // offset 32, size 8
  Q _instanceDescriptorBufferOffset;  // offset 40, size 8
  Q _maxInstanceCount;  // offset 48, size 8
  @"<MTLBuffer>" _instanceCountBuffer;  // offset 56, size 8
  Q _instanceCountBufferOffset;  // offset 64, size 8
  Q _instanceDescriptorType;  // offset 72, size 8
  @"<MTLBuffer>" _motionTransformBuffer;  // offset 80, size 8
  Q _motionTransformBufferOffset;  // offset 88, size 8
  Q _maxMotionTransformCount;  // offset 96, size 8
  q _motionTransformType;  // offset 104, size 8
  Q _motionTransformStride;  // offset 112, size 8
  @"<MTLBuffer>" _motionTransformCountBuffer;  // offset 120, size 8
  Q _motionTransformCountBufferOffset;  // offset 128, size 8
  q _instanceTransformationMatrixLayout;  // offset 136, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (id)instanceCountBuffer;
  - (unsigned long long)instanceCountBufferOffset;
  - (id)instanceDescriptorBuffer;
  - (unsigned long long)instanceDescriptorBufferOffset;
  - (unsigned long long)instanceDescriptorStride;
  - (unsigned long long)instanceDescriptorType;
  - (long long)instanceTransformationMatrixLayout;
  - (unsigned long long)maxInstanceCount;
  - (unsigned long long)maxMotionTransformCount;
  - (id)motionTransformBuffer;
  - (unsigned long long)motionTransformBufferOffset;
  - (id)motionTransformCountBuffer;
  - (unsigned long long)motionTransformCountBufferOffset;
  - (unsigned long long)motionTransformStride;
  - (long long)motionTransformType;
  - (void)setInstanceCountBuffer:(id)a0;
  - (void)setInstanceDescriptorBuffer:(id)a0;
  - (void)setMotionTransformBuffer:(id)a0;
  - (void)setMotionTransformCountBuffer:(id)a0;
  - (void)setMotionTransformBufferOffset:(unsigned long long)a0;
  - (char)isInstanceDescriptor;
  - (void)setInstanceCountBufferOffset:(unsigned long long)a0;
  - (void)setInstanceDescriptorBufferOffset:(unsigned long long)a0;
  - (void)setInstanceDescriptorStride:(unsigned long long)a0;
  - (void)setInstanceDescriptorType:(unsigned long long)a0;
  - (void)setInstanceTransformationMatrixLayout:(long long)a0;
  - (void)setMaxInstanceCount:(unsigned long long)a0;
  - (void)setMaxMotionTransformCount:(unsigned long long)a0;
  - (void)setMotionTransformCountBufferOffset:(unsigned long long)a0;
  - (void)setMotionTransformStride:(unsigned long long)a0;
  - (void)setMotionTransformType:(long long)a0;
  + (id)descriptor;
@end

@interface MTLInstanceAccelerationStructureDescriptor : MTLAccelerationStructureDescriptor {
  c _overriddenInstanceDescriptorStride;  // offset 16, size 1
  Q _instanceDescriptorStride;  // offset 24, size 8
  @"<MTLBuffer>" _instanceDescriptorBuffer;  // offset 32, size 8
  Q _instanceDescriptorBufferOffset;  // offset 40, size 8
  Q _instanceCount;  // offset 48, size 8
  @"NSArray" _instancedAccelerationStructures;  // offset 56, size 8
  @"<MTLBuffer>" _motionTransformBuffer;  // offset 64, size 8
  Q _motionTransformBufferOffset;  // offset 72, size 8
  Q _motionTransformCount;  // offset 80, size 8
  q _instanceTransformationMatrixLayout;  // offset 88, size 8
  q _motionTransformType;  // offset 96, size 8
  Q _motionTransformStride;  // offset 104, size 8
  Q _instanceDescriptorType;  // offset 112, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (id)instancedAccelerationStructures;
  - (unsigned long long)instanceCount;
  - (id)instanceDescriptorBuffer;
  - (unsigned long long)instanceDescriptorBufferOffset;
  - (unsigned long long)instanceDescriptorStride;
  - (unsigned long long)instanceDescriptorType;
  - (long long)instanceTransformationMatrixLayout;
  - (id)motionTransformBuffer;
  - (unsigned long long)motionTransformBufferOffset;
  - (unsigned long long)motionTransformCount;
  - (unsigned long long)motionTransformStride;
  - (long long)motionTransformType;
  - (void)setInstanceDescriptorBuffer:(id)a0;
  - (void)setMotionTransformBuffer:(id)a0;
  - (void)setInstanceCount:(unsigned long long)a0;
  - (void)setMotionTransformBufferOffset:(unsigned long long)a0;
  - (char)isInstanceDescriptor;
  - (void)setInstanceDescriptorBufferOffset:(unsigned long long)a0;
  - (void)setInstanceDescriptorStride:(unsigned long long)a0;
  - (void)setInstanceDescriptorType:(unsigned long long)a0;
  - (void)setInstanceTransformationMatrixLayout:(long long)a0;
  - (void)setInstancedAccelerationStructures:(id)a0;
  - (void)setMotionTransformCount:(unsigned long long)a0;
  - (void)setMotionTransformStride:(unsigned long long)a0;
  - (void)setMotionTransformType:(long long)a0;
  + (id)descriptor;
@end

@interface MTLIntersectionFunctionDescriptor : MTLFunctionDescriptor {
}
@end

@interface MTLIntersectionFunctionTableDescriptor : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (void)reset;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
  + (id)intersectionFunctionTableDescriptor;
@end

@interface MTLIntersectionFunctionTableDescriptorInternal : MTLIntersectionFunctionTableDescriptor {
  {MTLIntersectionFunctionTableDescriptorPrivate="functionCount"Q"forceResourceIndex"c"resourceIndex"Q} _private;  // offset 8, size 24
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (char)isEqual:(id)a0;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)functionCount;
  - (unsigned long long)resourceIndex;
  - (void)setForceResourceIndex:(char)a0;
  - (void)setResourceIndex:(unsigned long long)a0;
  - (char)forceResourceIndex;
  - (void)setFunctionCount:(unsigned long long)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLLinkedFunctions : NSObject {
  @"NSArray" _privateFunctions;  // offset 8, size 8
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)privateFunctions;
  - (void)reset;
  - (void)setPrivateFunctions:(id)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
  + (id)linkedFunctions;
@end

@interface MTLLinkedFunctionsInternal : MTLLinkedFunctions {
  {MTLLinkedFunctionsPrivate="functions"@"NSArray""privateFunctions"@"NSArray""binaryFunctions"@"NSArray""groups"@"NSDictionary"} _private;  // offset 16, size 32
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (char)isEqual:(id)a0;
  - (bool)isEmpty;
  - (id)binaryFunctions;
  - (id)formattedDescription:(unsigned long long)a0;
  - (id)functions;
  - (id)groups;
  - (id)privateFunctions;
  - (void)setBinaryFunctions:(id)a0;
  - (void)setFunctions:(id)a0;
  - (void)setGroups:(id)a0;
  - (void)setPrivateFunctions:(id)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLLoadedFile : NSObject {
  @"NSData" _fileData;  // offset 8, size 8
  ^v _parent;  // offset 16, size 8
  q _modifiedTimeWhenCached;  // offset 24, size 8
  {FileIdentifier="dev"i"ino"Q} _identity;  // offset 32, size 16
  B _isCached;  // offset 48, size 1
}
  - (void)dealloc;
  - (id).cxx_construct;
  - (id)contents;
  - (id)initWithData:(id)a0 parent:(void *)a1;
@end

@interface MTLLoadedFileContentsWrapper : NSObject {
  @"NSData" _sourceContents;  // offset 8, size 8
  @"NSObject<OS_dispatch_data>" _dispatchData;  // offset 16, size 8
}
  - (void)dealloc;
  - (unsigned long long)length;
  - (const void *)bytes;
  - (id)initWithData:(id)a0;
  - (id)dispatchData;
  - (id)sourceContents;
@end

@interface MTLLoader : NSObject {
  ^v _global;  // offset 8, size 8
  @"NSObject<OS_dispatch_queue>" _claimQueue;  // offset 16, size 8
  {unordered_map<MTLLoadedFile *, id, std::hash<MTLLoadedFile *>, std::equal_to<MTLLoadedFile *>, std::allocator<std::pair<MTLLoadedFile *const, id>>>="__table_"{__hash_table<std::__hash_value_type<MTLLoadedFile *, id>, std::__unordered_map_hasher<MTLLoadedFile *, std::__hash_value_type<MTLLoadedFile *, id>, std::hash<MTLLoadedFile *>, std::equal_to<MTLLoadedFile *>>, std::__unordered_map_equal<MTLLoadedFile *, std::__hash_value_type<MTLLoadedFile *, id>, std::equal_to<MTLLoadedFile *>, std::hash<MTLLoadedFile *>>, std::allocator<std::__hash_value_type<MTLLoadedFile *, id>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLLoadedFile *, id>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLLoadedFile *, id>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLLoadedFile *, id>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLLoadedFile *, id>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLLoadedFile *, id>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLLoadedFile *, id>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLLoadedFile *, id>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<MTLLoadedFile *, id>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<MTLLoadedFile *, id>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<MTLLoadedFile *, std::__hash_value_type<MTLLoadedFile *, id>, std::hash<MTLLoadedFile *>, std::equal_to<MTLLoadedFile *>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<MTLLoadedFile *, std::__hash_value_type<MTLLoadedFile *, id>, std::equal_to<MTLLoadedFile *>, std::hash<MTLLoadedFile *>>>="__value_"f}}} _claims;  // offset 24, size 40
}
  - (oneway void)dealloc;
  - (id)init;
  - (void).cxx_destruct;
  - (id).cxx_construct;
  + (char)ReadHashTable:(unsigned long long)a0 begin:(unsigned int)a1 end:(unsigned int)a2 hashList:(void *)a3 reader:(id /* block */)a4 errorHandler:(id /* block */)a5 handler:(id /* block */)a6;
  + (char)deserializeHashesFromAIRNTHeaderAtOffset:(unsigned long long)a0 headerSize:(unsigned long long)a1 singleHeaderExpected:(bool)a2 reader:(id /* block */)a3 errorHandler:(id /* block */)a4 handler:(id /* block */)a5;
  + (char)deserializeObjectFromAIRNTHeaderAtSection:(? *)a0 reader:(id /* block */)a1 errorHandler:(id /* block */)a2 handler:(id /* block */)a3;
  + (char)deserializePipelinesFromAIRNTHeaderAtOffset:(unsigned long long)a0 headerSize:(unsigned long long)a1 singleHeaderExpected:(bool)a2 reader:(id /* block */)a3 errorHandler:(id /* block */)a4 handler:(id /* block */)a5;
  + (char)isAIRHeaderExtLoadCommand:(const void *)a0 headerOffset:(unsigned long long *)a1 headerSize:(unsigned long long *)a2 headerSection:(unsigned int *)a3;
@end

@interface MTLLogStateDescriptor : NSObject {
  q _level;  // offset 8, size 8
  q _bufferSize;  // offset 16, size 8
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (long long)level;
  - (void)setLevel:(long long)a0;
  - (long long)bufferSize;
  - (void)setBufferSize:(long long)a0;
@end

@interface MTLMeshRenderPipelineDescriptor : NSObject {
  {MTLMeshRenderPipelineDescriptorPrivate="attachments"@"MTLRenderPipelineColorAttachmentDescriptorArrayInternal""depthAttachmentPixelFormat"Q"stencilAttachmentPixelFormat"Q"textureWriteRoundingMode"q"rasterSampleCount"Q"colorSampleCount"Q"sampleMask"Q""(?="sampleCoverageHash"I"sampleCoverage"f)""(?="miscHash"[2I]""{?="alphaToCoverageEnabled"b1"alphaToOneEnabled"b1"rasterizationEnabled"b1"depthStencilWriteDisabled"b1"openGLMode"b1"sampleCoverageInvert"b1"conservativeRasterizationEnabled"b1"vertexAmplificationMode"b1"twoSideEnabled"b1"pointSizeOutputVS"b1"pointCoordLowerLeft"b1"pointSmoothEnabled"b1"clipDistanceEnableMask"b8"alphaTestFunc"b3"alphaTestEnabled"b1"logicOp"b4"logicOpEnabled"b1"forceResourceIndex"b1"needsCustomBorderColorSamplers"b1"supportIndirectCommandBuffers"b1"supportAddingObjectBinaryFunctions"b1"supportAddingMeshBinaryFunctions"b1"supportAddingFragmentBinaryFunctions"b1"maxVertexAmplificationCount"b4"objectThreadgroupSizeIsMultipleOfThreadExecutionWidth"b1"meshThreadgroupSizeIsMultipleOfThreadExecutionWidth"b1})"fragmentDepthCompareClampMask"I"resourceIndex"Q"label"@"NSString""objectFunction"@"<MTLFunction>""meshFunction"@"<MTLFunction>""fragmentFunction"@"<MTLFunction>""maxTotalThreadsPerObjectThreadgroup"Q"maxTotalThreadsPerMeshThreadgroup"Q"maxTotalThreadgroupsPerMeshGrid"Q"pipelineMemoryLength"Q"objectBuffers"@"MTLPipelineBufferDescriptorArrayInternal""meshBuffers"@"MTLPipelineBufferDescriptorArrayInternal""fragmentBuffers"@"MTLPipelineBufferDescriptorArrayInternal""driverCompilerOptions"@"NSDictionary""gpuCompilerSPIOptions"@"NSDictionary""pluginData"@"NSDictionary""binaryArchives"@"NSArray""pipelineLibrary"@"<MTLPipelineLibrary>""compilerTimeoutInSeconds"Q"objectLinkedFunctions"@"MTLLinkedFunctions""meshLinkedFunctions"@"MTLLinkedFunctions""fragmentLinkedFunctions"@"MTLLinkedFunctions""objectPreloadedLibraries"@"NSArray""meshPreloadedLibraries"@"NSArray""fragmentPreloadedLibraries"@"NSArray""maxObjectStackCallDepth"Q"maxMeshStackCallDepth"Q"maxFragmentStackCallDepth"Q"profileControl"@"MTLProfileControl""explicitVisibilityGroupID"I"maxAccelerationStructureTraversalDepth"Q"shaderValidation"q"shaderValidationState"q} _private;  // offset 8, size 328
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (unsigned long long)maxTotalThreadgroupsPerMeshGrid;
  - (id)pipelineLibrary;
  - (const MTLMeshRenderPipelineDescriptorPrivate *)_descriptorPrivate;
  - (id)binaryArchives;
  - (id)colorAttachments;
  - (unsigned long long)colorSampleCount;
  - (unsigned int)explicitVisibilityGroupID;
  - (id)formattedDescription:(unsigned long long)a0;
  - (id)fragmentFunction;
  - (id)fragmentLinkedFunctions;
  - (id)fragmentPreloadedLibraries;
  - (id)gpuCompilerSPIOptions;
  - (char)isAlphaTestEnabled;
  - (char)isAlphaToCoverageEnabled;
  - (char)isAlphaToOneEnabled;
  - (char)isRasterizationEnabled;
  - (id)label;
  - (unsigned long long)maxAccelerationStructureTraversalDepth;
  - (unsigned long long)maxFragmentCallStackDepth;
  - (unsigned long long)maxMeshCallStackDepth;
  - (unsigned long long)maxObjectCallStackDepth;
  - (unsigned long long)maxTotalThreadsPerMeshThreadgroup;
  - (unsigned long long)maxTotalThreadsPerObjectThreadgroup;
  - (unsigned long long)maxVertexAmplificationCount;
  - (id)meshFunction;
  - (id)meshLinkedFunctions;
  - (id)meshPreloadedLibraries;
  - (char)meshThreadgroupSizeIsMultipleOfThreadExecutionWidth;
  - (id)objectFunction;
  - (id)objectLinkedFunctions;
  - (id)objectPreloadedLibraries;
  - (char)objectThreadgroupSizeIsMultipleOfThreadExecutionWidth;
  - (char)openGLModeEnabled;
  - (id)pluginData;
  - (unsigned long long)rasterSampleCount;
  - (void)reset;
  - (unsigned long long)resourceIndex;
  - (void)setBinaryArchives:(id)a0;
  - (void)setDepthAttachmentPixelFormat:(unsigned long long)a0;
  - (void)setForceResourceIndex:(char)a0;
  - (void)setFragmentFunction:(id)a0;
  - (void)setFragmentLinkedFunctions:(id)a0;
  - (void)setFragmentPreloadedLibraries:(id)a0;
  - (void)setGpuCompilerSPIOptions:(id)a0;
  - (void)setLabel:(id)a0;
  - (void)setMeshFunction:(id)a0;
  - (void)setMeshLinkedFunctions:(id)a0;
  - (void)setMeshPreloadedLibraries:(id)a0;
  - (void)setObjectFunction:(id)a0;
  - (void)setObjectLinkedFunctions:(id)a0;
  - (void)setObjectPreloadedLibraries:(id)a0;
  - (void)setPipelineLibrary:(id)a0;
  - (void)setPluginData:(id)a0;
  - (void)setRasterizationEnabled:(char)a0;
  - (void)setResourceIndex:(unsigned long long)a0;
  - (void)setSupportIndirectCommandBuffers:(char)a0;
  - (long long)shaderValidation;
  - (long long)shaderValidationState;
  - (char)supportAddingFragmentBinaryFunctions;
  - (char)supportAddingMeshBinaryFunctions;
  - (char)supportAddingObjectBinaryFunctions;
  - (char)supportIndirectCommandBuffers;
  - (long long)textureWriteRoundingMode;
  - (void)_releaseMembers;
  - (id)fragmentBuffers;
  - (void)setMaxVertexAmplificationCount:(unsigned long long)a0;
  - (void)_initMembers;
  - (unsigned long long)alphaTestFunction;
  - (unsigned char)clipDistanceEnableMask;
  - (unsigned long long)compilerTimeoutInSeconds;
  - (unsigned long long)depthAttachmentPixelFormat;
  - (id)driverCompilerOptions;
  - (char)forceResourceIndex;
  - (unsigned int)fragmentDepthCompareClampMask;
  - (id)insertFragmentLibraries;
  - (id)insertMeshLibraries;
  - (id)insertObjectLibraries;
  - (char)isDepthStencilWriteDisabled;
  - (char)isLogicOperationEnabled;
  - (char)isPointCoordLowerLeft;
  - (char)isPointSizeOutputVS;
  - (char)isPointSmoothEnabled;
  - (char)isTwoSideEnabled;
  - (unsigned long long)logicOperation;
  - (?)maxThreadgroupsPerMeshGrid;
  - (id)meshBuffers;
  - (char)needsCustomBorderColorSamplers;
  - (id)newPipelineScript;
  - (id)newRenderPipelineDescriptor;
  - (id)newRenderPipelineDescriptorWithDevice:(id)a0 error:(id *)a1;
  - (id)newSerializedFragmentDataWithFlags:(unsigned long long)a0 options:(unsigned long long)a1 error:(id *)a2;
  - (id)newSerializedMeshDataWithFlags:(unsigned long long)a0 options:(unsigned long long)a1 error:(id *)a2;
  - (id)newSerializedObjectDataWithFlags:(unsigned long long)a0 options:(unsigned long long)a1 error:(id *)a2;
  - (id)objectBuffers;
  - (unsigned long long)payloadMemoryLength;
  - (id)profileControl;
  - (float)sampleCoverage;
  - (char)sampleCoverageInvert;
  - (unsigned long long)sampleMask;
  - (void)setAlphaTestEnabled:(char)a0;
  - (void)setAlphaTestFunction:(unsigned long long)a0;
  - (void)setAlphaToCoverageEnabled:(char)a0;
  - (void)setAlphaToOneEnabled:(char)a0;
  - (void)setClipDistanceEnableMask:(unsigned char)a0;
  - (void)setColorSampleCount:(unsigned long long)a0;
  - (void)setCompilerTimeoutInSeconds:(unsigned long long)a0;
  - (void)setDepthStencilWriteDisabled:(char)a0;
  - (void)setDriverCompilerOptions:(id)a0;
  - (void)setExplicitVisibilityGroupID:(unsigned int)a0;
  - (void)setFragmentDepthCompareClampMask:(unsigned int)a0;
  - (void)setInsertFragmentLibraries:(id)a0;
  - (void)setInsertMeshLibraries:(id)a0;
  - (void)setInsertObjectLibraries:(id)a0;
  - (void)setLogicOperation:(unsigned long long)a0;
  - (void)setLogicOperationEnabled:(char)a0;
  - (void)setMaxAccelerationStructureTraversalDepth:(unsigned long long)a0;
  - (void)setMaxFragmentCallStackDepth:(unsigned long long)a0;
  - (void)setMaxMeshCallStackDepth:(unsigned long long)a0;
  - (void)setMaxObjectCallStackDepth:(unsigned long long)a0;
  - (void)setMaxThreadgroupsPerMeshGrid:(?)a0;
  - (void)setMaxTotalThreadgroupsPerMeshGrid:(unsigned long long)a0;
  - (void)setMaxTotalThreadsPerMeshThreadgroup:(unsigned long long)a0;
  - (void)setMaxTotalThreadsPerObjectThreadgroup:(unsigned long long)a0;
  - (void)setMeshThreadgroupSizeIsMultipleOfThreadExecutionWidth:(char)a0;
  - (void)setNeedsCustomBorderColorSamplers:(char)a0;
  - (void)setObjectThreadgroupSizeIsMultipleOfThreadExecutionWidth:(char)a0;
  - (void)setOpenGLModeEnabled:(char)a0;
  - (void)setPayloadMemoryLength:(unsigned long long)a0;
  - (void)setPointCoordLowerLeft:(char)a0;
  - (void)setPointSizeOutputVS:(char)a0;
  - (void)setPointSmoothEnabled:(char)a0;
  - (void)setProfileControl:(id)a0;
  - (void)setRasterSampleCount:(unsigned long long)a0;
  - (void)setSampleCoverage:(float)a0;
  - (void)setSampleCoverageInvert:(char)a0;
  - (void)setSampleMask:(unsigned long long)a0;
  - (void)setShaderValidation:(long long)a0;
  - (void)setShaderValidationState:(long long)a0;
  - (void)setStencilAttachmentPixelFormat:(unsigned long long)a0;
  - (void)setSupportAddingFragmentBinaryFunctions:(char)a0;
  - (void)setSupportAddingMeshBinaryFunctions:(char)a0;
  - (void)setSupportAddingObjectBinaryFunctions:(char)a0;
  - (void)setTextureWriteRoundingMode:(long long)a0;
  - (void)setTwoSideEnabled:(char)a0;
  - (void)setVertexAmplificationMode:(unsigned long long)a0;
  - (unsigned long long)stencilAttachmentPixelFormat;
  - (char)validateWithDevice:(id)a0 error:(id *)a1;
  - (unsigned long long)vertexAmplificationMode;
@end

@interface MTLMessage : NSObject {
  Q _type;  // offset 8, size 8
  @"NSString" _string;  // offset 16, size 8
}
  - (void)dealloc;
  - (id)string;
  - (unsigned long long)type;
  - (id)init:(unsigned long long)a0 message:(id)a1;
@end

@interface MTLMessageFilter : NSObject {
  @"<MTLDevice>" _device;  // offset 8, size 8
  Q _messageType;  // offset 16, size 8
}
  - (id)device;
  - (void)setDevice:(id)a0;
  - (id)init:(unsigned long long)a0 device:(id)a1;
  - (unsigned long long)messageType;
  + (id)filter:(unsigned long long)a0 device:(id)a1;
@end

@interface MTLMotionEstimationPipelineDescriptor : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLMotionEstimationPipelineDescriptorInternal : MTLMotionEstimationPipelineDescriptor {
  {MTLMotionEstimationPipelineDescriptorPrivate="textureWidth"Q"textureHeight"Q} _private;  // offset 8, size 16
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (char)isEqual:(id)a0;
  - (MTLMotionEstimationPipelineDescriptorPrivate *)descriptorPrivate;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)textureHeight;
  - (unsigned long long)textureWidth;
  - (void)setTextureHeight:(unsigned long long)a0;
  - (void)setTextureWidth:(unsigned long long)a0;
@end

@interface MTLMotionEstimatorCapabilities : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLMotionEstimatorCapabilitiesInternal : MTLMotionEstimatorCapabilities {
  {MTLMotionEstimatorCapabilitiesPrivate="maxTextureWidth"Q"maxTextureHeight"Q"macroBlockWidth"Q"macroBlockHeight"Q"regionWidth"Q"regionHeight"Q"precisionNumerator"Q"precisionDenominator"Q"minTextureWidth"Q"minTextureHeight"Q} _private;  // offset 8, size 80
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (unsigned long long)macroBlockWidth;
  - (unsigned long long)maxTextureWidth;
  - (unsigned long long)minTextureWidth;
  - (MTLMotionEstimatorCapabilitiesPrivate *)descriptorPrivate;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)macroBlockHeight;
  - (unsigned long long)maxTextureHeight;
  - (unsigned long long)minTextureHeight;
  - (unsigned long long)regionHeight;
  - (unsigned long long)regionWidth;
  - (unsigned long long)precisionDenominator;
  - (unsigned long long)precisionNumerator;
@end

@interface MTLMotionKeyframeData : NSObject {
  @"<MTLBuffer>" _buffer;  // offset 8, size 8
  Q _offset;  // offset 16, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (id)buffer;
  - (unsigned long long)offset;
  - (void)setBuffer:(id)a0;
  - (void)setOffset:(unsigned long long)a0;
  + (id)data;
@end

@interface MTLNamedConstantValue : NSObject {
  @"NSString" _name;  // offset 8, size 8
  Q _dataType;  // offset 16, size 8
  * _data;  // offset 24, size 8
}
  - (void)dealloc;
  - (id)description;
  - (id)name;
  - (void *)data;
  - (unsigned long long)dataType;
  - (id)formattedDescription:(unsigned long long)a0;
  - (id)describe;
  - (id)initWithValue:(const void *)a0 type:(unsigned long long)a1 name:(id)a2;
@end

@interface MTLObjectPayloadBindingInternal : MTLBindingInternal {
  S _alignment;  // offset 168, size 2
  I _dataSize;  // offset 172, size 4
  Q _dataType;  // offset 176, size 8
}
  - (char)isEqual:(id)a0;
  - (id)formattedDescription:(unsigned long long)a0;
  - (id)structType;
  - (id)initWithName:(id)a0 type:(unsigned long long)a1 access:(unsigned long long)a2 isActive:(char)a3 arraySize:(unsigned long long)a4 dataType:(unsigned long long)a5 dataSize:(unsigned long long)a6 alignment:(unsigned long long)a7;
  - (id)initWithName:(id)a0 type:(unsigned long long)a1 access:(unsigned long long)a2 isActive:(char)a3 locationIndex:(unsigned long long)a4 arraySize:(unsigned long long)a5 dataType:(unsigned long long)a6 dataSize:(unsigned long long)a7 alignment:(unsigned long long)a8;
  - (unsigned long long)objectPayloadAlignment;
  - (unsigned long long)objectPayloadDataSize;
  - (unsigned long long)objectPayloadDataType;
  - (id)objectPayloadStructType;
  - (void)setStructType:(id)a0;
  - (void)setStructType:(id)a0 doRetain:(char)a1;
@end

@interface MTLPipelineBufferDescriptor : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLPipelineBufferDescriptorArray : NSObject {
}
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
  - (void)setObject:(id)a0 atIndexedSubscript:(unsigned long long)a1;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLPipelineBufferDescriptorArrayInternal : MTLPipelineBufferDescriptorArray {
  [31@"MTLPipelineBufferDescriptorInternal"] _descriptors;  // offset 8, size 248
}
  - (void)dealloc;
  - (char)isEqual:(id)a0;
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
  - (void)setObject:(id)a0 atIndexedSubscript:(unsigned long long)a1;
  - (id)_descriptorAtIndex:(unsigned long long)a0;
@end

@interface MTLPipelineBufferDescriptorInternal : MTLPipelineBufferDescriptor {
  {MTLPipelineBufferDescriptorPrivate=""(?=""{?="mutability"b2}""{?="bits"Q})} _private;  // offset 8, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (const MTLPipelineBufferDescriptorPrivate *)_descriptorPrivate;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)mutability;
  - (char)isDefault;
  - (void)setMutability:(unsigned long long)a0;
@end

@interface MTLPointerType : MTLType {
}
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLPointerTypeInternal : MTLPointerType {
  Q _dataType;  // offset 8, size 8
  Q _elementType;  // offset 16, size 8
  @"MTLType" _elementTypeInfo;  // offset 24, size 8
  Q _access;  // offset 32, size 8
  Q _alignment;  // offset 40, size 8
  Q _dataSize;  // offset 48, size 8
  c _elementIsArgumentBuffer;  // offset 56, size 1
  c _isConstantBuffer;  // offset 57, size 1
  c _doRetain;  // offset 58, size 1
}
  - (void)dealloc;
  - (char)isEqual:(id)a0;
  - (char)elementIsIndirectArgumentBuffer;
  - (unsigned long long)access;
  - (unsigned long long)alignment;
  - (unsigned long long)dataType;
  - (id)elementArrayType;
  - (char)elementIsArgumentBuffer;
  - (id)elementStructType;
  - (unsigned long long)elementType;
  - (id)structType;
  - (id)elementTypeDescription;
  - (unsigned long long)dataSize;
  - (id)initWithElementType:(unsigned long long)a0 elementTypeDescription:(id)a1 access:(unsigned long long)a2 alignment:(unsigned long long)a3 dataSize:(unsigned long long)a4 elementIsIndirectArgumentBuffer:(char)a5 isConstantBuffer:(char)a6 doRetain:(char)a7;
  - (id)formattedDescription:(unsigned long long)a0 withPrintedTypes:(id)a1;
  - (id)initWithElementType:(unsigned long long)a0 elementTypeDescription:(id)a1 access:(unsigned long long)a2 alignment:(unsigned long long)a3 dataSize:(unsigned long long)a4 elementIsIndirectArgumentBuffer:(char)a5 isConstantBuffer:(char)a6;
  - (char)isConstantBuffer;
  - (void)setAlignment:(unsigned long long)a0 dataSize:(unsigned long long)a1;
@end

@interface MTLPostVertexDumpOutput : NSObject {
  @"NSString" _airMDType;  // offset 8, size 8
  Q _dataType;  // offset 16, size 8
  Q _pixelFormat;  // offset 24, size 8
  Q _aluType;  // offset 32, size 8
  @"NSString" _name;  // offset 40, size 8
  Q _offset;  // offset 48, size 8
}
  - (void)dealloc;
  - (id)description;
  - (char)isEqual:(id)a0;
  - (id)name;
  - (unsigned long long)dataType;
  - (unsigned long long)offset;
  - (unsigned long long)pixelFormat;
  - (unsigned long long)aluType;
  - (id)airMDType;
  - (id)formattedDescription:(unsigned long long)a0 withPrintedTypes:(id)a1;
  - (id)initWithAirMDType:(id)a0 dataType:(unsigned long long)a1 pixelFormat:(unsigned long long)a2 aluType:(unsigned long long)a3 name:(id)a4 offset:(unsigned long long)a5;
@end

@interface MTLPrecompiledData : NSObject {
  Q _type;  // offset 8, size 8
}
  - (void)setType:(unsigned long long)a0;
  - (unsigned long long)type;
@end

@interface MTLPrimitiveAccelerationStructureDescriptor : MTLAccelerationStructureDescriptor {
  I _motionStartBorderMode;  // offset 16, size 4
  I _motionEndBorderMode;  // offset 20, size 4
  f _motionStartTime;  // offset 24, size 4
  f _motionEndTime;  // offset 28, size 4
  @"NSArray" _geometryDescriptors;  // offset 32, size 8
  Q _motionKeyframeCount;  // offset 40, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (float)motionStartTime;
  - (id)geometryDescriptors;
  - (float)motionEndTime;
  - (unsigned long long)motionKeyframeCount;
  - (unsigned int)motionEndBorderMode;
  - (unsigned int)motionStartBorderMode;
  - (void)setGeometryDescriptors:(id)a0;
  - (void)setMotionEndBorderMode:(unsigned int)a0;
  - (void)setMotionEndTime:(float)a0;
  - (void)setMotionKeyframeCount:(unsigned long long)a0;
  - (void)setMotionStartBorderMode:(unsigned int)a0;
  - (void)setMotionStartTime:(float)a0;
  + (id)descriptor;
@end

@interface MTLPrivateDataTable : NSObject {
}
  - (id)init;
  - (char)getPrivateDataAndOffset:(id)a0 privateData:(id *)a1 privateDataOffset:(unsigned long long *)a2;
  - (void)releasePrivateData:(id *)a0 privateDataOffset:(unsigned long long)a1;
  - (void)setPrivateData:(id)a0 privateDataOffset:(unsigned long long)a1 logState:(id)a2;
@end

@interface MTLProfileControl : NSObject {
  C _uscCliqueTraceLevel;  // offset 8, size 1
  c _uscEmitPosition;  // offset 9, size 1
  c _uscEmitThreadControlFlow;  // offset 10, size 1
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (char)isEqual:(id)a0;
  - (id)formattedDescription:(unsigned long long)a0;
  - (char)uscEmitPosition;
  - (void)setUscCliqueTraceLevel:(unsigned char)a0;
  - (void)setUscEmitPosition:(char)a0;
  - (void)setUscEmitThreadControlFlow:(char)a0;
  - (unsigned char)uscCliqueTraceLevel;
  - (char)uscEmitThreadControlFlow;
@end

@interface MTLRasterizationRateLayerArray : NSObject {
}
  - (id)init;
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
  - (void)setObject:(id)a0 atIndexedSubscript:(unsigned long long)a1;
@end

@interface MTLRasterizationRateLayerArrayInternal : MTLRasterizationRateLayerArray {
  @"MTLRasterizationRateMapDescriptor" _parent;  // offset 8, size 8
}
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
  - (void)setObject:(id)a0 atIndexedSubscript:(unsigned long long)a1;
  - (id)initWithParent:(id)a0;
@end

@interface MTLRasterizationRateLayerDescriptor : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)init;
  - (id)initWithSampleCount:(?)a0;
  - (id)initWithSampleCount:(?)a0 horizontal:(const float *)a1 vertical:(const float *)a2;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLRasterizationRateLayerDescriptorInternal : MTLRasterizationRateLayerDescriptor {
  ^f _data;  // offset 8, size 8
  {?="width"Q"height"Q"depth"Q} _size;  // offset 16, size 24
  {?="width"Q"height"Q"depth"Q} _currentSampleCount;  // offset 40, size 24
  @"MTLRasterizationRateSampleArrayInternal" _horizontal;  // offset 64, size 8
  @"MTLRasterizationRateSampleArrayInternal" _vertical;  // offset 72, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (void)setSampleCount:(?)a0;
  - (id)formattedDescription:(unsigned long long)a0;
  - (?)sampleCount;
  - (id)horizontal;
  - (float *)horizontalSampleStorage;
  - (id)initWithSampleCount:(?)a0;
  - (float *)verticalSampleStorage;
  - (id)initWithSampleCount:(?)a0 horizontal:(const float *)a1 vertical:(const float *)a2;
  - (?)maxSampleCount;
  - (id)vertical;
@end

@interface MTLRasterizationRateMapDescriptor : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)layerAtIndex:(unsigned long long)a0;
  - (void)setLayer:(id)a0 atIndex:(unsigned long long)a1;
  + (id)allocWithZone:(_NSZone *)a0;
  + (id)rasterizationRateMapDescriptorWithScreenSize:(?)a0 layer:(id)a1;
  + (id)rasterizationRateMapDescriptorWithScreenSize:(?)a0 layerCount:(unsigned long long)a1 layers:(const id *)a2;
  + (id)rasterizationRateMapDescriptorWithScreenSize:(?)a0;
@end

@interface MTLRasterizationRateMapDescriptorInternal : MTLRasterizationRateMapDescriptor {
  {?="width"Q"height"Q"depth"Q} _screenSize;  // offset 8, size 24
  @"NSString" _label;  // offset 32, size 8
  {vector<MTLRasterizationRateLayerDescriptor *, std::allocator<MTLRasterizationRateLayerDescriptor *>>="__begin_"^@"__end_"^@"__end_cap_"{__compressed_pair<MTLRasterizationRateLayerDescriptor **, std::allocator<MTLRasterizationRateLayerDescriptor *>>="__value_"^@}} _layers;  // offset 40, size 24
  @"MTLRasterizationRateLayerArrayInternal" _layerAccessor;  // offset 64, size 8
  c _skipSampleValidationAndInterpolation;  // offset 72, size 1
  c _skipSampleValidationAndApplySampleAtTileGranularity;  // offset 73, size 1
  f _minFactor;  // offset 76, size 4
  Q _mutability;  // offset 80, size 8
}
  - (oneway void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (void).cxx_destruct;
  - (id).cxx_construct;
  - (id)formattedDescription:(unsigned long long)a0;
  - (id)label;
  - (unsigned long long)layerCount;
  - (const id *)layerPointer:(unsigned long long *)a0;
  - (float)minFactor;
  - (unsigned long long)mutability;
  - (?)screenSize;
  - (void)setLabel:(id)a0;
  - (id)layers;
  - (id)initWithScreenSize:(?)a0;
  - (id)layerAtIndex:(unsigned long long)a0;
  - (void)setLayer:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setMinFactor:(float)a0;
  - (void)setMutability:(unsigned long long)a0;
  - (void)setScreenSize:(?)a0;
  - (void)setSkipSampleValidationAndApplySampleAtTileGranularity:(char)a0;
  - (void)setSkipSampleValidationAndInterpolation:(char)a0;
  - (char)skipSampleValidationAndApplySampleAtTileGranularity;
  - (char)skipSampleValidationAndInterpolation;
@end

@interface MTLRasterizationRateSampleArray : NSObject {
}
@end

@interface MTLRasterizationRateSampleArrayInternal : MTLRasterizationRateSampleArray {
  ^f _data;  // offset 8, size 8
  Q _count;  // offset 16, size 8
}
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
  - (void)setObject:(id)a0 atIndexedSubscript:(unsigned long long)a1;
  - (float *)__getRawArray:(unsigned long long *)a0;
  - (id)initWithData:(float *)a0 numElements:(unsigned long long)a1;
@end

@interface MTLRenderPassAttachmentDescriptor : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
@end

@interface MTLRenderPassColorAttachmentDescriptor : MTLRenderPassAttachmentDescriptor {
}
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLRenderPassColorAttachmentDescriptorArray : NSObject {
}
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
  - (void)setObject:(id)a0 atIndexedSubscript:(unsigned long long)a1;
  - (id)_descriptorAtIndex:(unsigned long long)a0;
  + (id)alloc;
@end

@interface MTLRenderPassColorAttachmentDescriptorArrayInternal : MTLRenderPassColorAttachmentDescriptorArray {
  [8@"MTLRenderPassColorAttachmentDescriptorInternal"] _color_descriptors;  // offset 8, size 64
  @"MTLRenderPassDepthAttachmentDescriptorInternal" _depth_descriptor;  // offset 72, size 8
  @"MTLRenderPassStencilAttachmentDescriptorInternal" _stencil_descriptor;  // offset 80, size 8
}
  - (void)dealloc;
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
  - (void)setObject:(id)a0 atIndexedSubscript:(unsigned long long)a1;
  - (id)_descriptorAtIndex:(unsigned long long)a0;
@end

@interface MTLRenderPassColorAttachmentDescriptorInternal : MTLRenderPassColorAttachmentDescriptor {
  {MTLRenderPassAttachmentDescriptorPrivate="texture"@"<MTLTextureImplementation>""level"Q"slice"Q"depthPlane"Q"loadAction"Q"storeAction"Q"storeActionOptions"Q"clearColor"{?="red"d"green"d"blue"d"alpha"d}"clearDepth"d"clearStencil"I"stencilResolveFilter"Q"resolveTexture"@"<MTLTextureImplementation>""resolveLevel"Q"resolveSlice"Q"resolveDepthPlane"Q"resolveFilter"Q"width"Q"height"Q"yInvert"c} _private;  // offset 8, size 176
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (id)texture;
  - (void)setStoreAction:(unsigned long long)a0;
  - (const MTLRenderPassAttachmentDescriptorPrivate *)_descriptorPrivate;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)level;
  - (unsigned long long)loadAction;
  - (id)resolveTexture;
  - (void)setClearColor:(?)a0;
  - (void)setLoadAction:(unsigned long long)a0;
  - (void)setResolveTexture:(id)a0;
  - (void)setStoreActionOptions:(unsigned long long)a0;
  - (void)setTexture:(id)a0;
  - (unsigned long long)slice;
  - (unsigned long long)storeAction;
  - (?)clearColor;
  - (void)setLevel:(unsigned long long)a0;
  - (char)yInvert;
  - (unsigned long long)depthPlane;
  - (unsigned long long)resolveDepthPlane;
  - (unsigned long long)resolveLevel;
  - (unsigned long long)resolveSlice;
  - (void)setDepthPlane:(unsigned long long)a0;
  - (void)setResolveDepthPlane:(unsigned long long)a0;
  - (void)setResolveLevel:(unsigned long long)a0;
  - (void)setResolveSlice:(unsigned long long)a0;
  - (void)setSlice:(unsigned long long)a0;
  - (void)setYInvert:(char)a0;
  - (unsigned long long)storeActionOptions;
  + (id)attachmentDescriptor;
@end

@interface MTLRenderPassDepthAttachmentDescriptor : MTLRenderPassAttachmentDescriptor {
}
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLRenderPassDepthAttachmentDescriptorInternal : MTLRenderPassDepthAttachmentDescriptor {
  {MTLRenderPassAttachmentDescriptorPrivate="texture"@"<MTLTextureImplementation>""level"Q"slice"Q"depthPlane"Q"loadAction"Q"storeAction"Q"storeActionOptions"Q"clearColor"{?="red"d"green"d"blue"d"alpha"d}"clearDepth"d"clearStencil"I"stencilResolveFilter"Q"resolveTexture"@"<MTLTextureImplementation>""resolveLevel"Q"resolveSlice"Q"resolveDepthPlane"Q"resolveFilter"Q"width"Q"height"Q"yInvert"c} _private;  // offset 8, size 176
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (id)texture;
  - (void)setStoreAction:(unsigned long long)a0;
  - (const MTLRenderPassAttachmentDescriptorPrivate *)_descriptorPrivate;
  - (double)clearDepth;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)level;
  - (unsigned long long)loadAction;
  - (id)resolveTexture;
  - (void)setClearDepth:(double)a0;
  - (void)setLoadAction:(unsigned long long)a0;
  - (void)setResolveTexture:(id)a0;
  - (void)setStoreActionOptions:(unsigned long long)a0;
  - (void)setTexture:(id)a0;
  - (unsigned long long)slice;
  - (unsigned long long)storeAction;
  - (void)setLevel:(unsigned long long)a0;
  - (char)yInvert;
  - (unsigned long long)depthPlane;
  - (unsigned long long)depthResolveFilter;
  - (unsigned long long)resolveDepthPlane;
  - (unsigned long long)resolveLevel;
  - (unsigned long long)resolveSlice;
  - (void)setDepthPlane:(unsigned long long)a0;
  - (void)setDepthResolveFilter:(unsigned long long)a0;
  - (void)setResolveDepthPlane:(unsigned long long)a0;
  - (void)setResolveLevel:(unsigned long long)a0;
  - (void)setResolveSlice:(unsigned long long)a0;
  - (void)setSlice:(unsigned long long)a0;
  - (void)setYInvert:(char)a0;
  - (unsigned long long)storeActionOptions;
  + (id)attachmentDescriptor;
@end

@interface MTLRenderPassDescriptor : NSObject {
  Q _imageblockSampleLength;  // offset 8, size 8
  Q _threadgroupMemoryLength;  // offset 16, size 8
  Q _tileWidth;  // offset 24, size 8
  Q _tileHeight;  // offset 32, size 8
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)imageblockSampleLength;
  - (unsigned long long)threadgroupMemoryLength;
  - (unsigned long long)tileHeight;
  - (unsigned long long)tileWidth;
  - (unsigned long long)getSamplePositions:(? *)a0 count:(unsigned long long)a1;
  - (void)setImageblockSampleLength:(unsigned long long)a0;
  - (void)setSamplePositions:(const ? *)a0 count:(unsigned long long)a1;
  - (void)setThreadgroupMemoryLength:(unsigned long long)a0;
  - (void)setTileHeight:(unsigned long long)a0;
  - (void)setTileWidth:(unsigned long long)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
  + (id)renderPassDescriptor;
@end

@interface MTLRenderPassDescriptorInternal : MTLRenderPassDescriptor {
  {MTLRenderPassDescriptorPrivate="attachments"@"MTLRenderPassColorAttachmentDescriptorArrayInternal""visibilityResultBuffer"@"<MTLBuffer>""renderTargetWidth"Q"renderTargetHeight"Q"defaultColorSampleCount"Q"fineGrainedBackgroundVisibilityEnabled"c"skipEmptyTilesOnClearEnabled"c"ditherEnabled"c"openGLModeEnabled"c"renderTargetArrayLength"Q"tileWidth"Q"tileHeight"Q""(?="defaultSampleCount"Q"defaultRasterSampleCount"Q)"imageBlockSampleLength"Q"threadgroupMemoryLength"Q"customSamplePositions"[8{?="x"f"y"f}]"numCustomSamplePositions"Q"rasterizationRateMap"@"<MTLRasterizationRateMap>""sampleBufferAttachments"@"MTLRenderPassSampleBufferAttachmentDescriptorArrayInternal""pointCoordYFlipEnabled"c"binaryArchives"@"NSArray"} _private;  // offset 40, size 200
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (id)depthAttachment;
  - (const MTLRenderPassDescriptorPrivate *)_descriptorPrivate;
  - (id)binaryArchives;
  - (id)colorAttachments;
  - (unsigned long long)defaultColorSampleCount;
  - (unsigned long long)defaultRasterSampleCount;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)imageblockSampleLength;
  - (char)openGLModeEnabled;
  - (id)rasterizationRateMap;
  - (unsigned long long)renderTargetArrayLength;
  - (unsigned long long)renderTargetHeight;
  - (unsigned long long)renderTargetWidth;
  - (id)sampleBufferAttachments;
  - (void)setBinaryArchives:(id)a0;
  - (void)setRasterizationRateMap:(id)a0;
  - (void)setVisibilityResultBuffer:(id)a0;
  - (id)stencilAttachment;
  - (unsigned long long)threadgroupMemoryLength;
  - (unsigned long long)tileHeight;
  - (unsigned long long)tileWidth;
  - (char)validate:(id)a0 width:(unsigned long long *)a1 height:(unsigned long long *)a2;
  - (id)visibilityResultBuffer;
  - (void)setFineGrainedBackgroundVisibilityEnabled:(char)a0;
  - (void)setRenderTargetHeight:(unsigned long long)a0;
  - (void)setRenderTargetWidth:(unsigned long long)a0;
  - (char)ditherEnabled;
  - (char)fineGrainedBackgroundVisibilityEnabled;
  - (unsigned long long)getSamplePositions:(? *)a0 count:(unsigned long long)a1;
  - (char)pointCoordYFlipEnabled;
  - (void)setDefaultColorSampleCount:(unsigned long long)a0;
  - (void)setDefaultRasterSampleCount:(unsigned long long)a0;
  - (void)setDepthAttachment:(id)a0;
  - (void)setDitherEnabled:(char)a0;
  - (void)setImageblockSampleLength:(unsigned long long)a0;
  - (void)setOpenGLModeEnabled:(char)a0;
  - (void)setPointCoordYFlipEnabled:(char)a0;
  - (void)setRenderTargetArrayLength:(unsigned long long)a0;
  - (void)setSamplePositions:(const ? *)a0 count:(unsigned long long)a1;
  - (void)setSkipEmptyTilesOnClearEnabled:(char)a0;
  - (void)setStencilAttachment:(id)a0;
  - (void)setThreadgroupMemoryLength:(unsigned long long)a0;
  - (void)setTileHeight:(unsigned long long)a0;
  - (void)setTileWidth:(unsigned long long)a0;
  - (char)skipEmptyTilesOnClearEnabled;
  + (id)renderPassDescriptor;
@end

@interface MTLRenderPassSampleBufferAttachmentDescriptor : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLRenderPassSampleBufferAttachmentDescriptorArray : NSObject {
}
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
  - (void)setObject:(id)a0 atIndexedSubscript:(unsigned long long)a1;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLRenderPassSampleBufferAttachmentDescriptorArrayInternal : MTLRenderPassSampleBufferAttachmentDescriptorArray {
  [4@"MTLRenderPassSampleBufferAttachmentDescriptorInternal"] _sampleDescriptors;  // offset 8, size 32
}
  - (void)dealloc;
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
  - (void)setObject:(id)a0 atIndexedSubscript:(unsigned long long)a1;
  - (id)_descriptorAtIndex:(unsigned long long)a0;
@end

@interface MTLRenderPassSampleBufferAttachmentDescriptorInternal : MTLRenderPassSampleBufferAttachmentDescriptor {
  {MTLRenderPassSampleBufferAttachmentDescriptorPrivate="sampleBuffer"@"<MTLCounterSampleBuffer>""startOfVertexSampleIndex"Q"endOfVertexSampleIndex"Q"startOfFragmentSampleIndex"Q"endOfFragmentSampleIndex"Q} _private;  // offset 8, size 40
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (const MTLRenderPassSampleBufferAttachmentDescriptorPrivate *)_descriptorPrivate;
  - (unsigned long long)endOfFragmentSampleIndex;
  - (unsigned long long)endOfVertexSampleIndex;
  - (id)sampleBuffer;
  - (void)setSampleBuffer:(id)a0;
  - (unsigned long long)startOfFragmentSampleIndex;
  - (unsigned long long)startOfVertexSampleIndex;
  - (void)setEndOfFragmentSampleIndex:(unsigned long long)a0;
  - (void)setEndOfVertexSampleIndex:(unsigned long long)a0;
  - (void)setStartOfFragmentSampleIndex:(unsigned long long)a0;
  - (void)setStartOfVertexSampleIndex:(unsigned long long)a0;
@end

@interface MTLRenderPassStencilAttachmentDescriptor : MTLRenderPassAttachmentDescriptor {
}
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLRenderPassStencilAttachmentDescriptorInternal : MTLRenderPassStencilAttachmentDescriptor {
  {MTLRenderPassAttachmentDescriptorPrivate="texture"@"<MTLTextureImplementation>""level"Q"slice"Q"depthPlane"Q"loadAction"Q"storeAction"Q"storeActionOptions"Q"clearColor"{?="red"d"green"d"blue"d"alpha"d}"clearDepth"d"clearStencil"I"stencilResolveFilter"Q"resolveTexture"@"<MTLTextureImplementation>""resolveLevel"Q"resolveSlice"Q"resolveDepthPlane"Q"resolveFilter"Q"width"Q"height"Q"yInvert"c} _private;  // offset 8, size 176
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (id)texture;
  - (void)setStoreAction:(unsigned long long)a0;
  - (const MTLRenderPassAttachmentDescriptorPrivate *)_descriptorPrivate;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)level;
  - (unsigned long long)loadAction;
  - (id)resolveTexture;
  - (void)setClearStencil:(unsigned int)a0;
  - (void)setLoadAction:(unsigned long long)a0;
  - (void)setResolveTexture:(id)a0;
  - (void)setStoreActionOptions:(unsigned long long)a0;
  - (void)setTexture:(id)a0;
  - (unsigned long long)slice;
  - (unsigned long long)stencilResolveFilter;
  - (unsigned long long)storeAction;
  - (void)setLevel:(unsigned long long)a0;
  - (char)yInvert;
  - (unsigned int)clearStencil;
  - (unsigned long long)depthPlane;
  - (unsigned long long)resolveDepthPlane;
  - (unsigned long long)resolveLevel;
  - (unsigned long long)resolveSlice;
  - (void)setDepthPlane:(unsigned long long)a0;
  - (void)setResolveDepthPlane:(unsigned long long)a0;
  - (void)setResolveLevel:(unsigned long long)a0;
  - (void)setResolveSlice:(unsigned long long)a0;
  - (void)setSlice:(unsigned long long)a0;
  - (void)setStencilResolveFilter:(unsigned long long)a0;
  - (void)setYInvert:(char)a0;
  - (unsigned long long)storeActionOptions;
  + (id)attachmentDescriptor;
@end

@interface MTLRenderPipelineColorAttachmentDescriptor : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLRenderPipelineColorAttachmentDescriptorArray : NSObject {
}
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
  - (void)setObject:(id)a0 atIndexedSubscript:(unsigned long long)a1;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLRenderPipelineColorAttachmentDescriptorArrayInternal : MTLRenderPipelineColorAttachmentDescriptorArray {
  [8@"MTLRenderPipelineColorAttachmentDescriptorInternal"] _descriptors;  // offset 8, size 64
}
  - (void)dealloc;
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
  - (void)setObject:(id)a0 atIndexedSubscript:(unsigned long long)a1;
  - (id)_descriptorAtIndex:(unsigned long long)a0;
@end

@interface MTLRenderPipelineColorAttachmentDescriptorInternal : MTLRenderPipelineColorAttachmentDescriptor {
  {MTLRenderPipelineAttachmentDescriptorPrivate=""(?=""{?="blendingEnabled"b1"rgbBlendOperation"b3"alphaBlendOperation"b3"sourceRGBBlendFactor"b5"sourceAlphaBlendFactor"b5"destinationRGBBlendFactor"b5"destinationAlphaBlendFactor"b5"writeMask"b4"logicOpEnabled"b1"logicOp"b4"pixelFormat"b28}""{?="bits"Q})} _private;  // offset 8, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (void)setPixelFormat:(unsigned long long)a0;
  - (const MTLRenderPipelineAttachmentDescriptorPrivate *)_descriptorPrivate;
  - (id)formattedDescription:(unsigned long long)a0;
  - (char)isBlendingEnabled;
  - (unsigned long long)pixelFormat;
  - (void)setWriteMask:(unsigned long long)a0;
  - (unsigned long long)writeMask;
  - (void)setDestinationAlphaBlendFactor:(unsigned long long)a0;
  - (void)setBlendingEnabled:(char)a0;
  - (void)setDestinationRGBBlendFactor:(unsigned long long)a0;
  - (unsigned long long)alphaBlendOperation;
  - (unsigned long long)destinationAlphaBlendFactor;
  - (unsigned long long)destinationRGBBlendFactor;
  - (unsigned long long)rgbBlendOperation;
  - (void)setAlphaBlendOperation:(unsigned long long)a0;
  - (void)setRgbBlendOperation:(unsigned long long)a0;
  - (void)setSourceAlphaBlendFactor:(unsigned long long)a0;
  - (void)setSourceRGBBlendFactor:(unsigned long long)a0;
  - (unsigned long long)sourceAlphaBlendFactor;
  - (unsigned long long)sourceRGBBlendFactor;
@end

@interface MTLRenderPipelineDescriptor : NSObject {
  c _supportAddingVertexBinaryFunctions;  // offset 8, size 1
  c _supportAddingFragmentBinaryFunctions;  // offset 9, size 1
  @"NSArray" _vertexPreloadedLibraries;  // offset 16, size 8
  @"NSArray" _fragmentPreloadedLibraries;  // offset 24, size 8
  Q _maxVertexCallStackDepth;  // offset 32, size 8
  Q _maxFragmentCallStackDepth;  // offset 40, size 8
}
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLRenderPipelineDescriptorInternal : MTLRenderPipelineDescriptor {
  {MTLRenderPipelineDescriptorPrivate="attachments"@"MTLRenderPipelineColorAttachmentDescriptorArrayInternal""rtBlendDescHash"[8Q]"depthAttachmentPixelFormat"Q"stencilAttachmentPixelFormat"Q"tessellationPartitionMode"Q"maxTessellationFactor"Q"tessellationFactorScaleEnabled"c"tessellationFactorFormat"Q"tessellationControlPointIndexType"Q"tessellationFactorStepFunction"Q"tessellationOutputWindingOrder"Q"postVertexDumpBufferIndex"Q"supportIndirectCommandBuffers"c"shaderValidation"q"shaderValidationState"q"textureWriteRoundingMode"q""(?="sampleCount"Q"rasterSampleCount"Q)"sampleMask"Q""(?="sampleCoverageHash"I"sampleCoverage"f)"paddingToRemove"Q"colorSampleCount"Q""(?="miscHash"[2I]""{?="alphaToCoverageEnabled"b1"alphaToOneEnabled"b1"rasterizationEnabled"b1"inputPrimitiveTopology"b2"private0"b1"depthStencilWriteDisabled"b1"openGLMode"b1"sampleCoverageInvert"b1"private4"b1"vertexAmplificationMode"b1"twoSideEnabled"b1"pointSizeOutputVS"b1"pointCoordLowerLeft"b1"pointSmoothEnabled"b1"clipDistanceEnableMask"b8"alphaTestFunc"b3"alphaTestEnabled"b1"logicOp"b4"logicOpEnabled"b1"forceResourceIndex"b1"forceSoftwareVertexFetch"b1"objectThreadgroupSizeIsMultipleOfThreadExecutionWidth"b1"meshThreadgroupSizeIsMultipleOfThreadExecutionWidth"b1"internalPipeline"b1})"vertexDepthCompareClampMask"I"fragmentDepthCompareClampMask"I"resourceIndex"Q"label"@"NSString""vertexFunction"@"<MTLFunction>""fragmentFunction"@"<MTLFunction>""vertexDescriptor"@"MTLVertexDescriptorInternal""objectFunction"@"<MTLFunction>""meshFunction"@"<MTLFunction>""objectThreadsPerThreadgroup_DO_NOT_USE_WILL_BE_REMOVED"{?="width"Q"height"Q"depth"Q}"meshThreadsPerThreadgroup_DO_NOT_USE_WILL_BE_REMOVED"{?="width"Q"height"Q"depth"Q}"maxPipelineChildren"{?="width"Q"height"Q"depth"Q}"pipelineMemoryLength"Q"objectBuffers"@"MTLPipelineBufferDescriptorArrayInternal""meshBuffers"@"MTLPipelineBufferDescriptorArrayInternal""maxTotalThreadsPerObjectThreadgroup"Q"maxTotalThreadsPerMeshThreadgroup"Q"vertexBuffers"@"MTLPipelineBufferDescriptorArrayInternal""fragmentBuffers"@"MTLPipelineBufferDescriptorArrayInternal""driverCompilerOptions"@"NSDictionary""gpuCompilerSPIOptions"@"NSDictionary""pipelineLibrary"@"<MTLPipelineLibrary>""pad0"^v"pad1"^v"pluginData"@"NSDictionary""needsCustomBorderColorSamplers"c"maxVertexAmplificationCount"I"binaryArchives"@"NSArray""compilerTimeoutInSeconds"Q"vertexLinkedFunctions"@"MTLLinkedFunctions""fragmentLinkedFunctions"@"MTLLinkedFunctions""objectLinkedFunctions"@"MTLLinkedFunctions""meshLinkedFunctions"@"MTLLinkedFunctions""vertexPreloadedLibraries"@"NSArray""fragmentPreloadedLibraries"@"NSArray""objectPreloadedLibraries"@"NSArray""meshPreloadedLibraries"@"NSArray""maxVertexStackCallDepth"Q"maxFragmentStackCallDepth"Q"supportAddingVertexBinaryFunctions"c"supportAddingFragmentBinaryFunctions"c"maxMeshStackCallDepth"Q"maxObjectStackCallDepth"Q"supportAddingMeshBinaryFunctions"c"supportAddingObjectBinaryFunctions"c"profileControl"@"MTLProfileControl""explicitVisibilityGroupID"I"maxAccelerationStructureTraversalDepth"Q} _private;  // offset 48, size 632
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (id)pipelineLibrary;
  - (void)setSampleCount:(unsigned long long)a0;
  - (const MTLRenderPipelineDescriptorPrivate *)_descriptorPrivate;
  - (id)binaryArchives;
  - (id)colorAttachments;
  - (unsigned long long)colorSampleCount;
  - (unsigned int)explicitVisibilityGroupID;
  - (id)formattedDescription:(unsigned long long)a0;
  - (id)fragmentFunction;
  - (id)fragmentLinkedFunctions;
  - (id)fragmentPreloadedLibraries;
  - (id)gpuCompilerSPIOptions;
  - (unsigned long long)inputPrimitiveTopology;
  - (char)isAlphaTestEnabled;
  - (char)isAlphaToCoverageEnabled;
  - (char)isAlphaToOneEnabled;
  - (char)isRasterizationEnabled;
  - (id)label;
  - (unsigned long long)maxAccelerationStructureTraversalDepth;
  - (unsigned long long)maxFragmentCallStackDepth;
  - (unsigned long long)maxMeshCallStackDepth;
  - (unsigned long long)maxObjectCallStackDepth;
  - (unsigned long long)maxTessellationFactor;
  - (unsigned long long)maxTotalThreadsPerMeshThreadgroup;
  - (unsigned long long)maxTotalThreadsPerObjectThreadgroup;
  - (unsigned long long)maxVertexAmplificationCount;
  - (unsigned long long)maxVertexCallStackDepth;
  - (id)meshFunction;
  - (id)meshLinkedFunctions;
  - (id)meshPreloadedLibraries;
  - (char)meshThreadgroupSizeIsMultipleOfThreadExecutionWidth;
  - (?)meshThreadsPerThreadgroup;
  - (id)newSerializedVertexDataWithFlags:(unsigned long long)a0 options:(unsigned long long)a1 error:(id *)a2;
  - (id)objectFunction;
  - (id)objectLinkedFunctions;
  - (id)objectPreloadedLibraries;
  - (char)objectThreadgroupSizeIsMultipleOfThreadExecutionWidth;
  - (?)objectThreadsPerThreadgroup;
  - (char)openGLModeEnabled;
  - (id)pluginData;
  - (unsigned long long)rasterSampleCount;
  - (void)reset;
  - (unsigned long long)resourceIndex;
  - (unsigned long long)sampleCount;
  - (void)setBinaryArchives:(id)a0;
  - (void)setDepthAttachmentPixelFormat:(unsigned long long)a0;
  - (void)setForceResourceIndex:(char)a0;
  - (void)setForceSoftwareVertexFetch:(bool)a0;
  - (void)setFragmentFunction:(id)a0;
  - (void)setFragmentLinkedFunctions:(id)a0;
  - (void)setFragmentPreloadedLibraries:(id)a0;
  - (void)setGpuCompilerSPIOptions:(id)a0;
  - (void)setLabel:(id)a0;
  - (void)setMeshFunction:(id)a0;
  - (void)setMeshLinkedFunctions:(id)a0;
  - (void)setMeshPreloadedLibraries:(id)a0;
  - (void)setObjectFunction:(id)a0;
  - (void)setObjectLinkedFunctions:(id)a0;
  - (void)setObjectPreloadedLibraries:(id)a0;
  - (void)setPipelineLibrary:(id)a0;
  - (void)setPluginData:(id)a0;
  - (void)setRasterizationEnabled:(char)a0;
  - (void)setResourceIndex:(unsigned long long)a0;
  - (void)setSupportIndirectCommandBuffers:(char)a0;
  - (void)setVertexFunction:(id)a0;
  - (void)setVertexLinkedFunctions:(id)a0;
  - (void)setVertexPreloadedLibraries:(id)a0;
  - (long long)shaderValidation;
  - (long long)shaderValidationState;
  - (char)supportAddingFragmentBinaryFunctions;
  - (char)supportAddingMeshBinaryFunctions;
  - (char)supportAddingObjectBinaryFunctions;
  - (char)supportAddingVertexBinaryFunctions;
  - (char)supportIndirectCommandBuffers;
  - (unsigned long long)tessellationControlPointIndexType;
  - (unsigned long long)tessellationFactorFormat;
  - (unsigned long long)tessellationFactorStepFunction;
  - (long long)textureWriteRoundingMode;
  - (id)vertexBuffers;
  - (id)vertexFunction;
  - (id)vertexLinkedFunctions;
  - (id)vertexPreloadedLibraries;
  - (void)setVertexDescriptor:(id)a0;
  - (id)vertexDescriptor;
  - (void)setObjectThreadsPerThreadgroup:(?)a0;
  - (id)fragmentBuffers;
  - (void)setMaxVertexAmplificationCount:(unsigned long long)a0;
  - (void)setVertexDepthCompareClampMask:(unsigned int)a0;
  - (unsigned long long)alphaTestFunction;
  - (void)attachVertexDescriptor:(id)a0;
  - (unsigned char)clipDistanceEnableMask;
  - (unsigned long long)compilerTimeoutInSeconds;
  - (unsigned long long)depthAttachmentPixelFormat;
  - (id)driverCompilerOptions;
  - (char)forceResourceIndex;
  - (bool)forceSoftwareVertexFetch;
  - (unsigned int)fragmentDepthCompareClampMask;
  - (id)insertFragmentLibraries;
  - (id)insertMeshLibraries;
  - (id)insertObjectLibraries;
  - (id)insertVertexLibraries;
  - (char)isDepthStencilWriteDisabled;
  - (char)isLogicOperationEnabled;
  - (char)isPointCoordLowerLeft;
  - (char)isPointSizeOutputVS;
  - (char)isPointSmoothEnabled;
  - (char)isTessellationFactorScaleEnabled;
  - (char)isTwoSideEnabled;
  - (unsigned long long)logicOperation;
  - (?)maxPipelineChildren;
  - (id)meshBuffers;
  - (char)needsCustomBorderColorSamplers;
  - (id)newPipelineScript;
  - (id)newSerializedFragmentDataWithFlags:(unsigned long long)a0 options:(unsigned long long)a1;
  - (id)newSerializedMeshDataWithFlags:(unsigned long long)a0 options:(unsigned long long)a1 error:(id *)a2;
  - (id)newSerializedObjectDataWithFlags:(unsigned long long)a0 options:(unsigned long long)a1 error:(id *)a2;
  - (id)newSerializedVertexDataWithFlags:(unsigned long long)a0 error:(id *)a1;
  - (id)objectBuffers;
  - (unsigned long long)pipelineMemoryLength;
  - (unsigned long long)postVertexDumpBufferIndex;
  - (id)profileControl;
  - (float)sampleCoverage;
  - (char)sampleCoverageInvert;
  - (unsigned long long)sampleMask;
  - (id)serializeFragmentData;
  - (void)setAlphaTestEnabled:(char)a0;
  - (void)setAlphaTestFunction:(unsigned long long)a0;
  - (void)setAlphaToCoverageEnabled:(char)a0;
  - (void)setAlphaToOneEnabled:(char)a0;
  - (void)setClipDistanceEnableMask:(unsigned char)a0;
  - (void)setColorSampleCount:(unsigned long long)a0;
  - (void)setCompilerTimeoutInSeconds:(unsigned long long)a0;
  - (void)setDepthStencilWriteDisabled:(char)a0;
  - (void)setDriverCompilerOptions:(id)a0;
  - (void)setExplicitVisibilityGroupID:(unsigned int)a0;
  - (void)setFragmentDepthCompareClampMask:(unsigned int)a0;
  - (void)setInputPrimitiveTopology:(unsigned long long)a0;
  - (void)setInsertFragmentLibraries:(id)a0;
  - (void)setInsertMeshLibraries:(id)a0;
  - (void)setInsertObjectLibraries:(id)a0;
  - (void)setInsertVertexLibraries:(id)a0;
  - (void)setLogicOperation:(unsigned long long)a0;
  - (void)setLogicOperationEnabled:(char)a0;
  - (void)setMaxAccelerationStructureTraversalDepth:(unsigned long long)a0;
  - (void)setMaxFragmentCallStackDepth:(unsigned long long)a0;
  - (void)setMaxMeshCallStackDepth:(unsigned long long)a0;
  - (void)setMaxObjectCallStackDepth:(unsigned long long)a0;
  - (void)setMaxPipelineChildren:(?)a0;
  - (void)setMaxTessellationFactor:(unsigned long long)a0;
  - (void)setMaxTotalThreadsPerMeshThreadgroup:(unsigned long long)a0;
  - (void)setMaxTotalThreadsPerObjectThreadgroup:(unsigned long long)a0;
  - (void)setMaxVertexCallStackDepth:(unsigned long long)a0;
  - (void)setMeshThreadgroupSizeIsMultipleOfThreadExecutionWidth:(char)a0;
  - (void)setMeshThreadsPerThreadgroup:(?)a0;
  - (void)setNeedsCustomBorderColorSamplers:(char)a0;
  - (void)setObjectThreadgroupSizeIsMultipleOfThreadExecutionWidth:(char)a0;
  - (void)setOpenGLModeEnabled:(char)a0;
  - (void)setPipelineMemoryLength:(unsigned long long)a0;
  - (void)setPointCoordLowerLeft:(char)a0;
  - (void)setPointSizeOutputVS:(char)a0;
  - (void)setPointSmoothEnabled:(char)a0;
  - (void)setPostVertexDumpBufferIndex:(unsigned long long)a0;
  - (void)setProfileControl:(id)a0;
  - (void)setRasterSampleCount:(unsigned long long)a0;
  - (void)setSampleCoverage:(float)a0;
  - (void)setSampleCoverageInvert:(char)a0;
  - (void)setSampleMask:(unsigned long long)a0;
  - (void)setShaderValidation:(long long)a0;
  - (void)setShaderValidationState:(long long)a0;
  - (void)setStencilAttachmentPixelFormat:(unsigned long long)a0;
  - (void)setSupportAddingFragmentBinaryFunctions:(char)a0;
  - (void)setSupportAddingMeshBinaryFunctions:(char)a0;
  - (void)setSupportAddingObjectBinaryFunctions:(char)a0;
  - (void)setSupportAddingVertexBinaryFunctions:(char)a0;
  - (void)setTessellationControlPointIndexType:(unsigned long long)a0;
  - (void)setTessellationFactorFormat:(unsigned long long)a0;
  - (void)setTessellationFactorScaleEnabled:(char)a0;
  - (void)setTessellationFactorStepFunction:(unsigned long long)a0;
  - (void)setTessellationOutputWindingOrder:(unsigned long long)a0;
  - (void)setTessellationPartitionMode:(unsigned long long)a0;
  - (void)setTextureWriteRoundingMode:(long long)a0;
  - (void)setTwoSideEnabled:(char)a0;
  - (void)setVertexAmplificationMode:(unsigned long long)a0;
  - (unsigned long long)stencilAttachmentPixelFormat;
  - (unsigned long long)tessellationOutputWindingOrder;
  - (unsigned long long)tessellationPartitionMode;
  - (void)validateWithDevice:(id)a0;
  - (char)validateWithDevice:(id)a0 error:(id *)a1;
  - (unsigned long long)vertexAmplificationMode;
  - (unsigned int)vertexDepthCompareClampMask;
@end

@interface MTLRenderPipelineFunctionsDescriptor : NSObject {
  @"NSArray" _vertexAdditionalBinaryFunctions;  // offset 8, size 8
  @"NSArray" _fragmentAdditionalBinaryFunctions;  // offset 16, size 8
  @"NSArray" _tileAdditionalBinaryFunctions;  // offset 24, size 8
  @"NSArray" _objectAdditionalBinaryFunctions;  // offset 32, size 8
  @"NSArray" _meshAdditionalBinaryFunctions;  // offset 40, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (id)objectAdditionalBinaryFunctions;
  - (id)vertexAdditionalBinaryFunctions;
  - (id)fragmentAdditionalBinaryFunctions;
  - (id)meshAdditionalBinaryFunctions;
  - (void)setFragmentAdditionalBinaryFunctions:(id)a0;
  - (void)setMeshAdditionalBinaryFunctions:(id)a0;
  - (void)setObjectAdditionalBinaryFunctions:(id)a0;
  - (void)setTileAdditionalBinaryFunctions:(id)a0;
  - (void)setVertexAdditionalBinaryFunctions:(id)a0;
  - (id)tileAdditionalBinaryFunctions;
@end

@interface MTLRenderPipelineReflection : NSObject {
}
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLRenderPipelineReflectionInternal : MTLRenderPipelineReflection {
  {?="fragmentUsesDiscard"b1"fragmentWritesSampleMask"b1"fragmentWritesDepth"b1"vertexRegisterSpill"b1"fragmentRegisterSpill"b1"fragmentReadsFramebufferValues"b1"fragmentPunchThrough"b1"vertexWritesPointSize"b1"private2"b1"vertexThreadInvariantRegisterSpill"b1"fragmentThreadInvariantRegisterSpill"b1"reserved"b53} _flags;  // offset 8, size 8
  @"NSArray" _vertexBuiltInArguments;  // offset 16, size 8
  Q _postVertexDumpStride;  // offset 24, size 8
  @"NSArray" _postVertexDumpOutputs;  // offset 32, size 8
  @"NSArray" _vertexArguments;  // offset 40, size 8
  @"NSArray" _fragmentArguments;  // offset 48, size 8
  @"NSArray" _tileArguments;  // offset 56, size 8
  @"NSArray" _tileBuiltInArguments;  // offset 64, size 8
  @"<MTLBinding>" _imageBlockDataReturn;  // offset 72, size 8
  @"NSDictionary" _performanceStatistics;  // offset 80, size 8
  I _traceBufferIndex;  // offset 88, size 4
  @"NSData" _vertexPluginReturnData;  // offset 96, size 8
  @"NSData" _fragmentPluginReturnData;  // offset 104, size 8
  @"NSArray" _constantSamplerUniqueIdentifiers;  // offset 112, size 8
  @"NSArray" _constantSamplerDescriptors;  // offset 120, size 8
  @"NSDictionary" _vertexResourceBindingIndexRemappingTable;  // offset 128, size 8
  @"NSDictionary" _fragmentResourceBindingIndexRemappingTable;  // offset 136, size 8
  @"NSDictionary" _objectResourceBindingIndexRemappingTable;  // offset 144, size 8
  @"NSDictionary" _meshResourceBindingIndexRemappingTable;  // offset 152, size 8
  @"NSArray" _objectArguments;  // offset 160, size 8
  @"NSArray" _meshArguments;  // offset 168, size 8
  @"NSArray" _objectBuiltInArguments;  // offset 176, size 8
  @"NSArray" _meshBuiltInArguments;  // offset 184, size 8
  @"NSData" _objectPluginReturnData;  // offset 192, size 8
  @"NSData" _meshPluginReturnData;  // offset 200, size 8
  @"NSArray" _vertexBindings;  // offset 208, size 8
  @"NSArray" _fragmentBindings;  // offset 216, size 8
  @"NSArray" _tileBindings;  // offset 224, size 8
  @"NSArray" _objectBindings;  // offset 232, size 8
  @"NSArray" _meshBindings;  // offset 240, size 8
  @"NSDictionary" _tileResourceBindingIndexRemappingTable;  // offset 248, size 8
  Q _printStyle;  // offset 256, size 8
}
  - (void)dealloc;
  - (id)description;
  - (id)vertexArguments;
  - (id)objectArguments;
  - (id)constantSamplerDescriptors;
  - (id)formattedDescription:(unsigned long long)a0;
  - (id)fragmentArguments;
  - (id)imageBlockDataReturn;
  - (id)initWithObjectData:(id)a0 meshData:(id)a1 fragmentData:(id)a2 device:(id)a3 options:(unsigned long long)a4 flags:(?)a5;
  - (id)initWithObjectData:(id)a0 objectDynamicLibraries:(id)a1 meshData:(id)a2 meshDynamicLibraries:(id)a3 fragmentData:(id)a4 fragmentDynamicLibraries:(id)a5 device:(id)a6 options:(unsigned long long)a7 flags:(?)a8;
  - (id)initWithTileData:(id)a0 functionType:(unsigned long long)a1 device:(id)a2 options:(unsigned long long)a3 flags:(?)a4;
  - (id)initWithTileData:(id)a0 tileDynamicLibraries:(id)a1 functionType:(unsigned long long)a2 device:(id)a3 options:(unsigned long long)a4 flags:(?)a5;
  - (id)initWithVertexData:(id)a0 fragmentData:(id)a1 serializedVertexDescriptor:(id)a2 device:(id)a3 options:(unsigned long long)a4 flags:(?)a5;
  - (id)initWithVertexData:(id)a0 vertexDynamicLibraries:(id)a1 fragmentData:(id)a2 fragmentDynamicLibraries:(id)a3 serializedVertexDescriptor:(id)a4 device:(id)a5 options:(unsigned long long)a6 flags:(?)a7;
  - (id)meshArguments;
  - (id)performanceStatistics;
  - (void)setPerformanceStatistics:(id)a0;
  - (id)tileArguments;
  - (id)tileBindings;
  - (?)usageFlags;
  - (id)vertexBuiltInArguments;
  - (id)constantSamplerUniqueIdentifiers;
  - (id)fragmentBindings;
  - (id)fragmentPluginReturnData;
  - (id)fragmentResourceBindingIndexRemappingTable;
  - (id)meshBindings;
  - (id)meshBuiltInArguments;
  - (id)meshPluginReturnData;
  - (id)meshResourceBindingIndexRemappingTable;
  - (id)objectBindings;
  - (id)objectBuiltInArguments;
  - (id)objectPluginReturnData;
  - (id)objectResourceBindingIndexRemappingTable;
  - (id)postVertexDumpOutputs;
  - (unsigned long long)postVertexDumpStride;
  - (void)setConstantSamplerDescriptorsFromBitmasks:(unsigned long long *)a0 count:(unsigned long long)a1;
  - (void)setConstantSamplerDescriptorsFromBitmasks:(unsigned long long *)a0 stride:(unsigned int)a1 count:(unsigned long long)a2;
  - (void)setConstantSamplerUniqueIdentifiers:(id)a0;
  - (void)setFragmentResourceBindingIndexRemappingTable:(id)a0;
  - (void)setMeshResourceBindingIndexRemappingTable:(id)a0;
  - (void)setObjectResourceBindingIndexRemappingTable:(id)a0;
  - (void)setTileResourceBindingIndexRemappingTable:(id)a0;
  - (void)setVertexResourceBindingIndexRemappingTable:(id)a0;
  - (id)tileResourceBindingIndexRemappingTable;
  - (unsigned int)traceBufferIndex;
  - (id)vertexBindings;
  - (id)vertexPluginReturnData;
  - (id)vertexResourceBindingIndexRemappingTable;
@end

@interface MTLResidencySetDescriptor : NSObject {
  @"NSString" _label;  // offset 8, size 8
  Q _initialCapacity;  // offset 16, size 8
  c _evictsImmediately;  // offset 24, size 1
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (id)label;
  - (void)setLabel:(id)a0;
  - (unsigned long long)initialCapacity;
  - (char)commitsImmediately;
  - (char)evictsImmediately;
  - (void)setCommitsImmediately:(char)a0;
  - (void)setEvictsImmediately:(char)a0;
  - (void)setInitialCapacity:(unsigned long long)a0;
@end

@interface MTLResourceAddressRangeArray : NSObject {
  Q _count;  // offset 8, size 8
  ^{MTLAddressRange=QQ} _ranges;  // offset 16, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (char)isEqual:(id)a0;
  - (unsigned long long)count;
  - (id)formattedDescription:(unsigned long long)a0;
  - (MTLAddressRange *)ranges;
  - (id)initWithCount:(unsigned long long)a0;
  - (id)initWithRanges:(MTLAddressRange *)a0 count:(unsigned long long)a1;
@end

@interface MTLResourceAllocationInfo : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (void)encodeWithCoder:(id)a0;
  - (id)initWithCoder:(id)a0;
@end

@interface MTLResourceList : NSObject {
  {?="hashSize"I"hashShift"I"usedInfo"^Q"hopInfo"^I"hashTable"^Q"currentChunk"{MTLResourceListChunk="currentEntry"I"entries"^Q"nextChunk"^{MTLResourceListChunk}}"chunkEntryCapacity"I"pool"@"MTLResourceListPool""entry"{?="tqe_next"@"MTLResourceList""tqe_prev"^@}"time_added"Q} _listPriv;  // offset 8, size 96
  [2048Q] _defaultHashTable;  // offset 104, size 16384
  [2048I] _defaultHopInfo;  // offset 16488, size 8192
  [2048Q] _defaultUsedInfo;  // offset 24680, size 16384
}
  - (void)dealloc;
  - (id)initWithCapacity:(int)a0;
  - (void)releaseAllObjectsAndReset;
@end

@interface MTLResourceListPool : NSObject {
  {_MTLResourceListPoolPrivate="queue"{resourceListQueue="tqh_first"@"MTLResourceList""tqh_last"^@}"lock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}"count"i} _priv;  // offset 8, size 24
  i _resourceListCapacity;  // offset 32, size 4
}
  - (void)dealloc;
  - (void)purge;
  - (int)availableCount;
  - (id)initWithResourceListCapacity:(int)a0;
@end

@interface MTLResourceStatePassDescriptor : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
  + (id)resourceStatePassDescriptor;
@end

@interface MTLResourceStatePassDescriptorInternal : MTLResourceStatePassDescriptor {
  {MTLResourceStatePassDescriptorPrivate="sampleBufferAttachments"@"MTLResourceStatePassSampleBufferAttachmentDescriptorArrayInternal"} _private;  // offset 8, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (const MTLResourceStatePassDescriptorPrivate *)_descriptorPrivate;
  - (id)sampleBufferAttachments;
  + (id)resourceStatePassDescriptor;
@end

@interface MTLResourceStatePassSampleBufferAttachmentDescriptor : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLResourceStatePassSampleBufferAttachmentDescriptorArray : NSObject {
}
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
  - (void)setObject:(id)a0 atIndexedSubscript:(unsigned long long)a1;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLResourceStatePassSampleBufferAttachmentDescriptorArrayInternal : MTLResourceStatePassSampleBufferAttachmentDescriptorArray {
  [4@"MTLResourceStatePassSampleBufferAttachmentDescriptorInternal"] _sampleDescriptors;  // offset 8, size 32
}
  - (void)dealloc;
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
  - (void)setObject:(id)a0 atIndexedSubscript:(unsigned long long)a1;
  - (id)_descriptorAtIndex:(unsigned long long)a0;
@end

@interface MTLResourceStatePassSampleBufferAttachmentDescriptorInternal : MTLResourceStatePassSampleBufferAttachmentDescriptor {
  {MTLResourceStatePassSampleBufferAttachmentDescriptorPrivate="sampleBuffer"@"<MTLCounterSampleBuffer>""startOfEncoderSampleIndex"Q"endOfEncoderSampleIndex"Q} _private;  // offset 8, size 24
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (const MTLResourceStatePassSampleBufferAttachmentDescriptorPrivate *)_descriptorPrivate;
  - (unsigned long long)endOfEncoderSampleIndex;
  - (id)sampleBuffer;
  - (void)setSampleBuffer:(id)a0;
  - (unsigned long long)startOfEncoderSampleIndex;
  - (void)setEndOfEncoderSampleIndex:(unsigned long long)a0;
  - (void)setStartOfEncoderSampleIndex:(unsigned long long)a0;
@end

@interface MTLSamplerDescriptor : NSObject {
  c _lodAverage;  // offset 8, size 1
  f _lodBias;  // offset 12, size 4
  Q _reductionMode;  // offset 16, size 8
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (char)lodAverage;
  - (unsigned long long)reductionMode;
  - (float)lodBias;
  - (void)setLodAverage:(char)a0;
  - (void)setLodBias:(float)a0;
  - (void)setReductionMode:(unsigned long long)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLSamplerDescriptorInternal : MTLSamplerDescriptor {
  {MTLSamplerDescriptorPrivate=""(?=""{?="minFilter"b2"magFilter"b2"mipFilter"b2"sAddressMode"b3"tAddressMode"b3"rAddressMode"b3"normalizedCoords"b1"borderColor"b2"lodAverage"b1"compareFunction"b3"supportArgumentBuffers"b1"reductionMode"b2"forceResourceIndex"b1"forceSeamsOnCubemapFiltering"b1}"miscHash"I)""(?="lodMinClampHash"I"lodMinClamp"f)""(?="lodMaxClampHash"I"lodMaxClamp"f)""(?="lodBiasHash"I"lodBias"f)"maxAnisotropy"Q"label"@"NSString""resourceIndex"Q"customBorderColorValue"[4I]"pixelFormat"Q} _private;  // offset 24, size 64
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (unsigned long long)compareFunction;
  - (void)setPixelFormat:(unsigned long long)a0;
  - (unsigned long long)borderColor;
  - (unsigned long long)borderColorSPI;
  - (const MTLSamplerDescriptorPrivate *)descriptorPrivate;
  - (id)formattedDescription:(unsigned long long)a0;
  - (id)label;
  - (char)lodAverage;
  - (float)lodMaxClamp;
  - (float)lodMinClamp;
  - (unsigned long long)magFilter;
  - (unsigned long long)maxAnisotropy;
  - (unsigned long long)minFilter;
  - (unsigned long long)mipFilter;
  - (char)normalizedCoordinates;
  - (unsigned long long)pixelFormat;
  - (unsigned long long)rAddressMode;
  - (unsigned long long)reductionMode;
  - (unsigned long long)resourceIndex;
  - (unsigned long long)sAddressMode;
  - (void)setForceResourceIndex:(char)a0;
  - (void)setLabel:(id)a0;
  - (void)setResourceIndex:(unsigned long long)a0;
  - (char)supportArgumentBuffers;
  - (unsigned long long)tAddressMode;
  - (void)setMagFilter:(unsigned long long)a0;
  - (void)setMinFilter:(unsigned long long)a0;
  - (void)setNormalizedCoordinates:(char)a0;
  - (void)setSAddressMode:(unsigned long long)a0;
  - (void)setTAddressMode:(unsigned long long)a0;
  - (void)setBorderColor:(unsigned long long)a0;
  - (void)setMaxAnisotropy:(unsigned long long)a0;
  - (void)setMipFilter:(unsigned long long)a0;
  - (float)lodBias;
  - (void)setLodMinClamp:(float)a0;
  - (void)setLodMaxClamp:(float)a0;
  - (unsigned int)customBorderColorValue_0;
  - (unsigned int)customBorderColorValue_1;
  - (unsigned int)customBorderColorValue_2;
  - (unsigned int)customBorderColorValue_3;
  - (char)forceResourceIndex;
  - (char)forceSeamsOnCubemapFiltering;
  - (void)setBorderColorSPI:(unsigned long long)a0;
  - (void)setCompareFunction:(unsigned long long)a0;
  - (void)setCustomBorderColorValue_0:(unsigned int)a0;
  - (void)setCustomBorderColorValue_1:(unsigned int)a0;
  - (void)setCustomBorderColorValue_2:(unsigned int)a0;
  - (void)setCustomBorderColorValue_3:(unsigned int)a0;
  - (void)setForceSeamsOnCubemapFiltering:(char)a0;
  - (void)setLodAverage:(char)a0;
  - (void)setLodBias:(float)a0;
  - (void)setRAddressMode:(unsigned long long)a0;
  - (void)setReductionMode:(unsigned long long)a0;
  - (void)setSupportArgumentBuffers:(char)a0;
@end

@interface MTLSharedEventHandle : NSObject {
  ^{MTLSharedEventHandlePrivate=I@Q} _priv;  // offset 8, size 8
}
  - (void)dealloc;
  - (void)encodeWithCoder:(id)a0;
  - (id)initWithCoder:(id)a0;
  - (id)label;
  - (unsigned int)eventPort;
  - (id)initWithSharedEvent:(id)a0;
  - (unsigned long long)labelTraceID;
  + (char)supportsSecureCoding;
@end

@interface MTLSharedEventListener : NSObject {
}
  - (id)init;
  - (id)initWithDispatchQueue:(id)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLSharedEventListenerInternal : MTLSharedEventListener {
  ^{IONotificationPort=} _notificationPort;  // offset 8, size 8
  @"NSObject<OS_dispatch_queue>" _dispatchQueue;  // offset 16, size 8
}
  - (void)dealloc;
  - (id)init;
  - (id)dispatchQueue;
  - (id)initWithDispatchQueue:(id)a0;
  - (void)_notifyEventPort:(unsigned int)a0 event:(id)a1 atValue:(unsigned long long)a2 block:(id /* block */)a3;
@end

@interface MTLSharedTextureHandle : NSObject {
  ^{MTLSharedTextureHandlePrivate=^{__IOSurface}@@} _priv;  // offset 8, size 8
}
  - (void)dealloc;
  - (void)encodeWithCoder:(id)a0;
  - (id)initWithCoder:(id)a0;
  - (id)device;
  - (__IOSurface *)ioSurface;
  - (id)label;
  - (id)initWithMachPort:(unsigned int)a0;
  - (unsigned int)createMachPort;
  - (id)initWithIOSurface:(__IOSurface *)a0 label:(id)a1;
  + (char)supportsSecureCoding;
@end

@interface MTLStageInputOutputDescriptor : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)formattedDescription:(unsigned long long)a0;
  - (void)reset;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
  + (id)stageInputOutputDescriptor;
@end

@interface MTLStageInputOutputDescriptorInternal : MTLStageInputOutputDescriptor {
  @"MTLBufferLayoutDescriptorArrayInternal" _vertexBufferArray;  // offset 8, size 8
  @"MTLAttributeDescriptorArrayInternal" _attributeArray;  // offset 16, size 8
  Q _indexBufferIndex;  // offset 24, size 8
  Q _indexType;  // offset 32, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (id)layouts;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)indexType;
  - (void)reset;
  - (id)attributes;
  - (void)setIndexType:(unsigned long long)a0;
  - (unsigned long long)indexBufferIndex;
  - (id)newSerializedDescriptor;
  - (void)setIndexBufferIndex:(unsigned long long)a0;
  - (char)validateWithVertexFunction:(id)a0 error:(id *)a1 renderPipelineDescriptor:(id)a2;
  + (id)vertexDescriptor;
@end

@interface MTLStencilDescriptor : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLStencilDescriptorInternal : MTLStencilDescriptor {
  {MTLStencilDescriptorPrivate="stencilCompareFunction"Q"stencilFailureOperation"Q"depthFailureOperation"Q"depthStencilPassOperation"Q"readMask"I"writeMask"I} _private;  // offset 8, size 40
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (unsigned long long)depthFailureOperation;
  - (unsigned long long)depthStencilPassOperation;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned int)readMask;
  - (void)setReadMask:(unsigned int)a0;
  - (void)setWriteMask:(unsigned int)a0;
  - (unsigned long long)stencilCompareFunction;
  - (unsigned long long)stencilFailureOperation;
  - (unsigned int)writeMask;
  - (void)setDepthFailureOperation:(unsigned long long)a0;
  - (void)setDepthStencilPassOperation:(unsigned long long)a0;
  - (void)setStencilCompareFunction:(unsigned long long)a0;
  - (void)setStencilFailureOperation:(unsigned long long)a0;
  - (const MTLStencilDescriptorPrivate *)stencilPrivate;
@end

@interface MTLStitchedLibraryDescriptor : NSObject {
  @"NSArray" _functionGraphs;  // offset 8, size 8
  @"NSArray" _functions;  // offset 16, size 8
  @"NSArray" _binaryArchives;  // offset 24, size 8
  Q _options;  // offset 32, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (id)init;
  - (unsigned long long)options;
  - (id)binaryArchives;
  - (id)formattedDescription:(unsigned long long)a0;
  - (id)functions;
  - (void)setBinaryArchives:(id)a0;
  - (void)setFunctions:(id)a0;
  - (void)setOptions:(unsigned long long)a0;
  - (id)functionGraphs;
  - (void)setFunctionGraphs:(id)a0;
@end

@interface MTLStitchedLibraryDescriptorSPI : MTLStitchedLibraryDescriptor {
}
  - (id)description;
  - (id)formattedDescription:(unsigned long long)a0;
@end

@interface MTLStructMember : NSObject {
}
  - (id)arrayType;
  - (id)pointerType;
  - (unsigned long long)renderTargetIndex;
  - (id)structType;
  - (id)indirectArgumentType;
  - (id)textureReferenceType;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLStructMemberInternal : MTLStructMember {
  @"NSString" _name;  // offset 8, size 8
  Q _offset;  // offset 16, size 8
  b16 _dataType;  // offset 24, size 8
  @ _details;  // offset 32, size 8
  Q _pixelFormat;  // offset 40, size 8
  Q _aluType;  // offset 48, size 8
  Q _argumentIndex;  // offset 56, size 8
  Q _render_target;  // offset 64, size 8
  Q _raster_order_group;  // offset 72, size 8
  @"MTLType" _typeInfo;  // offset 80, size 8
}
  - (void)dealloc;
  - (char)isEqual:(id)a0;
  - (id)name;
  - (unsigned long long)argumentIndex;
  - (id)arrayType;
  - (unsigned long long)dataType;
  - (id)dataTypeDescription;
  - (unsigned long long)indirectArgumentIndex;
  - (id)initWithName:(id)a0 offset:(unsigned long long)a1 dataType:(unsigned long long)a2 pixelFormat:(unsigned long long)a3 aluType:(unsigned long long)a4 indirectArgumentIndex:(unsigned long long)a5 render_target:(unsigned long long)a6 raster_order_group:(unsigned long long)a7 details:(id)a8;
  - (unsigned long long)offset;
  - (unsigned long long)pixelFormat;
  - (id)pointerType;
  - (void)setOffset:(unsigned long long)a0;
  - (id)structType;
  - (unsigned long long)aluType;
  - (id)formattedDescription:(unsigned long long)a0 withPrintedTypes:(id)a1;
  - (id)indirectArgumentType;
  - (bool)isMemberLayoutThreadSafeWith:(id)a0;
  - (unsigned long long)raster_order_group;
  - (unsigned long long)render_target;
  - (id)textureReferenceType;
@end

@interface MTLStructType : MTLType {
}
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLStructTypeInternal : MTLStructType {
  Q _dataType;  // offset 8, size 8
  @"NSDictionary" _dictionary;  // offset 16, size 8
  @"NSArray" _members;  // offset 24, size 8
  c _isIndirectArgumentBuffer;  // offset 32, size 1
  @"NSString" _typeName;  // offset 40, size 8
}
  - (void)dealloc;
  - (id)description;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (id)members;
  - (unsigned long long)dataType;
  - (bool)isStructLayoutThreadSafeWith:(id)a0;
  - (void)setMembers:(id *)a0 count:(unsigned long long)a1;
  - (id)initWithMembers:(id *)a0 count:(unsigned long long)a1 typeName:(id)a2;
  - (id)formattedDescription:(unsigned long long)a0 withPrintedTypes:(id)a1;
  - (id)initWithMembers:(id *)a0 count:(unsigned long long)a1;
  - (char)isIndirectArgumentBuffer;
  - (id)memberByName:(id)a0;
  - (void)setIsIndirectArgumentBuffer:(char)a0;
  - (id)typeName;
@end

@interface MTLTag : NSObject {
  Q _tagType;  // offset 8, size 8
}
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)tagType;
  - (id)initWithTagType:(unsigned long long)a0;
@end

@interface MTLTargetDeviceArchitecture : NSObject {
  I _cpuType;  // offset 8, size 4
  I _subType;  // offset 12, size 4
  {MTLTargetDeviceArchVersion="major"S"minor"C"update"C} _version;  // offset 16, size 4
  Q _driverVersion;  // offset 24, size 8
}
  - (id)init;
  - (MTLTargetDeviceArchVersion)version;
  - (void)setVersion:(MTLTargetDeviceArchVersion)a0;
  - (unsigned int)cpuType;
  - (void)setCpuType:(unsigned int)a0;
  - (unsigned int)subType;
  - (unsigned int)versionCombined;
  - (unsigned long long)driverVersion;
  - (void)setDriverVersion:(unsigned long long)a0;
  - (void)setSubType:(unsigned int)a0;
@end

@interface MTLTextureBindingInternal : MTLBindingInternal {
  b15 _textureType;  // offset 168, size 2
  b1 _isDepthTexture;  // offset 169, size 2
  S _textureDataType;  // offset 170, size 2
}
  - (char)isEqual:(id)a0;
  - (unsigned long long)textureDataType;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)textureType;
  - (id)initWithName:(id)a0 access:(unsigned long long)a1 isActive:(char)a2 locationIndex:(unsigned long long)a3 arraySize:(unsigned long long)a4 dataType:(unsigned long long)a5 textureType:(unsigned long long)a6 isDepthTexture:(bool)a7;
  - (char)isDepthTexture;
@end

@interface MTLTextureDescriptor : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
  + (id)texture2DDescriptorWithPixelFormat:(unsigned long long)a0 width:(unsigned long long)a1 height:(unsigned long long)a2 mipmapped:(char)a3;
  + (id)textureBufferDescriptorWithPixelFormat:(unsigned long long)a0 width:(unsigned long long)a1 resourceOptions:(unsigned long long)a2 usage:(unsigned long long)a3;
  + (id)textureCubeDescriptorWithPixelFormat:(unsigned long long)a0 size:(unsigned long long)a1 mipmapped:(char)a2;
@end

@interface MTLTextureDescriptorInternal : MTLTextureDescriptor {
  {MTLTextureDescriptorPrivate="textureType"Q"pixelFormat"Q"width"Q"height"Q"depth"Q"mipmapLevelCount"Q"sampleCount"Q"arrayLength"Q"zeroFill"c"rotation"Q"framebufferOnly"c"isDrawable"c"swizzle"I"writeSwizzleEnabled"c"compressionMode"Q""(?="textureUsage"Q"usage"Q)"resourceOptions"Q"sparseSurfaceDefaultValue"Q"allowGPUOptimizedContents"c"forceResourceIndex"c"resourceIndex"Q"protectionOptions"Q"compressionFootprint"Q"compressionType"q"colorSpaceConversionMatrix"Q"resolvedUsage"Q"cpuCacheMode"Q"storageMode"Q} _private;  // offset 8, size 200
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (unsigned long long)resourceOptions;
  - (void)setArrayLength:(unsigned long long)a0;
  - (void)setTextureType:(unsigned long long)a0;
  - (?)swizzle;
  - (long long)compressionType;
  - (void)setPixelFormat:(unsigned long long)a0;
  - (void)setSampleCount:(unsigned long long)a0;
  - (char)allowGPUOptimizedContents;
  - (unsigned long long)arrayLength;
  - (unsigned long long)colorSpaceConversionMatrix;
  - (unsigned long long)compressionFootprint;
  - (unsigned long long)cpuCacheMode;
  - (unsigned long long)depth;
  - (const MTLTextureDescriptorPrivate *)descriptorPrivate;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)hazardTrackingMode;
  - (unsigned long long)height;
  - (char)isDrawable;
  - (unsigned long long)mipmapLevelCount;
  - (unsigned long long)pixelFormat;
  - (unsigned long long)protectionOptions;
  - (unsigned long long)resourceIndex;
  - (unsigned long long)rotation;
  - (unsigned long long)sampleCount;
  - (void)setAllowGPUOptimizedContents:(char)a0;
  - (void)setDepth:(unsigned long long)a0;
  - (void)setForceResourceIndex:(char)a0;
  - (void)setHeight:(unsigned long long)a0;
  - (void)setMipmapLevelCount:(unsigned long long)a0;
  - (void)setProtectionOptions:(unsigned long long)a0;
  - (void)setResourceIndex:(unsigned long long)a0;
  - (void)setResourceOptions:(unsigned long long)a0;
  - (void)setSparseSurfaceDefaultValue:(unsigned long long)a0;
  - (void)setSwizzle:(?)a0;
  - (void)setUsage:(unsigned long long)a0;
  - (void)setWidth:(unsigned long long)a0;
  - (unsigned long long)sparseSurfaceDefaultValue;
  - (unsigned long long)storageMode;
  - (unsigned int)swizzleKey;
  - (unsigned long long)textureType;
  - (unsigned long long)usage;
  - (unsigned long long)width;
  - (void)setRotation:(unsigned long long)a0;
  - (void)setStorageMode:(unsigned long long)a0;
  - (char)framebufferOnly;
  - (void)setCpuCacheMode:(unsigned long long)a0;
  - (void)setFramebufferOnly:(char)a0;
  - (void)setHazardTrackingMode:(unsigned long long)a0;
  - (void)setIsDrawable:(char)a0;
  - (void)setTextureUsage:(unsigned long long)a0;
  - (unsigned long long)textureUsage;
  - (void)setCompressionType:(long long)a0;
  - (unsigned long long)compressionMode;
  - (char)forceResourceIndex;
  - (long long)lossyCompressionMode;
  - (void)setColorSpaceConversionMatrix:(unsigned long long)a0;
  - (void)setCompressionFootprint:(unsigned long long)a0;
  - (void)setCompressionMode:(unsigned long long)a0;
  - (void)setLossyCompressionMode:(long long)a0;
  - (void)setSwizzleKey:(unsigned int)a0;
  - (void)setWriteSwizzleEnabled:(char)a0;
  - (char)validateWithDevice:(id)a0;
  - (char)writeSwizzleEnabled;
@end

@interface MTLTextureReferenceType : MTLType {
}
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLTextureReferenceTypeInternal : MTLTextureReferenceType {
  Q _dataType;  // offset 8, size 8
  Q _textureDataType;  // offset 16, size 8
  Q _textureType;  // offset 24, size 8
  Q _access;  // offset 32, size 8
  c _isDepthTexture;  // offset 40, size 1
}
  - (void)dealloc;
  - (char)isEqual:(id)a0;
  - (unsigned long long)textureDataType;
  - (unsigned long long)access;
  - (unsigned long long)dataType;
  - (unsigned long long)textureType;
  - (id)formattedDescription:(unsigned long long)a0 withPrintedTypes:(id)a1;
  - (id)initWithDataType:(unsigned long long)a0 textureType:(unsigned long long)a1 access:(unsigned long long)a2 isDepthTexture:(char)a3;
  - (char)isDepthTexture;
@end

@interface MTLThreadgroupMemoryBindingInternal : MTLBindingInternal {
  S _alignment;  // offset 168, size 2
  I _dataSize;  // offset 172, size 4
  Q _dataType;  // offset 176, size 8
}
  - (char)isEqual:(id)a0;
  - (id)formattedDescription:(unsigned long long)a0;
  - (id)structType;
  - (unsigned long long)threadgroupMemoryDataSize;
  - (id)initWithName:(id)a0 type:(unsigned long long)a1 access:(unsigned long long)a2 isActive:(char)a3 locationIndex:(unsigned long long)a4 arraySize:(unsigned long long)a5 dataType:(unsigned long long)a6 dataSize:(unsigned long long)a7 alignment:(unsigned long long)a8;
  - (void)setStructType:(id)a0;
  - (void)setStructType:(id)a0 doRetain:(char)a1;
  - (unsigned long long)threadgroupMemoryAlignment;
  - (unsigned long long)threadgroupMemoryDataType;
  - (id)threadgroupMemoryStructType;
@end

@interface MTLTileRenderPipelineColorAttachmentDescriptor : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLTileRenderPipelineColorAttachmentDescriptorArray : NSObject {
}
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
  - (void)setObject:(id)a0 atIndexedSubscript:(unsigned long long)a1;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLTileRenderPipelineColorAttachmentDescriptorArrayInternal : MTLTileRenderPipelineColorAttachmentDescriptorArray {
  [8@"MTLTileRenderPipelineColorAttachmentDescriptorInternal"] _descriptors;  // offset 8, size 64
}
  - (void)dealloc;
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
  - (void)setObject:(id)a0 atIndexedSubscript:(unsigned long long)a1;
@end

@interface MTLTileRenderPipelineColorAttachmentDescriptorInternal : MTLTileRenderPipelineColorAttachmentDescriptor {
  {MTLTileRenderPipelineAttachmentDescriptorPrivate=""(?=""{?="pixelFormat"I}""{?="bits"I})} _private;  // offset 8, size 4
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (void)setPixelFormat:(unsigned long long)a0;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)pixelFormat;
@end

@interface MTLTileRenderPipelineDescriptor : NSObject {
  c _supportAddingBinaryFunctions;  // offset 8, size 1
  @"NSArray" _preloadedLibraries;  // offset 16, size 8
  Q _maxCallStackDepth;  // offset 24, size 8
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)maxCallStackDepth;
  - (id)preloadedLibraries;
  - (void)reset;
  - (void)setPreloadedLibraries:(id)a0;
  - (char)supportAddingBinaryFunctions;
  - (void)setMaxCallStackDepth:(unsigned long long)a0;
  - (void)setSupportAddingBinaryFunctions:(char)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLTileRenderPipelineDescriptorInternal : MTLTileRenderPipelineDescriptor {
  {MTLTileRenderPipelineDescriptorPrivate="attachments"@"MTLTileRenderPipelineColorAttachmentDescriptorArrayInternal"""(?="sampleCount"Q"rasterSampleCount"Q)"label"@"NSString""tileFunction"@"<MTLFunction>""threadgroupSizeMatchesTileSize"B"paddingToRemove"Q"colorSampleCount"Q"tileBuffers"@"MTLPipelineBufferDescriptorArrayInternal""maxTotalThreadsPerThreadgroup"S"textureWriteRoundingMode"q"pluginData"@"NSDictionary""binaryArchives"@"NSArray""linkedFunctions"@"MTLLinkedFunctions""preloadedLibraries"@"NSArray""maxStackCallDepth"Q"supportAddingBinaryFunctions"c"profileControl"@"MTLProfileControl""maxAccelerationStructureTraversalDepth"Q"gpuCompilerSPIOptions"@"NSDictionary""shaderValidation"q"shaderValidationState"q} _private;  // offset 32, size 168
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (id)linkedFunctions;
  - (void)setSampleCount:(unsigned long long)a0;
  - (const MTLTileRenderPipelineDescriptorPrivate *)_descriptorPrivate;
  - (id)binaryArchives;
  - (id)colorAttachments;
  - (unsigned long long)colorSampleCount;
  - (id)formattedDescription:(unsigned long long)a0;
  - (id)gpuCompilerSPIOptions;
  - (id)label;
  - (unsigned long long)maxAccelerationStructureTraversalDepth;
  - (unsigned long long)maxCallStackDepth;
  - (unsigned long long)maxTotalThreadsPerThreadgroup;
  - (id)pluginData;
  - (id)preloadedLibraries;
  - (unsigned long long)rasterSampleCount;
  - (void)reset;
  - (unsigned long long)sampleCount;
  - (void)setBinaryArchives:(id)a0;
  - (void)setGpuCompilerSPIOptions:(id)a0;
  - (void)setLabel:(id)a0;
  - (void)setLinkedFunctions:(id)a0;
  - (void)setPluginData:(id)a0;
  - (void)setPreloadedLibraries:(id)a0;
  - (void)setTileFunction:(id)a0;
  - (long long)shaderValidation;
  - (long long)shaderValidationState;
  - (char)supportAddingBinaryFunctions;
  - (long long)textureWriteRoundingMode;
  - (char)threadgroupSizeMatchesTileSize;
  - (id)tileFunction;
  - (void)setThreadgroupSizeMatchesTileSize:(char)a0;
  - (id)insertLibraries;
  - (id)newPipelineScript;
  - (id)newSerializedTileDataWithFlags:(unsigned long long)a0 options:(unsigned long long)a1 error:(id *)a2;
  - (id)profileControl;
  - (void)setColorSampleCount:(unsigned long long)a0;
  - (void)setInsertLibraries:(id)a0;
  - (void)setMaxAccelerationStructureTraversalDepth:(unsigned long long)a0;
  - (void)setMaxCallStackDepth:(unsigned long long)a0;
  - (void)setMaxTotalThreadsPerThreadgroup:(unsigned long long)a0;
  - (void)setProfileControl:(id)a0;
  - (void)setRasterSampleCount:(unsigned long long)a0;
  - (void)setShaderValidation:(long long)a0;
  - (void)setShaderValidationState:(long long)a0;
  - (void)setSupportAddingBinaryFunctions:(char)a0;
  - (void)setTextureWriteRoundingMode:(long long)a0;
  - (id)tileBuffers;
  - (void)validateWithDevice:(id)a0;
  - (char)validateWithDevice:(id)a0 error:(id *)a1;
@end

@interface MTLType : NSObject {
}
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLTypeInternal : MTLType {
  Q _dataType;  // offset 8, size 8
}
  - (void)dealloc;
  - (id)description;
  - (char)isEqual:(id)a0;
  - (unsigned long long)dataType;
  - (id)formattedDescription:(unsigned long long)a0;
  - (id)formattedDescription:(unsigned long long)a0 withPrintedTypes:(id)a1;
  - (id)initWithDataType:(unsigned long long)a0;
@end

@interface MTLVertexAttribute : NSObject {
}
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLVertexAttributeDescriptor : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (char)isEqual:(id)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLVertexAttributeDescriptorArray : NSObject {
}
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
  - (void)setObject:(id)a0 atIndexedSubscript:(unsigned long long)a1;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLVertexAttributeDescriptorArrayInternal : MTLVertexAttributeDescriptorArray {
  [31@"MTLVertexAttributeDescriptorInternal"] _descriptors;  // offset 8, size 248
}
  - (void)dealloc;
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
  - (void)setObject:(id)a0 atIndexedSubscript:(unsigned long long)a1;
@end

@interface MTLVertexAttributeDescriptorInternal : MTLVertexAttributeDescriptor {
  Q _vertexFormat;  // offset 8, size 8
  Q _offset;  // offset 16, size 8
  Q _bufferIndex;  // offset 24, size 8
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (void)setBufferIndex:(unsigned long long)a0;
  - (unsigned long long)bufferIndex;
  - (unsigned long long)offset;
  - (void)setOffset:(unsigned long long)a0;
  - (unsigned long long)format;
  - (void)setFormat:(unsigned long long)a0;
@end

@interface MTLVertexAttributeInternal : MTLVertexAttribute {
  C _flags;  // offset 8, size 1
  @"NSString" _name;  // offset 16, size 8
  Q _attributeIndex;  // offset 24, size 8
  Q _attributeType;  // offset 32, size 8
}
  - (void)dealloc;
  - (id)description;
  - (id)name;
  - (char)isActive;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)attributeType;
  - (void)setAttributeType:(unsigned long long)a0;
  - (unsigned long long)attributeIndex;
  - (id)initWithName:(id)a0 attributeIndex:(unsigned long long)a1 attributeType:(unsigned long long)a2 flags:(MTLAttributeFlags)a3;
  - (char)isPatchControlPointData;
  - (char)isPatchData;
@end

@interface MTLVertexBufferLayoutDescriptor : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (unsigned long long)hash;
  - (char)isEqual:(id)a0;
  - (char)isStrideDynamic;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLVertexBufferLayoutDescriptorArray : NSObject {
}
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
  - (void)setObject:(id)a0 atIndexedSubscript:(unsigned long long)a1;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface MTLVertexBufferLayoutDescriptorArrayInternal : MTLVertexBufferLayoutDescriptorArray {
  [31@"MTLVertexBufferLayoutDescriptorInternal"] _descriptors;  // offset 8, size 248
}
  - (void)dealloc;
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
  - (void)setObject:(id)a0 atIndexedSubscript:(unsigned long long)a1;
@end

@interface MTLVertexBufferLayoutDescriptorInternal : MTLVertexBufferLayoutDescriptor {
  Q _stride;  // offset 8, size 8
  Q _stepFunction;  // offset 16, size 8
  Q _instanceStepRate;  // offset 24, size 8
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)init;
  - (unsigned long long)stride;
  - (void)setStepFunction:(unsigned long long)a0;
  - (void)setStride:(unsigned long long)a0;
  - (char)isStrideDynamic;
  - (void)setStepRate:(unsigned long long)a0;
  - (unsigned long long)stepFunction;
  - (unsigned long long)stepRate;
@end

@interface MTLVertexDescriptor : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)formattedDescription:(unsigned long long)a0;
  - (void)reset;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
  + (id)vertexDescriptor;
@end

@interface MTLVertexDescriptorInternal : MTLVertexDescriptor {
  @"MTLVertexBufferLayoutDescriptorArrayInternal" _vertexBufferArray;  // offset 8, size 8
  @"MTLVertexAttributeDescriptorArrayInternal" _attributeArray;  // offset 16, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (id)init;
  - (char)isEqual:(id)a0;
  - (id)layouts;
  - (id)formattedDescription:(unsigned long long)a0;
  - (void)reset;
  - (id)attributes;
  - (id)newSerializedDescriptor;
  - (char)validateWithVertexFunction:(id)a0 error:(id *)a1 renderPipelineDescriptor:(id)a2;
  + (id)vertexDescriptor;
@end

@interface MTLVisibleFunctionTableDescriptor : NSObject {
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (void)reset;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
  + (id)visibleFunctionTableDescriptor;
@end

@interface MTLVisibleFunctionTableDescriptorInternal : MTLVisibleFunctionTableDescriptor {
  {MTLVisibleFunctionTableDescriptorPrivate="functionCount"Q"forceResourceIndex"c"resourceIndex"Q} _private;  // offset 8, size 24
}
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)description;
  - (unsigned long long)hash;
  - (char)isEqual:(id)a0;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)functionCount;
  - (unsigned long long)resourceIndex;
  - (void)setForceResourceIndex:(char)a0;
  - (void)setResourceIndex:(unsigned long long)a0;
  - (char)forceResourceIndex;
  - (void)setFunctionCount:(unsigned long long)a0;
  + (id)alloc;
  + (id)allocWithZone:(_NSZone *)a0;
@end

@interface _MTLAccelerationStructureCommandEncoder : _MTLCommandEncoder {
}
  - (void)serializeAccelerationStructure:(id)a0 toBuffer:(id)a1 serializedBufferOffset:(unsigned long long)a2;
  - (void)useHeaps:(const id *)a0 count:(unsigned long long)a1;
  - (void)buildAccelerationStructure:(id)a0 descriptor:(id)a1 scratchBuffer:(id)a2 scratchBufferOffset:(unsigned long long)a3;
  - (void)copyAccelerationStructure:(id)a0 toAccelerationStructure:(id)a1;
  - (void)copyAndCompactAccelerationStructure:(id)a0 toAccelerationStructure:(id)a1;
  - (void)deserializeAccelerationStructure:(id)a0 fromBuffer:(id)a1 serializedBufferOffset:(unsigned long long)a2;
  - (void)deserializeAccelerationStructure:(id)a0 primitiveAccelerationStructures:(id)a1 fromBuffer:(id)a2 serializedBufferOffset:(unsigned long long)a3;
  - (void)deserializeInstanceAccelerationStructure:(id)a0 primitiveAccelerationStructures:(id)a1 fromBuffer:(id)a2 serializedBufferOffset:(unsigned long long)a3;
  - (void)deserializeInstanceAccelerationStructure:(id)a0 primitiveAccelerationStructures:(id)a1 fromBuffer:(id)a2 serializedBufferOffset:(unsigned long long)a3 withDescriptor:(id)a4;
  - (void)deserializePrimitiveAccelerationStructure:(id)a0 fromBuffer:(id)a1 serializedBufferOffset:(unsigned long long)a2;
  - (void)deserializePrimitiveAccelerationStructure:(id)a0 fromBuffer:(id)a1 serializedBufferOffset:(unsigned long long)a2 withDescriptor:(id)a3;
  - (void)refitAccelerationStructure:(id)a0 descriptor:(id)a1 destination:(id)a2 scratchBuffer:(id)a3 scratchBufferOffset:(unsigned long long)a4;
  - (void)refitAccelerationStructure:(id)a0 descriptor:(id)a1 destination:(id)a2 scratchBuffer:(id)a3 scratchBufferOffset:(unsigned long long)a4 options:(unsigned long long)a5;
  - (void)sampleCountersInBuffer:(id)a0 atSampleIndex:(unsigned long long)a1 withBarrier:(char)a2;
  - (void)serializeInstanceAccelerationStructure:(id)a0 primitiveAccelerationStructures:(id)a1 toBuffer:(id)a2 serializedBufferOffset:(unsigned long long)a3;
  - (void)serializePrimitiveAccelerationStructure:(id)a0 toBuffer:(id)a1 serializedBufferOffset:(unsigned long long)a2;
  - (void)updateFence:(id)a0;
  - (void)useHeap:(id)a0;
  - (void)useResource:(id)a0 usage:(unsigned long long)a1;
  - (void)useResources:(const id *)a0 count:(unsigned long long)a1 usage:(unsigned long long)a2;
  - (void)waitForFence:(id)a0;
  - (void)writeAccelerationStructureSerializationData:(id)a0 toBuffer:(id)a1 offset:(unsigned long long)a2;
  - (void)writeAccelerationStructureTraversalDepth:(id)a0 toBuffer:(id)a1 offset:(unsigned long long)a2;
  - (void)writeCompactedAccelerationStructureSize:(id)a0 toBuffer:(id)a1 offset:(unsigned long long)a2;
  - (void)writeCompactedAccelerationStructureSize:(id)a0 toBuffer:(id)a1 offset:(unsigned long long)a2 sizeDataType:(unsigned long long)a3;
  - (void)writeDeserializedAccelerationStructureSize:(id)a0 serializedOffset:(unsigned long long)a1 toBuffer:(id)a2 sizeBufferOffset:(unsigned long long)a3;
  - (void)writeDeserializedPrimitiveAccelerationStructureSizes:(id)a0 serializedOffset:(unsigned long long)a1 toBuffer:(id)a2 sizesBufferOffset:(unsigned long long)a3;
  - (void)writeGenericBVHStructureOfAccelerationStructure:(id)a0 headerBuffer:(id)a1 headerBufferOffset:(unsigned long long)a2 innerNodeBuffer:(id)a3 innerNodeBufferOffset:(unsigned long long)a4 leafNodeBuffer:(id)a5 leafNodeBufferOffset:(unsigned long long)a6 primitiveBuffer:(id)a7 primitiveBufferOffset:(unsigned long long)a8 geometryBuffer:(id)a9 geometryOffset:(unsigned long long)a10 instanceTransformBuffer:(id)a11 instanceTransformOffset:(unsigned long long)a12 controlPointBuffer:(id)a13 controlPointBufferOffset:(unsigned long long)a14;
  - (char)writeGenericBVHStructureOfAccelerationStructure:(id)a0 into:(id)a1;
  - (char)writeGenericBVHStructureSizesOfAccelerationStructure:(id)a0 into:(id)a1;
  - (void)writeGenericBVHStructureSizesOfAccelerationStructure:(id)a0 toBuffer:(id)a1 sizesBufferOffset:(unsigned long long)a2;
  - (void)writeGeometryOfAccelerationStructure:(id)a0 toBuffer:(id)a1 geometryBufferOffset:(unsigned long long)a2;
  - (void)writeGeometrySizeOfAccelerationStructure:(id)a0 toBuffer:(id)a1 sizeBufferOffset:(unsigned long long)a2;
  - (void)writeSerializedAccelerationStructureSize:(id)a0 toBuffer:(id)a1 sizeBufferOffset:(unsigned long long)a2;
@end

@interface _MTLAllocation : _MTLObjectWithLabel {
  Q _allocationType;  // offset 24, size 8
}
  - (id)initWithAllocationType:(unsigned long long)a0;
@end

@interface _MTLBinaryArchive : _MTLObjectWithLabel {
  @"<MTLDevice>" _device;  // offset 24, size 8
  Q _options;  // offset 32, size 8
  @"MTLLoadedFile" _fileMapping;  // offset 40, size 8
  @"MTLLoadedFileContentsWrapper" _fileData;  // offset 48, size 8
  I _internalArchiverId;  // offset 56, size 4
  B _isLegacy;  // offset 60, size 1
  B _alwaysReturnDriverReflection;  // offset 61, size 1
  * _archiveIDInt;  // offset 64, size 8
  B _reloadingAfterSerialization;  // offset 72, size 1
  B _hasBuiltins;  // offset 73, size 1
  @"NSObject<OS_dispatch_queue>" _queue;  // offset 80, size 8
  @"NSObject<OS_dispatch_queue>" _serializeQueue;  // offset 88, size 8
  {unordered_map<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>, CompareFunctionIdHash, CompareFunctionIdHash, std::allocator<std::pair<const MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>>>="__table_"{__hash_table<std::__hash_value_type<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, std::__unordered_map_hasher<MTLHashKey, std::__hash_value_type<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, CompareFunctionIdHash, CompareFunctionIdHash>, std::__unordered_map_equal<MTLHashKey, std::__hash_value_type<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, CompareFunctionIdHash, CompareFunctionIdHash>, std::allocator<std::__hash_value_type<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<MTLHashKey, std::__hash_value_type<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, CompareFunctionIdHash, CompareFunctionIdHash>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<MTLHashKey, std::__hash_value_type<MTLHashKey, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, CompareFunctionIdHash, CompareFunctionIdHash>>="__value_"f}}} _executableFileIndex;  // offset 96, size 40
  {unordered_map<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>, UnorderedContainerHash, UnorderedContainerHash, std::allocator<std::pair<const MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>>>="__table_"{__hash_table<std::__hash_value_type<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, std::__unordered_map_hasher<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, UnorderedContainerHash, UnorderedContainerHash>, std::__unordered_map_equal<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, UnorderedContainerHash, UnorderedContainerHash>, std::allocator<std::__hash_value_type<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, UnorderedContainerHash, UnorderedContainerHash>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, std::tuple<unsigned long long, unsigned long long, unsigned long long, unsigned long long>>, UnorderedContainerHash, UnorderedContainerHash>>="__value_"f}}} _reflectionsIndex;  // offset 136, size 40
  {unordered_map<unsigned long long, std::vector<MTLHashKey>, std::hash<unsigned long long>, std::equal_to<unsigned long long>, std::allocator<std::pair<const unsigned long long, std::vector<MTLHashKey>>>>="__table_"{__hash_table<std::__hash_value_type<unsigned long long, std::vector<MTLHashKey>>, std::__unordered_map_hasher<unsigned long long, std::__hash_value_type<unsigned long long, std::vector<MTLHashKey>>, std::hash<unsigned long long>, std::equal_to<unsigned long long>>, std::__unordered_map_equal<unsigned long long, std::__hash_value_type<unsigned long long, std::vector<MTLHashKey>>, std::equal_to<unsigned long long>, std::hash<unsigned long long>>, std::allocator<std::__hash_value_type<unsigned long long, std::vector<MTLHashKey>>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, std::vector<MTLHashKey>>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, std::vector<MTLHashKey>>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, std::vector<MTLHashKey>>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, std::vector<MTLHashKey>>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, std::vector<MTLHashKey>>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, std::vector<MTLHashKey>>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, std::vector<MTLHashKey>>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<unsigned long long, std::vector<MTLHashKey>>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, std::vector<MTLHashKey>>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<unsigned long long, std::__hash_value_type<unsigned long long, std::vector<MTLHashKey>>, std::hash<unsigned long long>, std::equal_to<unsigned long long>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<unsigned long long, std::__hash_value_type<unsigned long long, std::vector<MTLHashKey>>, std::equal_to<unsigned long long>, std::hash<unsigned long long>>>="__value_"f}}} _airntBinaryList;  // offset 176, size 40
  {vector<MTLAirNTObject *, std::allocator<MTLAirNTObject *>>="__begin_"^^{MTLAirNTObject}"__end_"^^{MTLAirNTObject}"__end_cap_"{__compressed_pair<MTLAirNTObject **, std::allocator<MTLAirNTObject *>>="__value_"^^{MTLAirNTObject}}} _airntObjectList;  // offset 216, size 24
  {vector<MTLAirNTObject *, std::allocator<MTLAirNTObject *>>="__begin_"^^{MTLAirNTObject}"__end_"^^{MTLAirNTObject}"__end_cap_"{__compressed_pair<MTLAirNTObject **, std::allocator<MTLAirNTObject *>>="__value_"^^{MTLAirNTObject}}} _airntFromDescriptorFunctionList;  // offset 240, size 24
  {vector<MTLPipelineNTObject *, std::allocator<MTLPipelineNTObject *>>="__begin_"^^{MTLPipelineNTObject}"__end_"^^{MTLPipelineNTObject}"__end_cap_"{__compressed_pair<MTLPipelineNTObject **, std::allocator<MTLPipelineNTObject *>>="__value_"^^{MTLPipelineNTObject}}} _airntPipelineList;  // offset 264, size 24
  {map<MTLUINT256_t, std::pair<unsigned int, unsigned long long>, CompareHash, std::allocator<std::pair<const MTLUINT256_t, std::pair<unsigned int, unsigned long long>>>>="__tree_"{__tree<std::__value_type<MTLUINT256_t, std::pair<unsigned int, unsigned long long>>, std::__map_value_compare<MTLUINT256_t, std::__value_type<MTLUINT256_t, std::pair<unsigned int, unsigned long long>>, CompareHash>, std::allocator<std::__value_type<MTLUINT256_t, std::pair<unsigned int, unsigned long long>>>>="__begin_node_"^v"__pair1_"{__compressed_pair<std::__tree_end_node<std::__tree_node_base<void *> *>, std::allocator<std::__tree_node<std::__value_type<MTLUINT256_t, std::pair<unsigned int, unsigned long long>>, void *>>>="__value_"{__tree_end_node<std::__tree_node_base<void *> *>="__left_"^v}}"__pair3_"{__compressed_pair<unsigned long, std::__map_value_compare<MTLUINT256_t, std::__value_type<MTLUINT256_t, std::pair<unsigned int, unsigned long long>>, CompareHash>>="__value_"Q}}} _legacyPipelineFileIndex;  // offset 288, size 24
  {vector<functionIdExtended, std::allocator<functionIdExtended>>="__begin_"^{functionIdExtended}"__end_"^{functionIdExtended}"__end_cap_"{__compressed_pair<functionIdExtended *, std::allocator<functionIdExtended>>="__value_"^{functionIdExtended}}} _airntExtraBinaryEntries;  // offset 312, size 24
  {unordered_map<unsigned long long, unsigned long long, std::hash<unsigned long long>, std::equal_to<unsigned long long>, std::allocator<std::pair<const unsigned long long, unsigned long long>>>="__table_"{__hash_table<std::__hash_value_type<unsigned long long, unsigned long long>, std::__unordered_map_hasher<unsigned long long, std::__hash_value_type<unsigned long long, unsigned long long>, std::hash<unsigned long long>, std::equal_to<unsigned long long>>, std::__unordered_map_equal<unsigned long long, std::__hash_value_type<unsigned long long, unsigned long long>, std::equal_to<unsigned long long>, std::hash<unsigned long long>>, std::allocator<std::__hash_value_type<unsigned long long, unsigned long long>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, unsigned long long>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, unsigned long long>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, unsigned long long>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, unsigned long long>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, unsigned long long>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, unsigned long long>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, unsigned long long>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<unsigned long long, unsigned long long>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, unsigned long long>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<unsigned long long, std::__hash_value_type<unsigned long long, unsigned long long>, std::hash<unsigned long long>, std::equal_to<unsigned long long>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<unsigned long long, std::__hash_value_type<unsigned long long, unsigned long long>, std::equal_to<unsigned long long>, std::hash<unsigned long long>>>="__value_"f}}} _airntOffsetToIndexMap;  // offset 336, size 40
  @"NSMutableDictionary" _entries;  // offset 376, size 8
  @"NSMutableDictionary" _asynEntries;  // offset 384, size 8
  @"NSString" _absoluteOpenPath;  // offset 392, size 8
  {unordered_map<unsigned long long, id<MTLLibrarySPI>, std::hash<unsigned long long>, std::equal_to<unsigned long long>, std::allocator<std::pair<const unsigned long long, id<MTLLibrarySPI>>>>="__table_"{__hash_table<std::__hash_value_type<unsigned long long, id<MTLLibrarySPI>>, std::__unordered_map_hasher<unsigned long long, std::__hash_value_type<unsigned long long, id<MTLLibrarySPI>>, std::hash<unsigned long long>, std::equal_to<unsigned long long>>, std::__unordered_map_equal<unsigned long long, std::__hash_value_type<unsigned long long, id<MTLLibrarySPI>>, std::equal_to<unsigned long long>, std::hash<unsigned long long>>, std::allocator<std::__hash_value_type<unsigned long long, id<MTLLibrarySPI>>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, id<MTLLibrarySPI>>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, id<MTLLibrarySPI>>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, id<MTLLibrarySPI>>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, id<MTLLibrarySPI>>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, id<MTLLibrarySPI>>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, id<MTLLibrarySPI>>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, id<MTLLibrarySPI>>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<unsigned long long, id<MTLLibrarySPI>>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long long, id<MTLLibrarySPI>>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<unsigned long long, std::__hash_value_type<unsigned long long, id<MTLLibrarySPI>>, std::hash<unsigned long long>, std::equal_to<unsigned long long>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<unsigned long long, std::__hash_value_type<unsigned long long, id<MTLLibrarySPI>>, std::equal_to<unsigned long long>, std::hash<unsigned long long>>>="__value_"f}}} _libCache;  // offset 400, size 40
  {unordered_map<MTLUINT256_t, id<MTLLibrarySPI>, UnorderedContainerHash, UnorderedContainerHash, std::allocator<std::pair<const MTLUINT256_t, id<MTLLibrarySPI>>>>="__table_"{__hash_table<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, std::__unordered_map_hasher<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, UnorderedContainerHash, UnorderedContainerHash>, std::__unordered_map_equal<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, UnorderedContainerHash, UnorderedContainerHash>, std::allocator<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, UnorderedContainerHash, UnorderedContainerHash>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, UnorderedContainerHash, UnorderedContainerHash>>="__value_"f}}} _specializedLibraryCache;  // offset 440, size 40
  {unordered_map<MTLUINT256_t, id<MTLLibrarySPI>, UnorderedContainerHash, UnorderedContainerHash, std::allocator<std::pair<const MTLUINT256_t, id<MTLLibrarySPI>>>>="__table_"{__hash_table<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, std::__unordered_map_hasher<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, UnorderedContainerHash, UnorderedContainerHash>, std::__unordered_map_equal<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, UnorderedContainerHash, UnorderedContainerHash>, std::allocator<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, UnorderedContainerHash, UnorderedContainerHash>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, id<MTLLibrarySPI>>, UnorderedContainerHash, UnorderedContainerHash>>="__value_"f}}} _stitchedLibraryCache;  // offset 480, size 40
  {unordered_map<std::string, id<MTLLibrarySPI>, std::hash<std::string>, std::equal_to<std::string>, std::allocator<std::pair<const std::string, id<MTLLibrarySPI>>>>="__table_"{__hash_table<std::__hash_value_type<std::string, id<MTLLibrarySPI>>, std::__unordered_map_hasher<std::string, std::__hash_value_type<std::string, id<MTLLibrarySPI>>, std::hash<std::string>, std::equal_to<std::string>>, std::__unordered_map_equal<std::string, std::__hash_value_type<std::string, id<MTLLibrarySPI>>, std::equal_to<std::string>, std::hash<std::string>>, std::allocator<std::__hash_value_type<std::string, id<MTLLibrarySPI>>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, id<MTLLibrarySPI>>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, id<MTLLibrarySPI>>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, id<MTLLibrarySPI>>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, id<MTLLibrarySPI>>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, id<MTLLibrarySPI>>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, id<MTLLibrarySPI>>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, id<MTLLibrarySPI>>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<std::string, id<MTLLibrarySPI>>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, id<MTLLibrarySPI>>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<std::string, std::__hash_value_type<std::string, id<MTLLibrarySPI>>, std::hash<std::string>, std::equal_to<std::string>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<std::string, std::__hash_value_type<std::string, id<MTLLibrarySPI>>, std::equal_to<std::string>, std::hash<std::string>>>="__value_"f}}} _extLibCache;  // offset 520, size 40
  {unordered_map<MTLUINT256_t, MTLAirEntry *, UnorderedContainerHash, UnorderedContainerHash, std::allocator<std::pair<const MTLUINT256_t, MTLAirEntry *>>>="__table_"{__hash_table<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, std::__unordered_map_hasher<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, UnorderedContainerHash, UnorderedContainerHash>, std::__unordered_map_equal<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, UnorderedContainerHash, UnorderedContainerHash>, std::allocator<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, UnorderedContainerHash, UnorderedContainerHash>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, UnorderedContainerHash, UnorderedContainerHash>>="__value_"f}}} _specializedFunctionByHash;  // offset 560, size 40
  {unordered_map<MTLUINT256_t, MTLAirEntry *, UnorderedContainerHash, UnorderedContainerHash, std::allocator<std::pair<const MTLUINT256_t, MTLAirEntry *>>>="__table_"{__hash_table<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, std::__unordered_map_hasher<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, UnorderedContainerHash, UnorderedContainerHash>, std::__unordered_map_equal<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, UnorderedContainerHash, UnorderedContainerHash>, std::allocator<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, UnorderedContainerHash, UnorderedContainerHash>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, MTLAirEntry *>, UnorderedContainerHash, UnorderedContainerHash>>="__value_"f}}} _stitchedFunctionByHash;  // offset 600, size 40
  @"NSObject<OS_dispatch_data>" _metalScript;  // offset 640, size 8
  {unordered_map<MTLHashKey, MTLOpaqueGPUArchiverUnitId *, CompareFunctionIdHash, CompareFunctionIdHash, std::allocator<std::pair<const MTLHashKey, MTLOpaqueGPUArchiverUnitId *>>>="__table_"{__hash_table<std::__hash_value_type<MTLHashKey, MTLOpaqueGPUArchiverUnitId *>, std::__unordered_map_hasher<MTLHashKey, std::__hash_value_type<MTLHashKey, MTLOpaqueGPUArchiverUnitId *>, CompareFunctionIdHash, CompareFunctionIdHash>, std::__unordered_map_equal<MTLHashKey, std::__hash_value_type<MTLHashKey, MTLOpaqueGPUArchiverUnitId *>, CompareFunctionIdHash, CompareFunctionIdHash>, std::allocator<std::__hash_value_type<MTLHashKey, MTLOpaqueGPUArchiverUnitId *>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, MTLOpaqueGPUArchiverUnitId *>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, MTLOpaqueGPUArchiverUnitId *>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, MTLOpaqueGPUArchiverUnitId *>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, MTLOpaqueGPUArchiverUnitId *>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, MTLOpaqueGPUArchiverUnitId *>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, MTLOpaqueGPUArchiverUnitId *>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, MTLOpaqueGPUArchiverUnitId *>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<MTLHashKey, MTLOpaqueGPUArchiverUnitId *>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<MTLHashKey, MTLOpaqueGPUArchiverUnitId *>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<MTLHashKey, std::__hash_value_type<MTLHashKey, MTLOpaqueGPUArchiverUnitId *>, CompareFunctionIdHash, CompareFunctionIdHash>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<MTLHashKey, std::__hash_value_type<MTLHashKey, MTLOpaqueGPUArchiverUnitId *>, CompareFunctionIdHash, CompareFunctionIdHash>>="__value_"f}}} _gpuArchiverIDMap;  // offset 648, size 40
  {unique_ptr<MTLPipelineCollection, std::default_delete<MTLPipelineCollection>>="__ptr_"{__compressed_pair<MTLPipelineCollection *, std::default_delete<MTLPipelineCollection>>="__value_"^{MTLPipelineCollection}}} _pipelineCollection;  // offset 688, size 8
  {unique_ptr<MTLMetalScriptBuilder, std::default_delete<MTLMetalScriptBuilder>>="__ptr_"{__compressed_pair<MTLMetalScriptBuilder *, std::default_delete<MTLMetalScriptBuilder>>="__value_"^{MTLMetalScriptBuilder}}} _mtlScriptBuilder;  // offset 696, size 8
  {shared_ptr<std::unordered_map<MTLUINT256_t, NSObject<OS_dispatch_data> *, UnorderedContainerHash, UnorderedContainerHash>>="__ptr_"^v"__cntrl_"^{__shared_weak_count}} _uniqueBitcodeList;  // offset 704, size 16
  B _collectArchives;  // offset 720, size 1
  {atomic<bool>="__a_"{__cxx_atomic_impl<bool, std::__cxx_atomic_base_impl<bool>>="__a_value"AB}} _serializing;  // offset 721, size 1
  {unordered_map<MTLUINT256_t, NSObject<OS_dispatch_data> *, UnorderedContainerHash, UnorderedContainerHash, std::allocator<std::pair<const MTLUINT256_t, NSObject<OS_dispatch_data> *>>>="__table_"{__hash_table<std::__hash_value_type<MTLUINT256_t, NSObject<OS_dispatch_data> *>, std::__unordered_map_hasher<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, NSObject<OS_dispatch_data> *>, UnorderedContainerHash, UnorderedContainerHash>, std::__unordered_map_equal<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, NSObject<OS_dispatch_data> *>, UnorderedContainerHash, UnorderedContainerHash>, std::allocator<std::__hash_value_type<MTLUINT256_t, NSObject<OS_dispatch_data> *>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, NSObject<OS_dispatch_data> *>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, NSObject<OS_dispatch_data> *>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, NSObject<OS_dispatch_data> *>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, NSObject<OS_dispatch_data> *>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, NSObject<OS_dispatch_data> *>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, NSObject<OS_dispatch_data> *>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, NSObject<OS_dispatch_data> *>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<MTLUINT256_t, NSObject<OS_dispatch_data> *>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, NSObject<OS_dispatch_data> *>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, NSObject<OS_dispatch_data> *>, UnorderedContainerHash, UnorderedContainerHash>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, NSObject<OS_dispatch_data> *>, UnorderedContainerHash, UnorderedContainerHash>>="__value_"f}}} _legacySpecializedFunctions;  // offset 728, size 40
  {map<MTLUINT256_t, std::pair<unsigned int, unsigned long long>, CompareHash, std::allocator<std::pair<const MTLUINT256_t, std::pair<unsigned int, unsigned long long>>>>="__tree_"{__tree<std::__value_type<MTLUINT256_t, std::pair<unsigned int, unsigned long long>>, std::__map_value_compare<MTLUINT256_t, std::__value_type<MTLUINT256_t, std::pair<unsigned int, unsigned long long>>, CompareHash>, std::allocator<std::__value_type<MTLUINT256_t, std::pair<unsigned int, unsigned long long>>>>="__begin_node_"^v"__pair1_"{__compressed_pair<std::__tree_end_node<std::__tree_node_base<void *> *>, std::allocator<std::__tree_node<std::__value_type<MTLUINT256_t, std::pair<unsigned int, unsigned long long>>, void *>>>="__value_"{__tree_end_node<std::__tree_node_base<void *> *>="__left_"^v}}"__pair3_"{__compressed_pair<unsigned long, std::__map_value_compare<MTLUINT256_t, std::__value_type<MTLUINT256_t, std::pair<unsigned int, unsigned long long>>, CompareHash>>="__value_"Q}}} _legacySpecializedFunctionArchiveFileIndex;  // offset 768, size 24
  Q _specializedFunctionArchiveOffset;  // offset 792, size 8
  Q _specializedFunctionArchiveBytes;  // offset 800, size 8
  {map<MTLUINT256_t, std::pair<unsigned int, unsigned long long>, CompareHash, std::allocator<std::pair<const MTLUINT256_t, std::pair<unsigned int, unsigned long long>>>>="__tree_"{__tree<std::__value_type<MTLUINT256_t, std::pair<unsigned int, unsigned long long>>, std::__map_value_compare<MTLUINT256_t, std::__value_type<MTLUINT256_t, std::pair<unsigned int, unsigned long long>>, CompareHash>, std::allocator<std::__value_type<MTLUINT256_t, std::pair<unsigned int, unsigned long long>>>>="__begin_node_"^v"__pair1_"{__compressed_pair<std::__tree_end_node<std::__tree_node_base<void *> *>, std::allocator<std::__tree_node<std::__value_type<MTLUINT256_t, std::pair<unsigned int, unsigned long long>>, void *>>>="__value_"{__tree_end_node<std::__tree_node_base<void *> *>="__left_"^v}}"__pair3_"{__compressed_pair<unsigned long, std::__map_value_compare<MTLUINT256_t, std::__value_type<MTLUINT256_t, std::pair<unsigned int, unsigned long long>>, CompareHash>>="__value_"Q}}} _recompilationArchiveFileIndex;  // offset 808, size 24
  Q _recompilationArchiveOffset;  // offset 832, size 8
  Q _recompilationArchiveBytes;  // offset 840, size 8
  {unordered_map<MTLUINT256_t, MTLProgramObject *, UnorderedContainerHash, UnorderedContainerHash, std::allocator<std::pair<const MTLUINT256_t, MTLProgramObject *>>>="__table_"{__hash_table<std::__hash_value_type<MTLUINT256_t, MTLProgramObject *>, std::__unordered_map_hasher<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, MTLProgramObject *>, UnorderedContainerHash, UnorderedContainerHash>, std::__unordered_map_equal<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, MTLProgramObject *>, UnorderedContainerHash, UnorderedContainerHash>, std::allocator<std::__hash_value_type<MTLUINT256_t, MTLProgramObject *>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLProgramObject *>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLProgramObject *>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLProgramObject *>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLProgramObject *>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLProgramObject *>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLProgramObject *>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLProgramObject *>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLProgramObject *>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<MTLUINT256_t, MTLProgramObject *>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, MTLProgramObject *>, UnorderedContainerHash, UnorderedContainerHash>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<MTLUINT256_t, std::__hash_value_type<MTLUINT256_t, MTLProgramObject *>, UnorderedContainerHash, UnorderedContainerHash>>="__value_"f}}} _variantMap;  // offset 848, size 40
  Q _newBinary;  // offset 888, size 8
}
  - (void)dealloc;
  - (id)description;
  - (void).cxx_destruct;
  - (id)keys;
  - (id).cxx_construct;
  - (unsigned long long)options;
  - (char)storeComputePipelineDescriptor:(id)a0;
  - (char)addLibraryWithDescriptor:(id)a0 error:(id *)a1;
  - (char)addComputePipelineFunctionsWithDescriptor:(id)a0 error:(id *)a1;
  - (char)addComputePipelineFunctionsWithDescriptor:(id)a0 options:(unsigned long long)a1 error:(id *)a2;
  - (char)addFunctionWithDescriptor:(id)a0 library:(id)a1 error:(id *)a2;
  - (char)addMeshRenderPipelineFunctionsWithDescriptor:(id)a0 error:(id *)a1;
  - (char)addMeshRenderPipelineFunctionsWithDescriptor:(id)a0 options:(unsigned long long)a1 error:(id *)a2;
  - (char)addRenderPipelineFunctionsWithDescriptor:(id)a0 error:(id *)a1;
  - (char)addRenderPipelineFunctionsWithDescriptor:(id)a0 options:(unsigned long long)a1 error:(id *)a2;
  - (char)addTileRenderPipelineFunctionsWithDescriptor:(id)a0 error:(id *)a1;
  - (char)addTileRenderPipelineFunctionsWithDescriptor:(id)a0 options:(unsigned long long)a1 error:(id *)a2;
  - (id)archiveFunctionIds;
  - (id)device;
  - (char)enumerateArchivesFromBackingFile:(id /* block */)a0;
  - (char)enumerateArchivesFromPipelineCollection:(id /* block */)a0;
  - (id)formattedDescription:(unsigned long long)a0;
  - (void *)pipelineCollection;
  - (char)recompileToArchiveWithURL:(id)a0 error:(id *)a1;
  - (char)serializeToURL:(id)a0 error:(id *)a1;
  - (char)serializeToURL:(id)a0 options:(unsigned long long)a1 error:(id *)a2;
  - (char)storeMeshRenderPipelineDescriptor:(id)a0;
  - (char)storeRenderPipelineDescriptor:(id)a0;
  - (char)storeTileRenderPipelineDescriptor:(id)a0;
  // addArchiveEntryInternal:forKey:  (undecoded encoding 'v32@0:8@16r^{?=[32C]}24': ran out of encoding)
  // materializeFromFileOffset:hash:  (undecoded encoding '@32@0:8Q16^{?=[32C]}24': ran out of encoding)
  - (void)addBinaryEntryImpl:(id)a0 forKey:(id)a1;
  - (void)addBinaryEntryInternal:(id)a0 forKey:(id)a1;
  // addStitchedLibraryWithKey:descriptors:inputFunctions:library:  (undecoded encoding 'v48@0:8r^{?=[32C]}16r^v24@32@40': ran out of encoding)
  - (void)addStitchingInputsFunction:(id)a0 toEntry:(id)a1;
  - (char)airntSerializeToURL:(id)a0 options:(unsigned long long)a1 error:(id *)a2;
  - (bool)archiveSkipsAIRValidation;
  - (void)clearLibCache;
  - (void)deallocContainers;
  // enumerateArchivesFromBackingFileFromSlice:version:verifyKey:offset:bytes:enumerator:  (undecoded encoding 'c64@0:8r^{MTLLoaderSliceIdentifier=ii}16Q24r^{?=[32C]}32Q40Q48@?56': ran out of encoding)
  - (char)enumerateSpecializedFunctionArchivesFromBackingFile:(id /* block */)a0;
  // findProgramObjectForFunction:  (undecoded encoding '^v24@0:8r^{?=[32C]}16': ran out of encoding)
  - (id)flatBufferFromJSON:(id)a0 schema:(const char *)a1 schemaSize:(unsigned long long)a2;
  - (id)getArchiveIDWithError:(id *)a0;
  - (id)getArchiveIDWithErrorInternal:(id *)a0;
  - (id)getBinaryDataForKey:(id)a0 reflectionType:(char)a1;
  // getFunctionNameFromAirDescriptor:  (undecoded encoding '@24@0:8r^{stitchedAirDescriptor=@{?=[32C]}}16': ran out of encoding)
  // getLibraryDescriptorWithAirScrpt:  (undecoded encoding '@24@0:8r^{StitchingScript=[1C]}16': ran out of encoding)
  - (id)getLibraryInArchiveAtPos:(void *)a0 atIndex:(unsigned int)a1 error:(id *)a2;
  - (id)getMetalScript;
  - (char)getScriptsWithAIRNTObject:(void *)a0;
  - (char)getSpecializedFunctionArchivesToSerialize:(void *)a0;
  - (void)initMetalScriptWithArchive:(id)a0;
  - (id)initWithDevice:(id)a0 descriptor:(id)a1 error:(id *)a2;
  - (id)initWithOptions:(unsigned long long)a0 device:(id)a1 url:(id)a2 error:(id *)a3;
  - (char)legacySerializeToURL:(id)a0 options:(unsigned long long)a1 error:(id *)a2;
  - (bool)loadAirSliceAtOffset:(unsigned long long)a0 sliceLength:(unsigned long long)a1;
  - (char)loadAirntBlocksForSlice:(const MTLLoaderSliceIdentifier *)a0 sliceOffset:(unsigned long long)a1 skipAIRValidation:(char)a2;
  - (char)loadFileIndex:(void *)a0 expectedSliceId:(const MTLLoaderSliceIdentifier *)a1 expectedVersion:(unsigned long long)a2 sliceOffset:(unsigned long long)a3;
  - (bool)loadFromURL:(id)a0 error:(id *)a1;
  // localStitchedFunctionLookupWithDescriptor:  (undecoded encoding '@24@0:8r^{stitchedAirDescriptor=@{?=[32C]}}16': ran out of encoding)
  - (id)mapFileToMemoryWithPath:(const char *)a0;
  - (const char *)mapFileToMemoryWithPath:(const char *)a0 fileSize:(unsigned long long *)a1;
  - (id)materializeAIRNTBlockForKey:(id)a0 reflectionType:(char)a1;
  - (void)materializeAirNTAllForSlice:(const MTLLoaderSliceIdentifier *)a0 entryList:(shared_ptr<std::vector<machOEntry>>)a1;
  - (void)materializeAirNTFromOnlineForSlice:(const MTLLoaderSliceIdentifier *)a0 entryList:(shared_ptr<std::vector<machOEntry>>)a1;
  - (void)materializeAirNTSpecializedFunctions:(shared_ptr<std::vector<machOEntry>>)a0;
  - (void)materializeAirNTStitchedFunctions:(shared_ptr<std::vector<machOEntry>>)a0;
  - (id)materializeAirScript:(void *)a0;
  - (void)materializeAll;
  - (void)materializeAllAIRNTLegacy;
  - (id)materializeBitCode:(void *)a0 atIndex:(unsigned int)a1;
  // materializeEntryForKey:fileIndex:containsEntry:addEntry:  (undecoded encoding '@48@0:8r^{?=[32C]}16^v24@?32@?40': ran out of encoding)
  // materializeFromHash:fileIndex:  (undecoded encoding '@32@0:8^{?=[32C]}16^v24': ran out of encoding)
  - (void)materializeLinkedBitcodes:(void *)a0 hashList:(void *)a1;
  - (id)materializeReflectionBlock:(void *)a0;
  // newArchiveDataForKeyInternal:  (undecoded encoding '@24@0:8r^{?=[32C]}16': ran out of encoding)
  - (id)newArchiverIdWithBinaryKey:(id)a0 entry:(id)a1 srcArchiverId:(id)a2 functionType:(unsigned long long)a3;
  // newComputePipelineDescriptorWithScript:obj:destinationArchive:error:  (undecoded encoding '@48@0:8r^{PipelineScript=[1C]}16^v24@32^@40': ran out of encoding)
  // newFunctionDescriptorWithAirScript:  (undecoded encoding '@24@0:8r^{ConstantsSpecializationScript=[1C]}16': ran out of encoding)
  // newMeshRenderPipelineDescriptorWithScript:obj:destinationArchive:error:  (undecoded encoding '@48@0:8r^{PipelineScript=[1C]}16^v24@32^@40': ran out of encoding)
  - (id)newRecompiledFunctionWithAIRNTObject:(void *)a0 destinationArchive:(id)a1 error:(id *)a2;
  - (id)newRecompiledFunctionWithAIRNTObject:(void *)a0 index:(unsigned long long)a1 destinationArchive:(id)a2 error:(id *)a3;
  // newRenderPipelineDescriptorWithScript:obj:destinationArchive:error:  (undecoded encoding '@48@0:8r^{PipelineScript=[1C]}16^v24@32^@40': ran out of encoding)
  // newSpecializedFunctionWithHash:libraryPath:  (undecoded encoding '@32@0:8^{?=[32C]}16@24': ran out of encoding)
  // newStitchedLibraryWithKey:descriptors:  (undecoded encoding '@32@0:8r^{?=[32C]}16r^v24': ran out of encoding)
  // newTileRenderPipelineDescriptorWithScript:obj:destinationArchive:error:  (undecoded encoding '@48@0:8r^{PipelineScript=[1C]}16^v24@32^@40': ran out of encoding)
  - (void)preloadLibrariesInAirntObject:(void *)a0 error:(id *)a1;
  // programObjectForFunction:  (undecoded encoding '^v24@0:8r^{?=[32C]}16': ran out of encoding)
  - (char)recompilationTarget;
  - (id)recompileFunction:(id)a0 inLibrary:(id)a1 toArchive:(id)a2 toBinary:(char)a3 error:(id *)a4;
  - (char)recompilePipelinesToArchive:(id)a0 error:(id *)a1;
  - (char)recompileStatelessToArchive:(id)a0 error:(id *)a1;
  - (char)recompileToArchive:(id)a0 error:(id *)a1;
  // reflectionHashWithFunctionId:binaryPos:  (undecoded encoding '{?=[32C]}32@0:8r^v16Q24': ran out of encoding)
  - (char)remoteInsertionBegin;
  - (void)remoteInsertionEnd;
  - (char)removeComputePipelineFunctionsWithDescriptor:(id)a0 error:(id *)a1;
  - (char)requiresLegacyReflection;
  // setMTLLinkedFunctions:LFS:obj:destinationArchive:error:  (undecoded encoding 'v56@0:8@16r^{LinkedFunctions=[1C]}24^v32@40^@48': ran out of encoding)
  - (void)setRecompilationTarget:(char)a0;
  - (char)supportsAIRNT;
  - (void)updatePipelineWithPipelineArchiverId:(id)a0 key:(id)a1 functionType:(unsigned long long)a2;
  - (bool)updateReflectionForEntry:(id)a0 binaryKey:(id)a1 requiredReflection:(char)a2;
  + (unsigned int)archiveTypeAtURL:(id)a0 device:(id)a1 error:(id *)a2;
  + (unsigned int)archiveVersionCompatible:(MachOToolsVersion)a0 isMatchingSlice:(char)a1 device:(id)a2;
  + (id)descriptorDataForArchive:(id)a0;
  + (bool)deserializeBinaryArchiveDescriptorMachO:(DeserializedBinaryArchiveLayout *)a0 fileData:(id)a1;
  + (bool)deserializeBinaryArchiveHeader:(DeserializedBinaryArchiveLayout *)a0 fileData:(id)a1 device:(id)a2;
  + (MTLLoaderSliceIdentifier)sliceIDForSpecializedFunctionsForLLVMVersion:(int)a0;
@end

@interface _MTLCommandBuffer : _MTLObjectWithLabel {
  @"<MTLCommandEncoder>" _currentCommandEncoder;  // offset 24, size 8
  @"_MTLCommandQueue<MTLCommandQueue>" _queue;  // offset 32, size 8
  ^{MTLDispatch=^{MTLDispatch}@?} _scheduledDispatchList;  // offset 40, size 8
  ^{MTLDispatch=^{MTLDispatch}@?} _scheduledDispatchListTail;  // offset 48, size 8
  ^{MTLDispatch=^{MTLDispatch}@?} _completedDispatchList;  // offset 56, size 8
  ^{MTLDispatch=^{MTLDispatch}@?} _completedDispatchListTail;  // offset 64, size 8
  ^{MTLSyncDispatch=^{MTLSyncDispatch}@?} _syncDispatchList;  // offset 72, size 8
  ^{MTLSyncDispatch=^{MTLSyncDispatch}@?} _syncDispatchListTail;  // offset 80, size 8
  {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} _mutex;  // offset 88, size 64
  {_opaque_pthread_cond_t="__sig"q"__opaque"[40c]} _completedCond;  // offset 152, size 48
  {_opaque_pthread_cond_t="__sig"q"__opaque"[40c]} _scheduledCond;  // offset 200, size 48
  Q _creationTime;  // offset 248, size 8
  Q _enqueueTime;  // offset 256, size 8
  Q _commitTime;  // offset 264, size 8
  Q _submitToKernelTime;  // offset 272, size 8
  Q _submitToHardwareTime;  // offset 280, size 8
  Q _completionInterruptTime;  // offset 288, size 8
  Q _completionHandlerEnqueueTime;  // offset 296, size 8
  Q _completionHandlerExecutionTime;  // offset 304, size 8
  Q _status;  // offset 312, size 8
  @"NSError" _error;  // offset 320, size 8
  B _skipRender;  // offset 328, size 1
  B _profilingEnabled;  // offset 329, size 1
  B _scheduledCallbacksDone;  // offset 330, size 1
  B _completedCallbacksDone;  // offset 331, size 1
  c _strongObjectReferences;  // offset 332, size 1
  @"NSDictionary" _profilingResults;  // offset 336, size 8
  c _retainedReferences;  // offset 344, size 1
  c _synchronousDebugMode;  // offset 345, size 1
  @"NSMutableDictionary" _userDictionary;  // offset 352, size 8
  Q _kernelStartTime;  // offset 360, size 8
  Q _kernelEndTime;  // offset 368, size 8
  Q _gpuStartTime;  // offset 376, size 8
  Q _gpuEndTime;  // offset 384, size 8
  Q _numEncoders;  // offset 392, size 8
  Q _numThisCommandBuffer;  // offset 400, size 8
  Q _listIndex;  // offset 408, size 8
  Q _numRequestedCounters;  // offset 416, size 8
  Q _numInternalSampleCounters;  // offset 424, size 8
  @"_MTLCommandBuffer<MTLCommandBuffer>" _statCommandBuffer;  // offset 432, size 8
  {os_unfair_lock_s="_os_unfair_lock_opaque"I} _sampleLock;  // offset 440, size 4
  c _ownedByParallelEncoder;  // offset 444, size 1
  c _wakeOnCommit;  // offset 445, size 1
  @"NSMutableArray" _retainedObjects;  // offset 448, size 8
  c _needsCommandBufferSemaphoreSignal;  // offset 456, size 1
  Q _globalTraceObjectID;  // offset 464, size 8
  @"<MTLBuffer>" _privateData;  // offset 472, size 8
  Q _privateDataOffset;  // offset 480, size 8
  @"<MTLBuffer>" _privateLoggingBuffer;  // offset 488, size 8
  @"<MTLLogState>" _logState;  // offset 496, size 8
  Q _labelTraceID;  // offset 504, size 8
  c _StatEnabled;  // offset 512, size 1
  @? _perfSampleHandlerBlock;  // offset 520, size 8
  Q _StatOptions;  // offset 528, size 8
  Q _StatLocations;  // offset 536, size 8
  Q _samplesPerStorageBlock;  // offset 544, size 8
  Q _totalNumStatSamples;  // offset 552, size 8
  @"NSMutableArray" _sampleStorage;  // offset 560, size 8
  ^{MTLStatSampleRec=^vQ[0Q]} _samples;  // offset 568, size 8
  ^{MTLStatSampleRec=^vQ[0Q]} _currentSample;  // offset 576, size 8
  Q _internalCounterSampleSize;  // offset 584, size 8
  B _hasPresent;  // offset 592, size 1
  @"<MTLBuffer>" _progressBuffer;  // offset 600, size 8
  I _progressOffset;  // offset 608, size 4
  B _creatingProgressEncoder;  // offset 612, size 1
  B _needsFrameworkAssistedErrorTracking;  // offset 613, size 1
  @"NSMutableArray" _encoderInfos;  // offset 616, size 8
  c _sharedIndirectionTable;  // offset 624, size 1
  @"<MTLDeadlineProfile>" _deadlineProfile;  // offset 632, size 8
  @"NSArray" _logs;  // offset 640, size 8
  Q _numPresentWaits;  // offset 648, size 8
  B _requiresBindingLogState;  // offset 656, size 1
  c _didComplete;  // offset 657, size 1
  Q _errorOptions;  // offset 664, size 8
}
  - (void)dealloc;
  - (id)description;
  - (id)error;
  - (double)GPUStartTime;
  - (void)addSynchronizationNotification:(id /* block */)a0;
  - (void)enqueue;
  - (double)kernelStartTime;
  - (void)pushDebugGroup:(id)a0;
  - (void)setPrivateData:(id)a0;
  - (void)setStatOptions:(unsigned long long)a0;
  - (void)useInternalResidencySets:(const id *)a0 count:(unsigned long long)a1;
  - (double)GPUEndTime;
  - (id)deadlineProfile;
  - (void)setStatEnabled:(char)a0;
  - (id)accelerationStructureCommandEncoder;
  - (id)accelerationStructureCommandEncoderWithDescriptor:(id)a0;
  - (void)addCompletedHandler:(id /* block */)a0;
  - (void)addScheduledHandler:(id /* block */)a0;
  - (id)blitCommandEncoderWithDescriptor:(id)a0;
  - (id)commandQueue;
  - (void)commit;
  - (void)commitAndHold;
  - (char)commitAndWaitUntilSubmitted;
  - (char)commitAndWaitUntilSubmittedWithDeadline:(unsigned long long)a0;
  - (void)commitWithDeadline:(unsigned long long)a0;
  - (id)computeCommandEncoderWithDescriptor:(id)a0;
  - (id)computeCommandEncoderWithDispatchType:(unsigned long long)a0;
  - (void)configWithCommandBufferDescriptor:(id)a0;
  - (void *)debugBufferContentsWithLength:(unsigned long long *)a0;
  - (void)encodeConditionalAbortEvent:(id)a0;
  - (void)encodeDashboardFinalizeForResourceGroup:(id)a0 dashboard:(unsigned long long)a1 value:(unsigned long long)a2 forIndex:(unsigned long long)a3;
  - (void)encodeDashboardFinalizeForResourceGroup:(id)a0 dashboard:(unsigned long long)a1 values:(const unsigned long long *)a2 indices:(const unsigned long long *)a3 count:(unsigned long long)a4;
  - (void)encodeDashboardTagForResourceGroup:(id)a0;
  - (void)encodeSignalEvent:(id)a0 value:(unsigned long long)a1 agentMask:(unsigned long long)a2;
  - (unsigned long long)errorOptions;
  - (void)executeSynchronizationNotifications:(int)a0;
  - (void)executeSynchronizationNotifications:(int)a0 scope:(unsigned long long)a1 resources:(const id *)a2 count:(unsigned long long)a3;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)getListIndex;
  - (unsigned long long)getStatLocations;
  - (unsigned long long)getStatOptions;
  - (unsigned long long)globalTraceObjectID;
  - (char)isCommitted;
  - (char)isProfilingEnabled;
  - (char)isStatEnabled;
  - (double)kernelEndTime;
  - (id)logs;
  - (void)popDebugGroup;
  - (void)presentDrawable:(id)a0;
  - (void)presentDrawable:(id)a0 afterMinimumDuration:(double)a1;
  - (void)presentDrawable:(id)a0 atTime:(double)a1;
  - (void)presentDrawable:(id)a0 options:(id)a1;
  - (id)privateData;
  - (unsigned long long)privateDataOffset;
  - (id)privateLoggingBuffer;
  - (id)profilingResults;
  - (id)resourceStateCommandEncoderWithDescriptor:(id)a0;
  - (char)retainedReferences;
  - (void)setLogs:(id)a0;
  - (void)setPrivateDataOffset:(unsigned long long)a0;
  - (void)setPrivateLoggingBuffer:(id)a0;
  - (void)setProfilingEnabled:(char)a0;
  - (void)setResponsibleTaskIDs:(const unsigned int *)a0 count:(unsigned int)a1;
  - (void)setSharedIndirectionTable:(char)a0;
  - (void)setStatLocations:(unsigned long long)a0;
  - (char)sharedIndirectionTable;
  - (char)skipRender;
  - (unsigned long long)status;
  - (void)useInternalResidencySet:(id)a0;
  - (void)useResidencySet:(id)a0;
  - (void)useResidencySets:(const id *)a0 count:(unsigned long long)a1;
  - (id)userDictionary;
  - (void)waitUntilCompleted;
  - (void)waitUntilScheduled;
  - (void)setNumEncoders:(unsigned long long)a0;
  - (void)_addRetainedObject:(id)a0;
  - (void)bindLogState;
  - (void)commitAndReset;
  - (void)didCompleteWithStartTime:(unsigned long long)a0 endTime:(unsigned long long)a1 error:(id)a2;
  - (void)didSchedule:(unsigned long long)a0 error:(id)a1;
  - (void)didScheduleWithStartTime:(unsigned long long)a0 endTime:(unsigned long long)a1 error:(id)a2;
  - (unsigned long long)getAndIncrementNumEncoders;
  - (void)getDriverEncoderInfoData:(id)a0;
  - (void)initProgressTracking;
  - (id)initWithQueue:(id)a0 retainedReferences:(char)a1;
  - (id)initWithQueue:(id)a0 retainedReferences:(char)a1 synchronousDebugMode:(char)a2;
  - (unsigned long long)internalCounterSampleSize;
  - (void)kernelSubmitTime;
  // newSample  (undecoded encoding '^{MTLStatSampleRec=^vQ[0Q]}16@0:8': ran out of encoding)
  - (unsigned long long)numEncoders;
  - (unsigned long long)numThisCommandBuffer;
  - (char)ownedByParallelEncoder;
  - (void)postProcessCommandbuffer;
  // postProcessSamples:toUserDst:numSamples:  (undecoded encoding 'v40@0:8^{MTLStatSampleRec=^vQ[0Q]}16^Q24Q32': ran out of encoding)
  - (void)processEncoderInfos;
  - (id)progressTrackingBlitCommandEncoder;
  - (id)progressTrackingComputeCommandEncoder;
  - (id)progressTrackingRenderCommandEncoder;
  - (void)runPerfCounterCallbackWithBlock:(id /* block */)a0;
  - (void)setCommitted:(char)a0;
  - (void)setCurrentCommandEncoder:(id)a0;
  - (void)setErrorOptions:(unsigned long long)a0;
  - (void)setInternalCounterSampleSize:(unsigned long long)a0;
  - (void)setNumThisCommandBuffer:(unsigned long long)a0;
  - (void)setOwnedByParallelEncoder:(char)a0;
  - (void)setStatCommandBuffer:(id)a0;
  - (void)signalCommandBufferAvailable;
  - (id)statCommandBuffer;
  - (char)synchronousDebugMode;
  + (void)initialize;
@end

@interface _MTLCommandBufferDescriptor : MTLCommandBufferDescriptor {
  c _retainedReferences;  // offset 16, size 1
  c _captureProgramAddressTable;  // offset 17, size 1
  c _cloneIntersectionFunctionTablesPerDispatch;  // offset 18, size 1
  c _disableFineGrainedComputePreemption;  // offset 19, size 1
  Q _errorOptions;  // offset 24, size 8
  @"<MTLLogState>" _logState;  // offset 32, size 8
  @"<MTLDeadlineProfile>" _deadlineProfile;  // offset 40, size 8
}
  - (void)dealloc;
  - (id)copyWithZone:(_NSZone *)a0;
  - (id)init;
  - (id)deadlineProfile;
  - (unsigned long long)errorOptions;
  - (char)retainedReferences;
  - (void)setDeadlineProfile:(id)a0;
  - (void)setRetainedReferences:(char)a0;
  - (char)captureProgramAddressTable;
  - (char)cloneIntersectionFunctionTablesPerDispatch;
  - (char)disableFineGrainedComputePreemption;
  - (id)logState;
  - (void)setCaptureProgramAddressTable:(char)a0;
  - (void)setCloneIntersectionFunctionTablesPerDispatch:(char)a0;
  - (void)setDisableFineGrainedComputePreemption:(char)a0;
  - (void)setErrorOptions:(unsigned long long)a0;
  - (void)setLogState:(id)a0;
@end

@interface _MTLCommandBufferEncoderInfo : NSObject {
  Q _uniqueID;  // offset 8, size 8
  Q _globalTraceObjectID;  // offset 16, size 8
  @"NSString" _label;  // offset 24, size 8
  @"NSArray" _debugSignposts;  // offset 32, size 8
  q _errorState;  // offset 40, size 8
}
  - (void)dealloc;
  - (id)description;
  - (unsigned long long)globalTraceObjectID;
  - (id)label;
  - (void)setLabel:(id)a0;
  - (void)setUniqueID:(unsigned long long)a0;
  - (unsigned long long)uniqueID;
  - (id)debugSignposts;
  - (long long)errorState;
  - (void)setDebugSignposts:(id)a0;
  - (void)setErrorState:(long long)a0;
  - (void)setGlobalTraceObjectID:(unsigned long long)a0;
@end

@interface _MTLCommandEncoder : _MTLObjectWithLabel {
  @"<MTLDevice>" _device;  // offset 24, size 8
  @"_MTLCommandBuffer<MTLCommandBuffer>" _commandBuffer;  // offset 32, size 8
  Q _numThisEncoder;  // offset 40, size 8
  c _StatEnabled;  // offset 48, size 1
  Q _numCommands;  // offset 56, size 8
  Q _StatOptions;  // offset 64, size 8
  Q _StatLocations;  // offset 72, size 8
  Q _globalTraceObjectID;  // offset 80, size 8
  Q _labelTraceID;  // offset 88, size 8
  @"<MTLFence>" _progressFence;  // offset 96, size 8
  B _needsFrameworkAssistedErrorTracking;  // offset 104, size 1
  B _isProgressTrackingEncoder;  // offset 105, size 1
  @"NSMutableArray" _debugSignposts;  // offset 112, size 8
}
  - (void)dealloc;
  - (id)description;
  - (void)pushDebugGroup:(id)a0;
  - (void)setObjectBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setMeshSamplerStates:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setThreadgroupDistributionMode:(long long)a0;
  - (id)commandBuffer;
  - (id)device;
  - (unsigned long long)dispatchType;
  - (void)drawMeshThreadgroups:(?)a0 threadsPerObjectThreadgroup:(?)a1 threadsPerMeshThreadgroup:(?)a2;
  - (void)drawMeshThreadgroupsWithIndirectBuffer:(id)a0 indirectBufferOffset:(unsigned long long)a1 threadsPerObjectThreadgroup:(?)a2 threadsPerMeshThreadgroup:(?)a3;
  - (void)drawMeshThreads:(?)a0 threadsPerObjectThreadgroup:(?)a1 threadsPerMeshThreadgroup:(?)a2;
  - (void)endEncoding;
  - (id)endEncodingAndRetrieveProgramAddressTable;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)globalTraceObjectID;
  - (void)insertDebugSignpost:(id)a0;
  - (void)invalidateCompressedTexture:(id)a0;
  - (void)invalidateCompressedTexture:(id)a0 slice:(unsigned long long)a1 level:(unsigned long long)a2;
  - (unsigned long long)numThisCommand;
  - (void)popDebugGroup;
  - (void)setAccelerationStructure:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setBuffer:(id)a0 offset:(unsigned long long)a1 attributeStride:(unsigned long long)a2 atIndex:(unsigned long long)a3;
  - (void)setBufferOffset:(unsigned long long)a0 attributeStride:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 attributeStrides:(const unsigned long long *)a2 withRange:(_NSRange)a3;
  - (void)setBytes:(const void *)a0 length:(unsigned long long)a1 attributeStride:(unsigned long long)a2 atIndex:(unsigned long long)a3;
  - (void)setFragmentAccelerationStructure:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setMeshAccelerationStructure:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setMeshBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setMeshBufferOffset:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setMeshBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 withRange:(_NSRange)a2;
  - (void)setMeshBytes:(const void *)a0 length:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setMeshIntersectionFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setMeshIntersectionFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (void)setMeshSamplerState:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setMeshSamplerState:(id)a0 lodMinClamp:(float)a1 lodMaxClamp:(float)a2 atIndex:(unsigned long long)a3;
  - (void)setMeshSamplerStates:(const id *)a0 lodMinClamps:(const float *)a1 lodMaxClamps:(const float *)a2 withRange:(_NSRange)a3;
  - (void)setMeshTexture:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setMeshTextures:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setMeshVisibleFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setMeshVisibleFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (void)setObjectAccelerationStructure:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setObjectBufferOffset:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setObjectBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 withRange:(_NSRange)a2;
  - (void)setObjectBytes:(const void *)a0 length:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setObjectIntersectionFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setObjectIntersectionFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (void)setObjectSamplerState:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setObjectSamplerState:(id)a0 lodMinClamp:(float)a1 lodMaxClamp:(float)a2 atIndex:(unsigned long long)a3;
  - (void)setObjectSamplerStates:(const id *)a0 lodMinClamps:(const float *)a1 lodMaxClamps:(const float *)a2 withRange:(_NSRange)a3;
  - (void)setObjectSamplerStates:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setObjectTexture:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setObjectTextures:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setObjectThreadgroupMemoryLength:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setObjectVisibleFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setObjectVisibleFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (void)setThreadgroupDistributionModeWithClusterGroupIndex:(unsigned int)a0;
  - (void)setThreadgroupPackingDisabled:(char)a0;
  - (void)setTileAccelerationStructure:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setVertexAccelerationStructure:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setVertexBuffer:(id)a0 offset:(unsigned long long)a1 attributeStride:(unsigned long long)a2 atIndex:(unsigned long long)a3;
  - (void)setVertexBufferOffset:(unsigned long long)a0 attributeStride:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setVertexBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 attributeStrides:(const unsigned long long *)a2 withRange:(_NSRange)a3;
  - (void)setVertexBytes:(const void *)a0 length:(unsigned long long)a1 attributeStride:(unsigned long long)a2 atIndex:(unsigned long long)a3;
  - (void)useResidencySet:(id)a0;
  - (void)useResidencySets:(const id *)a0 count:(unsigned long long)a1;
  - (unsigned long long)getType;
  - (unsigned long long)getDriverUniqueID;
  - (void)incNumCommands;
  - (id)initWithCommandBuffer:(id)a0;
  - (void)memoryBarrierNotificationWithResources:(const id *)a0 count:(unsigned long long)a1;
  - (void)memoryBarrierNotificationWithScope:(unsigned long long)a0;
  // newSample  (undecoded encoding '^{MTLStatSampleRec=^vQ[0Q]}16@0:8': ran out of encoding)
  - (unsigned long long)numThisEncoder;
  - (void)preEndEncoding;
  - (void)setNumThisEncoder:(unsigned long long)a0;
@end

@interface _MTLCommandQueue : _MTLObjectWithLabel {
  @"_MTLDevice" _dev;  // offset 24, size 8
  @"NSMutableArray" _pendingQueue;  // offset 32, size 8
  @"NSMutableArray" _submittedQueue;  // offset 40, size 8
  {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} _pendingQueueLock;  // offset 48, size 64
  {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} _submittedQueueLock;  // offset 112, size 64
  @"NSObject<OS_dispatch_group>" _submittedGroup;  // offset 176, size 8
  @"NSObject<OS_dispatch_queue>" _commandQueueDispatch;  // offset 184, size 8
  @"NSObject<OS_dispatch_queue>" _completionQueueDispatch;  // offset 192, size 8
  @"NSObject<OS_dispatch_source>" _commandQueueEventSource;  // offset 200, size 8
  @"NSObject<OS_dispatch_semaphore>" _commandBufferSemaphore;  // offset 208, size 8
  i _backgroundTrackingPID;  // offset 216, size 4
  Q _globalTraceObjectID;  // offset 224, size 8
  Q _labelTraceID;  // offset 232, size 8
  c _profilingEnabled;  // offset 240, size 1
  @"<MTLLogState>" _logState;  // offset 248, size 8
  c _StatEnabled;  // offset 256, size 1
  Q _StatOptions;  // offset 264, size 8
  Q _StatLocations;  // offset 272, size 8
  Ai _numCommandBuffers;  // offset 280, size 4
  @? _perfSampleHandlerBlock;  // offset 288, size 8
  Q _listIndex;  // offset 296, size 8
  Q _numRequestedCounters;  // offset 304, size 8
  Q _numInternalSampleCounters;  // offset 312, size 8
  @"NSMutableDictionary" _counterInfo;  // offset 320, size 8
  Q _maxCommandBufferCount;  // offset 328, size 8
  Q _qosLevel;  // offset 336, size 8
  @"NSObject<OS_dispatch_queue>" _commitQueue;  // offset 344, size 8
  c _commitSynchronously;  // offset 352, size 1
  @"NSObject<OS_dispatch_queue>" _completionQueue;  // offset 360, size 8
  c _disableCrossQueueHazardTracking;  // offset 368, size 1
  c _executionEnabled;  // offset 369, size 1
  c _skipRender;  // offset 370, size 1
  c _openGLQueue;  // offset 371, size 1
  {CoreAnalyticsBacktraceInfo="nFrames"i"callstack"[32^v]} _commandQueueBacktraceInfo;  // offset 376, size 264
  c _hasLoggedTelemetry;  // offset 640, size 1
  @"NSObject<OS_dispatch_semaphore>" _presentScheduledSemaphore;  // offset 648, size 8
  c _forceImmediateSubmissionOnCommitThread;  // offset 656, size 1
  @"MTLPrivateDataTable" _privateDataTable;  // offset 664, size 8
  c _commitsWithQoS;  // offset 672, size 1
}
  - (void)dealloc;
  - (id)description;
  - (void)finish;
  - (unsigned long long)StatOptions;
  - (void)addInternalResidencySets:(id *)a0 count:(unsigned long long)a1;
  - (id)completionQueue;
  - (char)disableCrossQueueHazardTracking;
  - (id)initWithDevice:(id)a0;
  - (void)setCounterInfo:(id)a0;
  - (void)setStatOptions:(unsigned long long)a0;
  - (unsigned long long)StatLocations;
  - (void)setStatEnabled:(char)a0;
  - (void)addInternalResidencySet:(id)a0;
  - (void)addPerfSampleHandler:(id /* block */)a0;
  - (void)addResidencySet:(id)a0;
  - (void)addResidencySets:(id *)a0 count:(unsigned long long)a1;
  - (id)availableCounters;
  - (int)backgroundTrackingPID;
  - (id)commandBufferWithDescriptor:(id)a0;
  - (id)commitQueue;
  - (char)commitSynchronously;
  - (char)commitsWithQoS;
  - (id)counterInfo;
  - (void)dispatchAvailableCompletionNotifications;
  - (char)executionEnabled;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)getListIndex;
  - (unsigned long long)getStatLocations;
  - (unsigned long long)getStatOptions;
  - (unsigned long long)globalTraceObjectID;
  - (void)insertDebugCaptureBoundary;
  - (char)isOpenGLQueue;
  - (char)isProfilingEnabled;
  - (char)isStatEnabled;
  - (unsigned long long)maxCommandBufferCount;
  - (unsigned long long)numInternalSampleCounters;
  - (unsigned long long)numRequestedCounters;
  - (unsigned long long)qosLevel;
  - (void)removeInternalResidencySet:(id)a0;
  - (void)removeInternalResidencySets:(id *)a0 count:(unsigned long long)a1;
  - (void)removeResidencySet:(id)a0;
  - (void)removeResidencySets:(id *)a0 count:(unsigned long long)a1;
  - (int)requestCounters:(id)a0;
  - (int)requestCounters:(id)a0 withIndex:(unsigned long long)a1;
  - (void)setBackgroundTrackingPID:(int)a0;
  - (void)setExecutionEnabled:(char)a0;
  - (void)setLabel:(id)a0;
  - (void)setNumInternalSampleCounters:(unsigned long long)a0;
  - (void)setNumRequestedCounters:(unsigned long long)a0;
  - (void)setProfilingEnabled:(char)a0;
  - (void)setSkipRender:(char)a0;
  - (void)setStatLocations:(unsigned long long)a0;
  - (void)setSubmissionQueue:(id)a0;
  - (char)skipRender;
  - (id)subdivideCounterList:(id)a0;
  - (id)initWithDevice:(id)a0 descriptor:(id)a1;
  - (void)setListIndex:(unsigned long long)a0;
  - (char)_submitAvailableCommandBuffers;
  - (void)commandBufferDidComplete:(id)a0 startTime:(unsigned long long)a1 completionTime:(unsigned long long)a2 error:(id)a3;
  - (void)commitCommandBuffer:(id)a0 wake:(char)a1;
  - (void)completeCommandBuffers:(id *)a0 count:(unsigned long long)a1;
  - (void)createTelemetryWithLabel:(id)a0;
  - (void)enqueueCommandBuffer:(id)a0;
  - (unsigned long long)getAndIncrementNumCommandBuffers;
  - (char)getPrivateDataAndOffset:(id *)a0 privateDataOffset:(unsigned long long *)a1;
  - (id)initWithDevice:(id)a0 maxCommandBufferCount:(unsigned long long)a1;
  - (unsigned long long)internalCounterSampleSize;
  - (unsigned long long)numCommandBuffers;
  - (void)releasePrivateData:(id *)a0 privateDataOffset:(unsigned long long)a1;
  - (void)setPrivateData:(id)a0 privateDataOffset:(unsigned long long)a1 logState:(id)a2;
  - (char)submitCommandBuffer:(id)a0;
  - (void)submitCommandBuffers:(const id *)a0 count:(unsigned long long)a1;
@end

@interface _MTLComputePipelineState : NSObject {
  @"NSString" _label;  // offset 8, size 8
  @"<MTLDevice>" _device;  // offset 16, size 8
  @"MTLDebugInstrumentationData" _debugInstrumentationData;  // offset 24, size 8
  c _supportIndirectCommandBuffers;  // offset 32, size 1
  q _textureWriteRoundingMode;  // offset 40, size 8
  Q _resourceIndex;  // offset 48, size 8
  Q _gpuAddress;  // offset 56, size 8
}
  - (void)dealloc;
  - (id)description;
  - (unsigned long long)uniqueIdentifier;
  - (unsigned long long)allocatedSize;
  - (id)debugInstrumentationData;
  - (id)device;
  - (id)formattedDescription:(unsigned long long)a0;
  - (id)functionHandleWithFunction:(id)a0;
  - (unsigned int)getComputeKernelTelemetryID;
  - (unsigned long long)gpuAddress;
  - (unsigned long long)gpuHandle;
  - (MTLResourceID)gpuResourceID;
  - (unsigned long long)imageblockMemoryLengthForDimensions:(?)a0;
  - (id)label;
  - (id)newComputePipelineStateWithAdditionalBinaryFunctions:(id)a0 error:(id *)a1;
  - (id)newIntersectionFunctionTableWithDescriptor:(id)a0;
  - (id)newVisibleFunctionTableWithDescriptor:(id)a0;
  - (id)pipelineBinaries;
  - (unsigned long long)resourceIndex;
  - (void)setDebugInstrumentationData:(id)a0;
  - (long long)shaderValidation;
  - (long long)shaderValidationState;
  - (char)supportIndirectCommandBuffers;
  - (long long)textureWriteRoundingMode;
  - (id)initWithParent:(id)a0;
  - (id)initWithDevice:(id)a0 pipelineStateDescriptor:(id)a1;
  - (long long)textureWriteFPRoundingMode;
@end

@interface _MTLDebugCommandEncoder : _MTLCommandEncoder {
}
  - (void)IOLogBytes:(const char *)a0 length:(unsigned long long)a1;
  - (void)IOLog:(id)a0;
  - (void)kprintf:(id)a0;
  - (void)kprintfBytes:(const char *)a0 length:(unsigned long long)a1;
@end

@interface _MTLDepthStencilState : NSObject {
  @"<MTLDevice>" _device;  // offset 8, size 8
  @"NSString" _label;  // offset 16, size 8
}
  - (void)dealloc;
  - (id)description;
  - (id)device;
  - (id)formattedDescription:(unsigned long long)a0;
  - (id)label;
  - (char)readsDepth;
  - (char)readsStencil;
  - (char)writesDepth;
  - (char)writesStencil;
  - (id)initWithDevice:(id)a0 depthStencilDescriptor:(id)a1;
@end

@interface _MTLDevice : NSObject {
  {?="maxFramebufferStorageBits"I"linearTextureArrayAlignmentBytes"I"linearTextureArrayAlignmentSlice"I"maxTileBuffers"I"maxTileTextures"I"maxTileSamplers"I"maxTileInlineDataSize"I"minTilePixels"I"maxColorAttachments"I"maxVertexAttributes"I"maxVertexBuffers"I"maxVertexTextures"I"maxVertexSamplers"I"maxVertexInlineDataSize"I"maxInterpolants"I"maxFragmentBuffers"I"maxFragmentTextures"I"maxFragmentSamplers"I"maxFragmentInlineDataSize"I"maxComputeBuffers"I"maxComputeTextures"I"maxComputeSamplers"I"maxComputeInlineDataSize"I"maxComputeLocalMemorySizes"I"maxTotalComputeThreadsPerThreadgroup"I"maxComputeThreadgroupMemory"I"maxLineWidth"f"maxPointSize"f"maxVisibilityQueryOffset"I"padmaxBufferLength"I"minConstantBufferAlignmentBytes"I"minBufferNoCopyAlignmentBytes"I"maxTextureWidth1D"I"maxTextureWidth2D"I"maxTextureHeight2D"I"maxTextureWidth3D"I"maxTextureHeight3D"I"maxTextureDepth3D"I"maxTextureDimensionCube"I"maxTextureLayers"I"linearTextureAlignmentBytes"I"iosurfaceTextureAlignmentBytes"I"iosurfaceReadOnlyTextureAlignmentBytes"I"deviceLinearTextureAlignmentBytes"I"deviceLinearReadOnlyTextureAlignmentBytes"I"maxFunctionConstantIndices"I"maxComputeThreadgroupMemoryAlignmentBytes"I"maxInterpolatedComponents"I"maxTessellationFactor"I"maxIndirectBuffers"I"maxIndirectTextures"I"maxIndirectSamplers"I"maxIndirectSamplersPerDevice"I"maxFenceInstances"I"maxViewportCount"I"maxCustomSamplePositions"I"maxVertexAmplificationFactor"I"maxVertexAmplificationCount"I"maxTextureBufferWidth"I"maxComputeAttributes"I"maxIOCommandsInFlight"I"maxPredicatedNestingDepth"I"maxAccelerationStructureLevels"I"maxConstantBufferArguments"I"maxBufferLength"Q} _limits;  // offset 8, size 264
  ^v _supportedGPUFamilies;  // offset 272, size 8
  @"NSObject<OS_dispatch_queue>" _serialQueue;  // offset 280, size 8
  @"NSObject<OS_dispatch_queue>" _pipelineSerializationQueue;  // offset 288, size 8
  @"NSObject<OS_dispatch_queue>" _concurrentQueue;  // offset 296, size 8
  c _hasInitSerializationPaths;  // offset 304, size 1
  c _shaderDebugInfoCaching;  // offset 305, size 1
  ^{MTLCompilerConnectionManager=^^?iBi} _compilerConnectionManager;  // offset 312, size 8
  @"NSMutableArray" _progressTrackBufferStack;  // offset 320, size 8
  B _needsEncoderTypeMatchingProgressBlits;  // offset 328, size 1
  @"<MTLRenderPipelineState>" _progressTrackRenderPipeline;  // offset 336, size 8
  @"<MTLComputePipelineState>" _progressTrackComputePipeline;  // offset 344, size 8
  @"<MTLComputePipelineState>" _emulationObjectPrefixSumPSO;  // offset 352, size 8
  @"<MTLComputePipelineState>" _emulationNoObjectPrefixSumPSO;  // offset 360, size 8
  @"<MTLComputePipelineState>" _emulationMeshPrefixSum1PSO;  // offset 368, size 8
  @"<MTLComputePipelineState>" _emulationMeshPrefixSum2PSO;  // offset 376, size 8
  @"<MTLComputePipelineState>" _emulationMeshPrefixSum3PSO;  // offset 384, size 8
  @"MTLDeviceFeatureQueries" _featureQueries;  // offset 392, size 8
  @"MTLLogStateDescriptor" _logStateDescriptor;  // offset 400, size 8
  Q _globalTraceObjectID;  // offset 408, size 8
  Ai _commandQueueCount;  // offset 416, size 4
  AI _commandQueueID;  // offset 420, size 4
  {os_unfair_lock_s="_os_unfair_lock_opaque"I} _commandQueueWaitLock;  // offset 424, size 4
  @"NSMutableArray" _nextCommandQueueAllowedDateBuffer;  // offset 432, size 8
  I _kRateLimitCriticalCommandQueues;  // offset 440, size 4
  d _kRateLimitTimePenalty;  // offset 448, size 8
  B _kRateLimitEnabled;  // offset 456, size 1
  B _kRateLimitShouldOnlyLogOnce;  // offset 457, size 1
  ^v _libraryBuilder;  // offset 464, size 8
  ^{MTLPipelineLibraryBuilder=@@} _pipelineLibraryBuilder;  // offset 472, size 8
  ^v _pipelineCollection;  // offset 480, size 8
  @"NSString" _pipelineDescriptorsOutputFile;  // offset 488, size 8
  @"NSString" _librariesOutputDirectory;  // offset 496, size 8
  c _collectAllLibraries;  // offset 504, size 1
  c _gpuAssertionsEnabled;  // offset 505, size 1
  c _writableHeapsEnabled;  // offset 506, size 1
  @"MTLLoader" _dynamicLoader;  // offset 512, size 8
  {os_unfair_lock_s="_os_unfair_lock_opaque"I} _GPUBVHBuilderLock;  // offset 520, size 4
  @"MTLGPUBVHBuilder" _GPUBVHBuilder;  // offset 528, size 8
  @"MTLResourceListPool" _akIOResourceListPool;  // offset 536, size 8
  {once_flag="__state_"Q} _initProgressTrackingOnceToken;  // offset 544, size 8
  {once_flag="__state_"Q} _initMeshShaderEmulatorPrefixSumKernelsOnceToken;  // offset 552, size 8
  @"NSDictionary" _pluginData;  // offset 560, size 8
  @"NSObject<OS_dispatch_data>" _serializedPluginData;  // offset 568, size 8
  ^{MTLArchiveMapDB=^{MDB_env}IBB} _recompiledBinaryArchiveMap;  // offset 576, size 8
  ^{MTLArchiveUsageDB=^{MDB_env}IBB} _binaryArchiveUsage;  // offset 584, size 8
  B _isFirstParty;  // offset 592, size 1
  B _isPlugin;  // offset 593, size 1
  B _enableAssetUpgraderDaemon;  // offset 594, size 1
  @"MTLArchitecture" _architecture;  // offset 600, size 8
  {once_flag="__state_"Q} _initConnectionOnceToken;  // offset 608, size 8
  B _workaroundNewLibraryWithSourceImplicitInvariantPosition;  // offset 616, size 1
  B _workaroundNewLibraryWithSourceReplaceFastMathWithRelaxedMath;  // offset 617, size 1
  {once_flag="__state_"Q} _initDefaultLogState;  // offset 624, size 8
  c _shouldMaximizeConcurrentCompilation;  // offset 632, size 1
  @"<MTLLogState>" _defaultLogState;  // offset 640, size 8
  Q _commandBufferErrorOptions;  // offset 648, size 8
}
  - (void)dealloc;
  - (id)description;
  - (id)init;
  - (id)name;
  - (id).cxx_construct;
  - (id)serialQueue;
  - (id)vendorName;
  - (id)GPUBVHBuilder;
  - (char)isBCTextureCompressionSupported;
  - (unsigned long long)maxTileSamplers;
  - (unsigned long long)minConstantBufferAlignmentBytes;
  - (id)newCommandQueue;
  - (id)newDynamicLibraryFromURL:(id)a0 error:(id *)a1;
  - (void)newRenderPipelineStateWithDescriptor:(id)a0 options:(unsigned long long)a1 completionHandler:(id /* block */)a2;
  - (char)supportsBGR10A2;
  - (char)supportsFamily:(long long)a0;
  - (char)supportsInvariantVertexPosition;
  - (char)supportsMemorylessRenderTargets;
  - (char)supportsStreamingCodecSignaling;
  - (char)supportsViewportAndScissorArray;
  - (unsigned int)acceleratorPort;
  - (long long)defaultTextureWriteRoundingMode;
  - (unsigned long long)maxInterpolants;
  - (unsigned long long)maxTileTextures;
  - (id)newComputePipelineStateWithDescriptor:(id)a0 options:(unsigned long long)a1 reflection:(id *)a2 error:(id *)a3;
  - (id)newDynamicLibraryWithURL:(id)a0 error:(id *)a1;
  - (id)newLibraryWithDescriptor:(id)a0 error:(id *)a1;
  - (id)newSharedTextureWithDescriptor:(id)a0;
  - (char)supportsBufferWithAddressRanges;
  - (char)supportsIndirectDrawAndDispatch;
  - (char)supportsLargeFramebufferConfigs;
  - (char)supportsTextureOutOfBoundsReads;
  - (char)supportsWritableArrayOfTextures;
  - (id)_deviceWrapper;
  - (char)_registerInterestNotification;
  - (void)_removeRequested;
  - (void)_setDeviceWrapper:(id)a0;
  - (void)_wasRemoved;
  - (?)accelerationStructureSizesWithDescriptor:(id)a0;
  - (void)allowLibrariesFromOtherPlatforms;
  - (id)architecture;
  - (char)areBarycentricCoordsSupported;
  - (char)areGPUAssertionsEnabled;
  - (char)areProgrammableSamplePositionsSupported;
  - (char)areRasterOrderGroupsSupported;
  - (char)areWritableHeapsEnabled;
  - (unsigned long long)argumentBuffersSupport;
  - (unsigned long long)bufferRobustnessSupport;
  - (unsigned long long)commandBufferErrorOptions;
  - (unsigned long long)commandQueueLimit;
  - (void)compileVisibleFunction:(id)a0 withDescriptor:(id)a1 completionHandler:(id /* block */)a2;
  - (void)compileVisibleFunction:(id)a0 withDescriptor:(id)a1 destinationBinaryArchive:(id)a2 error:(id *)a3;
  - (void)compileVisibleFunction:(id)a0 withDescriptor:(id)a1 error:(id *)a2;
  - (void)compilerPropagatesThreadPriority:(bool)a0;
  - (void)convertSparsePixelRegions:(const ? *)a0 toTileRegions:(? *)a1 withTileSize:(?)a2 alignmentMode:(unsigned long long)a3 numRegions:(unsigned long long)a4;
  - (void)convertSparseTileRegions:(const ? *)a0 toPixelRegions:(? *)a1 withTileSize:(?)a2 numRegions:(unsigned long long)a3;
  - (id)counterSets;
  - (unsigned long long)currentCommandQueueCount;
  - (long long)currentPerformanceState;
  - (void)deserializeCompileTimeStats:(id)a0 addToDictionary:(id)a1;
  - (void)deserializeInstanceAccelerationStructure:(id)a0 fromBytes:(const void *)a1 primitiveAccelerationStructures:(id)a2 withDescriptor:(id)a3;
  - (id)deserializeInstanceAccelerationStructureFromBytes:(void *)a0 primitiveAccelerationStructures:(id)a1 withDescriptor:(id)a2;
  - (void)deserializePrimitiveAccelerationStructure:(id)a0 fromBytes:(const void *)a1 withDescriptor:(id)a2;
  - (id)deserializePrimitiveAccelerationStructureFromBytes:(void *)a0 withDescriptor:(id)a1;
  - (unsigned long long)deviceCreationFlags;
  - (unsigned long long)deviceLinearReadOnlyTextureAlignmentBytes;
  - (unsigned long long)deviceLinearTextureAlignmentBytes;
  - (char)deviceOrFeatureProfileSupportsFeatureSet:(unsigned long long)a0;
  - (char)deviceSupportsFeatureSet:(unsigned long long)a0;
  - (id)endCollectingPipelineDescriptors;
  - (id)familyName;
  - (id)formattedDescription:(unsigned long long)a0;
  - (os_unfair_lock_s *)getBVHBuilderLock;
  - (MTLCompilerConnectionManager *)getCompilerConnectionManager:(int)a0;
  - (void)getDefaultSamplePositions:(? *)a0 count:(unsigned long long)a1;
  - (id)getMostCompatibleArchitecture:(id)a0;
  - (id)getRawBVHBuilderPtr;
  - (void *)getShaderCacheKeys;
  - (unsigned long long)getSupportedCommandBufferErrorOptions;
  - (unsigned long long)globalTraceObjectID;
  - (?)heapAccelerationStructureSizeAndAlignWithDescriptor:(id)a0;
  - (?)heapAccelerationStructureSizeAndAlignWithSize:(unsigned long long)a0;
  - (IndirectArgumentBufferCapabilities)indirectArgumentBufferCapabilities;
  - (unsigned long long)iosurfaceReadOnlyTextureAlignmentBytes;
  - (unsigned long long)iosurfaceTextureAlignmentBytes;
  - (char)isASTCPixelFormatsSupported;
  - (char)isAnisoSampleFixSupported;
  - (char)isClampToHalfBorderSupported;
  - (char)isCompatibleWithAccelerationStructure:(?)a0;
  - (char)isCustomBorderColorSupported;
  - (char)isFixedLinePointFillDepthGradientSupported;
  - (char)isFloat32FilteringSupported;
  - (char)isFramebufferReadSupported;
  - (char)isLargeMRTSupported;
  - (char)isMagicMipmapSupported;
  - (char)isMsaa32bSupported;
  - (char)isPlacementHeapSupported;
  - (char)isQuadDataSharingSupported;
  - (char)isRGB10A2GammaSupported;
  - (char)isRTZRoundingSupported;
  - (char)isVendorSliceCompatibleWithDeploymentTarget:(unsigned int)a0 platform:(unsigned int)a1 sdkVersion:(unsigned int)a2 compilerPluginVersion:(unsigned int)a3;
  - (unsigned long long)latestSupportedGenericBVHVersion;
  - (?)libraryCacheStats;
  - (const ? *)limits;
  - (unsigned long long)linearTextureAlignmentBytes;
  - (unsigned long long)linearTextureArrayAlignmentBytes;
  - (unsigned long long)linearTextureArrayAlignmentSlice;
  - (id)loadDynamicLibrariesForComputeDescriptor:(id)a0 error:(id *)a1;
  - (id)loadDynamicLibrariesForComputeDescriptor:(id)a0 options:(unsigned long long)a1 error:(id *)a2;
  - (id)loadDynamicLibrariesForFunction:(id)a0 insertLibraries:(id)a1 error:(id *)a2;
  - (id)loadDynamicLibrariesForFunction:(id)a0 insertLibraries:(id)a1 options:(unsigned long long)a2 error:(id *)a3;
  - (id)lookupRecompiledBinaryArchive:(id)a0;
  - (unsigned long long)maxAccelerationStructureLevels;
  - (unsigned long long)maxAccelerationStructureTraversalDepth;
  - (unsigned long long)maxArgumentBufferSamplerCount;
  - (unsigned long long)maxColorAttachments;
  - (unsigned long long)maxComputeAttributes;
  - (unsigned long long)maxComputeBuffers;
  - (unsigned long long)maxComputeInlineDataSize;
  - (unsigned long long)maxComputeLocalMemorySizes;
  - (unsigned long long)maxComputeSamplers;
  - (unsigned long long)maxComputeTextures;
  - (unsigned long long)maxComputeThreadgroupMemory;
  - (unsigned long long)maxComputeThreadgroupMemoryAlignmentBytes;
  - (unsigned long long)maxConcurrentExecutingCompilationTasks;
  - (unsigned long long)maxConstantBufferArguments;
  - (unsigned long long)maxCustomSamplePositions;
  - (unsigned long long)maxFenceInstances;
  - (unsigned long long)maxFragmentBuffers;
  - (unsigned long long)maxFragmentInlineDataSize;
  - (unsigned long long)maxFragmentSamplers;
  - (unsigned long long)maxFragmentTextures;
  - (unsigned long long)maxFramebufferStorageBits;
  - (unsigned long long)maxFunctionConstantIndices;
  - (unsigned long long)maxIOCommandsInFlight;
  - (unsigned long long)maxIndirectBuffers;
  - (unsigned long long)maxIndirectSamplers;
  - (unsigned long long)maxIndirectSamplersPerDevice;
  - (unsigned long long)maxIndirectTextures;
  - (unsigned long long)maxInterpolatedComponents;
  - (float)maxLineWidth;
  - (float)maxPointSize;
  - (unsigned long long)maxPredicatedNestingDepth;
  - (unsigned long long)maxRasterizationRateLayerCount;
  - (unsigned long long)maxTessellationFactor;
  - (unsigned long long)maxTextureBufferWidth;
  - (unsigned long long)maxTextureDepth3D;
  - (unsigned long long)maxTextureDimensionCube;
  - (unsigned long long)maxTextureHeight2D;
  - (unsigned long long)maxTextureHeight3D;
  - (unsigned long long)maxTextureLayers;
  - (unsigned long long)maxTextureWidth1D;
  - (unsigned long long)maxTextureWidth2D;
  - (unsigned long long)maxTextureWidth3D;
  - (unsigned long long)maxTileBuffers;
  - (unsigned long long)maxTileInlineDataSize;
  - (unsigned long long)maxTotalComputeThreadsPerThreadgroup;
  - (unsigned long long)maxVertexAmplificationCount;
  - (unsigned long long)maxVertexAmplificationFactor;
  - (unsigned long long)maxVertexAttributes;
  - (unsigned long long)maxVertexBuffers;
  - (unsigned long long)maxVertexInlineDataSize;
  - (unsigned long long)maxVertexSamplers;
  - (unsigned long long)maxVertexTextures;
  - (unsigned long long)maxViewportCount;
  - (unsigned long long)maxVisibilityQueryOffset;
  - (unsigned int)maximumComputeSubstreams;
  - (unsigned long long)maximumConcurrentCompilationTaskCount;
  - (unsigned long long)minBufferNoCopyAlignmentBytes;
  - (unsigned long long)minLinearTextureAlignmentForPixelFormat:(unsigned long long)a0;
  - (unsigned long long)minLinearTextureBaseAddressAlignmentForDescriptor:(id)a0;
  - (unsigned long long)minLinearTexturePitchAlignmentForDescriptor:(id)a0 mustMatchExactly:(unsigned long long *)a1;
  - (unsigned long long)minTilePixels;
  - (unsigned long long)minimumLinearTextureAlignmentForPixelFormat:(unsigned long long)a0;
  - (id)motionEstimatorCapabilities;
  - (id)newAccelerationStructureWithBuffer:(id)a0 offset:(unsigned long long)a1;
  - (id)newAccelerationStructureWithBuffer:(id)a0 offset:(unsigned long long)a1 resourceIndex:(unsigned long long)a2;
  - (id)newAccelerationStructureWithDescriptor:(id)a0;
  - (id)newAccelerationStructureWithSize:(unsigned long long)a0;
  - (id)newAccelerationStructureWithSize:(unsigned long long)a0 resourceIndex:(unsigned long long)a1;
  - (id)newAccelerationStructureWithSize:(unsigned long long)a0 withDescriptor:(id)a1;
  - (id)newArgumentEncoderWithArguments:(id)a0;
  - (id)newArgumentEncoderWithArguments:(id)a0 structType:(id *)a1;
  - (id)newArgumentEncoderWithBufferBinding:(id)a0;
  - (id)newArgumentEncoderWithLayout:(id)a0;
  - (id)newBinaryArchiveWithDescriptor:(id)a0 error:(id *)a1;
  - (id)newBinaryLibraryWithOptions:(unsigned long long)a0 url:(id)a1 error:(id *)a2;
  - (id)newCommandQueueWithDescriptor:(id)a0;
  - (id)newCommandQueueWithMaxCommandBufferCount:(unsigned long long)a0;
  - (id)newComputePipelineDescriptorWithSerializedData:(id)a0 deserializationContext:(id)a1;
  - (void)newComputePipelineStateWithDescriptor:(id)a0 completionHandler:(id /* block */)a1;
  - (id)newComputePipelineStateWithDescriptor:(id)a0 error:(id *)a1;
  - (void)newComputePipelineStateWithDescriptor:(id)a0 options:(unsigned long long)a1 completionHandler:(id /* block */)a2;
  - (void)newComputePipelineStateWithFunction:(id)a0 completionHandler:(id /* block */)a1;
  - (id)newComputePipelineStateWithFunction:(id)a0 error:(id *)a1;
  - (void)newComputePipelineStateWithFunction:(id)a0 options:(unsigned long long)a1 completionHandler:(id /* block */)a2;
  - (id)newComputePipelineStateWithFunction:(id)a0 options:(unsigned long long)a1 reflection:(id *)a2 error:(id *)a3;
  - (id)newComputePipelineStateWithImageFilterFunctionsSPI:(id)a0 imageFilterFunctionInfo:(const ? *)a1 error:(id *)a2;
  - (id)newCounterSampleBufferWithDescriptor:(id)a0 error:(id *)a1;
  - (id)newDagStringWithGraphs:(id)a0;
  - (id)newDefaultLibrary;
  - (id)newDefaultLibraryWithBundle:(id)a0 error:(id *)a1;
  - (id)newDynamicLibrary:(id)a0 computeDescriptor:(id)a1 error:(id *)a2;
  - (id)newDynamicLibrary:(id)a0 error:(id *)a1;
  - (id)newDynamicLibraryWithDescriptor:(id)a0 error:(id *)a1;
  - (id)newDynamicLibraryWithURL:(id)a0 options:(unsigned long long)a1 error:(id *)a2;
  - (id)newEvent;
  - (id)newEventWithOptions:(long long)a0;
  - (id)newFunctionWithGLCoreIR:(void *)a0 functionType:(unsigned long long)a1;
  - (id)newFunctionWithGLCoreIR:(void *)a0 inputsDescription:(id)a1 functionType:(unsigned long long)a2;
  - (id)newFunctionWithGLESIR:(void *)a0 functionType:(unsigned long long)a1;
  - (id)newFunctionWithGLESIR:(void *)a0 inputsDescription:(id)a1 functionType:(unsigned long long)a2;
  - (id)newFunctionWithGLIR:(void *)a0 functionType:(unsigned long long)a1;
  - (id)newFunctionWithGLIR:(void *)a0 inputsDescription:(id)a1 functionType:(unsigned long long)a2;
  - (id)newIOCommandQueueWithDescriptor:(id)a0 error:(id *)a1;
  - (id)newIOFileHandleWithURL:(id)a0 compressionMethod:(long long)a1 error:(id *)a2;
  - (id)newIOFileHandleWithURL:(id)a0 error:(id *)a1;
  - (id)newIOHandleWithURL:(id)a0 compressionMethod:(long long)a1 error:(id *)a2;
  - (id)newIOHandleWithURL:(id)a0 compressionType:(long long)a1 error:(id *)a2;
  - (id)newIOHandleWithURL:(id)a0 error:(id *)a1;
  - (id)newLateEvalEvent;
  - (id)newLibraryWithCIFilters:(id)a0 imageFilterFunctionInfo:(const ? *)a1 error:(id *)a2;
  - (id)newLibraryWithDAG:(id)a0 functions:(id)a1 error:(id *)a2;
  - (id)newLibraryWithData:(id)a0 error:(id *)a1;
  - (void)newLibraryWithDescriptor:(id)a0 completionHandler:(id /* block */)a1;
  - (id)newLibraryWithDescriptorSPI:(id)a0 error:(id *)a1;
  - (id)newLibraryWithFile:(id)a0 error:(id *)a1;
  - (id)newLibraryWithImageFilterFunctionsSPI:(id)a0 imageFilterFunctionInfo:(const ? *)a1 error:(id *)a2;
  - (void)newLibraryWithSource:(id)a0 options:(id)a1 completionHandler:(id /* block */)a2;
  - (id)newLibraryWithSource:(id)a0 options:(id)a1 error:(id *)a2;
  - (void)newLibraryWithStitchedDescriptor:(id)a0 completionHandler:(id /* block */)a1;
  - (id)newLibraryWithStitchedDescriptor:(id)a0 error:(id *)a1;
  - (id)newLibraryWithStitchedDescriptorSPI:(id)a0 error:(id *)a1;
  - (id)newLibraryWithURL:(id)a0 error:(id *)a1;
  - (id)newLogStateWithDescriptor:(id)a0 error:(id *)a1;
  - (id)newPerformanceStateAssertion:(long long)a0 error:(id *)a1;
  - (id)newPipelineLibraryWithFilePath:(id)a0 error:(id *)a1;
  - (void)newPrecompiledComputePipelineStateWithDescriptor:(id)a0 options:(unsigned long long)a1 pipelineCache:(id)a2 completionHandler:(id /* block */)a3;
  - (void)newPrecompiledRenderPipelineStateWithDescriptor:(id)a0 options:(unsigned long long)a1 pipelineCache:(id)a2 completionHandler:(id /* block */)a3;
  - (id)newProfileWithExecutionSize:(unsigned long long)a0;
  - (id)newRasterizationRateMapWithDescriptor:(id)a0;
  - (id)newRenderPipelineDescriptorWithSerializedData:(id)a0 deserializationContext:(id)a1;
  - (void)newRenderPipelineStateWithDescriptor:(id)a0 completionHandler:(id /* block */)a1;
  - (id)newRenderPipelineStateWithDescriptor:(id)a0 error:(id *)a1;
  - (id)newRenderPipelineStateWithDescriptor:(id)a0 options:(unsigned long long)a1 reflection:(id *)a2 error:(id *)a3;
  - (void)newRenderPipelineStateWithMeshDescriptor:(id)a0 completionHandler:(id /* block */)a1;
  - (id)newRenderPipelineStateWithMeshDescriptor:(id)a0 error:(id *)a1;
  - (void)newRenderPipelineStateWithMeshDescriptor:(id)a0 options:(unsigned long long)a1 completionHandler:(id /* block */)a2;
  - (id)newRenderPipelineStateWithMeshDescriptor:(id)a0 options:(unsigned long long)a1 reflection:(id *)a2 error:(id *)a3;
  - (void)newRenderPipelineStateWithTileDescriptor:(id)a0 options:(unsigned long long)a1 completionHandler:(id /* block */)a2;
  - (id)newRenderPipelineStateWithTileDescriptor:(id)a0 options:(unsigned long long)a1 reflection:(id *)a2 error:(id *)a3;
  - (id)newResidencySetWithDescriptor:(id)a0 error:(id *)a1;
  - (id)newSharedEvent;
  - (id)newSharedEventWithHandle:(id)a0;
  - (id)newSharedEventWithMachPort:(unsigned int)a0;
  - (id)newSharedEventWithOptions:(long long)a0;
  - (id)newSharedTextureWithHandle:(id)a0;
  - (id)newSharedTextureWithHandle:(id)a0 withResourceIndex:(unsigned long long)a1;
  - (id)newStructTypeWithSerializedData:(id)a0;
  - (id)newTextureWithDescriptor:(id)a0 iosurface:(__IOSurface *)a1 plane:(unsigned long long)a2 slice:(unsigned long long)a3;
  - (id)newTextureWithSurface:(unsigned long long)a0 buffer:(unsigned long long)a1;
  - (id)newTileRenderPipelineDescriptorWithSerializedData:(id)a0 deserializationContext:(id)a1;
  - (id)newUncachedIOFileHandleWithURL:(id)a0 compressionMethod:(long long)a1 error:(id *)a2;
  - (id)newUncachedIOFileHandleWithURL:(id)a0 error:(id *)a1;
  - (id)newUncachedIOHandleWithURL:(id)a0 compressionType:(long long)a1 error:(id *)a2;
  - (id)newUncachedIOHandleWithURL:(id)a0 error:(id *)a1;
  - (?)pipelineCacheStats;
  - (id)pluginData;
  - (id)productName;
  - (unsigned long long)readWriteTextureSupport;
  - (unsigned long long)requiredLinearTextureBytesPerRowForDescriptor:(id)a0;
  - (char)requiresBFloat16Emulation;
  - (char)requiresMeshShaderEmulation;
  - (char)requiresRaytracingEmulation;
  - (void)sampleTimestamps:(unsigned long long *)a0 gpuTimestamp:(unsigned long long *)a1;
  - (unsigned long long)samplerReductionModeSupport;
  - (id)serializeComputePipelineDescriptor:(id)a0;
  - (id)serializeRenderPipelineDescriptor:(id)a0;
  - (id)serializeStructType:(id)a0;
  - (id)serializeStructType:(id)a0 version:(unsigned int)a1;
  - (id)serializeTileRenderPipelineDescriptor:(id)a0;
  - (void)setCommandBufferErrorOptions:(unsigned long long)a0;
  - (char)setCompilerProcessesCount:(int)a0;
  - (void)setGPUAssertionsEnabled:(char)a0;
  - (void)setPluginData:(id)a0;
  - (void)setRawBVHBuilderPtr:(id)a0;
  - (void)setShaderDebugInfoCaching:(char)a0;
  - (void)setShouldMaximizeConcurrentCompilation:(char)a0;
  - (void)setWritableHeapsEnabled:(char)a0;
  - (char)shaderDebugInfoCaching;
  - (char)shouldMaximizeConcurrentCompilation;
  - (unsigned long long)sparseTexturesSupport;
  - (unsigned long long)sparseTileSizeInBytes;
  - (unsigned long long)sparseTileSizeInBytesForSparsePageSize:(long long)a0;
  - (void)startCollectingPipelineDescriptors;
  - (void)startCollectingPipelineDescriptorsUsingPrefixForNames:(id)a0;
  - (char)supports2DLinearTexArraySPI;
  - (char)supports32BitFloatFiltering;
  - (char)supports32BitMSAA;
  - (char)supports32bpcMSAATextures;
  - (char)supports3DASTCTextures;
  - (char)supports3DBCTextures;
  - (char)supportsASTCHDRTextureCompression;
  - (char)supportsASTCTextureCompression;
  - (char)supportsAlphaYUVFormats;
  - (char)supportsAnisoSampleFix;
  - (char)supportsArgumentBuffers;
  - (char)supportsArgumentBuffersTier2;
  - (char)supportsArrayOfSamplers;
  - (char)supportsArrayOfTextures;
  - (char)supportsAtomicFloat;
  - (char)supportsAtomicUlongVoidMinMax;
  - (char)supportsBCTextureCompression;
  - (char)supportsBaseVertexInstanceDrawing;
  - (char)supportsBfloat16Buffers;
  - (char)supportsBfloat16Format;
  - (char)supportsBinaryArchives;
  - (char)supportsBinaryLibraries;
  - (char)supportsBlackOrWhiteSamplerBorderColors;
  - (char)supportsBufferBoundsChecking;
  - (char)supportsBufferPrefetchStatistics;
  - (char)supportsBufferWithIOSurface;
  - (char)supportsBufferlessClientStorageTexture;
  - (char)supportsCMPIndirectCommandBuffers;
  - (char)supportsColorSpaceConversionMatrixSelection;
  - (char)supportsCombinedMSAAStoreAndResolveAction;
  - (char)supportsCommandBufferJump;
  - (char)supportsCompressedTextureViewSPI;
  - (char)supportsComputeCompressedTextureWrite;
  - (char)supportsComputeMemoryBarrier;
  - (char)supportsConcurrentComputeDispatch;
  - (char)supportsConditionalLoadStore;
  - (char)supportsCounterSampling:(unsigned long long)a0;
  - (char)supportsCountingOcclusionQuery;
  - (char)supportsCustomBorderColor;
  - (char)supportsDeadlineProfile;
  - (char)supportsDepthClipMode;
  - (char)supportsDepthClipModeClampExtended;
  - (char)supportsDeviceCoherency;
  - (char)supportsDevicePartitioning;
  - (char)supportsDynamicAttributeStride;
  - (char)supportsDynamicControlPointCount;
  - (char)supportsDynamicLibraries;
  - (char)supportsExplicitVisibilityGroups;
  - (char)supportsExtendedSamplerLODBiasRange;
  - (char)supportsExtendedVertexFormats;
  - (char)supportsExtendedXR10Formats;
  - (char)supportsExtendedYUVFormats;
  - (char)supportsFP32TessFactors;
  - (char)supportsFastMathInfNaNPropagation;
  - (char)supportsFeatureSet:(unsigned long long)a0;
  - (char)supportsFillTexture;
  - (char)supportsFixedLinePointFillDepthGradient;
  - (char)supportsFloat16BCubicFiltering;
  - (char)supportsFloat16InfNanFiltering;
  - (char)supportsForceSeamsOnCubemaps;
  - (char)supportsForkJoin;
  - (char)supportsFragmentBufferWrites;
  - (char)supportsFragmentOnlyEncoders;
  - (char)supportsFunctionPointers;
  - (char)supportsFunctionPointersFromMesh;
  - (char)supportsFunctionPointersFromRender;
  - (char)supportsGFXIndirectCommandBuffers;
  - (char)supportsGPUStatistics;
  - (char)supportsGlobalVariableBindingInDylibs;
  - (char)supportsGlobalVariableBindings;
  - (char)supportsGlobalVariableRelocation;
  - (char)supportsGlobalVariableRelocationCompute;
  - (char)supportsGlobalVariableRelocationRender;
  - (char)supportsHeapAccelerationStructureAllocation;
  - (char)supportsHeapWithAddressRanges;
  - (char)supportsIABHashForTools;
  - (char)supportsImageBlockSampleCoverageControl;
  - (char)supportsImageBlocks;
  - (char)supportsIndirectStageInRegion;
  - (char)supportsIndirectTessellation;
  - (char)supportsIndirectTextures;
  - (char)supportsIndirectWritableTextures;
  - (char)supportsInt64;
  - (char)supportsInterchangeTiled;
  - (char)supportsLateEvalEvent;
  - (char)supportsLayeredRendering;
  - (char)supportsLimitedYUVFormats;
  - (char)supportsLinearTexture2DArray;
  - (char)supportsLinearTextureFromSharedBuffer;
  - (char)supportsLossyCompression;
  - (char)supportsMSAADepthResolve;
  - (char)supportsMSAADepthResolveFilter;
  - (char)supportsMSAAStencilResolve;
  - (char)supportsMSAAStencilResolveFilter;
  - (char)supportsMemoryOrderAtomics;
  - (char)supportsMeshRenderDynamicLibraries;
  - (char)supportsMeshShaders;
  - (char)supportsMeshShadersInICB;
  - (char)supportsMipLevelsSmallerThanBlockSize;
  - (char)supportsMirrorClampToEdgeSamplerMode;
  - (char)supportsMutableTier1ArgumentBuffers;
  - (char)supportsNativeHardwareFP16;
  - (char)supportsNonPrivateDepthStencilTextures;
  - (char)supportsNonPrivateMSAATextures;
  - (char)supportsNonSquareTileShaders;
  - (char)supportsNonUniformThreadgroupSize;
  - (char)supportsNonZeroTextureWriteLOD;
  - (char)supportsNorm16BCubicFiltering;
  - (char)supportsOpenCLTextureWriteSwizzles;
  - (char)supportsPacked32TextureBufferWrites;
  - (char)supportsPartialRenderMemoryBarrier;
  - (char)supportsPerPlaneCompression;
  - (char)supportsPerformanceStateAssertion;
  - (char)supportsPipelineLibraries;
  - (char)supportsPlacementHeaps;
  - (char)supportsPostDepthCoverage;
  - (char)supportsPrimitiveMotionBlur;
  - (char)supportsPrimitiveRestartOverride;
  - (char)supportsPrimitiveType:(unsigned long long)a0;
  - (char)supportsProgrammableBlending;
  - (char)supportsProgrammableSamplePositions;
  - (char)supportsPublicXR10Formats;
  - (char)supportsPullModelInterpolation;
  - (char)supportsQuadGroup;
  - (char)supportsQuadReduction;
  - (char)supportsQuadShufflesAndBroadcast;
  - (char)supportsQueryTextureLOD;
  - (char)supportsRGBA10A2Gamma;
  - (char)supportsRTZRounding;
  - (char)supportsRasterOrderGroups;
  - (char)supportsRasterOrderGroupsColorAttachment;
  - (char)supportsRasterizationRateMapWithLayerCount:(unsigned long long)a0;
  - (char)supportsRayTracingAccelerationStructureCPUDeserialization;
  - (char)supportsRayTracingBuffersFromTables;
  - (char)supportsRayTracingCurves;
  - (char)supportsRayTracingDirectIntersectionResultAccess;
  - (char)supportsRayTracingExtendedVertexFormats;
  - (char)supportsRayTracingGPUTableUpdateBuffers;
  - (char)supportsRayTracingICBs;
  - (char)supportsRayTracingIndirectInstanceAccelerationStructureBuild;
  - (char)supportsRayTracingMatrixLayout;
  - (char)supportsRayTracingMultiLevelInstancing;
  - (char)supportsRayTracingPerComponentMotionInterpolation;
  - (char)supportsRayTracingPerPrimitiveData;
  - (char)supportsRayTracingTraversalMetrics;
  - (char)supportsRaytracing;
  - (char)supportsRaytracingFromRender;
  - (char)supportsReadWriteBufferArguments;
  - (char)supportsReadWriteTextureArguments;
  - (char)supportsReadWriteTextureArgumentsTier2;
  - (char)supportsReadWriteTextureCubeArguments;
  - (char)supportsRelaxedTextureViewRequirements;
  - (char)supportsRenderDynamicLibraries;
  - (char)supportsRenderMemoryBarrier;
  - (char)supportsRenderPassWithoutRenderTarget;
  - (char)supportsRenderTargetTextureRotation;
  - (char)supportsRenderTextureWrites;
  - (char)supportsRenderToLinearTextures;
  - (char)supportsResourceDetachBacking;
  - (char)supportsResourceHeaps;
  - (char)supportsSIMDGroup;
  - (char)supportsSIMDGroupMatrix;
  - (char)supportsSIMDReduction;
  - (char)supportsSIMDShuffleAndFill;
  - (char)supportsSIMDShufflesAndBroadcast;
  - (char)supportsSRGBwrites;
  - (char)supportsSamplerAddressModeClampToHalfBorder;
  - (char)supportsSamplerCompareFunction;
  - (char)supportsSamplerReductionMode;
  - (char)supportsSeparateDepthStencil;
  - (char)supportsSeparateVisibilityAndShadingRate;
  - (char)supportsSetThreadgroupPackingDisabled;
  - (char)supportsShaderBarycentricCoordinates;
  - (char)supportsShaderLODAverage;
  - (char)supportsShaderMinLODClamp;
  - (char)supportsSharedFunctionTables;
  - (char)supportsSharedStorageHeapResources;
  - (char)supportsSharedStorageTextures;
  - (char)supportsSharedTextureHandles;
  - (char)supportsSparseDepthAttachments;
  - (char)supportsSparseHeaps;
  - (char)supportsSparseTextures;
  - (char)supportsStackOverflowErrorCode;
  - (char)supportsStatefulDynamicLibraries;
  - (char)supportsStencilFeedback;
  - (char)supportsTLS;
  - (char)supportsTessellation;
  - (char)supportsTexture2DMultisampleArray;
  - (char)supportsTextureCubeArray;
  - (char)supportsTextureSampleCount:(unsigned long long)a0;
  - (char)supportsTextureSwizzle;
  - (char)supportsTextureWriteFPRoundingMode:(long long)a0;
  - (char)supportsTextureWriteRoundingMode:(long long)a0;
  - (char)supportsTileShaders;
  - (char)supportsUnalignedVertexFetch;
  - (char)supportsVariableRateRasterization;
  - (char)supportsVertexAmplification;
  - (char)supportsVirtualSubstreams;
  - (char)supportsYCBCRFormats;
  - (char)supportsYCBCRFormats12;
  - (char)supportsYCBCRFormatsPQ;
  - (char)supportsYCBCRFormatsXR;
  - (char)supportsYCBCRPackedFormats12;
  - (char)supportsYCBCRPackedFormatsPQ;
  - (char)supportsYCBCRPackedFormatsXR;
  - (id)targetDeviceArchitecture;
  - (const MTLTargetDeviceArch *)targetDeviceInfo;
  - (void)unloadShaderCaches;
  - (char)validateDynamicLibrary:(id)a0 state:(char)a1 error:(id *)a2;
  - (char)validateDynamicLibraryDescriptor:(id)a0 error:(id *)a1;
  - (char)validateDynamicLibraryURL:(id)a0 error:(id *)a1;
  // writeMeshShaderEmulatorDataStructureHeader:meshShaderPSO:scalingFactor:  (undecoded encoding 'v40@0:8^{?=IIIIIIIIIIIIIIIIIIIIIIIIIIII[4I]}16@24Q32': ran out of encoding)
  - (id)_newDescriptorForSharedTexture:(__IOSurface *)a0;
  - (void)freeVisibleFunctionKey:(void *)a0 keySize:(unsigned long long)a1;
  - (id)pipelinePerformanceStatisticsWithTileVariant:(id)a0 compileTimeOutput:(id)a1;
  - (id)concurrentQueue;
  - (id)defaultLogState;
  - (void)freeComputeFunctionKey:(void *)a0 keySize:(unsigned long long)a1;
  - (void)initWorkarounds;
  - (id)newDynamicLibraryError:(unsigned long long)a0 message:(id)a1;
  - (id)pipelinePerformanceStatisticsWithVertexVariant:(id)a0 fragmentVariant:(id)a1;
  - (void)_decrementCommandQueueCount;
  - (void)_incrementCommandQueueCount;
  - (id)_newDynamicLibraryWithDescriptor:(id)a0 computeDescriptor:(id)a1 error:(id *)a2;
  - (void)_purgeDevice;
  - (bool)_rateLimitQueueCreation;
  - (void)addCompileTimeStatisticsForBinaryFunction:(const MTLBinaryRequestReply *)a0;
  - (id)akIOResourceListPool;
  - (id)allocResidencySet;
  - (id)compiler;
  - (void *)computeFunctionKeyWithComputePipelineDescriptor:(id)a0 options:(unsigned long long)a1 keySize:(unsigned long long *)a2;
  - (id)computeResourceBindingIndexRemappingTableWithVariant:(id)a0;
  - (id)computeVariantWithCompilerOutput:(id)a0 pipelineStatisticsOutput:(id)a1;
  - (void)deserializeInstanceAccelerationStructureFromBytes:(const void *)a0 toBuffer:(id)a1 primitiveAccelerationStructures:(id)a2 forAccelerationStructure:(id)a3;
  - (void)deserializePrimitiveAccelerationStructureFromBytes:(const void *)a0 toBuffer:(id)a1 forAccelerationStructure:(id)a2;
  - (void)dumpPipelineDescriptorsIfRequested;
  - (void *)fragmentFunctionKeyWithRenderPipelineDescriptor:(id)a0 options:(unsigned long long)a1 previousStateVariant:(id)a2 fragmentKeySize:(unsigned long long *)a3;
  - (id)fragmentResourceBindingIndexRemappingTableWithVariant:(id)a0;
  - (id)fragmentVariantWithCompilerOutput:(id)a0 pipelineStatisticsOutput:(id)a1;
  - (void)freeComputeLibraryKey:(void *)a0 libraryKeySize:(unsigned long long)a1;
  - (void)freeFragmentFunctionKey:(void *)a0 fragmentKeySize:(unsigned long long)a1;
  - (void)freeMeshFunctionDriverData:(void *)a0 meshFunctionDriverDataSize:(unsigned long long)a1;
  - (void)freeMeshFunctionKey:(void *)a0 meshKeySize:(unsigned long long)a1;
  - (void)freeObjectFunctionDriverData:(void *)a0 objectFunctionDriverDataSize:(unsigned long long)a1;
  - (void)freeObjectFunctionKey:(void *)a0 objectKeySize:(unsigned long long)a1;
  - (void)freeTileFunctionKey:(void *)a0 keySize:(unsigned long long)a1;
  - (void)freeTranslatedDriverCompilerOptions:(char * *)a0 compilerOptionsSize:(unsigned long long)a1;
  - (void)freeVertexFunctionDriverData:(void *)a0 vertexFunctionDriverDataSize:(unsigned long long)a1;
  - (void)freeVertexFunctionKey:(void *)a0 vertexKeySize:(unsigned long long)a1;
  - (char *)getComputeFunctionId:(const void *)a0 compilerOptions:(char * *)a1 compilerOptionsSize:(unsigned long long)a2;
  - (char *)getComputeFunctionId:(const void *)a0 function:(id)a1 compilerOptions:(char * *)a2 compilerOptionsSize:(unsigned long long)a3;
  - (void)getConstantSamplersBitmasks:(unsigned long long * *)a0 uniqueIdentifiers:(unsigned long long * *)a1 constantSamplerCount:(unsigned long long *)a2 forComputeVariant:(id)a3;
  - (void)getConstantSamplersBitmasks:(unsigned long long * *)a0 uniqueIdentifiers:(unsigned long long * *)a1 constantSamplerCount:(unsigned long long *)a2 forObjectVariant:(id)a3 meshVariant:(id)a4 fragmentVariant:(id)a5;
  - (void)getConstantSamplersBitmasks:(unsigned long long * *)a0 uniqueIdentifiers:(unsigned long long * *)a1 constantSamplerCount:(unsigned long long *)a2 forTileVariant:(id)a3;
  - (void)getConstantSamplersBitmasks:(unsigned long long * *)a0 uniqueIdentifiers:(unsigned long long * *)a1 constantSamplerCount:(unsigned long long *)a2 forVertexVariant:(id)a3 fragmentVariant:(id)a4;
  - (void)getConstantSamplersBitmasks:(unsigned long long * *)a0 uniqueIdentifiers:(unsigned long long * *)a1 constantSamplerCount:(unsigned long long *)a2 stride:(unsigned int *)a3 forComputeVariant:(id)a4;
  - (void)getConstantSamplersBitmasks:(unsigned long long * *)a0 uniqueIdentifiers:(unsigned long long * *)a1 constantSamplerCount:(unsigned long long *)a2 stride:(unsigned int *)a3 forObjectVariant:(id)a4 meshVariant:(id)a5 fragmentVariant:(id)a6;
  - (void)getConstantSamplersBitmasks:(unsigned long long * *)a0 uniqueIdentifiers:(unsigned long long * *)a1 constantSamplerCount:(unsigned long long *)a2 stride:(unsigned int *)a3 forTileVariant:(id)a4;
  - (void)getConstantSamplersBitmasks:(unsigned long long * *)a0 uniqueIdentifiers:(unsigned long long * *)a1 constantSamplerCount:(unsigned long long *)a2 stride:(unsigned int *)a3 forVertexVariant:(id)a4 fragmentVariant:(id)a5;
  - (char *)getFragmentFunctionId:(const void *)a0 compilerOptions:(char * *)a1 compilerOptionsSize:(unsigned long long)a2;
  - (char *)getIntersectionFunctionId:(const void *)a0 compilerOptions:(char * *)a1 compilerOptionsSize:(unsigned long long)a2;
  - (void *)getMeshFunctionDriverData:(const void *)a0 function:(id)a1 compilerOptions:(char * *)a2 nextStageVariant:(id)a3 driverDataSize:(unsigned long long *)a4;
  - (char *)getMeshFunctionId:(const void *)a0 compilerOptions:(char * *)a1 compilerOptionsSize:(unsigned long long)a2;
  - (void *)getObjectFunctionDriverData:(const void *)a0 function:(id)a1 compilerOptions:(char * *)a2 nextStageVariant:(id)a3 driverDataSize:(unsigned long long *)a4;
  - (char *)getObjectFunctionId:(const void *)a0 compilerOptions:(char * *)a1 compilerOptionsSize:(unsigned long long)a2;
  - (void *)getVertexFunctionDriverData:(const void *)a0 function:(id)a1 compilerOptions:(char * *)a2 nextStageVariant:(id)a3 driverDataSize:(unsigned long long *)a4;
  - (char *)getVertexFunctionId:(const void *)a0 compilerOptions:(char * *)a1 compilerOptionsSize:(unsigned long long)a2;
  - (char *)getVertexFunctionId:(const void *)a0 compilerOptions:(char * *)a1 compilerOptionsSize:(unsigned long long)a2 compiledFragmentVariant:(id)a3;
  - (char *)getVertexFunctionId:(const void *)a0 function:(id)a1 compilerOptions:(char * *)a2 compilerOptionsSize:(unsigned long long)a3 compiledFragmentVariant:(id)a4;
  - (char *)getVisibleFunctionId:(const void *)a0 compilerOptions:(char * *)a1 compilerOptionsSize:(unsigned long long)a2;
  - (void)initDefaultLogState;
  - (void)initFeatureQueries;
  - (void)initGPUFamilySupport;
  - (void)initLimits;
  - (void)initMeshShaderEmulatorPrefixSumKernels;
  - (void)initProgressTracking;
  - (void)initSerializationPaths;
  - (id)initWithAcceleratorPort:(unsigned int)a0;
  - (char)isCollectingLibraries;
  - (char)isCollectingPipelines;
  - (void *)libraryKeyWithComputePipelineDescriptor:(id)a0 options:(unsigned long long)a1 keySize:(unsigned long long *)a2;
  - (int)llvmVersion;
  - (void *)meshFunctionKeyWithRenderPipelineDescriptor:(id)a0 options:(unsigned long long)a1 nextStageVariant:(id)a2 meshKeySize:(unsigned long long *)a3;
  - (id)meshResourceBindingIndexRemappingTableWithVariant:(id)a0;
  - (id)newComputePipelineWithDescriptor:(id)a0 variant:(id)a1;
  - (id)newComputePipelineWithDescriptor:(id)a0 variant:(id)a1 errorMessage:(id *)a2;
  - (id)newComputeVariantWithCompilerOutput:(id)a0 pipelineStatisticsOutput:(id)a1;
  - (id)newFragmentVariantWithCompilerOutput:(id)a0 pipelineStatisticsOutput:(id)a1;
  - (id)newLibraryWithDescriptor:(id)a0 destinationBinaryArchive:(id)a1 error:(id *)a2;
  - (id)newLibraryWithFunctionArray:(id)a0 error:(id *)a1;
  - (id)newLibraryWithStitchedDescriptor:(id)a0 destinationBinaryArchive:(id)a1 error:(id *)a2;
  - (id)newMeshRenderPipelineDescriptorWithSerializedData:(id)a0 deserializationContext:(id)a1;
  - (id)newMeshVariantWithCompilerOutput:(id)a0 pipelineStatisticsOutput:(id)a1;
  - (id)newObjectVariantWithCompilerOutput:(id)a0 pipelineStatisticsOutput:(id)a1;
  - (id)newRasterizationRateMapWithScreenSize:(?)a0 layerCount:(unsigned long long)a1 layers:(const id *)a2;
  - (id)newRenderPipelineWithDescriptor:(id)a0 objectVariant:(id)a1 meshVariant:(id)a2 fragmentVariant:(id)a3 errorMessage:(id *)a4;
  - (id)newRenderPipelineWithDescriptor:(id)a0 vertexVariant:(id)a1 fragmentVariant:(id)a2;
  - (id)newRenderPipelineWithDescriptor:(id)a0 vertexVariant:(id)a1 fragmentVariant:(id)a2 errorMessage:(id *)a3;
  - (id)newRenderPipelineWithTileDescriptor:(id)a0 tileVariant:(id)a1 errorMessage:(id *)a2;
  - (id)newTileVariantWithCompilerOutput:(id)a0 pipelineStatisticsOutput:(id)a1 functionType:(unsigned long long)a2;
  - (char * *)newTranslatedDriverCompilerOptions:(id)a0 compilerOptionsSize:(unsigned long long *)a1;
  - (id)newVertexVariantWithCompilerOutput:(id)a0 pipelineStatisticsOutput:(id)a1;
  - (void *)objectFunctionKeyWithRenderPipelineDescriptor:(id)a0 options:(unsigned long long)a1 nextStageVariant:(id)a2 objectKeySize:(unsigned long long *)a3;
  - (id)objectResourceBindingIndexRemappingTableWithVariant:(id)a0;
  - (unsigned long long)optionsForPipelineLibrarySerialization;
  - (?)pipelineFlagsWithComputeVariant:(id)a0;
  - (?)pipelineFlagsWithObjectVariant:(id)a0 meshVariant:(id)a1 fragmentVariant:(id)a2;
  - (?)pipelineFlagsWithTileVariant:(id)a0;
  - (?)pipelineFlagsWithVertexVariant:(id)a0 fragmentVariant:(id)a1;
  - (id)pipelinePerformanceStatisticsWithComputeVariant:(id)a0;
  - (id)pipelinePerformanceStatisticsWithComputeVariant:(id)a0 compileTimeOutput:(id)a1;
  - (id)pipelinePerformanceStatisticsWithObjectVariant:(id)a0 meshVariant:(id)a1 fragmentVariant:(id)a2 objectCompileTimeOutput:(id)a3 meshCompileTimeOutput:(id)a4 fragmentCompileTimeOutput:(id)a5;
  - (id)pipelinePerformanceStatisticsWithVertexVariant:(id)a0 fragmentVariant:(id)a1 vertexCompileTimeOutput:(id)a2 fragmentCompileTimeOutput:(id)a3;
  - (id)prepareVisibleFunctionRequest:(id)a0 withDescriptor:(id)a1 sync:(bool)a2;
  - (void)recordBinaryArchiveUsage:(id)a0;
  - (void)registerComputePipelineDescriptor:(id)a0;
  - (void)registerMeshRenderPipelineDescriptor:(id)a0;
  - (void)registerRenderPipelineDescriptor:(id)a0;
  - (void)registerTileRenderPipelineDescriptor:(id)a0;
  // releaseCacheEntry:  (undecoded encoding 'v24@0:8^{MTLLibraryContainer=^{MTLPipelineCollection}Ai{?=[32C]}^{MTLLibraryData}@@@@@}16': unsupported encoding 'A')
  - (id)resolveCounters:(id)a0 withRange:(_NSRange)a1;
  - (id)serializeMeshRenderPipelineDescriptor:(id)a0;
  - (void)startCollectingPipelineDescriptorsFromLibrary:(id)a0 filePath:(id)a1;
  - (void *)tileFunctionKeyWithTilePipelineDescriptor:(id)a0 options:(unsigned long long)a1 keySize:(unsigned long long *)a2;
  - (id)tileResourceBindingIndexRemappingTableWithVariant:(id)a0;
  - (void *)vertexFunctionKeyWithRenderPipelineDescriptor:(id)a0 options:(unsigned long long)a1 nextStageVariant:(id)a2 vertexKeySize:(unsigned long long *)a3;
  - (id)vertexResourceBindingIndexRemappingTableWithVariant:(id)a0;
  - (id)vertexVariantWithCompilerOutput:(id)a0 pipelineStatisticsOutput:(id)a1;
  - (void *)visibleFunctionKey:(id)a0 withFunctionDescriptor:(id)a1 keySize:(unsigned long long *)a2;
  - (char)workaroundNewLibraryWithSourceImplicitInvariantPosition;
  - (char)workaroundNewLibraryWithSourceReplaceFastMathWithRelaxedMath;
  + (char)featureProfile:(unsigned long long)a0 supportsFeatureSet:(unsigned long long)a1;
  + (char)useNewMaxThreadsPerThreadgroupBehavior;
  + (char)useNewPreciseFunctionBehavior;
  + (char)useNewPrimitiveRestartBehavior;
@end

@interface _MTLDeviceFeatureQueries : MTLDeviceFeatureQueries {
  [207{?="name"@"NSString""requirement"q"supported"c}] _featureInfo;  // offset 216, size 4968
  c isAGX;  // offset 5184, size 1
  @"<MTLDeviceSPI>" _device;  // offset 5192, size 8
}
  - (id)initWithDevice:(id)a0;
  - (void)validate;
  - (char)familySupportsCommandBufferJump;
  - (char)familySupportsLimitedYUVFormats;
  - (char)familySupportsPostDepthCoverage;
  - (char)familySupportsRasterOrderGroups;
  - (char)familySupportsShaderMinLODClamp;
  - (id)nameForFeature:(long long)a0;
  - (char)familySupports32bpcMSAATextures;
  - (char)familySupportsCustomBorderColor;
  - (char)familySupportsPipelineLibraries;
  - (char)familySupportsPublicXR10Formats;
  - (char)familySupportsRayTracingAccelerationStructureCPUDeserialization;
  - (char)familySupportsVirtualSubstreams;
  - (char)familySupports2DLinearTexArraySPI;
  - (char)familySupports32BitFloatFiltering;
  - (char)familySupports32BitMSAA;
  - (char)familySupports3DASTCTextures;
  - (char)familySupports3DBCTextures;
  - (char)familySupportsASTCHDRTextureCompression;
  - (char)familySupportsASTCTextureCompression;
  - (char)familySupportsAlphaYUVFormats;
  - (char)familySupportsAnisoSampleFix;
  - (char)familySupportsArgumentBuffers;
  - (char)familySupportsArgumentBuffersTier2;
  - (char)familySupportsArrayOfSamplers;
  - (char)familySupportsArrayOfTextures;
  - (char)familySupportsAtomicFloat;
  - (char)familySupportsAtomicUlongVoidMinMax;
  - (char)familySupportsBCTextureCompression;
  - (char)familySupportsBGR10A2;
  - (char)familySupportsBaseVertexInstanceDrawing;
  - (char)familySupportsBfloat16Buffers;
  - (char)familySupportsBfloat16Format;
  - (char)familySupportsBinaryArchives;
  - (char)familySupportsBinaryLibraries;
  - (char)familySupportsBlackOrWhiteSamplerBorderColors;
  - (char)familySupportsBufferBoundsChecking;
  - (char)familySupportsBufferPrefetchStatistics;
  - (char)familySupportsBufferWithAddressRanges;
  - (char)familySupportsBufferWithIOSurface;
  - (char)familySupportsBufferlessClientStorageTexture;
  - (char)familySupportsCMPIndirectCommandBuffers;
  - (char)familySupportsColorSpaceConversionMatrixSelection;
  - (char)familySupportsCombinedMSAAStoreAndResolveAction;
  - (char)familySupportsCompressedTextureViewSPI;
  - (char)familySupportsComputeCompressedTextureWrite;
  - (char)familySupportsComputeMemoryBarrier;
  - (char)familySupportsConcurrentComputeDispatch;
  - (char)familySupportsConditionalLoadStore;
  - (char)familySupportsCountingOcclusionQuery;
  - (char)familySupportsDeadlineProfile;
  - (char)familySupportsDepthClipMode;
  - (char)familySupportsDepthClipModeClampExtended;
  - (char)familySupportsDeviceCoherency;
  - (char)familySupportsDevicePartitioning;
  - (char)familySupportsDynamicAttributeStride;
  - (char)familySupportsDynamicControlPointCount;
  - (char)familySupportsDynamicLibraries;
  - (char)familySupportsExplicitVisibilityGroups;
  - (char)familySupportsExtendedSamplerLODBiasRange;
  - (char)familySupportsExtendedVertexFormats;
  - (char)familySupportsExtendedXR10Formats;
  - (char)familySupportsExtendedYUVFormats;
  - (char)familySupportsFP32TessFactors;
  - (char)familySupportsFastMathInfNaNPropagation;
  - (char)familySupportsFillTexture;
  - (char)familySupportsFixedLinePointFillDepthGradient;
  - (char)familySupportsFloat16BCubicFiltering;
  - (char)familySupportsFloat16InfNanFiltering;
  - (char)familySupportsForceSeamsOnCubemaps;
  - (char)familySupportsForkJoin;
  - (char)familySupportsFragmentBufferWrites;
  - (char)familySupportsFragmentOnlyEncoders;
  - (char)familySupportsFunctionPointers;
  - (char)familySupportsFunctionPointersFromMesh;
  - (char)familySupportsFunctionPointersFromRender;
  - (char)familySupportsGFXIndirectCommandBuffers;
  - (char)familySupportsGPUStatistics;
  - (char)familySupportsGlobalVariableBindingInDylibs;
  - (char)familySupportsGlobalVariableBindings;
  - (char)familySupportsGlobalVariableRelocation;
  - (char)familySupportsGlobalVariableRelocationCompute;
  - (char)familySupportsGlobalVariableRelocationRender;
  - (char)familySupportsHeapAccelerationStructureAllocation;
  - (char)familySupportsHeapWithAddressRanges;
  - (char)familySupportsIABHashForTools;
  - (char)familySupportsImageBlockSampleCoverageControl;
  - (char)familySupportsImageBlocks;
  - (char)familySupportsIndirectDrawAndDispatch;
  - (char)familySupportsIndirectStageInRegion;
  - (char)familySupportsIndirectTessellation;
  - (char)familySupportsIndirectTextures;
  - (char)familySupportsIndirectWritableTextures;
  - (char)familySupportsInt64;
  - (char)familySupportsInterchangeTiled;
  - (char)familySupportsInvariantVertexPosition;
  - (char)familySupportsLargeFramebufferConfigs;
  - (char)familySupportsLateEvalEvent;
  - (char)familySupportsLayeredRendering;
  - (char)familySupportsLinearTexture2DArray;
  - (char)familySupportsLinearTextureFromSharedBuffer;
  - (char)familySupportsLossyCompression;
  - (char)familySupportsMSAADepthResolve;
  - (char)familySupportsMSAADepthResolveFilter;
  - (char)familySupportsMSAAStencilResolve;
  - (char)familySupportsMSAAStencilResolveFilter;
  - (char)familySupportsMemoryOrderAtomics;
  - (char)familySupportsMemorylessRenderTargets;
  - (char)familySupportsMeshRenderDynamicLibraries;
  - (char)familySupportsMeshShaders;
  - (char)familySupportsMeshShadersInICB;
  - (char)familySupportsMipLevelsSmallerThanBlockSize;
  - (char)familySupportsMirrorClampToEdgeSamplerMode;
  - (char)familySupportsMutableTier1ArgumentBuffers;
  - (char)familySupportsNativeHardwareFP16;
  - (char)familySupportsNonPrivateDepthStencilTextures;
  - (char)familySupportsNonPrivateMSAATextures;
  - (char)familySupportsNonSquareTileShaders;
  - (char)familySupportsNonUniformThreadgroupSize;
  - (char)familySupportsNonZeroTextureWriteLOD;
  - (char)familySupportsNorm16BCubicFiltering;
  - (char)familySupportsOpenCLTextureWriteSwizzles;
  - (char)familySupportsPacked32TextureBufferWrites;
  - (char)familySupportsPartialRenderMemoryBarrier;
  - (char)familySupportsPerPlaneCompression;
  - (char)familySupportsPerformanceStateAssertion;
  - (char)familySupportsPlacementHeaps;
  - (char)familySupportsPrimitiveMotionBlur;
  - (char)familySupportsPrimitiveRestartOverride;
  - (char)familySupportsProgrammableBlending;
  - (char)familySupportsProgrammableSamplePositions;
  - (char)familySupportsPullModelInterpolation;
  - (char)familySupportsQuadGroup;
  - (char)familySupportsQuadReduction;
  - (char)familySupportsQuadShufflesAndBroadcast;
  - (char)familySupportsQueryTextureLOD;
  - (char)familySupportsRGBA10A2Gamma;
  - (char)familySupportsRTZRounding;
  - (char)familySupportsRasterOrderGroupsColorAttachment;
  - (char)familySupportsRayTracingBuffersFromTables;
  - (char)familySupportsRayTracingCurves;
  - (char)familySupportsRayTracingDirectIntersectionResultAccess;
  - (char)familySupportsRayTracingExtendedVertexFormats;
  - (char)familySupportsRayTracingGPUTableUpdateBuffers;
  - (char)familySupportsRayTracingICBs;
  - (char)familySupportsRayTracingIndirectInstanceAccelerationStructureBuild;
  - (char)familySupportsRayTracingMatrixLayout;
  - (char)familySupportsRayTracingMultiLevelInstancing;
  - (char)familySupportsRayTracingPerComponentMotionInterpolation;
  - (char)familySupportsRayTracingPerPrimitiveData;
  - (char)familySupportsRayTracingTraversalMetrics;
  - (char)familySupportsRaytracingFromRender;
  - (char)familySupportsReadWriteBufferArguments;
  - (char)familySupportsReadWriteTextureArguments;
  - (char)familySupportsReadWriteTextureArgumentsTier2;
  - (char)familySupportsReadWriteTextureCubeArguments;
  - (char)familySupportsRelaxedTextureViewRequirements;
  - (char)familySupportsRenderDynamicLibraries;
  - (char)familySupportsRenderMemoryBarrier;
  - (char)familySupportsRenderPassWithoutRenderTarget;
  - (char)familySupportsRenderTargetTextureRotation;
  - (char)familySupportsRenderTextureWrites;
  - (char)familySupportsRenderToLinearTextures;
  - (char)familySupportsResourceDetachBacking;
  - (char)familySupportsResourceHeaps;
  - (char)familySupportsSIMDGroup;
  - (char)familySupportsSIMDGroupMatrix;
  - (char)familySupportsSIMDReduction;
  - (char)familySupportsSIMDShuffleAndFill;
  - (char)familySupportsSIMDShufflesAndBroadcast;
  - (char)familySupportsSRGBwrites;
  - (char)familySupportsSamplerAddressModeClampToHalfBorder;
  - (char)familySupportsSamplerCompareFunction;
  - (char)familySupportsSamplerReductionMode;
  - (char)familySupportsSeparateDepthStencil;
  - (char)familySupportsSeparateVisibilityAndShadingRate;
  - (char)familySupportsSetThreadgroupPackingDisabled;
  - (char)familySupportsShaderBarycentricCoordinates;
  - (char)familySupportsShaderLODAverage;
  - (char)familySupportsSharedFunctionTables;
  - (char)familySupportsSharedStorageHeapResources;
  - (char)familySupportsSharedStorageTextures;
  - (char)familySupportsSharedTextureHandles;
  - (char)familySupportsSparseDepthAttachments;
  - (char)familySupportsSparseHeaps;
  - (char)familySupportsSparseTextures;
  - (char)familySupportsStackOverflowErrorCode;
  - (char)familySupportsStatefulDynamicLibraries;
  - (char)familySupportsStencilFeedback;
  - (char)familySupportsStreamingCodecSignaling;
  - (char)familySupportsTLS;
  - (char)familySupportsTessellation;
  - (char)familySupportsTexture2DMultisampleArray;
  - (char)familySupportsTextureCubeArray;
  - (char)familySupportsTextureOutOfBoundsReads;
  - (char)familySupportsTextureSwizzle;
  - (char)familySupportsTileShaders;
  - (char)familySupportsUnalignedVertexFetch;
  - (char)familySupportsVariableRateRasterization;
  - (char)familySupportsVertexAmplification;
  - (char)familySupportsViewportAndScissorArray;
  - (char)familySupportsWritableArrayOfTextures;
  - (char)familySupportsYCBCRFormats;
  - (char)familySupportsYCBCRFormats12;
  - (char)familySupportsYCBCRFormatsPQ;
  - (char)familySupportsYCBCRFormatsXR;
  - (char)familySupportsYCBCRPackedFormats12;
  - (char)familySupportsYCBCRPackedFormatsPQ;
  - (char)familySupportsYCBCRPackedFormatsXR;
  - (long long)requirementForFeature:(long long)a0;
  - (char)supportForFeature:(long long)a0;
@end

@interface _MTLDeviceNotifier : NSObject {
  @? _handler;  // offset 8, size 8
}
  - (void)dealloc;
  - (id)initWithHandler:(id /* block */)a0;
  - (void)deviceWasAdded:(id)a0;
  - (void)deviceRemovalRequested:(id)a0;
  - (void)deviceWasRemoved:(id)a0;
@end

@interface _MTLDynamicLibrary : _MTLObjectWithLabel {
  @"NSString" _libraryPath;  // offset 24, size 8
  @"MTLDynamicLibraryContainer" _container;  // offset 32, size 8
  @"NSArray" _relocations;  // offset 40, size 8
  c _shaderValidationEnabled;  // offset 48, size 1
}
  - (void)dealloc;
  - (id)description;
  - (id)container;
  - (id)libraryPath;
  - (id)importedSymbols;
  - (void)setRelocations:(id)a0;
  - (id)binaryData;
  - (id)debugInstrumentationData;
  - (id)device;
  - (id)exportedFunctions;
  - (id)exportedVariables;
  - (id)formattedDescription:(unsigned long long)a0;
  - (id)importedLibraries;
  - (id)installName;
  // libraryUUID  (undecoded encoding 'r^{?=[32C]}16@0:8': ran out of encoding)
  - (id)reflectionData;
  - (id)relocations;
  - (char)serializeToURL:(id)a0 error:(id *)a1;
  - (char)serializeToURL:(id)a0 options:(unsigned long long)a1 error:(id *)a2;
  - (void)setDebugInstrumentationData:(id)a0;
  - (char)shaderValidationEnabled;
  - (id)airData;
  - (id)initWithLibrary:(id)a0 binaryData:(id)a1 device:(id)a2 error:(id *)a3;
  - (id)initWithURL:(id)a0 device:(id)a1 error:(id *)a2;
  - (id)initWithURL:(id)a0 device:(id)a1 options:(unsigned long long)a2 error:(id *)a3;
  + (unsigned int)dynamicLibraryTypeAtURL:(id)a0 device:(id)a1 error:(id *)a2;
@end

@interface _MTLFence : _MTLObjectWithLabel {
}
@end

@interface _MTLFunction : _MTLObjectWithLabel {
  @"<MTLDevice>" _device;  // offset 24, size 8
  Q _functionType;  // offset 32, size 8
  @"NSString" _name;  // offset 40, size 8
  ^v _libraryData;  // offset 48, size 8
  @ _vendorPrivate;  // offset 56, size 8
  @"NSArray" _vertexAttributes;  // offset 64, size 8
  @"NSArray" _functionConstants;  // offset 72, size 8
  @"NSDictionary" _functionConstantDictionary;  // offset 80, size 8
  Q _options;  // offset 88, size 8
  @"NSObject<OS_dispatch_data>" _precompiledOutput;  // offset 96, size 8
  @"MTLDebugInstrumentationData" _debugInstrumentationData;  // offset 104, size 8
  @"MTLType" _returnType;  // offset 112, size 8
  @"NSArray" _arguments;  // offset 120, size 8
  @"NSArray" _bindings;  // offset 128, size 8
  @"NSString" _unpackedFilePath;  // offset 136, size 8
  {?="key"[32C]} _functionConstantSpecializationHash;  // offset 144, size 32
  @"NSArray" _relocations;  // offset 176, size 8
  @"NSObject<OS_dispatch_data>" _reflectionData;  // offset 184, size 8
  @"NSArray" _importedSymbols;  // offset 192, size 8
  @"NSArray" _importedLibraries;  // offset 200, size 8
}
  - (void)dealloc;
  - (id)description;
  - (id)name;
  - (id)importedSymbols;
  - (unsigned long long)options;
  // bitCodeHash  (undecoded encoding 'r^{?=[32C]}16@0:8': ran out of encoding)
  - (id)bitcodeData;
  - (id)debugInstrumentationData;
  - (id)device;
  - (id)formattedDescription:(unsigned long long)a0;
  - (id)functionConstantsDictionary;
  - (id)functionHandle;
  - (unsigned long long)functionType;
  - (id)importedLibraries;
  - (id)newArgumentEncoderWithBufferIndex:(unsigned long long)a0;
  - (id)newArgumentEncoderWithBufferIndex:(unsigned long long)a0 pipelineLibrary:(id)a1;
  - (id)newArgumentEncoderWithBufferIndex:(unsigned long long)a0 reflection:(id *)a1;
  - (id)newArgumentEncoderWithBufferIndex:(unsigned long long)a0 reflection:(id *)a1 binaryArchives:(id)a2;
  - (id)newArgumentEncoderWithBufferIndex:(unsigned long long)a0 reflection:(id *)a1 pipelineLibrary:(id)a2;
  - (id)newFunctionWithPluginData:(id)a0 bitcodeType:(unsigned char)a1;
  - (id)reflectionWithOptions:(unsigned long long)a0;
  - (id)reflectionWithOptions:(unsigned long long)a0 binaryArchives:(id)a1;
  - (void)reflectionWithOptions:(unsigned long long)a0 completionHandler:(id /* block */)a1;
  - (id)reflectionWithOptions:(unsigned long long)a0 pipelineLibrary:(id)a1;
  - (void)setDebugInstrumentationData:(id)a0;
  - (id)unpackedFilePath;
  - (unsigned long long)bitCodeFileSize;
  // functionConstantSpecializationHash  (undecoded encoding 'r^{?=[32C]}16@0:8': ran out of encoding)
  - (unsigned int)functionRef;
  - (id)initWithName:(id)a0 type:(unsigned long long)a1 libraryData:(void *)a2 device:(id)a3;
  - (void *)libraryData;
  - (id)newArgumentEncoderWithBufferIndex:(unsigned long long)a0 reflection:(id *)a1 functionReflection:(id)a2;
  - (unsigned int)requiredLLVMVersion;
  - (void)setUnpackedFilePath:(id)a0;
  - (void)setVendorPrivate:(id)a0;
  - (id)vendorPrivate;
@end

@interface _MTLFunctionHandle : NSObject {
  Q _functionType;  // offset 8, size 8
  @"NSString" _name;  // offset 16, size 8
  @"<MTLDevice>" _device;  // offset 24, size 8
}
  - (void)dealloc;
  - (id)name;
  - (id)device;
  - (unsigned long long)functionType;
  - (id)initWithFunctionType:(unsigned long long)a0 name:(id)a1 device:(id)a2;
@end

@interface _MTLFunctionInternal : _MTLFunction {
  {MTLFunctionData="bitCodeOffset"Q"bitCodeFileSize"Q"publicArgumentsOffset"Q"privateArgumentsOffset"Q"sourceArchiveOffset"Q"reflectionDataOffset"Q"airMajorVersion"S"airMinorVersion"S"languageMajorVersion"S"languageMinorVersion"S"bitcodeHash"{?="key"[32C]}"bitcodeType"C"pluginData"@"NSData""renderTargetArrayIndexType"C"patchType"b2"controlPointCount"b6"functionInputs"@"NSObject<OS_dispatch_data>""baseFunctionHash"{?="key"[32C]}"airScript"@"NSObject<OS_dispatch_data>"} _functionData;  // offset 208, size 160
  C _publicMetadataInitialized;  // offset 368, size 1
  C _privateMetadataInitialized;  // offset 369, size 1
  C _sourceArchiveMetadataInitialized;  // offset 370, size 1
  C _stitchableFunctionMetadataInitialized;  // offset 371, size 1
  ^v _programObject;  // offset 376, size 8
  @"NSString" _filePath;  // offset 384, size 8
  q _lineNumber;  // offset 392, size 8
  @"NSString" _inheritedLibraryPath;  // offset 400, size 8
  @"NSObject<OS_dispatch_queue>" _functionQueue;  // offset 408, size 8
  {shared_ptr<TrackingData>="__ptr_"^{TrackingData}"__cntrl_"^{__shared_weak_count}} _trackingData;  // offset 416, size 16
}
  - (void)dealloc;
  - (void).cxx_destruct;
  - (id)arguments;
  - (id).cxx_construct;
  - (void)setArguments:(id)a0;
  - (id)importedSymbols;
  - (void)setRelocations:(id)a0;
  - (id)bindings;
  // bitCodeHash  (undecoded encoding 'r^{?=[32C]}16@0:8': ran out of encoding)
  - (unsigned char)bitcodeType;
  - (id)filePath;
  - (id)functionConstantsDictionary;
  - (id)functionInputs;
  - (id)importedLibraries;
  - (long long)lineNumber;
  - (id)newFunctionWithPluginData:(id)a0 bitcodeType:(unsigned char)a1;
  - (long long)patchControlPointCount;
  - (unsigned long long)patchType;
  - (id)pluginData;
  - (id)precompiledOutput;
  - (id)reflectionData;
  - (id)relocations;
  - (unsigned long long)renderTargetArrayIndexType;
  - (id)returnType;
  - (void)setFilePath:(id)a0;
  - (void)setPluginData:(id)a0;
  - (id)stageInputAttributes;
  - (id)unpackedFilePath;
  - (id)vertexAttributes;
  - (void)setOptions:(unsigned long long)a0;
  - (void)setReturnType:(id)a0;
  - (unsigned long long)bitCodeFileSize;
  - (void)setBitcodeType:(unsigned char)a0;
  - (SpecializedFunctionTrackingData *)specializedFunctionTrackingData;
  - (id)airScript;
  // baseFunctionHash  (undecoded encoding '{?=[32C]}16@0:8': ran out of encoding)
  - (unsigned long long)bitCodeOffset;
  - (id)bitcodeDataInternal;
  - (id)functionConstants;
  // functionData  (undecoded encoding 'r^{MTLFunctionData=QQQQQQSSSS{?=[32C]}C@Cb2b6@{?=[32C]}@}16@0:8': ran out of encoding)
  - (id)inheritedLibraryPath;
  // initWithName:type:libraryData:functionData:device:  (undecoded encoding '@56@0:8@16Q24^v32^{MTLFunctionData=QQQQQQSSSS{?=[32C]}C@Cb2b6@{?=[32C]}@}40@48': ran out of encoding)
  // initWithName:type:libraryData:functionData:inheritedLibraryPath:device:  (undecoded encoding '@64@0:8@16Q24^v32^{MTLFunctionData=QQQQQQSSSS{?=[32C]}C@Cb2b6@{?=[32C]}@}40@48@56': ran out of encoding)
  - (void)initializePrivateMetadata;
  - (void)initializePublicMetadata;
  - (void)initializeSourceArchive;
  - (void)initializeStitchableFunctionMetadata;
  - (char)needsFunctionConstantValues;
  - (id)newSpecializedFunctionWithDescriptor:(id)a0 destinationArchive:(id)a1 functionCache:(id)a2 error:(id *)a3;
  - (void)newSpecializedFunctionWithDescriptor:(id)a0 destinationArchive:(id)a1 functionCache:(id)a2 sync:(bool)a3 completionHandler:(id /* block */)a4;
  - (void *)programObject;
  - (unsigned int)requiredLLVMVersion;
  // setFunctionConstantSpecializationHash:  (undecoded encoding 'v24@0:8r^{?=[32C]}16': ran out of encoding)
  - (void)setFunctionConstants:(id)a0;
  - (void)setLineNumber:(long long)a0;
  - (void)setPrecompiledOutput:(id)a0;
  - (void)setSourceArchiveOffset:(unsigned long long)a0;
  - (void)setStageInputAttributes:(id)a0;
  - (void)setTrackingData:(shared_ptr<TrackingData>)a0;
  - (void)setUnpackedFilePath:(id)a0;
  - (void)setVertexAttributes:(id)a0;
  - (unsigned long long)sourceArchiveOffset;
  - (id)specializationAirScript;
  // specializedFunctionHash:requestData:airScript:constants:specializedName:privateFunctions:completionHandler:  (undecoded encoding 'B72@0:8^{?=[32C]}16^@24^@32@40@48@56@?64': ran out of encoding)
  - (void *)stitchedLibraryTrackingData;
  - (id)stitchingAirScript;
  // storeTrackingDataWithDescriptor:function:variantHash:  (undecoded encoding 'v40@0:8@16@24r^{?=[32C]}32': ran out of encoding)
@end

@interface _MTLFunctionLogDebugLocation : NSObject {
  @"MTLDebugLocation" _debugLocation;  // offset 8, size 8
  @"NSURL" _URL;  // offset 16, size 8
}
  - (void)dealloc;
  - (id)description;
  - (id)URL;
  - (id)functionName;
  - (id)initWithDebugLocation:(id)a0;
  - (unsigned long long)column;
  - (unsigned long long)line;
@end

@interface _MTLHeap : _MTLAllocation {
  Q _heapResourceOptions;  // offset 32, size 8
  q _heapType;  // offset 40, size 8
  Q _gpuAddress;  // offset 48, size 8
}
  - (id)description;
  - (id)init;
  - (long long)type;
  - (unsigned long long)resourceOptions;
  - (unsigned long long)allocatedSize;
  - (unsigned long long)cpuCacheMode;
  - (char)detachBacking;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)gpuAddress;
  - (unsigned long long)hazardTrackingMode;
  - (unsigned long long)memoryPoolId;
  - (id)newAccelerationStructureWithDescriptor:(id)a0;
  - (id)newAccelerationStructureWithDescriptor:(id)a0 offset:(unsigned long long)a1;
  - (id)newAccelerationStructureWithSize:(unsigned long long)a0;
  - (id)newAccelerationStructureWithSize:(unsigned long long)a0 offset:(unsigned long long)a1;
  - (id)newAccelerationStructureWithSize:(unsigned long long)a0 offset:(unsigned long long)a1 resourceIndex:(unsigned long long)a2;
  - (id)newAccelerationStructureWithSize:(unsigned long long)a0 resourceIndex:(unsigned long long)a1;
  - (id)newBufferWithLength:(unsigned long long)a0 options:(unsigned long long)a1 offset:(unsigned long long)a2;
  - (id)newTextureWithDescriptor:(id)a0 offset:(unsigned long long)a1;
  - (char)replaceBackingWithRanges:(id)a0 readOnly:(char)a1;
  - (unsigned long long)storageMode;
  - (unsigned long long)unfilteredResourceOptions;
  - (id)initWithType:(long long)a0 options:(unsigned long long)a1;
  - (id)newBufferWithLength:(unsigned long long)a0 options:(unsigned long long)a1 atOffset:(unsigned long long)a2;
  - (id)newTextureWithDescriptor:(id)a0 atOffset:(unsigned long long)a1;
@end

@interface _MTLIOAccelMTLEvent : IOAccelMTLEvent {
  @"MTLIOAccelDevice<MTLDevice>" _device;  // offset 40, size 8
  Q _labelTraceID;  // offset 48, size 8
  @"NSString" _label;  // offset 56, size 8
  {os_unfair_lock_s="_os_unfair_lock_opaque"I} _labelLock;  // offset 64, size 4
  c _enableBarrier;  // offset 68, size 1
}
  - (void)dealloc;
  - (id)initWithDevice:(id)a0;
  - (id)device;
  - (char)enableBarrier;
  - (id)label;
  - (void)setEnableBarrier:(char)a0;
  - (void)setLabel:(id)a0;
  - (id)initWithDevice:(id)a0 options:(long long)a1;
  - (id)retainedLabel;
@end

@interface _MTLIOCommandBuffer : _MTLObjectWithLabel {
  @"<MTLIOScratchBuffer>" _currentStagingBuffer;  // offset 24, size 8
  Q _currentStagingBufferRemainingBytes;  // offset 32, size 8
  Q _currentStagingBufferOffset;  // offset 40, size 8
  @"MTLResourceList" _resourceList;  // offset 48, size 8
  c _retained;  // offset 56, size 1
  c _enqueued;  // offset 57, size 1
  Q _labelTraceID;  // offset 64, size 8
  q _status;  // offset 72, size 8
  @"_MTLIOCommandQueue" _queue;  // offset 80, size 8
  ^{MTLIOCommandList=^{MTLIOCommand}QQQI{os_unfair_lock_s=I}BBB@@@@} commandList;  // offset 88, size 8
  ^{MTLIODispatch=^{MTLIODispatch}@?} _completedDispatchList;  // offset 96, size 8
  ^{MTLIODispatch=^{MTLIODispatch}@?} _completedDispatchListTail;  // offset 104, size 8
  B _completedCallbacksDone;  // offset 112, size 1
  {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} _mutex;  // offset 120, size 64
  {_opaque_pthread_cond_t="__sig"q"__opaque"[40c]} _cond;  // offset 184, size 48
  I _pendingCommands;  // offset 232, size 4
  {vector<id<MTLIOScratchBuffer>, std::allocator<id<MTLIOScratchBuffer>>>="__begin_"^@"__end_"^@"__end_cap_"{__compressed_pair<id<MTLIOScratchBuffer> *, std::allocator<id<MTLIOScratchBuffer>>>="__value_"^@}} _activeScratchBuffers;  // offset 240, size 24
  {vector<id<MTLIOScratchBuffer>, std::allocator<id<MTLIOScratchBuffer>>>="__begin_"^@"__end_"^@"__end_cap_"{__compressed_pair<id<MTLIOScratchBuffer> *, std::allocator<id<MTLIOScratchBuffer>>>="__value_"^@}} _poolScratchBuffers;  // offset 264, size 24
  @"NSError" error;  // offset 288, size 8
}
  - (void)dealloc;
  - (void).cxx_destruct;
  - (id)error;
  - (id).cxx_construct;
  - (void)enqueue;
  - (void)pushDebugGroup:(id)a0;
  - (void)barrier;
  - (void)addBarrier;
  - (void)addCompletedHandler:(id /* block */)a0;
  - (void)commit;
  - (void)copyStatusToBuffer:(id)a0 offset:(unsigned long long)a1;
  - (void)encodeSignalEvent:(id)a0 value:(unsigned long long)a1;
  - (void)encodeWaitForEvent:(id)a0 value:(unsigned long long)a1;
  - (unsigned long long)globalTraceObjectID;
  - (bool)isCommitted;
  - (void)loadBuffer:(id)a0 offset:(unsigned long long)a1 size:(unsigned long long)a2 handle:(id)a3 handleOffset:(unsigned long long)a4;
  - (void)loadBuffer:(id)a0 offset:(unsigned long long)a1 size:(unsigned long long)a2 sourceHandle:(id)a3 sourceHandleOffset:(unsigned long long)a4;
  - (void)loadBytes:(void *)a0 size:(unsigned long long)a1 sourceHandle:(id)a2 sourceHandleOffset:(unsigned long long)a3;
  - (void)loadTexture:(id)a0 slice:(unsigned long long)a1 level:(unsigned long long)a2 size:(?)a3 bytesPerRow:(unsigned long long)a4 bytesPerImage:(unsigned long long)a5 dstOrigin:(?)a6 handle:(id)a7 handleOffset:(unsigned long long)a8;
  - (void)loadTexture:(id)a0 slice:(unsigned long long)a1 level:(unsigned long long)a2 size:(?)a3 sourceBytesPerRow:(unsigned long long)a4 sourceBytesPerImage:(unsigned long long)a5 destinationOrigin:(?)a6 sourceHandle:(id)a7 sourceHandleOffset:(unsigned long long)a8;
  - (void)popDebugGroup;
  - (void)signalEvent:(id)a0 value:(unsigned long long)a1;
  - (long long)status;
  - (void)tryCancel;
  - (void)waitForEvent:(id)a0 value:(unsigned long long)a1;
  - (void)waitUntilCompleted;
  - (id)initWithQueue:(id)a0;
  - (void)clearScratchBufferLists;
  - (void)createCommandListWithResourcePool:(id)a0;
  - (void)didCompleteWithStatus:(long long)a0;
  - (MTLIOCommandList *)getCommandList;
  - (id)getReusableScratchBuffer:(unsigned long long)a0;
  - (id)initWithQueue:(id)a0 resourceList:(id)a1 retained:(char)a2;
  - (void)reuseActiveScratchBuffers;
@end

@interface _MTLIOCommandQueue : _MTLObjectWithLabel {
  q _type;  // offset 24, size 8
  q _priority;  // offset 32, size 8
  @"NSObject<OS_dispatch_queue>" _commitQueue;  // offset 40, size 8
  Q _maxWorkerThreads;  // offset 48, size 8
  @"MTLResourceListPool" _resourceListPool;  // offset 56, size 8
  @"NSObject<OS_dispatch_semaphore>" _commandBufferSemaphore;  // offset 64, size 8
  {_opaque_pthread_cond_t="__sig"q"__opaque"[40c]} cmdCvar;  // offset 72, size 48
  {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} cmdMutex;  // offset 120, size 64
  @"NSObject<OS_dispatch_queue>" _followonQueue;  // offset 184, size 8
  Q _labelTraceID;  // offset 192, size 8
  @"<MTLDevice>" _device;  // offset 200, size 8
  @"<MTLCommandQueue>" _gpuQueue;  // offset 208, size 8
  @"<MTLSharedEvent>" _gpuEvent;  // offset 216, size 8
  @"MTLSharedEventListener" _eventSignalListener;  // offset 224, size 8
  {MTLIOCommandQueueCommandList="activeq"{?="tqh_first"^{MTLIOCommandQueueCommand}"tqh_last"^^{MTLIOCommandQueueCommand}}"lock"^{_opaque_pthread_mutex_t}"cond"^{_opaque_pthread_cond_t}"queue"@"_MTLIOCommandQueue""exit"B} _commandList;  // offset 232, size 48
  {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} _completeQueueMutex;  // offset 280, size 64
  @"NSMutableArray" _completeQueue;  // offset 344, size 8
  @"<MTLIOScratchBufferAllocator>" _scratchBufferAllocator;  // offset 352, size 8
  c _usesPooledScratchBufferAllocator;  // offset 360, size 1
  @"NSString" description;  // offset 368, size 8
  # superclass;  // offset 376, size 8
  Q hash;  // offset 384, size 8
}
  - (void)dealloc;
  - (id)description;
  - (unsigned long long)hash;
  - (Class)superclass;
  - (void)barrier;
  - (id)commandBuffer;
  - (id)commandBufferWithUnretainedReferences;
  - (id)device;
  - (void)enqueueBarrier;
  - (unsigned long long)globalTraceObjectID;
  - (id)scratchBufferAllocator;
  - (id)initWithDevice:(id)a0 descriptor:(id)a1;
  - (void)commit:(id)a0;
  - (void)didComplete:(id)a0 withStatus:(long long)a1;
  - (id)eventSignalListener;
  - (id)gpuEvent;
  - (id)gpuQueue;
  - (void)kickAllocatorCleanupQueue;
  - (void)launchIOWorkerThreads;
  - (void)returnActiveScratchBuffersToPool;
@end

@interface _MTLIOHandleCompressed : _MTLObjectWithLabel {
  @"<MTLDevice>" _device;  // offset 24, size 8
  i _fd;  // offset 32, size 4
  Q _labelTraceID;  // offset 40, size 8
  ^v _handle;  // offset 48, size 8
}
  - (void)dealloc;
  - (unsigned long long)length;
  - (long long)decompress:(void *)a0 size:(unsigned long long)a1 offset:(unsigned long long)a2 stagingBuffer:(void *)a3 stagingBufferSize:(unsigned long long)a4;
  - (unsigned long long)getHandleOffset:(unsigned long long)a0 offset:(unsigned long long)a1;
  - (unsigned long long)globalTraceObjectID;
  - (long long)read:(void *)a0 size:(unsigned long long)a1 offset:(unsigned long long)a2 stagingBuffer:(void *)a3 stagingBufferSize:(unsigned long long)a4;
  - (long long)read:(void *)a0 size:(unsigned long long)a1 offset:(unsigned long long)a2 stagingBuffer:(void *)a3 stagingBufferSize:(unsigned long long)a4 needsDecompress:(char *)a5;
  - (void *)readIntoStagingBuffer:(unsigned long long)a0 offset:(unsigned long long)a1 stagingBuffer:(void *)a2 stagingBufferSize:(unsigned long long)a3;
  - (void *)readIntoStagingBuffer:(unsigned long long)a0 offset:(unsigned long long)a1 stagingBuffer:(void *)a2 stagingBufferSize:(unsigned long long)a3 needsDecompress:(char *)a4;
  - (unsigned long long)stagingBufferSize:(unsigned long long)a0 offset:(unsigned long long)a1;
  - (id)initWithDevice:(id)a0 path:(const char *)a1 compressionType:(long long)a2 error:(id *)a3 uncached:(char)a4;
@end

@interface _MTLIOHandleRaw : _MTLObjectWithLabel {
  @"<MTLDevice>" _device;  // offset 24, size 8
  i _fd;  // offset 32, size 4
  Q _labelTraceID;  // offset 40, size 8
}
  - (void)dealloc;
  - (unsigned long long)length;
  - (long long)decompress:(void *)a0 size:(unsigned long long)a1 offset:(unsigned long long)a2 stagingBuffer:(void *)a3 stagingBufferSize:(unsigned long long)a4;
  - (unsigned long long)getHandleOffset:(unsigned long long)a0 offset:(unsigned long long)a1;
  - (unsigned long long)globalTraceObjectID;
  - (long long)read:(void *)a0 size:(unsigned long long)a1 offset:(unsigned long long)a2 stagingBuffer:(void *)a3 stagingBufferSize:(unsigned long long)a4;
  - (long long)read:(void *)a0 size:(unsigned long long)a1 offset:(unsigned long long)a2 stagingBuffer:(void *)a3 stagingBufferSize:(unsigned long long)a4 needsDecompress:(char *)a5;
  - (void *)readIntoStagingBuffer:(unsigned long long)a0 offset:(unsigned long long)a1 stagingBuffer:(void *)a2 stagingBufferSize:(unsigned long long)a3;
  - (void *)readIntoStagingBuffer:(unsigned long long)a0 offset:(unsigned long long)a1 stagingBuffer:(void *)a2 stagingBufferSize:(unsigned long long)a3 needsDecompress:(char *)a4;
  - (unsigned long long)stagingBufferSize:(unsigned long long)a0 offset:(unsigned long long)a1;
  - (id)initWithDevice:(id)a0 path:(const char *)a1 error:(id *)a2 uncached:(char)a3;
@end

@interface _MTLIOScratchBuffer : NSObject {
  ^{MTLIOScratchBufferPrivate={?=^{MTLIOScratchBufferPrivate}^^{MTLIOScratchBufferPrivate}}@@QQB} _priv;  // offset 8, size 8
}
  - (void)dealloc;
  - (id)buffer;
  - (id)init:(MTLIOScratchBufferPrivate *)a0;
@end

@interface _MTLIOScratchBufferAllocator : NSObject {
  Q _currentSize;  // offset 8, size 8
  {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} _pool_lock;  // offset 16, size 64
  @"<MTLDevice>" _device;  // offset 80, size 8
  {MTLIOScratchBufferPrivateQueue="tqh_first"^{MTLIOScratchBufferPrivate}"tqh_last"^^{MTLIOScratchBufferPrivate}} _activeq;  // offset 88, size 16
  {MTLIOScratchBufferPrivateQueue="tqh_first"^{MTLIOScratchBufferPrivate}"tqh_last"^^{MTLIOScratchBufferPrivate}} _poolq;  // offset 104, size 16
  {MTLIOScratchBufferPrivateQueue="tqh_first"^{MTLIOScratchBufferPrivate}"tqh_last"^^{MTLIOScratchBufferPrivate}} _volatileq;  // offset 120, size 16
  Q _age_to_purge;  // offset 136, size 8
  @"NSObject<OS_dispatch_queue>" _pool_cleanup_queue;  // offset 144, size 8
  @"NSObject<OS_dispatch_source>" _pool_cleanup_source;  // offset 152, size 8
  {os_unfair_lock_s="_os_unfair_lock_opaque"I} _pool_cleanup_lock;  // offset 160, size 4
  B _pool_cleanup_scheduled;  // offset 164, size 1
  B _pool_cleanup_requested;  // offset 165, size 1
}
  - (void)dealloc;
  - (id)initWithDevice:(id)a0;
  - (id)newScratchBufferWithMinimumSize:(unsigned long long)a0;
  - (void)kickCleanupQueue;
  - (void)returnActiveScratchBuffersToPool;
  - (void)returnPriv:(MTLIOScratchBufferPrivate *)a0;
  - (char)updateScratchBuffersPurgeability;
  - (void)updateScratchBuffersPurgeabilityHandler;
@end

@interface _MTLImageBlockArguments : NSObject {
  Q _width;  // offset 8, size 8
  Q _height;  // offset 16, size 8
}
  - (unsigned long long)height;
  - (void)setHeight:(unsigned long long)a0;
  - (void)setWidth:(unsigned long long)a0;
  - (unsigned long long)width;
@end

@interface _MTLIndirectArgumentBufferLayout : NSObject {
  ^v _private;  // offset 8, size 8
}
  - (void)dealloc;
  - (id)init;
  - (unsigned long long)alignment;
  - (id)device;
  - (unsigned long long)encodedLength;
  - (void)setStructType:(id)a0 withDevice:(id)a1;
  - (id)bufferLayoutForResourceAtIndex:(unsigned long long)a0;
  - (char)bufferLayoutMatchesFrontEndLayout;
  - (unsigned long long)constantOffsetAtIndex:(unsigned long long)a0;
  - (unsigned int)hashMask;
  - (unsigned int)hashOffset;
  - (unsigned int)hashSignature;
  - (unsigned int)hashValue;
  - (unsigned long long)uniqueIdentifierForComputePipelineAtIndex:(unsigned long long)a0 inIndirectArgumentBuffer:(id)a1 atOffset:(unsigned long long)a2;
  - (unsigned long long)uniqueIdentifierForIndirectCommandBufferAtIndex:(unsigned long long)a0 inIndirectArgumentBuffer:(id)a1 atOffset:(unsigned long long)a2;
  - (unsigned long long)uniqueIdentifierForInstanceAccelerationStructureAtIndex:(unsigned long long)a0 inIndirectArgumentBuffer:(id)a1 atOffset:(unsigned long long)a2;
  - (unsigned long long)uniqueIdentifierForIntersectionFunctionTableAtIndex:(unsigned long long)a0 inIndirectArgumentBuffer:(id)a1 atOffset:(unsigned long long)a2;
  - (unsigned long long)uniqueIdentifierForPrimitiveAccelerationStructureAtIndex:(unsigned long long)a0 inIndirectArgumentBuffer:(id)a1 atOffset:(unsigned long long)a2;
  - (unsigned long long)uniqueIdentifierForRenderPipelineAtIndex:(unsigned long long)a0 inIndirectArgumentBuffer:(id)a1 atOffset:(unsigned long long)a2;
  - (unsigned long long)uniqueIdentifierForSamplerAtIndex:(unsigned long long)a0 inIndirectArgumentBuffer:(id)a1 atOffset:(unsigned long long)a2;
  - (unsigned long long)uniqueIdentifierForTextureAtIndex:(unsigned long long)a0 inIndirectArgumentBuffer:(id)a1 atOffset:(unsigned long long)a2;
  - (unsigned long long)uniqueIdentifierForVisibleFunctionTableAtIndex:(unsigned long long)a0 inIndirectArgumentBuffer:(id)a1 atOffset:(unsigned long long)a2;
  - (void *)virtualAddressForBufferAtIndex:(unsigned long long)a0 inIndirectArgumentBuffer:(id)a1 atOffset:(unsigned long long)a2;
@end

@interface _MTLIndirectArgumentEncoder : _MTLObjectWithLabel {
  @"<MTLDevice>" _device;  // offset 24, size 8
  @"_MTLIndirectArgumentBufferLayout" _layout;  // offset 32, size 8
}
  - (void)dealloc;
  - (void)setRenderPipelineState:(id)a0 atIndex:(unsigned long long)a1;
  - (void *)constantDataAtIndex:(unsigned long long)a0;
  - (id)device;
  - (id)layout;
  - (id)newArgumentEncoderForBufferAtIndex:(unsigned long long)a0;
  - (void)setAccelerationStructure:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setArgumentBuffer:(id)a0 offset:(unsigned long long)a1;
  - (void)setArgumentBuffer:(id)a0 startOffset:(unsigned long long)a1 arrayElement:(unsigned long long)a2;
  - (void)setBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 withRange:(_NSRange)a2;
  - (void)setComputePipelineState:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setComputePipelineStates:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setIndirectCommandBuffer:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setIndirectCommandBuffers:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setIntersectionFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setIntersectionFunctionTable:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setIntersectionFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (void)setIntersectionFunctionTables:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setRenderPipelineStates:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setSamplerState:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setSamplerStates:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setTexture:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setTextures:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setVisibleFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setVisibleFunctionTable:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setVisibleFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (void)setVisibleFunctionTables:(const id *)a0 withRange:(_NSRange)a1;
  - (id)initWithLayout:(id)a0 device:(id)a1;
  - (void)setIndirectArgumentBuffer:(id)a0 offset:(unsigned long long)a1;
@end

@interface _MTLIndirectComputeCommand : NSObject {
}
  - (void)setKernelBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)clearBarrier;
  - (void)concurrentDispatchThreadgroups:(?)a0 threadsPerThreadgroup:(?)a1;
  - (void)concurrentDispatchThreads:(?)a0 threadsPerThreadgroup:(?)a1;
  - (id)dispatchThreadgroupsArguments;
  - (id)dispatchThreadsArguments;
  - (unsigned long long)getCommandType;
  - (id)getImageBlockSize;
  - (unsigned long long)getKernelAttributeStrideAtIndex:(unsigned long long)a0;
  - (unsigned long long)getKernelBufferAddressAtIndex:(unsigned long long)a0;
  - (void *)getKernelBufferAtIndex:(unsigned long long)a0;
  - (unsigned long long)getOptimizedStatus;
  - (unsigned long long)getPipelineStateUniqueIdentifier;
  - (?)getStageInRegion;
  - (unsigned long long)getThreadgroupMemoryLengthAtIndex:(unsigned long long)a0;
  - (char)hasBarrier;
  - (void)reset;
  - (void)setBarrier;
  - (void)setComputePipelineState:(id)a0;
  - (void)setImageblockWidth:(unsigned long long)a0 height:(unsigned long long)a1;
  - (void)setKernelBuffer:(id)a0 offset:(unsigned long long)a1 attributeStride:(unsigned long long)a2 atIndex:(unsigned long long)a3;
  - (void)setStageInRegion:(?)a0;
  - (void)setThreadgroupMemoryLength:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setKernelArgument:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
@end

@interface _MTLIndirectDispatchThreadgroupsArguments : NSObject {
  {?="width"Q"height"Q"depth"Q} _threadgroupsPerGrid;  // offset 8, size 24
  {?="width"Q"height"Q"depth"Q} _threadsPerThreadgroup;  // offset 32, size 24
}
  - (void)setThreadgroupsPerGrid:(?)a0;
  - (void)setThreadsPerThreadgroup:(?)a0;
  - (?)threadgroupsPerGrid;
  - (?)threadsPerThreadgroup;
@end

@interface _MTLIndirectDispatchThreadsArguments : NSObject {
  {?="width"Q"height"Q"depth"Q} _threadsPerGrid;  // offset 8, size 24
  {?="width"Q"height"Q"depth"Q} _threadsPerThreadgroup;  // offset 32, size 24
}
  - (void)setThreadsPerGrid:(?)a0;
  - (void)setThreadsPerThreadgroup:(?)a0;
  - (?)threadsPerGrid;
  - (?)threadsPerThreadgroup;
@end

@interface _MTLIndirectDrawArguments : NSObject {
  Q _primitiveType;  // offset 8, size 8
  Q _vertexStart;  // offset 16, size 8
  Q _vertexCount;  // offset 24, size 8
  Q _instanceCount;  // offset 32, size 8
  Q _baseInstance;  // offset 40, size 8
}
  - (unsigned long long)instanceCount;
  - (unsigned long long)vertexCount;
  - (unsigned long long)primitiveType;
  - (void)setInstanceCount:(unsigned long long)a0;
  - (void)setVertexCount:(unsigned long long)a0;
  - (void)setVertexStart:(unsigned long long)a0;
  - (unsigned long long)baseInstance;
  - (void)setBaseInstance:(unsigned long long)a0;
  - (void)setPrimitiveType:(unsigned long long)a0;
  - (unsigned long long)vertexStart;
@end

@interface _MTLIndirectDrawIndexedArguments : NSObject {
  Q _primitiveType;  // offset 8, size 8
  Q _indexCount;  // offset 16, size 8
  Q _indexType;  // offset 24, size 8
  ^v _indexBufferVirtualAddress;  // offset 32, size 8
  Q _indexBufferGPUVirtualAddress;  // offset 40, size 8
  Q _indexBufferOffset;  // offset 48, size 8
  Q _instanceCount;  // offset 56, size 8
  Q _baseVertex;  // offset 64, size 8
  Q _baseInstance;  // offset 72, size 8
}
  - (unsigned long long)indexBufferOffset;
  - (unsigned long long)indexType;
  - (unsigned long long)instanceCount;
  - (unsigned long long)primitiveType;
  - (void)setInstanceCount:(unsigned long long)a0;
  - (unsigned long long)indexCount;
  - (void)setIndexType:(unsigned long long)a0;
  - (unsigned long long)baseInstance;
  - (unsigned long long)baseVertex;
  - (unsigned long long)indexBufferGPUVirtualAddress;
  - (void *)indexBufferVirtualAddress;
  - (void)setBaseInstance:(unsigned long long)a0;
  - (void)setBaseVertex:(unsigned long long)a0;
  - (void)setIndexBufferGPUVirtualAddress:(unsigned long long)a0;
  - (void)setIndexBufferOffset:(unsigned long long)a0;
  - (void)setIndexBufferVirtualAddress:(void *)a0;
  - (void)setIndexCount:(unsigned long long)a0;
  - (void)setPrimitiveType:(unsigned long long)a0;
@end

@interface _MTLIndirectDrawIndexedPatchesArguments : NSObject {
  Q _numberOfPatchControlPoints;  // offset 8, size 8
  Q _patchStart;  // offset 16, size 8
  Q _patchCount;  // offset 24, size 8
  ^v _patchIndexBufferVirtualAddress;  // offset 32, size 8
  Q _patchIndexBufferOffset;  // offset 40, size 8
  ^v _controlPointIndexBufferVirtualAddress;  // offset 48, size 8
  Q _controlPointIndexBufferOffset;  // offset 56, size 8
  Q _instanceCount;  // offset 64, size 8
  Q _baseInstance;  // offset 72, size 8
  Q _patchIndexBufferGPUVirtualAddress;  // offset 80, size 8
  Q _controlPointIndexBufferGPUVirtualAddress;  // offset 88, size 8
}
  - (unsigned long long)instanceCount;
  - (void)setInstanceCount:(unsigned long long)a0;
  - (unsigned long long)baseInstance;
  - (unsigned long long)controlPointIndexBufferGPUVirtualAddress;
  - (void *)controlPointIndexBufferVirtualAddress;
  - (unsigned long long)numberOfPatchControlPoints;
  - (unsigned long long)patchCount;
  - (unsigned long long)patchIndexBufferGPUVirtualAddress;
  - (void *)patchIndexBufferVirtualAddress;
  - (unsigned long long)patchStart;
  - (void)setBaseInstance:(unsigned long long)a0;
  - (void)setControlPointIndexBufferGPUVirtualAddress:(unsigned long long)a0;
  - (void)setControlPointIndexBufferVirtualAddress:(void *)a0;
  - (void)setNumberOfPatchControlPoints:(unsigned long long)a0;
  - (void)setPatchCount:(unsigned long long)a0;
  - (void)setPatchIndexBufferGPUVirtualAddress:(unsigned long long)a0;
  - (void)setPatchIndexBufferVirtualAddress:(void *)a0;
  - (void)setPatchStart:(unsigned long long)a0;
@end

@interface _MTLIndirectDrawMeshThreadgroupsArguments : NSObject {
  {?="width"Q"height"Q"depth"Q} threadgroupsPerGrid;  // offset 8, size 24
  {?="width"Q"height"Q"depth"Q} threadsPerObjectThreadgroup;  // offset 32, size 24
  {?="width"Q"height"Q"depth"Q} threadsPerMeshThreadgroup;  // offset 56, size 24
  {?="width"Q"height"Q"depth"Q} _threadgroupsPerGrid;  // offset 80, size 24
  {?="width"Q"height"Q"depth"Q} _threadsPerObjectThreadgroup;  // offset 104, size 24
  {?="width"Q"height"Q"depth"Q} _threadsPerMeshThreadgroup;  // offset 128, size 24
}
  - (void)setThreadsPerObjectThreadgroup:(?)a0;
  - (void)setThreadgroupsPerGrid:(?)a0;
  - (void)setThreadsPerMeshThreadgroup:(?)a0;
  - (?)threadgroupsPerGrid;
  - (?)threadsPerMeshThreadgroup;
  - (?)threadsPerObjectThreadgroup;
@end

@interface _MTLIndirectDrawMeshThreadsArguments : NSObject {
  {?="width"Q"height"Q"depth"Q} threadsPerGrid;  // offset 8, size 24
  {?="width"Q"height"Q"depth"Q} threadsPerObjectThreadgroup;  // offset 32, size 24
  {?="width"Q"height"Q"depth"Q} threadsPerMeshThreadgroup;  // offset 56, size 24
  {?="width"Q"height"Q"depth"Q} _threadsPerGrid;  // offset 80, size 24
  {?="width"Q"height"Q"depth"Q} _threadsPerObjectThreadgroup;  // offset 104, size 24
  {?="width"Q"height"Q"depth"Q} _threadsPerMeshThreadgroup;  // offset 128, size 24
}
  - (void)setThreadsPerObjectThreadgroup:(?)a0;
  - (void)setThreadsPerGrid:(?)a0;
  - (void)setThreadsPerMeshThreadgroup:(?)a0;
  - (?)threadsPerGrid;
  - (?)threadsPerMeshThreadgroup;
  - (?)threadsPerObjectThreadgroup;
@end

@interface _MTLIndirectDrawPatchesArguments : NSObject {
  Q _numberOfPatchControlPoints;  // offset 8, size 8
  Q _patchStart;  // offset 16, size 8
  Q _patchCount;  // offset 24, size 8
  ^v _patchIndexBufferVirtualAddress;  // offset 32, size 8
  Q _patchIndexBufferGPUVirtualAddress;  // offset 40, size 8
  Q _patchIndexBufferOffset;  // offset 48, size 8
  Q _instanceCount;  // offset 56, size 8
  Q _baseInstance;  // offset 64, size 8
}
  - (unsigned long long)instanceCount;
  - (void)setInstanceCount:(unsigned long long)a0;
  - (unsigned long long)baseInstance;
  - (unsigned long long)numberOfPatchControlPoints;
  - (unsigned long long)patchCount;
  - (unsigned long long)patchIndexBufferGPUVirtualAddress;
  - (unsigned long long)patchIndexBufferOffset;
  - (void *)patchIndexBufferVirtualAddress;
  - (unsigned long long)patchStart;
  - (void)setBaseInstance:(unsigned long long)a0;
  - (void)setNumberOfPatchControlPoints:(unsigned long long)a0;
  - (void)setPatchCount:(unsigned long long)a0;
  - (void)setPatchIndexBufferGPUVirtualAddress:(unsigned long long)a0;
  - (void)setPatchIndexBufferOffset:(unsigned long long)a0;
  - (void)setPatchIndexBufferVirtualAddress:(void *)a0;
  - (void)setPatchStart:(unsigned long long)a0;
@end

@interface _MTLIndirectRenderCommand : NSObject {
}
  - (void)setObjectBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setVertexBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)clearBarrier;
  - (id)drawArguments;
  - (id)drawIndexedArguments;
  - (void)drawIndexedPatches:(unsigned long long)a0 patchStart:(unsigned long long)a1 patchCount:(unsigned long long)a2 patchIndexBuffer:(id)a3 patchIndexBufferOffset:(unsigned long long)a4 controlPointIndexBuffer:(id)a5 controlPointIndexBufferOffset:(unsigned long long)a6 instanceCount:(unsigned long long)a7 baseInstance:(unsigned long long)a8 tessellationFactorBuffer:(id)a9 tessellationFactorBufferOffset:(unsigned long long)a10 tessellationFactorBufferInstanceStride:(unsigned long long)a11;
  - (id)drawIndexedPatchesArguments;
  - (void)drawIndexedPrimitives:(unsigned long long)a0 indexCount:(unsigned long long)a1 indexType:(unsigned long long)a2 indexBuffer:(id)a3 indexBufferOffset:(unsigned long long)a4 instanceCount:(unsigned long long)a5 baseVertex:(long long)a6 baseInstance:(unsigned long long)a7;
  - (void)drawMeshThreadgroups:(?)a0 threadsPerObjectThreadgroup:(?)a1 threadsPerMeshThreadgroup:(?)a2;
  - (id)drawMeshThreadgroupsArguments;
  - (void)drawMeshThreads:(?)a0 threadsPerObjectThreadgroup:(?)a1 threadsPerMeshThreadgroup:(?)a2;
  - (id)drawMeshThreadsArguments;
  - (void)drawPatches:(unsigned long long)a0 patchStart:(unsigned long long)a1 patchCount:(unsigned long long)a2 patchIndexBuffer:(id)a3 patchIndexBufferOffset:(unsigned long long)a4 instanceCount:(unsigned long long)a5 baseInstance:(unsigned long long)a6 tessellationFactorBuffer:(id)a7 tessellationFactorBufferOffset:(unsigned long long)a8 tessellationFactorBufferInstanceStride:(unsigned long long)a9;
  - (id)drawPatchesArguments;
  - (void)drawPrimitives:(unsigned long long)a0 vertexStart:(unsigned long long)a1 vertexCount:(unsigned long long)a2 instanceCount:(unsigned long long)a3 baseInstance:(unsigned long long)a4;
  - (unsigned long long)getCommandType;
  - (unsigned long long)getFragmentBufferAddressAtIndex:(unsigned long long)a0;
  - (void *)getFragmentBufferAtIndex:(unsigned long long)a0;
  - (unsigned long long)getMeshBufferAddressAtIndex:(unsigned long long)a0;
  - (unsigned long long)getObjectBufferAddressAtIndex:(unsigned long long)a0;
  - (unsigned long long)getObjectThreadgroupMemoryLengthAtIndex:(unsigned long long)a0;
  - (unsigned long long)getOptimizedStatus;
  - (unsigned long long)getPipelineStateUniqueIdentifier;
  - (id)getTessellationFactorArguments;
  - (unsigned long long)getVertexAttributeStrideAtIndex:(unsigned long long)a0;
  - (unsigned long long)getVertexBufferAddressAtIndex:(unsigned long long)a0;
  - (void *)getVertexBufferAtIndex:(unsigned long long)a0;
  - (char)hasBarrier;
  - (void)reset;
  - (void)setBarrier;
  - (void)setFragmentBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setMeshBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setObjectThreadgroupMemoryLength:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setRenderPipelineState:(id)a0;
  - (void)setVertexBuffer:(id)a0 offset:(unsigned long long)a1 attributeStride:(unsigned long long)a2 atIndex:(unsigned long long)a3;
  - (void)drawIndexedPatches:(unsigned long long)a0 patchStart:(unsigned long long)a1 patchCount:(unsigned long long)a2 patchIndexBuffer:(id)a3 patchIndexBufferOffset:(unsigned long long)a4 controlPointIndexBuffer:(id)a5 controlPointIndexBufferOffset:(unsigned long long)a6 instanceCount:(unsigned long long)a7 baseInstance:(unsigned long long)a8 tessellationFactorBuffer:(id)a9 tessellationFactorBufferOffset:(unsigned long long)a10 tessellationFactorBufferInstanceStride:(unsigned long long)a11 tessellationFactorBufferScale:(float)a12;
  - (void)drawPatches:(unsigned long long)a0 patchStart:(unsigned long long)a1 patchCount:(unsigned long long)a2 patchIndexBuffer:(id)a3 patchIndexBufferOffset:(unsigned long long)a4 instanceCount:(unsigned long long)a5 baseInstance:(unsigned long long)a6 tessellationFactorBuffer:(id)a7 tessellationFactorBufferOffset:(unsigned long long)a8 tessellationFactorBufferInstanceStride:(unsigned long long)a9 tessellationFactorBufferScale:(float)a10;
@end

@interface _MTLIndirectTessellationFactorArguments : NSObject {
  ^v _virtualAddress;  // offset 8, size 8
  Q _GPUVirtualAddress;  // offset 16, size 8
  Q _instanceStride;  // offset 24, size 8
  f _scale;  // offset 32, size 4
}
  - (float)scale;
  - (void)setScale:(float)a0;
  - (void *)virtualAddress;
  - (unsigned long long)GPUVirtualAddress;
  - (unsigned long long)instanceStride;
  - (void)setGPUVirtualAddress:(unsigned long long)a0;
  - (void)setInstanceStride:(unsigned long long)a0;
  - (void)setVirtualAddress:(void *)a0;
@end

@interface _MTLLibrary : _MTLObjectWithLabel {
  @"<MTLDevice>" _device;  // offset 24, size 8
  ^v _libraryData;  // offset 32, size 8
  @"NSMutableDictionary" _functionDictionary;  // offset 40, size 8
  ^{MTLLibraryContainer=^{MTLPipelineCollection}Ai{?=[32C]}^{MTLLibraryData}@@@@@} _cacheEntry;  // offset 48, size 8
  c _shaderValidationEnabled;  // offset 56, size 1
}
  - (void)dealloc;
  - (id)description;
  - (long long)type;
  - (id)bitcodeData;
  - (id)device;
  - (id)externFunctionNames;
  - (id)formattedDescription:(unsigned long long)a0;
  - (id)functionNames;
  - (id)installName;
  - (id)libraryIdentifier;
  - (id)newExternFunctionWithName:(id)a0;
  - (void)newFunctionWithDescriptor:(id)a0 completionHandler:(id /* block */)a1;
  - (id)newFunctionWithDescriptor:(id)a0 destinationArchive:(id)a1 error:(id *)a2;
  - (id)newFunctionWithDescriptor:(id)a0 error:(id *)a1;
  - (id)newFunctionWithName:(id)a0;
  - (void)newFunctionWithName:(id)a0 constantValues:(id)a1 completionHandler:(id /* block */)a2;
  - (id)newFunctionWithName:(id)a0 constantValues:(id)a1 error:(id *)a2;
  - (id)newFunctionWithName:(id)a0 constantValues:(id)a1 functionCache:(id)a2 error:(id *)a3;
  - (void)newFunctionWithName:(id)a0 constantValues:(id)a1 pipelineLibrary:(id)a2 completionHandler:(id /* block */)a3;
  - (id)newFunctionWithName:(id)a0 constantValues:(id)a1 pipelineLibrary:(id)a2 error:(id *)a3;
  - (void)newIntersectionFunctionWithDescriptor:(id)a0 completionHandler:(id /* block */)a1;
  - (id)newIntersectionFunctionWithDescriptor:(id)a0 error:(id *)a1;
  - (id)overrideTriple;
  - (char)serializeToURL:(id)a0 error:(id *)a1;
  - (void)setOverrideTriple:(id)a0;
  - (void)setShaderValidationEnabled:(char)a0;
  - (char)shaderValidationEnabled;
  // newSpecializedFunctionWithHash:  (undecoded encoding '@24@0:8r^{?=[32C]}16': ran out of encoding)
  // bitCodeWithHash:  (undecoded encoding '@24@0:8r^{?=[32C]}16': ran out of encoding)
  // cacheEntry  (undecoded encoding '^{MTLLibraryContainer=^{MTLPipelineCollection}Ai{?=[32C]}^{MTLLibraryData}@@@@@}16@0:8': unsupported encoding 'A')
  - (id)functionDictionary;
  - (id)functionHashes;
  // getFunctionAliasAndNameForHash:functionName:alias:  (undecoded encoding 'B40@0:8r^{?=[32C]}16^@24^@32': ran out of encoding)
  // initWithLibraryContainer:device:  (undecoded encoding '@32@0:8^{MTLLibraryContainer=^{MTLPipelineCollection}Ai{?=[32C]}^{MTLLibraryData}@@@@@}16@24': unsupported encoding 'A')
  - (char)isStub;
  - (void *)libraryData;
  - (id)libraryDataContents;
  - (void)newFunctionWithDescriptor:(id)a0 destinationArchive:(id)a1 functionCache:(id)a2 completionHandler:(id /* block */)a3;
  // newFunctionWithHash:  (undecoded encoding '@24@0:8r^{?=[32C]}16': ran out of encoding)
  - (void)newFunctionWithName:(id)a0 constantValues:(id)a1 functionCache:(id)a2 specializedName:(id)a3 completionHandler:(id /* block */)a4;
  - (id)newFunctionWithName:(id)a0 constantValues:(id)a1 functionCache:(id)a2 specializedName:(id)a3 error:(id *)a4;
  - (id)newFunctionWithNameInternal:(id)a0;
  - (id)newMetalScript;
  - (id)newSpecializedFunctionWithDescriptorInternal:(id)a0 destinationArchive:(id)a1 functionCache:(id)a2 error:(id *)a3;
  // newSpecializedFunctionWithHash:libraryPath:  (undecoded encoding '@32@0:8r^{?=[32C]}16@24': ran out of encoding)
  // newStitchedFunctionWithHash:  (undecoded encoding '@24@0:8r^{?=[32C]}16': ran out of encoding)
  - (id)specializedFunctionHashes;
  - (id)stitchingFunctionHashes;
  - (id)variableList;
@end

@interface _MTLLogState : NSObject {
  q _logLevel;  // offset 8, size 8
  q _logBufferSize;  // offset 16, size 8
  @"<MTLBuffer>" _logBuffer;  // offset 24, size 8
  @"<MTLResidencySet>" _logBufferResidencySet;  // offset 32, size 8
  {os_unfair_lock_s="_os_unfair_lock_opaque"I} _logHandlerLock;  // offset 40, size 4
  {os_unfair_lock_s="_os_unfair_lock_opaque"I} _logBufferLock;  // offset 44, size 4
  @"NSMutableArray" _handlers;  // offset 48, size 8
  @"NSMutableDictionary" defaultLoggerCache;  // offset 56, size 8
  @"NSString" metalSubsystem;  // offset 64, size 8
  @"NSString" shaderLoggingCategory;  // offset 72, size 8
  @"NSString" metalLoggingKey;  // offset 80, size 8
  I droppedMessages;  // offset 88, size 4
}
  - (void)dealloc;
  - (void)addLogHandler:(id /* block */)a0;
  - (char)checkAndGetMessage:(MessageHeader *)a0 logBuffer:(LogBuffer *)a1 message:(void *)a2;
  - (void)decodeLog;
  - (void)defaultLogHandler:(id)a0 category:(id)a1 level:(long long)a2 message:(id)a3;
  - (id)initWithDevice:(id)a0 descriptor:(id)a1 error:(id *)a2;
  - (void)invokeLogHandlers:(id)a0 category:(id)a1 level:(long long)a2 message:(id)a3;
  - (void)populateDefaultLoggerCache:(id)a0 subsystem:(id)a1 category:(id)a2;
  + (long long)convertToLogLevel:(const char *)a0;
@end

@interface _MTLMessageNotifier : NSObject {
  @"MTLMessageFilter" _filter;  // offset 8, size 8
  @? _handler;  // offset 16, size 8
}
  - (void)dealloc;
  - (id /* block */)handler;
  - (id)filter;
  - (id)init:(id /* block */)a0 filter:(id)a1;
@end

@interface _MTLObjectWithLabel : NSObject {
  @"NSString" _label;  // offset 8, size 8
  {os_unfair_lock_s="_os_unfair_lock_opaque"I} _labelLock;  // offset 16, size 4
}
  - (void)dealloc;
  - (id)init;
  - (id)label;
  - (void)setLabel:(id)a0;
  - (id)retainedLabel;
@end

@interface _MTLParallelRenderCommandEncoder : _MTLObjectWithLabel {
  @"<MTLDevice>" _device;  // offset 24, size 8
  @"<MTLCommandQueue>" _queue;  // offset 32, size 8
  Q _globalTraceObjectID;  // offset 40, size 8
  Q _labelTraceID;  // offset 48, size 8
  @"_MTLCommandBuffer<MTLCommandBuffer>" _commandBuffer;  // offset 56, size 8
  @"MTLRenderPassDescriptor" _renderPassDescriptor;  // offset 64, size 8
  {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} _lock;  // offset 72, size 64
  Q _commandBuffersSize;  // offset 136, size 8
  Q _commandBuffersCount;  // offset 144, size 8
  ^@ _commandBuffers;  // offset 152, size 8
  c _retainedReferences;  // offset 160, size 1
  c _StatEnabled;  // offset 161, size 1
  Q _numThisEncoder;  // offset 168, size 8
  Q _StatOptions;  // offset 176, size 8
  Q _StatLocations;  // offset 184, size 8
  Q _numRequestedCounters;  // offset 192, size 8
  Q _numCommands;  // offset 200, size 8
  @"<MTLFence>" _progressFence;  // offset 208, size 8
  B _needsFrameworkAssistedErrorTracking;  // offset 216, size 1
  @"NSMutableArray" _debugSignposts;  // offset 224, size 8
}
  - (void)dealloc;
  - (id)description;
  - (void)pushDebugGroup:(id)a0;
  - (id)commandBuffer;
  - (id)device;
  - (void)endEncoding;
  - (id)endEncodingAndRetrieveProgramAddressTable;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)globalTraceObjectID;
  - (void)insertDebugSignpost:(id)a0;
  - (char)isMemorylessRender;
  - (unsigned long long)numThisCommand;
  - (void)popDebugGroup;
  - (id)renderCommandEncoder;
  - (id)sampledRenderCommandEncoderWithProgramInfoBuffer:(? *)a0 capacity:(unsigned long long)a1;
  - (void)setColorStoreAction:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setColorStoreActionOptions:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setDepthStoreAction:(unsigned long long)a0;
  - (void)setDepthStoreActionOptions:(unsigned long long)a0;
  - (void)setStencilStoreAction:(unsigned long long)a0;
  - (void)setStencilStoreActionOptions:(unsigned long long)a0;
  - (id)_renderCommandEncoderCommon;
  - (unsigned long long)getDriverUniqueID;
  - (id)initWithCommandBuffer:(id)a0 renderPassDescriptor:(id)a1;
  - (void)initializeEnhancedCommandBufferErrors;
  - (void)preEndEncoding;
  - (void)setNumThisCommand:(unsigned long long)a0;
@end

@interface _MTLPipelineCache : NSObject {
  c _writable;  // offset 8, size 1
  ^{MTLCompilerCache=^^?{os_unfair_lock_s=I}ii} _compilerCache;  // offset 16, size 8
  c _disableRunTimeCompilation;  // offset 24, size 1
}
  - (void)dealloc;
  - (char)disableRunTimeCompilation;
  - (void)setDisableRunTimeCompilation:(char)a0;
  - (MTLCompilerCache *)cache;
  - (void)write;
  - (char)writable;
  - (id)initWithFilePath:(id)a0 readOnly:(char)a1 deviceInfo:(const MTLTargetDeviceArch *)a2;
@end

@interface _MTLPipelineLibrary : _MTLObjectWithLabel {
  ^v _pipelineLibraryData;  // offset 24, size 8
  @"<MTLDevice>" _device;  // offset 32, size 8
  @"NSArray" _pipelineNames;  // offset 40, size 8
  c _disableRunTimeCompilation;  // offset 48, size 1
}
  - (void)dealloc;
  - (id)device;
  - (char)disableRunTimeCompilation;
  - (id)functionCache;
  - (id)metallibPaths;
  - (id)newComputePipelineDescriptorWithName:(id)a0 error:(id *)a1;
  - (id)newComputePipelineStateWithName:(id)a0 options:(unsigned long long)a1 reflection:(id *)a2 error:(id *)a3;
  - (id)newRenderPipelineDescriptorWithName:(id)a0 error:(id *)a1;
  - (id)newRenderPipelineStateWithName:(id)a0 options:(unsigned long long)a1 reflection:(id *)a2 error:(id *)a3;
  - (id)pipelineCache;
  - (id)pipelineNames;
  - (void)setDisableRunTimeCompilation:(char)a0;
  - (id)initWithDevice:(id)a0 pipelineLibraryData:(void *)a1;
@end

@interface _MTLPipelineStateBinary : NSObject {
  @"NSData" _binary;  // offset 8, size 8
  Q _uniqueIdentifier;  // offset 16, size 8
  Q _debugIdentifier;  // offset 24, size 8
}
  - (void)dealloc;
  - (unsigned long long)uniqueIdentifier;
  - (unsigned long long)debugIdentifier;
  - (id)binary;
  - (id)initWithBinary:(id)a0 uniqueIdentifier:(unsigned long long)a1;
  - (id)initWithBinary:(id)a0 uniqueIdentifier:(unsigned long long)a1 debugIdentifier:(unsigned long long)a2;
@end

@interface _MTLProgramAddressTable : NSObject {
  @"NSArray" _binaryMappingsEncoderInternal;  // offset 8, size 8
  @"NSArray" _binaryMappingsPerInvocation;  // offset 16, size 8
  @"NSDictionary" _encoderInternalBinaries;  // offset 24, size 8
}
  - (void)dealloc;
  - (id)initWithEncoderMappings:(id)a0 perInvocationMappings:(id)a1 internalMappings:(id)a2;
  - (id)binaryMappingsEncoderInternal;
  - (id)binaryMappingsPerInvocation;
  - (id)encoderInternalBinaries;
@end

@interface _MTLProgramAddressTableMappedBinary : NSObject {
  Q _mappedAddress;  // offset 8, size 8
  Q _mappedSize;  // offset 16, size 8
  Q _binaryUniqueId;  // offset 24, size 8
  @"NSString" _type;  // offset 32, size 8
}
  - (id)type;
  - (unsigned long long)binaryUniqueId;
  - (id)initWithMappedAddress:(unsigned long long)a0 mappedSize:(unsigned long long)a1 binaryUniqueId:(unsigned long long)a2;
  - (id)initWithMappedAddress:(unsigned long long)a0 mappedSize:(unsigned long long)a1 binaryUniqueId:(unsigned long long)a2 type:(id)a3;
  - (unsigned long long)mappedAddress;
  - (unsigned long long)mappedSize;
@end

@interface _MTLRasterizationRateMap : NSObject {
  @"<MTLDevice>" _device;  // offset 8, size 8
  @"NSString" _label;  // offset 16, size 8
  {?="width"Q"height"Q"depth"Q} _dim;  // offset 24, size 24
  Q _mutability;  // offset 48, size 8
  f _minFactor;  // offset 56, size 4
}
  - (void)dealloc;
  - (id)description;
  - (id)init;
  - (void)copyParameterDataToBuffer:(id)a0 offset:(unsigned long long)a1;
  - (id)device;
  - (id)formattedDescription:(unsigned long long)a0;
  - (id)label;
  - (unsigned long long)layerCount;
  - (?)mapPhysicalToScreenCoordinates:(?)a0 forLayer:(unsigned long long)a1;
  - (?)mapScreenToPhysicalCoordinates:(?)a0 forLayer:(unsigned long long)a1;
  - (float)minFactor;
  - (unsigned long long)mutability;
  - (?)parameterBufferSizeAndAlign;
  - (?)physicalGranularity;
  - (?)physicalSizeForLayer:(unsigned long long)a0;
  - (void)resetUsingDescriptor:(id)a0;
  - (?)screenSize;
  - (id)initWithDevice:(id)a0 descriptor:(id)a1;
  - (void)copyParameterDataToBuffer:(id)a0 atOffset:(unsigned long long)a1;
  - (?)physicalCoordinate:(?)a0 forLayer:(unsigned long long)a1;
  - (?)screenCoordinate:(?)a0 forLayer:(unsigned long long)a1;
@end

@interface _MTLRenderPipelineState : NSObject {
  @"NSString" _label;  // offset 8, size 8
  @"<MTLDevice>" _device;  // offset 16, size 8
  @"MTLDebugInstrumentationData" _vertexDebugInstrumentationData;  // offset 24, size 8
  @"MTLDebugInstrumentationData" _fragmentDebugInstrumentationData;  // offset 32, size 8
  @"MTLDebugInstrumentationData" _tileDebugInstrumentationData;  // offset 40, size 8
  @"MTLDebugInstrumentationData" _objectDebugInstrumentationData;  // offset 48, size 8
  @"MTLDebugInstrumentationData" _meshDebugInstrumentationData;  // offset 56, size 8
  ^{?=@@QQQQQQQQ} _meshShaderEmulatorProperties;  // offset 64, size 8
  Q _resourceIndex;  // offset 72, size 8
  Q _gpuAddress;  // offset 80, size 8
  q _textureWriteRoundingMode;  // offset 88, size 8
  I _explicitVisibilityGroupID;  // offset 96, size 4
  c _threadgroupSizeMatchesTileSize;  // offset 100, size 1
  c _supportIndirectCommandBuffers;  // offset 101, size 1
  c _usesMeshShaderEmulation;  // offset 102, size 1
  Q _objectThreadExecutionWidth;  // offset 104, size 8
  Q _meshThreadExecutionWidth;  // offset 112, size 8
  Q _maxTotalThreadsPerObjectThreadgroup;  // offset 120, size 8
  Q _maxTotalThreadsPerMeshThreadgroup;  // offset 128, size 8
  Q _maxTotalThreadgroupsPerMeshGrid;  // offset 136, size 8
  Q _imageBlockSampleLength;  // offset 144, size 8
}
  - (void)dealloc;
  - (unsigned long long)uniqueIdentifier;
  - (unsigned long long)maxTotalThreadgroupsPerMeshGrid;
  - (void)setEmulationMeshMaxVertexCount:(unsigned long long)a0;
  - (id)tileFunctionHandleWithFunction:(id)a0;
  - (id)meshFunctionHandleWithFunction:(id)a0;
  - (unsigned long long)allocatedSize;
  - (id)device;
  - (unsigned long long)emulationMeshMaxPrimitiveCount;
  - (unsigned long long)emulationMeshMaxVertexCount;
  - (id)emulationMeshPrefixSum1PSO;
  - (id)emulationMeshPrefixSum2PSO;
  - (id)emulationMeshPrefixSum3PSO;
  - (unsigned long long)emulationMeshShaderIntermediateBufferSlot;
  - (id)emulationMeshShaderPSO;
  - (unsigned long long)emulationMeshSize;
  - (id)emulationNoObjectPrefixSumPSO;
  - (id)emulationObjectPrefixSumPSO;
  - (unsigned long long)emulationObjectShaderIntermediateBufferSlot;
  - (id)emulationObjectShaderPSO;
  - (unsigned long long)emulationPayloadMemoryLength;
  - (unsigned long long)emulationPrimitiveTopology;
  - (unsigned long long)emulationVertexShaderIntermediateBufferSlot;
  - (unsigned int)explicitVisibilityGroupID;
  - (id)fragmentDebugInstrumentationData;
  - (id)fragmentFunctionHandleWithFunction:(id)a0;
  - (id)functionHandleWithFunction:(id)a0 stage:(unsigned long long)a1;
  - (unsigned int)getFragmentShaderTelemetryID;
  - (unsigned int)getVertexShaderTelemetryID;
  - (unsigned long long)gpuAddress;
  - (unsigned long long)gpuHandle;
  - (MTLResourceID)gpuResourceID;
  - (unsigned long long)imageblockMemoryLengthForDimensions:(?)a0;
  - (unsigned long long)imageblockSampleLength;
  - (id)label;
  - (unsigned long long)maxTotalThreadsPerMeshThreadgroup;
  - (unsigned long long)maxTotalThreadsPerObjectThreadgroup;
  - (unsigned long long)maxTotalThreadsPerThreadgroup;
  - (id)meshDebugInstrumentationData;
  - (unsigned long long)meshThreadExecutionWidth;
  - (id)newFragmentIntersectionFunctionTableWithDescriptor:(id)a0;
  - (id)newIntersectionFunctionTableWithDescriptor:(id)a0 stage:(unsigned long long)a1;
  - (id)newMeshIntersectionFunctionTableWithDescriptor:(id)a0;
  - (id)newObjectIntersectionFunctionTableWithDescriptor:(id)a0;
  - (id)newRenderPipelineStateWithAdditionalBinaryFunctions:(id)a0 error:(id *)a1;
  - (id)newRenderPipelineStateWithAdditionalBinaryFunctions:(id)a0 fragmentAdditionalBinaryFunctions:(id)a1 error:(id *)a2;
  - (id)newTileIntersectionFunctionTableWithDescriptor:(id)a0;
  - (id)newTileRenderPipelineStateWithAdditionalBinaryFunctions:(id)a0 error:(id *)a1;
  - (id)newVertexIntersectionFunctionTableWithDescriptor:(id)a0;
  - (id)newVisibleFunctionTableFromFragmentStageWithDescriptor:(id)a0;
  - (id)newVisibleFunctionTableFromMeshStageWithDescriptor:(id)a0;
  - (id)newVisibleFunctionTableFromObjectStageWithDescriptor:(id)a0;
  - (id)newVisibleFunctionTableFromTileStageWithDescriptor:(id)a0;
  - (id)newVisibleFunctionTableFromVertexStageWithDescriptor:(id)a0;
  - (id)newVisibleFunctionTableWithDescriptor:(id)a0 stage:(unsigned long long)a1;
  - (id)objectDebugInstrumentationData;
  - (id)objectFunctionHandleWithFunction:(id)a0;
  - (unsigned long long)objectThreadExecutionWidth;
  - (id)pipelineBinaries;
  - (unsigned long long)resourceIndex;
  - (void)setEmulationMeshMaxPrimitiveCount:(unsigned long long)a0;
  - (void)setEmulationMeshShaderIntermediateBufferSlot:(unsigned long long)a0;
  - (void)setEmulationMeshShaderPSO:(id)a0;
  - (void)setEmulationMeshSize:(unsigned long long)a0;
  - (void)setEmulationObjectShaderIntermediateBufferSlot:(unsigned long long)a0;
  - (void)setEmulationObjectShaderPSO:(id)a0;
  - (void)setEmulationPayloadMemoryLength:(unsigned long long)a0;
  - (void)setEmulationPrimitiveTopology:(unsigned long long)a0;
  - (void)setEmulationVertexShaderIntermediateBufferSlot:(unsigned long long)a0;
  - (void)setFragmentDebugInstrumentationData:(id)a0;
  - (void)setMeshDebugInstrumentationData:(id)a0;
  - (void)setObjectDebugInstrumentationData:(id)a0;
  - (void)setTileDebugInstrumentationData:(id)a0;
  - (void)setUsesMeshShaderEmulation:(char)a0;
  - (void)setVertexDebugInstrumentationData:(id)a0;
  - (long long)shaderValidation;
  - (long long)shaderValidationState;
  - (char)supportIndirectCommandBuffers;
  - (long long)textureWriteRoundingMode;
  - (char)threadgroupSizeMatchesTileSize;
  - (id)tileDebugInstrumentationData;
  - (char)usesMeshShaderEmulation;
  - (id)vertexDebugInstrumentationData;
  - (id)vertexFunctionHandleWithFunction:(id)a0;
  - (id)initWithParent:(id)a0;
  - (unsigned int)getMeshShaderTelemetryID;
  - (unsigned int)getObjectShaderTelemetryID;
  - (unsigned long long)imageBlockSampleLength;
  - (id)initWithDevice:(id)a0 meshRenderPipelineStateDescriptor:(id)a1 objectThreadExecutionWidth:(unsigned long long)a2 meshThreadExecutionWidth:(unsigned long long)a3;
  - (id)initWithDevice:(id)a0 meshRenderPipelineStateDescriptor:(id)a1 objectThreadExecutionWidth:(unsigned long long)a2 meshThreadExecutionWidth:(unsigned long long)a3 maxTotalThreadgroupsPerMeshGrid:(unsigned long long)a4;
  - (id)initWithDevice:(id)a0 pipelineStateDescriptor:(id)a1;
  - (id)initWithDeviceAndTileDesc:(id)a0 tilePipelineStateDescriptor:(id)a1;
  - (id)initWithTileParent:(id)a0;
  - (long long)textureWriteFPRoundingMode;
@end

@interface _MTLResource : _MTLAllocation {
}
  - (id)init;
  - (long long)compressionType;
  - (unsigned long long)accelerationStructureUniqueIdentifier;
  - (unsigned long long)allocationID;
  - (unsigned long long)colorSpaceConversionMatrix;
  - (unsigned long long)compressionFootprint;
@end

@interface _MTLSWRaytracingAccelerationStructureCommandEncoder : _MTLObjectWithLabel {
  @"<MTLDevice>" _device;  // offset 24, size 8
  @"_MTLCommandBuffer<MTLCommandBuffer>" _commandBuffer;  // offset 32, size 8
  @"<MTLComputeCommandEncoderSPI>" _computeEncoder;  // offset 40, size 8
  ^{?=} _progressBins;  // offset 48, size 8
  c _virtualSubstreamsEnabled;  // offset 56, size 1
  c _virtualSubstreamOpen;  // offset 57, size 1
}
  - (void)dealloc;
  - (void)pushDebugGroup:(id)a0;
  - (void)serializeAccelerationStructure:(id)a0 toBuffer:(id)a1 serializedBufferOffset:(unsigned long long)a2;
  - (void)useHeaps:(const id *)a0 count:(unsigned long long)a1;
  - (void)buildAccelerationStructure:(id)a0 descriptor:(id)a1 scratchBuffer:(id)a2 scratchBufferOffset:(unsigned long long)a3;
  - (id)commandBuffer;
  - (void)copyAccelerationStructure:(id)a0 toAccelerationStructure:(id)a1;
  - (void)copyAndCompactAccelerationStructure:(id)a0 toAccelerationStructure:(id)a1;
  - (void)deserializeAccelerationStructure:(id)a0 fromBuffer:(id)a1 serializedBufferOffset:(unsigned long long)a2;
  - (void)deserializeAccelerationStructure:(id)a0 primitiveAccelerationStructures:(id)a1 fromBuffer:(id)a2 serializedBufferOffset:(unsigned long long)a3;
  - (void)deserializeInstanceAccelerationStructure:(id)a0 primitiveAccelerationStructures:(id)a1 fromBuffer:(id)a2 serializedBufferOffset:(unsigned long long)a3;
  - (void)deserializeInstanceAccelerationStructure:(id)a0 primitiveAccelerationStructures:(id)a1 fromBuffer:(id)a2 serializedBufferOffset:(unsigned long long)a3 withDescriptor:(id)a4;
  - (void)deserializePrimitiveAccelerationStructure:(id)a0 fromBuffer:(id)a1 serializedBufferOffset:(unsigned long long)a2;
  - (void)deserializePrimitiveAccelerationStructure:(id)a0 fromBuffer:(id)a1 serializedBufferOffset:(unsigned long long)a2 withDescriptor:(id)a3;
  - (id)device;
  - (void)endEncoding;
  - (id)endEncodingAndRetrieveProgramAddressTable;
  - (unsigned long long)globalTraceObjectID;
  - (void)insertDebugSignpost:(id)a0;
  - (void)popDebugGroup;
  - (void)refitAccelerationStructure:(id)a0 descriptor:(id)a1 destination:(id)a2 scratchBuffer:(id)a3 scratchBufferOffset:(unsigned long long)a4;
  - (void)refitAccelerationStructure:(id)a0 descriptor:(id)a1 destination:(id)a2 scratchBuffer:(id)a3 scratchBufferOffset:(unsigned long long)a4 options:(unsigned long long)a5;
  - (void)sampleCountersInBuffer:(id)a0 atSampleIndex:(unsigned long long)a1 withBarrier:(char)a2;
  - (void)serializeInstanceAccelerationStructure:(id)a0 primitiveAccelerationStructures:(id)a1 toBuffer:(id)a2 serializedBufferOffset:(unsigned long long)a3;
  - (void)serializePrimitiveAccelerationStructure:(id)a0 toBuffer:(id)a1 serializedBufferOffset:(unsigned long long)a2;
  - (void)setLabel:(id)a0;
  - (void)updateFence:(id)a0;
  - (void)useHeap:(id)a0;
  - (void)useResource:(id)a0 usage:(unsigned long long)a1;
  - (void)useResources:(const id *)a0 count:(unsigned long long)a1 usage:(unsigned long long)a2;
  - (void)waitForFence:(id)a0;
  - (void)writeAccelerationStructureSerializationData:(id)a0 toBuffer:(id)a1 offset:(unsigned long long)a2;
  - (void)writeAccelerationStructureTraversalDepth:(id)a0 toBuffer:(id)a1 offset:(unsigned long long)a2;
  - (void)writeCompactedAccelerationStructureSize:(id)a0 toBuffer:(id)a1 offset:(unsigned long long)a2;
  - (void)writeCompactedAccelerationStructureSize:(id)a0 toBuffer:(id)a1 offset:(unsigned long long)a2 sizeDataType:(unsigned long long)a3;
  - (void)writeDeserializedAccelerationStructureSize:(id)a0 serializedOffset:(unsigned long long)a1 toBuffer:(id)a2 sizeBufferOffset:(unsigned long long)a3;
  - (void)writeDeserializedPrimitiveAccelerationStructureSizes:(id)a0 serializedOffset:(unsigned long long)a1 toBuffer:(id)a2 sizesBufferOffset:(unsigned long long)a3;
  - (void)writeGenericBVHStructureOfAccelerationStructure:(id)a0 headerBuffer:(id)a1 headerBufferOffset:(unsigned long long)a2 innerNodeBuffer:(id)a3 innerNodeBufferOffset:(unsigned long long)a4 leafNodeBuffer:(id)a5 leafNodeBufferOffset:(unsigned long long)a6 primitiveBuffer:(id)a7 primitiveBufferOffset:(unsigned long long)a8 geometryBuffer:(id)a9 geometryOffset:(unsigned long long)a10 instanceTransformBuffer:(id)a11 instanceTransformOffset:(unsigned long long)a12 controlPointBuffer:(id)a13 controlPointBufferOffset:(unsigned long long)a14;
  - (char)writeGenericBVHStructureOfAccelerationStructure:(id)a0 into:(id)a1;
  - (char)writeGenericBVHStructureSizesOfAccelerationStructure:(id)a0 into:(id)a1;
  - (void)writeGenericBVHStructureSizesOfAccelerationStructure:(id)a0 toBuffer:(id)a1 sizesBufferOffset:(unsigned long long)a2;
  - (void)writeGeometryOfAccelerationStructure:(id)a0 toBuffer:(id)a1 geometryBufferOffset:(unsigned long long)a2;
  - (void)writeGeometrySizeOfAccelerationStructure:(id)a0 toBuffer:(id)a1 sizeBufferOffset:(unsigned long long)a2;
  - (void)writeSerializedAccelerationStructureSize:(id)a0 toBuffer:(id)a1 sizeBufferOffset:(unsigned long long)a2;
  - (void)endBVHSubstream;
  - (void)beginBVHSubstream;
  - (id)initWithCommandBuffer:(id)a0;
  - (id)initWithCommandBuffer:(id)a0 descriptor:(id)a1;
  - (char)isSupportedVersion:(unsigned long long)a0;
  - (void)substreamSynchronizeAccelerationStructures:(id)a0 access:(unsigned long long)a1;
  - (void)substreamSynchronizeDescriptor:(id)a0 access:(unsigned long long)a1;
@end

@interface _MTLSamplerState : NSObject {
  @"<MTLDevice>" _device;  // offset 8, size 8
  @"NSString" _label;  // offset 16, size 8
  Q _pixelFormat;  // offset 24, size 8
  Q _resourceIndex;  // offset 32, size 8
  Q _gpuAddress;  // offset 40, size 8
}
  - (void)dealloc;
  - (id)description;
  - (unsigned long long)uniqueIdentifier;
  - (id)device;
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)gpuAddress;
  - (unsigned long long)gpuHandle;
  - (MTLResourceID)gpuResourceID;
  - (id)label;
  - (unsigned long long)pixelFormat;
  - (unsigned long long)resourceIndex;
  - (id)initWithDevice:(id)a0 samplerDescriptor:(id)a1;
@end

@interface _MTLSharedEvent : IOSurfaceSharedEvent {
  Q _labelTraceID;  // offset 40, size 8
  @"NSString" _label;  // offset 48, size 8
  {os_unfair_lock_s="_os_unfair_lock_opaque"I} _labelLock;  // offset 56, size 4
}
  + (char)supportsSecureCoding;
@end

@interface _PipelineLibrarySerializer : NSObject {
  ^v _binarySerializer;  // offset 8, size 8
}
  - (void)dealloc;
  - (id)init;
  - (unsigned long long)totalSize;
  - (id)addComputePipelineDescriptor:(const void *)a0;
  - (unsigned long long)addLibrary:(void *)a0;
  - (id)addMeshRenderPipelineDescriptor:(const void *)a0;
  - (id)addRenderPipelineDescriptor:(const void *)a0;
  - (id)addSpecializedFunction:(id)a0 descriptor:(const void *)a1;
  - (id)addTileRenderPipelineDescriptor:(const void *)a0;
  - (unsigned long long)writeToMemory:(char *)a0 size:(unsigned long long)a1;
@end

