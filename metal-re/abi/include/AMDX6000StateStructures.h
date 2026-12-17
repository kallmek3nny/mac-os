// Recovered from AMDRadeonX6000MTLDriver (macOS 15.7.9, 24G830)
// Every field name, bitfield width, nesting and order below comes from the
// ObjC type encoding the shipped binary carries for its own ivars. Offsets are
// not computed here: field order and padding follow the encoding as written.
#pragma once
#include <stdint.h>

struct ? {
  void * /* unparsed '4' */[4Q] textureUsage;
  void * /* unparsed '1' */[1I] dirtyBuffers;
  void * /* unparsed '1' */[1I] LDSUsgBitMask;
};

struct AMDBitVectorRec {
};

struct AMDCommonHwInfoRec {
};

struct AMDMtlCmdBufBasicBlock {
};

struct AMDMtlCmdBufCfgNode {
};

struct AMDMtlCmdBufJumpElem {
};

struct AMDMtlDevDriver {
};

struct AMDMtlFrameCounter {
  <MTLTexture> * lastFrameBuffer;
  GFXAAMD_MtlCmdBuffer * lastFrameCmdBuffer;
  unsigned int frameCount;
  unsigned int cmdBufCount;
  unsigned char frameCountMode;
};

struct AMDMtlProfiler {
  GFXAAMD_MtlDevice * device;
  __IOAccelShared * * sharedRef;
  GFXAAMD_MtlBuffer * defaultRingBuffer;
  GFXAAMD_MtlBuffer * kernelRingBuffer;
  unsigned int spiConfigCntlRegister;
  unsigned int spiConfigCntlDefault;
  unsigned int spiConfigCntlEnabled;
  unsigned int engineClockScale;
  unsigned int memoryClockScale;
  int clockMode;
  union ? flags;
};

struct AMDPPMemBlockRec {
};

struct AMDPPMemMgrRec {
};

struct AMDPPMemObjHeaderRec {
};

struct AMDPPMemObjRec {
};

struct AMDUniqueRegistryRec {
};

struct AMD_AddrLibInterfaceRec {
  void * * handle;
};

struct AMD_CompressionMgr_HWL_DispatchMethodsRec {
};

struct AMD_ComputePipelineStateMembersRec {
};

// AMD_ComputeVariantMembersRec: from -[GFXAAMD_MtlComputeVariant m_members] (offset 32, size 576)
struct AMD_ComputeVariantMembersRec {
  struct ? resourceDirtyMask;
  unsigned int staticThreadgroupMemoryLength;
  bool passISAHashToMTLStats;
  void * /* unparsed '1' */[16C] isaMD5Hash;
  void * /* unparsed '1' */[16C] ilMD5Hash;
  unsigned int airHash;
  void * /* unparsed '3' */[32c] ilFunctionName;
struct _SC_SHADERSTATS {
  unsigned int uNumInst;
  unsigned int uNumVGPR;
  unsigned int uNumVALUInst;
  unsigned int uNumVMemInst;
  unsigned int uNumPosFetchBytes;
  unsigned int uNumParamFetchBytes;
  unsigned int uNumDSInst;
  unsigned int uNumExportInst;
  unsigned int uNumSGPR;
  unsigned int uNumCFlowInst;
  unsigned int uNumSALUInst;
  unsigned int uNumSMemInst;
  void * /* unparsed '3' */[3d] f64SchedScores;
  unsigned int uNumInterpInst;
  unsigned int uNumTransInst;
  unsigned int uNumAtomicOper;
  unsigned int uNumBranchInst;
  unsigned int uNumLocalAtomicOper;
  unsigned int uNumGlobalAtomicOper;
  unsigned int uNumLocalLoads;
  unsigned int uNumGlobalLoads;
  unsigned int uNumLocalStores;
  unsigned int uNumGlobalStores;
  unsigned int uNumWait;
  unsigned int uNumTexReads;
  unsigned int uNumTexWrites;
  unsigned int uNumTexAtomics;
  unsigned int uNumF16Inst;
  unsigned int uNumF32Inst;
  unsigned int uNumInt16Inst;
  unsigned int uNumInt32Inst;
  unsigned int uNumIntInst;
  unsigned int uNumFpInst;
  unsigned int uMemSizePerThread;
  unsigned int uNumCompilerSpills;
  unsigned int uNumCompilerVectorSpills;
  unsigned int uNumCompilerScalarSpills;
  unsigned int uNumSMovInst;
  unsigned int uNumVMovInst;
  unsigned int uNumMovInst;
  unsigned int uNumDualInst;
  unsigned int modelNumInst;
  unsigned int modelVALUInst;
  unsigned int modelVMemInst;
  unsigned int modelSALUInst;
  unsigned int modelSMemInst;
  unsigned int modelCFlowInst;
  unsigned int modelExportInst;
  unsigned int modelVectorInst;
  unsigned int modelScalarInst;
  unsigned int modelInterpInst;
  unsigned int modelTransInst;
  unsigned int modelWaveCount;
  unsigned int modelNumVgpr;
  unsigned int modelNumSgpr;
  unsigned int modelWaveSizeDecision;
  unsigned int modelCullingDecision;
  unsigned int modelDuplicatedVALUCount;
  unsigned int modelDuplicatedVMemCount;
  unsigned int modelAsVALUCount;
  unsigned int modelAsVMemCount;
  unsigned int numTotalInstIR;
  unsigned int costTotalInstIR;
  unsigned int numVectorInstIR;
  unsigned int costVectorInstIR;
  unsigned int numScalarInstIR;
  unsigned int costScalarInstIR;
  unsigned int numUniformInstIR;
  unsigned int costUniformInstIR;
  unsigned int numVMemInstIR;
  unsigned int costVMemInstIR;
  unsigned int numVALUInstIR;
  unsigned int costVALUInstIR;
  unsigned int numBasicBlocksIR;
  unsigned int costBasicBlocksIR;
  unsigned int numExportInstIR;
  unsigned int costExportInstIR;
  unsigned int numCFlowInstIR;
  unsigned int costCFlowInstIR;
  unsigned int numSALUInstIR;
  unsigned int costSALUInstIR;
  unsigned int numSMemInstIR;
  unsigned int costSMemInstIR;
  unsigned int VRegPred;
  unsigned int SRegPred;
  unsigned int LDSBarrierCount;
  unsigned int WorkgroupSize;
  unsigned int uNumSlowMemOps;
  unsigned int uNumVMemBytes;
  unsigned int uNumEstCycles;
  unsigned int uNumEstWeight;
  unsigned int uNumParameterExports;
  unsigned int uNumPositionExports;
  unsigned int pConfidence;
  unsigned int pThreshold;
  unsigned int uMaxPath;
  unsigned int uMaxAlus;
  unsigned int uMaxMems;
  unsigned int uMinPath;
  unsigned int uMinAlus;
  unsigned int uMinMems;
};

  struct _SC_SHADERSTATS stats;
  unsigned int shaderType;
  unsigned int objectHeaderByteSize;
  unsigned int isaSize;
  unsigned int instrSet;
  unsigned long long entryIsaOffset;
  unsigned long long maxTotalThreadsPerThreadgroup;
};

// AMD_DeviceMembersRec: from -[GFXAAMD_MtlDevice m_baseMembers] (offset 54368, size 1016)
struct AMD_DeviceMembersRec {
  AMDCommonHwInfoRec * * commonHwInfo;
struct AMD_DeviceSettings {
  unsigned int allowVRAM : 1;
  unsigned int allowSmallPointPrimFilter : 1;
  unsigned int allowSmallLinePrimFilter : 1;
  unsigned int allowSmallTriPrimFilter : 1;
  unsigned int allowDegenPrimFilter : 1;
  unsigned int allowSpiVsLateAlloc : 1;
  unsigned int allowMSAA : 1;
  unsigned int allowDCC : 1;
  unsigned int allowDccTcCompatible : 1;
  unsigned int allowDccShaderWrite : 1;
  unsigned int allowFastColorClear : 1;
  unsigned int allowFastDepthClear : 1;
  unsigned int allowFMask : 1;
  unsigned int allowDccForPixelFormatView : 1;
  unsigned int allowHTile : 1;
  unsigned int allowHTileTcCompatible : 1;
  unsigned int allowHiStencil : 1;
  unsigned int allow4xPrimRate : 1;
  unsigned int allowNGGMode : 1;
  unsigned int icbSupportsNGG : 1;
  unsigned int optimizeCbColorCntl : 1;
  unsigned int optimizeNoDepthWrites : 1;
  unsigned int optimizeNoStencilWrites : 1;
  unsigned int preferUBMSwBlt : 1;
  unsigned int allowDeferredSurfSync : 1;
  unsigned int enableDccDeferredExpand : 1;
  unsigned int enableTexturePerfMod : 1;
  unsigned int enableTexturePipeBankXor : 1;
  unsigned int enableLinearMSAABlit : 1;
  unsigned int enableBlitDMA : 1;
  unsigned int enableBiDirectionalBlitDMA : 1;
  unsigned int enableDMAPaging : 1;
  unsigned int skipUbmClearBltSync : 1;
  unsigned int enableCrossCmdBufHazardFix : 1;
  unsigned int allowRBPlus : 1;
  unsigned int allowProgNearZClip : 1;
  unsigned int linearSwizzleTextures : 1;
  unsigned int forceLinearSwizzleFor1D : 1;
  unsigned int allowClipGuardband : 1;
  unsigned int writeOutOfBoundViewports : 1;
  unsigned int allowDccFor64bppAndAbove : 1;
  unsigned int allowPrimBatchBinning : 1;
  unsigned int allowGePcAllocOverSub : 1;
  unsigned int allowShaderPrefetch : 1;
  unsigned int allowVRR : 1;
  unsigned int vrrAllowAlpha : 1;
  unsigned int csForceWaveSize32 : 1;
  unsigned int csForceWaveSize64 : 1;
  unsigned int psForceWaveSize32 : 1;
  unsigned int psForceWaveSize64 : 1;
  unsigned int vsForceWaveSize32 : 1;
  unsigned int vsForceWaveSize64 : 1;
  unsigned int enableMlModelForPsWaveSize : 1;
  unsigned int allowDccClearToSingle : 1;
  unsigned int allowStereoRendering : 1;
  unsigned int rgb422FormatsAre4Bpe : 1;
  unsigned int enableIndexedRsrc : 1;
  unsigned int disableNonTccFastColorClear : 1;
  unsigned int blitMemcpyForceDispatch : 1;
  unsigned int allowVARSwizzleModes : 1;
  unsigned int enableFunctionPointer : 1;
  unsigned int enableMlModelForCsWaveSize : 1;
  unsigned int forceRequiresRaytracingEmulationSetting : 1;
  unsigned int requiresRaytracingEmulationSetting : 1;
  unsigned int disableFMAForVs : 1;
  unsigned int disableFMAForPs : 1;
  unsigned int disableFMAForCompute : 1;
  unsigned int enableFMAForGFX : 1;
  unsigned int enableFMAForCompute : 1;
  unsigned int preferRSwizzle3DRtShaderWrite : 1;
  unsigned int allowResIndirectionTableInVRAM : 1;
  unsigned int use3DEnginePagingForRITable : 1;
  unsigned int allowExtraLinearAlign : 1;
  unsigned int maxTraversalDepth : 10;
  unsigned int reserved : 13;
  float SCMLModelCSThreshold;
  float SCMLModelPSThreshold;
  unsigned int minSurfaceSizeForDccEnable;
  unsigned int tessDistributionMode;
  float clipGuardbandClampX;
  float clipGuardbandClampY;
  unsigned int hwGuardbandPosLimit;
  unsigned int hwGuardbandNegLimit;
  unsigned int smallHeapAllocationAlignment;
  unsigned int maxShaderPrefetchSizeInBytes;
  unsigned int vrrBinWidth;
  unsigned int vrrBinHeight;
  unsigned int mtlCmdBufIsaHashCountLimit;
  struct ? mallPolicyControls;
  struct ? nggCullControls;
  bool enableSharedHeaps;
};

  struct AMD_DeviceSettings deviceSettings;
  struct AMD_AddrLibInterfaceRec addrLibInterface;
struct AMD_UBMInterfaceRec {
  void * * handle;
  void * * deviceHandle;
struct AMD_UBMClientContextRec {
  AMD_HwCmdBufInfoRec * * hwCmdBufferInfo;
struct RgpSqttMarkerLayoutTransitionFlags {
  union ?;
};

  struct RgpSqttMarkerLayoutTransitionFlags flags;
  unsigned int barrierReason;
  unsigned int eventType;
  unsigned int space;
};

  struct AMD_UBMClientContextRec ubmClientContext;
  unsigned int vramIsAvailable : 1;
  unsigned int reserved : 31;
  <MTLDevice> * device;
  void * /* unparsed '2' */[2@"MTLIOAccelResource"] ubmBuffers;
struct os_unfair_lock_s {
  unsigned int _os_unfair_lock_opaque;
};

  struct os_unfair_lock_s lock;
};

