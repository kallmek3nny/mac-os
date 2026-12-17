struct IOGPUCommandQueueCommandBufferArgs {
  unsigned int f0;
  unsigned int f1;
  unsigned int f2;
  ? f3;
  ? f4;
  unsigned int f5;
};

struct IOGPUKernelCommandSignalEventAgentArgs {
  unsigned int f0;
  unsigned int f1;
  unsigned long long f2;
  unsigned long long f3;
};

struct IOGPUKernelCommandSignalOrWaitEventArgs {
  unsigned int f0;
  unsigned int f1;
  unsigned long long f2;
};

struct IOGPUMetalCommandBufferResourceInfo {
  unsigned long long f0;
  unsigned int * f1;
  unsigned int * f2;
  unsigned int * f3;
  id f4;
  IOGPUResourceInfo f5;
};

struct IOGPUMetalCommandBufferSidebandBuffer {
  id f0;
  char * f1;
  char * f2;
  char * f3;
};

struct IOGPUMetalCommandBufferStorage {
  id f0;
  IOGPUMetalCommandBufferStoragePool * f1;
  ? f2;
  id f3;
  char * f4;
  char * f5;
  char * f6;
  IOGPUMetalCommandBufferSidebandBuffer f7;
  id f8;
  char * f9;
  char * f10;
  IOGPUSegmentListHeader * f11;
  IOGPUSegmentResourceListHeader * f12;
  IOGPUSegmentResourceDescriptorGroup * f13;
  IOGPUResourceList f14;
  id f15;
  id f16;
  unsigned long long f17;
  unsigned long long f18;
  id * f19;
  IOGPUMetalCommandBufferResourceInfo * f20;
  id f21;
  id * f22;
  unsigned int f23;
  unsigned long long f24;
  IOGPUSegmentListShmemHeader * f25;
  IOGPUSegmentKernelCommmandListHeader * f26;
  unsigned int f27;
  unsigned int f28;
  int f29;
  int f30;
  unsigned int f31;
  IOGPUSegmentResourceListHeader * f32;
  IOGPUSegmentResourceDescriptorGroup * f33;
  unsigned int f34;
  id f35;
  char * f36;
  char * f37;
  sIOGPUKernelCommandSetResourceGroupsArgs * f38;
  id[2@] f39;
};

struct IOGPUResourceInfo {
  __IOSurface * f0;
  unsigned int /*:56*/ f1;
  unsigned int /*:8*/ f2;
  unsigned int f3;
};

struct IOGPUResourceList {
  unsigned int *[114I] f0;
  unsigned long long * f1;
  ? * f2;
  unsigned int f3;
  unsigned int f4;
  unsigned int f5;
  unsigned int f6;
  unsigned int f7;
  unsigned int f8;
  unsigned int f9;
  unsigned int f10;
  IOGPUSegmentResourceDescriptorGroup * f11;
  unsigned long long f12;
  unsigned long long f13;
  unsigned int f14;
  unsigned int f15;
  unsigned int f16;
  unsigned int f17;
  unsigned int f18;
  unsigned int f19;
  unsigned int f20;
  void * /* unknown */ * f21;
  void * f22;
};

struct IndirectArgumentBufferCapabilities {
  unsigned int /*:1*/ f0;
  unsigned int /*:1*/ f1;
  unsigned int /*:1*/ f2;
  unsigned int /*:29*/ f3;
};

struct MTLResourceID {
  unsigned long long f0;
};

struct MTLTargetDeviceArch {
  unsigned long long f0;
  unsigned int f1;
  char * f2;
};

struct _NSRange {
  unsigned long long f0;
  unsigned long long f1;
};

// Generated from /System/Library/PrivateFrameworks/IOGPU.framework/Versions/A/IOGPU
// image base 0x7ff903595000, rebuild pointers <sharedRegionStart base=0x7ff800000000>
// Declarations are decoded from the shipped ObjC type encodings, not from
// documentation: argument types, struct layouts and ivar offsets are the
// ones this build actually uses.
#import <Foundation/Foundation.h>

@protocol MTLAccelerationStructure
  // required instance
  - (MTLResourceID)gpuResourceID;
  - (unsigned long long)size;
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

@protocol MTLEvent
  // required instance
  - (id)device;
  - (id)label;
  - (void)setLabel:(id)a0;
@end

@protocol MTLFence
  // required instance
  - (id)device;
  - (id)label;
  - (void)setLabel:(id)a0;
@end

@protocol MTLFenceSPI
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

@protocol MTLLateEvalEvent
@end

@protocol MTLResidencySet
  // required instance
  - (unsigned long long)allocationCount;
  - (void)addAllocation:(id)a0;
  - (void)addAllocations:(const id *)a0 count:(unsigned long long)a1;
  - (id)allAllocations;
  - (unsigned long long)allocatedSize;
  - (void)commit;
  - (char)containsAllocation:(id)a0;
  - (id)device;
  - (void)endResidency;
  - (id)label;
  - (void)removeAllAllocations;
  - (void)removeAllocation:(id)a0;
  - (void)removeAllocations:(const id *)a0 count:(unsigned long long)a1;
  - (void)requestResidency;
@end

@protocol MTLResidencySetSPI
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

@protocol MTLSharedEvent
  // required instance
  - (id)newSharedEventHandle;
  - (void)notifyListener:(id)a0 atValue:(unsigned long long)a1 block:(id /* block */)a2;
  - (void)setSignaledValue:(unsigned long long)a0;
  - (unsigned long long)signaledValue;
  - (char)waitUntilSignaledValue:(unsigned long long)a0 timeoutMS:(unsigned long long)a1;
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

@interface IOGPUMTLEvent : NSObject {
  ^{__IOGPUDevice={__CFRuntimeBase=QAQ}II^I^^IiIIII{os_unfair_lock_s=I}QQQQ^{IOGPUDeviceCommPage}^{IOGPUClientSharedGlobalRO}@?{os_unfair_lock_s=I}{shmemlog_list=^{_s_shmemlog_}}QQQ{IOGPUDeviceConfigData=IIQQIIQQQII}} _deviceRef;  // offset 8, size 8
  I _eventName;  // offset 16, size 4
  Q _globalTraceObjectID;  // offset 24, size 8
  Q _eventOptions;  // offset 32, size 8
  c _enableBarrier;  // offset 40, size 1
}
  - (void)dealloc;
  - (char)enableBarrier;
  - (void)setEnableBarrier:(char)a0;
  - (char)supportsRollback;
  - (unsigned int)_encodeIOGPUKernelConditionalEventAbortCommandArgs:(IOGPUKernelCommandSignalOrWaitEventArgs *)a0;
  - (unsigned int)_encodeIOGPUKernelSignalEventAgentCommandArgs:(IOGPUKernelCommandSignalEventAgentArgs *)a0 value:(unsigned long long)a1 agentMask:(unsigned long long)a2;
  - (unsigned int)_encodeIOGPUKernelSignalEventCommandArgs:(IOGPUKernelCommandSignalOrWaitEventArgs *)a0 value:(unsigned long long)a1;
  - (unsigned int)_encodeIOGPUKernelSignalEventScheduledCommandArgs:(IOGPUKernelCommandSignalOrWaitEventArgs *)a0;
  - (unsigned int)_encodeIOGPUKernelWaitEventCommandArgs:(IOGPUKernelCommandSignalOrWaitEventArgs *)a0 value:(unsigned long long)a1 timeout:(unsigned int)a2;
  // initWithDeviceRef:  (undecoded encoding '@24@0:8^{__IOGPUDevice={__CFRuntimeBase=QAQ}II^I^^IiIIII{os_unfair_lock_s=I}QQQQ^{IOGPUDeviceCommPage}^{IOGPUClientSharedGlobalRO}@?{os_unfair_lock_s=I}{shmemlog_list=^{_s_shmemlog_}}QQQ{IOGPUDeviceConfigData=IIQQIIQQQII}}16': unsupported encoding 'A')
  // initWithDeviceRef:options:  (undecoded encoding '@32@0:8^{__IOGPUDevice={__CFRuntimeBase=QAQ}II^I^^IiIIII{os_unfair_lock_s=I}QQQQ^{IOGPUDeviceCommPage}^{IOGPUClientSharedGlobalRO}@?{os_unfair_lock_s=I}{shmemlog_list=^{_s_shmemlog_}}QQQ{IOGPUDeviceConfigData=IIQQIIQQQII}}16Q24': unsupported encoding 'A')
