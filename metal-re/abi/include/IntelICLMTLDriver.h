struct ChalKernels {
  unsigned int f0;
  CHAL_DECODED_BINARY_INFO * f1;
};

struct ConvParams {
  unsigned int f0;
  unsigned int f1;
  unsigned int f2;
  unsigned int f3;
  unsigned int f4;
  unsigned int f5;
  unsigned int f6;
  unsigned int f7;
  unsigned int f8;
  unsigned int f9;
  unsigned int f10;
  float * * f11;
  MPSCNNBatchNormParamsForInference * f12;
  bool f13;
  bool f14;
  bool f15;
  bool f16;
  bool f17;
  bool f18;
  bool f19;
  bool f20;
  bool f21;
  bool f22;
  bool f23;
  bool f24;
  bool f25;
  int f26;
  float * f27;
  float f28;
};

struct FenceGroupAllocationBlockList {
  FenceGroupAllocationBlock * f0;
};

struct FenceGroupList {
  FenceGroup * f0;
};

struct FenceGroupPool {
  FenceGroupList f0;
  FenceGroupAllocationBlockList f1;
  id f2;
};

struct IGContextStateDescriptor {
  IntelStateHeaps * f0;
  IntelState * f1;
  ChalContext * f2;
  IGContextStateDescriptorFlags f3;
};

union IGContextStateDescriptorFlags {
  unsigned int f0;
  ? f1;
};

struct IGMDAPIMetal {
  void * /* unknown */ * * f0;
  unsigned int f1;
  MDAPIGfxCapsRec f2;
  IGTelemetryGPU * f3;
  _WA_TABLE * f4;
  MDAPIConfigRegs * f5;
  MDAPIConfigRegs * f6;
  void * f7;
  IGTelemetryMetal *[64*][64*] f8;
};

struct IndirectArgumentBufferCapabilities {
  unsigned int /*:1*/ f0;
  unsigned int /*:1*/ f1;
  unsigned int /*:1*/ f2;
  unsigned int /*:29*/ f3;
};

struct MDAPIGfxCapsRec {
  unsigned int f0;
  unsigned int f1;
  unsigned int f2;
  unsigned int f3;
  unsigned int f4;
  unsigned int f5;
  unsigned int f6;
  unsigned int f7;
  unsigned int f8;
  unsigned int f9;
  unsigned int f10;
  unsigned int f11;
  unsigned int f12;
  unsigned int f13;
  unsigned int f14;
  unsigned int f15;
  unsigned int f16;
  unsigned int f17;
  unsigned int f18;
  unsigned int f19;
  unsigned int f20;
  unsigned int f21;
  unsigned int f22;
  unsigned int f23;
  unsigned int f24;
  unsigned int f25;
  unsigned int f26;
  unsigned int f27;
  unsigned int f28;
  unsigned int f29;
  unsigned int f30;
  unsigned int f31;
  unsigned int f32;
};

struct MPSPluginCNNConvolutionData {
  unsigned int f0;
  int f1;
  unsigned int f2;
  void * f3;
  float * f4;
  float * f5;
  MPSCNNBatchNormParamsForInference * * f6;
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

struct MTLTargetDeviceArch {
  unsigned long long f0;
  unsigned int f1;
  char * f2;
};

struct StatInfoRec {
  id f0;
  id f1;
  unsigned int f2;
  unsigned int f3;
  unsigned int f4;
  unsigned int f5;
  unsigned int f6;
};

struct TelemetryEncoderNode {
  TelemetryEncoderNode * f0;
  unsigned int f1;
  unsigned int f2;
  TelemetrySampleList * f3;
  TelemetrySampleList * f4;
};

struct TelemetryMtlCmdBufNode {
  unsigned int f0;
  TelemetryEncoderNode * f1;
  TelemetryEncoderNode * f2;
};

struct _NSRange {
  unsigned long long f0;
  unsigned long long f1;
};

struct cnnFusedWinogradKernelInfo {
  int f0;
  int f1;
  CHAL_DECODED_BINARY_INFO * f2;
  ? f3;
  ? f4;
  id f5;
  id f6;
  id f7;
};

struct cnnGEMMKernelInfo {
  id f0;
  id f1;
  id f2;
  id f3;
  int f4;
  CHAL_DECODED_BINARY_INFO * f5;
  CHAL_DECODED_BINARY_INFO * f6;
  CHAL_DECODED_BINARY_INFO * f7;
  CHAL_DECODED_BINARY_INFO * f8;
  CHAL_DECODED_BINARY_INFO * f9;
  CHAL_DECODED_BINARY_INFO * f10;
  CHAL_DECODED_BINARY_INFO * f11;
  ? f12;
  ? f13;
  ? f14;
  ? f15;
  ? f16;
  ? f17;
  unsigned long long f18;
  int f19;
  float f20;
  float f21;
};

struct cnnMBR1x1KernelInfo {
  CHAL_DECODED_BINARY_INFO * f0;
  CHAL_DECODED_BINARY_INFO * f1;
  CHAL_DECODED_BINARY_INFO * f2;
  id f3;
  unsigned int f4;
  unsigned int f5;
  unsigned int f6;
  unsigned int f7;
  unsigned int f8;
  unsigned int f9;
  unsigned int f10;
  float f11;
  float f12;
  unsigned int f13;
};

struct cnnSepWinogradKernelInfo {
  int f0;
  int f1;
  int f2;
  int f3;
  CHAL_DECODED_BINARY_INFO * f4;
  CHAL_DECODED_BINARY_INFO * f5;
  CHAL_DECODED_BINARY_INFO * f6;
  ? f7;
  ? f8;
  ? f9;
  ? f10;
  ? f11;
  ? f12;
  id f13;
  id f14;
  id f15;
  id f16;
  id f17;
};

struct gemmConvTexInfo {
  unsigned long long f0;
  unsigned long long f1;
  unsigned long long f2;
};

struct sFunctionLibraryDecodeInfo {
  bool f0;
  bool f1;
  bool f2;
  bool f3;
  bool f4;
  bool f5;
  bool[3I][3B][3I][3I][3B] f6;
  unsigned int f7;
  unsigned long long[32I] f8;
  unsigned int f9;
  unsigned long long[3^{CHAL_DECODED_BINARY_INFO}] f10;
  unsigned int f11;
  void * f12;
  void * f13;
  ? * f14;
};

struct sICBHeaderFlags {
  unsigned int /*:1*/ f0;
  unsigned int /*:1*/ f1;
  unsigned int /*:1*/ f2;
  unsigned int /*:1*/ f3;
  unsigned int /*:1*/ f4;
  unsigned int /*:1*/ f5;
  unsigned int /*:1*/ f6;
  unsigned int /*:25*/ f7;
};

struct sICBWorkaroundFlags {
  unsigned int /*:1*/ f0;
  unsigned int /*:31*/ f1;
};

struct sIGICBComputeHeader {
  sIndirectCommandBufferDebugHeader f0;
  unsigned long long f1;
  unsigned int f2;
  unsigned int f3;
  unsigned long long f4;
  unsigned int f5;
  ? f6;
  unsigned int f7;
  unsigned int f8;
  unsigned int f9;
  unsigned int f10;
  unsigned int f11;
  unsigned int f12;
  unsigned int f13;
  unsigned int f14;
  unsigned int f15;
  unsigned int f16;
  unsigned int f17;
  unsigned int f18;
  unsigned int f19;
  unsigned int f20;
  unsigned int f21;
  unsigned int f22;
  unsigned int f23;
  unsigned int f24;
  unsigned int f25;
  unsigned int f26;
  unsigned int f27;
  unsigned int f28;
  unsigned int f29;
  unsigned int f30;
  unsigned int f31;
  unsigned int f32;
  unsigned int f33;
  unsigned int f34;
  unsigned int f35;
  unsigned int f36;
  unsigned int f37;
  unsigned long long f38;
  unsigned int f39;
  unsigned int f40;
  unsigned long long f41;
};

struct sIGIndirectRenderCommandHeader {
  sIndirectCommandBufferDebugHeader f0;
  unsigned int f1;
  unsigned int f2;
  unsigned int f3;
  unsigned int f4;
  unsigned int f5;
  unsigned int f6;
  unsigned long long f7;
  unsigned long long f8;
  sICBHeaderFlags f9;
  unsigned int f10;
  unsigned int f11;
  unsigned int f12;
  unsigned int f13;
  sICBWorkaroundFlags f14;
  unsigned int f15;
  unsigned int f16;
  unsigned int f17;
  unsigned int f18;
  ? f19;
  unsigned int f20;
  unsigned int f21;
  unsigned int f22;
  unsigned int f23;
  unsigned int f24;
  unsigned int f25;
  unsigned int f26;
  unsigned int f27;
  unsigned int f28;
  unsigned int f29;
  unsigned int f30;
  unsigned int f31;
  unsigned int f32;
  unsigned int f33;
  unsigned int f34;
  unsigned int f35;
  unsigned int f36;
  unsigned int f37;
  unsigned int f38;
  unsigned int f39;
  unsigned int f40;
  unsigned int f41;
  unsigned long long f42;
  unsigned int f43;
};

struct sIGPSODeltaFlags {
  unsigned char f0;
  unsigned char f1;
  ? f2;
};

struct sIndirectCommandBufferDebugHeader {
  unsigned long long f0;
  unsigned int f1;
  unsigned char f2;
  unsigned char f3;
  unsigned char f4;
  unsigned char f5;
  unsigned char f6;
  unsigned char f7;
  unsigned char f8;
  unsigned char f9;
  unsigned char f10;
  unsigned char f11;
  unsigned char f12;
  unsigned long long f13;
};

struct sURBInfo {
  unsigned int f0;
  unsigned int f1;
};

// Generated from /System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/MacOS/AppleIntelICLGraphicsMTLDriver
// image base 0x7ffb04497000, rebuild pointers <sharedRegionStart base=0x7ff800000000>
// Declarations are decoded from the shipped ObjC type encodings, not from
// documentation: argument types, struct layouts and ivar offsets are the
// ones this build actually uses.
#import <Foundation/Foundation.h>

@protocol MPSExternalCNNBinary
@end

@protocol MPSExternalCNNConvolution
@end

@protocol MPSExternalCNNConvolutionGradient
@end

@protocol MPSExternalCNNPoolingAverage
@end

@protocol MPSExternalCNNPoolingMax
@end

@protocol MPSExternalCNNUnary
@end

@protocol MPSExternalMatrixMultiplication
@end

@protocol MPSExternalMatrixVectorMultiplication
@end

@protocol MPSExternalPluginBase
  // required instance
  - (id)initWithDevice:(id)a0;
  - (id)device;
  - (unsigned long long)maxBatchSize;
@end

@protocol MPSPlugin
@end

@protocol MTLAllocation
  // required instance
  - (unsigned long long)allocatedSize;
@end

@protocol MTLBlitCommandEncoder
  // required instance
  - (void)synchronizeTexture:(id)a0 slice:(unsigned long long)a1 level:(unsigned long long)a2;
  - (void)copyFromBuffer:(id)a0 sourceOffset:(unsigned long long)a1 sourceBytesPerRow:(unsigned long long)a2 sourceBytesPerImage:(unsigned long long)a3 sourceSize:(?)a4 toTexture:(id)a5 destinationSlice:(unsigned long long)a6 destinationLevel:(unsigned long long)a7 destinationOrigin:(?)a8;
  - (void)copyFromBuffer:(id)a0 sourceOffset:(unsigned long long)a1 sourceBytesPerRow:(unsigned long long)a2 sourceBytesPerImage:(unsigned long long)a3 sourceSize:(?)a4 toTexture:(id)a5 destinationSlice:(unsigned long long)a6 destinationLevel:(unsigned long long)a7 destinationOrigin:(?)a8 options:(unsigned long long)a9;
  - (void)copyFromBuffer:(id)a0 sourceOffset:(unsigned long long)a1 toBuffer:(id)a2 destinationOffset:(unsigned long long)a3 size:(unsigned long long)a4;
  - (void)copyFromTexture:(id)a0 sourceSlice:(unsigned long long)a1 sourceLevel:(unsigned long long)a2 sourceOrigin:(?)a3 sourceSize:(?)a4 toBuffer:(id)a5 destinationOffset:(unsigned long long)a6 destinationBytesPerRow:(unsigned long long)a7 destinationBytesPerImage:(unsigned long long)a8;
  - (void)copyFromTexture:(id)a0 sourceSlice:(unsigned long long)a1 sourceLevel:(unsigned long long)a2 sourceOrigin:(?)a3 sourceSize:(?)a4 toBuffer:(id)a5 destinationOffset:(unsigned long long)a6 destinationBytesPerRow:(unsigned long long)a7 destinationBytesPerImage:(unsigned long long)a8 options:(unsigned long long)a9;
  - (void)copyFromTexture:(id)a0 sourceSlice:(unsigned long long)a1 sourceLevel:(unsigned long long)a2 sourceOrigin:(?)a3 sourceSize:(?)a4 toTexture:(id)a5 destinationSlice:(unsigned long long)a6 destinationLevel:(unsigned long long)a7 destinationOrigin:(?)a8;
  - (void)copyFromTexture:(id)a0 sourceSlice:(unsigned long long)a1 sourceLevel:(unsigned long long)a2 toTexture:(id)a3 destinationSlice:(unsigned long long)a4 destinationLevel:(unsigned long long)a5 sliceCount:(unsigned long long)a6 levelCount:(unsigned long long)a7;
  - (void)copyFromTexture:(id)a0 toTexture:(id)a1;
  - (void)copyIndirectCommandBuffer:(id)a0 sourceRange:(_NSRange)a1 destination:(id)a2 destinationIndex:(unsigned long long)a3;
  - (void)fillBuffer:(id)a0 range:(_NSRange)a1 value:(unsigned char)a2;
  - (void)generateMipmapsForTexture:(id)a0;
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

@protocol MTLBufferSPI
  // required instance
  - (void)didModifyRange:(_NSRange)a0;
  - (__IOSurface *)_aneIOSurface;
  - (__IOSurface *)iosurface;
  - (id)newLinearTextureWithDescriptor:(id)a0 offset:(unsigned long long)a1 bytesPerRow:(unsigned long long)a2 bytesPerImage:(unsigned long long)a3;
  - (id)newTiledTextureWithDescriptor:(id)a0 offset:(unsigned long long)a1 bytesPerRow:(unsigned long long)a2;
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

@protocol MTLCommandBufferSPI
  // required instance
  - (id)deadlineProfile;
  - (void)addPurgedHeap:(id)a0;
  - (void)addPurgedResource:(id)a0;
  - (char)commitAndWaitUntilSubmittedWithDeadline:(unsigned long long)a0;
  - (void)commitWithDeadline:(unsigned long long)a0;
  - (void)encodeConditionalAbortEvent:(id)a0;
  - (void)encodeDashboardFinalizeForResourceGroup:(id)a0 dashboard:(unsigned long long)a1 value:(unsigned long long)a2 forIndex:(unsigned long long)a3;
  - (void)encodeDashboardFinalizeForResourceGroup:(id)a0 dashboard:(unsigned long long)a1 values:(const unsigned long long *)a2 indices:(const unsigned long long *)a3 count:(unsigned long long)a4;
  - (void)encodeDashboardTagForResourceGroup:(id)a0;
  - (void)encodeSignalEvent:(id)a0 value:(unsigned long long)a1 agentMask:(unsigned long long)a2;
  - (char)isProfilingEnabled;
  - (void)presentDrawable:(id)a0 options:(id)a1;
  - (id)profilingResults;
  - (void)setLogs:(id)a0;
  - (void)setProfilingEnabled:(char)a0;
  - (void)setResponsibleTaskIDs:(const unsigned int *)a0 count:(unsigned int)a1;
  - (void)setSharedIndirectionTable:(char)a0;
  - (char)sharedIndirectionTable;
  - (id)userDictionary;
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

@protocol MTLCommandQueue
  // required instance
  - (void)addResidencySet:(id)a0;
  - (void)addResidencySets:(const id *)a0 count:(unsigned long long)a1;
  - (id)commandBuffer;
  - (id)commandBufferWithDescriptor:(id)a0;
  - (id)commandBufferWithUnretainedReferences;
  - (id)device;
  - (void)insertDebugCaptureBoundary;
  - (id)label;
  - (void)removeResidencySet:(id)a0;
  - (void)removeResidencySets:(const id *)a0 count:(unsigned long long)a1;
  - (void)setLabel:(id)a0;
@end

@protocol MTLCommandQueueSPI
  // required instance
  - (void)finish;
  - (id)completionQueue;
  - (char)disableCrossQueueHazardTracking;
  - (char)setGPUPriority:(unsigned long long)a0;
  - (int)backgroundTrackingPID;
  - (id)commitQueue;
  - (char)commitSynchronously;
  - (char)commitsWithQoS;
  - (char)executionEnabled;
  - (unsigned long long)getBackgroundGPUPriority;
  - (unsigned long long)getGPUPriority;
  - (char)isOpenGLQueue;
  - (char)isProfilingEnabled;
  - (unsigned long long)maxCommandBufferCount;
  - (unsigned long long)qosLevel;
  - (char)setBackgroundGPUPriority:(unsigned long long)a0;
  - (char)setBackgroundGPUPriority:(unsigned long long)a0 offset:(unsigned short)a1;
  - (void)setBackgroundTrackingPID:(int)a0;
  - (void)setCompletionQueue:(id)a0;
  - (void)setExecutionEnabled:(char)a0;
  - (char)setGPUPriority:(unsigned long long)a0 offset:(unsigned short)a1;
  - (void)setProfilingEnabled:(char)a0;
  - (void)setSkipRender:(char)a0;
  - (void)setSubmissionQueue:(id)a0;
  - (char)skipRender;
@end

@protocol MTLComputeCommandEncoder
  // required instance
  - (void)useHeaps:(const id *)a0 count:(unsigned long long)a1;
  - (void)dispatchThreadgroups:(?)a0 threadsPerThreadgroup:(?)a1;
  - (void)dispatchThreadgroupsWithIndirectBuffer:(id)a0 indirectBufferOffset:(unsigned long long)a1 threadsPerThreadgroup:(?)a2;
  - (void)dispatchThreads:(?)a0 threadsPerThreadgroup:(?)a1;
  - (unsigned long long)dispatchType;
  - (void)executeCommandsInBuffer:(id)a0 indirectBuffer:(id)a1 indirectBufferOffset:(unsigned long long)a2;
  - (void)executeCommandsInBuffer:(id)a0 withRange:(_NSRange)a1;
  - (void)memoryBarrierWithResources:(const id *)a0 count:(unsigned long long)a1;
  - (void)memoryBarrierWithScope:(unsigned long long)a0;
  - (void)sampleCountersInBuffer:(id)a0 atSampleIndex:(unsigned long long)a1 withBarrier:(char)a2;
  - (void)setAccelerationStructure:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setBuffer:(id)a0 offset:(unsigned long long)a1 attributeStride:(unsigned long long)a2 atIndex:(unsigned long long)a3;
  - (void)setBufferOffset:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setBufferOffset:(unsigned long long)a0 attributeStride:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 attributeStrides:(const unsigned long long *)a2 withRange:(_NSRange)a3;
  - (void)setBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 withRange:(_NSRange)a2;
  - (void)setBytes:(const void *)a0 length:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setBytes:(const void *)a0 length:(unsigned long long)a1 attributeStride:(unsigned long long)a2 atIndex:(unsigned long long)a3;
  - (void)setComputePipelineState:(id)a0;
  - (void)setImageblockWidth:(unsigned long long)a0 height:(unsigned long long)a1;
  - (void)setIntersectionFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setIntersectionFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (void)setSamplerState:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setSamplerState:(id)a0 lodMinClamp:(float)a1 lodMaxClamp:(float)a2 atIndex:(unsigned long long)a3;
  - (void)setSamplerStates:(const id *)a0 lodMinClamps:(const float *)a1 lodMaxClamps:(const float *)a2 withRange:(_NSRange)a3;
  - (void)setSamplerStates:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setStageInRegion:(?)a0;
  - (void)setStageInRegionWithIndirectBuffer:(id)a0 indirectBufferOffset:(unsigned long long)a1;
  - (void)setTexture:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setTextures:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setThreadgroupMemoryLength:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setVisibleFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setVisibleFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (void)updateFence:(id)a0;
  - (void)useHeap:(id)a0;
  - (void)useResource:(id)a0 usage:(unsigned long long)a1;
  - (void)useResources:(const id *)a0 count:(unsigned long long)a1 usage:(unsigned long long)a2;
  - (void)waitForFence:(id)a0;
@end

@protocol MTLComputeCommandEncoderSPI
  // required instance
  - (void)setThreadgroupDistributionMode:(long long)a0;
  - (id)newKernelDebugInfo;
  - (void)setThreadgroupDistributionModeWithClusterGroupIndex:(unsigned int)a0;
  - (void)setThreadgroupPackingDisabled:(char)a0;
  - (void)useResidencySet:(id)a0;
  - (void)useResidencySets:(const id *)a0 count:(unsigned long long)a1;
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

@protocol MTLComputePipelineStateSPI
  // required instance
  - (unsigned long long)uniqueIdentifier;
  - (unsigned long long)allocatedSize;
  - (id)debugInstrumentationData;
  - (unsigned int)getComputeKernelTelemetryID;
  - (unsigned long long)gpuHandle;
  - (long long)shaderValidationState;
  - (unsigned long long)staticThreadgroupMemoryLength;
  - (long long)textureWriteRoundingMode;
@end

@protocol MTLCounterSampleBuffer
  // required instance
  - (id)device;
  - (id)label;
  - (id)resolveCounterRange:(_NSRange)a0;
  - (unsigned long long)sampleCount;
@end

@protocol MTLDepthStencilState
  // required instance
  - (id)device;
  - (id)label;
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

@protocol MTLHeap
  // required instance
  - (long long)type;
  - (unsigned long long)resourceOptions;
  - (unsigned long long)cpuCacheMode;
  - (unsigned long long)currentAllocatedSize;
  - (id)device;
  - (unsigned long long)hazardTrackingMode;
  - (id)label;
  - (unsigned long long)maxAvailableSizeWithAlignment:(unsigned long long)a0;
  - (id)newAccelerationStructureWithDescriptor:(id)a0;
  - (id)newAccelerationStructureWithDescriptor:(id)a0 offset:(unsigned long long)a1;
  - (id)newAccelerationStructureWithSize:(unsigned long long)a0;
  - (id)newAccelerationStructureWithSize:(unsigned long long)a0 offset:(unsigned long long)a1;
  - (id)newBufferWithLength:(unsigned long long)a0 options:(unsigned long long)a1;
  - (id)newBufferWithLength:(unsigned long long)a0 options:(unsigned long long)a1 offset:(unsigned long long)a2;
  - (id)newTextureWithDescriptor:(id)a0;
  - (id)newTextureWithDescriptor:(id)a0 offset:(unsigned long long)a1;
  - (void)setLabel:(id)a0;
  - (unsigned long long)setPurgeableState:(unsigned long long)a0;
  - (unsigned long long)size;
  - (unsigned long long)storageMode;
  - (unsigned long long)usedSize;
@end

@protocol MTLHeapSPI
  // required instance
  - (id)formattedDescription:(unsigned long long)a0;
  - (unsigned long long)memoryPoolId;
  - (id)newAccelerationStructureWithSize:(unsigned long long)a0 offset:(unsigned long long)a1 resourceIndex:(unsigned long long)a2;
  - (id)newAccelerationStructureWithSize:(unsigned long long)a0 resourceIndex:(unsigned long long)a1;
  - (unsigned long long)unfilteredResourceOptions;
@end

@protocol MTLIndirectArgumentEncoder
  // required instance
  - (void)setRenderPipelineState:(id)a0 atIndex:(unsigned long long)a1;
  - (unsigned long long)alignment;
  - (void *)constantDataAtIndex:(unsigned long long)a0;
  - (id)device;
  - (unsigned long long)encodedLength;
  - (id)label;
  - (void)setBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 withRange:(_NSRange)a2;
  - (void)setLabel:(id)a0;
  - (void)setRenderPipelineStates:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setSamplerState:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setSamplerStates:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setTexture:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setTextures:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setIndirectArgumentBuffer:(id)a0 offset:(unsigned long long)a1;
@end

@protocol MTLIndirectArgumentEncoderSPI
  // required instance
  - (id)layout;
@end

@protocol MTLIndirectCommandBuffer
  // required instance
  - (void)resetWithRange:(_NSRange)a0;
  - (MTLResourceID)gpuResourceID;
  - (id)indirectComputeCommandAtIndex:(unsigned long long)a0;
  - (id)indirectRenderCommandAtIndex:(unsigned long long)a0;
  - (unsigned long long)size;
@end

@protocol MTLIndirectCommandBufferSPI
  // required instance
  - (unsigned long long)uniqueIdentifier;
  - (void)getHeader:(void * *)a0 headerSize:(unsigned long long *)a1;
  - (unsigned long long)gpuHandle;
  - (unsigned long long)storageMode;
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

@protocol MTLIndirectComputeCommandEncoder
  // required instance
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
@end

@protocol MTLIndirectComputeCommandEncoderSPI
  // required instance
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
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

@protocol MTLIndirectRenderCommandEncoder
  // required instance
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
@end

@protocol MTLIndirectRenderCommandEncoderSPI
  // required instance
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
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

@protocol MTLParallelRenderCommandEncoderSPI
  // required instance
  - (char)separateCommits;
  - (void)setSeparateCommits:(char)a0;
@end

@protocol MTLPerformanceStateAssertion
  // required instance
  - (long long)requestedPerformanceState;
  - (char)wasPerformanceStateAssertionMaintained;
@end

@protocol MTLPipelineStateWithProgramAddressTable
  // required instance
  - (id)pipelineBinaries;
@end

@protocol MTLRenderCommandEncoder
  // required instance
  - (void)setObjectBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setScissorRect:(?)a0;
  - (void)setTileSamplerStates:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setVertexBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)useHeap:(id)a0 stages:(unsigned long long)a1;
  - (void)setMeshSamplerStates:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setVisibilityResultMode:(unsigned long long)a0 offset:(unsigned long long)a1;
  - (void)useHeaps:(const id *)a0 count:(unsigned long long)a1;
  - (void)dispatchThreadsPerTile:(?)a0;
  - (void)drawIndexedPatches:(unsigned long long)a0 patchIndexBuffer:(id)a1 patchIndexBufferOffset:(unsigned long long)a2 controlPointIndexBuffer:(id)a3 controlPointIndexBufferOffset:(unsigned long long)a4 indirectBuffer:(id)a5 indirectBufferOffset:(unsigned long long)a6;
  - (void)drawIndexedPatches:(unsigned long long)a0 patchStart:(unsigned long long)a1 patchCount:(unsigned long long)a2 patchIndexBuffer:(id)a3 patchIndexBufferOffset:(unsigned long long)a4 controlPointIndexBuffer:(id)a5 controlPointIndexBufferOffset:(unsigned long long)a6 instanceCount:(unsigned long long)a7 baseInstance:(unsigned long long)a8;
  - (void)drawIndexedPrimitives:(unsigned long long)a0 indexCount:(unsigned long long)a1 indexType:(unsigned long long)a2 indexBuffer:(id)a3 indexBufferOffset:(unsigned long long)a4;
  - (void)drawIndexedPrimitives:(unsigned long long)a0 indexCount:(unsigned long long)a1 indexType:(unsigned long long)a2 indexBuffer:(id)a3 indexBufferOffset:(unsigned long long)a4 instanceCount:(unsigned long long)a5;
  - (void)drawIndexedPrimitives:(unsigned long long)a0 indexCount:(unsigned long long)a1 indexType:(unsigned long long)a2 indexBuffer:(id)a3 indexBufferOffset:(unsigned long long)a4 instanceCount:(unsigned long long)a5 baseVertex:(long long)a6 baseInstance:(unsigned long long)a7;
  - (void)drawIndexedPrimitives:(unsigned long long)a0 indexType:(unsigned long long)a1 indexBuffer:(id)a2 indexBufferOffset:(unsigned long long)a3 indirectBuffer:(id)a4 indirectBufferOffset:(unsigned long long)a5;
  - (void)drawMeshThreadgroups:(?)a0 threadsPerObjectThreadgroup:(?)a1 threadsPerMeshThreadgroup:(?)a2;
  - (void)drawMeshThreadgroupsWithIndirectBuffer:(id)a0 indirectBufferOffset:(unsigned long long)a1 threadsPerObjectThreadgroup:(?)a2 threadsPerMeshThreadgroup:(?)a3;
  - (void)drawMeshThreads:(?)a0 threadsPerObjectThreadgroup:(?)a1 threadsPerMeshThreadgroup:(?)a2;
  - (void)drawPatches:(unsigned long long)a0 patchIndexBuffer:(id)a1 patchIndexBufferOffset:(unsigned long long)a2 indirectBuffer:(id)a3 indirectBufferOffset:(unsigned long long)a4;
  - (void)drawPatches:(unsigned long long)a0 patchStart:(unsigned long long)a1 patchCount:(unsigned long long)a2 patchIndexBuffer:(id)a3 patchIndexBufferOffset:(unsigned long long)a4 instanceCount:(unsigned long long)a5 baseInstance:(unsigned long long)a6;
  - (void)drawPrimitives:(unsigned long long)a0 indirectBuffer:(id)a1 indirectBufferOffset:(unsigned long long)a2;
  - (void)drawPrimitives:(unsigned long long)a0 vertexStart:(unsigned long long)a1 vertexCount:(unsigned long long)a2;
  - (void)drawPrimitives:(unsigned long long)a0 vertexStart:(unsigned long long)a1 vertexCount:(unsigned long long)a2 instanceCount:(unsigned long long)a3;
  - (void)drawPrimitives:(unsigned long long)a0 vertexStart:(unsigned long long)a1 vertexCount:(unsigned long long)a2 instanceCount:(unsigned long long)a3 baseInstance:(unsigned long long)a4;
  - (void)executeCommandsInBuffer:(id)a0 indirectBuffer:(id)a1 indirectBufferOffset:(unsigned long long)a2;
  - (void)executeCommandsInBuffer:(id)a0 withRange:(_NSRange)a1;
  - (void)memoryBarrierWithResources:(const id *)a0 count:(unsigned long long)a1 afterStages:(unsigned long long)a2 beforeStages:(unsigned long long)a3;
  - (void)memoryBarrierWithScope:(unsigned long long)a0 afterStages:(unsigned long long)a1 beforeStages:(unsigned long long)a2;
  - (void)sampleCountersInBuffer:(id)a0 atSampleIndex:(unsigned long long)a1 withBarrier:(char)a2;
  - (void)setBlendColorRed:(float)a0 green:(float)a1 blue:(float)a2 alpha:(float)a3;
  - (void)setColorStoreAction:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setColorStoreActionOptions:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setCullMode:(unsigned long long)a0;
  - (void)setDepthBias:(float)a0 slopeScale:(float)a1 clamp:(float)a2;
  - (void)setDepthClipMode:(unsigned long long)a0;
  - (void)setDepthStencilState:(id)a0;
  - (void)setDepthStoreAction:(unsigned long long)a0;
  - (void)setDepthStoreActionOptions:(unsigned long long)a0;
  - (void)setFragmentAccelerationStructure:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setFragmentBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setFragmentBufferOffset:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setFragmentBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 withRange:(_NSRange)a2;
  - (void)setFragmentBytes:(const void *)a0 length:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setFragmentIntersectionFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setFragmentIntersectionFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (void)setFragmentSamplerState:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setFragmentSamplerState:(id)a0 lodMinClamp:(float)a1 lodMaxClamp:(float)a2 atIndex:(unsigned long long)a3;
  - (void)setFragmentSamplerStates:(const id *)a0 lodMinClamps:(const float *)a1 lodMaxClamps:(const float *)a2 withRange:(_NSRange)a3;
  - (void)setFragmentSamplerStates:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setFragmentTexture:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setFragmentTextures:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setFragmentVisibleFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setFragmentVisibleFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (void)setFrontFacingWinding:(unsigned long long)a0;
  - (void)setMeshBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setMeshBufferOffset:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setMeshBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 withRange:(_NSRange)a2;
  - (void)setMeshBytes:(const void *)a0 length:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setMeshSamplerState:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setMeshSamplerState:(id)a0 lodMinClamp:(float)a1 lodMaxClamp:(float)a2 atIndex:(unsigned long long)a3;
  - (void)setMeshSamplerStates:(const id *)a0 lodMinClamps:(const float *)a1 lodMaxClamps:(const float *)a2 withRange:(_NSRange)a3;
  - (void)setMeshTexture:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setMeshTextures:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setObjectBufferOffset:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setObjectBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 withRange:(_NSRange)a2;
  - (void)setObjectBytes:(const void *)a0 length:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setObjectSamplerState:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setObjectSamplerState:(id)a0 lodMinClamp:(float)a1 lodMaxClamp:(float)a2 atIndex:(unsigned long long)a3;
  - (void)setObjectSamplerStates:(const id *)a0 lodMinClamps:(const float *)a1 lodMaxClamps:(const float *)a2 withRange:(_NSRange)a3;
  - (void)setObjectSamplerStates:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setObjectTexture:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setObjectTextures:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setObjectThreadgroupMemoryLength:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setRenderPipelineState:(id)a0;
  - (void)setScissorRects:(const ? *)a0 count:(unsigned long long)a1;
  - (void)setStencilFrontReferenceValue:(unsigned int)a0 backReferenceValue:(unsigned int)a1;
  - (void)setStencilReferenceValue:(unsigned int)a0;
  - (void)setStencilStoreAction:(unsigned long long)a0;
  - (void)setStencilStoreActionOptions:(unsigned long long)a0;
  - (void)setTessellationFactorBuffer:(id)a0 offset:(unsigned long long)a1 instanceStride:(unsigned long long)a2;
  - (void)setTessellationFactorScale:(float)a0;
  - (void)setThreadgroupMemoryLength:(unsigned long long)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setTileAccelerationStructure:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setTileBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setTileBufferOffset:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setTileBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 withRange:(_NSRange)a2;
  - (void)setTileBytes:(const void *)a0 length:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setTileIntersectionFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setTileIntersectionFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (void)setTileSamplerState:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setTileSamplerState:(id)a0 lodMinClamp:(float)a1 lodMaxClamp:(float)a2 atIndex:(unsigned long long)a3;
  - (void)setTileSamplerStates:(const id *)a0 lodMinClamps:(const float *)a1 lodMaxClamps:(const float *)a2 withRange:(_NSRange)a3;
  - (void)setTileTexture:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setTileTextures:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setTileVisibleFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setTileVisibleFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (void)setTriangleFillMode:(unsigned long long)a0;
  - (void)setVertexAccelerationStructure:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setVertexAmplificationCount:(unsigned long long)a0 viewMappings:(const ? *)a1;
  - (void)setVertexBuffer:(id)a0 offset:(unsigned long long)a1 attributeStride:(unsigned long long)a2 atIndex:(unsigned long long)a3;
  - (void)setVertexBufferOffset:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setVertexBufferOffset:(unsigned long long)a0 attributeStride:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setVertexBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 attributeStrides:(const unsigned long long *)a2 withRange:(_NSRange)a3;
  - (void)setVertexBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 withRange:(_NSRange)a2;
  - (void)setVertexBytes:(const void *)a0 length:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setVertexBytes:(const void *)a0 length:(unsigned long long)a1 attributeStride:(unsigned long long)a2 atIndex:(unsigned long long)a3;
  - (void)setVertexIntersectionFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setVertexIntersectionFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (void)setVertexSamplerState:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setVertexSamplerState:(id)a0 lodMinClamp:(float)a1 lodMaxClamp:(float)a2 atIndex:(unsigned long long)a3;
  - (void)setVertexSamplerStates:(const id *)a0 lodMinClamps:(const float *)a1 lodMaxClamps:(const float *)a2 withRange:(_NSRange)a3;
  - (void)setVertexSamplerStates:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setVertexTexture:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setVertexTextures:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setVertexVisibleFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setVertexVisibleFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (void)setViewport:(?)a0;
  - (void)setViewports:(const ? *)a0 count:(unsigned long long)a1;
  - (void)textureBarrier;
  - (unsigned long long)tileHeight;
  - (unsigned long long)tileWidth;
  - (void)updateFence:(id)a0 afterStages:(unsigned long long)a1;
  - (void)useHeap:(id)a0;
  - (void)useHeaps:(const id *)a0 count:(unsigned long long)a1 stages:(unsigned long long)a2;
  - (void)useResource:(id)a0 usage:(unsigned long long)a1;
  - (void)useResource:(id)a0 usage:(unsigned long long)a1 stages:(unsigned long long)a2;
  - (void)useResources:(const id *)a0 count:(unsigned long long)a1 usage:(unsigned long long)a2;
  - (void)useResources:(const id *)a0 count:(unsigned long long)a1 usage:(unsigned long long)a2 stages:(unsigned long long)a3;
  - (void)waitForFence:(id)a0 beforeStages:(unsigned long long)a1;
@end

@protocol MTLRenderCommandEncoderSPI
  // required instance
  - (void)setObjectBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setMeshSamplerStates:(const id *)a0 withRange:(_NSRange)a1;
  - (void)addSplitHandler:(id /* block */)a0;
  - (void)drawMeshThreadgroups:(?)a0 threadsPerObjectThreadgroup:(?)a1 threadsPerMeshThreadgroup:(?)a2;
  - (void)drawMeshThreadgroupsWithIndirectBuffer:(id)a0 indirectBufferOffset:(unsigned long long)a1 threadsPerObjectThreadgroup:(?)a2 threadsPerMeshThreadgroup:(?)a3;
  - (void)drawMeshThreads:(?)a0 threadsPerObjectThreadgroup:(?)a1 threadsPerMeshThreadgroup:(?)a2;
  - (char)isMemorylessRender;
  - (void)setDepthClipModeSPI:(unsigned long long)a0;
  - (void)setFragmentTexture:(id)a0 atTextureIndex:(unsigned long long)a1 samplerState:(id)a2 atSamplerIndex:(unsigned long long)a3;
  - (void)setLineWidth:(float)a0;
  - (void)setMeshBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setMeshBufferOffset:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setMeshBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 withRange:(_NSRange)a2;
  - (void)setMeshBytes:(const void *)a0 length:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setMeshSamplerState:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setMeshSamplerState:(id)a0 lodMinClamp:(float)a1 lodMaxClamp:(float)a2 atIndex:(unsigned long long)a3;
  - (void)setMeshSamplerStates:(const id *)a0 lodMinClamps:(const float *)a1 lodMaxClamps:(const float *)a2 withRange:(_NSRange)a3;
  - (void)setMeshTexture:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setMeshTextures:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setMeshVisibleFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setMeshVisibleFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (void)setObjectBufferOffset:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setObjectBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 withRange:(_NSRange)a2;
  - (void)setObjectBytes:(const void *)a0 length:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setObjectSamplerState:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setObjectSamplerState:(id)a0 lodMinClamp:(float)a1 lodMaxClamp:(float)a2 atIndex:(unsigned long long)a3;
  - (void)setObjectSamplerStates:(const id *)a0 lodMinClamps:(const float *)a1 lodMaxClamps:(const float *)a2 withRange:(_NSRange)a3;
  - (void)setObjectSamplerStates:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setObjectTexture:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setObjectTextures:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setObjectThreadgroupMemoryLength:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setObjectVisibleFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setObjectVisibleFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (void)setVertexAmplificationMode:(unsigned long long)a0 value:(unsigned long long)a1;
  - (void)useResidencySet:(id)a0;
  - (void)useResidencySets:(const id *)a0 count:(unsigned long long)a1;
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

@protocol MTLRenderPipelineStateSPI
  // required instance
  - (unsigned long long)uniqueIdentifier;
  - (void)setEmulationMeshMaxVertexCount:(unsigned long long)a0;
  - (id)tileFunctionHandleWithFunction:(id)a0;
  - (id)meshFunctionHandleWithFunction:(id)a0;
  - (unsigned long long)allocatedSize;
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
  - (id)fragmentDebugInstrumentationData;
  - (id)fragmentFunctionHandleWithFunction:(id)a0;
  - (unsigned int)getFragmentShaderTelemetryID;
  - (unsigned int)getVertexShaderTelemetryID;
  - (unsigned long long)gpuHandle;
  - (unsigned long long)maxTotalThreadsPerMeshThreadgroup;
  - (unsigned long long)maxTotalThreadsPerObjectThreadgroup;
  - (id)meshDebugInstrumentationData;
  - (unsigned long long)meshThreadExecutionWidth;
  - (id)newFragmentIntersectionFunctionTableWithDescriptor:(id)a0;
  - (id)newFragmentShaderDebugInfo;
  - (id)newRenderPipelineStateWithAdditionalBinaryFunctions:(id)a0 fragmentAdditionalBinaryFunctions:(id)a1 error:(id *)a2;
  - (id)newTileIntersectionFunctionTableWithDescriptor:(id)a0;
  - (id)newTileRenderPipelineStateWithAdditionalBinaryFunctions:(id)a0 error:(id *)a1;
  - (id)newVertexIntersectionFunctionTableWithDescriptor:(id)a0;
  - (id)newVertexShaderDebugInfo;
  - (id)newVisibleFunctionTableFromFragmentStageWithDescriptor:(id)a0;
  - (id)newVisibleFunctionTableFromMeshStageWithDescriptor:(id)a0;
  - (id)newVisibleFunctionTableFromObjectStageWithDescriptor:(id)a0;
  - (id)newVisibleFunctionTableFromTileStageWithDescriptor:(id)a0;
  - (id)newVisibleFunctionTableFromVertexStageWithDescriptor:(id)a0;
  - (id)objectDebugInstrumentationData;
  - (id)objectFunctionHandleWithFunction:(id)a0;
  - (unsigned long long)objectThreadExecutionWidth;
  - (void)setEmulationMeshMaxPrimitiveCount:(unsigned long long)a0;
  - (void)setEmulationMeshShaderIntermediateBufferSlot:(unsigned long long)a0;
  - (void)setEmulationMeshShaderPSO:(id)a0;
  - (void)setEmulationMeshSize:(unsigned long long)a0;
  - (void)setEmulationObjectShaderIntermediateBufferSlot:(unsigned long long)a0;
  - (void)setEmulationObjectShaderPSO:(id)a0;
  - (void)setEmulationPayloadMemoryLength:(unsigned long long)a0;
  - (void)setEmulationPrimitiveTopology:(unsigned long long)a0;
  - (void)setEmulationVertexShaderIntermediateBufferSlot:(unsigned long long)a0;
  - (void)setUsesMeshShaderEmulation:(char)a0;
  - (long long)shaderValidationState;
  - (long long)textureWriteRoundingMode;
  - (id)tileDebugInstrumentationData;
  - (char)usesMeshShaderEmulation;
  - (id)vertexDebugInstrumentationData;
  - (id)vertexFunctionHandleWithFunction:(id)a0;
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

@interface IGGPURawCounterSource : _GPURawCounterSource {
  @"IGGPURawCounterSourceGroup" _sourceGroupIGAccel;  // offset 40, size 8
  @"NSString" _metricSetName;  // offset 48, size 8
  I _metricCount;  // offset 56, size 4
  @"NSArray" _availableMetrics;  // offset 64, size 8
  ^{IGMDAPIMetal=^^?I{MDAPIGfxCapsRec=IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII}^{IGTelemetryGPU}^{_WA_TABLE}^{MDAPIConfigRegs}^{MDAPIConfigRegs}^v[64*][64*]^{IGTelemetryMetal}} pMTLIGInterfaceMDAPI;  // offset 72, size 8
  I _ioBufferSize;  // offset 80, size 4
  * _pOABufferCpuAddress_source;  // offset 88, size 8
  {vector<_MetricInfo, std::allocator<_MetricInfo>>="__begin_"^{_MetricInfo}"__end_"^{_MetricInfo}"__end_cap_"{__compressed_pair<_MetricInfo *, std::allocator<_MetricInfo>>="__value_"^{_MetricInfo}}} _requestedCounters;  // offset 96, size 24
  ^Q _pPollBuffer;  // offset 120, size 8
  I _pollBufferSize;  // offset 128, size 4
  I _pollBufferWriteIndex;  // offset 132, size 4
  @"NSArray" _availableTriggers;  // offset 136, size 8
  @"NSMutableArray" _requestedTriggers;  // offset 144, size 8
}
  - (void)dealloc;
  - (void).cxx_destruct;
  - (char)setEnabled:(char)a0;
  - (id).cxx_construct;
  - (char)isEnabled;
  - (id)availableCounters;
  - (id)availableTriggers;
  - (unsigned int)drainRingBufferAtIndex:(unsigned int)a0 dataSize:(unsigned int)a1;
  - (id)initWithSourceGroup:(id)a0 name:(id)a1;
  - (char)pollCountersAtBufferIndex:(unsigned int)a0 withBlock:(id /* block */)a1;
  - (char)postProcessRawDataWithRingBufferSource:(char *)a0 sourceSize:(unsigned long long)a1 sourceRead:(unsigned long long *)a2 sourceWrite:(unsigned long long)a3 output:(char *)a4 outputSize:(unsigned long long)a5 outputRead:(unsigned long long)a6 outputWrite:(unsigned long long *)a7 isLast:(char)a8;
  - (char)postProcessRawDataWithSource:(char *)a0 sourceSize:(unsigned long long)a1 sourceRead:(unsigned long long *)a2 output:(char *)a3 outputSize:(unsigned long long)a4 outputWritten:(unsigned long long *)a5 isLast:(char)a6;
  - (char)requestCounters:(id)a0 firstErrorIndex:(unsigned long long *)a1;
  - (char)requestTriggers:(id)a0 firstErrorIndex:(unsigned long long *)a1;
  - (void)resetRawDataPostProcessor;
  - (char)ringBufferInfoAtIndex:(unsigned int)a0 base:(char * *)a1 size:(unsigned int *)a2 dataOffset:(unsigned int *)a3 dataSize:(unsigned int *)a4;
  - (unsigned int)ringBufferNum;
  - (id)selectedCounters;
  - (id)selectedTriggers;
  - (void)processRawData:(char *)a0 output:(char *)a1 count:(unsigned long long)a2;
  - (void)processRawVolatileData:(char *)a0 output:(char *)a1 count:(unsigned long long)a2;
  - (void)setMetricsInfo:(id)a0 metricNames:(id)a1 mdapi:(IGMDAPIMetal *)a2;
@end

@interface IGGPURawCounterSourceGroup : _GPURawCounterSourceGroup {
  Q _sampleMarker;  // offset 48, size 8
  @"MTLIGAccelDevice" pMTLAccelDevice;  // offset 56, size 8
  ^{IGMDAPIMetal=^^?I{MDAPIGfxCapsRec=IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII}^{IGTelemetryGPU}^{_WA_TABLE}^{MDAPIConfigRegs}^{MDAPIConfigRegs}^v[64*][64*]^{IGTelemetryMetal}} pMTLIGInterfaceMDAPI;  // offset 64, size 8
  * pMTLDeviceName;  // offset 72, size 8
  @"<MTLCommandQueue>" pMTLCommandQueue;  // offset 80, size 8
  c _oaEnabled;  // offset 88, size 1
  I _ringBufferCount;  // offset 92, size 4
  * _pOABufferCpuAddress_sourceGroup;  // offset 96, size 8
  I _ioBufferSize;  // offset 104, size 4
  @"IGGPURawCounterSource" enabledCounterSource;  // offset 112, size 8
  ^Q _pPollBufferProcessedResults;  // offset 120, size 8
  I _pollBufferSize;  // offset 128, size 4
  Q _euCoreCount;  // offset 136, size 8
  Q _samplingPeriodInMicroseconds;  // offset 144, size 8
}
  - (void)dealloc;
  - (id)init;
  - (id)options;
  - (id)initWithAcceleratorPort:(unsigned int)a0;
  - (unsigned long long)sampleMarker;
  - (char)startSampling;
  - (char)stopSampling;
  - (id)getEnabledCounterSource;
  - (unsigned int)getOaBufferCount;
  - (char)initOa:(unsigned int *)a0 oaBufferAddress:(char * *)a1;
  - (char)oaEnabled;
  - (unsigned long long *)pollBuffer:(unsigned int *)a0;
  - (void)setEnabledCounterSource:(id)a0;
  - (int)setOaTimerState:(char)a0;
@end

@interface MPSIGCNNConvolution : MPSExternalCNNUnary {
  @"<MTLDevice>" igDevice;  // offset 24, size 8
  {convKernelInfo="reorderCmdQueue"@"<MTLCommandQueue>""reorderCmdBuf"@"<MTLCommandBuffer>""conv_naive"@"<MTLComputePipelineState>""conv_accumulator"@"<MTLComputePipelineState>""conv_fp16_opt"@"<MTLComputePipelineState>""conv_fp32_opt"@"<MTLComputePipelineState>""conv_fp32_b2_opt"@"<MTLComputePipelineState>""optimized"@"<MTLComputePipelineState>""fullyConnected"@"<MTLComputePipelineState>""optimizedReducedPrecision"@"<MTLComputePipelineState>""weights"@"<MTLBuffer>""weightsTex"@"<MTLTexture>""biases"@"<MTLBuffer>""A"@"<MTLBuffer>""optimizedParams"{optimizedConvKernelParams="outBlockWidth"I"outBlockHeight"I"prefetch"I"input_block_array_size"I"input_block_width"I"useOptimizedKernel"B"outBatchBlockWidth"I"outBatchBlockHeight"I"useAccBatchKernel"B}"fusedWinoParams"{fusedWinogradParams="IDEPTH"I"ODEPTH"I"OWIDTH"I"inputOffsetX"i"inputOffsetY"i"inputFeatureSliceOffset"I"outputOffsetX"i"outputOffsetY"i"outputFeatureSliceOffset"I"activationFunctionType"i"activationParameterA"f"activationParameterB"f}"sepWinoParams"{sepWinogradParams="M"I"K"I"N"I"IDEPTH"I"ODEPTH"I"TROWS"I"KROWSW"I"OCOLS"I"NR_TILES_X"I"inputOffsetX"I"inputOffsetY"I"inputFeatureSliceOffset"I"activationFunctionType"i"activationParameterA"f"activationParameterB"f"clipRectW"I"clipRectH"I"outputOffsetX"I"outputOffsetY"I"outputFeatureSliceOffset"I}"gemmInfo"^{cnnGEMMKernelInfo}"sepWinogradInfo"^{cnnSepWinogradKernelInfo}"fusedWinogradInfo"^{cnnFusedWinogradKernelInfo}"bfloatInfo"^{cnnBfloatKernelInfo}"MBR1x1Info"^{cnnMBR1x1KernelInfo}"gpuInitWeights"c"conv_grad_naive"@"<MTLComputePipelineState>""conv_grad_opt"@"<MTLComputePipelineState>""conv_grad_opt_spatial"@"<MTLComputePipelineState>""conv_grad_opt_spatial_clamp_to_zero"@"<MTLComputePipelineState>""conv_grad_weights_naive"@"<MTLComputePipelineState>""conv_grad_weights_opt"@"<MTLComputePipelineState>"} kernelInfo;  // offset 32, size 376
  i winogradFuncType;  // offset 408, size 4
  {ConvParams="kernelWidth"I"kernelHeight"I"inputFeatureChannels"I"outputFeatureChannels"I"groups"I"strideX"I"strideY"I"dilationRateX"I"dilationRateY"I"inputWeightsDataType"I"weightsQuantizationType"I"rangesForUInt8Kernel"^"lookupTableForUInt8Kernel"^f"batchNormalizationParameters"^{MPSCNNBatchNormParamsForInference}"depthwiseConvolution"B"isFullyConnected"B"convGradient"B"canUseOptimizedKernel"B"canUseOptimizedFCKernel"B"canUseAccBasedConvKernel"B"canUseMBR1x1ConvKernel"B"canUseGEMMBasedConvKernel"B"canUseFusedWinogradBasedConvKernel"B"canUseSepWinogradBasedConvKernel"B"useBias"B"useActivation"B"clampToZero"B"neuronType"i"activationParameterA"^f"activationParameterB"f} cp;  // offset 416, size 112
}
  - (void)dealloc;
  - (unsigned long long)maxBatchSize;
  - (unsigned long long)encodeBatchToCommandBuffer:(id)a0 computeCommandEncoder:(id)a1 options:(unsigned long long)a2 pluginOptions:(unsigned long long)a3 sourceTextures:(id)a4 sourceInfo:(const ? *)a5 destinationTextures:(id)a6 destinationInfo:(const ? *)a7 predicationBuffer:(id)a8 predicationOffset:(unsigned long long)a9;
  - (unsigned long long)encodeToCommandBuffer:(id)a0 computeCommandEncoder:(id)a1 options:(unsigned long long)a2 sourceTexture:(id)a3 sourceInfo:(const ? *)a4 destinationTexture:(id)a5 destinationInfo:(const ? *)a6;
  - (void)exportWeightsAndBiasesWithCommandBuffer:(id)a0 encoder:(id)a1 weights:(id)a2 weightsDataType:(unsigned int)a3 biases:(id)a4 predicationBuffer:(id)a5 predicationOffset:(unsigned long long)a6;
  - (void)reloadWeightsAndBiases:(MPSPluginCNNConvolutionData *)a0;
  - (void)reloadWeightsAndBiasesWithCommandBuffer:(id)a0 encoder:(id)a1 weights:(id)a2 weightsDataType:(unsigned int)a3 biases:(id)a4 predicationBuffer:(id)a5 predicationOffset:(unsigned long long)a6;
  - (unsigned long long)MPSIG_fallbackToDirectConv:(int)a0 activationParameterA:(float *)a1 activationParameterB:(float)a2 prec:(unsigned long long)a3;
  - (unsigned long long)getTensorShape:(id)a0;
  - (unsigned long long)MPSIG_recheckAndSetKernels:(unsigned long long)a0 sourceTexture:(id)a1 sourceInfo:(const ? *)a2 destinationTexture:(id)a3 destinationInfo:(const ? *)a4 prec:(unsigned long long)a5 batchSize:(int)a6;
  - (char)canSupport;
  - (int)getFusedWinogradBasedFuncType:(id)a0 dstTex:(id)a1 sourceInfo:(const ? *)a2 destinationInfo:(const ? *)a3 inFC:(unsigned long long)a4 outFC:(unsigned long long)a5 prec:(unsigned long long)a6;
  - (int)getGEMMBasedFuncType:(id)a0 dstTex:(id)a1 inFC:(unsigned long long)a2 outFC:(unsigned long long)a3 prec:(unsigned long long)a4;
  - (int)getSepWinogradBasedFuncType:(id)a0 dstTex:(id)a1 destinationInfo:(const ? *)a2 inFC:(unsigned long long)a3 outFC:(unsigned long long)a4 prec:(unsigned long long)a5;
  - (char)initMPSPluginIntelCNNConvolution:(const MPSPluginCNNConvolutionData *)a0;
  - (id)initPluginWithDevice:(id)a0 Descriptor:(id)a1 dataSource:(const MPSPluginCNNConvolutionData *)a2;
  - (char)isSimpleActivation:(ConvParams)a0;
  - (void)releaseFusedWinogradMem:(cnnFusedWinogradKernelInfo *)a0;
  - (void)releaseGEMMConvMem:(cnnGEMMKernelInfo *)a0;
  - (void)releaseMBR1x1KernelInfo;
  - (void)releaseMBR1x1Mem:(cnnMBR1x1KernelInfo *)a0;
  - (void)releaseSepWinogradMem:(cnnSepWinogradKernelInfo *)a0;
  - (char)setInitParams_MBR1x1;
  - (char)setInitParams_fusedwinograd:(unsigned long long)a0 outFC:(unsigned long long)a1;
  - (char)setInitParams_gemm:(gemmConvTexInfo)a0 inFC:(unsigned long long)a1 outFC:(unsigned long long)a2;
  - (char)setInitParams_sepwinograd:(unsigned long long)a0 outFC:(unsigned long long)a1;
@end

@interface MPSIGCNNConvolutionGradient : MPSExternalCNNBinary {
  @"<MTLDevice>" igDevice;  // offset 24, size 8
  {convGradKernelInfo="conv_grad_naive"@"<MTLComputePipelineState>""conv_grad_opt"@"<MTLComputePipelineState>""conv_grad_opt_spatial"@"<MTLComputePipelineState>""conv_grad_opt_spatial_clamp_to_zero"@"<MTLComputePipelineState>""conv_grad_weights_naive"@"<MTLComputePipelineState>""conv_grad_weights_opt"@"<MTLComputePipelineState>""optimized"@"<MTLComputePipelineState>""conv_naive"@"<MTLComputePipelineState>""conv_accumulator"@"<MTLComputePipelineState>""conv_fp32_b2_opt"@"<MTLComputePipelineState>""conv_fp32_opt"@"<MTLComputePipelineState>""conv_fp16_opt"@"<MTLComputePipelineState>""weights"@"<MTLBuffer>""weightsTex"@"<MTLTexture>""bfloatInfo"^{cnnBfloatKernelInfo}"optimizedParams"{optimizedConvKernelParams="outBlockWidth"I"outBlockHeight"I"prefetch"I"input_block_array_size"I"input_block_width"I"useOptimizedKernel"B"outBatchBlockWidth"I"outBatchBlockHeight"I"useAccBatchKernel"B}"gemmInfo"^{cnnGEMMKernelInfo}"sepWinogradInfo"^{cnnSepWinogradKernelInfo}"fusedWinogradInfo"^{cnnFusedWinogradKernelInfo}"MBR1x1Info"^{cnnMBR1x1KernelInfo}} kernelInfo;  // offset 32, size 192
  {ConvParams="kernelWidth"I"kernelHeight"I"inputFeatureChannels"I"outputFeatureChannels"I"groups"I"strideX"I"strideY"I"dilationRateX"I"dilationRateY"I"inputWeightsDataType"I"weightsQuantizationType"I"rangesForUInt8Kernel"^"lookupTableForUInt8Kernel"^f"batchNormalizationParameters"^{MPSCNNBatchNormParamsForInference}"depthwiseConvolution"B"isFullyConnected"B"convGradient"B"canUseOptimizedKernel"B"canUseOptimizedFCKernel"B"canUseAccBasedConvKernel"B"canUseMBR1x1ConvKernel"B"canUseGEMMBasedConvKernel"B"canUseFusedWinogradBasedConvKernel"B"canUseSepWinogradBasedConvKernel"B"useBias"B"useActivation"B"clampToZero"B"neuronType"i"activationParameterA"^f"activationParameterB"f} cp;  // offset 224, size 112
}
  - (void)dealloc;
  - (unsigned long long)maxBatchSize;
  - (unsigned long long)encodeBatchToCommandBuffer:(id)a0 computeCommandEncoder:(id)a1 options:(unsigned long long)a2 pluginOptions:(unsigned long long)a3 primaryTextures:(id)a4 primaryInfo:(const ? *)a5 secondaryTextures:(id)a6 secondaryInfo:(const ? *)a7 destinationTextures:(id)a8 destinationInfo:(const ? *)a9 predicationBuffer:(id)a10 predicationOffset:(unsigned long long)a11;
  - (unsigned long long)encodeBatchToCommandBuffer:(id)a0 computeCommandEncoder:(id)a1 options:(unsigned long long)a2 pluginOptions:(unsigned long long)a3 primaryTextures:(id)a4 primaryInfo:(const ? *)a5 secondaryTextures:(id)a6 secondaryInfo:(const ? *)a7 weightsGradient:(id)a8 biasesGradient:(id)a9 accumulate:(char)a10 predicationBuffer:(id)a11 predicationOffset:(unsigned long long)a12;
  - (void)reloadWeights:(MPSPluginCNNConvolutionData *)a0;
  - (void)reloadWeightsWithCommandBuffer:(id)a0 encoder:(id)a1 weights:(id)a2 weightsDataType:(unsigned int)a3 predicationBuffer:(id)a4 predicationOffset:(unsigned long long)a5;
  - (unsigned long long)encodeToCommandBuffer:(id)a0 computeCommandEncoder:(id)a1 options:(unsigned long long)a2 pluginOptions:(unsigned long long)a3 primaryTexture:(id)a4 primaryInfo:(const ? *)a5 secondaryTexture:(id)a6 secondaryInfo:(const ? *)a7 destinationTexture:(id)a8 destinationInfo:(const ? *)a9;
  - (char)initMPSIntelCNNConvolutionGradient:(const MPSPluginCNNConvolutionData *)a0;
  - (id)initWithDevice:(id)a0 Descriptor:(id)a1 convolutionData:(MPSPluginCNNConvolutionData *)a2;
  - (void)releaseMBR1x1KernelInfo;
  - (void)releaseMBR1x1Mem:(cnnMBR1x1KernelInfo *)a0;
  - (char)setInitParams_MBR1x1;
@end

@interface MPSIGCNNPoolingAverage : MPSExternalCNNPoolingAverage {
  @"<MTLDevice>" igDevice;  // offset 24, size 8
  {poolingKernelInfo="kernelType"i"kernelPipelineState"@"<MTLComputePipelineState>""kernelPipelineStateClampToEdge"@"<MTLComputePipelineState>""samplerClampToZero"@"<MTLSamplerState>""samplerClampToEdge"@"<MTLSamplerState>""kernelParams"{poolingParamsForKernels="output_x"Q"output_y"Q"strideX"Q"strideY"Q"kernelW"Q"kernelH"Q"srcTextureWidth"Q"srcTextureHeight"Q"type"i}"bfloatInfo"^{cnnBfloatKernelInfo}} kernelInfo;  // offset 32, size 120
  {intel_PoolingParams="kernelWidth"Q"kernelHeight"Q"strideX"Q"strideY"Q"srcTextureWidth"Q"srcTextureHeight"Q"type"i} poolingParams;  // offset 152, size 56
}
  - (void)dealloc;
  - (id)initWithDevice:(id)a0 kernelWidth:(unsigned long long)a1 kernelHeight:(unsigned long long)a2 strideInPixelsX:(unsigned long long)a3 strideInPixelsY:(unsigned long long)a4;
  - (unsigned long long)maxBatchSize;
  - (unsigned long long)encodeBatchToCommandBuffer:(id)a0 computeCommandEncoder:(id)a1 options:(unsigned long long)a2 sourceTextures:(id)a3 sourceInfo:(const ? *)a4 destinationTextures:(id)a5 destinationInfo:(const ? *)a6 zeroPadSizeX:(unsigned long long)a7 zeroPadSizeY:(unsigned long long)a8 predicationBuffer:(id)a9 predicationOffset:(unsigned long long)a10;
  - (unsigned long long)encodeToCommandBuffer:(id)a0 computeCommandEncoder:(id)a1 options:(unsigned long long)a2 sourceTexture:(id)a3 sourceInfo:(const ? *)a4 destinationTexture:(id)a5 destinationInfo:(const ? *)a6 zeroPadSizeX:(unsigned long long)a7 zeroPadSizeY:(unsigned long long)a8;
@end

@interface MPSIGCNNPoolingMax : MPSExternalCNNUnary {
  @"<MTLDevice>" igDevice;  // offset 24, size 8
  {poolingKernelInfo="kernelType"i"kernelPipelineState"@"<MTLComputePipelineState>""kernelPipelineStateClampToEdge"@"<MTLComputePipelineState>""samplerClampToZero"@"<MTLSamplerState>""samplerClampToEdge"@"<MTLSamplerState>""kernelParams"{poolingParamsForKernels="output_x"Q"output_y"Q"strideX"Q"strideY"Q"kernelW"Q"kernelH"Q"srcTextureWidth"Q"srcTextureHeight"Q"type"i}"bfloatInfo"^{cnnBfloatKernelInfo}} kernelInfo;  // offset 32, size 120
  {intel_PoolingParams="kernelWidth"Q"kernelHeight"Q"strideX"Q"strideY"Q"srcTextureWidth"Q"srcTextureHeight"Q"type"i} poolingParams;  // offset 152, size 56
}
  - (void)dealloc;
  - (id)initWithDevice:(id)a0 kernelWidth:(unsigned long long)a1 kernelHeight:(unsigned long long)a2 strideInPixelsX:(unsigned long long)a3 strideInPixelsY:(unsigned long long)a4;
  - (unsigned long long)maxBatchSize;
  - (unsigned long long)encodeBatchToCommandBuffer:(id)a0 computeCommandEncoder:(id)a1 options:(unsigned long long)a2 pluginOptions:(unsigned long long)a3 sourceTextures:(id)a4 sourceInfo:(const ? *)a5 destinationTextures:(id)a6 destinationInfo:(const ? *)a7 predicationBuffer:(id)a8 predicationOffset:(unsigned long long)a9;
  - (unsigned long long)encodeToCommandBuffer:(id)a0 computeCommandEncoder:(id)a1 options:(unsigned long long)a2 sourceTexture:(id)a3 sourceInfo:(const ? *)a4 destinationTexture:(id)a5 destinationInfo:(const ? *)a6;
@end

@interface MPSIGMatrixMultiplication : MPSExternalPluginBase {
  @"<MTLDevice>" igDevice;  // offset 24, size 8
  {matrix_info="dataType"I"isTranspose"c} AInfo;  // offset 32, size 8
  {matrix_info="dataType"I"isTranspose"c} BInfo;  // offset 40, size 8
  c _transposeLeft;  // offset 48, size 1
  c _transposeRight;  // offset 49, size 1
  c _enableGEMMBlockIO;  // offset 50, size 1
  c useComputeBlit;  // offset 51, size 1
  c _enableGEMMVUseAccumF16;  // offset 52, size 1
  i BlockIO;  // offset 56, size 4
  Q _M;  // offset 64, size 8
  Q _N;  // offset 72, size 8
  Q _K;  // offset 80, size 8
  Q _colsBNT;  // offset 88, size 8
  d _alpha;  // offset 96, size 8
  d _beta;  // offset 104, size 8
  {IGMPSGemmvKernelInfo="alpha"f"beta"f"M"I"K"I"N"I"lda"I} _coeff;  // offset 112, size 24
  @"<MTLTexture>" ATImage;  // offset 136, size 8
  @"<MTLTexture>" BTImage;  // offset 144, size 8
  @"<MTLTexture>" ALImage;  // offset 152, size 8
  @"<MTLTexture>" BLImage;  // offset 160, size 8
  {kernelExecInfoStruct="funcType"I"pKernelInfo"^{CHAL_DECODED_BINARY_INFO}"threadsPerGroup"{?="width"Q"height"Q"depth"Q}"threadgroupsPerGrid"{?="width"Q"height"Q"depth"Q}} GEMMkernelExecInfo;  // offset 168, size 64
  B flag_isRNN;  // offset 232, size 1
}
  - (void)dealloc;
  - (id)initWithDevice:(id)a0 transposeLeft:(char)a1 transposeRight:(char)a2 resultRows:(unsigned long long)a3 resultColumns:(unsigned long long)a4 interiorColumns:(unsigned long long)a5 alpha:(double)a6 beta:(double)a7;
  - (unsigned long long)encodeToCommandBuffer:(id)a0 encoder:(id)a1 options:(unsigned long long)a2 batchSize:(unsigned long long)a3 resultRows:(unsigned long long)a4 resultColumns:(unsigned long long)a5 interiorColumns:(unsigned long long)a6 alpha:(double)a7 beta:(double)a8 A:(id)a9 aInfo:(const ? *)a10 B:(id)a11 bInfo:(const ? *)a12 C:(id)a13 cInfo:(const ? *)a14 predicationBuffer:(id)a15 predicationOffset:(unsigned long long)a16;
  - (unsigned long long)encodeToCommandBuffer:(id)a0 encoder:(id)a1 options:(unsigned long long)a2 batchSize:(unsigned long long)a3 resultRows:(unsigned long long)a4 resultColumns:(unsigned long long)a5 interiorColumns:(unsigned long long)a6 alpha:(double)a7 beta:(double)a8 A:(id)a9 aInfo:(const ? *)a10 B:(id)a11 bInfo:(const ? *)a12 C:(id)a13 cInfo:(const ? *)a14 predicationBuffer:(id)a15 predicationOffset:(unsigned long long)a16 transA:(char)a17 transB:(char)a18;
  - (void)BindResourcesBlockIO:(id *)a0 C:(id)a1 cInfo:(const ? *)a2;
  - (void)BindResourcesWithCoeff:(id *)a0 A:(id)a1 aInfo:(const ? *)a2 B:(id)a3 bInfo:(const ? *)a4 C:(id)a5 cInfo:(const ? *)a6;
  - (char)canSupport;
  - (char)convertBufferTo2D:(id)a0 encoder:(id *)a1 A:(id)a2 aInfo:(const ? *)a3 B:(id)a4 bInfo:(const ? *)a5 C:(id)a6 cInfo:(const ? *)a7;
  - (char)createBlockIOPrivateTexture:(unsigned int)a0 inputB:(unsigned int)a1;
  - (unsigned long long)encodeToCommandBuffer:(id)a0 encoder:(id)a1 options:(unsigned long long)a2 batchSize:(unsigned long long)a3 A:(id)a4 aInfo:(const ? *)a5 B:(id)a6 bInfo:(const ? *)a7 C:(id)a8 cInfo:(const ? *)a9;
  - (unsigned long long)encodeToCommandBuffer:(id)a0 encoder:(id)a1 options:(unsigned long long)a2 batchSize:(unsigned long long)a3 resultRows:(unsigned long long)a4 resultColumns:(unsigned long long)a5 interiorColumns:(unsigned long long)a6 alpha:(double)a7 beta:(double)a8 A:(id)a9 aInfo:(const ? *)a10 B:(id)a11 bInfo:(const ? *)a12 C:(id)a13 cInfo:(const ? *)a14;
  - (unsigned long long)encodeToCommandBuffer_Intel:(id)a0 encoder:(id *)a1 options:(unsigned long long)a2 batchSize:(unsigned long long)a3 resultRows:(unsigned long long)a4 resultColumns:(unsigned long long)a5 interiorColumns:(unsigned long long)a6 alpha:(double)a7 beta:(double)a8 A:(id)a9 aInfo:(const ? *)a10 B:(id)a11 bInfo:(const ? *)a12 C:(id)a13 cInfo:(const ? *)a14 predicationBuffer:(id)a15 predicationOffset:(unsigned long long)a16 transA:(char)a17 transB:(char)a18;
  - (int)getFuncType:(unsigned int)a0 inputB:(unsigned int)a1 output:(unsigned int)a2 allowReducedPrecision:(char)a3 matrixOffsetA:(unsigned long long)a4 matrixOffsetB:(unsigned long long)a5 bufferOffsetA:(unsigned long long)a6 bufferOffsetB:(unsigned long long)a7;
  - (int)getFuncTypeTranspose:(unsigned int)a0 inputB:(unsigned int)a1 output:(unsigned int)a2 allowReducedPrecision:(char)a3 matrixOffsetA:(unsigned long long)a4 matrixOffsetB:(unsigned long long)a5 bufferOffsetA:(unsigned long long)a6 bufferOffsetB:(unsigned long long)a7;
  - (char)isResetLaunchParameters:(int *)a0 dataTypeA:(unsigned int)a1 dataTypeB:(unsigned int)a2 dataTypeC:(unsigned int)a3 resultRows:(unsigned long long)a4 resultColumns:(unsigned long long)a5 interiorColumns:(unsigned long long)a6 alpha:(double)a7 beta:(double)a8 allowReducedPrecision:(char)a9 matrixOffsetA:(unsigned long long)a10 matrixOffsetB:(unsigned long long)a11 bufferOffsetA:(unsigned long long)a12 bufferOffsetB:(unsigned long long)a13 transA:(char)a14 transB:(char)a15;
  - (void)setGemmLaunchParameters:(int)a0;
  - (char)setInitParams;
@end

@interface MPSIGMatrixVectorMultiplication : MPSExternalPluginBase {
  @"<MTLDevice>" igDevice;  // offset 24, size 8
  c _transpose;  // offset 32, size 1
  c _enableGEMMBlockIO;  // offset 33, size 1
  c _enableGEMMVUseAccumF16;  // offset 34, size 1
  Q _rows;  // offset 40, size 8
  Q _columns;  // offset 48, size 8
  d _alpha;  // offset 56, size 8
  d _beta;  // offset 64, size 8
  {IGMPSGemmvKernelInfo="alpha"f"beta"f"M"I"K"I"N"I"lda"I} _coeff;  // offset 72, size 24
  {kernelExecInfoStruct="funcType"I"pKernelInfo"^{CHAL_DECODED_BINARY_INFO}"threadsPerGroup"{?="width"Q"height"Q"depth"Q}"threadgroupsPerGrid"{?="width"Q"height"Q"depth"Q}} GEMMkernelExecInfo;  // offset 96, size 64
}
  - (void)dealloc;
  - (unsigned long long)encodeToCommandBuffer:(id)a0 encoder:(id)a1 options:(unsigned long long)a2 batchSize:(unsigned long long)a3 matrix:(id)a4 matrixStructure:(const ? *)a5 vector:(id)a6 vectorStructure:(const ? *)a7 result:(id)a8 resultStructure:(const ? *)a9 predicationBuffer:(id)a10 predicationOffset:(unsigned long long)a11;
  - (id)initWithDevice:(id)a0 transpose:(char)a1 rows:(unsigned long long)a2 columns:(unsigned long long)a3 alpha:(double)a4 beta:(double)a5;
  - (void)BindResourcesWithCoeff:(id)a0 matrix:(id)a1 matrixStructure:(const ? *)a2 vector:(id)a3 vectorStructure:(const ? *)a4 result:(id)a5 resultStructure:(const ? *)a6;
  - (int)getFuncType:(unsigned int)a0 vectorType:(unsigned int)a1 outVectorType:(unsigned int)a2 allowReducedPrecision:(char)a3 lda:(unsigned long long)a4;
  - (unsigned long long)encodeToCommandBuffer:(id)a0 encoder:(id)a1 options:(unsigned long long)a2 batchSize:(unsigned long long)a3 matrix:(id)a4 matrixStructure:(const ? *)a5 vector:(id)a6 vectorStructure:(const ? *)a7 result:(id)a8 resultStructure:(const ? *)a9;
  - (unsigned long long)encodeToCommandBuffer_Intel:(id)a0 encoder:(id)a1 options:(unsigned long long)a2 batchSize:(unsigned long long)a3 matrix:(id)a4 matrixStructure:(const ? *)a5 vector:(id)a6 vectorStructure:(const ? *)a7 result:(id)a8 resultStructure:(const ? *)a9 predicationBuffer:(id)a10 predicationOffset:(unsigned long long)a11;
  - (char)setInitParams;
@end

@interface MTLCounterSampleBufferImpl : NSObject {
  ^v _pCounterSampleBuffer;  // offset 8, size 8
  Q sampleCount;  // offset 16, size 8
  @"NSString" label;  // offset 24, size 8
  @"<MTLDevice>" device;  // offset 32, size 8
}
  - (id)device;
  - (id)label;
  - (id)resolveCounterRange:(_NSRange)a0;
  - (unsigned long long)sampleCount;
  - (void)getIGCounterSampleBuffer:(MTLIGCounterSampleBuffer * *)a0;
  - (id)initWithDescriptor:(id)a0 device:(id)a1 buffer:(void *)a2;
@end

@interface MTLIGAccelBlitCommandEncoder : MTLIOAccelBlitCommandEncoder {
  ^v _pIGBlitEncoder;  // offset 120, size 8
}
  - (void)dealloc;
  - (void)updateTextureMappings:(id)a0 mode:(unsigned long long)a1 regions:(const ? *)a2 mipLevels:(const unsigned long long *)a3 slices:(const unsigned long long *)a4 numRegions:(unsigned long long)a5;
  - (void)synchronizeTexture:(id)a0 slice:(unsigned long long)a1 level:(unsigned long long)a2;
  - (void)copyFromBuffer:(id)a0 sourceOffset:(unsigned long long)a1 sourceBytesPerRow:(unsigned long long)a2 sourceBytesPerImage:(unsigned long long)a3 sourceSize:(?)a4 toTexture:(id)a5 destinationSlice:(unsigned long long)a6 destinationLevel:(unsigned long long)a7 destinationOrigin:(?)a8;
  - (void)copyFromBuffer:(id)a0 sourceOffset:(unsigned long long)a1 sourceBytesPerRow:(unsigned long long)a2 sourceBytesPerImage:(unsigned long long)a3 sourceSize:(?)a4 toTexture:(id)a5 destinationSlice:(unsigned long long)a6 destinationLevel:(unsigned long long)a7 destinationOrigin:(?)a8 options:(unsigned long long)a9;
  - (void)copyFromBuffer:(id)a0 sourceOffset:(unsigned long long)a1 toBuffer:(id)a2 destinationOffset:(unsigned long long)a3 size:(unsigned long long)a4;
  - (void)copyFromTexture:(id)a0 sourceSlice:(unsigned long long)a1 sourceLevel:(unsigned long long)a2 sourceOrigin:(?)a3 sourceSize:(?)a4 toBuffer:(id)a5 destinationOffset:(unsigned long long)a6 destinationBytesPerRow:(unsigned long long)a7 destinationBytesPerImage:(unsigned long long)a8;
  - (void)copyFromTexture:(id)a0 sourceSlice:(unsigned long long)a1 sourceLevel:(unsigned long long)a2 sourceOrigin:(?)a3 sourceSize:(?)a4 toBuffer:(id)a5 destinationOffset:(unsigned long long)a6 destinationBytesPerRow:(unsigned long long)a7 destinationBytesPerImage:(unsigned long long)a8 options:(unsigned long long)a9;
  - (void)copyFromTexture:(id)a0 sourceSlice:(unsigned long long)a1 sourceLevel:(unsigned long long)a2 sourceOrigin:(?)a3 sourceSize:(?)a4 toTexture:(id)a5 destinationSlice:(unsigned long long)a6 destinationLevel:(unsigned long long)a7 destinationOrigin:(?)a8;
  - (void)copyFromTexture:(id)a0 sourceSlice:(unsigned long long)a1 sourceLevel:(unsigned long long)a2 sourceOrigin:(?)a3 sourceSize:(?)a4 toTexture:(id)a5 destinationSlice:(unsigned long long)a6 destinationLevel:(unsigned long long)a7 destinationOrigin:(?)a8 options:(unsigned long long)a9;
  - (void)copyIndirectCommandBuffer:(id)a0 sourceRange:(_NSRange)a1 destination:(id)a2 destinationIndex:(unsigned long long)a3;
  - (void)endEncoding;
  - (void)fillBuffer:(id)a0 range:(_NSRange)a1 value:(unsigned char)a2;
  - (void)generateMipmapsForTexture:(id)a0;
  - (void)getTextureAccessCounters:(id)a0 region:(?)a1 mipLevel:(unsigned long long)a2 slice:(unsigned long long)a3 resetCounters:(char)a4 countersBuffer:(id)a5 countersBufferOffset:(unsigned long long)a6;
  - (void)optimizeIndirectCommandBuffer:(id)a0 withRange:(_NSRange)a1;
  - (void)resetCommandsInBuffer:(id)a0 withRange:(_NSRange)a1;
  - (void)resetTextureAccessCounters:(id)a0 region:(?)a1 mipLevel:(unsigned long long)a2 slice:(unsigned long long)a3;
  - (void)resolveCounters:(id)a0 inRange:(_NSRange)a1 destinationBuffer:(id)a2 destinationOffset:(unsigned long long)a3;
  - (void)sampleCountersInBuffer:(id)a0 atSampleIndex:(unsigned long long)a1 withBarrier:(char)a2;
  - (void)synchronizeResource:(id)a0;
  - (void)updateFence:(id)a0;
  - (void)updateTextureMapping:(id)a0 mode:(unsigned long long)a1 indirectBuffer:(id)a2 indirectBufferOffset:(unsigned long long)a3;
  - (void)updateTextureMapping:(id)a0 mode:(unsigned long long)a1 region:(?)a2 mipLevel:(unsigned long long)a3 slice:(unsigned long long)a4;
  - (void)waitForFence:(id)a0;
  - (unsigned long long)getUserRequestedSampleLocations;
  - (int)getEncoderType;
  - (TelemetryEncoderNode *)getSampleListHeadTail;
  // getTelemetryPointer  (undecoded encoding '^{IGTelemetryMetal=^^?QQ^{TelemetryStatsMem}QQQQQQQqIQQ{IGTimeConverter=qqqqd^{TelemetryStatsMem}}Qi^{__sFILE}[1024c][1024c][1024c][1024c][1024c]i*I{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}^{_IntelHwCapsInfo}^{_WA_TABLE}IIQ{TelemetrySampleGPU={IntelReportPerfCount=IIII[36I][32C][8I][8I]}{TelemetryGroupPipeStats=QQQQQQQQQQQQ}{TelemetryGroupGPURelative=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{TelemetryGroupGPUAbsolute=QQQQQQQQQ}{TelemetryQueryBuffer=[10Q]QQ[10Q]QQ}[64Q]}{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}QQqqqIq[9Q][9Q]^{IGMDAPIMetal}I^{CommandStreamPrimary}I^{GLRQueryBufferClientAlloc}*I^{TelemetryStatsMem}BB@II^v}16@0:8': ran out of encoding)
  - (id)initWithCommandBuffer:(id)a0 stateDescriptor:(IGContextStateDescriptor *)a1;
  - (void)telemetrySample:(void *)a0 syncBefore:(unsigned int)a1 sampleNow:(unsigned int)a2;
@end

@interface MTLIGAccelBuffer : MTLIOAccelBuffer {
  Q cacheId;  // offset 376, size 8
  Q IGResourceId;  // offset 384, size 8
  Q indirectionIndex;  // offset 392, size 8
  Q topLevelResourceID;  // offset 400, size 8
  {SGfxRenderSurfaceState=""(?=""{?="Reserved532"b6"MediaBoundaryPixelMode"b2"RenderCacheReadWriteMode"b1"SamplerL2BypassModeDisable"b1"VerticalLineStrideOffset"b1"VerticalLineStride"b1"TileMode"b2"SurfaceHorizontalAlignment"b2"SurfaceVerticalAlignment"b2"SurfaceFormat"b9"Astc_Enable"b1"SurfaceArray"b1"SurfaceType"b3"SurfaceQpitch"b15"Reserved_47"b3"CornerTexelMode"b1"BaseMipLevel"b5"MemoryObjectControlState_Reserved_56"b1"MemoryObjectControlState_IndexToMocsTables"b6"EnableUnormPathInColorPipe"b1"Width"b14"Reserved_78"b2"Height"b14"Reserved_94"b2"SurfacePitch"b18"Reserved_114"b1"StandardTilingModeExtensions"b1"TileAddressMappingMode"b1"Depth"b11"Reserved561"I"MipCount"b4"SurfaceMinLod"b4"MipTailStartLod"b4"Reserved_172"b2"CoherencyType"b1"Reserved_175"b3"TiledResourceMode"b2"EwaDisableForCube"b1"YOffset"b3"Reserved_184"b1"XOffset"b7"Reserved573"b15"YuvInterpolationEnable"b1"Reserved575"b16"ResourceMinLod"b12"Reserved_236"b4"ShaderChannelSelectAlpha"b3"ShaderChannelSelectBlue"b3"ShaderChannelSelectGreen"b3"ShaderChannelSelectRed"b3"Reserved_252"b2"MemoryCompressionEnable"b1"MemoryCompressionMode"b1"SurfaceBaseAddress"Q"QuiltWidth"b5"QuiltHeight"b5"ClearValueAddressEnable"b1"Reserved_331"b53"Reserved590"I"Reserved591"I"Reserved592"I"Reserved593"I}""{?="CubeFaceEnablePositiveZ"b1"CubeFaceEnableNegativeZ"b1"CubeFaceEnablePositiveY"b1"CubeFaceEnableNegativeY"b1"CubeFaceEnablePositiveX"b1"CubeFaceEnableNegativeX"b1"Reserved602"b26"Reserved603"I"Reserved604"I"Reserved605"I"Reserved606"I"Reserved607"I"Reserved608"I"Reserved609"I"Reserved610"Q"Reserved611"Q"Reserved612"I"Reserved613"I"Reserved614"I"Reserved615"I}""{?="Reserved618"I"Reserved619"I"Reserved620"I"Reserved621"I"Reserved_128"I"Reserved623"I"Reserved624"I"Reserved625"I"Reserved626"Q"Reserved627"Q"Reserved628"I"Reserved629"I"Reserved630"I"Reserved631"I}""{?="Reserved634"I"Reserved635"I"Reserved636"I"Reserved637"I"MultisamplePositionPaletteIndex"b3"NumberOfMultisamples"b3"MultisampledSurfaceStorageFormat"b1"RenderTargetViewExtent"b11"MinimumArrayElement"b11"RenderTargetAndSampleUnormRotation"b2"Reserved_159"b1"Reserved645"I"Reserved646"I"Reserved647"I"Reserved648"Q"Reserved649"Q"Reserved650"I"Reserved651"I"Reserved652"I"Reserved653"I}""{?="Reserved656"I"Reserved657"I"Reserved658"I"Reserved659"I"Reserved660"I"Reserved661"I"AuxiliarySurfaceMode"b3"AuxiliarySurfacePitch"b9"Reserved_204"b4"AuxiliarySurfaceQpitch"b15"Reserved_223"b1"Reserved667"I"Reserved668"Q"Reserved669"Q"Reserved670"I"Reserved671"I"Reserved672"I"Reserved673"I}""{?="Reserved676"I"Reserved677"I"Reserved678"I"Reserved679"I"Reserved680"I"Reserved681"I"YOffsetForUOrUvPlane"b14"Reserved_206"b2"XOffsetForUOrUvPlane"b14"HalfPitchForChroma"b1"SeparateUvPlaneEnable"b1"Reserved687"I"Reserved688"Q"Reserved689"b32"YOffsetForVPlane"b14"Reserved_366"b2"XOffsetForVPlane"b14"Reserved_382"b2"Reserved694"I"Reserved695"I"Reserved696"I"Reserved697"I}""{?="Reserved700"I"Reserved701"I"Reserved702"I"Reserved703"I"Reserved704"I"Reserved705"I"Reserved706"I"Reserved707"I"Reserved708"Q"Reserved709"b12"AuxiliarySurfaceBaseAddress"b52"Reserved711"I"Reserved712"I"Reserved713"I"Reserved714"I}""{?="Reserved717"I"Reserved718"I"Reserved719"I"Reserved720"I"Reserved721"I"Reserved722"I"Reserved723"I"Reserved724"I"Reserved725"Q"Reserved726"b21"AuxiliaryTableIndexForMediaCompressedSurface"b11"Reserved728"b32"Reserved729"I"Reserved730"I"Reserved731"I"Reserved732"I}""{?="Reserved735"I"Reserved736"I"Reserved737"I"Reserved738"I"Reserved739"I"Reserved740"I"Reserved741"I"Reserved742"I"Reserved743"Q"Reserved744"Q"Reserved745"b5"ClearColorConversionEnable"b1"ClearColorAddress"b26"ClearColorAddressHigh"b16"Reserved749"b16"Reserved750"I"Reserved751"I}""{?="Reserved754"I"Reserved755"I"Reserved756"I"Reserved757"I"Reserved758"I"Reserved759"I"Reserved760"I"Reserved761"I"Reserved762"Q"Reserved763"Q"Reserved764"I"Reserved765"I"Reserved766"I"Reserved767"I}""{?="Reserved770"I"Reserved771"I"Reserved772"I"Reserved773"I"Reserved774"I"Reserved775"I"Reserved776"I"Reserved777"I"Reserved778"Q"Reserved779"Q"Reserved780"I"Reserved781"I"Reserved782"I"Reserved783"I}""{?="Reserved786"I"Reserved787"I"Reserved788"I"Reserved789"I"Reserved790"I"Reserved791"I"Reserved792"I"Reserved793"I"Reserved794"Q"Reserved795"Q"RedClearColor"I"Reserved797"I"Reserved798"I"Reserved799"I}""{?="Reserved802"I"Reserved803"I"Reserved804"I"Reserved805"I"Reserved806"I"Reserved807"I"Reserved808"I"Reserved809"I"Reserved810"Q"Reserved811"Q"Reserved812"b6"ClearDepthAddressLow"b26"ClearDepthAddressHigh"b16"Reserved815"b16"Reserved816"I"Reserved817"I}""{?="Reserved820"I"Reserved821"I"Reserved822"I"Reserved823"I"Reserved824"I"Reserved825"I"Reserved826"I"Reserved827"I"Reserved828"Q"Reserved829"Q"Reserved830"I"Reserved831"I"Reserved832"I"Reserved_480"I}""{?="Reserved836"I"Reserved837"I"Reserved838"I"Reserved839"I"Reserved840"I"Reserved841"I"Reserved842"I"Reserved843"I"Reserved844"Q"Reserved845"Q"Reserved846"I"GreenClearColor"I"BlueClearColor"I"AlphaClearColor"I}""{?="Reserved852"I"Reserved853"I"Reserved854"I"Reserved855"I"Reserved856"I"Reserved857"I"Reserved858"I"Reserved859"I"Reserved860"Q"Reserved861"Q"Reserved862"I"Reserved_416"I"Reserved864"I"Reserved865"I}""{?="Reserved868"I"Reserved869"I"Reserved870"I"Reserved871"I"Reserved872"I"Reserved873"I"Reserved874"I"Reserved875"I"Reserved876"Q"Reserved877"Q"Reserved878"I"Reserved879"I"Reserved880"I"Reserved881"I}""{?="Overridden884"[12I]"HierarchicalDepthClearValue"f"Reserved886"b32"Reserved887"b32"Reserved888"b32})} hwSurfaceState;  // offset 416, size 64
  Q _uniqueIdentifier;  // offset 480, size 8
}
  - (unsigned long long)uniqueIdentifier;
  - (void)didModifyRange:(_NSRange)a0;
  - (void)addDebugMarker:(id)a0 range:(_NSRange)a1;
  - (id)newTextureWithDescriptor:(id)a0 offset:(unsigned long long)a1 bytesPerRow:(unsigned long long)a2;
  - (id)newTiledTextureWithDescriptor:(id)a0 offset:(unsigned long long)a1 bytesPerRow:(unsigned long long)a2;
  - (void)removeAllDebugMarkers;
  - (unsigned long long)resourceIndex;
  - (void)setUniqueIdentifier:(unsigned long long)a0;
  // initWithDevice:iosurface:args:argsSize:  (undecoded encoding '@44@0:8@16^{__IOSurface=}24^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}32I40': ran out of encoding)
  // initWithDevice:pointer:length:options:sysMemSize:vidMemSize:args:argsSize:deallocator:  (undecoded encoding '@84@0:8@16^v24Q32Q40Q48Q56^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}64I72@?76': ran out of encoding)
  // initWithDevice:pointer:length:options:sysMemSize:vidMemSize:gpuAddress:args:argsSize:deallocator:  (undecoded encoding '@92@0:8@16^v24Q32Q40Q48Q56Q64^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}72I80@?84': ran out of encoding)
  - (id)initWithHeap:(id)a0 resource:(id)a1 offset:(unsigned long long)a2 length:(unsigned long long)a3;
  - (void)generateIndirectionIndex:(id)a0 resourceIndex:(unsigned long long)a1;
  - (unsigned long long)subresourceID;
@end

@interface MTLIGAccelCommandBuffer : MTLIOAccelCommandBuffer {
  @"MTLIGAccelCommandQueue" _pIGCommandQueue;  // offset 736, size 8
  ^{IGContextStateDescriptor=^{IntelStateHeaps}^{IntelState}^{ChalContext}(IGContextStateDescriptorFlags=I{?=b1b1b1b1b1b1b1b1b3})} _pRenderContextState;  // offset 744, size 8
  ^{IGContextStateDescriptor=^{IntelStateHeaps}^{IntelState}^{ChalContext}(IGContextStateDescriptorFlags=I{?=b1b1b1b1b1b1b1b1b3})} _pBlitContextState;  // offset 752, size 8
  ^{IGContextStateDescriptor=^{IntelStateHeaps}^{IntelState}^{ChalContext}(IGContextStateDescriptorFlags=I{?=b1b1b1b1b1b1b1b1b3})} _pComputeContextState;  // offset 760, size 8
  ^v _pStateHeaps;  // offset 768, size 8
  I _encoderCount;  // offset 776, size 4
  ^v m_CHAL;  // offset 784, size 8
  ^B m_pCommitInterruptPatchLocation;  // offset 792, size 8
  ^{IGTelemetryMetal=^^?QQ^{TelemetryStatsMem}QQQQQQQqIQQ{IGTimeConverter=qqqqd^{TelemetryStatsMem}}Qi^{__sFILE}[1024c][1024c][1024c][1024c][1024c]i*I{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}^{_IntelHwCapsInfo}^{_WA_TABLE}IIQ{TelemetrySampleGPU={IntelReportPerfCount=IIII[36I][32C][8I][8I]}{TelemetryGroupPipeStats=QQQQQQQQQQQQ}{TelemetryGroupGPURelative=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{TelemetryGroupGPUAbsolute=QQQQQQQQQ}{TelemetryQueryBuffer=[10Q]QQ[10Q]QQ}[64Q]}{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}QQqqqIq[9Q][9Q]^{IGMDAPIMetal}I^{CommandStreamPrimary}I^{GLRQueryBufferClientAlloc}*I^{TelemetryStatsMem}BB@II^v} m_pTelemetry;  // offset 800, size 8
  Q m_userRequestedSampleLocations;  // offset 808, size 8
  Q m_onMetalCommandBuffer;  // offset 816, size 8
  ^{TelemetryMtlCmdBufNode=I^{TelemetryEncoderNode}^{TelemetryEncoderNode}} m_pEncoderListHeadTail;  // offset 824, size 8
  ^{MTLVendorStatistics=^^?IIIIIIQQQQd^i^{MTLStatReturnGroupRec}I^{TelemetryStatsMem}{IGTimeConverter=qqqqd^{TelemetryStatsMem}}QQQQQQQQQI^{StatInfoRec}II{?=QQQQQQQQQQQ}{IntelReportPerfCount=IIII[36I][32C][8I][8I]}[5Q][608Q][613Q]^{_WA_TABLE}} _pVST;  // offset 832, size 8
  Q m_statLocations;  // offset 840, size 8
  Q m_statOptions;  // offset 848, size 8
  Q m_GPU_Ticks;  // offset 856, size 8
}
  - (void)dealloc;
  - (id)blitCommandEncoder;
  - (void)commit;
  - (id)computeCommandEncoder;
  - (id)computeCommandEncoderWithDispatchType:(unsigned long long)a0;
  - (id)parallelRenderCommandEncoderWithDescriptor:(id)a0;
  - (void)presentDrawable:(id)a0;
  - (void)presentDrawable:(id)a0 afterMinimumDuration:(double)a1;
  - (void)presentDrawable:(id)a0 atTime:(double)a1;
  - (id)renderCommandEncoderWithDescriptor:(id)a0;
  - (id)resourceStateCommandEncoder;
  - (void)setStatus:(unsigned long long)a0;
  - (id)initWithQueue:(id)a0 retainedReferences:(char)a1;
  - (id)initWithQueue:(id)a0 retainedReferences:(char)a1 synchronousDebugMode:(char)a2;
  - (void)postProcessCommandbuffer;
  // postProcessSamples:toUserDst:numSamples:  (undecoded encoding 'v40@0:8^{MTLStatSampleRec=^vQ[0Q]}16^Q24Q32': ran out of encoding)
  - (TelemetryEncoderNode *)addEncoderNodeForTelemetry:(void *)a0;
  - (void)deleteContextStateDescriptor:(IGContextStateDescriptor * *)a0;
  // getTelemetryPointer  (undecoded encoding '^{IGTelemetryMetal=^^?QQ^{TelemetryStatsMem}QQQQQQQqIQQ{IGTimeConverter=qqqqd^{TelemetryStatsMem}}Qi^{__sFILE}[1024c][1024c][1024c][1024c][1024c]i*I{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}^{_IntelHwCapsInfo}^{_WA_TABLE}IIQ{TelemetrySampleGPU={IntelReportPerfCount=IIII[36I][32C][8I][8I]}{TelemetryGroupPipeStats=QQQQQQQQQQQQ}{TelemetryGroupGPURelative=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{TelemetryGroupGPUAbsolute=QQQQQQQQQ}{TelemetryQueryBuffer=[10Q]QQ[10Q]QQ}[64Q]}{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}QQqqqIq[9Q][9Q]^{IGMDAPIMetal}I^{CommandStreamPrimary}I^{GLRQueryBufferClientAlloc}*I^{TelemetryStatsMem}BB@II^v}16@0:8': ran out of encoding)
  - (IGContextStateDescriptor *)initContextStateDescriptorForEngine:(int)a0;
  - (void)resizeHwResourcePool:(unsigned int)a0 size:(unsigned int)a1;
  - (void)setSampleEncoderLoad:(unsigned int)a0;
@end

@interface MTLIGAccelCommandQueue : MTLIOAccelCommandQueue {
  c _RenderContextInit;  // offset 712, size 1
  c _BlitContextInit;  // offset 713, size 1
  I _telemetryDisable;  // offset 716, size 4
  I connect;  // offset 720, size 4
  ^{TelemetryStatsMem=QIIQQ{?=QQQQQQQQQ}[4Q]II[16Q][16Q][5{GPUGlobalUsage=QQQQQQQQIIIQQIQ}]} _pStatsMem;  // offset 728, size 8
  I _nVendorStats;  // offset 736, size 4
  ^{StatInfoRec=@@IIIII} _pVendorStatInfo;  // offset 744, size 8
  @"NSArray" _requestedCounters;  // offset 752, size 8
  ^{MTLVendorStatistics=^^?IIIIIIQQQQd^i^{MTLStatReturnGroupRec}I^{TelemetryStatsMem}{IGTimeConverter=qqqqd^{TelemetryStatsMem}}QQQQQQQQQI^{StatInfoRec}II{?=QQQQQQQQQQQ}{IntelReportPerfCount=IIII[36I][32C][8I][8I]}[5Q][608Q][613Q]^{_WA_TABLE}} _pVST;  // offset 760, size 8
  ^{IGMDAPIMetal=^^?I{MDAPIGfxCapsRec=IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII}^{IGTelemetryGPU}^{_WA_TABLE}^{MDAPIConfigRegs}^{MDAPIConfigRegs}^v[64*][64*]^{IGTelemetryMetal}} m_pMDAPI;  // offset 768, size 8
  ^{IGTelemetryMetal=^^?QQ^{TelemetryStatsMem}QQQQQQQqIQQ{IGTimeConverter=qqqqd^{TelemetryStatsMem}}Qi^{__sFILE}[1024c][1024c][1024c][1024c][1024c]i*I{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}^{_IntelHwCapsInfo}^{_WA_TABLE}IIQ{TelemetrySampleGPU={IntelReportPerfCount=IIII[36I][32C][8I][8I]}{TelemetryGroupPipeStats=QQQQQQQQQQQQ}{TelemetryGroupGPURelative=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{TelemetryGroupGPUAbsolute=QQQQQQQQQ}{TelemetryQueryBuffer=[10Q]QQ[10Q]QQ}[64Q]}{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}QQqqqIq[9Q][9Q]^{IGMDAPIMetal}I^{CommandStreamPrimary}I^{GLRQueryBufferClientAlloc}*I^{TelemetryStatsMem}BB@II^v} m_pTelemetry;  // offset 776, size 8
  Q m_userRequestedSampleLocations;  // offset 784, size 8
  Q m_onMetalCommandBuffer;  // offset 792, size 8
  Q m_onCommit;  // offset 800, size 8
}
  - (void)dealloc;
  - (id)availableCounters;
  - (id)availableCountersAndDict;
  - (id)commandBuffer;
  - (id)commandBufferWithUnretainedReferences;
  - (id)getRequestedCounters;
  - (int)requestCounters:(id)a0;
  - (id)subdivideCounterList:(id)a0;
  - (id)initWithDevice:(id)a0 maxCommandBufferCount:(unsigned long long)a1;
  - (char)BlitContextInit;
  - (char)RenderContextInit;
  - (TelemetryMtlCmdBufNode *)addMtlCmdBufNodeForTelemetry:(void *)a0;
  // createVST  (undecoded encoding '^{MTLVendorStatistics=^^?IIIIIIQQQQd^i^{MTLStatReturnGroupRec}I^{TelemetryStatsMem}{IGTimeConverter=qqqqd^{TelemetryStatsMem}}QQQQQQQQQI^{StatInfoRec}II{?=QQQQQQQQQQQ}{IntelReportPerfCount=IIII[36I][32C][8I][8I]}[5Q][608Q][613Q]^{_WA_TABLE}}16@0:8': ran out of encoding)
  - (IGMDAPIMetal *)getOrCreateInterfaceMDAPI;
  - (void)mdlibFreeConfig:(StatInfoRec *)a0;
  - (void)mdlibInitConfig:(unsigned int)a0 pStatInfo:(StatInfoRec *)a1;
  // pTelemetry  (undecoded encoding '^{IGTelemetryMetal=^^?QQ^{TelemetryStatsMem}QQQQQQQqIQQ{IGTimeConverter=qqqqd^{TelemetryStatsMem}}Qi^{__sFILE}[1024c][1024c][1024c][1024c][1024c]i*I{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}^{_IntelHwCapsInfo}^{_WA_TABLE}IIQ{TelemetrySampleGPU={IntelReportPerfCount=IIII[36I][32C][8I][8I]}{TelemetryGroupPipeStats=QQQQQQQQQQQQ}{TelemetryGroupGPURelative=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{TelemetryGroupGPUAbsolute=QQQQQQQQQ}{TelemetryQueryBuffer=[10Q]QQ[10Q]QQ}[64Q]}{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}QQqqqIq[9Q][9Q]^{IGMDAPIMetal}I^{CommandStreamPrimary}I^{GLRQueryBufferClientAlloc}*I^{TelemetryStatsMem}BB@II^v}16@0:8': ran out of encoding)
  // pVST  (undecoded encoding '^{MTLVendorStatistics=^^?IIIIIIQQQQd^i^{MTLStatReturnGroupRec}I^{TelemetryStatsMem}{IGTimeConverter=qqqqd^{TelemetryStatsMem}}QQQQQQQQQI^{StatInfoRec}II{?=QQQQQQQQQQQ}{IntelReportPerfCount=IIII[36I][32C][8I][8I]}[5Q][608Q][613Q]^{_WA_TABLE}}16@0:8': ran out of encoding)
  - (void)setBlitContextInit:(char)a0;
  - (void)setRenderContextInit:(char)a0;
@end

@interface MTLIGAccelComputeCommandEncoder : MTLIOAccelComputeCommandEncoder {
  ^v _pIGComputeEncoder;  // offset 120, size 8
  @"MTLIGAccelDevice" _pMTLIGDevice;  // offset 128, size 8
}
  - (void)dealloc;
  - (void)encodeStartElse;
  - (void)useHeaps:(const id *)a0 count:(unsigned long long)a1;
  - (void)dispatchThreadgroups:(?)a0 threadsPerThreadgroup:(?)a1;
  - (void)dispatchThreadgroupsWithIndirectBuffer:(id)a0 indirectBufferOffset:(unsigned long long)a1 threadsPerThreadgroup:(?)a2;
  - (void)dispatchThreads:(?)a0 threadsPerThreadgroup:(?)a1;
  - (unsigned long long)dispatchType;
  - (char)encodeEndDoWhile:(id)a0 offset:(unsigned long long)a1 comparison:(unsigned long long)a2 referenceValue:(unsigned int)a3;
  - (char)encodeEndIf;
  - (char)encodeEndWhile;
  - (void)encodeStartDoWhile;
  - (void)encodeStartIf:(id)a0 offset:(unsigned long long)a1 comparison:(unsigned long long)a2 referenceValue:(unsigned int)a3;
  - (void)encodeStartWhile:(id)a0 offset:(unsigned long long)a1 comparison:(unsigned long long)a2 referenceValue:(unsigned int)a3;
  - (void)endEncoding;
  - (void)executeCommandsInBuffer:(id)a0 indirectBuffer:(id)a1 indirectBufferOffset:(unsigned long long)a2;
  - (void)executeCommandsInBuffer:(id)a0 withRange:(_NSRange)a1;
  - (void)memoryBarrierWithResources:(const id *)a0 count:(unsigned long long)a1;
  - (void)memoryBarrierWithScope:(unsigned long long)a0;
  - (id)newKernelDebugInfo;
  - (void)sampleCountersInBuffer:(id)a0 atSampleIndex:(unsigned long long)a1 withBarrier:(char)a2;
  - (void)setBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setBuffer:(id)a0 offset:(unsigned long long)a1 attributeStride:(unsigned long long)a2 atIndex:(unsigned long long)a3;
  - (void)setBufferOffset:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setBufferOffset:(unsigned long long)a0 attributeStride:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 attributeStrides:(const unsigned long long *)a2 withRange:(_NSRange)a3;
  - (void)setBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 withRange:(_NSRange)a2;
  - (void)setBytes:(const void *)a0 length:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setBytes:(const void *)a0 length:(unsigned long long)a1 attributeStride:(unsigned long long)a2 atIndex:(unsigned long long)a3;
  - (void)setComputePipelineState:(id)a0;
  - (void)setImageblockWidth:(unsigned long long)a0 height:(unsigned long long)a1;
  - (void)setSamplerState:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setSamplerState:(id)a0 lodMinClamp:(float)a1 lodMaxClamp:(float)a2 atIndex:(unsigned long long)a3;
  - (void)setSamplerStates:(const id *)a0 lodMinClamps:(const float *)a1 lodMaxClamps:(const float *)a2 withRange:(_NSRange)a3;
  - (void)setSamplerStates:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setStageInRegion:(?)a0;
  - (void)setStageInRegionWithIndirectBuffer:(id)a0 indirectBufferOffset:(unsigned long long)a1;
  - (void)setTexture:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setTextures:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setThreadgroupMemoryLength:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setVisibleFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setVisibleFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (void)updateFence:(id)a0;
  - (void)useHeap:(id)a0;
  - (void)useResource:(id)a0 usage:(unsigned long long)a1;
  - (void)useResources:(const id *)a0 count:(unsigned long long)a1 usage:(unsigned long long)a2;
  - (void)waitForFence:(id)a0;
  - (void)setFunctionTable:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setFunctionTables:(const id *)a0 withRange:(_NSRange)a1;
  - (unsigned long long)getUserRequestedSampleLocations;
  - (char)encodeEndDoWhile:(id)a0 offset:(unsigned long long)a1;
  - (void)encodeStartIf:(id)a0 offset:(unsigned long long)a1;
  - (void)encodeStartWhile:(id)a0 offset:(unsigned long long)a1;
  - (void *)getCommandEncoder;
  - (int)getEncoderType;
  - (TelemetryEncoderNode *)getSampleListHeadTail;
  // getTelemetryPointer  (undecoded encoding '^{IGTelemetryMetal=^^?QQ^{TelemetryStatsMem}QQQQQQQqIQQ{IGTimeConverter=qqqqd^{TelemetryStatsMem}}Qi^{__sFILE}[1024c][1024c][1024c][1024c][1024c]i*I{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}^{_IntelHwCapsInfo}^{_WA_TABLE}IIQ{TelemetrySampleGPU={IntelReportPerfCount=IIII[36I][32C][8I][8I]}{TelemetryGroupPipeStats=QQQQQQQQQQQQ}{TelemetryGroupGPURelative=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{TelemetryGroupGPUAbsolute=QQQQQQQQQ}{TelemetryQueryBuffer=[10Q]QQ[10Q]QQ}[64Q]}{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}QQqqqIq[9Q][9Q]^{IGMDAPIMetal}I^{CommandStreamPrimary}I^{GLRQueryBufferClientAlloc}*I^{TelemetryStatsMem}BB@II^v}16@0:8': ran out of encoding)
  - (id)initWithCommandBuffer:(id)a0 stateDescriptor:(IGContextStateDescriptor *)a1 isConcurrentDispatch:(bool)a2;
  - (void)telemetrySample:(void *)a0 syncBefore:(unsigned int)a1 sampleNow:(unsigned int)a2;
@end

@interface MTLIGAccelCounter : MTLCounterInternal {
}
  - (id)initWith:(id)a0 description:(id)a1;
@end

@interface MTLIGAccelCounterSet : MTLCounterSetInternal {
  @"NSString" _structType;  // offset 32, size 8
}
  - (id)getCounters;
  - (id)initWith:(id)a0 counters:(id)a1 structType:(id)a2;
@end

@interface MTLIGAccelDevice : MTLIOAccelDevice {
  {IntelHwInfoRec="hwCapsInfo"{_IntelHwCapsInfo="fRevisionID"I"fRevisionID_PCH"I"fDeviceID"I"fDeviceID_PCH"I"fGpuSku"I"fExecutionUnitCount"I"fPixelShaderMinThreads"I"fPoshShaderMaxThreads"I"fVertexShaderMaxThreads"I"fHullShaderMaxThreads"I"fDomainShaderMaxThreads"I"fGeometryShaderMaxThreads"I"fPixelShaderMaxThreads"I"fPixelShaderMinThreadsReserved"I"fMaxPixelShaderDispatchers"I"fPixelShaderDispatchers"I"fMaxFrequencyInMhz"I"fMinFrequencyInMhz"I"fNumSubSlices"I"fSubSlicesDisabled"I"fNumSlices"I"fL3CacheSizeInKb"I"fL3BankCount"I"fMaxFillRate"I"fMaxEuPerSubSlice"I"fDisplayTileMode"I"fNumThreadsPerEU"I"fMinThreadsPerPSD"I"fMaxThreadsPerPSD"I"fMaxFillRatePerSlice"I""{?="fHasEDRAM"b1"fSliceShutdown"b1"fCanSampleHiZ"b1}"fTimestampFreq"I}"waTable"{_WA_TABLE="WaKeepAuxPGEnabledAfterHPD"b1"WaEnableTypeCAuxPGForLegacyHdmi"b1"WaIncreaseDefaultTLBEntries"b1"WaDisSvClkGating"b1"WaDisable_MASF_ClkGating"b1"WaDisable_ISC_ClkGating"b1"WaDisable_VFE_ClkGating"b1"WaDisable_Clipper_ClkGating"b1"WaDisable_VF_ClkGating"b1"WaDisable_GS_ClkGating"b1"WaTempDisableDOPClkGating"b1"WaDisable_RCPH_RCC_RCZ_ClkGating"b1"WaDisable_ECOSKPD_Chicken_Bits"b1""b0"Wa1280Cursor"b1"WaSyncFlush"b1"Wa1stBlt"b1"WaSetupBlt"b1"WaTextImmBlt"b1"WaFlipStatus"b1"WaIIRReadEnable"b1"WaIsrFlipStatusRevert"b1"WaUserToggleIir"b1"WaDisableAsynchMMIOFlip"b1"WaNonPipelinedStateCommandFlush"b1"WaIlkEnableBothDispAndSPR"b1"WaLoadHDCPKeys"b1"WaExtendedWaitForFlush"b1"WaBitBashingForILKHDCP"b1"WaBitBashingForILKEDID"b1"WaReadAksvFromDebugRegs"b1"WaDPHDMIBlankOutIssueOnSamePort"b1"WaPruneModeWithIncorrectHsyncOffset"b1"WaEnablePartialDPSFeatures"b1"WaEnableIPLLinkLaneReversal"b1"WaSDVORxTerminationWA"b1"WaStrapStateInvalidforeDPifDisabled"b1"WaIPLPLLandDPLLRecoveryWA"b1"WaDisablePF3BeforePipeDisable"b1"WaeDPPLL162MhzWA"b1"WaEnableVGAAccessThroughIOPort"b1"WaIlkFlipMMIO"b1"WaEnableDPIdlePatternforOnlyx4Lane"b1"WaDisableRgbToYuvCSCInCenteredMode"b1"WaYuvToRgbCSCConversionDisable"b1"WaEnableClockGatingForMiWaitForEvent"b1"WaEnableVDIPerformanceChickenBits"b1"WaSimDisableVblankInterrupt"b1"WaConvertAlphaToXORCursorForxvYCC"b1"WaGTContextSaveIssue"b1"WaForceVDD"b1"WaSNBA0VSwingPreEmphasisSelect"b1"WaSNBA0FDITxPLLOn"b1"WaSNBIPLLaneCountSwitch"b1"WaGTRbRvSyncIssue"b1"WaGTRbsyncReadIssue"b1"WaSaveLastRingObj"b1"WaUseStaticWMLatencyValues"b1"WaDisableeDPAfterEnableFDIPLL"b1"WaEnableNullVSDPkt"b1"WaSyncFlushVTDFix"b1"WaFDITrainLink"b1"WaFDIAutoLinkSetTimingOverrride"b1"DisableSpritePassThroughMode"b1"WaFP16GammaEnabling"b1"WADP0ClockGatingDisable"b1""b0"Wa2DNegativeStart"b1"WaNoAsyncFlip"b1"WaBatchBufferForWaitOnEvent"b1"WaOvlFastHDownScale"b1"WaOverlayPitch"b1"WaEnableVblank"b1"Wa2ndSpritePanning"b1"WaOvHunitCounter"b1"WaOvlPipeSwitching"b1"WaPackedtoPlanar"b1"WaDisableDdbmunitClkGating"b1"WaDisableSpriteClkGating"b1"WaSpriteAsOverlay"b1"WaNoAsyncFlip180degree"b1"WaToggleRenderClockThrottle"b1"WaDisableOverlayFlipsInAwayMode"b1"WaProgramDisplayPlaneWMforSprite"b1"WaHas2CSLStubDisplay"b1"WaDisableYTileForS3D"b1"WaSKLDPAfeOverride"b1"WaKBLDPAfeOverride"b1"WaHDMIVswingChickenBitOverride"b1""b0"WaOCLDisableMaxThreads"b1"WaOCLDisableBarriers"b1"WaOCLDisableImageWrites"b1"WaOCLDisableA64Messages"b1"WaOCLLimitCurbeSize"b1"WaOCLAddMSFlushForPreemption"b1"WaOCLEnableFMaxFMinPlusZero"b1"WaOCLUseLegacyTiming"b1"Wa_2006645518"b1"WaCohPWmergeDisable"b1"WaMaskUnmaskRegisterWriteForMBOinFlip"b1"WaEnsureLP7WMInPSR2"b1"WaDisableL3ErrorDetectionHangOnError"b1"WaOCLGAMRepeaterBug"b1"WaEnablePooledEuFor2x6"b1""b0"WaStallBeforePostSyncOpOnGPGPU"b1"WaForceCsStallOnTimestampQuery"b1"WaForceCsStallOnTimestampQueryOrDepthCount"b1"WaForceRCPFEHangWorkaround"b1"WaMSFWithNoWatermarkTSGHang"b1"WaAtomicFlushOnInterfaceDescriptor"b1"WaHwzFlushStrDword"b1"WaDisableSecondLevelVertexCache"b1"WaDisableHwbClockGating"b1"WaDisableDagRounding"b1"WaHwbRingSize"b1"WaBorderColorChromaKey"b1"WaMixedModeForceRead"b1"Wa4DTextureCoordinates"b1"WaMixedModeLinear"b1"WaZBiasUseVtxTransform"b1"WaAsyncMMIOBusyWait"b1"WaFlushGWB"b1"WaEndSceneNoPrimitives"b1"WaConfirmHWBOOM"b1"WaAsyncEndSceneBPLCorrupt"b1"WaFastClearContextSwitch"b1"WaHWBExpandOBR"b1"WaIndexVertexNOP"b1"WaIndirectVerticesPRB"b1"WaHWBStaleSlowState"b1"WaDisableA2R10G10B10Target"b1"WaDisbaleIndirectLoadWideMode"b1"WaZoneInitCorruption"b1"WaFlushGWBOnBPLReset"b1"WaOneOverW"b1"WaIdleRingForSyncFlush"b1"WaWIZSingleSubspanDispatch"b1"WaDisable_RenderCache_OperationalFlush"b1"WaEnable_BugFix_RCCAllocation"b1"WaDisable_Suppress_CacheableIndicator"b1"WaDisable_WIZUnit_ScratchSpace"b1"WaStateless_Accesses_Allowed"b1"WaMiSetContext_Hang"b1"Wa_StateBaseAddress_Hang"b1"WaDisable_TexturesOnlyForA0"b1"WaDisable_Trickle_Feed"b1"WaDisableHWBAutoReportHead"b1"WaRestoreInhibit"b1"WaEnableMTConstantReadFix"b1"Wa_MI_SET_CONTEXT_Hang"b1"WaDisableStencilBufferTestOnStencilBufferDisable"b1"WaDontTurnOffCRClkInCStates"b1"WaNoopHWContextLoadRegImm"b1"WaPPGTTSteeringRegisterPresent"b1"WaVSHWBug_Option1_DisableVertexCache"b1"Wa_CS_URB_STATE_Hang"b1"WaUseMediaEngineForPaging"b1"WaInitAuxBuffersToTiled"b1"WaDisableRenderCachePipelinedFlush"b1"WaTimedSingleVertexDispatch"b1"WaDisableFastClear"b1"WaDisableHiZ"b1"WaGTDisableHiZ"b1"WaDisableHiZMSAAPerPixelLineAAEnabled"b1"WaDisableFastClearYOffsetNonX4Aligned"b1"WaDepthStallAfterFastClear"b1"WaVertexShader96And128CacheEntries"b1"WaClampSamplerArrayIndex"b1"WaSampleSeparateStencil"b1"WaForce8PSThreads"b1"WaLimitWmMaxNumThreads"b1"WaDisablePerPixelMSAA"b1"WaDisableAlphaToCoverage1x"b1"WaDisableAlphaToCoverage4x"b1"WaLd2dmsSurfaceArrayOfSize1"b1"WaDisableAlphaToCoverageDither"b1"WaForcePushConstantEvenReadLength"b1"WaDisableSQRORDClockGating"b1"WaCorrectionForCosine0"b1"WaDisableHeaderBypassForPSDepthOutput"b1"WaForceHeaderForKillPixInstructions"b1"WaDecomposePowToLogMulExp"b1"WaCSStallOnAllPipeControls"b1"WaMultisampledArrays"b1"WaDisable128bppRTClears"b1"WaGsPsdHang"b1"WaForceThreadSwitchWhenUpdateMRFBeforeSend"b1"WaFlushAfterPerspectiveDivideStateChange"b1"WaDisableSampleFromStencil"b1"WaReadAfterWriteHazard"b1"WaDisableMadSrc0Replicate"b1"WaSamplerChannelDisables"b1"WaSFCorruption"b1"WaCsStallBeforeStateCacheInvalidate"b1"WaCsStallAtEveryFourthPipecontrol"b1"WaUAVTypedWriteOverlapping"b1"WaUAVTypedReadOverwritesAllDestChannels"b1"WaPSInvocation"b1"WaUseOnlySIMD8UntypedRead"b1"WaDisableMscWithGS"b1"WaSurface3DForceHorizontalAlignment4"b1"WaUVoffsetToZeroForLd2dms"b1"WaMsaaDisableMinArrayOffset"b1"WaEnableAllCubeFacesForNonCubeSurfaces"b1"WaFlushStateCacheOnDepthRangeChange"b1"WaPerThreadScratchSpaceInGPGPUIncrease"b1"WaUseFDP3InsteadOfFDP2"b1"WaApplyAbsToFrcInstruction"b1"WaForPlusInfRoundingModeFrcInstruction"b1"WaDsNeedMoreThan138UrbHandlesAllocated"b1"WaEmulateIBFEInstrucion"b1"WaCsStallBeforeWriteCacheFlush"b1"WaShaderCalculateResourceOffsets"b1"WaUseThreadPayloadCompression"b1"WaEnableTransformedVerticesHWClipping"b1"WaDisableHiZPlanesWhenMSAAEnabled"b1"WaUnlitCentroidInterpolation"b1"WaDisableMcsForSINTFormat"b1"WaAddCallToEOTEnabled"b1"WaAlignDrawScissorRectTo2x2MSAA"b1"WaTimestampMaskDefectiveBits"b1"WaDX9MSAARasterization"b1"WaZeroUnusedSampleDGradientsParameters"b1"WaAlphaToOneOGL"b1"WaDisableMsaaFastClear"b1"WaDisableMcsFastClear"b1"WaDummyRenderForAdderIssue"b1"WaROBUnitVertexCorruption"b1"WaOGLGSVertexReordering"b1"WaOGLGSVertexReorderingTriStripAdjOnly"b1"WaGsvEnableSWTurbo"b1"WaGsvDisableTurbo"b1"WaGatherEUTimestampDispersion"b1"WaXScaledFormatConversion"b1"WaCMPInstFlagDepClearedEarly"b1"WaForceUAVOnlyToFalse"b1"WaAlphaCompareAlwaysWhenAlphaTestDisabled"b1"WaScalarAtomic"b1"WaVSThreadDispatchOverride"b1"WaL3UseSamplerForLoadDualConstant"b1"WaL3UseSamplerForVectorLoadScatter"b1"Wa1DSurfaceSIMD4x2ArrayIndexInRAddress"b1"WaIndexBufferOffsetOverflow"b1"WaBreakSimd16TernaryInstructionsIntoSimd8"b1"WaGSPullModelForPatchlistInputTopology"b1"WaGSSingleDispatchModeForTriangleInput"b1"WaForceSIMD8ForBFIInstruction"b1"WaDisable4x2SubspanOptimization"b1"WaBreakSimd16InstWhenAccIsUsedIntoSimd8"b1"WaSendMiFlushAfterMediaStateFlush"b1"WaAvcCabacDistortionBasedMinQp"b1"WaEnableDummyMovInGpgpuContextSave"b1"WaClearNotificationRegInGpgpuContextSave"b1"WaGrfDepClearOnOutstandingSamplerInGpgpuContextSave"b1"WaStoreAcc2to9InAlign16InGpgpuContextSave"b1"WaGrfDependecyClearInGpgpuContextRestore"b1"WaRestoreFCandMSGRegistersFromUpperOword"b1"WaRestoreFC4RegisterDW0fromDW1"b1"WaRestoreFc0RegistersWithOffset"b1"WaGrfScoreboardClearInGpgpuContextSave"b1"WaClearFlowControlGpgpuContextSave"b1"WaClearCr0SpfInGpgpuContextRestore"b1"WaDisableDbg0Register"b1"WaDisableRSBeforeBTPoolDisable"b1"WaUseRSChickenFor3DMidBatchPreempt"b1"WaNotifRegSwapInGpGpuContextRestore"b1"WaStoreSlmOffsetInSRDuringGpGpuPreemption"b1"WaSampleGCToSampleLC"b1"WaResetMSAAStates"b1"WaCMPInstNullDstForcesThreadSwitch"b1"WaCMPInstNullDstBreaksR0Scoreboarding"b1"WaVSPreventFullTrackingFifo"b1"WaVFInvalidate"b1"WaForceHeaderForDualSourceBlendHi"b1"WaFixedFormatConversion"b1"WaForceHSPullModel"b1"WaPreventHSTessLevelsInterference"b1"WaAvoidDomainShaderCacheStall"b1"WaIndirectDispatchPredicate"b1"WaSetTriLinearFilterForLODPreclamp"b1"WaCSScratchSpaceSize"b1"WaCSNoWayToLimitScratchSpace"b1"WaInsertNopToHaltDestination"b1"WaForceL3Serialization"b1"WaHizAmbiguate8x4Aligned"b1"WaHizAmbiguateRequiredNonAlignedBeforeRender"b1"WaFlushWriteCachesOnMultisampleChange"b1"WaForceTypeConvertF32To16ToAlign1"b1"WaAdditionalMovWhenSrc1ModOnMulMach"b1"WaForceMulSrc1WordToAlign1"b1"WaDoNotPushConstantsForAllPulledGSTopologies"b1"WaCallForcesThreadSwitch"b1"WaThreadSwitchAfterCall"b1"WaDisableSIMD32PixelShaderDispatchFor2xMSAA"b1"WANOPBeetweenIndirectAdressingAndBranch"b1"WaDX9MSAAonDX10HW"b1"WaInvalidateAndHDCDeadlock"b1"WaL3WriteIncomplete"b1"WaMiUrbClearAfterMiSetContext"b1"WaForceNonZeroSBEOutputAttributeCount"b1"WaScoreboardStallBeforeStateCacheInvalidate"b1"WaDoNotUseMIReportPerfCount"b1"WaUseOaReportTriggersForQuery"b1"WaForceClearBindingTableEntries"b1"WaLimitMaxPSThreadsToPhysical"b1"WaLimitMaxHSUrbHandles"b1"WaA32StatelessMessagesRequireHeader"b1"WaNoA32ByteScatteredStatelessMessages"b1"WaNearestFilterLODClamp"b1"WaSingleSubspanDispatchOnAALinesAndPoints"b1"WaLSLMAddressDisable"b1"WaPipelineFlushCoherentLines"b1"WaDisableAuxCCSForMRTBlend"b1"WaUrbAtomics"b1"WaFlushOpOnCSStall"b1"WaPSRandomCSNotDone"b1"WaDCFlushOnL3CacheConfig"b1"WaLimitSLMSizeTo16KBOnA0"b1"WaLimitSLMSizeTo8KBOnB0"b1"WaBasicCompilationForDPInstructions"b1"WaHalfFloatSelNotAllowedWithSourceModifiers"b1"WaLowPrecWriteRTOnlyFloat"b1"WaBreakF32MixedModeIntoSimd8"b1"WaDisableDSDualPatchMode"b1"WaDispatchGRFHWIssueInGSAndHSUnit"b1"WaDisallow64BitImmMov"b1"WaDisallowDFImmMovWithSimd8"b1"WaDisableNoSrcDepSetBeforeEOTSend"b1"WaDstSubRegNumNotAllowedWithLowPrecPacked"b1"WaDisableSendsSrc0DstOverlap"b1"WaDisableSIMD16On3SrcInstr"b1"WaHeaderRequiredOnSimd16Sample16bit"b1"WaLodRequiredOnTypedMsaaUav"b1"AccWrEnNotAllowedToAcc1With16bit"b1"WaSendsSrc1Length0NotAllowed"b1"WaDisableEuBypassOnSimd16Float16"b1"WaDisableEuBypassOnSimd16Float32"b1"WaDisableThreadDispatchToEU0"b1"WaSrc1ImmHfNotAllowed"b1"WaReturnZeroforRTReadOutsidePrimitive"b1"WaCselUnsupported"b1"WaDisableDSCaching"b1"WaSubtract1FromMaxNoOfThreads"b1"WaSendColorCalcAndBlendStateTogether"b1"WaEmitVtxWhenOutVtxCntIsZero"b1"WaCsStallBeforeURBVS"b1"WaAlignIndexBuffer"b1"WaGuardbandSize"b1"WaRCCByteSharingDisableFor3DRT"b1"WaDisable4x2SubSpanOptimizationForDS"b1"WaFixCentroidInterpolationRTIR16X"b1"WaDisableIndirectDataForGPGPUWalker"b1"WaDisableIndirectDataAndFlushGPGPUWalker"b1"WaDisableIndirectDataForIndirectDispatch"b1"WaSendMediaStateFlushAfterGPGPUWalker"b1"WaDisableDeferredDeallocation"b1"WaDisablePushConstantHSGS"b1"WaEnableAllWriteChannelMask"b1"WaGather4WithGreenChannelSelectOnR32G32Float"b1"WaStateBindingTableOverfetch"b1"WaIncreaseL3CreditsForVLVB0"b1"WaUAVCoherency"b1"WAInsertNOPBetweenMathPOWDIVAnd2RegInstr"b1"WaCsStallBeforeEnabling3DstateHS"b1"WaCsStallBefore3DStateVS"b1"WaSendMiRsStoreDataImmBeforeRsSyncCommand"b1"WaB0ParityHangDisable"b1"WaDisableObjectLevelPreemptionDuringUAVDrawCall"b1"WaFlushBefore3DStateConstant"b1"WaSendExtraRSGatherConstantAndRSStoreImmCmds"b1"WaNoPreemptionWhenBarrierEnabled"b1"WaDisablePreemptionMMIOWhenBarrierEnabled"b1"WaAvoidRCZCounterRollover"b1"WaPreemptOnArbCheckOnly"b1"WaTSGStarvation"b1"WaInhibitPreemptionForOCLProfiling"b1"WaMediaStateFlushBeforePipeControl"b1"WaUAVDisableMinimumArrayElement"b1"WaDisableNonSlm"b1"Wa4x4STCOptimizationDisable"b1"WaEnableKernelDebugFeatureInHWUsingCsDebugMode1"b1"WaEnsureMemCoherencyBeforeLoadRegisterMem"b1"WaClearCCStatePriorPipelineSelect"b1"WaSendDummyVFEafterPipelineSelect"b1"WaSendMIFLUSHBeforeVFE"b1"WaDisableGunitClockGating"b1"WaSetMaskForGfxBusyness"b1"WaInvalidateROCacheOnCxtSwitch"b1"WaSetRbWaitForAsyncFlip"b1"WaDisableSDEUnitClockGating"b1"WaDisableMidBatchPreempt"b1"WaDisablePerCtxtPreemptionGranularityControl"b1"WaEnablePreemptionGranularityControlByUMD"b1"WaDisableSemaphoreAndSyncFlipWait"b1"WaClearSlmSpaceAtContextSwitch"b1"WaFlushCoherentL3CacheLinesAtContextSwitch"b1"WaPerCtxtBbInvalidateRoCaches"b1"WaSetPipeControlCSStallforGPGPUAndMediaWorkloads"b1"WaDisableFenceDestinationToSLM"b1"WaDisableLSQCROPERFforOCL"b1"WaForceMinMaxGSThreadCount"b1"WaAtomicsForceCoherency"b1"WaDisableLowPrecisionWriteRTRepData"b1"WAResetN0AfterRenderTargetRead"b1"WaDisablePreemptionOnSimd32"b1"WaSetDepthToArraySizeForUAV"b1"WaIndependentAlphaBlend"b1"WaSendPushConstantsFromBTP"b1"WaSendPushConstantsFromMMIO"b1"WaSendPipeControlWithProtectedMemoryDisable"b1"WaNullStateDepthBufferAsD16And2d"b1"WaAvoid16KWidthForTiledSurfaces"b1"WaDisableRsInPostRestoreWaBb"b1"WaInsertGSforConstInterpolatedTrailingVertex"b1"WaForceCB0ToBeZeroWhenSendingPC"b1"WaDefaultCrossAndSubSliceHashingForSimplePS"b1"WaPipeControlBeforeGpgpuImplicitFlushes"b1"WaEnableDSCacheWorkAround"b1"WaSampleOffsetIZ"b1"WaFlushHangWhenNonPipelineStateAndMarkerStalled"b1"WaDisablePreBlendColorClampForR11G11B10_FLOAT"b1"WaDrawTrivialRejectPreemptHang"b1""b0"WaPcSlpcUseBxtGucBinaryVer1219"b1"WaDisableGafsUnitClkGating"b1"WaToEnableHwFixForPushConstHWBug"b1"Wa_220856683"b1"WaBlcOutputHighInverterPWMFreq"b1"Wa32bppWmWithFbc"b1"WaFbcAsynchFlipDisableFbcQueue"b1"WaFbcDisabledForOverlaySprite"b1"WaFbcLimitedTo1MBStolenMemory"b1"WaFbcOnlyForNativeModeOnLFP"b1"WaFbcOnly1to1Ratio"b1"WaFbcDisableDpfdClockGating"b1"WaFbcDisable"b1"WaFbcDisableDpfcClockGating"b1"WaFbcFlickers"b1"WaDisableFbcOnFixedMuxless"b1"WaFbcWaitForVBlankBeforeEnable"b1"WaFbcNukeOn3DBlt"b1"WaFbcExceedCdClockThreshold"b1"WaFbcCdClkFreqTooLow"b1"WaFbcDisableRleCompressionForVTD"b1"WaIpsDisableOnCdClockThreshold"b1"WaFbcRequireStrideBeMultipleOfCompressionRatio"b1"WaFbcDisableOnCompressionRatio2Or4"b1"WaFbcDisableOnNonZeroPlanePosition"b1"WaFbcProgramYTileCbStrideRegister"b1"WaFbcProgramLinTileCbStrideRegister"b1"WaFbcInvalidateCompressedLines"b1"WaFbcTurnOffFbcWatermark"b1"WaFbcHighMemBwCorruptionAvoidance"b1"WaFbcWakeMemOn"b1"WaFbcSkipSegments"b1"Wa_1409120013"b1"WaFbcTurnOffFbcWhenHyperVisorIsUsed"b1"WaFbcNukeOnHostModify"b1"WaFbcPavpDisableDpfcClkGating"b1"WaFixR32G32FloatBorderTextureAddressingMode"b1"WaDisableIPS"b1"WaIpsWaitForPcodeOnDisable"b1"WaIpsDisableOnAsyncFlips"b1"WaPsrExitBlockedOnFbcNuke"b1"WaPsrDisableDpfcClkGating"b1"WaGsvGtFreq200MhzMultiple"b1"WaGsvBringDownFreqInRc6"b1"WaRSDisableOnA300Attack"b1"WaSkipDisplayPowerGating"b1"WaFbcEnableDuringAeroModeOnly"b1"WaFbcDontLimitCfbAllocationTo2K"b1"WaOvlSpriteCxSR"b1"WaDisableHpllOffDuringSr"b1"WaCxSRDisable"b1"WaCxSRUseFixedWmark"b1"WaCxSROnAndOffForVistaCursorSupport"b1"WaCxSRDisableDparbClockGating"b1"WaCxSRDisableHpllPowerDownForMedia"b1"WaCxSRDisableFBCWaterMark"b1"WaCxSRLimitFBCWaterMark"b1"waCxSRLimitFifo"b1"WaCxSRDisableDparbFix"b1"WaDelayFrameStart"b1"WaEmiBurstSizeMitigation"b1"WaCxSRDisableLp2Watermarks"b1"WaCxSRWmLatencyUnitIdentity"b1"WaSyncFlushWaitOnSyncFlushBit"b1"WaPsrUseSwCursor"b1"WaUseSwCursorInCommandMode"b1"WaPsrDisableFbcAndIps"b1"WaPsrForceUseLinkDisableMode"b1"WaRS2RenderRegReadHangBug"b1"WaRsForcewakeWaitTC0"b1"WaRsForcewakeDelayAckPoll"b1"WaRsForcewakeAddDelayForAck"b1"WaDisableMarkerFlow"b1"WaDisableMarkerFlow2"b1"WaRsConsecutiveOptimizedWrite"b1"WaRsUseTimeoutMode"b1"WaGsvAxSteppingRegisters"b1"WaGsvHighRingFreqScalingForUlt"b1"WaRsDontPollForAckOnClearingFWBits"b1"WaRC6PavpDisableDuringKeyExchange"b1"WaGsvLimitCpuTurboInRp0"b1"WaDPSTHistogramErrorTolerance"b1"WaRsDisplayPMReq"b1"WaRsPkgCStateDisplayPMReq"b1"WaRsRCSIdleBlockedInPSMI"b1"WaRsForceSingleThreadFW"b1"WaRsDisableDecoupledMMIO"b1"WaRsClearFWBitsAtFLR"b1"WaSyncSameMMIORegAccess"b1"WaRsDoubleRc6WrlWithCoarsePowerGating"b1"WaRsDisableCoarsePowerGating"b1"WaRsDisableRenderPowerGating"b1"WaFidMismatch"b1"WaDpstDisableDlcdGating"b1"WaIpsEnableOutsideOfVblankRegion"b1"WaIpsEnableOnMediaPlaybackOnly"b1"WaIpsDisableOnPaletteAccess"b1"WaUsePipeAFlipTimestamp"b1"WaTurboEnergyCounterMask"b1"WaRc6Ppgtt"b1"WaLaceIEModeLUT"b1"WaLaceRAMGatedClockForLPDSTAutoIndexing"b1"WaLaceIEWriteDuringPSR"b1"WaDisablePwrmtrEvent"b1"WaDisableDPSTWhenPipeBandCActive"b1"WaSkipWOPCMSetupPavp"b1"WaEnableTiledResourceTranslationTables"b1""b0"WaDisableCpClockGating"b1"WaDisableReorderBuffer"b1"WaDisableL2CacheClockGating"b1"WaLowPriorityGracePeriodDisable"b1"WaMiBatchBuffer"b1"WaBlueCorruption"b1"WaClockGatingDisable"b1"WaDisableNearestTexelRound"b1"WaFBCSetupUseRing"b1"WaFBCSetStopCompOnModify"b1"WaFBCDisablePerAlvRev"b1"WaFBCWaitForVblankOnPlaneState"b1"WaDisableFBCPlanePipeSizeMismatch"b1"WaFlushGWBBeforeReads"b1"WaDisableSnoopOnCacheWriteCyl"b1"WaDisable36BitPhysAddress"b1"WaUpdateOnCacheLineBoundary"b1"WaUpdateBCSOnCacheLineBoundary"b1"WaDisableCSUnitClockGating"b1"WaEnablePhysAddrForMiInstr"b1"Wa_Disable_C0_Fix_For_Req_Perf"b1"WaDisableCrClkThrottlingDuringC2"b1"WaClearRingBufHeadRegAtInit"b1"WaForcePhysAddrForMiStoreDword"b1"WaDisIndStatePointersForSubmit"b1"WaDpst4DIETMultiplicativeMode"b1"WaDisableMediaReset"b1"WaRenderResetOnly"b1"WaDmaBufferPadding"b1"WAGPUResetPCIRead"b1"WaInitStopRenderWatchdogCounter"b1"WaMediaResetMainRingCleanup"b1"WaVcpClkGateDisableForMediaReset"b1"WaDisableVfeClockGating"b1"WaDisableEmUnitClockGating"b1"WaDisableStcUnitClockGating"b1"WaDisableMtmUnitClockGating"b1"WaDisableHizUnitClockGating"b1"WaDisableSamplerL2L1BandwidthPerformance"b1"WaDisableTDSandwichDispatchMode"b1"WaDisableNonLRAReplacementPolicy"b1"WaDisableRCZMUnitClockGating"b1"WaDisableVS0MUnitClockGating"b1"WaDisableSFMUnitClockGating"b1"WaIlkMariUnitOverrun"b1"WaIlkFlushAfterMiSetContext"b1"WaDoNotInhibitDepthCacheFlush"b1"WaPipeControlISCFlushDisable"b1"WaDisableSVSMUnitClockGating"b1"WaDoNotUseSingleThreadGSMode"b1"WaFlushBeforeGSDisabled"b1"WaDisableHiZNonPromoted"b1"WaNoCubeCornerAddressMode"b1"WaIlkEnableDisableSuspendFlush"b1"WaRestrictURBWriteMsgLength"b1"WaDisableConstantCacheDualScattered"b1"WaDisableConstantCache"b1"WaNoPipelinedURBFenceChange"b1"WaDisableStcLraEviction"b1"WaSendPipelinedStateWithPsPushConstants"b1"WaDisableGsDwordScatteredWrites"b1"WaFlushStateCacheOnViewportScissorEnable"b1"WaSendAllDepthState"b1"WaCsStallPriorToDepthState"b1"WaDepthStallAfterAnyPSState"b1"WaSendPipeControlBeforePushConstantUpdate"b1"WaPixelShaderKillPixelHang"b1"WaDepthBiasCsStall"b1"WaValign2For96bppFormats"b1"WaValign2ForR8G8B8UINTFormat"b1"WaFlushBefore3DPrimIfTopologyFilterEnabled"b1"WaDummyRenderForAdderIssueXP"b1"WaB2BPipeControlFlush"b1"WaLimitGsUrbToTop256kb"b1"WaDisablePSDDualDispatchEnable"b1"WaSystemThreadCacheFlushEnabled"b1"WaVSRefCountFullforceMissDisable"b1"WaDSRefCountFullforceMissDisable"b1"WaSampleCChickenBitEnable"b1"WaAvoidPMAStall"b1"WaDisablePixelBackendOptimization"b1"WaSetCacheModeForVLV"b1"WaDisableGunitPFIClkGating"b1"WaGtWakeFifoManagement"b1"WaGsvRC0ResidencyMethod"b1"WaUseMediaScratchRegister"b1"WaPsdDispatchEnable"b1"WaEnableGunitDisplayInterruptMask"b1"WaDividePSInvocationCountBy4"b1"WaSbeConservativeCacheMode"b1"WaCPUPushConstants"b1"WaAvoidPMAStallA0Conditionals"b1"WaUseOnlySIMD8PixelShaderDispatchForMSAA"b1"WaSendLRITwice"b1"WaAvoidStcPMAStall"b1"WaAvoidStcPMAStallShaderFiltering"b1""b0"WaHDCL3Deadlock"b1"WaIommuPendingInvalidationHang"b1"WaIndexBufferBoundsCheck"b1"WaMediaResetBeforeFullReset"b1"WaDisableOverlayDSQualityFix"b1"WaDisableEUInstructionPrefetch"b1"WaSpriteRegisterUpdateViaMMIO"b1"WaAlignMIReportPerfCount"b1"WaDisableASModeReplayFifo"b1"WaEnablePAVPLiteByPAVPCOverwrite"b1"WaPAVPReadNonExistentDisplayRegister"b1"WaPAVPPreventUnsolicitedAttackDetection"b1"WaPavpClearAppIdRegisterDueToError"b1"WaEnableSpriteBUpdateForUnderflowFix"b1"WAWakeVCRDuringCSProtectionOnAndOffReq"b1"WADisplayTriggerAESKeyExpansion"b1"WaDisableSpriteDestColorKey"b1"WaDisableD3D9OverlayScaling"b1"WaAlignBltUpdateGttCmdHeader"b1"WaMediaResetSpecialSequence"b1"WaWakeUp3DForRs2"b1"WaDisplayFlipAWaitAFlipBWaitB"b1"WaInsertFlushBetween3DOverlappingBlts"b1"WaDisableRc6OnWaitForEvent"b1"WaEnableAllByteWritesForLRI"b1"WaAlwaysClearIndirectStatePointersDisable"b1"WaLoadDummyCB2"b1"WaEnableLRIPostedOverrideBit"b1"WaL3RowRedundancyUnavailable"b1"WaL3ErrorRegistersInHwContext"b1"WaAdditionalMiUserIntCmdNeeded"b1"WaPSMIHandlerSemaphore"b1"WaTerminatePAVPSessionsOnSoCS0ixEntry"b1"WaInjectFlushInB2BFastCopyBlts"b1"WaAllowAsyncMMIOFlips"b1"WaDisableCtxRestoreArbitration"b1"WaDisableWaBBUse"b1"WaDisableOcaLogging"b1"WaForceL3LlcCoherencyInDescriptor"b1"WaPipeControlUpperDwordCorruption"b1"WaUseGfxModeFor3DPreemptionGranularity"b1"WaUsePseudoL3AddressingScheme"b1"WaAllowUmdToEnableL3CycleThruZTLB"b1"WaAllowUmdToModifySamplerMode"b1"WaAllowUMDToModifyHDCChicken1"b1"WaAllowUMDToModifyHalfSliceChicken2"b1"WaAllowUMDToModifyHalfSliceChicken7"b1"WaEnableStateCacheRedirectToCS"b1"WaAllowUMDToModify3DPrimitiveExtParam"b1"WaBindlessSamplerStateBoundsCheckingDefeature"b1"WaDisableGatherAtSetShader"b1"WaDisableGatherAtSetShaderCommonSlice"b1"WaAvoidBackToBackIdAndCurbeCommandsViaPipeControl"b1"FtrEnableFastAnisoL1BankingFix"b1"WaDisableRc6Wabb"b1"WaDisableBlitterFbcTracking"b1"WaDisableI2mCycleOnWRPort"b1"WaThrottleEUPerfToAvoidTDBackPressure"b1"WaDisableEnhancedSBEVertexCaching"b1"WaToggleSubsliceEnableBitsToClearCam"b1"WaDisableReplayBufferBankArbitrationOptimization"b1"WaPerDmaStallRcsForPocsCompletion"b1"WaPerDmaStallPocsForRcsCompletion"b1"WaSarbUnitClockGatingDisable"b1"Wa_1604370585"b1"WaAllowUMDToControlCoherency"b1"WaWatchDogTimerEnabledByUMD"b1"Wa_1604366864"b1"Wa_1405779004"b1"Wa_220166154"b1"WaDisCtxReload"b1"WaProgramMgsrForL3BankSpecificMmioReads"b1"Wa_1406463099"b1"WaSkip16thBindingTableIndices"b1"WaForceRenderingEnabled"b1"WaEnableFFSyncWithOutAllocate"b1"WaDisableDiscardAdjacency"b1"WaDePipelineReadFlushes"b1"WaDisableBindingTableSamplerCountPrefetch"b1"WaIncorrectSampleInfoSampleCount"b1"WaIncorrectSampleInfoPaletteIndex"b1"WaCubesAreNot2DArray"b1"WaFlushOnMaxNumberClipperThreadsChange"b1"WaEnableForceWakeForRc6WaBb"b1"WaDuplicateMiDisplayFlip"b1"WaDisablePreservingDenormsInPixelBackend"b1"WaSampleLPerformance"b1"WaWGFVertexBufferMaxIndex"b1"WaNullVertexBufferWhenZeroSize"b1"WaFlushBetweenBindingTablePointers"b1"WaHizCorruptionRenderArbWriteMaskDisable"b1"WaDisableFastClearFor16bpp"b1"WaSetNoOverlapBltCaps"b1"WaDisable128bppCopyBlt"b1"WaForceWindowerMinThreadsTo6"b1"WaUsePostSyncOpWithROCacheFlushPipeControl"b1"WaDisableRHWOOptimization"b1"WaLimitMaxGSThreads"b1"WaToggleDepthStallOnDepthWrite"b1"WaDisableVertexShaderPushConstants"b1"WaDisablePixelShaderPushConstants"b1"WaDropZEvictions"b1"WaLimitEusTo5ThreadsWhenSystemThreadPresent"b1"WaDisableRCZWatermark"b1"WaDisableHizNoDepthTestWrite"b1"WaDisableVfFix"b1"WaTlbInvalidateStoreDataAfter"b1"WaTlbInvalidateStoreDataBefore"b1"WaDisableAsyncFlipPerfMode"b1"WaEnableUrbDataShuffleMode"b1"WaDisableBlbUnitClkGating"b1"WaLimitAllowedPsThreadDependencies"b1"WaSurfaceStateBaseDwordAlignment"b1"WaVcsBcsQwordWriteCacheLineAlignment"b1"WaPipeControlBeforeWmMaxThreadCountChange"b1"WaNopWithIdWriteAfterLastFlush"b1"WaDisableDisplayFetchStrideStretching"b1"WaDapOneStateCacheLookUp"b1"WaChickenReadModifyWrite"b1"WaExtendedStateSaveRestoreAlwaysEnable"b1"WaDisableVFUnitClockGating"b1"WaDisableSOUnitClockGating"b1"WaDisableSFUnitClockGating"b1"WaDisableRCCUnitClockGating"b1"WaDisableSCUnitClockGating"b1"WaDisableIZUnitClockGating"b1"WaDisableRCPBUnitClockGating"b1"WaUseBlitterForPresent"b1"WaMbcDriverBootEnable"b1"WaReEnableInterrupts"b1"WaOverlaySynchViaVblank"b1"WaSendPipeControlBeforeNonPipelinedState"b1"WaSetCsStallPipeControlBeforeNonPipelinedState"b1"WaGTEnableMIFlush"b1"WaIdleBcsBeforeUpdateTail"b1"WaClearRenderResponseMasks"b1"WaGTSyncRegister"b1"WaDummyPipelinedStateBeforeIspDisable"b1"WaDisableCacheabilityControl"b1"WaSlowFenceIdPropagation"b1"WaHardcodeMediaResetTimerClkFreq"b1"WaEnableContinueAfterPageFault"b1"WaTileWalkYIsInvalidWhenNotTiled"b1"WaSampleinfoForUnboundTextures"b1"WaMSAABandwidthOptimization"b1"WaDisableSampleLPerfFix"b1"WaDisableDopClockGating"b1"WaDisableRowChickenDopClockGating"b1"WaDisableFfDopClockGating"b1"WaDisableCSUnitLevelClockGating"b1"WaEnableFlushTlbInvalidationMode"b1"WaBCSVCSTlbInvalidationMode"b1"WaStripsFansDisableFastClipPerformanceFix"b1"WaDisableVcsIdleWhileWritingTp"b1"WaDisableEuUnitClockGatingForOA"b1"WaVerticalAlignment4Power2"b1"WaCSStallBefore3DStateGSEnableToggle"b1"WaDisableVDSUnitClockGating"b1"WaRevertDopClockGateFix2"b1"WaRevertAsynchFlushFix"b1"WaDisableTDLUnitClockGating"b1"WaFlushPipelineBeforeStreamOutState"b1"WaForceAllSOLDecls1Dword"b1"WaSendAllSOLDecls"b1"WaPostSyncOpBeforeVSState"b1"WaEnableEwaLodOnlyForAniso"b1"WaDisableEarlyCull"b1"WaFlushAfterCubeTexCordClamp"b1"WaRSPushConstantCoherencyBug"b1"WaRSStoreDataImmDeadlock"b1"WaDisablePerfMonGathering"b1"WaReportPerfCountUseGlobalContextID"b1"WaForcePcBbFullCfgRestore"b1"WaDisableNonPresentRenderTargetChannels"b1"WaFixRenderSyncFlush"b1"WaSetupGtModeTdRowDispatch"b1"WaPutSRMBetweenBackToBackLRIForDisplayReg"b1"WaGSNoDualModeWhenPrimId"b1"WaBarrierGrfReturnOffset"b1"WaPreservePayloadR0"b1"WaWaitForRingIdleIndicatorBeforeSyncFlush"b1"WaIgnoreRingIdleIndicator"b1"WaDisableVertexFifo"b1"WaSMLimitPresentDmaBufferSize"b1"WaForTogglingDopClkGatingBit"b1"WaSetIspCounterToNonZeroBeforeCsRingEnable"b1"WaDisableL3Bank2xClockGate"b1"WaInsertNoopAfterMiWaitForEvent"b1"WaDisableEUInstructionShootdown"b1"WaProgramMiArbOnOffAroundMiSetContext"b1"WaCatErrorRejectionIssue"b1"WaDisableBackToBackFlipFix"b1"WaDisplayPitchPowerOf2"b1"WaApplyL3ControlAndL3ChickenMode"b1"WaSendDummy3dPrimitveAfterSetContext"b1"WaDisableL3CacheAging"b1"WaDivideLLCHitsCounterBy16"b1"WaSaveVscRegisters"b1"WaDisableRCZUnitClockGating"b1"WaSerializeKmdDisplayAccess"b1"WaIssueContextSwitchBeforePreempt"b1"WaDisableVfePreemptionFix"b1"WaDisableRHWOOptimizationForRenderHang"b1"WaIVBInstrumentedVLV"b1"WaDisableDAPRHSClockGating"b1"WaDisableMidThreadPreempt"b1"WaDisableObjectLevelPreempt"b1"WaDisablePreemptionForVgt"b1"WaPostSyncOpBefore3DSTATEGS"b1"WaCSRUncachable"b1"WaFlushBefore3DSTATEGS"b1"WaSwitchSolVfFArbitrationPriority"b1"WaBBSNonPrivilegedBit"b1"WaAlternateSigKeys"b1"WaUseNoopClearBuffer"b1"WaDisableCCCheckIn2DPresentPath"b1"WaForceToNonPrivFifthRegisterNonFunctional"b1"WaDisableSamplerPowerBypassForSOPingPong"b1"WaLimitSizeOfSDEPolyFifo"b1"WaDisableSamplerPowerBypass"b1"WaDisableBcCentroidPerformanceOptimization"b1"WaInsertNOPViaChickenBit"b1"WaBlockMsgChannelDuringGfxReset"b1"WaForcePreemptWaitForIdleOnNonRcsEngines"b1"WaIncreaseTagClockTimer"b1"WaLRIToDEUnsupported"b1"WaDisableThreadStallDopClockGating"b1"WaDisableInstructionShootdown"b1"WaDisablePartialInstShootdown"b1"WaDisableGpGpuPreemptOnGt1"b1"WaControlPrimaryTLBUtilization"b1"WaDisableLiteRestore"b1"WaHdcDisableFetchWhenMasked"b1"WaSetVfGuardbandPreemptionVertexCount"b1"WaDisableTdsClockGating"b1"WaEnableVMEReferenceWindowCheck"b1"WaDisableContextRestoreSubsliceAck"b1"WaDisableCoherency"b1"WaEnableCoherencyHWFixes"b1"WaForceEnableNonCoherent"b1"WaForceSyncFlipWithVisibilityOff"b1"WaDisableGamClockGating"b1"WaDisDdbClkWhileProgVisibilityOn"b1""b0"DisableClockGatingForGucClocks"b1"WaProgramMgsrForCorrectSliceSpecificMmioReads"b1"WaEngineResetAfterMidThreadPreemption"b1"WaModifyVFEStateAfterGPGPUPreemption"b1"WaEnableuKernelHeaderValidFix"b1"WaEnableGoMsgToGAMDuringCPD"b1"WaEnableGoMsgAckDuringCPD"b1"WaGuCInitSramToZeroes"b1"WaEnableGuCBootHashCheckNotSet"b1"WaDisableGuCClockGating"b1"WaGuCForceFenceByTlbInvalidateReg"b1"WaGuCCopyHuCKernelHashToSramVar"b1"WaGuCDummyWriteBeforeFenceCycle"b1"WaGuCDisableSRAMRestoreDisable"b1""b0"WaCursor16K"b1"WaGWBFlushOnFenceChange"b1"WaGWBFlushOnGTTUpdateEvenViaGTTADDR"b1"Wa8kAlignforAsyncFlip"b1"Wa29BitDisplayAddrLimit"b1"WaForce1MBGTTSize"b1"WaIncreaseFixedSegSize"b1"WaVistaTempResourceWA"b1"WaAlignContextImage"b1"WaForceGlobalGTT"b1"WaReportPerfCountForceGlobalGTT"b1"WaOaAddressTranslation"b1"Wa2RowVerticalAlignment"b1"WaEnableRingHostMapping"b1"WaMfx2ndLevelBatchRingSizeAlign"b1"WaDisablePhysAddrBelow1MB"b1"WaMediaResetBeforePAVPCWrite"b1"WaPpgttAliasGlobalGttSpace"b1"WaClearFenceRegistersAtDriverInit"b1"WaPcmBase1MBGranularity"b1"WaRestrictPitch128KB"b1"WaAvoidLLC"b1"WaAvoidL3"b1"Wa16TileFencesOnly"b1"WaCacheHizBufferState"b1"WaL3ParitySupportDisable"b1"WaL3ParityInterruptUnmask"b1"WaEmulationSmartCacheFlush"b1"Wa32bitGeneralStateOffset"b1"Wa32bitInstructionBaseOffset"b1"WaLateL3ErrorInterrupts"b1"WaOAStatus2MemSelect"b1"Wa16MBOABufferAlignment"b1"WaL3ErrorHwHanging"b1"WaIommuUncoreUnavailable"b1"WaIommuCCInvalidationHang"b1"WaTranslationTableUnavailable"b1"WaExtIotlbInvHang"b1"WaL3IACoherencyRequiresIoMmu"b1"WaDisableIommuTEBit"b1"WaNoMinimizedTrivialSurfacePadding"b1"WaNoBufferSamplerPadding"b1"WaReusePteL3BitforSecurity"b1"WaDisableWTCaching"b1"WaSecureSegmentInPpgtt"b1"WaSetDVMSizeToStolenMemorySize"b1"WaAllPasidInvHang"b1"WaSurfaceStatePlanarYOffsetAlignBy2"b1"WaGttCachingOffByDefault"b1"WaEnableOnlyGpgpuCommandLevelPreemption"b1"WaCompressedResourceSamplerPbeMediaNewHashMode"b1"WaCompressedResourceDisplayNewHashMode"b1"WaCompressedResourceDisplayOldHashMode"b1"WaInPlaceDecompressionHang"b1"Wa_1207131307"b1"WaTouchAllSvmMemory"b1"WaIOBAddressMustBeValidInHwContext"b1"WaDisableKillLogic"b1"WaFlushTlbAfterCpuGgttWrites"b1"WaMsaa8xTileYDepthPitchAlignment"b1"WaDisableIommuAccessedDirtyBit"b1"WaDisableNullPageAsDummy"b1"Wa64kbMappingAt2mbGranularity"b1"WaUseVAlign16OnTileXYBpp816"b1"WaDisableRFOSelfSnoop"b1"WaDisableDynamicCreditSharing"b1"WaNoMocsEllcOnly"b1"WaGttPat0"b1"WaGttPat0WB"b1"WaGttPat0GttWbOverOsIommuEllcOnly"b1"WaAddDummyPageForDisplayPrefetch"b1"WaDisableSingletonEscape"b1""b0"WaRestore3DBufVarMpeg"b1"WaNo2ndLevelBatchBuffer"b1"WaForceAllocationToAperture"b1"WaDisableSuppressReconPicForNonRefPic"b1"WaAddMediaStateFlushCmd"b1"Wa8BitFrameIn10BitHevc"b1"WaVC1UnequalFieldHeights"b1"WaDisableLockForTranscodePerf"b1"WaInsertAVCFrameForFormatSwitchToJPEG"b1"WaDisableJPEGHSWNewFeatures"b1"WaJPEGHeightAlignYUV422H2YToNV12"b1"WaVC1DecodingMaxResolution"b1"WaParseVC1PicHeaderInSlice"b1"WaParseVC1FirstFieldPictureHeader"b1"WaParseVC1BPictureHeader"b1"WaAddVC1StuffingBytesForSPMP"b1"WaLinearMediaBlockAccess64BytePitchAlign"b1"WaLLCCachingUnsupported"b1"WaDisableMFXCryptoCopy"b1"WaDisableNonStallingScoreboard"b1"WaDisableNonStallingScoreboardBasedOnNumSlices"b1"WaResetVLineStrideInRenderCacheAfterMedia"b1"WaDisableMFX48bitAddressing"b1"WaUseVP8DecodePrivateInputBuffer"b1"WaDummyDMVBufferForMVCInterviewPred"b1"WaVeboxSliceEnable"b1"WaIs64BInstrEnabled"b1"WaIgnoreCSXRStateForWMProgramming"b1"WaDisableDSHEncryptionForWiDi"b1"WaSwWOPCMSetup"b1"WaProgramAppIDFor2VDBox"b1"WaAssumeSubblockPresent"b1"WaEnableDscale"b1"WaDisableGroupIDLoopSelect"b1"WaDisableHuCBasedDRM"b1"WaNeedHeightAlignmentForTiledYCaptureSurface"b1"WaLinearCaptureSurface"b1"WaSuperSliceHeaderPacking"b1""b0"WaProgramDpll"b1"WaADD2DetectBit"b1"WaTVDetect"b1"WaEnableSCWBPPeriodicFlush"b1"WaExtModeFSDOSBlankScreen"b1"WaTVEncoderDisable"b1"WaWaitForVBlankAfterTVDisableOREnable"b1"WaDisableCenteringDuringVGADisable"b1"WaDisableDynamicNormalWaterMark"b1"WaClosedCaptionHotplug"b1"WaSetCR17regAfterS3Resume"b1"WaDisableHPLLShutdown"b1"WaWaitForVSyncAfterPortEnable"b1"WaPF2ForDisplayPort"b1"WaDPHDMISupriousHpd"b1"WaEnablePFinMultiPlaneMode"b1"WaDPHDMIHpdEnable"b1"WaTVFullScreenHotUnplug"b1"WaRandomAnGeneration"b1"WaUse32BppForSRWM"b1"WaHDCPDoubleRead"b1"Wa9DotDisableinVGA"b1"WaHPDVrefValue"b1"WaDelayAfterSetDisplayStart"b1"WaEnablePF3ForInterlaced"b1"WaTurnDPOffAfterCPUPipe"b1"WaDisableESFVPwhenFBCisON"b1"WaClkGatingForEmbDPPortD"b1"WaUpdateFBCasPlaneStatusChanges"b1"WaWaitForVBBeforeEDPLLON"b1"WaEnablebyPassModePllForMIPI"b1"WaMipiDispShiftIssue"b1"WaMIPIDualLinkPixelOverlapCount"b1"WaEnableTxrequest_0"b1"WaMipiDPOUnitClkGateEnable"b1"WaAudioInactiveReset"b1"WaConvertorToPinMapping"b1"WaResetChickenBitForAutoLinkTrain"b1"WaPortWriteforAudioControllerinBIOS"b1"WaCheckforAudioPowerStateRegister"b1"WaCRCDisabledForMBO"b1"WaPsrSfuMaskSprite"b1"WaIsAudioControllerinLPSPWell"b1"WaForBlackFlashInMBOMode"b1"WaDisablePrimaryFlipsForMBO"b1"WaDisableLSPCONAuxTransactionInLSMode"b1"WaDoubleCursorLP3Latency"b1"WaEnableHDMI8bpcBefore12bpc"b1"WaFrameStartDelayWaForSDRRS"b1"WaHDCPDisable"b1"WaClearPSRReset"b1"WaS3DSoftwareMode"b1"WaDisableBwgTlbClockGating"b1"WaFdiRxMiscProgramming"b1"WaMPhyProgramming"b1"WaDisableVLVClockGating_VBIIssue"b1"WaOGLCubemapWrapModes"b1"WaHSWBorderColorCalculation"b1"WaIntegerTextureSamplingEmulation"b1"WaDisableTileWInRcc"b1"WaFastClearRegistersInPrivilegedList"b1"WaSpriteYUVOffset"b1"WaEnableVBlankForOnlyActivePipe"b1"WaEDPModeSetSequenceChange"b1"WaPartitionLevelClockGatingDisable"b1"WaVLVDPAudioEnable"b1"WaVLVPMCiCLK5WriteEnable"b1"WaClearArfDependenciesBeforeEot"b1"WaDisableMADMMacros"b1"WaPMICRegisterReadWrite"b1"WaDisable1DDepthStencil"b1"WaZeroOneClearValues"b1"WaZeroOneClearValuesAtSampler"b1"WaZeroOneClearValuesMSAA"b1"WaDisableCCSClearsIfRtCompressionEnabledInGT3"b1"WaDisableLosslessCompressionForSampleL"b1"WaHizAndClearedResourcesBoundToSamplerAtSameTime"b1"WaHizAndCompressedAtSamplerAtSameTime"b1"WaDisableSamplerL2BypassForTextureCompressedFormats"b1"WaSamplerTexCoordModeMirror"b1"WaDCFlushOnCacheInvalidate"b1"WaPCFlushBeforeRTCacheFlush"b1"WaResendURBWhenGSorHSGetsEnabled"b1"WaAuxRetryOnUnknownError"b1"WaAsyncFlipPow2Pitch"b1"WaDoubleFastClearWidthAlignment"b1"WaNoMMIOWhenPGOff"b1"WaRsNullConstantBuffer"b1"WaUseNonPrivRegisterForObjectLevelPreemption"b1"WaDisableObjectLevelPreemptionSequentialMode"b1"WaDisableObjectLevelPreemptionForInstancedDraw"b1"WaDisableObjectLevelPreemptionForDraw"b1"WaDisableObjectLevelPreemptionForGSLineStripAdj"b1"WaMaskRegWriteinPSR2AndPSR2Playback"b1"WaPsrDPRSUnmaskVBlankInSRD"b1"WaLimitSqIdiCounterToEleven"b1"WaC6DisallowByGfxPause"b1"WaDisableMinuteIaClockGating"b1"WaDisableRepcolMessages"b1"WaPsrDPAMaskVBlankInSRD"b1"WaSendsSrc1SizeLimitWhenEOT"b1"WaDisableMixedModeLog"b1"WaDisableMixedModePow"b1"WaDisableMixedModeFdiv"b1"WaResetN0BeforeGatewayMessage"b1"WaFloatMixedModeSelNotAllowedWithPackedDestination"b1"WaDisableDSPushConstantsInFusedDownModeWithOnlyTwoSubslices"b1"WaDisableVSPushConstantsInFusedDownModeWithOnlyTwoSubslices"b1"WaDisableDgMirrorFixInHalfSliceChicken5"b1"WaSetDisablePixMaskCammingAndRhwoInCommonSliceChicken"b1"WaSetMDRBunitClckGatingDisable"b1"WaSetGAPSunitClckGateDisable"b1"WaDisableAutostripInFFMode"b1"WaDisableNativeDWxDWMultiplication"b1"WADisableWriteCommitForPageFault"b1"WaDisableNullDepthBuffer"b1"WaSkipInvalidSubmitsFromOS"b1"WAGPGPUMidThreadPreemption"b1"WaEnableHGAsyncFlipLinearToTileConvert"b1"WaDisableGPGPUSlmPerfFix"b1"WaMIPICControlRegAndTERegRead"b1"WaMIPIDSIRegRead"b1"WaCompressedResourceRequiresConstVA21"b1"WaCsStallBeforeNonZeroInstanceCount"b1"WaRCFlushEvery16RTVOnBTPUpdate"b1"WaPipeControlBeforeVFCacheInvalidationEnable"b1"WaDisregardPlatformChecks"b1"WAMMCDUseSlice0Subslice0"b1"WAMMCDDisableStallBitInPipeControl"b1"WaWmMemoryReadLatency"b1"WaForceGrfInitializationAtBoot"b1"WaIntegerDivisionSourceModifierNotSupported"b1"WaMIPIPhaseDelay"b1"WaCSCDisable"b1"WaDisableObjectLevelPreemtionForVertexCount"b1"WaPlaneCxTilingFailure"b1"WaRealignCursorC"b1"WaSSCClockOverride"b1"WaCCKClkSkuIncorrect"b1"WaPixelRepeatModeFixForC0"b1"WaHPDPeriodIncorrect"b1"WaAllocateSLML3CacheCtrlOverride"b1"WaDisableObjectLevelPreemtionForInstanceId"b1"WaDisableObjectLevelPreemptionForLineLoop"b1"WaDisableObjectLevelPreemptionForTrifanOrPolygon"b1"WaForceDX10BorderColorSampleC"b1"WaForceDX10BorderColorFor64BPTTextures"b1""b0"WaHuCStreamOutOffsetIsStreamInOffsetForPAVP"b1"WaHucStreamoutEnable"b1"WaHucStreamoutOnlyDisable"b1"WaZeroHuCImemDmemAttributes"b1"WaDisableObjectLevelPreemptionForQuadStrip"b1"WaDisableObjectLevelPreemptionForLineStripAdjLineStripContPolygon"b1"WaDisable3DPreemptionDuringUAVDrawCall"b1"WaDisableRCWithAsyncFlip"b1"WaDisableHBR2"b1"WaEnableRCNV12"b1"WaEnableChickenDCPR"b1"WaEnableBandWidthLimitation"b1"WaKeepAllPGsActive"b1"WaKeepPG1ActiveDueToDMCIssue"b1"WaDisableRCWithS3D"b1"WaProgramL3SqcReg1Default"b1"WaSetHdcUnitClockGatingDisableInUcgctl6"b1"WaDisableFtrSubSliceIzHashing"b1"WaDisableDither"b1"WaSPTMmioAccessSbi"b1"WaSPTMmioReadFailure"b1"WaDisablePlaneGamma"b1"WaVfPostSyncWrite"b1"WaIdleLiteRestore"b1"WaEnableYV12BugFixInHalfSliceChicken7"b1"WaDisableSFCSrcCrop"b1"WaSFC270DegreeRotation"b1"WaDummyReference"b1"WaClearCcsVe"b1"WaVeboxInputHeight16Aligned"b1"WaDisablePowerCompilerClockGating"b1"WaPreventSoftResetHangUsingGamtArbReg"b1"WaDisableDC5DC6"b1"WaIgnoreDDIAStrap"b1"WaRsRestoreWithPerCtxtBb"b1"WaRSFlushRequiredBefore3DPrimitivePreemption"b1"WaDisableHuCAuthentication"b1"WaHuCNoStreamObject"b1"WaHucBitstreamSizeLimitationEnable"b1"WaModeSwitchDummyFrame"b1"WaAddDelayInVDEncDynamicSlice"b1"WaReadVDEncOverflowStatus"b1"WaSklLpt"b1"WaDisablePreemptionDuringPavp"b1"WaUnitLevelClockGatingDisableGMBUS_PCH"b1"WaUnitLevelClockGatingDisableGMBUS_SOC"b1"WaEnableChickenBits_Hypervisor"b1"WaS3DCurrentFieldLeft"b1"WaEnableForceRestoreInCtxtDescForVCS"b1"WaForceNullSurfaceTileY"b1"WaBindlessSurfaceStateModifyEnable"b1"WaPreventPavpHeavyModeContextCorruption"b1"WaDisablePreemptionForWatchdogTimer"b1"WaDisableEUChangeForSs0DisableDieRecovery"b1"WaDisableSlicePowerGating"b1"WaCur180BufAddressCalcForPipeA"b1"WaCHVBxMPOHWSupport"b1"WaCHVKxPlaneScalarSupport"b1"WaCHVMPO"b1"WaCHVDisableScalar"b1"WaDisableChickenBitTSGBarrierAckForFFSliceCS"b1"WaBindlessHeapTestSupport"b1"WaDisableCLVertexCache"b1"WaSendSEnableIndirectMsgDesc"b1"WaStructuredBufferAsRawBufferOverride"b1"WaConservativeRasterization"b1"WaMSFAfterWalkerWithoutSLMorBarriers"b1"WaDisableRendCompFeature"b1"WaDisableNonLinearGammaCheckWin7"b1"WaBarrierPerformanceFixDisable"b1"WaForceContextSaveRestoreNonCoherent"b1"WaEnableGapsTsvCreditFix"b1"WaDisableSkipCaching"b1"WaLosslessCompressionSurfaceStride"b1"WaFbcLinearSurfaceStride"b1"WaFbcPsrUpdateOnCpuHostModifyWrite"b1"WaDisableDPFCGatingForFrontBufModifySignal"b1"WaLimit64BppScenarios"b1"Wa4kAlignUVOffsetNV12LinearSurface"b1"WaDisableIPC"b1"WaEnableIPCMemoryConfigWA"b1"WaIncreaseLatencyIPCEnabled"b1"WaDisableTWM"b1"WaProgramHalfLineTimeForIPC"b1"WaWatermarkLinesBlocks"b1"WaSamplerResponseLengthMustBeGreaterThan1"b1"WaMixModeSelInstDstNotPacked"b1"WaDisablePooledEuLoadBalancingFix"b1"WaDisablePartialResolveInVc"b1"WaDisablePreemptionWithCoherency"b1"WaReadVcrDebugRegister"b1"WaDisableHDCInvalidation"b1"WaSplitPipeControlForTlbInvalidate"b1"WaDisableSbeCacheDispatchPortSharing"b1"WaWGBoxAndWDtranscoderEnable"b1"WaEnableLbsSlaRetryTimerDecrement"b1"WaCcsTlbPrefetchDisable"b1"WaDisableTrickleFeedForNV12"b1"WaEnableSoftwarePCDDelay"b1"WaDisablePWMClockGating"b1"WaSouthDisplayDisablePWMCGEGating"b1"WaNorthDisplayDisablePWMCGEGating"b1"WaDisableSTUnitPowerOptimization"b1"WaDisablePixelMaskBasedCammingInRcpbe"b1"WaMtpRenderPowerGatingBug"b1"WaDisablePUnitMailboxMMIODisable"b1"WaSetClckGatingDisableMedia"b1"WaSetSDEunitClckGatingDisable"b1"WaSetHDCunitClckGatingDisable"b1"WaStoreMultiplePTEenable"b1"WaEnableHostToGucInterrupt"b1"WaReInitRingContextLriPostedWrite"b1"WaEnableDefaultEUCount"b1"WaCheckEU10Disabled"b1"WaC0AstcCorruptionForOddCompressedBlockSizeX"b1"WaRCCByteSharingDisableForHSWGT3"b1"WaAstcCorruptionForOddCompressedBlockSizeX"b1"WaUseYCordforPSR2"b1"WaDisableDeepLoopsUnrolling"b1"WaEnableDMCForNV12MPO"b1"WaDups1GatingDisableClockGatingForMPO"b1"WaDisableScalarClockGating"b1"WaFirstSyncFlipAfterMPOExit"b1"WaDisableSendsPreemption"b1"WaEnableSamplerGPGPUPreemptionSupport"b1"WaEnableChromaTrellisQuantization"b1"WaMIPIChangesFromBStep"b1"WaDisableMipiDsrWithExtPhyON"b1"WaDisplayYtiling"b1"WaDDdiHPDSwapUntilBStep"b1"WaOCLEnableSLMSizeGWLWA1"b1"WaOCLEnableSLMSizeGWLWA2"b1"WaGlobalDepthConstantScaleUp"b1"WaSetDCFlushOnReadOnlyInvalidate"b1"WaDisableDC5InPavpActivePeriod"b1"WaRasterisationOfDegenerateTriangles"b1"WaAvoidURBAllocationSizeMultipleOf3"b1"WaMidBatchPreemption"b1"WaChickenBitsMidBatchPreemption"b1"WaForceWakeRenderDuringMmioTLBInvalidate"b1"WaAudioSetEPSS"b1"WaAllowUmdWriteTRTTRootTable"b1"WaDualMapUntil3DOnlyTRTT"b1"WaAuxTable16KGranular"b1"WaAuxTable64KGranular"b1"WaGucSizeUsedWhenValidatingHucCopy"b1"WaGucDisable2ElementSubmission"b1"WaDisable4KPushConstant"b1"WaClearTdlStateAckDirtyBits"b1"WaSendDummyGPGPUWalkerBeforeHSWithBarrier"b1"WaVFEStateAfterPipeControlwithMediaStateClear"b1"WaSendDummyConstantsForPS"b1"WaUseAuxSurfaceMode"b1"WaHwManagedClearConvertDepthFormat"b1"WaHwManagedClearResolveDepth"b1"WaDisableHSEightPatchIfInputControlGeq29"b1"WaRsGatherPoolEnable"b1"Wa_1207137018"b1"WaDisableSamplerRoundingDisableFix"b1"WaForGAMHang"b1"WaGAMWrrbClkGateDisable"b1"WaBlockBLTSubmissionFromUMD"b1"WaAspen7ResidualContextCleanup"b1"WaMediaPoolStateCmdInWABB"b1"WaPlanePosPlusWidthLessThanPipeHorSize"b1"WaPSR2MultipleRegionUpdateCorruption"b1"WaEnablePSRExitOn3DLutUpdate"b1"WaDisableCursorWith1LineInInterlacedMode"b1"WaEnableAccessToDisplayIO"b1"WaHDMIRestrict12BpcRgbYuv444Modes"b1"WaEnableBitBashingFor4BlockEDID"b1"WaVRRDisableBackToBackMasterFlipHWSupport"b1"WaVRRSynchronizeSlaveAndMasterFlips"b1"WaWaitOnLiveVRRStatusBeforeSendingMasterFlip"b1"WaGTCLockAcquisitionDelay"b1"WaHDCP2StatusUpdateToAudio"b1"WaCDClkPLLLockCorrection"b1"WaRCWaterMarkCalculation"b1"WaRecomputeMGPHYRCOMP"b1"WaPipeControlBefore3DStateSamplePattern"b1"WaForceShaderChannelSelects"b1"WaRCCCacheMissFix"b1"WaTlbAllocationForAvcVdenc"b1"WaConextSwitchWithConcurrentTLBInvalidate"b1"WaDisableDOPRenderClkGatingAroundSubmit"b1"WaProgramL3SqcReg1DefaultForPerf"b1"WaInsertDummyPushConstPs"b1"WaClearTDRRegBeforeEOTForNonPS"b1"WaReducedGMBusReadRetryCount"b1"WaEncryptedEdramOnlyPartials"b1"WaDisableEdramForDisplayRT"b1"WaLimit128BMediaCompr"b1"WaUntypedBufferCompression"b1"WaDisablePreemptForMediaWalkerWithGroups"b1"WaAllocateExtraVBPageForGpuMmuPageFaults"b1"WaSamplerCacheFlushBetweenRedescribedSurfaceReads"b1"WaRetrialOfKsvReadlistHDCPCompliance"b1"WaKBLVECSSemaphoreWaitPoll"b1"WaClearHIZ_WM_CHICKEN3"b1"WaNV12YfTileHWCursorUnderrun"b1"WaDDIIOTimeout"b1"WaDSIRcompFailure"b1"WaAlwaysEnableAlphaMode"b1"Wa_1405595945"b1"WaAddSourceAndDestinationPixelBypassForPlaneAlphaBlending"b1"WaEnableVoidExtentBlockPatchingforASTCLDRTextures"b1"WaDisableKmPresentForRtlSim"b1"WaRtlSimulation"b1"WaDisablePagingFill"b1"WaModifyGamTlbPartitioning"b1"Wa_1405543622"b1"Wa_1604223664"b1"Wa_1405733216"b1"Wa_2006611047"b1"Wa_1405766107"b1"WaForwardProgressSoftReset"b1"WaPAVPEncryptionOffAtContextRestore"b1"WaNoSimd16TernarySrc0Imm"b1"WaSSEUPowerGatingControlByUMD"b1"WaDPFRGatingDisableWhenScalarEnabled"b1"WaEnable32PlaneMode"b1"WaMaskGuCRMRForFlipDone"b1"WaArbitraryNumMbsInSlice"b1"WaInterlacedmodeReqPlaneHeightMinTwoScanlines"b1"WaPruneModesHavingHfrontPorchBetween122To130"b1"WaMPOReqMinPlaneLeftFourBelowHActive"b1"Wa_1406240351"b1"WaMpoNv12Rot270ReqPlaneHeightMultipleOf4"b1"WaOsEnableNv12ForOddWindowSizeMediaPlayBack"b1"WaOsDoNotReportYUVModeIfRGBModeIsSupported"b1"WaOsRecommendAllTargetModesAsMonitorModes"b1"WaOSReportVotEdpAsVotInternal"b1"WaPlaneSizeAlignmentForXPanningOr180Rotation"b1"WaSkipPortRegisterAccess"b1"WADisableGTPAndSetISPDisable"b1"Wa_220160979"b1"Wa_220160786"b1"WaSetPerfSuperQueueFullLimit"b1"Wa_1406306137"b1"Wa_1604420678"b1"WaDisableMultiChannelAudioForDP"b1"Wa_1406817180"b1"Wa_220579888"b1"Wa_1406252905"b1"Wa_2006665173"b1"WaDisableDcStatesWhenPSR_3DLUTEnabled"b1"WaHardHangonHotPlug"b1"WaForIcompVarations"b1"WaDisable10BpcHDMIForYUV420WithHBlankMod8Reminder2"b1"WaDisable10BpcHDMIFor4XPixelRepeatModes"b1"WaCheckCrossComponentPredictionEnabledFlag"b1"WaCSStallBefore3DSamplePattern"b1"WaInitCDClkNewSeq"b1"WaForcePLLDisableEnableForFreqChange"b1"WaIncreaseAuxChVswing"b1"WaDisableRenderComputeDataSharing"b1"WaDisableDARBFClkGating"b1"WaEnableFloatBlendOptimization"b1"WaTLBInvalidationOptimization"b1"Wa_1504612072"b1"Wa_1407520876"b1"WaRenderConstantStateOptimizationEnable"b1"WaRenderOtherStateOptimizationEnable"b1"WaReadHitWriteOnlyDisable"b1"WaDisableEarlyEOT"b1"WaDisableRc6ForPerfMeasurements"b1"WaVFUnitClockGatingDisable"b1"WaUseStallingScoreBoard"b1"WaL3LraGpgpuOverride"b1"Wa_1209644611"b1"Wa_1405638134"b1"Wa_1405916266"b1"Wa_1406185002"b1"Wa_220818474"b1"Wa_2201039848"b1"Wa_1406609255"b1"Wa_1406614636"b1"Wa_1406680159"b1"Wa_1604302699"b1"Wa_1604432879"b1"Wa_1604542237"b1"Wa_2201674230"b1"Wa_2201832410"b1"Wa_1604555607"b1"WaSetIndirectStateOverride"b1"WaDisableHizFor16xMSAA"b1"WaAlignYUVResourceToLCU"b1"WaDisableCursorClockGatingInHDRMode"b1"WaEnableHardwareBypassForPerPixelAlphaValues0AndFF"b1"WaSendLRMBeforeNotifyInterrupt"b1"WaPreSiDataFlushBeforeNotifyInterrupt"b1"Wa_1406600136"b1"Wa_1406606421"b1"Wa_1406631448"b1"Wa_1406758939"b1"Wa_1406798080"b1"Wa_1604608133"b1"Wa32bppTileY2DColorNoHAlign4"b1"Wa_1406689936"b1"Wa_1406838659"b1"WaDisableRepackCompression"b1"Wa_1406941453"b1"Wa_22060034"b1"Wa_1405510057"b1"Wa_1405529773"b1"Wa_1406796446"b1"Wa_1604578095"b1"Wa_1805811773"b1"Wa_2006604312"b1"Wa_2006613073"b1"Wa_2202389218"b1"Wa_1405764967"b1"Wa_1406950495"b1"Wa_1604643595"b1"WaPSThreadPanicDispatchDisable"b1"WaPruneModesHavingHBlank106"b1"WaHEVCVDEncY210LinearInputNotSupported"b1"WaVDEncStreamingBufferSupported"b1"Wa_1805992985"b1"WaSamplerSupportForHeaderlessMessage"b1"Wa_1305657336"b1"Wa_1207126087"b1"Wa_1405856998"b1"Wa_1406497326"b1"Wa_1406909873"b1"Wa_2202751293"b1"Wa_1806114211"b1"Wa_1407240128"b1"WaDisablePFinPFINT"b1"WaDummyFixWhenPFRecoveryInProgress"b1"Wa_22050150"b1"Wa_220137458"b1"WaDisablePixelRoundingInPipePassThroughMode"b1"Wa_220325445"b1"Wa_1406182298"b1"Wa_1406460724"b1"Wa_1604331009"b1"Wa_2204188704"b1"Wa_1604061319"b1"WaAllowUMDToDisableVFAutoStrip"b1"WaMapDummyPagesForWhitelistedApps"b1"WaCheckCryptoCopyRollover"b1"WaCheckTranscodeAppCharRegister"b1"WaReadCtrNounceRegister"b1"Wa_1605461763"b1"Wa_1408908853"b1"Wa_1605541469"b1"Wa_1406740894"b1"Wa_1806068545"b1"Wa_1305770284"b1"Wa_1605460711"b1"Wa_1406697149"b1"Wa_1407352427"b1"Wa_1806230709"b1"Wa_1407596294"b1"Wa_1408615072"b1"Wa_1806186540"b1"Wa_1407685933"b1"Wa_1606682166"b1"Wa_1407925466"b1"Wa_1605967699"b1"WaAddMissedHwWhitelistRegisters"b1"Wa_1506855762"b1"Wa_1408224581"b1"Wa_1604278689"b1"Wa_1306055483"b1"Wa16KInputHeightNV12Planar420"b1"WaIgnorePlaneSurfLiveAddressOnPlaneEnable"b1"Wa_2006625184"b1"Wa_1406872168"b1"Wa_1407528679"b1"Wa_1407917427"b1"Wa_1407928979"b1"Wa_1605787622"b1"Wa_2006704411"b1"WaAllowPMDepthAndInvocationCountAccessFromUMD"b1"Wa_2205427594"b1"Wa_1606376872"b1"Wa_1407901919"b1"Wa_1606679103"b1"WaBlacklistL3SQCREG4"b1"Wa_1606700617"b1"Wa_1408936778"b1"Wa_1407939571"b1"Wa_1606931601"b1"WaDisableMidObjectPreemptioninUMD"b1"WaAllowUMDAccesstoOARegisters"b1"Wa_1406952165"b1"Wa_1408136926"b1"Wa_1408264532"b1"Wa_1806565034"b1"Wa_1408556865"b1"Wa_1408981979"b1"Wa_1408908852"b1"Wa_1606857333"b1"Wa_1606928324"b1"Wa_1607087056"b1"Wa_1506917727"b1"Wa_1606955757"b1"Wa_1408767742"b1"Wa_1409178092"b1"Wa_1807004938"b1"Wa_1409085225"b1"Wa_1607076429"b1"Wa_1406756463"b1"Wa_1407859004"b1"Wa_1409273501"b1"Wa_1604402567"b1"Wa_1604727933"b1"Wa_1407723970"b1"Wa_1507169263"b1"Wa_1408979724"b1"Wa_1409178076"b1"Wa_1409207793"b1"Wa_1409217633"b1"Wa_1409226450"b1"Wa_1409252684"b1"Wa_2201730850"b1"Wa_1408413580"b1"Wa_1607156449"b1"Wa_1607030317"b1"Wa_1607102045"b1"Wa_1306463417"b1"Wa64bPitchFastCopyBlts"b1"WaSyncWmHzOp"b1"WaDisableDepthTestWhenEqual"b1"WaUse3dBlitForFBCMMIOProgramming"b1"WaFBCRecompressFlush"b1"WaStencilWithLargeViewport"b1}"skuFeatureTable"{_SKU_FEATURE_TABLE=""{?="FtrDesktop"b1"FtrMultiFunc"b1"FtrGttBar"b1"FtrGmadrBar"b1"FtrMmioBar"b1"FtrDioBar"b1"FtrPrimaryVga"b1"FtrBandwidthLimit"b1"FtrCoreClkLimit"b1"Ftr36BitPhysAddress"b1"FtrVTdEnabled"b1"FtrPgtblEnableSupported"b1"FtrVERing"b1"FtrBlitterRing"b1"FtrMFXRing"b1"FtrVcs2"b1"Ftr3dRing"b1"FtrPics"b1"FtrGtBigDie"b1"FtrGtMediumDie"b1"FtrGtSmallDie"b1"FtrGT1"b1"FtrNativeGT1"b1"FtrGT1_5"b1"FtrGT1_75"b1"FtrGT1_6"b1"FtrGT2"b1"FtrNativeGT2"b1"FtrGT2_5"b1"FtrGT3"b1"FtrNativeGT3"b1"FtrGT4"b1"FtrPureGT1"b1"FtrGTEuRowSelectLower"b1"FtrGTEuRowSelectUpper"b1"FtrGT4plus2"b1"FtrGT4plus1"b1"FtrGT2plus2"b1"FtrGT2plus1"b1"FtrEmbeddedPlatformEnabled"b1"FtrULT"b1"FtrIVBK0Platform"b1"FtrIVBM0M1Platform"b1"FtrIVBL0Platform"b1"FtrIVBL1Platform"b1"FtrIVBN0Platform"b1"FtrIVBE0E1Platform"b1"FtrIVBE2Platform"b1"FtrVXDEnabled"b1"FtrInternalSSC"b1"FtrUseMuxedSSCAsRef"b1"FtrChannelSwizzlingXOREnabled"b1"FtrULX"b1"FtrPipeCDisabled"b1"FtrPipeDDisabled"b1"FtrNumOfPipes"b3"FtrGTA"b1"FtrGTC"b1"FtrGTX"b1"Ftr5Slice"b1"FtrLLCMLCNotSupported"b1"FtrGfxClientSubmission"b1"FtrLCIA"b1"FtrPinning"b1"FtrHalo"b1"FtrDt"b1"FtrPosh"b1"FtrResourceStreamer"b1"FtrShaderDoubleSupportDisabled"b1"FtrHwSemaphore"b1"FtrCCSRing"b1"FtrCCSNode"b1"FtrCCSMultiInstance"b1"FtrSuperSku"b1"Ftr3rdLevelBB"b1"FtrRSDisabledHWBindingTableEnabled"b1"FtrAdvancedMMIOWhitelist"b1}""{?="FtrMultiPipe"b1"Ftr3Pipes"b1"FtrInternalLvds"b1"FtrCrtOnPipeB"b1"FtrSerialDvo"b1"FtrSDVOHDMI"b1"FtrDualView"b1"FtrHandleSplRotation"b1"FtrHWRotation"b1"FtrWirelessDisplayNndi"b1"FtreDPonPortD"b1"FtreDPonPortC"b1"FtreDPonPortB"b1"FtrWirelessDisplay_2_1"b1"FtrDisplayDisabled"b1"FtrSGTPVSKUStrapPresent"b1"FtrS0ixSKU"b1"FtrS0ixSRByGunit"b1"FtrGfxS0ixCapable"b1"FtrConnectedStandby"b1"FtrMPO180HWRotation"b1"FtrHwRotOffset"b1"FtrSKU4KDisplay"b1"FtrSupportModesGreaterThan3840Horizontal"b1"FtrCollageSupport"b1"FtrLPEAudio"b1"FtrHDMIPixelMax225Mhz"b1"FtrDPMaxRes25x16_60"b1"FtrCRTNotSupported"b1"FtrMipi"b1"FtrCommandModeMIPI"b1"FtrAllowDC9WithMIPIDSR"b1"FtrDualMipi"b1"FtrSF1_0"b1"FtrMPOSupport"b1"FtrDisableMPOMultiDisplayConfig"b1"FtrFractional48Hz"b1"FtrCHVBxSku"b1"FtrSplitScreenMPO"b1"FtrInvertRotation"b1"FtrPortraitLFP"b1"FtrGunitOffset"b1"FtrHWScalingNotSupported"b1"FtrDynamicCDClkOnlyForSDInternal"b1"FtrDDI4"b1"FtrEnablePipePanelFitterFlipPath"b1"FtrEnableUnderRun"b1"FtrEnable10bitRGBMPO"b1"FtrSAGVNotifyPCode"b1"FtrValidateDramBw"b1"FtrCoG"b1"FtreDPVDSC"b1"FtrPeriodicFrameNotification"b1"FtrEnableAssertOnOnUnderrun"b1"FtrDPVDSC"b1"FtrDPMSTVDSC"b1"FtrRestrictDPFecForX1"b1"FtrEnablePCUMessaging"b1"FtrDualLfpPortSync"b1"FtrMultiPipeScalingWithSeamExcess"b1"FtrWriteback"b1"FtrVDEncInterfaceImprovement"b1"FtrLttprNonTransparentMode"b1"FtrDualDisplayPkgCImprovement"b1"FtrSetSourceOUI"b1"FtrSupportYCbCrAndSaturationEnable"b1"FtrSupportReleaseofEmptyDongle"b1"FtreDPCoGonPipeB"b1}""{?="FtrClearVideoTechnology"b1"FtrPooledEuEnabled"b1}""{?="FtrTVWizardSupport"b1}""{?="FtrCapGttMapAddr"b1"FtrOverlay"b1"FtrOverlayMmioFlip"b1"FtrFullOverlayDownscale"b1"FtrFixedGfxMem64MbMax"b1"FtrTotalGfxMem256MbMax"b1"FtrAsyncMMIOFlipSupport"b1"FtrMediaReset"b1"FtrParallelEngine"b1"FtrEnableCloneOverlay"b1"FtrEnableCollageOverlay"b1"FtrEnableTDDebugControlRegKey"b1"FtrGpGpuMidBatchPreempt"b1"FtrGpGpuThreadGroupLevelPreempt"b1"FtrGpGpuMidThreadLevelPreempt"b1"Ftr3dMidBatchPreempt"b1"Ftr3dObjectLevelPreempt"b1"FtrMediaMidBatchPreempt"b1"FtrMediaThreadGroupLevelPreempt"b1"FtrMediaMidThreadLevelPreempt"b1"FtrPerCtxtPreemptionGranularityControl"b1"FtrDisableWDDMPreempt"b1"FtrBigPage"b1"FtrPPGTT"b1"FtrIA32eGfxPTEs"b1"FtrPml4Support"b1"FtrPml3OnHwPml4Support"b1"FtrSVM"b1"FtrTileMappedResource"b1"FtrTranslationTable"b1"FtrUserModeTranslationTable"b1"FtrNullPages"b1"FtrL3IACoherency"b1"FtrMIUpdateGTTCanUpdatePPGTT"b1"FtrReportCombinedDVMSSVM"b1"FtrRemoteFx"b1"FtrDriverManagedL3ParityErrors"b1"FtrL3HangOnParityError"b1"FtrEDram"b1"FtrLLCBypass"b1"FtrCrystalwell"b1"FtrCentralCachePolicy"b1"FtrIoMmu"b1"FtrDriverControlledIoMmu"b1"FtrIoMmuPageFaulting"b1"FtrDmaBufferMemSpaceSplitting"b1"FtrSecurePPGTTUpdate"b1"FtrPigms"b1"FtrWddm2GpuMmu"b1"FtrWddm2Svm"b1"FtrStandardMipTailFormat"b1"FtrDisplayColorEnhancement"b1"FtrWddm2_1_64kbPages"b1"FtrGttCacheInvalidation"b1"FtrDynamicDisplayAliasing"b1"FtrE2ECompression"b1"FtrLinearCCS"b1"FtrEnableLegacyBltMOCS"b1"FtrFP16SurfaceRenderDecompression"b1"FtrLocalMemory"b1"FtrPpgtt64KBWalkOptimization"b1"FtrDiscrete"b1"FtrTileY"b1"FtrFlatPhysCCS"b1"FtrControlSurfCmdAvailable"b1"Ftr2LmDism"b1"FtrMultiTileArch"b1"FtrLocalMemoryAllows4KB"b1"FtrDisplayXTiling"b1"FtrKMDTestSupportFromRegKey"b1"FtrKmdDaf"b1"FtrDisableOverlayRotation"b1"FtrUnmapPagingReservedGTTSeg"b1"FtrKmdNotifyUmd"b1"FtrDeferredWaitForEventOnAsyncFlip"b1"FtrPerfModeSdiWrite"b1"FtrUse3DEngineforLateralBlts"b1"FtrPreemptTestMode"b1"FtrGuCWriteCombineEnable"b1"FtrGuCInternalMsgChannelEnable"b1"FtrSubSliceIzHashing"b1"FtrFrameBufferLLC"b1"FtrGpuMmuPageFault"b1"FtrDriverFLR"b1"FtrOSManagedAllocations"b1"FtrCsResponseEventOptimization"b1"FtrRuntimeLogBuffer"b1"FtrWatchdogTimerEnabledByUMD"b1"FtrContextBasedScheduling"b1"FtrHwScheduling"b1"FtrSwAssistedOCA"b1}""{?="FtrImmText128"b1}""{?="FtrSecondSprite"b1"FtrOvl3LineBuffer"b1"FtrRGBOverlay"b1"FtrOneLineMode"b1"FtrAsyncFlipOnPlaneB"b1"FtrDiscardAlpha"b1"FtrOvlDownScale"b1"FtrPlanarToPacked"b1"FtrTwoSprites"b1"FtrSprites17Gamma"b1"FtrMELockableSprite"b1"FtrOverlaySynch"b1}""{?="FtrHwBin"b1"Ftr8BitPalette"b1"FtrPixelShader"b1"FtrPixelShader30"b1"FtrBWGConsumerTextures"b1"FtrMultiRenderTarget"b1"FtrHWTnL"b1"FtrOcclusionQuery"b1"FtrOcclusionQueryOGL"b1"FtrAutoGenMipMap"b1"FtrDX10Support"b1"FtrDX10_1Support"b1"FtrDX11_Xon10Support"b1"FtrDX11Support"b1"FtrDX11_1Support"b1"FtrWorkstation"b1"FtrEtcFormats"b1"FtrAstcLdr2D"b1"FtrAstcHdr2D"b1"FtrAstc3D"b1"FtrUmdThreadingShim"b1"FtrBoundingBoxOptOGL"b1"FtrResourceStreamerEnabled"b1"FtrHiZSamplerDisabled"b1"FtrDisableDX10IdleGpuFlushOnPresi"b1"FtrE2ECompressionOnGen11"b1"FtrEnableHardwareFilteringOfSemiPipelinedState"b1"FtrEfficientCombiningOfSubspans"b1"FtrIsCCSAllowedWithoutMSAAComp"b1}""{?="FtrPM"b1"FtrD1"b1}""{?="FtrPwrCons"b1"FtrPwrConsStaticOnly"b1"FtrCxSR"b1"FtrCxSRSpriteWatermarksSupported"b1"FtrCxSRLp3WatermarksSupported"b1"FtrCxSRWmLpMemoryLevelSupport"b1"FtrFbc"b1"FtrFbc2AddressTranslation"b1"FtrFbcBlitterTracking"b1"FtrFbcWatermarkSupport"b1"FtrFbcCpuTracking"b1"FtrFbcInMultiDisplay"b1"FtrDps"b1"FtrSupportCuiDrrsFeature"b1"FtrEnableDpsForMIPI"b1"FtrDpst"b1"FtrDpstEnginePerPipe"b1"FtrDpstHistogramBinClamping"b1"FtrDpstAfterPipeScaler"b1"FtrDisplayLace"b1"FtrLaceOnPipeB"b1"FtrDisplayLacePhaseIn"b1"FtrFlatModeSupported"b1"FtrFastLaceModeSupported"b1"FtrBlc"b1"FtrBlcDxgkDdi"b1"FtrDynamicPWMFreqMinBrightness"b1"FtrBlcPerPipe"b1"FtrBlcSmoothTransition"b1"FtrBlcFlexiblePWMGranularity"b1"FtrBlcAssertiveDisplay"b1"FtrBlcBIOSNotification"b1"FtrBlcPwmFreqCdClkDependent"b1"FtrLhdmDxvaNotifications"b1"FtrTrackDPC"b1"FtrMonitorPowerDown"b1"FtrAdaptiveVBIDynamicRRChange"b1"FtrMediaWorkloadDetection"b1"FtrDppe"b1"FtrFlrRecover"b1"FtrLPSP"b1"FtrVEBOX"b1"FtrSWCapULP"b1"FtrForceWake"b1"FtrForceWakeMMIOWrite"b1"FtrDecoupledMMIO"b1"FtrMediaTurboMode"b1"FtrGsvTurbo"b1"FtrGsvDynamicOverclocking"b1"FtrGsvRingFreqScaling"b1"FtrGsvConfigTdp"b1"FtrGsvCrl"b1"FtrGsvCrlRingControl"b1"FtrGsvIntelligentBiasControl"b1"FtrGsvScenarioBasedBiasControl"b1"FtrGsvEfficientMinFreq"b1"FtrWeightsProgrammedByDriver"b1"FtrGsvBurstWorkloadTurbo"b1"FtrGsvSliceUnsliceThrottle"b1"FtrGsvOclBoost"b1"FtrGsvMdfBoost"b1"FtrGsvDxComputeBoost"b1"FtrGsvAdaptiveTurbo"b1"FtrAsyncMMIOTurbo"b1"FtrCommandThrottlePolicy"b1"FtrDptfDg1"b1"FtrDptfProcMgmt"b1"FtrDptfProcCommunicationActive"b1"FtrDptfDisplayMgmt"b1"FtrDptfDisplayDriverCommActive"b1"FtrDptfEnhancedDisplayMgmt"b1"FtrDptfEnhancedDisplayDriverCommActive"b1"FtrXTU"b1"FtrXTUOverClocking"b1"FtrXTUFanControl"b1"FtrRS"b1"FtrRsLowerRc6PromotionTimeForMedia"b1"FtrRsCoarsePowerGating"b1"FtrRsMediaSubEngineForceWake"b1"FtrRsMediaSamplerPowerGating"b1"FtrRsMediaSubpipePowerGating"b1"FtrSliceShutdown"b1"FtrSSEUPowerGating"b1"FtrSSEUPowerGatingControlByUMD"b1"FtrPsr"b1"FtrPsrSfu"b1"FtrPsrSu"b1"FtrPsrPowerDownLcpll"b1"FtrPsrInMultiDisplay"b1"FtrPsr2DrrsCoexistence"b1"FtrVTotalBasedLrrSupport"b1"FtrPixelClkSupportOnVrrPanel"b1"FtrPsrSuSupportOnDualPipe"b1"FtrFpsTracking"b1"FtrDfps"b1"FtrPvqc"b1"FtrDcc"b1"FtrDct"b1"FtrGsvTurboVLV"b1"FtrIps"b1"FtrWriteMCHRegsViaPcu"b1"FtrSLPM"b1"FtrRealTimeWLBoost"b1"FtrSamplerDFR"b1"FtrGUCRC"b1"FtrEDRTurboMode"b1}""{?="FtrScalerForBothPipes"b1"FtrSDVOPowerDown"b1"FtrIntHDCPEnable"b1"FtrIntHDMIEnable"b1"FtrMultiHdcpCipher"b1"FtrMultiHdmiDIPEncoders"b1"FtrPF2Available"b1"FtrIntDPEnable"b1"FtrPNMEnabled"b1"FtrEmbeddedDPEnable"b1"FtrXVYCCSupported"b1"FtrGCPSupported"b1"FtrSendDPInfoEnable"b1"FtrEELDSupport"b1"FtrESFVP"b1"FtrSDVODVIEnable"b1"FtrEnumerateSingleHDMI"b1"Ftr12BPCSupport"b1"FtrHDMI10BPCSupport"b1"FtrEnableProjectorColorControl"b1"FtrEnableAudioContentProtection"b1"FtrDisableEdpHdcp"b1"FtrAltScrambler"b1"FtrEnablePlaneTrickleFeed"b1"FtrEnable5PlanesPerPipeICL"b1"FtrSDVOTV"b1"FtrClkBendingSupported"b1"FtrGamutExpansion"b1"FtrSupportsWiderDisplayPipeLine"b1"FtrNarrowGamut"b1"FtrDisableHigherPRModes"b1"FtrDisplayNV12"b1"FtrDisplayYUY2"b1"FtrDisplayYUY2Scaling"b1"FtrDisplayNV12Scaling"b1"FtrDisplayP0xx"b1"FtrFlipImmediateOnHSync"b1"FtrNativeTypeC"b1"Ftr2ConnectorFIA"b1"FtrAStepSupport"b1"FtrLinkTrainingBeforeGMCHSetTiming"b1"FtrTPS3Supported"b1"FtrHBR2Supported"b1"FtrEnableDPMST"b1"FtrReenableDpMstOnMasterDisable"b1"FtrDynamicTUComputation"b1"FtrSinglePFOnly"b1"FtrPPSAttachedtoPipe"b1"FtrLoadHDCPKeys"b1"FtrColorRangeClipByPort"b1"FtrDPInterlacedModeRemoval"b1"FtrTPS4Supported"b1"FtrHBR3Supported"b1"FtrDPYUV420PixelEncodingSupported"b1"FtrLowVswingSupport"b1"FtrCHVEnableScalerForExternalDisplay"b1"FtrEnableDC5DC6"b1"FtrEnableDC9"b1"FtrEnableDcCoStates"b1"FtrEnableDc3CoStates"b1"FtrEnableIOUngatedDMC"b1"FtrEnableDCStateinPSR"b1"FtrRendComp"b1"FtrClearColor"b1"FtrMediaComp"b1"FtrDisplayYTiling"b1"FtrAlwaysEnableAllDBUFSlices"b1"FtrEnableLsPcon"b1"FtrDDIeEnabled"b1"FtrNativeHDMI2_0Support"b1"FtrDdiAEnabledasVGA"b1"FtrDdiAEnabledasDP"b1"FtrNativeHDCP2_2Support"b1"FtrKmdHdcp2Protocol"b1"FtrEnableWGBoxWigig"b1"FtrWinDoD"b1"FtrEnableHDRSupport"b1"FtrEnableOSHDR"b1"FtrEnableEdpHDR"b1"FtrHdrFP16ScanoutSupport"b1"FtrHdrARGB10ScanoutSupport"b1"FtrColorTransform3x4Matrix"b1"FtrColorTransform3x4MatrixWideColor"b1"FtrColorTransform3x4MatrixHighColor"b1"FtrVRR"b1"FtrNoVrrDoubleBufferUpdate"b1"FtrPlaneCscSupport"b1"FtrGMBusSizeOverride"b1"FtrHDCP2_2_HDMI"b1"FtrHDCP2_2_DP"b1"FtrYCBCRSupported"b1"FtrPipeGanging"b1"FtrMSTStreamLock"b1"FtrDSBSupport"b1"FtrDpVscSdpChaining"b1"Ftr3DLUTSupportInPipeB"b1"FtrSharedGfxPowerComponent"b1"Ftr8kModeSupport"b1"FtrSFSUSupport"b1"FtrHWFlipQSupport"b1"FtrFlipQSupport"b1}""{?="Ftr3DIndirectLoad"b1"Ftr1080pPlusDecoding"b1"FtrNV12"b1"FtrAVCMCDecoding"b1"FtrAVCITDecoding"b1"FtrIntelAVCVLDDecoding"b1"FtrAVCFGTDecoding"b1"FtrStatusReporting"b1"FtrAVCVLDLongDecoding"b1"FtrAVCVLDShortDecoding"b1"FtrIntelMVCShortDecoding"b1"FtrMVCVLDDecoding"b1"FtrWMV9MCDecoding"b1"FtrWMV9ITDecoding"b1"FtrVC1MCDecoding"b1"FtrVC1ITDecoding"b1"FtrIntelVC1VLDAdvancedDecoding"b1"FtrIntelVC1VLDDecoding"b1"FtrVC1VLDDecoding"b1"FtrMPEG2MCDecoding"b1"FtrMPEG2IDCTDecoding"b1"FtrMPEG2VLDDecoding"b1"FtrVP8VLDDecoding"b1"FtrIntelVP8VLDDecoding"b1"FtrVp8OnVxdEnabled"b1"FtrIntelHEVCVLDMainDecoding"b1"FtrHEVCVLDMainShortDecoding"b1"FtrIntelHEVCVLDMain10Decoding"b1"FtrHEVCVLDMain10ShortDecoding"b1"FtrIntelHEVCVLD42210bitDecoding"b1"FtrIntelHEVCVLD4448bitDecoding"b1"FtrIntelHEVCVLD44410bitDecoding"b1"FtrIntelHEVCVLDMainIntraDecoding"b1"FtrIntelHEVCVLDMain10IntraDecoding"b1"FtrIntelHEVCVLDMain12bit420Decoding"b1"FtrIntelHEVCVLDMain12bit422Decoding"b1"FtrIntelHEVCVLDMain12bit444Decoding"b1"FtrIntelHEVCVLDMain8bit420SCC"b1"FtrIntelHEVCVLDMain10bit420SCC"b1"FtrIntelHEVCVLDMain8bit444SCC"b1"FtrIntelHEVCVLDMain10bit444SCC"b1"FtrIntelHEVCVLDDecodingSubsetBuffer"b1"FtrIntelHybridHEVCVLDMainDecoding"b1"FtrHybridHEVCVLDMainShortDecoding"b1"FtrIntelHybridHEVCVLDMain10Decoding"b1"FtrHybridHEVCVLDMain10ShortDecoding"b1"FtrHybridHEVCSliceShutdownEnable"b1"FtrIntelVP9VLDProfile0Decoding8bit420"b1"FtrVP9VLDDecoding"b1"FtrVP9VLD10bProfile2Decoding"b1"FtrHybridIntelVP9VLDDecoding"b1"FtrIntelVP9VLDProfile1Decoding8bit444"b1"FtrIntelVP9VLDProfile2Decoding10bit420"b1"FtrIntelVP9VLDProfile3Decoding10bit444"b1"FtrIntelVP9VLDProfile2Decoding12bit420"b1"FtrIntelVP9VLDProfile3Decoding12bit444"b1"FtrHybridVP9SliceShutdownEnable"b1"FtrIntelAV1VLDDecoding8bit420"b1"FtrIntelAV1VLDDecoding10bit420"b1"FtrMPEG2Deblocking"b1"FtrMPEG2ErrorConcealment"b1"FtrIntelJPEGDecoding"b1"FtrIntelMpeg4VLDDecoding"b1"FtrIntelAvsVLDDecoding"b1"FtrDecodeSync"b1"FtrProcAmpControl"b1"FtrFilmModeDetection"b1"Reserved0"b1"Reserved1"b1"FtrDetailFilter"b1"FtrHDDVDCompositing"b1"FtrNLAScaling"b1"FtrNoPerSurfaceTiling"b1"FtrPAVP"b1"FtrPAVPSerpent"b1"FtrPAVP2VDBox"b1"FtrPAVPWinWidevine"b1"FtrPAVPCBCSMode"b1"FtrTranscodeAvcInHeavyMode"b1"FtrTranscodeMpeg2InHeavyMode"b1"FtrPAVPAllowAllSessions"b1"FtrPAVPIsolatedDecode"b1"FtrHWCounterAutoIncrementSupport"b1"FtrPAVPStout"b1"FtrPAVPOneOrOne"b1"FtrHDProcAmp"b1"Ftr3DMediaDefeature"b1"FtrVC1NV12"b1"FtrMPEG2NV12"b1"FtrDynamicLinking"b1"FtrFFDNFilter"b1"FtrFFDIFilter"b1"FtrDNUVFilter"b1"FtrAVScaling"b1"FtrIEFilter"b1"FtrHDIEFilter"b1"FtrNestedBatchBuffer"b1"FtrHDEnhancedProcessing"b1"FtrEncodeAVC"b1"FtrEncodeAVCVdenc"b1"FtrEncode16xME"b1"FtrEncodeMPEG2"b1"FtrEncodeMPEG2Enc"b1"FtrEncodeVP8"b1"FtrEncodeVP9HybridPAK"b1"FtrEncodeJPEG"b1"FtrEncodeHEVC"b1"FtrEncodeHEVCVdencMain"b1"FtrEncodeHEVCVdencMain10"b1"FtrEncodeHEVC10bit"b1"FtrEncodeHEVC10bit422"b1"FtrEncodeHEVC12bit"b1"FtrEncodeHEVC12bit422"b1"FtrEncodeHEVC444"b1"FtrEncodeHEVC10bit444"b1"FtrEncodeHEVCVdencMain10bit422"b1"FtrEncodeHEVCVdencMain444"b1"FtrEncodeHEVCVdencMain10bit444"b1"FtrDecodeOutputSync"b1"FtrCPFilter"b1"FtrGamutExpansionMedia"b1"FtrGamutCompressionMedia"b1"FtrPreprocessing"b1"FtrFastCopyInterface"b1"FtrCompositingRate30fps"b1"FtrVFEWalker"b1"FtrConcurrentMultiSliceEncode"b1"FtrFrameRateConversion24p60p"b1"FtrFrameRateConversion30p60p"b1"FtrFrameRateConversionFullHD"b1"FtrIStabAffineFilter"b1"FtrIStabFilter"b1"FtrS3D"b1"FtrDisplayEngineS3d"b1"FtrCm"b1"Ftr3pPlugin"b1"FtrHalfSliceSelect"b1"FtrEncodeAVCMBBRC"b1"FtrCapturePipe"b1"FtrLensCorrectionFilter"b1"FtrHwSupportForFieldSeqS3D"b1"FtrSFCPipe"b1"FtrHCP2SFCPipe"b1"FtrSFCHistogramStreamOut"b1"FtrDisableVDBox2SFC"b1"FtrDisableVEBoxFeatures"b1"FtrLace"b1"FtrFDFB"b1"FtrRowstoreCachingEnabled"b1"FtrEnableMflDecoder"b1"FtrEnableHuC"b1"FtrHuCLoadingFromPPGTT"b1"FtrMemoryCompression"b1"FtrEnableMediaKernels"b1"FtrLegacyMediaKernelLoading"b1"FtrSliceShutdownOverride"b1"FtrEncodeFlatnessCheck"b1"FtrEncodeMAD"b1"FtrVpDisableFor4K"b1"FtrMediaPatchless"b1"Reserved2"b1"FtrForceSCISupport"b1"FtrSingleVeboxSlice"b1"FtrLaceDisableFor4K"b1"FtrHDR"b1"Ftr360Stitch"b1"FtrSuperResolution"b1"FtrCompsitionMemoryCompressedOut"b1"Ftr10bitDecMemoryCompression"b1"FtrHcpDecMemoryCompression"b1"FtrSimulationMode"b1"FtrMPOBehaviorHints"b1"FtrVpP010Output"b1"FtrVp10BitSupport"b1"FtrPaletteRemove"b1"FtrVp16BitSupport"b1"FtrVpAYUVSupport"b1"FtrDNDisableFor4K"b1"FtrDisableVeboxDIScalar"b1"FtrAOTDRCSupport"b1"FtrEncodeVP9"b1"FtrEncodeVP9Vdenc"b1"FtrEncodeVP98bit444"b1"FtrEncodeVP9Vdenc8bit444"b1"FtrEncodeVP910bit420"b1"FtrEncodeVP9Vdenc10bit420"b1"FtrEncodeVP910bit444"b1"FtrEncodeVP9Vdenc10bit444"b1"FtrFenceIDRing"b1"FtrEncodeHEVCVdencMainSCC"b1"FtrEncodeHEVCVdencMain10bitSCC"b1"FtrEncodeHEVCVdencMain444SCC"b1"FtrEncodeHEVCVdencMain10bit444SCC"b1"FtrEnableLogDumpToFile"b1"FtrEncodeMFE"b1"FtrDisableCPHS"b1"FtrDisableDrDb"b1"FtrDisableDIADI"b1"FtrEncodeAV1Vdenc8bit420"b1"FtrEncodeAV1Vdenc10bit420"b1}""{?="FtrQT_Performance"b1}""{?="FtrWin7"b1"FtrWin8"b1"FtrWddm1_3"b1"FtrWddm2_0"b1"FtrWddm2_1"b1"FtrWddm2_2"b1"FtrWddm2_3"b1"FtrWddm2_4"b1"FtrWddm2_5"b1"FtrWddm2_6"b1"FtrWddm2_7"b1}""{?="FtrIpuVersion_5_5"b1"FtrIpuVersion_6_0"b1}""{?="FtrEnableGuC"b1"FtrGucBasedPavp"b1"FtrDisableRxSessionAutoTearDown"b1"FtrGuCDistributedDoorbell"b1"FtrGucPcieDoorbell"b1"FtrGuCDDBGT2LimitedConfig"b1"Ftr11GuCOn9"b1"FtrGuCEngineClassScheduling"b1}""{?="FtrKmSecurityParser"b1}""{?="FtrOsManagedHwContext"b1"FtrIoMmuSecureModeSupported"b1}""{?="FtrEnableISPChild"b1}""{?="FtrVgt"b1"FtrIsVF"b1"FtrSriovEnable"b1"FtrGPUPartitionEnable"b1}""{?="FtrOGLTexelOffsetPrecisionFix"b1}""{?="FtrRGBColorSeparation"b1}""{?="FtrEnableMissingAlpaFormatFilter"b1"FtrEnablePlanarYUVFilteringFix"b1}""{?="FtrEnableSCDCInterrupt"b1"FtrWiGigEnableLivePCRReporting"b1}""{?="FtrGtPsmi"b1}""{?="FtrGSC"b1"FtrGscHeci2ChildDevice"b1"FtrGscSimPhase"b3"FtrGscSkipFwLoad"b1"FtrGscSkipBaseFwLoad"b1"FtrGscSkipPavpFwLoad"b1"FtrGscExternalTest"b1"FtrGscLoadTestFw"b1"FtrGscLogHeciBuffers"b1}""{?="FtrAssignedGpuTile"b3}}"skuFeatureTableEx"{IntelSkuFeatureTableExRec="_static"{IntelStaticSkuFeatureTableExRec=""(?=""{?="ExFtrForceDisableEDRAM"b1"ExFtrCacheDisplaySurfacesInEDRAM"b1"ExFtrReservedQword0"b62}"qword0"Q)"ExFtrReservedQword1"Q"ExFtrReservedQword2"Q"ExFtrReservedQword3"Q"ExFtrReservedQword4"Q"ExFtrReservedQword5"Q"ExFtrReservedQword6"Q"ExFtrReservedQword7"Q}"_global"{IntelGlobalSkuFeatureTableExRec=""(?=""{?="ExFtrPanicOnGPUHang"b1"ExFtrReservedQword0__63_01"b63}"qword0"Q)"ExFtrReservedQword1"Q"ExFtrReservedQword2"Q"ExFtrReservedQword3"Q"ExFtrReservedQword4"Q"ExFtrReservedQword5"Q"ExFtrReservedQword6"Q"ExFtrReservedQword7"Q}"_shared"{IntelSharedSkuFeatureTableExRec=""(?=""{?="ExFtrPoshEnable"b1"ExFtrPtbrEnable"b1"ExFtrReservedQword0__63_02"b62}"qword0"Q)"ExFtrReservedQword1"Q"ExFtrReservedQword2"Q"ExFtrReservedQword3"Q"ExFtrReservedQword4"Q"ExFtrReservedQword5"Q"ExFtrReservedQword6"Q"ExFtrReservedQword7"Q}}} hwInfo;  // offset 54368, size 648
  {IntelMtlDeviceSettingsRec=""(?=""{?="ExFtrMPSPluginEnable"b1"ExFtrFastFillBufferEnable"b1"ExFtrReservedQword0"b62}"qword0"Q)} deviceSettings;  // offset 55016, size 8
  {_IntelHwCLCapsInfo="fTotalThreadCount"I"fNumEusPerSubSlice"I"fThreadsPerSubSlice"I"fMaxWorkGroupSize"I} hwCLCaps;  // offset 55024, size 16
  B clHangOnL3ParityErr;  // offset 55040, size 1
  B computeSSKernelDebugEnable;  // offset 55041, size 1
  B bPoshDisable;  // offset 55042, size 1
  B bPtbrDisable;  // offset 55043, size 1
  B bRenderCmpDisable;  // offset 55044, size 1
  B bHizDisable;  // offset 55045, size 1
  B heuristicHiZDisable;  // offset 55046, size 1
  B clampMaxWorkGroupSizeTo1024Disable;  // offset 55047, size 1
  B enableComputeFixedComputeRecycle;  // offset 55048, size 1
  B enableIcbPsoFixedComputeRecycle;  // offset 55049, size 1
  B enableDynamicHeapGrow;  // offset 55050, size 1
  {FenceGroupPool="free_list_head"{FenceGroupList="slh_first"^{FenceGroup}}"allocation_block_list_head"{FenceGroupAllocationBlockList="slh_first"^{FenceGroupAllocationBlock}}"serial_queue"@"NSObject<OS_dispatch_queue>"} _fenceGroupPool;  // offset 55056, size 24
  ^v bindlessHeapAllocator;  // offset 55080, size 8
  ^v samplerHeapAllocator;  // offset 55088, size 8
  ^v kernelHeapAllocator;  // offset 55096, size 8
  ^v icbPsoHeapAllocator;  // offset 55104, size 8
  ^v computeKernelHeapAllocator;  // offset 55112, size 8
  ^v commmandBufferLoopHeapAllocator;  // offset 55120, size 8
  ^v functionTableIndirectionHeapAllocator;  // offset 55128, size 8
  ^v icbIBHeapAllocator;  // offset 55136, size 8
  ^v psoIBHeapAllocator;  // offset 55144, size 8
  ^{IGIndirectRenderPatchEncoder=[7{sIGRenderPatchState={SGfx3dStatePs=b8b8b8b3b2b3b6b58b7b1b3b1b1b1b2b1b1b8b1b3b1b1b4b6b54b1b1b1b2b1b2b1b2b1b11b9b7b1b7b1b7b9b6b58b6b58}{SGfx3dStatePsExtra=b8b8b8b3b2b3b2b1b1b1b1b1b1b1b1b8b1b1b1b1b1b1b1b1b2b1b1b1b1}{SGfx3dStateSbe=b8b8b8b3b2b3b5b6b5b1b1b1b1b1b1b6b1b1b2IIb2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2b2}{SGfx3dStateSfBackEndSwizzle=b8b8b8b3b2b3[16{SGfx3DSFAttributeControl=b5b1b2b1b2b1b1b1b1b1}]b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4}{SGfx3dStateClip=b8b8b8b3b2b3b8b2b1b5b1b1b1b1b1b11b2b2b2b2b1b1b3b3b8b2b1b1b1b1b1b1b4b1b1b11b11b4}{SGfx3dStateVs=b8b8b8b3b2b3b6b58b7b1b4b1b1b2b1b1b8b1b3b1b1b4b6b54b4b6b1b6b3b5b7b1b1b1b6b1b1b11b10b8b8b5b6b5}{SGfx3dStateHs=b8b8b8b3b2b3b12b1b1b2b1b1b8b1b3b2b4b4b9b12b1b1b1b6b58b4b6b54b1b3b6b1b6b2b5b1b1b1b1b1b3I}{SGfx3dStateDs=b8b8b8b3b2b3b6b58b7b1b5b1b1b1b1b1b8b1b3b1b1b4b6b54b4b6b1b7b2b5b7b1b1b1b2b5b1b10b10b1b8b8b5b6b5b6b58}{SGfx3dStateTe=b8b8b8b3b2b3b1b2b1b2b2b2b2b2b18ff}{SGfx3dStateVfSgvs=b8b8b8b3b2b3b6b7b2b1b6b7b2b1}{SGfx3dStateVfSgvs2=b8b8b8b3b2b3b6b6b1b2b1b6b6b1b2b1b6b6b1b2b1b16}{SGfx3dStateVfComponentPacking=b8b8b8b3b2b3b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4b4}{SGfx3dStateWm=b8b8b8b3b2b3b2b1b1b1b1b2b2b1b6b2b2b2b3b1b1b1b1b1b1}{SGfx3dStateUrb=b8b8b8b3b2b3b16b9b7}{SGfx3dStateUrb=b8b8b8b3b2b3b16b9b7}{SGfx3dStateUrb=b8b8b8b3b2b3b16b9b7}{SGfx3dStateUrb=b8b8b8b3b2b3b16b9b7}{SGfx3dStatePushConstantAlloc=b8b8b8b3b2b3b6b10b5b11}{SGfx3dStatePushConstantAlloc=b8b8b8b3b2b3b6b10b5b11}{SGfx3dStatePushConstantAlloc=b8b8b8b3b2b3b6b10b5b11}{SGfx3dStatePushConstantAlloc=b8b8b8b3b2b3b6b10b5b11}{SGfx3dStatePushConstantAlloc=b8b8b8b3b2b3b6b10b5b11}{SGfx3dStateSf=b8b8b8b3b2b3b1b1b8b1b1b18b2b12b1b1b2b2b10b1b3b11b1b1b1b1b10b2b2b2b1}{SGfx3dStateRaster=b8b8b8b3b2b3b1b1b1b2b2b1b1b1b2b1b1b1b1b2b3b1b2b1b1b1b5fff}{SGfx3dStateVf=b8b1b1b1b1b4b8b3b2b3I}{SGfx3dStateVertexElements={SGfx3dStateVertexElementsHeader=b8b8b8b3b2b3}[34{SGfxVertexElementState=b12b3b1b9b1b6b16b3b1b3b1b3b1b3b1}]}{SGfx3dStateVfInstancings=[34{SGfx3dStateVfInstancing=b8b8b8b3b2b3b6b2b1b23I}]}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateBindingTablePointers=b8b8b8b3b2b3b5b11b16}{SGfx3dStateBindingTablePointers=b8b8b8b3b2b3b5b11b16}{SGfx3dStateBindingTablePointers=b8b8b8b3b2b3b5b11b16}{SGfx3dStateBindingTablePointers=b8b8b8b3b2b3b5b11b16}{SGfx3dStateVfTopology=b8b8b8b3b2b3b6b26}{SGfx3dPrimitive=b8b1b1b1b1b1b3b8b3b2b3b6b2b1b1b22IIIIIIII}}][7{sIGRenderPatchData=IIIIIIIIIIIIIIIII^vIQQIIIII^vBIIQIIIQIIIBBB}]^{_WA_TABLE}^{_IntelHwCapsInfo}@} indirectPatchEncoder;  // offset 55152, size 8
  I m_IcbMaxPerThreadScratchSpaceInBytes;  // offset 55160, size 4
  I m_IcbKernelsNeedSLM;  // offset 55164, size 4
  ^v m_pIcbPatchKernelBinaryInfo;  // offset 55168, size 8
  {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} pipelineMutex;  // offset 55176, size 64
  {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} m_nestedStateMutex;  // offset 55240, size 64
  @"MTLCompiler" m_intelCompiler;  // offset 55304, size 8
  [19{atomic<unsigned long long>="__a_"{__cxx_atomic_impl<unsigned long long, std::__cxx_atomic_base_impl<unsigned long long>>="__a_value"AQ}}] m_uniqueID;  // offset 55312, size 152
  @"NSString" vendorName;  // offset 55464, size 8
  @"NSString" familyName;  // offset 55472, size 8
  @"NSString" productName;  // offset 55480, size 8
  ^v m_plibISAProfilerDynHandle;  // offset 55488, size 8
  ^? m_pCompCountersFn;  // offset 55496, size 8
  Q m_scratchPageGPUAddress;  // offset 55504, size 8
  {ChalKernels="m_NumOfKernels"I"m_pKernelInfo"^{CHAL_DECODED_BINARY_INFO}} m_copyKernels;  // offset 55512, size 16
  {ChalKernels="m_NumOfKernels"I"m_pKernelInfo"^{CHAL_DECODED_BINARY_INFO}} m_msaaCopyKernels;  // offset 55528, size 16
  {ChalKernels="m_NumOfKernels"I"m_pKernelInfo"^{CHAL_DECODED_BINARY_INFO}} m_SIPKernel;  // offset 55544, size 16
  Q _featureProfile;  // offset 55560, size 8
  c _depth24Stencil8PixelFormatSupported;  // offset 55568, size 1
  c _magicMipmapSupported;  // offset 55569, size 1
  c _metalAssertionsEnabled;  // offset 55570, size 1
  Q _halfFPConfig;  // offset 55576, size 8
  Q _singleFPConfig;  // offset 55584, size 8
  Q _doubleFPConfig;  // offset 55592, size 8
  {?="width"Q"height"Q"depth"Q} _maxThreadsPerThreadgroup;  // offset 55600, size 24
  c _rasterOrderGroupsSupported;  // offset 55624, size 1
  Q _readWriteTextureSupport;  // offset 55632, size 8
  Q _argumentBuffersSupport;  // offset 55640, size 8
  {MTLTargetDeviceArch="deviceType"Q"driverVersion"I"extension"*} _targetDeviceInfo;  // offset 55648, size 24
  * _targetDeviceExtension;  // offset 55672, size 8
  @"MTLTargetDeviceArchitecture" _targetDeviceArchitecture;  // offset 55680, size 8
  c _quadDataSharingSupported;  // offset 55688, size 1
  Q _maxThreadgroupMemoryLength;  // offset 55696, size 8
  ^{MTLIGCommonCounterManager=@I} _pCommonCounterManager;  // offset 55704, size 8
  @"NSArray" _igCounterSets;  // offset 55712, size 8
  I _globalMemoryBufferSize;  // offset 55720, size 4
  @"<MTLBuffer>" _globalMemoryBuffer;  // offset 55728, size 8
  {?="totalAllocationSizeInBytes"I"objectGridDimensionsX"I"objectGridDimensionsY"I"objectGridDimensionsZ"I"scalingFactor"I"iterationIndex"I"meshVertexSize"I"meshMaxVertexCount"I"meshPrimitiveSize"I"meshMaxPrimitiveCount"I"pipelineOutputOffset"I"pipelineChildrenOffset"I"scanOutputOffset"I"meshGridDimensionsOffset"I"threadgroupOffsetsOffset"I"parentIndicesOffset"I"meshVerticesAndPrimitivesOffset"I"primitiveTopology"I"meshPrimitiveCountsOffset"I"meshPrimitivesCulledOffset"I"meshIndicesOffset"I"unused_1"I"meshPrefixSumOffset"I"outputIndicesOffset"I"drawIndirectArgumentsOffset"I"globalPrimitiveIDsOffset"I"vertexAmplificationCount"I"vertexAmplificationID"I"reservedForDriver"[4I]} _globalMemoryBufferHeader;  // offset 55736, size 128
  ^{AGPMInterface=^^?} m_AGPMInterface;  // offset 55864, size 8
  I minimumState;  // offset 55872, size 4
  I mediumState;  // offset 55876, size 4
  q m_CurrentPerformanceState;  // offset 55880, size 8
  @"NSMutableArray" perfAssertionArray;  // offset 55888, size 8
  {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} powerStateMutex;  // offset 55896, size 64
  @"MTLArchitecture" _architecture;  // offset 55960, size 8
}
  - (void)dealloc;
  - (void).cxx_destruct;
  - (id).cxx_construct;
  - (id)vendorName;
  - (id)newCommandQueue;
  - (id)newIndirectCommandBufferWithDescriptor:(id)a0 maxCommandCount:(unsigned long long)a1 options:(unsigned long long)a2;
  - (?)tileSizeWithSparsePageSize:(long long)a0 textureType:(unsigned long long)a1 pixelFormat:(unsigned long long)a2 sampleCount:(unsigned long long)a3;
  - (id)architecture;
  - (char)areBarycentricCoordsSupported;
  - (char)areProgrammableSamplePositionsSupported;
  - (char)areRasterOrderGroupsSupported;
  - (unsigned long long)argumentBuffersSupport;
  - (id)copyIOSurfaceSharedTextureProperties:(id)a0;
  - (id)counterSets;
  - (long long)currentPerformanceState;
  - (unsigned long long)doubleFPConfig;
  - (id)familyName;
  - (unsigned long long)featureProfile;
  - (unsigned long long)halfFPConfig;
  - (?)heapBufferSizeAndAlignWithLength:(unsigned long long)a0 options:(unsigned long long)a1;
  - (?)heapTextureSizeAndAlignWithDescriptor:(id)a0;
  - (IndirectArgumentBufferCapabilities)indirectArgumentBufferCapabilities;
  - (id)indirectArgumentBufferDecodingData;
  - (char)isASTCPixelFormatsSupported;
  - (char)isDepth24Stencil8PixelFormatSupported;
  - (char)isFramebufferReadSupported;
  - (char)isMagicMipmapSupported;
  - (char)isQuadDataSharingSupported;
  - (char)isVendorSliceCompatibleWithDeploymentTarget:(unsigned int)a0 platform:(unsigned int)a1 sdkVersion:(unsigned int)a2 compilerPluginVersion:(unsigned int)a3;
  - (unsigned long long)maxPredicatedNestingDepth;
  - (unsigned long long)maxThreadgroupMemoryLength;
  - (?)maxThreadsPerThreadgroup;
  - (char)metalAssertionsEnabled;
  - (unsigned long long)minLinearTextureAlignmentForPixelFormat:(unsigned long long)a0;
  - (unsigned long long)minimumTextureBufferAlignmentForPixelFormat:(unsigned long long)a0;
  - (id)motionEstimatorCapabilities;
  - (id)newArgumentEncoderWithLayout:(id)a0;
  - (id)newBinaryLibraryWithOptions:(unsigned long long)a0 url:(id)a1 error:(id *)a2;
  - (id)newBufferWithBytes:(const void *)a0 length:(unsigned long long)a1 options:(unsigned long long)a2;
  - (id)newBufferWithBytesNoCopy:(void *)a0 length:(unsigned long long)a1 options:(unsigned long long)a2 deallocator:(id /* block */)a3;
  - (id)newBufferWithDescriptor:(id)a0;
  - (id)newBufferWithIOSurface:(__IOSurface *)a0;
  - (id)newBufferWithLength:(unsigned long long)a0 options:(unsigned long long)a1;
  - (id)newCommandQueueWithMaxCommandBufferCount:(unsigned long long)a0;
  - (id)newCounterSampleBufferWithDescriptor:(id)a0 error:(id *)a1;
  - (id)newDepthStencilStateWithDescriptor:(id)a0;
  - (id)newFence;
  - (id)newHeapWithDescriptor:(id)a0;
  - (id)newIndirectArgumentBufferLayoutWithStructType:(id)a0;
  - (id)newIndirectCommandBufferWithDescriptor:(id)a0 maxCount:(unsigned long long)a1 options:(unsigned long long)a2;
  - (id)newIndirectComputeCommandEncoderWithBuffer:(id)a0;
  - (id)newIndirectRenderCommandEncoderWithBuffer:(id)a0;
  - (id)newPerformanceStateAssertion:(long long)a0 error:(id *)a1;
  - (id)newRasterizationRateMapWithDescriptor:(id)a0;
  - (void)newRenderPipelineStateWithTileDescriptor:(id)a0 completionHandler:(id /* block */)a1;
  - (id)newRenderPipelineStateWithTileDescriptor:(id)a0 error:(id *)a1;
  - (void)newRenderPipelineStateWithTileDescriptor:(id)a0 options:(unsigned long long)a1 completionHandler:(id /* block */)a2;
  - (id)newRenderPipelineStateWithTileDescriptor:(id)a0 options:(unsigned long long)a1 reflection:(id *)a2 error:(id *)a3;
  - (id)newSamplerStateWithDescriptor:(id)a0;
  - (id)newTextureWithDescriptor:(id)a0;
  - (id)newTextureWithDescriptor:(id)a0 iosurface:(__IOSurface *)a1 plane:(unsigned long long)a2;
  - (id)newTextureWithSurface:(unsigned long long)a0 buffer:(unsigned long long)a1;
  - (id)newVisibleFunctionTableWithDescriptor:(id)a0;
  - (id)productName;
  - (unsigned long long)readWriteTextureSupport;
  - (void)reserveResourceIndicesForResourceType:(unsigned long long)a0 indices:(unsigned long long *)a1 indexCount:(unsigned long long)a2;
  - (unsigned long long)resourcePatchingTypeForResourceType:(unsigned long long)a0;
  - (void)sampleTimestamps:(unsigned long long *)a0 gpuTimestamp:(unsigned long long *)a1;
  - (unsigned long long)samplerReductionModeSupport;
  - (void)setIndirectArgumentBufferDecodingData:(id)a0;
  - (void)setMetalAssertionsEnabled:(char)a0;
  - (unsigned long long)singleFPConfig;
  - (unsigned long long)sparseTexturesSupport;
  - (?)sparseTileSizeWithTextureType:(unsigned long long)a0 pixelFormat:(unsigned long long)a1 sampleCount:(unsigned long long)a2;
  - (char)supportsCMPIndirectCommandBuffers;
  - (char)supportsCommandBufferJump;
  - (char)supportsDynamicAttributeStride;
  - (char)supportsDynamicLibraries;
  - (char)supportsFunctionPointers;
  - (char)supportsGlobalVariableBindingInDylibs;
  - (char)supportsGlobalVariableRelocation;
  - (char)supportsGlobalVariableRelocationCompute;
  - (char)supportsGlobalVariableRelocationRender;
  - (char)supportsInt64;
  - (char)supportsMeshShaders;
  - (char)supportsPrimitiveType:(unsigned long long)a0;
  - (char)supportsProgrammableBlending;
  - (char)supportsPullModelInterpolation;
  - (char)supportsRasterizationRateMapWithLayerCount:(unsigned long long)a0;
  - (char)supportsRayTracingGPUTableUpdateBuffers;
  - (char)supportsSampleCount:(unsigned long long)a0;
  - (char)supportsTLS;
  - (id)targetDeviceArchitecture;
  - (MTLTargetDeviceArch *)targetDeviceInfo;
  - (void)freeVisibleFunctionKey:(void *)a0 keySize:(unsigned long long)a1;
  - (void)freeComputeFunctionKey:(void *)a0 keySize:(unsigned long long)a1;
  - (id)compiler;
  - (void *)computeFunctionKeyWithComputePipelineDescriptor:(id)a0 options:(unsigned long long)a1 keySize:(unsigned long long *)a2;
  - (id)computeVariantWithCompilerOutput:(id)a0 pipelineStatisticsOutput:(id)a1;
  - (id)counters;
  - (void *)fragmentFunctionKeyWithRenderPipelineDescriptor:(id)a0 options:(unsigned long long)a1 previousStateVariant:(id)a2 fragmentKeySize:(unsigned long long *)a3;
  - (id)fragmentVariantWithCompilerOutput:(id)a0 pipelineStatisticsOutput:(id)a1;
  - (void)freeComputeLibraryKey:(void *)a0 libraryKeySize:(unsigned long long)a1;
  - (void)freeFragmentFunctionKey:(void *)a0 fragmentKeySize:(unsigned long long)a1;
  - (void)freeMeshFunctionKey:(void *)a0 meshKeySize:(unsigned long long)a1;
  - (void)freeObjectFunctionKey:(void *)a0 objectKeySize:(unsigned long long)a1;
  - (void)freeTranslatedDriverCompilerOptions:(char * *)a0 compilerOptionsSize:(unsigned long long)a1;
  - (void)freeVertexFunctionKey:(void *)a0 vertexKeySize:(unsigned long long)a1;
  - (char *)getComputeFunctionId:(const void *)a0 compilerOptions:(char * *)a1 compilerOptionsSize:(unsigned long long)a2;
  - (void)getConstantSamplersBitmasks:(unsigned long long * *)a0 uniqueIdentifiers:(unsigned long long * *)a1 constantSamplerCount:(unsigned long long *)a2 forComputeVariant:(id)a3;
  - (void)getConstantSamplersBitmasks:(unsigned long long * *)a0 uniqueIdentifiers:(unsigned long long * *)a1 constantSamplerCount:(unsigned long long *)a2 forVertexVariant:(id)a3 fragmentVariant:(id)a4;
  - (char *)getFragmentFunctionId:(const void *)a0 compilerOptions:(char * *)a1 compilerOptionsSize:(unsigned long long)a2;
  - (char *)getIntersectionFunctionId:(const void *)a0 compilerOptions:(char * *)a1 compilerOptionsSize:(unsigned long long)a2;
  - (char *)getMeshFunctionId:(const void *)a0 compilerOptions:(char * *)a1 compilerOptionsSize:(unsigned long long)a2;
  - (char *)getObjectFunctionId:(const void *)a0 compilerOptions:(char * *)a1 compilerOptionsSize:(unsigned long long)a2;
  - (char *)getVertexFunctionId:(const void *)a0 compilerOptions:(char * *)a1 compilerOptionsSize:(unsigned long long)a2;
  - (char *)getVisibleFunctionId:(const void *)a0 compilerOptions:(char * *)a1 compilerOptionsSize:(unsigned long long)a2;
  - (id)initWithAcceleratorPort:(unsigned int)a0;
  - (unsigned int)initialKernelCommandShmemSize;
  - (unsigned int)initialSegmentListShmemSize;
  - (void *)libraryKeyWithComputePipelineDescriptor:(id)a0 options:(unsigned long long)a1 keySize:(unsigned long long *)a2;
  - (int)llvmVersion;
  - (void *)meshFunctionKeyWithRenderPipelineDescriptor:(id)a0 options:(unsigned long long)a1 nextStageVariant:(id)a2 meshKeySize:(unsigned long long *)a3;
  - (id)newComputePipelineWithDescriptor:(id)a0 variant:(id)a1;
  - (id)newRenderPipelineWithDescriptor:(id)a0 vertexVariant:(id)a1 fragmentVariant:(id)a2;
  - (char * *)newTranslatedDriverCompilerOptions:(id)a0 compilerOptionsSize:(unsigned long long *)a1;
  - (void *)objectFunctionKeyWithRenderPipelineDescriptor:(id)a0 options:(unsigned long long)a1 nextStageVariant:(id)a2 objectKeySize:(unsigned long long *)a3;
  - (id)pipelinePerformanceStatisticsWithComputeVariant:(id)a0 compileTimeOutput:(id)a1;
  - (id)pipelinePerformanceStatisticsWithVertexVariant:(id)a0 fragmentVariant:(id)a1 vertexCompileTimeOutput:(id)a2 fragmentCompileTimeOutput:(id)a3;
  - (void *)vertexFunctionKeyWithRenderPipelineDescriptor:(id)a0 options:(unsigned long long)a1 nextStageVariant:(id)a2 vertexKeySize:(unsigned long long *)a3;
  - (id)vertexVariantWithCompilerOutput:(id)a0 pipelineStatisticsOutput:(id)a1;
  - (void *)visibleFunctionKey:(id)a0 withFunctionDescriptor:(id)a1 keySize:(unsigned long long *)a2;
  - (id)newCNNConvolutionGradientWithDescriptor:(id)a0 convolutionData:(MPSPluginCNNConvolutionData *)a1;
  - (id)newCNNConvolutionWithDescriptor:(id)a0 convolutionData:(MPSPluginCNNConvolutionData *)a1;
  - (id)newCNNDilatedPoolingMaxWithKernelWidth:(unsigned long long)a0 kernelHeight:(unsigned long long)a1 strideInPixelsX:(unsigned long long)a2 strideInPixelsY:(unsigned long long)a3 dilationRateX:(unsigned long long)a4 dilationRateY:(unsigned long long)a5;
  - (id)newCNNNeuronWithNeuronType:(int)a0 neuronParameterA:(float)a1 neuronParameterB:(float)a2 neuronParameterC:(float)a3;
  - (id)newCNNPoolingAverageWithKernelWidth:(unsigned long long)a0 kernelHeight:(unsigned long long)a1 strideInPixelsX:(unsigned long long)a2 strideInPixelsY:(unsigned long long)a3;
  - (id)newCNNPoolingMaxWithKernelWidth:(unsigned long long)a0 kernelHeight:(unsigned long long)a1 strideInPixelsX:(unsigned long long)a2 strideInPixelsY:(unsigned long long)a3;
  - (id)newMatrixMultiplicationWithTransposeLeft:(char)a0 transposeRight:(char)a1 resultRows:(unsigned long long)a2 resultColumns:(unsigned long long)a3 interiorColumns:(unsigned long long)a4 alpha:(double)a5 beta:(double)a6;
  - (id)newMatrixVectorMultiplicationWithTranspose:(char)a0 rows:(unsigned long long)a1 columns:(unsigned long long)a2 alpha:(double)a3 beta:(double)a4;
  - (unsigned int)currentPowerState;
  // InitializeHeapArgs:index:blockSize:  (undecoded encoding 'v32@0:8^{VendorNewTextureDataStruc={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}{?=[6[15{?=IIIISSSSSSSS(?=^{?}Q)}]]}{IntelResourceInfo=IIISSIIIIIIIIIIIIIIICC(?={?=b1b1b1b1b1b1b1b1b1b1b1}S)}}16I24I28': ran out of encoding)
  - (void)terminateDevice;
  // cleanupTextureInfo:  (undecoded encoding 'v24@0:8^{VendorNewTextureDataStruc={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}{?=[6[15{?=IIIISSSSSSSS(?=^{?}Q)}]]}{IntelResourceInfo=IIISSIIIIIIIIIIIIIIICC(?={?=b1b1b1b1b1b1b1b1b1b1b1}S)}}16': ran out of encoding)
  - (void)closelibISAProfilerDynLibrary;
  - (FenceGroupPool *)fenceGroupPool;
  - (void *)fixedHeapAllocator:(unsigned int)a0;
  // generateUUID256:archSubType:  (undecoded encoding 'v28@0:8^{?=[32C]}16I24': ran out of encoding)
  - (ChalKernels *)getCopyKernels;
  - (id)getGlobalMemoryBuffer;
  // getGlobalMemoryBuffer:  (undecoded encoding '@24@0:8^{?=IIIIIIIIIIIIIIIIIIIIIIIIIIII[4I]}16': ran out of encoding)
  // getGlobalMemoryBufferHeader  (undecoded encoding '^{?=IIIIIIIIIIIIIIIIIIIIIIIIIIII[4I]}16@0:8': ran out of encoding)
  - (ChalKernels *)getMsaaCopyKernels;
  - (ChalKernels *)getSIPKernel;
  - (unsigned long long)getScratchPageGPUAddress;
  - (unsigned long long)getUniqueID:(int)a0;
  - (unsigned long long)getUniqueID:(int)a0 clampMax:(unsigned long long)a1;
  - (void)initializeComputeIndirectCommandBuffers;
  - (bool)initializeDevice:(__IOAccelDevice *)a0 sharedRef:(__IOAccelShared *)a1;
  - (char)initializeFixedAllocators;
  - (char)initializeIndirectCommandBuffers;
  - (char)isBinaryFunctionPointersSupported;
  - (bool)isValidPerfAssertionState:(unsigned int)a0;
  - (void)mutexLockForCmdBufJump;
  - (void)mutexUnlockForCmdBufJump;
  - (id)newTextureWithDescriptor:(id)a0 buffer:(id)a1 offset:(unsigned long long)a2 bytesPerRow:(unsigned long long)a3;
  - (id)newTiledTextureWithDescriptor:(id)a0 buffer:(id)a1 offset:(unsigned long long)a2 bytesPerRow:(unsigned long long)a3;
  - (bool)openlibISAProfilerDynLibrary;
  - (void)removePerfAssertionObject:(id)a0;
  - (bool)setPState:(long long)a0;
  - (char)supportsBinaryFunctionPointers;
  - (?)tileSizeWithTextureType:(unsigned long long)a0 pixelFormat:(unsigned long long)a1 sampleCount:(unsigned long long)a2;
  - (void)parsePropertyListFile;
  // textureInfoFromDescriptor:size:args:argsSize:  (undecoded encoding 'v44@0:8@16^Q24^{VendorNewTextureDataStruc={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}{?=[6[15{?=IIIISSSSSSSS(?=^{?}Q)}]]}{IntelResourceInfo=IIISSIIIIIIIIIIIIIIICC(?={?=b1b1b1b1b1b1b1b1b1b1b1}S)}}32I40': ran out of encoding)
@end

@interface MTLIGAccelHeap : MTLIOAccelHeap {
}
  - (id)newBufferWithLength:(unsigned long long)a0 options:(unsigned long long)a1;
  - (id)newTextureWithDescriptor:(id)a0;
  - (id)newBufferWithLength:(unsigned long long)a0 options:(unsigned long long)a1 atOffset:(unsigned long long)a2;
  - (id)newTextureWithDescriptor:(id)a0 atOffset:(unsigned long long)a1;
@end

@interface MTLIGAccelIndirectArgumentEncoder : MTLIOAccelIndirectArgumentEncoder {
  ^{IGAccelIndirectArgumentEncoder=@@IIII*I^{IntelStateHeapAllocator}^{IntelStateHeapAllocator}^{IntelStateHeapAllocator}} _pIGIndirectArgumentEncoder;  // offset 40, size 8
  Q _encodedLength;  // offset 48, size 8
  Q _encodedAlignment;  // offset 56, size 8
}
  - (void)dealloc;
  - (void)setRenderPipelineState:(id)a0 atIndex:(unsigned long long)a1;
  - (unsigned long long)alignment;
  - (void *)constantDataAtIndex:(unsigned long long)a0;
  - (unsigned long long)encodedLength;
  - (void)setArgumentBuffer:(id)a0 offset:(unsigned long long)a1;
  - (void)setBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 withRange:(_NSRange)a2;
  - (void)setComputePipelineState:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setComputePipelineStates:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setRenderPipelineStates:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setSamplerState:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setSamplerStates:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setTexture:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setTextures:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setVisibleFunctionTable:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setVisibleFunctionTables:(const id *)a0 withRange:(_NSRange)a1;
  - (id)initWithLayout:(id)a0 device:(id)a1;
@end

@interface MTLIGAccelIndirectCommandBuffer : MTLIOAccelIndirectCommandBuffer {
  Q _resourceIndex;  // offset 400, size 8
  Q _uniqueIdentifier;  // offset 408, size 8
}
  - (void)dealloc;
  - (unsigned long long)uniqueIdentifier;
  - (unsigned long long)resourceIndex;
  - (id)initWithBuffer:(id)a0 descriptor:(id)a1 maxCommandCount:(unsigned long long)a2;
@end

@interface MTLIGAccelIndirectComputeCommandEncoder : NSObject {
  {sIGICBComputeHeader="common"{sIndirectCommandBufferDebugHeader="headerSize"Q"commandTypes"I"inheritPipelineState"C"inheritBuffers"C"maxVertexBufferBindCount"C"maxFragmentBufferBindCount"C"maxKernelBufferBindCount"C"maxObjectBufferBindCount"C"maxMeshBufferBindCount"C"supportRayTracing"C"supportDynamicAttributeStride"C"maxKernelThreadgroupMemoryBindCount"C"maxObjectThreadgroupMemoryBindCount"C"maxCount"Q}"id"Q"headerSize"I"bufferSize"I"gpuAddress"Q"maxTotalThreadsPerThreadGroup"I""{?="type"b1"inheritPipelineState"b1"inheritArguments"b1"supportsNonUniformDispatch"b1"WaStallBeforePostSyncOpOnGPGPU"b1"telemetry"b1"gtpin"b1"hasDynamicStride"b1""b24}"maxCount"I"maxKernelBindingIndex"I"commandTypes"I"encodeStatus"I"optimizeStatus"I"executionOffset"I"commandHeaderOffset"I"commandHeaderStride"I"commandHeaderSize"I"preambleOffset"I"preambleSize"I"commandOffset"I"commandSize"I"commandStride"I"commandErrorOffset"I"sshBaseOffset"I"sshSize"I"sshBTECount"I"dsbCmdHeaderOffset"I"dshBaseOffset"I"dshSize"I"dshIABSamplerHeapBaseOffset"I"dshIABSamplerHeapSize"I"dshIDTablesBaseOffset"I"dshIDTablesTotalSize"I"dshIDTableCount"I"dshIDTableSize"I"dshIDTableEntrySize"I"dshDataBaseOffset"I"dshPerCommandDataSize"I"dshTotalDataSize"I"scratchPageAddress"Q"initMediaIDLoads"I"lastPatchedEndIndex"I"dshAllocatorID"Q} _header;  // offset 16, size 224
  @"MTLIGAccelDevice" _device;  // offset 240, size 8
  @"MTLIGAccelBuffer" _buffer;  // offset 248, size 8
  ^@ _commandList;  // offset 256, size 8
}
  - (void)dealloc;
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
  - (id)initWithBuffer:(id)a0 device:(id)a1;
  - (id)objectAtIndexSubscript:(unsigned long long)a0;
@end

@interface MTLIGAccelIndirectRenderCommandEncoder : NSObject {
  {sIGIndirectRenderCommandHeader="common"{sIndirectCommandBufferDebugHeader="headerSize"Q"commandTypes"I"inheritPipelineState"C"inheritBuffers"C"maxVertexBufferBindCount"C"maxFragmentBufferBindCount"C"maxKernelBufferBindCount"C"maxObjectBufferBindCount"C"maxMeshBufferBindCount"C"supportRayTracing"C"supportDynamicAttributeStride"C"maxKernelThreadgroupMemoryBindCount"C"maxObjectThreadgroupMemoryBindCount"C"maxCount"Q}"sentinelStart"I"headerSize"I"bufferSize"I"maxVertexBindCount"I"maxFragmentBindCount"I"executionOffset"I"id"Q"gpuAddress"Q"flags"{sICBHeaderFlags="type"b1"inheritArguments"b1"inheritPipeline"b1"telemetry"b1"gtpin"b1"hasEDRAM"b1"hasDynamicStride"b1""b25}"encodeStatus"I"patchStatus"I"optimizeStatus"I"pad1"I"waFlags"{sICBWorkaroundFlags="WaForceCB0ToBeZeroWhenSendingPC"b1"reserved2"b31}"patchOffset"I"patchPsoOffset"I"patchDrawOffset"I"patchDrawStride"I"patchPso"{?="stride"I"vsLength"I"vsOffset"I"hsLength"I"hsOffset"I"dsLength"I"dsOffset"I"psLength"I"psOffset"I}"preambleOffset"I"commandStride"I"commandOffset"I"commandErrorOffset"I"constantOffset"I"constantStride"I"constantVsLength"I"constantVsOffset"I"constantVsBufferOffset"I"constantHsLength"I"constantHsOffset"I"constantHsBufferOffset"I"constantDsLength"I"constantDsOffset"I"constantDsBufferOffset"I"constantPsLength"I"constantPsOffset"I"constantPsBufferOffset"I"constantPsGlobalLength"I"constantPsGlobalOffset"I"constantDsbLength"I"constantDsbOffset"I"pipeControlAddress"Q"sentinelEnd"I} _header;  // offset 16, size 288
  @"MTLIGAccelDevice" _device;  // offset 304, size 8
  @"MTLIGAccelBuffer" _buffer;  // offset 312, size 8
  ^@ _commandList;  // offset 320, size 8
}
  - (void)dealloc;
  - (id)objectAtIndexedSubscript:(unsigned long long)a0;
  - (id)initWithBuffer:(id)a0 device:(id)a1;
  - (id)objectAtIndexSubscript:(unsigned long long)a0;
@end

@interface MTLIGAccelParallelRenderCommandEncoder : MTLIOAccelParallelRenderCommandEncoder {
  {CommandStreamRender="m_streamID"i"m_helpers"{CommandStreamHelpers="m_IOAFResourceList"^{IOAccelResourceList}"m_MTLResourceList"@"MTLResourceList""m_MTLPrivateResourceList"@"MTLResourceList""m_MTLCommandBuffer"@"MTLIOAccelCommandBuffer""m_MTLCommandBufferStorage"^{MTLIOAccelCommandBufferStorage}"m_channel"(IntelSegmentResourceFlags=""{?="isWritten"b1"Channel"b3"isKMDOperation"b1"isInternal"b1}"value"S)"m_segmentSplitThreshold"Q}"m_dbCommand"{CommandStreamDataBuffer="pStartPtr"Q"pCurrentPtr"Q"pEndPtr"Q"GPUoffset"Q"gpuAddress"Q"guardSize"I"startOffset"I"command_id_min"I"command_id_max"I"m_DBClassIndex"i}"m_sideband"{CommandStreamSideband="pStartPtr"Q"pCurrentPtr"Q"pEndPtr"Q"GPUoffset"Q"gpuAddress"Q"guardSize"I"startOffset"I}"m_dbSample"{CommandStreamDataBufferSample="pStartPtr"Q"pCurrentPtr"Q"pEndPtr"Q"GPUoffset"Q"gpuAddress"Q"guardSize"I"startOffset"I"m_sampleBufferResourceListID"I}"resolveLayerCount"S"resolveActions"{sResolveActions=""(?="flags"S""{?="storeColorResolve"b8"storeDepthResolve"b2"storeStencilResolve"b1"storeColorStore"b1})"depthFilter"C"stencilFilter"C}"pResolveResourceDesc"^{sResolveResourceDesc}} intelCommandStream;  // offset 232, size 248
  @"MTLRenderPassDescriptor" mainRenderPassDescriptor;  // offset 480, size 8
  @"MTLRenderPassDescriptor" loadRenderPassDescriptor;  // offset 488, size 8
  @"MTLRenderPassDescriptor" storeRenderPassDescriptor;  // offset 496, size 8
  c hasLoad;  // offset 504, size 1
  c hasStore;  // offset 505, size 1
  c _separateCommits;  // offset 506, size 1
}
  - (void)dealloc;
  - (id).cxx_construct;
  - (char)separateCommits;
  - (void)endEncoding;
  - (id)renderCommandEncoder;
  - (id)renderCommandEncoderWithDescriptor:(id)a0;
  - (void)setColorStoreAction:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setDepthStoreAction:(unsigned long long)a0;
  - (void)setSeparateCommits:(char)a0;
  - (void)setStencilStoreAction:(unsigned long long)a0;
  - (id)initWithCommandBuffer:(id)a0 descriptor:(id)a1;
  - (void)generateRenderPassDescriptors:(id)a0;
@end

@interface MTLIGAccelRenderCommandEncoder : MTLIOAccelRenderCommandEncoder {
  ^v _pIGRenderEncoder;  // offset 120, size 8
  @"MTLIGAccelDevice" _pMTLIGDevice;  // offset 128, size 8
  C _viewportCount;  // offset 136, size 1
  ^v _pIGSampleBuffer;  // offset 144, size 8
  Q tileWidth;  // offset 152, size 8
  Q tileHeight;  // offset 160, size 8
}
  - (void)dealloc;
  - (void)setObjectBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setScissorRect:(?)a0;
  - (void)setTileSamplerStates:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setVertexBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)useHeap:(id)a0 stages:(unsigned long long)a1;
  - (void)setMeshSamplerStates:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setVisibilityResultMode:(unsigned long long)a0 offset:(unsigned long long)a1;
  - (void)useHeaps:(const id *)a0 count:(unsigned long long)a1;
  - (void)addSplitHandler:(id /* block */)a0;
  - (void)dispatchThreadsPerTile:(?)a0;
  - (void)drawIndexedPatches:(unsigned long long)a0 patchIndexBuffer:(id)a1 patchIndexBufferOffset:(unsigned long long)a2 controlPointIndexBuffer:(id)a3 controlPointIndexBufferOffset:(unsigned long long)a4 indirectBuffer:(id)a5 indirectBufferOffset:(unsigned long long)a6;
  - (void)drawIndexedPatches:(unsigned long long)a0 patchStart:(unsigned long long)a1 patchCount:(unsigned long long)a2 patchIndexBuffer:(id)a3 patchIndexBufferOffset:(unsigned long long)a4 controlPointIndexBuffer:(id)a5 controlPointIndexBufferOffset:(unsigned long long)a6 instanceCount:(unsigned long long)a7 baseInstance:(unsigned long long)a8;
  - (void)drawIndexedPrimitives:(unsigned long long)a0 indexCount:(unsigned long long)a1 indexType:(unsigned long long)a2 indexBuffer:(id)a3 indexBufferOffset:(unsigned long long)a4;
  - (void)drawIndexedPrimitives:(unsigned long long)a0 indexCount:(unsigned long long)a1 indexType:(unsigned long long)a2 indexBuffer:(id)a3 indexBufferOffset:(unsigned long long)a4 instanceCount:(unsigned long long)a5;
  - (void)drawIndexedPrimitives:(unsigned long long)a0 indexCount:(unsigned long long)a1 indexType:(unsigned long long)a2 indexBuffer:(id)a3 indexBufferOffset:(unsigned long long)a4 instanceCount:(unsigned long long)a5 baseVertex:(long long)a6 baseInstance:(unsigned long long)a7;
  - (void)drawIndexedPrimitives:(unsigned long long)a0 indexType:(unsigned long long)a1 indexBuffer:(id)a2 indexBufferOffset:(unsigned long long)a3 indirectBuffer:(id)a4 indirectBufferOffset:(unsigned long long)a5;
  - (void)drawMeshThreadgroups:(?)a0 threadsPerObjectThreadgroup:(?)a1 threadsPerMeshThreadgroup:(?)a2;
  - (void)drawMeshThreadgroupsWithIndirectBuffer:(id)a0 indirectBufferOffset:(unsigned long long)a1 threadsPerObjectThreadgroup:(?)a2 threadsPerMeshThreadgroup:(?)a3;
  - (void)drawMeshThreads:(?)a0 threadsPerObjectThreadgroup:(?)a1 threadsPerMeshThreadgroup:(?)a2;
  - (void)drawPatches:(unsigned long long)a0 patchIndexBuffer:(id)a1 patchIndexBufferOffset:(unsigned long long)a2 indirectBuffer:(id)a3 indirectBufferOffset:(unsigned long long)a4;
  - (void)drawPatches:(unsigned long long)a0 patchStart:(unsigned long long)a1 patchCount:(unsigned long long)a2 patchIndexBuffer:(id)a3 patchIndexBufferOffset:(unsigned long long)a4 instanceCount:(unsigned long long)a5 baseInstance:(unsigned long long)a6;
  - (void)drawPrimitives:(unsigned long long)a0 indirectBuffer:(id)a1 indirectBufferOffset:(unsigned long long)a2;
  - (void)drawPrimitives:(unsigned long long)a0 vertexStart:(unsigned long long)a1 vertexCount:(unsigned long long)a2;
  - (void)drawPrimitives:(unsigned long long)a0 vertexStart:(unsigned long long)a1 vertexCount:(unsigned long long)a2 instanceCount:(unsigned long long)a3;
  - (void)drawPrimitives:(unsigned long long)a0 vertexStart:(unsigned long long)a1 vertexCount:(unsigned long long)a2 instanceCount:(unsigned long long)a3 baseInstance:(unsigned long long)a4;
  - (void)endEncoding;
  - (void)executeCommandsInBuffer:(id)a0 indirectBuffer:(id)a1 indirectBufferOffset:(unsigned long long)a2;
  - (void)executeCommandsInBuffer:(id)a0 withRange:(_NSRange)a1;
  - (char)isMemorylessRender;
  - (void)memoryBarrierWithScope:(unsigned long long)a0 afterStages:(unsigned long long)a1 beforeStages:(unsigned long long)a2;
  - (void)sampleCountersInBuffer:(id)a0 atSampleIndex:(unsigned long long)a1 withBarrier:(char)a2;
  - (void)setBlendColorRed:(float)a0 green:(float)a1 blue:(float)a2 alpha:(float)a3;
  - (void)setColorStoreAction:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setCullMode:(unsigned long long)a0;
  - (void)setDepthBias:(float)a0 slopeScale:(float)a1 clamp:(float)a2;
  - (void)setDepthClipMode:(unsigned long long)a0;
  - (void)setDepthStencilState:(id)a0;
  - (void)setDepthStoreAction:(unsigned long long)a0;
  - (void)setFragmentBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setFragmentBufferOffset:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setFragmentBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 withRange:(_NSRange)a2;
  - (void)setFragmentBytes:(const void *)a0 length:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setFragmentSamplerState:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setFragmentSamplerState:(id)a0 lodMinClamp:(float)a1 lodMaxClamp:(float)a2 atIndex:(unsigned long long)a3;
  - (void)setFragmentSamplerStates:(const id *)a0 lodMinClamps:(const float *)a1 lodMaxClamps:(const float *)a2 withRange:(_NSRange)a3;
  - (void)setFragmentSamplerStates:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setFragmentTexture:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setFragmentTexture:(id)a0 atTextureIndex:(unsigned long long)a1 samplerState:(id)a2 atSamplerIndex:(unsigned long long)a3;
  - (void)setFragmentTextures:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setFrontFacingWinding:(unsigned long long)a0;
  - (void)setLineWidth:(float)a0;
  - (void)setMeshBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setMeshBufferOffset:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setMeshBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 withRange:(_NSRange)a2;
  - (void)setMeshBytes:(const void *)a0 length:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setMeshSamplerState:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setMeshSamplerState:(id)a0 lodMinClamp:(float)a1 lodMaxClamp:(float)a2 atIndex:(unsigned long long)a3;
  - (void)setMeshSamplerStates:(const id *)a0 lodMinClamps:(const float *)a1 lodMaxClamps:(const float *)a2 withRange:(_NSRange)a3;
  - (void)setMeshTexture:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setMeshTextures:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setObjectBufferOffset:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setObjectBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 withRange:(_NSRange)a2;
  - (void)setObjectBytes:(const void *)a0 length:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setObjectSamplerState:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setObjectSamplerState:(id)a0 lodMinClamp:(float)a1 lodMaxClamp:(float)a2 atIndex:(unsigned long long)a3;
  - (void)setObjectSamplerStates:(const id *)a0 lodMinClamps:(const float *)a1 lodMaxClamps:(const float *)a2 withRange:(_NSRange)a3;
  - (void)setObjectSamplerStates:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setObjectTexture:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setObjectTextures:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setObjectThreadgroupMemoryLength:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setPrimitiveRestartEnabled:(char)a0 index:(unsigned long long)a1;
  - (void)setProvokingVertexMode:(unsigned long long)a0;
  - (void)setRenderPipelineState:(id)a0;
  - (void)setScissorRects:(const ? *)a0 count:(unsigned long long)a1;
  - (void)setStencilFrontReferenceValue:(unsigned int)a0 backReferenceValue:(unsigned int)a1;
  - (void)setStencilReferenceValue:(unsigned int)a0;
  - (void)setStencilStoreAction:(unsigned long long)a0;
  - (void)setTessellationFactorBuffer:(id)a0 offset:(unsigned long long)a1 instanceStride:(unsigned long long)a2;
  - (void)setTessellationFactorScale:(float)a0;
  - (void)setThreadgroupMemoryLength:(unsigned long long)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setTileBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setTileBufferOffset:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setTileBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 withRange:(_NSRange)a2;
  - (void)setTileBytes:(const void *)a0 length:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setTileSamplerState:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setTileSamplerState:(id)a0 lodMinClamp:(float)a1 lodMaxClamp:(float)a2 atIndex:(unsigned long long)a3;
  - (void)setTileSamplerStates:(const id *)a0 lodMinClamps:(const float *)a1 lodMaxClamps:(const float *)a2 withRange:(_NSRange)a3;
  - (void)setTileTexture:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setTileTextures:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setTriangleFillMode:(unsigned long long)a0;
  - (void)setVertexAmplificationCount:(unsigned long long)a0 viewMappings:(const ? *)a1;
  - (void)setVertexAmplificationMode:(unsigned long long)a0 value:(unsigned long long)a1;
  - (void)setVertexBuffer:(id)a0 offset:(unsigned long long)a1 attributeStride:(unsigned long long)a2 atIndex:(unsigned long long)a3;
  - (void)setVertexBufferOffset:(unsigned long long)a0 atIndex:(unsigned long long)a1;
  - (void)setVertexBufferOffset:(unsigned long long)a0 attributeStride:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setVertexBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 attributeStrides:(const unsigned long long *)a2 withRange:(_NSRange)a3;
  - (void)setVertexBuffers:(const id *)a0 offsets:(const unsigned long long *)a1 withRange:(_NSRange)a2;
  - (void)setVertexBytes:(const void *)a0 length:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setVertexBytes:(const void *)a0 length:(unsigned long long)a1 attributeStride:(unsigned long long)a2 atIndex:(unsigned long long)a3;
  - (void)setVertexSamplerState:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setVertexSamplerState:(id)a0 lodMinClamp:(float)a1 lodMaxClamp:(float)a2 atIndex:(unsigned long long)a3;
  - (void)setVertexSamplerStates:(const id *)a0 lodMinClamps:(const float *)a1 lodMaxClamps:(const float *)a2 withRange:(_NSRange)a3;
  - (void)setVertexSamplerStates:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setVertexTexture:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setVertexTextures:(const id *)a0 withRange:(_NSRange)a1;
  - (void)setViewport:(?)a0;
  - (void)setViewports:(const ? *)a0 count:(unsigned long long)a1;
  - (void)textureBarrier;
  - (unsigned long long)tileHeight;
  - (unsigned long long)tileWidth;
  - (void)updateFence:(id)a0 afterStages:(unsigned long long)a1;
  - (void)useHeap:(id)a0;
  - (void)useHeaps:(const id *)a0 count:(unsigned long long)a1 stages:(unsigned long long)a2;
  - (void)useResource:(id)a0 usage:(unsigned long long)a1;
  - (void)useResource:(id)a0 usage:(unsigned long long)a1 stages:(unsigned long long)a2;
  - (void)useResources:(const id *)a0 count:(unsigned long long)a1 usage:(unsigned long long)a2;
  - (void)useResources:(const id *)a0 count:(unsigned long long)a1 usage:(unsigned long long)a2 stages:(unsigned long long)a3;
  - (void)waitForFence:(id)a0 beforeStages:(unsigned long long)a1;
  - (unsigned long long)getUserRequestedSampleLocations;
  - (void)drawMeshThreadgroups:(?)a0;
  - (void)drawMeshThreadgroupsWithIndirectBuffer:(id)a0 indirectBufferOffset:(unsigned long long)a1;
  - (void)drawMeshThreads:(?)a0;
  - (int)getEncoderType;
  - (TelemetryEncoderNode *)getSampleListHeadTail;
  // getTelemetryPointer  (undecoded encoding '^{IGTelemetryMetal=^^?QQ^{TelemetryStatsMem}QQQQQQQqIQQ{IGTimeConverter=qqqqd^{TelemetryStatsMem}}Qi^{__sFILE}[1024c][1024c][1024c][1024c][1024c]i*I{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}^{_IntelHwCapsInfo}^{_WA_TABLE}IIQ{TelemetrySampleGPU={IntelReportPerfCount=IIII[36I][32C][8I][8I]}{TelemetryGroupPipeStats=QQQQQQQQQQQQ}{TelemetryGroupGPURelative=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{TelemetryGroupGPUAbsolute=QQQQQQQQQ}{TelemetryQueryBuffer=[10Q]QQ[10Q]QQ}[64Q]}{TelemetrySampleMeta={TelemetryGroupReportPerfCount=QQQQQ(?=QQ)QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ(?=QQ)QQQQQQQ(?=QQ)QQQQQQQ}{?=QQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQ{?=QQQQQQQQQQQ}QQQQQQQ}{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQ}{?=QQQQQ(?=[75Q]{?=QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ})}^{SampleBufferMDAPI}}QQqqqIq[9Q][9Q]^{IGMDAPIMetal}I^{CommandStreamPrimary}I^{GLRQueryBufferClientAlloc}*I^{TelemetryStatsMem}BB@II^v}16@0:8': ran out of encoding)
  - (id)initWithCommandBuffer:(id)a0 descriptor:(id)a1 stateDescriptor:(IGContextStateDescriptor *)a2;
  - (void)memoryBarrierWithResources:(const id *)a0 count:(unsigned long long)a1 afterStage:(unsigned long long)a2 beforeStage:(unsigned long long)a3;
  - (void)setTriangleFillMode:(unsigned long long)a0 backFill:(unsigned long long)a1;
  - (void)telemetrySample:(void *)a0 syncBefore:(unsigned int)a1 sampleNow:(unsigned int)a2;
@end

@interface MTLIGAccelTexture : MTLIOAccelTexture {
  {MTLIGAccelTextureInfo="clientSharedROPrivate"^{IOAccelClientSharedROPrivate}"hwSurfaceState"{SGfxRenderSurfaceState=""(?=""{?="Reserved532"b6"MediaBoundaryPixelMode"b2"RenderCacheReadWriteMode"b1"SamplerL2BypassModeDisable"b1"VerticalLineStrideOffset"b1"VerticalLineStride"b1"TileMode"b2"SurfaceHorizontalAlignment"b2"SurfaceVerticalAlignment"b2"SurfaceFormat"b9"Astc_Enable"b1"SurfaceArray"b1"SurfaceType"b3"SurfaceQpitch"b15"Reserved_47"b3"CornerTexelMode"b1"BaseMipLevel"b5"MemoryObjectControlState_Reserved_56"b1"MemoryObjectControlState_IndexToMocsTables"b6"EnableUnormPathInColorPipe"b1"Width"b14"Reserved_78"b2"Height"b14"Reserved_94"b2"SurfacePitch"b18"Reserved_114"b1"StandardTilingModeExtensions"b1"TileAddressMappingMode"b1"Depth"b11"Reserved561"I"MipCount"b4"SurfaceMinLod"b4"MipTailStartLod"b4"Reserved_172"b2"CoherencyType"b1"Reserved_175"b3"TiledResourceMode"b2"EwaDisableForCube"b1"YOffset"b3"Reserved_184"b1"XOffset"b7"Reserved573"b15"YuvInterpolationEnable"b1"Reserved575"b16"ResourceMinLod"b12"Reserved_236"b4"ShaderChannelSelectAlpha"b3"ShaderChannelSelectBlue"b3"ShaderChannelSelectGreen"b3"ShaderChannelSelectRed"b3"Reserved_252"b2"MemoryCompressionEnable"b1"MemoryCompressionMode"b1"SurfaceBaseAddress"Q"QuiltWidth"b5"QuiltHeight"b5"ClearValueAddressEnable"b1"Reserved_331"b53"Reserved590"I"Reserved591"I"Reserved592"I"Reserved593"I}""{?="CubeFaceEnablePositiveZ"b1"CubeFaceEnableNegativeZ"b1"CubeFaceEnablePositiveY"b1"CubeFaceEnableNegativeY"b1"CubeFaceEnablePositiveX"b1"CubeFaceEnableNegativeX"b1"Reserved602"b26"Reserved603"I"Reserved604"I"Reserved605"I"Reserved606"I"Reserved607"I"Reserved608"I"Reserved609"I"Reserved610"Q"Reserved611"Q"Reserved612"I"Reserved613"I"Reserved614"I"Reserved615"I}""{?="Reserved618"I"Reserved619"I"Reserved620"I"Reserved621"I"Reserved_128"I"Reserved623"I"Reserved624"I"Reserved625"I"Reserved626"Q"Reserved627"Q"Reserved628"I"Reserved629"I"Reserved630"I"Reserved631"I}""{?="Reserved634"I"Reserved635"I"Reserved636"I"Reserved637"I"MultisamplePositionPaletteIndex"b3"NumberOfMultisamples"b3"MultisampledSurfaceStorageFormat"b1"RenderTargetViewExtent"b11"MinimumArrayElement"b11"RenderTargetAndSampleUnormRotation"b2"Reserved_159"b1"Reserved645"I"Reserved646"I"Reserved647"I"Reserved648"Q"Reserved649"Q"Reserved650"I"Reserved651"I"Reserved652"I"Reserved653"I}""{?="Reserved656"I"Reserved657"I"Reserved658"I"Reserved659"I"Reserved660"I"Reserved661"I"AuxiliarySurfaceMode"b3"AuxiliarySurfacePitch"b9"Reserved_204"b4"AuxiliarySurfaceQpitch"b15"Reserved_223"b1"Reserved667"I"Reserved668"Q"Reserved669"Q"Reserved670"I"Reserved671"I"Reserved672"I"Reserved673"I}""{?="Reserved676"I"Reserved677"I"Reserved678"I"Reserved679"I"Reserved680"I"Reserved681"I"YOffsetForUOrUvPlane"b14"Reserved_206"b2"XOffsetForUOrUvPlane"b14"HalfPitchForChroma"b1"SeparateUvPlaneEnable"b1"Reserved687"I"Reserved688"Q"Reserved689"b32"YOffsetForVPlane"b14"Reserved_366"b2"XOffsetForVPlane"b14"Reserved_382"b2"Reserved694"I"Reserved695"I"Reserved696"I"Reserved697"I}""{?="Reserved700"I"Reserved701"I"Reserved702"I"Reserved703"I"Reserved704"I"Reserved705"I"Reserved706"I"Reserved707"I"Reserved708"Q"Reserved709"b12"AuxiliarySurfaceBaseAddress"b52"Reserved711"I"Reserved712"I"Reserved713"I"Reserved714"I}""{?="Reserved717"I"Reserved718"I"Reserved719"I"Reserved720"I"Reserved721"I"Reserved722"I"Reserved723"I"Reserved724"I"Reserved725"Q"Reserved726"b21"AuxiliaryTableIndexForMediaCompressedSurface"b11"Reserved728"b32"Reserved729"I"Reserved730"I"Reserved731"I"Reserved732"I}""{?="Reserved735"I"Reserved736"I"Reserved737"I"Reserved738"I"Reserved739"I"Reserved740"I"Reserved741"I"Reserved742"I"Reserved743"Q"Reserved744"Q"Reserved745"b5"ClearColorConversionEnable"b1"ClearColorAddress"b26"ClearColorAddressHigh"b16"Reserved749"b16"Reserved750"I"Reserved751"I}""{?="Reserved754"I"Reserved755"I"Reserved756"I"Reserved757"I"Reserved758"I"Reserved759"I"Reserved760"I"Reserved761"I"Reserved762"Q"Reserved763"Q"Reserved764"I"Reserved765"I"Reserved766"I"Reserved767"I}""{?="Reserved770"I"Reserved771"I"Reserved772"I"Reserved773"I"Reserved774"I"Reserved775"I"Reserved776"I"Reserved777"I"Reserved778"Q"Reserved779"Q"Reserved780"I"Reserved781"I"Reserved782"I"Reserved783"I}""{?="Reserved786"I"Reserved787"I"Reserved788"I"Reserved789"I"Reserved790"I"Reserved791"I"Reserved792"I"Reserved793"I"Reserved794"Q"Reserved795"Q"RedClearColor"I"Reserved797"I"Reserved798"I"Reserved799"I}""{?="Reserved802"I"Reserved803"I"Reserved804"I"Reserved805"I"Reserved806"I"Reserved807"I"Reserved808"I"Reserved809"I"Reserved810"Q"Reserved811"Q"Reserved812"b6"ClearDepthAddressLow"b26"ClearDepthAddressHigh"b16"Reserved815"b16"Reserved816"I"Reserved817"I}""{?="Reserved820"I"Reserved821"I"Reserved822"I"Reserved823"I"Reserved824"I"Reserved825"I"Reserved826"I"Reserved827"I"Reserved828"Q"Reserved829"Q"Reserved830"I"Reserved831"I"Reserved832"I"Reserved_480"I}""{?="Reserved836"I"Reserved837"I"Reserved838"I"Reserved839"I"Reserved840"I"Reserved841"I"Reserved842"I"Reserved843"I"Reserved844"Q"Reserved845"Q"Reserved846"I"GreenClearColor"I"BlueClearColor"I"AlphaClearColor"I}""{?="Reserved852"I"Reserved853"I"Reserved854"I"Reserved855"I"Reserved856"I"Reserved857"I"Reserved858"I"Reserved859"I"Reserved860"Q"Reserved861"Q"Reserved862"I"Reserved_416"I"Reserved864"I"Reserved865"I}""{?="Reserved868"I"Reserved869"I"Reserved870"I"Reserved871"I"Reserved872"I"Reserved873"I"Reserved874"I"Reserved875"I"Reserved876"Q"Reserved877"Q"Reserved878"I"Reserved879"I"Reserved880"I"Reserved881"I}""{?="Overridden884"[12I]"HierarchicalDepthClearValue"f"Reserved886"b32"Reserved887"b32"Reserved888"b32})}"hwSurfaceStateTarget"{SGfxRenderSurfaceState=""(?=""{?="Reserved532"b6"MediaBoundaryPixelMode"b2"RenderCacheReadWriteMode"b1"SamplerL2BypassModeDisable"b1"VerticalLineStrideOffset"b1"VerticalLineStride"b1"TileMode"b2"SurfaceHorizontalAlignment"b2"SurfaceVerticalAlignment"b2"SurfaceFormat"b9"Astc_Enable"b1"SurfaceArray"b1"SurfaceType"b3"SurfaceQpitch"b15"Reserved_47"b3"CornerTexelMode"b1"BaseMipLevel"b5"MemoryObjectControlState_Reserved_56"b1"MemoryObjectControlState_IndexToMocsTables"b6"EnableUnormPathInColorPipe"b1"Width"b14"Reserved_78"b2"Height"b14"Reserved_94"b2"SurfacePitch"b18"Reserved_114"b1"StandardTilingModeExtensions"b1"TileAddressMappingMode"b1"Depth"b11"Reserved561"I"MipCount"b4"SurfaceMinLod"b4"MipTailStartLod"b4"Reserved_172"b2"CoherencyType"b1"Reserved_175"b3"TiledResourceMode"b2"EwaDisableForCube"b1"YOffset"b3"Reserved_184"b1"XOffset"b7"Reserved573"b15"YuvInterpolationEnable"b1"Reserved575"b16"ResourceMinLod"b12"Reserved_236"b4"ShaderChannelSelectAlpha"b3"ShaderChannelSelectBlue"b3"ShaderChannelSelectGreen"b3"ShaderChannelSelectRed"b3"Reserved_252"b2"MemoryCompressionEnable"b1"MemoryCompressionMode"b1"SurfaceBaseAddress"Q"QuiltWidth"b5"QuiltHeight"b5"ClearValueAddressEnable"b1"Reserved_331"b53"Reserved590"I"Reserved591"I"Reserved592"I"Reserved593"I}""{?="CubeFaceEnablePositiveZ"b1"CubeFaceEnableNegativeZ"b1"CubeFaceEnablePositiveY"b1"CubeFaceEnableNegativeY"b1"CubeFaceEnablePositiveX"b1"CubeFaceEnableNegativeX"b1"Reserved602"b26"Reserved603"I"Reserved604"I"Reserved605"I"Reserved606"I"Reserved607"I"Reserved608"I"Reserved609"I"Reserved610"Q"Reserved611"Q"Reserved612"I"Reserved613"I"Reserved614"I"Reserved615"I}""{?="Reserved618"I"Reserved619"I"Reserved620"I"Reserved621"I"Reserved_128"I"Reserved623"I"Reserved624"I"Reserved625"I"Reserved626"Q"Reserved627"Q"Reserved628"I"Reserved629"I"Reserved630"I"Reserved631"I}""{?="Reserved634"I"Reserved635"I"Reserved636"I"Reserved637"I"MultisamplePositionPaletteIndex"b3"NumberOfMultisamples"b3"MultisampledSurfaceStorageFormat"b1"RenderTargetViewExtent"b11"MinimumArrayElement"b11"RenderTargetAndSampleUnormRotation"b2"Reserved_159"b1"Reserved645"I"Reserved646"I"Reserved647"I"Reserved648"Q"Reserved649"Q"Reserved650"I"Reserved651"I"Reserved652"I"Reserved653"I}""{?="Reserved656"I"Reserved657"I"Reserved658"I"Reserved659"I"Reserved660"I"Reserved661"I"AuxiliarySurfaceMode"b3"AuxiliarySurfacePitch"b9"Reserved_204"b4"AuxiliarySurfaceQpitch"b15"Reserved_223"b1"Reserved667"I"Reserved668"Q"Reserved669"Q"Reserved670"I"Reserved671"I"Reserved672"I"Reserved673"I}""{?="Reserved676"I"Reserved677"I"Reserved678"I"Reserved679"I"Reserved680"I"Reserved681"I"YOffsetForUOrUvPlane"b14"Reserved_206"b2"XOffsetForUOrUvPlane"b14"HalfPitchForChroma"b1"SeparateUvPlaneEnable"b1"Reserved687"I"Reserved688"Q"Reserved689"b32"YOffsetForVPlane"b14"Reserved_366"b2"XOffsetForVPlane"b14"Reserved_382"b2"Reserved694"I"Reserved695"I"Reserved696"I"Reserved697"I}""{?="Reserved700"I"Reserved701"I"Reserved702"I"Reserved703"I"Reserved704"I"Reserved705"I"Reserved706"I"Reserved707"I"Reserved708"Q"Reserved709"b12"AuxiliarySurfaceBaseAddress"b52"Reserved711"I"Reserved712"I"Reserved713"I"Reserved714"I}""{?="Reserved717"I"Reserved718"I"Reserved719"I"Reserved720"I"Reserved721"I"Reserved722"I"Reserved723"I"Reserved724"I"Reserved725"Q"Reserved726"b21"AuxiliaryTableIndexForMediaCompressedSurface"b11"Reserved728"b32"Reserved729"I"Reserved730"I"Reserved731"I"Reserved732"I}""{?="Reserved735"I"Reserved736"I"Reserved737"I"Reserved738"I"Reserved739"I"Reserved740"I"Reserved741"I"Reserved742"I"Reserved743"Q"Reserved744"Q"Reserved745"b5"ClearColorConversionEnable"b1"ClearColorAddress"b26"ClearColorAddressHigh"b16"Reserved749"b16"Reserved750"I"Reserved751"I}""{?="Reserved754"I"Reserved755"I"Reserved756"I"Reserved757"I"Reserved758"I"Reserved759"I"Reserved760"I"Reserved761"I"Reserved762"Q"Reserved763"Q"Reserved764"I"Reserved765"I"Reserved766"I"Reserved767"I}""{?="Reserved770"I"Reserved771"I"Reserved772"I"Reserved773"I"Reserved774"I"Reserved775"I"Reserved776"I"Reserved777"I"Reserved778"Q"Reserved779"Q"Reserved780"I"Reserved781"I"Reserved782"I"Reserved783"I}""{?="Reserved786"I"Reserved787"I"Reserved788"I"Reserved789"I"Reserved790"I"Reserved791"I"Reserved792"I"Reserved793"I"Reserved794"Q"Reserved795"Q"RedClearColor"I"Reserved797"I"Reserved798"I"Reserved799"I}""{?="Reserved802"I"Reserved803"I"Reserved804"I"Reserved805"I"Reserved806"I"Reserved807"I"Reserved808"I"Reserved809"I"Reserved810"Q"Reserved811"Q"Reserved812"b6"ClearDepthAddressLow"b26"ClearDepthAddressHigh"b16"Reserved815"b16"Reserved816"I"Reserved817"I}""{?="Reserved820"I"Reserved821"I"Reserved822"I"Reserved823"I"Reserved824"I"Reserved825"I"Reserved826"I"Reserved827"I"Reserved828"Q"Reserved829"Q"Reserved830"I"Reserved831"I"Reserved832"I"Reserved_480"I}""{?="Reserved836"I"Reserved837"I"Reserved838"I"Reserved839"I"Reserved840"I"Reserved841"I"Reserved842"I"Reserved843"I"Reserved844"Q"Reserved845"Q"Reserved846"I"GreenClearColor"I"BlueClearColor"I"AlphaClearColor"I}""{?="Reserved852"I"Reserved853"I"Reserved854"I"Reserved855"I"Reserved856"I"Reserved857"I"Reserved858"I"Reserved859"I"Reserved860"Q"Reserved861"Q"Reserved862"I"Reserved_416"I"Reserved864"I"Reserved865"I}""{?="Reserved868"I"Reserved869"I"Reserved870"I"Reserved871"I"Reserved872"I"Reserved873"I"Reserved874"I"Reserved875"I"Reserved876"Q"Reserved877"Q"Reserved878"I"Reserved879"I"Reserved880"I"Reserved881"I}""{?="Overridden884"[12I]"HierarchicalDepthClearValue"f"Reserved886"b32"Reserved887"b32"Reserved888"b32})}"hwDepthBufferState"{SGfx3dStateDepthBuffer="DWordLength"b8""b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubType"b2"CommandType"b3"SurfacePitch"b18"SurfaceFormat"b3""b1"HierarchicalDepthBufferEnable"b1""b4"StencilWriteEnable"b1"DepthWriteEnable"b1"SurfaceType"b3"SurfaceBaseAddress"b48""b16"Lod"b4"Width"b14"Height"b14""b1"DepthBufferObjectControlState_IndexToMocsTables"b6""b3"MinimumArrayElement"b11"Depth"b11""b26"MipTailStartLOD"b4"TiledResourceMode"b2"SurfaceQpitch"b15""b6"RenderTargetViewExtent"b11}"clearRequirements"[15{sClearRequirements=""(?=""{?="valid"b1"isTiled"b1"isMSAA"b1"isMCS"b1"isColorByteAlign8"b1"isColorByteAlign16"b1"isDepthAligned"b1"isSingleLayer"b1"isWideClearFormat"b1"isWideClearFormatSRGB"b1}"value"S)}]"HWPixelFormat"i"formatInfo"{MTLPixelFormatInfo="name"*"flags"I"castClass"Q"type"(?="normal"{MTLNormalPixelFormatInfo="pixelBytes"Q"componentCount"C"alignment"C"pixelBytesRender"Q"pixelBytesRenderMSAA"Q}"compressed"{MTLCompressedPixelFormatInfo="blockBytes"Q"blockWidth"Q"blockHeight"Q"blockDepth"Q})}"vramRowBytes"I"sysRowBytes"I"surfaceHeight"I"bytesPerTexel"I"blitWidth"I"blitHeight"I"resInfo"{IntelResourceInfo="pitch"I"qpitch"I"pixel_fmt"I"tileMode"S"samples"S"hiz_offset"I"hiz_pitch"I"hiz_qpitch"I"sd_offset"I"sd_pitch"I"ss_offset"I"ss_width"I"ss_height"I"ss_pitch"I"ss_qpitch"I"ccs_offset"I"ccs_pitch"I"ccs_qpitch"I"ccs_format"I"clear_color_offset"I"mapPadPageCount"C"deferFlipCount"C""(?=""{?="isArray"b1"is2d"b1"is3d"b1"isCubemap"b1"isDepthView"b1"isStencilView"b1"isGenMipMap"b1"isGenMipMapFallback"b1"fixedGPUAddress"b1"mapForKernelCPU"b1"isDisplayableIOSurface"b1}"flags"S)}"resourceOffset"Q"planeOffset"Q"pRootTexture"@"MTLIGAccelTexture""relativeLevel"S"relativeLevelRange"S"relativeSlice"S"relativeSliceRange"S"cacheId"Q"IGResourceId"Q"bindlessId"Q"bindlessOffset"I"hizBindCount"I""(?=""{?="canUseSWSwizzle"b1"canSampleHiZ"b1"forceDisableHiZ"b1"hasEDRAM"b1"isSubresource"b1"isTextureWriteable"b1"hasTexViewFmtMismatch"b1}"flags"I)"textureHeader"{?="maps"[6[15{?="gtt_offset"I"vram_offset"I"gtt_rowbytes"I"vram_rowbytes"I"w"S"h"S"w_uncompressed"S"h_uncompressed"S"depth"S"bpp"S"pixel_fmt"S"tile_mode"S""(?="offsetData"^{?}"offsetDataAddr"Q)}]]}} m_Info;  // offset 576, size 4040
  Q _uniqueIdentifier;  // offset 4616, size 8
}
  - (void)dealloc;
  - (id).cxx_construct;
  - (unsigned long long)uniqueIdentifier;
  - (void)getBytes:(void *)a0 bytesPerRow:(unsigned long long)a1 bytesPerImage:(unsigned long long)a2 fromRegion:(?)a3 mipmapLevel:(unsigned long long)a4 slice:(unsigned long long)a5;
  - (void)getBytes:(void *)a0 bytesPerRow:(unsigned long long)a1 fromRegion:(?)a2 mipmapLevel:(unsigned long long)a3;
  - (id)newTextureViewWithPixelFormat:(unsigned long long)a0;
  - (id)newTextureViewWithPixelFormat:(unsigned long long)a0 resourceIndex:(unsigned long long)a1;
  - (id)newTextureViewWithPixelFormat:(unsigned long long)a0 textureType:(unsigned long long)a1 levels:(_NSRange)a2 slices:(_NSRange)a3;
  - (id)newTextureViewWithPixelFormat:(unsigned long long)a0 textureType:(unsigned long long)a1 levels:(_NSRange)a2 slices:(_NSRange)a3 resourceIndex:(unsigned long long)a4;
  - (id)newTextureViewWithPixelFormat:(unsigned long long)a0 textureType:(unsigned long long)a1 levels:(_NSRange)a2 slices:(_NSRange)a3 swizzle:(?)a4;
  - (id)newTextureViewWithPixelFormat:(unsigned long long)a0 textureType:(unsigned long long)a1 levels:(_NSRange)a2 slices:(_NSRange)a3 swizzle:(?)a4 resourceIndex:(unsigned long long)a5;
  - (void)replaceRegion:(?)a0 mipmapLevel:(unsigned long long)a1 slice:(unsigned long long)a2 withBytes:(const void *)a3 bytesPerRow:(unsigned long long)a4 bytesPerImage:(unsigned long long)a5;
  - (void)replaceRegion:(?)a0 mipmapLevel:(unsigned long long)a1 withBytes:(const void *)a2 bytesPerRow:(unsigned long long)a3;
  - (unsigned long long)resourceIndex;
  // initWithDevice:descriptor:iosurface:plane:field:args:argsSize:  (undecoded encoding '@60@0:8@16@24^{__IOSurface=}32I40I44^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}48I56': ran out of encoding)
  // initWithDevice:descriptor:sysMemSize:sysMemRowBytes:vidMemSize:vidMemRowBytes:args:argsSize:  (undecoded encoding '@76@0:8@16@24Q32Q40Q48Q56^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}64I72': ran out of encoding)
  // initWithDevice:surface:buffer:args:argsSize:returnData:returnDataSize:  (undecoded encoding '@56@0:8@16I24I28^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}32I40^{IOAccelGetResourceInfoReturnData=ISSQQQCCCCCC[2C]I[0Q]}44I52': ran out of encoding)
  - (id)initWithTexture:(id)a0 pixelFormat:(unsigned long long)a1;
  - (id)initWithTexture:(id)a0 pixelFormat:(unsigned long long)a1 textureType:(unsigned long long)a2 levels:(_NSRange)a3 slices:(_NSRange)a4;
  - (id)initWithTexture:(id)a0 pixelFormat:(unsigned long long)a1 textureType:(unsigned long long)a2 levels:(_NSRange)a3 slices:(_NSRange)a4 swizzle:(?)a5;
  - (unsigned int)fixedHeapOffset;
  - (unsigned int)fixedHeapOffsetAtIndex:(unsigned long long)a0;
  - (void)generateClearRequirements;
  - (void)generateDepthBufferState;
  - (void)generateSurfaceStateTarget;
  - (unsigned int)hasFixedHeapOffset;
  // initWithBuffer:descriptor:device:sysMemOffset:sysMemRowBytes:vidMemSize:vidMemRowBytes:args:argsSize:isStrideTexture:  (undecoded encoding '@88@0:8@16@24@32Q40Q48Q56Q64^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}72I80c84': ran out of encoding)
  - (id)initWithTexture:(id)a0 pixelFormat:(unsigned long long)a1 resourceIndex:(unsigned long long)a2;
  - (id)initWithTexture:(id)a0 pixelFormat:(unsigned long long)a1 textureType:(unsigned long long)a2 levels:(_NSRange)a3 slices:(_NSRange)a4 resourceIndex:(unsigned long long)a5;
  - (id)initWithTexture:(id)a0 pixelFormat:(unsigned long long)a1 textureType:(unsigned long long)a2 levels:(_NSRange)a3 slices:(_NSRange)a4 swizzle:(?)a5 resourceIndex:(unsigned long long)a6;
  - (char)resolveCCS:(unsigned long long)a0 slice:(unsigned long long)a1 waitForCompletion:(char)a2;
  - (unsigned long long)subresourceID;
  - (char)unlockForCPUAccess:(unsigned int)a0 readOnly:(char)a1;
  - (void)calculateBlitDimensions:(unsigned int)a0;
  // initWithHeap:resource:offset:length:device:descriptor:args:argsSize:  (undecoded encoding '@76@0:8@16@24Q32Q40@48@56^{VendorNewTextureDataStruc={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}{?=[6[15{?=IIIISSSSSSSS(?=^{?}Q)}]]}{IntelResourceInfo=IIISSIIIIIIIIIIIIIIICC(?={?=b1b1b1b1b1b1b1b1b1b1b1}S)}}64I72': ran out of encoding)
  - (void)initializeHWSurfaceState:(id)a0;
  - (bool)isTextureWriteable;
  - (unsigned long long)lockForCPUAccess:(unsigned int *)a0 readOnly:(char)a1 level:(unsigned int)a2 slice:(unsigned int)a3;
@end

@interface MTLIGAccelVisibleFunctionTable : MTLIOAccelVisibleFunctionTable {
  ^{Header=[31Q]II} functionTableHeader;  // offset 320, size 8
  @"MTLIGAccelBuffer" functionTableObject;  // offset 328, size 8
  ^Q functionTableMemory;  // offset 336, size 8
  I functionCount;  // offset 344, size 4
  Q _uniqueIdentifier;  // offset 352, size 8
  Q _resourceIndex;  // offset 360, size 8
  @"MTLIGAccelBuffer" functionTableGlobalBuffer;  // offset 368, size 8
  Q functionTableGlobalBufferOffset;  // offset 376, size 8
  @"MTLIGAccelBuffer" _buffer;  // offset 384, size 8
  Q _bufferOffset;  // offset 392, size 8
  Q _indirectionIndex;  // offset 400, size 8
}
  - (void)dealloc;
  - (unsigned long long)uniqueIdentifier;
  - (id)buffer;
  - (unsigned long long)bufferAddressAtIndex:(unsigned long long)a0;
  - (unsigned long long)bufferOffset;
  - (id)globalBuffer;
  - (unsigned long long)globalBufferOffset;
  - (unsigned long long)gpuAddress;
  - (unsigned long long)resourceIndex;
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
  - (unsigned long long)indirectionIndex;
  - (id)initWithDescriptor:(id)a0 device:(id)a1;
@end

@interface MTLIGComputePipelineState : _MTLComputePipelineState {
  [3^{CHAL_DECODED_BINARY_INFO}] chalDecodedKernelBinaries;  // offset 64, size 24
  B clampMaxWorkGroupSizeTo1024Disable;  // offset 88, size 1
  [3{list<sRelocationNode, std::allocator<sRelocationNode>>="__end_"{__list_node_base<sRelocationNode, void *>="__prev_"^v"__next_"^v}"__size_alloc_"{__compressed_pair<unsigned long, std::allocator<std::__list_node<sRelocationNode, void *>>>="__value_"Q}}] mRelocationMap;  // offset 96, size 72
  [3B] mRelocationEnable;  // offset 168, size 3
  [3B] mRelocationHasFixedHeapOffset;  // offset 171, size 3
  [3B] mRelocationHasBarriers;  // offset 174, size 3
  i mSIMDSelect;  // offset 180, size 4
  * mRelocationISH;  // offset 184, size 8
  I mRelocationISHSize;  // offset 192, size 4
  I mRelocationScratchSize;  // offset 196, size 4
  I mRelocationPrivateMemorySize;  // offset 200, size 4
  B mRelocationUsesFixedHeaps;  // offset 204, size 1
  B mRelocationSupportsAddingBinaryFunctions;  // offset 205, size 1
  Q mRelocationMaxCallStackDepth;  // offset 208, size 8
  B mMainHasVisibleFunctions;  // offset 216, size 1
  B mMainHasFunctionPtrCall;  // offset 217, size 1
  [3B] mMainHasFixedHeapOffset;  // offset 218, size 3
  [3I] mMainFixedHeapOffset;  // offset 224, size 12
  [3I] mMainFixedHeapSize;  // offset 236, size 12
  I mMainRelocationCount;  // offset 248, size 4
  I mMainSymbolCount;  // offset 252, size 4
  @"NSArray" mDynamicLibraries;  // offset 256, size 8
  I mFunctionCount;  // offset 264, size 4
  I mBinaryFunctionCount;  // offset 268, size 4
  I mDynamicLibraryCount;  // offset 272, size 4
  ^{sFunctionLibraryDecodeInfo=BBBBBB[3B][3I][3I][3B][3I]BI[32I]QI[3^{CHAL_DECODED_BINARY_INFO}]QI^v^v^{?}} chalDecodedDynamicFunctions;  // offset 280, size 8
  I mFunctionLibraryCount;  // offset 288, size 4
  I mFunctionLibraryDecodeIndex;  // offset 292, size 4
  [3{list<unsigned int, std::allocator<unsigned int>>="__end_"{__list_node_base<unsigned int, void *>="__prev_"^v"__next_"^v}"__size_alloc_"{__compressed_pair<unsigned long, std::allocator<std::__list_node<unsigned int, void *>>>="__value_"Q}}] mTopLevelLibraryList;  // offset 296, size 72
  ^v functionHandleSet;  // offset 368, size 8
  [3^v] functionSymbols;  // offset 376, size 24
  Q mHashComputePipelineID;  // offset 400, size 8
  B mSupportIndirectCommandBuffers;  // offset 408, size 1
  * mPsoAddress;  // offset 416, size 8
  Q mPsoGpuAddress;  // offset 424, size 8
  I mPsoSize;  // offset 432, size 4
  I mPsoNeedSLM;  // offset 436, size 4
  @"MTLIGAccelBuffer" mPsoBuffer;  // offset 440, size 8
  I mPsoHeapOffset;  // offset 448, size 4
  Q mIndirectionIndex;  // offset 456, size 8
  I mDynamicStrideMask;  // offset 464, size 4
  @"MTLIGAccelDevice" mDevice;  // offset 472, size 8
  @"MTLIGComputePipelineState" mParentPipeline;  // offset 480, size 8
  Q _staticThreadgroupMemoryLength;  // offset 488, size 8
  Q _maxTotalThreadsPerThreadgroup;  // offset 496, size 8
  Q _threadExecutionWidth;  // offset 504, size 8
  @"MTLComputePipelineDescriptor" mDescriptor;  // offset 512, size 8
  I mThreadsPerSubSlice;  // offset 520, size 4
  I mMaxWorkGroupSize;  // offset 524, size 4
  Q mPipelineUniqueIdentifier;  // offset 528, size 8
  Q mResourceIndex;  // offset 536, size 8
  Q mPsoAllocatedSize;  // offset 544, size 8
}
  - (void)dealloc;
  - (void).cxx_destruct;
  - (id).cxx_construct;
  - (unsigned long long)uniqueIdentifier;
  - (unsigned long long)allocatedSize;
  - (id)descriptor;
  - (id)functionHandleWithFunction:(id)a0;
  - (unsigned int)getComputeKernelTelemetryID;
  - (unsigned long long)maxTotalThreadsPerThreadgroup;
  - (id)newComputePipelineStateWithAdditionalBinaryFunctions:(id)a0 error:(id *)a1;
  - (unsigned long long)resourceIndex;
  - (unsigned long long)staticThreadgroupMemoryLength;
  - (unsigned long long)threadExecutionWidth;
  - (id)initWithDevice:(id)a0 pipelineStateDescriptor:(id)a1;
  - (char)allowFixedHeap:(void *)a0;
  - (char)storeCompilerOutput:(id)a0 descriptor:(id)a1;
  - (void)processGlobalBindingsVariables:(sFunctionLibraryDecodeInfo *)a0;
  - (char)addMainFunctionsToFixedHeap;
  - (char)addToFixedHeap:(CHAL_DECODED_BINARY_INFO * *)a0 fixedOffsets:(unsigned int *)a1 fixedSizes:(unsigned int *)a2 hasFixedOffset:(bool *)a3 hasVisibleFunctions:(bool *)a4 hasFunctionPtrCall:(bool *)a5;
  - (sFunctionLibraryDecodeInfo *)allocateDecodedFunctionLibaryData:(unsigned int)a0 parentData:(sFunctionLibraryDecodeInfo *)a1 parentCount:(unsigned int)a2;
  - (char)allocateSymbolMaps;
  - (char)buildLinkNodeResources;
  - (char)buildLinkNodesWithLibraries:(unsigned int)a0 nextOffset:(unsigned int *)a1;
  - (char)buildLinkNodesWithVariant:(id)a0;
  - (unsigned int)calculateGlobalVarRelocationBufferSize:(id)a0;
  - (char)calculateHeapSpace:(unsigned int *)a0 scratchSize:(unsigned int *)a1 privateSize:(unsigned int *)a2;
  - (void)calculateMaxMemoryInBinary:(void *)a0 kernPrivateSize:(unsigned int *)a1 funcPrivateSize:(unsigned int *)a2;
  - (void)calculateMaxPrivateMemInLibraries:(unsigned int *)a0 funcPrivateSize:(unsigned int *)a1;
  - (char)createFunctionHandle:(id)a0 kernelHeapOffset:(unsigned int)a1;
  - (char)decodeDynamicLibraries:(id)a0;
  - (char)decodeFunctions:(id)a0 isDynamic:(char)a1;
  - (char)decodeMainFunctionSymbols;
  - (void)dumpNodesWithString:(const char *)a0;
  - (CHAL_DECODED_BINARY_INFO * *)findMainEntryPointWithVariant:(id)a0;
  - (void *)findSymbolInFunctionLibraries:(const char *)a0 simdWidth:(unsigned int)a1 symbolEntry:(? * *)a2 libraryIndex:(unsigned int *)a3 modulePtr:(void *)a4;
  - (void)functionAttributeDataWithName:(const char *)a0 binaryInfo:(void *)a1 simdWidth:(unsigned int)a2 scratchSize:(unsigned int *)a3 privateSize:(unsigned int *)a4 hasBarrier:(bool *)a5;
  - (id)getCompilerOutput;
  - (id)initWithAdditionalFunctions:(id)a0 parentPipeline:(id)a1 error:(id *)a2;
  - (unsigned int)loadInsertLibraries:(id)a0;
  - (unsigned int)mainSymbolCount:(void *)a0;
  - (char)overrideDecodedKernelBinaries;
  - (char)patchImmediateConstantFunctionPointers:(char *)a0 decodedBinary:(void *)a1;
  - (char)patchInstructionStateHeap;
  - (char)processGlobalRelocationVariables:(sFunctionLibraryDecodeInfo *)a0 libraryIndex:(unsigned int)a1 globalVariableRelocations:(id)a2 modulePtr:(void *)a3;
  // processMaxCallStackDepthNodeWithName:dstNode:simdWidth:  (undecoded encoding 'c36@0:8r*16^{sRelocationDst=^{CHAL_DECODED_BINARY_INFO}{SRelocEntry=IIB[1024c]}I}24I32': ran out of encoding)
  // processPrivateMemoryNodeWithName:dstNode:simdWidth:  (undecoded encoding 'c36@0:8r*16^{sRelocationDst=^{CHAL_DECODED_BINARY_INFO}{SRelocEntry=IIB[1024c]}I}24I32': ran out of encoding)
  - (char)processRelocationWithVariant:(id)a0 descriptor:(id)a1;
  // processSymbolEntryInFunctionLibraries:simdWidth:dstNode:offset:callStackDepth:currentLibraryIndex:  (undecoded encoding 'c56@0:8r*16I24^{sRelocationDst=^{CHAL_DECODED_BINARY_INFO}{SRelocEntry=IIB[1024c]}I}28^I36Q44I52': ran out of encoding)
  - (void)pruneCompilerOutput:(unsigned long long)a0;
  - (void)releaseDecodedFunctionLibaryData:(sFunctionLibraryDecodeInfo *)a0 count:(unsigned int)a1;
  - (void)releaseSymbolMaps;
  - (char)requiresRelocation:(id)a0 desc:(id)a1;
  - (void)selectBestSIMD;
  - (void)updatePSOAllocatedSize:(unsigned long long)a0;
  - (char)updateSymbolMap:(sFunctionLibraryDecodeInfo *)a0 libraryIndex:(unsigned int)a1;
  - (char)updateSymbolMapWithGlobalVariables:(sFunctionLibraryDecodeInfo *)a0 libraryIndex:(unsigned int)a1 globalVariableRelocations:(id)a2;
  - (char)updateSymbolMapWithSymbolName:(sFunctionLibraryDecodeInfo *)a0 libraryIndex:(unsigned int)a1 symbolName:(char *)a2 symbolEntryIndex:(unsigned int)a3 modulePtr:(void *)a4;
@end

@interface MTLIGDepthStencilState : _MTLDepthStencilState {
  {SGfx3dStateWmDepthStencil="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"DepthBufferWriteEnable"b1"DepthTestEnable"b1"StencilBufferWriteEnable"b1"StencilTestEnable"b1"DoubleSidedStencilEnable"b1"DepthTestFunction"b3"StencilTestFunction"b3"BackFaceStencilPassDepthPassOp"b3"BackFaceStencilPassDepthFailOp"b3"BackFaceStencilFailOp"b3"BackFaceStencilTestFunction"b3"StencilPassDepthPassOp"b3"StencilPassDepthFailOp"b3"StencilFailOp"b3"BackFaceStencilWriteMask"b8"BackFaceStencilTestMask"b8"StencilWriteMask"b8"StencilTestMask"b8"BackFaceStencilReferenceValue"b8"StencilReferenceValue"b8"Reserved_112"b16} depthStencilState;  // offset 24, size 16
  Q hashDepthStencilID;  // offset 40, size 8
}
  - (id)initWithDevice:(id)a0 depthStencilDescriptor:(id)a1;
  - (char)initializeDepthStencilState:(id)a0;
@end

@interface MTLIGFunctionHandle : _MTLFunctionHandle {
  Q _heapOffset;  // offset 32, size 8
}
  - (void)dealloc;
  - (unsigned long long)heapOffset;
  - (id)initWithFunction:(id)a0 kernelHeapOffset:(unsigned long long)a1;
@end

@interface MTLIGFunctionVariant : MTLFunctionVariant {
  @"NSObject<OS_dispatch_data>" mCompilerOutputMap;  // offset 32, size 8
  ^v mCompilerOutputData;  // offset 40, size 8
  Q mCompilerOutputSize;  // offset 48, size 8
  {unique_ptr<AIR::SCompilerOutputVertexShader, AIR::Serialization::uniqueFree<AIR::SCompilerOutputVertexShader>>="__ptr_"{__compressed_pair<AIR::SCompilerOutputVertexShader *, AIR::Serialization::uniqueFree<AIR::SCompilerOutputVertexShader>>="__value_"^{SCompilerOutputVertexShader}}} mVsCompilerSerialOut;  // offset 56, size 8
  {unique_ptr<AIR::SCompilerOutputPixelShader, AIR::Serialization::uniqueFree<AIR::SCompilerOutputPixelShader>>="__ptr_"{__compressed_pair<AIR::SCompilerOutputPixelShader *, AIR::Serialization::uniqueFree<AIR::SCompilerOutputPixelShader>>="__value_"^{SCompilerOutputPixelShader}}} mPsCompilerSerialOut;  // offset 64, size 8
  {unique_ptr<AIR::SCompilerOutputHullShader, AIR::Serialization::uniqueFree<AIR::SCompilerOutputHullShader>>="__ptr_"{__compressed_pair<AIR::SCompilerOutputHullShader *, AIR::Serialization::uniqueFree<AIR::SCompilerOutputHullShader>>="__value_"^{SCompilerOutputHullShader}}} mHsCompilerSerialOut;  // offset 72, size 8
  {unique_ptr<AIR::SCompilerOutputDomainShader, AIR::Serialization::uniqueFree<AIR::SCompilerOutputDomainShader>>="__ptr_"{__compressed_pair<AIR::SCompilerOutputDomainShader *, AIR::Serialization::uniqueFree<AIR::SCompilerOutputDomainShader>>="__value_"^{SCompilerOutputDomainShader}}} mDsCompilerSerialOut;  // offset 80, size 8
  {MTLIGCompilerStatisticsRec="kernelBinary"^v"kernelBinarySize"I"compileTimeInMilliSeconds"I"SIMDSize"C"threadMem"I} stats;  // offset 88, size 24
  I inlineSamplerBindfulOffset;  // offset 112, size 4
  [16I] inlineSamplerBindlessOffsets;  // offset 116, size 64
  I inlineSamplerBindlessMask;  // offset 180, size 4
  [16I] inlineSamplerLocationIndex;  // offset 184, size 64
  Q inlineSamplerSzAllocated;  // offset 248, size 8
  B inlineConstantEnable;  // offset 256, size 1
  I inlineConstantPushOffset;  // offset 260, size 4
  Q inlineConstantStatelessAddress;  // offset 264, size 8
  Q inlineConstantSzAllocated;  // offset 272, size 8
  {IGVertexShaderInfo="_vptr$ShaderInfo"^^?"m_pKernelDescriptor"^v"m_pKernelDescriptorHigh"^v"m_pKernelDescriptorHighLocal"^v"m_pKernelOutput"^v"m_pKernelOutputHigh"^v"m_pBTILayout"^v"m_isValid"B"m_threadCount"I"m_scratchSize"I"m_scratchSizeAligned"I"m_perThreadScratchSpace"I"m_perThreadScratchSizeExp"I"m_kernelSize"I"m_kernelSizeAligned"I"m_constantBuffer0ReadLength"I"m_constantBuffer1ReadLength"I"m_constantBuffer2ReadLength"I"m_constantBuffer3ReadLength"I"m_numConstantDecls"I"m_maxConstantHandle"I"m_constantDeclMask"Q"m_pKernelProgramPtr"^v"m_kernelProgramSize"I"m_simplePushCount"I"m_gtpinShaderInfo"{gtpinShaderInformation_s="kernelId"Q"kernelProgramSize"I"pKernelProgram"*}"m_inlineSamplerStateInfo"{inlineSamplerStateInfo_s="inlineSamplerBindlessOffsets"^I"inlineSamplerBindlessMask"I"inlineSamplerLocationIndex"^I}"m_indirectionEnableMask"I"m_indirectionBufferIndex"[3I]} vsInfo;  // offset 280, size 200
  {IGPixelShaderInfo="_vptr$ShaderInfo"^^?"m_pKernelDescriptor"^v"m_pKernelDescriptorHigh"^v"m_pKernelDescriptorHighLocal"^v"m_pKernelOutput"^v"m_pKernelOutputHigh"^v"m_pBTILayout"^v"m_isValid"B"m_threadCount"I"m_scratchSize"I"m_scratchSizeAligned"I"m_perThreadScratchSpace"I"m_perThreadScratchSizeExp"I"m_kernelSize"I"m_kernelSizeAligned"I"m_constantBuffer0ReadLength"I"m_constantBuffer1ReadLength"I"m_constantBuffer2ReadLength"I"m_constantBuffer3ReadLength"I"m_numConstantDecls"I"m_maxConstantHandle"I"m_constantDeclMask"Q"m_pKernelProgramPtr"^v"m_kernelProgramSize"I"m_simplePushCount"I"m_gtpinShaderInfo"{gtpinShaderInformation_s="kernelId"Q"kernelProgramSize"I"pKernelProgram"*}"m_inlineSamplerStateInfo"{inlineSamplerStateInfo_s="inlineSamplerBindlessOffsets"^I"inlineSamplerBindlessMask"I"inlineSamplerLocationIndex"^I}"m_indirectionEnableMask"I"m_indirectionBufferIndex"[3I]"m_pPsKernelProgramPtr"[3^v]"m_PsKernelProgramSize"[3I]"m_gtpinPixelShaderSimdInfo"[3{gtpinShaderInformation_s="kernelId"Q"kernelProgramSize"I"pKernelProgram"*}]} psInfo;  // offset 480, size 312
  {IGHullShaderInfo="_vptr$ShaderInfo"^^?"m_pKernelDescriptor"^v"m_pKernelDescriptorHigh"^v"m_pKernelDescriptorHighLocal"^v"m_pKernelOutput"^v"m_pKernelOutputHigh"^v"m_pBTILayout"^v"m_isValid"B"m_threadCount"I"m_scratchSize"I"m_scratchSizeAligned"I"m_perThreadScratchSpace"I"m_perThreadScratchSizeExp"I"m_kernelSize"I"m_kernelSizeAligned"I"m_constantBuffer0ReadLength"I"m_constantBuffer1ReadLength"I"m_constantBuffer2ReadLength"I"m_constantBuffer3ReadLength"I"m_numConstantDecls"I"m_maxConstantHandle"I"m_constantDeclMask"Q"m_pKernelProgramPtr"^v"m_kernelProgramSize"I"m_simplePushCount"I"m_gtpinShaderInfo"{gtpinShaderInformation_s="kernelId"Q"kernelProgramSize"I"pKernelProgram"*}"m_inlineSamplerStateInfo"{inlineSamplerStateInfo_s="inlineSamplerBindlessOffsets"^I"inlineSamplerBindlessMask"I"inlineSamplerLocationIndex"^I}"m_indirectionEnableMask"I"m_indirectionBufferIndex"[3I]} hsInfo;  // offset 792, size 200
  {IGDomainShaderInfo="_vptr$ShaderInfo"^^?"m_pKernelDescriptor"^v"m_pKernelDescriptorHigh"^v"m_pKernelDescriptorHighLocal"^v"m_pKernelOutput"^v"m_pKernelOutputHigh"^v"m_pBTILayout"^v"m_isValid"B"m_threadCount"I"m_scratchSize"I"m_scratchSizeAligned"I"m_perThreadScratchSpace"I"m_perThreadScratchSizeExp"I"m_kernelSize"I"m_kernelSizeAligned"I"m_constantBuffer0ReadLength"I"m_constantBuffer1ReadLength"I"m_constantBuffer2ReadLength"I"m_constantBuffer3ReadLength"I"m_numConstantDecls"I"m_maxConstantHandle"I"m_constantDeclMask"Q"m_pKernelProgramPtr"^v"m_kernelProgramSize"I"m_simplePushCount"I"m_gtpinShaderInfo"{gtpinShaderInformation_s="kernelId"Q"kernelProgramSize"I"pKernelProgram"*}"m_inlineSamplerStateInfo"{inlineSamplerStateInfo_s="inlineSamplerBindlessOffsets"^I"inlineSamplerBindlessMask"I"inlineSamplerLocationIndex"^I}"m_indirectionEnableMask"I"m_indirectionBufferIndex"[3I]} dsInfo;  // offset 992, size 200
  Q variantID;  // offset 1192, size 8
  Q kernelPointer1;  // offset 1200, size 8
  Q kernelPointer2;  // offset 1208, size 8
  Q kernelPointer3;  // offset 1216, size 8
  Q kernelSizeAllocated;  // offset 1224, size 8
  Q scratchPointer1;  // offset 1232, size 8
  Q scratchPointer2;  // offset 1240, size 8
  Q scratchSpaceAllocated;  // offset 1248, size 8
  * kernelCPUAddress1;  // offset 1256, size 8
  * kernelCPUAddress2;  // offset 1264, size 8
  * kernelCPUAddress3;  // offset 1272, size 8
  I kernelSpace1;  // offset 1280, size 4
  I kernelSpace2;  // offset 1284, size 4
  I kernelSpace3;  // offset 1288, size 4
  B requiresRelocation;  // offset 1292, size 1
}
  - (void)dealloc;
  - (void).cxx_destruct;
  - (id).cxx_construct;
  // extractHSCompilerOutput:device:  (undecoded encoding 'v32@0:8^{IGHullShaderInfo=^^?^v^v^v^v^v^vBIIIIIIIIIIIIIQ^vII{gtpinShaderInformation_s=QI*}{inlineSamplerStateInfo_s=^II^I}I[3I]}16@24': ran out of encoding)
  // extractVSCompilerOutput:device:  (undecoded encoding 'v32@0:8^{IGVertexShaderInfo=^^?^v^v^v^v^v^vBIIIIIIIIIIIIIQ^vII{gtpinShaderInformation_s=QI*}{inlineSamplerStateInfo_s=^II^I}I[3I]}16@24': ran out of encoding)
  // extractDSCompilerOutput:device:  (undecoded encoding 'v32@0:8^{IGDomainShaderInfo=^^?^v^v^v^v^v^vBIIIIIIIIIIIIIQ^vII{gtpinShaderInformation_s=QI*}{inlineSamplerStateInfo_s=^II^I}I[3I]}16@24': ran out of encoding)
  // extractPSCompilerOutput:device:  (undecoded encoding 'v32@0:8^{IGPixelShaderInfo=^^?^v^v^v^v^v^vBIIIIIIIIIIIIIQ^vII{gtpinShaderInformation_s=QI*}{inlineSamplerStateInfo_s=^II^I}I[3I][3^v][3I][3{gtpinShaderInformation_s=QI*}]}16@24': ran out of encoding)
  - (char)allocateIndirectWithDevice:(id)a0 kernelProgram1:(void *)a1 kernelSize1:(unsigned int)a2 kernelProgram2:(void *)a3 kernelSize2:(unsigned int)a4 kernelProgram3:(void *)a5 kernelSize3:(unsigned int)a6 scratchSize1:(unsigned int)a7 scratchSize2:(unsigned int)a8;
  - (bool)generateInlineConstantWithDevice:(id)a0 functionType:(unsigned int)a1;
  // generateInlineSamplerHash:samplerStates:  (undecoded encoding 'I28@0:8I16^{IGAlignedSamplerTable={SGfxSamplerState=b1b13b3b3b2b5b2b1b1b1b1b3b1b2b1b12b12b1b1b1b1b2b18b8b3b3b3b1b1b2b1b1b1b1b1b1b3b2b8}[4I]}20': ran out of encoding)
  - (const void *)getCompilerOutputData;
  - (id)getCompilerOutputMap;
  - (unsigned long long)getCompilerOutputSize;
  - (unsigned int)getFreeSamplerSlot:(unsigned int)a0;
  - (char)getInlineConstantData:(unsigned int)a0 constantSize:(unsigned int *)a1 constantData:(void * *)a2 constantPushOffset:(unsigned int *)a3;
  - (id)initWithCompilerOutput:(id)a0 device:(id)a1;
  - (bool)isPostTessellationVertexFunction;
  - (void)generateInlineSamplerWithDevice:(id)a0 samplerMask:(unsigned long long)a1 samplerStates:(const unsigned long long *)a2 functionType:(int)a3 isPosh:(bool)a4;
  - (unsigned int)getSamplerBindingIndex:(int)a0 isPosh:(bool)a1 inputIndex:(unsigned int)a2;
@end

@interface MTLIGIndirectArgumentBufferLayout : _MTLIndirectArgumentBufferLayout {
  ^{IGAccelIndirectArgumentBufferLayout=^Q^I^I^I^IQ^^{IGArgumentElement}} _pIGIndirectArgumentBufferLayout;  // offset 16, size 8
  I argumentIndexCount;  // offset 24, size 4
  I argumentEncodeCount;  // offset 28, size 4
  I encodedLength;  // offset 32, size 4
  I encodedAlignment;  // offset 36, size 4
  Q encoderLayoutId;  // offset 40, size 8
  ^{IGArgumentElement=IIII{?=b2b1b1}} arguments;  // offset 48, size 8
}
  - (void)dealloc;
  - (unsigned long long)uniqueIdentifierForComputePipelineAtIndex:(unsigned long long)a0 inIndirectArgumentBuffer:(id)a1 atOffset:(unsigned long long)a2;
  - (unsigned long long)uniqueIdentifierForIndirectCommandBufferAtIndex:(unsigned long long)a0 inIndirectArgumentBuffer:(id)a1 atOffset:(unsigned long long)a2;
  - (unsigned long long)uniqueIdentifierForRenderPipelineAtIndex:(unsigned long long)a0 inIndirectArgumentBuffer:(id)a1 atOffset:(unsigned long long)a2;
  - (unsigned long long)uniqueIdentifierForSamplerAtIndex:(unsigned long long)a0 inIndirectArgumentBuffer:(id)a1 atOffset:(unsigned long long)a2;
  - (unsigned long long)uniqueIdentifierForTextureAtIndex:(unsigned long long)a0 inIndirectArgumentBuffer:(id)a1 atOffset:(unsigned long long)a2;
  - (unsigned long long)uniqueIdentifierForVisibleFunctionTableAtIndex:(unsigned long long)a0 inIndirectArgumentBuffer:(id)a1 atOffset:(unsigned long long)a2;
  - (void *)virtualAddressForBufferAtIndex:(unsigned long long)a0 inIndirectArgumentBuffer:(id)a1 atOffset:(unsigned long long)a2;
  - (void)dumpLayoutData;
  - (id)initWithStructType:(id)a0 device:(id)a1;
@end

@interface MTLIGIndirectComputeCommand : NSObject {
  ^{IGAccelIndirectComputeCommandEncoder=*^{sIGICBComputeHeader}^{sIGICBComputeCommandHeader}Q} _pIndirectComputeEncoder;  // offset 8, size 8
}
  - (void)dealloc;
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
  - (id)initWithIndex:(unsigned long long)a0 buffer:(id)a1 header:(sIGICBComputeHeader *)a2 device:(id)a3;
  - (unsigned long long)threadgroupMemoryLengthArguments:(unsigned long long)a0;
@end

@interface MTLIGIndirectRenderCommand : _MTLIndirectRenderCommand {
  ^{IGAccelIndirectRenderCommandEncoder=@*^{sIGIndirectRenderCommandHeader}^{sIGIndirectRenderCommand}*^{sIGPatchDrawData}Q*****} _pIndirectRenderEncoder;  // offset 8, size 8
}
  - (void)dealloc;
  - (void)setVertexBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (id)drawArguments;
  - (id)drawIndexedArguments;
  - (void)drawIndexedPatches:(unsigned long long)a0 patchStart:(unsigned long long)a1 patchCount:(unsigned long long)a2 patchIndexBuffer:(id)a3 patchIndexBufferOffset:(unsigned long long)a4 controlPointIndexBuffer:(id)a5 controlPointIndexBufferOffset:(unsigned long long)a6 instanceCount:(unsigned long long)a7 baseInstance:(unsigned long long)a8 tessellationFactorBuffer:(id)a9 tessellationFactorBufferOffset:(unsigned long long)a10 tessellationFactorBufferInstanceStride:(unsigned long long)a11;
  - (id)drawIndexedPatchesArguments;
  - (void)drawIndexedPrimitives:(unsigned long long)a0 indexCount:(unsigned long long)a1 indexType:(unsigned long long)a2 indexBuffer:(id)a3 indexBufferOffset:(unsigned long long)a4 instanceCount:(unsigned long long)a5 baseVertex:(long long)a6 baseInstance:(unsigned long long)a7;
  - (void)drawPatches:(unsigned long long)a0 patchStart:(unsigned long long)a1 patchCount:(unsigned long long)a2 patchIndexBuffer:(id)a3 patchIndexBufferOffset:(unsigned long long)a4 instanceCount:(unsigned long long)a5 baseInstance:(unsigned long long)a6 tessellationFactorBuffer:(id)a7 tessellationFactorBufferOffset:(unsigned long long)a8 tessellationFactorBufferInstanceStride:(unsigned long long)a9;
  - (id)drawPatchesArguments;
  - (void)drawPrimitives:(unsigned long long)a0 vertexStart:(unsigned long long)a1 vertexCount:(unsigned long long)a2 instanceCount:(unsigned long long)a3 baseInstance:(unsigned long long)a4;
  - (unsigned long long)getCommandType;
  - (unsigned long long)getFragmentBufferAtIndex:(unsigned long long)a0;
  - (unsigned long long)getOptimizedStatus;
  - (unsigned long long)getPipelineStateUniqueIdentifier;
  - (id)getTessellationFactorArguments;
  - (unsigned long long)getVertexAttributeStrideAtIndex:(unsigned long long)a0;
  - (unsigned long long)getVertexBufferAtIndex:(unsigned long long)a0;
  - (void)reset;
  - (void)setFragmentBuffer:(id)a0 offset:(unsigned long long)a1 atIndex:(unsigned long long)a2;
  - (void)setRenderPipelineState:(id)a0;
  - (void)setVertexBuffer:(id)a0 offset:(unsigned long long)a1 attributeStride:(unsigned long long)a2 atIndex:(unsigned long long)a3;
  - (void)drawIndexedPatches:(unsigned long long)a0 patchStart:(unsigned long long)a1 patchCount:(unsigned long long)a2 patchIndexBuffer:(id)a3 patchIndexBufferOffset:(unsigned long long)a4 controlPointIndexBuffer:(id)a5 controlPointIndexBufferOffset:(unsigned long long)a6 instanceCount:(unsigned long long)a7 baseInstance:(unsigned long long)a8 tessellationFactorBuffer:(id)a9 tessellationFactorBufferOffset:(unsigned long long)a10 tessellationFactorBufferInstanceStride:(unsigned long long)a11 tessellationFactorBufferScale:(float)a12;
  - (void)drawPatches:(unsigned long long)a0 patchStart:(unsigned long long)a1 patchCount:(unsigned long long)a2 patchIndexBuffer:(id)a3 patchIndexBufferOffset:(unsigned long long)a4 instanceCount:(unsigned long long)a5 baseInstance:(unsigned long long)a6 tessellationFactorBuffer:(id)a7 tessellationFactorBufferOffset:(unsigned long long)a8 tessellationFactorBufferInstanceStride:(unsigned long long)a9 tessellationFactorBufferScale:(float)a10;
  - (id)getPipelineState;
  - (id)getTessFactorArguments;
  - (id)initWithIndex:(unsigned long long)a0 buffer:(id)a1 header:(sIGIndirectRenderCommandHeader *)a2 device:(id)a3;
@end

@interface MTLIGPerformanceStateAssertion : NSObject {
  q requestedState;  // offset 8, size 8
  @"MTLIGAccelDevice" mtlDevice;  // offset 16, size 8
}
  - (void)dealloc;
  - (long long)requestedPerformanceState;
  - (char)wasPerformanceStateAssertionMaintained;
  - (id)initWithState:(long long)a0 device:(id)a1;
@end

@interface MTLIGRenderPipelineState : _MTLRenderPipelineState {
  {IGRenderPipelineStateCommands="blendStatePointers"{SGfx3dStateBlendStatePointers="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"BlendStatePointerValid"b1"Reserved_33"b5"BlendStatePointer"b26}"vertexState"{sVertexPipelineState="vsState"{SGfx3dStateVs="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Reserved_32"b6"KernelStartPointer"b58"Reserved_96"b7"SoftwareExceptionEnable"b1"Reserved_104"b4"AccessesUav"b1"IllegalOpcodeExceptionEnable"b1"Reserved_110"b2"FloatingPointMode"b1"ThreadDispatchPriority"b1"BindingTableEntryCount"b8"Reserved_122"b1"SamplerCount"b3"VectorMaskEnable"b1"SingleProgramFlow"b1"PerThreadScratchSpace"b4"Reserved_132"b6"ScratchSpaceBasePointer"b54"Reserved_192"b4"VertexUrbEntryReadOffset"b6"Reserved_202"b1"VertexUrbEntryReadLength"b6"Reserved_209"b3"DispatchGrfStartRegisterForUrbData"b5"Reserved_217"b7"FunctionEnable"b1"VertexCacheDisable"b1"Simd8DispatchEnable"b1"Reserved_227"b6"Simd8SingleInstanceDispatchEnable"b1"StatisticsEnable"b1"Reserved_235"b11"MaximumNumberOfThreads"b10"UserClipDistanceCullTestEnableBitmask"b8"UserClipDistanceClipTestEnableBitmask"b8"VertexUrbEntryOutputLength"b5"VertexUrbEntryOutputReadOffset"b6"Reserved_283"b5}"vsConstantState"{sConstantStatePackage="Constant"{SGfx3dStateConstant="DWordLength"b8"ConstantBufferObjectControlState_Reserved_8"b1"ConstantBufferObjectControlState_IndexToMocsTables"b6"Reserved_15"b1"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"ConstantBody"{SGfx3dStateConstantBody="ConstantBuffer0ReadLength"b16"ConstantBuffer1ReadLength"b16"ConstantBuffer2ReadLength"b16"ConstantBuffer3ReadLength"b16"PointerToConstantBuffer0"Q"PointerToConstantBuffer1"Q"PointerToConstantBuffer2"Q"PointerToConstantBuffer3"Q}}"Gather"{SGfx3dStateGatherConstant="Header"{SGfx3dStateGatherConstantHeader="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Dx9On_DieRegisterReadEnable"b1"UpdateGatherTableOnly"b1"Reserved_34"b10"ConstantBufferBindingTableBlock"b4"ConstantBufferValid"b16"Reserved_64"b3"OnDieTable"b1"ConstantBufferDx9Enable"b1"ConstantBufferDx9GenerateStall"b1"GatherBufferOffset"b17"Reserved_87"b9}"Entry_0"[254{SGfxGatherConstantEntry="BindingTableIndexOffset"b4"ChannelMask"b4"ConstantBufferOffset"b8}]"Entry_1"[254{SGfxGatherConstantEntry="BindingTableIndexOffset"b4"ChannelMask"b4"ConstantBufferOffset"b8}]}"ConstantBuffer0Space"I"ConstantBuffer1Space"I"CommandBufferSpace"I"GlobalBindingSpace"I"gbIndex"I"bpIndex"I"fsIndex"I"isIndex"I"toIndex"I"pibIndex"I"dshHeapOffset"I""(?="flags"I""{?="hasGlobalBindingTable"b1"hasBasePatch"b1"hasTessFactorScale"b1"hasTessInstanceStride"b1"hasTessOffset"b1"hasPatchIndexBuffer"b1"hasBindlessFallback"b1"needsWaSendExtraRSGather"b1"valid"b1""b23})}"vsSamplerToTextureMap"[16{sSamplerToTextureMap="count"C"map"[128C]}]"vfSSGVSState"{SGfx3dStateVfSgvs="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"VertexIdElementOffset"b6"Reserved_38"b7"VertexIdComponentNumber"b2"VertexIdEnable"b1"InstanceIdElementOffset"b6"Reserved_54"b7"InstanceIdComponentNumber"b2"InstanceIdEnable"b1}"vfSSGVSState2"{SGfx3dStateVfSgvs2="DWordLength"b8"Reserved333"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"XP0ElementOffset"b6"Reserved339"b6"XP0SourceSelect"b1"XP0ComponentNumber"b2"XP0Enable"b1"XP1ElementOffset"b6"Reserved344"b6"XP1SourceSelect"b1"XP1ComponentNumber"b2"XP1Enable"b1"XP2ElementOffset"b6"Reserved349"b6"XP2SourceSelect"b1"XP2ComponentNumber"b2"XP2Enable"b1"Reserved353"b16}"vertexElements"{SGfx3dStateVertexElements="Header"{SGfx3dStateVertexElementsHeader="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3}"Element"[34{SGfxVertexElementState="SourceElementOffset"b12"Reserved_12"b3"EdgeFlagEnable"b1"SourceElementFormat"b9"Valid"b1"VertexBufferIndex"b6"Reserved_32"b16"Component3Control"b3"Reserved_51"b1"Component2Control"b3"Reserved_55"b1"Component1Control"b3"Reserved_59"b1"Component0Control"b3"Reserved_63"b1}]}"vfInstancings"{SGfx3dStateVfInstancings="VFInstancing"[34{SGfx3dStateVfInstancing="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"VertexElementIndex"b6"Reserved_38"b2"InstancingEnable"b1"Reserved_41"b23"InstanceDataStepRate"I}]}"vertexBuffers"{SGfx3dStateVertexBuffers="Header"{SGfx3dStateVertexBuffersHeader="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3}"VertexBufferState"[33{SGfxVertexBufferState="BufferPitch"b12"Reserved_12"b1"NullVertexBuffer"b1"AddressModifyEnable"b1"Reserved_15"b2"MemoryObjectControlState_IndexToMocsTables"b6"Reserved_23"b3"VertexBufferIndex"b6"BufferStartingAddress"Q"BufferSize"I}]}"vfComponentPacking"{SGfx3dStateVfComponentPacking="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"VertexElement00Enables"b4"VertexElement01Enables"b4"VertexElement02Enables"b4"VertexElement03Enables"b4"VertexElement04Enables"b4"VertexElement05Enables"b4"VertexElement06Enables"b4"VertexElement07Enables"b4"VertexElement08Enables"b4"VertexElement09Enables"b4"VertexElement10Enables"b4"VertexElement11Enables"b4"VertexElement12Enables"b4"VertexElement13Enables"b4"VertexElement14Enables"b4"VertexElement15Enables"b4"VertexElement16Enables"b4"VertexElement17Enables"b4"VertexElement18Enables"b4"VertexElement19Enables"b4"VertexElement20Enables"b4"VertexElement21Enables"b4"VertexElement22Enables"b4"VertexElement23Enables"b4"VertexElement24Enables"b4"VertexElement25Enables"b4"VertexElement26Enables"b4"VertexElement27Enables"b4"VertexElement28Enables"b4"VertexElement29Enables"b4"VertexElement30Enables"b4"VertexElement31Enables"b4}"componentPackingEnabled"B"vertexStepFunctionConstant"B"vfInstancingEnable"B"numVertexElements"I"numVertexBuffers"I"vertexBufferMask"I"vsSamplerDeclHash"I"vertexFetchCRC"I"dynamicStrideMask"I}"blendState"{SGfxBlendState="Header"{SGfxBlendStateHeader="Reserved_0"b19"YDitherOffset"b2"XDitherOffset"b2"ColorDitherEnable"b1"AlphaTestFunction"b3"AlphaTestEnable"b1"AlphaToCoverageDitherEnable"b1"AlphaToOneEnable"b1"IndependentAlphaBlendEnable"b1"AlphaToCoverageEnable"b1}"Entry"[8{SGfxBlendStateEntry="WriteDisableBlue"b1"WriteDisableGreen"b1"WriteDisableRed"b1"WriteDisableAlpha"b1"Reserved_4"b1"AlphaBlendFunction"b3"DestinationAlphaBlendFactor"b5"SourceAlphaBlendFactor"b5"ColorBlendFunction"b3"DestinationBlendFactor"b5"SourceBlendFactor"b5"ColorBufferBlendEnable"b1"PostBlendColorClampEnable"b1"PreBlendColorClampEnable"b1"ColorClampRange"b2"PreBlendSourceOnlyClampEnable"b1"Reserved_37"b22"LogicOpFunction"b4"LogicOpEnable"b1}]}"psBlendState"{SGfx3dStatePsBlend="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Reserved_32"b7"IndependentAlphaBlendEnable"b1"AlphaTestEnable"b1"DestinationBlendFactor"b5"SourceBlendFactor"b5"DestinationAlphaBlendFactor"b5"SourceAlphaBlendFactor"b5"ColorBufferBlendEnable"b1"HasWriteableRt"b1"AlphaToCoverageEnable"b1}"sampleMaskState"{SGfx3dStateSampleMask="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"SampleMask"b16"Reserved_48"b16}"clipState"{SGfx3dStateClip="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"UserClipDistanceCullTestEnableBitmask"b8"Reserved_40"b2"ClipperStatisticsEnable"b1"Reserved_43"b5"ForceClipMode"b1"ForceUserClipDistanceClipTestEnableBitmask"b1"EarlyCullEnable"b1"VertexSubPixelPrecisionSelect"b1"ForceUserClipDistanceCullTestEnableBitmask"b1"Reserved_53"b11"TriangleFanProvokingVertexSelect"b2"LineStripListProvokingVertexSelect"b2"TriangleStripListProvokingVertexSelect"b2"Reserved_70"b2"NonPerspectiveBarycentricEnable"b1"PerspectiveDivideDisable"b1"Reserved_74"b3"ClipMode"b3"UserClipDistanceClipTestEnableBitmask"b8"Reserved_88"b2"GuardbandClipTestEnable"b1"Reserved_91"b1"ViewportXyClipTestEnable"b1"Reserved_93"b1"ApiMode"b1"ClipEnable"b1"MaximumVpIndex"b4"Reserved_100"b1"ForceZeroRtaIndexEnable"b1"MaximumPointWidth"b11"MinimumPointWidth"b11"Reserved_124"b4}"psState"{SGfx3dStatePs="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Reserved_32"b6"KernelStartPointer0"b58"Reserved_96"b7"SoftwareExceptionEnable"b1"Reserved_104"b3"MaskStackExceptionEnable"b1"Reserved_108"b1"IllegalOpcodeExceptionEnable"b1"RoundingMode"b2"FloatingPointMode"b1"ThreadDispatchPriority"b1"BindingTableEntryCount"b8"SinglePrecisionDenormalMode"b1"SamplerCount"b3"VectorMaskEnable"b1"SingleProgramFlow"b1"PerThreadScratchSpace"b4"Reserved_132"b6"ScratchSpaceBasePointer"b54"Enable8PixelDispatch"b1"Enable16PixelDispatch"b1"Enable32PixelDispatch"b1"PositionXyOffsetSelect"b2"Reserved_197"b1"RenderTargetResolveType"b2"RenderTargetFastClearEnable"b1"Reserved_201"b2"PushConstantEnable"b1"Reserved_204"b11"MaximumNumberOfThreadsPerPsd"b9"DispatchGrfStartRegisterForConstantSetupData2"b7"Reserved_231"b1"DispatchGrfStartRegisterForConstantSetupData1"b7"Reserved_239"b1"DispatchGrfStartRegisterForConstantSetupData0"b7"Reserved_247"b9"Reserved_256"b6"KernelStartPointer1"b58"Reserved_320"b6"KernelStartPointer2"b58}"psExtraState"{SGfx3dStatePsExtra="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"InputCoverageMaskState"b2"PixelShaderHasUav"b1"PixelShaderPullsBary"b1"PixelShaderIsPerCoarsePixel"b1"PixelShaderComputesStencil"b1"IsPerSample"b1"PixelShaderDisablesAlphaToCoverage"b1"AttributeEnable"b1"SimplePixelShaderHint"b1"Reserved_41"b8"PixelShaderRequiresSubpixelSampleOffsets"b1"PixelShaderRequiresNonPerspectiveBaryPlaneCoefficients"b1"PixelShaderRequiresPerspectiveBaryPlaneCoefficients"b1"PixelShaderRequiresSourceDepthAndOrWPlaneCoefficients"b1"PixelShaderRequiresRequiredCoarsePixelShadingSize"b1"UsesSourceW"b1"UsesSourceDepth"b1"ForceComputedDepth"b1"ComputedDepthMode"b2"KillsPixel"b1"HasOMaskOutput"b1"PixelShaderDoesNotWriteToRt"b1"Valid"b1}"m3dMode"{SGfx3dState3dMode="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"CrossSliceHashingMode"b2"SubsliceHashingMode"b2"_3DScoreboardHashingMode"b1"SubsliceHashingTableEnable"b1"SliceHashingTableEnable"b1"Reserved_39"b9"MaskBits"b16}"sliceTableStatePointers"{SGfx3dStateSliceTableStatePointers="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"SliceHashStatePointerValid"b1"Reserved_33"b5"SliceHashTableStatePointer"b26}"sliceHashTable"{SGfxSliceHashTable="Entries"[32I]}"wmState"{SGfx3dStateWm="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"ForceKillPixelEnable"b2"PointRasterizationRule"b1"LineStippleEnable"b1"PolygonStippleEnable"b1"Reserved_37"b1"LineAntialiasingRegionWidth"b2"LineEndCapAntialiasingRegionWidth"b2"Reserved_42"b1"BarycentricInterpolationMode"b6"PositionZwInterpolationMode"b2"ForceThreadDispatchEnableMode"b2"EarlyDepthStencilControl"b2"Reserved_55"b3"LegacyDiamondLineRasterization"b1"LegacyHierarchicalDepthBufferResolveEnable"b1"LegacyDepthBufferResolveEnable"b1"Reserved_61"b1"LegacyDepthBufferClearEnable"b1"StatisticsEnable"b1}"hsState"{SGfx3dStateHs="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Reserved_32"b12"SoftwareExceptionEnable"b1"IllegalOpcodeExceptionEnable"b1"Reserved_46"b2"FloatingPointMode"b1"ThreadDispatchPriority"b1"BindingTableEntryCount"b8"Reserved_58"b1"SamplerCount"b3"Reserved_62"b2"InstanceCount"b4"Reserved_68"b4"MaximumNumberOfThreads"b9"Reserved_81"b12"StatisticsEnable"b1"Reserved_94"b1"Enable"b1"Reserved_96"b6"KernelStartPointer"b58"PerThreadScratchSpace"b4"Reserved_164"b6"ScratchSpaceBasePointer"b54"IncludePrimitiveId"b1"Reserved_225"b3"VertexUrbEntryReadOffset"b6"Reserved_234"b1"VertexUrbEntryReadLength"b6"DispatchMode"b2"DispatchGrfStartRegisterForUrbData"b5"IncludeVertexHandles"b1"AccessesUav"b1"VectorMaskEnable"b1"SingleProgramFlow"b1"DispatchGrfStartRegisterForUrbData5"b1"Reserved_253"b3"Reserved_256"I}"teState"{SGfx3dStateTe="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Enable"b1"TeMode"b2"Reserved_35"b1"TeDomain"b2"Reserved_38"b2"OutputTopology"b2"Reserved_42"b2"Partitioning"b2"Reserved_46"b18"MaximumTessellationFactorOdd"f"MaximumTessellationFactorNotOdd"f}"dsState"{SGfx3dStateDs="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Reserved_32"b6"KernelStartPointer"b58"Reserved_96"b7"SoftwareExceptionEnable"b1"Reserved_104"b5"IllegalOpcodeExceptionEnable"b1"AccessesUav"b1"Reserved_111"b1"FloatingPointMode"b1"ThreadDispatchPriority"b1"BindingTableEntryCount"b8"Reserved_122"b1"SamplerCount"b3"VectorMaskEnable"b1"Reserved_127"b1"PerThreadScratchSpace"b4"Reserved_132"b6"ScratchSpaceBasePointer"b54"Reserved_192"b4"PatchUrbEntryReadOffset"b6"Reserved_202"b1"PatchUrbEntryReadLength"b7"Reserved_210"b2"DispatchGrfStartRegisterForUrbData"b5"Reserved_217"b7"FunctionEnable"b1"CacheDisable"b1"ComputeWCoordinateEnable"b1"DispatchMode"b2"Reserved_229"b5"StatisticsEnable"b1"Reserved_235"b10"MaximumNumberOfThreads"b10"Reserved_255"b1"UserClipDistanceCullTestEnableBitmask"b8"UserClipDistanceClipTestEnableBitmask"b8"VertexUrbEntryOutputLength"b5"VertexUrbEntryOutputReadOffset"b6"Reserved_283"b5"Reserved_288"b6"Dual_PatchKernelStartPointer"b58}"sbeState"{SGfx3dStateSbe="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"PrimitiveIdOverrideAttributeSelect"b5"VertexUrbEntryReadOffset"b6"VertexUrbEntryReadLength"b5"PrimitiveIdOverrideComponentX"b1"PrimitiveIdOverrideComponentY"b1"PrimitiveIdOverrideComponentZ"b1"PrimitiveIdOverrideComponentW"b1"PointSpriteTextureCoordinateOrigin"b1"AttributeSwizzleEnable"b1"NumberOfSfOutputAttributes"b6"ForceVertexUrbEntryReadOffset"b1"ForceVertexUrbEntryReadLength"b1"Reserved_62"b2"PointSpriteTextureCoordinateEnable"I"ConstantInterpolationEnable"I"Attribute0ActiveComponentFormat"b2"Attribute1ActiveComponentFormat"b2"Attribute2ActiveComponentFormat"b2"Attribute3ActiveComponentFormat"b2"Attribute4ActiveComponentFormat"b2"Attribute5ActiveComponentFormat"b2"Attribute6ActiveComponentFormat"b2"Attribute7ActiveComponentFormat"b2"Attribute8ActiveComponentFormat"b2"Attribute9ActiveComponentFormat"b2"Attribute10ActiveComponentFormat"b2"Attribute11ActiveComponentFormat"b2"Attribute12ActiveComponentFormat"b2"Attribute13ActiveComponentFormat"b2"Attribute14ActiveComponentFormat"b2"Attribute15ActiveComponentFormat"b2"Attribute16ActiveComponentFormat"b2"Attribute17ActiveComponentFormat"b2"Attribute18ActiveComponentFormat"b2"Attribute19ActiveComponentFormat"b2"Attribute20ActiveComponentFormat"b2"Attribute21ActiveComponentFormat"b2"Attribute22ActiveComponentFormat"b2"Attribute23ActiveComponentFormat"b2"Attribute24ActiveComponentFormat"b2"Attribute25ActiveComponentFormat"b2"Attribute26ActiveComponentFormat"b2"Attribute27ActiveComponentFormat"b2"Attribute28ActiveComponentFormat"b2"Attribute29ActiveComponentFormat"b2"Attribute30ActiveComponentFormat"b2"Attribute31ActiveComponentFormat"b2}"sbeSwizzleState"{SGfx3dStateSfBackEndSwizzle="Length"b8""b8"InstructionSubOpcode"b8"InstructionOpcode"b3"InstructionSubType"b2"InstructionType"b3"Attribute"[16{SGfx3DSFAttributeControl="AttributeSourceAttribute"b5""b1"AttributeSwizzleSelect"b2""b1"AttributeConstantSource"b2"AttributeSizzleControlMode"b1"AttributeComponentOverrideX"b1"AttributeComponentOverrideY"b1"AttributeComponentOverrideZ"b1"AttributeComponentOverrideW"b1}]"Attribute0WrapShortestEnableMask"b4"Attribute1WrapShortestEnableMask"b4"Attribute2WrapShortestEnableMask"b4"Attribute3WrapShortestEnableMask"b4"Attribute4WrapShortestEnableMask"b4"Attribute5WrapShortestEnableMask"b4"Attribute6WrapShortestEnableMask"b4"Attribute7WrapShortestEnableMask"b4"Attribute8WrapShortestEnableMask"b4"Attribute9WrapShortestEnableMask"b4"Attribute10WrapShortestEnableMask"b4"Attribute11WrapShortestEnableMask"b4"Attribute12WrapShortestEnableMask"b4"Attribute13WrapShortestEnableMask"b4"Attribute14WrapShortestEnableMask"b4"Attribute15WrapShortestEnableMask"b4}"urb"[2{sURBStatePackage=""(?=""{?="qword"[3Q]}""{?="dword"[6I]}""{?="byte"[24C]})"URBState"[6{SGfx3dStateUrb="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"NumberOfUrbEntries"b16"UrbEntryAllocationSize"b9"UrbStartingAddress"b7}]"PushConstantAllocState"[6{SGfx3dStatePushConstantAlloc="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"ConstantBufferSize"b6"Reserved_38"b10"ConstantBufferOffset"b5"Reserved_53"b11}]}]"psConstantState"{sConstantStatePackage="Constant"{SGfx3dStateConstant="DWordLength"b8"ConstantBufferObjectControlState_Reserved_8"b1"ConstantBufferObjectControlState_IndexToMocsTables"b6"Reserved_15"b1"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"ConstantBody"{SGfx3dStateConstantBody="ConstantBuffer0ReadLength"b16"ConstantBuffer1ReadLength"b16"ConstantBuffer2ReadLength"b16"ConstantBuffer3ReadLength"b16"PointerToConstantBuffer0"Q"PointerToConstantBuffer1"Q"PointerToConstantBuffer2"Q"PointerToConstantBuffer3"Q}}"Gather"{SGfx3dStateGatherConstant="Header"{SGfx3dStateGatherConstantHeader="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Dx9On_DieRegisterReadEnable"b1"UpdateGatherTableOnly"b1"Reserved_34"b10"ConstantBufferBindingTableBlock"b4"ConstantBufferValid"b16"Reserved_64"b3"OnDieTable"b1"ConstantBufferDx9Enable"b1"ConstantBufferDx9GenerateStall"b1"GatherBufferOffset"b17"Reserved_87"b9}"Entry_0"[254{SGfxGatherConstantEntry="BindingTableIndexOffset"b4"ChannelMask"b4"ConstantBufferOffset"b8}]"Entry_1"[254{SGfxGatherConstantEntry="BindingTableIndexOffset"b4"ChannelMask"b4"ConstantBufferOffset"b8}]}"ConstantBuffer0Space"I"ConstantBuffer1Space"I"CommandBufferSpace"I"GlobalBindingSpace"I"gbIndex"I"bpIndex"I"fsIndex"I"isIndex"I"toIndex"I"pibIndex"I"dshHeapOffset"I""(?="flags"I""{?="hasGlobalBindingTable"b1"hasBasePatch"b1"hasTessFactorScale"b1"hasTessInstanceStride"b1"hasTessOffset"b1"hasPatchIndexBuffer"b1"hasBindlessFallback"b1"needsWaSendExtraRSGather"b1"valid"b1""b23})}"hsConstantState"{sConstantStatePackage="Constant"{SGfx3dStateConstant="DWordLength"b8"ConstantBufferObjectControlState_Reserved_8"b1"ConstantBufferObjectControlState_IndexToMocsTables"b6"Reserved_15"b1"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"ConstantBody"{SGfx3dStateConstantBody="ConstantBuffer0ReadLength"b16"ConstantBuffer1ReadLength"b16"ConstantBuffer2ReadLength"b16"ConstantBuffer3ReadLength"b16"PointerToConstantBuffer0"Q"PointerToConstantBuffer1"Q"PointerToConstantBuffer2"Q"PointerToConstantBuffer3"Q}}"Gather"{SGfx3dStateGatherConstant="Header"{SGfx3dStateGatherConstantHeader="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Dx9On_DieRegisterReadEnable"b1"UpdateGatherTableOnly"b1"Reserved_34"b10"ConstantBufferBindingTableBlock"b4"ConstantBufferValid"b16"Reserved_64"b3"OnDieTable"b1"ConstantBufferDx9Enable"b1"ConstantBufferDx9GenerateStall"b1"GatherBufferOffset"b17"Reserved_87"b9}"Entry_0"[254{SGfxGatherConstantEntry="BindingTableIndexOffset"b4"ChannelMask"b4"ConstantBufferOffset"b8}]"Entry_1"[254{SGfxGatherConstantEntry="BindingTableIndexOffset"b4"ChannelMask"b4"ConstantBufferOffset"b8}]}"ConstantBuffer0Space"I"ConstantBuffer1Space"I"CommandBufferSpace"I"GlobalBindingSpace"I"gbIndex"I"bpIndex"I"fsIndex"I"isIndex"I"toIndex"I"pibIndex"I"dshHeapOffset"I""(?="flags"I""{?="hasGlobalBindingTable"b1"hasBasePatch"b1"hasTessFactorScale"b1"hasTessInstanceStride"b1"hasTessOffset"b1"hasPatchIndexBuffer"b1"hasBindlessFallback"b1"needsWaSendExtraRSGather"b1"valid"b1""b23})}"dsConstantState"{sConstantStatePackage="Constant"{SGfx3dStateConstant="DWordLength"b8"ConstantBufferObjectControlState_Reserved_8"b1"ConstantBufferObjectControlState_IndexToMocsTables"b6"Reserved_15"b1"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"ConstantBody"{SGfx3dStateConstantBody="ConstantBuffer0ReadLength"b16"ConstantBuffer1ReadLength"b16"ConstantBuffer2ReadLength"b16"ConstantBuffer3ReadLength"b16"PointerToConstantBuffer0"Q"PointerToConstantBuffer1"Q"PointerToConstantBuffer2"Q"PointerToConstantBuffer3"Q}}"Gather"{SGfx3dStateGatherConstant="Header"{SGfx3dStateGatherConstantHeader="DWordLength"b8"Reserved_8"b8"_3DCommandSubOpcode"b8"_3DCommandOpcode"b3"CommandSubtype"b2"CommandType"b3"Dx9On_DieRegisterReadEnable"b1"UpdateGatherTableOnly"b1"Reserved_34"b10"ConstantBufferBindingTableBlock"b4"ConstantBufferValid"b16"Reserved_64"b3"OnDieTable"b1"ConstantBufferDx9Enable"b1"ConstantBufferDx9GenerateStall"b1"GatherBufferOffset"b17"Reserved_87"b9}"Entry_0"[254{SGfxGatherConstantEntry="BindingTableIndexOffset"b4"ChannelMask"b4"ConstantBufferOffset"b8}]"Entry_1"[254{SGfxGatherConstantEntry="BindingTableIndexOffset"b4"ChannelMask"b4"ConstantBufferOffset"b8}]}"ConstantBuffer0Space"I"ConstantBuffer1Space"I"CommandBufferSpace"I"GlobalBindingSpace"I"gbIndex"I"bpIndex"I"fsIndex"I"isIndex"I"toIndex"I"pibIndex"I"dshHeapOffset"I""(?="flags"I""{?="hasGlobalBindingTable"b1"hasBasePatch"b1"hasTessFactorScale"b1"hasTessInstanceStride"b1"hasTessOffset"b1"hasPatchIndexBuffer"b1"hasBindlessFallback"b1"needsWaSendExtraRSGather"b1"valid"b1""b23})}"psInfo"{IGPixelShaderInfo="_vptr$ShaderInfo"^^?"m_pKernelDescriptor"^v"m_pKernelDescriptorHigh"^v"m_pKernelDescriptorHighLocal"^v"m_pKernelOutput"^v"m_pKernelOutputHigh"^v"m_pBTILayout"^v"m_isValid"B"m_threadCount"I"m_scratchSize"I"m_scratchSizeAligned"I"m_perThreadScratchSpace"I"m_perThreadScratchSizeExp"I"m_kernelSize"I"m_kernelSizeAligned"I"m_constantBuffer0ReadLength"I"m_constantBuffer1ReadLength"I"m_constantBuffer2ReadLength"I"m_constantBuffer3ReadLength"I"m_numConstantDecls"I"m_maxConstantHandle"I"m_constantDeclMask"Q"m_pKernelProgramPtr"^v"m_kernelProgramSize"I"m_simplePushCount"I"m_gtpinShaderInfo"{gtpinShaderInformation_s="kernelId"Q"kernelProgramSize"I"pKernelProgram"*}"m_inlineSamplerStateInfo"{inlineSamplerStateInfo_s="inlineSamplerBindlessOffsets"^I"inlineSamplerBindlessMask"I"inlineSamplerLocationIndex"^I}"m_indirectionEnableMask"I"m_indirectionBufferIndex"[3I]"m_pPsKernelProgramPtr"[3^v]"m_PsKernelProgramSize"[3I]"m_gtpinPixelShaderSimdInfo"[3{gtpinShaderInformation_s="kernelId"Q"kernelProgramSize"I"pKernelProgram"*}]}"vsInfo"{IGVertexShaderInfo="_vptr$ShaderInfo"^^?"m_pKernelDescriptor"^v"m_pKernelDescriptorHigh"^v"m_pKernelDescriptorHighLocal"^v"m_pKernelOutput"^v"m_pKernelOutputHigh"^v"m_pBTILayout"^v"m_isValid"B"m_threadCount"I"m_scratchSize"I"m_scratchSizeAligned"I"m_perThreadScratchSpace"I"m_perThreadScratchSizeExp"I"m_kernelSize"I"m_kernelSizeAligned"I"m_constantBuffer0ReadLength"I"m_constantBuffer1ReadLength"I"m_constantBuffer2ReadLength"I"m_constantBuffer3ReadLength"I"m_numConstantDecls"I"m_maxConstantHandle"I"m_constantDeclMask"Q"m_pKernelProgramPtr"^v"m_kernelProgramSize"I"m_simplePushCount"I"m_gtpinShaderInfo"{gtpinShaderInformation_s="kernelId"Q"kernelProgramSize"I"pKernelProgram"*}"m_inlineSamplerStateInfo"{inlineSamplerStateInfo_s="inlineSamplerBindlessOffsets"^I"inlineSamplerBindlessMask"I"inlineSamplerLocationIndex"^I}"m_indirectionEnableMask"I"m_indirectionBufferIndex"[3I]}"hsInfo"{IGHullShaderInfo="_vptr$ShaderInfo"^^?"m_pKernelDescriptor"^v"m_pKernelDescriptorHigh"^v"m_pKernelDescriptorHighLocal"^v"m_pKernelOutput"^v"m_pKernelOutputHigh"^v"m_pBTILayout"^v"m_isValid"B"m_threadCount"I"m_scratchSize"I"m_scratchSizeAligned"I"m_perThreadScratchSpace"I"m_perThreadScratchSizeExp"I"m_kernelSize"I"m_kernelSizeAligned"I"m_constantBuffer0ReadLength"I"m_constantBuffer1ReadLength"I"m_constantBuffer2ReadLength"I"m_constantBuffer3ReadLength"I"m_numConstantDecls"I"m_maxConstantHandle"I"m_constantDeclMask"Q"m_pKernelProgramPtr"^v"m_kernelProgramSize"I"m_simplePushCount"I"m_gtpinShaderInfo"{gtpinShaderInformation_s="kernelId"Q"kernelProgramSize"I"pKernelProgram"*}"m_inlineSamplerStateInfo"{inlineSamplerStateInfo_s="inlineSamplerBindlessOffsets"^I"inlineSamplerBindlessMask"I"inlineSamplerLocationIndex"^I}"m_indirectionEnableMask"I"m_indirectionBufferIndex"[3I]}"dsInfo"{IGDomainShaderInfo="_vptr$ShaderInfo"^^?"m_pKernelDescriptor"^v"m_pKernelDescriptorHigh"^v"m_pKernelDescriptorHighLocal"^v"m_pKernelOutput"^v"m_pKernelOutputHigh"^v"m_pBTILayout"^v"m_isValid"B"m_threadCount"I"m_scratchSize"I"m_scratchSizeAligned"I"m_perThreadScratchSpace"I"m_perThreadScratchSizeExp"I"m_kernelSize"I"m_kernelSizeAligned"I"m_constantBuffer0ReadLength"I"m_constantBuffer1ReadLength"I"m_constantBuffer2ReadLength"I"m_constantBuffer3ReadLength"I"m_numConstantDecls"I"m_maxConstantHandle"I"m_constantDeclMask"Q"m_pKernelProgramPtr"^v"m_kernelProgramSize"I"m_simplePushCount"I"m_gtpinShaderInfo"{gtpinShaderInformation_s="kernelId"Q"kernelProgramSize"I"pKernelProgram"*}"m_inlineSamplerStateInfo"{inlineSamplerStateInfo_s="inlineSamplerBindlessOffsets"^I"inlineSamplerBindlessMask"I"inlineSamplerLocationIndex"^I}"m_indirectionEnableMask"I"m_indirectionBufferIndex"[3I]}"vsBindlessFallback"{IGBindlessFallback="hasInlineConstant"B"numTextures"I"numSamplers"I"numBuffers"I"textureMask"T"samplerMask"Q"bufferMask"Q"inlineSamplerMask"Q"numGlobalBuffers"I"numGlobalSamplers"I"numGlobalTextures"I"maxGlobalBufferIndex"I"maxGlobalSamplerIndex"I"maxGlobalTextureIndex"I"bindlessHeapSpace"I"commandBufferSpace"I"dynamicSamplerHeapSpace"I"dynamicConstantHeapSpace"I"textures"[128{IGBindlessFallbackElement="apiIndex"I"bindlessOffset"I"pushOffset"I"isGlobalBinding"B}]"samplers"[16{IGBindlessFallbackElement="apiIndex"I"bindlessOffset"I"pushOffset"I"isGlobalBinding"B}]"buffers"[35{IGStatelessFallbackElement="apiIndex"I"statelessAddress"Q"pushOffset"I"isGlobalBinding"B"type"i}]}"psBindlessFallback"{IGBindlessFallback="hasInlineConstant"B"numTextures"I"numSamplers"I"numBuffers"I"textureMask"T"samplerMask"Q"bufferMask"Q"inlineSamplerMask"Q"numGlobalBuffers"I"numGlobalSamplers"I"numGlobalTextures"I"maxGlobalBufferIndex"I"maxGlobalSamplerIndex"I"maxGlobalTextureIndex"I"bindlessHeapSpace"I"commandBufferSpace"I"dynamicSamplerHeapSpace"I"dynamicConstantHeapSpace"I"textures"[128{IGBindlessFallbackElement="apiIndex"I"bindlessOffset"I"pushOffset"I"isGlobalBinding"B}]"samplers"[16{IGBindlessFallbackElement="apiIndex"I"bindlessOffset"I"pushOffset"I"isGlobalBinding"B}]"buffers"[35{IGStatelessFallbackElement="apiIndex"I"statelessAddress"Q"pushOffset"I"isGlobalBinding"B"type"i}]}"hsBindlessFallback"{IGBindlessFallback="hasInlineConstant"B"numTextures"I"numSamplers"I"numBuffers"I"textureMask"T"samplerMask"Q"bufferMask"Q"inlineSamplerMask"Q"numGlobalBuffers"I"numGlobalSamplers"I"numGlobalTextures"I"maxGlobalBufferIndex"I"maxGlobalSamplerIndex"I"maxGlobalTextureIndex"I"bindlessHeapSpace"I"commandBufferSpace"I"dynamicSamplerHeapSpace"I"dynamicConstantHeapSpace"I"textures"[128{IGBindlessFallbackElement="apiIndex"I"bindlessOffset"I"pushOffset"I"isGlobalBinding"B}]"samplers"[16{IGBindlessFallbackElement="apiIndex"I"bindlessOffset"I"pushOffset"I"isGlobalBinding"B}]"buffers"[35{IGStatelessFallbackElement="apiIndex"I"statelessAddress"Q"pushOffset"I"isGlobalBinding"B"type"i}]}"dsBindlessFallback"{IGBindlessFallback="hasInlineConstant"B"numTextures"I"numSamplers"I"numBuffers"I"textureMask"T"samplerMask"Q"bufferMask"Q"inlineSamplerMask"Q"numGlobalBuffers"I"numGlobalSamplers"I"numGlobalTextures"I"maxGlobalBufferIndex"I"maxGlobalSamplerIndex"I"maxGlobalTextureIndex"I"bindlessHeapSpace"I"commandBufferSpace"I"dynamicSamplerHeapSpace"I"dynamicConstantHeapSpace"I"textures"[128{IGBindlessFallbackElement="apiIndex"I"bindlessOffset"I"pushOffset"I"isGlobalBinding"B}]"samplers"[16{IGBindlessFallbackElement="apiIndex"I"bindlessOffset"I"pushOffset"I"isGlobalBinding"B}]"buffers"[35{IGStatelessFallbackElement="apiIndex"I"statelessAddress"Q"pushOffset"I"isGlobalBinding"B"type"i}]}"psSamplerToTextureMap"[16{sSamplerToTextureMap="count"C"map"[128C]}]"hsSamplerToTextureMap"[16{sSamplerToTextureMap="count"C"map"[128C]}]"dsSamplerToTextureMap"[16{sSamplerToTextureMap="count"C"map"[128C]}]"dualSourceBlendEnabled"B"rasterizationEnabled"B"tessellationEnabled"B"compilerForceFormat"[6B]"simplePushEnabled"B"fallbackTextureEnabled"B"fallbackSamplerEnabled"B"fallbackBufferEnabled"B"supportIndirectCommandBuffers"B"supportsRelocation"B"fixedGSHEnable"B"meshEmulationEnabled"B"blendMaskHW"I"colorMask"I"sampleCount"I"sampleMask"I"needDCL3"I"hashPipelineID"Q"vertexVariantID"Q"domainVariantID"Q"fragmentVariantID"Q"hsSamplerDeclHash"I"dsSamplerDeclHash"I"psSamplerDeclHash"I"tessellationControlPointIndexType"i"indirectGpuAddress"Q"indirectCpuAddress"*"indirectCommandData"{IGIndirectCommandData="vsKernelPointer"Q"vsScratchPointer"Q"hsKernelPointer"Q"hsScratchPointer"Q"dsKernelPointer"Q"dsScratchPointer"Q"psKernelPointer0"Q"psKernelPointer1"Q"psKernelPointer2"Q"psScratchPointer"Q}"indirectionIndex"Q} mHWCommands;  // offset 160, size 30224
  ^{IGPixelShaderInfo=^^?^v^v^v^v^v^vBIIIIIIIIIIIIIQ^vII{gtpinShaderInformation_s=QI*}{inlineSamplerStateInfo_s=^II^I}I[3I][3^v][3I][3{gtpinShaderInformation_s=QI*}]} mPS;  // offset 30384, size 8
  ^{IGVertexShaderInfo=^^?^v^v^v^v^v^vBIIIIIIIIIIIIIQ^vII{gtpinShaderInformation_s=QI*}{inlineSamplerStateInfo_s=^II^I}I[3I]} mVS;  // offset 30392, size 8
  ^{IGHullShaderInfo=^^?^v^v^v^v^v^vBIIIIIIIIIIIIIQ^vII{gtpinShaderInformation_s=QI*}{inlineSamplerStateInfo_s=^II^I}I[3I]} mHS;  // offset 30400, size 8
  ^{IGDomainShaderInfo=^^?^v^v^v^v^v^vBIIIIIIIIIIIIIQ^vII{gtpinShaderInformation_s=QI*}{inlineSamplerStateInfo_s=^II^I}I[3I]} mDS;  // offset 30408, size 8
  @"NSObject<OS_dispatch_data>" mPSCompilerOutput;  // offset 30416, size 8
  @"NSObject<OS_dispatch_data>" mVSCompilerOutput;  // offset 30424, size 8
  ^{_WA_TABLE=b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b0b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1} mWATable;  // offset 30432, size 8
  ^{_IntelHwCapsInfo=IIIIIIIIIIIIIIIIIIIIIIIIIIIIII{?=b1b1b1}I} mHWCaps;  // offset 30440, size 8
  i mDefaultColorInterpolation;  // offset 30448, size 4
  i mDefaultCoordInterpolation;  // offset 30452, size 4
  I mPixelShaderScratchSpaceThreads;  // offset 30456, size 4
  I mPixelShaderScratchSpaceThreadsReserved;  // offset 30460, size 4
  I mVertexShaderScratchSpaceThreads;  // offset 30464, size 4
  I mHullShaderScratchSpaceThreads;  // offset 30468, size 4
  I mDomainShaderScratchSpaceThreads;  // offset 30472, size 4
  Q mPipelineUniqueIdentifier;  // offset 30480, size 8
  Q mResourceIndex;  // offset 30488, size 8
  @"MTLRenderPipelineDescriptor" mDescriptor;  // offset 30496, size 8
  Q mPsoAllocatedSize;  // offset 30504, size 8
}
  - (void)dealloc;
  - (void).cxx_destruct;
  - (id).cxx_construct;
  - (unsigned long long)uniqueIdentifier;
  - (unsigned long long)allocatedSize;
  - (id)descriptor;
  - (unsigned int)getFragmentShaderTelemetryID;
  - (unsigned int)getVertexShaderTelemetryID;
  - (id)newFragmentShaderDebugInfo;
  - (id)newVertexShaderDebugInfo;
  - (unsigned long long)resourceIndex;
  - (id)initWithDevice:(id)a0 pipelineStateDescriptor:(id)a1;
  - (void)allocPushConstantSpace;
  - (char)allocatePerUnitThreadCount:(id)a0;
  - (void)calculateNumURBEntries:(sURBInfo *)a0 stageIndex:(unsigned int)a1 countAvailable:(unsigned int *)a2;
  - (void)distributeRemainingURBAllocations:(sURBInfo *)a0 countAvailable:(unsigned int)a1;
  // fallbackType:resIndex:stageIndex:  (undecoded encoding 'i32@0:8r^{SCompilerOutputCommon=Q^vI^II^II^{SConstantGatherEntry}ISIQ[64c]QQQQQIIIIIIIIII[128{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][32{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][32[128B]][159{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][64{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][3{SSimplePushInfo=iII}][32Q]IIII^vIiIIIBBQIBIIiI[159B]BBBBBIII[34I]I^v^vI[3^v][3I][3^{SRelocEntry}][3I]^{SFunctionAttributes}I{SCompileTimeStat=QQQQ}B{SShaderStageBTLayout=IIIIIIIIIIIIIIIIIIIIIIIIIIBI}[34{SRuntimeValueInfo=iS}]IIIIQBQIBBBB^{SRemapIABInfo}II}16I24I28': unsupported encoding ']')
  - (char)generate3DStateClip:(id)a0;
  - (char)generate3DStateConstants:(id)a0;
  - (char)generate3DStateDS:(id)a0;
  - (char)generate3DStateHS:(id)a0;
  - (char)generate3DStatePS:(id)a0;
  - (char)generate3DStateSBE:(id)a0;
  - (char)generate3DStateTE:(id)a0;
  - (char)generate3DStateURB:(id)a0;
  - (char)generate3DStateWM:(id)a0;
  - (void)generateBindingWorkarounds:(id)a0;
  - (char)generateBindlessFallbackData;
  - (char)generateBlendState:(const MTLRenderPipelineDescriptorPrivate *)a0 device:(id)a1;
  - (char)generateIndirectCommandsWithDevice:(id)a0 vertexVariant:(id)a1 fragmentVariant:(id)a2 resourceIndex:(unsigned long long)a3;
  // generateInlineConstantsWithDevice:vertexVariant:fragmentVariant:psoHeader:  (undecoded encoding 'c48@0:8@16@24@32^{sIGPSOHeader=[64{sIGPSODelta=QQI}]QQ(sIGPSOFlags={?=b1b1b1b1b1b1b1b1b1b1b1b1b1b19}I){sIGPSOPatchCommands={sIG3dStateSamplerStatePointers={SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}}{sIG3dStateConstants={SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}}{SGfx3dStateVertexBuffers={SGfx3dStateVertexBuffersHeader=b8b8b8b3b2b3}[33{SGfxVertexBufferState=b12b1b1b1b2b6b3b6QI}]}}[3{sIGPSOSimplePushData=III}][3{sIGPSOSimplePushData=III}][3{sIGPSOSimplePushData=III}]{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineConstant=QII}{sIGPSOInlineConstant=QII}I}40': ran out of encoding)
  // generateInlineSamplersWithDevice:vertexVariant:fragmentVariant:psoHeader:  (undecoded encoding 'c48@0:8@16@24@32^{sIGPSOHeader=[64{sIGPSODelta=QQI}]QQ(sIGPSOFlags={?=b1b1b1b1b1b1b1b1b1b1b1b1b1b19}I){sIGPSOPatchCommands={sIG3dStateSamplerStatePointers={SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}}{sIG3dStateConstants={SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}}{SGfx3dStateVertexBuffers={SGfx3dStateVertexBuffersHeader=b8b8b8b3b2b3}[33{SGfxVertexBufferState=b12b1b1b1b2b6b3b6QI}]}}[3{sIGPSOSimplePushData=III}][3{sIGPSOSimplePushData=III}][3{sIGPSOSimplePushData=III}]{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineConstant=QII}{sIGPSOInlineConstant=QII}I}40': ran out of encoding)
  // generatePsoConstantOffsets:  (undecoded encoding 'v24@0:8^{sIGPSOHeader=[64{sIGPSODelta=QQI}]QQ(sIGPSOFlags={?=b1b1b1b1b1b1b1b1b1b1b1b1b1b19}I){sIGPSOPatchCommands={sIG3dStateSamplerStatePointers={SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}}{sIG3dStateConstants={SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}}{SGfx3dStateVertexBuffers={SGfx3dStateVertexBuffersHeader=b8b8b8b3b2b3}[33{SGfxVertexBufferState=b12b1b1b1b2b6b3b6QI}]}}[3{sIGPSOSimplePushData=III}][3{sIGPSOSimplePushData=III}][3{sIGPSOSimplePushData=III}]{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineConstant=QII}{sIGPSOInlineConstant=QII}I}16': ran out of encoding)
  // generateSamplerDeclHash:  (undecoded encoding 'I24@0:8r^{SCompilerOutputCommon=Q^vI^II^II^{SConstantGatherEntry}ISIQ[64c]QQQQQIIIIIIIIII[128{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][32{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][32[128B]][159{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][64{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][3{SSimplePushInfo=iII}][32Q]IIII^vIiIIIBBQIBIIiI[159B]BBBBBIII[34I]I^v^vI[3^v][3I][3^{SRelocEntry}][3I]^{SFunctionAttributes}I{SCompileTimeStat=QQQQ}B{SShaderStageBTLayout=IIIIIIIIIIIIIIIIIIIIIIIIIIBI}[34{SRuntimeValueInfo=iS}]IIIIQBQIBBBB^{SRemapIABInfo}II}16': unsupported encoding ']')
  // generateSamplerToTextureMap:table:  (undecoded encoding 'c32@0:8r^{SCompilerOutputCommon=Q^vI^II^II^{SConstantGatherEntry}ISIQ[64c]QQQQQIIIIIIIIII[128{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][32{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][32[128B]][159{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][64{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][3{SSimplePushInfo=iII}][32Q]IIII^vIiIIIBBQIBIIiI[159B]BBBBBIII[34I]I^v^vI[3^v][3I][3^{SRelocEntry}][3I]^{SFunctionAttributes}I{SCompileTimeStat=QQQQ}B{SShaderStageBTLayout=IIIIIIIIIIIIIIIIIIIIIIIIIIBI}[34{SRuntimeValueInfo=iS}]IIIIQBQIBBBB^{SRemapIABInfo}II}16^{sSamplerToTextureMap=C[128C]}24': unsupported encoding ']')
  - (char)generateShaderState:(id)a0 vertexVariant:(id)a1 fragmentVariant:(id)a2 device:(id)a3;
  - (unsigned int)getUrbSizeInUrbAllocations;
  - (id)initWithDevice:(id)a0 pipelineStateDescriptor:(id)a1 vertexVariant:(id)a2 fragmentVariant:(id)a3;
  - (char)populateURBState:(sURBInfo *)a0 stageIndex:(unsigned int)a1 startAddress:(unsigned int *)a2;
  // setupBindlessFallbackData:fallbackData:stageIndex:  (undecoded encoding 'v36@0:8r^{SCompilerOutputCommon=Q^vI^II^II^{SConstantGatherEntry}ISIQ[64c]QQQQQIIIIIIIIII[128{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][32{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][32[128B]][159{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][64{SBufferTypeInfo=IIIIBBiIIiBBBBBBB}][3{SSimplePushInfo=iII}][32Q]IIII^vIiIIIBBQIBIIiI[159B]BBBBBIII[34I]I^v^vI[3^v][3I][3^{SRelocEntry}][3I]^{SFunctionAttributes}I{SCompileTimeStat=QQQQ}B{SShaderStageBTLayout=IIIIIIIIIIIIIIIIIIIIIIIIIIBI}[34{SRuntimeValueInfo=iS}]IIIIQBQIBBBB^{SRemapIABInfo}II}16^{IGBindlessFallback=BIIITQQQIIIIIIIIII[128{IGBindlessFallbackElement=IIIB}][16{IGBindlessFallbackElement=IIIB}][35{IGStatelessFallbackElement=IQIBi}]}24I32': unsupported encoding ']')
  - (char)setupURBState:(unsigned int)a0;
  - (void)updatePSOAllocatedSize:(unsigned long long)a0;
  - (unsigned int)calculateIndirectCommandSize:(char)a0;
  - (char)generate3DStateConstantsVS:(id)a0 posh:(bool)a1;
  - (char)generate3DStateVF:(id)a0 posh:(bool)a1;
  - (char)generate3DStateVS:(id)a0 posh:(bool)a1;
  - (unsigned int)generateIndirectCommandsWithBuffer:(char *)a0 deltaFlags:(sIGPSODeltaFlags *)a1 posh:(char)a2;
  // generatePatchCommandsWithBuffer:posh:  (undecoded encoding 'v28@0:8^{sIGPSOHeader=[64{sIGPSODelta=QQI}]QQ(sIGPSOFlags={?=b1b1b1b1b1b1b1b1b1b1b1b1b1b19}I){sIGPSOPatchCommands={sIG3dStateSamplerStatePointers={SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}{SGfx3dStateSamplerStatePointers=b8b8b8b3b2b3b5b27}}{sIG3dStateConstants={SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}{SGfx3dStateConstant=b8b1b6b1b8b3b2b3{SGfx3dStateConstantBody=b16b16b16b16QQQQ}}}{SGfx3dStateVertexBuffers={SGfx3dStateVertexBuffersHeader=b8b8b8b3b2b3}[33{SGfxVertexBufferState=b12b1b1b1b2b6b3b6QI}]}}[3{sIGPSOSimplePushData=III}][3{sIGPSOSimplePushData=III}][3{sIGPSOSimplePushData=III}]{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineSamplers=II[16I]}{sIGPSOInlineConstant=QII}{sIGPSOInlineConstant=QII}I}16c24': ran out of encoding)
  - (char)generateSampleMask:(const MTLRenderPipelineDescriptorPrivate *)a0;
  - (bool)isValidLpSku;
@end

@interface MTLIGSampler : _MTLSamplerState {
  {SGfxSamplerState="AnisotropicAlgorithm"b1"TextureLodBias"b13"MinModeFilter"b3"MagModeFilter"b3"MipModeFilter"b2"CoarseLodQualityMode"b5"LodPreclampMode"b2"TextureBorderColorMode"b1"CpsLodCompensationEnable"b1"SamplerDisable"b1"CubeSurfaceControlMode"b1"ShadowFunction"b3"ChromaKeyMode"b1"ChromaKeyIndex"b2"ChromaKeyEnable"b1"MaxLod"b12"MinLod"b12"LodClampMagnificationMode"b1"SrgbDecode"b1"ReturnFilterWeightForNullTexels"b1"ReturnFilterWeightForBorderTexels"b1"Reserved_68"b2"IndirectStatePointer"b18"Reserved_88"b8"TczAddressControlMode"b3"TcyAddressControlMode"b3"TcxAddressControlMode"b3"ReductionTypeEnable"b1"NonNormalizedCoordinateEnable"b1"TrilinearFilterQuality"b2"RAddressMinFilterRoundingEnable"b1"RAddressMagFilterRoundingEnable"b1"VAddressMinFilterRoundingEnable"b1"VAddressMagFilterRoundingEnable"b1"UAddressMinFilterRoundingEnable"b1"UAddressMagFilterRoundingEnable"b1"MaximumAnisotropy"b3"ReductionType"b2"Reserved_120"b8} samplerState;  // offset 48, size 16
  {SGfxSamplerIndirectState=""(?="BorderColorRed"f"Red"f)""(?="BorderColorGreen"f"Green"f)""(?="BorderColorBlue"f"Blue"f)""(?="BorderColorAlpha"f"Alpha"f)} borderColorState;  // offset 64, size 16
  B hasBorderColor;  // offset 80, size 1
  C borderColor;  // offset 81, size 1
  B hasClampBorderAddressMode;  // offset 82, size 1
  I hash;  // offset 84, size 4
  Q _uniqueIdentifier;  // offset 88, size 8
  I bindlessOffset;  // offset 96, size 4
  ^v fixedAllocator;  // offset 104, size 8
}
  - (unsigned long long)uniqueIdentifier;
  - (unsigned long long)resourceIndex;
  - (id)initWithDevice:(id)a0 samplerDescriptor:(id)a1;
  - (unsigned int)fixedHeapOffset;
  - (unsigned int)fixedHeapOffsetAtIndex:(unsigned long long)a0;
  - (unsigned int)hasFixedHeapOffset;
  - (char)initializeSamplerState:(id)a0;
@end