  struct AMD_UBMInterfaceRec ubmInterface;
  MTLCompiler * amdCompiler;
  AMDPPMemMgrRec * * shaderMemMgr;
  CpuTexInterfaceRec * * cpuTexInterface;
  bool lazyInitOccurred;
  unsigned int cbSwizzleIdx;
  unsigned int txSwizzleIdx;
  unsigned int videoEncoderSessionId;
  unsigned int videoEncoderSessionActive;
  unsigned int useDmaForMultiGpuAll : 1;
  unsigned int useDmaForMultiGpuB2B : 1;
  unsigned int useDmaForMultiGpuB2T : 1;
  unsigned int useDmaForMultiGpuT2B : 1;
  unsigned int useDmaForMultiGpuT2T : 1;
  unsigned int unused : 3;
  int peerReadChannel;
  bool enableWriteForXgmi;
  MTLMotionEstimatorCapabilities * motionEstimatorCapabilities;
  MTLIOAccelResource * motionEstimationBuffer;
  unsigned int minDeviceGFXscale;
  unsigned int medDeviceGFXscale;
  unsigned int maxDeviceGFXscale;
  unsigned int minDeviceMEMscale;
  unsigned int medDeviceMEMscale;
  unsigned int maxDeviceMEMscale;
  bool scaleInitialized;
  unsigned int engineClockScale;
  unsigned int memoryClockScale;
  struct AMDMtlProfiler profiler;
  struct AMDMtlFrameCounter frameCounter;
  AMDMtlDevDriver * * devDriver;
  unsigned int vramType;
  unsigned int deviceRevisionId;
  struct os_unfair_lock_s lock;
  _sAMD_GET_HW_INFO_VALUES * * kernelHwInfoValues;
  void * /* unparsed '?' */ * * pipelineRetain;
  void * /* unparsed '?' */ * * pipelineRelease;
  AMDPPMemMgrRec * * deferredExpandControlMemMgr;
  union ?;
  AMDUniqueRegistryRec * * psoCtxRegRegistry;
  AMD_MtlThreadTrace * * pThreadTrace;
  AMD_MtlSPMTrace * * pSpmTrace;
  __IOAccelDevice * * amdMtldeviceRef;
struct vector<AMD_IcbRsrcListElement, std::allocator<AMD_IcbRsrcListElement>> {
  ? * * __begin_;
  ? * * __end_;
struct __compressed_pair<AMD_IcbRsrcListElement *, std::allocator<AMD_IcbRsrcListElement>> {
  ? * * __value_;
};

  struct __compressed_pair<AMD_IcbRsrcListElement *, std::allocator<AMD_IcbRsrcListElement>> __end_cap_;
};

  struct vector<AMD_IcbRsrcListElement, std::allocator<AMD_IcbRsrcListElement>> psoGfxReadRsrcList;
  struct vector<AMD_IcbRsrcListElement, std::allocator<AMD_IcbRsrcListElement>> psoGfxWriteRsrcList;
  struct vector<AMD_IcbRsrcListElement, std::allocator<AMD_IcbRsrcListElement>> psoComputeReadRsrcList;
  struct vector<AMD_IcbRsrcListElement, std::allocator<AMD_IcbRsrcListElement>> psoComputeWriteRsrcList;
  unsigned int icbPsoStamp;
  AMD_MtlInternalShadersRec * * internalShaders;
  AMD_CompressionMgr_HWL_DispatchMethodsRec * * compressionMgrDispatch;
  NSMapTable * ppRsrcMap;
  void * /* unparsed '9' */[9@"MTLIOAccelFence"] internalFences;
  unsigned int mpsPluginUsage;
struct vector<AMD_DevicePoolEntry *, std::allocator<AMD_DevicePoolEntry *>> {
  AMD_DevicePoolEntry * * * __begin_;
  AMD_DevicePoolEntry * * * __end_;
struct __compressed_pair<AMD_DevicePoolEntry **, std::allocator<AMD_DevicePoolEntry *>> {
  AMD_DevicePoolEntry * * * __value_;
};

  struct __compressed_pair<AMD_DevicePoolEntry **, std::allocator<AMD_DevicePoolEntry *>> __end_cap_;
};

  struct vector<AMD_DevicePoolEntry *, std::allocator<AMD_DevicePoolEntry *>> smallAllocPool;
  MTLIOAccelResource * encoderIdRsrc;
  AMDBitVectorRec * * usedEncoderIdVec;
  void * /* unparsed '7' */[7@"MTLIOAccelResource"] globalSrdTables;
  unsigned long long globalSrdTableStamp;
  struct os_unfair_lock_s globalSrdTableLock;
  Class textureClass;
  Class heapClass;
struct MTLTargetDeviceArch {
  unsigned long long deviceType;
  unsigned int driverVersion;
  char * extension;
};

  struct MTLTargetDeviceArch deviceArch;
  GFXAAMD_MtlBuffer * meshIntermediateBuffer;
  void * * apiLayerData;
  unsigned int gfxOffRefCount;
  struct os_unfair_lock_s gfxOffRefCountLock;
  bool stablePerfStateActive;
  struct os_unfair_lock_s stablePerfStateLock;
};

struct AMD_DevicePoolEntry {
};

struct AMD_HwCmdBufInfoRec {
};

struct AMD_MtlInternalShadersRec {
};

struct AMD_MtlRgpPipeline {
};

struct AMD_MtlSPMTrace {
};

struct AMD_MtlThreadTrace {
};

// AMD_RateMapMembers: from -[AMD_MtlRasterizationRateMap m_baseMembers] (offset 64, size 768)
struct AMD_RateMapMembers {
  void * /* unparsed '3' */[3[9I]] verticalSamplesX;
  void * /* unparsed '3' */[3[9I]] horizontalSamplesX;
  void * /* unparsed '3' */[3[9I]] verticalSamplesY;
  void * /* unparsed '3' */[3[9I]] horizontalSamplesY;
  void * /* unparsed '3' */[3[8f]] verticalSamplesAlpha;
  void * /* unparsed '3' */[3[8f]] horizontalSamplesAlpha;
  void * /* unparsed '3' */[3^I] vBins;
  void * /* unparsed '3' */[3^I] hBins;
  void * /* unparsed '3' */[3{?="width"Q"height"Q"depth"Q}] layerSize;
  void * /* unparsed '3' */[3[2f]] axisScale;
};

struct AMD_ResourceBindInfoRec {
};

struct AMD_TextureBitMapRec {
  union ?;
};

union CB_BLEND_ALPHA {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union CB_BLEND_BLUE {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union CB_BLEND_GREEN {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union CB_BLEND_RED {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union CB_COLOR_CONTROL {
  struct ? bits;
  struct ? bitfields;
  struct ? gfx10_3;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union CB_COVERAGE_OUT_CONTROL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union CB_DCC_CONTROL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union CB_RMI_GL2_CACHE_CONTROL {
  struct ? bits;
  struct ? bitfields;
  struct ? gfx10_3;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union CB_SHADER_MASK {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union CB_TARGET_MASK {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union COMPUTE_DESTINATION_EN_SE0 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union COMPUTE_DESTINATION_EN_SE1 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union COMPUTE_DESTINATION_EN_SE2 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union COMPUTE_DESTINATION_EN_SE3 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union COMPUTE_PGM_HI {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union COMPUTE_PGM_LO {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union COMPUTE_PGM_RSRC1 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union COMPUTE_PGM_RSRC2 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union COMPUTE_PGM_RSRC3 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union COMPUTE_RESOURCE_LIMITS {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union COMPUTE_TMPRING_SIZE {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

// CmdBufferMembersRec: from -[GFXAAMD_MtlCmdBuffer m_members] (offset 736, size 912)
struct CmdBufferMembersRec {
  struct AMD_HwCmdBufInfoRec hwCmdBufInfo;
  <MTLCommandEncoder> * mtlEncoder;
  GFXAAMD_MtlStatistics * * statsMgr;
  AMDBitVectorRec * * knownExpandedVec;
  AMDBitVectorRec * * renderedToVec;
  AMDBitVectorRec * * readFromVec;
  MTLIOAccelResource * timestampQueryBuffer;
  void * * apiLayerData;
  unsigned int cmdBufIndex;
  unsigned int encoderIndex;
  unsigned int cmdCount;
  Class lastEncoderClass;
  AMD_MtlThreadTrace * * pThreadTrace;
  AMD_MtlSPMTrace * * pSpmTrace;
struct vector<unsigned int, std::allocator<unsigned int>> {
  unsigned int * * __begin_;
  unsigned int * * __end_;
struct __compressed_pair<unsigned int *, std::allocator<unsigned int>> {
  unsigned int * * __value_;
};

  struct __compressed_pair<unsigned int *, std::allocator<unsigned int>> __end_cap_;
};

  struct vector<unsigned int, std::allocator<unsigned int>> encoderUpdateFence;
  unsigned int fenceChannelBitmap;
  struct vector<unsigned int, std::allocator<unsigned int>> encoderWaitFence;
  void * /* unparsed '9' */[9I] segmentOffsets;
  unsigned int prevComputeSegmentOffset;
  GFXAAMD_MtlCmdBuffer * parentCmdBuffer;
struct vector<const GFXAAMD_MtlTexture *, std::allocator<const GFXAAMD_MtlTexture *>> {
  __end_ * * * __begin_;
  __end_cap_ * * * f1;
struct __compressed_pair<const GFXAAMD_MtlTexture **, std::allocator<const GFXAAMD_MtlTexture *>> {
  id * * __value_;
};

  struct __compressed_pair<const GFXAAMD_MtlTexture **, std::allocator<const GFXAAMD_MtlTexture *>>;
};

  struct vector<const GFXAAMD_MtlTexture *, std::allocator<const GFXAAMD_MtlTexture *>> finalizeRsrcList;
struct map<unsigned int, unsigned int, std::less<unsigned int>, std::allocator<std::pair<const unsigned int, unsigned int>>> {
struct __tree<std::__value_type<unsigned int, unsigned int>, std::__map_value_compare<unsigned int, std::__value_type<unsigned int, unsigned int>, std::less<unsigned int>>, std::allocator<std::__value_type<unsigned int, unsigned int>>> {
  void * * __begin_node_;
struct __compressed_pair<std::__tree_end_node<std::__tree_node_base<void *> *>, std::allocator<std::__tree_node<std::__value_type<unsigned int, unsigned int>, void *>>> {
struct __tree_end_node<std::__tree_node_base<void *> *> {
  void * * __left_;
};

  struct __tree_end_node<std::__tree_node_base<void *> *> __value_;
};

  struct __compressed_pair<std::__tree_end_node<std::__tree_node_base<void *> *>, std::allocator<std::__tree_node<std::__value_type<unsigned int, unsigned int>, void *>>> __pair1_;
struct __compressed_pair<unsigned long, std::__map_value_compare<unsigned int, std::__value_type<unsigned int, unsigned int>, std::less<unsigned int>>> {
  unsigned long long __value_;
};

  struct __compressed_pair<unsigned long, std::__map_value_compare<unsigned int, std::__value_type<unsigned int, unsigned int>, std::less<unsigned int>>> __pair3_;
};

  struct __tree<std::__value_type<unsigned int, unsigned int>, std::__map_value_compare<unsigned int, std::__value_type<unsigned int, unsigned int>, std::less<unsigned int>>, std::allocator<std::__value_type<unsigned int, unsigned int>>> __tree_;
};

  struct map<unsigned int, unsigned int, std::less<unsigned int>, std::allocator<std::pair<const unsigned int, unsigned int>>> fenceIdToEncoderId;
struct map<unsigned long long, unsigned int, std::less<unsigned long long>, std::allocator<std::pair<const unsigned long long, unsigned int>>> {
struct __tree<std::__value_type<unsigned long long, unsigned int>, std::__map_value_compare<unsigned long long, std::__value_type<unsigned long long, unsigned int>, std::less<unsigned long long>>, std::allocator<std::__value_type<unsigned long long, unsigned int>>> {
  void * * __begin_node_;
struct __compressed_pair<std::__tree_end_node<std::__tree_node_base<void *> *>, std::allocator<std::__tree_node<std::__value_type<unsigned long long, unsigned int>, void *>>> {
  struct __tree_end_node<std::__tree_node_base<void *> *> __value_;
};

  struct __compressed_pair<std::__tree_end_node<std::__tree_node_base<void *> *>, std::allocator<std::__tree_node<std::__value_type<unsigned long long, unsigned int>, void *>>> __pair1_;
struct __compressed_pair<unsigned long, std::__map_value_compare<unsigned long long, std::__value_type<unsigned long long, unsigned int>, std::less<unsigned long long>>> {
  unsigned long long __value_;
};

  struct __compressed_pair<unsigned long, std::__map_value_compare<unsigned long long, std::__value_type<unsigned long long, unsigned int>, std::less<unsigned long long>>> __pair3_;
};

  struct __tree<std::__value_type<unsigned long long, unsigned int>, std::__map_value_compare<unsigned long long, std::__value_type<unsigned long long, unsigned int>, std::less<unsigned long long>>, std::allocator<std::__value_type<unsigned long long, unsigned int>>> __tree_;
};

  struct map<unsigned long long, unsigned int, std::less<unsigned long long>, std::allocator<std::pair<const unsigned long long, unsigned int>>> eventHashToEncoderId;
struct vector<unsigned long long, std::allocator<unsigned long long>> {
  unsigned long long * * __begin_;
  unsigned long long * * __end_;
struct __compressed_pair<unsigned long long *, std::allocator<unsigned long long>> {
  unsigned long long * * __value_;
};