@end

@interface IOGPUMTLFence : NSObject {
  ^{__IOGPUDevice={__CFRuntimeBase=QAQ}II^I^^IiIIII{os_unfair_lock_s=I}QQQQ^{IOGPUDeviceCommPage}^{IOGPUClientSharedGlobalRO}@?{os_unfair_lock_s=I}{shmemlog_list=^{_s_shmemlog_}}QQQ{IOGPUDeviceConfigData=IIQQIIQQQII}} _deviceRef;  // offset 8, size 8
  I _fenceName;  // offset 16, size 4
}
  - (void)dealloc;
  // initWithDevice:  (undecoded encoding '@24@0:8^{__IOGPUDevice={__CFRuntimeBase=QAQ}II^I^^IiIIII{os_unfair_lock_s=I}QQQQ^{IOGPUDeviceCommPage}^{IOGPUClientSharedGlobalRO}@?{os_unfair_lock_s=I}{shmemlog_list=^{_s_shmemlog_}}QQQ{IOGPUDeviceConfigData=IIQQIIQQQII}}16': unsupported encoding 'A')
@end

@interface IOGPUMTLLateEvalEvent : NSObject {
  ^{__IOGPUDevice={__CFRuntimeBase=QAQ}II^I^^IiIIII{os_unfair_lock_s=I}QQQQ^{IOGPUDeviceCommPage}^{IOGPUClientSharedGlobalRO}@?{os_unfair_lock_s=I}{shmemlog_list=^{_s_shmemlog_}}QQQ{IOGPUDeviceConfigData=IIQQIIQQQII}} _deviceRef;  // offset 8, size 8
  I _eventName;  // offset 16, size 4
  Q _globalTraceObjectID;  // offset 24, size 8
}
  - (void)dealloc;
  // initWithDevice:  (undecoded encoding '@24@0:8^{__IOGPUDevice={__CFRuntimeBase=QAQ}II^I^^IiIIII{os_unfair_lock_s=I}QQQQ^{IOGPUDeviceCommPage}^{IOGPUClientSharedGlobalRO}@?{os_unfair_lock_s=I}{shmemlog_list=^{_s_shmemlog_}}QQQ{IOGPUDeviceConfigData=IIQQIIQQQII}}16': unsupported encoding 'A')
  - (void)setSignaledValue:(unsigned long long)a0;
  - (unsigned long long)signaledValue;
@end