  struct __compressed_pair<unsigned long long *, std::allocator<unsigned long long>> __end_cap_;
};

  struct vector<unsigned long long, std::allocator<unsigned long long>> waitEvent;
  unsigned long long encoderIdGpuAddr;
  unsigned int currEncoderCount;
  unsigned int currISAILHashTokensToSend;
  void * /* unparsed '2' */[2^I] flushSkipPtrs;
  unsigned int * * waitRegSkipPtr;
  unsigned int noopDword;
  struct os_unfair_lock_s lock;
  <MTLRasterizationRateMap> * lastRateMap;
  struct vector<unsigned long long, std::allocator<unsigned long long>> globalRsrcListOffsets;
  unsigned long long rsrcIndirectTableGpuAddr;
  void * * rsrcIndirectTableCpuPtr;
  MTLIOAccelResource * rsrcIndirectTableRsrc;
  <MTLTexture> * depthTexture;
  float depthFastClearValue;
  unsigned int preSurfSyncRequired : 1;
  unsigned int postSurfSyncRequired : 1;
  unsigned int presentEncoded : 1;
  unsigned int signalEvent : 1;
  unsigned int depthFastCleared : 1;
  unsigned int rtDebug : 1;
  unsigned int computeOnGfxChannel : 1;
  unsigned int reserved : 25;
};

struct CpuTexInterfaceRec {
};

struct CtoBinSize {
};

union DB_ALPHA_TO_MASK {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_COUNT_CONTROL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_DEPTH_BOUNDS_MAX {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_DEPTH_BOUNDS_MIN {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_DEPTH_CLEAR {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_DEPTH_CONTROL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_DEPTH_SIZE_XY {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_DEPTH_VIEW {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_EQAA {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_HTILE_DATA_BASE {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_HTILE_DATA_BASE_HI {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_HTILE_SURFACE {
  struct ? bits;
  struct ? bitfields;
  struct ? gfx10_3;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_PRELOAD_CONTROL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_RENDER_CONTROL {
  struct ? bits;
  struct ? bitfields;
  struct ? gfx10_3;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_RENDER_OVERRIDE {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_RENDER_OVERRIDE2 {
  struct ? bits;
  struct ? bitfields;
  struct ? gfx10_3;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_RMI_L2_CACHE_CONTROL {
  struct ? bits;
  struct ? bitfields;
  struct ? gfx10_3;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_SHADER_CONTROL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_SPI_VRS_CENTER_LOCATION {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_SRESULTS_COMPARE_STATE0 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_SRESULTS_COMPARE_STATE1 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_STENCILREFMASK {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_STENCILREFMASK_BF {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_STENCIL_CLEAR {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_STENCIL_CONTROL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_STENCIL_INFO {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_STENCIL_READ_BASE {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_STENCIL_READ_BASE_HI {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_STENCIL_WRITE_BASE {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_STENCIL_WRITE_BASE_HI {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_VRS_OVERRIDE_CNTL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_Z_INFO {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_Z_READ_BASE {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_Z_READ_BASE_HI {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_Z_WRITE_BASE {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union DB_Z_WRITE_BASE_HI {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union GE_CNTL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union GE_INDX_OFFSET {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union GE_MAX_OUTPUT_PER_SUBGROUP {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union GE_MAX_VTX_INDX {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union GE_MIN_VTX_INDX {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union GE_MULTI_PRIM_IB_RESET_EN {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union GE_NGG_SUBGRP_CNTL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union GE_PC_ALLOC {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union GE_STEREO_CNTL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union GE_VRS_RATE {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

// GFX10_ComputeCmdEncoderMembersRec: from -[GFX10_MtlComputeCmdEncoder m_members] (offset 120, size 3272)
struct GFX10_ComputeCmdEncoderMembersRec {
  GFX10_MtlCmdBuffer * cmdBuffer;
  AMD_HwCmdBufInfoRec * * cmdBufInfo;
  GFX10_RsrcMgrRec * * rsrcMgr;
  AMDBitVectorRec * * knownExpandedVec;
  GFX10_MtlComputePipelineState * computePipelineState;
  AMD_ComputePipelineStateMembersRec * * computePipelineStateMembers;
  AMD_ComputeVariantMembersRec * * computeVariantMembers;
  GFX10_ComputeVariantMembersRec * * gfx10_computeVariantMembers;
  bool isCurrPsoUseIndirectCmdBuffer;
  void * /* unparsed '1' */[180{AMD_ResourceBindInfoRec="rsrc"@"MTLIOAccelResource""index"I"usageFlags"I}] computeResources;
  void * /* unparsed '3' */[32I] dynamicThreadgroupMemoryLength;
  struct ? stageInRegion;
  unsigned int counterSampling : 3;
  unsigned int icbTracing : 1;
  unsigned int dispatchIssued : 1;
  unsigned int isError : 1;
  unsigned int reserved : 26;
  GFX10_MtlStatistics * * statsMgr;
  AMD_MtlThreadTrace * * pThreadTrace;
  AMD_MtlSPMTrace * * pSpmTrace;
  unsigned long long cmdBufGlblTraceObjID;
  __IOAccelDevice * * amdMtlDeviceRef;
  unsigned long long dispatch_Type;
  MTLIOAccelResource * shaderRsrc;
  MTLIOAccelResource * tempBufRsrc;
  MTLIOAccelResource * cmdBufRsrc;
  unsigned long long shaderOffset;
  unsigned long long tempOffset;
  unsigned long long cmdBufOffset;
  void * * apiLayerData;
struct vector<AMDMtlCmdBufJumpElem, std::allocator<AMDMtlCmdBufJumpElem>> {
  AMDMtlCmdBufJumpElem * * __begin_;
  AMDMtlCmdBufJumpElem * * __end_;
struct __compressed_pair<AMDMtlCmdBufJumpElem *, std::allocator<AMDMtlCmdBufJumpElem>> {
  AMDMtlCmdBufJumpElem * * __value_;
};

  struct __compressed_pair<AMDMtlCmdBufJumpElem *, std::allocator<AMDMtlCmdBufJumpElem>> __end_cap_;
};

  struct vector<AMDMtlCmdBufJumpElem, std::allocator<AMDMtlCmdBufJumpElem>> scopeStack;
  unsigned int cntConcurrentDispatch;
};

struct GFX10_ComputePipelineHwShRegs {
  union COMPUTE_PGM_LO COMPUTE_PGM_LO;
  union COMPUTE_PGM_HI COMPUTE_PGM_HI;
  union COMPUTE_PGM_RSRC1 COMPUTE_PGM_RSRC1;
  union COMPUTE_PGM_RSRC2 COMPUTE_PGM_RSRC2;
  union COMPUTE_PGM_RSRC3 COMPUTE_PGM_RSRC3;
  union COMPUTE_RESOURCE_LIMITS COMPUTE_RESOURCE_LIMITS;
  union COMPUTE_DESTINATION_EN_SE0 COMPUTE_DESTINATION_EN_SE0;
  union COMPUTE_DESTINATION_EN_SE1 COMPUTE_DESTINATION_EN_SE1;
  union COMPUTE_TMPRING_SIZE COMPUTE_TMPRING_SIZE;
  union COMPUTE_DESTINATION_EN_SE2 COMPUTE_DESTINATION_EN_SE2;
  union COMPUTE_DESTINATION_EN_SE3 COMPUTE_DESTINATION_EN_SE3;
};

// GFX10_ComputePipelineStateMembersRec: from -[GFX10_MtlComputePipelineState m_gfx10_members] (offset 264, size 656)
struct GFX10_ComputePipelineStateMembersRec {
struct GFX10_HwShaderCommonRec {
  struct AMDPPMemBlockRec hwShaderRef;
  void * /* unparsed '1' */[16(?=""{?="startRegDiv2"b4"dataClass"b8"apiSlot"b8"numRegsLog2"b2"reserved"b10}"u32All"I)] userDataElements;
  void * /* unparsed '1' */[16(?=""{?="startRegDiv2"b4"dataClass"b8"apiSlot"b8"numRegsLog2"b2"reserved"b10}"u32All"I)] extUserDataElements;
  unsigned int scratchSize;
  void * /* unparsed '4' */[4Q] textureUsage;
  void * /* unparsed '1' */[1I] dirtyBuffers;
  unsigned short numSGPRs;
  unsigned short numVGPRs;
  unsigned int usesRoData;
  unsigned int rodataOffset;
  unsigned short lastUsedReserved;
  unsigned char roDataUserReg;
  unsigned char internalGlobalTableReg;
  unsigned long long * * constantSamplerBitmasks;
  unsigned int * * constantSamplerSrds;
  unsigned long long constantSamplerCount;
  unsigned int uniqueId;
  unsigned int lastUsedTexRsrc : 7;
  unsigned int lastUsedSampler : 4;
  unsigned int lastUsedBuffer : 7;
  unsigned int lastUsedBufferStride : 7;
  unsigned int lastUsedLDS : 7;
  unsigned int numUserDataElements : 4;
  unsigned int numExtUserDataElements : 4;
  unsigned int apiStage : 3;
  unsigned int hwStage : 3;
  unsigned int roDataIsTable_UNUSED : 1;
  unsigned int usesInternalGlobalTable : 1;
  unsigned int usingHwWaveSize32 : 1;
  unsigned int usesAmplification : 1;
  unsigned int usesRaytracing : 1;
  unsigned int reserved : 13;
};

  struct GFX10_HwShaderCommonRec psoHwShaderComm;
  struct ? psoResDirtyMask;
  unsigned int compute_pgm_rsrc1;
  unsigned int compute_pgm_rsrc2;
  unsigned int compute_pgm_rsrc3;
  unsigned int orderedAppendEnable;
  GFX10_MtlComputeVariant * variant;
  GFX10_RsrcMgrConstStateRec * * constState;
  struct ? constUserDataRegs;
union GFX10_HwVertexBufRsrcDescRec {
  struct ?;
  void * /* unparsed '4' */[4I] u32All;
};

  union GFX10_HwVertexBufRsrcDescRec hwScratchBufferSrd;
  struct GFX10_ComputePipelineHwShRegs psoHwShRegs;
struct vector<GFXAAMD_MTLLibrary *, std::allocator<GFXAAMD_MTLLibrary *>> {
  __end_ * * * __begin_;
  __end_cap_ * * * f1;
struct __compressed_pair<GFXAAMD_MTLLibrary **, std::allocator<GFXAAMD_MTLLibrary *>> {
  id * * __value_;
};

  struct __compressed_pair<GFXAAMD_MTLLibrary **, std::allocator<GFXAAMD_MTLLibrary *>>;
};

  struct vector<GFXAAMD_MTLLibrary *, std::allocator<GFXAAMD_MTLLibrary *>> libs;
  struct AMDPPMemBlockRec entryHwShaderRef;
struct map<std::string, GFXAAMD_MtlFunctionHandle *, std::less<std::string>, std::allocator<std::pair<const std::string, GFXAAMD_MtlFunctionHandle *>>> {
struct __tree<std::__value_type<std::string, GFXAAMD_MtlFunctionHandle *>, std::__map_value_compare<std::string, std::__value_type<std::string, GFXAAMD_MtlFunctionHandle *>, std::less<std::string>>, std::allocator<std::__value_type<std::string, GFXAAMD_MtlFunctionHandle *>>> {
  void * * __begin_node_;
struct __compressed_pair<std::__tree_end_node<std::__tree_node_base<void *> *>, std::allocator<std::__tree_node<std::__value_type<std::string, GFXAAMD_MtlFunctionHandle *>, void *>>> {
  struct __tree_end_node<std::__tree_node_base<void *> *> __value_;
};

  struct __compressed_pair<std::__tree_end_node<std::__tree_node_base<void *> *>, std::allocator<std::__tree_node<std::__value_type<std::string, GFXAAMD_MtlFunctionHandle *>, void *>>> __pair1_;
struct __compressed_pair<unsigned long, std::__map_value_compare<std::string, std::__value_type<std::string, GFXAAMD_MtlFunctionHandle *>, std::less<std::string>>> {
  unsigned long long __value_;
};

  struct __compressed_pair<unsigned long, std::__map_value_compare<std::string, std::__value_type<std::string, GFXAAMD_MtlFunctionHandle *>, std::less<std::string>>> __pair3_;
};

  struct __tree<std::__value_type<std::string, GFXAAMD_MtlFunctionHandle *>, std::__map_value_compare<std::string, std::__value_type<std::string, GFXAAMD_MtlFunctionHandle *>, std::less<std::string>>, std::allocator<std::__value_type<std::string, GFXAAMD_MtlFunctionHandle *>>> __tree_;
};

  struct map<std::string, GFXAAMD_MtlFunctionHandle *, std::less<std::string>, std::allocator<std::pair<const std::string, GFXAAMD_MtlFunctionHandle *>>> fHandlesMap;
  NSMutableArray * vFunctionList;
  NSMutableArray * mtlApiRelocations;
  bool supportAddingBinaryFunctions;
  bool usesRaytracing;
  bool usesHWRTScratch;
  bool usesHWRTDebug;
  unsigned int maxStackCallDepth;
  unsigned long long psoAllocatedSize;
  struct ? scratchParams;
};

struct GFX10_ComputeVariantMembersRec {
};

// GFX10_DeviceMembersRec: from -[GFX10_MtlDevice m_members] (offset 55440, size 11000)
struct GFX10_DeviceMembersRec {
struct GFX10_HwInfoRec {
  struct AMDCommonHwInfoRec common;
  unsigned int gbAddrConfig;
  unsigned int spiVsLateAllocLimit;
  unsigned int gePcAllocNumPcLines;
  unsigned int paScTileSteeringOverrideEnable;
  unsigned int maxNumCUsPossible;
  unsigned int maxNumRBsPossible;
  unsigned int maxNumSEsPossible;
  unsigned int maxNumSAsPossible;
  unsigned int nextActiveCUIdx;
  unsigned int tessFactorBufferDwSize;
  struct ? chip;
struct GFX10_HwWorkAroundsRec {
  unsigned int cbDCCOverwriteCombiner : 1;
  unsigned int cbFMaskNoFetchOpt : 1;
  unsigned int cbCompressedShaderReadsBroken : 1;
  unsigned int dbZMaskUninitialized : 1;
  unsigned int dbTcpStencilMimapAddrMismatch : 1;
  unsigned int dbTwoPlanesIterate256 : 1;
  unsigned int geSmallTFBufferNumPatches : 1;
  unsigned int geFlushOnNGGToLegacySwitch : 1;
  unsigned int geTessAddrTranslation : 1;
  unsigned int geTFParamZeroWhenNoTess : 1;
  unsigned int geNggHWTessReuseCheck : 1;
  unsigned int geNggSubGroupCulling : 1;
  unsigned int geLegacyTessRelativeIndexWrong : 1;
  unsigned int geVgtDmaMaxSizeIsZero : 1;
  unsigned int geNggClampVertGroupSize : 1;
  unsigned int geNGGPaCsbInputFifo : 1;
  unsigned int geVgtLegacyGsCutMode : 1;
  unsigned int sqPrefetchSafeBranch : 1;
  unsigned int sqPrefetchForwardBranch : 1;
  unsigned int sqPrefetchForwardBranchDW64 : 1;
  unsigned int sqVMemThrottle : 1;
  unsigned int sqLdsVMemNotWaiting : 1;
  unsigned int sqSMemWarHazard : 1;
  unsigned int sqDenormModeWarHazard : 1;
  unsigned int sqNsaAndClauseCanHang : 1;
  unsigned int sqNsaCannotFollowWriteLane : 1;
  unsigned int sqMimgNsaUnderflow : 1;
  unsigned int taOverlapPitchWithDepth : 1;
  unsigned int reserved : 4;
};

  struct GFX10_HwWorkAroundsRec hwWorkArounds;
};

  struct GFX10_HwInfoRec hwInfo;
  GFX10_RsrcMgrRec * * * rsrcMgrStack;
  unsigned int rsrcMgrStackTop;
  unsigned int rsrcMgrStackSize;
  struct os_unfair_lock_s rsrcMgrStackLock;
struct GFX10_StaticHwCtxRegsRec {
  union CB_DCC_CONTROL CB_DCC_CONTROL;
  union CB_COVERAGE_OUT_CONTROL CB_COVERAGE_OUT_CONTROL;
  union DB_RENDER_CONTROL DB_RENDER_CONTROL;
  union DB_DEPTH_BOUNDS_MIN DB_DEPTH_BOUNDS_MIN;
  union DB_DEPTH_BOUNDS_MAX DB_DEPTH_BOUNDS_MAX;
  union DB_SRESULTS_COMPARE_STATE0 DB_SRESULTS_COMPARE_STATE0;
  union DB_SRESULTS_COMPARE_STATE1 DB_SRESULTS_COMPARE_STATE1;
  union GE_NGG_SUBGRP_CNTL GE_NGG_SUBGRP_CNTL;
union PA_SC_WINDOW_OFFSET {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_WINDOW_OFFSET PA_SC_WINDOW_OFFSET;
union PA_SC_CLIPRECT_RULE {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_CLIPRECT_RULE PA_SC_CLIPRECT_RULE;
union PA_SC_EDGERULE {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_EDGERULE PA_SC_EDGERULE;
union PA_SU_HARDWARE_SCREEN_OFFSET {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SU_HARDWARE_SCREEN_OFFSET PA_SU_HARDWARE_SCREEN_OFFSET;
union PA_SC_TILE_STEERING_OVERRIDE {
  struct ? bits;
  struct ? bitfields;
  struct ? gfx10_1;
  struct ? gfx10_3;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_TILE_STEERING_OVERRIDE PA_SC_TILE_STEERING_OVERRIDE;
union PA_CL_VTE_CNTL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_CL_VTE_CNTL PA_CL_VTE_CNTL;
union PA_CL_NANINF_CNTL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_CL_NANINF_CNTL PA_CL_NANINF_CNTL;
union PA_SU_SMALL_PRIM_FILTER_CNTL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SU_SMALL_PRIM_FILTER_CNTL PA_SU_SMALL_PRIM_FILTER_CNTL;
union PA_CL_NGG_CNTL {
  struct ? bits;
  struct ? bitfields;
  struct ? gfx10_3;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_CL_NGG_CNTL PA_CL_NGG_CNTL;
union PA_SU_OVER_RASTERIZATION_CNTL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SU_OVER_RASTERIZATION_CNTL PA_SU_OVER_RASTERIZATION_CNTL;
union PA_STEREO_CNTL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_STEREO_CNTL PA_STEREO_CNTL;
union PA_SU_POINT_SIZE {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SU_POINT_SIZE PA_SU_POINT_SIZE;
union PA_SU_POINT_MINMAX {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SU_POINT_MINMAX PA_SU_POINT_MINMAX;
union PA_SC_LINE_STIPPLE {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_LINE_STIPPLE PA_SC_LINE_STIPPLE;
union PA_SC_CENTROID_PRIORITY_0 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_CENTROID_PRIORITY_0 PA_SC_CENTROID_PRIORITY_0;
union PA_SC_CENTROID_PRIORITY_1 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_CENTROID_PRIORITY_1 PA_SC_CENTROID_PRIORITY_1;
union PA_SC_LINE_CNTL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_LINE_CNTL PA_SC_LINE_CNTL;
union PA_SU_VTX_CNTL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SU_VTX_CNTL PA_SU_VTX_CNTL;
union PA_SC_CONSERVATIVE_RASTERIZATION_CNTL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_CONSERVATIVE_RASTERIZATION_CNTL PA_SC_CONSERVATIVE_RASTERIZATION_CNTL;
union PA_SC_NGG_MODE_CNTL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_NGG_MODE_CNTL PA_SC_NGG_MODE_CNTL;
union SX_PS_DOWNCONVERT_CONTROL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SX_PS_DOWNCONVERT_CONTROL SX_PS_DOWNCONVERT_CONTROL__GFX10_3;
union VGT_MULTI_PRIM_IB_RESET_INDX {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union VGT_MULTI_PRIM_IB_RESET_INDX VGT_MULTI_PRIM_IB_RESET_INDX;
union VGT_GS_PER_VS {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union VGT_GS_PER_VS VGT_GS_PER_VS;
union VGT_PRIMITIVEID_RESET {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union VGT_PRIMITIVEID_RESET VGT_PRIMITIVEID_RESET;
union VGT_DRAW_PAYLOAD_CNTL {
  struct ? bits;
  struct ? bitfields;
  struct ? gfx10_1;
  struct ? gfx10_3;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union VGT_DRAW_PAYLOAD_CNTL VGT_DRAW_PAYLOAD_CNTL;
union VGT_INDEX_PAYLOAD_CNTL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union VGT_INDEX_PAYLOAD_CNTL VGT_INDEX_PAYLOAD_CNTL__GFX10_1;
union VGT_VTX_CNT_EN {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union VGT_VTX_CNT_EN VGT_VTX_CNT_EN;
union VGT_TESS_DISTRIBUTION {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union VGT_TESS_DISTRIBUTION VGT_TESS_DISTRIBUTION;
union VGT_STRMOUT_CONFIG {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union VGT_STRMOUT_CONFIG VGT_STRMOUT_CONFIG;
union VGT_STRMOUT_BUFFER_CONFIG {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union VGT_STRMOUT_BUFFER_CONFIG VGT_STRMOUT_BUFFER_CONFIG;
union VGT_VERTEX_REUSE_BLOCK_CNTL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union VGT_VERTEX_REUSE_BLOCK_CNTL VGT_VERTEX_REUSE_BLOCK_CNTL;
union VGT_OUT_DEALLOC_CNTL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union VGT_OUT_DEALLOC_CNTL VGT_OUT_DEALLOC_CNTL;
};

  struct GFX10_StaticHwCtxRegsRec staticHwCtxRegs;
struct GFX10_StaticHwUCfgRegsRec {
  union GE_MIN_VTX_INDX GE_MIN_VTX_INDX;
  union GE_INDX_OFFSET GE_INDX_OFFSET;
  union GE_MAX_VTX_INDX GE_MAX_VTX_INDX;
  union GE_STEREO_CNTL GE_STEREO_CNTL;
  union GE_PC_ALLOC GE_PC_ALLOC;
union VGT_INSTANCE_BASE_ID {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union VGT_INSTANCE_BASE_ID VGT_INSTANCE_BASE_ID;
};

  struct GFX10_StaticHwUCfgRegsRec staticHwUCfgRegs;
struct GFX10_StaticHwShRegsRec {
union SPI_SHADER_PGM_RSRC4_PS {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_SHADER_PGM_RSRC4_PS SPI_SHADER_PGM_RSRC4_PS;
union SPI_SHADER_PGM_RSRC3_PS {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_SHADER_PGM_RSRC3_PS SPI_SHADER_PGM_RSRC3_PS;
union SPI_SHADER_PGM_RSRC4_VS {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_SHADER_PGM_RSRC4_VS SPI_SHADER_PGM_RSRC4_VS;
union SPI_SHADER_PGM_RSRC4_HS {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_SHADER_PGM_RSRC4_HS SPI_SHADER_PGM_RSRC4_HS;
union SPI_SHADER_PGM_RSRC3_HS {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_SHADER_PGM_RSRC3_HS SPI_SHADER_PGM_RSRC3_HS;
};

  struct GFX10_StaticHwShRegsRec staticHwShRegs;
struct GFX10_HwPerfCounterInfo {
  void * /* unparsed '3' */[31{GFX10_HwPerfCounterBlockInfoRec="hwPcBlockId"i"numCounters"I"maxEventId"I"numShaderEngines"I"numShaderArrays"I"numInstances"I"regInfo"[16{GFX10_HwPerfCounterRegInfoRec="perfSel0RegAddr"I"perfSel1RegAddr"I"perfCountLoAddr"I"perfCountHiAddr"I}]"layout"i"totalSampleCount"I"num16BitSpmCounters"I"num32BitSpmCounters"I"numGlobalOnlyCounters"I"numGlobalSharedCounters"I"numGenericSpmModules"I"numGenericLegacyModules"I"numSpmWires"I"spmBlockSelect"I"isCfgStyle"B}] blockInfo;
};