@interface IOGPUMemoryInfo : NSObject {
  ^v memlist_key;  // offset 8, size 8
  @"IOGPUMetalResource" fResourceListHead;  // offset 16, size 8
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

@interface IOGPUMetalAccelerationStructure : IOGPUMetalResource {
  @"IOGPUMetalBuffer<MTLBuffer>" _buffer;  // offset 304, size 8
  Q _bufferOffset;  // offset 312, size 8
  @"MTLAccelerationStructureDescriptor" _descriptor;  // offset 320, size 8
  Q _resourceIndex;  // offset 328, size 8
}
  - (void)dealloc;
  - (unsigned long long)uniqueIdentifier;
  - (unsigned long long)accelerationStructureUniqueIdentifier;
  - (unsigned long long)allocatedSize;
  - (id)buffer;
  - (unsigned long long)bufferOffset;
  - (id)descriptor;
  - (unsigned long long)gpuHandle;
  - (MTLResourceID)gpuResourceID;
  - (id)heap;
  - (unsigned long long)heapOffset;
  - (char)isAliasable;
  - (void)makeAliasable;
  - (unsigned long long)resourceIndex;
  - (void)setDescriptor:(id)a0;
  - (unsigned long long)size;
  - (void)copyPropertiesFromBuffer:(id)a0;
  - (id)initWithBuffer:(id)a0 offset:(unsigned long long)a1;
  - (id)initWithBuffer:(id)a0 offset:(unsigned long long)a1 resourceIndex:(unsigned long long)a2;
@end

@interface IOGPUMetalBlitCommandEncoder : IOGPUMetalCommandEncoder {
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

@interface IOGPUMetalBuffer : IOGPUMetalResource {
  ^v _pointer;  // offset 304, size 8
  @? _deallocator;  // offset 312, size 8
  @"IOGPUMetalBuffer" _primaryBuffer;  // offset 320, size 8
  s _primaryHeapIndex;  // offset 328, size 2
  s _primaryBufferIndex;  // offset 330, size 2
  Q _primaryBufferOffset;  // offset 336, size 8
  Q _length;  // offset 344, size 8
  ^{__IOSurface=} _iosurface;  // offset 352, size 8
  ^{__IOSurface=} _aneIOSurface;  // offset 360, size 8
}
  - (void)dealloc;
  - (id)description;
  - (unsigned long long)length;
  - (void)didModifyRange:(_NSRange)a0;
  - (__IOSurface *)_aneIOSurface;
  - (void)addDebugMarker:(id)a0 range:(_NSRange)a1;
  - (unsigned long long)allocatedSize;
  - (void *)contents;
  - (char)detachBacking;
  - (id)formattedDescription:(unsigned long long)a0;
  - (__IOSurface *)iosurface;
  - (id)newLinearTextureWithDescriptor:(id)a0 offset:(unsigned long long)a1 bytesPerRow:(unsigned long long)a2 bytesPerImage:(unsigned long long)a3;
  - (id)newRemoteBufferViewForDevice:(id)a0;
  - (id)remoteStorageBuffer;
  - (void)removeAllDebugMarkers;
  - (char)replaceBackingWithBytesNoCopy:(void *)a0 length:(unsigned long long)a1 deallocator:(id /* block */)a2;
  - (char)replaceBackingWithRanges:(id)a0 readOnly:(char)a1;
  - (int)setOwnerWithIdentity:(unsigned int)a0;
  - (__CFArray *)copyAnnotations;
  - (id)initStandinWithDevice:(id)a0 bytesNoCopy:(void *)a1 length:(unsigned long long)a2 deallocator:(id /* block */)a3;
  // initWithDevice:iosurface:args:argsSize:  (undecoded encoding '@44@0:8@16^{__IOSurface=}24^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}32I40': ran out of encoding)
  // initWithDevice:pointer:length:options:sysMemSize:vidMemSize:args:argsSize:deallocator:  (undecoded encoding '@84@0:8@16^v24Q32Q40Q48Q56^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}64I72@?76': ran out of encoding)
  // initWithDevice:remoteStorageBuffer:args:argsSize:  (undecoded encoding '@44@0:8@16@24^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}32I40': ran out of encoding)
  - (id)initWithHeap:(id)a0 resource:(id)a1 offset:(unsigned long long)a2 length:(unsigned long long)a3;
  // initWithDevice:addressRanges:addressRangeCount:length:options:gpuAddress:args:argsSize:  (undecoded encoding '@76@0:8@16^{IOGPUAddressRange=QQ}24Q32Q40Q48Q56^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}64I72': ran out of encoding)
  // initWithDevice:iosurface:gpuAddress:args:argsSize:  (undecoded encoding '@52@0:8@16^{__IOSurface=}24Q32^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}40I48': ran out of encoding)
  // initWithDevice:pointer:length:alignment:options:sysMemSize:gpuAddress:args:argsSize:deallocator:  (undecoded encoding '@88@0:8@16^v24Q32I40Q44Q52Q60^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}68I76@?80': ran out of encoding)
  // initWithDevice:pointer:length:alignment:options:sysMemSize:gpuAddress:gpuTag:args:argsSize:deallocator:  (undecoded encoding '@96@0:8@16^v24Q32I40Q44Q52Q60Q68^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}76I84@?88': ran out of encoding)
  // initWithDevice:pointer:length:options:sysMemSize:gpuAddress:args:argsSize:deallocator:  (undecoded encoding '@84@0:8@16^v24Q32Q40Q48Q56^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}64I72@?76': ran out of encoding)
  - (id)initWithHeap:(id)a0 resource:(id)a1 offset:(unsigned long long)a2 length:(unsigned long long)a3 gpuTag:(unsigned long long)a4;
  // initWithPrimaryBuffer:heapIndex:bufferIndex:bufferOffset:length:args:argsSize:  (undecoded encoding '@60@0:8@16s24s28Q32Q40^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}48I56': ran out of encoding)
  // initWithPrimaryBuffer:heapIndex:bufferIndex:bufferOffset:length:args:argsSize:gpuTag:  (undecoded encoding '@68@0:8@16s24s28Q32Q40^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}48I56Q60': ran out of encoding)
@end

@interface IOGPUMetalCommandBuffer : _MTLCommandBuffer {
  @"IOGPUMetalDevice<MTLDevice>" _device;  // offset 672, size 8
  ^{IOGPUMetalCommandBufferStorage=@^{IOGPUMetalCommandBufferStoragePool}{?=^{IOGPUMetalCommandBufferStorage}^^{IOGPUMetalCommandBufferStorage}}@***{IOGPUMetalCommandBufferSidebandBuffer=@***}@**^{IOGPUSegmentListHeader}^{IOGPUSegmentResourceListHeader}^{IOGPUSegmentResourceDescriptorGroup}{IOGPUResourceList=[114I]^I^Q^(?)IIIIIIII^{IOGPUSegmentResourceDescriptorGroup}QQIIIIIII^?^v}@@QQ^@^{IOGPUMetalCommandBufferResourceInfo}@^@IQ^{IOGPUSegmentListShmemHeader}^{IOGPUSegmentKernelCommmandListHeader}IIiiI^{IOGPUSegmentResourceListHeader}^{IOGPUSegmentResourceDescriptorGroup}I@**^{sIOGPUKernelCommandSetResourceGroupsArgs}[2@]@} _storage;  // offset 680, size 8
  ^Q _submitToHardwareTimeStampPointer;  // offset 688, size 8
  Q _protectionOptions;  // offset 696, size 8
  ^v _scheduledCallbackBlockPtr;  // offset 704, size 8
  ^v _completedCallbackBlockPtr;  // offset 712, size 8
  @"NSObject<OS_dispatch_semaphore>" _commitAndResetSem;  // offset 720, size 8
  @"NSMutableSet" _purgedResources;  // offset 728, size 8
  Q _gpuFaultAddress;  // offset 736, size 8
}
  - (void)dealloc;
  - (void)pushDebugGroup:(id)a0;
  - (void)useInternalResidencySets:(const id *)a0 count:(unsigned long long)a1;
  - (void)doCorruptCBSPI:(int)a0;
  - (void)addPurgedHeap:(id)a0;
  - (void)addPurgedResource:(id)a0;
  - (void)commit;
  - (id)device;
  - (void)encodeConditionalAbortEvent:(id)a0;
  - (void)encodeSignalEvent:(id)a0 value:(unsigned long long)a1;
  - (void)encodeSignalEvent:(id)a0 value:(unsigned long long)a1 agentMask:(unsigned long long)a2;
  - (void)encodeSignalEventScheduled:(id)a0 value:(unsigned long long)a1;
  - (void)encodeWaitForEvent:(id)a0 value:(unsigned long long)a1;
  - (void)encodeWaitForEvent:(id)a0 value:(unsigned long long)a1 timeout:(unsigned int)a2;
  - (void)popDebugGroup;
  - (unsigned long long)protectionOptions;
  - (void)setLabel:(id)a0;
  - (void)setProtectionOptions:(unsigned long long)a0;
  - (void)setResponsibleTaskIDs:(const unsigned int *)a0 count:(unsigned int)a1;
  - (void)useInternalResidencySet:(id)a0;
  - (void)useResidencySet:(id)a0;
  - (void)useResidencySets:(const id *)a0 count:(unsigned long long)a1;
  - (void)validate;
  - (void)_debugBytes:(const char *)a0 length:(unsigned long long)a1 output_type:(unsigned int)a2;
  - (void)growSegmentList;
  - (void)_encodePurgedResources;
  - (void *)_reserveKernelCommandBufferSpace:(unsigned long long)a0;
  - (id)akPrivateResourceList;
  - (id)akResourceList;
  - (void)allocCommandBufferResourceAtIndex:(unsigned int)a0;
  - (void)beginSegment:(void *)a0;
  - (IOGPUMetalCommandBufferResourceInfo *)commandBufferResourceInfo;
  - (IOGPUMetalCommandBufferStorage *)commandBufferStorage;
  - (void)commitAndReset;
  - (void)commitEncoder;
  - (void)didCompleteWithStartTime:(unsigned long long)a0 endTime:(unsigned long long)a1 error:(id)a2;
  - (void)encodeSubmitSleepMS:(unsigned int)a0;
  - (void)endCurrentSegment;
  - (void)getCurrentKernelCommandBufferPointer:(void * *)a0 end:(void * *)a1;
  - (void)getCurrentKernelCommandBufferStart:(void * *)a0 current:(void * *)a1 end:(void * *)a2;
  // getSegmentListHeader  (undecoded encoding '^{IOGPUSegmentListHeader=QII[0{IOGPUSegmentResourceListHeader=QIIIIII[0{IOGPUSegmentResourceDescriptorGroup=[6I][6I][6S]SS}]}]}16@0:8': unsupported encoding '}')
  - (char)getSegmentListLockedPeerIndex:(unsigned int *)a0;
  - (void)getSegmentListPointerStart:(void * *)a0 current:(void * *)a1 end:(void * *)a2;
  - (void)growKernelCommandBuffer:(unsigned long long)a0;
  - (id)initWithQueue:(id)a0 retainedReferences:(char)a1;
  - (id)initWithQueue:(id)a0 retainedReferences:(char)a1 synchronousDebugMode:(char)a2;
  - (void)kernelCommandCollectTimeStamp;
  - (void)kprintfBytes:(const char *)a0 length:(unsigned long long)a1;
  - (void)setCurrentCommandEncoder:(id)a0;
  - (void)setCurrentKernelCommandBufferPointer:(void *)a0;
  - (void)setCurrentSegmentListPointer:(void *)a0;
  - (void)setSegmentListLockedPeerIndex:(unsigned int)a0;
  - (void)getDebugBufferPointerStart:(void * *)a0 end:(void * *)a1;
  - (unsigned long long)gpuFaultAddress;
  - (void)allocDebugBuffer;
  - (void)allocateSidebandBuffer:(unsigned int)a0;
  - (void)fillCommandBufferArgs:(IOGPUCommandQueueCommandBufferArgs *)a0 commandQueue:(id)a1;
  - (void)growDebugBuffer:(unsigned int)a0;
  - (void)growSidebandBuffer:(unsigned int)a0;
  - (IOGPUResourceList *)ioGPUResourceList;
@end

@interface IOGPUMetalCommandEncoder : _MTLCommandEncoder {
}
  - (void)pushDebugGroup:(id)a0;
  - (void)endEncoding;
  - (unsigned long long)globalTraceObjectID;
  - (void)popDebugGroup;
  - (void)setLabel:(id)a0;
  - (id)initWithCommandBuffer:(id)a0;
@end

@interface IOGPUMetalCommandQueue : _MTLCommandQueue {
  ^{__IOGPUCommandQueue=} _commandQueue;  // offset 680, size 8
  @"IOGPUMetalDevice<MTLDevice>" _device;  // offset 688, size 8
  c _disableAsyncCompletionDispatch;  // offset 696, size 1
  Q _priority;  // offset 704, size 8
  Q _backgroundPriority;  // offset 712, size 8
  [2@"NSCountedSet"] _resourceGroups;  // offset 720, size 16
  {os_unfair_lock_s="_os_unfair_lock_opaque"I} _resourceGroupsLock;  // offset 736, size 4
}
  - (void)dealloc;
  - (void)addInternalResidencySets:(id *)a0 count:(unsigned long long)a1;
  - (char)setGPUPriority:(unsigned long long)a0;
  - (void)addInternalResidencySet:(id)a0;
  - (void)addResidencySet:(id)a0;
  - (void)addResidencySets:(id *)a0 count:(unsigned long long)a1;
  - (id)device;
  - (void)dispatchAvailableCompletionNotifications;
  - (unsigned long long)getBackgroundGPUPriority;
  - (unsigned long long)getGPUPriority;
  - (void)removeInternalResidencySet:(id)a0;
  - (void)removeInternalResidencySets:(id *)a0 count:(unsigned long long)a1;
  - (void)removeResidencySet:(id)a0;
  - (void)removeResidencySets:(id *)a0 count:(unsigned long long)a1;
  - (char)setBackgroundGPUPriority:(unsigned long long)a0;
  - (char)setBackgroundGPUPriority:(unsigned long long)a0 offset:(unsigned short)a1;
  - (void)setCompletionQueue:(id)a0;
  - (char)setGPUPriority:(unsigned long long)a0 offset:(unsigned short)a1;
  - (void)setLabel:(id)a0;
  - (id)initWithDevice:(id)a0 descriptor:(id)a1;
  - (char)_setGPUPriority:(unsigned long long)a0 backgroundPriority:(unsigned long long)a1;
  - (void)submitCommandBuffers:(id *)a0 count:(unsigned long long)a1;
  - (void)_submitCommandBuffers:(id *)a0 count:(unsigned long long)a1;
@end

@interface IOGPUMetalComputeCommandEncoder : IOGPUMetalCommandEncoder {
}
  - (void)useHeaps:(const id *)a0 count:(unsigned long long)a1;
  - (void)executeCommandsInBuffer:(id)a0 indirectBuffer:(id)a1 indirectBufferOffset:(unsigned long long)a2;
  - (void)executeCommandsInBuffer:(id)a0 withRange:(_NSRange)a1;
  - (void)memoryBarrierWithResources:(const id *)a0 count:(unsigned long long)a1;
  - (void)memoryBarrierWithScope:(unsigned long long)a0;
  - (void)sampleCountersInBuffer:(id)a0 atSampleIndex:(unsigned long long)a1 withBarrier:(char)a2;
  - (void)setAccelerationStructure:(id)a0 atBufferIndex:(unsigned long long)a1;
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
  - (void *)getBufferContentsAtIndex:(unsigned long long)a0;
  - (id)getComputePipelineState;
  - (void)setFunctionTable:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setFunctionTables:(const id *)a0 withRange:(_NSRange)a1;
@end

@interface IOGPUMetalDebugCommandEncoder : _MTLDebugCommandEncoder {
  ^v _kernelCommandBufferCurrent;  // offset 120, size 8
  ^v _kernelCommandBufferEnd;  // offset 128, size 8
  ^{IOGPUResourceList=[114I]^I^Q^(?)IIIIIIII^{IOGPUSegmentResourceDescriptorGroup}QQIIIIIII^?^v} _resourceList;  // offset 136, size 8
  @"MTLResourceList" _api_resourceList;  // offset 144, size 8
}
  - (void)dealloc;
  - (void)endEncoding;
  - (void)IOLogBytes:(const char *)a0 length:(unsigned long long)a1;
  - (void)addAPIResource:(id)a0;
  - (unsigned int)addDebugResourceListInfo:(IOGPUResourceInfo *)a0 flag:(unsigned int)a1;
  - (void)debugBytes:(const char *)a0 length:(unsigned long long)a1 output_type:(unsigned int)a2;
  - (id)initWithCommandBuffer:(id)a0;
  - (void)kprintfBytes:(const char *)a0 length:(unsigned long long)a1;
  - (void *)reserveKernelCommandBufferSpace:(unsigned long long)a0;
  - (void)restartDebugPass;
@end

@interface IOGPUMetalDevice : _MTLDevice {
  ^{__IOGPUDevice=} _deviceRef;  // offset 656, size 8
  I _acceleratorPort;  // offset 664, size 4
  @"MTLIOAccelService" _acceleratorService;  // offset 672, size 8
  {?="segmentListShmemPool"@"IOGPUMetalDeviceShmemPool""kernelCommandShmemPool"@"IOGPUMetalDeviceShmemPool""sidebandPool"@"IOGPUMetalDeviceShmemPool""hwResourcePools"^@"hwResourcePoolCount"I"akResourceListPool"@"MTLResourceListPool""akPrivateResourceListPool"@"MTLResourceListPool""debugBufferShmemPool"@"IOGPUMetalDeviceShmemPool"} _storageCreateParams;  // offset 680, size 64
  ^{IOGPUMetalCommandBufferStoragePool={gpuStorageQueue=^{IOGPUMetalCommandBufferStorage}^^{IOGPUMetalCommandBufferStorage}}{os_unfair_lock_s=I}iii@} _commandBufferStoragePool;  // offset 744, size 8
  I _configBits;  // offset 752, size 4
  I _deviceBits;  // offset 756, size 4
  Q _textureRam;  // offset 760, size 8
  Q _videoRam;  // offset 768, size 8
  Q _sharedMemorySize;  // offset 776, size 8
  I _accelID;  // offset 784, size 4
  i _numCommandBuffers;  // offset 788, size 4
  Q _segmentByteThreshold;  // offset 792, size 8
  Q _peerGroupID;  // offset 800, size 8
  I _peerIndex;  // offset 808, size 4
  I _peerCount;  // offset 812, size 4
  I _peerMask;  // offset 816, size 4
  @"NSLock" _peerConnectionsLock;  // offset 824, size 8
  [4{?="device"@"IOGPUMetalDevice""refCount"i}] _peerConnections;  // offset 832, size 64
  @"IOGPUMetalDeviceShmemPool" _ioKernelCommandListShmemPool;  // offset 896, size 8
  B _disableGPUIO;  // offset 904, size 1
  ^{IOGPUMetalSuballocator=} _buffer_suballocator;  // offset 912, size 8
  @"NSObject<OS_dispatch_queue>" _device_dispatch_queue;  // offset 920, size 8
  @"NSObject<OS_dispatch_queue>" _device_pool_cleanup_queue;  // offset 928, size 8
  @"NSObject<OS_dispatch_source>" _device_pool_cleanup_source;  // offset 936, size 8
  {os_unfair_lock_s="_os_unfair_lock_opaque"I} _device_pool_cleanup_lock;  // offset 944, size 4
  B _device_pool_cleanup_scheduled;  // offset 948, size 1
  B _device_pool_cleanup_requested;  // offset 949, size 1
  # _bufferClass;  // offset 952, size 8
  Q _registryID;  // offset 960, size 8
  Q _location;  // offset 968, size 8
  Q _locationNumber;  // offset 976, size 8
  Q _maxTransferRate;  // offset 984, size 8
  @"<MTLDeviceSPI>" _deviceWrapper;  // offset 992, size 8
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
  - (id)newLateEvalEvent;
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
  - (char)supportsResourceDetachBacking;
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
  - (__IOGPUDevice *)deviceRef;
  - (void)getBuiltInGPUProperties:(unsigned long long *)a0 transferRate:(unsigned long long *)a1;
  - (void)getExternalGPUProperties:(unsigned long long *)a0 transferRate:(unsigned long long *)a1;
  - (void)getSlottedGPUProperties:(unsigned long long *)a0 transferRate:(unsigned long long *)a1;
  - (unsigned int)hwResourcePoolCount;
  - (id)initWithAcceleratorPort:(unsigned int)a0;
  - (unsigned int)initialKernelCommandShmemSize;
  - (unsigned int)initialSegmentListShmemSize;
  - (char)isBuiltIn;
  - (char)isSlotted;
  - (int)numCommandBuffers;
  - (void)releasePeerConnection:(id)a0;
  - (char)retainPeerConnection:(id)a0;
  - (void)setComputePipelineStateCommandShmemSize:(unsigned int)a0;
  - (void)setHwResourcePool:(id *)a0 count:(int)a1;
  - (void)setSegmentListShmemSize:(unsigned int)a0;
  - (void)updateGPUSelectionProperties;
  - (id)allocBufferSubDataWithLength:(unsigned long long)a0 options:(unsigned long long)a1 alignment:(unsigned long long)a2 heapIndex:(short *)a3 bufferIndex:(short *)a4 bufferOffset:(unsigned long long *)a5 parentAddress:(unsigned long long)a6 parentLength:(unsigned long long)a7;
  - (unsigned int)cmdBufArgsSize;
  - (id)initWithAcceleratorPort:(unsigned int)a0 options:(unsigned long long)a1;
  - (unsigned int)initialDebugBufferShmemSize;
  - (unsigned int)initialIOKernelCommandListShmemSize;
  - (unsigned int)initialSidebandShmemSize;
  + (void)registerDevices;
  + (void)registerAcceleratorService:(id)a0;
@end

@interface IOGPUMetalDeviceAssertion : NSObject {
  {_mach_right_send="mrs_name"I} fSendRight;  // offset 8, size 4
  Q fAssertionType;  // offset 16, size 8
  Q fAssertionOptions;  // offset 24, size 8
}
  - (void)dealloc;
  - (id)initWithDevice:(id)a0 assertionType:(unsigned long long)a1 options:(unsigned long long)a2;
@end

@interface IOGPUMetalDeviceShmem : NSObject {
  {_IOGPUMetalDeviceShmemPrivate="pool"@"IOGPUMetalDeviceShmemPool""entry"{?="tqe_next"@"IOGPUMetalDeviceShmem""tqe_prev"^@}"time_added"Q"trim_level"q"used_history"[8q]"used_history_index"i} _priv;  // offset 8, size 112
  @"IOGPUMetalDevice" _device;  // offset 120, size 8
  I _shmemID;  // offset 128, size 4
  I _shmemSize;  // offset 132, size 4
  ^v _virtualAddress;  // offset 136, size 8
  B purgeable;  // offset 144, size 1
}
  - (void)dealloc;
  - (void *)virtualAddress;
  - (unsigned int)shmemID;
  - (unsigned int)shmemSize;
  - (id)initWithDevice:(id)a0 shmemSize:(unsigned int)a1 shmemType:(int)a2;
@end

@interface IOGPUMetalDeviceShmemPool : NSObject {
  {_IOGPUMetalDeviceShmemPoolPrivate="queue"{shmemPoolQueue="tqh_first"@"IOGPUMetalDeviceShmem""tqh_last"^@}"lock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}"count"i"shmemClass"#"device"@"IOGPUMetalDevice""shmemSize"I"shmemType"i} _priv;  // offset 8, size 48
}
  - (void)dealloc;
  - (void)purge;
  - (int)availableCount;
  - (void)prune;
  - (void)setShmemSize:(unsigned int)a0;
  - (unsigned int)shmemSize;
  - (id)initWithDevice:(id)a0 resourceClass:(Class)a1 shmemSize:(unsigned int)a2 shmemType:(int)a3 options:(id)a4;
@end

@interface IOGPUMetalFence : _MTLFence {
  @"IOGPUMetalDevice<MTLDevice>" _device;  // offset 24, size 8
  @"IOGPUMTLFence" _fence;  // offset 32, size 8
  I _fenceIndex;  // offset 40, size 4
}
  - (void)dealloc;
  - (id)initWithDevice:(id)a0;
  - (id)device;
@end

@interface IOGPUMetalGLDrawable : NSObject {
  ^{__IOGPUGLDrawable=} _drawableRef;  // offset 8, size 8
  {IOGPUDrawableSurfaceConfig="window_mode"Q"width"i"height"i"sfc_width"i"sfc_height"i"config_bits"I"status_bits"I"texture_ram"Q} _surfaceConfig;  // offset 16, size 40
}
  - (void)dealloc;
  - (id)initWithDevice:(id)a0;
  - (int)clearDrawable;
  - (unsigned int)height;
  - (id)lookupIOSurfaceAtIndex:(unsigned long long)a0;
  - (int)setDrawableSurface:(unsigned int)a0 mode:(unsigned long long)a1 colorDepthMode:(unsigned int)a2 face:(unsigned int)a3 level:(unsigned int)a4 volatile:(unsigned int)a5 fixedSource:(unsigned int)a6 scaleOptions:(unsigned int)a7 scaledWidth:(unsigned int)a8 scaledHeight:(unsigned int)a9;
  - (int)setSwapInterval:(int)a0 limit:(int)a1;
  - (int)setSwapRectX:(unsigned int)a0 y:(unsigned int)a1 w:(unsigned int)a2 h:(unsigned int)a3;
  - (int)signalSharedEvent:(id)a0 value:(unsigned long long)a1 operation:(unsigned long long)a2;
  - (unsigned int)surfaceHeight;
  - (unsigned int)surfaceWidth;
  - (unsigned int)width;
  - (unsigned long long)windowMode;
@end

@interface IOGPUMetalHeap : _MTLHeap {
  @"IOGPUMetalResource" _resource;  // offset 56, size 8
  @"IOGPUMetalDevice<MTLDevice>" _device;  // offset 64, size 8
  {MTLRangeAllocator="elements"^{MTLRangeAllocatorElement}"numElements"I"capacity"Q"capacityIncrement"Q"defaultAlignmentMask"Q} _allocator;  // offset 72, size 40
  {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} _mutex;  // offset 112, size 64
  Q _size;  // offset 176, size 8
}
  - (void)dealloc;
  - (unsigned long long)currentAllocatedSize;
  - (char)detachBacking;
  - (id)device;
  - (unsigned long long)globalTraceObjectID;
  - (unsigned long long)gpuAddress;
  - (unsigned long long)maxAvailableSizeWithAlignment:(unsigned long long)a0;
  - (id)newAccelerationStructureWithDescriptor:(id)a0;
  - (id)newAccelerationStructureWithDescriptor:(id)a0 offset:(unsigned long long)a1;
  - (id)newAccelerationStructureWithSize:(unsigned long long)a0;
  - (id)newAccelerationStructureWithSize:(unsigned long long)a0 offset:(unsigned long long)a1;
  - (id)newAccelerationStructureWithSize:(unsigned long long)a0 offset:(unsigned long long)a1 resourceIndex:(unsigned long long)a2;
  - (id)newAccelerationStructureWithSize:(unsigned long long)a0 resourceIndex:(unsigned long long)a1;
  - (unsigned long long)protectionOptions;
  - (char)replaceBackingWithRanges:(id)a0 readOnly:(char)a1;
  - (void)setLabel:(id)a0;
  - (unsigned long long)setPurgeableState:(unsigned long long)a0;
  - (unsigned long long)size;
  - (unsigned long long)usedSize;
  - (void)unpinMemoryAtOffset:(unsigned long long)a0 withLength:(unsigned long long)a1;
  - (void)deallocHeapSubResource;
  // initWithDevice:size:options:args:argsSize:  (undecoded encoding '@52@0:8@16Q24Q32^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}40I48': ran out of encoding)
  // initWithDevice:size:options:args:argsSize:desc:  (undecoded encoding '@60@0:8@16Q24Q32^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}40I48@52': ran out of encoding)
  - (id)newSubResourceAtOffset:(unsigned long long)a0 withLength:(unsigned long long)a1 alignment:(unsigned long long)a2 options:(unsigned long long)a3;
  - (id)newSubResourceWithLength:(unsigned long long)a0 alignment:(unsigned long long)a1 options:(unsigned long long)a2 offset:(unsigned long long *)a3;
@end

@interface IOGPUMetalIOCommandBuffer : _MTLIOCommandBuffer {
  @"IOGPUMetalDevice<MTLDevice>" _device;  // offset 296, size 8
  @"IOGPUMetalIOCommandQueue" _queue;  // offset 304, size 8
  @"IOGPUMetalDeviceShmem" _ioKernelCommandShmem;  // offset 312, size 8
  * _ioKernelCommandShmemStart;  // offset 320, size 8
  * _ioKernelCommandShmemCurrent;  // offset 328, size 8
  * _ioKernelCommandShmemEnd;  // offset 336, size 8
  ^{IOGPUIOKernelCommandListHeader=II} _commandListHeader;  // offset 344, size 8
  @"IOGPUMetalCommandBuffer<MTLCommandBuffer>" _gpuCommandBuffer;  // offset 352, size 8
  @"IOGPUMetalCommandEncoder<MTLBlitCommandEncoder>" _gpuBlitEncoder;  // offset 360, size 8
  @"NSMutableArray" _stagingBuffers;  // offset 368, size 8
  @"NSObject<OS_dispatch_group>" _ioCompletionGroup;  // offset 376, size 8
  AI _notificationCount;  // offset 384, size 4
  I _lastBarrierNotificationCount;  // offset 388, size 4
  I _commandBufferID;  // offset 392, size 4
  Q _globalTraceObjectID;  // offset 400, size 8
  c _hasFollowOnGPUWork;  // offset 408, size 1
  c _committed;  // offset 409, size 1
  c _tryCancel;  // offset 410, size 1
  {vector<IOGPUIOCommandQueueCommandBufferCallbackBlock, std::allocator<IOGPUIOCommandQueueCommandBufferCallbackBlock>>="__begin_"^(?)"__end_"^(?)"__end_cap_"{__compressed_pair<IOGPUIOCommandQueueCommandBufferCallbackBlock *, std::allocator<IOGPUIOCommandQueueCommandBufferCallbackBlock>>="__value_"^(?)}} _commandCallbackBlocks;  // offset 416, size 24
}
  - (void)dealloc;
  - (void).cxx_destruct;
  - (id).cxx_construct;
  - (void)enqueue;
  - (void)barrier;
  - (void)addBarrier;
  - (void)commit;
  - (void)encodeSignalEvent:(id)a0 value:(unsigned long long)a1;
  - (void)encodeWaitForEvent:(id)a0 value:(unsigned long long)a1;
  - (unsigned long long)globalTraceObjectID;
  - (char)isCommitted;
  - (void)loadBuffer:(id)a0 offset:(unsigned long long)a1 size:(unsigned long long)a2 handle:(id)a3 handleOffset:(unsigned long long)a4;
  - (void)loadBuffer:(id)a0 offset:(unsigned long long)a1 size:(unsigned long long)a2 sourceHandle:(id)a3 sourceHandleOffset:(unsigned long long)a4;
  - (void)loadBytes:(void *)a0 size:(unsigned long long)a1 sourceHandle:(id)a2 sourceHandleOffset:(unsigned long long)a3;
  - (void)loadTexture:(id)a0 slice:(unsigned long long)a1 level:(unsigned long long)a2 size:(?)a3 bytesPerRow:(unsigned long long)a4 bytesPerImage:(unsigned long long)a5 dstOrigin:(?)a6 handle:(id)a7 handleOffset:(unsigned long long)a8;
  - (void)loadTexture:(id)a0 slice:(unsigned long long)a1 level:(unsigned long long)a2 size:(?)a3 sourceBytesPerRow:(unsigned long long)a4 sourceBytesPerImage:(unsigned long long)a5 destinationOrigin:(?)a6 sourceHandle:(id)a7 sourceHandleOffset:(unsigned long long)a8;
  - (void)setLabel:(id)a0;
  - (void)signalEvent:(id)a0 value:(unsigned long long)a1;
  - (void)tryCancel;
  - (void)waitForEvent:(id)a0 value:(unsigned long long)a1;
  - (id)initWithQueue:(id)a0;
  - (void)didCompleteWithStatus:(long long)a0;
  - (void)growKernelCommandBuffer:(unsigned int)a0;
  - (id)initWithQueue:(id)a0 resourceList:(id)a1 retained:(char)a2;
  - (char)hasFollowOnWork;
  - (void)barrierComplete:(long long)a0;
  - (void)completeCommandCallbackBlocks;
  - (void)createCommandList;
  - (void *)getCommandBufferBytes:(unsigned int)a0;
  - (char)validateNotificationCount;
@end

@interface IOGPUMetalIOCommandQueue : _MTLIOCommandQueue {
  @"IOGPUMetalDevice<MTLDevice>" _device;  // offset 392, size 8
  ^{__IOGPUIOCommandQueue=} _ioCommandQueueRef;  // offset 400, size 8
  @"IOGPUMetalCommandQueue<MTLCommandQueue>" _gpuQueue;  // offset 408, size 8
  @"NSMutableArray" _pendingQueue;  // offset 416, size 8
  @"NSMutableArray" _submittedQueue;  // offset 424, size 8
  {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} _pendingQueueLock;  // offset 432, size 64
  {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} _submittedQueueLock;  // offset 496, size 64
  @"NSObject<OS_dispatch_queue>" _submissionQueueDispatch;  // offset 560, size 8
  @"NSObject<OS_dispatch_queue>" _completionQueueDispatch;  // offset 568, size 8
  @"NSObject<OS_dispatch_source>" _commandQueueEventSource;  // offset 576, size 8
  @"NSObject<OS_dispatch_queue>" _ioThreadDispatch;  // offset 584, size 8
  @"NSObject<OS_dispatch_queue>" _decompressionQueue;  // offset 592, size 8
  Q _globalTraceObjectID;  // offset 600, size 8
}
  - (void)dealloc;
  - (void)barrier;
  - (id)commandBuffer;
  - (id)commandBufferWithUnretainedReferences;
  - (void)enqueueBarrier;
  - (unsigned long long)globalTraceObjectID;
  - (void)setLabel:(id)a0;
  - (id)initWithDevice:(id)a0 descriptor:(id)a1;
  - (void)didComplete:(id)a0 withStatus:(long long)a1;
  - (void)enqueueCommandBuffer:(id)a0;
  - (void)launchIOWorkerThreads;
  - (void)_submitAvailableCommands:(void *)a0;
  - (void)commandBufferComplete;
  - (void)commitCommandBuffer:(id)a0;
  - (id)getDecompressionQueue;
  - (long long)getPriority;
  - (void)launchIOGPUIOThreads;
  - (void)submitAvailableCommands;
@end

@interface IOGPUMetalIOHandleCompressed : _MTLIOHandleCompressed {
  @"IOGPUMetalDevice<MTLDevice>" _dev;  // offset 56, size 8
  I _vnioID;  // offset 64, size 4
  Q _globalTraceObjectID;  // offset 72, size 8
}
  - (void)dealloc;
  - (unsigned long long)globalTraceObjectID;
  - (void)setLabel:(id)a0;
  - (unsigned int)vnioID;
  - (id)initWithDevice:(id)a0 path:(const char *)a1 compressionType:(long long)a2 error:(id *)a3 uncached:(char)a4;
@end

@interface IOGPUMetalIOHandleRaw : _MTLIOHandleRaw {
  @"IOGPUMetalDevice<MTLDevice>" _dev;  // offset 48, size 8
  I _vnioID;  // offset 56, size 4
  Q _globalTraceObjectID;  // offset 64, size 8
}
  - (void)dealloc;
  - (unsigned long long)globalTraceObjectID;
  - (void)setLabel:(id)a0;
  - (unsigned int)vnioID;
  - (id)initWithDevice:(id)a0 path:(const char *)a1 error:(id *)a2 uncached:(char)a3;
@end

@interface IOGPUMetalIndirectArgumentEncoder : _MTLIndirectArgumentEncoder {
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
  - (void)setFunctionTable:(id)a0 atIndex:(unsigned long long)a1;
  - (void)setFunctionTables:(const id *)a0 withRange:(_NSRange)a1;
@end

@interface IOGPUMetalIndirectCommandBuffer : IOGPUMetalResource {
  @"IOGPUMetalBuffer" _privateICBuffer;  // offset 304, size 8
  Q _maxCommandCount;  // offset 312, size 8
  Q _commandBufferType;  // offset 320, size 8
  @"<MTLIndirectComputeCommandEncoder>" _privateIndirectComputeEncoder;  // offset 328, size 8
  @"<MTLIndirectRenderCommandEncoder>" _privateIndirectRenderEncoder;  // offset 336, size 8
  @"MTLIndirectCommandBufferDescriptor" _descriptor;  // offset 344, size 8
  {MTLIndirectCommandBufferHeader="headerSize"Q"commandTypes"I"inheritPipelineState"c"inheritBuffers"c"maxVertexBufferBindCount"C"maxFragmentBufferBindCount"C"maxKernelBufferBindCount"C"maxObjectBufferBindCount"C"maxMeshBufferBindCount"C"supportRayTracing"c"supportDynamicAttributeStride"c"maxKernelThreadgroupMemoryBindCount"C"maxObjectThreadgroupMemoryBindCount"C"size"Q} _internalHeader;  // offset 352, size 32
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

@interface IOGPUMetalIndirectComputeCommand : _MTLIndirectComputeCommand {
}
@end

@interface IOGPUMetalIndirectRenderCommand : _MTLIndirectRenderCommand {
}
@end

@interface IOGPUMetalIntersectionFunctionTable : IOGPUMetalResource {
  @"IOGPUMetalResource<MTLVisibleFunctionTableSPI>" _visibleFunctionTable;  // offset 304, size 8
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

@interface IOGPUMetalParallelRenderCommandEncoder : _MTLParallelRenderCommandEncoder {
}
  - (void)pushDebugGroup:(id)a0;
  - (void)endEncoding;
  - (char)isMemorylessRender;
  - (void)popDebugGroup;
  - (void)setLabel:(id)a0;
  - (unsigned long long)getType;
  - (id)_renderCommandEncoderCommon;
  - (id)initWithCommandBuffer:(id)a0 renderPassDescriptor:(id)a1;
@end

@interface IOGPUMetalPooledResource : IOGPUMetalResource {
  {_IOGPUMetalResourcePrivate="pool"@"IOGPUMetalResourcePool""entry"{?="tqe_next"@"IOGPUMetalPooledResource""tqe_prev"^@}"time_added"Q"pool_generation"I} _priv;  // offset 304, size 40
}
@end

@interface IOGPUMetalRenderCommandEncoder : IOGPUMetalCommandEncoder {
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
  - (void)setFragmentAccelerationStructure:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setFragmentIntersectionFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setFragmentIntersectionFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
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
  - (void)setTileAccelerationStructure:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setTileIntersectionFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setTileIntersectionFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (void)setTileVisibleFunctionTable:(id)a0 atBufferIndex:(unsigned long long)a1;
  - (void)setTileVisibleFunctionTables:(const id *)a0 withBufferRange:(_NSRange)a1;
  - (void)setVertexAccelerationStructure:(id)a0 atBufferIndex:(unsigned long long)a1;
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
  - (void *)getFragmentBufferContentsAtIndex:(unsigned long long)a0;
  - (id)getRenderPipelineState;
  - (id)initWithCommandBuffer:(id)a0 descriptor:(id)a1;
@end

@interface IOGPUMetalResidencySet : _MTLObjectWithLabel {
  {IOGPUResourceInfo="iosurface"^{__IOSurface}"resourceSize"b56"iosurfaceField"b8"resourceID"I} _info;  // offset 24, size 24
  Q _globalTraceObjectID;  // offset 48, size 8
  Q _labelTraceID;  // offset 56, size 8
  ^{__IOGPUResource={__CFRuntimeBase=QAQ}^{__IOGPUDevice}^vQQIIQQ^{IOGPUClientSharedRO}QQQQ[0Q]} _groupRef;  // offset 64, size 8
  @"IOGPUMetalDevice<MTLDeviceSPI>" _device;  // offset 72, size 8
  {os_unfair_lock_s="_os_unfair_lock_opaque"I} _lock;  // offset 80, size 4
  B _evictsImmediately;  // offset 84, size 1
  Q _currentGeneration;  // offset 88, size 8
  Q _expiredGeneration;  // offset 96, size 8
  {IOGPUGenerationalSet<id, IOGPUMTLIdKey, IOGPUMTLObjectHashAllocator>="m_keyTable"^{IOGPUMTLIdKey}"m_generationTable"^Q"m_hopInfo"^I"m_usedInfo"^Q"m_dirtyInfo"^Q"m_dirtyInfoH"^Q"m_hashSize"I"m_hashMask"I"m_usedMask"I"m_dirtyHMask"I"m_hashShift"I"m_count"I"m_dirtyCount"I"m_maxSize"I"m_allocatedSize"Q"m_currentGeneration"Q"m_expiredGeneration"Q} _hashTable;  // offset 104, size 104
}
  - (void)dealloc;
  - (void).cxx_destruct;
  - (id).cxx_construct;
  - (unsigned long long)allocationCount;
  - (void)addAllocation:(id)a0;
  - (void)addAllocations:(const id *)a0 count:(unsigned long long)a1;
  - (id)allAllocations;
  - (id)allCommittedAllocations;
  - (unsigned long long)allocatedSize;
  - (void)commit;
  - (char)containsAllocation:(id)a0;
  - (unsigned long long)countForAllocation:(id)a0;
  - (unsigned long long)currentGeneration;
  - (id)device;
  - (void)endResidency;
  - (unsigned long long)expiredGeneration;
  - (unsigned long long)generationForAllocation:(id)a0;
  - (void)removeAllAllocations;
  - (void)removeAllocation:(id)a0;
  - (void)removeAllocations:(const id *)a0 count:(unsigned long long)a1;
  - (void)requestResidency;
  - (void)setCurrentGeneration:(unsigned long long)a0;
  - (void)setExpiredGeneration:(unsigned long long)a0;
  - (char)_commitAddedAllocations:(const id *)a0 count:(unsigned long long)a1 removedAllocations:(const id *)a2 count:(unsigned long long)a3;
  - (char)_commitAddedHeaps:(const id *)a0 count:(unsigned long long)a1 removedHeaps:(const id *)a2 count:(unsigned long long)a3;
  - (char)_commitAddedResources:(const id *)a0 count:(unsigned long long)a1 removedResources:(const id *)a2 count:(unsigned long long)a3;
  // initWithDevice:descriptor:args:argsSize:  (undecoded encoding '@48@0:8@16@24^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}32Q40': ran out of encoding)
@end

@interface IOGPUMetalResource : _MTLResource {
  {_IOGPUMetalResource="vendor"(?="reserved"[4Q])"info"{IOGPUResourceInfo="iosurface"^{__IOSurface}"resourceSize"b56"iosurfaceField"b8"resourceID"I}"sharedAllocationUniqueId"Q"cachedAllocationUniqueId"Q"gpuAddress"Q"device"@"IOGPUMetalDevice<MTLDevice>""label"@"NSString""globalTraceObjectID"Q"labelTraceID"Q"resourceRef"^{__IOGPUResource}"clientSharedRO"^{IOGPUClientSharedRO}"virtualAddress"^v"options"Q"storageMode"Q"cpuCacheMode"Q"responsibleProcess"i"purgeableState"Q"purgeableAllowed"c"heap"@"IOGPUMetalHeap""resource"@"IOGPUMetalResource""offset"Q"length"Q"pinned"c"labelLock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}"remoteStorageResource"@"IOGPUMetalResource"} _res;  // offset 32, size 232
  @"IOGPUMetalResource" next;  // offset 264, size 8
  @"IOGPUMetalResource" prev;  // offset 272, size 8
  Q uniqueId;  // offset 280, size 8
  @"IOGPUMetalResource" weakSelf;  // offset 288, size 8
  @"IOGPUMetalDevice<MTLDevice>" weakDevice;  // offset 296, size 8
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
  // initWithDevice:options:args:argsSize:  (undecoded encoding '@44@0:8@16Q24^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}32I40': ran out of encoding)
  // initWithDevice:remoteStorageResource:options:args:argsSize:  (undecoded encoding '@52@0:8@16@24Q32^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}40I48': ran out of encoding)
  - (void)releaseStrongDevice;
  - (unsigned int)resourceID;
  // resourceRef  (undecoded encoding '^{__IOGPUResource={__CFRuntimeBase=QAQ}^{__IOGPUDevice}^vQQIIQQ^{IOGPUClientSharedRO}QQQQ[0Q]}16@0:8': unsupported encoding 'A')
  - (unsigned long long)resourceSize;
  - (id)retainedLabel;
  - (id)weakDevice;
  - (void)_setLabel:(id)a0;
@end

@interface IOGPUMetalResourcePool : NSObject {
  {_IOGPUMetalResourcePoolPrivate="volatileQueue"{_IOGPUMetalResourceQueue="tqh_first"@"IOGPUMetalPooledResource""tqh_last"^@}"nonvolatileQueue"{_IOGPUMetalResourceQueue="tqh_first"@"IOGPUMetalPooledResource""tqh_last"^@}"lock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}"count"i} _priv;  // offset 8, size 40
  # _resourceClass;  // offset 48, size 8
  @"IOGPUMetalDevice<MTLDevice>" _device;  // offset 56, size 8
  ^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}} _resourceArgs;  // offset 64, size 8
  I _resourceArgsSize;  // offset 72, size 4
  Q age_to_purge;  // offset 80, size 8
  I generation;  // offset 88, size 4
}
  - (void)dealloc;
  - (void)purge;
  - (int)availableCount;
  // initWithDevice:resourceClass:resourceArgs:resourceArgsSize:options:  (undecoded encoding '@52@0:8@16#24r^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}32I40@44': ran out of encoding)
  - (void)purgeWithLock;
  // resourceArgs  (undecoded encoding '^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}16@0:8': ran out of encoding)
  - (unsigned int)resourceArgsSize;
  // setResourceArgs:resourceArgsSize:  (undecoded encoding 'v28@0:8r^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}16I24': ran out of encoding)
  - (char)updateResourcePurgeability;
@end

@interface IOGPUMetalResourceStateCommandEncoder : IOGPUMetalCommandEncoder {
}
  - (void)updateTextureMappings:(id)a0 mode:(unsigned long long)a1 regions:(const ? *)a2 mipLevels:(const unsigned long long *)a3 slices:(const unsigned long long *)a4 numRegions:(unsigned long long)a5;
  - (void)moveTextureMappingsFromTexture:(id)a0 sourceSlice:(unsigned long long)a1 sourceLevel:(unsigned long long)a2 sourceOrigin:(?)a3 sourceSize:(?)a4 toTexture:(id)a5 destinationSlice:(unsigned long long)a6 destinationLevel:(unsigned long long)a7 destinationOrigin:(?)a8;
  - (void)updateTextureMapping:(id)a0 mode:(unsigned long long)a1 indirectBuffer:(id)a2 indirectBufferOffset:(unsigned long long)a3;
  - (void)updateTextureMapping:(id)a0 mode:(unsigned long long)a1 region:(?)a2 mipLevel:(unsigned long long)a3 slice:(unsigned long long)a4;
  - (unsigned long long)getType;
@end

@interface IOGPUMetalTexture : IOGPUMetalResource {
  @"IOGPUMetalTexture" _parentTexture;  // offset 304, size 8
  Q _parentRelativeLevel;  // offset 312, size 8
  Q _parentRelativeSlice;  // offset 320, size 8
  @"IOGPUMetalBuffer" _buffer;  // offset 328, size 8
  I _swizzle;  // offset 336, size 4
  c _writeSwizzleEnabled;  // offset 340, size 1
  c _isCompressed;  // offset 341, size 1
  @"IOGPUMetalBuffer" _primaryBuffer;  // offset 344, size 8
  ^{__IOSurface=} _iosurface;  // offset 352, size 8
  Q _iosurfacePlane;  // offset 360, size 8
  Q _textureType;  // offset 368, size 8
  Q _pixelFormat;  // offset 376, size 8
  Q _usage;  // offset 384, size 8
  Q _rotation;  // offset 392, size 8
  Q _width;  // offset 400, size 8
  Q _height;  // offset 408, size 8
  Q _depth;  // offset 416, size 8
  Q _mipmapLevelCount;  // offset 424, size 8
  Q _sampleCount;  // offset 432, size 8
  Q _arrayLength;  // offset 440, size 8
  Q _numFaces;  // offset 448, size 8
  c _shareable;  // offset 456, size 1
  c _framebufferOnly;  // offset 457, size 1
  c _isDrawable;  // offset 458, size 1
  c _rootResourceIsSuballocatedBuffer;  // offset 459, size 1
  s _primaryHeapIndex;  // offset 460, size 2
  s _primaryBufferIndex;  // offset 462, size 2
  Q _primaryBufferOffset;  // offset 464, size 8
  Q _length;  // offset 472, size 8
  Q _bufferOffset;  // offset 480, size 8
  Q _bufferBytesPerRow;  // offset 488, size 8
  ^v _pointer;  // offset 496, size 8
  @? _deallocator;  // offset 504, size 8
  c _allowGPUOptimizedContents;  // offset 512, size 1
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
  // initWithBuffer:descriptor:sysMemOffset:sysMemRowBytes:vidMemSize:vidMemRowBytes:args:argsSize:  (undecoded encoding '@76@0:8@16@24Q32Q40Q48Q56^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}64I72': ran out of encoding)
  // initWithBuffer:descriptor:sysMemOffset:sysMemRowBytes:vidMemSize:vidMemRowBytes:args:argsSize:isStrideTexture:  (undecoded encoding '@80@0:8@16@24Q32Q40Q48Q56^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}64I72c76': ran out of encoding)
  - (id)initWithCompressedTexture:(id)a0 pixelFormat:(unsigned long long)a1 textureType:(unsigned long long)a2 level:(unsigned long long)a3 slice:(unsigned long long)a4;
  // initWithDevice:descriptor:iosurface:plane:field:args:argsSize:  (undecoded encoding '@60@0:8@16@24^{__IOSurface=}32I40I44^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}48I56': ran out of encoding)
  // initWithDevice:descriptor:sysMemPointer:sysMemSize:sysMemLength:sysMemRowBytes:args:argsSize:deallocator:  (undecoded encoding '@84@0:8@16@24^v32Q40Q48Q56^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}64I72@?76': ran out of encoding)
  // initWithDevice:descriptor:sysMemSize:sysMemRowBytes:vidMemSize:vidMemRowBytes:args:argsSize:  (undecoded encoding '@76@0:8@16@24Q32Q40Q48Q56^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}64I72': ran out of encoding)
  // initWithDevice:remoteStorageTexture:args:argsSize:  (undecoded encoding '@44@0:8@16@24^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}32I40': ran out of encoding)
  - (id)initWithHeap:(id)a0 resource:(id)a1 offset:(unsigned long long)a2 length:(unsigned long long)a3 device:(id)a4 descriptor:(id)a5;
  - (id)initWithTexture:(id)a0 pixelFormat:(unsigned long long)a1;
  - (id)initWithTexture:(id)a0 pixelFormat:(unsigned long long)a1 textureType:(unsigned long long)a2 levels:(_NSRange)a3 slices:(_NSRange)a4;
  - (id)initWithTexture:(id)a0 pixelFormat:(unsigned long long)a1 textureType:(unsigned long long)a2 levels:(_NSRange)a3 slices:(_NSRange)a4 swizzle:(?)a5;
  - (id)initWithTextureInternal:(id)a0 pixelFormat:(unsigned long long)a1 textureType:(unsigned long long)a2 levels:(_NSRange)a3 slices:(_NSRange)a4 swizzle:(?)a5 compressedView:(char)a6;
  - (char)rootResourceIsSuballocatedBuffer;
  - (void)_setLabel:(id)a0;
  // initWithPrimaryBuffer:heapIndex:bufferIndex:bufferOffset:length:descriptor:sysMemRowBytes:vidMemSize:vidMemRowBytes:args:argsSize:  (undecoded encoding '@92@0:8@16s24s28Q32Q40@48Q56Q64Q72^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}80I88': ran out of encoding)
  // initNewTextureDataWithDevice:descriptor:sysMemSize:sysMemRowBytes:vidMemSize:vidMemRowBytes:args:  (undecoded encoding 'v72@0:8@16@24Q32Q40Q48Q56^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}64': ran out of encoding)
@end

@interface IOGPUMetalTextureLayout : NSObject {
}
  - (id)initWithDevice:(id)a0 descriptor:(id)a1;
@end

@interface IOGPUMetalVisibleFunctionTable : IOGPUMetalBuffer {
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

@interface _IOGPUMetalMTLEvent : IOGPUMTLEvent {
  @"IOGPUMetalDevice<MTLDevice>" _device;  // offset 48, size 8
  Q _labelTraceID;  // offset 56, size 8
  @"NSString" _label;  // offset 64, size 8
  {os_unfair_lock_s="_os_unfair_lock_opaque"I} _labelLock;  // offset 72, size 4
}
  - (void)dealloc;
  - (id)initWithDevice:(id)a0;
  - (id)device;
  - (id)label;
  - (void)setLabel:(id)a0;
  - (id)initWithDevice:(id)a0 options:(unsigned long long)a1;
  - (id)retainedLabel;
@end

@interface _IOGPUMetalMTLLateEvalEvent : IOGPUMTLLateEvalEvent {
  @"IOGPUMetalDevice<MTLDevice>" _device;  // offset 32, size 8
  Q _labelTraceID;  // offset 40, size 8
  @"NSString" _label;  // offset 48, size 8
  {os_unfair_lock_s="_os_unfair_lock_opaque"I} _labelLock;  // offset 56, size 4
}
  - (void)dealloc;
  - (id)initWithDevice:(id)a0;
  - (id)device;
  - (id)label;
  - (id)newSharedEventHandle;
  - (void)notifyListener:(id)a0 atValue:(unsigned long long)a1 block:(id /* block */)a2;
  - (void)setLabel:(id)a0;
  - (id)retainedLabel;
@end