  struct GFX10_HwPerfCounterInfo hwPerfCounterInfo;
  GFX10_LsHsMgrRec * * lsHsMgr;
  MTLIOAccelResource * hwZPassStagingBuffer;
  MTLIOAccelResource * globalRenderStateRsrc;
  GFX10_RsrcMgrConstStateRec * * gfxInheritArgsConstState;
  GFX10_RsrcMgrConstStateRec * * computeInheritArgsConstState;
  NSMutableArray * scratchBufferArray;
  MTLIOAccelResource * globalHWRTScratchBuffer;
  MTLIOAccelResource * globalHWRTInfoBuffer;
  void * /* unparsed '8' */[8{CtoBinSize="cStart"I"binSizeX"S"binSizeY"S}] colorBinSizeTable;
  void * /* unparsed '8' */[8{CtoBinSize="cStart"I"binSizeX"S"binSizeY"S}] depthBinSizeTable;
  unsigned int numColorBinEntries;
  unsigned int numDepthBinEntries;
  GFX10_MPSPlugin * mpsPlugin;
  void * * scDylib;
  void * /* unparsed '3' */[36@"GFXAAMD_MtlComputePipelineState"] internalComputePSOs;
  struct os_unfair_lock_s internalPsoLock;
  unsigned int forceLinearTexCrashOnFail : 1;
  unsigned int skipLinearTexCheck : 1;
  unsigned int enableHWRayTracing : 1;
  unsigned int reserved : 29;
};

struct GFX10_DrawDispatchTableRec {
};

struct GFX10_FsrCtxRegs {
union PA_SC_FSR_EN {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_FSR_EN PA_SC_FSR_EN;
union PA_SC_FSR_FBW_RECURSIONS_X {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_FSR_FBW_RECURSIONS_X PA_SC_FSR_FBW_RECURSIONS_X;
union PA_SC_FSR_FBW_RECURSIONS_Y {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_FSR_FBW_RECURSIONS_Y PA_SC_FSR_FBW_RECURSIONS_Y;
};

struct GFX10_FsrUCfgRegsRec {
union PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_ALPHA_0_3 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_ALPHA_0_3 PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_ALPHA_0_3;
union PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_ALPHA_4_7 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_ALPHA_4_7 PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_ALPHA_4_7;
union PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_POS_0_1 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_POS_0_1 PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_POS_0_1;
union PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_POS_2_3 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_POS_2_3 PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_POS_2_3;
union PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_POS_4_5 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_POS_4_5 PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_POS_4_5;
union PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_POS_6_SHIFT {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_POS_6_SHIFT PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_POS_6_SHIFT;
union PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_ALPHA_0_3 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_ALPHA_0_3 PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_ALPHA_0_3;
union PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_ALPHA_4_7 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_ALPHA_4_7 PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_ALPHA_4_7;
union PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_POS_0_1 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_POS_0_1 PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_POS_0_1;
union PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_POS_2_3 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_POS_2_3 PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_POS_2_3;
union PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_POS_4_5 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_POS_4_5 PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_POS_4_5;
union PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_POS_6_SHIFT {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_POS_6_SHIFT PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_POS_6_SHIFT;
union PA_SC_FSR_GFX_PIPE0_LEFT_WINDOW_BR {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_FSR_GFX_PIPE0_LEFT_WINDOW_BR PA_SC_FSR_GFX_PIPE0_LEFT_WINDOW_BR;
union PA_SC_FSR_GFX_PIPE0_LEFT_WINDOW_TL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_FSR_GFX_PIPE0_LEFT_WINDOW_TL PA_SC_FSR_GFX_PIPE0_LEFT_WINDOW_TL;
union PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_ALPHA_0_3 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_ALPHA_0_3 PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_ALPHA_0_3;
union PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_ALPHA_4_7 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_ALPHA_4_7 PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_ALPHA_4_7;
union PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_POS_0_1 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_POS_0_1 PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_POS_0_1;
union PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_POS_2_3 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_POS_2_3 PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_POS_2_3;
union PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_POS_4_5 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_POS_4_5 PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_POS_4_5;
union PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_POS_6_SHIFT {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_POS_6_SHIFT PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_POS_6_SHIFT;
union PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_ALPHA_0_3 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_ALPHA_0_3 PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_ALPHA_0_3;
union PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_ALPHA_4_7 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_ALPHA_4_7 PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_ALPHA_4_7;
union PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_POS_0_1 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_POS_0_1 PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_POS_0_1;
union PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_POS_2_3 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_POS_2_3 PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_POS_2_3;
union PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_POS_4_5 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_POS_4_5 PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_POS_4_5;
union PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_POS_6_SHIFT {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_POS_6_SHIFT PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_POS_6_SHIFT;
union PA_SC_FSR_GFX_PIPE0_RIGHT_WINDOW_BR {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_FSR_GFX_PIPE0_RIGHT_WINDOW_BR PA_SC_FSR_GFX_PIPE0_RIGHT_WINDOW_BR;
union PA_SC_FSR_GFX_PIPE0_RIGHT_WINDOW_TL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_FSR_GFX_PIPE0_RIGHT_WINDOW_TL PA_SC_FSR_GFX_PIPE0_RIGHT_WINDOW_TL;
};

// GFX10_GfxFunctionVariantMembersRec: from -[GFX10_GfxMtlFunctionVariant m_members] (offset 32, size 528)
struct GFX10_GfxFunctionVariantMembersRec {
  union ? shader;
  GFX10_MTLLibrary * lib;
  struct _SC_SHADERSTATS stats;
  unsigned int statsCompileTime;
  unsigned int shaderType;
  unsigned int objectHeaderByteSize;
  unsigned int isaSize;
  unsigned int instrSet;
  int gfxFunctionVariantStage;
  unsigned int usesBaryCoords : 1;
  unsigned int usesFragPrimId : 1;
  unsigned int isPostTessVertex : 1;
  unsigned int patchType : 1;
  unsigned int usesSampleCount : 1;
  unsigned int usesSamplePos : 1;
  unsigned int reserved : 26;
  bool passISAHashToMTLStats;
  void * /* unparsed '1' */[16C] isaMD5Hash;
  unsigned int airHash;
  void * /* unparsed '3' */[32c] ilFunctionName;
};

union GFX10_HwDBRegsRec {
  struct ?;
  void * /* unparsed '1' */[18I] u32All;
};

struct GFX10_HwFragmentShaderRec {
};

struct GFX10_HwVertexShaderRec {
};

struct GFX10_LsHsMgrRec {
};

struct GFX10_MtlStatistics {
};

// GFX10_ParallelRenderCmdEncoderMembersRec: from -[GFX10_MtlParallelRenderCmdEncoder m_members] (offset 232, size 1024)
struct GFX10_ParallelRenderCmdEncoderMembersRec {
  GFXAAMD_MtlCmdBuffer * cmdBuffer;
  AMD_HwCmdBufInfoRec * * hwCmdBufInfo;
  GFX10_MtlStatistics * * statsMgr;
  void * /* unparsed '4' */[4{AMD_ResourceBindInfoRec="rsrc"@"MTLIOAccelResource""index"I"usageFlags"I}] currentResources;
  unsigned int numRenderEncoders;
  MTLRenderPassDescriptor * internalRenderPassDescriptor;
  unsigned int * * preRenderPassSync;
  void * * apiLayerData;
  struct ? loadStoreInfo;
  unsigned int storeActionsNeeded : 1;
  unsigned int reserved : 31;
};

struct GFX10_PrimShaderConstBufferRec {
  bool needsUpdate;
struct _SC_SI_PRIMSHADER_CB_LAYOUT {
struct _SC_SI_PRIMSHADER_PSO_CB {
  unsigned int gsAddressLo;
  unsigned int gsAddressHi;
  unsigned int paClVteCntl;
  unsigned int paSuVtxCntl;
  unsigned int paClClipCntl;
  unsigned int paScWindowOffset;
  unsigned int paSuHardwareScreenOffset;
  unsigned int paSuScModeCntl;
  unsigned int paClGbHorzClipAdj;
  unsigned int paClGbVertClipAdj;
  unsigned int paClGbHorzDiscAdj;
  unsigned int paClGbVertDiscAdj;
  unsigned int vgtPrimitiveType;
};

  struct _SC_SI_PRIMSHADER_PSO_CB pipelineStateCb;
struct _SC_SI_PRIMSHADER_VPORT_CB {
  void * /* unparsed '1' */[16{?="paClVportXscale"I"paClVportXoffset"I"paClVportYscale"I"paClVportYoffset"I"paClVportZscale"I"paClVportZoffset"I}] vportControls;
};

  struct _SC_SI_PRIMSHADER_VPORT_CB viewportStateCb;
struct _SC_SI_PRIMSHADER_SCISSOR_CB {
  void * /* unparsed '1' */[16{?="paScVportScissorTL"I"paScVportScissorBR"I}] scissorControls;
};

  struct _SC_SI_PRIMSHADER_SCISSOR_CB scissorStateCb;
struct _SC_SI_PRIMSHADER_RENDER_CB {
  unsigned int primitiveRestartEnable;
  unsigned int primitiveRestartIndex;
  unsigned int matchAllBits;
  unsigned int enableConservativeRasterization;
};

  struct _SC_SI_PRIMSHADER_RENDER_CB renderStateCb;
};

  struct _SC_SI_PRIMSHADER_CB_LAYOUT cb;
  unsigned long long gpuAddress;
  MTLIOAccelResource * IOResource;
};

// GFX10_RenderCmdEncoderMembersRec: from -[GFX10_MtlRenderCmdEncoder m_members] (offset 128, size 18304)
struct GFX10_RenderCmdEncoderMembersRec {
  GFX10_MtlCmdBuffer * cmdBuffer;
  AMD_HwCmdBufInfoRec * * hwCmdBufInfo;
  GFX10_RsrcMgrRec * * rsrcMgr;
  GFX10_RsrcMgrConstStateRec * * constState;
  AMDBitVectorRec * * knownExpandedVec;
  AMDBitVectorRec * * renderedToVec;
  AMDBitVectorRec * * readFromVec;
  struct AMD_TextureBitMapRec pipelineTextures;
  unsigned int renderedToVecSize : 16;
  unsigned int readFromVecSize : 16;
  unsigned int umm : 32;
  unsigned int * * cachedSurfSyncCmdPtr;
  void * /* unparsed '1' */[16{AMD_ScissorRectRec="left"I"right"I"top"I"bottom"I}] vpScissorRects;
  unsigned int viewportCount;
  void * /* unparsed '1' */[16{AMD_ScissorRectRec="left"I"right"I"top"I"bottom"I}] apiScissorRects;
  unsigned int scissorRectCount;
  void * /* unparsed '6' */[690{AMD_ResourceBindInfoRec="rsrc"@"MTLIOAccelResource""index"I"usageFlags"I}] currentResources;
  void * * splitHandlers;
  GFX10_DeviceMembersRec * * deviceMembers;
  AMD_DeviceMembersRec * * deviceBaseMembers;
struct GFX10_RenderEncoderHwCtxRegsRec {
  union CB_RMI_GL2_CACHE_CONTROL CB_RMI_GL2_CACHE_CONTROL;
  union CB_BLEND_RED CB_BLEND_RED;
  union CB_BLEND_GREEN CB_BLEND_GREEN;
  union CB_BLEND_BLUE CB_BLEND_BLUE;
  union CB_BLEND_ALPHA CB_BLEND_ALPHA;
  union DB_COUNT_CONTROL DB_COUNT_CONTROL;
  union DB_SPI_VRS_CENTER_LOCATION DB_SPI_VRS_CENTER_LOCATION__GFX10_3;
  union DB_VRS_OVERRIDE_CNTL DB_VRS_OVERRIDE_CNTL__GFX10_3;
  union DB_RMI_L2_CACHE_CONTROL DB_RMI_L2_CACHE_CONTROL;
  union DB_STENCIL_CONTROL DB_STENCIL_CONTROL;
  union DB_STENCILREFMASK DB_STENCILREFMASK;
  union DB_STENCILREFMASK_BF DB_STENCILREFMASK_BF;
  union DB_DEPTH_CONTROL DB_DEPTH_CONTROL;
union PA_SC_SCREEN_SCISSOR_BR {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_SCREEN_SCISSOR_BR PA_SC_SCREEN_SCISSOR_BR;
union PA_SC_WINDOW_SCISSOR_TL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_WINDOW_SCISSOR_TL PA_SC_WINDOW_SCISSOR_TL;
union PA_SC_WINDOW_SCISSOR_BR {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_WINDOW_SCISSOR_BR PA_SC_WINDOW_SCISSOR_BR;
union PA_SC_GENERIC_SCISSOR_TL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_GENERIC_SCISSOR_TL PA_SC_GENERIC_SCISSOR_TL;
union PA_SC_GENERIC_SCISSOR_BR {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_GENERIC_SCISSOR_BR PA_SC_GENERIC_SCISSOR_BR;
  void * /* unparsed '1' */[16(GFX10_PaVPortScissorRegsRec=""{?="PA_SC_VPORT_SCISSOR_TL"(PA_SC_VPORT_SCISSOR_0_TL="bits"{?="TL_X"b15""b1"TL_Y"b15"WINDOW_OFFSET_DISABLE"b1}"bitfields"{?="TL_X"b15""b1"TL_Y"b15"WINDOW_OFFSET_DISABLE"b1}"u32All"I"i32All"i"f32All"f)"PA_SC_VPORT_SCISSOR_BR"(PA_SC_VPORT_SCISSOR_0_BR="bits"{?="BR_X"b15""b1"BR_Y"b15""b1}"bitfields"{?="BR_X"b15""b1"BR_Y"b15""b1}"u32All"I"i32All"i"f32All"f)}"u32All"[2I])] PaVPortScissorRegs;
  void * /* unparsed '1' */[16(GFX10_PaVPortZMinMaxRegsRec=""{?="PA_SC_VPORT_ZMIN"(PA_SC_VPORT_ZMIN_0="bits"{?="VPORT_ZMIN"b32}"bitfields"{?="VPORT_ZMIN"b32}"u32All"I"i32All"i"f32All"f)"PA_SC_VPORT_ZMAX"(PA_SC_VPORT_ZMAX_0="bits"{?="VPORT_ZMAX"b32}"bitfields"{?="VPORT_ZMAX"b32}"u32All"I"i32All"i"f32All"f)}"u32All"[2I])] PaVPortZMinMaxRegs;
  void * /* unparsed '1' */[16(GFX10_PaVPortScaleOffsetRegsVPortScaleOffsetRegsRec=""{?="PA_CL_VPORT_XSCALE"(PA_CL_VPORT_XSCALE="bits"{?="VPORT_XSCALE"b32}"bitfields"{?="VPORT_XSCALE"b32}"u32All"I"i32All"i"f32All"f)"PA_CL_VPORT_XOFFSET"(PA_CL_VPORT_XOFFSET="bits"{?="VPORT_XOFFSET"b32}"bitfields"{?="VPORT_XOFFSET"b32}"u32All"I"i32All"i"f32All"f)"PA_CL_VPORT_YSCALE"(PA_CL_VPORT_YSCALE="bits"{?="VPORT_YSCALE"b32}"bitfields"{?="VPORT_YSCALE"b32}"u32All"I"i32All"i"f32All"f)"PA_CL_VPORT_YOFFSET"(PA_CL_VPORT_YOFFSET="bits"{?="VPORT_YOFFSET"b32}"bitfields"{?="VPORT_YOFFSET"b32}"u32All"I"i32All"i"f32All"f)"PA_CL_VPORT_ZSCALE"(PA_CL_VPORT_ZSCALE="bits"{?="VPORT_ZSCALE"b32}"bitfields"{?="VPORT_ZSCALE"b32}"u32All"I"i32All"i"f32All"f)"PA_CL_VPORT_ZOFFSET"(PA_CL_VPORT_ZOFFSET="bits"{?="VPORT_ZOFFSET"b32}"bitfields"{?="VPORT_ZOFFSET"b32}"u32All"I"i32All"i"f32All"f)}"u32All"[6I])] PaVPortScaleOffsetRegs;
union PA_CL_CLIP_CNTL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_CL_CLIP_CNTL PA_CL_CLIP_CNTL;
union PA_SU_SC_MODE_CNTL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SU_SC_MODE_CNTL PA_SU_SC_MODE_CNTL;
union PA_CL_VRS_CNTL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_CL_VRS_CNTL PA_CL_VRS_CNTL__GFX10_3;
union PA_SU_LINE_CNTL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SU_LINE_CNTL PA_SU_LINE_CNTL;
union PA_SC_MODE_CNTL_0 {
  struct ? bits;
  struct ? bitfields;
  struct ? gfx10_1;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_MODE_CNTL_0 PA_SC_MODE_CNTL_0;
union PA_SU_POLY_OFFSET_DB_FMT_CNTL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SU_POLY_OFFSET_DB_FMT_CNTL PA_SU_POLY_OFFSET_DB_FMT_CNTL;
union PA_SU_POLY_OFFSET_CLAMP {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SU_POLY_OFFSET_CLAMP PA_SU_POLY_OFFSET_CLAMP;
union PA_SU_POLY_OFFSET_FRONT_SCALE {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SU_POLY_OFFSET_FRONT_SCALE PA_SU_POLY_OFFSET_FRONT_SCALE;
union PA_SU_POLY_OFFSET_FRONT_OFFSET {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SU_POLY_OFFSET_FRONT_OFFSET PA_SU_POLY_OFFSET_FRONT_OFFSET;
union PA_SU_POLY_OFFSET_BACK_SCALE {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SU_POLY_OFFSET_BACK_SCALE PA_SU_POLY_OFFSET_BACK_SCALE;
union PA_SU_POLY_OFFSET_BACK_OFFSET {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SU_POLY_OFFSET_BACK_OFFSET PA_SU_POLY_OFFSET_BACK_OFFSET;
union PA_CL_GB_VERT_CLIP_ADJ {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_CL_GB_VERT_CLIP_ADJ PA_CL_GB_VERT_CLIP_ADJ;
union PA_CL_GB_VERT_DISC_ADJ {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_CL_GB_VERT_DISC_ADJ PA_CL_GB_VERT_DISC_ADJ;
union PA_CL_GB_HORZ_CLIP_ADJ {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_CL_GB_HORZ_CLIP_ADJ PA_CL_GB_HORZ_CLIP_ADJ;
union PA_CL_GB_HORZ_DISC_ADJ {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_CL_GB_HORZ_DISC_ADJ PA_CL_GB_HORZ_DISC_ADJ;
  void * /* unparsed '4' */[4(PA_SC_AA_SAMPLE_LOCS_PIXEL_X0Y0_0="bits"{?="S0_X"b4"S0_Y"b4"S1_X"b4"S1_Y"b4"S2_X"b4"S2_Y"b4"S3_X"b4"S3_Y"b4}"bitfields"{?="S0_X"b4"S0_Y"b4"S1_X"b4"S1_Y"b4"S2_X"b4"S2_Y"b4"S3_X"b4"S3_Y"b4}"u32All"I"i32All"i"f32All"f)] PA_SC_AA_SAMPLE_LOCS_PIXEL_X0Y0;
  void * /* unparsed '4' */[4(PA_SC_AA_SAMPLE_LOCS_PIXEL_X1Y0_0="bits"{?="S0_X"b4"S0_Y"b4"S1_X"b4"S1_Y"b4"S2_X"b4"S2_Y"b4"S3_X"b4"S3_Y"b4}"bitfields"{?="S0_X"b4"S0_Y"b4"S1_X"b4"S1_Y"b4"S2_X"b4"S2_Y"b4"S3_X"b4"S3_Y"b4}"u32All"I"i32All"i"f32All"f)] PA_SC_AA_SAMPLE_LOCS_PIXEL_X1Y0;
  void * /* unparsed '4' */[4(PA_SC_AA_SAMPLE_LOCS_PIXEL_X0Y1_0="bits"{?="S0_X"b4"S0_Y"b4"S1_X"b4"S1_Y"b4"S2_X"b4"S2_Y"b4"S3_X"b4"S3_Y"b4}"bitfields"{?="S0_X"b4"S0_Y"b4"S1_X"b4"S1_Y"b4"S2_X"b4"S2_Y"b4"S3_X"b4"S3_Y"b4}"u32All"I"i32All"i"f32All"f)] PA_SC_AA_SAMPLE_LOCS_PIXEL_X0Y1;
  void * /* unparsed '4' */[4(PA_SC_AA_SAMPLE_LOCS_PIXEL_X1Y1_0="bits"{?="S0_X"b4"S0_Y"b4"S1_X"b4"S1_Y"b4"S2_X"b4"S2_Y"b4"S3_X"b4"S3_Y"b4}"bitfields"{?="S0_X"b4"S0_Y"b4"S1_X"b4"S1_Y"b4"S2_X"b4"S2_Y"b4"S3_X"b4"S3_Y"b4}"u32All"I"i32All"i"f32All"f)] PA_SC_AA_SAMPLE_LOCS_PIXEL_X1Y1;
union PA_SC_BINNER_CNTL_0 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_BINNER_CNTL_0 PA_SC_BINNER_CNTL_0;
union PA_SC_BINNER_CNTL_1 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_BINNER_CNTL_1 PA_SC_BINNER_CNTL_1;
  union PA_STEREO_CNTL PA_STEREO_CNTL;
union SPI_BARYC_SSAA_CNTL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_BARYC_SSAA_CNTL SPI_BARYC_SSAA_CNTL__GFX10_3;
union VGT_REUSE_OFF {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union VGT_REUSE_OFF VGT_REUSE_OFF;
  void * /* unparsed '8' */[8(GFX10_HwCBRegsRec=""{?="CB_COLOR_BASE"(CB_COLOR0_BASE="bits"{?="BASE_256B"b32}"bitfields"{?="BASE_256B"b32}"u32All"I"i32All"i"f32All"f)"CB_COLOR_PITCH"(CB_COLOR0_PITCH="bits"{?="TILE_MAX"b11""b9"FMASK_TILE_MAX"b11""b1}"bitfields"{?="TILE_MAX"b11""b9"FMASK_TILE_MAX"b11""b1}"u32All"I"i32All"i"f32All"f)"CB_COLOR_SLICE"(CB_COLOR0_SLICE="bits"{?="TILE_MAX"b22""b10}"bitfields"{?="TILE_MAX"b22""b10}"u32All"I"i32All"i"f32All"f)"CB_COLOR_VIEW"(CB_COLOR0_VIEW="bits"{?="SLICE_START"b13"SLICE_MAX"b13"MIP_LEVEL"b4""b2}"bitfields"{?="SLICE_START"b13"SLICE_MAX"b13"MIP_LEVEL"b4""b2}"u32All"I"i32All"i"f32All"f)"CB_COLOR_INFO"(CB_COLOR0_INFO="bits"{?="ENDIAN"b2"FORMAT"b5"LINEAR_GENERAL"b1"NUMBER_TYPE"b3"COMP_SWAP"b2"FAST_CLEAR"b1"COMPRESSION"b1"BLEND_CLAMP"b1"BLEND_BYPASS"b1"SIMPLE_FLOAT"b1"ROUND_MODE"b1"CMASK_IS_LINEAR"b1"BLEND_OPT_DONT_RD_DST"b3"BLEND_OPT_DISCARD_PIXEL"b3"FMASK_COMPRESSION_DISABLE"b1"FMASK_COMPRESS_1FRAG_ONLY"b1"DCC_ENABLE"b1"CMASK_ADDR_TYPE"b2""b1}"bitfields"{?="ENDIAN"b2"FORMAT"b5"LINEAR_GENERAL"b1"NUMBER_TYPE"b3"COMP_SWAP"b2"FAST_CLEAR"b1"COMPRESSION"b1"BLEND_CLAMP"b1"BLEND_BYPASS"b1"SIMPLE_FLOAT"b1"ROUND_MODE"b1"CMASK_IS_LINEAR"b1"BLEND_OPT_DONT_RD_DST"b3"BLEND_OPT_DISCARD_PIXEL"b3"FMASK_COMPRESSION_DISABLE"b1"FMASK_COMPRESS_1FRAG_ONLY"b1"DCC_ENABLE"b1"CMASK_ADDR_TYPE"b2""b1}"gfx10_1"{?=""b31"ALT_TILE_MODE"b1}"gfx10_3"{?=""b31"NBC_TILING"b1}"u32All"I"i32All"i"f32All"f)"CB_COLOR_ATTRIB"(CB_COLOR0_ATTRIB="bits"{?="TILE_MODE_INDEX"b5"FMASK_TILE_MODE_INDEX"b5"FMASK_BANK_HEIGHT"b2"NUM_SAMPLES"b3"NUM_FRAGMENTS"b2"FORCE_DST_ALPHA_1"b1"DISABLE_FMASK_NOFETCH_OPT"b1"LIMIT_COLOR_FETCH_TO_256B_MAX"b1""b12}"bitfields"{?="TILE_MODE_INDEX"b5"FMASK_TILE_MODE_INDEX"b5"FMASK_BANK_HEIGHT"b2"NUM_SAMPLES"b3"NUM_FRAGMENTS"b2"FORCE_DST_ALPHA_1"b1"DISABLE_FMASK_NOFETCH_OPT"b1"LIMIT_COLOR_FETCH_TO_256B_MAX"b1""b12}"u32All"I"i32All"i"f32All"f)"CB_COLOR_DCC_CONTROL"(CB_COLOR0_DCC_CONTROL="bits"{?="OVERWRITE_COMBINER_DISABLE"b1"KEY_CLEAR_ENABLE"b1"MAX_UNCOMPRESSED_BLOCK_SIZE"b2"MIN_COMPRESSED_BLOCK_SIZE"b1"MAX_COMPRESSED_BLOCK_SIZE"b2"COLOR_TRANSFORM"b2"INDEPENDENT_64B_BLOCKS"b1"LOSSY_RGB_PRECISION"b4"LOSSY_ALPHA_PRECISION"b4"DISABLE_CONSTANT_ENCODE_REG"b1"ENABLE_CONSTANT_ENCODE_REG_WRITE"b1"INDEPENDENT_128B_BLOCKS"b1""b11}"bitfields"{?="OVERWRITE_COMBINER_DISABLE"b1"KEY_CLEAR_ENABLE"b1"MAX_UNCOMPRESSED_BLOCK_SIZE"b2"MIN_COMPRESSED_BLOCK_SIZE"b1"MAX_COMPRESSED_BLOCK_SIZE"b2"COLOR_TRANSFORM"b2"INDEPENDENT_64B_BLOCKS"b1"LOSSY_RGB_PRECISION"b4"LOSSY_ALPHA_PRECISION"b4"DISABLE_CONSTANT_ENCODE_REG"b1"ENABLE_CONSTANT_ENCODE_REG_WRITE"b1"INDEPENDENT_128B_BLOCKS"b1""b11}"gfx10_3"{?=""b21"SKIP_LOW_COMP_RATIO"b1"DCC_COMPRESS_DISABLE"b1""b9}"u32All"I"i32All"i"f32All"f)"CB_COLOR_CMASK"(CB_COLOR0_CMASK="bits"{?="BASE_256B"b32}"bitfields"{?="BASE_256B"b32}"u32All"I"i32All"i"f32All"f)"CB_COLOR_CMASK_SLICE"(CB_COLOR0_CMASK_SLICE="bits"{?="TILE_MAX"b14""b18}"bitfields"{?="TILE_MAX"b14""b18}"u32All"I"i32All"i"f32All"f)"CB_COLOR_FMASK"(CB_COLOR0_FMASK="bits"{?="BASE_256B"b32}"bitfields"{?="BASE_256B"b32}"u32All"I"i32All"i"f32All"f)"CB_COLOR_FMASK_SLICE"(CB_COLOR0_FMASK_SLICE="bits"{?="TILE_MAX"b22""b10}"bitfields"{?="TILE_MAX"b22""b10}"u32All"I"i32All"i"f32All"f)"CB_COLOR_CLEAR_WORD0"(CB_COLOR0_CLEAR_WORD0="bits"{?="CLEAR_WORD0"b32}"bitfields"{?="CLEAR_WORD0"b32}"u32All"I"i32All"i"f32All"f)"CB_COLOR_CLEAR_WORD1"(CB_COLOR0_CLEAR_WORD1="bits"{?="CLEAR_WORD1"b32}"bitfields"{?="CLEAR_WORD1"b32}"u32All"I"i32All"i"f32All"f)"CB_COLOR_DCC_BASE"(CB_COLOR0_DCC_BASE="bits"{?="BASE_256B"b32}"bitfields"{?="BASE_256B"b32}"u32All"I"i32All"i"f32All"f)"CB_COLOR_BASE_EXT"(CB_COLOR0_BASE_EXT="bits"{?="BASE_256B"b8""b24}"bitfields"{?="BASE_256B"b8""b24}"u32All"I"i32All"i"f32All"f)"CB_COLOR_CMASK_BASE_EXT"(CB_COLOR0_CMASK_BASE_EXT="bits"{?="BASE_256B"b8""b24}"bitfields"{?="BASE_256B"b8""b24}"u32All"I"i32All"i"f32All"f)"CB_COLOR_FMASK_BASE_EXT"(CB_COLOR0_FMASK_BASE_EXT="bits"{?="BASE_256B"b8""b24}"bitfields"{?="BASE_256B"b8""b24}"u32All"I"i32All"i"f32All"f)"CB_COLOR_DCC_BASE_EXT"(CB_COLOR0_DCC_BASE_EXT="bits"{?="BASE_256B"b8""b24}"bitfields"{?="BASE_256B"b8""b24}"u32All"I"i32All"i"f32All"f)"CB_COLOR_ATTRIB2"(CB_COLOR0_ATTRIB2="bits"{?="MIP0_HEIGHT"b14"MIP0_WIDTH"b14"MAX_MIP"b4}"bitfields"{?="MIP0_HEIGHT"b14"MIP0_WIDTH"b14"MAX_MIP"b4}"u32All"I"i32All"i"f32All"f)"CB_COLOR_ATTRIB3"(CB_COLOR0_ATTRIB3="bits"{?="MIP0_DEPTH"b13"META_LINEAR"b1"COLOR_SW_MODE"b5"FMASK_SW_MODE"b5"RESOURCE_TYPE"b2"CMASK_PIPE_ALIGNED"b1"RESOURCE_LEVEL"b3"DCC_PIPE_ALIGNED"b1""b1}"bitfields"{?="MIP0_DEPTH"b13"META_LINEAR"b1"COLOR_SW_MODE"b5"FMASK_SW_MODE"b5"RESOURCE_TYPE"b2"CMASK_PIPE_ALIGNED"b1"RESOURCE_LEVEL"b3"DCC_PIPE_ALIGNED"b1""b1}"gfx10_3"{?=""b31"VRS_RATE_HINT_ENABLE"b1}"u32All"I"i32All"i"f32All"f)}"u32All"[20I])] hwCBRegs;
  union GFX10_HwDBRegsRec hwDBRegs;
  struct GFX10_FsrCtxRegs fsrCtxRegs;
};

  struct GFX10_RenderEncoderHwCtxRegsRec renderEncoderHwCtxRegs;
struct GFX10_RenderEncoderHwUCfgRegsRec {
  union GE_MULTI_PRIM_IB_RESET_EN GE_MULTI_PRIM_IB_RESET_EN;
  union GE_STEREO_CNTL GE_STEREO_CNTL;
  union GE_VRS_RATE GE_VRS_RATE__GFX10_3;
union VGT_TF_RING_SIZE {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union VGT_TF_RING_SIZE VGT_TF_RING_SIZE;
union VGT_HS_OFFCHIP_PARAM {
  struct ? gfx10_1;
  struct ? gfx10_3;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union VGT_HS_OFFCHIP_PARAM VGT_HS_OFFCHIP_PARAM;
union VGT_TF_MEMORY_BASE {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union VGT_TF_MEMORY_BASE VGT_TF_MEMORY_BASE;
union VGT_TF_MEMORY_BASE_HI {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union VGT_TF_MEMORY_BASE_HI VGT_TF_MEMORY_BASE_HI;
  struct GFX10_FsrUCfgRegsRec fsrUCfgRegs;
};

  struct GFX10_RenderEncoderHwUCfgRegsRec renderEncoderHwUCfgRegs;
struct GFX10_RenderPipelineHwCtxRegsRec {
  union CB_TARGET_MASK CB_TARGET_MASK;
  union CB_SHADER_MASK CB_SHADER_MASK;
  void * /* unparsed '8' */[8(CB_BLEND0_CONTROL="bits"{?="COLOR_SRCBLEND"b5"COLOR_COMB_FCN"b3"COLOR_DESTBLEND"b5""b3"ALPHA_SRCBLEND"b5"ALPHA_COMB_FCN"b3"ALPHA_DESTBLEND"b5"SEPARATE_ALPHA_BLEND"b1"ENABLE"b1"DISABLE_ROP3"b1}"bitfields"{?="COLOR_SRCBLEND"b5"COLOR_COMB_FCN"b3"COLOR_DESTBLEND"b5""b3"ALPHA_SRCBLEND"b5"ALPHA_COMB_FCN"b3"ALPHA_DESTBLEND"b5"SEPARATE_ALPHA_BLEND"b1"ENABLE"b1"DISABLE_ROP3"b1}"u32All"I"i32All"i"f32All"f)] CB_BLEND_CONTROL_MRT;
  union CB_COLOR_CONTROL CB_COLOR_CONTROL;
  union DB_RENDER_OVERRIDE DB_RENDER_OVERRIDE;
  union DB_RENDER_OVERRIDE2 DB_RENDER_OVERRIDE2;
  union DB_EQAA DB_EQAA;
  union DB_SHADER_CONTROL DB_SHADER_CONTROL;
  union DB_ALPHA_TO_MASK DB_ALPHA_TO_MASK;
  union GE_MAX_OUTPUT_PER_SUBGROUP GE_MAX_OUTPUT_PER_SUBGROUP;
union PA_CL_VS_OUT_CNTL {
  struct ? bits;
  struct ? bitfields;
  struct ? gfx10_1;
  struct ? gfx10_3;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_CL_VS_OUT_CNTL PA_CL_VS_OUT_CNTL;
union PA_SC_MODE_CNTL_1 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_MODE_CNTL_1 PA_SC_MODE_CNTL_1;
union PA_SC_AA_CONFIG {
  struct ? bits;
  struct ? bitfields;
  struct ? gfx10_3;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_AA_CONFIG PA_SC_AA_CONFIG;
union PA_SC_AA_MASK_X0Y0_X1Y0 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_AA_MASK_X0Y0_X1Y0 PA_SC_AA_MASK_X0Y0_X1Y0;
union PA_SC_AA_MASK_X0Y1_X1Y1 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_AA_MASK_X0Y1_X1Y1 PA_SC_AA_MASK_X0Y1_X1Y1;
union PA_SC_SHADER_CONTROL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union PA_SC_SHADER_CONTROL PA_SC_SHADER_CONTROL;
  void * /* unparsed '3' */[32(SPI_PS_INPUT_CNTL_0="bits"{?="OFFSET"b6""b2"DEFAULT_VAL"b2"FLAT_SHADE"b1""b2"CYL_WRAP"b4"PT_SPRITE_TEX"b1"DUP"b1"FP16_INTERP_MODE"b1"USE_DEFAULT_ATTR1"b1"DEFAULT_VAL_ATTR1"b2"PT_SPRITE_TEX_ATTR1"b1"ATTR0_VALID"b1"ATTR1_VALID"b1""b6}"bitfields"{?="OFFSET"b6""b2"DEFAULT_VAL"b2"FLAT_SHADE"b1""b2"CYL_WRAP"b4"PT_SPRITE_TEX"b1"DUP"b1"FP16_INTERP_MODE"b1"USE_DEFAULT_ATTR1"b1"DEFAULT_VAL_ATTR1"b2"PT_SPRITE_TEX_ATTR1"b1"ATTR0_VALID"b1"ATTR1_VALID"b1""b6}"gfx10_3"{?=""b11"ROTATE_PC_PTR"b1""b20}"u32All"I"i32All"i"f32All"f)] SPI_PS_INPUT_CNTL;
union SPI_VS_OUT_CONFIG {
  struct ? bits;
  struct ? bitfields;
  struct ? gfx10_3;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_VS_OUT_CONFIG SPI_VS_OUT_CONFIG;
union SPI_PS_INPUT_ENA {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_PS_INPUT_ENA SPI_PS_INPUT_ENA;
union SPI_PS_INPUT_ADDR {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_PS_INPUT_ADDR SPI_PS_INPUT_ADDR;
union SPI_INTERP_CONTROL_0 {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_INTERP_CONTROL_0 SPI_INTERP_CONTROL_0;
union SPI_PS_IN_CONTROL {
  struct ? bits;
  struct ? bitfields;
  struct ? gfx10_3;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_PS_IN_CONTROL SPI_PS_IN_CONTROL;
union SPI_BARYC_CNTL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_BARYC_CNTL SPI_BARYC_CNTL;
union SPI_TMPRING_SIZE {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_TMPRING_SIZE SPI_TMPRING_SIZE;
union SPI_SHADER_IDX_FORMAT {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_SHADER_IDX_FORMAT SPI_SHADER_IDX_FORMAT;
union SPI_SHADER_POS_FORMAT {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_SHADER_POS_FORMAT SPI_SHADER_POS_FORMAT;
union SPI_SHADER_Z_FORMAT {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_SHADER_Z_FORMAT SPI_SHADER_Z_FORMAT;
union SPI_SHADER_COL_FORMAT {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_SHADER_COL_FORMAT SPI_SHADER_COL_FORMAT;
union SX_PS_DOWNCONVERT {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SX_PS_DOWNCONVERT SX_PS_DOWNCONVERT;
union SX_BLEND_OPT_EPSILON {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SX_BLEND_OPT_EPSILON SX_BLEND_OPT_EPSILON;
union SX_BLEND_OPT_CONTROL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SX_BLEND_OPT_CONTROL SX_BLEND_OPT_CONTROL;
  void * /* unparsed '8' */[8(SX_MRT0_BLEND_OPT="bits"{?="COLOR_SRC_OPT"b3""b1"COLOR_DST_OPT"b3""b1"COLOR_COMB_FCN"b3""b5"ALPHA_SRC_OPT"b3""b1"ALPHA_DST_OPT"b3""b1"ALPHA_COMB_FCN"b3""b5}"bitfields"{?="COLOR_SRC_OPT"b3""b1"COLOR_DST_OPT"b3""b1"COLOR_COMB_FCN"b3""b5"ALPHA_SRC_OPT"b3""b1"ALPHA_DST_OPT"b3""b1"ALPHA_COMB_FCN"b3""b5}"u32All"I"i32All"i"f32All"f)] SX_MRT_BLEND_OPT;
union VGT_HOS_MAX_TESS_LEVEL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union VGT_HOS_MAX_TESS_LEVEL VGT_HOS_MAX_TESS_LEVEL;
union VGT_HOS_MIN_TESS_LEVEL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union VGT_HOS_MIN_TESS_LEVEL VGT_HOS_MIN_TESS_LEVEL;
union VGT_GS_MODE {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union VGT_GS_MODE VGT_GS_MODE;
union VGT_GS_ONCHIP_CNTL {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union VGT_GS_ONCHIP_CNTL VGT_GS_ONCHIP_CNTL;
union VGT_GS_OUT_PRIM_TYPE {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union VGT_GS_OUT_PRIM_TYPE VGT_GS_OUT_PRIM_TYPE;
union VGT_PRIMITIVEID_EN {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union VGT_PRIMITIVEID_EN VGT_PRIMITIVEID_EN;
union VGT_ESGS_RING_ITEMSIZE {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union VGT_ESGS_RING_ITEMSIZE VGT_ESGS_RING_ITEMSIZE;
union VGT_SHADER_STAGES_EN {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union VGT_SHADER_STAGES_EN VGT_SHADER_STAGES_EN;
union VGT_LS_HS_CONFIG {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union VGT_LS_HS_CONFIG VGT_LS_HS_CONFIG;
union VGT_TF_PARAM {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union VGT_TF_PARAM VGT_TF_PARAM;
};

  struct GFX10_RenderPipelineHwCtxRegsRec currRenderPipelineHwCtxRegs;
struct GFX10_RenderPipelineHwShRegsRec {
union SPI_SHADER_PGM_RSRC3_VS {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_SHADER_PGM_RSRC3_VS SPI_SHADER_PGM_RSRC3_VS;
union SPI_SHADER_LATE_ALLOC_VS {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_SHADER_LATE_ALLOC_VS SPI_SHADER_LATE_ALLOC_VS;
union SPI_SHADER_PGM_LO_VS {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_SHADER_PGM_LO_VS SPI_SHADER_PGM_LO_VS;
union SPI_SHADER_PGM_HI_VS {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_SHADER_PGM_HI_VS SPI_SHADER_PGM_HI_VS;
union SPI_SHADER_PGM_RSRC1_VS {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_SHADER_PGM_RSRC1_VS SPI_SHADER_PGM_RSRC1_VS;
union SPI_SHADER_PGM_RSRC2_VS {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_SHADER_PGM_RSRC2_VS SPI_SHADER_PGM_RSRC2_VS;
union SPI_SHADER_PGM_LO_ES {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_SHADER_PGM_LO_ES SPI_SHADER_PGM_LO_ES;
union SPI_SHADER_PGM_HI_ES {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_SHADER_PGM_HI_ES SPI_SHADER_PGM_HI_ES;
union SPI_SHADER_PGM_RSRC1_GS {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_SHADER_PGM_RSRC1_GS SPI_SHADER_PGM_RSRC1_GS;
union SPI_SHADER_PGM_RSRC2_GS {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_SHADER_PGM_RSRC2_GS SPI_SHADER_PGM_RSRC2_GS;
union SPI_SHADER_PGM_LO_PS {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_SHADER_PGM_LO_PS SPI_SHADER_PGM_LO_PS;
union SPI_SHADER_PGM_HI_PS {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_SHADER_PGM_HI_PS SPI_SHADER_PGM_HI_PS;
union SPI_SHADER_PGM_RSRC1_PS {
  struct ? bits;
  struct ? bitfields;
  struct ? gfx10_3;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_SHADER_PGM_RSRC1_PS SPI_SHADER_PGM_RSRC1_PS;
union SPI_SHADER_PGM_RSRC2_PS {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_SHADER_PGM_RSRC2_PS SPI_SHADER_PGM_RSRC2_PS;
union SPI_SHADER_PGM_LO_LS {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_SHADER_PGM_LO_LS SPI_SHADER_PGM_LO_LS;
union SPI_SHADER_PGM_HI_LS {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_SHADER_PGM_HI_LS SPI_SHADER_PGM_HI_LS;
union SPI_SHADER_PGM_LO_HS {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_SHADER_PGM_LO_HS SPI_SHADER_PGM_LO_HS;
union SPI_SHADER_PGM_HI_HS {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_SHADER_PGM_HI_HS SPI_SHADER_PGM_HI_HS;
union SPI_SHADER_PGM_RSRC1_HS {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_SHADER_PGM_RSRC1_HS SPI_SHADER_PGM_RSRC1_HS;
union SPI_SHADER_PGM_RSRC2_HS {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

  union SPI_SHADER_PGM_RSRC2_HS SPI_SHADER_PGM_RSRC2_HS;
};

  struct GFX10_RenderPipelineHwShRegsRec currRenderPipelineHwShRegs;
  struct ? loadStoreInfo;
  struct ? hwZPassInfo;
  struct ? currHwDrawSeqRegs;
  GFX10_DrawDispatchTableRec * * drawDispatchTable;
struct GFX10_TessConstsRec {
  float scaleFactor;
  unsigned int instanceStride;
};

  struct GFX10_TessConstsRec tessConsts;
  struct GFX10_PrimShaderConstBufferRec primShaderConsts;
  GFX10_MtlStatistics * * statsMgr;
  AMD_MtlThreadTrace * * pThreadTrace;
  AMD_MtlSPMTrace * * pSpmTrace;
  GFX10_MtlRenderPipelineState * gfx10MtlPipelineState;
  unsigned int currPsoRegsId;
  unsigned int lastBaseVertex;
  unsigned int lastBaseInstance;
  struct ? currPartialCtxRegKey;
  union GE_CNTL curGE_CNTL;
  unsigned int icbPsoStamp;
  unsigned char lastDrawBaseStage;
  unsigned char currDrawBaseStage;
  unsigned long long hwIndexBufGpuAddr;
  unsigned char vgtReuseOffPrimTypes;
  unsigned int currPrimShaderCullEnableReg;
  unsigned int primShaderCullFunctionsEnableRegValue;
  MTLIOAccelResource * shaderRsrc;
  MTLIOAccelResource * tempBufRsrc;
  MTLIOAccelResource * cmdBufRsrc;
  unsigned long long shaderOffset;
  unsigned long long tempOffset;
  unsigned long long cmdBufOffset;
  void * /* unparsed '2' */[2{?="viewportArrayIndexOffset"I"renderTargetArrayIndexOffset"I}] ampViewMappings;
  union ?;
  GFX10_MtlRasterizationRateMap * rateMap;
  unsigned int hasDepthAttachment : 1;
  unsigned int hasStencilAttachment : 1;
  unsigned int depthWasWrittenTo : 1;
  unsigned int maxInterpolantsUsed : 6;
  unsigned int shaderWritesToRsrc : 1;
  unsigned int forceDstAlphaToOne : 1;
  unsigned int currMtlIndexType : 3;
  unsigned int renderTargetsExpanded : 1;
  unsigned int preRenderPassSurfSyncRequired : 1;
  unsigned int shaderWritesHappened : 1;
  unsigned int usingCustomSamplePositions : 1;
  unsigned int primShaderActive : 1;
  unsigned int primShaderDynamicCullEn : 1;
  unsigned int currPsoUseIndirectCmdBuffer : 1;
  unsigned int usingViewportArrayIndex : 1;
  unsigned int amplificationCount : 2;
  unsigned int drawLoopInit : 1;
  unsigned int vportScissorEnable : 1;
  unsigned int childEncoder : 1;
  unsigned int counterSampling : 3;
  unsigned int reserved : 2;
  union ? dirtyFlags;
  unsigned int renderTargetWidth;
  unsigned int renderTargetHeight;
  CtoBinSize * * colorBinSizeTable;
  CtoBinSize * * depthBinSizeTable;
  unsigned int numColorBinEntries;
  unsigned int numDepthBinEntries;
  unsigned long long cmdBufGlblTraceObjID;
  __IOAccelDevice * * amdMtlDeviceRef;
  void * /* unparsed '8' */[8S] renderTargetsId;
  unsigned int rtWithDCCThatMightNeedExpandMask;
  void * * apiLayerData;
  GFX10_RsrcMgrRec * * objectShaderRsrcMgr;
  GFX10_RsrcMgrRec * * meshShaderRsrcMgr;
  GFX10_RsrcMgrRec * * dispatchRsrcMgr;
  GFX10_RsrcMgrRec * * currStageRsrcMgr;
  ? * * meshEmuHeader;
  void * /* unparsed '3' */[32I] dynamicObjectThreadgroupMemoryLength;
  void * /* unparsed '3' */[32I] dynamicMeshThreadgroupMemoryLength;
  GFXAAMD_MtlBuffer * meshIntermediateBuffer;
};

// GFX10_RenderPipelineStateMembersRec: from -[GFX10_MtlRenderPipelineState m_members] (offset 152, size 1336)
struct GFX10_RenderPipelineStateMembersRec {
  AMD_DeviceSettings * * deviceSettings;
  struct GFX10_RenderPipelineHwCtxRegsRec renderPipelineHwCtxRegs;
  struct GFX10_RenderPipelineHwShRegsRec renderPipelineHwShRegs;
  union GFX10_HwVertexBufRsrcDescRec tfBufDesc;
  union GFX10_HwVertexBufRsrcDescRec tfOffChipLdsBufDesc;
  union GFX10_HwVertexBufRsrcDescRec hwScratchBufferSrd;
  struct AMDPPMemBlockRec psoMemBuf;
  MTLIOAccelResource * hwScratchBuffer;
  void * /* unparsed '3' */[3@"MTLIOAccelResource"] hwGfxShaderBuffers;
  <MTLFunction> * fragmentFunction;
  unsigned long long rsrcIndex;
  unsigned int ctxRegsId;
  unsigned long long cmdBufGpuAddr;
  unsigned int cmdBufDwords;
  void * /* unparsed '3' */[3{?="gpuAddr"Q"byteCount"I}] shaderPrefetchState;
  GFX10_RsrcMgrConstStateRec * * constState;
  void * /* unparsed '3' */[3{?="validMask"I"regs"[32I]}] constUserDataRegs;
  void * /* unparsed '1' */[10I] dirtyResources;
  void * /* unparsed '1' */[10I] readTextures;
  union GE_CNTL GE_CNTL;
  unsigned char vgtReuseOffPrimTypes;
  struct ? partialCtxRegKey;
  bool passISAHashToMTLStats;
  void * /* unparsed '1' */[16C] isaMD5HashVS;
  void * /* unparsed '1' */[16C] isaMD5HashPS;
  void * /* unparsed '1' */[16C] isaMD5HashHS;
  void * /* unparsed '1' */[16C] isaMD5HashLS;
  void * /* unparsed '3' */[32c] ilFunctionNameVS;
  void * /* unparsed '3' */[32c] ilFunctionNamePS;
  AMD_MtlRgpPipeline * * traceData;
  GFX10_GfxMtlFunctionVariant * vertexVariant;
  GFX10_GfxMtlFunctionVariant * fragmentVariant;
  struct vector<GFXAAMD_MTLLibrary *, std::allocator<GFXAAMD_MTLLibrary *>> libs;
  unsigned long long psoAllocatedSize;
  unsigned int rasterizationEnabled : 1;
  unsigned int hasFragmentShader : 1;
  unsigned int msaaEnabled : 1;
  unsigned int sampleRate : 3;
  unsigned int numPsInputs : 8;
  unsigned int colorIsFlat : 1;
  unsigned int alphaToOneEnabled : 1;
  unsigned int outputsPrimitiveID : 1;
  unsigned int usesSampleCount : 1;
  unsigned int usesSamplePos : 1;
  unsigned int shaderWritesToRsrc : 1;
  unsigned int useIndirectCmdBuffer : 1;
  unsigned int usesTessStages : 1;
  unsigned int ilTessPatchType : 1;
  unsigned int tessCPIndexType : 2;
  unsigned int primShaderActive : 1;
  unsigned int primShaderDynamicCullEn : 1;
  unsigned int maxVertexAmplificationCount : 2;
  unsigned int vsUsesDrawLoop : 1;
  unsigned int psUsesDrawLoop : 1;
  unsigned int isRsrcIndexReserved : 1;
  unsigned int usesRaytracing : 1;
  unsigned int unused : 31;
  unsigned int maxPipelineChildren;
};

struct GFX10_RsrcMgrConstStateRec {
};

struct GFX10_RsrcMgrRec {
};

struct GFXAAMD_MtlStatistics {
};

struct IOAccelResourceList {
};

struct MTLIOAccelCommandBufferResourceInfo {
};

struct MTLIOAccelCommandBufferStorage {
};

union SQ_BUF_RSRC_WORD0 {
  struct ? bitfields;
  struct ? bits;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union SQ_BUF_RSRC_WORD1 {
  struct ? bitfields;
  struct ? bits;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union SQ_BUF_RSRC_WORD2 {
  struct ? bitfields;
  struct ? bits;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union SQ_BUF_RSRC_WORD3 {
  struct ? bitfields;
  struct ? bits;
  struct ? gfx10_3;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union VGT_DRAW_INITIATOR {
  struct ? bits;
  struct ? bitfields;
  struct ? gfx10_1;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union VGT_INDEX_TYPE {
  struct ? bits;
  struct ? bitfields;
  struct ? gfx10_3;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union VGT_NUM_INDICES {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union VGT_NUM_INSTANCES {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

union VGT_PRIMITIVE_TYPE {
  struct ? bits;
  struct ? bitfields;
  unsigned int u32All;
  int i32All;
  float f32All;
};

struct __IOAccelDevice {
};

struct __IOAccelShared {
};

struct __compressed_pair<AMDMtlCmdBufBasicBlock *, std::allocator<AMDMtlCmdBufBasicBlock>> {
  AMDMtlCmdBufBasicBlock * * __value_;
};

struct __compressed_pair<AMDMtlCmdBufCfgNode *, std::allocator<AMDMtlCmdBufCfgNode>> {
  AMDMtlCmdBufCfgNode * * __value_;
};

struct __compressed_pair<AMD_ResourceBindInfoRec *, std::allocator<AMD_ResourceBindInfoRec>> {
  AMD_ResourceBindInfoRec * * __value_;
};

struct _sAMD_GET_HW_INFO_VALUES {
};

struct vector<AMDMtlCmdBufBasicBlock, std::allocator<AMDMtlCmdBufBasicBlock>> {
  AMDMtlCmdBufBasicBlock * * __begin_;
  AMDMtlCmdBufBasicBlock * * __end_;
  struct __compressed_pair<AMDMtlCmdBufBasicBlock *, std::allocator<AMDMtlCmdBufBasicBlock>> __end_cap_;
};

struct vector<AMDMtlCmdBufCfgNode, std::allocator<AMDMtlCmdBufCfgNode>> {
  AMDMtlCmdBufCfgNode * * __begin_;
  AMDMtlCmdBufCfgNode * * __end_;
  struct __compressed_pair<AMDMtlCmdBufCfgNode *, std::allocator<AMDMtlCmdBufCfgNode>> __end_cap_;
};

struct vector<AMD_ResourceBindInfoRec, std::allocator<AMD_ResourceBindInfoRec>> {
  AMD_ResourceBindInfoRec * * __begin_;
  AMD_ResourceBindInfoRec * * __end_;
  struct __compressed_pair<AMD_ResourceBindInfoRec *, std::allocator<AMD_ResourceBindInfoRec>> __end_cap_;
};

