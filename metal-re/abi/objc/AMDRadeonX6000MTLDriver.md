# ObjC ABI: /System/Library/Extensions/AMDRadeonX6000MTLDriver.bundle/Contents/MacOS/AMDRadeonX6000MTLDriver

- image base: 0x7ffb08bf3000
- rebase pointers: <sharedRegionStart base=0x7ff800000000>
- classes: 59 (undecodable class pointers: 0)
- methods: 2676 (undecodable entries: 0)
- protocols: 69 (undecodable: 0)
- ivars: 129 (undecodable: 0)
- properties: 1336
- categories: 0

## AMD_MtlRasterizationRateMap : _MTLRasterizationRateMap

- address: 0x7ffb434b2d78  ro: 0x7ffb4130d838
- instance size: 872  ivar start: 64  flags: 0x10
  ivar m_baseMembers : {AMD_RateMapMembers="verticalSamplesX"[3[9I]]"horizontalSamplesX"[3[9I]]"verticalSamplesY"[3[9I]]"horizontalSamplesY"[3[9I]]"verticalSamplesAlpha"[3[8f]]"horizontalSamplesAlpha"[3[8f]]"vBins"[3^I]"hBins"[3^I]"layerSize"[3{?="width"Q"height"Q"depth"Q}]"axisScale"[3[2f]]} @ 64 (size 768)
  ivar parameterBufferSizeAndAlign : {?="size"Q"align"Q} @ 832 (size 16)
  ivar physicalGranularity : {?="width"Q"height"Q"depth"Q} @ 848 (size 24)
  property physicalGranularity : T{?=QQQ},R,VphysicalGranularity
  property parameterBufferSizeAndAlign : T{?=QQ},R,VparameterBufferSizeAndAlign
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",R
  property screenSize : T{?=QQQ},R
  property layerCount : TQ,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (8):
    - dealloc  : v16@0:8  imp=0x7ffb08cc443f
    - copyParameterDataToBuffer:offset:  : v32@0:8@16Q24  imp=0x7ffb08cc42ba
    - mapPhysicalToScreenCoordinates:forLayer:  : {?=ff}32@0:8{?=ff}16Q24  imp=0x7ffb08cc42ae
    - mapScreenToPhysicalCoordinates:forLayer:  : {?=ff}32@0:8{?=ff}16Q24  imp=0x7ffb08cc42a2
    - parameterBufferSizeAndAlign  : {?=QQ}16@0:8  imp=0x7ffb08cc44c1
    - physicalGranularity  : {?=QQQ}16@0:8  imp=0x7ffb08cc4495
    - physicalSizeForLayer:  : {?=QQQ}24@0:8Q16  imp=0x7ffb08cc4273
    - initWithDevice:descriptor:  : @32@0:8@16@24  imp=0x7ffb08cc31c4

## GFX10AmdMtlAccelerationStructureCmdEncoderTokeniser : NSObject

- address: 0x7ffb434b26e8  ro: 0x7ffb41309c40
- instance size: 41  ivar start: 8  flags: 0x14
  ivar label : {atomic<NSString *>="__a_"{__cxx_atomic_impl<NSString *, std::__cxx_atomic_base_impl<NSString *>>="__a_value"A@}} @ 8 (size 8)
  ivar owner : @"<MTLCommandBuffer>" @ 16 (size 8)
  ivar interposer : ^v @ 24 (size 8)
  ivar tokens : @"NSMutableArray" @ 32 (size 8)
  ivar bComplete : B @ 40 (size 1)
  instance methods (26):
    - dealloc  : v16@0:8  imp=0x7ffb08c24882
    - .cxx_construct  : @16@0:8  imp=0x7ffb08c255fd
    - pushDebugGroup:  : v24@0:8@16  imp=0x7ffb08c24b94
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ffb08c25440
    - buildAccelerationStructure:descriptor:scratchBuffer:scratchBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ffb08c24c6d
    - commandBuffer  : @16@0:8  imp=0x7ffb08c249e9
    - copyAccelerationStructure:toAccelerationStructure:  : v32@0:8@16@24  imp=0x7ffb08c24e4e
    - copyAndCompactAccelerationStructure:toAccelerationStructure:  : v32@0:8@16@24  imp=0x7ffb08c24ee1
    - device  : @16@0:8  imp=0x7ffb08c249fd
    - endEncoding  : v16@0:8  imp=0x7ffb08c24ab7
    - insertDebugSignpost:  : v24@0:8@16  imp=0x7ffb08c24b09
    - label  : @16@0:8  imp=0x7ffb08c24a13
    - popDebugGroup  : v16@0:8  imp=0x7ffb08c24c1f
    - refitAccelerationStructure:descriptor:destination:scratchBuffer:scratchBufferOffset:  : v56@0:8@16@24@32@40Q48  imp=0x7ffb08c24f74
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb08c25561
    - setLabel:  : v24@0:8@16  imp=0x7ffb08c24a1d
    - updateFence:  : v24@0:8@16  imp=0x7ffb08c250d4
    - useHeap:  : v24@0:8@16  imp=0x7ffb08c253b5
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ffb08c251ea
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ffb08c2527d
    - waitForFence:  : v24@0:8@16  imp=0x7ffb08c2515f
    - writeCompactedAccelerationStructureSize:toBuffer:offset:  : v40@0:8@16@24Q32  imp=0x7ffb08c24d10
    - writeCompactedAccelerationStructureSize:toBuffer:offset:sizeDataType:  : v48@0:8@16@24Q32Q40  imp=0x7ffb08c24dab
    - encode  : v16@0:8  imp=0x7ffb08c248bd
    - initWithDescriptor:andOwner:withInterposer:  : @40@0:8@16@24^v32  imp=0x7ffb08c247a8
    - initWithOwner:withInterposer:  : @32@0:8@16^v24  imp=0x7ffb08c24815

## GFX10AmdMtlBlitCmdEncoderTokeniser : NSObject

- address: 0x7ffb434b25a8  ro: 0x7ffb41309038
- instance size: 41  ivar start: 8  flags: 0x14
  ivar label : {atomic<NSString *>="__a_"{__cxx_atomic_impl<NSString *, std::__cxx_atomic_base_impl<NSString *>>="__a_value"A@}} @ 8 (size 8)
  ivar owner : @"<MTLCommandBuffer>" @ 16 (size 8)
  ivar interposer : ^v @ 24 (size 8)
  ivar tokens : @"NSMutableArray" @ 32 (size 8)
  ivar bComplete : B @ 40 (size 1)
  instance methods (37):
    - dealloc  : v16@0:8  imp=0x7ffb08c1e0bd
    - .cxx_construct  : @16@0:8  imp=0x7ffb08c1f7f3
    - pushDebugGroup:  : v24@0:8@16  imp=0x7ffb08c1e3cc
    - synchronizeTexture:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ffb08c1e530
    - commandBuffer  : @16@0:8  imp=0x7ffb08c1e221
    - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v120@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96  imp=0x7ffb08c1e71b
    - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:options:  : v128@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96Q120  imp=0x7ffb08c1e855
    - copyFromBuffer:sourceOffset:toBuffer:destinationOffset:size:  : v56@0:8@16Q24@32Q40Q48  imp=0x7ffb08c1eead
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:  : v120@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112  imp=0x7ffb08c1e9aa
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:options:  : v128@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112Q120  imp=0x7ffb08c1eae4
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v136@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112  imp=0x7ffb08c1e5cb
    - copyFromTexture:sourceSlice:sourceLevel:toTexture:destinationSlice:destinationLevel:sliceCount:levelCount:  : v80@0:8@16Q24Q32@40Q48Q56Q64Q72  imp=0x7ffb08c1ed54
    - copyFromTexture:toTexture:  : v32@0:8@16@24  imp=0x7ffb08c1ee1a
    - copyIndirectCommandBuffer:sourceRange:destination:destinationIndex:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ffb08c1f542
    - device  : @16@0:8  imp=0x7ffb08c1e235
    - endEncoding  : v16@0:8  imp=0x7ffb08c1e2ef
    - fillBuffer:range:value:  : v44@0:8@16{_NSRange=QQ}24C40  imp=0x7ffb08c1ecb0
    - generateMipmapsForTexture:  : v24@0:8@16  imp=0x7ffb08c1ec25
    - getTextureAccessCounters:region:mipLevel:slice:resetCounters:countersBuffer:countersBufferOffset:  : v108@0:8@16{?={?=QQQ}{?=QQQ}}24Q72Q80c88@92Q100  imp=0x7ffb08c1f080
    - insertDebugSignpost:  : v24@0:8@16  imp=0x7ffb08c1e341
    - label  : @16@0:8  imp=0x7ffb08c1e24b
    - optimizeContentsForCPUAccess:  : v24@0:8@16  imp=0x7ffb08c1f381
    - optimizeContentsForCPUAccess:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ffb08c1f40c
    - optimizeContentsForGPUAccess:  : v24@0:8@16  imp=0x7ffb08c1f25b
    - optimizeContentsForGPUAccess:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ffb08c1f2e6
    - optimizeIndirectCommandBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb08c1f5ff
    - popDebugGroup  : v16@0:8  imp=0x7ffb08c1e457
    - resetCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb08c1f4a7
    - resetTextureAccessCounters:region:mipLevel:slice:  : v88@0:8@16{?={?=QQQ}{?=QQQ}}24Q72Q80  imp=0x7ffb08c1f188
    - resolveCounters:inRange:destinationBuffer:destinationOffset:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ffb08c1f736
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb08c1f69a
    - setLabel:  : v24@0:8@16  imp=0x7ffb08c1e255
    - synchronizeResource:  : v24@0:8@16  imp=0x7ffb08c1e4a5
    - updateFence:  : v24@0:8@16  imp=0x7ffb08c1ef6a
    - waitForFence:  : v24@0:8@16  imp=0x7ffb08c1eff5
    - encode  : v16@0:8  imp=0x7ffb08c1e0f8
    - initWithOwner:withInterposer:  : @32@0:8@16^v24  imp=0x7ffb08c1e050

## GFX10AmdMtlCALayerOverlayPresentData : NSObject

- address: 0x7ffb434b2198  ro: 0x7ffb41301d00
- instance size: 16  ivar start: 8  flags: 0x10
  ivar block : @? @ 8 (size 8)
  instance methods (2):
    - dealloc  : v16@0:8  imp=0x7ffb08bfc7b0
    - init  : @16@0:8  imp=0x7ffb08bfc774

## GFX10AmdMtlCALayerSqttPresentData : NSObject

- address: 0x7ffb434b2c88  ro: 0x7ffb4130d108
- instance size: 16  ivar start: 8  flags: 0x10
  ivar block : @? @ 8 (size 8)
  instance methods (2):
    - dealloc  : v16@0:8  imp=0x7ffb08cb3ca2
    - init  : @16@0:8  imp=0x7ffb08cb3c66

## GFX10AmdMtlCmdBufferTokeniser : NSObject

- address: 0x7ffb434b2af8  ro: 0x7ffb4130c268
- instance size: 97  ivar start: 8  flags: 0x14
  ivar mutex : {mutex="__m_"{_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]}} @ 8 (size 64)
  ivar tokens : @"NSMutableArray" @ 72 (size 8)
  ivar semaphore : @"NSObject<OS_dispatch_semaphore>" @ 80 (size 8)
  ivar semaphore1 : @"NSObject<OS_dispatch_semaphore>" @ 88 (size 8)
  ivar passThrough : B @ 96 (size 1)
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ffb08ca331a
    - init  : @16@0:8  imp=0x7ffb08ca32b0
    - .cxx_destruct  : v16@0:8  imp=0x7ffb08ca3367
    - .cxx_construct  : @16@0:8  imp=0x7ffb08ca3375

## GFX10AmdMtlComputeCmdEncoderTokeniser : NSObject

- address: 0x7ffb434b2828  ro: 0x7ffb4130a9f0
- instance size: 64  ivar start: 8  flags: 0x14
  ivar label : {atomic<NSString *>="__a_"{__cxx_atomic_impl<NSString *, std::__cxx_atomic_base_impl<NSString *>>="__a_value"A@}} @ 8 (size 8)
  ivar owner : @"<MTLCommandBuffer>" @ 16 (size 8)
  ivar interposer : ^v @ 24 (size 8)
  ivar tokens : @"NSMutableArray" @ 32 (size 8)
  ivar dispatchType : Q @ 40 (size 8)
  ivar bComplete : B @ 48 (size 1)
  ivar executionData : ^v @ 56 (size 8)
  instance methods (46):
    - dealloc  : v16@0:8  imp=0x7ffb08c822b8
    - .cxx_construct  : @16@0:8  imp=0x7ffb08c841e2
    - pushDebugGroup:  : v24@0:8@16  imp=0x7ffb08c825ce
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ffb08c83898
    - commandBuffer  : @16@0:8  imp=0x7ffb08c82423
    - device  : @16@0:8  imp=0x7ffb08c82437
    - dispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb08c832a2
    - dispatchThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerThreadgroup:  : v56@0:8@16Q24{?=QQQ}32  imp=0x7ffb08c83379
    - dispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb08c8343a
    - dispatchType  : Q16@0:8  imp=0x7ffb08c826a7
    - endEncoding  : v16@0:8  imp=0x7ffb08c824f1
    - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb08c83a8d
    - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb08c839b9
    - insertDebugSignpost:  : v24@0:8@16  imp=0x7ffb08c82543
    - label  : @16@0:8  imp=0x7ffb08c8244d
    - memoryBarrierWithResources:count:  : v32@0:8r^@16Q24  imp=0x7ffb08c83bec
    - memoryBarrierWithScope:  : v24@0:8Q16  imp=0x7ffb08c83b61
    - popDebugGroup  : v16@0:8  imp=0x7ffb08c82659
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb08c83d15
    - setAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08c8414f
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08c82819
    - setBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08c828b4
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08c82947
    - setBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb08c8273c
    - setComputePipelineState:  : v24@0:8@16  imp=0x7ffb08c826b1
    - setIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08c83f7e
    - setIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08c84011
    - setLabel:  : v24@0:8@16  imp=0x7ffb08c82457
    - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08c82c94
    - setSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb08c82e61
    - setSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb08c82f08
    - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08c82d27
    - setStageInRegion:  : v64@0:8{?={?=QQQ}{?=QQQ}}16  imp=0x7ffb08c83154
    - setStageInRegionWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ffb08c8320f
    - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08c82ac7
    - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08c82b5a
    - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08c830c1
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08c83db1
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08c83e44
    - updateFence:  : v24@0:8@16  imp=0x7ffb08c83511
    - useHeap:  : v24@0:8@16  imp=0x7ffb08c8380d
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ffb08c83642
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ffb08c836d5
    - waitForFence:  : v24@0:8@16  imp=0x7ffb08c8359c
    - encode  : v16@0:8  imp=0x7ffb08c822f3
    - initWithDispatchType:andOwner:withInterposer:  : @40@0:8Q16@24^v32  imp=0x7ffb08c82215

## GFX10AmdMtlParallelRenderCmdEncoderTokeniser : NSObject

- address: 0x7ffb434b25f8  ro: 0x7ffb413091d0
- instance size: 216  ivar start: 8  flags: 0x14
  ivar mutex : {mutex="__m_"{_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]}} @ 8 (size 64)
  ivar label : {atomic<NSString *>="__a_"{__cxx_atomic_impl<NSString *, std::__cxx_atomic_base_impl<NSString *>>="__a_value"A@}} @ 72 (size 8)
  ivar owner : @"<MTLCommandBuffer>" @ 80 (size 8)
  ivar interposer : ^v @ 88 (size 8)
  ivar descriptor : @"MTLRenderPassDescriptor" @ 96 (size 8)
  ivar tokens : @"NSMutableArray" @ 104 (size 8)
  ivar bComplete : B @ 112 (size 1)
  ivar members : {AmdMtlParallelRenderCmdMembers="children"{Vector<AmdMtlCmdEncoderExecutionData *, 8U, Util::GenericAllocator>="_vptr$Vector"^^?"m_data"[8{type="__lx"[8C]}]"m_pData"^^{AmdMtlCmdEncoderExecutionData}"m_numElements"I"m_maxCapacity"I"m_pAllocator"^{GenericAllocator}}} @ 120 (size 96)
  instance methods (20):
    - dealloc  : v16@0:8  imp=0x7ffb08c2049e
    - .cxx_destruct  : v16@0:8  imp=0x7ffb08c20f9b
    - .cxx_construct  : @16@0:8  imp=0x7ffb08c20fbf
    - pushDebugGroup:  : v24@0:8@16  imp=0x7ffb08c208b9
    - commandBuffer  : @16@0:8  imp=0x7ffb08c20676
    - device  : @16@0:8  imp=0x7ffb08c2068a
    - endEncoding  : v16@0:8  imp=0x7ffb08c20772
    - insertDebugSignpost:  : v24@0:8@16  imp=0x7ffb08c2080d
    - label  : @16@0:8  imp=0x7ffb08c206a0
    - popDebugGroup  : v16@0:8  imp=0x7ffb08c20964
    - renderCommandEncoder  : @16@0:8  imp=0x7ffb08c20a0c
    - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08c20b89
    - setColorStoreActionOptions:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08c20d92
    - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ffb08c20c3c
    - setDepthStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb08c20e45
    - setLabel:  : v24@0:8@16  imp=0x7ffb08c206aa
    - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ffb08c20ce7
    - setStencilStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb08c20ef0
    - encode  : v16@0:8  imp=0x7ffb08c204e8
    - initWithDescriptor:andOwner:withInterposer:  : @40@0:8@16@24^v32  imp=0x7ffb08c20417

## GFX10AmdMtlRenderCmdEncoderTokeniser : NSObject

- address: 0x7ffb434b2508  ro: 0x7ffb413088b8
- instance size: 64  ivar start: 8  flags: 0x14
  ivar label : {atomic<NSString *>="__a_"{__cxx_atomic_impl<NSString *, std::__cxx_atomic_base_impl<NSString *>>="__a_value"A@}} @ 8 (size 8)
  ivar owner : @"<MTLCommandBuffer>" @ 16 (size 8)
  ivar interposer : ^v @ 24 (size 8)
  ivar tokens : @"NSMutableArray" @ 32 (size 8)
  ivar bComplete : B @ 40 (size 1)
  ivar descriptor : @"MTLRenderPassDescriptor" @ 48 (size 8)
  ivar executionData : ^v @ 56 (size 8)
  instance methods (89):
    - dealloc  : v16@0:8  imp=0x7ffb08c190b9
    - .cxx_construct  : @16@0:8  imp=0x7ffb08c1d2e3
    - pushDebugGroup:  : v24@0:8@16  imp=0x7ffb08c194f2
    - setScissorRect:  : v48@0:8{?=QQQQ}16  imp=0x7ffb08c1a884
    - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08c1981f
    - useHeap:stages:  : v32@0:8@16Q24  imp=0x7ffb08c1cc7e
    - setVisibilityResultMode:offset:  : v32@0:8Q16Q24  imp=0x7ffb08c1b662
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ffb08c1cb55
    - commandBuffer  : @16@0:8  imp=0x7ffb08c19347
    - device  : @16@0:8  imp=0x7ffb08c1935b
    - drawIndexedPatches:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v72@0:8Q16@24Q32@40Q48@56Q64  imp=0x7ffb08c1c5c2
    - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:  : v88@0:8Q16Q24Q32@40Q48@56Q64Q72Q80  imp=0x7ffb08c1c4e2
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:  : v56@0:8Q16Q24Q32@40Q48  imp=0x7ffb08c1bc45
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:  : v64@0:8Q16Q24Q32@40Q48Q56  imp=0x7ffb08c1bb85
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ffb08c1bdbf
    - drawIndexedPrimitives:indexType:indexBuffer:indexBufferOffset:indirectBuffer:indirectBufferOffset:  : v64@0:8Q16Q24@32Q40@48Q56  imp=0x7ffb08c1bf20
    - drawPatches:patchIndexBuffer:patchIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v56@0:8Q16@24Q32@40Q48  imp=0x7ffb08c1c425
    - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:  : v72@0:8Q16Q24Q32@40Q48Q56Q64  imp=0x7ffb08c1c353
    - drawPrimitives:indirectBuffer:indirectBufferOffset:  : v40@0:8Q16@24Q32  imp=0x7ffb08c1be85
    - drawPrimitives:vertexStart:vertexCount:  : v40@0:8Q16Q24Q32  imp=0x7ffb08c1baea
    - drawPrimitives:vertexStart:vertexCount:instanceCount:  : v48@0:8Q16Q24Q32Q40  imp=0x7ffb08c1ba47
    - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ffb08c1bd02
    - endEncoding  : v16@0:8  imp=0x7ffb08c19415
    - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb08c1cf8e
    - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb08c1ce49
    - insertDebugSignpost:  : v24@0:8@16  imp=0x7ffb08c19467
    - label  : @16@0:8  imp=0x7ffb08c19371
    - memoryBarrierWithResources:count:afterStages:beforeStages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ffb08c1d0fd
    - memoryBarrierWithScope:afterStages:beforeStages:  : v40@0:8Q16Q24Q32  imp=0x7ffb08c1d062
    - popDebugGroup  : v16@0:8  imp=0x7ffb08c1957d
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb08c1d247
    - setBlendColorRed:green:blue:alpha:  : v32@0:8f16f20f24f28  imp=0x7ffb08c1b414
    - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08c1b6f5
    - setColorStoreActionOptions:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08c1b89e
    - setCullMode:  : v24@0:8Q16  imp=0x7ffb08c1a6cd
    - setDepthBias:slopeScale:clamp:  : v28@0:8f16f20f24  imp=0x7ffb08c1a7e3
    - setDepthClipMode:  : v24@0:8Q16  imp=0x7ffb08c1a758
    - setDepthStencilState:  : v24@0:8@16  imp=0x7ffb08c1b4bf
    - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ffb08c1b788
    - setDepthStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb08c1b931
    - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08c1ab75
    - setFragmentBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08c1ac10
    - setFragmentBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08c1aca3
    - setFragmentBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb08c1aa98
    - setFragmentSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08c1afe7
    - setFragmentSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb08c1b1b4
    - setFragmentSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb08c1b25b
    - setFragmentSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08c1b07a
    - setFragmentTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08c1ae1a
    - setFragmentTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08c1aead
    - setFrontFacingWinding:  : v24@0:8Q16  imp=0x7ffb08c1a56c
    - setLabel:  : v24@0:8@16  imp=0x7ffb08c1937b
    - setRenderPipelineState:  : v24@0:8@16  imp=0x7ffb08c195cb
    - setScissorRects:count:  : v32@0:8r^{?=QQQQ}16Q24  imp=0x7ffb08c1a92a
    - setStencilFrontReferenceValue:backReferenceValue:  : v24@0:8I16I20  imp=0x7ffb08c1b5d3
    - setStencilReferenceValue:  : v20@0:8I16  imp=0x7ffb08c1b54a
    - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ffb08c1b813
    - setStencilStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb08c1b9bc
    - setTessellationFactorBuffer:offset:instanceStride:  : v40@0:8@16Q24Q32  imp=0x7ffb08c1c22b
    - setTessellationFactorScale:  : v20@0:8f16  imp=0x7ffb08c1c2c6
    - setTriangleFillMode:  : v24@0:8Q16  imp=0x7ffb08c1aa0d
    - setVertexAmplificationCount:viewMappings:  : v32@0:8Q16r^{?=II}24  imp=0x7ffb08c1a5f7
    - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb08c198ba
    - setVertexBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08c1995d
    - setVertexBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffb08c199f0
    - setVertexBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ffb08c19c0b
    - setVertexBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08c19a8b
    - setVertexBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb08c19656
    - setVertexBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ffb08c19733
    - setVertexSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08c19f8c
    - setVertexSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb08c1a159
    - setVertexSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb08c1a200
    - setVertexSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08c1a01f
    - setVertexTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08c19dbf
    - setVertexTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08c19e52
    - setViewport:  : v64@0:8{?=dddddd}16  imp=0x7ffb08c1a3b9
    - setViewports:count:  : v32@0:8r^{?=dddddd}16Q24  imp=0x7ffb08c1a474
    - textureBarrier  : v16@0:8  imp=0x7ffb08c1c045
    - updateFence:afterStages:  : v32@0:8@16Q24  imp=0x7ffb08c1c093
    - useHeap:  : v24@0:8@16  imp=0x7ffb08c1caca
    - useHeaps:count:stages:  : v40@0:8r^@16Q24Q32  imp=0x7ffb08c1cd11
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ffb08c1c71a
    - useResource:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ffb08c1c8e5
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ffb08c1c7ad
    - useResources:count:usage:stages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ffb08c1c980
    - waitForFence:beforeStages:  : v32@0:8@16Q24  imp=0x7ffb08c1c126
    - encode  : v16@0:8  imp=0x7ffb08c19103
    - initWithDescriptor:andOwner:withInterposer:  : @40@0:8@16@24^v32  imp=0x7ffb08c19006
    - innerEncode:  : v24@0:8@16  imp=0x7ffb08c19233

## GFX10_GfxMtlFunctionVariant : MTLFunctionVariant

- address: 0x7ffb434b2c38  ro: 0x7ffb4130d050
- instance size: 560  ivar start: 32  flags: 0x10
  ivar m_members : {GFX10_GfxFunctionVariantMembersRec="shader"(?="fragment"^{GFX10_HwFragmentShaderRec}"vertex"^{GFX10_HwVertexShaderRec})"lib"@"GFX10_MTLLibrary""stats"{_SC_SHADERSTATS="uNumInst"I"uNumVGPR"I"uNumVALUInst"I"uNumVMemInst"I"uNumPosFetchBytes"I"uNumParamFetchBytes"I"uNumDSInst"I"uNumExportInst"I"uNumSGPR"I"uNumCFlowInst"I"uNumSALUInst"I"uNumSMemInst"I"f64SchedScores"[3d]"uNumInterpInst"I"uNumTransInst"I"uNumAtomicOper"I"uNumBranchInst"I"uNumLocalAtomicOper"I"uNumGlobalAtomicOper"I"uNumLocalLoads"I"uNumGlobalLoads"I"uNumLocalStores"I"uNumGlobalStores"I"uNumWait"I"uNumTexReads"I"uNumTexWrites"I"uNumTexAtomics"I"uNumF16Inst"I"uNumF32Inst"I"uNumInt16Inst"I"uNumInt32Inst"I"uNumIntInst"I"uNumFpInst"I"uMemSizePerThread"I"uNumCompilerSpills"I"uNumCompilerVectorSpills"I"uNumCompilerScalarSpills"I"uNumSMovInst"I"uNumVMovInst"I"uNumMovInst"I"uNumDualInst"I"modelNumInst"I"modelVALUInst"I"modelVMemInst"I"modelSALUInst"I"modelSMemInst"I"modelCFlowInst"I"modelExportInst"I"modelVectorInst"I"modelScalarInst"I"modelInterpInst"I"modelTransInst"I"modelWaveCount"I"modelNumVgpr"I"modelNumSgpr"I"modelWaveSizeDecision"I"modelCullingDecision"I"modelDuplicatedVALUCount"I"modelDuplicatedVMemCount"I"modelAsVALUCount"I"modelAsVMemCount"I"numTotalInstIR"I"costTotalInstIR"I"numVectorInstIR"I"costVectorInstIR"I"numScalarInstIR"I"costScalarInstIR"I"numUniformInstIR"I"costUniformInstIR"I"numVMemInstIR"I"costVMemInstIR"I"numVALUInstIR"I"costVALUInstIR"I"numBasicBlocksIR"I"costBasicBlocksIR"I"numExportInstIR"I"costExportInstIR"I"numCFlowInstIR"I"costCFlowInstIR"I"numSALUInstIR"I"costSALUInstIR"I"numSMemInstIR"I"costSMemInstIR"I"VRegPred"I"SRegPred"I"LDSBarrierCount"I"WorkgroupSize"I"uNumSlowMemOps"I"uNumVMemBytes"I"uNumEstCycles"I"uNumEstWeight"I"uNumParameterExports"I"uNumPositionExports"I"pConfidence"I"pThreshold"I"uMaxPath"I"uMaxAlus"I"uMaxMems"I"uMinPath"I"uMinAlus"I"uMinMems"I}"statsCompileTime"I"shaderType"I"objectHeaderByteSize"I"isaSize"I"instrSet"I"gfxFunctionVariantStage"i"usesBaryCoords"b1"usesFragPrimId"b1"isPostTessVertex"b1"patchType"b1"usesSampleCount"b1"usesSamplePos"b1"reserved"b26"passISAHashToMTLStats"B"isaMD5Hash"[16C]"airHash"I"ilFunctionName"[32c]} @ 32 (size 528)
  instance methods (2):
    - dealloc  : v16@0:8  imp=0x7ffb08cb3268
    - initWithCompilerOutput:shaderType:device:pipelineStatisticsOutput:  : @44@0:8@16i24@28@36  imp=0x7ffb08cb2bbe

## GFX10_MPSPlugin : GFXAAMD_MPSPlugin

- address: 0x7ffb434b2a58  ro: 0x7ffb4130c058
- instance size: 264  ivar start: 224  flags: 0x14
  ivar m_gfx10_members : {GFX10_MPSPluginMembersRec="dict"@"NSMutableDictionary""cachedComputePipelineStatesDict"@"NSMutableDictionary""tensileLibrary"{shared_ptr<Tensile::SolutionLibrary<Tensile::ContractionProblem, Tensile::ContractionSolution>>="__ptr_"^v"__cntrl_"^{__shared_weak_count}}"mpsPlist"^v} @ 224 (size 40)
  instance methods (13):
    - dealloc  : v16@0:8  imp=0x7ffb08c9dac0
    - .cxx_destruct  : v16@0:8  imp=0x7ffb08c9f00b
    - .cxx_construct  : @16@0:8  imp=0x7ffb08c9f023
    - initWithDevice:  : @24@0:8@16  imp=0x7ffb08c9d994
    - checkAndInitializePlugin  : v16@0:8  imp=0x7ffb08c9db3e
    - createComputePipelineStateForKey:  : c24@0:8@16  imp=0x7ffb08c9e1bd
    - createComputePipelineStateFromTensile:  : v24@0:8^v16  imp=0x7ffb08c9dff4
    - createTensileLibrary  : v16@0:8  imp=0x7ffb08c9dee0
    - getCachedComputePipelineStatesDict  : @16@0:8  imp=0x7ffb08c9df59
    - getHardware  : {AMDGPU=^^?iiii{basic_string<char, std::char_traits<char>, std::allocator<char>>={__compressed_pair<std::basic_string<char>::__rep, std::allocator<char>>=(__rep={__short={?=b1b7}[0c][23c]}{__long={?=b1b63}Q*})}}}16@0:8  imp=0x7ffb08c9dce0
    - getIsaHardwareString  : @16@0:8  imp=0x7ffb08c9df6b
    - getTensileSolutionWithProblem:  : {shared_ptr<Tensile::ContractionSolution>=^{ContractionSolution}^{__shared_weak_count}}1008@0:8{ContractionProblem=^^?{TensorDescriptor={vector<unsigned long, std::allocator<unsigned long>>=^Q^Q{__compressed_pair<unsigned long *, std::allocator<unsigned long>>=^Q}}{vector<unsigned long, std::allocator<unsigned long>>=^Q^Q{__compressed_pair<unsigned long *, std::allocator<unsigned long>>=^Q}}iQQQ}{TensorDescriptor={vector<unsigned long, std::allocator<unsigned long>>=^Q^Q{__compressed_pair<unsigned long *, std::allocator<unsigned long>>=^Q}}{vector<unsigned long, std::allocator<unsigned long>>=^Q^Q{__compressed_pair<unsigned long *, std::allocator<unsigned long>>=^Q}}iQQQ}{TensorDescriptor={vector<unsigned long, std::allocator<unsigned long>>=^Q^Q{__compressed_pair<unsigned long *, std::allocator<unsigned long>>=^Q}}{vector<unsigned long, std::allocator<unsigned long>>=^Q^Q{__compressed_pair<unsigned long *, std::allocator<unsigned long>>=^Q}}iQQQ}{TensorDescriptor={vector<unsigned long, std::allocator<unsigned long>>=^Q^Q{__compressed_pair<unsigned long *, std::allocator<unsigned long>>=^Q}}{vector<unsigned long, std::allocator<unsigned long>>=^Q^Q{__compressed_pair<unsigned long *, std::allocator<unsigned long>>=^Q}}iQQQ}{vector<Tensile::TensorOp, std::allocator<Tensile::TensorOp>>=^{TensorOp}^{TensorOp}{__compressed_pair<Tensile::TensorOp *, std::allocator<Tensile::TensorOp>>=^{TensorOp}}}{vector<Tensile::TensorOp, std::allocator<Tensile::TensorOp>>=^{TensorOp}^{TensorOp}{__compressed_pair<Tensile::TensorOp *, std::allocator<Tensile::TensorOp>>=^{TensorOp}}}{vector<Tensile::TensorOp, std::allocator<Tensile::TensorOp>>=^{TensorOp}^{TensorOp}{__compressed_pair<Tensile::TensorOp *, std::allocator<Tensile::TensorOp>>=^{TensorOp}}}{vector<Tensile::TensorOp, std::allocator<Tensile::TensorOp>>=^{TensorOp}^{TensorOp}{__compressed_pair<Tensile::TensorOp *, std::allocator<Tensile::TensorOp>>=^{TensorOp}}}{basic_string<char, std::char_traits<char>, std::allocator<char>>={__compressed_pair<std::basic_string<char>::__rep, std::allocator<char>>=(__rep={__short={?=b1b7}[0c][23c]}{__long={?=b1b63}Q*})}}{basic_string<char, std::char_traits<char>, std::allocator<char>>={__compressed_pair<std::basic_string<char>::__rep, std::allocator<char>>=(__rep={__short={?=b1b7}[0c][23c]}{__long={?=b1b63}Q*})}}{basic_string<char, std::char_traits<char>, std::allocator<char>>={__compressed_pair<std::basic_string<char>::__rep, std::allocator<char>>=(__rep={__short={?=b1b7}[0c][23c]}{__long={?=b1b63}Q*})}}{basic_string<char, std::char_traits<char>, std::allocator<char>>={__compressed_pair<std::basic_string<char>::__rep, std::allocator<char>>=(__rep={__short={?=b1b7}[0c][23c]}{__long={?=b1b63}Q*})}}{basic_string<char, std::char_traits<char>, std::allocator<char>>={__compressed_pair<std::basic_string<char>::__rep, std::allocator<char>>=(__rep={__short={?=b1b7}[0c][23c]}{__long={?=b1b63}Q*})}}{basic_string<char, std::char_traits<char>, std::allocator<char>>={__compressed_pair<std::basic_string<char>::__rep, std::allocator<char>>=(__rep={__short={?=b1b7}[0c][23c]}{__long={?=b1b63}Q*})}}BBBBBBBiiiiiii{vector<Tensile::ContractionProblem::FreeIndex, std::allocator<Tensile::ContractionProblem::FreeIndex>>=^{FreeIndex}^{FreeIndex}{__compressed_pair<Tensile::ContractionProblem::FreeIndex *, std::allocator<Tensile::ContractionProblem::FreeIndex>>=^{FreeIndex}}}{vector<Tensile::ContractionProblem::FreeIndex, std::allocator<Tensile::ContractionProblem::FreeIndex>>=^{FreeIndex}^{FreeIndex}{__compressed_pair<Tensile::ContractionProblem::FreeIndex *, std::allocator<Tensile::ContractionProblem::FreeIndex>>=^{FreeIndex}}}{vector<Tensile::ContractionProblem::FreeIndex, std::allocator<Tensile::ContractionProblem::FreeIndex>>=^{FreeIndex}^{FreeIndex}{__compressed_pair<Tensile::ContractionProblem::FreeIndex *, std::allocator<Tensile::ContractionProblem::FreeIndex>>=^{FreeIndex}}}{vector<Tensile::ContractionProblem::BatchIndex, std::allocator<Tensile::ContractionProblem::BatchIndex>>=^{BatchIndex}^{BatchIndex}{__compressed_pair<Tensile::ContractionProblem::BatchIndex *, std::allocator<Tensile::ContractionProblem::BatchIndex>>=^{BatchIndex}}}{vector<Tensile::ContractionProblem::BoundIndex, std::allocator<Tensile::ContractionProblem::BoundIndex>>=^{BoundIndex}^{BoundIndex}{__compressed_pair<Tensile::ContractionProblem::BoundIndex *, std::allocator<Tensile::ContractionProblem::BoundIndex>>=^{BoundIndex}}}{vector<Tensile::ContractionProblem::ZeroPad, std::allocator<Tensile::ContractionProblem::ZeroPad>>=^{ZeroPad}^{ZeroPad}{__compressed_pair<Tensile::ContractionProblem::ZeroPad *, std::allocator<Tensile::ContractionProblem::ZeroPad>>=^{ZeroPad}}}{vector<Tensile::ContractionProblem::ZeroPad, std::allocator<Tensile::ContractionProblem::ZeroPad>>=^{ZeroPad}^{ZeroPad}{__compressed_pair<Tensile::ContractionProblem::ZeroPad *, std::allocator<Tensile::ContractionProblem::ZeroPad>>=^{ZeroPad}}}{vector<unsigned long, std::allocator<unsigned long>>=^Q^Q{__compressed_pair<unsigned long *, std::allocator<unsigned long>>=^Q}}{vector<unsigned long, std::allocator<unsigned long>>=^Q^Q{__compressed_pair<unsigned long *, std::allocator<unsigned long>>=^Q}}{vector<unsigned long, std::allocator<unsigned long>>=^Q^Q{__compressed_pair<unsigned long *, std::allocator<unsigned long>>=^Q}}{vector<unsigned long, std::allocator<unsigned long>>=^Q^Q{__compressed_pair<unsigned long *, std::allocator<unsigned long>>=^Q}}{vector<unsigned long, std::allocator<unsigned long>>=^Q^Q{__compressed_pair<unsigned long *, std::allocator<unsigned long>>=^Q}}{vector<unsigned long, std::allocator<unsigned long>>=^Q^Q{__compressed_pair<unsigned long *, std::allocator<unsigned long>>=^Q}}{vector<unsigned long, std::allocator<unsigned long>>=^Q^Q{__compressed_pair<unsigned long *, std::allocator<unsigned long>>=^Q}}BdQQQQ}16  imp=0x7ffb08c9de55
    - getWinogradFP16KernelName  : @16@0:8  imp=0x7ffb08c9dfbc

## GFX10_MTLAccelerationStructure : MTLIOAccelAccelerationStructure

- address: 0x7ffb434b21e8  ro: 0x7ffb413024d0
- instance size: 392  ivar start: 352  flags: 0x10
  ivar _gfx10 : {GFX10_MTLAccelerationStructureMemberRec="rsrcIndex"Q"isRsrcIndexReserved"b1"reserved"b31"bvhSizesBuffer"@"GFXAAMD_MtlBuffer"} @ 352 (size 24)
  ivar m_size : Q @ 376 (size 8)
  ivar descriptor : @"MTLAccelerationStructureDescriptor" @ 384 (size 8)
  property resourceIndex : TQ,R,N
  property uniqueIdentifier : TQ,R,N
  property size : TQ,R,N,Vm_size
  property gpuResourceID : T{MTLResourceID=Q},R
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property cpuCacheMode : TQ,R
  property storageMode : TQ,R
  property hazardTrackingMode : TQ,R
  property resourceOptions : TQ,R
  property heap : T@"<MTLHeap>",R
  property heapOffset : TQ,R
  property allocatedSize : TQ,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  property accelerationStructureUniqueIdentifier : TQ,R,N
  property buffer : T@"<MTLBuffer>",R,N
  property bufferOffset : TQ,R,N
  property descriptor : T@"MTLAccelerationStructureDescriptor",?,&,N,Vdescriptor
  property gpuHandle : TQ,R
  instance methods (8):
    - dealloc  : v16@0:8  imp=0x7ffb08bfd4ae
    - uniqueIdentifier  : Q16@0:8  imp=0x7ffb08bfd5af
    - descriptor  : @16@0:8  imp=0x7ffb08bfd5d1
    - resourceIndex  : Q16@0:8  imp=0x7ffb08bfd59e
    - setDescriptor:  : v24@0:8@16  imp=0x7ffb08bfd5e2
    - size  : Q16@0:8  imp=0x7ffb08bfd5c0
    - initWithBuffer:offset:resourceIndex:  : @40@0:8@16Q24Q32  imp=0x7ffb08bfd41e
    - initWithDevice:size:resourceIndex:  : @40@0:8@16Q24Q32  imp=0x7ffb08bfd23c

## GFX10_MTLLibrary : GFXAAMD_MTLLibrary

- address: 0x7ffb434b2378  ro: 0x7ffb413039f0
- instance size: 212  ivar start: 208  flags: 0x10
  ivar _gfx10 : {Gfx10MtlLibraryMembersRec="numFuncs"I} @ 208 (size 4)
  instance methods (2):
    - cloneFromLib:withDevice:  : @32@0:8@16@24  imp=0x7ffb08c0c610
    - initWithDevice:packedBinary:  : @32@0:8@16@24  imp=0x7ffb08c0c012

## GFX10_MtlAccelerationStructureCmdEncoder : _MTLAccelerationStructureCommandEncoder

- address: 0x7ffb434b2288  ro: 0x7ffb41303380
- instance size: 432  ivar start: 120  flags: 0x10
  ivar _gfx10 : {GFX10_AccelerationStructureCmdEncoderMembersRec="cmdBuffer"@"GFX10_MtlCmdBuffer""hwCmdBufInfo"^{AMD_HwCmdBufInfoRec}"device"@"GFX10_MtlDevice""dispatcher"^{GFX10SimpleComputeDispatcherRec}"currentResources"[16{AMD_ResourceBindInfoRec="rsrc"@"MTLIOAccelResource""index"I"usageFlags"I}]"counterSampling"b3"reserved"b29"pThreadTrace"^{AMD_MtlThreadTrace}"apiLayerData"^v} @ 120 (size 312)
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (30):
    - serializeAccelerationStructure:toBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb08c0462f
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ffb08c056ce
    - buildAccelerationStructure:descriptor:scratchBuffer:scratchBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ffb08c00d18
    - copyAccelerationStructure:toAccelerationStructure:  : v32@0:8@16@24  imp=0x7ffb08c0409d
    - copyAndCompactAccelerationStructure:toAccelerationStructure:  : v32@0:8@16@24  imp=0x7ffb08c041cb
    - deserializeAccelerationStructure:fromBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb08c04640
    - deserializeAccelerationStructure:primitiveAccelerationStructures:fromBuffer:serializedBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ffb08c04651
    - deserializeInstanceAccelerationStructure:primitiveAccelerationStructures:fromBuffer:serializedBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ffb08c048b2
    - deserializePrimitiveAccelerationStructure:fromBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb08c04797
    - endEncoding  : v16@0:8  imp=0x7ffb08c052af
    - refitAccelerationStructure:descriptor:destination:scratchBuffer:scratchBufferOffset:  : v56@0:8@16@24@32@40Q48  imp=0x7ffb08c037ec
    - refitAccelerationStructure:descriptor:destination:scratchBuffer:scratchBufferOffset:options:  : v64@0:8@16@24@32@40Q48Q56  imp=0x7ffb08c03808
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb08c05075
    - serializeInstanceAccelerationStructure:primitiveAccelerationStructures:toBuffer:serializedBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ffb08c0477d
    - serializePrimitiveAccelerationStructure:toBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb08c04662
    - updateFence:  : v24@0:8@16  imp=0x7ffb08c05320
    - useHeap:  : v24@0:8@16  imp=0x7ffb08c0569d
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ffb08c0560a
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ffb08c05635
    - waitForFence:  : v24@0:8@16  imp=0x7ffb08c054cc
    - writeAccelerationStructureTraversalDepth:toBuffer:offset:  : v40@0:8@16@24Q32  imp=0x7ffb08c0573d
    - writeCompactedAccelerationStructureSize:toBuffer:offset:  : v40@0:8@16@24Q32  imp=0x7ffb08c03ef9
    - writeCompactedAccelerationStructureSize:toBuffer:offset:sizeDataType:  : v48@0:8@16@24Q32Q40  imp=0x7ffb08c04080
    - writeDeserializedAccelerationStructureSize:serializedOffset:toBuffer:sizeBufferOffset:  : v48@0:8@16Q24@32Q40  imp=0x7ffb08c04407
    - writeDeserializedPrimitiveAccelerationStructureSizes:serializedOffset:toBuffer:sizesBufferOffset:  : v48@0:8@16Q24@32Q40  imp=0x7ffb08c0451b
    - writeGenericBVHStructureOfAccelerationStructure:into:  : c32@0:8@16@24  imp=0x7ffb08c04c07
    - writeGenericBVHStructureSizesOfAccelerationStructure:into:  : c32@0:8@16@24  imp=0x7ffb08c04ab5
    - writeGenericBVHStructureSizesOfAccelerationStructure:toBuffer:sizesBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb08c0506f
    - writeSerializedAccelerationStructureSize:toBuffer:sizeBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb08c042f9
    - initWithCommandBuffer:  : @24@0:8@16  imp=0x7ffb08c0510d

## GFX10_MtlBlitCmdEncoder : GFXAAMD_MtlBlitCmdEncoder

- address: 0x7ffb434b2738  ro: 0x7ffb4130a2a0
- instance size: 428  ivar start: 424  flags: 0x10
  ivar _gfx10blit : {GFX10_BlitCmdEncoderMembersRec="unused"I} @ 424 (size 4)
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (5):
    - endEncodingAndRetrieveProgramAddressTable  : @16@0:8  imp=0x7ffb08c2afce
    - optimizeIndirectCommandBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb08c29bf2
    - resolveCounters:inRange:destinationBuffer:destinationOffset:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ffb08c2a13a
    - initWithCommandBuffer:  : @24@0:8@16  imp=0x7ffb08c2addc
    - amdMtl_HWL_CopyWithDirection:sourceOffset:destinationResource:destinationOffset:copySize:direction:event:  : v68@0:8@16Q24@32Q40Q48B56Q60  imp=0x7ffb08c2ae4b

## GFX10_MtlCmdBuffer : GFXAAMD_MtlCmdBuffer

- address: 0x7ffb434b2eb8  ro: 0x7ffb4130eab8
- instance size: 1656  ivar start: 1648  flags: 0x10
  ivar _gfx10 : {GFX10_CmdBufferMembersRec="rsrcMgr"^{GFX10_RsrcMgrRec}} @ 1648 (size 8)
  instance methods (16):
    - dealloc  : v16@0:8  imp=0x7ffb08cfd5b2
    - accelerationStructureCommandEncoder  : @16@0:8  imp=0x7ffb08cfd216
    - accelerationStructureCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb08cfd2a3
    - blitCommandEncoder  : @16@0:8  imp=0x7ffb08cfd330
    - commit  : v16@0:8  imp=0x7ffb08cfd61c
    - computeCommandEncoder  : @16@0:8  imp=0x7ffb08cfd11b
    - computeCommandEncoderWithDispatchType:  : @24@0:8Q16  imp=0x7ffb08cfd177
    - encodeSignalEvent:value:  : v32@0:8@16Q24  imp=0x7ffb08cfd366
    - encodeWaitForEvent:value:  : v32@0:8@16Q24  imp=0x7ffb08cfd448
    - parallelRenderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb08cfd1d1
    - renderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb08cfd0d6
    - initWithQueue:retainedReferences:  : @28@0:8@16c24  imp=0x7ffb08cfd044
    - initWithQueue:retainedReferences:synchronousDebugMode:  : @32@0:8@16c24c28  imp=0x7ffb08cfd08d
    - amdMtl_HWL_AllocateTopOfPipeWait  : v16@0:8  imp=0x7ffb08cfd967
    - amdMtl_HWL_WriteBottomOfPipeFlush  : v16@0:8  imp=0x7ffb08cfdcda
    - amdMtl_HWL_WriteTopOfPipeWait  : v16@0:8  imp=0x7ffb08cfda02

## GFX10_MtlComputeCmdEncoder : MTLIOAccelComputeCommandEncoder

- address: 0x7ffb434b2e68  ro: 0x7ffb4130ea00
- instance size: 3392  ivar start: 120  flags: 0x14
  ivar m_members : {GFX10_ComputeCmdEncoderMembersRec="cmdBuffer"@"GFX10_MtlCmdBuffer""cmdBufInfo"^{AMD_HwCmdBufInfoRec}"rsrcMgr"^{GFX10_RsrcMgrRec}"knownExpandedVec"^{AMDBitVectorRec}"computePipelineState"@"GFX10_MtlComputePipelineState""computePipelineStateMembers"^{AMD_ComputePipelineStateMembersRec}"computeVariantMembers"^{AMD_ComputeVariantMembersRec}"gfx10_computeVariantMembers"^{GFX10_ComputeVariantMembersRec}"isCurrPsoUseIndirectCmdBuffer"B"computeResources"[180{AMD_ResourceBindInfoRec="rsrc"@"MTLIOAccelResource""index"I"usageFlags"I}]"dynamicThreadgroupMemoryLength"[32I]"stageInRegion"{?="origin"{?="x"Q"y"Q"z"Q}"size"{?="width"Q"height"Q"depth"Q}}"counterSampling"b3"icbTracing"b1"dispatchIssued"b1"isError"b1"reserved"b26"statsMgr"^{GFX10_MtlStatistics}"pThreadTrace"^{AMD_MtlThreadTrace}"pSpmTrace"^{AMD_MtlSPMTrace}"cmdBufGlblTraceObjID"Q"amdMtlDeviceRef"^{__IOAccelDevice}"dispatch_Type"Q"shaderRsrc"@"MTLIOAccelResource""tempBufRsrc"@"MTLIOAccelResource""cmdBufRsrc"@"MTLIOAccelResource""shaderOffset"Q"tempOffset"Q"cmdBufOffset"Q"apiLayerData"^v"scopeStack"{vector<AMDMtlCmdBufJumpElem, std::allocator<AMDMtlCmdBufJumpElem>>="__begin_"^{AMDMtlCmdBufJumpElem}"__end_"^{AMDMtlCmdBufJumpElem}"__end_cap_"{__compressed_pair<AMDMtlCmdBufJumpElem *, std::allocator<AMDMtlCmdBufJumpElem>>="__value_"^{AMDMtlCmdBufJumpElem}}}"cntConcurrentDispatch"I} @ 120 (size 3272)
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  property dispatchType : TQ,R
  instance methods (57):
    - dealloc  : v16@0:8  imp=0x7ffb08cf8400
    - .cxx_destruct  : v16@0:8  imp=0x7ffb08cf84a2
    - .cxx_construct  : @16@0:8  imp=0x7ffb08cf84cd
    - encodeStartElse  : v16@0:8  imp=0x7ffb08cf715b
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ffb08cf8391
    - dispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb08cf47ca
    - dispatchThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerThreadgroup:  : v56@0:8@16Q24{?=QQQ}32  imp=0x7ffb08cf53bc
    - dispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb08cf5260
    - dispatchType  : Q16@0:8  imp=0x7ffb08cf394a
    - encodeEndDoWhile:offset:comparison:referenceValue:  : c44@0:8@16Q24Q32I40  imp=0x7ffb08cf776b
    - encodeEndIf  : c16@0:8  imp=0x7ffb08cf7303
    - encodeEndWhile  : c16@0:8  imp=0x7ffb08cf6e86
    - encodeStartDoWhile  : v16@0:8  imp=0x7ffb08cf7438
    - encodeStartIf:offset:comparison:referenceValue:  : v44@0:8@16Q24Q32I40  imp=0x7ffb08cf6f90
    - encodeStartWhile:offset:comparison:referenceValue:  : v44@0:8@16Q24Q32I40  imp=0x7ffb08cf6b42
    - endEncoding  : v16@0:8  imp=0x7ffb08cf7c50
    - endEncodingAndRetrieveProgramAddressTable  : @16@0:8  imp=0x7ffb08cf78bf
    - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb08cf5f0d
    - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb08cf54f0
    - memoryBarrierWithResources:count:  : v32@0:8r^@16Q24  imp=0x7ffb08cf69fa
    - memoryBarrierWithScope:  : v24@0:8Q16  imp=0x7ffb08cf6951
    - newKernelDebugInfo  : @16@0:8  imp=0x7ffb08cf796c
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb08cf78d4
    - setAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08cf45d0
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08cf3bec
    - setBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb08cf3cdc
    - setBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08cf3c19
    - setBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffb08cf3df8
    - setBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ffb08cf3d43
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08cf3c59
    - setBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb08cf3ae5
    - setBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ffb08cf3e74
    - setComputePipelineState:  : v24@0:8@16  imp=0x7ffb08cf395f
    - setImageblockWidth:height:  : v32@0:8Q16Q24  imp=0x7ffb08cf83fa
    - setIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08cf4664
    - setIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08cf46f9
    - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08cf4045
    - setSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb08cf4086
    - setSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb08cf41e7
    - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08cf4157
    - setStageInRegion:  : v64@0:8{?={?=QQQ}{?=QQQ}}16  imp=0x7ffb08cf4351
    - setStageInRegionWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ffb08cf4419
    - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08cf3f08
    - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08cf3fe9
    - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08cf4326
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08cf447f
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08cf4550
    - updateFence:  : v24@0:8@16  imp=0x7ffb08cf8009
    - useHeap:  : v24@0:8@16  imp=0x7ffb08cf8366
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ffb08cf82fa
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ffb08cf8310
    - waitForFence:  : v24@0:8@16  imp=0x7ffb08cf81bc
    - initWithCommandBuffer:  : @24@0:8@16  imp=0x7ffb08cf797d
    - encodeEndDoWhile:offset:  : c32@0:8@16Q24  imp=0x7ffb08cf7628
    - dirtyTsQueryBuffer  : v16@0:8  imp=0x7ffb08cf845b
    - getTimestampAtOffset:  : v24@0:8Q16  imp=0x7ffb08cf842f
    - executeBarrier  : v16@0:8  imp=0x7ffb08cf694b

## GFX10_MtlComputePipelineState : GFXAAMD_MtlComputePipelineState

- address: 0x7ffb434b2d28  ro: 0x7ffb4130d2d8
- instance size: 944  ivar start: 264  flags: 0x14
  ivar m_gfx10_members : {GFX10_ComputePipelineStateMembersRec="psoHwShaderComm"{GFX10_HwShaderCommonRec="hwShaderRef"{AMDPPMemBlockRec=""(?="host"^{AMDPPMemObjRec}"hostHeader"^{AMDPPMemObjHeaderRec})"offset"I"dataSize"I"prev"^{AMDPPMemBlockRec}"next"^{AMDPPMemBlockRec}}"userDataElements"[16(?=""{?="startRegDiv2"b4"dataClass"b8"apiSlot"b8"numRegsLog2"b2"reserved"b10}"u32All"I)]"extUserDataElements"[16(?=""{?="startRegDiv2"b4"dataClass"b8"apiSlot"b8"numRegsLog2"b2"reserved"b10}"u32All"I)]"scratchSize"I"textureUsage"[4Q]"dirtyBuffers"[1I]"numSGPRs"S"numVGPRs"S"usesRoData"I"rodataOffset"I"lastUsedReserved"S"roDataUserReg"C"internalGlobalTableReg"C"constantSamplerBitmasks"^Q"constantSamplerSrds"^I"constantSamplerCount"Q"uniqueId"I"lastUsedTexRsrc"b7"lastUsedSampler"b4"lastUsedBuffer"b7"lastUsedBufferStride"b7"lastUsedLDS"b7"numUserDataElements"b4"numExtUserDataElements"b4"apiStage"b3"hwStage"b3"roDataIsTable_UNUSED"b1"usesInternalGlobalTable"b1"usingHwWaveSize32"b1"usesAmplification"b1"usesRaytracing"b1"reserved"b13}"psoResDirtyMask"{?="textureUsage"[4Q]"dirtyBuffers"[1I]"LDSUsgBitMask"[1I]}"compute_pgm_rsrc1"I"compute_pgm_rsrc2"I"compute_pgm_rsrc3"I"orderedAppendEnable"I"variant"@"GFX10_MtlComputeVariant""constState"^{GFX10_RsrcMgrConstStateRec}"constUserDataRegs"{?="validMask"I"numPsoRegsPair"I"regs"[16I]}"hwScratchBufferSrd"(GFX10_HwVertexBufRsrcDescRec=""{?="SQ_BUF_RSRC_WORD0"(SQ_BUF_RSRC_WORD0="bitfields"{?="BASE_ADDRESS_LOW"I}"bits"{?="BASE_ADDRESS_LOW"I}"u32All"I"i32All"i"f32All"f)"SQ_BUF_RSRC_WORD1"(SQ_BUF_RSRC_WORD1="bitfields"{?="BASE_ADDRESS_HIGH"b16"STRIDE"b14"CACHE_SWIZZLE"b1"SWIZZLE_ENABLE"b1}"bits"{?="BASE_ADDRESS_HIGH"b16"STRIDE"b14"CACHE_SWIZZLE"b1"SWIZZLE_ENABLE"b1}"u32All"I"i32All"i"f32All"f)"SQ_BUF_RSRC_WORD2"(SQ_BUF_RSRC_WORD2="bitfields"{?="NUM_RECORDS"I}"bits"{?="NUM_RECORDS"I}"u32All"I"i32All"i"f32All"f)"SQ_BUF_RSRC_WORD3"(SQ_BUF_RSRC_WORD3="bitfields"{?="DST_SEL_X"b3"DST_SEL_Y"b3"DST_SEL_Z"b3"DST_SEL_W"b3"FORMAT"b7"RESERVED1"b1"RESERVED2"b1"INDEX_STRIDE"b2"ADD_TID_ENABLE"b1"RESOURCE_LEVEL"b1"UNUSED1"b1"UNUSED2"b2"OOB_SELECT"b2"TYPE"b2}"bits"{?="DST_SEL_X"b3"DST_SEL_Y"b3"DST_SEL_Z"b3"DST_SEL_W"b3"FORMAT"b7"RESERVED1"b1"RESERVED2"b1"INDEX_STRIDE"b2"ADD_TID_ENABLE"b1"RESOURCE_LEVEL"b1"UNUSED1"b1"UNUSED2"b2"OOB_SELECT"b2"TYPE"b2}"gfx10_3"{?=""b26"LLC_NOALLOC"b2""b4}"u32All"I"i32All"i"f32All"f)}"u32All"[4I])"psoHwShRegs"{GFX10_ComputePipelineHwShRegs="COMPUTE_PGM_LO"(COMPUTE_PGM_LO="bits"{?="DATA"b32}"bitfields"{?="DATA"b32}"u32All"I"i32All"i"f32All"f)"COMPUTE_PGM_HI"(COMPUTE_PGM_HI="bits"{?="DATA"b8""b24}"bitfields"{?="DATA"b8""b24}"u32All"I"i32All"i"f32All"f)"COMPUTE_PGM_RSRC1"(COMPUTE_PGM_RSRC1="bits"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"BULKY"b1"CDBG_USER"b1"FP16_OVFL"b1""b2"WGP_MODE"b1"MEM_ORDERED"b1"FWD_PROGRESS"b1}"bitfields"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"BULKY"b1"CDBG_USER"b1"FP16_OVFL"b1""b2"WGP_MODE"b1"MEM_ORDERED"b1"FWD_PROGRESS"b1}"u32All"I"i32All"i"f32All"f)"COMPUTE_PGM_RSRC2"(COMPUTE_PGM_RSRC2="bits"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"TGID_X_EN"b1"TGID_Y_EN"b1"TGID_Z_EN"b1"TG_SIZE_EN"b1"TIDIG_COMP_CNT"b2"EXCP_EN_MSB"b2"LDS_SIZE"b9"EXCP_EN"b7""b1}"bitfields"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"TGID_X_EN"b1"TGID_Y_EN"b1"TGID_Z_EN"b1"TG_SIZE_EN"b1"TIDIG_COMP_CNT"b2"EXCP_EN_MSB"b2"LDS_SIZE"b9"EXCP_EN"b7""b1}"u32All"I"i32All"i"f32All"f)"COMPUTE_PGM_RSRC3"(COMPUTE_PGM_RSRC3="bits"{?="SHARED_VGPR_CNT"b4""b28}"bitfields"{?="SHARED_VGPR_CNT"b4""b28}"u32All"I"i32All"i"f32All"f)"COMPUTE_RESOURCE_LIMITS"(COMPUTE_RESOURCE_LIMITS="bits"{?="WAVES_PER_SH"b10""b2"TG_PER_CU"b4"LOCK_THRESHOLD"b6"SIMD_DEST_CNTL"b1"FORCE_SIMD_DIST"b1"CU_GROUP_COUNT"b3""b5}"bitfields"{?="WAVES_PER_SH"b10""b2"TG_PER_CU"b4"LOCK_THRESHOLD"b6"SIMD_DEST_CNTL"b1"FORCE_SIMD_DIST"b1"CU_GROUP_COUNT"b3""b5}"u32All"I"i32All"i"f32All"f)"COMPUTE_DESTINATION_EN_SE0"(COMPUTE_DESTINATION_EN_SE0="bits"{?="CU_EN"b32}"bitfields"{?="CU_EN"b32}"u32All"I"i32All"i"f32All"f)"COMPUTE_DESTINATION_EN_SE1"(COMPUTE_DESTINATION_EN_SE1="bits"{?="CU_EN"b32}"bitfields"{?="CU_EN"b32}"u32All"I"i32All"i"f32All"f)"COMPUTE_TMPRING_SIZE"(COMPUTE_TMPRING_SIZE="bits"{?="WAVES"b12"WAVESIZE"b13""b7}"bitfields"{?="WAVES"b12"WAVESIZE"b13""b7}"u32All"I"i32All"i"f32All"f)"COMPUTE_DESTINATION_EN_SE2"(COMPUTE_DESTINATION_EN_SE2="bits"{?="CU_EN"b32}"bitfields"{?="CU_EN"b32}"u32All"I"i32All"i"f32All"f)"COMPUTE_DESTINATION_EN_SE3"(COMPUTE_DESTINATION_EN_SE3="bits"{?="CU_EN"b32}"bitfields"{?="CU_EN"b32}"u32All"I"i32All"i"f32All"f)}"libs"{vector<GFXAAMD_MTLLibrary *, std::allocator<GFXAAMD_MTLLibrary *>>="__begin_"^@"__end_"^@"__end_cap_"{__compressed_pair<GFXAAMD_MTLLibrary **, std::allocator<GFXAAMD_MTLLibrary *>>="__value_"^@}}"entryHwShaderRef"{AMDPPMemBlockRec=""(?="host"^{AMDPPMemObjRec}"hostHeader"^{AMDPPMemObjHeaderRec})"offset"I"dataSize"I"prev"^{AMDPPMemBlockRec}"next"^{AMDPPMemBlockRec}}"fHandlesMap"{map<std::string, GFXAAMD_MtlFunctionHandle *, std::less<std::string>, std::allocator<std::pair<const std::string, GFXAAMD_MtlFunctionHandle *>>>="__tree_"{__tree<std::__value_type<std::string, GFXAAMD_MtlFunctionHandle *>, std::__map_value_compare<std::string, std::__value_type<std::string, GFXAAMD_MtlFunctionHandle *>, std::less<std::string>>, std::allocator<std::__value_type<std::string, GFXAAMD_MtlFunctionHandle *>>>="__begin_node_"^v"__pair1_"{__compressed_pair<std::__tree_end_node<std::__tree_node_base<void *> *>, std::allocator<std::__tree_node<std::__value_type<std::string, GFXAAMD_MtlFunctionHandle *>, void *>>>="__value_"{__tree_end_node<std::__tree_node_base<void *> *>="__left_"^v}}"__pair3_"{__compressed_pair<unsigned long, std::__map_value_compare<std::string, std::__value_type<std::string, GFXAAMD_MtlFunctionHandle *>, std::less<std::string>>>="__value_"Q}}}"vFunctionList"@"NSMutableArray""mtlApiRelocations"@"NSMutableArray""supportAddingBinaryFunctions"B"usesRaytracing"B"usesHWRTScratch"B"usesHWRTDebug"B"maxStackCallDepth"I"psoAllocatedSize"Q"scratchParams"{?="scratchBufferSizeLimit"Q"threadsPerWave"I"maxWavesPerCU"I"numCU"I"scratchSizeDwordsPerThread"I"dwordsPerWaveSizeGranularity"I"scratchBufferSizeGranularity"I"maxPerWaveBufferDwordsSize"I"simdsPerCU"I"maxSGPRPerSIMD"I"maxVGPRPerSIMD"I"maxLDS"I"kernelSGPRs"I"kernelVGPRs"I"kernelLDS"I"maxThreadsPerTG"I}} @ 264 (size 656)
  ivar maxTotalThreadsPerThreadgroup : Q @ 920 (size 8)
  ivar threadExecutionWidth : Q @ 928 (size 8)
  ivar staticThreadgroupMemoryLength : Q @ 936 (size 8)
  instance methods (14):
    - dealloc  : v16@0:8  imp=0x7ffb08cc04e9
    - .cxx_destruct  : v16@0:8  imp=0x7ffb08cc0ca7
    - .cxx_construct  : @16@0:8  imp=0x7ffb08cc0cff
    - uniqueIdentifier  : Q16@0:8  imp=0x7ffb08cc0994
    - allocatedSize  : Q16@0:8  imp=0x7ffb08cc09c1
    - functionHandleWithFunction:  : @24@0:8@16  imp=0x7ffb08cbfd41
    - maxTotalThreadsPerThreadgroup  : Q16@0:8  imp=0x7ffb08cc0c74
    - newComputePipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ffb08cc0130
    - newIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb08cc09d6
    - resourceIndex  : Q16@0:8  imp=0x7ffb08cc09a9
    - staticThreadgroupMemoryLength  : Q16@0:8  imp=0x7ffb08cc0c96
    - threadExecutionWidth  : Q16@0:8  imp=0x7ffb08cc0c85
    - initHwShRegs:  : v24@0:8@16  imp=0x7ffb08cc07e3
    - initWithDevice:pipelineDescriptor:computeVariant:shaderSource:  : @44@0:8@16@24@32i40  imp=0x7ffb08cbe75c

## GFX10_MtlComputeVariant : GFXAAMD_MtlComputeVariant

- address: 0x7ffb434b2cd8  ro: 0x7ffb4130d1c0
- instance size: 912  ivar start: 608  flags: 0x10
  ivar m_gfx10_members : {GFX10_ComputeVariantMembersRec="computeKernel"{GFX10_HwShaderCommonRec="hwShaderRef"{AMDPPMemBlockRec=""(?="host"^{AMDPPMemObjRec}"hostHeader"^{AMDPPMemObjHeaderRec})"offset"I"dataSize"I"prev"^{AMDPPMemBlockRec}"next"^{AMDPPMemBlockRec}}"userDataElements"[16(?=""{?="startRegDiv2"b4"dataClass"b8"apiSlot"b8"numRegsLog2"b2"reserved"b10}"u32All"I)]"extUserDataElements"[16(?=""{?="startRegDiv2"b4"dataClass"b8"apiSlot"b8"numRegsLog2"b2"reserved"b10}"u32All"I)]"scratchSize"I"textureUsage"[4Q]"dirtyBuffers"[1I]"numSGPRs"S"numVGPRs"S"usesRoData"I"rodataOffset"I"lastUsedReserved"S"roDataUserReg"C"internalGlobalTableReg"C"constantSamplerBitmasks"^Q"constantSamplerSrds"^I"constantSamplerCount"Q"uniqueId"I"lastUsedTexRsrc"b7"lastUsedSampler"b4"lastUsedBuffer"b7"lastUsedBufferStride"b7"lastUsedLDS"b7"numUserDataElements"b4"numExtUserDataElements"b4"apiStage"b3"hwStage"b3"roDataIsTable_UNUSED"b1"usesInternalGlobalTable"b1"usingHwWaveSize32"b1"usesAmplification"b1"usesRaytracing"b1"reserved"b13}"compute_pgm_rsrc1"I"compute_pgm_rsrc2"I"compute_pgm_rsrc3"I"orderedAppendEnable"I"threadExecutionWidth"I"enable_sgpr_dispatch_ptr"B"enable_sgpr_private_segment_buffer"B"lib"@"GFX10_MTLLibrary""device"@"GFX10_MtlDevice"} @ 608 (size 304)
  instance methods (6):
    - dealloc  : v16@0:8  imp=0x7ffb08cb6552
    - initWithCompilerOutput:device:ppMemMgr:pipelineStatisticsOutput:  : @48@0:8@16@24^{AMDPPMemMgrRec=@{_opaque_pthread_mutex_t=q[56c]}^{AMDPPMemObjRec}{?=b1b1b1b1b28}III}32@40  imp=0x7ffb08cb5bc0
    - initWithCodeObject:codeObjectInfo:device:ppMemMgr:readOnlyArgs:  : @52@0:8@16^{AMD_HSACodeObjectInfoRec=IIIII^IIIIBBBBB}24@32^{AMDPPMemMgrRec=@{_opaque_pthread_mutex_t=q[56c]}^{AMDPPMemObjRec}{?=b1b1b1b1b28}III}40B48  imp=0x7ffb08cb6289
    - dumpVariantState  : v16@0:8  imp=0x7ffb08cb6261
    - initWithCodeObject:codeObjectInfo:device:ppMemMgr:  : @48@0:8@16^{AMD_HSACodeObjectInfoRec=IIIII^IIIIBBBBB}24@32^{AMDPPMemMgrRec=@{_opaque_pthread_mutex_t=q[56c]}^{AMDPPMemObjRec}{?=b1b1b1b1b28}III}40  imp=0x7ffb08cb6267
    - pipelinePerformanceStatisticsWithCompileTimeOutput:  : @24@0:8@16  imp=0x7ffb08cb65c1

## GFX10_MtlCounterSet : GFXAAMD_MtlCounterSet

- address: 0x7ffb434b2aa8  ro: 0x7ffb4130c130
- instance size: 152  ivar start: 56  flags: 0x10
  ivar _gfx10 : {GFX10_CounterSetMembersRec="counterAttribs"^(AMDMtlCounterAttributes)"hwCounters"^{GFX10_HwPerfCounters}"cgRefClkFreq"I"resolveIsa"^I"resolveBytes"I"programRsrc1"I"programRsrc2"I"programRsrc3"I"controlDwords"[10I]"numControlDwords"b8"firstUserDataReg"b4"usesTable"b1"unused"b19} @ 56 (size 96)
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ffb08ca082b
    - initStageUtilWithDevice:  : @24@0:8@16  imp=0x7ffb08c9f3b3
    - initStatisticWithDevice:  : @24@0:8@16  imp=0x7ffb08ca011d
    - initTimestampWithDevice:  : @24@0:8@16  imp=0x7ffb08c9f22f
  class methods (1):
    - allocCounterSets:  : @24@0:8@16  imp=0x7ffb08ca0895

## GFX10_MtlDepthStencilState : _MTLDepthStencilState

- address: 0x7ffb434b2b98  ro: 0x7ffb4130c780
- instance size: 40  ivar start: 24  flags: 0x10
  ivar m_members : {GFX10_DepthStencilStateMembersRec="depthStencilHwCtxRegs"{GFX10_DepthStencilHwCtxRegsRec="DB_STENCIL_CONTROL"(DB_STENCIL_CONTROL="bits"{?="STENCILFAIL"b4"STENCILZPASS"b4"STENCILZFAIL"b4"STENCILFAIL_BF"b4"STENCILZPASS_BF"b4"STENCILZFAIL_BF"b4""b8}"bitfields"{?="STENCILFAIL"b4"STENCILZPASS"b4"STENCILZFAIL"b4"STENCILFAIL_BF"b4"STENCILZPASS_BF"b4"STENCILZFAIL_BF"b4""b8}"u32All"I"i32All"i"f32All"f)"DB_STENCILREFMASK"(DB_STENCILREFMASK="bits"{?="STENCILTESTVAL"b8"STENCILMASK"b8"STENCILWRITEMASK"b8"STENCILOPVAL"b8}"bitfields"{?="STENCILTESTVAL"b8"STENCILMASK"b8"STENCILWRITEMASK"b8"STENCILOPVAL"b8}"u32All"I"i32All"i"f32All"f)"DB_STENCILREFMASK_BF"(DB_STENCILREFMASK_BF="bits"{?="STENCILTESTVAL_BF"b8"STENCILMASK_BF"b8"STENCILWRITEMASK_BF"b8"STENCILOPVAL_BF"b8}"bitfields"{?="STENCILTESTVAL_BF"b8"STENCILMASK_BF"b8"STENCILWRITEMASK_BF"b8"STENCILOPVAL_BF"b8}"u32All"I"i32All"i"f32All"f)"DB_DEPTH_CONTROL"(DB_DEPTH_CONTROL="bits"{?="STENCIL_ENABLE"b1"Z_ENABLE"b1"Z_WRITE_ENABLE"b1"DEPTH_BOUNDS_ENABLE"b1"ZFUNC"b3"BACKFACE_ENABLE"b1"STENCILFUNC"b3""b9"STENCILFUNC_BF"b3""b7"ENABLE_COLOR_WRITES_ON_DEPTH_FAIL"b1"DISABLE_COLOR_WRITES_ON_DEPTH_PASS"b1}"bitfields"{?="STENCIL_ENABLE"b1"Z_ENABLE"b1"Z_WRITE_ENABLE"b1"DEPTH_BOUNDS_ENABLE"b1"ZFUNC"b3"BACKFACE_ENABLE"b1"STENCILFUNC"b3""b9"STENCILFUNC_BF"b3""b7"ENABLE_COLOR_WRITES_ON_DEPTH_FAIL"b1"DISABLE_COLOR_WRITES_ON_DEPTH_PASS"b1}"u32All"I"i32All"i"f32All"f)}} @ 24 (size 16)
  property label : T@"NSString",R
  property device : T@"<MTLDevice>",R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (1):
    - initWithDevice:depthStencilDescriptor:  : @32@0:8@16@24  imp=0x7ffb08ca56e8

## GFX10_MtlDevice : GFXAAMD_MtlDevice

- address: 0x7ffb434b2f08  ro: 0x7ffb4130f010
- instance size: 66480  ivar start: 55440  flags: 0x10
  ivar m_members : {GFX10_DeviceMembersRec="hwInfo"{GFX10_HwInfoRec="common"{AMDCommonHwInfoRec="gpuFamily"I"gfxIPVersion"I"rtIPVersion"I"asicID"I"asicRev"I"vramSize"I"vramBitWidth"I"cgRefClkFreq"I"refClkFreq"I"sysClkFreq"I"memClkFreq"I"uCodeVersionPFP"I"uCodeVersionME"I"uCodeVersionCE"I"uCodeVersionSDMA0"I"uCodeVersionSDMA1"I""(?="activeCUMask"[4I]"activeCUMasks"[4[2I]])"numComputeUnits"I"totalNumComputeUnits"I"numWavesPerSIMD"I"numPhysicalSGPRsPerSIMD"I"numPhysicalVGPRsPerSIMD"I"numRasterBackEnds"I"numShaderEngines"I"activeShaderEngineMask"I"numShaderArrays"I"numGsWavesPerVGT"I"numOffChipLdsBuffersPerSE"I"numParameterCacheLines"I"numTCC"I"numSDP"I"numSDMAEngines"I"firstActiveCUIdx"I"usesHBM"b1"supportsRBPlus"b1"supportsCMask"b1"supportsFMask"b1"isMobile"b1"isAPU"b1"isValid"b1"reserved"b25}"gbAddrConfig"I"spiVsLateAllocLimit"I"gePcAllocNumPcLines"I"paScTileSteeringOverrideEnable"I"maxNumCUsPossible"I"maxNumRBsPossible"I"maxNumSEsPossible"I"maxNumSAsPossible"I"nextActiveCUIdx"I"tessFactorBufferDwSize"I"chip"{?="isNavi10"b1"isNavi12"b1"isNavi14"b1"isNavi21"b1"isNavi22"b1"isNavi23"b1"isUnknownGFX10"b1"isGFX10Family"b1"isNavi1xBased"b1"isNavi2xBased"b1"supportsVRS"b1"supportsMALL"b1"supportsVARSwizzleMode"b1"supportsLegacyPipeline"b1"supportsVsLateAlloc"b1"forceOffVsLateAlloc"b1"forceOffNGGMode"b1"hasLinearTexAlignLimits"b1"reserved"b14}"hwWorkArounds"{GFX10_HwWorkAroundsRec="cbDCCOverwriteCombiner"b1"cbFMaskNoFetchOpt"b1"cbCompressedShaderReadsBroken"b1"dbZMaskUninitialized"b1"dbTcpStencilMimapAddrMismatch"b1"dbTwoPlanesIterate256"b1"geSmallTFBufferNumPatches"b1"geFlushOnNGGToLegacySwitch"b1"geTessAddrTranslation"b1"geTFParamZeroWhenNoTess"b1"geNggHWTessReuseCheck"b1"geNggSubGroupCulling"b1"geLegacyTessRelativeIndexWrong"b1"geVgtDmaMaxSizeIsZero"b1"geNggClampVertGroupSize"b1"geNGGPaCsbInputFifo"b1"geVgtLegacyGsCutMode"b1"sqPrefetchSafeBranch"b1"sqPrefetchForwardBranch"b1"sqPrefetchForwardBranchDW64"b1"sqVMemThrottle"b1"sqLdsVMemNotWaiting"b1"sqSMemWarHazard"b1"sqDenormModeWarHazard"b1"sqNsaAndClauseCanHang"b1"sqNsaCannotFollowWriteLane"b1"sqMimgNsaUnderflow"b1"taOverlapPitchWithDepth"b1"reserved"b4}}"rsrcMgrStack"^^{GFX10_RsrcMgrRec}"rsrcMgrStackTop"I"rsrcMgrStackSize"I"rsrcMgrStackLock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}"staticHwCtxRegs"{GFX10_StaticHwCtxRegsRec="CB_DCC_CONTROL"(CB_DCC_CONTROL="bits"{?="OVERWRITE_COMBINER_DISABLE"b1""b1"OVERWRITE_COMBINER_WATERMARK"b5""b1"DISABLE_CONSTANT_ENCODE_AC01"b1"DISABLE_CONSTANT_ENCODE_SINGLE"b1"DISABLE_CONSTANT_ENCODE_REG"b1""b1"DISABLE_ELIMFC_SKIP_OF_AC01"b1"DISABLE_ELIMFC_SKIP_OF_SINGLE"b1"ENABLE_ELIMFC_SKIP_OF_REG"b1""b17}"bitfields"{?="OVERWRITE_COMBINER_DISABLE"b1""b1"OVERWRITE_COMBINER_WATERMARK"b5""b1"DISABLE_CONSTANT_ENCODE_AC01"b1"DISABLE_CONSTANT_ENCODE_SINGLE"b1"DISABLE_CONSTANT_ENCODE_REG"b1""b1"DISABLE_ELIMFC_SKIP_OF_AC01"b1"DISABLE_ELIMFC_SKIP_OF_SINGLE"b1"ENABLE_ELIMFC_SKIP_OF_REG"b1""b17}"u32All"I"i32All"i"f32All"f)"CB_COVERAGE_OUT_CONTROL"(CB_COVERAGE_OUT_CONTROL="bits"{?="COVERAGE_OUT_ENABLE"b1"COVERAGE_OUT_MRT"b3"COVERAGE_OUT_CHANNEL"b2""b2"COVERAGE_OUT_SAMPLES"b4""b20}"bitfields"{?="COVERAGE_OUT_ENABLE"b1"COVERAGE_OUT_MRT"b3"COVERAGE_OUT_CHANNEL"b2""b2"COVERAGE_OUT_SAMPLES"b4""b20}"u32All"I"i32All"i"f32All"f)"DB_RENDER_CONTROL"(DB_RENDER_CONTROL="bits"{?="DEPTH_CLEAR_ENABLE"b1"STENCIL_CLEAR_ENABLE"b1"DEPTH_COPY"b1"STENCIL_COPY"b1"RESUMMARIZE_ENABLE"b1"STENCIL_COMPRESS_DISABLE"b1"DEPTH_COMPRESS_DISABLE"b1"COPY_CENTROID"b1"COPY_SAMPLE"b4"DECOMPRESS_ENABLE"b1""b19}"bitfields"{?="DEPTH_CLEAR_ENABLE"b1"STENCIL_CLEAR_ENABLE"b1"DEPTH_COPY"b1"STENCIL_COPY"b1"RESUMMARIZE_ENABLE"b1"STENCIL_COMPRESS_DISABLE"b1"DEPTH_COMPRESS_DISABLE"b1"COPY_CENTROID"b1"COPY_SAMPLE"b4"DECOMPRESS_ENABLE"b1""b19}"gfx10_3"{?=""b13"PS_INVOKE_DISABLE"b1""b18}"u32All"I"i32All"i"f32All"f)"DB_DEPTH_BOUNDS_MIN"(DB_DEPTH_BOUNDS_MIN="bits"{?="MIN"b32}"bitfields"{?="MIN"b32}"u32All"I"i32All"i"f32All"f)"DB_DEPTH_BOUNDS_MAX"(DB_DEPTH_BOUNDS_MAX="bits"{?="MAX"b32}"bitfields"{?="MAX"b32}"u32All"I"i32All"i"f32All"f)"DB_SRESULTS_COMPARE_STATE0"(DB_SRESULTS_COMPARE_STATE0="bits"{?="COMPAREFUNC0"b3""b1"COMPAREVALUE0"b8"COMPAREMASK0"b8""b4"ENABLE0"b1""b7}"bitfields"{?="COMPAREFUNC0"b3""b1"COMPAREVALUE0"b8"COMPAREMASK0"b8""b4"ENABLE0"b1""b7}"u32All"I"i32All"i"f32All"f)"DB_SRESULTS_COMPARE_STATE1"(DB_SRESULTS_COMPARE_STATE1="bits"{?="COMPAREFUNC1"b3""b1"COMPAREVALUE1"b8"COMPAREMASK1"b8""b4"ENABLE1"b1""b7}"bitfields"{?="COMPAREFUNC1"b3""b1"COMPAREVALUE1"b8"COMPAREMASK1"b8""b4"ENABLE1"b1""b7}"u32All"I"i32All"i"f32All"f)"GE_NGG_SUBGRP_CNTL"(GE_NGG_SUBGRP_CNTL="bits"{?="PRIM_AMP_FACTOR"b9"THDS_PER_SUBGRP"b9""b14}"bitfields"{?="PRIM_AMP_FACTOR"b9"THDS_PER_SUBGRP"b9""b14}"u32All"I"i32All"i"f32All"f)"PA_SC_WINDOW_OFFSET"(PA_SC_WINDOW_OFFSET="bits"{?="WINDOW_X_OFFSET"b16"WINDOW_Y_OFFSET"b16}"bitfields"{?="WINDOW_X_OFFSET"b16"WINDOW_Y_OFFSET"b16}"u32All"I"i32All"i"f32All"f)"PA_SC_CLIPRECT_RULE"(PA_SC_CLIPRECT_RULE="bits"{?="CLIP_RULE"b16""b16}"bitfields"{?="CLIP_RULE"b16""b16}"u32All"I"i32All"i"f32All"f)"PA_SC_EDGERULE"(PA_SC_EDGERULE="bits"{?="ER_TRI"b4"ER_POINT"b4"ER_RECT"b4"ER_LINE_LR"b6"ER_LINE_RL"b6"ER_LINE_TB"b4"ER_LINE_BT"b4}"bitfields"{?="ER_TRI"b4"ER_POINT"b4"ER_RECT"b4"ER_LINE_LR"b6"ER_LINE_RL"b6"ER_LINE_TB"b4"ER_LINE_BT"b4}"u32All"I"i32All"i"f32All"f)"PA_SU_HARDWARE_SCREEN_OFFSET"(PA_SU_HARDWARE_SCREEN_OFFSET="bits"{?="HW_SCREEN_OFFSET_X"b9""b7"HW_SCREEN_OFFSET_Y"b9""b7}"bitfields"{?="HW_SCREEN_OFFSET_X"b9""b7"HW_SCREEN_OFFSET_Y"b9""b7}"u32All"I"i32All"i"f32All"f)"PA_SC_TILE_STEERING_OVERRIDE"(PA_SC_TILE_STEERING_OVERRIDE="bits"{?="ENABLE"b1"NUM_SE"b2""b2"NUM_RB_PER_SE"b2""b5"NUM_SC"b2""b2"NUM_RB_PER_SC"b2""b14}"bitfields"{?="ENABLE"b1"NUM_SE"b2""b2"NUM_RB_PER_SE"b2""b5"NUM_SC"b2""b2"NUM_RB_PER_SC"b2""b14}"gfx10_1"{?=""b20"NUM_PACKER_PER_SC"b1""b11}"gfx10_3"{?=""b20"NUM_PACKER_PER_SC"b2""b10}"u32All"I"i32All"i"f32All"f)"PA_CL_VTE_CNTL"(PA_CL_VTE_CNTL="bits"{?="VPORT_X_SCALE_ENA"b1"VPORT_X_OFFSET_ENA"b1"VPORT_Y_SCALE_ENA"b1"VPORT_Y_OFFSET_ENA"b1"VPORT_Z_SCALE_ENA"b1"VPORT_Z_OFFSET_ENA"b1""b2"VTX_XY_FMT"b1"VTX_Z_FMT"b1"VTX_W0_FMT"b1"PERFCOUNTER_REF"b1""b20}"bitfields"{?="VPORT_X_SCALE_ENA"b1"VPORT_X_OFFSET_ENA"b1"VPORT_Y_SCALE_ENA"b1"VPORT_Y_OFFSET_ENA"b1"VPORT_Z_SCALE_ENA"b1"VPORT_Z_OFFSET_ENA"b1""b2"VTX_XY_FMT"b1"VTX_Z_FMT"b1"VTX_W0_FMT"b1"PERFCOUNTER_REF"b1""b20}"u32All"I"i32All"i"f32All"f)"PA_CL_NANINF_CNTL"(PA_CL_NANINF_CNTL="bits"{?="VTE_XY_INF_DISCARD"b1"VTE_Z_INF_DISCARD"b1"VTE_W_INF_DISCARD"b1"VTE_0XNANINF_IS_0"b1"VTE_XY_NAN_RETAIN"b1"VTE_Z_NAN_RETAIN"b1"VTE_W_NAN_RETAIN"b1"VTE_W_RECIP_NAN_IS_0"b1"VS_XY_NAN_TO_INF"b1"VS_XY_INF_RETAIN"b1"VS_Z_NAN_TO_INF"b1"VS_Z_INF_RETAIN"b1"VS_W_NAN_TO_INF"b1"VS_W_INF_RETAIN"b1"VS_CLIP_DIST_INF_DISCARD"b1""b5"VTE_NO_OUTPUT_NEG_0"b1""b11}"bitfields"{?="VTE_XY_INF_DISCARD"b1"VTE_Z_INF_DISCARD"b1"VTE_W_INF_DISCARD"b1"VTE_0XNANINF_IS_0"b1"VTE_XY_NAN_RETAIN"b1"VTE_Z_NAN_RETAIN"b1"VTE_W_NAN_RETAIN"b1"VTE_W_RECIP_NAN_IS_0"b1"VS_XY_NAN_TO_INF"b1"VS_XY_INF_RETAIN"b1"VS_Z_NAN_TO_INF"b1"VS_Z_INF_RETAIN"b1"VS_W_NAN_TO_INF"b1"VS_W_INF_RETAIN"b1"VS_CLIP_DIST_INF_DISCARD"b1""b5"VTE_NO_OUTPUT_NEG_0"b1""b11}"u32All"I"i32All"i"f32All"f)"PA_SU_SMALL_PRIM_FILTER_CNTL"(PA_SU_SMALL_PRIM_FILTER_CNTL="bits"{?="SMALL_PRIM_FILTER_ENABLE"b1"TRIANGLE_FILTER_DISABLE"b1"LINE_FILTER_DISABLE"b1"POINT_FILTER_DISABLE"b1"RECTANGLE_FILTER_DISABLE"b1""b1"SC_1XMSAA_COMPATIBLE_DISABLE"b1""b25}"bitfields"{?="SMALL_PRIM_FILTER_ENABLE"b1"TRIANGLE_FILTER_DISABLE"b1"LINE_FILTER_DISABLE"b1"POINT_FILTER_DISABLE"b1"RECTANGLE_FILTER_DISABLE"b1""b1"SC_1XMSAA_COMPATIBLE_DISABLE"b1""b25}"u32All"I"i32All"i"f32All"f)"PA_CL_NGG_CNTL"(PA_CL_NGG_CNTL="bits"{?="VERTEX_REUSE_OFF"b1"INDEX_BUF_EDGE_FLAG_ENA"b1""b30}"bitfields"{?="VERTEX_REUSE_OFF"b1"INDEX_BUF_EDGE_FLAG_ENA"b1""b30}"gfx10_3"{?=""b2"VERTEX_REUSE_DEPTH"b8""b22}"u32All"I"i32All"i"f32All"f)"PA_SU_OVER_RASTERIZATION_CNTL"(PA_SU_OVER_RASTERIZATION_CNTL="bits"{?="DISCARD_0_AREA_TRIANGLES"b1"DISCARD_0_AREA_LINES"b1"DISCARD_0_AREA_POINTS"b1"DISCARD_0_AREA_RECTANGLES"b1"USE_PROVOKING_ZW"b1""b27}"bitfields"{?="DISCARD_0_AREA_TRIANGLES"b1"DISCARD_0_AREA_LINES"b1"DISCARD_0_AREA_POINTS"b1"DISCARD_0_AREA_RECTANGLES"b1"USE_PROVOKING_ZW"b1""b27}"u32All"I"i32All"i"f32All"f)"PA_STEREO_CNTL"(PA_STEREO_CNTL="bits"{?=""b1"STEREO_MODE"b4"RT_SLICE_MODE"b3"RT_SLICE_OFFSET"b4""b4"VP_ID_MODE"b3"VP_ID_OFFSET"b4""b1"FSR_MODE"b2"FSR_OFFSET"b2""b4}"bitfields"{?=""b1"STEREO_MODE"b4"RT_SLICE_MODE"b3"RT_SLICE_OFFSET"b4""b4"VP_ID_MODE"b3"VP_ID_OFFSET"b4""b1"FSR_MODE"b2"FSR_OFFSET"b2""b4}"u32All"I"i32All"i"f32All"f)"PA_SU_POINT_SIZE"(PA_SU_POINT_SIZE="bits"{?="HEIGHT"b16"WIDTH"b16}"bitfields"{?="HEIGHT"b16"WIDTH"b16}"u32All"I"i32All"i"f32All"f)"PA_SU_POINT_MINMAX"(PA_SU_POINT_MINMAX="bits"{?="MIN_SIZE"b16"MAX_SIZE"b16}"bitfields"{?="MIN_SIZE"b16"MAX_SIZE"b16}"u32All"I"i32All"i"f32All"f)"PA_SC_LINE_STIPPLE"(PA_SC_LINE_STIPPLE="bits"{?="LINE_PATTERN"b16"REPEAT_COUNT"b8""b4"PATTERN_BIT_ORDER"b1"AUTO_RESET_CNTL"b2""b1}"bitfields"{?="LINE_PATTERN"b16"REPEAT_COUNT"b8""b4"PATTERN_BIT_ORDER"b1"AUTO_RESET_CNTL"b2""b1}"u32All"I"i32All"i"f32All"f)"PA_SC_CENTROID_PRIORITY_0"(PA_SC_CENTROID_PRIORITY_0="bits"{?="DISTANCE_0"b4"DISTANCE_1"b4"DISTANCE_2"b4"DISTANCE_3"b4"DISTANCE_4"b4"DISTANCE_5"b4"DISTANCE_6"b4"DISTANCE_7"b4}"bitfields"{?="DISTANCE_0"b4"DISTANCE_1"b4"DISTANCE_2"b4"DISTANCE_3"b4"DISTANCE_4"b4"DISTANCE_5"b4"DISTANCE_6"b4"DISTANCE_7"b4}"u32All"I"i32All"i"f32All"f)"PA_SC_CENTROID_PRIORITY_1"(PA_SC_CENTROID_PRIORITY_1="bits"{?="DISTANCE_8"b4"DISTANCE_9"b4"DISTANCE_10"b4"DISTANCE_11"b4"DISTANCE_12"b4"DISTANCE_13"b4"DISTANCE_14"b4"DISTANCE_15"b4}"bitfields"{?="DISTANCE_8"b4"DISTANCE_9"b4"DISTANCE_10"b4"DISTANCE_11"b4"DISTANCE_12"b4"DISTANCE_13"b4"DISTANCE_14"b4"DISTANCE_15"b4}"u32All"I"i32All"i"f32All"f)"PA_SC_LINE_CNTL"(PA_SC_LINE_CNTL="bits"{?=""b9"EXPAND_LINE_WIDTH"b1"LAST_PIXEL"b1"PERPENDICULAR_ENDCAP_ENA"b1"DX10_DIAMOND_TEST_ENA"b1"EXTRA_DX_DY_PRECISION"b1""b18}"bitfields"{?=""b9"EXPAND_LINE_WIDTH"b1"LAST_PIXEL"b1"PERPENDICULAR_ENDCAP_ENA"b1"DX10_DIAMOND_TEST_ENA"b1"EXTRA_DX_DY_PRECISION"b1""b18}"u32All"I"i32All"i"f32All"f)"PA_SU_VTX_CNTL"(PA_SU_VTX_CNTL="bits"{?="PIX_CENTER"b1"ROUND_MODE"b2"QUANT_MODE"b3""b26}"bitfields"{?="PIX_CENTER"b1"ROUND_MODE"b2"QUANT_MODE"b3""b26}"u32All"I"i32All"i"f32All"f)"PA_SC_CONSERVATIVE_RASTERIZATION_CNTL"(PA_SC_CONSERVATIVE_RASTERIZATION_CNTL="bits"{?="OVER_RAST_ENABLE"b1"OVER_RAST_SAMPLE_SELECT"b4"UNDER_RAST_ENABLE"b1"UNDER_RAST_SAMPLE_SELECT"b4"PBB_UNCERTAINTY_REGION_ENABLE"b1"ZMM_TRI_EXTENT"b1"ZMM_TRI_OFFSET"b1"OVERRIDE_OVER_RAST_INNER_TO_NORMAL"b1"OVERRIDE_UNDER_RAST_INNER_TO_NORMAL"b1"DEGENERATE_OVERRIDE_INNER_TO_NORMAL_DISABLE"b1"UNCERTAINTY_REGION_MODE"b2"OUTER_UNCERTAINTY_EDGERULE_OVERRIDE"b1"INNER_UNCERTAINTY_EDGERULE_OVERRIDE"b1"NULL_SQUAD_AA_MASK_ENABLE"b1"COVERAGE_AA_MASK_ENABLE"b1"PREZ_AA_MASK_ENABLE"b1"POSTZ_AA_MASK_ENABLE"b1"CENTROID_SAMPLE_OVERRIDE"b1"UNCERTAINTY_REGION_MULT"b2"UNCERTAINTY_REGION_PBB_MULT"b2""b3}"bitfields"{?="OVER_RAST_ENABLE"b1"OVER_RAST_SAMPLE_SELECT"b4"UNDER_RAST_ENABLE"b1"UNDER_RAST_SAMPLE_SELECT"b4"PBB_UNCERTAINTY_REGION_ENABLE"b1"ZMM_TRI_EXTENT"b1"ZMM_TRI_OFFSET"b1"OVERRIDE_OVER_RAST_INNER_TO_NORMAL"b1"OVERRIDE_UNDER_RAST_INNER_TO_NORMAL"b1"DEGENERATE_OVERRIDE_INNER_TO_NORMAL_DISABLE"b1"UNCERTAINTY_REGION_MODE"b2"OUTER_UNCERTAINTY_EDGERULE_OVERRIDE"b1"INNER_UNCERTAINTY_EDGERULE_OVERRIDE"b1"NULL_SQUAD_AA_MASK_ENABLE"b1"COVERAGE_AA_MASK_ENABLE"b1"PREZ_AA_MASK_ENABLE"b1"POSTZ_AA_MASK_ENABLE"b1"CENTROID_SAMPLE_OVERRIDE"b1"UNCERTAINTY_REGION_MULT"b2"UNCERTAINTY_REGION_PBB_MULT"b2""b3}"u32All"I"i32All"i"f32All"f)"PA_SC_NGG_MODE_CNTL"(PA_SC_NGG_MODE_CNTL="bits"{?="MAX_DEALLOCS_IN_WAVE"b11""b5"MAX_FPOVS_IN_WAVE"b8""b8}"bitfields"{?="MAX_DEALLOCS_IN_WAVE"b11""b5"MAX_FPOVS_IN_WAVE"b8""b8}"u32All"I"i32All"i"f32All"f)"SX_PS_DOWNCONVERT_CONTROL__GFX10_3"(SX_PS_DOWNCONVERT_CONTROL="bits"{?="MRT0_FMT_MAPPING_DISABLE"b1"MRT1_FMT_MAPPING_DISABLE"b1"MRT2_FMT_MAPPING_DISABLE"b1"MRT3_FMT_MAPPING_DISABLE"b1"MRT4_FMT_MAPPING_DISABLE"b1"MRT5_FMT_MAPPING_DISABLE"b1"MRT6_FMT_MAPPING_DISABLE"b1"MRT7_FMT_MAPPING_DISABLE"b1""b24}"bitfields"{?="MRT0_FMT_MAPPING_DISABLE"b1"MRT1_FMT_MAPPING_DISABLE"b1"MRT2_FMT_MAPPING_DISABLE"b1"MRT3_FMT_MAPPING_DISABLE"b1"MRT4_FMT_MAPPING_DISABLE"b1"MRT5_FMT_MAPPING_DISABLE"b1"MRT6_FMT_MAPPING_DISABLE"b1"MRT7_FMT_MAPPING_DISABLE"b1""b24}"u32All"I"i32All"i"f32All"f)"VGT_MULTI_PRIM_IB_RESET_INDX"(VGT_MULTI_PRIM_IB_RESET_INDX="bits"{?="RESET_INDX"b32}"bitfields"{?="RESET_INDX"b32}"u32All"I"i32All"i"f32All"f)"VGT_GS_PER_VS"(VGT_GS_PER_VS="bits"{?="GS_PER_VS"b4""b28}"bitfields"{?="GS_PER_VS"b4""b28}"u32All"I"i32All"i"f32All"f)"VGT_PRIMITIVEID_RESET"(VGT_PRIMITIVEID_RESET="bits"{?="VALUE"b32}"bitfields"{?="VALUE"b32}"u32All"I"i32All"i"f32All"f)"VGT_DRAW_PAYLOAD_CNTL"(VGT_DRAW_PAYLOAD_CNTL="bits"{?=""b1"EN_REG_RT_INDEX"b1""b1"EN_PRIM_PAYLOAD"b1"EN_DRAW_VP"b1"EN_FSR"b1""b26}"bitfields"{?=""b1"EN_REG_RT_INDEX"b1""b1"EN_PRIM_PAYLOAD"b1"EN_DRAW_VP"b1"EN_FSR"b1""b26}"gfx10_1"{?="OBJPRIM_ID_EN"b1""b1"OBJECT_ID_INST_EN"b1""b29}"gfx10_3"{?=""b6"EN_VRS_RATE"b1""b25}"u32All"I"i32All"i"f32All"f)"VGT_INDEX_PAYLOAD_CNTL__GFX10_1"(VGT_INDEX_PAYLOAD_CNTL="bits"{?="COMPOUND_INDEX_EN"b1""b31}"bitfields"{?="COMPOUND_INDEX_EN"b1""b31}"u32All"I"i32All"i"f32All"f)"VGT_VTX_CNT_EN"(VGT_VTX_CNT_EN="bits"{?="VTX_CNT_EN"b1""b31}"bitfields"{?="VTX_CNT_EN"b1""b31}"u32All"I"i32All"i"f32All"f)"VGT_TESS_DISTRIBUTION"(VGT_TESS_DISTRIBUTION="bits"{?="ACCUM_ISOLINE"b8"ACCUM_TRI"b8"ACCUM_QUAD"b8"DONUT_SPLIT"b5"TRAP_SPLIT"b3}"bitfields"{?="ACCUM_ISOLINE"b8"ACCUM_TRI"b8"ACCUM_QUAD"b8"DONUT_SPLIT"b5"TRAP_SPLIT"b3}"u32All"I"i32All"i"f32All"f)"VGT_STRMOUT_CONFIG"(VGT_STRMOUT_CONFIG="bits"{?="STREAMOUT_0_EN"b1"STREAMOUT_1_EN"b1"STREAMOUT_2_EN"b1"STREAMOUT_3_EN"b1"RAST_STREAM"b3"EN_PRIMS_NEEDED_CNT"b1"RAST_STREAM_MASK"b4""b19"USE_RAST_STREAM_MASK"b1}"bitfields"{?="STREAMOUT_0_EN"b1"STREAMOUT_1_EN"b1"STREAMOUT_2_EN"b1"STREAMOUT_3_EN"b1"RAST_STREAM"b3"EN_PRIMS_NEEDED_CNT"b1"RAST_STREAM_MASK"b4""b19"USE_RAST_STREAM_MASK"b1}"u32All"I"i32All"i"f32All"f)"VGT_STRMOUT_BUFFER_CONFIG"(VGT_STRMOUT_BUFFER_CONFIG="bits"{?="STREAM_0_BUFFER_EN"b4"STREAM_1_BUFFER_EN"b4"STREAM_2_BUFFER_EN"b4"STREAM_3_BUFFER_EN"b4""b16}"bitfields"{?="STREAM_0_BUFFER_EN"b4"STREAM_1_BUFFER_EN"b4"STREAM_2_BUFFER_EN"b4"STREAM_3_BUFFER_EN"b4""b16}"u32All"I"i32All"i"f32All"f)"VGT_VERTEX_REUSE_BLOCK_CNTL"(VGT_VERTEX_REUSE_BLOCK_CNTL="bits"{?="VTX_REUSE_DEPTH"b8""b24}"bitfields"{?="VTX_REUSE_DEPTH"b8""b24}"u32All"I"i32All"i"f32All"f)"VGT_OUT_DEALLOC_CNTL"(VGT_OUT_DEALLOC_CNTL="bits"{?="DEALLOC_DIST"b7""b25}"bitfields"{?="DEALLOC_DIST"b7""b25}"u32All"I"i32All"i"f32All"f)}"staticHwUCfgRegs"{GFX10_StaticHwUCfgRegsRec="GE_MIN_VTX_INDX"(GE_MIN_VTX_INDX="bits"{?="MIN_INDX"b32}"bitfields"{?="MIN_INDX"b32}"u32All"I"i32All"i"f32All"f)"GE_INDX_OFFSET"(GE_INDX_OFFSET="bits"{?="INDX_OFFSET"b32}"bitfields"{?="INDX_OFFSET"b32}"u32All"I"i32All"i"f32All"f)"GE_MAX_VTX_INDX"(GE_MAX_VTX_INDX="bits"{?="MAX_INDX"b32}"bitfields"{?="MAX_INDX"b32}"u32All"I"i32All"i"f32All"f)"GE_STEREO_CNTL"(GE_STEREO_CNTL="bits"{?="RT_SLICE"b3"VIEWPORT"b4"FSR_SELECT"b1"EN_STEREO"b1""b23}"bitfields"{?="RT_SLICE"b3"VIEWPORT"b4"FSR_SELECT"b1"EN_STEREO"b1""b23}"u32All"I"i32All"i"f32All"f)"GE_PC_ALLOC"(GE_PC_ALLOC="bits"{?="OVERSUB_EN"b1"NUM_PC_LINES"b10""b21}"bitfields"{?="OVERSUB_EN"b1"NUM_PC_LINES"b10""b21}"u32All"I"i32All"i"f32All"f)"VGT_INSTANCE_BASE_ID"(VGT_INSTANCE_BASE_ID="bits"{?="INSTANCE_BASE_ID"b32}"bitfields"{?="INSTANCE_BASE_ID"b32}"u32All"I"i32All"i"f32All"f)}"staticHwShRegs"{GFX10_StaticHwShRegsRec="SPI_SHADER_PGM_RSRC4_PS"(SPI_SHADER_PGM_RSRC4_PS="bits"{?="CU_EN"b16""b16}"bitfields"{?="CU_EN"b16""b16}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC3_PS"(SPI_SHADER_PGM_RSRC3_PS="bits"{?="CU_EN"b16"WAVE_LIMIT"b6"LOCK_LOW_THRESHOLD"b4""b6}"bitfields"{?="CU_EN"b16"WAVE_LIMIT"b6"LOCK_LOW_THRESHOLD"b4""b6}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC4_VS"(SPI_SHADER_PGM_RSRC4_VS="bits"{?="CU_EN"b16""b16}"bitfields"{?="CU_EN"b16""b16}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC4_HS"(SPI_SHADER_PGM_RSRC4_HS="bits"{?="CU_EN"b16""b16}"bitfields"{?="CU_EN"b16""b16}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC3_HS"(SPI_SHADER_PGM_RSRC3_HS="bits"{?="WAVE_LIMIT"b6"LOCK_LOW_THRESHOLD"b4"GROUP_FIFO_DEPTH"b6"CU_EN"b16}"bitfields"{?="WAVE_LIMIT"b6"LOCK_LOW_THRESHOLD"b4"GROUP_FIFO_DEPTH"b6"CU_EN"b16}"u32All"I"i32All"i"f32All"f)}"hwPerfCounterInfo"{GFX10_HwPerfCounterInfo="blockInfo"[31{GFX10_HwPerfCounterBlockInfoRec="hwPcBlockId"i"numCounters"I"maxEventId"I"numShaderEngines"I"numShaderArrays"I"numInstances"I"regInfo"[16{GFX10_HwPerfCounterRegInfoRec="perfSel0RegAddr"I"perfSel1RegAddr"I"perfCountLoAddr"I"perfCountHiAddr"I}]"layout"i"totalSampleCount"I"num16BitSpmCounters"I"num32BitSpmCounters"I"numGlobalOnlyCounters"I"numGlobalSharedCounters"I"numGenericSpmModules"I"numGenericLegacyModules"I"numSpmWires"I"spmBlockSelect"I"isCfgStyle"B}]}"lsHsMgr"^{GFX10_LsHsMgrRec}"hwZPassStagingBuffer"@"MTLIOAccelResource""globalRenderStateRsrc"@"MTLIOAccelResource""gfxInheritArgsConstState"^{GFX10_RsrcMgrConstStateRec}"computeInheritArgsConstState"^{GFX10_RsrcMgrConstStateRec}"scratchBufferArray"@"NSMutableArray""globalHWRTScratchBuffer"@"MTLIOAccelResource""globalHWRTInfoBuffer"@"MTLIOAccelResource""colorBinSizeTable"[8{CtoBinSize="cStart"I"binSizeX"S"binSizeY"S}]"depthBinSizeTable"[8{CtoBinSize="cStart"I"binSizeX"S"binSizeY"S}]"numColorBinEntries"I"numDepthBinEntries"I"mpsPlugin"@"GFX10_MPSPlugin""scDylib"^v"internalComputePSOs"[36@"GFXAAMD_MtlComputePipelineState"]"internalPsoLock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}"forceLinearTexCrashOnFail"b1"skipLinearTexCheck"b1"enableHWRayTracing"b1"reserved"b29} @ 55440 (size 11000)
  ivar metalAssertionsEnabled : c @ 66440 (size 1)
  ivar depth24Stencil8PixelFormatSupported : c @ 66441 (size 1)
  ivar programmableSamplePositionsSupported : c @ 66442 (size 1)
  ivar barycentricCoordsSupported : c @ 66443 (size 1)
  ivar maxThreadgroupMemoryLength : Q @ 66448 (size 8)
  ivar maxThreadsPerThreadgroup : {?="width"Q"height"Q"depth"Q} @ 66456 (size 24)
  property supportPriorityBand : Tc,R
  property maxAccelerationStructureTraversalDepth : TQ,R
  property supportsGlobalVariableBindingInDylibs : Tc,R
  property quadDataSharingSupported : Tc,R,GisQuadDataSharingSupported
  property rasterOrderGroupsSupported : Tc,R,GareRasterOrderGroupsSupported
  property float32FilteringSupported : Tc,R,GisFloat32FilteringSupported
  property supportsVertexAmplification : Tc,R
  property maxVertexAmplificationCount : TQ,R
  property maxRasterizationRateLayerCount : TQ,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (115):
    - dealloc  : v16@0:8  imp=0x7ffb08d09b3e
    - vendorName  : @16@0:8  imp=0x7ffb08d0ad1e
    - newIndirectCommandBufferWithDescriptor:maxCommandCount:options:  : @40@0:8@16Q24Q32  imp=0x7ffb08d09a45
    - accelerationStructureSizesWithDescriptor:  : {?=QQQ}24@0:8@16  imp=0x7ffb08d0aaef
    - areBarycentricCoordsSupported  : c16@0:8  imp=0x7ffb08d0d442
    - areProgrammableSamplePositionsSupported  : c16@0:8  imp=0x7ffb08d0d420
    - areRasterOrderGroupsSupported  : c16@0:8  imp=0x7ffb08d06e8f
    - deviceSupportsFeatureSet:  : c24@0:8Q16  imp=0x7ffb08d06e72
    - doubleFPConfig  : Q16@0:8  imp=0x7ffb08d0ad6d
    - familyName  : @16@0:8  imp=0x7ffb08d06fe7
    - featureProfile  : Q16@0:8  imp=0x7ffb08d0ad83
    - getMostCompatibleArchitecture:  : @24@0:8@16  imp=0x7ffb08d0c772
    - halfFPConfig  : Q16@0:8  imp=0x7ffb08d0ad57
    - isCompatibleWithAccelerationStructure:  : c24@0:8{?=II}16  imp=0x7ffb08d0ac42
    - isDepth24Stencil8PixelFormatSupported  : c16@0:8  imp=0x7ffb08d0d40f
    - isFloat32FilteringSupported  : c16@0:8  imp=0x7ffb08d06e9a
    - isMagicMipmapSupported  : c16@0:8  imp=0x7ffb08d0ad36
    - isQuadDataSharingSupported  : c16@0:8  imp=0x7ffb08d06e84
    - maxAccelerationStructureTraversalDepth  : Q16@0:8  imp=0x7ffb08d0d36b
    - maxRasterizationRateLayerCount  : Q16@0:8  imp=0x7ffb08d0a9e6
    - maxThreadgroupMemoryLength  : Q16@0:8  imp=0x7ffb08d0d431
    - maxThreadsPerThreadgroup  : {?=QQQ}16@0:8  imp=0x7ffb08d0d3e3
    - maxVertexAmplificationCount  : Q16@0:8  imp=0x7ffb08d0ae1d
    - metalAssertionsEnabled  : c16@0:8  imp=0x7ffb08d0d3c2
    - minLinearTextureAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ffb08d06ed4
    - minLinearTexturePitchAlignmentForDescriptor:mustMatchExactly:  : Q32@0:8@16^Q24  imp=0x7ffb08d06edf
    - minimumTextureBufferAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ffb08d06f67
    - motionEstimatorCapabilities  : @16@0:8  imp=0x7ffb08d06ea5
    - newAccelerationStructureWithSize:  : @24@0:8Q16  imp=0x7ffb08d0ab47
    - newAccelerationStructureWithSize:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ffb08d0abc0
    - newIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb08d0ac97
    - newRasterizationRateMapWithDescriptor:  : @24@0:8@16  imp=0x7ffb08d0aa16
    - productName  : @16@0:8  imp=0x7ffb08d07032
    - requiresRaytracingEmulation  : c16@0:8  imp=0x7ffb08d0ae37
    - resourcePatchingTypeForResourceType:  : Q24@0:8Q16  imp=0x7ffb08d06da4
    - samplerReductionModeSupport  : Q16@0:8  imp=0x7ffb08d0ad4c
    - setMetalAssertionsEnabled:  : v20@0:8c16  imp=0x7ffb08d0d3d3
    - singleFPConfig  : Q16@0:8  imp=0x7ffb08d0ad62
    - supportPriorityBand  : c16@0:8  imp=0x7ffb08d0ad41
    - supportsCommandBufferJump  : c16@0:8  imp=0x7ffb08d0ad2b
    - supportsDynamicLibraries  : c16@0:8  imp=0x7ffb08d0ad8e
    - supportsFunctionPointers  : c16@0:8  imp=0x7ffb08d0ad99
    - supportsGlobalVariableBindingInDylibs  : c16@0:8  imp=0x7ffb08d0adf1
    - supportsInt64  : c16@0:8  imp=0x7ffb08d0add0
    - supportsMeshShaders  : c16@0:8  imp=0x7ffb08d09b33
    - supportsNativeHardwareFP16  : c16@0:8  imp=0x7ffb08d0ad78
    - supportsPrimitiveMotionBlur  : c16@0:8  imp=0x7ffb08d0addb
    - supportsPullModelInterpolation  : c16@0:8  imp=0x7ffb08d0adba
    - supportsRasterizationRateMapWithLayerCount:  : c24@0:8Q16  imp=0x7ffb08d0a9f1
    - supportsRayTracingMultiLevelInstancing  : c16@0:8  imp=0x7ffb08d0ade6
    - supportsRayTracingTraversalMetrics  : c16@0:8  imp=0x7ffb08d0adfc
    - supportsRaytracing  : c16@0:8  imp=0x7ffb08d0adaf
    - supportsSampleCount:  : c24@0:8Q16  imp=0x7ffb08d06e15
    - supportsShaderBarycentricCoordinates  : c16@0:8  imp=0x7ffb08d0adc5
    - supportsSharedStorageHeapResources  : c16@0:8  imp=0x7ffb08d06e40
    - supportsVertexAmplification  : c16@0:8  imp=0x7ffb08d0ae12
    - supportsVertexAmplificationCount:  : c24@0:8Q16  imp=0x7ffb08d0ae28
    - freeVisibleFunctionKey:keySize:  : v32@0:8^v16Q24  imp=0x7ffb08d0cfe4
    - freeComputeFunctionKey:keySize:  : v32@0:8^v16Q24  imp=0x7ffb08d0b861
    - computeFunctionKeyWithComputePipelineDescriptor:options:keySize:  : ^v40@0:8@16Q24^Q32  imp=0x7ffb08d0ae6c
    - computeVariantWithCompilerOutput:pipelineStatisticsOutput:  : @32@0:8@16@24  imp=0x7ffb08d09697
    - fragmentFunctionKeyWithRenderPipelineDescriptor:options:previousStateVariant:fragmentKeySize:  : ^v48@0:8@16Q24@32^Q40  imp=0x7ffb08d0b87d
    - fragmentVariantWithCompilerOutput:pipelineStatisticsOutput:  : @32@0:8@16@24  imp=0x7ffb08d07a0a
    - freeFragmentFunctionKey:fragmentKeySize:  : v32@0:8^v16Q24  imp=0x7ffb08d0cf73
    - freeMeshFunctionKey:meshKeySize:  : v32@0:8^v16Q24  imp=0x7ffb08d0d178
    - freeObjectFunctionKey:objectKeySize:  : v32@0:8^v16Q24  imp=0x7ffb08d0d0ae
    - freeVertexFunctionKey:vertexKeySize:  : v32@0:8^v16Q24  imp=0x7ffb08d0cf87
    - getComputeFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ffb08d0c910
    - getConstantSamplersBitmasks:uniqueIdentifiers:constantSamplerCount:forComputeVariant:  : v48@0:8^^Q16^^Q24^Q32@40  imp=0x7ffb08d09967
    - getConstantSamplersBitmasks:uniqueIdentifiers:constantSamplerCount:forVertexVariant:fragmentVariant:  : v56@0:8^^Q16^^Q24^Q32@40@48  imp=0x7ffb08d094d3
    - getFragmentFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ffb08d0cb28
    - getIntersectionFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ffb08d0ce5a
    - getMeshFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ffb08d0cd2f
    - getObjectFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ffb08d0cd27
    - getVertexFunctionDriverData:function:compilerOptions:nextStageVariant:driverDataSize:  : ^v56@0:8r^v16@24^*32@40^Q48  imp=0x7ffb08d0c898
    - getVertexFunctionId:compilerOptions:compilerOptionsSize:compiledFragmentVariant:  : *48@0:8r^v16^*24Q32@40  imp=0x7ffb08d0ca29
    - getVisibleFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ffb08d0cd41
    - initWithAcceleratorPort:  : @20@0:8I16  imp=0x7ffb08d09e76
    - libraryKeyWithComputePipelineDescriptor:options:keySize:  : ^v40@0:8@16Q24^Q32  imp=0x7ffb08d0b84f
    - llvmVersion  : i16@0:8  imp=0x7ffb08d0ae07
    - meshFunctionKeyWithRenderPipelineDescriptor:options:nextStageVariant:meshKeySize:  : ^v48@0:8@16Q24@32^Q40  imp=0x7ffb08d0d0c2
    - newComputePipelineWithDescriptor:variant:  : @32@0:8@16@24  imp=0x7ffb08d09723
    - newRenderPipelineWithDescriptor:vertexVariant:fragmentVariant:  : @40@0:8@16@24@32  imp=0x7ffb08d07b1b
    - objectFunctionKeyWithRenderPipelineDescriptor:options:nextStageVariant:objectKeySize:  : ^v48@0:8@16Q24@32^Q40  imp=0x7ffb08d0cff8
    - pipelineFlagsWithComputeVariant:  : {?=b1b1b1b1b1b59}24@0:8@16  imp=0x7ffb08d0b875
    - pipelineFlagsWithVertexVariant:fragmentVariant:  : {?=b1b1b1b1b1b1b1b1b1b1b1b53}32@0:8@16@24  imp=0x7ffb08d07b8a
    - pipelinePerformanceStatisticsWithComputeVariant:compileTimeOutput:  : @32@0:8@16@24  imp=0x7ffb08d0994f
    - pipelinePerformanceStatisticsWithVertexVariant:fragmentVariant:vertexCompileTimeOutput:fragmentCompileTimeOutput:  : @48@0:8@16@24@32@40  imp=0x7ffb08d07b92
    - vertexFunctionKeyWithRenderPipelineDescriptor:options:nextStageVariant:vertexKeySize:  : ^v48@0:8@16Q24@32^Q40  imp=0x7ffb08d0c1b6
    - vertexVariantWithCompilerOutput:pipelineStatisticsOutput:  : @32@0:8@16@24  imp=0x7ffb08d07a91
    - visibleFunctionKey:withFunctionDescriptor:keySize:  : ^v40@0:8@16@24^Q32  imp=0x7ffb08d0cf9b
    - newCNNConvolutionWithDescriptor:convolutionData:  : @32@0:8@16^{MPSPluginCNNConvolutionData=IiI^v^f^f^^{MPSCNNBatchNormParamsForInference}}24  imp=0x7ffb08d0a543
    - newMatrixMultiplicationWithTransposeLeft:transposeRight:resultRows:resultColumns:interiorColumns:alpha:beta:  : @64@0:8c16c20Q24Q32Q40d48d56  imp=0x7ffb08d0a45b
    - newNDArrayConvolution2DGradientWithDescriptor:  : @24@0:8@16  imp=0x7ffb08d0a769
    - newNDArrayConvolution2DWithDescriptor:  : @24@0:8@16  imp=0x7ffb08d0a6a1
    - supportsBinaryFunctionPointers  : c16@0:8  imp=0x7ffb08d0ada4
    - getTimestampFrequency  : Q16@0:8  imp=0x7ffb08d0ad0d
    - systemDefaultDevice  : c16@0:8  imp=0x7ffb08d06e0a
    - amdMtl_LazyInit  : c16@0:8  imp=0x7ffb08d07100
    - amdMtl_HWL_AcquireScratchBufferMinSize:  : @20@0:8I16  imp=0x7ffb08d0738f
    - amdMtl_HWL_GetHwInfo  : ^v16@0:8  imp=0x7ffb08d0ae51
    - amdMtl_HWL_GetHwInfoSize  : I16@0:8  imp=0x7ffb08d0ae61
    - amdMtl_HWL_NewDepthStencilStateWithDescriptor:  : @24@0:8@16  imp=0x7ffb08d0735c
    - amdMtl_HWL_NewSamplerStateWithDescriptor:  : @24@0:8@16  imp=0x7ffb08d07329
    - amdMtl_HWL_ReleaseScratchBuffer:  : v24@0:8@16  imp=0x7ffb08d0763f
    - amdMtl_HWL_allocCounterSets  : @16@0:8  imp=0x7ffb08d07a00
    - deviceBellhop  : v16@0:8  imp=0x7ffb08d0a9e0
    - encodeToCommandBufferFP_BP:  : v24@0:8@16  imp=0x7ffb08d0a831
    - internalNewComputePipelineWithCodeObject:codeObjectInfo:shaderSource:  : @36@0:8@16^{AMD_HSACodeObjectInfoRec=IIIII^IIIIBBBBB}24i32  imp=0x7ffb08d09851
    - internalNewComputePipelineWithCodeObject:codeObjectInfo:shaderSource:readOnlyArgs:  : @40@0:8@16^{AMD_HSACodeObjectInfoRec=IIIII^IIIIBBBBB}24i32B36  imp=0x7ffb08d09866
    - newComputePipelineWithCodeObject:  : @24@0:8@16  imp=0x7ffb08d09788
    - newComputePipelineWithCodeObjectAndArgInfo:argBufferSize:argBufferAlign:  : @40@0:8@16Q24Q32  imp=0x7ffb08d097b3
    - newComputePipelineWithTensileCodeObject:argBufferSize:  : @32@0:8@16@24  imp=0x7ffb08d097e8
    - resetInfinityCacheControl  : v16@0:8  imp=0x7ffb08d070a9
    - supportInfinityCacheControl  : c16@0:8  imp=0x7ffb08d0707d
  class methods (1):
    - initialize  : v16@0:8  imp=0x7ffb08d09e3d

## GFX10_MtlHeap : GFXAAMD_MtlHeap

- address: 0x7ffb434b2698  ro: 0x7ffb41309b08
- instance size: 200  ivar start: 196  flags: 0x10
  ivar _gfx10 : {GFX10_HeapMembers="unused"I} @ 196 (size 4)
  instance methods (2):
    - newAccelerationStructureWithSize:  : @24@0:8Q16  imp=0x7ffb08c245c7
    - newAccelerationStructureWithSize:offset:  : @32@0:8Q16Q24  imp=0x7ffb08c2472d

## GFX10_MtlIndirectComputeCmd : NSObject

- address: 0x7ffb434b2300  ro: 0x7ffb41303868
- instance size: 56  ivar start: 8  flags: 0x10
  ivar m_members : {GFX10_IndirectComputeCmdMembers="icb"@"GFXAAMD_MtlIndirectCmdBuffer""icbHeader"^{IndirectCommandBufferHeader}"device"@"GFX10_MtlDevice""cmdBuf"Q"tblBuf"Q"cmdIndex"I} @ 8 (size 48)
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (25):
    - setKernelBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08c06d9d
    - clearBarrier  : v16@0:8  imp=0x7ffb08c071fe
    - concurrentDispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb08c06eda
    - concurrentDispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb08c07155
    - dispatchThreadgroupsArguments  : @16@0:8  imp=0x7ffb08c0757e
    - dispatchThreadsArguments  : @16@0:8  imp=0x7ffb08c0733e
    - getCommandType  : Q16@0:8  imp=0x7ffb08c0728e
    - getImageBlockSize  : @16@0:8  imp=0x7ffb08c077d7
    - getKernelAttributeStrideAtIndex:  : Q24@0:8Q16  imp=0x7ffb08c07276
    - getKernelBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb08c077df
    - getKernelBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ffb08c0725e
    - getOptimizedStatus  : Q16@0:8  imp=0x7ffb08c077cf
    - getPipelineStateUniqueIdentifier  : Q16@0:8  imp=0x7ffb08c076cd
    - getStageInRegion  : {?={?=QQQ}{?=QQQ}}16@0:8  imp=0x7ffb08c0730e
    - getThreadgroupMemoryLengthAtIndex:  : Q24@0:8Q16  imp=0x7ffb08c07744
    - hasBarrier  : c16@0:8  imp=0x7ffb08c0776b
    - reset  : v16@0:8  imp=0x7ffb08c07237
    - setBarrier  : v16@0:8  imp=0x7ffb08c071bd
    - setComputePipelineState:  : v24@0:8@16  imp=0x7ffb08c06c87
    - setImageblockWidth:height:  : v32@0:8Q16Q24  imp=0x7ffb08c07250
    - setKernelBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb08c06dd0
    - setStageInRegion:  : v64@0:8{?={?=QQQ}{?=QQQ}}16  imp=0x7ffb08c06e9d
    - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08c06e1f
    - getPipelineState  : @16@0:8  imp=0x7ffb08c07256
    - initWithBuffer:device:atIndex:  : @36@0:8@16@24I32  imp=0x7ffb08c06c1d

## GFX10_MtlIndirectRenderCmd : MTLIOAccelIndirectRenderCommand

- address: 0x7ffb434b31b0  ro: 0x7ffb41311b10
- instance size: 48  ivar start: 8  flags: 0x10
  ivar m_members : {GFX10_IndirectRenderCmdMembersRec="icb"@"GFXAAMD_MtlIndirectCmdBuffer""icbHeader"^{IndirectCommandBufferHeader}"device"@"GFX10_MtlDevice""cmdBuf"Q"cmdIndex"I} @ 8 (size 40)
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (65):
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ffb08d34fab
    - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08d34368
    - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08d33aae
    - setMeshSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08d343ce
    - clearBarrier  : v16@0:8  imp=0x7ffb08d34428
    - drawArguments  : @16@0:8  imp=0x7ffb08d349e9
    - drawIndexedArguments  : @16@0:8  imp=0x7ffb08d34adf
    - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:  : v112@0:8Q16Q24Q32@40Q48@56Q64Q72Q80@88Q96Q104  imp=0x7ffb08d341d5
    - drawIndexedPatchesArguments  : @16@0:8  imp=0x7ffb08d34d66
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ffb08d33cc4
    - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb08d343f2
    - drawMeshThreadgroupsArguments  : @16@0:8  imp=0x7ffb08d34410
    - drawMeshThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v80@0:8@16Q24{?=QQQ}32{?=QQQ}56  imp=0x7ffb08d343fe
    - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb08d343f8
    - drawMeshThreadsArguments  : @16@0:8  imp=0x7ffb08d34416
    - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:  : v96@0:8Q16Q24Q32@40Q48Q56Q64@72Q80Q88  imp=0x7ffb08d33f47
    - drawPatchesArguments  : @16@0:8  imp=0x7ffb08d34c43
    - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ffb08d33bbb
    - getCommandType  : Q16@0:8  imp=0x7ffb08d3496e
    - getFragmentBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb08d34f79
    - getFragmentBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ffb08d3447e
    - getMeshBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb08d3440a
    - getObjectBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb08d34404
    - getObjectThreadgroupMemoryLengthAtIndex:  : Q24@0:8Q16  imp=0x7ffb08d3441c
    - getOptimizedStatus  : Q16@0:8  imp=0x7ffb08d34436
    - getPipelineStateUniqueIdentifier  : Q16@0:8  imp=0x7ffb08d34ec0
    - getTessellationFactorArguments  : @16@0:8  imp=0x7ffb08d344fe
    - getVertexAttributeStrideAtIndex:  : Q24@0:8Q16  imp=0x7ffb08d344be
    - getVertexBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb08d34f8b
    - getVertexBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ffb08d3443e
    - hasBarrier  : c16@0:8  imp=0x7ffb08d34fa3
    - reset  : v16@0:8  imp=0x7ffb08d34341
    - setBarrier  : v16@0:8  imp=0x7ffb08d34422
    - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08d33b6e
    - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08d343aa
    - setMeshBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08d343b0
    - setMeshBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08d343b6
    - setMeshBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb08d343a4
    - setMeshSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08d343c8
    - setMeshSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb08d343d4
    - setMeshSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb08d343da
    - setMeshTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08d343bc
    - setMeshTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08d343c2
    - setObjectBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08d3436e
    - setObjectBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08d34374
    - setObjectBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb08d34362
    - setObjectSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08d34386
    - setObjectSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb08d34392
    - setObjectSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb08d34398
    - setObjectSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08d3438c
    - setObjectTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08d3437a
    - setObjectTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08d34380
    - setObjectThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08d3439e
    - setRenderPipelineState:  : v24@0:8@16  imp=0x7ffb08d33a61
    - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb08d33afb
    - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:tessellationFactorBufferScale:  : v116@0:8Q16Q24Q32@40Q48@56Q64Q72Q80@88Q96Q104f112  imp=0x7ffb08d34071
    - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:tessellationFactorBufferScale:  : v100@0:8Q16Q24Q32@40Q48Q56Q64@72Q80Q88f96  imp=0x7ffb08d33e25
    - drawMeshThreadgroups:  : v40@0:8{?=QQQ}16  imp=0x7ffb08d343e0
    - drawMeshThreadgroupsWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ffb08d343e6
    - drawMeshThreads:  : v40@0:8{?=QQQ}16  imp=0x7ffb08d343ec
    - getPipelineState  : @16@0:8  imp=0x7ffb08d3442e
    - drawMeshArguments  : ^{?=[3I]}16@0:8  imp=0x7ffb08d34f9d
    - getMeshBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ffb08d34f73
    - getObjectBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ffb08d34f6d
    - initWithBuffer:device:atIndex:  : @36@0:8@16@24I32  imp=0x7ffb08d33a03

## GFX10_MtlParallelRenderCmdEncoder : _MTLParallelRenderCommandEncoder

- address: 0x7ffb434b2558  ro: 0x7ffb41308f00
- instance size: 1257  ivar start: 232  flags: 0x10
  ivar m_members : {GFX10_ParallelRenderCmdEncoderMembersRec="cmdBuffer"@"GFXAAMD_MtlCmdBuffer""hwCmdBufInfo"^{AMD_HwCmdBufInfoRec}"statsMgr"^{GFX10_MtlStatistics}"currentResources"[4{AMD_ResourceBindInfoRec="rsrc"@"MTLIOAccelResource""index"I"usageFlags"I}]"numRenderEncoders"I"internalRenderPassDescriptor"@"MTLRenderPassDescriptor""preRenderPassSync"^I"apiLayerData"^v"loadStoreInfo"{?="attachments"[10{?="texture"@"GFXAAMD_MtlTexture""resolveTexture"@"GFXAAMD_MtlTexture""layer"S"level"C"loadAction"C"resolveLayer"S"resolveLevel"C"storeAction"C"storeActionOptions"Q"clearValue"(?="clearColor"[4d]"clearDepth"f"clearStencil"I)"depthResolveFilter"Q"stencilResolveFilter"Q}]"attachmentsMask"S"pad"S"renderTargetLength"I"packedColorClearValues"[8[2I]]"attachFastCleared"S"clearTcCompatible"S"hwSampleLocs"[4(?="bits"{?="S0_X"b4"S0_Y"b4"S1_X"b4"S1_Y"b4"S2_X"b4"S2_Y"b4"S3_X"b4"S3_Y"b4}"u32All"I)]}"storeActionsNeeded"b1"reserved"b31} @ 232 (size 1024)
  ivar separateCommits : c @ 1256 (size 1)
  property separateCommits : Tc,VseparateCommits
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (12):
    - separateCommits  : c16@0:8  imp=0x7ffb08c1dcc3
    - endEncoding  : v16@0:8  imp=0x7ffb08c1d95b
    - endEncodingAndRetrieveProgramAddressTable  : @16@0:8  imp=0x7ffb08c1dcae
    - renderCommandEncoder  : @16@0:8  imp=0x7ffb08c1d450
    - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08c1d8d0
    - setColorStoreActionOptions:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08c1d914
    - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ffb08c1d8ec
    - setDepthStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb08c1d931
    - setSeparateCommits:  : v20@0:8c16  imp=0x7ffb08c1dcd4
    - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ffb08c1d900
    - setStencilStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb08c1d946
    - initWithCommandBuffer:renderPassDescriptor:  : @32@0:8@16@24  imp=0x7ffb08c1d53e

## GFX10_MtlRasterizationRateMap : AMD_MtlRasterizationRateMap

- address: 0x7ffb434b3278  ro: 0x7ffb41312fe0
- instance size: 996  ivar start: 872  flags: 0x10
  ivar m_members : {GFX10_RateMapMembers="fsrCtxRegs"{GFX10_FsrCtxRegs="PA_SC_FSR_EN"(PA_SC_FSR_EN="bits"{?="FSR_EN_MAX_VIEWS"b16"FSR_THIN_LINE_WIDTH_ADJ_ENABLE"b1"FSR_THIN_LINE_WIDTH_ADJ_THRESHOLD"b5"FSR_LOWER_OFFSET_ADJUST"b3"FSR_UPPER_OFFSET_ADJUST"b3""b2"FSR_BB_OPTIMIZATION_DISABLE"b1"OR_RED_FSR_EN"b1}"bitfields"{?="FSR_EN_MAX_VIEWS"b16"FSR_THIN_LINE_WIDTH_ADJ_ENABLE"b1"FSR_THIN_LINE_WIDTH_ADJ_THRESHOLD"b5"FSR_LOWER_OFFSET_ADJUST"b3"FSR_UPPER_OFFSET_ADJUST"b3""b2"FSR_BB_OPTIMIZATION_DISABLE"b1"OR_RED_FSR_EN"b1}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_FBW_RECURSIONS_X"(PA_SC_FSR_FBW_RECURSIONS_X="bits"{?="X"b3""b29}"bitfields"{?="X"b3""b29}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_FBW_RECURSIONS_Y"(PA_SC_FSR_FBW_RECURSIONS_Y="bits"{?="Y"b3""b29}"bitfields"{?="Y"b3""b29}"u32All"I"i32All"i"f32All"f)}"fsrUCfgRegs"{GFX10_FsrUCfgRegsRec="PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_ALPHA_0_3"(PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_ALPHA_0_3="bits"{?="ALPHA0"b8"ALPHA1"b8"ALPHA2"b8"ALPHA3"b8}"bitfields"{?="ALPHA0"b8"ALPHA1"b8"ALPHA2"b8"ALPHA3"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_ALPHA_4_7"(PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_ALPHA_4_7="bits"{?="ALPHA4"b8"ALPHA5"b8"ALPHA6"b8"ALPHA7"b8}"bitfields"{?="ALPHA4"b8"ALPHA5"b8"ALPHA6"b8"ALPHA7"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_POS_0_1"(PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_POS_0_1="bits"{?="YPOS_0"b8"XPOS_0"b8"YPOS_1"b8"XPOS_1"b8}"bitfields"{?="YPOS_0"b8"XPOS_0"b8"YPOS_1"b8"XPOS_1"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_POS_2_3"(PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_POS_2_3="bits"{?="YPOS_2"b8"XPOS_2"b8"YPOS_3"b8"XPOS_3"b8}"bitfields"{?="YPOS_2"b8"XPOS_2"b8"YPOS_3"b8"XPOS_3"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_POS_4_5"(PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_POS_4_5="bits"{?="YPOS_4"b8"XPOS_4"b8"YPOS_5"b8"XPOS_5"b8}"bitfields"{?="YPOS_4"b8"XPOS_4"b8"YPOS_5"b8"XPOS_5"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_POS_6_SHIFT"(PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_POS_6_SHIFT="bits"{?="YPOS_6"b8"XPOS_6"b8"YPOS_SHIFT"b4"XPOS_SHIFT"b4""b8}"bitfields"{?="YPOS_6"b8"XPOS_6"b8"YPOS_SHIFT"b4"XPOS_SHIFT"b4""b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_ALPHA_0_3"(PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_ALPHA_0_3="bits"{?="ALPHA0"b8"ALPHA1"b8"ALPHA2"b8"ALPHA3"b8}"bitfields"{?="ALPHA0"b8"ALPHA1"b8"ALPHA2"b8"ALPHA3"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_ALPHA_4_7"(PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_ALPHA_4_7="bits"{?="ALPHA4"b8"ALPHA5"b8"ALPHA6"b8"ALPHA7"b8}"bitfields"{?="ALPHA4"b8"ALPHA5"b8"ALPHA6"b8"ALPHA7"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_POS_0_1"(PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_POS_0_1="bits"{?="YPOS_0"b8"XPOS_0"b8"YPOS_1"b8"XPOS_1"b8}"bitfields"{?="YPOS_0"b8"XPOS_0"b8"YPOS_1"b8"XPOS_1"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_POS_2_3"(PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_POS_2_3="bits"{?="YPOS_2"b8"XPOS_2"b8"YPOS_3"b8"XPOS_3"b8}"bitfields"{?="YPOS_2"b8"XPOS_2"b8"YPOS_3"b8"XPOS_3"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_POS_4_5"(PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_POS_4_5="bits"{?="YPOS_4"b8"XPOS_4"b8"YPOS_5"b8"XPOS_5"b8}"bitfields"{?="YPOS_4"b8"XPOS_4"b8"YPOS_5"b8"XPOS_5"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_POS_6_SHIFT"(PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_POS_6_SHIFT="bits"{?="YPOS_6"b8"XPOS_6"b8"YPOS_SHIFT"b4"XPOS_SHIFT"b4""b8}"bitfields"{?="YPOS_6"b8"XPOS_6"b8"YPOS_SHIFT"b4"XPOS_SHIFT"b4""b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_LEFT_WINDOW_BR"(PA_SC_FSR_GFX_PIPE0_LEFT_WINDOW_BR="bits"{?="BOTTOM_RIGHT_X"b15""b1"BOTTOM_RIGHT_Y"b15""b1}"bitfields"{?="BOTTOM_RIGHT_X"b15""b1"BOTTOM_RIGHT_Y"b15""b1}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_LEFT_WINDOW_TL"(PA_SC_FSR_GFX_PIPE0_LEFT_WINDOW_TL="bits"{?="TOP_LEFT_X"b15""b1"TOP_LEFT_Y"b15""b1}"bitfields"{?="TOP_LEFT_X"b15""b1"TOP_LEFT_Y"b15""b1}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_ALPHA_0_3"(PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_ALPHA_0_3="bits"{?="ALPHA0"b8"ALPHA1"b8"ALPHA2"b8"ALPHA3"b8}"bitfields"{?="ALPHA0"b8"ALPHA1"b8"ALPHA2"b8"ALPHA3"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_ALPHA_4_7"(PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_ALPHA_4_7="bits"{?="ALPHA4"b8"ALPHA5"b8"ALPHA6"b8"ALPHA7"b8}"bitfields"{?="ALPHA4"b8"ALPHA5"b8"ALPHA6"b8"ALPHA7"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_POS_0_1"(PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_POS_0_1="bits"{?="YPOS_0"b8"XPOS_0"b8"YPOS_1"b8"XPOS_1"b8}"bitfields"{?="YPOS_0"b8"XPOS_0"b8"YPOS_1"b8"XPOS_1"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_POS_2_3"(PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_POS_2_3="bits"{?="YPOS_2"b8"XPOS_2"b8"YPOS_3"b8"XPOS_3"b8}"bitfields"{?="YPOS_2"b8"XPOS_2"b8"YPOS_3"b8"XPOS_3"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_POS_4_5"(PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_POS_4_5="bits"{?="YPOS_4"b8"XPOS_4"b8"YPOS_5"b8"XPOS_5"b8}"bitfields"{?="YPOS_4"b8"XPOS_4"b8"YPOS_5"b8"XPOS_5"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_POS_6_SHIFT"(PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_POS_6_SHIFT="bits"{?="YPOS_6"b8"XPOS_6"b8"YPOS_SHIFT"b4"XPOS_SHIFT"b4""b8}"bitfields"{?="YPOS_6"b8"XPOS_6"b8"YPOS_SHIFT"b4"XPOS_SHIFT"b4""b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_ALPHA_0_3"(PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_ALPHA_0_3="bits"{?="ALPHA0"b8"ALPHA1"b8"ALPHA2"b8"ALPHA3"b8}"bitfields"{?="ALPHA0"b8"ALPHA1"b8"ALPHA2"b8"ALPHA3"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_ALPHA_4_7"(PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_ALPHA_4_7="bits"{?="ALPHA4"b8"ALPHA5"b8"ALPHA6"b8"ALPHA7"b8}"bitfields"{?="ALPHA4"b8"ALPHA5"b8"ALPHA6"b8"ALPHA7"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_POS_0_1"(PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_POS_0_1="bits"{?="YPOS_0"b8"XPOS_0"b8"YPOS_1"b8"XPOS_1"b8}"bitfields"{?="YPOS_0"b8"XPOS_0"b8"YPOS_1"b8"XPOS_1"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_POS_2_3"(PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_POS_2_3="bits"{?="YPOS_2"b8"XPOS_2"b8"YPOS_3"b8"XPOS_3"b8}"bitfields"{?="YPOS_2"b8"XPOS_2"b8"YPOS_3"b8"XPOS_3"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_POS_4_5"(PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_POS_4_5="bits"{?="YPOS_4"b8"XPOS_4"b8"YPOS_5"b8"XPOS_5"b8}"bitfields"{?="YPOS_4"b8"XPOS_4"b8"YPOS_5"b8"XPOS_5"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_POS_6_SHIFT"(PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_POS_6_SHIFT="bits"{?="YPOS_6"b8"XPOS_6"b8"YPOS_SHIFT"b4"XPOS_SHIFT"b4""b8}"bitfields"{?="YPOS_6"b8"XPOS_6"b8"YPOS_SHIFT"b4"XPOS_SHIFT"b4""b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_RIGHT_WINDOW_BR"(PA_SC_FSR_GFX_PIPE0_RIGHT_WINDOW_BR="bits"{?="BOTTOM_RIGHT_X"b15""b1"BOTTOM_RIGHT_Y"b15""b1}"bitfields"{?="BOTTOM_RIGHT_X"b15""b1"BOTTOM_RIGHT_Y"b15""b1}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_RIGHT_WINDOW_TL"(PA_SC_FSR_GFX_PIPE0_RIGHT_WINDOW_TL="bits"{?="TOP_LEFT_X"b15""b1"TOP_LEFT_Y"b15""b1}"bitfields"{?="TOP_LEFT_X"b15""b1"TOP_LEFT_Y"b15""b1}"u32All"I"i32All"i"f32All"f)}} @ 872 (size 124)
  instance methods (1):
    - initWithDevice:descriptor:  : @32@0:8@16@24  imp=0x7ffb08d65a89

## GFX10_MtlRenderCmdEncoder : MTLIOAccelRenderCommandEncoder

- address: 0x7ffb434b32c8  ro: 0x7ffb41313c58
- instance size: 18432  ivar start: 128  flags: 0x10
  ivar m_members : {GFX10_RenderCmdEncoderMembersRec="cmdBuffer"@"GFX10_MtlCmdBuffer""hwCmdBufInfo"^{AMD_HwCmdBufInfoRec}"rsrcMgr"^{GFX10_RsrcMgrRec}"constState"^{GFX10_RsrcMgrConstStateRec}"knownExpandedVec"^{AMDBitVectorRec}"renderedToVec"^{AMDBitVectorRec}"readFromVec"^{AMDBitVectorRec}"pipelineTextures"{AMD_TextureBitMapRec=""(?="bits"[8I]""{?="vertexBits"[4I]"fragmentBits"[4I]}""{?="vertexAll"T"fragmentAll"T})}"renderedToVecSize"b16"readFromVecSize"b16"umm"b32"cachedSurfSyncCmdPtr"^I"vpScissorRects"[16{AMD_ScissorRectRec="left"I"right"I"top"I"bottom"I}]"viewportCount"I"apiScissorRects"[16{AMD_ScissorRectRec="left"I"right"I"top"I"bottom"I}]"scissorRectCount"I"currentResources"[690{AMD_ResourceBindInfoRec="rsrc"@"MTLIOAccelResource""index"I"usageFlags"I}]"splitHandlers"^v"deviceMembers"^{GFX10_DeviceMembersRec}"deviceBaseMembers"^{AMD_DeviceMembersRec}"renderEncoderHwCtxRegs"{GFX10_RenderEncoderHwCtxRegsRec="CB_RMI_GL2_CACHE_CONTROL"(CB_RMI_GL2_CACHE_CONTROL="bits"{?="CMASK_WR_POLICY"b2"FMASK_WR_POLICY"b2"DCC_WR_POLICY"b2"COLOR_WR_POLICY"b2""b8"CMASK_RD_POLICY"b2"FMASK_RD_POLICY"b2"DCC_RD_POLICY"b2"COLOR_RD_POLICY"b2""b6"FMASK_BIG_PAGE"b1"COLOR_BIG_PAGE"b1}"bitfields"{?="CMASK_WR_POLICY"b2"FMASK_WR_POLICY"b2"DCC_WR_POLICY"b2"COLOR_WR_POLICY"b2""b8"CMASK_RD_POLICY"b2"FMASK_RD_POLICY"b2"DCC_RD_POLICY"b2"COLOR_RD_POLICY"b2""b6"FMASK_BIG_PAGE"b1"COLOR_BIG_PAGE"b1}"gfx10_3"{?=""b24"CMASK_L3_BYPASS"b1"FMASK_L3_BYPASS"b1"DCC_L3_BYPASS"b1"COLOR_L3_BYPASS"b1""b4}"u32All"I"i32All"i"f32All"f)"CB_BLEND_RED"(CB_BLEND_RED="bits"{?="BLEND_RED"b32}"bitfields"{?="BLEND_RED"b32}"u32All"I"i32All"i"f32All"f)"CB_BLEND_GREEN"(CB_BLEND_GREEN="bits"{?="BLEND_GREEN"b32}"bitfields"{?="BLEND_GREEN"b32}"u32All"I"i32All"i"f32All"f)"CB_BLEND_BLUE"(CB_BLEND_BLUE="bits"{?="BLEND_BLUE"b32}"bitfields"{?="BLEND_BLUE"b32}"u32All"I"i32All"i"f32All"f)"CB_BLEND_ALPHA"(CB_BLEND_ALPHA="bits"{?="BLEND_ALPHA"b32}"bitfields"{?="BLEND_ALPHA"b32}"u32All"I"i32All"i"f32All"f)"DB_COUNT_CONTROL"(DB_COUNT_CONTROL="bits"{?="ZPASS_INCREMENT_DISABLE"b1"PERFECT_ZPASS_COUNTS"b1"DISABLE_CONSERVATIVE_ZPASS_COUNTS"b1"ENHANCED_CONSERVATIVE_ZPASS_COUNTS"b1"SAMPLE_RATE"b3""b1"ZPASS_ENABLE"b4"ZFAIL_ENABLE"b4"SFAIL_ENABLE"b4"DBFAIL_ENABLE"b4"SLICE_EVEN_ENABLE"b4"SLICE_ODD_ENABLE"b4}"bitfields"{?="ZPASS_INCREMENT_DISABLE"b1"PERFECT_ZPASS_COUNTS"b1"DISABLE_CONSERVATIVE_ZPASS_COUNTS"b1"ENHANCED_CONSERVATIVE_ZPASS_COUNTS"b1"SAMPLE_RATE"b3""b1"ZPASS_ENABLE"b4"ZFAIL_ENABLE"b4"SFAIL_ENABLE"b4"DBFAIL_ENABLE"b4"SLICE_EVEN_ENABLE"b4"SLICE_ODD_ENABLE"b4}"u32All"I"i32All"i"f32All"f)"DB_SPI_VRS_CENTER_LOCATION__GFX10_3"(DB_SPI_VRS_CENTER_LOCATION="bits"{?="CENTER_X_OFFSET_1X1"b4"CENTER_Y_OFFSET_1X1"b4"CENTER_X_OFFSET_2X1"b4"CENTER_Y_OFFSET_2X1"b4"CENTER_X_OFFSET_1X2"b4"CENTER_Y_OFFSET_1X2"b4"CENTER_X_OFFSET_2X2"b4"CENTER_Y_OFFSET_2X2"b4}"bitfields"{?="CENTER_X_OFFSET_1X1"b4"CENTER_Y_OFFSET_1X1"b4"CENTER_X_OFFSET_2X1"b4"CENTER_Y_OFFSET_2X1"b4"CENTER_X_OFFSET_1X2"b4"CENTER_Y_OFFSET_1X2"b4"CENTER_X_OFFSET_2X2"b4"CENTER_Y_OFFSET_2X2"b4}"u32All"I"i32All"i"f32All"f)"DB_VRS_OVERRIDE_CNTL__GFX10_3"(DB_VRS_OVERRIDE_CNTL="bits"{?="VRS_OVERRIDE_RATE_COMBINER_MODE"b3""b1"VRS_OVERRIDE_RATE_X"b2"VRS_OVERRIDE_RATE_Y"b2""b24}"bitfields"{?="VRS_OVERRIDE_RATE_COMBINER_MODE"b3""b1"VRS_OVERRIDE_RATE_X"b2"VRS_OVERRIDE_RATE_Y"b2""b24}"u32All"I"i32All"i"f32All"f)"DB_RMI_L2_CACHE_CONTROL"(DB_RMI_L2_CACHE_CONTROL="bits"{?="Z_WR_POLICY"b2"S_WR_POLICY"b2"HTILE_WR_POLICY"b2"ZPCPSD_WR_POLICY"b2""b8"Z_RD_POLICY"b2"S_RD_POLICY"b2"HTILE_RD_POLICY"b2""b2"Z_BIG_PAGE"b1"S_BIG_PAGE"b1""b6}"bitfields"{?="Z_WR_POLICY"b2"S_WR_POLICY"b2"HTILE_WR_POLICY"b2"ZPCPSD_WR_POLICY"b2""b8"Z_RD_POLICY"b2"S_RD_POLICY"b2"HTILE_RD_POLICY"b2""b2"Z_BIG_PAGE"b1"S_BIG_PAGE"b1""b6}"gfx10_3"{?=""b26"Z_NOALLOC"b1"S_NOALLOC"b1"HTILE_NOALLOC"b1"ZPCPSD_NOALLOC"b1""b2}"u32All"I"i32All"i"f32All"f)"DB_STENCIL_CONTROL"(DB_STENCIL_CONTROL="bits"{?="STENCILFAIL"b4"STENCILZPASS"b4"STENCILZFAIL"b4"STENCILFAIL_BF"b4"STENCILZPASS_BF"b4"STENCILZFAIL_BF"b4""b8}"bitfields"{?="STENCILFAIL"b4"STENCILZPASS"b4"STENCILZFAIL"b4"STENCILFAIL_BF"b4"STENCILZPASS_BF"b4"STENCILZFAIL_BF"b4""b8}"u32All"I"i32All"i"f32All"f)"DB_STENCILREFMASK"(DB_STENCILREFMASK="bits"{?="STENCILTESTVAL"b8"STENCILMASK"b8"STENCILWRITEMASK"b8"STENCILOPVAL"b8}"bitfields"{?="STENCILTESTVAL"b8"STENCILMASK"b8"STENCILWRITEMASK"b8"STENCILOPVAL"b8}"u32All"I"i32All"i"f32All"f)"DB_STENCILREFMASK_BF"(DB_STENCILREFMASK_BF="bits"{?="STENCILTESTVAL_BF"b8"STENCILMASK_BF"b8"STENCILWRITEMASK_BF"b8"STENCILOPVAL_BF"b8}"bitfields"{?="STENCILTESTVAL_BF"b8"STENCILMASK_BF"b8"STENCILWRITEMASK_BF"b8"STENCILOPVAL_BF"b8}"u32All"I"i32All"i"f32All"f)"DB_DEPTH_CONTROL"(DB_DEPTH_CONTROL="bits"{?="STENCIL_ENABLE"b1"Z_ENABLE"b1"Z_WRITE_ENABLE"b1"DEPTH_BOUNDS_ENABLE"b1"ZFUNC"b3"BACKFACE_ENABLE"b1"STENCILFUNC"b3""b9"STENCILFUNC_BF"b3""b7"ENABLE_COLOR_WRITES_ON_DEPTH_FAIL"b1"DISABLE_COLOR_WRITES_ON_DEPTH_PASS"b1}"bitfields"{?="STENCIL_ENABLE"b1"Z_ENABLE"b1"Z_WRITE_ENABLE"b1"DEPTH_BOUNDS_ENABLE"b1"ZFUNC"b3"BACKFACE_ENABLE"b1"STENCILFUNC"b3""b9"STENCILFUNC_BF"b3""b7"ENABLE_COLOR_WRITES_ON_DEPTH_FAIL"b1"DISABLE_COLOR_WRITES_ON_DEPTH_PASS"b1}"u32All"I"i32All"i"f32All"f)"PA_SC_SCREEN_SCISSOR_BR"(PA_SC_SCREEN_SCISSOR_BR="bits"{?="BR_X"b16"BR_Y"b16}"bitfields"{?="BR_X"b16"BR_Y"b16}"u32All"I"i32All"i"f32All"f)"PA_SC_WINDOW_SCISSOR_TL"(PA_SC_WINDOW_SCISSOR_TL="bits"{?="TL_X"b15""b1"TL_Y"b15"WINDOW_OFFSET_DISABLE"b1}"bitfields"{?="TL_X"b15""b1"TL_Y"b15"WINDOW_OFFSET_DISABLE"b1}"u32All"I"i32All"i"f32All"f)"PA_SC_WINDOW_SCISSOR_BR"(PA_SC_WINDOW_SCISSOR_BR="bits"{?="BR_X"b15""b1"BR_Y"b15""b1}"bitfields"{?="BR_X"b15""b1"BR_Y"b15""b1}"u32All"I"i32All"i"f32All"f)"PA_SC_GENERIC_SCISSOR_TL"(PA_SC_GENERIC_SCISSOR_TL="bits"{?="TL_X"b15""b1"TL_Y"b15"WINDOW_OFFSET_DISABLE"b1}"bitfields"{?="TL_X"b15""b1"TL_Y"b15"WINDOW_OFFSET_DISABLE"b1}"u32All"I"i32All"i"f32All"f)"PA_SC_GENERIC_SCISSOR_BR"(PA_SC_GENERIC_SCISSOR_BR="bits"{?="BR_X"b15""b1"BR_Y"b15""b1}"bitfields"{?="BR_X"b15""b1"BR_Y"b15""b1}"u32All"I"i32All"i"f32All"f)"PaVPortScissorRegs"[16(GFX10_PaVPortScissorRegsRec=""{?="PA_SC_VPORT_SCISSOR_TL"(PA_SC_VPORT_SCISSOR_0_TL="bits"{?="TL_X"b15""b1"TL_Y"b15"WINDOW_OFFSET_DISABLE"b1}"bitfields"{?="TL_X"b15""b1"TL_Y"b15"WINDOW_OFFSET_DISABLE"b1}"u32All"I"i32All"i"f32All"f)"PA_SC_VPORT_SCISSOR_BR"(PA_SC_VPORT_SCISSOR_0_BR="bits"{?="BR_X"b15""b1"BR_Y"b15""b1}"bitfields"{?="BR_X"b15""b1"BR_Y"b15""b1}"u32All"I"i32All"i"f32All"f)}"u32All"[2I])]"PaVPortZMinMaxRegs"[16(GFX10_PaVPortZMinMaxRegsRec=""{?="PA_SC_VPORT_ZMIN"(PA_SC_VPORT_ZMIN_0="bits"{?="VPORT_ZMIN"b32}"bitfields"{?="VPORT_ZMIN"b32}"u32All"I"i32All"i"f32All"f)"PA_SC_VPORT_ZMAX"(PA_SC_VPORT_ZMAX_0="bits"{?="VPORT_ZMAX"b32}"bitfields"{?="VPORT_ZMAX"b32}"u32All"I"i32All"i"f32All"f)}"u32All"[2I])]"PaVPortScaleOffsetRegs"[16(GFX10_PaVPortScaleOffsetRegsVPortScaleOffsetRegsRec=""{?="PA_CL_VPORT_XSCALE"(PA_CL_VPORT_XSCALE="bits"{?="VPORT_XSCALE"b32}"bitfields"{?="VPORT_XSCALE"b32}"u32All"I"i32All"i"f32All"f)"PA_CL_VPORT_XOFFSET"(PA_CL_VPORT_XOFFSET="bits"{?="VPORT_XOFFSET"b32}"bitfields"{?="VPORT_XOFFSET"b32}"u32All"I"i32All"i"f32All"f)"PA_CL_VPORT_YSCALE"(PA_CL_VPORT_YSCALE="bits"{?="VPORT_YSCALE"b32}"bitfields"{?="VPORT_YSCALE"b32}"u32All"I"i32All"i"f32All"f)"PA_CL_VPORT_YOFFSET"(PA_CL_VPORT_YOFFSET="bits"{?="VPORT_YOFFSET"b32}"bitfields"{?="VPORT_YOFFSET"b32}"u32All"I"i32All"i"f32All"f)"PA_CL_VPORT_ZSCALE"(PA_CL_VPORT_ZSCALE="bits"{?="VPORT_ZSCALE"b32}"bitfields"{?="VPORT_ZSCALE"b32}"u32All"I"i32All"i"f32All"f)"PA_CL_VPORT_ZOFFSET"(PA_CL_VPORT_ZOFFSET="bits"{?="VPORT_ZOFFSET"b32}"bitfields"{?="VPORT_ZOFFSET"b32}"u32All"I"i32All"i"f32All"f)}"u32All"[6I])]"PA_CL_CLIP_CNTL"(PA_CL_CLIP_CNTL="bits"{?="UCP_ENA_0"b1"UCP_ENA_1"b1"UCP_ENA_2"b1"UCP_ENA_3"b1"UCP_ENA_4"b1"UCP_ENA_5"b1""b7"PS_UCP_Y_SCALE_NEG"b1"PS_UCP_MODE"b2"CLIP_DISABLE"b1"UCP_CULL_ONLY_ENA"b1"BOUNDARY_EDGE_FLAG_ENA"b1"DX_CLIP_SPACE_DEF"b1"DIS_CLIP_ERR_DETECT"b1"VTX_KILL_OR"b1"DX_RASTERIZATION_KILL"b1""b1"DX_LINEAR_ATTR_CLIP_ENA"b1"VTE_VPORT_PROVOKE_DISABLE"b1"ZCLIP_NEAR_DISABLE"b1"ZCLIP_FAR_DISABLE"b1"ZCLIP_PROG_NEAR_ENA"b1""b3}"bitfields"{?="UCP_ENA_0"b1"UCP_ENA_1"b1"UCP_ENA_2"b1"UCP_ENA_3"b1"UCP_ENA_4"b1"UCP_ENA_5"b1""b7"PS_UCP_Y_SCALE_NEG"b1"PS_UCP_MODE"b2"CLIP_DISABLE"b1"UCP_CULL_ONLY_ENA"b1"BOUNDARY_EDGE_FLAG_ENA"b1"DX_CLIP_SPACE_DEF"b1"DIS_CLIP_ERR_DETECT"b1"VTX_KILL_OR"b1"DX_RASTERIZATION_KILL"b1""b1"DX_LINEAR_ATTR_CLIP_ENA"b1"VTE_VPORT_PROVOKE_DISABLE"b1"ZCLIP_NEAR_DISABLE"b1"ZCLIP_FAR_DISABLE"b1"ZCLIP_PROG_NEAR_ENA"b1""b3}"u32All"I"i32All"i"f32All"f)"PA_SU_SC_MODE_CNTL"(PA_SU_SC_MODE_CNTL="bits"{?="CULL_FRONT"b1"CULL_BACK"b1"FACE"b1"POLY_MODE"b2"POLYMODE_FRONT_PTYPE"b3"POLYMODE_BACK_PTYPE"b3"POLY_OFFSET_FRONT_ENABLE"b1"POLY_OFFSET_BACK_ENABLE"b1"POLY_OFFSET_PARA_ENABLE"b1""b2"VTX_WINDOW_OFFSET_ENABLE"b1""b2"PROVOKING_VTX_LAST"b1"PERSP_CORR_DIS"b1"MULTI_PRIM_IB_ENA"b1"RIGHT_TRIANGLE_ALTERNATE_GRADIENT_REF"b1"NEW_QUAD_DECOMPOSITION"b1"KEEP_TOGETHER_ENABLE"b1""b7}"bitfields"{?="CULL_FRONT"b1"CULL_BACK"b1"FACE"b1"POLY_MODE"b2"POLYMODE_FRONT_PTYPE"b3"POLYMODE_BACK_PTYPE"b3"POLY_OFFSET_FRONT_ENABLE"b1"POLY_OFFSET_BACK_ENABLE"b1"POLY_OFFSET_PARA_ENABLE"b1""b2"VTX_WINDOW_OFFSET_ENABLE"b1""b2"PROVOKING_VTX_LAST"b1"PERSP_CORR_DIS"b1"MULTI_PRIM_IB_ENA"b1"RIGHT_TRIANGLE_ALTERNATE_GRADIENT_REF"b1"NEW_QUAD_DECOMPOSITION"b1"KEEP_TOGETHER_ENABLE"b1""b7}"u32All"I"i32All"i"f32All"f)"PA_CL_VRS_CNTL__GFX10_3"(PA_CL_VRS_CNTL="bits"{?="VERTEX_RATE_COMBINER_MODE"b3"PRIMITIVE_RATE_COMBINER_MODE"b3"HTILE_RATE_COMBINER_MODE"b3"SAMPLE_ITER_COMBINER_MODE"b3""b1"EXPOSE_VRS_PIXELS_MASK"b1"CMASK_RATE_HINT_FORCE_ZERO"b1""b17}"bitfields"{?="VERTEX_RATE_COMBINER_MODE"b3"PRIMITIVE_RATE_COMBINER_MODE"b3"HTILE_RATE_COMBINER_MODE"b3"SAMPLE_ITER_COMBINER_MODE"b3""b1"EXPOSE_VRS_PIXELS_MASK"b1"CMASK_RATE_HINT_FORCE_ZERO"b1""b17}"u32All"I"i32All"i"f32All"f)"PA_SU_LINE_CNTL"(PA_SU_LINE_CNTL="bits"{?="WIDTH"b16""b16}"bitfields"{?="WIDTH"b16""b16}"u32All"I"i32All"i"f32All"f)"PA_SC_MODE_CNTL_0"(PA_SC_MODE_CNTL_0="bits"{?="MSAA_ENABLE"b1"VPORT_SCISSOR_ENABLE"b1"LINE_STIPPLE_ENABLE"b1"SEND_UNLIT_STILES_TO_PKR"b1""b1"ALTERNATE_RBS_PER_TILE"b1"COARSE_TILE_STARTS_ON_EVEN_RB"b1""b25}"bitfields"{?="MSAA_ENABLE"b1"VPORT_SCISSOR_ENABLE"b1"LINE_STIPPLE_ENABLE"b1"SEND_UNLIT_STILES_TO_PKR"b1""b1"ALTERNATE_RBS_PER_TILE"b1"COARSE_TILE_STARTS_ON_EVEN_RB"b1""b25}"gfx10_1"{?=""b4"SCALE_LINE_WIDTH_PAD"b1""b27}"u32All"I"i32All"i"f32All"f)"PA_SU_POLY_OFFSET_DB_FMT_CNTL"(PA_SU_POLY_OFFSET_DB_FMT_CNTL="bits"{?="POLY_OFFSET_NEG_NUM_DB_BITS"b8"POLY_OFFSET_DB_IS_FLOAT_FMT"b1""b23}"bitfields"{?="POLY_OFFSET_NEG_NUM_DB_BITS"b8"POLY_OFFSET_DB_IS_FLOAT_FMT"b1""b23}"u32All"I"i32All"i"f32All"f)"PA_SU_POLY_OFFSET_CLAMP"(PA_SU_POLY_OFFSET_CLAMP="bits"{?="CLAMP"b32}"bitfields"{?="CLAMP"b32}"u32All"I"i32All"i"f32All"f)"PA_SU_POLY_OFFSET_FRONT_SCALE"(PA_SU_POLY_OFFSET_FRONT_SCALE="bits"{?="SCALE"b32}"bitfields"{?="SCALE"b32}"u32All"I"i32All"i"f32All"f)"PA_SU_POLY_OFFSET_FRONT_OFFSET"(PA_SU_POLY_OFFSET_FRONT_OFFSET="bits"{?="OFFSET"b32}"bitfields"{?="OFFSET"b32}"u32All"I"i32All"i"f32All"f)"PA_SU_POLY_OFFSET_BACK_SCALE"(PA_SU_POLY_OFFSET_BACK_SCALE="bits"{?="SCALE"b32}"bitfields"{?="SCALE"b32}"u32All"I"i32All"i"f32All"f)"PA_SU_POLY_OFFSET_BACK_OFFSET"(PA_SU_POLY_OFFSET_BACK_OFFSET="bits"{?="OFFSET"b32}"bitfields"{?="OFFSET"b32}"u32All"I"i32All"i"f32All"f)"PA_CL_GB_VERT_CLIP_ADJ"(PA_CL_GB_VERT_CLIP_ADJ="bits"{?="DATA_REGISTER"b32}"bitfields"{?="DATA_REGISTER"b32}"u32All"I"i32All"i"f32All"f)"PA_CL_GB_VERT_DISC_ADJ"(PA_CL_GB_VERT_DISC_ADJ="bits"{?="DATA_REGISTER"b32}"bitfields"{?="DATA_REGISTER"b32}"u32All"I"i32All"i"f32All"f)"PA_CL_GB_HORZ_CLIP_ADJ"(PA_CL_GB_HORZ_CLIP_ADJ="bits"{?="DATA_REGISTER"b32}"bitfields"{?="DATA_REGISTER"b32}"u32All"I"i32All"i"f32All"f)"PA_CL_GB_HORZ_DISC_ADJ"(PA_CL_GB_HORZ_DISC_ADJ="bits"{?="DATA_REGISTER"b32}"bitfields"{?="DATA_REGISTER"b32}"u32All"I"i32All"i"f32All"f)"PA_SC_AA_SAMPLE_LOCS_PIXEL_X0Y0"[4(PA_SC_AA_SAMPLE_LOCS_PIXEL_X0Y0_0="bits"{?="S0_X"b4"S0_Y"b4"S1_X"b4"S1_Y"b4"S2_X"b4"S2_Y"b4"S3_X"b4"S3_Y"b4}"bitfields"{?="S0_X"b4"S0_Y"b4"S1_X"b4"S1_Y"b4"S2_X"b4"S2_Y"b4"S3_X"b4"S3_Y"b4}"u32All"I"i32All"i"f32All"f)]"PA_SC_AA_SAMPLE_LOCS_PIXEL_X1Y0"[4(PA_SC_AA_SAMPLE_LOCS_PIXEL_X1Y0_0="bits"{?="S0_X"b4"S0_Y"b4"S1_X"b4"S1_Y"b4"S2_X"b4"S2_Y"b4"S3_X"b4"S3_Y"b4}"bitfields"{?="S0_X"b4"S0_Y"b4"S1_X"b4"S1_Y"b4"S2_X"b4"S2_Y"b4"S3_X"b4"S3_Y"b4}"u32All"I"i32All"i"f32All"f)]"PA_SC_AA_SAMPLE_LOCS_PIXEL_X0Y1"[4(PA_SC_AA_SAMPLE_LOCS_PIXEL_X0Y1_0="bits"{?="S0_X"b4"S0_Y"b4"S1_X"b4"S1_Y"b4"S2_X"b4"S2_Y"b4"S3_X"b4"S3_Y"b4}"bitfields"{?="S0_X"b4"S0_Y"b4"S1_X"b4"S1_Y"b4"S2_X"b4"S2_Y"b4"S3_X"b4"S3_Y"b4}"u32All"I"i32All"i"f32All"f)]"PA_SC_AA_SAMPLE_LOCS_PIXEL_X1Y1"[4(PA_SC_AA_SAMPLE_LOCS_PIXEL_X1Y1_0="bits"{?="S0_X"b4"S0_Y"b4"S1_X"b4"S1_Y"b4"S2_X"b4"S2_Y"b4"S3_X"b4"S3_Y"b4}"bitfields"{?="S0_X"b4"S0_Y"b4"S1_X"b4"S1_Y"b4"S2_X"b4"S2_Y"b4"S3_X"b4"S3_Y"b4}"u32All"I"i32All"i"f32All"f)]"PA_SC_BINNER_CNTL_0"(PA_SC_BINNER_CNTL_0="bits"{?="BINNING_MODE"b2"BIN_SIZE_X"b1"BIN_SIZE_Y"b1"BIN_SIZE_X_EXTEND"b3"BIN_SIZE_Y_EXTEND"b3"CONTEXT_STATES_PER_BIN"b3"PERSISTENT_STATES_PER_BIN"b5"DISABLE_START_OF_PRIM"b1"FPOVS_PER_BATCH"b8"OPTIMAL_BIN_SELECTION"b1"FLUSH_ON_BINNING_TRANSITION"b1"BIN_MAPPING_MODE"b2"FSR_EXPANSION_ENABLE"b1}"bitfields"{?="BINNING_MODE"b2"BIN_SIZE_X"b1"BIN_SIZE_Y"b1"BIN_SIZE_X_EXTEND"b3"BIN_SIZE_Y_EXTEND"b3"CONTEXT_STATES_PER_BIN"b3"PERSISTENT_STATES_PER_BIN"b5"DISABLE_START_OF_PRIM"b1"FPOVS_PER_BATCH"b8"OPTIMAL_BIN_SELECTION"b1"FLUSH_ON_BINNING_TRANSITION"b1"BIN_MAPPING_MODE"b2"FSR_EXPANSION_ENABLE"b1}"u32All"I"i32All"i"f32All"f)"PA_SC_BINNER_CNTL_1"(PA_SC_BINNER_CNTL_1="bits"{?="MAX_ALLOC_COUNT"b16"MAX_PRIM_PER_BATCH"b16}"bitfields"{?="MAX_ALLOC_COUNT"b16"MAX_PRIM_PER_BATCH"b16}"u32All"I"i32All"i"f32All"f)"PA_STEREO_CNTL"(PA_STEREO_CNTL="bits"{?=""b1"STEREO_MODE"b4"RT_SLICE_MODE"b3"RT_SLICE_OFFSET"b4""b4"VP_ID_MODE"b3"VP_ID_OFFSET"b4""b1"FSR_MODE"b2"FSR_OFFSET"b2""b4}"bitfields"{?=""b1"STEREO_MODE"b4"RT_SLICE_MODE"b3"RT_SLICE_OFFSET"b4""b4"VP_ID_MODE"b3"VP_ID_OFFSET"b4""b1"FSR_MODE"b2"FSR_OFFSET"b2""b4}"u32All"I"i32All"i"f32All"f)"SPI_BARYC_SSAA_CNTL__GFX10_3"(SPI_BARYC_SSAA_CNTL="bits"{?="CENTER_SSAA_MODE"b1"CENTROID_SSAA_MODE"b1""b30}"bitfields"{?="CENTER_SSAA_MODE"b1"CENTROID_SSAA_MODE"b1""b30}"u32All"I"i32All"i"f32All"f)"VGT_REUSE_OFF"(VGT_REUSE_OFF="bits"{?="REUSE_OFF"b1""b31}"bitfields"{?="REUSE_OFF"b1""b31}"u32All"I"i32All"i"f32All"f)"hwCBRegs"[8(GFX10_HwCBRegsRec=""{?="CB_COLOR_BASE"(CB_COLOR0_BASE="bits"{?="BASE_256B"b32}"bitfields"{?="BASE_256B"b32}"u32All"I"i32All"i"f32All"f)"CB_COLOR_PITCH"(CB_COLOR0_PITCH="bits"{?="TILE_MAX"b11""b9"FMASK_TILE_MAX"b11""b1}"bitfields"{?="TILE_MAX"b11""b9"FMASK_TILE_MAX"b11""b1}"u32All"I"i32All"i"f32All"f)"CB_COLOR_SLICE"(CB_COLOR0_SLICE="bits"{?="TILE_MAX"b22""b10}"bitfields"{?="TILE_MAX"b22""b10}"u32All"I"i32All"i"f32All"f)"CB_COLOR_VIEW"(CB_COLOR0_VIEW="bits"{?="SLICE_START"b13"SLICE_MAX"b13"MIP_LEVEL"b4""b2}"bitfields"{?="SLICE_START"b13"SLICE_MAX"b13"MIP_LEVEL"b4""b2}"u32All"I"i32All"i"f32All"f)"CB_COLOR_INFO"(CB_COLOR0_INFO="bits"{?="ENDIAN"b2"FORMAT"b5"LINEAR_GENERAL"b1"NUMBER_TYPE"b3"COMP_SWAP"b2"FAST_CLEAR"b1"COMPRESSION"b1"BLEND_CLAMP"b1"BLEND_BYPASS"b1"SIMPLE_FLOAT"b1"ROUND_MODE"b1"CMASK_IS_LINEAR"b1"BLEND_OPT_DONT_RD_DST"b3"BLEND_OPT_DISCARD_PIXEL"b3"FMASK_COMPRESSION_DISABLE"b1"FMASK_COMPRESS_1FRAG_ONLY"b1"DCC_ENABLE"b1"CMASK_ADDR_TYPE"b2""b1}"bitfields"{?="ENDIAN"b2"FORMAT"b5"LINEAR_GENERAL"b1"NUMBER_TYPE"b3"COMP_SWAP"b2"FAST_CLEAR"b1"COMPRESSION"b1"BLEND_CLAMP"b1"BLEND_BYPASS"b1"SIMPLE_FLOAT"b1"ROUND_MODE"b1"CMASK_IS_LINEAR"b1"BLEND_OPT_DONT_RD_DST"b3"BLEND_OPT_DISCARD_PIXEL"b3"FMASK_COMPRESSION_DISABLE"b1"FMASK_COMPRESS_1FRAG_ONLY"b1"DCC_ENABLE"b1"CMASK_ADDR_TYPE"b2""b1}"gfx10_1"{?=""b31"ALT_TILE_MODE"b1}"gfx10_3"{?=""b31"NBC_TILING"b1}"u32All"I"i32All"i"f32All"f)"CB_COLOR_ATTRIB"(CB_COLOR0_ATTRIB="bits"{?="TILE_MODE_INDEX"b5"FMASK_TILE_MODE_INDEX"b5"FMASK_BANK_HEIGHT"b2"NUM_SAMPLES"b3"NUM_FRAGMENTS"b2"FORCE_DST_ALPHA_1"b1"DISABLE_FMASK_NOFETCH_OPT"b1"LIMIT_COLOR_FETCH_TO_256B_MAX"b1""b12}"bitfields"{?="TILE_MODE_INDEX"b5"FMASK_TILE_MODE_INDEX"b5"FMASK_BANK_HEIGHT"b2"NUM_SAMPLES"b3"NUM_FRAGMENTS"b2"FORCE_DST_ALPHA_1"b1"DISABLE_FMASK_NOFETCH_OPT"b1"LIMIT_COLOR_FETCH_TO_256B_MAX"b1""b12}"u32All"I"i32All"i"f32All"f)"CB_COLOR_DCC_CONTROL"(CB_COLOR0_DCC_CONTROL="bits"{?="OVERWRITE_COMBINER_DISABLE"b1"KEY_CLEAR_ENABLE"b1"MAX_UNCOMPRESSED_BLOCK_SIZE"b2"MIN_COMPRESSED_BLOCK_SIZE"b1"MAX_COMPRESSED_BLOCK_SIZE"b2"COLOR_TRANSFORM"b2"INDEPENDENT_64B_BLOCKS"b1"LOSSY_RGB_PRECISION"b4"LOSSY_ALPHA_PRECISION"b4"DISABLE_CONSTANT_ENCODE_REG"b1"ENABLE_CONSTANT_ENCODE_REG_WRITE"b1"INDEPENDENT_128B_BLOCKS"b1""b11}"bitfields"{?="OVERWRITE_COMBINER_DISABLE"b1"KEY_CLEAR_ENABLE"b1"MAX_UNCOMPRESSED_BLOCK_SIZE"b2"MIN_COMPRESSED_BLOCK_SIZE"b1"MAX_COMPRESSED_BLOCK_SIZE"b2"COLOR_TRANSFORM"b2"INDEPENDENT_64B_BLOCKS"b1"LOSSY_RGB_PRECISION"b4"LOSSY_ALPHA_PRECISION"b4"DISABLE_CONSTANT_ENCODE_REG"b1"ENABLE_CONSTANT_ENCODE_REG_WRITE"b1"INDEPENDENT_128B_BLOCKS"b1""b11}"gfx10_3"{?=""b21"SKIP_LOW_COMP_RATIO"b1"DCC_COMPRESS_DISABLE"b1""b9}"u32All"I"i32All"i"f32All"f)"CB_COLOR_CMASK"(CB_COLOR0_CMASK="bits"{?="BASE_256B"b32}"bitfields"{?="BASE_256B"b32}"u32All"I"i32All"i"f32All"f)"CB_COLOR_CMASK_SLICE"(CB_COLOR0_CMASK_SLICE="bits"{?="TILE_MAX"b14""b18}"bitfields"{?="TILE_MAX"b14""b18}"u32All"I"i32All"i"f32All"f)"CB_COLOR_FMASK"(CB_COLOR0_FMASK="bits"{?="BASE_256B"b32}"bitfields"{?="BASE_256B"b32}"u32All"I"i32All"i"f32All"f)"CB_COLOR_FMASK_SLICE"(CB_COLOR0_FMASK_SLICE="bits"{?="TILE_MAX"b22""b10}"bitfields"{?="TILE_MAX"b22""b10}"u32All"I"i32All"i"f32All"f)"CB_COLOR_CLEAR_WORD0"(CB_COLOR0_CLEAR_WORD0="bits"{?="CLEAR_WORD0"b32}"bitfields"{?="CLEAR_WORD0"b32}"u32All"I"i32All"i"f32All"f)"CB_COLOR_CLEAR_WORD1"(CB_COLOR0_CLEAR_WORD1="bits"{?="CLEAR_WORD1"b32}"bitfields"{?="CLEAR_WORD1"b32}"u32All"I"i32All"i"f32All"f)"CB_COLOR_DCC_BASE"(CB_COLOR0_DCC_BASE="bits"{?="BASE_256B"b32}"bitfields"{?="BASE_256B"b32}"u32All"I"i32All"i"f32All"f)"CB_COLOR_BASE_EXT"(CB_COLOR0_BASE_EXT="bits"{?="BASE_256B"b8""b24}"bitfields"{?="BASE_256B"b8""b24}"u32All"I"i32All"i"f32All"f)"CB_COLOR_CMASK_BASE_EXT"(CB_COLOR0_CMASK_BASE_EXT="bits"{?="BASE_256B"b8""b24}"bitfields"{?="BASE_256B"b8""b24}"u32All"I"i32All"i"f32All"f)"CB_COLOR_FMASK_BASE_EXT"(CB_COLOR0_FMASK_BASE_EXT="bits"{?="BASE_256B"b8""b24}"bitfields"{?="BASE_256B"b8""b24}"u32All"I"i32All"i"f32All"f)"CB_COLOR_DCC_BASE_EXT"(CB_COLOR0_DCC_BASE_EXT="bits"{?="BASE_256B"b8""b24}"bitfields"{?="BASE_256B"b8""b24}"u32All"I"i32All"i"f32All"f)"CB_COLOR_ATTRIB2"(CB_COLOR0_ATTRIB2="bits"{?="MIP0_HEIGHT"b14"MIP0_WIDTH"b14"MAX_MIP"b4}"bitfields"{?="MIP0_HEIGHT"b14"MIP0_WIDTH"b14"MAX_MIP"b4}"u32All"I"i32All"i"f32All"f)"CB_COLOR_ATTRIB3"(CB_COLOR0_ATTRIB3="bits"{?="MIP0_DEPTH"b13"META_LINEAR"b1"COLOR_SW_MODE"b5"FMASK_SW_MODE"b5"RESOURCE_TYPE"b2"CMASK_PIPE_ALIGNED"b1"RESOURCE_LEVEL"b3"DCC_PIPE_ALIGNED"b1""b1}"bitfields"{?="MIP0_DEPTH"b13"META_LINEAR"b1"COLOR_SW_MODE"b5"FMASK_SW_MODE"b5"RESOURCE_TYPE"b2"CMASK_PIPE_ALIGNED"b1"RESOURCE_LEVEL"b3"DCC_PIPE_ALIGNED"b1""b1}"gfx10_3"{?=""b31"VRS_RATE_HINT_ENABLE"b1}"u32All"I"i32All"i"f32All"f)}"u32All"[20I])]"hwDBRegs"(GFX10_HwDBRegsRec=""{?="DB_DEPTH_VIEW"(DB_DEPTH_VIEW="bits"{?="SLICE_START"b11"SLICE_START_HI"b2"SLICE_MAX"b11"Z_READ_ONLY"b1"STENCIL_READ_ONLY"b1"MIPID"b4"SLICE_MAX_HI"b2}"bitfields"{?="SLICE_START"b11"SLICE_START_HI"b2"SLICE_MAX"b11"Z_READ_ONLY"b1"STENCIL_READ_ONLY"b1"MIPID"b4"SLICE_MAX_HI"b2}"u32All"I"i32All"i"f32All"f)"DB_HTILE_DATA_BASE"(DB_HTILE_DATA_BASE="bits"{?="BASE_256B"b32}"bitfields"{?="BASE_256B"b32}"u32All"I"i32All"i"f32All"f)"DB_DEPTH_SIZE_XY"(DB_DEPTH_SIZE_XY="bits"{?="X_MAX"b14""b2"Y_MAX"b14""b2}"bitfields"{?="X_MAX"b14""b2"Y_MAX"b14""b2}"u32All"I"i32All"i"f32All"f)"DB_STENCIL_CLEAR"(DB_STENCIL_CLEAR="bits"{?="CLEAR"b8""b24}"bitfields"{?="CLEAR"b8""b24}"u32All"I"i32All"i"f32All"f)"DB_DEPTH_CLEAR"(DB_DEPTH_CLEAR="bits"{?="DEPTH_CLEAR"b32}"bitfields"{?="DEPTH_CLEAR"b32}"u32All"I"i32All"i"f32All"f)"DB_Z_INFO"(DB_Z_INFO="bits"{?="FORMAT"b2"NUM_SAMPLES"b2"SW_MODE"b5"FAULT_BEHAVIOR"b2"ITERATE_FLUSH"b1"PARTIALLY_RESIDENT"b1"RESERVED_FIELD_1"b3"MAXMIP"b4"ITERATE_256"b1""b2"DECOMPRESS_ON_N_ZPLANES"b4"ALLOW_EXPCLEAR"b1"READ_SIZE"b1"TILE_SURFACE_ENABLE"b1""b1"ZRANGE_PRECISION"b1}"bitfields"{?="FORMAT"b2"NUM_SAMPLES"b2"SW_MODE"b5"FAULT_BEHAVIOR"b2"ITERATE_FLUSH"b1"PARTIALLY_RESIDENT"b1"RESERVED_FIELD_1"b3"MAXMIP"b4"ITERATE_256"b1""b2"DECOMPRESS_ON_N_ZPLANES"b4"ALLOW_EXPCLEAR"b1"READ_SIZE"b1"TILE_SURFACE_ENABLE"b1""b1"ZRANGE_PRECISION"b1}"u32All"I"i32All"i"f32All"f)"DB_STENCIL_INFO"(DB_STENCIL_INFO="bits"{?="FORMAT"b1""b3"SW_MODE"b5"FAULT_BEHAVIOR"b2"ITERATE_FLUSH"b1"PARTIALLY_RESIDENT"b1"RESERVED_FIELD_1"b3""b4"ITERATE_256"b1""b6"ALLOW_EXPCLEAR"b1""b1"TILE_STENCIL_DISABLE"b1""b2}"bitfields"{?="FORMAT"b1""b3"SW_MODE"b5"FAULT_BEHAVIOR"b2"ITERATE_FLUSH"b1"PARTIALLY_RESIDENT"b1"RESERVED_FIELD_1"b3""b4"ITERATE_256"b1""b6"ALLOW_EXPCLEAR"b1""b1"TILE_STENCIL_DISABLE"b1""b2}"u32All"I"i32All"i"f32All"f)"DB_Z_READ_BASE"(DB_Z_READ_BASE="bits"{?="BASE_256B"b32}"bitfields"{?="BASE_256B"b32}"u32All"I"i32All"i"f32All"f)"DB_STENCIL_READ_BASE"(DB_STENCIL_READ_BASE="bits"{?="BASE_256B"b32}"bitfields"{?="BASE_256B"b32}"u32All"I"i32All"i"f32All"f)"DB_Z_WRITE_BASE"(DB_Z_WRITE_BASE="bits"{?="BASE_256B"b32}"bitfields"{?="BASE_256B"b32}"u32All"I"i32All"i"f32All"f)"DB_STENCIL_WRITE_BASE"(DB_STENCIL_WRITE_BASE="bits"{?="BASE_256B"b32}"bitfields"{?="BASE_256B"b32}"u32All"I"i32All"i"f32All"f)"DB_Z_READ_BASE_HI"(DB_Z_READ_BASE_HI="bits"{?="BASE_HI"b8""b24}"bitfields"{?="BASE_HI"b8""b24}"u32All"I"i32All"i"f32All"f)"DB_STENCIL_READ_BASE_HI"(DB_STENCIL_READ_BASE_HI="bits"{?="BASE_HI"b8""b24}"bitfields"{?="BASE_HI"b8""b24}"u32All"I"i32All"i"f32All"f)"DB_Z_WRITE_BASE_HI"(DB_Z_WRITE_BASE_HI="bits"{?="BASE_HI"b8""b24}"bitfields"{?="BASE_HI"b8""b24}"u32All"I"i32All"i"f32All"f)"DB_STENCIL_WRITE_BASE_HI"(DB_STENCIL_WRITE_BASE_HI="bits"{?="BASE_HI"b8""b24}"bitfields"{?="BASE_HI"b8""b24}"u32All"I"i32All"i"f32All"f)"DB_HTILE_DATA_BASE_HI"(DB_HTILE_DATA_BASE_HI="bits"{?="BASE_HI"b8""b24}"bitfields"{?="BASE_HI"b8""b24}"u32All"I"i32All"i"f32All"f)"DB_HTILE_SURFACE"(DB_HTILE_SURFACE="bits"{?="RESERVED_FIELD_1"b1"FULL_CACHE"b1"RESERVED_FIELD_2"b1"RESERVED_FIELD_3"b1"RESERVED_FIELD_4"b6"RESERVED_FIELD_5"b6"DST_OUTSIDE_ZERO_TO_ONE"b1"RESERVED_FIELD_6"b1"PIPE_ALIGNED"b1""b13}"bitfields"{?="RESERVED_FIELD_1"b1"FULL_CACHE"b1"RESERVED_FIELD_2"b1"RESERVED_FIELD_3"b1"RESERVED_FIELD_4"b6"RESERVED_FIELD_5"b6"DST_OUTSIDE_ZERO_TO_ONE"b1"RESERVED_FIELD_6"b1"PIPE_ALIGNED"b1""b13}"gfx10_3"{?=""b19"VRS_HTILE_ENCODING"b2""b11}"u32All"I"i32All"i"f32All"f)"DB_PRELOAD_CONTROL"(DB_PRELOAD_CONTROL="bits"{?="START_X"b8"START_Y"b8"MAX_X"b8"MAX_Y"b8}"bitfields"{?="START_X"b8"START_Y"b8"MAX_X"b8"MAX_Y"b8}"u32All"I"i32All"i"f32All"f)}"u32All"[18I])"fsrCtxRegs"{GFX10_FsrCtxRegs="PA_SC_FSR_EN"(PA_SC_FSR_EN="bits"{?="FSR_EN_MAX_VIEWS"b16"FSR_THIN_LINE_WIDTH_ADJ_ENABLE"b1"FSR_THIN_LINE_WIDTH_ADJ_THRESHOLD"b5"FSR_LOWER_OFFSET_ADJUST"b3"FSR_UPPER_OFFSET_ADJUST"b3""b2"FSR_BB_OPTIMIZATION_DISABLE"b1"OR_RED_FSR_EN"b1}"bitfields"{?="FSR_EN_MAX_VIEWS"b16"FSR_THIN_LINE_WIDTH_ADJ_ENABLE"b1"FSR_THIN_LINE_WIDTH_ADJ_THRESHOLD"b5"FSR_LOWER_OFFSET_ADJUST"b3"FSR_UPPER_OFFSET_ADJUST"b3""b2"FSR_BB_OPTIMIZATION_DISABLE"b1"OR_RED_FSR_EN"b1}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_FBW_RECURSIONS_X"(PA_SC_FSR_FBW_RECURSIONS_X="bits"{?="X"b3""b29}"bitfields"{?="X"b3""b29}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_FBW_RECURSIONS_Y"(PA_SC_FSR_FBW_RECURSIONS_Y="bits"{?="Y"b3""b29}"bitfields"{?="Y"b3""b29}"u32All"I"i32All"i"f32All"f)}}"renderEncoderHwUCfgRegs"{GFX10_RenderEncoderHwUCfgRegsRec="GE_MULTI_PRIM_IB_RESET_EN"(GE_MULTI_PRIM_IB_RESET_EN="bits"{?="RESET_EN"b1"MATCH_ALL_BITS"b1""b30}"bitfields"{?="RESET_EN"b1"MATCH_ALL_BITS"b1""b30}"u32All"I"i32All"i"f32All"f)"GE_STEREO_CNTL"(GE_STEREO_CNTL="bits"{?="RT_SLICE"b3"VIEWPORT"b4"FSR_SELECT"b1"EN_STEREO"b1""b23}"bitfields"{?="RT_SLICE"b3"VIEWPORT"b4"FSR_SELECT"b1"EN_STEREO"b1""b23}"u32All"I"i32All"i"f32All"f)"GE_VRS_RATE__GFX10_3"(GE_VRS_RATE="bits"{?="RATE_X"b2""b2"RATE_Y"b2""b26}"bitfields"{?="RATE_X"b2""b2"RATE_Y"b2""b26}"u32All"I"i32All"i"f32All"f)"VGT_TF_RING_SIZE"(VGT_TF_RING_SIZE="bits"{?="SIZE"b16""b16}"bitfields"{?="SIZE"b16""b16}"u32All"I"i32All"i"f32All"f)"VGT_HS_OFFCHIP_PARAM"(VGT_HS_OFFCHIP_PARAM="gfx10_1"{?="OFFCHIP_BUFFERING"b9"OFFCHIP_GRANULARITY"b2""b21}"gfx10_3"{?="OFFCHIP_BUFFERING"b10"OFFCHIP_GRANULARITY"b2""b20}"u32All"I"i32All"i"f32All"f)"VGT_TF_MEMORY_BASE"(VGT_TF_MEMORY_BASE="bits"{?="BASE"b32}"bitfields"{?="BASE"b32}"u32All"I"i32All"i"f32All"f)"VGT_TF_MEMORY_BASE_HI"(VGT_TF_MEMORY_BASE_HI="bits"{?="BASE_HI"b8""b24}"bitfields"{?="BASE_HI"b8""b24}"u32All"I"i32All"i"f32All"f)"fsrUCfgRegs"{GFX10_FsrUCfgRegsRec="PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_ALPHA_0_3"(PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_ALPHA_0_3="bits"{?="ALPHA0"b8"ALPHA1"b8"ALPHA2"b8"ALPHA3"b8}"bitfields"{?="ALPHA0"b8"ALPHA1"b8"ALPHA2"b8"ALPHA3"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_ALPHA_4_7"(PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_ALPHA_4_7="bits"{?="ALPHA4"b8"ALPHA5"b8"ALPHA6"b8"ALPHA7"b8}"bitfields"{?="ALPHA4"b8"ALPHA5"b8"ALPHA6"b8"ALPHA7"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_POS_0_1"(PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_POS_0_1="bits"{?="YPOS_0"b8"XPOS_0"b8"YPOS_1"b8"XPOS_1"b8}"bitfields"{?="YPOS_0"b8"XPOS_0"b8"YPOS_1"b8"XPOS_1"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_POS_2_3"(PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_POS_2_3="bits"{?="YPOS_2"b8"XPOS_2"b8"YPOS_3"b8"XPOS_3"b8}"bitfields"{?="YPOS_2"b8"XPOS_2"b8"YPOS_3"b8"XPOS_3"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_POS_4_5"(PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_POS_4_5="bits"{?="YPOS_4"b8"XPOS_4"b8"YPOS_5"b8"XPOS_5"b8}"bitfields"{?="YPOS_4"b8"XPOS_4"b8"YPOS_5"b8"XPOS_5"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_POS_6_SHIFT"(PA_SC_FSR_GFX_PIPE0_LEFT_HDIR_POS_6_SHIFT="bits"{?="YPOS_6"b8"XPOS_6"b8"YPOS_SHIFT"b4"XPOS_SHIFT"b4""b8}"bitfields"{?="YPOS_6"b8"XPOS_6"b8"YPOS_SHIFT"b4"XPOS_SHIFT"b4""b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_ALPHA_0_3"(PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_ALPHA_0_3="bits"{?="ALPHA0"b8"ALPHA1"b8"ALPHA2"b8"ALPHA3"b8}"bitfields"{?="ALPHA0"b8"ALPHA1"b8"ALPHA2"b8"ALPHA3"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_ALPHA_4_7"(PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_ALPHA_4_7="bits"{?="ALPHA4"b8"ALPHA5"b8"ALPHA6"b8"ALPHA7"b8}"bitfields"{?="ALPHA4"b8"ALPHA5"b8"ALPHA6"b8"ALPHA7"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_POS_0_1"(PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_POS_0_1="bits"{?="YPOS_0"b8"XPOS_0"b8"YPOS_1"b8"XPOS_1"b8}"bitfields"{?="YPOS_0"b8"XPOS_0"b8"YPOS_1"b8"XPOS_1"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_POS_2_3"(PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_POS_2_3="bits"{?="YPOS_2"b8"XPOS_2"b8"YPOS_3"b8"XPOS_3"b8}"bitfields"{?="YPOS_2"b8"XPOS_2"b8"YPOS_3"b8"XPOS_3"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_POS_4_5"(PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_POS_4_5="bits"{?="YPOS_4"b8"XPOS_4"b8"YPOS_5"b8"XPOS_5"b8}"bitfields"{?="YPOS_4"b8"XPOS_4"b8"YPOS_5"b8"XPOS_5"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_POS_6_SHIFT"(PA_SC_FSR_GFX_PIPE0_LEFT_VDIR_POS_6_SHIFT="bits"{?="YPOS_6"b8"XPOS_6"b8"YPOS_SHIFT"b4"XPOS_SHIFT"b4""b8}"bitfields"{?="YPOS_6"b8"XPOS_6"b8"YPOS_SHIFT"b4"XPOS_SHIFT"b4""b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_LEFT_WINDOW_BR"(PA_SC_FSR_GFX_PIPE0_LEFT_WINDOW_BR="bits"{?="BOTTOM_RIGHT_X"b15""b1"BOTTOM_RIGHT_Y"b15""b1}"bitfields"{?="BOTTOM_RIGHT_X"b15""b1"BOTTOM_RIGHT_Y"b15""b1}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_LEFT_WINDOW_TL"(PA_SC_FSR_GFX_PIPE0_LEFT_WINDOW_TL="bits"{?="TOP_LEFT_X"b15""b1"TOP_LEFT_Y"b15""b1}"bitfields"{?="TOP_LEFT_X"b15""b1"TOP_LEFT_Y"b15""b1}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_ALPHA_0_3"(PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_ALPHA_0_3="bits"{?="ALPHA0"b8"ALPHA1"b8"ALPHA2"b8"ALPHA3"b8}"bitfields"{?="ALPHA0"b8"ALPHA1"b8"ALPHA2"b8"ALPHA3"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_ALPHA_4_7"(PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_ALPHA_4_7="bits"{?="ALPHA4"b8"ALPHA5"b8"ALPHA6"b8"ALPHA7"b8}"bitfields"{?="ALPHA4"b8"ALPHA5"b8"ALPHA6"b8"ALPHA7"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_POS_0_1"(PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_POS_0_1="bits"{?="YPOS_0"b8"XPOS_0"b8"YPOS_1"b8"XPOS_1"b8}"bitfields"{?="YPOS_0"b8"XPOS_0"b8"YPOS_1"b8"XPOS_1"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_POS_2_3"(PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_POS_2_3="bits"{?="YPOS_2"b8"XPOS_2"b8"YPOS_3"b8"XPOS_3"b8}"bitfields"{?="YPOS_2"b8"XPOS_2"b8"YPOS_3"b8"XPOS_3"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_POS_4_5"(PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_POS_4_5="bits"{?="YPOS_4"b8"XPOS_4"b8"YPOS_5"b8"XPOS_5"b8}"bitfields"{?="YPOS_4"b8"XPOS_4"b8"YPOS_5"b8"XPOS_5"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_POS_6_SHIFT"(PA_SC_FSR_GFX_PIPE0_RIGHT_HDIR_POS_6_SHIFT="bits"{?="YPOS_6"b8"XPOS_6"b8"YPOS_SHIFT"b4"XPOS_SHIFT"b4""b8}"bitfields"{?="YPOS_6"b8"XPOS_6"b8"YPOS_SHIFT"b4"XPOS_SHIFT"b4""b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_ALPHA_0_3"(PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_ALPHA_0_3="bits"{?="ALPHA0"b8"ALPHA1"b8"ALPHA2"b8"ALPHA3"b8}"bitfields"{?="ALPHA0"b8"ALPHA1"b8"ALPHA2"b8"ALPHA3"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_ALPHA_4_7"(PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_ALPHA_4_7="bits"{?="ALPHA4"b8"ALPHA5"b8"ALPHA6"b8"ALPHA7"b8}"bitfields"{?="ALPHA4"b8"ALPHA5"b8"ALPHA6"b8"ALPHA7"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_POS_0_1"(PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_POS_0_1="bits"{?="YPOS_0"b8"XPOS_0"b8"YPOS_1"b8"XPOS_1"b8}"bitfields"{?="YPOS_0"b8"XPOS_0"b8"YPOS_1"b8"XPOS_1"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_POS_2_3"(PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_POS_2_3="bits"{?="YPOS_2"b8"XPOS_2"b8"YPOS_3"b8"XPOS_3"b8}"bitfields"{?="YPOS_2"b8"XPOS_2"b8"YPOS_3"b8"XPOS_3"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_POS_4_5"(PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_POS_4_5="bits"{?="YPOS_4"b8"XPOS_4"b8"YPOS_5"b8"XPOS_5"b8}"bitfields"{?="YPOS_4"b8"XPOS_4"b8"YPOS_5"b8"XPOS_5"b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_POS_6_SHIFT"(PA_SC_FSR_GFX_PIPE0_RIGHT_VDIR_POS_6_SHIFT="bits"{?="YPOS_6"b8"XPOS_6"b8"YPOS_SHIFT"b4"XPOS_SHIFT"b4""b8}"bitfields"{?="YPOS_6"b8"XPOS_6"b8"YPOS_SHIFT"b4"XPOS_SHIFT"b4""b8}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_RIGHT_WINDOW_BR"(PA_SC_FSR_GFX_PIPE0_RIGHT_WINDOW_BR="bits"{?="BOTTOM_RIGHT_X"b15""b1"BOTTOM_RIGHT_Y"b15""b1}"bitfields"{?="BOTTOM_RIGHT_X"b15""b1"BOTTOM_RIGHT_Y"b15""b1}"u32All"I"i32All"i"f32All"f)"PA_SC_FSR_GFX_PIPE0_RIGHT_WINDOW_TL"(PA_SC_FSR_GFX_PIPE0_RIGHT_WINDOW_TL="bits"{?="TOP_LEFT_X"b15""b1"TOP_LEFT_Y"b15""b1}"bitfields"{?="TOP_LEFT_X"b15""b1"TOP_LEFT_Y"b15""b1}"u32All"I"i32All"i"f32All"f)}}"currRenderPipelineHwCtxRegs"{GFX10_RenderPipelineHwCtxRegsRec="CB_TARGET_MASK"(CB_TARGET_MASK="bits"{?="TARGET0_ENABLE"b4"TARGET1_ENABLE"b4"TARGET2_ENABLE"b4"TARGET3_ENABLE"b4"TARGET4_ENABLE"b4"TARGET5_ENABLE"b4"TARGET6_ENABLE"b4"TARGET7_ENABLE"b4}"bitfields"{?="TARGET0_ENABLE"b4"TARGET1_ENABLE"b4"TARGET2_ENABLE"b4"TARGET3_ENABLE"b4"TARGET4_ENABLE"b4"TARGET5_ENABLE"b4"TARGET6_ENABLE"b4"TARGET7_ENABLE"b4}"u32All"I"i32All"i"f32All"f)"CB_SHADER_MASK"(CB_SHADER_MASK="bits"{?="OUTPUT0_ENABLE"b4"OUTPUT1_ENABLE"b4"OUTPUT2_ENABLE"b4"OUTPUT3_ENABLE"b4"OUTPUT4_ENABLE"b4"OUTPUT5_ENABLE"b4"OUTPUT6_ENABLE"b4"OUTPUT7_ENABLE"b4}"bitfields"{?="OUTPUT0_ENABLE"b4"OUTPUT1_ENABLE"b4"OUTPUT2_ENABLE"b4"OUTPUT3_ENABLE"b4"OUTPUT4_ENABLE"b4"OUTPUT5_ENABLE"b4"OUTPUT6_ENABLE"b4"OUTPUT7_ENABLE"b4}"u32All"I"i32All"i"f32All"f)"CB_BLEND_CONTROL_MRT"[8(CB_BLEND0_CONTROL="bits"{?="COLOR_SRCBLEND"b5"COLOR_COMB_FCN"b3"COLOR_DESTBLEND"b5""b3"ALPHA_SRCBLEND"b5"ALPHA_COMB_FCN"b3"ALPHA_DESTBLEND"b5"SEPARATE_ALPHA_BLEND"b1"ENABLE"b1"DISABLE_ROP3"b1}"bitfields"{?="COLOR_SRCBLEND"b5"COLOR_COMB_FCN"b3"COLOR_DESTBLEND"b5""b3"ALPHA_SRCBLEND"b5"ALPHA_COMB_FCN"b3"ALPHA_DESTBLEND"b5"SEPARATE_ALPHA_BLEND"b1"ENABLE"b1"DISABLE_ROP3"b1}"u32All"I"i32All"i"f32All"f)]"CB_COLOR_CONTROL"(CB_COLOR_CONTROL="bits"{?="DISABLE_DUAL_QUAD"b1""b2"DEGAMMA_ENABLE"b1"MODE"b3""b9"ROP3"b8""b8}"bitfields"{?="DISABLE_DUAL_QUAD"b1""b2"DEGAMMA_ENABLE"b1"MODE"b3""b9"ROP3"b8""b8}"gfx10_3"{?=""b1"ENABLE_1FRAG_PS_INVOKE"b1""b30}"u32All"I"i32All"i"f32All"f)"DB_RENDER_OVERRIDE"(DB_RENDER_OVERRIDE="bits"{?="FORCE_HIZ_ENABLE"b2"FORCE_HIS_ENABLE0"b2"FORCE_HIS_ENABLE1"b2"FORCE_SHADER_Z_ORDER"b1"FAST_Z_DISABLE"b1"FAST_STENCIL_DISABLE"b1"NOOP_CULL_DISABLE"b1"FORCE_COLOR_KILL"b1"FORCE_Z_READ"b1"FORCE_STENCIL_READ"b1"FORCE_FULL_Z_RANGE"b2"FORCE_QC_SMASK_CONFLICT"b1"DISABLE_VIEWPORT_CLAMP"b1"IGNORE_SC_ZRANGE"b1"DISABLE_FULLY_COVERED"b1"FORCE_Z_LIMIT_SUMM"b2"MAX_TILES_IN_DTT"b5"DISABLE_TILE_RATE_TILES"b1"FORCE_Z_DIRTY"b1"FORCE_STENCIL_DIRTY"b1"FORCE_Z_VALID"b1"FORCE_STENCIL_VALID"b1"PRESERVE_COMPRESSION"b1}"bitfields"{?="FORCE_HIZ_ENABLE"b2"FORCE_HIS_ENABLE0"b2"FORCE_HIS_ENABLE1"b2"FORCE_SHADER_Z_ORDER"b1"FAST_Z_DISABLE"b1"FAST_STENCIL_DISABLE"b1"NOOP_CULL_DISABLE"b1"FORCE_COLOR_KILL"b1"FORCE_Z_READ"b1"FORCE_STENCIL_READ"b1"FORCE_FULL_Z_RANGE"b2"FORCE_QC_SMASK_CONFLICT"b1"DISABLE_VIEWPORT_CLAMP"b1"IGNORE_SC_ZRANGE"b1"DISABLE_FULLY_COVERED"b1"FORCE_Z_LIMIT_SUMM"b2"MAX_TILES_IN_DTT"b5"DISABLE_TILE_RATE_TILES"b1"FORCE_Z_DIRTY"b1"FORCE_STENCIL_DIRTY"b1"FORCE_Z_VALID"b1"FORCE_STENCIL_VALID"b1"PRESERVE_COMPRESSION"b1}"u32All"I"i32All"i"f32All"f)"DB_RENDER_OVERRIDE2"(DB_RENDER_OVERRIDE2="bits"{?="PARTIAL_SQUAD_LAUNCH_CONTROL"b2"PARTIAL_SQUAD_LAUNCH_COUNTDOWN"b3"DISABLE_ZMASK_EXPCLEAR_OPTIMIZATION"b1"DISABLE_SMEM_EXPCLEAR_OPTIMIZATION"b1"DISABLE_COLOR_ON_VALIDATION"b1"DECOMPRESS_Z_ON_FLUSH"b1"DISABLE_REG_SNOOP"b1"DEPTH_BOUNDS_HIER_DEPTH_DISABLE"b1"SEPARATE_HIZS_FUNC_ENABLE"b1"HIZ_ZFUNC"b3"HIS_SFUNC_FF"b3"HIS_SFUNC_BF"b3"PRESERVE_ZRANGE"b1"PRESERVE_SRESULTS"b1"DISABLE_FAST_PASS"b1""b1"ALLOW_PARTIAL_RES_HIER_KILL"b1""b6}"bitfields"{?="PARTIAL_SQUAD_LAUNCH_CONTROL"b2"PARTIAL_SQUAD_LAUNCH_COUNTDOWN"b3"DISABLE_ZMASK_EXPCLEAR_OPTIMIZATION"b1"DISABLE_SMEM_EXPCLEAR_OPTIMIZATION"b1"DISABLE_COLOR_ON_VALIDATION"b1"DECOMPRESS_Z_ON_FLUSH"b1"DISABLE_REG_SNOOP"b1"DEPTH_BOUNDS_HIER_DEPTH_DISABLE"b1"SEPARATE_HIZS_FUNC_ENABLE"b1"HIZ_ZFUNC"b3"HIS_SFUNC_FF"b3"HIS_SFUNC_BF"b3"PRESERVE_ZRANGE"b1"PRESERVE_SRESULTS"b1"DISABLE_FAST_PASS"b1""b1"ALLOW_PARTIAL_RES_HIER_KILL"b1""b6}"gfx10_3"{?=""b26"FORCE_VRS_RATE_FINE"b1"CENTROID_COMPUTATION_MODE"b2""b3}"u32All"I"i32All"i"f32All"f)"DB_EQAA"(DB_EQAA="bits"{?="MAX_ANCHOR_SAMPLES"b3""b1"PS_ITER_SAMPLES"b3""b1"MASK_EXPORT_NUM_SAMPLES"b3""b1"ALPHA_TO_MASK_NUM_SAMPLES"b3""b1"HIGH_QUALITY_INTERSECTIONS"b1"INCOHERENT_EQAA_READS"b1"INTERPOLATE_COMP_Z"b1"INTERPOLATE_SRC_Z"b1"STATIC_ANCHOR_ASSOCIATIONS"b1"ALPHA_TO_MASK_EQAA_DISABLE"b1""b2"OVERRASTERIZATION_AMOUNT"b3"ENABLE_POSTZ_OVERRASTERIZATION"b1""b4}"bitfields"{?="MAX_ANCHOR_SAMPLES"b3""b1"PS_ITER_SAMPLES"b3""b1"MASK_EXPORT_NUM_SAMPLES"b3""b1"ALPHA_TO_MASK_NUM_SAMPLES"b3""b1"HIGH_QUALITY_INTERSECTIONS"b1"INCOHERENT_EQAA_READS"b1"INTERPOLATE_COMP_Z"b1"INTERPOLATE_SRC_Z"b1"STATIC_ANCHOR_ASSOCIATIONS"b1"ALPHA_TO_MASK_EQAA_DISABLE"b1""b2"OVERRASTERIZATION_AMOUNT"b3"ENABLE_POSTZ_OVERRASTERIZATION"b1""b4}"u32All"I"i32All"i"f32All"f)"DB_SHADER_CONTROL"(DB_SHADER_CONTROL="bits"{?="Z_EXPORT_ENABLE"b1"STENCIL_TEST_VAL_EXPORT_ENABLE"b1"STENCIL_OP_VAL_EXPORT_ENABLE"b1""b1"Z_ORDER"b2"KILL_ENABLE"b1"COVERAGE_TO_MASK_ENABLE"b1"MASK_EXPORT_ENABLE"b1"EXEC_ON_HIER_FAIL"b1"EXEC_ON_NOOP"b1"ALPHA_TO_MASK_DISABLE"b1"DEPTH_BEFORE_SHADER"b1"CONSERVATIVE_Z_EXPORT"b2"DUAL_QUAD_DISABLE"b1"PRIMITIVE_ORDERED_PIXEL_SHADER"b1"EXEC_IF_OVERLAPPED"b1""b2"POPS_OVERLAP_NUM_SAMPLES"b3"PRE_SHADER_DEPTH_COVERAGE_ENABLE"b1""b8}"bitfields"{?="Z_EXPORT_ENABLE"b1"STENCIL_TEST_VAL_EXPORT_ENABLE"b1"STENCIL_OP_VAL_EXPORT_ENABLE"b1""b1"Z_ORDER"b2"KILL_ENABLE"b1"COVERAGE_TO_MASK_ENABLE"b1"MASK_EXPORT_ENABLE"b1"EXEC_ON_HIER_FAIL"b1"EXEC_ON_NOOP"b1"ALPHA_TO_MASK_DISABLE"b1"DEPTH_BEFORE_SHADER"b1"CONSERVATIVE_Z_EXPORT"b2"DUAL_QUAD_DISABLE"b1"PRIMITIVE_ORDERED_PIXEL_SHADER"b1"EXEC_IF_OVERLAPPED"b1""b2"POPS_OVERLAP_NUM_SAMPLES"b3"PRE_SHADER_DEPTH_COVERAGE_ENABLE"b1""b8}"u32All"I"i32All"i"f32All"f)"DB_ALPHA_TO_MASK"(DB_ALPHA_TO_MASK="bits"{?="ALPHA_TO_MASK_ENABLE"b1""b7"ALPHA_TO_MASK_OFFSET0"b2"ALPHA_TO_MASK_OFFSET1"b2"ALPHA_TO_MASK_OFFSET2"b2"ALPHA_TO_MASK_OFFSET3"b2"OFFSET_ROUND"b1""b15}"bitfields"{?="ALPHA_TO_MASK_ENABLE"b1""b7"ALPHA_TO_MASK_OFFSET0"b2"ALPHA_TO_MASK_OFFSET1"b2"ALPHA_TO_MASK_OFFSET2"b2"ALPHA_TO_MASK_OFFSET3"b2"OFFSET_ROUND"b1""b15}"u32All"I"i32All"i"f32All"f)"GE_MAX_OUTPUT_PER_SUBGROUP"(GE_MAX_OUTPUT_PER_SUBGROUP="bits"{?="MAX_VERTS_PER_SUBGROUP"b10""b22}"bitfields"{?="MAX_VERTS_PER_SUBGROUP"b10""b22}"u32All"I"i32All"i"f32All"f)"PA_CL_VS_OUT_CNTL"(PA_CL_VS_OUT_CNTL="bits"{?="CLIP_DIST_ENA_0"b1"CLIP_DIST_ENA_1"b1"CLIP_DIST_ENA_2"b1"CLIP_DIST_ENA_3"b1"CLIP_DIST_ENA_4"b1"CLIP_DIST_ENA_5"b1"CLIP_DIST_ENA_6"b1"CLIP_DIST_ENA_7"b1"CULL_DIST_ENA_0"b1"CULL_DIST_ENA_1"b1"CULL_DIST_ENA_2"b1"CULL_DIST_ENA_3"b1"CULL_DIST_ENA_4"b1"CULL_DIST_ENA_5"b1"CULL_DIST_ENA_6"b1"CULL_DIST_ENA_7"b1"USE_VTX_POINT_SIZE"b1"USE_VTX_EDGE_FLAG"b1"USE_VTX_RENDER_TARGET_INDX"b1"USE_VTX_VIEWPORT_INDX"b1"USE_VTX_KILL_FLAG"b1"VS_OUT_MISC_VEC_ENA"b1"VS_OUT_CCDIST0_VEC_ENA"b1"VS_OUT_CCDIST1_VEC_ENA"b1"VS_OUT_MISC_SIDE_BUS_ENA"b1"USE_VTX_GS_CUT_FLAG"b1""b1"USE_VTX_LINE_WIDTH"b1""b4}"bitfields"{?="CLIP_DIST_ENA_0"b1"CLIP_DIST_ENA_1"b1"CLIP_DIST_ENA_2"b1"CLIP_DIST_ENA_3"b1"CLIP_DIST_ENA_4"b1"CLIP_DIST_ENA_5"b1"CLIP_DIST_ENA_6"b1"CLIP_DIST_ENA_7"b1"CULL_DIST_ENA_0"b1"CULL_DIST_ENA_1"b1"CULL_DIST_ENA_2"b1"CULL_DIST_ENA_3"b1"CULL_DIST_ENA_4"b1"CULL_DIST_ENA_5"b1"CULL_DIST_ENA_6"b1"CULL_DIST_ENA_7"b1"USE_VTX_POINT_SIZE"b1"USE_VTX_EDGE_FLAG"b1"USE_VTX_RENDER_TARGET_INDX"b1"USE_VTX_VIEWPORT_INDX"b1"USE_VTX_KILL_FLAG"b1"VS_OUT_MISC_VEC_ENA"b1"VS_OUT_CCDIST0_VEC_ENA"b1"VS_OUT_CCDIST1_VEC_ENA"b1"VS_OUT_MISC_SIDE_BUS_ENA"b1"USE_VTX_GS_CUT_FLAG"b1""b1"USE_VTX_LINE_WIDTH"b1""b4}"gfx10_1"{?=""b26"USE_VTX_SHD_OBJPRIM_ID"b1""b5}"gfx10_3"{?=""b28"USE_VTX_VRS_RATE"b1"BYPASS_VTX_RATE_COMBINER"b1"BYPASS_PRIM_RATE_COMBINER"b1""b1}"u32All"I"i32All"i"f32All"f)"PA_SC_MODE_CNTL_1"(PA_SC_MODE_CNTL_1="bits"{?="WALK_SIZE"b1"WALK_ALIGNMENT"b1"WALK_ALIGN8_PRIM_FITS_ST"b1"WALK_FENCE_ENABLE"b1"WALK_FENCE_SIZE"b3"SUPERTILE_WALK_ORDER_ENABLE"b1"TILE_WALK_ORDER_ENABLE"b1"TILE_COVER_DISABLE"b1"TILE_COVER_NO_SCISSOR"b1"ZMM_LINE_EXTENT"b1"ZMM_LINE_OFFSET"b1"ZMM_RECT_EXTENT"b1"KILL_PIX_POST_HI_Z"b1"KILL_PIX_POST_DETAIL_MASK"b1"PS_ITER_SAMPLE"b1"MULTI_SHADER_ENGINE_PRIM_DISCARD_ENABLE"b1"MULTI_GPU_SUPERTILE_ENABLE"b1"GPU_ID_OVERRIDE_ENABLE"b1"GPU_ID_OVERRIDE"b4"MULTI_GPU_PRIM_DISCARD_ENABLE"b1"FORCE_EOV_CNTDWN_ENABLE"b1"FORCE_EOV_REZ_ENABLE"b1"OUT_OF_ORDER_PRIMITIVE_ENABLE"b1"OUT_OF_ORDER_WATER_MARK"b3""b1}"bitfields"{?="WALK_SIZE"b1"WALK_ALIGNMENT"b1"WALK_ALIGN8_PRIM_FITS_ST"b1"WALK_FENCE_ENABLE"b1"WALK_FENCE_SIZE"b3"SUPERTILE_WALK_ORDER_ENABLE"b1"TILE_WALK_ORDER_ENABLE"b1"TILE_COVER_DISABLE"b1"TILE_COVER_NO_SCISSOR"b1"ZMM_LINE_EXTENT"b1"ZMM_LINE_OFFSET"b1"ZMM_RECT_EXTENT"b1"KILL_PIX_POST_HI_Z"b1"KILL_PIX_POST_DETAIL_MASK"b1"PS_ITER_SAMPLE"b1"MULTI_SHADER_ENGINE_PRIM_DISCARD_ENABLE"b1"MULTI_GPU_SUPERTILE_ENABLE"b1"GPU_ID_OVERRIDE_ENABLE"b1"GPU_ID_OVERRIDE"b4"MULTI_GPU_PRIM_DISCARD_ENABLE"b1"FORCE_EOV_CNTDWN_ENABLE"b1"FORCE_EOV_REZ_ENABLE"b1"OUT_OF_ORDER_PRIMITIVE_ENABLE"b1"OUT_OF_ORDER_WATER_MARK"b3""b1}"u32All"I"i32All"i"f32All"f)"PA_SC_AA_CONFIG"(PA_SC_AA_CONFIG="bits"{?="MSAA_NUM_SAMPLES"b3""b1"AA_MASK_CENTROID_DTMN"b1""b8"MAX_SAMPLE_DIST"b4""b3"MSAA_EXPOSED_SAMPLES"b3""b1"DETAIL_TO_EXPOSED_MODE"b2"COVERAGE_TO_SHADER_SELECT"b2""b4}"bitfields"{?="MSAA_NUM_SAMPLES"b3""b1"AA_MASK_CENTROID_DTMN"b1""b8"MAX_SAMPLE_DIST"b4""b3"MSAA_EXPOSED_SAMPLES"b3""b1"DETAIL_TO_EXPOSED_MODE"b2"COVERAGE_TO_SHADER_SELECT"b2""b4}"gfx10_3"{?=""b28"SAMPLE_COVERAGE_ENCODING"b1"COVERED_CENTROID_IS_CENTER"b1""b2}"u32All"I"i32All"i"f32All"f)"PA_SC_AA_MASK_X0Y0_X1Y0"(PA_SC_AA_MASK_X0Y0_X1Y0="bits"{?="AA_MASK_X0Y0"b16"AA_MASK_X1Y0"b16}"bitfields"{?="AA_MASK_X0Y0"b16"AA_MASK_X1Y0"b16}"u32All"I"i32All"i"f32All"f)"PA_SC_AA_MASK_X0Y1_X1Y1"(PA_SC_AA_MASK_X0Y1_X1Y1="bits"{?="AA_MASK_X0Y1"b16"AA_MASK_X1Y1"b16}"bitfields"{?="AA_MASK_X0Y1"b16"AA_MASK_X1Y1"b16}"u32All"I"i32All"i"f32All"f)"PA_SC_SHADER_CONTROL"(PA_SC_SHADER_CONTROL="bits"{?="REALIGN_DQUADS_AFTER_N_WAVES"b2"LOAD_COLLISION_WAVEID"b1"LOAD_INTRAWAVE_COLLISION"b1""b1"WAVE_BREAK_REGION_SIZE"b2""b25}"bitfields"{?="REALIGN_DQUADS_AFTER_N_WAVES"b2"LOAD_COLLISION_WAVEID"b1"LOAD_INTRAWAVE_COLLISION"b1""b1"WAVE_BREAK_REGION_SIZE"b2""b25}"u32All"I"i32All"i"f32All"f)"SPI_PS_INPUT_CNTL"[32(SPI_PS_INPUT_CNTL_0="bits"{?="OFFSET"b6""b2"DEFAULT_VAL"b2"FLAT_SHADE"b1""b2"CYL_WRAP"b4"PT_SPRITE_TEX"b1"DUP"b1"FP16_INTERP_MODE"b1"USE_DEFAULT_ATTR1"b1"DEFAULT_VAL_ATTR1"b2"PT_SPRITE_TEX_ATTR1"b1"ATTR0_VALID"b1"ATTR1_VALID"b1""b6}"bitfields"{?="OFFSET"b6""b2"DEFAULT_VAL"b2"FLAT_SHADE"b1""b2"CYL_WRAP"b4"PT_SPRITE_TEX"b1"DUP"b1"FP16_INTERP_MODE"b1"USE_DEFAULT_ATTR1"b1"DEFAULT_VAL_ATTR1"b2"PT_SPRITE_TEX_ATTR1"b1"ATTR0_VALID"b1"ATTR1_VALID"b1""b6}"gfx10_3"{?=""b11"ROTATE_PC_PTR"b1""b20}"u32All"I"i32All"i"f32All"f)]"SPI_VS_OUT_CONFIG"(SPI_VS_OUT_CONFIG="bits"{?=""b1"VS_EXPORT_COUNT"b5"VS_HALF_PACK"b1"NO_PC_EXPORT"b1""b24}"bitfields"{?=""b1"VS_EXPORT_COUNT"b5"VS_HALF_PACK"b1"NO_PC_EXPORT"b1""b24}"gfx10_3"{?=""b8"PRIM_EXPORT_COUNT"b5""b19}"u32All"I"i32All"i"f32All"f)"SPI_PS_INPUT_ENA"(SPI_PS_INPUT_ENA="bits"{?="PERSP_SAMPLE_ENA"b1"PERSP_CENTER_ENA"b1"PERSP_CENTROID_ENA"b1"PERSP_PULL_MODEL_ENA"b1"LINEAR_SAMPLE_ENA"b1"LINEAR_CENTER_ENA"b1"LINEAR_CENTROID_ENA"b1"LINE_STIPPLE_TEX_ENA"b1"POS_X_FLOAT_ENA"b1"POS_Y_FLOAT_ENA"b1"POS_Z_FLOAT_ENA"b1"POS_W_FLOAT_ENA"b1"FRONT_FACE_ENA"b1"ANCILLARY_ENA"b1"SAMPLE_COVERAGE_ENA"b1"POS_FIXED_PT_ENA"b1""b16}"bitfields"{?="PERSP_SAMPLE_ENA"b1"PERSP_CENTER_ENA"b1"PERSP_CENTROID_ENA"b1"PERSP_PULL_MODEL_ENA"b1"LINEAR_SAMPLE_ENA"b1"LINEAR_CENTER_ENA"b1"LINEAR_CENTROID_ENA"b1"LINE_STIPPLE_TEX_ENA"b1"POS_X_FLOAT_ENA"b1"POS_Y_FLOAT_ENA"b1"POS_Z_FLOAT_ENA"b1"POS_W_FLOAT_ENA"b1"FRONT_FACE_ENA"b1"ANCILLARY_ENA"b1"SAMPLE_COVERAGE_ENA"b1"POS_FIXED_PT_ENA"b1""b16}"u32All"I"i32All"i"f32All"f)"SPI_PS_INPUT_ADDR"(SPI_PS_INPUT_ADDR="bits"{?="PERSP_SAMPLE_ENA"b1"PERSP_CENTER_ENA"b1"PERSP_CENTROID_ENA"b1"PERSP_PULL_MODEL_ENA"b1"LINEAR_SAMPLE_ENA"b1"LINEAR_CENTER_ENA"b1"LINEAR_CENTROID_ENA"b1"LINE_STIPPLE_TEX_ENA"b1"POS_X_FLOAT_ENA"b1"POS_Y_FLOAT_ENA"b1"POS_Z_FLOAT_ENA"b1"POS_W_FLOAT_ENA"b1"FRONT_FACE_ENA"b1"ANCILLARY_ENA"b1"SAMPLE_COVERAGE_ENA"b1"POS_FIXED_PT_ENA"b1""b16}"bitfields"{?="PERSP_SAMPLE_ENA"b1"PERSP_CENTER_ENA"b1"PERSP_CENTROID_ENA"b1"PERSP_PULL_MODEL_ENA"b1"LINEAR_SAMPLE_ENA"b1"LINEAR_CENTER_ENA"b1"LINEAR_CENTROID_ENA"b1"LINE_STIPPLE_TEX_ENA"b1"POS_X_FLOAT_ENA"b1"POS_Y_FLOAT_ENA"b1"POS_Z_FLOAT_ENA"b1"POS_W_FLOAT_ENA"b1"FRONT_FACE_ENA"b1"ANCILLARY_ENA"b1"SAMPLE_COVERAGE_ENA"b1"POS_FIXED_PT_ENA"b1""b16}"u32All"I"i32All"i"f32All"f)"SPI_INTERP_CONTROL_0"(SPI_INTERP_CONTROL_0="bits"{?="FLAT_SHADE_ENA"b1"PNT_SPRITE_ENA"b1"PNT_SPRITE_OVRD_X"b3"PNT_SPRITE_OVRD_Y"b3"PNT_SPRITE_OVRD_Z"b3"PNT_SPRITE_OVRD_W"b3"PNT_SPRITE_TOP_1"b1""b17}"bitfields"{?="FLAT_SHADE_ENA"b1"PNT_SPRITE_ENA"b1"PNT_SPRITE_OVRD_X"b3"PNT_SPRITE_OVRD_Y"b3"PNT_SPRITE_OVRD_Z"b3"PNT_SPRITE_OVRD_W"b3"PNT_SPRITE_TOP_1"b1""b17}"u32All"I"i32All"i"f32All"f)"SPI_PS_IN_CONTROL"(SPI_PS_IN_CONTROL="bits"{?="NUM_INTERP"b6"PARAM_GEN"b1"OFFCHIP_PARAM_EN"b1"LATE_PC_DEALLOC"b1""b5"BC_OPTIMIZE_DISABLE"b1"PS_W32_EN"b1""b16}"bitfields"{?="NUM_INTERP"b6"PARAM_GEN"b1"OFFCHIP_PARAM_EN"b1"LATE_PC_DEALLOC"b1""b5"BC_OPTIMIZE_DISABLE"b1"PS_W32_EN"b1""b16}"gfx10_3"{?=""b9"NUM_PRIM_INTERP"b5""b18}"u32All"I"i32All"i"f32All"f)"SPI_BARYC_CNTL"(SPI_BARYC_CNTL="bits"{?="PERSP_CENTER_CNTL"b1""b3"PERSP_CENTROID_CNTL"b1""b3"LINEAR_CENTER_CNTL"b1""b3"LINEAR_CENTROID_CNTL"b1""b3"POS_FLOAT_LOCATION"b2""b2"POS_FLOAT_ULC"b1""b3"FRONT_FACE_ALL_BITS"b1""b7}"bitfields"{?="PERSP_CENTER_CNTL"b1""b3"PERSP_CENTROID_CNTL"b1""b3"LINEAR_CENTER_CNTL"b1""b3"LINEAR_CENTROID_CNTL"b1""b3"POS_FLOAT_LOCATION"b2""b2"POS_FLOAT_ULC"b1""b3"FRONT_FACE_ALL_BITS"b1""b7}"u32All"I"i32All"i"f32All"f)"SPI_TMPRING_SIZE"(SPI_TMPRING_SIZE="bits"{?="WAVES"b12"WAVESIZE"b13""b7}"bitfields"{?="WAVES"b12"WAVESIZE"b13""b7}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_IDX_FORMAT"(SPI_SHADER_IDX_FORMAT="bits"{?="IDX0_EXPORT_FORMAT"b4""b28}"bitfields"{?="IDX0_EXPORT_FORMAT"b4""b28}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_POS_FORMAT"(SPI_SHADER_POS_FORMAT="bits"{?="POS0_EXPORT_FORMAT"b4"POS1_EXPORT_FORMAT"b4"POS2_EXPORT_FORMAT"b4"POS3_EXPORT_FORMAT"b4"POS4_EXPORT_FORMAT"b4""b12}"bitfields"{?="POS0_EXPORT_FORMAT"b4"POS1_EXPORT_FORMAT"b4"POS2_EXPORT_FORMAT"b4"POS3_EXPORT_FORMAT"b4"POS4_EXPORT_FORMAT"b4""b12}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_Z_FORMAT"(SPI_SHADER_Z_FORMAT="bits"{?="Z_EXPORT_FORMAT"b4""b28}"bitfields"{?="Z_EXPORT_FORMAT"b4""b28}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_COL_FORMAT"(SPI_SHADER_COL_FORMAT="bits"{?="COL0_EXPORT_FORMAT"b4"COL1_EXPORT_FORMAT"b4"COL2_EXPORT_FORMAT"b4"COL3_EXPORT_FORMAT"b4"COL4_EXPORT_FORMAT"b4"COL5_EXPORT_FORMAT"b4"COL6_EXPORT_FORMAT"b4"COL7_EXPORT_FORMAT"b4}"bitfields"{?="COL0_EXPORT_FORMAT"b4"COL1_EXPORT_FORMAT"b4"COL2_EXPORT_FORMAT"b4"COL3_EXPORT_FORMAT"b4"COL4_EXPORT_FORMAT"b4"COL5_EXPORT_FORMAT"b4"COL6_EXPORT_FORMAT"b4"COL7_EXPORT_FORMAT"b4}"u32All"I"i32All"i"f32All"f)"SX_PS_DOWNCONVERT"(SX_PS_DOWNCONVERT="bits"{?="MRT0"b4"MRT1"b4"MRT2"b4"MRT3"b4"MRT4"b4"MRT5"b4"MRT6"b4"MRT7"b4}"bitfields"{?="MRT0"b4"MRT1"b4"MRT2"b4"MRT3"b4"MRT4"b4"MRT5"b4"MRT6"b4"MRT7"b4}"u32All"I"i32All"i"f32All"f)"SX_BLEND_OPT_EPSILON"(SX_BLEND_OPT_EPSILON="bits"{?="MRT0_EPSILON"b4"MRT1_EPSILON"b4"MRT2_EPSILON"b4"MRT3_EPSILON"b4"MRT4_EPSILON"b4"MRT5_EPSILON"b4"MRT6_EPSILON"b4"MRT7_EPSILON"b4}"bitfields"{?="MRT0_EPSILON"b4"MRT1_EPSILON"b4"MRT2_EPSILON"b4"MRT3_EPSILON"b4"MRT4_EPSILON"b4"MRT5_EPSILON"b4"MRT6_EPSILON"b4"MRT7_EPSILON"b4}"u32All"I"i32All"i"f32All"f)"SX_BLEND_OPT_CONTROL"(SX_BLEND_OPT_CONTROL="bits"{?="MRT0_COLOR_OPT_DISABLE"b1"MRT0_ALPHA_OPT_DISABLE"b1""b2"MRT1_COLOR_OPT_DISABLE"b1"MRT1_ALPHA_OPT_DISABLE"b1""b2"MRT2_COLOR_OPT_DISABLE"b1"MRT2_ALPHA_OPT_DISABLE"b1""b2"MRT3_COLOR_OPT_DISABLE"b1"MRT3_ALPHA_OPT_DISABLE"b1""b2"MRT4_COLOR_OPT_DISABLE"b1"MRT4_ALPHA_OPT_DISABLE"b1""b2"MRT5_COLOR_OPT_DISABLE"b1"MRT5_ALPHA_OPT_DISABLE"b1""b2"MRT6_COLOR_OPT_DISABLE"b1"MRT6_ALPHA_OPT_DISABLE"b1""b2"MRT7_COLOR_OPT_DISABLE"b1"MRT7_ALPHA_OPT_DISABLE"b1""b1"PIXEN_ZERO_OPT_DISABLE"b1}"bitfields"{?="MRT0_COLOR_OPT_DISABLE"b1"MRT0_ALPHA_OPT_DISABLE"b1""b2"MRT1_COLOR_OPT_DISABLE"b1"MRT1_ALPHA_OPT_DISABLE"b1""b2"MRT2_COLOR_OPT_DISABLE"b1"MRT2_ALPHA_OPT_DISABLE"b1""b2"MRT3_COLOR_OPT_DISABLE"b1"MRT3_ALPHA_OPT_DISABLE"b1""b2"MRT4_COLOR_OPT_DISABLE"b1"MRT4_ALPHA_OPT_DISABLE"b1""b2"MRT5_COLOR_OPT_DISABLE"b1"MRT5_ALPHA_OPT_DISABLE"b1""b2"MRT6_COLOR_OPT_DISABLE"b1"MRT6_ALPHA_OPT_DISABLE"b1""b2"MRT7_COLOR_OPT_DISABLE"b1"MRT7_ALPHA_OPT_DISABLE"b1""b1"PIXEN_ZERO_OPT_DISABLE"b1}"u32All"I"i32All"i"f32All"f)"SX_MRT_BLEND_OPT"[8(SX_MRT0_BLEND_OPT="bits"{?="COLOR_SRC_OPT"b3""b1"COLOR_DST_OPT"b3""b1"COLOR_COMB_FCN"b3""b5"ALPHA_SRC_OPT"b3""b1"ALPHA_DST_OPT"b3""b1"ALPHA_COMB_FCN"b3""b5}"bitfields"{?="COLOR_SRC_OPT"b3""b1"COLOR_DST_OPT"b3""b1"COLOR_COMB_FCN"b3""b5"ALPHA_SRC_OPT"b3""b1"ALPHA_DST_OPT"b3""b1"ALPHA_COMB_FCN"b3""b5}"u32All"I"i32All"i"f32All"f)]"VGT_HOS_MAX_TESS_LEVEL"(VGT_HOS_MAX_TESS_LEVEL="bits"{?="MAX_TESS"b32}"bitfields"{?="MAX_TESS"b32}"u32All"I"i32All"i"f32All"f)"VGT_HOS_MIN_TESS_LEVEL"(VGT_HOS_MIN_TESS_LEVEL="bits"{?="MIN_TESS"b32}"bitfields"{?="MIN_TESS"b32}"u32All"I"i32All"i"f32All"f)"VGT_GS_MODE"(VGT_GS_MODE="bits"{?="MODE"b3"RESERVED_0"b1"CUT_MODE"b2"RESERVED_1"b5"GS_C_PACK_EN"b1"RESERVED_2"b1"ES_PASSTHRU"b1"COMPUTE_MODE"b1"FAST_COMPUTE_MODE"b1"ELEMENT_INFO_EN"b1"PARTIAL_THD_AT_EOI"b1"SUPPRESS_CUTS"b1"ES_WRITE_OPTIMIZE"b1"GS_WRITE_OPTIMIZE"b1"ONCHIP"b2""b9}"bitfields"{?="MODE"b3"RESERVED_0"b1"CUT_MODE"b2"RESERVED_1"b5"GS_C_PACK_EN"b1"RESERVED_2"b1"ES_PASSTHRU"b1"COMPUTE_MODE"b1"FAST_COMPUTE_MODE"b1"ELEMENT_INFO_EN"b1"PARTIAL_THD_AT_EOI"b1"SUPPRESS_CUTS"b1"ES_WRITE_OPTIMIZE"b1"GS_WRITE_OPTIMIZE"b1"ONCHIP"b2""b9}"u32All"I"i32All"i"f32All"f)"VGT_GS_ONCHIP_CNTL"(VGT_GS_ONCHIP_CNTL="bits"{?="ES_VERTS_PER_SUBGRP"b11"GS_PRIMS_PER_SUBGRP"b11"GS_INST_PRIMS_IN_SUBGRP"b10}"bitfields"{?="ES_VERTS_PER_SUBGRP"b11"GS_PRIMS_PER_SUBGRP"b11"GS_INST_PRIMS_IN_SUBGRP"b10}"u32All"I"i32All"i"f32All"f)"VGT_GS_OUT_PRIM_TYPE"(VGT_GS_OUT_PRIM_TYPE="bits"{?="OUTPRIM_TYPE"b6""b2"OUTPRIM_TYPE_1"b6""b2"OUTPRIM_TYPE_2"b6"OUTPRIM_TYPE_3"b6""b3"UNIQUE_TYPE_PER_STREAM"b1}"bitfields"{?="OUTPRIM_TYPE"b6""b2"OUTPRIM_TYPE_1"b6""b2"OUTPRIM_TYPE_2"b6"OUTPRIM_TYPE_3"b6""b3"UNIQUE_TYPE_PER_STREAM"b1}"u32All"I"i32All"i"f32All"f)"VGT_PRIMITIVEID_EN"(VGT_PRIMITIVEID_EN="bits"{?="PRIMITIVEID_EN"b1"DISABLE_RESET_ON_EOI"b1"NGG_DISABLE_PROVOK_REUSE"b1""b29}"bitfields"{?="PRIMITIVEID_EN"b1"DISABLE_RESET_ON_EOI"b1"NGG_DISABLE_PROVOK_REUSE"b1""b29}"u32All"I"i32All"i"f32All"f)"VGT_ESGS_RING_ITEMSIZE"(VGT_ESGS_RING_ITEMSIZE="bits"{?="ITEMSIZE"b15""b17}"bitfields"{?="ITEMSIZE"b15""b17}"u32All"I"i32All"i"f32All"f)"VGT_SHADER_STAGES_EN"(VGT_SHADER_STAGES_EN="bits"{?="LS_EN"b2"HS_EN"b1"ES_EN"b2"GS_EN"b1"VS_EN"b2"DYNAMIC_HS"b1"DISPATCH_DRAW_EN"b1"DIS_DEALLOC_ACCUM_0"b1"DIS_DEALLOC_ACCUM_1"b1"VS_WAVE_ID_EN"b1"PRIMGEN_EN"b1"ORDERED_ID_MODE"b1"MAX_PRIMGRP_IN_WAVE"b4"GS_FAST_LAUNCH"b2"HS_W32_EN"b1"GS_W32_EN"b1"VS_W32_EN"b1"NGG_WAVE_ID_EN"b1"PRIMGEN_PASSTHRU_EN"b1""b6}"bitfields"{?="LS_EN"b2"HS_EN"b1"ES_EN"b2"GS_EN"b1"VS_EN"b2"DYNAMIC_HS"b1"DISPATCH_DRAW_EN"b1"DIS_DEALLOC_ACCUM_0"b1"DIS_DEALLOC_ACCUM_1"b1"VS_WAVE_ID_EN"b1"PRIMGEN_EN"b1"ORDERED_ID_MODE"b1"MAX_PRIMGRP_IN_WAVE"b4"GS_FAST_LAUNCH"b2"HS_W32_EN"b1"GS_W32_EN"b1"VS_W32_EN"b1"NGG_WAVE_ID_EN"b1"PRIMGEN_PASSTHRU_EN"b1""b6}"u32All"I"i32All"i"f32All"f)"VGT_LS_HS_CONFIG"(VGT_LS_HS_CONFIG="bits"{?="NUM_PATCHES"b8"HS_NUM_INPUT_CP"b6"HS_NUM_OUTPUT_CP"b6""b12}"bitfields"{?="NUM_PATCHES"b8"HS_NUM_INPUT_CP"b6"HS_NUM_OUTPUT_CP"b6""b12}"u32All"I"i32All"i"f32All"f)"VGT_TF_PARAM"(VGT_TF_PARAM="bits"{?="TYPE"b2"PARTITIONING"b3"TOPOLOGY"b3"RESERVED_REDUC_AXIS"b1"DEPRECATED"b1"NUM_DS_WAVES_PER_SIMD"b4"DISABLE_DONUTS"b1"RDREQ_POLICY"b2"DISTRIBUTION_MODE"b2"DETECT_ONE"b1"DETECT_ZERO"b1""b2"MTYPE"b3""b6}"bitfields"{?="TYPE"b2"PARTITIONING"b3"TOPOLOGY"b3"RESERVED_REDUC_AXIS"b1"DEPRECATED"b1"NUM_DS_WAVES_PER_SIMD"b4"DISABLE_DONUTS"b1"RDREQ_POLICY"b2"DISTRIBUTION_MODE"b2"DETECT_ONE"b1"DETECT_ZERO"b1""b2"MTYPE"b3""b6}"u32All"I"i32All"i"f32All"f)}"currRenderPipelineHwShRegs"{GFX10_RenderPipelineHwShRegsRec="SPI_SHADER_PGM_RSRC3_VS"(SPI_SHADER_PGM_RSRC3_VS="bits"{?="CU_EN"b16"WAVE_LIMIT"b6"LOCK_LOW_THRESHOLD"b4""b6}"bitfields"{?="CU_EN"b16"WAVE_LIMIT"b6"LOCK_LOW_THRESHOLD"b4""b6}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_LATE_ALLOC_VS"(SPI_SHADER_LATE_ALLOC_VS="bits"{?="LIMIT"b6""b26}"bitfields"{?="LIMIT"b6""b26}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_LO_VS"(SPI_SHADER_PGM_LO_VS="bits"{?="MEM_BASE"b32}"bitfields"{?="MEM_BASE"b32}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_HI_VS"(SPI_SHADER_PGM_HI_VS="bits"{?="MEM_BASE"b8""b24}"bitfields"{?="MEM_BASE"b8""b24}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC1_VS"(SPI_SHADER_PGM_RSRC1_VS="bits"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"VGPR_COMP_CNT"b2"CU_GROUP_ENABLE"b1"MEM_ORDERED"b1"FWD_PROGRESS"b1""b1"CDBG_USER"b1"FP16_OVFL"b1}"bitfields"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"VGPR_COMP_CNT"b2"CU_GROUP_ENABLE"b1"MEM_ORDERED"b1"FWD_PROGRESS"b1""b1"CDBG_USER"b1"FP16_OVFL"b1}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC2_VS"(SPI_SHADER_PGM_RSRC2_VS="bits"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"OC_LDS_EN"b1"SO_BASE0_EN"b1"SO_BASE1_EN"b1"SO_BASE2_EN"b1"SO_BASE3_EN"b1"SO_EN"b1"EXCP_EN"b9"PC_BASE_EN"b1""b1"DISPATCH_DRAW_EN"b1""b2"USER_SGPR_MSB"b1"SHARED_VGPR_CNT"b4}"bitfields"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"OC_LDS_EN"b1"SO_BASE0_EN"b1"SO_BASE1_EN"b1"SO_BASE2_EN"b1"SO_BASE3_EN"b1"SO_EN"b1"EXCP_EN"b9"PC_BASE_EN"b1""b1"DISPATCH_DRAW_EN"b1""b2"USER_SGPR_MSB"b1"SHARED_VGPR_CNT"b4}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_LO_ES"(SPI_SHADER_PGM_LO_ES="bits"{?="MEM_BASE"b32}"bitfields"{?="MEM_BASE"b32}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_HI_ES"(SPI_SHADER_PGM_HI_ES="bits"{?="MEM_BASE"b8""b24}"bitfields"{?="MEM_BASE"b8""b24}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC1_GS"(SPI_SHADER_PGM_RSRC1_GS="bits"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"CU_GROUP_ENABLE"b1"MEM_ORDERED"b1"FWD_PROGRESS"b1"WGP_MODE"b1"CDBG_USER"b1"GS_VGPR_COMP_CNT"b2"FP16_OVFL"b1}"bitfields"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"CU_GROUP_ENABLE"b1"MEM_ORDERED"b1"FWD_PROGRESS"b1"WGP_MODE"b1"CDBG_USER"b1"GS_VGPR_COMP_CNT"b2"FP16_OVFL"b1}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC2_GS"(SPI_SHADER_PGM_RSRC2_GS="bits"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"EXCP_EN"b9"ES_VGPR_COMP_CNT"b2"OC_LDS_EN"b1"LDS_SIZE"b8"USER_SGPR_MSB"b1"SHARED_VGPR_CNT"b4}"bitfields"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"EXCP_EN"b9"ES_VGPR_COMP_CNT"b2"OC_LDS_EN"b1"LDS_SIZE"b8"USER_SGPR_MSB"b1"SHARED_VGPR_CNT"b4}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_LO_PS"(SPI_SHADER_PGM_LO_PS="bits"{?="MEM_BASE"b32}"bitfields"{?="MEM_BASE"b32}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_HI_PS"(SPI_SHADER_PGM_HI_PS="bits"{?="MEM_BASE"b8""b24}"bitfields"{?="MEM_BASE"b8""b24}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC1_PS"(SPI_SHADER_PGM_RSRC1_PS="bits"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"CU_GROUP_DISABLE"b1"MEM_ORDERED"b1"FWD_PROGRESS"b1""b1"CDBG_USER"b1"FP16_OVFL"b1""b2}"bitfields"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"CU_GROUP_DISABLE"b1"MEM_ORDERED"b1"FWD_PROGRESS"b1""b1"CDBG_USER"b1"FP16_OVFL"b1""b2}"gfx10_3"{?=""b27"LOAD_PROVOKING_VTX"b1""b4}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC2_PS"(SPI_SHADER_PGM_RSRC2_PS="bits"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"WAVE_CNT_EN"b1"EXTRA_LDS_SIZE"b8"EXCP_EN"b9"LOAD_COLLISION_WAVEID"b1"LOAD_INTRAWAVE_COLLISION"b1"USER_SGPR_MSB"b1"SHARED_VGPR_CNT"b4}"bitfields"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"WAVE_CNT_EN"b1"EXTRA_LDS_SIZE"b8"EXCP_EN"b9"LOAD_COLLISION_WAVEID"b1"LOAD_INTRAWAVE_COLLISION"b1"USER_SGPR_MSB"b1"SHARED_VGPR_CNT"b4}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_LO_LS"(SPI_SHADER_PGM_LO_LS="bits"{?="MEM_BASE"b32}"bitfields"{?="MEM_BASE"b32}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_HI_LS"(SPI_SHADER_PGM_HI_LS="bits"{?="MEM_BASE"b8""b24}"bitfields"{?="MEM_BASE"b8""b24}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_LO_HS"(SPI_SHADER_PGM_LO_HS="bits"{?="MEM_BASE"b32}"bitfields"{?="MEM_BASE"b32}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_HI_HS"(SPI_SHADER_PGM_HI_HS="bits"{?="MEM_BASE"b8""b24}"bitfields"{?="MEM_BASE"b8""b24}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC1_HS"(SPI_SHADER_PGM_RSRC1_HS="bits"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"MEM_ORDERED"b1"FWD_PROGRESS"b1"WGP_MODE"b1"CDBG_USER"b1"LS_VGPR_COMP_CNT"b2"FP16_OVFL"b1""b1}"bitfields"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"MEM_ORDERED"b1"FWD_PROGRESS"b1"WGP_MODE"b1"CDBG_USER"b1"LS_VGPR_COMP_CNT"b2"FP16_OVFL"b1""b1}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC2_HS"(SPI_SHADER_PGM_RSRC2_HS="bits"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"OC_LDS_EN"b1"TG_SIZE_EN"b1"EXCP_EN"b9"LDS_SIZE"b9"USER_SGPR_MSB"b1"SHARED_VGPR_CNT"b4}"bitfields"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"OC_LDS_EN"b1"TG_SIZE_EN"b1"EXCP_EN"b9"LDS_SIZE"b9"USER_SGPR_MSB"b1"SHARED_VGPR_CNT"b4}"u32All"I"i32All"i"f32All"f)}"loadStoreInfo"{?="attachments"[10{?="texture"@"GFXAAMD_MtlTexture""resolveTexture"@"GFXAAMD_MtlTexture""layer"S"level"C"loadAction"C"resolveLayer"S"resolveLevel"C"storeAction"C"storeActionOptions"Q"clearValue"(?="clearColor"[4d]"clearDepth"f"clearStencil"I)"depthResolveFilter"Q"stencilResolveFilter"Q}]"attachmentsMask"S"pad"S"renderTargetLength"I"packedColorClearValues"[8[2I]]"attachFastCleared"S"clearTcCompatible"S"hwSampleLocs"[4(?="bits"{?="S0_X"b4"S0_Y"b4"S1_X"b4"S1_Y"b4"S2_X"b4"S2_Y"b4"S3_X"b4"S3_Y"b4}"u32All"I)]}"hwZPassInfo"{?="mode"Q"stagingAddress"Q"resultBaseAddress"Q"resultOffset"Q"dbCountControlRegPtr"^I"numSamples"S"ringTail"I"initZPassStagingTable"[32Q]"resultOffsets"[256Q]}"currHwDrawSeqRegs"{?="VGT_DRAW_INITIATOR"(VGT_DRAW_INITIATOR="bits"{?="SOURCE_SELECT"b2"MAJOR_MODE"b2"SPRITE_EN_R6XX"b1"NOT_EOP"b1"USE_OPAQUE"b1""b22"REG_RT_INDEX"b3}"bitfields"{?="SOURCE_SELECT"b2"MAJOR_MODE"b2"SPRITE_EN_R6XX"b1"NOT_EOP"b1"USE_OPAQUE"b1""b22"REG_RT_INDEX"b3}"gfx10_1"{?=""b7"UNROLLED_INST"b1"GRBM_SKEW_NO_DEC"b1""b23}"u32All"I"i32All"i"f32All"f)"VGT_PRIMITIVE_TYPE"(VGT_PRIMITIVE_TYPE="bits"{?="PRIM_TYPE"b6""b26}"bitfields"{?="PRIM_TYPE"b6""b26}"u32All"I"i32All"i"f32All"f)"VGT_INDEX_TYPE"(VGT_INDEX_TYPE="bits"{?="INDEX_TYPE"b2""b30}"bitfields"{?="INDEX_TYPE"b2""b30}"gfx10_3"{?=""b14"DISABLE_INSTANCE_PACKING"b1""b17}"u32All"I"i32All"i"f32All"f)"VGT_NUM_INDICES"(VGT_NUM_INDICES="bits"{?="NUM_INDICES"b32}"bitfields"{?="NUM_INDICES"b32}"u32All"I"i32All"i"f32All"f)"VGT_NUM_INSTANCES"(VGT_NUM_INSTANCES="bits"{?="NUM_INSTANCES"b32}"bitfields"{?="NUM_INSTANCES"b32}"u32All"I"i32All"i"f32All"f)}"drawDispatchTable"^{GFX10_DrawDispatchTableRec}"tessConsts"{GFX10_TessConstsRec="scaleFactor"f"instanceStride"I}"primShaderConsts"{GFX10_PrimShaderConstBufferRec="needsUpdate"B"cb"{_SC_SI_PRIMSHADER_CB_LAYOUT="pipelineStateCb"{_SC_SI_PRIMSHADER_PSO_CB="gsAddressLo"I"gsAddressHi"I"paClVteCntl"I"paSuVtxCntl"I"paClClipCntl"I"paScWindowOffset"I"paSuHardwareScreenOffset"I"paSuScModeCntl"I"paClGbHorzClipAdj"I"paClGbVertClipAdj"I"paClGbHorzDiscAdj"I"paClGbVertDiscAdj"I"vgtPrimitiveType"I}"viewportStateCb"{_SC_SI_PRIMSHADER_VPORT_CB="vportControls"[16{?="paClVportXscale"I"paClVportXoffset"I"paClVportYscale"I"paClVportYoffset"I"paClVportZscale"I"paClVportZoffset"I}]}"scissorStateCb"{_SC_SI_PRIMSHADER_SCISSOR_CB="scissorControls"[16{?="paScVportScissorTL"I"paScVportScissorBR"I}]}"renderStateCb"{_SC_SI_PRIMSHADER_RENDER_CB="primitiveRestartEnable"I"primitiveRestartIndex"I"matchAllBits"I"enableConservativeRasterization"I}}"gpuAddress"Q"IOResource"@"MTLIOAccelResource"}"statsMgr"^{GFX10_MtlStatistics}"pThreadTrace"^{AMD_MtlThreadTrace}"pSpmTrace"^{AMD_MtlSPMTrace}"gfx10MtlPipelineState"@"GFX10_MtlRenderPipelineState""currPsoRegsId"I"lastBaseVertex"I"lastBaseInstance"I"currPartialCtxRegKey"{?=""(?="u16All"S""{?="DX_RASTERIZATION_KILL"b1"MSAA_ENABLE"b1"FORCE_DST_ALPHA_1"b1"unused"b13})}"curGE_CNTL"(GE_CNTL="bits"{?="PRIM_GRP_SIZE"b9"VERT_GRP_SIZE"b9"BREAK_WAVE_AT_EOI"b1"PACKET_TO_ONE_PA"b1""b12}"bitfields"{?="PRIM_GRP_SIZE"b9"VERT_GRP_SIZE"b9"BREAK_WAVE_AT_EOI"b1"PACKET_TO_ONE_PA"b1""b12}"u32All"I"i32All"i"f32All"f)"icbPsoStamp"I"lastDrawBaseStage"C"currDrawBaseStage"C"hwIndexBufGpuAddr"Q"vgtReuseOffPrimTypes"C"currPrimShaderCullEnableReg"I"primShaderCullFunctionsEnableRegValue"I"shaderRsrc"@"MTLIOAccelResource""tempBufRsrc"@"MTLIOAccelResource""cmdBufRsrc"@"MTLIOAccelResource""shaderOffset"Q"tempOffset"Q"cmdBufOffset"Q"ampViewMappings"[2{?="viewportArrayIndexOffset"I"renderTargetArrayIndexOffset"I}]""(?="useDrawLoop"C""{?="vsUsesDrawLoop"b1"psUsesDrawLoop"b1})"rateMap"@"GFX10_MtlRasterizationRateMap""hasDepthAttachment"b1"hasStencilAttachment"b1"depthWasWrittenTo"b1"maxInterpolantsUsed"b6"shaderWritesToRsrc"b1"forceDstAlphaToOne"b1"currMtlIndexType"b3"renderTargetsExpanded"b1"preRenderPassSurfSyncRequired"b1"shaderWritesHappened"b1"usingCustomSamplePositions"b1"primShaderActive"b1"primShaderDynamicCullEn"b1"currPsoUseIndirectCmdBuffer"b1"usingViewportArrayIndex"b1"amplificationCount"b2"drawLoopInit"b1"vportScissorEnable"b1"childEncoder"b1"counterSampling"b3"reserved"b2"dirtyFlags"(?=""{?="geStereoDirty"b1"paStereoDirty"b1"drawLoopDirty"b1"scissorDirty"b1"pbbStateDirty"b1"bufStridesDirty"b1"reserved"b26}"value"I)"renderTargetWidth"I"renderTargetHeight"I"colorBinSizeTable"^{CtoBinSize}"depthBinSizeTable"^{CtoBinSize}"numColorBinEntries"I"numDepthBinEntries"I"cmdBufGlblTraceObjID"Q"amdMtlDeviceRef"^{__IOAccelDevice}"renderTargetsId"[8S]"rtWithDCCThatMightNeedExpandMask"I"apiLayerData"^v"objectShaderRsrcMgr"^{GFX10_RsrcMgrRec}"meshShaderRsrcMgr"^{GFX10_RsrcMgrRec}"dispatchRsrcMgr"^{GFX10_RsrcMgrRec}"currStageRsrcMgr"^{GFX10_RsrcMgrRec}"meshEmuHeader"^{?}"dynamicObjectThreadgroupMemoryLength"[32I]"dynamicMeshThreadgroupMemoryLength"[32I]"meshIntermediateBuffer"@"GFXAAMD_MtlBuffer"} @ 128 (size 18304)
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  property tileWidth : TQ,R
  property tileHeight : TQ,R
  instance methods (132):
    - dealloc  : v16@0:8  imp=0x7ffb08d6ffaa
    - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08d6c3f8
    - setScissorRect:  : v48@0:8{?=QQQQ}16  imp=0x7ffb08d68eff
    - setTileSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08d6c3be
    - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08d679f6
    - useHeap:stages:  : v32@0:8@16Q24  imp=0x7ffb08d6b372
    - setMeshSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08d6ca6e
    - setVisibilityResultMode:offset:  : v32@0:8Q16Q24  imp=0x7ffb08d69ea1
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ffb08d6b292
    - addSplitHandler:  : v24@0:8@?16  imp=0x7ffb08d66945
    - dispatchThreadsPerTile:  : v40@0:8{?=QQQ}16  imp=0x7ffb08d6c394
    - drawIndexedPatches:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v72@0:8Q16@24Q32@40Q48@56Q64  imp=0x7ffb08d6adb5
    - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:  : v88@0:8Q16Q24Q32@40Q48@56Q64Q72Q80  imp=0x7ffb08d6ac76
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:  : v56@0:8Q16Q24Q32@40Q48  imp=0x7ffb08d6a626
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:  : v64@0:8Q16Q24Q32@40Q48Q56  imp=0x7ffb08d6a3e0
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ffb08d6a898
    - drawIndexedPrimitives:indexType:indexBuffer:indexBufferOffset:indirectBuffer:indirectBufferOffset:  : v64@0:8Q16Q24@32Q40@48Q56  imp=0x7ffb08d6a989
    - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb08d6e13a
    - drawMeshThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v80@0:8@16Q24{?=QQQ}32{?=QQQ}56  imp=0x7ffb08d6e45c
    - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb08d6e2c4
    - drawPatches:patchIndexBuffer:patchIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v56@0:8Q16@24Q32@40Q48  imp=0x7ffb08d6abd7
    - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:  : v72@0:8Q16Q24Q32@40Q48Q56Q64  imp=0x7ffb08d6aa5c
    - drawPrimitives:indirectBuffer:indirectBufferOffset:  : v40@0:8Q16@24Q32  imp=0x7ffb08d6a799
    - drawPrimitives:vertexStart:vertexCount:  : v40@0:8Q16Q24Q32  imp=0x7ffb08d6a35c
    - drawPrimitives:vertexStart:vertexCount:instanceCount:  : v48@0:8Q16Q24Q32Q40  imp=0x7ffb08d6a1f2
    - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ffb08d6a6f1
    - endEncoding  : v16@0:8  imp=0x7ffb08d6f961
    - endEncodingAndRetrieveProgramAddressTable  : @16@0:8  imp=0x7ffb08d66806
    - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb08d6b9fa
    - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb08d6b41f
    - isMemorylessRender  : c16@0:8  imp=0x7ffb08d66fdc
    - memoryBarrierWithResources:count:afterStages:beforeStages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ffb08d66e75
    - memoryBarrierWithScope:afterStages:beforeStages:  : v40@0:8Q16Q24Q32  imp=0x7ffb08d66dd7
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb08d6681b
    - setBlendColorRed:green:blue:alpha:  : v32@0:8f16f20f24f28  imp=0x7ffb08d69723
    - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08d69eca
    - setColorStoreActionOptions:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08d69f0e
    - setCullMode:  : v24@0:8Q16  imp=0x7ffb08d68d0d
    - setDepthBias:slopeScale:clamp:  : v28@0:8f16f20f24  imp=0x7ffb08d68e33
    - setDepthClipMode:  : v24@0:8Q16  imp=0x7ffb08d68d99
    - setDepthStencilState:  : v24@0:8@16  imp=0x7ffb08d697d1
    - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ffb08d69ee6
    - setDepthStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb08d69f2b
    - setFragmentAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08d69660
    - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08d67aa8
    - setFragmentBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08d67b07
    - setFragmentBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08d67c85
    - setFragmentBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb08d679da
    - setFragmentSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08d6937f
    - setFragmentSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb08d69450
    - setFragmentSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb08d69521
    - setFragmentSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08d693c0
    - setFragmentTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08d68123
    - setFragmentTexture:atTextureIndex:samplerState:atSamplerIndex:  : v48@0:8@16Q24@32Q40  imp=0x7ffb08d68203
    - setFragmentTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08d681a1
    - setFrontFacingWinding:  : v24@0:8Q16  imp=0x7ffb08d68c7a
    - setLineWidth:  : v20@0:8f16  imp=0x7ffb08d668b9
    - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08d6c842
    - setMeshBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08d6c85e
    - setMeshBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08d6c8a4
    - setMeshBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb08d6c826
    - setMeshSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08d6c956
    - setMeshSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb08d6c99a
    - setMeshSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb08d6cb01
    - setMeshTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08d6c8db
    - setMeshTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08d6c8f4
    - setObjectBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08d6c414
    - setObjectBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08d6c45a
    - setObjectBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb08d6c3dc
    - setObjectSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08d6c50c
    - setObjectSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb08d6c5e0
    - setObjectSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb08d6c6b4
    - setObjectSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08d6c54d
    - setObjectTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08d6c491
    - setObjectTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08d6c4aa
    - setObjectThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08d6c7f6
    - setRenderPipelineState:  : v24@0:8@16  imp=0x7ffb08d66fe4
    - setScissorRects:count:  : v32@0:8r^{?=QQQQ}16Q24  imp=0x7ffb08d690e0
    - setStencilFrontReferenceValue:backReferenceValue:  : v24@0:8I16I20  imp=0x7ffb08d69e11
    - setStencilReferenceValue:  : v20@0:8I16  imp=0x7ffb08d69d6e
    - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ffb08d69efa
    - setStencilStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb08d69f40
    - setTessellationFactorBuffer:offset:instanceStride:  : v40@0:8@16Q24Q32  imp=0x7ffb08d69f55
    - setTessellationFactorScale:  : v20@0:8f16  imp=0x7ffb08d6a033
    - setThreadgroupMemoryLength:offset:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffb08d6c39a
    - setTileBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08d6c3a0
    - setTileBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08d6c3a6
    - setTileBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08d6c3ac
    - setTileBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb08d6c3b2
    - setTileSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08d6c3b8
    - setTileSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb08d6c3c4
    - setTileSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb08d6c3ca
    - setTileTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08d6c3d0
    - setTileTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08d6c3d6
    - setTriangleFillMode:  : v24@0:8Q16  imp=0x7ffb08d692f1
    - setVertexAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08d684f6
    - setVertexAmplificationCount:viewMappings:  : v32@0:8Q16r^{?=II}24  imp=0x7ffb08d6a088
    - setVertexAmplificationMode:value:  : v32@0:8Q16Q24  imp=0x7ffb08d6a082
    - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb08d67cbc
    - setVertexBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08d67ac4
    - setVertexBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffb08d67da9
    - setVertexBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ffb08d67d1b
    - setVertexBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08d67b4a
    - setVertexBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb08d6790c
    - setVertexBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ffb08d67e29
    - setVertexSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08d68209
    - setVertexSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb08d682e0
    - setVertexSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb08d683b3
    - setVertexSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08d6824c
    - setVertexTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08d67e88
    - setVertexTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08d6813c
    - setViewport:  : v64@0:8{?=dddddd}16  imp=0x7ffb08d685b9
    - setViewports:count:  : v32@0:8r^{?=dddddd}16Q24  imp=0x7ffb08d68c64
    - textureBarrier  : v16@0:8  imp=0x7ffb08d66a77
    - tileHeight  : Q16@0:8  imp=0x7ffb08d66452
    - tileWidth  : Q16@0:8  imp=0x7ffb08d6644a
    - updateFence:afterStages:  : v32@0:8@16Q24  imp=0x7ffb08d6ae77
    - useHeap:  : v24@0:8@16  imp=0x7ffb08d6b259
    - useHeaps:count:stages:  : v40@0:8r^@16Q24Q32  imp=0x7ffb08d6b3ab
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ffb08d6b14c
    - useResource:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ffb08d6b306
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ffb08d6b203
    - useResources:count:usage:stages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ffb08d6b31c
    - waitForFence:beforeStages:  : v32@0:8@16Q24  imp=0x7ffb08d6b00e
    - initWithCommandBuffer:descriptor:  : @32@0:8@16@24  imp=0x7ffb08d6e5f4
    - drawMeshThreadgroups:  : v40@0:8{?=QQQ}16  imp=0x7ffb08d6cc73
    - drawMeshThreadgroupsWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ffb08d6de1f
    - drawMeshThreads:  : v40@0:8{?=QQQ}16  imp=0x7ffb08d6dfd0
    - dirtyTsQueryBuffer  : v16@0:8  imp=0x7ffb08d70607
    - getTimestampAtOffset:  : v24@0:8Q16  imp=0x7ffb08d705db
    - setDepthTestMinBound:maxBound:  : v24@0:8f16f20  imp=0x7ffb08d68ef9
    - setMeshThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08d6cc43

## GFX10_MtlRenderPipelineState : _MTLRenderPipelineState

- address: 0x7ffb434b3138  ro: 0x7ffb41311578
- instance size: 1488  ivar start: 152  flags: 0x14
  ivar m_members : {GFX10_RenderPipelineStateMembersRec="deviceSettings"^{AMD_DeviceSettings}"renderPipelineHwCtxRegs"{GFX10_RenderPipelineHwCtxRegsRec="CB_TARGET_MASK"(CB_TARGET_MASK="bits"{?="TARGET0_ENABLE"b4"TARGET1_ENABLE"b4"TARGET2_ENABLE"b4"TARGET3_ENABLE"b4"TARGET4_ENABLE"b4"TARGET5_ENABLE"b4"TARGET6_ENABLE"b4"TARGET7_ENABLE"b4}"bitfields"{?="TARGET0_ENABLE"b4"TARGET1_ENABLE"b4"TARGET2_ENABLE"b4"TARGET3_ENABLE"b4"TARGET4_ENABLE"b4"TARGET5_ENABLE"b4"TARGET6_ENABLE"b4"TARGET7_ENABLE"b4}"u32All"I"i32All"i"f32All"f)"CB_SHADER_MASK"(CB_SHADER_MASK="bits"{?="OUTPUT0_ENABLE"b4"OUTPUT1_ENABLE"b4"OUTPUT2_ENABLE"b4"OUTPUT3_ENABLE"b4"OUTPUT4_ENABLE"b4"OUTPUT5_ENABLE"b4"OUTPUT6_ENABLE"b4"OUTPUT7_ENABLE"b4}"bitfields"{?="OUTPUT0_ENABLE"b4"OUTPUT1_ENABLE"b4"OUTPUT2_ENABLE"b4"OUTPUT3_ENABLE"b4"OUTPUT4_ENABLE"b4"OUTPUT5_ENABLE"b4"OUTPUT6_ENABLE"b4"OUTPUT7_ENABLE"b4}"u32All"I"i32All"i"f32All"f)"CB_BLEND_CONTROL_MRT"[8(CB_BLEND0_CONTROL="bits"{?="COLOR_SRCBLEND"b5"COLOR_COMB_FCN"b3"COLOR_DESTBLEND"b5""b3"ALPHA_SRCBLEND"b5"ALPHA_COMB_FCN"b3"ALPHA_DESTBLEND"b5"SEPARATE_ALPHA_BLEND"b1"ENABLE"b1"DISABLE_ROP3"b1}"bitfields"{?="COLOR_SRCBLEND"b5"COLOR_COMB_FCN"b3"COLOR_DESTBLEND"b5""b3"ALPHA_SRCBLEND"b5"ALPHA_COMB_FCN"b3"ALPHA_DESTBLEND"b5"SEPARATE_ALPHA_BLEND"b1"ENABLE"b1"DISABLE_ROP3"b1}"u32All"I"i32All"i"f32All"f)]"CB_COLOR_CONTROL"(CB_COLOR_CONTROL="bits"{?="DISABLE_DUAL_QUAD"b1""b2"DEGAMMA_ENABLE"b1"MODE"b3""b9"ROP3"b8""b8}"bitfields"{?="DISABLE_DUAL_QUAD"b1""b2"DEGAMMA_ENABLE"b1"MODE"b3""b9"ROP3"b8""b8}"gfx10_3"{?=""b1"ENABLE_1FRAG_PS_INVOKE"b1""b30}"u32All"I"i32All"i"f32All"f)"DB_RENDER_OVERRIDE"(DB_RENDER_OVERRIDE="bits"{?="FORCE_HIZ_ENABLE"b2"FORCE_HIS_ENABLE0"b2"FORCE_HIS_ENABLE1"b2"FORCE_SHADER_Z_ORDER"b1"FAST_Z_DISABLE"b1"FAST_STENCIL_DISABLE"b1"NOOP_CULL_DISABLE"b1"FORCE_COLOR_KILL"b1"FORCE_Z_READ"b1"FORCE_STENCIL_READ"b1"FORCE_FULL_Z_RANGE"b2"FORCE_QC_SMASK_CONFLICT"b1"DISABLE_VIEWPORT_CLAMP"b1"IGNORE_SC_ZRANGE"b1"DISABLE_FULLY_COVERED"b1"FORCE_Z_LIMIT_SUMM"b2"MAX_TILES_IN_DTT"b5"DISABLE_TILE_RATE_TILES"b1"FORCE_Z_DIRTY"b1"FORCE_STENCIL_DIRTY"b1"FORCE_Z_VALID"b1"FORCE_STENCIL_VALID"b1"PRESERVE_COMPRESSION"b1}"bitfields"{?="FORCE_HIZ_ENABLE"b2"FORCE_HIS_ENABLE0"b2"FORCE_HIS_ENABLE1"b2"FORCE_SHADER_Z_ORDER"b1"FAST_Z_DISABLE"b1"FAST_STENCIL_DISABLE"b1"NOOP_CULL_DISABLE"b1"FORCE_COLOR_KILL"b1"FORCE_Z_READ"b1"FORCE_STENCIL_READ"b1"FORCE_FULL_Z_RANGE"b2"FORCE_QC_SMASK_CONFLICT"b1"DISABLE_VIEWPORT_CLAMP"b1"IGNORE_SC_ZRANGE"b1"DISABLE_FULLY_COVERED"b1"FORCE_Z_LIMIT_SUMM"b2"MAX_TILES_IN_DTT"b5"DISABLE_TILE_RATE_TILES"b1"FORCE_Z_DIRTY"b1"FORCE_STENCIL_DIRTY"b1"FORCE_Z_VALID"b1"FORCE_STENCIL_VALID"b1"PRESERVE_COMPRESSION"b1}"u32All"I"i32All"i"f32All"f)"DB_RENDER_OVERRIDE2"(DB_RENDER_OVERRIDE2="bits"{?="PARTIAL_SQUAD_LAUNCH_CONTROL"b2"PARTIAL_SQUAD_LAUNCH_COUNTDOWN"b3"DISABLE_ZMASK_EXPCLEAR_OPTIMIZATION"b1"DISABLE_SMEM_EXPCLEAR_OPTIMIZATION"b1"DISABLE_COLOR_ON_VALIDATION"b1"DECOMPRESS_Z_ON_FLUSH"b1"DISABLE_REG_SNOOP"b1"DEPTH_BOUNDS_HIER_DEPTH_DISABLE"b1"SEPARATE_HIZS_FUNC_ENABLE"b1"HIZ_ZFUNC"b3"HIS_SFUNC_FF"b3"HIS_SFUNC_BF"b3"PRESERVE_ZRANGE"b1"PRESERVE_SRESULTS"b1"DISABLE_FAST_PASS"b1""b1"ALLOW_PARTIAL_RES_HIER_KILL"b1""b6}"bitfields"{?="PARTIAL_SQUAD_LAUNCH_CONTROL"b2"PARTIAL_SQUAD_LAUNCH_COUNTDOWN"b3"DISABLE_ZMASK_EXPCLEAR_OPTIMIZATION"b1"DISABLE_SMEM_EXPCLEAR_OPTIMIZATION"b1"DISABLE_COLOR_ON_VALIDATION"b1"DECOMPRESS_Z_ON_FLUSH"b1"DISABLE_REG_SNOOP"b1"DEPTH_BOUNDS_HIER_DEPTH_DISABLE"b1"SEPARATE_HIZS_FUNC_ENABLE"b1"HIZ_ZFUNC"b3"HIS_SFUNC_FF"b3"HIS_SFUNC_BF"b3"PRESERVE_ZRANGE"b1"PRESERVE_SRESULTS"b1"DISABLE_FAST_PASS"b1""b1"ALLOW_PARTIAL_RES_HIER_KILL"b1""b6}"gfx10_3"{?=""b26"FORCE_VRS_RATE_FINE"b1"CENTROID_COMPUTATION_MODE"b2""b3}"u32All"I"i32All"i"f32All"f)"DB_EQAA"(DB_EQAA="bits"{?="MAX_ANCHOR_SAMPLES"b3""b1"PS_ITER_SAMPLES"b3""b1"MASK_EXPORT_NUM_SAMPLES"b3""b1"ALPHA_TO_MASK_NUM_SAMPLES"b3""b1"HIGH_QUALITY_INTERSECTIONS"b1"INCOHERENT_EQAA_READS"b1"INTERPOLATE_COMP_Z"b1"INTERPOLATE_SRC_Z"b1"STATIC_ANCHOR_ASSOCIATIONS"b1"ALPHA_TO_MASK_EQAA_DISABLE"b1""b2"OVERRASTERIZATION_AMOUNT"b3"ENABLE_POSTZ_OVERRASTERIZATION"b1""b4}"bitfields"{?="MAX_ANCHOR_SAMPLES"b3""b1"PS_ITER_SAMPLES"b3""b1"MASK_EXPORT_NUM_SAMPLES"b3""b1"ALPHA_TO_MASK_NUM_SAMPLES"b3""b1"HIGH_QUALITY_INTERSECTIONS"b1"INCOHERENT_EQAA_READS"b1"INTERPOLATE_COMP_Z"b1"INTERPOLATE_SRC_Z"b1"STATIC_ANCHOR_ASSOCIATIONS"b1"ALPHA_TO_MASK_EQAA_DISABLE"b1""b2"OVERRASTERIZATION_AMOUNT"b3"ENABLE_POSTZ_OVERRASTERIZATION"b1""b4}"u32All"I"i32All"i"f32All"f)"DB_SHADER_CONTROL"(DB_SHADER_CONTROL="bits"{?="Z_EXPORT_ENABLE"b1"STENCIL_TEST_VAL_EXPORT_ENABLE"b1"STENCIL_OP_VAL_EXPORT_ENABLE"b1""b1"Z_ORDER"b2"KILL_ENABLE"b1"COVERAGE_TO_MASK_ENABLE"b1"MASK_EXPORT_ENABLE"b1"EXEC_ON_HIER_FAIL"b1"EXEC_ON_NOOP"b1"ALPHA_TO_MASK_DISABLE"b1"DEPTH_BEFORE_SHADER"b1"CONSERVATIVE_Z_EXPORT"b2"DUAL_QUAD_DISABLE"b1"PRIMITIVE_ORDERED_PIXEL_SHADER"b1"EXEC_IF_OVERLAPPED"b1""b2"POPS_OVERLAP_NUM_SAMPLES"b3"PRE_SHADER_DEPTH_COVERAGE_ENABLE"b1""b8}"bitfields"{?="Z_EXPORT_ENABLE"b1"STENCIL_TEST_VAL_EXPORT_ENABLE"b1"STENCIL_OP_VAL_EXPORT_ENABLE"b1""b1"Z_ORDER"b2"KILL_ENABLE"b1"COVERAGE_TO_MASK_ENABLE"b1"MASK_EXPORT_ENABLE"b1"EXEC_ON_HIER_FAIL"b1"EXEC_ON_NOOP"b1"ALPHA_TO_MASK_DISABLE"b1"DEPTH_BEFORE_SHADER"b1"CONSERVATIVE_Z_EXPORT"b2"DUAL_QUAD_DISABLE"b1"PRIMITIVE_ORDERED_PIXEL_SHADER"b1"EXEC_IF_OVERLAPPED"b1""b2"POPS_OVERLAP_NUM_SAMPLES"b3"PRE_SHADER_DEPTH_COVERAGE_ENABLE"b1""b8}"u32All"I"i32All"i"f32All"f)"DB_ALPHA_TO_MASK"(DB_ALPHA_TO_MASK="bits"{?="ALPHA_TO_MASK_ENABLE"b1""b7"ALPHA_TO_MASK_OFFSET0"b2"ALPHA_TO_MASK_OFFSET1"b2"ALPHA_TO_MASK_OFFSET2"b2"ALPHA_TO_MASK_OFFSET3"b2"OFFSET_ROUND"b1""b15}"bitfields"{?="ALPHA_TO_MASK_ENABLE"b1""b7"ALPHA_TO_MASK_OFFSET0"b2"ALPHA_TO_MASK_OFFSET1"b2"ALPHA_TO_MASK_OFFSET2"b2"ALPHA_TO_MASK_OFFSET3"b2"OFFSET_ROUND"b1""b15}"u32All"I"i32All"i"f32All"f)"GE_MAX_OUTPUT_PER_SUBGROUP"(GE_MAX_OUTPUT_PER_SUBGROUP="bits"{?="MAX_VERTS_PER_SUBGROUP"b10""b22}"bitfields"{?="MAX_VERTS_PER_SUBGROUP"b10""b22}"u32All"I"i32All"i"f32All"f)"PA_CL_VS_OUT_CNTL"(PA_CL_VS_OUT_CNTL="bits"{?="CLIP_DIST_ENA_0"b1"CLIP_DIST_ENA_1"b1"CLIP_DIST_ENA_2"b1"CLIP_DIST_ENA_3"b1"CLIP_DIST_ENA_4"b1"CLIP_DIST_ENA_5"b1"CLIP_DIST_ENA_6"b1"CLIP_DIST_ENA_7"b1"CULL_DIST_ENA_0"b1"CULL_DIST_ENA_1"b1"CULL_DIST_ENA_2"b1"CULL_DIST_ENA_3"b1"CULL_DIST_ENA_4"b1"CULL_DIST_ENA_5"b1"CULL_DIST_ENA_6"b1"CULL_DIST_ENA_7"b1"USE_VTX_POINT_SIZE"b1"USE_VTX_EDGE_FLAG"b1"USE_VTX_RENDER_TARGET_INDX"b1"USE_VTX_VIEWPORT_INDX"b1"USE_VTX_KILL_FLAG"b1"VS_OUT_MISC_VEC_ENA"b1"VS_OUT_CCDIST0_VEC_ENA"b1"VS_OUT_CCDIST1_VEC_ENA"b1"VS_OUT_MISC_SIDE_BUS_ENA"b1"USE_VTX_GS_CUT_FLAG"b1""b1"USE_VTX_LINE_WIDTH"b1""b4}"bitfields"{?="CLIP_DIST_ENA_0"b1"CLIP_DIST_ENA_1"b1"CLIP_DIST_ENA_2"b1"CLIP_DIST_ENA_3"b1"CLIP_DIST_ENA_4"b1"CLIP_DIST_ENA_5"b1"CLIP_DIST_ENA_6"b1"CLIP_DIST_ENA_7"b1"CULL_DIST_ENA_0"b1"CULL_DIST_ENA_1"b1"CULL_DIST_ENA_2"b1"CULL_DIST_ENA_3"b1"CULL_DIST_ENA_4"b1"CULL_DIST_ENA_5"b1"CULL_DIST_ENA_6"b1"CULL_DIST_ENA_7"b1"USE_VTX_POINT_SIZE"b1"USE_VTX_EDGE_FLAG"b1"USE_VTX_RENDER_TARGET_INDX"b1"USE_VTX_VIEWPORT_INDX"b1"USE_VTX_KILL_FLAG"b1"VS_OUT_MISC_VEC_ENA"b1"VS_OUT_CCDIST0_VEC_ENA"b1"VS_OUT_CCDIST1_VEC_ENA"b1"VS_OUT_MISC_SIDE_BUS_ENA"b1"USE_VTX_GS_CUT_FLAG"b1""b1"USE_VTX_LINE_WIDTH"b1""b4}"gfx10_1"{?=""b26"USE_VTX_SHD_OBJPRIM_ID"b1""b5}"gfx10_3"{?=""b28"USE_VTX_VRS_RATE"b1"BYPASS_VTX_RATE_COMBINER"b1"BYPASS_PRIM_RATE_COMBINER"b1""b1}"u32All"I"i32All"i"f32All"f)"PA_SC_MODE_CNTL_1"(PA_SC_MODE_CNTL_1="bits"{?="WALK_SIZE"b1"WALK_ALIGNMENT"b1"WALK_ALIGN8_PRIM_FITS_ST"b1"WALK_FENCE_ENABLE"b1"WALK_FENCE_SIZE"b3"SUPERTILE_WALK_ORDER_ENABLE"b1"TILE_WALK_ORDER_ENABLE"b1"TILE_COVER_DISABLE"b1"TILE_COVER_NO_SCISSOR"b1"ZMM_LINE_EXTENT"b1"ZMM_LINE_OFFSET"b1"ZMM_RECT_EXTENT"b1"KILL_PIX_POST_HI_Z"b1"KILL_PIX_POST_DETAIL_MASK"b1"PS_ITER_SAMPLE"b1"MULTI_SHADER_ENGINE_PRIM_DISCARD_ENABLE"b1"MULTI_GPU_SUPERTILE_ENABLE"b1"GPU_ID_OVERRIDE_ENABLE"b1"GPU_ID_OVERRIDE"b4"MULTI_GPU_PRIM_DISCARD_ENABLE"b1"FORCE_EOV_CNTDWN_ENABLE"b1"FORCE_EOV_REZ_ENABLE"b1"OUT_OF_ORDER_PRIMITIVE_ENABLE"b1"OUT_OF_ORDER_WATER_MARK"b3""b1}"bitfields"{?="WALK_SIZE"b1"WALK_ALIGNMENT"b1"WALK_ALIGN8_PRIM_FITS_ST"b1"WALK_FENCE_ENABLE"b1"WALK_FENCE_SIZE"b3"SUPERTILE_WALK_ORDER_ENABLE"b1"TILE_WALK_ORDER_ENABLE"b1"TILE_COVER_DISABLE"b1"TILE_COVER_NO_SCISSOR"b1"ZMM_LINE_EXTENT"b1"ZMM_LINE_OFFSET"b1"ZMM_RECT_EXTENT"b1"KILL_PIX_POST_HI_Z"b1"KILL_PIX_POST_DETAIL_MASK"b1"PS_ITER_SAMPLE"b1"MULTI_SHADER_ENGINE_PRIM_DISCARD_ENABLE"b1"MULTI_GPU_SUPERTILE_ENABLE"b1"GPU_ID_OVERRIDE_ENABLE"b1"GPU_ID_OVERRIDE"b4"MULTI_GPU_PRIM_DISCARD_ENABLE"b1"FORCE_EOV_CNTDWN_ENABLE"b1"FORCE_EOV_REZ_ENABLE"b1"OUT_OF_ORDER_PRIMITIVE_ENABLE"b1"OUT_OF_ORDER_WATER_MARK"b3""b1}"u32All"I"i32All"i"f32All"f)"PA_SC_AA_CONFIG"(PA_SC_AA_CONFIG="bits"{?="MSAA_NUM_SAMPLES"b3""b1"AA_MASK_CENTROID_DTMN"b1""b8"MAX_SAMPLE_DIST"b4""b3"MSAA_EXPOSED_SAMPLES"b3""b1"DETAIL_TO_EXPOSED_MODE"b2"COVERAGE_TO_SHADER_SELECT"b2""b4}"bitfields"{?="MSAA_NUM_SAMPLES"b3""b1"AA_MASK_CENTROID_DTMN"b1""b8"MAX_SAMPLE_DIST"b4""b3"MSAA_EXPOSED_SAMPLES"b3""b1"DETAIL_TO_EXPOSED_MODE"b2"COVERAGE_TO_SHADER_SELECT"b2""b4}"gfx10_3"{?=""b28"SAMPLE_COVERAGE_ENCODING"b1"COVERED_CENTROID_IS_CENTER"b1""b2}"u32All"I"i32All"i"f32All"f)"PA_SC_AA_MASK_X0Y0_X1Y0"(PA_SC_AA_MASK_X0Y0_X1Y0="bits"{?="AA_MASK_X0Y0"b16"AA_MASK_X1Y0"b16}"bitfields"{?="AA_MASK_X0Y0"b16"AA_MASK_X1Y0"b16}"u32All"I"i32All"i"f32All"f)"PA_SC_AA_MASK_X0Y1_X1Y1"(PA_SC_AA_MASK_X0Y1_X1Y1="bits"{?="AA_MASK_X0Y1"b16"AA_MASK_X1Y1"b16}"bitfields"{?="AA_MASK_X0Y1"b16"AA_MASK_X1Y1"b16}"u32All"I"i32All"i"f32All"f)"PA_SC_SHADER_CONTROL"(PA_SC_SHADER_CONTROL="bits"{?="REALIGN_DQUADS_AFTER_N_WAVES"b2"LOAD_COLLISION_WAVEID"b1"LOAD_INTRAWAVE_COLLISION"b1""b1"WAVE_BREAK_REGION_SIZE"b2""b25}"bitfields"{?="REALIGN_DQUADS_AFTER_N_WAVES"b2"LOAD_COLLISION_WAVEID"b1"LOAD_INTRAWAVE_COLLISION"b1""b1"WAVE_BREAK_REGION_SIZE"b2""b25}"u32All"I"i32All"i"f32All"f)"SPI_PS_INPUT_CNTL"[32(SPI_PS_INPUT_CNTL_0="bits"{?="OFFSET"b6""b2"DEFAULT_VAL"b2"FLAT_SHADE"b1""b2"CYL_WRAP"b4"PT_SPRITE_TEX"b1"DUP"b1"FP16_INTERP_MODE"b1"USE_DEFAULT_ATTR1"b1"DEFAULT_VAL_ATTR1"b2"PT_SPRITE_TEX_ATTR1"b1"ATTR0_VALID"b1"ATTR1_VALID"b1""b6}"bitfields"{?="OFFSET"b6""b2"DEFAULT_VAL"b2"FLAT_SHADE"b1""b2"CYL_WRAP"b4"PT_SPRITE_TEX"b1"DUP"b1"FP16_INTERP_MODE"b1"USE_DEFAULT_ATTR1"b1"DEFAULT_VAL_ATTR1"b2"PT_SPRITE_TEX_ATTR1"b1"ATTR0_VALID"b1"ATTR1_VALID"b1""b6}"gfx10_3"{?=""b11"ROTATE_PC_PTR"b1""b20}"u32All"I"i32All"i"f32All"f)]"SPI_VS_OUT_CONFIG"(SPI_VS_OUT_CONFIG="bits"{?=""b1"VS_EXPORT_COUNT"b5"VS_HALF_PACK"b1"NO_PC_EXPORT"b1""b24}"bitfields"{?=""b1"VS_EXPORT_COUNT"b5"VS_HALF_PACK"b1"NO_PC_EXPORT"b1""b24}"gfx10_3"{?=""b8"PRIM_EXPORT_COUNT"b5""b19}"u32All"I"i32All"i"f32All"f)"SPI_PS_INPUT_ENA"(SPI_PS_INPUT_ENA="bits"{?="PERSP_SAMPLE_ENA"b1"PERSP_CENTER_ENA"b1"PERSP_CENTROID_ENA"b1"PERSP_PULL_MODEL_ENA"b1"LINEAR_SAMPLE_ENA"b1"LINEAR_CENTER_ENA"b1"LINEAR_CENTROID_ENA"b1"LINE_STIPPLE_TEX_ENA"b1"POS_X_FLOAT_ENA"b1"POS_Y_FLOAT_ENA"b1"POS_Z_FLOAT_ENA"b1"POS_W_FLOAT_ENA"b1"FRONT_FACE_ENA"b1"ANCILLARY_ENA"b1"SAMPLE_COVERAGE_ENA"b1"POS_FIXED_PT_ENA"b1""b16}"bitfields"{?="PERSP_SAMPLE_ENA"b1"PERSP_CENTER_ENA"b1"PERSP_CENTROID_ENA"b1"PERSP_PULL_MODEL_ENA"b1"LINEAR_SAMPLE_ENA"b1"LINEAR_CENTER_ENA"b1"LINEAR_CENTROID_ENA"b1"LINE_STIPPLE_TEX_ENA"b1"POS_X_FLOAT_ENA"b1"POS_Y_FLOAT_ENA"b1"POS_Z_FLOAT_ENA"b1"POS_W_FLOAT_ENA"b1"FRONT_FACE_ENA"b1"ANCILLARY_ENA"b1"SAMPLE_COVERAGE_ENA"b1"POS_FIXED_PT_ENA"b1""b16}"u32All"I"i32All"i"f32All"f)"SPI_PS_INPUT_ADDR"(SPI_PS_INPUT_ADDR="bits"{?="PERSP_SAMPLE_ENA"b1"PERSP_CENTER_ENA"b1"PERSP_CENTROID_ENA"b1"PERSP_PULL_MODEL_ENA"b1"LINEAR_SAMPLE_ENA"b1"LINEAR_CENTER_ENA"b1"LINEAR_CENTROID_ENA"b1"LINE_STIPPLE_TEX_ENA"b1"POS_X_FLOAT_ENA"b1"POS_Y_FLOAT_ENA"b1"POS_Z_FLOAT_ENA"b1"POS_W_FLOAT_ENA"b1"FRONT_FACE_ENA"b1"ANCILLARY_ENA"b1"SAMPLE_COVERAGE_ENA"b1"POS_FIXED_PT_ENA"b1""b16}"bitfields"{?="PERSP_SAMPLE_ENA"b1"PERSP_CENTER_ENA"b1"PERSP_CENTROID_ENA"b1"PERSP_PULL_MODEL_ENA"b1"LINEAR_SAMPLE_ENA"b1"LINEAR_CENTER_ENA"b1"LINEAR_CENTROID_ENA"b1"LINE_STIPPLE_TEX_ENA"b1"POS_X_FLOAT_ENA"b1"POS_Y_FLOAT_ENA"b1"POS_Z_FLOAT_ENA"b1"POS_W_FLOAT_ENA"b1"FRONT_FACE_ENA"b1"ANCILLARY_ENA"b1"SAMPLE_COVERAGE_ENA"b1"POS_FIXED_PT_ENA"b1""b16}"u32All"I"i32All"i"f32All"f)"SPI_INTERP_CONTROL_0"(SPI_INTERP_CONTROL_0="bits"{?="FLAT_SHADE_ENA"b1"PNT_SPRITE_ENA"b1"PNT_SPRITE_OVRD_X"b3"PNT_SPRITE_OVRD_Y"b3"PNT_SPRITE_OVRD_Z"b3"PNT_SPRITE_OVRD_W"b3"PNT_SPRITE_TOP_1"b1""b17}"bitfields"{?="FLAT_SHADE_ENA"b1"PNT_SPRITE_ENA"b1"PNT_SPRITE_OVRD_X"b3"PNT_SPRITE_OVRD_Y"b3"PNT_SPRITE_OVRD_Z"b3"PNT_SPRITE_OVRD_W"b3"PNT_SPRITE_TOP_1"b1""b17}"u32All"I"i32All"i"f32All"f)"SPI_PS_IN_CONTROL"(SPI_PS_IN_CONTROL="bits"{?="NUM_INTERP"b6"PARAM_GEN"b1"OFFCHIP_PARAM_EN"b1"LATE_PC_DEALLOC"b1""b5"BC_OPTIMIZE_DISABLE"b1"PS_W32_EN"b1""b16}"bitfields"{?="NUM_INTERP"b6"PARAM_GEN"b1"OFFCHIP_PARAM_EN"b1"LATE_PC_DEALLOC"b1""b5"BC_OPTIMIZE_DISABLE"b1"PS_W32_EN"b1""b16}"gfx10_3"{?=""b9"NUM_PRIM_INTERP"b5""b18}"u32All"I"i32All"i"f32All"f)"SPI_BARYC_CNTL"(SPI_BARYC_CNTL="bits"{?="PERSP_CENTER_CNTL"b1""b3"PERSP_CENTROID_CNTL"b1""b3"LINEAR_CENTER_CNTL"b1""b3"LINEAR_CENTROID_CNTL"b1""b3"POS_FLOAT_LOCATION"b2""b2"POS_FLOAT_ULC"b1""b3"FRONT_FACE_ALL_BITS"b1""b7}"bitfields"{?="PERSP_CENTER_CNTL"b1""b3"PERSP_CENTROID_CNTL"b1""b3"LINEAR_CENTER_CNTL"b1""b3"LINEAR_CENTROID_CNTL"b1""b3"POS_FLOAT_LOCATION"b2""b2"POS_FLOAT_ULC"b1""b3"FRONT_FACE_ALL_BITS"b1""b7}"u32All"I"i32All"i"f32All"f)"SPI_TMPRING_SIZE"(SPI_TMPRING_SIZE="bits"{?="WAVES"b12"WAVESIZE"b13""b7}"bitfields"{?="WAVES"b12"WAVESIZE"b13""b7}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_IDX_FORMAT"(SPI_SHADER_IDX_FORMAT="bits"{?="IDX0_EXPORT_FORMAT"b4""b28}"bitfields"{?="IDX0_EXPORT_FORMAT"b4""b28}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_POS_FORMAT"(SPI_SHADER_POS_FORMAT="bits"{?="POS0_EXPORT_FORMAT"b4"POS1_EXPORT_FORMAT"b4"POS2_EXPORT_FORMAT"b4"POS3_EXPORT_FORMAT"b4"POS4_EXPORT_FORMAT"b4""b12}"bitfields"{?="POS0_EXPORT_FORMAT"b4"POS1_EXPORT_FORMAT"b4"POS2_EXPORT_FORMAT"b4"POS3_EXPORT_FORMAT"b4"POS4_EXPORT_FORMAT"b4""b12}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_Z_FORMAT"(SPI_SHADER_Z_FORMAT="bits"{?="Z_EXPORT_FORMAT"b4""b28}"bitfields"{?="Z_EXPORT_FORMAT"b4""b28}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_COL_FORMAT"(SPI_SHADER_COL_FORMAT="bits"{?="COL0_EXPORT_FORMAT"b4"COL1_EXPORT_FORMAT"b4"COL2_EXPORT_FORMAT"b4"COL3_EXPORT_FORMAT"b4"COL4_EXPORT_FORMAT"b4"COL5_EXPORT_FORMAT"b4"COL6_EXPORT_FORMAT"b4"COL7_EXPORT_FORMAT"b4}"bitfields"{?="COL0_EXPORT_FORMAT"b4"COL1_EXPORT_FORMAT"b4"COL2_EXPORT_FORMAT"b4"COL3_EXPORT_FORMAT"b4"COL4_EXPORT_FORMAT"b4"COL5_EXPORT_FORMAT"b4"COL6_EXPORT_FORMAT"b4"COL7_EXPORT_FORMAT"b4}"u32All"I"i32All"i"f32All"f)"SX_PS_DOWNCONVERT"(SX_PS_DOWNCONVERT="bits"{?="MRT0"b4"MRT1"b4"MRT2"b4"MRT3"b4"MRT4"b4"MRT5"b4"MRT6"b4"MRT7"b4}"bitfields"{?="MRT0"b4"MRT1"b4"MRT2"b4"MRT3"b4"MRT4"b4"MRT5"b4"MRT6"b4"MRT7"b4}"u32All"I"i32All"i"f32All"f)"SX_BLEND_OPT_EPSILON"(SX_BLEND_OPT_EPSILON="bits"{?="MRT0_EPSILON"b4"MRT1_EPSILON"b4"MRT2_EPSILON"b4"MRT3_EPSILON"b4"MRT4_EPSILON"b4"MRT5_EPSILON"b4"MRT6_EPSILON"b4"MRT7_EPSILON"b4}"bitfields"{?="MRT0_EPSILON"b4"MRT1_EPSILON"b4"MRT2_EPSILON"b4"MRT3_EPSILON"b4"MRT4_EPSILON"b4"MRT5_EPSILON"b4"MRT6_EPSILON"b4"MRT7_EPSILON"b4}"u32All"I"i32All"i"f32All"f)"SX_BLEND_OPT_CONTROL"(SX_BLEND_OPT_CONTROL="bits"{?="MRT0_COLOR_OPT_DISABLE"b1"MRT0_ALPHA_OPT_DISABLE"b1""b2"MRT1_COLOR_OPT_DISABLE"b1"MRT1_ALPHA_OPT_DISABLE"b1""b2"MRT2_COLOR_OPT_DISABLE"b1"MRT2_ALPHA_OPT_DISABLE"b1""b2"MRT3_COLOR_OPT_DISABLE"b1"MRT3_ALPHA_OPT_DISABLE"b1""b2"MRT4_COLOR_OPT_DISABLE"b1"MRT4_ALPHA_OPT_DISABLE"b1""b2"MRT5_COLOR_OPT_DISABLE"b1"MRT5_ALPHA_OPT_DISABLE"b1""b2"MRT6_COLOR_OPT_DISABLE"b1"MRT6_ALPHA_OPT_DISABLE"b1""b2"MRT7_COLOR_OPT_DISABLE"b1"MRT7_ALPHA_OPT_DISABLE"b1""b1"PIXEN_ZERO_OPT_DISABLE"b1}"bitfields"{?="MRT0_COLOR_OPT_DISABLE"b1"MRT0_ALPHA_OPT_DISABLE"b1""b2"MRT1_COLOR_OPT_DISABLE"b1"MRT1_ALPHA_OPT_DISABLE"b1""b2"MRT2_COLOR_OPT_DISABLE"b1"MRT2_ALPHA_OPT_DISABLE"b1""b2"MRT3_COLOR_OPT_DISABLE"b1"MRT3_ALPHA_OPT_DISABLE"b1""b2"MRT4_COLOR_OPT_DISABLE"b1"MRT4_ALPHA_OPT_DISABLE"b1""b2"MRT5_COLOR_OPT_DISABLE"b1"MRT5_ALPHA_OPT_DISABLE"b1""b2"MRT6_COLOR_OPT_DISABLE"b1"MRT6_ALPHA_OPT_DISABLE"b1""b2"MRT7_COLOR_OPT_DISABLE"b1"MRT7_ALPHA_OPT_DISABLE"b1""b1"PIXEN_ZERO_OPT_DISABLE"b1}"u32All"I"i32All"i"f32All"f)"SX_MRT_BLEND_OPT"[8(SX_MRT0_BLEND_OPT="bits"{?="COLOR_SRC_OPT"b3""b1"COLOR_DST_OPT"b3""b1"COLOR_COMB_FCN"b3""b5"ALPHA_SRC_OPT"b3""b1"ALPHA_DST_OPT"b3""b1"ALPHA_COMB_FCN"b3""b5}"bitfields"{?="COLOR_SRC_OPT"b3""b1"COLOR_DST_OPT"b3""b1"COLOR_COMB_FCN"b3""b5"ALPHA_SRC_OPT"b3""b1"ALPHA_DST_OPT"b3""b1"ALPHA_COMB_FCN"b3""b5}"u32All"I"i32All"i"f32All"f)]"VGT_HOS_MAX_TESS_LEVEL"(VGT_HOS_MAX_TESS_LEVEL="bits"{?="MAX_TESS"b32}"bitfields"{?="MAX_TESS"b32}"u32All"I"i32All"i"f32All"f)"VGT_HOS_MIN_TESS_LEVEL"(VGT_HOS_MIN_TESS_LEVEL="bits"{?="MIN_TESS"b32}"bitfields"{?="MIN_TESS"b32}"u32All"I"i32All"i"f32All"f)"VGT_GS_MODE"(VGT_GS_MODE="bits"{?="MODE"b3"RESERVED_0"b1"CUT_MODE"b2"RESERVED_1"b5"GS_C_PACK_EN"b1"RESERVED_2"b1"ES_PASSTHRU"b1"COMPUTE_MODE"b1"FAST_COMPUTE_MODE"b1"ELEMENT_INFO_EN"b1"PARTIAL_THD_AT_EOI"b1"SUPPRESS_CUTS"b1"ES_WRITE_OPTIMIZE"b1"GS_WRITE_OPTIMIZE"b1"ONCHIP"b2""b9}"bitfields"{?="MODE"b3"RESERVED_0"b1"CUT_MODE"b2"RESERVED_1"b5"GS_C_PACK_EN"b1"RESERVED_2"b1"ES_PASSTHRU"b1"COMPUTE_MODE"b1"FAST_COMPUTE_MODE"b1"ELEMENT_INFO_EN"b1"PARTIAL_THD_AT_EOI"b1"SUPPRESS_CUTS"b1"ES_WRITE_OPTIMIZE"b1"GS_WRITE_OPTIMIZE"b1"ONCHIP"b2""b9}"u32All"I"i32All"i"f32All"f)"VGT_GS_ONCHIP_CNTL"(VGT_GS_ONCHIP_CNTL="bits"{?="ES_VERTS_PER_SUBGRP"b11"GS_PRIMS_PER_SUBGRP"b11"GS_INST_PRIMS_IN_SUBGRP"b10}"bitfields"{?="ES_VERTS_PER_SUBGRP"b11"GS_PRIMS_PER_SUBGRP"b11"GS_INST_PRIMS_IN_SUBGRP"b10}"u32All"I"i32All"i"f32All"f)"VGT_GS_OUT_PRIM_TYPE"(VGT_GS_OUT_PRIM_TYPE="bits"{?="OUTPRIM_TYPE"b6""b2"OUTPRIM_TYPE_1"b6""b2"OUTPRIM_TYPE_2"b6"OUTPRIM_TYPE_3"b6""b3"UNIQUE_TYPE_PER_STREAM"b1}"bitfields"{?="OUTPRIM_TYPE"b6""b2"OUTPRIM_TYPE_1"b6""b2"OUTPRIM_TYPE_2"b6"OUTPRIM_TYPE_3"b6""b3"UNIQUE_TYPE_PER_STREAM"b1}"u32All"I"i32All"i"f32All"f)"VGT_PRIMITIVEID_EN"(VGT_PRIMITIVEID_EN="bits"{?="PRIMITIVEID_EN"b1"DISABLE_RESET_ON_EOI"b1"NGG_DISABLE_PROVOK_REUSE"b1""b29}"bitfields"{?="PRIMITIVEID_EN"b1"DISABLE_RESET_ON_EOI"b1"NGG_DISABLE_PROVOK_REUSE"b1""b29}"u32All"I"i32All"i"f32All"f)"VGT_ESGS_RING_ITEMSIZE"(VGT_ESGS_RING_ITEMSIZE="bits"{?="ITEMSIZE"b15""b17}"bitfields"{?="ITEMSIZE"b15""b17}"u32All"I"i32All"i"f32All"f)"VGT_SHADER_STAGES_EN"(VGT_SHADER_STAGES_EN="bits"{?="LS_EN"b2"HS_EN"b1"ES_EN"b2"GS_EN"b1"VS_EN"b2"DYNAMIC_HS"b1"DISPATCH_DRAW_EN"b1"DIS_DEALLOC_ACCUM_0"b1"DIS_DEALLOC_ACCUM_1"b1"VS_WAVE_ID_EN"b1"PRIMGEN_EN"b1"ORDERED_ID_MODE"b1"MAX_PRIMGRP_IN_WAVE"b4"GS_FAST_LAUNCH"b2"HS_W32_EN"b1"GS_W32_EN"b1"VS_W32_EN"b1"NGG_WAVE_ID_EN"b1"PRIMGEN_PASSTHRU_EN"b1""b6}"bitfields"{?="LS_EN"b2"HS_EN"b1"ES_EN"b2"GS_EN"b1"VS_EN"b2"DYNAMIC_HS"b1"DISPATCH_DRAW_EN"b1"DIS_DEALLOC_ACCUM_0"b1"DIS_DEALLOC_ACCUM_1"b1"VS_WAVE_ID_EN"b1"PRIMGEN_EN"b1"ORDERED_ID_MODE"b1"MAX_PRIMGRP_IN_WAVE"b4"GS_FAST_LAUNCH"b2"HS_W32_EN"b1"GS_W32_EN"b1"VS_W32_EN"b1"NGG_WAVE_ID_EN"b1"PRIMGEN_PASSTHRU_EN"b1""b6}"u32All"I"i32All"i"f32All"f)"VGT_LS_HS_CONFIG"(VGT_LS_HS_CONFIG="bits"{?="NUM_PATCHES"b8"HS_NUM_INPUT_CP"b6"HS_NUM_OUTPUT_CP"b6""b12}"bitfields"{?="NUM_PATCHES"b8"HS_NUM_INPUT_CP"b6"HS_NUM_OUTPUT_CP"b6""b12}"u32All"I"i32All"i"f32All"f)"VGT_TF_PARAM"(VGT_TF_PARAM="bits"{?="TYPE"b2"PARTITIONING"b3"TOPOLOGY"b3"RESERVED_REDUC_AXIS"b1"DEPRECATED"b1"NUM_DS_WAVES_PER_SIMD"b4"DISABLE_DONUTS"b1"RDREQ_POLICY"b2"DISTRIBUTION_MODE"b2"DETECT_ONE"b1"DETECT_ZERO"b1""b2"MTYPE"b3""b6}"bitfields"{?="TYPE"b2"PARTITIONING"b3"TOPOLOGY"b3"RESERVED_REDUC_AXIS"b1"DEPRECATED"b1"NUM_DS_WAVES_PER_SIMD"b4"DISABLE_DONUTS"b1"RDREQ_POLICY"b2"DISTRIBUTION_MODE"b2"DETECT_ONE"b1"DETECT_ZERO"b1""b2"MTYPE"b3""b6}"u32All"I"i32All"i"f32All"f)}"renderPipelineHwShRegs"{GFX10_RenderPipelineHwShRegsRec="SPI_SHADER_PGM_RSRC3_VS"(SPI_SHADER_PGM_RSRC3_VS="bits"{?="CU_EN"b16"WAVE_LIMIT"b6"LOCK_LOW_THRESHOLD"b4""b6}"bitfields"{?="CU_EN"b16"WAVE_LIMIT"b6"LOCK_LOW_THRESHOLD"b4""b6}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_LATE_ALLOC_VS"(SPI_SHADER_LATE_ALLOC_VS="bits"{?="LIMIT"b6""b26}"bitfields"{?="LIMIT"b6""b26}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_LO_VS"(SPI_SHADER_PGM_LO_VS="bits"{?="MEM_BASE"b32}"bitfields"{?="MEM_BASE"b32}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_HI_VS"(SPI_SHADER_PGM_HI_VS="bits"{?="MEM_BASE"b8""b24}"bitfields"{?="MEM_BASE"b8""b24}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC1_VS"(SPI_SHADER_PGM_RSRC1_VS="bits"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"VGPR_COMP_CNT"b2"CU_GROUP_ENABLE"b1"MEM_ORDERED"b1"FWD_PROGRESS"b1""b1"CDBG_USER"b1"FP16_OVFL"b1}"bitfields"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"VGPR_COMP_CNT"b2"CU_GROUP_ENABLE"b1"MEM_ORDERED"b1"FWD_PROGRESS"b1""b1"CDBG_USER"b1"FP16_OVFL"b1}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC2_VS"(SPI_SHADER_PGM_RSRC2_VS="bits"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"OC_LDS_EN"b1"SO_BASE0_EN"b1"SO_BASE1_EN"b1"SO_BASE2_EN"b1"SO_BASE3_EN"b1"SO_EN"b1"EXCP_EN"b9"PC_BASE_EN"b1""b1"DISPATCH_DRAW_EN"b1""b2"USER_SGPR_MSB"b1"SHARED_VGPR_CNT"b4}"bitfields"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"OC_LDS_EN"b1"SO_BASE0_EN"b1"SO_BASE1_EN"b1"SO_BASE2_EN"b1"SO_BASE3_EN"b1"SO_EN"b1"EXCP_EN"b9"PC_BASE_EN"b1""b1"DISPATCH_DRAW_EN"b1""b2"USER_SGPR_MSB"b1"SHARED_VGPR_CNT"b4}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_LO_ES"(SPI_SHADER_PGM_LO_ES="bits"{?="MEM_BASE"b32}"bitfields"{?="MEM_BASE"b32}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_HI_ES"(SPI_SHADER_PGM_HI_ES="bits"{?="MEM_BASE"b8""b24}"bitfields"{?="MEM_BASE"b8""b24}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC1_GS"(SPI_SHADER_PGM_RSRC1_GS="bits"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"CU_GROUP_ENABLE"b1"MEM_ORDERED"b1"FWD_PROGRESS"b1"WGP_MODE"b1"CDBG_USER"b1"GS_VGPR_COMP_CNT"b2"FP16_OVFL"b1}"bitfields"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"CU_GROUP_ENABLE"b1"MEM_ORDERED"b1"FWD_PROGRESS"b1"WGP_MODE"b1"CDBG_USER"b1"GS_VGPR_COMP_CNT"b2"FP16_OVFL"b1}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC2_GS"(SPI_SHADER_PGM_RSRC2_GS="bits"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"EXCP_EN"b9"ES_VGPR_COMP_CNT"b2"OC_LDS_EN"b1"LDS_SIZE"b8"USER_SGPR_MSB"b1"SHARED_VGPR_CNT"b4}"bitfields"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"EXCP_EN"b9"ES_VGPR_COMP_CNT"b2"OC_LDS_EN"b1"LDS_SIZE"b8"USER_SGPR_MSB"b1"SHARED_VGPR_CNT"b4}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_LO_PS"(SPI_SHADER_PGM_LO_PS="bits"{?="MEM_BASE"b32}"bitfields"{?="MEM_BASE"b32}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_HI_PS"(SPI_SHADER_PGM_HI_PS="bits"{?="MEM_BASE"b8""b24}"bitfields"{?="MEM_BASE"b8""b24}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC1_PS"(SPI_SHADER_PGM_RSRC1_PS="bits"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"CU_GROUP_DISABLE"b1"MEM_ORDERED"b1"FWD_PROGRESS"b1""b1"CDBG_USER"b1"FP16_OVFL"b1""b2}"bitfields"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"CU_GROUP_DISABLE"b1"MEM_ORDERED"b1"FWD_PROGRESS"b1""b1"CDBG_USER"b1"FP16_OVFL"b1""b2}"gfx10_3"{?=""b27"LOAD_PROVOKING_VTX"b1""b4}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC2_PS"(SPI_SHADER_PGM_RSRC2_PS="bits"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"WAVE_CNT_EN"b1"EXTRA_LDS_SIZE"b8"EXCP_EN"b9"LOAD_COLLISION_WAVEID"b1"LOAD_INTRAWAVE_COLLISION"b1"USER_SGPR_MSB"b1"SHARED_VGPR_CNT"b4}"bitfields"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"WAVE_CNT_EN"b1"EXTRA_LDS_SIZE"b8"EXCP_EN"b9"LOAD_COLLISION_WAVEID"b1"LOAD_INTRAWAVE_COLLISION"b1"USER_SGPR_MSB"b1"SHARED_VGPR_CNT"b4}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_LO_LS"(SPI_SHADER_PGM_LO_LS="bits"{?="MEM_BASE"b32}"bitfields"{?="MEM_BASE"b32}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_HI_LS"(SPI_SHADER_PGM_HI_LS="bits"{?="MEM_BASE"b8""b24}"bitfields"{?="MEM_BASE"b8""b24}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_LO_HS"(SPI_SHADER_PGM_LO_HS="bits"{?="MEM_BASE"b32}"bitfields"{?="MEM_BASE"b32}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_HI_HS"(SPI_SHADER_PGM_HI_HS="bits"{?="MEM_BASE"b8""b24}"bitfields"{?="MEM_BASE"b8""b24}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC1_HS"(SPI_SHADER_PGM_RSRC1_HS="bits"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"MEM_ORDERED"b1"FWD_PROGRESS"b1"WGP_MODE"b1"CDBG_USER"b1"LS_VGPR_COMP_CNT"b2"FP16_OVFL"b1""b1}"bitfields"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"MEM_ORDERED"b1"FWD_PROGRESS"b1"WGP_MODE"b1"CDBG_USER"b1"LS_VGPR_COMP_CNT"b2"FP16_OVFL"b1""b1}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC2_HS"(SPI_SHADER_PGM_RSRC2_HS="bits"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"OC_LDS_EN"b1"TG_SIZE_EN"b1"EXCP_EN"b9"LDS_SIZE"b9"USER_SGPR_MSB"b1"SHARED_VGPR_CNT"b4}"bitfields"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"OC_LDS_EN"b1"TG_SIZE_EN"b1"EXCP_EN"b9"LDS_SIZE"b9"USER_SGPR_MSB"b1"SHARED_VGPR_CNT"b4}"u32All"I"i32All"i"f32All"f)}"tfBufDesc"(GFX10_HwVertexBufRsrcDescRec=""{?="SQ_BUF_RSRC_WORD0"(SQ_BUF_RSRC_WORD0="bitfields"{?="BASE_ADDRESS_LOW"I}"bits"{?="BASE_ADDRESS_LOW"I}"u32All"I"i32All"i"f32All"f)"SQ_BUF_RSRC_WORD1"(SQ_BUF_RSRC_WORD1="bitfields"{?="BASE_ADDRESS_HIGH"b16"STRIDE"b14"CACHE_SWIZZLE"b1"SWIZZLE_ENABLE"b1}"bits"{?="BASE_ADDRESS_HIGH"b16"STRIDE"b14"CACHE_SWIZZLE"b1"SWIZZLE_ENABLE"b1}"u32All"I"i32All"i"f32All"f)"SQ_BUF_RSRC_WORD2"(SQ_BUF_RSRC_WORD2="bitfields"{?="NUM_RECORDS"I}"bits"{?="NUM_RECORDS"I}"u32All"I"i32All"i"f32All"f)"SQ_BUF_RSRC_WORD3"(SQ_BUF_RSRC_WORD3="bitfields"{?="DST_SEL_X"b3"DST_SEL_Y"b3"DST_SEL_Z"b3"DST_SEL_W"b3"FORMAT"b7"RESERVED1"b1"RESERVED2"b1"INDEX_STRIDE"b2"ADD_TID_ENABLE"b1"RESOURCE_LEVEL"b1"UNUSED1"b1"UNUSED2"b2"OOB_SELECT"b2"TYPE"b2}"bits"{?="DST_SEL_X"b3"DST_SEL_Y"b3"DST_SEL_Z"b3"DST_SEL_W"b3"FORMAT"b7"RESERVED1"b1"RESERVED2"b1"INDEX_STRIDE"b2"ADD_TID_ENABLE"b1"RESOURCE_LEVEL"b1"UNUSED1"b1"UNUSED2"b2"OOB_SELECT"b2"TYPE"b2}"gfx10_3"{?=""b26"LLC_NOALLOC"b2""b4}"u32All"I"i32All"i"f32All"f)}"u32All"[4I])"tfOffChipLdsBufDesc"(GFX10_HwVertexBufRsrcDescRec=""{?="SQ_BUF_RSRC_WORD0"(SQ_BUF_RSRC_WORD0="bitfields"{?="BASE_ADDRESS_LOW"I}"bits"{?="BASE_ADDRESS_LOW"I}"u32All"I"i32All"i"f32All"f)"SQ_BUF_RSRC_WORD1"(SQ_BUF_RSRC_WORD1="bitfields"{?="BASE_ADDRESS_HIGH"b16"STRIDE"b14"CACHE_SWIZZLE"b1"SWIZZLE_ENABLE"b1}"bits"{?="BASE_ADDRESS_HIGH"b16"STRIDE"b14"CACHE_SWIZZLE"b1"SWIZZLE_ENABLE"b1}"u32All"I"i32All"i"f32All"f)"SQ_BUF_RSRC_WORD2"(SQ_BUF_RSRC_WORD2="bitfields"{?="NUM_RECORDS"I}"bits"{?="NUM_RECORDS"I}"u32All"I"i32All"i"f32All"f)"SQ_BUF_RSRC_WORD3"(SQ_BUF_RSRC_WORD3="bitfields"{?="DST_SEL_X"b3"DST_SEL_Y"b3"DST_SEL_Z"b3"DST_SEL_W"b3"FORMAT"b7"RESERVED1"b1"RESERVED2"b1"INDEX_STRIDE"b2"ADD_TID_ENABLE"b1"RESOURCE_LEVEL"b1"UNUSED1"b1"UNUSED2"b2"OOB_SELECT"b2"TYPE"b2}"bits"{?="DST_SEL_X"b3"DST_SEL_Y"b3"DST_SEL_Z"b3"DST_SEL_W"b3"FORMAT"b7"RESERVED1"b1"RESERVED2"b1"INDEX_STRIDE"b2"ADD_TID_ENABLE"b1"RESOURCE_LEVEL"b1"UNUSED1"b1"UNUSED2"b2"OOB_SELECT"b2"TYPE"b2}"gfx10_3"{?=""b26"LLC_NOALLOC"b2""b4}"u32All"I"i32All"i"f32All"f)}"u32All"[4I])"hwScratchBufferSrd"(GFX10_HwVertexBufRsrcDescRec=""{?="SQ_BUF_RSRC_WORD0"(SQ_BUF_RSRC_WORD0="bitfields"{?="BASE_ADDRESS_LOW"I}"bits"{?="BASE_ADDRESS_LOW"I}"u32All"I"i32All"i"f32All"f)"SQ_BUF_RSRC_WORD1"(SQ_BUF_RSRC_WORD1="bitfields"{?="BASE_ADDRESS_HIGH"b16"STRIDE"b14"CACHE_SWIZZLE"b1"SWIZZLE_ENABLE"b1}"bits"{?="BASE_ADDRESS_HIGH"b16"STRIDE"b14"CACHE_SWIZZLE"b1"SWIZZLE_ENABLE"b1}"u32All"I"i32All"i"f32All"f)"SQ_BUF_RSRC_WORD2"(SQ_BUF_RSRC_WORD2="bitfields"{?="NUM_RECORDS"I}"bits"{?="NUM_RECORDS"I}"u32All"I"i32All"i"f32All"f)"SQ_BUF_RSRC_WORD3"(SQ_BUF_RSRC_WORD3="bitfields"{?="DST_SEL_X"b3"DST_SEL_Y"b3"DST_SEL_Z"b3"DST_SEL_W"b3"FORMAT"b7"RESERVED1"b1"RESERVED2"b1"INDEX_STRIDE"b2"ADD_TID_ENABLE"b1"RESOURCE_LEVEL"b1"UNUSED1"b1"UNUSED2"b2"OOB_SELECT"b2"TYPE"b2}"bits"{?="DST_SEL_X"b3"DST_SEL_Y"b3"DST_SEL_Z"b3"DST_SEL_W"b3"FORMAT"b7"RESERVED1"b1"RESERVED2"b1"INDEX_STRIDE"b2"ADD_TID_ENABLE"b1"RESOURCE_LEVEL"b1"UNUSED1"b1"UNUSED2"b2"OOB_SELECT"b2"TYPE"b2}"gfx10_3"{?=""b26"LLC_NOALLOC"b2""b4}"u32All"I"i32All"i"f32All"f)}"u32All"[4I])"psoMemBuf"{AMDPPMemBlockRec=""(?="host"^{AMDPPMemObjRec}"hostHeader"^{AMDPPMemObjHeaderRec})"offset"I"dataSize"I"prev"^{AMDPPMemBlockRec}"next"^{AMDPPMemBlockRec}}"hwScratchBuffer"@"MTLIOAccelResource""hwGfxShaderBuffers"[3@"MTLIOAccelResource"]"fragmentFunction"@"<MTLFunction>""rsrcIndex"Q"ctxRegsId"I"cmdBufGpuAddr"Q"cmdBufDwords"I"shaderPrefetchState"[3{?="gpuAddr"Q"byteCount"I}]"constState"^{GFX10_RsrcMgrConstStateRec}"constUserDataRegs"[3{?="validMask"I"regs"[32I]}]"dirtyResources"[10I]"readTextures"[10I]"GE_CNTL"(GE_CNTL="bits"{?="PRIM_GRP_SIZE"b9"VERT_GRP_SIZE"b9"BREAK_WAVE_AT_EOI"b1"PACKET_TO_ONE_PA"b1""b12}"bitfields"{?="PRIM_GRP_SIZE"b9"VERT_GRP_SIZE"b9"BREAK_WAVE_AT_EOI"b1"PACKET_TO_ONE_PA"b1""b12}"u32All"I"i32All"i"f32All"f)"vgtReuseOffPrimTypes"C"partialCtxRegKey"{?=""(?="u16All"S""{?="DX_RASTERIZATION_KILL"b1"MSAA_ENABLE"b1"FORCE_DST_ALPHA_1"b1"unused"b13})}"passISAHashToMTLStats"B"isaMD5HashVS"[16C]"isaMD5HashPS"[16C]"isaMD5HashHS"[16C]"isaMD5HashLS"[16C]"ilFunctionNameVS"[32c]"ilFunctionNamePS"[32c]"traceData"^{AMD_MtlRgpPipeline}"vertexVariant"@"GFX10_GfxMtlFunctionVariant""fragmentVariant"@"GFX10_GfxMtlFunctionVariant""libs"{vector<GFXAAMD_MTLLibrary *, std::allocator<GFXAAMD_MTLLibrary *>>="__begin_"^@"__end_"^@"__end_cap_"{__compressed_pair<GFXAAMD_MTLLibrary **, std::allocator<GFXAAMD_MTLLibrary *>>="__value_"^@}}"psoAllocatedSize"Q"rasterizationEnabled"b1"hasFragmentShader"b1"msaaEnabled"b1"sampleRate"b3"numPsInputs"b8"colorIsFlat"b1"alphaToOneEnabled"b1"outputsPrimitiveID"b1"usesSampleCount"b1"usesSamplePos"b1"shaderWritesToRsrc"b1"useIndirectCmdBuffer"b1"usesTessStages"b1"ilTessPatchType"b1"tessCPIndexType"b2"primShaderActive"b1"primShaderDynamicCullEn"b1"maxVertexAmplificationCount"b2"vsUsesDrawLoop"b1"psUsesDrawLoop"b1"isRsrcIndexReserved"b1"usesRaytracing"b1"unused"b31"maxPipelineChildren"I} @ 152 (size 1336)
  property resourceIndex : TQ,?,R,N
  property gpuAddress : TQ,?,R,N
  property textureWriteRoundingMode : Tq,R
  property allocatedSize : TQ,R,N
  property shaderValidationState : Tq,R,N
  property uniqueIdentifier : TQ,R
  property vertexDebugInstrumentationData : T@"MTLDebugInstrumentationData",R,&,N
  property fragmentDebugInstrumentationData : T@"MTLDebugInstrumentationData",R,&,N
  property tileDebugInstrumentationData : T@"MTLDebugInstrumentationData",R,&,N
  property objectDebugInstrumentationData : T@"MTLDebugInstrumentationData",R,&,N
  property meshDebugInstrumentationData : T@"MTLDebugInstrumentationData",R,&,N
  property emulationObjectShaderPSO : T@"<MTLComputePipelineState>",&,N
  property emulationObjectPrefixSumPSO : T@"<MTLComputePipelineState>",R,&,N
  property emulationNoObjectPrefixSumPSO : T@"<MTLComputePipelineState>",R,&,N
  property emulationMeshShaderPSO : T@"<MTLComputePipelineState>",&,N
  property emulationMeshPrefixSum1PSO : T@"<MTLComputePipelineState>",R,&,N
  property emulationMeshPrefixSum2PSO : T@"<MTLComputePipelineState>",R,&,N
  property emulationMeshPrefixSum3PSO : T@"<MTLComputePipelineState>",R,&,N
  property emulationMeshSize : TQ,N
  property emulationMeshMaxVertexCount : TQ,N
  property emulationMeshMaxPrimitiveCount : TQ,N
  property emulationObjectShaderIntermediateBufferSlot : TQ,N
  property emulationMeshShaderIntermediateBufferSlot : TQ,N
  property emulationVertexShaderIntermediateBufferSlot : TQ,N
  property emulationPrimitiveTopology : TQ,N
  property emulationPayloadMemoryLength : TQ,N
  property usesMeshShaderEmulation : Tc,N
  property maxTotalThreadsPerObjectThreadgroup : TQ,R
  property maxTotalThreadsPerMeshThreadgroup : TQ,R
  property objectThreadExecutionWidth : TQ,R
  property meshThreadExecutionWidth : TQ,R
  property explicitVisibilityGroupID : TI,?,R,N
  property gpuHandle : TQ,R
  property label : T@"NSString",R
  property device : T@"<MTLDevice>",R
  property maxTotalThreadsPerThreadgroup : TQ,R
  property threadgroupSizeMatchesTileSize : Tc,R
  property imageblockSampleLength : TQ,R
  property supportIndirectCommandBuffers : Tc,R
  property maxTotalThreadgroupsPerMeshGrid : TQ,R
  property gpuResourceID : T{MTLResourceID=Q},R
  property shaderValidation : Tq,R,N
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (10):
    - dealloc  : v16@0:8  imp=0x7ffb08d303cb
    - .cxx_destruct  : v16@0:8  imp=0x7ffb08d30713
    - .cxx_construct  : @16@0:8  imp=0x7ffb08d3073e
    - uniqueIdentifier  : Q16@0:8  imp=0x7ffb08d303a1
    - allocatedSize  : Q16@0:8  imp=0x7ffb08d303b6
    - newFragmentShaderDebugInfo  : @16@0:8  imp=0x7ffb08d3037b
    - newVertexShaderDebugInfo  : @16@0:8  imp=0x7ffb08d3036a
    - pipelineBinaries  : @16@0:8  imp=0x7ffb08d306b2
    - resourceIndex  : Q16@0:8  imp=0x7ffb08d3038c
    - initWithDevice:pipelineStateDescriptor:vertexVariant:fragmentVariant:  : @48@0:8@16@24@32@40  imp=0x7ffb08d2dea0

## GFX10_MtlSampler : _MTLSamplerState

- address: 0x7ffb434b2328  ro: 0x7ffb41303938
- instance size: 64  ivar start: 48  flags: 0x10
  ivar m_members : {GFX10_SamplerMembersRec="hwSamplerConsts"(GFX10_HwTexImgSampDescRec=""{?="SQ_IMG_SAMP_WORD0"(SQ_IMG_SAMP_WORD0="bits"{?="CLAMP_X"b3"CLAMP_Y"b3"CLAMP_Z"b3"MAX_ANISO_RATIO"b3"DEPTH_COMPARE_FUNC"b3"FORCE_UNNORMALIZED"b1"ANISO_THRESHOLD"b3"MC_COORD_TRUNC"b1"FORCE_DEGAMMA"b1"ANISO_BIAS"b6"TRUNC_COORD"b1"DISABLE_CUBE_WRAP"b1"FILTER_MODE"b2"SKIP_DEGAMMA"b1}"bitfields"{?="CLAMP_X"b3"CLAMP_Y"b3"CLAMP_Z"b3"MAX_ANISO_RATIO"b3"DEPTH_COMPARE_FUNC"b3"FORCE_UNNORMALIZED"b1"ANISO_THRESHOLD"b3"MC_COORD_TRUNC"b1"FORCE_DEGAMMA"b1"ANISO_BIAS"b6"TRUNC_COORD"b1"DISABLE_CUBE_WRAP"b1"FILTER_MODE"b2"SKIP_DEGAMMA"b1}"u32All"I"i32All"i"f32All"f)"SQ_IMG_SAMP_WORD1"(SQ_IMG_SAMP_WORD1="bits"{?="MIN_LOD"b12"MAX_LOD"b12"PERF_MIP"b4"PERF_Z"b4}"bitfields"{?="MIN_LOD"b12"MAX_LOD"b12"PERF_MIP"b4"PERF_Z"b4}"u32All"I"i32All"i"f32All"f)"SQ_IMG_SAMP_WORD2"(SQ_IMG_SAMP_WORD2="LodBias"{?="LOD_BIAS"b14"LOD_BIAS_SEC"b6"XY_MAG_FILTER"b2"XY_MIN_FILTER"b2"Z_FILTER"b2"MIP_FILTER"b2"MIP_POINT_PRECLAMP"b1"ANISO_OVERRIDE"b1"BLEND_ZERO_PRT"b1"DERIV_ADJUST_EN"b1}"BorderColorPtrType"{?="BORDER_COLOR_PTR"b12"BORDER_COLOR_TYPE"b2"LOD_BIAS_SEC"b6"XY_MAG_FILTER"b2"XY_MIN_FILTER"b2"Z_FILTER"b2"MIP_FILTER"b2"MIP_POINT_PRECLAMP"b1"ANISO_OVERRIDE"b1"BLEND_ZERO_PRT"b1"DERIV_ADJUST_EN"b1}"gfx10_3"{?="LINKED_RESOURCE_U_SLOPE"b3"LINKED_RESOURCE_U_OFFSET"b3"LINKED_RESOURCE_V_SLOPE"b3"LINKED_RESOURCE_V_OFFSET"b3""b20}"u32All"I"i32All"i"f32All"f)"SQ_IMG_SAMP_WORD3"(SQ_IMG_SAMP_WORD3="DERIV_ADJUST_VALUES"I"BorderColorPtrType"{?="BORDER_COLOR_PTR"b12"RESERVED"b18"BORDER_COLOR_TYPE"b2}"gfx10_3"{?="LINKED_RESOURCE_U_SLOPE"b3"LINKED_RESOURCE_U_OFFSET"b3"LINKED_RESOURCE_V_SLOPE"b3"LINKED_RESOURCE_V_OFFSET"b3""b20}"u32All"I"i32All"i"f32All"f)}"u32All"[4I])} @ 48 (size 16)
  property uniqueIdentifier : TQ,R
  instance methods (3):
    - uniqueIdentifier  : Q16@0:8  imp=0x7ffb08c0bec0
    - resourceIndex  : Q16@0:8  imp=0x7ffb08c0bed4
    - initWithDevice:samplerDescriptor:  : @32@0:8@16@24  imp=0x7ffb08c0bb16

## GFX10_MtlTexture : GFXAAMD_MtlTexture

- address: 0x7ffb434b31d8  ro: 0x7ffb41311bc8
- instance size: 748  ivar start: 712  flags: 0x10
  ivar _gfx10 : {GFX10_TextureMembersRec="texImgRsrcDesc"(GFX10_HwTexImgRsrcDescRec=""{?="SQ_IMG_RSRC_WORD0"(SQ_IMG_RSRC_WORD0="bitfields"{?="BASE_ADDRESS_LOW"I}"bits"{?="BASE_ADDRESS_LOW"I}"u32All"I"i32All"i"f32All"f)"SQ_IMG_RSRC_WORD1"(SQ_IMG_RSRC_WORD1="bitfields"{?="BASE_ADDRESS_HIGH"b8"MIN_LOD"b12"FORMAT"b9"RESERVED"b1"WIDTH_LOW"b2}"bits"{?="BASE_ADDRESS_HIGH"b8"MIN_LOD"b12"FORMAT"b9"RESERVED"b1"WIDTH_LOW"b2}"u32All"I"i32All"i"f32All"f)"SQ_IMG_RSRC_WORD2"(SQ_IMG_RSRC_WORD2="bitfields"{?="WIDTH_HIGH"b14"HEIGHT"b16"RESERVED"b1"RESOURCE_LEVEL"b1}"bits"{?="WIDTH_HIGH"b14"HEIGHT"b16"RESERVED"b1"RESOURCE_LEVEL"b1}"u32All"I"i32All"i"f32All"f)"SQ_IMG_RSRC_WORD3"(SQ_IMG_RSRC_WORD3="bitfields"{?="DST_SEL_X"b3"DST_SEL_Y"b3"DST_SEL_Z"b3"DST_SEL_W"b3"BASE_LEVEL"b4"LAST_LEVEL"b4"SW_MODE"b5"BC_SWIZZLE"b3"TYPE"b4}"bits"{?="DST_SEL_X"b3"DST_SEL_Y"b3"DST_SEL_Z"b3"DST_SEL_W"b3"BASE_LEVEL"b4"LAST_LEVEL"b4"SW_MODE"b5"BC_SWIZZLE"b3"TYPE"b4}"gfx10_3"{?=""b25"LINKED_RESOURCE_TYPE"b3""b4}"u32All"I"i32All"i"f32All"f)"SQ_IMG_RSRC_WORD4"(SQ_IMG_RSRC_WORD4="bitfields"{?="DEPTH"b16"BASE_ARRAY"b16}"bits"{?="DEPTH"b16"BASE_ARRAY"b16}"gfx10_3"{?="PITCH"b16""b16}"u32All"I"i32All"i"f32All"f)"SQ_IMG_RSRC_WORD5"(SQ_IMG_RSRC_WORD5="bitfields"{?="ARRAY_PITCH"b4"MAX_MIP"b4"MIN_LOD_WARN"b12"PERF_MOD"b3"CORNER_SAMPLES"b1"UNUSED1"b1"LOD_HDW_CNT_EN"b1"PRT_DEFAULT"b1"UNUSED2"b4"BIG_PAGE"b1}"bits"{?="ARRAY_PITCH"b4"MAX_MIP"b4"MIN_LOD_WARN"b12"PERF_MOD"b3"CORNER_SAMPLES"b1"UNUSED1"b1"LOD_HDW_CNT_EN"b1"PRT_DEFAULT"b1"UNUSED2"b4"BIG_PAGE"b1}"gfx10_3"{?=""b8"DEPTH_SCALE"b4"HEIGHT_SCALE"b4"WIDTH_SCALE"b4""b4"LINKED_RESOURCE"b1""b7}"u32All"I"i32All"i"f32All"f)"SQ_IMG_RSRC_WORD6"(SQ_IMG_RSRC_WORD6="bitfields"{?="COUNTER_BANK_ID"b8"RESERVED1"b2"ITERATE_256"b1"RESERVED2"b4"MAX_UNCOMPRESSED_BLOCK_SIZE"b2"MAX_COMPRESSED_BLOCK_SIZE"b2"META_PIPE_ALIGNED"b1"WRITE_COMPRESS_ENABLE"b1"COMPRESSION_EN"b1"ALPHA_IS_ON_MSB"b1"COLOR_TRANSFORM"b1"META_DATA_ADDRESS_LOW"b8}"bits"{?="COUNTER_BANK_ID"b8"RESERVED1"b2"ITERATE_256"b1"RESERVED2"b4"MAX_UNCOMPRESSED_BLOCK_SIZE"b2"MAX_COMPRESSED_BLOCK_SIZE"b2"META_PIPE_ALIGNED"b1"WRITE_COMPRESS_ENABLE"b1"COMPRESSION_EN"b1"ALPHA_IS_ON_MSB"b1"COLOR_TRANSFORM"b1"META_DATA_ADDRESS_LOW"b8}"gfx10_3"{?=""b8"LLC_NOALLOC"b2""b22}"u32All"I"i32All"i"f32All"f)"SQ_IMG_RSRC_WORD7"(SQ_IMG_RSRC_WORD7="bitfields"{?="META_DATA_ADDRESS_HIGH"I}"bits"{?="META_DATA_ADDRESS_HIGH"I}"u32All"I"i32All"i"f32All"f)}"u32All"[8I])"mallNoAllocResource"b1"mallNoAllocShaderRead"b1"mallNoAllocRenderTarget"b1"mallNoAllocShaderWrite"b1"mallNoAllocDepthStencil"b1"reserved"b27} @ 712 (size 36)
  instance methods (1):
    - dealloc  : v16@0:8  imp=0x7ffb08d359e2

## GFXAAMDMtlCounterSampleBuffer : NSObject

- address: 0x7ffb434b2788  ro: 0x7ffb4130a7c0
- instance size: 56  ivar start: 8  flags: 0x10
  ivar _amd : {AMDMtlCounterSampleBufferMembersRec="counterSet"@"GFXAAMD_MtlCounterSet""buffer"@"MTLIOAccelResource"} @ 8 (size 16)
  ivar _device : @"<MTLDevice>" @ 24 (size 8)
  ivar _name : @"NSString" @ 32 (size 8)
  ivar _label : @"NSString" @ 40 (size 8)
  ivar _sampleCount : Q @ 48 (size 8)
  property device : T@"<MTLDevice>",R,V_device
  property label : T@"NSString",R,V_label
  property sampleCount : TQ,R,V_sampleCount
  property name : T@"NSString",R,V_name
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (7):
    - dealloc  : v16@0:8  imp=0x7ffb08c7d442
    - name  : @16@0:8  imp=0x7ffb08c7d582
    - device  : @16@0:8  imp=0x7ffb08c7d578
    - label  : @16@0:8  imp=0x7ffb08c7d58c
    - resolveCounterRange:  : @32@0:8{_NSRange=QQ}16  imp=0x7ffb08c7d48a
    - sampleCount  : Q16@0:8  imp=0x7ffb08c7d596
    - initInternalWithDevice:withDescriptor:  : @32@0:8@16@24  imp=0x7ffb08c7d374

## GFXAAMDMtlPerfStateAssertion : NSObject

- address: 0x7ffb434b20a8  ro: 0x7ffb41301510
- instance size: 40  ivar start: 8  flags: 0x10
  ivar _amd : {AMDMtlPerfStateAssertionMembersRec="currPerfState"q} @ 8 (size 8)
  ivar _wasPerformanceStateAssertionMaintained : c @ 16 (size 1)
  ivar _device : @"GFXAAMD_MtlDevice" @ 24 (size 8)
  ivar _requestedPerformanceState : q @ 32 (size 8)
  property wasPerformanceStateAssertionMaintained : Tc,N,V_wasPerformanceStateAssertionMaintained
  property device : T@"GFXAAMD_MtlDevice",R,V_device
  property requestedPerformanceState : Tq,R,V_requestedPerformanceState
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (6):
    - dealloc  : v16@0:8  imp=0x7ffb08bf4500
    - device  : @16@0:8  imp=0x7ffb08bf4672
    - requestedPerformanceState  : q16@0:8  imp=0x7ffb08bf4685
    - wasPerformanceStateAssertionMaintained  : c16@0:8  imp=0x7ffb08bf4601
    - initInternalWithDevice:withState:  : @32@0:8@16q24  imp=0x7ffb08bf44b0
    - setWasPerformanceStateAssertionMaintained:  : v20@0:8c16  imp=0x7ffb08bf467c

## GFXAAMD_MPSPlugin : NSObject

- address: 0x7ffb434b2f58  ro: 0x7ffb4130f0c8
- instance size: 224  ivar start: 8  flags: 0x10
  ivar m_members : {AMD_MPSPluginMembersRec="mtlDevice"@"<MTLDevice>""numTotalCUs"I"computePipelineState_MPS_Tex_To_MIOpen_Buf"@"_MTLComputePipelineState""computePipelineState_MIOpen_Buf_To_MPS_Tex"@"_MTLComputePipelineState""computePipelineState_FP16_MPS_Tex_To_MIOpen_Buf"@"_MTLComputePipelineState""computePipelineState_FP16_MIOpen_Buf_To_MPS_Tex"@"_MTLComputePipelineState""computePipelineState_GEMM_F32F32"@"_MTLComputePipelineState""computePipelineState_CNN_3x3_32x32"@"_MTLComputePipelineState""computePipelineState_Winograd"@"_MTLComputePipelineState""computePipelineState_Winograd_FP16"@"_MTLComputePipelineState""computePipelineState_MPS_Tex_To_MIOpen_Buf_Conv3x3"@"_MTLComputePipelineState""computePipelineState_MIOpen_Buf_To_MPS_Tex_Conv3x3"@"_MTLComputePipelineState""computePipelineState_MPS_FP16_Weights_To_MIOpen_Buf"@"_MTLComputePipelineState""computePipelineState_MPS_FP16_Weights_To_MIOpen_Buf_Conv3x3"@"_MTLComputePipelineState""computePipelineState_Translation_Data_NHWC_to_NCHW"@"_MTLComputePipelineState""computePipelineState_Translation_Data_NKHW_to_NHWK"@"_MTLComputePipelineState""computePipelineState_Translation_Weights_HWIO_to_OIHW"@"_MTLComputePipelineState""computePipelineState_gradient_translateNHWC_to_NCHW"@"_MTLComputePipelineState""computePipelineState_gradient_translateNKHW_to_NHWK"@"_MTLComputePipelineState""computePipelineState_gradient_translateHWIO_to_OIHW"@"_MTLComputePipelineState""computePipelineState_gradient_translateOIHW_to_HWIO"@"_MTLComputePipelineState""computePipelineState_Translation_Data_NHWC_to_NCHW_FP16"@"_MTLComputePipelineState""computePipelineState_Translation_Data_NKHW_to_NHWK_FP16"@"_MTLComputePipelineState""computePipelineState_Translation_Weights_HWIO_to_OIHW_FP16"@"_MTLComputePipelineState""computePipelineState_gradient_translateNHWC_to_NCHW_FP16"@"_MTLComputePipelineState""computePipelineState_gradient_translateNKHW_to_NHWK_FP16"@"_MTLComputePipelineState""computePipelineState_gradient_translateHWIO_to_OIHW_FP16"@"_MTLComputePipelineState"} @ 8 (size 216)
  instance methods (14):
    - dealloc  : v16@0:8  imp=0x7ffb08d0e333
    - initWithDevice:  : @24@0:8@16  imp=0x7ffb08d0e31a
    - checkCompressedKernelsInDictionary:  : v24@0:8@16  imp=0x7ffb08d0e79a
    - configureContractionProblem:isHalf:  : v28@0:8^v16c24  imp=0x7ffb08d0f6f2
    - createComputePipelineStateForKey:  : c24@0:8@16  imp=0x7ffb08d0e959
    - createComputePipelineStateFromTensile:  : v24@0:8^v16  imp=0x7ffb08d0ea2b
    - createTensileLibrary  : v16@0:8  imp=0x7ffb08d0ea94
    - dispatchTensileGEMMKernelsWithComputePipelineStatesDict:encoder:commandBuffer:A:B:C:dispatcher:  : v72@0:8@16@24@32@40@48@56^v64  imp=0x7ffb08d0eca1
    - getCachedComputePipelineStatesDict  : @16@0:8  imp=0x7ffb08d0eafd
    - getHardware  : {AMDGPU=^^?iiii{basic_string<char, std::char_traits<char>, std::allocator<char>>={__compressed_pair<std::basic_string<char>::__rep, std::allocator<char>>=(__rep={__short={?=b1b7}[0c][23c]}{__long={?=b1b63}Q*})}}}16@0:8  imp=0x7ffb08d0ebcf
    - getIsaHardwareString  : @16@0:8  imp=0x7ffb08d0eb66
    - getTensileSolutionWithProblem:  : {shared_ptr<Tensile::ContractionSolution>=^{ContractionSolution}^{__shared_weak_count}}1008@0:8{ContractionProblem=^^?{TensorDescriptor={vector<unsigned long, std::allocator<unsigned long>>=^Q^Q{__compressed_pair<unsigned long *, std::allocator<unsigned long>>=^Q}}{vector<unsigned long, std::allocator<unsigned long>>=^Q^Q{__compressed_pair<unsigned long *, std::allocator<unsigned long>>=^Q}}iQQQ}{TensorDescriptor={vector<unsigned long, std::allocator<unsigned long>>=^Q^Q{__compressed_pair<unsigned long *, std::allocator<unsigned long>>=^Q}}{vector<unsigned long, std::allocator<unsigned long>>=^Q^Q{__compressed_pair<unsigned long *, std::allocator<unsigned long>>=^Q}}iQQQ}{TensorDescriptor={vector<unsigned long, std::allocator<unsigned long>>=^Q^Q{__compressed_pair<unsigned long *, std::allocator<unsigned long>>=^Q}}{vector<unsigned long, std::allocator<unsigned long>>=^Q^Q{__compressed_pair<unsigned long *, std::allocator<unsigned long>>=^Q}}iQQQ}{TensorDescriptor={vector<unsigned long, std::allocator<unsigned long>>=^Q^Q{__compressed_pair<unsigned long *, std::allocator<unsigned long>>=^Q}}{vector<unsigned long, std::allocator<unsigned long>>=^Q^Q{__compressed_pair<unsigned long *, std::allocator<unsigned long>>=^Q}}iQQQ}{vector<Tensile::TensorOp, std::allocator<Tensile::TensorOp>>=^{TensorOp}^{TensorOp}{__compressed_pair<Tensile::TensorOp *, std::allocator<Tensile::TensorOp>>=^{TensorOp}}}{vector<Tensile::TensorOp, std::allocator<Tensile::TensorOp>>=^{TensorOp}^{TensorOp}{__compressed_pair<Tensile::TensorOp *, std::allocator<Tensile::TensorOp>>=^{TensorOp}}}{vector<Tensile::TensorOp, std::allocator<Tensile::TensorOp>>=^{TensorOp}^{TensorOp}{__compressed_pair<Tensile::TensorOp *, std::allocator<Tensile::TensorOp>>=^{TensorOp}}}{vector<Tensile::TensorOp, std::allocator<Tensile::TensorOp>>=^{TensorOp}^{TensorOp}{__compressed_pair<Tensile::TensorOp *, std::allocator<Tensile::TensorOp>>=^{TensorOp}}}{basic_string<char, std::char_traits<char>, std::allocator<char>>={__compressed_pair<std::basic_string<char>::__rep, std::allocator<char>>=(__rep={__short={?=b1b7}[0c][23c]}{__long={?=b1b63}Q*})}}{basic_string<char, std::char_traits<char>, std::allocator<char>>={__compressed_pair<std::basic_string<char>::__rep, std::allocator<char>>=(__rep={__short={?=b1b7}[0c][23c]}{__long={?=b1b63}Q*})}}{basic_string<char, std::char_traits<char>, std::allocator<char>>={__compressed_pair<std::basic_string<char>::__rep, std::allocator<char>>=(__rep={__short={?=b1b7}[0c][23c]}{__long={?=b1b63}Q*})}}{basic_string<char, std::char_traits<char>, std::allocator<char>>={__compressed_pair<std::basic_string<char>::__rep, std::allocator<char>>=(__rep={__short={?=b1b7}[0c][23c]}{__long={?=b1b63}Q*})}}{basic_string<char, std::char_traits<char>, std::allocator<char>>={__compressed_pair<std::basic_string<char>::__rep, std::allocator<char>>=(__rep={__short={?=b1b7}[0c][23c]}{__long={?=b1b63}Q*})}}{basic_string<char, std::char_traits<char>, std::allocator<char>>={__compressed_pair<std::basic_string<char>::__rep, std::allocator<char>>=(__rep={__short={?=b1b7}[0c][23c]}{__long={?=b1b63}Q*})}}BBBBBBBiiiiiii{vector<Tensile::ContractionProblem::FreeIndex, std::allocator<Tensile::ContractionProblem::FreeIndex>>=^{FreeIndex}^{FreeIndex}{__compressed_pair<Tensile::ContractionProblem::FreeIndex *, std::allocator<Tensile::ContractionProblem::FreeIndex>>=^{FreeIndex}}}{vector<Tensile::ContractionProblem::FreeIndex, std::allocator<Tensile::ContractionProblem::FreeIndex>>=^{FreeIndex}^{FreeIndex}{__compressed_pair<Tensile::ContractionProblem::FreeIndex *, std::allocator<Tensile::ContractionProblem::FreeIndex>>=^{FreeIndex}}}{vector<Tensile::ContractionProblem::FreeIndex, std::allocator<Tensile::ContractionProblem::FreeIndex>>=^{FreeIndex}^{FreeIndex}{__compressed_pair<Tensile::ContractionProblem::FreeIndex *, std::allocator<Tensile::ContractionProblem::FreeIndex>>=^{FreeIndex}}}{vector<Tensile::ContractionProblem::BatchIndex, std::allocator<Tensile::ContractionProblem::BatchIndex>>=^{BatchIndex}^{BatchIndex}{__compressed_pair<Tensile::ContractionProblem::BatchIndex *, std::allocator<Tensile::ContractionProblem::BatchIndex>>=^{BatchIndex}}}{vector<Tensile::ContractionProblem::BoundIndex, std::allocator<Tensile::ContractionProblem::BoundIndex>>=^{BoundIndex}^{BoundIndex}{__compressed_pair<Tensile::ContractionProblem::BoundIndex *, std::allocator<Tensile::ContractionProblem::BoundIndex>>=^{BoundIndex}}}{vector<Tensile::ContractionProblem::ZeroPad, std::allocator<Tensile::ContractionProblem::ZeroPad>>=^{ZeroPad}^{ZeroPad}{__compressed_pair<Tensile::ContractionProblem::ZeroPad *, std::allocator<Tensile::ContractionProblem::ZeroPad>>=^{ZeroPad}}}{vector<Tensile::ContractionProblem::ZeroPad, std::allocator<Tensile::ContractionProblem::ZeroPad>>=^{ZeroPad}^{ZeroPad}{__compressed_pair<Tensile::ContractionProblem::ZeroPad *, std::allocator<Tensile::ContractionProblem::ZeroPad>>=^{ZeroPad}}}{vector<unsigned long, std::allocator<unsigned long>>=^Q^Q{__compressed_pair<unsigned long *, std::allocator<unsigned long>>=^Q}}{vector<unsigned long, std::allocator<unsigned long>>=^Q^Q{__compressed_pair<unsigned long *, std::allocator<unsigned long>>=^Q}}{vector<unsigned long, std::allocator<unsigned long>>=^Q^Q{__compressed_pair<unsigned long *, std::allocator<unsigned long>>=^Q}}{vector<unsigned long, std::allocator<unsigned long>>=^Q^Q{__compressed_pair<unsigned long *, std::allocator<unsigned long>>=^Q}}{vector<unsigned long, std::allocator<unsigned long>>=^Q^Q{__compressed_pair<unsigned long *, std::allocator<unsigned long>>=^Q}}{vector<unsigned long, std::allocator<unsigned long>>=^Q^Q{__compressed_pair<unsigned long *, std::allocator<unsigned long>>=^Q}}{vector<unsigned long, std::allocator<unsigned long>>=^Q^Q{__compressed_pair<unsigned long *, std::allocator<unsigned long>>=^Q}}BdQQQQ}16  imp=0x7ffb08d0ec38
    - getWinogradFP16KernelName  : @16@0:8  imp=0x7ffb08d0e9c2
    - mpsPluginUsageLoggingOn  : c16@0:8  imp=0x7ffb08d0f6aa
  class methods (3):
    - decompressBytesWithMode:dstSize:dstData:srcSize:srcData:  : Q52@0:8i16Q20*28Q36r*44  imp=0x7ffb08d0e52e
    - decompressData:output:  : c32@0:8@16^v24  imp=0x7ffb08d0e6c2
    - extractInfoFromCodeObject:codeObjectInfo:  : c32@0:8@16^{AMD_HSACodeObjectInfoRec=IIIII^IIIIBBBBB}24  imp=0x7ffb08d0f293

## GFXAAMD_MPSPluginCNNInstance : MPSExternalCNNUnary

- address: 0x7ffb434b2ff8  ro: 0x7ffb4130f678
- instance size: 288  ivar start: 24  flags: 0x14
  ivar m_members : {AMD_MPSPluginCNNInstanceMembersRec="mpsPlugin"@"GFXAAMD_MPSPlugin""MPSCNNAttrs"{?="descriptor"@"MPSPluginCNNConvolutionDescriptor""convolutionData"{MPSPluginCNNConvolutionData="weightsDataType"I"weightsLayout"i"weightsQuantizationType"I"weights"^v"bias"^f"lookUpTable"^f"ranges"^"batchNormalizationParameters"^{MPSCNNBatchNormParamsForInference}}}"winogradCNNArgs"{Winograd_CNN_ArgsRec="N"I"C"I"H"I"W"I"K"I"n_groups"I""(?=""{?="flags"I"reserved"I}"flags64"Q)"data_addr"Q"filter_addr"Q"output_addr"Q"return_addr"Q"R"I"S"I"pad_h"I"pad_w"I"out_h"I"out_w"I"bias_addr"Q"relu_alpha"f"reserved2"I"Offsets"{Offsets="d_offset"Q"f_offset"Q"o_offset"Q"b_offset"Q}}"kernelDispatcher"{vector<Tensile::KernelInvocation, std::allocator<Tensile::KernelInvocation>>="__begin_"^{KernelInvocation}"__end_"^{KernelInvocation}"__end_cap_"{__compressed_pair<Tensile::KernelInvocation *, std::allocator<Tensile::KernelInvocation>>="__value_"^{KernelInvocation}}}"cnnWeights"@"<MTLBuffer>""cnnBiases"@"<MTLBuffer>""mtlDevice"@"<MTLDevice>""pluginUsage"I} @ 24 (size 264)
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (12):
    - dealloc  : v16@0:8  imp=0x7ffb08d0fb84
    - .cxx_destruct  : v16@0:8  imp=0x7ffb08d11b0b
    - .cxx_construct  : @16@0:8  imp=0x7ffb08d11b35
    - initWithDevice:  : @24@0:8@16  imp=0x7ffb08d0fb29
    - serializeData:  : v24@0:8r^{MPSCNNConvolutionData=II^v^f^f^^{MPSCNNBatchNormParamsForInference}ifff^fc}16  imp=0x7ffb08d11aa2
    - encodeBatchToCommandBuffer:computeCommandEncoder:options:pluginOptions:sourceTextures:sourceInfo:destinationTextures:destinationInfo:predicationBuffer:predicationOffset:  : Q96@0:8@16@24Q32Q40@48r^{?=QQ{?=qqq}{?=qqq}QQ}56@64r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}72@80Q88  imp=0x7ffb08d11537
    - convolutionHandlerWithEncoder_1x1:commandBuffer:srcTexture:dstTexture:srcBuffer:dstBuffer:destinationWeightsBufferFP32:srcWidth:srcHeight:srcArrayLength:dstWidth:dstHeight:dstArrayLength:  : v120@0:8@16@24@32@40@48@56@64Q72Q80Q88Q96Q104Q112  imp=0x7ffb08d10021
    - convolutionHandlerWithEncoder_3x3:commandBuffer:srcTexture:dstTexture:srcBuffer:dstBuffer:destinationWeightsBufferFP32:srcWidth:srcHeight:srcArrayLength:dstWidth:dstHeight:dstArrayLength:srcComponentCount:srcFeatureChannels:  : v136@0:8@16@24@32@40@48@56@64Q72Q80Q88Q96Q104Q112Q120Q128  imp=0x7ffb08d10ccf
    - postConvolutionHandlerWithEncoder:srcBuffer:dstBuffer:destinationWeightsBufferFP32:weightBufferRequiresConvert:  : v52@0:8@16^@24^@32^@40c48  imp=0x7ffb08d0ffd7
    - preConvolutionHandlerWithEncoder:srcBuffer:srcLength:dstBuffer:dstLength:destinationWeightsBufferFP32:weightsLength:weightBufferRequiresConvert:  : c76@0:8@16^@24Q32^@40Q48^@56Q64c72  imp=0x7ffb08d0fe7f
    - setCNNParametersWithDescriptor:dataSource:  : c32@0:8@16^{MPSPluginCNNConvolutionData=IiI^v^f^f^^{MPSCNNBatchNormParamsForInference}}24  imp=0x7ffb08d0fc2f
    - setMPSPlugin:usage:  : v28@0:8@16I24  imp=0x7ffb08d0fc17

## GFXAAMD_MPSPluginConvolutionBufferInstance : MPSExternalNDArrayBinary

- address: 0x7ffb434b3048  ro: 0x7ffb4130f7d0
- instance size: 352  ivar start: 24  flags: 0x14
  ivar m_members : {AMD_MPSPluginBufferInstanceMembersRec="args"{Winograd_CNN_ArgsRec="N"I"C"I"H"I"W"I"K"I"n_groups"I""(?=""{?="flags"I"reserved"I}"flags64"Q)"data_addr"Q"filter_addr"Q"output_addr"Q"return_addr"Q"R"I"S"I"pad_h"I"pad_w"I"out_h"I"out_w"I"bias_addr"Q"relu_alpha"f"reserved2"I"Offsets"{Offsets="d_offset"Q"f_offset"Q"o_offset"Q"b_offset"Q}}"gargs"{Winograd_CNN_ArgsRec="N"I"C"I"H"I"W"I"K"I"n_groups"I""(?=""{?="flags"I"reserved"I}"flags64"Q)"data_addr"Q"filter_addr"Q"output_addr"Q"return_addr"Q"R"I"S"I"pad_h"I"pad_w"I"out_h"I"out_w"I"bias_addr"Q"relu_alpha"f"reserved2"I"Offsets"{Offsets="d_offset"Q"f_offset"Q"o_offset"Q"b_offset"Q}}"dataType"I"weightType"I"dataFormat"I"weightFormat"I"kernelDispatcher"{vector<Tensile::KernelInvocation, std::allocator<Tensile::KernelInvocation>>="__begin_"^{KernelInvocation}"__end_"^{KernelInvocation}"__end_cap_"{__compressed_pair<Tensile::KernelInvocation *, std::allocator<Tensile::KernelInvocation>>="__value_"^{KernelInvocation}}}"mpsPlugin"@"GFXAAMD_MPSPlugin""pluginUsage"I"useSPIPath"B"TensorFlowDefaultDataWeightFormat1"B"TensorFlowDefaultDataWeightFormat2"B"PyTorchDefaultDataWeightFormat"B} @ 24 (size 328)
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (12):
    - dealloc  : v16@0:8  imp=0x7ffb08d11ba4
    - .cxx_destruct  : v16@0:8  imp=0x7ffb08d156b1
    - .cxx_construct  : @16@0:8  imp=0x7ffb08d156db
    - initWithDevice:  : @24@0:8@16  imp=0x7ffb08d11b5e
    - encodeToCommandBuffer:encoder:options:pluginOptions:primaryBuffer:primaryInfo:secondaryBuffer:secondaryInfo:destinationBuffer:destinationInfo:padding:predicationBuffer:predicationOffset:  : Q120@0:8@16@24Q32Q40@48r^{?=Q[4i][4i]I}56@64r^{?=Q[4i][4i]I}72@80r^{?=Q[4i][4i]I}88r^{?=QQQQQQ}96@104Q112  imp=0x7ffb08d15117
    - encodeToCommandBuffer:encoder:options:pluginOptions:primaryBuffer:primaryInfo:secondaryBuffer:secondaryInfo:destinationBuffer:destinationInfo:predicationBuffer:predicationOffset:  : Q112@0:8@16@24Q32Q40@48r^{?=Q[4i][4i]I}56@64r^{?=Q[4i][4i]I}72@80r^{?=Q[4i][4i]I}88@96Q104  imp=0x7ffb08d150d0
    - bufferBasedConvolutionHandlerWithEncoder_3x3:encoder:options:pluginOptions:primaryBuffer:intermediatePrimaryBufferForTranslations:primaryInfo:secondaryBuffer:intermediateSecondaryBufferForTranslations:secondaryInfo:destinationBuffer:intermediateDestinationBufferForTranslations:destinationInfo:predicationBuffer:predicationOffset:  : c136@0:8@16@24Q32Q40@48@56r^{?=Q[4i][4i]I}64@72@80r^{?=Q[4i][4i]I}88@96@104r^{?=Q[4i][4i]I}112@120Q128  imp=0x7ffb08d145f6
    - encodeLDSTranslatorToCommandBuffer:destination:encoder:computePipelineState:dim0:dim1:dim2:dim3:group_size:groups_x:groups_y:groups_z:destinationBarrier:  : c104@0:8@16@24@32@40I48I52I56I60{?=QQQ}64i88i92i96c100  imp=0x7ffb08d14492
    - encodeToCommandBuffer1x1:encoder:options:pluginOptions:primaryBuffer:primaryInfo:secondaryBuffer:secondaryInfo:destinationBuffer:destinationInfo:predicationBuffer:predicationOffset:  : c112@0:8@16@24Q32Q40@48r^{?=Q[4i][4i]I}56@64r^{?=Q[4i][4i]I}72@80r^{?=Q[4i][4i]I}88@96Q104  imp=0x7ffb08d1342a
    - encodeToCommandBuffer3x3:encoder:options:pluginOptions:primaryBuffer:primaryInfo:secondaryBuffer:secondaryInfo:destinationBuffer:destinationInfo:predicationBuffer:predicationOffset:  : c112@0:8@16@24Q32Q40@48r^{?=Q[4i][4i]I}56@64r^{?=Q[4i][4i]I}72@80r^{?=Q[4i][4i]I}88@96Q104  imp=0x7ffb08d14e70
    - encodeToCommandBufferFP:mpsPlugin:usage:  : v36@0:8@16@24I32  imp=0x7ffb08d11e6e
    - initializeNDArrayConvolution2DWithDescriptor:mpsPlugin:usage:  : B36@0:8@16@24I32  imp=0x7ffb08d11bd3

## GFXAAMD_MPSPluginGradientBufferInstance : MPSExternalNDArrayBinaryGradient

- address: 0x7ffb434b3098  ro: 0x7ffb4130f948
- instance size: 352  ivar start: 24  flags: 0x14
  ivar m_members : {AMD_MPSPluginBufferInstanceMembersRec="args"{Winograd_CNN_ArgsRec="N"I"C"I"H"I"W"I"K"I"n_groups"I""(?=""{?="flags"I"reserved"I}"flags64"Q)"data_addr"Q"filter_addr"Q"output_addr"Q"return_addr"Q"R"I"S"I"pad_h"I"pad_w"I"out_h"I"out_w"I"bias_addr"Q"relu_alpha"f"reserved2"I"Offsets"{Offsets="d_offset"Q"f_offset"Q"o_offset"Q"b_offset"Q}}"gargs"{Winograd_CNN_ArgsRec="N"I"C"I"H"I"W"I"K"I"n_groups"I""(?=""{?="flags"I"reserved"I}"flags64"Q)"data_addr"Q"filter_addr"Q"output_addr"Q"return_addr"Q"R"I"S"I"pad_h"I"pad_w"I"out_h"I"out_w"I"bias_addr"Q"relu_alpha"f"reserved2"I"Offsets"{Offsets="d_offset"Q"f_offset"Q"o_offset"Q"b_offset"Q}}"dataType"I"weightType"I"dataFormat"I"weightFormat"I"kernelDispatcher"{vector<Tensile::KernelInvocation, std::allocator<Tensile::KernelInvocation>>="__begin_"^{KernelInvocation}"__end_"^{KernelInvocation}"__end_cap_"{__compressed_pair<Tensile::KernelInvocation *, std::allocator<Tensile::KernelInvocation>>="__value_"^{KernelInvocation}}}"mpsPlugin"@"GFXAAMD_MPSPlugin""pluginUsage"I"useSPIPath"B"TensorFlowDefaultDataWeightFormat1"B"TensorFlowDefaultDataWeightFormat2"B"PyTorchDefaultDataWeightFormat"B} @ 24 (size 328)
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (24):
    - dealloc  : v16@0:8  imp=0x7ffb08d15743
    - .cxx_destruct  : v16@0:8  imp=0x7ffb08d19cce
    - .cxx_construct  : @16@0:8  imp=0x7ffb08d19cf8
    - initWithDevice:  : @24@0:8@16  imp=0x7ffb08d156fd
    - encodePrimaryGradientToCommandBuffer:encoder:options:pluginOptions:primaryBuffer:primaryInfo:secondaryBuffer:secondaryInfo:gradientBuffer:gradientInfo:destination:destinationInfo:accumulate:predicationBuffer:predicationOffset:  : Q132@0:8@16@24Q32Q40@48r^{?=Q[4i][4i]I}56@64r^{?=Q[4i][4i]I}72@80r^{?=Q[4i][4i]I}88@96r^{?=Q[4i][4i]I}104c112@116Q124  imp=0x7ffb08d17a7d
    - encodePrimaryGradientToCommandBuffer:encoder:options:pluginOptions:primaryBuffer:primaryInfo:secondaryBuffer:secondaryInfo:gradientBuffer:gradientInfo:destination:destinationInfo:padding:accumulate:predicationBuffer:predicationOffset:  : Q140@0:8@16@24Q32Q40@48r^{?=Q[4i][4i]I}56@64r^{?=Q[4i][4i]I}72@80r^{?=Q[4i][4i]I}88@96r^{?=Q[4i][4i]I}104r^{?=QQQQQQ}112c120@124Q132  imp=0x7ffb08d17acc
    - encodeSecondaryGradientToCommandBuffer:encoder:options:pluginOptions:primaryBuffer:primaryInfo:secondaryBuffer:secondaryInfo:gradientBuffer:gradientInfo:destination:destinationInfo:accumulate:predicationBuffer:predicationOffset:  : Q132@0:8@16@24Q32Q40@48r^{?=Q[4i][4i]I}56@64r^{?=Q[4i][4i]I}72@80r^{?=Q[4i][4i]I}88@96r^{?=Q[4i][4i]I}104c112@116Q124  imp=0x7ffb08d1980d
    - encodeSecondaryGradientToCommandBuffer:encoder:options:pluginOptions:primaryBuffer:primaryInfo:secondaryBuffer:secondaryInfo:gradientBuffer:gradientInfo:destination:destinationInfo:padding:accumulate:predicationBuffer:predicationOffset:  : Q140@0:8@16@24Q32Q40@48r^{?=Q[4i][4i]I}56@64r^{?=Q[4i][4i]I}72@80r^{?=Q[4i][4i]I}88@96r^{?=Q[4i][4i]I}104r^{?=QQQQQQ}112c120@124Q132  imp=0x7ffb08d1985c
    - encodeLDSTranslatorToCommandBuffer:destination:encoder:computePipelineState:dim0:dim1:dim2:dim3:group_size:groups_x:groups_y:groups_z:destinationBarrier:  : c104@0:8@16@24@32@40I48I52I56I60{?=QQQ}64i88i92i96c100  imp=0x7ffb08d1808c
    - encodePrimaryGradientToCommandBuffer1x1:encoder:options:pluginOptions:primaryBuffer:primaryInfo:secondaryBuffer:secondaryInfo:destinationBuffer:destinationInfo:predicationBuffer:predicationOffset:  : c112@0:8@16@24Q32Q40@48r^{?=Q[4i][4i]I}56@64r^{?=Q[4i][4i]I}72@80r^{?=Q[4i][4i]I}88@96Q104  imp=0x7ffb08d163b5
    - encodePrimaryGradientToCommandBuffer3x3:encoder:options:pluginOptions:primaryBuffer:primaryInfo:secondaryBuffer:secondaryInfo:destinationBuffer:destinationInfo:predicationBuffer:predicationOffset:  : c112@0:8@16@24Q32Q40@48r^{?=Q[4i][4i]I}56@64r^{?=Q[4i][4i]I}72@80r^{?=Q[4i][4i]I}88@96Q104  imp=0x7ffb08d17389
    - encodePrimaryGradientToCommandBuffer:encoder:options:pluginOptions:primary:primaryInfo:secondary:secondaryInfo:gradient:gradientInfo:destination:destinationInfo:accumulate:predicationBuffer:predicationOffset:  : Q132@0:8@16@24Q32Q40@48r^{?=Q[4i][4i]I}56@64r^{?=Q[4i][4i]I}72@80r^{?=Q[4i][4i]I}88@96r^{?=Q[4i][4i]I}104c112@116Q124  imp=0x7ffb08d17ade
    - encodePrimaryGradientToCommandBuffer:encoder:options:pluginOptions:primary:primaryInfo:secondary:secondaryInfo:gradient:gradientInfo:destination:destinationInfo:padding:accumulate:predicationBuffer:predicationOffset:  : Q140@0:8@16@24Q32Q40@48r^{?=Q[4i][4i]I}56@64r^{?=Q[4i][4i]I}72@80r^{?=Q[4i][4i]I}88@96r^{?=Q[4i][4i]I}104r^{?=QQQQQQ}112c120@124Q132  imp=0x7ffb08d17b2d
    - encodeSecondaryGradientToCommandBuffer:encoder:options:pluginOptions:primary:primaryInfo:secondary:secondaryInfo:gradient:gradientInfo:destination:destinationInfo:accumulate:predicationBuffer:predicationOffset:  : Q132@0:8@16@24Q32Q40@48r^{?=Q[4i][4i]I}56@64r^{?=Q[4i][4i]I}72@80r^{?=Q[4i][4i]I}88@96r^{?=Q[4i][4i]I}104c112@116Q124  imp=0x7ffb08d197be
    - encodeSecondaryGradientToCommandBuffer_filter_1x1_3x3:encoder:options:pluginOptions:primaryBuffer:primaryInfo:secondaryBuffer:secondaryInfo:destinationBuffer:destinationInfo:predicationBuffer:predicationOffset:  : c112@0:8@16@24Q32Q40@48r^{?=Q[4i][4i]I}56@64r^{?=Q[4i][4i]I}72@80r^{?=Q[4i][4i]I}88@96Q104  imp=0x7ffb08d1907a
    - encodeSecondaryGradientToCommandBuffer_filter_1x1_nchw_oihw:encoder:options:pluginOptions:primaryBuffer:primaryInfo:secondaryBuffer:secondaryInfo:destinationBuffer:destinationInfo:predicationBuffer:predicationOffset:  : c112@0:8@16@24Q32Q40@48r^{?=Q[4i][4i]I}56@64r^{?=Q[4i][4i]I}72@80r^{?=Q[4i][4i]I}88@96Q104  imp=0x7ffb08d181f0
    - encodeSecondaryGradientToCommandBuffer_filter_3x3_nchw_oihw:encoder:options:pluginOptions:primaryBuffer:primaryInfo:secondaryBuffer:secondaryInfo:destinationBuffer:destinationInfo:predicationBuffer:predicationOffset:  : c112@0:8@16@24Q32Q40@48r^{?=Q[4i][4i]I}56@64r^{?=Q[4i][4i]I}72@80r^{?=Q[4i][4i]I}88@96Q104  imp=0x7ffb08d188f4
    - encodeToCommandBufferBP:mpsPlugin:usage:  : v36@0:8@16@24I32  imp=0x7ffb08d15772
    - encodeTranslatorToCommandBuffer:destination:params:encoder:computePipelineState:dim0:dim1:dim2:dim3:destinationBarrier:  : c76@0:8@16@24@32@40@48I56I60I64I68c72  imp=0x7ffb08d16db6
    - getGradientComputePipelineState:  : @24@0:8@16  imp=0x7ffb08d16c4f
    - heuristicAllowsReplacement  : c16@0:8  imp=0x7ffb08d195cf
    - initializeNDArrayConvolution2DGradientWithDescriptor:mpsPlugin:usage:  : c36@0:8@16@24I32  imp=0x7ffb08d1636a
    - preEncodePrimaryGradientToCommandBuffer3x3:primaryInfo:secondaryBuffer:secondaryInfo:destinationBuffer:destinationInfo:translateNHWC_to_NCHW:translateNKHW_to_NHWK:translateHWIO_to_OIHW:container:computePipelineState_NHWC_to_NCHW:computePipelineState_NKHW_to_NHWK:computePipelineState_HWIO_to_OIHW:  : c108@0:8@16r^{?=Q[4i][4i]I}24@32r^{?=Q[4i][4i]I}40@48r^{?=Q[4i][4i]I}56c64c68c72^{WinogradContainer=@@@@@@@QQQ}76^@84^@92^@100  imp=0x7ffb08d16f39
    - preEncodeSecondaryGradientToCommandBuffer:primaryInfo:secondaryBuffer:secondaryInfo:destinationBuffer:destinationInfo:translateNHWC_to_NCHW:translateOIHW_to_HWIO:translateHWIO_to_OIHW:container:computePipelineState_NHWC_to_NCHW:computePipelineState_OIHW_to_HWIO:computePipelineState_HWIO_to_OIHW:  : c108@0:8@16r^{?=Q[4i][4i]I}24@32r^{?=Q[4i][4i]I}40@48r^{?=Q[4i][4i]I}56c64c68c72^{WinogradContainer=@@@@@@@QQQ}76^@84^@92^@100  imp=0x7ffb08d17d5f

## GFXAAMD_MPSPluginMatrixInstance : MPSExternalPluginBase

- address: 0x7ffb434b2fa8  ro: 0x7ffb4130f510
- instance size: 80  ivar start: 24  flags: 0x14
  ivar m_members : {AMD_MPSPluginMatrixInstanceMembersRec="mpsPlugin"@"GFXAAMD_MPSPlugin""MPSMatrixMulAttrs"{?="transposeLeft"c"transposeRight"c}"matrixDevice"@"<MTLDevice>""kernelDispatcher"{vector<Tensile::KernelInvocation, std::allocator<Tensile::KernelInvocation>>="__begin_"^{KernelInvocation}"__end_"^{KernelInvocation}"__end_cap_"{__compressed_pair<Tensile::KernelInvocation *, std::allocator<Tensile::KernelInvocation>>="__value_"^{KernelInvocation}}}"pluginUsage"I} @ 24 (size 56)
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (10):
    - dealloc  : v16@0:8  imp=0x7ffb08d0f76d
    - .cxx_destruct  : v16@0:8  imp=0x7ffb08d0fade
    - .cxx_construct  : @16@0:8  imp=0x7ffb08d0fb06
    - initWithDevice:  : @24@0:8@16  imp=0x7ffb08d0f73c
    - device  : @16@0:8  imp=0x7ffb08d0f71f
    - maxBatchSize  : Q16@0:8  imp=0x7ffb08d0f731
    - encodeToCommandBuffer:encoder:options:batchSize:resultRows:resultColumns:interiorColumns:alpha:beta:A:aInfo:B:bInfo:C:cInfo:predicationBuffer:predicationOffset:  : Q152@0:8@16@24Q32Q40Q48Q56Q64d72d80@88r^{?=QQQI}96@104r^{?=QQQI}112@120r^{?=QQQI}128@136Q144  imp=0x7ffb08d0f7e0
    - encodeToCommandBuffer:encoder:options:batchSize:resultRows:resultColumns:interiorColumns:alpha:beta:A:aInfo:B:bInfo:C:cInfo:predicationBuffer:predicationOffset:transA:transB:  : Q160@0:8@16@24Q32Q40Q48Q56Q64d72d80@88r^{?=QQQI}96@104r^{?=QQQI}112@120r^{?=QQQI}128@136Q144c152c156  imp=0x7ffb08d0f844
    - setMPSMatrixMulParametersWithTransposeLeft:transposeRight:  : v24@0:8c16c20  imp=0x7ffb08d0f7b6
    - setMPSPlugin:usage:  : v28@0:8@16I24  imp=0x7ffb08d0f7cb

## GFXAAMD_MTLLibrary : NSObject

- address: 0x7ffb434b2b48  ro: 0x7ffb4130c320
- instance size: 208  ivar start: 8  flags: 0x14
  ivar _amd : {AmdMtlLibraryMembersRec="gpuMem"{AMDPPMemBlockRec=""(?="host"^{AMDPPMemObjRec}"hostHeader"^{AMDPPMemObjHeaderRec})"offset"I"dataSize"I"prev"^{AMDPPMemBlockRec}"next"^{AMDPPMemBlockRec}}"reloc"{vector<AMDMTLRelocationEntry, std::allocator<AMDMTLRelocationEntry>>="__begin_"^{AMDMTLRelocationEntry}"__end_"^{AMDMTLRelocationEntry}"__end_cap_"{__compressed_pair<AMDMTLRelocationEntry *, std::allocator<AMDMTLRelocationEntry>>="__value_"^{AMDMTLRelocationEntry}}}"syms"{vector<AMDMTLSymbolEntry, std::allocator<AMDMTLSymbolEntry>>="__begin_"^{AMDMTLSymbolEntry}"__end_"^{AMDMTLSymbolEntry}"__end_cap_"{__compressed_pair<AMDMTLSymbolEntry *, std::allocator<AMDMTLSymbolEntry>>="__value_"^{AMDMTLSymbolEntry}}}"strings"{vector<char, std::allocator<char>>="__begin_"*"__end_"*"__end_cap_"{__compressed_pair<char *, std::allocator<char>>="__value_"*}}"maxComputeVGPRs"S"maxComputeSGPRs"S"scratchSizeOfEntryFunc"I"maxScratchSizeOfLibFuncs"I"lastUsedTexture"C"lastUsedSampler"C"lastUsedBuffer"C"lastUsedBufferStride"C"lastUsedLDS"C"staticThreadgroupMemoryLength"I"maxThreadPerGroup"I"hasEntryFunc"C"OSVersion"[3C]"maxStackCallDepth"I"usesRaytracing"B"resourceDirtyMask"{?="textureUsage"[4Q]"dirtyBuffers"[1I]"LDSUsgBitMask"[1I]}"packedBinary"@"NSObject<OS_dispatch_data>""traceData"^{AMD_MtlRgpShaderLibrary}} @ 8 (size 200)
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ffb08ca4b9d
    - .cxx_destruct  : v16@0:8  imp=0x7ffb08ca567a
    - .cxx_construct  : @16@0:8  imp=0x7ffb08ca56c6
    - initWithPackedBinary:  : @24@0:8@16  imp=0x7ffb08ca4b44

## GFXAAMD_MotionEstimationPipeline : NSObject

- address: 0x7ffb434b23c8  ro: 0x7ffb41303e70
- instance size: 24  ivar start: 8  flags: 0x10
  ivar _textureWidth : Q @ 8 (size 8)
  ivar _textureHeight : Q @ 16 (size 8)
  property textureWidth : TQ,R,N,V_textureWidth
  property textureHeight : TQ,R,N,V_textureHeight
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (3):
    - textureHeight  : Q16@0:8  imp=0x7ffb08c0cf80
    - textureWidth  : Q16@0:8  imp=0x7ffb08c0cf76
    - initWithDescriptor:  : @24@0:8@16  imp=0x7ffb08c0cf06

## GFXAAMD_MtlBlitCmdEncoder : MTLIOAccelBlitCommandEncoder

- address: 0x7ffb434b2dc8  ro: 0x7ffb4130e0e8
- instance size: 424  ivar start: 120  flags: 0x14
  ivar m_members : {AMD_BlitCmdEncoderMembersRec="cmdBuffer"@"GFXAAMD_MtlCmdBuffer""ubmInterface"^{AMD_UBMInterfaceRec}"pHwCmdBufInfo"^{AMD_HwCmdBufInfoRec}"knownExpandedVec"^{AMDBitVectorRec}"deviceBaseMembers"^{AMD_DeviceMembersRec}"scratchBuffer"@"MTLIOAccelResource""tmpRsrcVec"{vector<MTLIOAccelResource *, std::allocator<MTLIOAccelResource *>>="__begin_"^@"__end_"^@"__end_cap_"{__compressed_pair<MTLIOAccelResource **, std::allocator<MTLIOAccelResource *>>="__value_"^@}}"currentResources"[10{AMD_ResourceBindInfoRec="rsrc"@"MTLIOAccelResource""index"I"usageFlags"I}]"statsMgr"^{GFXAAMD_MtlStatistics}"inSegment"b1"untrackedRsrcUsed"b1"currentChannel"b3"usedChannelsMask"b8"counterSampling"b3"reserved"b16"vectorMap"{vector<std::pair<MTLIOAccelResource *, unsigned char>, std::allocator<std::pair<MTLIOAccelResource *, unsigned char>>>="__begin_"^v"__end_"^v"__end_cap_"{__compressed_pair<std::pair<MTLIOAccelResource *, unsigned char> *, std::allocator<std::pair<MTLIOAccelResource *, unsigned char>>>="__value_"^v}}"apiLayerData"^v"rgpEventType"Q"cmdBufGlblTraceObjID"Q"amdMtlDeviceRef"^{__IOAccelDevice}} @ 120 (size 304)
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (23):
    - .cxx_destruct  : v16@0:8  imp=0x7ffb08cd2b01
    - .cxx_construct  : @16@0:8  imp=0x7ffb08cd2b49
    - synchronizeTexture:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ffb08cc49e5
    - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v120@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96  imp=0x7ffb08ccea3f
    - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:options:  : v128@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96Q120  imp=0x7ffb08ccfad7
    - copyFromBuffer:sourceOffset:toBuffer:destinationOffset:size:  : v56@0:8@16Q24@32Q40Q48  imp=0x7ffb08ccea22
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:  : v120@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112  imp=0x7ffb08cc69e8
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:options:  : v128@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112Q120  imp=0x7ffb08cc9003
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v136@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112  imp=0x7ffb08cc4bb2
    - copyFromTexture:sourceSlice:sourceLevel:toTexture:destinationSlice:destinationLevel:sliceCount:levelCount:  : v80@0:8@16Q24Q32@40Q48Q56Q64Q72  imp=0x7ffb08ccc31d
    - copyIndirectCommandBuffer:sourceRange:destination:destinationIndex:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ffb08cd1636
    - endEncoding  : v16@0:8  imp=0x7ffb08cd28c5
    - fillBuffer:range:value:  : v44@0:8@16{_NSRange=QQ}24C40  imp=0x7ffb08cd1e3b
    - generateMipmapsForTexture:  : v24@0:8@16  imp=0x7ffb08cd217c
    - resetCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb08cd1a93
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb08cd25b0
    - synchronizeResource:  : v24@0:8@16  imp=0x7ffb08cc4939
    - updateFence:  : v24@0:8@16  imp=0x7ffb08cd1349
    - waitForFence:  : v24@0:8@16  imp=0x7ffb08cd14f8
    - initWithCommandBuffer:  : @24@0:8@16  imp=0x7ffb08cd264f
    - dirtyTsQueryBuffer  : v16@0:8  imp=0x7ffb08cd2a95
    - getTimestampAtOffset:  : v24@0:8Q16  imp=0x7ffb08cd2a69
    - amdMtl_HWL_CopyWithDirection:sourceOffset:destinationResource:destinationOffset:copySize:direction:  : v60@0:8@16Q24@32Q40Q48B56  imp=0x7ffb08ccb9d1

## GFXAAMD_MtlBuffer : MTLIOAccelBuffer

- address: 0x7ffb434b2be8  ro: 0x7ffb4130cf98
- instance size: 392  ivar start: 376  flags: 0x10
  ivar m_members : {AMD_BufferMembersRec="device"@"GFXAAMD_MtlDevice""apiLayerData"^v} @ 376 (size 16)
  property length : TQ,R
  property remoteStorageBuffer : T@"<MTLBuffer>",R
  property gpuAddress : TQ,R
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property cpuCacheMode : TQ,R
  property storageMode : TQ,R
  property hazardTrackingMode : TQ,R
  property resourceOptions : TQ,R
  property heap : T@"<MTLHeap>",R
  property heapOffset : TQ,R
  property allocatedSize : TQ,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (10):
    - didModifyRange:  : v32@0:8{_NSRange=QQ}16  imp=0x7ffb08cadeaf
    - newRemoteBufferViewForDevice:  : @24@0:8@16  imp=0x7ffb08caddfd
    - newTextureWithDescriptor:offset:bytesPerRow:  : @40@0:8@16Q24Q32  imp=0x7ffb08cadd7d
    - newTiledTextureWithDescriptor:offset:bytesPerRow:  : @40@0:8@16Q24Q32  imp=0x7ffb08caddbd
    - initWithDevice:pointer:length:options:sysMemSize:vidMemSize:gpuAddress:args:argsSize:deallocator:  : @92@0:8@16^v24Q32Q40Q48Q56Q64^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}72I80@?84  imp=0x7ffb08cadf56
    - initWithMasterBuffer:heapIndex:bufferIndex:bufferOffset:length:  : @48@0:8@16s24s28Q32Q40  imp=0x7ffb08cadfe5
    - initInternalWithDevice:pointer:length:options:deallocator:  : @56@0:8@16^v24Q32Q40@?48  imp=0x7ffb08cadb75
    - initInternalWithDevice:pointer:length:options:deallocator:pinnedGPUAddress:  : @64@0:8@16^v24Q32Q40@?48Q56  imp=0x7ffb08cadb91
    - initWithDevice:iosurface:  : @32@0:8@16^{__IOSurface=}24  imp=0x7ffb08cadcec
    - initWithSharedDevice:remoteStorageBuffer:  : @32@0:8@16@24  imp=0x7ffb08cadede

## GFXAAMD_MtlCmdBuffer : MTLIOAccelCommandBuffer

- address: 0x7ffb434b2918  ro: 0x7ffb4130bcc8
- instance size: 1648  ivar start: 736  flags: 0x14
  ivar m_members : {CmdBufferMembersRec="hwCmdBufInfo"{AMD_HwCmdBufInfoRec="storage"^{MTLIOAccelCommandBufferStorage}"cmdRsrcInfo"^{MTLIOAccelCommandBufferResourceInfo}"rsrcList"^{IOAccelResourceList}"apiRsrcList"@"MTLResourceList""internalRsrcList"@"MTLResourceList""preSplitSegmentCallback"^?"postSplitSegmentCallback"^?"callbackHandle"^v"segmentStartHwPtr"^I"currRsrc"^{AMD_ResourceBindInfoRec}"minHwCmdBufDwords"I"reservedDwords"I"numCurrRsrc"I"indirectRsrc"{vector<AMD_ResourceBindInfoRec, std::allocator<AMD_ResourceBindInfoRec>>="__begin_"^{AMD_ResourceBindInfoRec}"__end_"^{AMD_ResourceBindInfoRec}"__end_cap_"{__compressed_pair<AMD_ResourceBindInfoRec *, std::allocator<AMD_ResourceBindInfoRec>>="__value_"^{AMD_ResourceBindInfoRec}}}"basicBlocks"{vector<AMDMtlCmdBufBasicBlock, std::allocator<AMDMtlCmdBufBasicBlock>>="__begin_"^{AMDMtlCmdBufBasicBlock}"__end_"^{AMDMtlCmdBufBasicBlock}"__end_cap_"{__compressed_pair<AMDMtlCmdBufBasicBlock *, std::allocator<AMDMtlCmdBufBasicBlock>>="__value_"^{AMDMtlCmdBufBasicBlock}}}"cfgNodes"{vector<AMDMtlCmdBufCfgNode, std::allocator<AMDMtlCmdBufCfgNode>>="__begin_"^{AMDMtlCmdBufCfgNode}"__end_"^{AMDMtlCmdBufCfgNode}"__end_cap_"{__compressed_pair<AMDMtlCmdBufCfgNode *, std::allocator<AMDMtlCmdBufCfgNode>>="__value_"^{AMDMtlCmdBufCfgNode}}}"condBranchDwords"I"indirectRsrcSize"I"submitChannel"i"lastRsrcListFull"B"cmdBuffer"@"GFXAAMD_MtlCmdBuffer""currPeerIndex"I"isPeerLocked"B"enableWriteForXgmi"B"tempBufCmdBufRsrcIndex"C"flags"{?="needCachedRsrc"b1"unused"b31}"totalRsrcGroupCount"I"rsrcGroupsRemoved"I"ubmNumCmdDwordsPre"I"ubmNumCmdDwordsPost"I"ubmCmdDwordsPre"[32I]"ubmCmdDwordsPost"[32I]"tempBuf"@"MTLIOAccelResource""isErrorCbj"B}"mtlEncoder"@"<MTLCommandEncoder>""statsMgr"^{GFXAAMD_MtlStatistics}"knownExpandedVec"^{AMDBitVectorRec}"renderedToVec"^{AMDBitVectorRec}"readFromVec"^{AMDBitVectorRec}"timestampQueryBuffer"@"MTLIOAccelResource""apiLayerData"^v"cmdBufIndex"I"encoderIndex"I"cmdCount"I"lastEncoderClass"#"pThreadTrace"^{AMD_MtlThreadTrace}"pSpmTrace"^{AMD_MtlSPMTrace}"encoderUpdateFence"{vector<unsigned int, std::allocator<unsigned int>>="__begin_"^I"__end_"^I"__end_cap_"{__compressed_pair<unsigned int *, std::allocator<unsigned int>>="__value_"^I}}"fenceChannelBitmap"I"encoderWaitFence"{vector<unsigned int, std::allocator<unsigned int>>="__begin_"^I"__end_"^I"__end_cap_"{__compressed_pair<unsigned int *, std::allocator<unsigned int>>="__value_"^I}}"segmentOffsets"[9I]"prevComputeSegmentOffset"I"parentCmdBuffer"@"GFXAAMD_MtlCmdBuffer""finalizeRsrcList"{vector<const GFXAAMD_MtlTexture *, std::allocator<const GFXAAMD_MtlTexture *>>="__begin_"^@"__end_"^@"__end_cap_"{__compressed_pair<const GFXAAMD_MtlTexture **, std::allocator<const GFXAAMD_MtlTexture *>>="__value_"^@}}"fenceIdToEncoderId"{map<unsigned int, unsigned int, std::less<unsigned int>, std::allocator<std::pair<const unsigned int, unsigned int>>>="__tree_"{__tree<std::__value_type<unsigned int, unsigned int>, std::__map_value_compare<unsigned int, std::__value_type<unsigned int, unsigned int>, std::less<unsigned int>>, std::allocator<std::__value_type<unsigned int, unsigned int>>>="__begin_node_"^v"__pair1_"{__compressed_pair<std::__tree_end_node<std::__tree_node_base<void *> *>, std::allocator<std::__tree_node<std::__value_type<unsigned int, unsigned int>, void *>>>="__value_"{__tree_end_node<std::__tree_node_base<void *> *>="__left_"^v}}"__pair3_"{__compressed_pair<unsigned long, std::__map_value_compare<unsigned int, std::__value_type<unsigned int, unsigned int>, std::less<unsigned int>>>="__value_"Q}}}"eventHashToEncoderId"{map<unsigned long long, unsigned int, std::less<unsigned long long>, std::allocator<std::pair<const unsigned long long, unsigned int>>>="__tree_"{__tree<std::__value_type<unsigned long long, unsigned int>, std::__map_value_compare<unsigned long long, std::__value_type<unsigned long long, unsigned int>, std::less<unsigned long long>>, std::allocator<std::__value_type<unsigned long long, unsigned int>>>="__begin_node_"^v"__pair1_"{__compressed_pair<std::__tree_end_node<std::__tree_node_base<void *> *>, std::allocator<std::__tree_node<std::__value_type<unsigned long long, unsigned int>, void *>>>="__value_"{__tree_end_node<std::__tree_node_base<void *> *>="__left_"^v}}"__pair3_"{__compressed_pair<unsigned long, std::__map_value_compare<unsigned long long, std::__value_type<unsigned long long, unsigned int>, std::less<unsigned long long>>>="__value_"Q}}}"waitEvent"{vector<unsigned long long, std::allocator<unsigned long long>>="__begin_"^Q"__end_"^Q"__end_cap_"{__compressed_pair<unsigned long long *, std::allocator<unsigned long long>>="__value_"^Q}}"encoderIdGpuAddr"Q"currEncoderCount"I"currISAILHashTokensToSend"I"flushSkipPtrs"[2^I]"waitRegSkipPtr"^I"noopDword"I"lock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}"lastRateMap"@"<MTLRasterizationRateMap>""globalRsrcListOffsets"{vector<unsigned long long, std::allocator<unsigned long long>>="__begin_"^Q"__end_"^Q"__end_cap_"{__compressed_pair<unsigned long long *, std::allocator<unsigned long long>>="__value_"^Q}}"rsrcIndirectTableGpuAddr"Q"rsrcIndirectTableCpuPtr"^v"rsrcIndirectTableRsrc"@"MTLIOAccelResource""depthTexture"@"<MTLTexture>""depthFastClearValue"f"preSurfSyncRequired"b1"postSurfSyncRequired"b1"presentEncoded"b1"signalEvent"b1"depthFastCleared"b1"rtDebug"b1"computeOnGfxChannel"b1"reserved"b25} @ 736 (size 912)
  property listIndex : TQ,?,R,N,GgetListIndex
  property profilingEnabled : Tc,GisProfilingEnabled
  property profilingResults : T@"NSDictionary",R
  property userDictionary : T@"NSMutableDictionary",R,N
  property kernelStartTime : Td,?,R
  property kernelEndTime : Td,?,R
  property GPUStartTime : Td,?,R
  property GPUEndTime : Td,?,R
  property globalTraceObjectID : TQ,?,R
  property privateData : T@"<MTLBuffer>",?
  property privateDataOffset : TQ,?
  property privateLoggingBuffer : T@"<MTLBuffer>",?
  property sharedIndirectionTable : Tc,N
  property deadlineProfile : T@"<MTLDeadlineProfile>",R,&
  property device : T@"<MTLDevice>",R
  property commandQueue : T@"<MTLCommandQueue>",R
  property retainedReferences : Tc,R
  property errorOptions : TQ,R
  property label : T@"NSString",C
  property logs : T@"<MTLLogContainer>",R
  property status : TQ,R
  property error : T@"NSError",R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (25):
    - dealloc  : v16@0:8  imp=0x7ffb08c9a830
    - .cxx_destruct  : v16@0:8  imp=0x7ffb08c9b327
    - .cxx_construct  : @16@0:8  imp=0x7ffb08c9b338
    - blitCommandEncoder  : @16@0:8  imp=0x7ffb08c9a33f
    - commit  : v16@0:8  imp=0x7ffb08c9a629
    - computeCommandEncoder  : @16@0:8  imp=0x7ffb08c9a37d
    - parallelRenderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb08c9a385
    - presentDrawable:  : v24@0:8@16  imp=0x7ffb08c9a98b
    - presentDrawable:atTime:  : v32@0:8@16d24  imp=0x7ffb08c9a9f1
    - renderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb08c9a375
    - resourceStateCommandEncoder  : @16@0:8  imp=0x7ffb08c9a38d
    - setLabel:  : v24@0:8@16  imp=0x7ffb08c9a295
    - videoCommandEncoder  : @16@0:8  imp=0x7ffb08c9aa61
    - initWithQueue:retainedReferences:  : @28@0:8@16c24  imp=0x7ffb08c9a395
    - initWithQueue:retainedReferences:synchronousDebugMode:  : @32@0:8@16c24c28  imp=0x7ffb08c9a3c4
    - postProcessSamples:toUserDst:numSamples:  : v40@0:8^{MTLStatSampleRec=^vQ[0Q]}16^Q24Q32  imp=0x7ffb08c9a603
    - setCurrentCommandEncoder:  : v24@0:8@16  imp=0x7ffb08c9a2c4
    - setQueryBuffer:  : v24@0:8@16  imp=0x7ffb08c9aa97
    - resetSPMSample:  : v24@0:8@16  imp=0x7ffb08c9abf9
    - amdMtl_HWL_AllocateTopOfPipeWait  : v16@0:8  imp=0x7ffb08c9ae1a
    - amdMtl_HWL_WriteBottomOfPipeFlush  : v16@0:8  imp=0x7ffb08c9ae26
    - amdMtl_HWL_WriteTopOfPipeWait  : v16@0:8  imp=0x7ffb08c9ae20
    - pageOffSPMSample  : v16@0:8  imp=0x7ffb08c9abf3
    - startSPMSample  : B16@0:8  imp=0x7ffb08c9aaac
    - stopSPMSample  : B16@0:8  imp=0x7ffb08c9acd3

## GFXAAMD_MtlCmdQueue : MTLIOAccelCommandQueue

- address: 0x7ffb434b2648  ro: 0x7ffb41309a50
- instance size: 736  ivar start: 712  flags: 0x10
  ivar m_members : {AMD_CmdQueueMembersRec="statsMgr"^{GFXAAMD_MtlStatistics}"requestedCounters"@"NSArray""apiLayerData"^v} @ 712 (size 24)
  property backgroundTrackingPID : Ti
  property maxCommandBufferCount : TQ,R
  property qosLevel : TQ,R
  property commitQueue : T@"NSObject<OS_dispatch_queue>",R
  property commitSynchronously : Tc,R
  property completionQueue : T@"NSObject<OS_dispatch_queue>",R
  property disableCrossQueueHazardTracking : Tc,R
  property skipRender : Tc
  property executionEnabled : Tc
  property isOpenGLQueue : Tc,R
  property commitsWithQoS : Tc,R
  property profilingEnabled : Tc,GisProfilingEnabled
  property StatEnabled : Tc,?,N,GisStatEnabled
  property StatOptions : TQ,?,N,GgetStatOptions
  property StatLocations : TQ,?,N,GgetStatLocations
  property numRequestedCounters : TQ,?,N,GnumRequestedCounters
  property numInternalSampleCounters : TQ,?,N,GnumInternalSampleCounters
  property counterInfo : T@"NSMutableDictionary",?,&,GcounterInfo
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (9):
    - dealloc  : v16@0:8  imp=0x7ffb08c23737
    - availableCounters  : @16@0:8  imp=0x7ffb08c237cd
    - commandBuffer  : @16@0:8  imp=0x7ffb08c23697
    - commandBufferWithUnretainedReferences  : @16@0:8  imp=0x7ffb08c236d2
    - getRequestedCounters  : @16@0:8  imp=0x7ffb08c238f0
    - insertDebugCaptureBoundary  : v16@0:8  imp=0x7ffb08c2370a
    - requestCounters:  : i24@0:8@16  imp=0x7ffb08c23837
    - subdivideCounterList:  : @24@0:8@16  imp=0x7ffb08c23902
    - submitCommandBuffers:count:  : v32@0:8r^@16Q24  imp=0x7ffb08c2379e

## GFXAAMD_MtlComputePipelineState : _MTLComputePipelineState

- address: 0x7ffb434b30e8  ro: 0x7ffb41310900
- instance size: 264  ivar start: 64  flags: 0x10
  ivar m_members : {AMD_ComputePipelineStateMembersRec="scratchBuffer"@"MTLIOAccelResource""psoMemBuf"{AMDPPMemBlockRec=""(?="host"^{AMDPPMemObjRec}"hostHeader"^{AMDPPMemObjHeaderRec})"offset"I"dataSize"I"prev"^{AMDPPMemBlockRec}"next"^{AMDPPMemBlockRec}}"psoCmds"[32I]"shaderSource"i"rsrcIndex"Q"traceData"^{AMD_MtlRgpPipeline}"isRsrcIndexReserved"b1"reserved"b31"icbCapable"c} @ 64 (size 200)
  property textureWriteRoundingMode : Tq,R
  property staticThreadgroupMemoryLength : TQ,R
  property resourceIndex : TQ,?,R,N
  property gpuAddress : TQ,?,R,N
  property allocatedSize : TQ,R,N
  property uniqueIdentifier : TQ,R
  property debugInstrumentationData : T@"MTLDebugInstrumentationData",R,&,N
  property gpuHandle : TQ,R
  property shaderValidationState : Tq,R,N
  property label : T@"NSString",R
  property device : T@"<MTLDevice>",R
  property maxTotalThreadsPerThreadgroup : TQ,R
  property threadExecutionWidth : TQ,R
  property supportIndirectCommandBuffers : Tc,R
  property gpuResourceID : T{MTLResourceID=Q},R
  property shaderValidation : Tq,R,N
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (8):
    - dealloc  : v16@0:8  imp=0x7ffb08d2d619
    - functionHandleWithFunction:  : @24@0:8@16  imp=0x7ffb08d2d41c
    - imageblockMemoryLengthForDimensions:  : Q40@0:8{?=QQQ}16  imp=0x7ffb08d2d424
    - newComputePipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ffb08d2d42c
    - newIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb08d2d434
    - newVisibleFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb08d2d3cb
    - pipelineBinaries  : @16@0:8  imp=0x7ffb08d2d69d
    - initWithDevice:pipelineDescriptor:shaderSource:  : @36@0:8@16@24i32  imp=0x7ffb08d2d2d0
  class methods (4):
    - dumpParameters:  : v24@0:8^{?=QIIIIIIIIIIIIIII}16  imp=0x7ffb08d2d463
    - getScratchBufferSizeFromParams:  : I24@0:8^{?=QIIIIIIIIIIIIIII}16  imp=0x7ffb08d2d4f3
    - getMaxOccupancyWavesPerCU:  : I24@0:8^{?=QIIIIIIIIIIIIIII}16  imp=0x7ffb08d2d469
    - getScratchInfoFromParams:outputWaves:outputWaveSize:  : v40@0:8^{?=QIIIIIIIIIIIIIII}16^I24^I32  imp=0x7ffb08d2d57c

## GFXAAMD_MtlComputeVariant : MTLFunctionVariant

- address: 0x7ffb434b2468  ro: 0x7ffb41304200
- instance size: 608  ivar start: 32  flags: 0x10
  ivar m_members : {AMD_ComputeVariantMembersRec="resourceDirtyMask"{?="textureUsage"[4Q]"dirtyBuffers"[1I]"LDSUsgBitMask"[1I]}"staticThreadgroupMemoryLength"I"passISAHashToMTLStats"B"isaMD5Hash"[16C]"ilMD5Hash"[16C]"airHash"I"ilFunctionName"[32c]"stats"{_SC_SHADERSTATS="uNumInst"I"uNumVGPR"I"uNumVALUInst"I"uNumVMemInst"I"uNumPosFetchBytes"I"uNumParamFetchBytes"I"uNumDSInst"I"uNumExportInst"I"uNumSGPR"I"uNumCFlowInst"I"uNumSALUInst"I"uNumSMemInst"I"f64SchedScores"[3d]"uNumInterpInst"I"uNumTransInst"I"uNumAtomicOper"I"uNumBranchInst"I"uNumLocalAtomicOper"I"uNumGlobalAtomicOper"I"uNumLocalLoads"I"uNumGlobalLoads"I"uNumLocalStores"I"uNumGlobalStores"I"uNumWait"I"uNumTexReads"I"uNumTexWrites"I"uNumTexAtomics"I"uNumF16Inst"I"uNumF32Inst"I"uNumInt16Inst"I"uNumInt32Inst"I"uNumIntInst"I"uNumFpInst"I"uMemSizePerThread"I"uNumCompilerSpills"I"uNumCompilerVectorSpills"I"uNumCompilerScalarSpills"I"uNumSMovInst"I"uNumVMovInst"I"uNumMovInst"I"uNumDualInst"I"modelNumInst"I"modelVALUInst"I"modelVMemInst"I"modelSALUInst"I"modelSMemInst"I"modelCFlowInst"I"modelExportInst"I"modelVectorInst"I"modelScalarInst"I"modelInterpInst"I"modelTransInst"I"modelWaveCount"I"modelNumVgpr"I"modelNumSgpr"I"modelWaveSizeDecision"I"modelCullingDecision"I"modelDuplicatedVALUCount"I"modelDuplicatedVMemCount"I"modelAsVALUCount"I"modelAsVMemCount"I"numTotalInstIR"I"costTotalInstIR"I"numVectorInstIR"I"costVectorInstIR"I"numScalarInstIR"I"costScalarInstIR"I"numUniformInstIR"I"costUniformInstIR"I"numVMemInstIR"I"costVMemInstIR"I"numVALUInstIR"I"costVALUInstIR"I"numBasicBlocksIR"I"costBasicBlocksIR"I"numExportInstIR"I"costExportInstIR"I"numCFlowInstIR"I"costCFlowInstIR"I"numSALUInstIR"I"costSALUInstIR"I"numSMemInstIR"I"costSMemInstIR"I"VRegPred"I"SRegPred"I"LDSBarrierCount"I"WorkgroupSize"I"uNumSlowMemOps"I"uNumVMemBytes"I"uNumEstCycles"I"uNumEstWeight"I"uNumParameterExports"I"uNumPositionExports"I"pConfidence"I"pThreshold"I"uMaxPath"I"uMaxAlus"I"uMaxMems"I"uMinPath"I"uMinAlus"I"uMinMems"I}"shaderType"I"objectHeaderByteSize"I"isaSize"I"instrSet"I"entryIsaOffset"Q"maxTotalThreadsPerThreadgroup"Q} @ 32 (size 576)
  instance methods (3):
    - dealloc  : v16@0:8  imp=0x7ffb08c13b96
    - setResourceDirtyMaskWithHSACodeObject:numBufArgs:  : v28@0:8^{AMD_HSACodeObjectInfoRec=IIIII^IIIIBBBBB}16I24  imp=0x7ffb08c13b46
    - setResourceDirtyMaskWithHSACodeObject:numBufArgs:readOnlyArgs:  : v32@0:8^{AMD_HSACodeObjectInfoRec=IIIII^IIIIBBBBB}16I24B28  imp=0x7ffb08c13b5b

## GFXAAMD_MtlCounterSet : MTLCounterSetInternal

- address: 0x7ffb434b27d8  ro: 0x7ffb4130a878
- instance size: 56  ivar start: 32  flags: 0x10
  ivar _amd : {AMD_MtlCounterSetMembersRec="cpuResolveFunc"^?"sampleFunc"^?"apiBytesPerSample"S"hwBytesPerSample"S"sampleMask"S"unused"S} @ 32 (size 24)
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ffb08c7dad1
    - initStageUtilWithDevice:  : @24@0:8@16  imp=0x7ffb08c7d6e5
    - initStatisticWithDevice:  : @24@0:8@16  imp=0x7ffb08c7d8ae
    - initTimestampWithDevice:  : @24@0:8@16  imp=0x7ffb08c7d637

## GFXAAMD_MtlDevice : MTLIOAccelDevice

- address: 0x7ffb434b24b8  ro: 0x7ffb41308740
- instance size: 55440  ivar start: 54368  flags: 0x14
  ivar m_baseMembers : {AMD_DeviceMembersRec="commonHwInfo"^{AMDCommonHwInfoRec}"deviceSettings"{AMD_DeviceSettings="allowVRAM"b1"allowSmallPointPrimFilter"b1"allowSmallLinePrimFilter"b1"allowSmallTriPrimFilter"b1"allowDegenPrimFilter"b1"allowSpiVsLateAlloc"b1"allowMSAA"b1"allowDCC"b1"allowDccTcCompatible"b1"allowDccShaderWrite"b1"allowFastColorClear"b1"allowFastDepthClear"b1"allowFMask"b1"allowDccForPixelFormatView"b1"allowHTile"b1"allowHTileTcCompatible"b1"allowHiStencil"b1"allow4xPrimRate"b1"allowNGGMode"b1"icbSupportsNGG"b1"optimizeCbColorCntl"b1"optimizeNoDepthWrites"b1"optimizeNoStencilWrites"b1"preferUBMSwBlt"b1"allowDeferredSurfSync"b1"enableDccDeferredExpand"b1"enableTexturePerfMod"b1"enableTexturePipeBankXor"b1"enableLinearMSAABlit"b1"enableBlitDMA"b1"enableBiDirectionalBlitDMA"b1"enableDMAPaging"b1"skipUbmClearBltSync"b1"enableCrossCmdBufHazardFix"b1"allowRBPlus"b1"allowProgNearZClip"b1"linearSwizzleTextures"b1"forceLinearSwizzleFor1D"b1"allowClipGuardband"b1"writeOutOfBoundViewports"b1"allowDccFor64bppAndAbove"b1"allowPrimBatchBinning"b1"allowGePcAllocOverSub"b1"allowShaderPrefetch"b1"allowVRR"b1"vrrAllowAlpha"b1"csForceWaveSize32"b1"csForceWaveSize64"b1"psForceWaveSize32"b1"psForceWaveSize64"b1"vsForceWaveSize32"b1"vsForceWaveSize64"b1"enableMlModelForPsWaveSize"b1"allowDccClearToSingle"b1"allowStereoRendering"b1"rgb422FormatsAre4Bpe"b1"enableIndexedRsrc"b1"disableNonTccFastColorClear"b1"blitMemcpyForceDispatch"b1"allowVARSwizzleModes"b1"enableFunctionPointer"b1"enableMlModelForCsWaveSize"b1"forceRequiresRaytracingEmulationSetting"b1"requiresRaytracingEmulationSetting"b1"disableFMAForVs"b1"disableFMAForPs"b1"disableFMAForCompute"b1"enableFMAForGFX"b1"enableFMAForCompute"b1"preferRSwizzle3DRtShaderWrite"b1"allowResIndirectionTableInVRAM"b1"use3DEnginePagingForRITable"b1"allowExtraLinearAlign"b1"maxTraversalDepth"b10"reserved"b13"SCMLModelCSThreshold"f"SCMLModelPSThreshold"f"minSurfaceSizeForDccEnable"I"tessDistributionMode"I"clipGuardbandClampX"f"clipGuardbandClampY"f"hwGuardbandPosLimit"I"hwGuardbandNegLimit"I"smallHeapAllocationAlignment"I"maxShaderPrefetchSizeInBytes"I"vrrBinWidth"I"vrrBinHeight"I"mtlCmdBufIsaHashCountLimit"I"mallPolicyControls"{?="texImgRsrcDescNoAlloc"b2"cbCMaskSurfaceNoAlloc"b1"cbFMaskSurfaceNoAlloc"b1"cbDCCSurfaceNoAlloc"b1"cbColorSurfaceNoAlloc"b1"dbDepthSurfaceNoAlloc"b1"dbStencilSurfaceNoAlloc"b1"dbHTileSurfaceNoAlloc"b1"dbZPassStatsSurfaceNoAlloc"b1"rtShaderWriteNoAlloc"b3"rtNoAlloc"b2"shaderWriteNoAlloc"b2"depthStencilNoAlloc"b2"shaderReadNoAlloc"b1"textureNoAlloc"b1"vtxBufRsrcDescNoAlloc"b2"cmdBufNoAlloc"b1"vramTmpBufNoAlloc"b1"shaderMemNoAlloc"b1"scratchBufNoAlloc"b1"logResNoAlloc"b1"unusedBits"b4"noAllocTexSizeThreshold"I"noAllocBufSizeThreshold"I}"nggCullControls"{?="enableCulling"b1"enableSmallPrimFilter"b1"enableCullDistanceCull"b1"enableFrustumCull"b1"disableBackFaceCull"b1"disableCompaction"b1"enableDynamicCulling"b1"unusedBits"b25}"enableSharedHeaps"B}"addrLibInterface"{AMD_AddrLibInterfaceRec="handle"^v}"ubmInterface"{AMD_UBMInterfaceRec="handle"^v"deviceHandle"^v"ubmClientContext"{AMD_UBMClientContextRec="hwCmdBufferInfo"^{AMD_HwCmdBufInfoRec}"flags"{RgpSqttMarkerLayoutTransitionFlags=""(?=""{?="depthStencilExpand"b1"htileHiZRangeExpand"b1"depthStencilResummarize"b1"dccDecompress"b1"fmaskDecompress"b1"fastClearEliminate"b1"fmaskColorExpand"b1"initMaskRam"b1}"dword01"I)}"barrierReason"I"eventType"I"space"I}"vramIsAvailable"b1"reserved"b31"device"@"<MTLDevice>""ubmBuffers"[2@"MTLIOAccelResource"]"lock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}}"amdCompiler"@"MTLCompiler""shaderMemMgr"^{AMDPPMemMgrRec}"cpuTexInterface"^{CpuTexInterfaceRec}"lazyInitOccurred"B"cbSwizzleIdx"I"txSwizzleIdx"I"videoEncoderSessionId"I"videoEncoderSessionActive"I"useDmaForMultiGpuAll"b1"useDmaForMultiGpuB2B"b1"useDmaForMultiGpuB2T"b1"useDmaForMultiGpuT2B"b1"useDmaForMultiGpuT2T"b1"unused"b3"peerReadChannel"i"enableWriteForXgmi"B"motionEstimatorCapabilities"@"MTLMotionEstimatorCapabilities""motionEstimationBuffer"@"MTLIOAccelResource""minDeviceGFXscale"I"medDeviceGFXscale"I"maxDeviceGFXscale"I"minDeviceMEMscale"I"medDeviceMEMscale"I"maxDeviceMEMscale"I"scaleInitialized"B"engineClockScale"I"memoryClockScale"I"profiler"{AMDMtlProfiler="device"@"GFXAAMD_MtlDevice""sharedRef"^{__IOAccelShared}"defaultRingBuffer"@"GFXAAMD_MtlBuffer""kernelRingBuffer"@"GFXAAMD_MtlBuffer""spiConfigCntlRegister"I"spiConfigCntlDefault"I"spiConfigCntlEnabled"I"engineClockScale"I"memoryClockScale"I"clockMode"i"flags"(?=""{?="spiConfigEnabled"b1"kmdProfilingEnabled"b1"gfxOffEnabled"b1"spiRefCount"b4"kmdRefCount"b4"dumpPM4Enabled"b1"reserved"b3}"u16All"S)}"frameCounter"{AMDMtlFrameCounter="lastFrameBuffer"@"<MTLTexture>""lastFrameCmdBuffer"@"GFXAAMD_MtlCmdBuffer""frameCount"I"cmdBufCount"I"frameCountMode"C}"devDriver"^{AMDMtlDevDriver}"vramType"I"deviceRevisionId"I"lock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}"kernelHwInfoValues"^{_sAMD_GET_HW_INFO_VALUES}"pipelineRetain"^?"pipelineRelease"^?"deferredExpandControlMemMgr"^{AMDPPMemMgrRec}""(?="bitClassTracker"[9{?="vectorStack"^{AMDBitVectorRec}"allocatedBits"^{AMDBitVectorRec}}])"psoCtxRegRegistry"^{AMDUniqueRegistryRec}"pThreadTrace"^{AMD_MtlThreadTrace}"pSpmTrace"^{AMD_MtlSPMTrace}"amdMtldeviceRef"^{__IOAccelDevice}"psoGfxReadRsrcList"{vector<AMD_IcbRsrcListElement, std::allocator<AMD_IcbRsrcListElement>>="__begin_"^{?}"__end_"^{?}"__end_cap_"{__compressed_pair<AMD_IcbRsrcListElement *, std::allocator<AMD_IcbRsrcListElement>>="__value_"^{?}}}"psoGfxWriteRsrcList"{vector<AMD_IcbRsrcListElement, std::allocator<AMD_IcbRsrcListElement>>="__begin_"^{?}"__end_"^{?}"__end_cap_"{__compressed_pair<AMD_IcbRsrcListElement *, std::allocator<AMD_IcbRsrcListElement>>="__value_"^{?}}}"psoComputeReadRsrcList"{vector<AMD_IcbRsrcListElement, std::allocator<AMD_IcbRsrcListElement>>="__begin_"^{?}"__end_"^{?}"__end_cap_"{__compressed_pair<AMD_IcbRsrcListElement *, std::allocator<AMD_IcbRsrcListElement>>="__value_"^{?}}}"psoComputeWriteRsrcList"{vector<AMD_IcbRsrcListElement, std::allocator<AMD_IcbRsrcListElement>>="__begin_"^{?}"__end_"^{?}"__end_cap_"{__compressed_pair<AMD_IcbRsrcListElement *, std::allocator<AMD_IcbRsrcListElement>>="__value_"^{?}}}"icbPsoStamp"I"internalShaders"^{AMD_MtlInternalShadersRec}"compressionMgrDispatch"^{AMD_CompressionMgr_HWL_DispatchMethodsRec}"ppRsrcMap"@"NSMapTable""internalFences"[9@"MTLIOAccelFence"]"mpsPluginUsage"I"smallAllocPool"{vector<AMD_DevicePoolEntry *, std::allocator<AMD_DevicePoolEntry *>>="__begin_"^^{AMD_DevicePoolEntry}"__end_"^^{AMD_DevicePoolEntry}"__end_cap_"{__compressed_pair<AMD_DevicePoolEntry **, std::allocator<AMD_DevicePoolEntry *>>="__value_"^^{AMD_DevicePoolEntry}}}"encoderIdRsrc"@"MTLIOAccelResource""usedEncoderIdVec"^{AMDBitVectorRec}"globalSrdTables"[7@"MTLIOAccelResource"]"globalSrdTableStamp"Q"globalSrdTableLock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}"textureClass"#"heapClass"#"deviceArch"{MTLTargetDeviceArch="deviceType"Q"driverVersion"I"extension"*}"meshIntermediateBuffer"@"GFXAAMD_MtlBuffer""apiLayerData"^v"gfxOffRefCount"I"gfxOffRefCountLock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}"stablePerfStateActive"B"stablePerfStateLock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}} @ 54368 (size 1016)
  ivar magicMipmapSupported : c @ 55384 (size 1)
  ivar metalAssertionsEnabled : c @ 55385 (size 1)
  ivar depth24Stencil8PixelFormatSupported : c @ 55386 (size 1)
  ivar programmableSamplePositionsSupported : c @ 55387 (size 1)
  ivar _counterSets : @"NSArray" @ 55392 (size 8)
  ivar maxThreadgroupMemoryLength : Q @ 55400 (size 8)
  ivar maxBufferLength : Q @ 55408 (size 8)
  ivar maxThreadsPerThreadgroup : {?="width"Q"height"Q"depth"Q} @ 55416 (size 24)
  property indirectArgumentBufferCapabilities : T{IndirectArgumentBufferCapabilities=b1b1b1b29},R
  property maxThreadgroupMemoryLength : TQ,R,VmaxThreadgroupMemoryLength
  property maxBufferLength : TQ,R,VmaxBufferLength
  property supportsGlobalVariableRelocationCompute : Tc,R
  property supportsGlobalVariableRelocationRender : Tc,R
  property counterSets : T@"NSArray",R,V_counterSets
  property supportsBufferlessClientStorageTexture : Tc,R,N
  property supportsComputeMemoryBarrier : Tc,R,N
  property supportsRenderMemoryBarrier : Tc,R,N
  property supportsPartialRenderMemoryBarrier : Tc,R,N
  property supportsArgumentBuffersTier2 : Tc,R,N
  property supportsReadWriteTextureArgumentsTier2 : Tc,R,N
  property supportsStreamingCodecSignaling : Tc,R,N
  property supportsProgrammableSamplePositions : Tc,R,N
  property supportsLargeFramebufferConfigs : Tc,R,N
  property supportsCustomBorderColor : Tc,R,N
  property supportsSamplerAddressModeClampToHalfBorder : Tc,R,N
  property supportsBCTextureCompression : Tc,R,N
  property supports3DBCTextures : Tc,R,N
  property supportsRGBA10A2Gamma : Tc,R,N
  property supportsBGR10A2 : Tc,R,N
  property supportsPrimitiveRestartOverride : Tc,R,N
  property supportsGlobalVariableRelocation : Tc,R,N
  property supportsTLS : Tc,R,N
  property supportsGlobalVariableBindings : Tc,R,N
  property supportsGlobalVariableBindingInDylibs : Tc,R,N
  property supports32bpcMSAATextures : Tc,R,N
  property supports32BitMSAA : Tc,R,N
  property supports32BitFloatFiltering : Tc,R,N
  property supportsQueryTextureLOD : Tc,R,N
  property supportsVertexAmplification : Tc,R,N
  property supportsSamplerReductionMode : Tc,R,N
  property supportsPlacementHeaps : Tc,R,N
  property supportsOpenCLTextureWriteSwizzles : Tc,R,N
  property supportsPullModelInterpolation : Tc,R,N
  property supportsInt64 : Tc,R,N
  property supportsFixedLinePointFillDepthGradient : Tc,R,N
  property supportsLateEvalEvent : Tc,R,N
  property supportsNonZeroTextureWriteLOD : Tc,R,N
  property supportsSharedTextureHandles : Tc,R,N
  property supportsBufferPrefetchStatistics : Tc,R,N
  property supportsLimitedYUVFormats : Tc,R,N
  property supportsNonPrivateDepthStencilTextures : Tc,R,N
  property supportsNonPrivateMSAATextures : Tc,R,N
  property supportsSharedStorageHeapResources : Tc,R,N
  property supportsSharedStorageTextures : Tc,R,N
  property supportsLinearTextureFromSharedBuffer : Tc,R,N
  property supportsPipelineLibraries : Tc,R,N
  property supportsFragmentOnlyEncoders : Tc,R,N
  property supportsBufferWithIOSurface : Tc,R,N
  property supportsProgrammableBlending : Tc,R,N
  property supportsRenderToLinearTextures : Tc,R,N
  property supportsMemorylessRenderTargets : Tc,R,N
  property supportsFastMathInfNaNPropagation : Tc,R,N
  property supportsInvariantVertexPosition : Tc,R,N
  property supportsShaderLODAverage : Tc,R,N
  property supportsRelaxedTextureViewRequirements : Tc,R,N
  property supportsSeparateDepthStencil : Tc,R,N
  property supportsGPUStatistics : Tc,R,N
  property supportsCompressedTextureViewSPI : Tc,R,N
  property supportsRenderTargetTextureRotation : Tc,R,N
  property supportsDynamicControlPointCount : Tc,R,N
  property supportsIABHashForTools : Tc,R,N
  property supportsBinaryArchives : Tc,R,N
  property supportsBinaryLibraries : Tc,R,N
  property supportsDeadlineProfile : Tc,R,N
  property supportsFillTexture : Tc,R,N
  property supportsSetThreadgroupPackingDisabled : Tc,R,N
  property supportsASTCTextureCompression : Tc,R,N
  property supportsExtendedYUVFormats : Tc,R,N
  property supportsPublicXR10Formats : Tc,R,N
  property supportsSRGBwrites : Tc,R,N
  property supportsDepthClipMode : Tc,R,N
  property supportsResourceHeaps : Tc,R,N
  property supportsArgumentBuffers : Tc,R,N
  property supportsPacked32TextureBufferWrites : Tc,R,N
  property supports3DASTCTextures : Tc,R,N
  property supportsExtendedXR10Formats : Tc,R,N
  property supportsFragmentBufferWrites : Tc,R,N
  property supportsCountingOcclusionQuery : Tc,R,N
  property supportsBaseVertexInstanceDrawing : Tc,R,N
  property supportsIndirectDrawAndDispatch : Tc,R,N
  property supportsTessellation : Tc,R,N
  property supportsReadWriteBufferArguments : Tc,R,N
  property supportsArrayOfTextures : Tc,R,N
  property supportsArrayOfSamplers : Tc,R,N
  property supportsCombinedMSAAStoreAndResolveAction : Tc,R,N
  property supportsMutableTier1ArgumentBuffers : Tc,R,N
  property supportsSamplerCompareFunction : Tc,R,N
  property supportsMSAADepthResolve : Tc,R,N
  property supportsMSAAStencilResolve : Tc,R,N
  property supportsMSAADepthResolveFilter : Tc,R,N
  property supportsGFXIndirectCommandBuffers : Tc,R,N
  property supportsCMPIndirectCommandBuffers : Tc,R,N
  property supportsIndirectStageInRegion : Tc,R,N
  property supportsIndirectTextures : Tc,R,N
  property supportsNorm16BCubicFiltering : Tc,R,N
  property supportsTextureOutOfBoundsReads : Tc,R,N
  property supportsTextureSwizzle : Tc,R,N
  property supportsAlphaYUVFormats : Tc,R,N
  property supportsMemoryOrderAtomics : Tc,R,N
  property supportsQuadGroup : Tc,R,N
  property supportsRenderTextureWrites : Tc,R,N
  property supportsImageBlocks : Tc,R,N
  property supportsTileShaders : Tc,R,N
  property supportsImageBlockSampleCoverageControl : Tc,R,N
  property supportsNativeHardwareFP16 : Tc,R,N
  property supportsPostDepthCoverage : Tc,R,N
  property supportsMipLevelsSmallerThanBlockSize : Tc,R,N
  property supportsNonUniformThreadgroupSize : Tc,R,N
  property supportsReadWriteTextureArguments : Tc,R,N
  property supportsReadWriteTextureCubeArguments : Tc,R,N
  property supportsTextureCubeArray : Tc,R,N
  property supportsQuadShufflesAndBroadcast : Tc,R,N
  property supportsConcurrentComputeDispatch : Tc,R,N
  property supportsRenderPassWithoutRenderTarget : Tc,R,N
  property supportsRasterOrderGroups : Tc,R,N
  property supportsRasterOrderGroupsColorAttachment : Tc,R,N
  property supportsDynamicAttributeStride : Tc,R,N
  property supportsLinearTexture2DArray : Tc,R,N
  property supportsNonSquareTileShaders : Tc,R,N
  property supportsSeparateVisibilityAndShadingRate : Tc,R,N
  property supports2DLinearTexArraySPI : Tc,R,N
  property supportsLayeredRendering : Tc,R,N
  property supportsViewportAndScissorArray : Tc,R,N
  property supportsIndirectTessellation : Tc,R,N
  property supportsMSAAStencilResolveFilter : Tc,R,N
  property supportsStencilFeedback : Tc,R,N
  property supportsFP32TessFactors : Tc,R,N
  property supportsUnalignedVertexFetch : Tc,R,N
  property supportsExtendedVertexFormats : Tc,R,N
  property supportsResourceDetachBacking : Tc,R,N
  property supportsBufferWithAddressRanges : Tc,R,N
  property supportsHeapWithAddressRanges : Tc,R,N
  property supportsSIMDGroup : Tc,R,N
  property supportsShaderMinLODClamp : Tc,R,N
  property supportsSIMDShufflesAndBroadcast : Tc,R,N
  property supportsWritableArrayOfTextures : Tc,R,N
  property supportsVariableRateRasterization : Tc,R,N
  property supportsYCBCRFormats : Tc,R,N
  property supportsYCBCRFormatsPQ : Tc,R,N
  property supportsYCBCRFormats12 : Tc,R,N
  property supportsYCBCRFormatsXR : Tc,R,N
  property supportsASTCHDRTextureCompression : Tc,R,N
  property supportsSparseTextures : Tc,R,N
  property supportsSparseHeaps : Tc,R,N
  property supportsIndirectWritableTextures : Tc,R,N
  property supportsFunctionPointers : Tc,R,N
  property supportsDynamicLibraries : Tc,R,N
  property supportsStatefulDynamicLibraries : Tc,R,N
  property supportsRenderDynamicLibraries : Tc,R,N
  property supportsFunctionPointersFromRender : Tc,R,N
  property supportsSharedFunctionTables : Tc,R,N
  property supportsRaytracingFromRender : Tc,R,N
  property supportsPrimitiveMotionBlur : Tc,R,N
  property supportsRayTracingExtendedVertexFormats : Tc,R,N
  property supportsHeapAccelerationStructureAllocation : Tc,R,N
  property supportsRayTracingPerPrimitiveData : Tc,R,N
  property supportsRayTracingTraversalMetrics : Tc,R,N
  property supportsRayTracingBuffersFromTables : Tc,R,N
  property supportsRayTracingAccelerationStructureCPUDeserialization : Tc,R,N
  property supportsRayTracingMultiLevelInstancing : Tc,R,N
  property supportsRayTracingIndirectInstanceAccelerationStructureBuild : Tc,R,N
  property supportsRayTracingGPUTableUpdateBuffers : Tc,R,N
  property supportsRayTracingCurves : Tc,R,N
  property supportsShaderBarycentricCoordinates : Tc,R,N
  property supportsBlackOrWhiteSamplerBorderColors : Tc,R,N
  property supportsMirrorClampToEdgeSamplerMode : Tc,R,N
  property supportsSIMDReduction : Tc,R,N
  property supportsDepthClipModeClampExtended : Tc,R,N
  property supportsTexture2DMultisampleArray : Tc,R,N
  property supportsForceSeamsOnCubemaps : Tc,R,N
  property supportsFloat16BCubicFiltering : Tc,R,N
  property supportsFloat16InfNanFiltering : Tc,R,N
  property supportsRTZRounding : Tc,R,N
  property supportsAnisoSampleFix : Tc,R,N
  property supportsYCBCRPackedFormatsPQ : Tc,R,N
  property supportsYCBCRPackedFormats12 : Tc,R,N
  property supportsYCBCRPackedFormatsXR : Tc,R,N
  property supportsBufferBoundsChecking : Tc,R,N
  property supportsForkJoin : Tc,R,N
  property supportsDevicePartitioning : Tc,R,N
  property supportsComputeCompressedTextureWrite : Tc,R,N
  property supportsSIMDGroupMatrix : Tc,R,N
  property supportsInterchangeTiled : Tc,R,N
  property supportsQuadReduction : Tc,R,N
  property supportsVirtualSubstreams : Tc,R,N
  property supportsSIMDShuffleAndFill : Tc,R,N
  property supportsBfloat16Format : Tc,R,N
  property supportsSparseDepthAttachments : Tc,R,N
  property supportsAtomicUlongVoidMinMax : Tc,R,N
  property supportsLossyCompression : Tc,R,N
  property supportsAtomicFloat : Tc,R,N
  property supportsMeshShaders : Tc,R,N
  property supportsFunctionPointersFromMesh : Tc,R,N
  property supportsMeshShadersInICB : Tc,R,N
  property supportsMeshRenderDynamicLibraries : Tc,R,N
  property supportsBfloat16Buffers : Tc,R,N
  property supportsCommandBufferJump : Tc,R,N
  property supportsColorSpaceConversionMatrixSelection : Tc,R,N
  property supportsPerPlaneCompression : Tc,R,N
  property supportsConditionalLoadStore : Tc,R,N
  property supportsStackOverflowErrorCode : Tc,R,N
  property supportsRayTracingICBs : Tc,R,N
  property supportsPerformanceStateAssertion : Tc,R,N
  property supportsExplicitVisibilityGroups : Tc,R,N
  property supportsRayTracingMatrixLayout : Tc,R,N
  property supportsRayTracingDirectIntersectionResultAccess : Tc,R,N
  property supportsRayTracingPerComponentMotionInterpolation : Tc,R,N
  property supportsExtendedSamplerLODBiasRange : Tc,R,N
  property supportsDeviceCoherency : Tc,R,N
  property bufferRobustnessSupport : TQ,R
  property deviceCreationFlags : TQ,R
  property gpuAssertionsEnabled : Tc,GareGPUAssertionsEnabled,SsetGPUAssertionsEnabled:
  property writableHeapsEnabled : Tc,GareWritableHeapsEnabled,SsetWritableHeapsEnabled:
  property commandBufferErrorOptions : TQ,N
  property BCTextureCompressionSupported : Tc,R,GisBCTextureCompressionSupported
  property targetDeviceInfo : Tr^{MTLTargetDeviceArch=QI*},R
  property targetDeviceArchitecture : T@"MTLTargetDeviceArchitecture",R
  property shaderDebugInfoCaching : Tc,?
  property systemDefaultDevice : Tc,?,R,GisSystemDefaultDevice
  property ASTCPixelFormatsSupported : Tc,?,R,GisASTCPixelFormatsSupported
  property framebufferReadSupported : Tc,?,R,GisFramebufferReadSupported
  property magicMipmapSupported : Tc,R,GisMagicMipmapSupported,VmagicMipmapSupported
  property halfFPConfig : TQ,R
  property singleFPConfig : TQ,R
  property doubleFPConfig : TQ,R
  property metalAssertionsEnabled : Tc,N,VmetalAssertionsEnabled
  property featureProfile : TQ,R
  property limits : Tr^{?=IIIIIIIIIIIIIIIIIIIIIIIIIIffIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIQ},R
  property maxFramebufferStorageBits : TQ,R
  property linearTextureArrayAlignmentBytes : TQ,R
  property linearTextureArrayAlignmentSlice : TQ,R
  property maxTileBuffers : TQ,R
  property maxTileTextures : TQ,R
  property maxTileSamplers : TQ,R
  property maxTileInlineDataSize : TQ,R
  property minTilePixels : TQ,R
  property maxColorAttachments : TQ,R
  property maxVertexAttributes : TQ,R
  property maxVertexBuffers : TQ,R
  property maxVertexTextures : TQ,R
  property maxVertexSamplers : TQ,R
  property maxVertexInlineDataSize : TQ,R
  property maxInterpolants : TQ,R
  property maxFragmentBuffers : TQ,R
  property maxFragmentTextures : TQ,R
  property maxFragmentSamplers : TQ,R
  property maxFragmentInlineDataSize : TQ,R
  property maxComputeBuffers : TQ,R
  property maxComputeTextures : TQ,R
  property maxComputeSamplers : TQ,R
  property maxComputeInlineDataSize : TQ,R
  property maxComputeLocalMemorySizes : TQ,R
  property maxTotalComputeThreadsPerThreadgroup : TQ,R
  property maxComputeThreadgroupMemory : TQ,R
  property maxLineWidth : Tf,R
  property maxPointSize : Tf,R
  property maxVisibilityQueryOffset : TQ,R
  property minConstantBufferAlignmentBytes : TQ,R
  property minBufferNoCopyAlignmentBytes : TQ,R
  property maxTextureWidth1D : TQ,R
  property maxTextureWidth2D : TQ,R
  property maxTextureHeight2D : TQ,R
  property maxTextureWidth3D : TQ,R
  property maxTextureHeight3D : TQ,R
  property maxTextureDepth3D : TQ,R
  property maxTextureDimensionCube : TQ,R
  property maxTextureLayers : TQ,R
  property linearTextureAlignmentBytes : TQ,R
  property iosurfaceTextureAlignmentBytes : TQ,R
  property iosurfaceReadOnlyTextureAlignmentBytes : TQ,R
  property deviceLinearTextureAlignmentBytes : TQ,R
  property deviceLinearReadOnlyTextureAlignmentBytes : TQ,R
  property maxFunctionConstantIndices : TQ,R
  property maxComputeThreadgroupMemoryAlignmentBytes : TQ,R
  property maxInterpolatedComponents : TQ,R
  property maxTessellationFactor : TQ,R
  property maxIndirectBuffers : TQ,R
  property maxIndirectTextures : TQ,R
  property maxIndirectSamplers : TQ,R
  property maxIndirectSamplersPerDevice : TQ,R
  property maxFenceInstances : TQ,R
  property maxViewportCount : TQ,R
  property maxCustomSamplePositions : TQ,R
  property maxVertexAmplificationFactor : TQ,R
  property maxVertexAmplificationCount : TQ,R
  property maxTextureBufferWidth : TQ,R
  property maxComputeAttributes : TQ,R
  property maxIOCommandsInFlight : TQ,R
  property maxPredicatedNestingDepth : TQ,R
  property maxAccelerationStructureLevels : TQ,R
  property maxConstantBufferArguments : TQ,R
  property acceleratorPort : TI,R
  property supportPriorityBand : Tc,R
  property sharedMemorySize : TQ,R
  property dedicatedMemorySize : TQ,R
  property currentCommandQueueCount : TQ,R
  property commandQueueLimit : TQ,R
  property quadDataSharingSupported : Tc,?,R,GisQuadDataSharingSupported
  property sparseTexturesSupport : TQ,?,R
  property float32FilteringSupported : Tc,R,GisFloat32FilteringSupported
  property msaa32bSupported : Tc,R,GisMsaa32bSupported
  property RTZRoundingSupported : Tc,R,GisRTZRoundingSupported
  property defaultTextureWriteRoundingMode : Tq,R
  property AnisoSampleFixSupported : Tc,R,GisAnisoSampleFixSupported
  property FixedLinePointFillDepthGradientSupported : Tc,R,GisFixedLinePointFillDepthGradientSupported
  property samplerReductionModeSupport : TQ,R
  property largeMRTSupported : Tc,R,GisLargeMRTSupported
  property maxRasterizationRateLayerCount : TQ,R
  property RGB10A2GammaSupported : Tc,?,R,GisRGB10A2GammaSupported
  property CustomBorderColorSupported : Tc,?,R,GisCustomBorderColorSupported
  property ClampToHalfBorderSupported : Tc,?,R,GisClampToHalfBorderSupported
  property placementHeapSupported : Tc,R,GisPlacementHeapSupported
  property GPUBVHBuilder : T@"MTLGPUBVHBuilder",R
  property requiresRaytracingEmulation : Tc,R
  property latestSupportedGenericBVHVersion : TQ,R
  property pluginData : T@"NSDictionary",C,N
  property requiresMeshShaderEmulation : Tc,R
  property currentPerformanceState : Tq,R,N
  property maxConcurrentExecutingCompilationTasks : TQ,R
  property maxAccelerationStructureTraversalDepth : TQ,R
  property requiresBFloat16Emulation : Tc,R
  property name : T@"NSString",R
  property registryID : TQ,R
  property architecture : T@"MTLArchitecture",R
  property maxThreadsPerThreadgroup : T{?=QQQ},R,VmaxThreadsPerThreadgroup
  property lowPower : Tc,R,GisLowPower
  property headless : Tc,R,GisHeadless
  property removable : Tc,R,GisRemovable
  property hasUnifiedMemory : Tc,R
  property recommendedMaxWorkingSetSize : TQ,R
  property location : TQ,R
  property locationNumber : TQ,R
  property maxTransferRate : TQ,R
  property depth24Stencil8PixelFormatSupported : Tc,R,GisDepth24Stencil8PixelFormatSupported,Vdepth24Stencil8PixelFormatSupported
  property readWriteTextureSupport : TQ,R
  property argumentBuffersSupport : TQ,R
  property rasterOrderGroupsSupported : Tc,R,GareRasterOrderGroupsSupported
  property barycentricCoordsSupported : Tc,R,GareBarycentricCoordsSupported
  property currentAllocatedSize : TQ,R
  property maxArgumentBufferSamplerCount : TQ,R
  property programmableSamplePositionsSupported : Tc,R,GareProgrammableSamplePositionsSupported,VprogrammableSamplePositionsSupported
  property peerGroupID : TQ,R
  property peerIndex : TI,R
  property peerCount : TI,R
  property sparseTileSizeInBytes : TQ,R
  property supportsRaytracing : Tc,R
  property shouldMaximizeConcurrentCompilation : Tc
  property maximumConcurrentCompilationTaskCount : TQ,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (98):
    - dealloc  : v16@0:8  imp=0x7ffb08c16322
    - .cxx_destruct  : v16@0:8  imp=0x7ffb08c179b6
    - .cxx_construct  : @16@0:8  imp=0x7ffb08c17a55
    - vendorName  : @16@0:8  imp=0x7ffb08c174a0
    - maxBufferLength  : Q16@0:8  imp=0x7ffb08c179a5
    - newCommandQueue  : @16@0:8  imp=0x7ffb08c15a7a
    - architecture  : @16@0:8  imp=0x7ffb08c174a8
    - areProgrammableSamplePositionsSupported  : c16@0:8  imp=0x7ffb08c17983
    - copyIOSurfaceSharedTextureProperties:  : @24@0:8@16  imp=0x7ffb08c161fa
    - counterSets  : @16@0:8  imp=0x7ffb08c145fc
    - currentPerformanceState  : q16@0:8  imp=0x7ffb08c14af9
    - doubleFPConfig  : Q16@0:8  imp=0x7ffb08c17438
    - familyName  : @16@0:8  imp=0x7ffb08c17490
    - featureProfile  : Q16@0:8  imp=0x7ffb08c17440
    - getDefaultSamplePositions:count:  : v32@0:8^{?=ff}16Q24  imp=0x7ffb08c16207
    - halfFPConfig  : Q16@0:8  imp=0x7ffb08c17428
    - heapAccelerationStructureSizeAndAlignWithSize:  : {?=QQ}24@0:8Q16  imp=0x7ffb08c16172
    - heapBufferSizeAndAlignWithLength:options:  : {?=QQ}32@0:8Q16Q24  imp=0x7ffb08c16164
    - heapTextureSizeAndAlignWithDescriptor:  : {?=QQ}24@0:8@16  imp=0x7ffb08c160f9
    - indirectArgumentBufferCapabilities  : {IndirectArgumentBufferCapabilities=b1b1b1b29}16@0:8  imp=0x7ffb08c161ef
    - isDepth24Stencil8PixelFormatSupported  : c16@0:8  imp=0x7ffb08c17972
    - isMagicMipmapSupported  : c16@0:8  imp=0x7ffb08c17914
    - maxThreadgroupMemoryLength  : Q16@0:8  imp=0x7ffb08c17994
    - maxThreadsPerThreadgroup  : {?=QQQ}16@0:8  imp=0x7ffb08c17946
    - metalAssertionsEnabled  : c16@0:8  imp=0x7ffb08c17925
    - minimumTextureBufferAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ffb08c1750e
    - motionEstimatorCapabilities  : @16@0:8  imp=0x7ffb08c144a8
    - newArgumentEncoderWithBufferBinding:  : @24@0:8@16  imp=0x7ffb08c16011
    - newArgumentEncoderWithLayout:  : @24@0:8@16  imp=0x7ffb08c161b4
    - newBufferWithBytes:length:options:  : @40@0:8r^v16Q24Q32  imp=0x7ffb08c15cf2
    - newBufferWithBytesNoCopy:length:options:deallocator:  : @48@0:8^v16Q24Q32@?40  imp=0x7ffb08c15d9b
    - newBufferWithDescriptor:  : @24@0:8@16  imp=0x7ffb08c15b64
    - newBufferWithIOSurface:  : @24@0:8^{__IOSurface=}16  imp=0x7ffb08c15df3
    - newBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ffb08c15ca5
    - newCommandQueueWithMaxCommandBufferCount:  : @24@0:8Q16  imp=0x7ffb08c15b2c
    - newCounterSampleBufferWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb08c15f44
    - newDepthStencilStateWithDescriptor:  : @24@0:8@16  imp=0x7ffb08c1628a
    - newHeapWithDescriptor:  : @24@0:8@16  imp=0x7ffb08c16089
    - newIndirectArgumentBufferLayoutWithStructType:  : @24@0:8@16  imp=0x7ffb08c16180
    - newIndirectCommandBufferWithDescriptor:maxCount:options:  : @40@0:8@16Q24Q32  imp=0x7ffb08c161e7
    - newIndirectComputeCommandEncoderWithBuffer:  : @24@0:8@16  imp=0x7ffb08c17576
    - newIndirectRenderCommandEncoderWithBuffer:  : @24@0:8@16  imp=0x7ffb08c1756e
    - newMotionEstimationPipelineWithDescriptor:  : @24@0:8@16  imp=0x7ffb08c144f7
    - newPerformanceStateAssertion:error:  : @32@0:8q16^@24  imp=0x7ffb08c148ad
    - newRenderPipelineStateWithTileDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ffb08c162d7
    - newRenderPipelineStateWithTileDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ffb08c162cf
    - newSamplerStateWithDescriptor:  : @24@0:8@16  imp=0x7ffb08c15f32
    - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ffb08c15e26
    - newTextureWithDescriptor:iosurface:plane:  : @40@0:8@16^{__IOSurface=}24Q32  imp=0x7ffb08c15e7f
    - newTextureWithSurface:buffer:  : @32@0:8Q16Q24  imp=0x7ffb08c15ee3
    - newVisibleFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb08c1629c
    - productName  : @16@0:8  imp=0x7ffb08c17498
    - reserveResourceIndicesForResourceType:indices:indexCount:  : v40@0:8Q16^Q24Q32  imp=0x7ffb08c1466e
    - resourcePatchingTypeForResourceType:  : Q24@0:8Q16  imp=0x7ffb08c147d1
    - sampleTimestamps:gpuTimestamp:  : v32@0:8^Q16^Q24  imp=0x7ffb08c15f77
    - samplerReductionModeSupport  : Q16@0:8  imp=0x7ffb08c144ef
    - setMetalAssertionsEnabled:  : v20@0:8c16  imp=0x7ffb08c17936
    - singleFPConfig  : Q16@0:8  imp=0x7ffb08c17430
    - sparseTileSizeInBytesForSparsePageSize:  : Q24@0:8q16  imp=0x7ffb08c1754d
    - sparseTileSizeWithTextureType:pixelFormat:sampleCount:  : {?=QQQ}40@0:8Q16Q24Q32  imp=0x7ffb08c17534
    - sparseTileSizeWithTextureType:pixelFormat:sampleCount:sparsePageSize:  : {?=QQQ}48@0:8Q16Q24Q32q40  imp=0x7ffb08c17555
    - supportsGlobalVariableRelocationCompute  : c16@0:8  imp=0x7ffb08c145e1
    - supportsGlobalVariableRelocationRender  : c16@0:8  imp=0x7ffb08c145ec
    - supportsMeshShaders  : c16@0:8  imp=0x7ffb08c162dd
    - supportsSampleCount:  : c24@0:8Q16  imp=0x7ffb08c1744b
    - supportsSharedStorageHeapResources  : c16@0:8  imp=0x7ffb08c17476
    - targetDeviceArchitecture  : @16@0:8  imp=0x7ffb08c1788f
    - targetDeviceInfo  : r^{MTLTargetDeviceArch=QI*}16@0:8  imp=0x7ffb08c17879
    - compiler  : @16@0:8  imp=0x7ffb08c1758e
    - initWithAcceleratorPort:  : @20@0:8I16  imp=0x7ffb08c165c6
    - receive:  : v24@0:8@16  imp=0x7ffb08c16306
    - tileSizeWithTextureType:pixelFormat:sampleCount:  : {?=QQQ}40@0:8Q16Q24Q32  imp=0x7ffb08c1751b
    - amdMtl_PostInit  : v16@0:8  imp=0x7ffb08c16afa
    - getAMDMtlClkScale:memClkScale:  : v32@0:8^f16^f24  imp=0x7ffb08c15419
    - getTimestampFrequency  : Q16@0:8  imp=0x7ffb08c17488
    - queryAMDMtlClk  : i16@0:8  imp=0x7ffb08c14e97
    - queryAMDMtlClkCaps  : @16@0:8  imp=0x7ffb08c14f6b
    - queryGpuInfo  : @16@0:8  imp=0x7ffb08c16ba0
    - setAMDMtlClk:  : B20@0:8i16  imp=0x7ffb08c14b5e
    - setDefaultAMDMtlClk  : B16@0:8  imp=0x7ffb08c14df7
    - amdMtl_LazyInit  : c16@0:8  imp=0x7ffb08c168dd
    - amdMtl_HWL_AcquireScratchBufferMinSize:  : @20@0:8I16  imp=0x7ffb08c162f8
    - amdMtl_HWL_GetHwInfo  : ^v16@0:8  imp=0x7ffb08c1757e
    - amdMtl_HWL_GetHwInfoSize  : I16@0:8  imp=0x7ffb08c17586
    - amdMtl_HWL_NewDepthStencilStateWithDescriptor:  : @24@0:8@16  imp=0x7ffb08c162f0
    - amdMtl_HWL_NewSamplerStateWithDescriptor:  : @24@0:8@16  imp=0x7ffb08c162e8
    - amdMtl_HWL_ReleaseScratchBuffer:  : v24@0:8@16  imp=0x7ffb08c16300
    - amdMtl_HWL_allocCounterSets  : @16@0:8  imp=0x7ffb08c145f4
    - amdMtl_dumpMPSUsageFlags:  : v20@0:8I16  imp=0x7ffb08c16b9a
    - amdMtl_getMPSUsageFlags:usage:  : c32@0:8r*16^I24  imp=0x7ffb08c16b66
    - finalizeSPM  : v16@0:8  imp=0x7ffb08c154ee
    - initSPMwithInterval:  : B20@0:8I16  imp=0x7ffb08c1546a
    - perfStateAssertionQueryAMDMtlClk  : i16@0:8  imp=0x7ffb08c147fe
    - queryInfinityCacheSetting  : @16@0:8  imp=0x7ffb08c158bf
    - readSPMTrace  : @16@0:8  imp=0x7ffb08c154d5
    - resetInfinityCacheControl  : v16@0:8  imp=0x7ffb08c15a74
    - setInfinityCacheControl:  : c24@0:8@16  imp=0x7ffb08c15538
    - supportInfinityCacheControl  : c16@0:8  imp=0x7ffb08c15530
  class methods (1):
    - registerDevices  : v16@0:8  imp=0x7ffb08c144a2

## GFXAAMD_MtlFunctionHandle : _MTLFunctionHandle

- address: 0x7ffb434b2968  ro: 0x7ffb4130be18
- instance size: 64  ivar start: 32  flags: 0x10
  ivar _amd : {AMD_MtlFunctionHandleMemberRec="gpuAddress"Q} @ 32 (size 8)
  ivar _functionType : Q @ 40 (size 8)
  ivar _name : @"NSString" @ 48 (size 8)
  ivar _device : @"<MTLDevice>" @ 56 (size 8)
  property functionType : TQ,R,V_functionType
  property name : T@"NSString",R,V_name
  property device : T@"<MTLDevice>",R,V_device
  instance methods (5):
    - dealloc  : v16@0:8  imp=0x7ffb08c9c1f6
    - name  : @16@0:8  imp=0x7ffb08c9c236
    - device  : @16@0:8  imp=0x7ffb08c9c247
    - functionType  : Q16@0:8  imp=0x7ffb08c9c225
    - initWithFunctionType:name:device:  : @40@0:8Q16@24@32  imp=0x7ffb08c9c18e

## GFXAAMD_MtlHeap : MTLIOAccelHeap

- address: 0x7ffb434b28c8  ro: 0x7ffb4130b260
- instance size: 196  ivar start: 184  flags: 0x10
  ivar m_members : {AMD_HeapMembers="baseAlign"I"renderTargetId"S"flags"(?="bits"I""{?="placementHeap"b1"rtidValid"b1"reserved"b30})} @ 184 (size 12)
  property unfilteredResourceOptions : TQ,R
  property gpuAddress : TQ,?,R,N
  property protectionOptions : TQ,?,R,N
  property memoryPoolId : TQ,R,N
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property storageMode : TQ,R
  property cpuCacheMode : TQ,R
  property hazardTrackingMode : TQ,R
  property resourceOptions : TQ,R
  property size : TQ,R
  property usedSize : TQ,R
  property currentAllocatedSize : TQ,R
  property type : Tq,R
  property allocatedSize : TQ,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (6):
    - newBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ffb08c93cf3
    - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ffb08c93d74
    - setPurgeableState:  : Q24@0:8Q16  imp=0x7ffb08c93f74
    - newBufferWithLength:options:atOffset:  : @40@0:8Q16Q24Q32  imp=0x7ffb08c93ed1
    - newTextureWithDescriptor:atOffset:  : @32@0:8@16Q24  imp=0x7ffb08c93f52
    - initInternalWithDevice:withDescriptor:  : @32@0:8@16@24  imp=0x7ffb08c93b14

## GFXAAMD_MtlIndirectArgumentBufferEncoder : MTLIOAccelIndirectArgumentEncoder

- address: 0x7ffb434b2148  ro: 0x7ffb41301c48
- instance size: 96  ivar start: 40  flags: 0x10
  ivar _amd : {AMD_MtlIndirectArgumentBufferEncoderMembers="IABBuffer"@"GFXAAMD_MtlBuffer""IABoffset"Q"layout"^{AMD_IndirectArgumentBufferLayoutMembers}"encodedLength"Q"usingHardwareRT"b1"unused"b31} @ 40 (size 40)
  ivar m_encodedLength : Q @ 80 (size 8)
  ivar m_alignment : Q @ 88 (size 8)
  property encodedLength : TQ,R,Vm_encodedLength
  property alignment : TQ,R,Vm_alignment
  property layout : T@"_MTLIndirectArgumentBufferLayout",R,N
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (26):
    - setRenderPipelineState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08bfbcc7
    - alignment  : Q16@0:8  imp=0x7ffb08bfc362
    - constantDataAtIndex:  : ^v24@0:8Q16  imp=0x7ffb08bfbffd
    - encodedLength  : Q16@0:8  imp=0x7ffb08bfc351
    - setAccelerationStructure:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08bfc155
    - setArgumentBuffer:offset:  : v32@0:8@16Q24  imp=0x7ffb08bfbcb1
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08bfbe9e
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08bfbeb8
    - setComputePipelineState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08bfbd35
    - setComputePipelineStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08bfbd4c
    - setIndirectCommandBuffer:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08bfbda3
    - setIndirectCommandBuffers:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08bfbe0b
    - setIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08bfc32d
    - setIntersectionFunctionTable:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08bfc1b3
    - setIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08bfc33f
    - setIntersectionFunctionTables:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08bfc24c
    - setRenderPipelineStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08bfbcde
    - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08bfbf8f
    - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08bfbfa6
    - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08bfbf21
    - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08bfbf38
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08bfc131
    - setVisibleFunctionTable:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08bfc045
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08bfc143
    - setVisibleFunctionTables:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08bfc0a5
    - initWithLayout:device:  : @32@0:8@16@24  imp=0x7ffb08bfbbec

## GFXAAMD_MtlIndirectArgumentBufferLayout : _MTLIndirectArgumentBufferLayout

- address: 0x7ffb434b20f8  ro: 0x7ffb41301990
- instance size: 64  ivar start: 16  flags: 0x14
  ivar m_members : {AMD_IndirectArgumentBufferLayoutMembers="layoutMap"{vector<AMD_IndirectArgumentBufferLayoutMembersRec, std::allocator<AMD_IndirectArgumentBufferLayoutMembersRec>>="__begin_"^{AMD_IndirectArgumentBufferLayoutMembersRec}"__end_"^{AMD_IndirectArgumentBufferLayoutMembersRec}"__end_cap_"{__compressed_pair<AMD_IndirectArgumentBufferLayoutMembersRec *, std::allocator<AMD_IndirectArgumentBufferLayoutMembersRec>>="__value_"^{AMD_IndirectArgumentBufferLayoutMembersRec}}}} @ 16 (size 24)
  ivar m_bufferLayoutMatchesFrontEndLayout : c @ 40 (size 1)
  ivar m_encodedLength : Q @ 48 (size 8)
  ivar m_alignment : Q @ 56 (size 8)
  property bufferLayoutMatchesFrontEndLayout : Tc,R,Vm_bufferLayoutMatchesFrontEndLayout
  property encodedLength : TQ,R,Vm_encodedLength
  property alignment : TQ,R,Vm_alignment
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (19):
    - dealloc  : v16@0:8  imp=0x7ffb08bfb481
    - init  : @16@0:8  imp=0x7ffb08bfb424
    - .cxx_destruct  : v16@0:8  imp=0x7ffb08bfbba6
    - .cxx_construct  : @16@0:8  imp=0x7ffb08bfbbca
    - alignment  : Q16@0:8  imp=0x7ffb08bfbb95
    - encodedLength  : Q16@0:8  imp=0x7ffb08bfbb84
    - bufferLayoutMatchesFrontEndLayout  : c16@0:8  imp=0x7ffb08bfbb73
    - constantOffsetAtIndex:  : Q24@0:8Q16  imp=0x7ffb08bfbb4a
    - uniqueIdentifierForComputePipelineAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ffb08bfb911
    - uniqueIdentifierForIndirectCommandBufferAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ffb08bfb9da
    - uniqueIdentifierForInstanceAccelerationStructureAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ffb08bfbab7
    - uniqueIdentifierForIntersectionFunctionTableAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ffb08bfb997
    - uniqueIdentifierForPrimitiveAccelerationStructureAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ffb08bfba1d
    - uniqueIdentifierForRenderPipelineAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ffb08bfb88b
    - uniqueIdentifierForSamplerAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ffb08bfb8ce
    - uniqueIdentifierForTextureAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ffb08bfb848
    - uniqueIdentifierForVisibleFunctionTableAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ffb08bfb954
    - virtualAddressForBufferAtIndex:inIndirectArgumentBuffer:atOffset:  : ^v40@0:8Q16@24Q32  imp=0x7ffb08bfb805
    - buildLayoutfromStructType:  : v24@0:8@16  imp=0x7ffb08bfb4c0

## GFXAAMD_MtlIndirectCmdBuffer : MTLIOAccelIndirectCommandBuffer

- address: 0x7ffb434b2238  ro: 0x7ffb41302d90
- instance size: 680  ivar start: 400  flags: 0x10
  ivar _amdIcb : {AMD_IndirectCmdBufferMembers="flags"{?="setsPso"b1"setsBuffers"b1"usesTess"b1"iaMultiVgtIsConst"b1"noPrimReset"b1"noVgtReuseOff"b1"isRsrcIndexReserved"b1"unused"b25}"IA_MULTI_VGT"I"numOptRanges"C"optimizeRanges"[3{?="dwordOffset"C"dwordCount"C}]"resetCmdInfo"{?="byteOffset"S"numDwords"S"dwords"[52I]}"rsrcIndex"Q"device"@"GFXAAMD_MtlDevice""initCmdsFunc"^?"resetCmdsFunc"^?"resetCmdsFromGPUFunc"^?"cmdClass"#} @ 400 (size 280)
  property uniqueIdentifier : TQ,R
  property resourceIndex : TQ,R,N
  property size : TQ,R
  property gpuResourceID : T{MTLResourceID=Q},R
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property cpuCacheMode : TQ,R
  property storageMode : TQ,R
  property hazardTrackingMode : TQ,R
  property resourceOptions : TQ,R
  property heap : T@"<MTLHeap>",R
  property heapOffset : TQ,R
  property allocatedSize : TQ,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  property gpuAddress : TQ,?,R,N
  property gpuHandle : TQ,R
  instance methods (9):
    - dealloc  : v16@0:8  imp=0x7ffb08bfe3fa
    - uniqueIdentifier  : Q16@0:8  imp=0x7ffb08bfe34a
    - resetWithRange:  : v32@0:8{_NSRange=QQ}16  imp=0x7ffb08bfe392
    - indirectComputeCommandAtIndex:  : @24@0:8Q16  imp=0x7ffb08bfdf6f
    - indirectRenderCommandAtIndex:  : @24@0:8Q16  imp=0x7ffb08bfde6b
    - resourceIndex  : Q16@0:8  imp=0x7ffb08bfe35f
    - supportDynamicAttributeStride  : c16@0:8  imp=0x7ffb08bfde63
    - initializeCommands  : v16@0:8  imp=0x7ffb08bfe374
    - initWithDescriptor:device:maxCount:options:hwlICBInfo:  : @56@0:8@16@24Q32Q40r^{?=#^?^?^?^?^?}48  imp=0x7ffb08bfe07c

## GFXAAMD_MtlIntersectionFunctionTable : MTLIOAccelIntersectionFunctionTable

- address: 0x7ffb434b2a08  ro: 0x7ffb4130bfa0
- instance size: 352  ivar start: 328  flags: 0x10
  ivar _amd : {AMD_MtlFunctionTableRec="numFunctions"I"rsrcIndex"Q"isRsrcIndexReserved"b1"reserved"b31} @ 328 (size 24)
  instance methods (15):
    - dealloc  : v16@0:8  imp=0x7ffb08c9cb11
    - uniqueIdentifier  : Q16@0:8  imp=0x7ffb08c9c9a2
    - bufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb08c9c974
    - resourceIndex  : Q16@0:8  imp=0x7ffb08c9c990
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08c9cc07
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08c9cc19
    - setFunction:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08c9cb51
    - setFunctions:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08c9cb60
    - setOpaqueCurveIntersectionFunctionWithSignature:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08c9cbbd
    - setOpaqueCurveIntersectionFunctionWithSignature:withRange:  : v40@0:8Q16{_NSRange=QQ}24  imp=0x7ffb08c9cbf4
    - setOpaqueTriangleIntersectionFunctionWithSignature:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08c9cb73
    - setOpaqueTriangleIntersectionFunctionWithSignature:withRange:  : v40@0:8Q16{_NSRange=QQ}24  imp=0x7ffb08c9cbaa
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08c9cc2f
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08c9cc3e
    - initWithDevice:descriptor:  : @32@0:8@16@24  imp=0x7ffb08c9c9b4

## GFXAAMD_MtlTexture : MTLIOAccelTexture

- address: 0x7ffb434b3228  ro: 0x7ffb41312f28
- instance size: 712  ivar start: 536  flags: 0x10
  ivar m_members : {AMD_TextureMembersRec="mipHeaders"^{ATIMipmapBufferHeader}"fMaskInfo"^{AMD_TextureFMaskInfoRec}"cMaskInfo"^{AMD_TextureCMaskInfoRec}"dccInfo"^{AMD_TextureDccInfoRec}"hTileInfo"^{AMD_TextureHTileInfoRec}"compressionMgr"^{AMD_CompressionMgrRec}"dcnDccMaskRamInfo"^{_UBM_MASKRAMINFO}"apiLayerData"^v"params"{AMD_TextureParamsRec=""{?="samplesLog2"b3"hasStencilMipHeaders"b1"sRGB"b1"isTexView"b1"isTcCompatible"b1"swizzleMode"b6"epitchIsHeight"b1"stencilEpitchIsHeight"b1"stencilMipHeaderIdx"b5"stencilViewFromCombinedDepthStencil"b1"shaderRead"b1"shaderWrite"b1"renderTarget"b1"pixelFormatView"b1"canDeferExpand"b1"expandOnTexBind"b1"useDbForFastClear"b1"is24to32f"b1"isCube"b1"isCubeArray"b1"canDeferSync"b1"reserved"b32"isShared"b1"bppExpandLog2"b3"finalizeIfWritten"b1"depthStencil"b1"hasCustomPitch"b1"pad0"b25}"texType"Q"width"I"height"I"depth"S"mipChainPitch"S"mipChainHeight"S"mipChainLevel"S"firstMipIdInTail"I"stencilMipChainPitch"S"stencilMipChainHeight"S"stencilOffset"Q"baseAlign"I"viewBaseSlice"S"viewLastSlice"S"viewBaseLevel"C"viewLastLevel"C"atiFormat"C"viewNumLevels"C"pipeBankXor"I"renderTargetId"S}"retilePso"@"GFXAAMD_MtlComputePipelineState""retileParamBytes"^v"retileParamNumBytes"I"retileDispatchX"S"retileDispatchY"S"resourceIndex"I"isRsrcIndexReserved"b1"reserved"b31} @ 536 (size 176)
  property uniqueIdentifier : TQ,R
  property resourceIndex : TQ,R,N
  property isSparse : Tc,R
  property iosurface : T^{__IOSurface=},R
  property iosurfacePlane : TQ,R
  property rotation : TQ,R
  property isCompressed : Tc,R
  property compressionFeedback : Tq,R
  property gpuAddress : TQ,?,R,N
  property swizzleKey : TI,R
  property numFaces : TQ,R
  property isDrawable : Tc,R
  property sparseSurfaceDefaultValue : TQ,?,R
  property compressionFootprint : TQ,R,N
  property colorSpaceConversionMatrix : TQ,R,N
  property gpuHandle : TQ,R
  property rootResource : T@"<MTLResource>",R
  property parentTexture : T@"<MTLTexture>",R
  property parentRelativeLevel : TQ,R
  property parentRelativeSlice : TQ,R
  property buffer : T@"<MTLBuffer>",R
  property bufferOffset : TQ,R
  property bufferBytesPerRow : TQ,R
  property textureType : TQ,R
  property pixelFormat : TQ,R
  property width : TQ,R
  property height : TQ,R
  property depth : TQ,R
  property mipmapLevelCount : TQ,R
  property sampleCount : TQ,R
  property arrayLength : TQ,R
  property usage : TQ,R
  property shareable : Tc,R,GisShareable
  property framebufferOnly : Tc,R,GisFramebufferOnly
  property firstMipmapInTail : TQ,?,R
  property tailSizeInBytes : TQ,?,R
  property allowGPUOptimizedContents : Tc,R
  property compressionType : Tq,R
  property gpuResourceID : T{MTLResourceID=Q},R
  property remoteStorageTexture : T@"<MTLTexture>",R
  property swizzle : T{?=CCCC},R,N
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property cpuCacheMode : TQ,R
  property storageMode : TQ,R
  property hazardTrackingMode : TQ,R
  property resourceOptions : TQ,R
  property heap : T@"<MTLHeap>",R
  property heapOffset : TQ,R
  property allocatedSize : TQ,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  property responsibleProcess : Ti
  property allocationID : TQ,R
  property protectionOptions : TQ,R
  property unfilteredResourceOptions : TQ,R
  instance methods (26):
    - dealloc  : v16@0:8  imp=0x7ffb08d65677
    - uniqueIdentifier  : Q16@0:8  imp=0x7ffb08d6151d
    - getBytes:bytesPerRow:bytesPerImage:fromRegion:mipmapLevel:slice:  : v104@0:8^v16Q24Q32{?={?=QQQ}{?=QQQ}}40Q88Q96  imp=0x7ffb08d60286
    - getBytes:bytesPerRow:fromRegion:mipmapLevel:  : v88@0:8^v16Q24{?={?=QQQ}{?=QQQ}}32Q80  imp=0x7ffb08d60a82
    - isSparse  : c16@0:8  imp=0x7ffb08d61531
    - newRemoteTextureViewForDevice:  : @24@0:8@16  imp=0x7ffb08d61539
    - newTextureViewWithPixelFormat:  : @24@0:8Q16  imp=0x7ffb08d61299
    - newTextureViewWithPixelFormat:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ffb08d612c8
    - newTextureViewWithPixelFormat:textureType:levels:slices:  : @64@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48  imp=0x7ffb08d61303
    - newTextureViewWithPixelFormat:textureType:levels:slices:resourceIndex:  : @72@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48Q64  imp=0x7ffb08d6138f
    - newTextureViewWithPixelFormat:textureType:levels:slices:swizzle:  : @68@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48{?=CCCC}64  imp=0x7ffb08d6141b
    - newTextureViewWithPixelFormat:textureType:levels:slices:swizzle:resourceIndex:  : @76@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48{?=CCCC}64Q68  imp=0x7ffb08d61492
    - replaceRegion:mipmapLevel:slice:withBytes:bytesPerRow:bytesPerImage:  : v104@0:8{?={?=QQQ}{?=QQQ}}16Q64Q72r^v80Q88Q96  imp=0x7ffb08d60cd7
    - replaceRegion:mipmapLevel:withBytes:bytesPerRow:  : v88@0:8{?={?=QQQ}{?=QQQ}}16Q64r^v72Q80  imp=0x7ffb08d6106a
    - resourceIndex  : Q16@0:8  imp=0x7ffb08d61509
    - setPurgeableState:  : Q24@0:8Q16  imp=0x7ffb08d6587c
    - initWithHeap:resource:offset:length:device:descriptor:  : @64@0:8@16@24Q32Q40@48@56  imp=0x7ffb08d62fe8
    - initWithTexture:pixelFormat:resourceIndex:  : @40@0:8@16Q24Q32  imp=0x7ffb08d616dc
    - initWithTexture:pixelFormat:textureType:levels:slices:swizzle:resourceIndex:  : @84@0:8@16Q24Q32{_NSRange=QQ}40{_NSRange=QQ}56{?=CCCC}72Q76  imp=0x7ffb08d61ab2
    - initIOAccelSurfaceBufferWithDevice:surface:buffer:  : @40@0:8@16Q24Q32  imp=0x7ffb08d6495f
    - initIOSurfaceWithDevice:descriptor:iosurface:plane:field:  : @48@0:8@16@24^{__IOSurface=}32I40I44  imp=0x7ffb08d6446a
    - initInternalWithDevice:descriptor:  : @32@0:8@16@24  imp=0x7ffb08d62006
    - initShareableWithDevice:descriptor:iosurface:plane:field:  : @48@0:8@16@24^{__IOSurface=}32I40I44  imp=0x7ffb08d64014
    - initTiledWithBuffer:descriptor:offset:rowBytes:  : @48@0:8@16@24Q32Q40  imp=0x7ffb08d64f1c
    - initWithBuffer:descriptor:offset:rowBytes:  : @48@0:8@16@24Q32Q40  imp=0x7ffb08d64b48
    - initWithSharedDevice:remoteStorageTexture:  : @32@0:8@16@24  imp=0x7ffb08d61dff

## GFXAAMD_MtlVideoCmdEncoder : _MTLCommandEncoder

- address: 0x7ffb434b2418  ro: 0x7ffb41304148
- instance size: 248  ivar start: 120  flags: 0x10
  ivar m_members : {AMD_MtlVideoCmdEncoderMembersRec="cmdBuffer"@"GFXAAMD_MtlCmdBuffer""hwCmdBufInfo"^{AMD_HwCmdBufInfoRec}"currentResources"[4{AMD_ResourceBindInfoRec="rsrc"@"MTLIOAccelResource""index"I"usageFlags"I}]"imageWidth"I"imageHeight"I"sessionId"I"feedBackIndex"I"taskId"I"qp"I"frameNumber"I"searchRangeX"I"searchRangeY"I"motionEstimationBuffer"@"MTLIOAccelResource"} @ 120 (size 128)
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (6):
    - endEncoding  : v16@0:8  imp=0x7ffb08c0d3a3
    - generateMotionVectorsForTexture:previousTexture:resultBuffer:bufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ffb08c0d1ca
    - setMotionEstimationPipeline:  : v24@0:8@16  imp=0x7ffb08c0d17e
    - updateFence:  : v24@0:8@16  imp=0x7ffb08c0d337
    - waitForFence:  : v24@0:8@16  imp=0x7ffb08c0d303
    - initWithCommandBuffer:  : @24@0:8@16  imp=0x7ffb08c0d053

## GFXAAMD_MtlVisibleFunctionTable : MTLIOAccelVisibleFunctionTable

- address: 0x7ffb434b29b8  ro: 0x7ffb4130bee8
- instance size: 344  ivar start: 320  flags: 0x10
  ivar _amd : {AMD_MtlFunctionTableRec="numFunctions"I"rsrcIndex"Q"isRsrcIndexReserved"b1"reserved"b31} @ 320 (size 24)
  property gpuAddress : TQ,R
  instance methods (14):
    - dealloc  : v16@0:8  imp=0x7ffb08c9c4de
    - uniqueIdentifier  : Q16@0:8  imp=0x7ffb08c9c298
    - bufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb08c9c258
    - gpuAddress  : Q16@0:8  imp=0x7ffb08c9c274
    - resourceIndex  : Q16@0:8  imp=0x7ffb08c9c286
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08c9c7b6
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08c9c80e
    - setFunction:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08c9c5b5
    - setFunctions:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08c9c60f
    - setValue:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08c9c6a5
    - setValue:withRange:  : v40@0:8Q16{_NSRange=QQ}24  imp=0x7ffb08c9c6dc
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08c9c89b
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08c9c8f6
    - initWithDevice:descriptor:  : @32@0:8@16@24  imp=0x7ffb08c9c2aa

## GFXAAmdMtlDevDriverControl : NSObject

- address: 0x7ffb434b2878  ro: 0x7ffb4130aac8
- instance size: 16  ivar start: 8  flags: 0x10
  ivar devDriver : ^{AMDMtlDevDriver={Device=@^{AMD_DeviceMembersRec}}{os_unfair_lock_s=I}@@@idIB} @ 8 (size 8)
  instance methods (3):
    - init  : @16@0:8  imp=0x7ffb08c91598
    - applicationWillTerminate:  : v24@0:8@16  imp=0x7ffb08c91615
    - setGPU:clockMode:withReply:  : v40@0:8@16@24@?32  imp=0x7ffb08c916c0

## GFXAAmdMtlRtLeakBufferDealloc : NSObject

- address: 0x7ffb434b2e18  ro: 0x7ffb4130e1c0
- instance size: 24  ivar start: 8  flags: 0x10
  ivar ptr : ^v @ 8 (size 8)
  ivar len : Q @ 16 (size 8)
  instance methods (1):
    - dealloc  : v16@0:8  imp=0x7ffb08cf19ea

# Protocols

## AMD_HWL_MtlCounterSet
  required_class (1):
      - allocCounterSets:  : @24@0:8@16  imp=0x7ffb08f97880

## AmdCLKSPIPrivateDevice
  required_instance (5):
      - getAMDMtlClkScale:memClkScale:  : v32@0:8^f16^f24  imp=0x7ffb08f97898
      - queryAMDMtlClk  : i16@0:8  imp=0x7ffb08f978a4
      - queryAMDMtlClkCaps  : @16@0:8  imp=0x7ffb08f978b0
      - setAMDMtlClk:  : B20@0:8i16  imp=0x7ffb08f978bc
      - setDefaultAMDMtlClk  : B16@0:8  imp=0x7ffb08f978c8

## AmdDevDriverSPIPrivateDevice
  required_instance (1):
      - queryGpuInfo  : @16@0:8  imp=0x7ffb08f978e0

## AmdIccDevice
  required_instance (4):
      - queryInfinityCacheSetting  : @16@0:8  imp=0x7ffb08f978f8
      - resetInfinityCacheControl  : v16@0:8  imp=0x7ffb08f97904
      - setInfinityCacheControl:  : c24@0:8@16  imp=0x7ffb08f97910
      - supportInfinityCacheControl  : c16@0:8  imp=0x7ffb08f9791c

## AmdPrivateCommandBuffer
  required_instance (1):
      - setQueryBuffer:  : v24@0:8@16  imp=0x7ffb08f97930

## AmdPrivateCommandEncoder
  required_instance (2):
      - dirtyTsQueryBuffer  : v16@0:8  imp=0x7ffb08f97948
      - getTimestampAtOffset:  : v24@0:8Q16  imp=0x7ffb08f97954

## AmdPrivateDevice
  required_instance (1):
      - getTimestampFrequency  : Q16@0:8  imp=0x7ffb08f97968

## AmdSPMPrivateCommandBuffer
  required_instance (4):
      - resetSPMSample:  : v24@0:8@16  imp=0x7ffb08f97980
      - pageOffSPMSample  : v16@0:8  imp=0x7ffb08f9798c
      - startSPMSample  : B16@0:8  imp=0x7ffb08f97998
      - stopSPMSample  : B16@0:8  imp=0x7ffb08f979a4

## AmdSPMSPIPrivateDevice
  required_instance (3):
      - finalizeSPM  : v16@0:8  imp=0x7ffb08f979b8
      - initSPMwithInterval:  : B20@0:8I16  imp=0x7ffb08f979c4
      - readSPMTrace  : @16@0:8  imp=0x7ffb08f979d0

## GFXAAMD_MtlIndirectCmd
  required_instance (1):
      - initWithBuffer:device:atIndex:  : @36@0:8@16@24I32  imp=0x7ffb08f979e8

## MPSExternalCNNConvolution
  optional_instance (3):
      - exportWeightsAndBiasesWithCommandBuffer:encoder:weights:weightsDataType:biases:predicationBuffer:predicationOffset:  : v68@0:8@16@24@32I40@44@52Q60  imp=0x7ffb08f9b5a8
      - reloadWeightsAndBiases:  : v24@0:8^{MPSPluginCNNConvolutionData=IiI^v^f^f^^{MPSCNNBatchNormParamsForInference}}16  imp=0x7ffb08f9b5b4
      - reloadWeightsAndBiasesWithCommandBuffer:encoder:weights:weightsDataType:biases:predicationBuffer:predicationOffset:  : v68@0:8@16@24@32I40@44@52Q60  imp=0x7ffb08f9b5c0

## MPSExternalCNNUnary
  optional_instance (1):
      - encodeBatchToCommandBuffer:computeCommandEncoder:options:pluginOptions:sourceTextures:sourceInfo:destinationTextures:destinationInfo:predicationBuffer:predicationOffset:  : Q96@0:8@16@24Q32Q40@48r^{?=QQ{?=qqq}{?=qqq}QQ}56@64r^{?=QQQ{?={?=QQQ}{?=QQQ}}Q}72@80Q88  imp=0x7ffb08f9b5d8

## MPSExternalMatrixMultiplication
  optional_instance (2):
      - encodeToCommandBuffer:encoder:options:batchSize:resultRows:resultColumns:interiorColumns:alpha:beta:A:aInfo:B:bInfo:C:cInfo:predicationBuffer:predicationOffset:  : Q152@0:8@16@24Q32Q40Q48Q56Q64d72d80@88r^{?=QQQI}96@104r^{?=QQQI}112@120r^{?=QQQI}128@136Q144  imp=0x7ffb08f9b5f0
      - encodeToCommandBuffer:encoder:options:batchSize:resultRows:resultColumns:interiorColumns:alpha:beta:A:aInfo:B:bInfo:C:cInfo:predicationBuffer:predicationOffset:transA:transB:  : Q160@0:8@16@24Q32Q40Q48Q56Q64d72d80@88r^{?=QQQI}96@104r^{?=QQQI}112@120r^{?=QQQI}128@136Q144c152c156  imp=0x7ffb08f9b5fc

## MPSExternalNDArrayBinary
  optional_instance (2):
      - encodeToCommandBuffer:encoder:options:pluginOptions:primaryBuffer:primaryInfo:secondaryBuffer:secondaryInfo:destinationBuffer:destinationInfo:padding:predicationBuffer:predicationOffset:  : Q120@0:8@16@24Q32Q40@48r^{?=Q[4i][4i]I}56@64r^{?=Q[4i][4i]I}72@80r^{?=Q[4i][4i]I}88r^{?=QQQQQQ}96@104Q112  imp=0x7ffb08f9b610
      - encodeToCommandBuffer:encoder:options:pluginOptions:primaryBuffer:primaryInfo:secondaryBuffer:secondaryInfo:destinationBuffer:destinationInfo:predicationBuffer:predicationOffset:  : Q112@0:8@16@24Q32Q40@48r^{?=Q[4i][4i]I}56@64r^{?=Q[4i][4i]I}72@80r^{?=Q[4i][4i]I}88@96Q104  imp=0x7ffb08f9b61c

## MPSExternalNDArrayBinaryGradient
  optional_instance (4):
      - encodePrimaryGradientToCommandBuffer:encoder:options:pluginOptions:primaryBuffer:primaryInfo:secondaryBuffer:secondaryInfo:gradientBuffer:gradientInfo:destination:destinationInfo:accumulate:predicationBuffer:predicationOffset:  : Q132@0:8@16@24Q32Q40@48r^{?=Q[4i][4i]I}56@64r^{?=Q[4i][4i]I}72@80r^{?=Q[4i][4i]I}88@96r^{?=Q[4i][4i]I}104c112@116Q124  imp=0x7ffb08f9b630
      - encodePrimaryGradientToCommandBuffer:encoder:options:pluginOptions:primaryBuffer:primaryInfo:secondaryBuffer:secondaryInfo:gradientBuffer:gradientInfo:destination:destinationInfo:padding:accumulate:predicationBuffer:predicationOffset:  : Q140@0:8@16@24Q32Q40@48r^{?=Q[4i][4i]I}56@64r^{?=Q[4i][4i]I}72@80r^{?=Q[4i][4i]I}88@96r^{?=Q[4i][4i]I}104r^{?=QQQQQQ}112c120@124Q132  imp=0x7ffb08f9b63c
      - encodeSecondaryGradientToCommandBuffer:encoder:options:pluginOptions:primaryBuffer:primaryInfo:secondaryBuffer:secondaryInfo:gradientBuffer:gradientInfo:destination:destinationInfo:accumulate:predicationBuffer:predicationOffset:  : Q132@0:8@16@24Q32Q40@48r^{?=Q[4i][4i]I}56@64r^{?=Q[4i][4i]I}72@80r^{?=Q[4i][4i]I}88@96r^{?=Q[4i][4i]I}104c112@116Q124  imp=0x7ffb08f9b648
      - encodeSecondaryGradientToCommandBuffer:encoder:options:pluginOptions:primaryBuffer:primaryInfo:secondaryBuffer:secondaryInfo:gradientBuffer:gradientInfo:destination:destinationInfo:padding:accumulate:predicationBuffer:predicationOffset:  : Q140@0:8@16@24Q32Q40@48r^{?=Q[4i][4i]I}56@64r^{?=Q[4i][4i]I}72@80r^{?=Q[4i][4i]I}88@96r^{?=Q[4i][4i]I}104r^{?=QQQQQQ}112c120@124Q132  imp=0x7ffb08f9b654

## MPSExternalNDArrayConvolution2D

## MPSExternalNDArrayConvolution2DGradient
  optional_instance (2):
      - encodePrimaryGradientToCommandBuffer:encoder:options:pluginOptions:primary:primaryInfo:secondary:secondaryInfo:gradient:gradientInfo:destination:destinationInfo:accumulate:predicationBuffer:predicationOffset:  : Q132@0:8@16@24Q32Q40@48r^{?=Q[4i][4i]I}56@64r^{?=Q[4i][4i]I}72@80r^{?=Q[4i][4i]I}88@96r^{?=Q[4i][4i]I}104c112@116Q124  imp=0x7ffb08f9b668
      - encodeSecondaryGradientToCommandBuffer:encoder:options:pluginOptions:primary:primaryInfo:secondary:secondaryInfo:gradient:gradientInfo:destination:destinationInfo:accumulate:predicationBuffer:predicationOffset:  : Q132@0:8@16@24Q32Q40@48r^{?=Q[4i][4i]I}56@64r^{?=Q[4i][4i]I}72@80r^{?=Q[4i][4i]I}88@96r^{?=Q[4i][4i]I}104c112@116Q124  imp=0x7ffb08f9b674

## MPSExternalPluginBase
  required_instance (3):
      - initWithDevice:  : @24@0:8@16  imp=0x7ffb08f97a00
      - device  : @16@0:8  imp=0x7ffb08f97a0c
      - maxBatchSize  : Q16@0:8  imp=0x7ffb08f97a18

## MPSPlugin

## MTLAccelerationStructure
  required_instance (2):
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ffb08f97a30
      - size  : Q16@0:8  imp=0x7ffb08f97a3c
  property size : TQ,R,N
  property gpuResourceID : T{MTLResourceID=Q},R

## MTLAccelerationStructureCommandEncoder
  required_instance (14):
      - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ffb08f97a50
      - buildAccelerationStructure:descriptor:scratchBuffer:scratchBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ffb08f97a5c
      - copyAccelerationStructure:toAccelerationStructure:  : v32@0:8@16@24  imp=0x7ffb08f97a68
      - copyAndCompactAccelerationStructure:toAccelerationStructure:  : v32@0:8@16@24  imp=0x7ffb08f97a74
      - refitAccelerationStructure:descriptor:destination:scratchBuffer:scratchBufferOffset:  : v56@0:8@16@24@32@40Q48  imp=0x7ffb08f97a80
      - refitAccelerationStructure:descriptor:destination:scratchBuffer:scratchBufferOffset:options:  : v64@0:8@16@24@32@40Q48Q56  imp=0x7ffb08f97a8c
      - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb08f97a98
      - updateFence:  : v24@0:8@16  imp=0x7ffb08f97aa4
      - useHeap:  : v24@0:8@16  imp=0x7ffb08f97ab0
      - useResource:usage:  : v32@0:8@16Q24  imp=0x7ffb08f97abc
      - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ffb08f97ac8
      - waitForFence:  : v24@0:8@16  imp=0x7ffb08f97ad4
      - writeCompactedAccelerationStructureSize:toBuffer:offset:  : v40@0:8@16@24Q32  imp=0x7ffb08f97ae0
      - writeCompactedAccelerationStructureSize:toBuffer:offset:sizeDataType:  : v48@0:8@16@24Q32Q40  imp=0x7ffb08f97aec

## MTLAccelerationStructureCommandEncoderSPI
  required_instance (12):
      - serializeAccelerationStructure:toBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb08f97b00
      - deserializeAccelerationStructure:fromBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb08f97b0c
      - deserializeAccelerationStructure:primitiveAccelerationStructures:fromBuffer:serializedBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ffb08f97b18
      - deserializeInstanceAccelerationStructure:primitiveAccelerationStructures:fromBuffer:serializedBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ffb08f97b24
      - deserializePrimitiveAccelerationStructure:fromBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb08f97b30
      - serializeInstanceAccelerationStructure:primitiveAccelerationStructures:toBuffer:serializedBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ffb08f97b3c
      - serializePrimitiveAccelerationStructure:toBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb08f97b48
      - writeDeserializedAccelerationStructureSize:serializedOffset:toBuffer:sizeBufferOffset:  : v48@0:8@16Q24@32Q40  imp=0x7ffb08f97b54
      - writeDeserializedPrimitiveAccelerationStructureSizes:serializedOffset:toBuffer:sizesBufferOffset:  : v48@0:8@16Q24@32Q40  imp=0x7ffb08f97b60
      - writeGeometryOfAccelerationStructure:toBuffer:geometryBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb08f97b6c
      - writeGeometrySizeOfAccelerationStructure:toBuffer:sizeBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb08f97b78
      - writeSerializedAccelerationStructureSize:toBuffer:sizeBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb08f97b84
  optional_instance (8):
      - deserializeInstanceAccelerationStructure:primitiveAccelerationStructures:fromBuffer:serializedBufferOffset:withDescriptor:  : v56@0:8@16@24@32Q40@48  imp=0x7ffb08f9b688
      - deserializePrimitiveAccelerationStructure:fromBuffer:serializedBufferOffset:withDescriptor:  : v48@0:8@16@24Q32@40  imp=0x7ffb08f9b694
      - writeAccelerationStructureSerializationData:toBuffer:offset:  : v40@0:8@16@24Q32  imp=0x7ffb08f9b6a0
      - writeAccelerationStructureTraversalDepth:toBuffer:offset:  : v40@0:8@16@24Q32  imp=0x7ffb08f9b6ac
      - writeGenericBVHStructureOfAccelerationStructure:headerBuffer:headerBufferOffset:innerNodeBuffer:innerNodeBufferOffset:leafNodeBuffer:leafNodeBufferOffset:primitiveBuffer:primitiveBufferOffset:geometryBuffer:geometryOffset:instanceTransformBuffer:instanceTransformOffset:  : v120@0:8@16@24Q32@40Q48@56Q64@72Q80@88Q96@104Q112  imp=0x7ffb08f9b6b8
      - writeGenericBVHStructureOfAccelerationStructure:into:  : c32@0:8@16@24  imp=0x7ffb08f9b6c4
      - writeGenericBVHStructureSizesOfAccelerationStructure:into:  : c32@0:8@16@24  imp=0x7ffb08f9b6d0
      - writeGenericBVHStructureSizesOfAccelerationStructure:toBuffer:sizesBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb08f9b6dc

## MTLAccelerationStructureSPI
  required_instance (6):
      - uniqueIdentifier  : Q16@0:8  imp=0x7ffb08f97b98
      - accelerationStructureUniqueIdentifier  : Q16@0:8  imp=0x7ffb08f97ba4
      - buffer  : @16@0:8  imp=0x7ffb08f97bb0
      - bufferOffset  : Q16@0:8  imp=0x7ffb08f97bbc
      - gpuHandle  : Q16@0:8  imp=0x7ffb08f97bc8
      - resourceIndex  : Q16@0:8  imp=0x7ffb08f97bd4
  optional_instance (2):
      - descriptor  : @16@0:8  imp=0x7ffb08f9b6f0
      - setDescriptor:  : v24@0:8@16  imp=0x7ffb08f9b6fc
  property uniqueIdentifier : TQ,R,N
  property accelerationStructureUniqueIdentifier : TQ,R,N
  property buffer : T@"<MTLBuffer>",R,N
  property bufferOffset : TQ,R,N
  property descriptor : T@"MTLAccelerationStructureDescriptor",?,&,N
  property resourceIndex : TQ,R,N
  property gpuHandle : TQ,R

## MTLAllocation
  required_instance (1):
      - allocatedSize  : Q16@0:8  imp=0x7ffb08f97be8
  property allocatedSize : TQ,R

## MTLBlitCommandEncoder
  required_instance (23):
      - synchronizeTexture:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ffb08f97c00
      - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v120@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96  imp=0x7ffb08f97c0c
      - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:options:  : v128@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96Q120  imp=0x7ffb08f97c18
      - copyFromBuffer:sourceOffset:toBuffer:destinationOffset:size:  : v56@0:8@16Q24@32Q40Q48  imp=0x7ffb08f97c24
      - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:  : v120@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112  imp=0x7ffb08f97c30
      - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:options:  : v128@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112Q120  imp=0x7ffb08f97c3c
      - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v136@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112  imp=0x7ffb08f97c48
      - copyFromTexture:sourceSlice:sourceLevel:toTexture:destinationSlice:destinationLevel:sliceCount:levelCount:  : v80@0:8@16Q24Q32@40Q48Q56Q64Q72  imp=0x7ffb08f97c54
      - copyFromTexture:toTexture:  : v32@0:8@16@24  imp=0x7ffb08f97c60
      - copyIndirectCommandBuffer:sourceRange:destination:destinationIndex:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ffb08f97c6c
      - fillBuffer:range:value:  : v44@0:8@16{_NSRange=QQ}24C40  imp=0x7ffb08f97c78
      - generateMipmapsForTexture:  : v24@0:8@16  imp=0x7ffb08f97c84
      - optimizeContentsForCPUAccess:  : v24@0:8@16  imp=0x7ffb08f97c90
      - optimizeContentsForCPUAccess:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ffb08f97c9c
      - optimizeContentsForGPUAccess:  : v24@0:8@16  imp=0x7ffb08f97ca8
      - optimizeContentsForGPUAccess:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ffb08f97cb4
      - optimizeIndirectCommandBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb08f97cc0
      - resetCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb08f97ccc
      - resolveCounters:inRange:destinationBuffer:destinationOffset:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ffb08f97cd8
      - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb08f97ce4
      - synchronizeResource:  : v24@0:8@16  imp=0x7ffb08f97cf0
      - updateFence:  : v24@0:8@16  imp=0x7ffb08f97cfc
      - waitForFence:  : v24@0:8@16  imp=0x7ffb08f97d08
  optional_instance (2):
      - getTextureAccessCounters:region:mipLevel:slice:resetCounters:countersBuffer:countersBufferOffset:  : v108@0:8@16{?={?=QQQ}{?=QQQ}}24Q72Q80c88@92Q100  imp=0x7ffb08f9b710
      - resetTextureAccessCounters:region:mipLevel:slice:  : v88@0:8@16{?={?=QQQ}{?=QQQ}}24Q72Q80  imp=0x7ffb08f9b71c

## MTLBuffer
  required_instance (9):
      - length  : Q16@0:8  imp=0x7ffb08f97d20
      - didModifyRange:  : v32@0:8{_NSRange=QQ}16  imp=0x7ffb08f97d2c
      - addDebugMarker:range:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb08f97d38
      - contents  : ^v16@0:8  imp=0x7ffb08f97d44
      - gpuAddress  : Q16@0:8  imp=0x7ffb08f97d50
      - newRemoteBufferViewForDevice:  : @24@0:8@16  imp=0x7ffb08f97d5c
      - newTextureWithDescriptor:offset:bytesPerRow:  : @40@0:8@16Q24Q32  imp=0x7ffb08f97d68
      - remoteStorageBuffer  : @16@0:8  imp=0x7ffb08f97d74
      - removeAllDebugMarkers  : v16@0:8  imp=0x7ffb08f97d80
  property length : TQ,R
  property remoteStorageBuffer : T@"<MTLBuffer>",R
  property gpuAddress : TQ,R

## MTLCommandBuffer
  required_instance (39):
      - error  : @16@0:8  imp=0x7ffb08f97d98
      - GPUStartTime  : d16@0:8  imp=0x7ffb08f97da4
      - enqueue  : v16@0:8  imp=0x7ffb08f97db0
      - kernelStartTime  : d16@0:8  imp=0x7ffb08f97dbc
      - pushDebugGroup:  : v24@0:8@16  imp=0x7ffb08f97dc8
      - GPUEndTime  : d16@0:8  imp=0x7ffb08f97dd4
      - accelerationStructureCommandEncoder  : @16@0:8  imp=0x7ffb08f97de0
      - accelerationStructureCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f97dec
      - addCompletedHandler:  : v24@0:8@?16  imp=0x7ffb08f97df8
      - addScheduledHandler:  : v24@0:8@?16  imp=0x7ffb08f97e04
      - blitCommandEncoder  : @16@0:8  imp=0x7ffb08f97e10
      - blitCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f97e1c
      - commandQueue  : @16@0:8  imp=0x7ffb08f97e28
      - commit  : v16@0:8  imp=0x7ffb08f97e34
      - computeCommandEncoder  : @16@0:8  imp=0x7ffb08f97e40
      - computeCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f97e4c
      - computeCommandEncoderWithDispatchType:  : @24@0:8Q16  imp=0x7ffb08f97e58
      - device  : @16@0:8  imp=0x7ffb08f97e64
      - encodeSignalEvent:value:  : v32@0:8@16Q24  imp=0x7ffb08f97e70
      - encodeWaitForEvent:value:  : v32@0:8@16Q24  imp=0x7ffb08f97e7c
      - errorOptions  : Q16@0:8  imp=0x7ffb08f97e88
      - kernelEndTime  : d16@0:8  imp=0x7ffb08f97e94
      - label  : @16@0:8  imp=0x7ffb08f97ea0
      - logs  : @16@0:8  imp=0x7ffb08f97eac
      - parallelRenderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f97eb8
      - popDebugGroup  : v16@0:8  imp=0x7ffb08f97ec4
      - presentDrawable:  : v24@0:8@16  imp=0x7ffb08f97ed0
      - presentDrawable:afterMinimumDuration:  : v32@0:8@16d24  imp=0x7ffb08f97edc
      - presentDrawable:atTime:  : v32@0:8@16d24  imp=0x7ffb08f97ee8
      - renderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f97ef4
      - resourceStateCommandEncoder  : @16@0:8  imp=0x7ffb08f97f00
      - resourceStateCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f97f0c
      - retainedReferences  : c16@0:8  imp=0x7ffb08f97f18
      - setLabel:  : v24@0:8@16  imp=0x7ffb08f97f24
      - status  : Q16@0:8  imp=0x7ffb08f97f30
      - useResidencySet:  : v24@0:8@16  imp=0x7ffb08f97f3c
      - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ffb08f97f48
      - waitUntilCompleted  : v16@0:8  imp=0x7ffb08f97f54
      - waitUntilScheduled  : v16@0:8  imp=0x7ffb08f97f60
  property device : T@"<MTLDevice>",R
  property commandQueue : T@"<MTLCommandQueue>",R
  property retainedReferences : Tc,R
  property errorOptions : TQ,R
  property label : T@"NSString",C
  property kernelStartTime : Td,R
  property kernelEndTime : Td,R
  property logs : T@"<MTLLogContainer>",R
  property GPUStartTime : Td,R
  property GPUEndTime : Td,R
  property status : TQ,R
  property error : T@"NSError",R

## MTLCommandBufferSPI
  required_instance (19):
      - deadlineProfile  : @16@0:8  imp=0x7ffb08f97f78
      - addPurgedHeap:  : v24@0:8@16  imp=0x7ffb08f97f84
      - addPurgedResource:  : v24@0:8@16  imp=0x7ffb08f97f90
      - commitAndWaitUntilSubmittedWithDeadline:  : c24@0:8Q16  imp=0x7ffb08f97f9c
      - commitWithDeadline:  : v24@0:8Q16  imp=0x7ffb08f97fa8
      - encodeConditionalAbortEvent:  : v24@0:8@16  imp=0x7ffb08f97fb4
      - encodeDashboardFinalizeForResourceGroup:dashboard:value:forIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb08f97fc0
      - encodeDashboardFinalizeForResourceGroup:dashboard:values:indices:count:  : v56@0:8@16Q24r^Q32r^Q40Q48  imp=0x7ffb08f97fcc
      - encodeDashboardTagForResourceGroup:  : v24@0:8@16  imp=0x7ffb08f97fd8
      - encodeSignalEvent:value:agentMask:  : v40@0:8@16Q24Q32  imp=0x7ffb08f97fe4
      - isProfilingEnabled  : c16@0:8  imp=0x7ffb08f97ff0
      - presentDrawable:options:  : v32@0:8@16@24  imp=0x7ffb08f97ffc
      - profilingResults  : @16@0:8  imp=0x7ffb08f98008
      - setLogs:  : v24@0:8@16  imp=0x7ffb08f98014
      - setProfilingEnabled:  : v20@0:8c16  imp=0x7ffb08f98020
      - setResponsibleTaskIDs:count:  : v28@0:8r^I16I24  imp=0x7ffb08f9802c
      - setSharedIndirectionTable:  : v20@0:8c16  imp=0x7ffb08f98038
      - sharedIndirectionTable  : c16@0:8  imp=0x7ffb08f98044
      - userDictionary  : @16@0:8  imp=0x7ffb08f98050
  optional_instance (32):
      - GPUStartTime  : d16@0:8  imp=0x7ffb08f9b730
      - kernelStartTime  : d16@0:8  imp=0x7ffb08f9b73c
      - setPrivateData:  : v24@0:8@16  imp=0x7ffb08f9b748
      - GPUEndTime  : d16@0:8  imp=0x7ffb08f9b754
      - doCorruptCBSPI:  : v20@0:8i16  imp=0x7ffb08f9b760
      - commitAndHold  : v16@0:8  imp=0x7ffb08f9b76c
      - commitAndWaitUntilSubmitted  : c16@0:8  imp=0x7ffb08f9b778
      - computeCommandEncoderWithDispatchType:substreamCount:  : @28@0:8Q16I24  imp=0x7ffb08f9b784
      - configWithCommandBufferDescriptor:  : v24@0:8@16  imp=0x7ffb08f9b790
      - debugBufferContentsWithLength:  : ^v24@0:8^Q16  imp=0x7ffb08f9b79c
      - debugCommandEncoder  : @16@0:8  imp=0x7ffb08f9b7a8
      - dropResourceGroups:count:  : v32@0:8r^@16Q24  imp=0x7ffb08f9b7b4
      - encodeCacheHintFinalize:resourceGroups:count:  : v40@0:8Q16r^@24Q32  imp=0x7ffb08f9b7c0
      - encodeCacheHintTag:resourceGroups:count:  : v40@0:8Q16r^@24Q32  imp=0x7ffb08f9b7cc
      - encodeSignalEventScheduled:value:  : v32@0:8@16Q24  imp=0x7ffb08f9b7d8
      - encodeWaitForEvent:value:timeout:  : v36@0:8@16Q24I32  imp=0x7ffb08f9b7e4
      - getListIndex  : Q16@0:8  imp=0x7ffb08f9b7f0
      - globalTraceObjectID  : Q16@0:8  imp=0x7ffb08f9b7fc
      - kernelEndTime  : d16@0:8  imp=0x7ffb08f9b808
      - privateData  : @16@0:8  imp=0x7ffb08f9b814
      - privateDataOffset  : Q16@0:8  imp=0x7ffb08f9b820
      - privateLoggingBuffer  : @16@0:8  imp=0x7ffb08f9b82c
      - protectionOptions  : Q16@0:8  imp=0x7ffb08f9b838
      - sampledComputeCommandEncoderWithDescriptor:programInfoBuffer:capacity:  : @40@0:8@16^(?={?=b8b24IQQ}{?=b8b24IQQ})24Q32  imp=0x7ffb08f9b844
      - sampledComputeCommandEncoderWithDispatchType:programInfoBuffer:capacity:  : @40@0:8Q16^(?={?=b8b24IQQ}{?=b8b24IQQ})24Q32  imp=0x7ffb08f9b850
      - sampledComputeCommandEncoderWithProgramInfoBuffer:capacity:  : @32@0:8^(?={?=b8b24IQQ}{?=b8b24IQQ})16Q24  imp=0x7ffb08f9b85c
      - sampledRenderCommandEncoderWithDescriptor:programInfoBuffer:capacity:  : @40@0:8@16^(?={?=b8b24IQQ}{?=b8b24IQQ})24Q32  imp=0x7ffb08f9b868
      - setPrivateDataOffset:  : v24@0:8Q16  imp=0x7ffb08f9b874
      - setPrivateLoggingBuffer:  : v24@0:8@16  imp=0x7ffb08f9b880
      - setProtectionOptions:  : v24@0:8Q16  imp=0x7ffb08f9b88c
      - setResourceGroups:count:  : v32@0:8r^@16Q24  imp=0x7ffb08f9b898
      - videoCommandEncoder  : @16@0:8  imp=0x7ffb08f9b8a4
  property listIndex : TQ,?,R,N,GgetListIndex
  property profilingEnabled : Tc,GisProfilingEnabled
  property profilingResults : T@"NSDictionary",R
  property userDictionary : T@"NSMutableDictionary",R,N
  property kernelStartTime : Td,?,R
  property kernelEndTime : Td,?,R
  property GPUStartTime : Td,?,R
  property GPUEndTime : Td,?,R
  property globalTraceObjectID : TQ,?,R
  property privateData : T@"<MTLBuffer>",?
  property privateDataOffset : TQ,?
  property privateLoggingBuffer : T@"<MTLBuffer>",?
  property sharedIndirectionTable : Tc,N
  property deadlineProfile : T@"<MTLDeadlineProfile>",R,&

## MTLCommandEncoder
  required_instance (7):
      - pushDebugGroup:  : v24@0:8@16  imp=0x7ffb08f98068
      - device  : @16@0:8  imp=0x7ffb08f98074
      - endEncoding  : v16@0:8  imp=0x7ffb08f98080
      - insertDebugSignpost:  : v24@0:8@16  imp=0x7ffb08f9808c
      - label  : @16@0:8  imp=0x7ffb08f98098
      - popDebugGroup  : v16@0:8  imp=0x7ffb08f980a4
      - setLabel:  : v24@0:8@16  imp=0x7ffb08f980b0
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C

## MTLCommandEncoderSPI
  required_instance (1):
      - endEncodingAndRetrieveProgramAddressTable  : @16@0:8  imp=0x7ffb08f980c8

## MTLCommandQueue
  required_instance (11):
      - addResidencySet:  : v24@0:8@16  imp=0x7ffb08f980e0
      - addResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ffb08f980ec
      - commandBuffer  : @16@0:8  imp=0x7ffb08f980f8
      - commandBufferWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f98104
      - commandBufferWithUnretainedReferences  : @16@0:8  imp=0x7ffb08f98110
      - device  : @16@0:8  imp=0x7ffb08f9811c
      - insertDebugCaptureBoundary  : v16@0:8  imp=0x7ffb08f98128
      - label  : @16@0:8  imp=0x7ffb08f98134
      - removeResidencySet:  : v24@0:8@16  imp=0x7ffb08f98140
      - removeResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ffb08f9814c
      - setLabel:  : v24@0:8@16  imp=0x7ffb08f98158
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R

## MTLCommandQueueSPI
  required_instance (25):
      - finish  : v16@0:8  imp=0x7ffb08f98170
      - completionQueue  : @16@0:8  imp=0x7ffb08f9817c
      - disableCrossQueueHazardTracking  : c16@0:8  imp=0x7ffb08f98188
      - setGPUPriority:  : c24@0:8Q16  imp=0x7ffb08f98194
      - backgroundTrackingPID  : i16@0:8  imp=0x7ffb08f981a0
      - commitQueue  : @16@0:8  imp=0x7ffb08f981ac
      - commitSynchronously  : c16@0:8  imp=0x7ffb08f981b8
      - commitsWithQoS  : c16@0:8  imp=0x7ffb08f981c4
      - executionEnabled  : c16@0:8  imp=0x7ffb08f981d0
      - getBackgroundGPUPriority  : Q16@0:8  imp=0x7ffb08f981dc
      - getGPUPriority  : Q16@0:8  imp=0x7ffb08f981e8
      - isOpenGLQueue  : c16@0:8  imp=0x7ffb08f981f4
      - isProfilingEnabled  : c16@0:8  imp=0x7ffb08f98200
      - maxCommandBufferCount  : Q16@0:8  imp=0x7ffb08f9820c
      - qosLevel  : Q16@0:8  imp=0x7ffb08f98218
      - setBackgroundGPUPriority:  : c24@0:8Q16  imp=0x7ffb08f98224
      - setBackgroundGPUPriority:offset:  : c28@0:8Q16S24  imp=0x7ffb08f98230
      - setBackgroundTrackingPID:  : v20@0:8i16  imp=0x7ffb08f9823c
      - setCompletionQueue:  : v24@0:8@16  imp=0x7ffb08f98248
      - setExecutionEnabled:  : v20@0:8c16  imp=0x7ffb08f98254
      - setGPUPriority:offset:  : c28@0:8Q16S24  imp=0x7ffb08f98260
      - setProfilingEnabled:  : v20@0:8c16  imp=0x7ffb08f9826c
      - setSkipRender:  : v20@0:8c16  imp=0x7ffb08f98278
      - setSubmissionQueue:  : v24@0:8@16  imp=0x7ffb08f98284
      - skipRender  : c16@0:8  imp=0x7ffb08f98290
  optional_instance (22):
      - StatOptions  : Q16@0:8  imp=0x7ffb08f9b8b8
      - setCounterInfo:  : v24@0:8@16  imp=0x7ffb08f9b8c4
      - setStatOptions:  : v24@0:8Q16  imp=0x7ffb08f9b8d0
      - StatLocations  : Q16@0:8  imp=0x7ffb08f9b8dc
      - setStatEnabled:  : v20@0:8c16  imp=0x7ffb08f9b8e8
      - addPerfSampleHandler:  : v24@0:8@?16  imp=0x7ffb08f9b8f4
      - availableCounters  : @16@0:8  imp=0x7ffb08f9b900
      - availableCountersAndDict  : @16@0:8  imp=0x7ffb08f9b90c
      - counterInfo  : @16@0:8  imp=0x7ffb08f9b918
      - dispatchAvailableCompletionNotifications  : v16@0:8  imp=0x7ffb08f9b924
      - getRequestedCounters  : @16@0:8  imp=0x7ffb08f9b930
      - getStatLocations  : Q16@0:8  imp=0x7ffb08f9b93c
      - getStatOptions  : Q16@0:8  imp=0x7ffb08f9b948
      - isStatEnabled  : c16@0:8  imp=0x7ffb08f9b954
      - numInternalSampleCounters  : Q16@0:8  imp=0x7ffb08f9b960
      - numRequestedCounters  : Q16@0:8  imp=0x7ffb08f9b96c
      - requestCounters:  : i24@0:8@16  imp=0x7ffb08f9b978
      - requestCounters:withIndex:  : i32@0:8@16Q24  imp=0x7ffb08f9b984
      - setNumInternalSampleCounters:  : v24@0:8Q16  imp=0x7ffb08f9b990
      - setNumRequestedCounters:  : v24@0:8Q16  imp=0x7ffb08f9b99c
      - setStatLocations:  : v24@0:8Q16  imp=0x7ffb08f9b9a8
      - subdivideCounterList:  : @24@0:8@16  imp=0x7ffb08f9b9b4
  property backgroundTrackingPID : Ti
  property maxCommandBufferCount : TQ,R
  property qosLevel : TQ,R
  property commitQueue : T@"NSObject<OS_dispatch_queue>",R
  property commitSynchronously : Tc,R
  property completionQueue : T@"NSObject<OS_dispatch_queue>",R
  property disableCrossQueueHazardTracking : Tc,R
  property skipRender : Tc
  property executionEnabled : Tc
  property isOpenGLQueue : Tc,R
  property commitsWithQoS : Tc,R
  property profilingEnabled : Tc,GisProfilingEnabled
  property StatEnabled : Tc,?,N,GisStatEnabled
  property StatOptions : TQ,?,N,GgetStatOptions
  property StatLocations : TQ,?,N,GgetStatLocations
  property numRequestedCounters : TQ,?,N,GnumRequestedCounters
  property numInternalSampleCounters : TQ,?,N,GnumInternalSampleCounters
  property counterInfo : T@"NSMutableDictionary",?,&,GcounterInfo

## MTLComputeCommandEncoder
  required_instance (39):
      - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ffb08f982a8
      - dispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb08f982b4
      - dispatchThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerThreadgroup:  : v56@0:8@16Q24{?=QQQ}32  imp=0x7ffb08f982c0
      - dispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb08f982cc
      - dispatchType  : Q16@0:8  imp=0x7ffb08f982d8
      - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb08f982e4
      - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb08f982f0
      - memoryBarrierWithResources:count:  : v32@0:8r^@16Q24  imp=0x7ffb08f982fc
      - memoryBarrierWithScope:  : v24@0:8Q16  imp=0x7ffb08f98308
      - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb08f98314
      - setAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08f98320
      - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08f9832c
      - setBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb08f98338
      - setBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08f98344
      - setBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffb08f98350
      - setBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ffb08f9835c
      - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08f98368
      - setBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb08f98374
      - setBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ffb08f98380
      - setComputePipelineState:  : v24@0:8@16  imp=0x7ffb08f9838c
      - setImageblockWidth:height:  : v32@0:8Q16Q24  imp=0x7ffb08f98398
      - setIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08f983a4
      - setIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08f983b0
      - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08f983bc
      - setSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb08f983c8
      - setSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb08f983d4
      - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08f983e0
      - setStageInRegion:  : v64@0:8{?={?=QQQ}{?=QQQ}}16  imp=0x7ffb08f983ec
      - setStageInRegionWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ffb08f983f8
      - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08f98404
      - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08f98410
      - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08f9841c
      - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08f98428
      - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08f98434
      - updateFence:  : v24@0:8@16  imp=0x7ffb08f98440
      - useHeap:  : v24@0:8@16  imp=0x7ffb08f9844c
      - useResource:usage:  : v32@0:8@16Q24  imp=0x7ffb08f98458
      - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ffb08f98464
      - waitForFence:  : v24@0:8@16  imp=0x7ffb08f98470
  property dispatchType : TQ,R

## MTLComputeCommandEncoderSPI
  required_instance (6):
      - setThreadgroupDistributionMode:  : v24@0:8q16  imp=0x7ffb08f98488
      - newKernelDebugInfo  : @16@0:8  imp=0x7ffb08f98494
      - setThreadgroupDistributionModeWithClusterGroupIndex:  : v20@0:8I16  imp=0x7ffb08f984a0
      - setThreadgroupPackingDisabled:  : v20@0:8c16  imp=0x7ffb08f984ac
      - useResidencySet:  : v24@0:8@16  imp=0x7ffb08f984b8
      - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ffb08f984c4
  optional_instance (19):
      - encodeStartElse  : v16@0:8  imp=0x7ffb08f9b9c8
      - signalProgress:  : v20@0:8I16  imp=0x7ffb08f9b9d4
      - beginVirtualSubstream  : v16@0:8  imp=0x7ffb08f9b9e0
      - dispatchThreadsWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ffb08f9b9ec
      - enableNullBufferBinds:  : v20@0:8c16  imp=0x7ffb08f9b9f8
      - encodeEndDoWhile:offset:comparison:referenceValue:  : c44@0:8@16Q24Q32I40  imp=0x7ffb08f9ba04
      - encodeEndIf  : c16@0:8  imp=0x7ffb08f9ba10
      - encodeEndWhile  : c16@0:8  imp=0x7ffb08f9ba1c
      - encodeStartDoWhile  : v16@0:8  imp=0x7ffb08f9ba28
      - encodeStartIf:offset:comparison:referenceValue:  : v44@0:8@16Q24Q32I40  imp=0x7ffb08f9ba34
      - encodeStartWhile:offset:comparison:referenceValue:  : v44@0:8@16Q24Q32I40  imp=0x7ffb08f9ba40
      - endVirtualSubstream  : v16@0:8  imp=0x7ffb08f9ba4c
      - insertCompressedTextureReinterpretationFlush  : v16@0:8  imp=0x7ffb08f9ba58
      - insertUncompressedToCompressedFlush  : v16@0:8  imp=0x7ffb08f9ba64
      - nextVirtualSubstream  : Q16@0:8  imp=0x7ffb08f9ba70
      - setSubstream:  : v20@0:8I16  imp=0x7ffb08f9ba7c
      - useResourceGroup:usage:  : v32@0:8@16Q24  imp=0x7ffb08f9ba88
      - waitForProgress:  : v20@0:8I16  imp=0x7ffb08f9ba94
      - waitForVirtualSubstream:  : v24@0:8Q16  imp=0x7ffb08f9baa0

## MTLComputePipelineState
  required_instance (13):
      - device  : @16@0:8  imp=0x7ffb08f984d8
      - functionHandleWithFunction:  : @24@0:8@16  imp=0x7ffb08f984e4
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ffb08f984f0
      - imageblockMemoryLengthForDimensions:  : Q40@0:8{?=QQQ}16  imp=0x7ffb08f984fc
      - label  : @16@0:8  imp=0x7ffb08f98508
      - maxTotalThreadsPerThreadgroup  : Q16@0:8  imp=0x7ffb08f98514
      - newComputePipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ffb08f98520
      - newIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f9852c
      - newVisibleFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f98538
      - shaderValidation  : q16@0:8  imp=0x7ffb08f98544
      - staticThreadgroupMemoryLength  : Q16@0:8  imp=0x7ffb08f98550
      - supportIndirectCommandBuffers  : c16@0:8  imp=0x7ffb08f9855c
      - threadExecutionWidth  : Q16@0:8  imp=0x7ffb08f98568
  property label : T@"NSString",R
  property device : T@"<MTLDevice>",R
  property maxTotalThreadsPerThreadgroup : TQ,R
  property threadExecutionWidth : TQ,R
  property staticThreadgroupMemoryLength : TQ,R
  property supportIndirectCommandBuffers : Tc,R
  property gpuResourceID : T{MTLResourceID=Q},R
  property shaderValidation : Tq,R,N

## MTLComputePipelineStateSPI
  required_instance (8):
      - uniqueIdentifier  : Q16@0:8  imp=0x7ffb08f98580
      - allocatedSize  : Q16@0:8  imp=0x7ffb08f9858c
      - debugInstrumentationData  : @16@0:8  imp=0x7ffb08f98598
      - getComputeKernelTelemetryID  : I16@0:8  imp=0x7ffb08f985a4
      - gpuHandle  : Q16@0:8  imp=0x7ffb08f985b0
      - shaderValidationState  : q16@0:8  imp=0x7ffb08f985bc
      - staticThreadgroupMemoryLength  : Q16@0:8  imp=0x7ffb08f985c8
      - textureWriteRoundingMode  : q16@0:8  imp=0x7ffb08f985d4
  optional_instance (2):
      - gpuAddress  : Q16@0:8  imp=0x7ffb08f9bab8
      - resourceIndex  : Q16@0:8  imp=0x7ffb08f9bac4
  property textureWriteRoundingMode : Tq,R
  property staticThreadgroupMemoryLength : TQ,R
  property resourceIndex : TQ,?,R,N
  property gpuAddress : TQ,?,R,N
  property allocatedSize : TQ,R,N
  property uniqueIdentifier : TQ,R
  property debugInstrumentationData : T@"MTLDebugInstrumentationData",R,&,N
  property gpuHandle : TQ,R
  property shaderValidationState : Tq,R,N

## MTLCounterSampleBuffer
  required_instance (4):
      - device  : @16@0:8  imp=0x7ffb08f985e8
      - label  : @16@0:8  imp=0x7ffb08f985f4
      - resolveCounterRange:  : @32@0:8{_NSRange=QQ}16  imp=0x7ffb08f98600
      - sampleCount  : Q16@0:8  imp=0x7ffb08f9860c
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",R
  property sampleCount : TQ,R

## MTLDepthStencilState
  required_instance (2):
      - device  : @16@0:8  imp=0x7ffb08f98620
      - label  : @16@0:8  imp=0x7ffb08f9862c
  property label : T@"NSString",R
  property device : T@"<MTLDevice>",R

## MTLDevice
  required_instance (118):
      - name  : @16@0:8  imp=0x7ffb08f98640
      - maxBufferLength  : Q16@0:8  imp=0x7ffb08f9864c
      - newCommandQueue  : @16@0:8  imp=0x7ffb08f98658
      - newIndirectCommandBufferWithDescriptor:maxCommandCount:options:  : @40@0:8@16Q24Q32  imp=0x7ffb08f98664
      - newRenderPipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ffb08f98670
      - supportsFamily:  : c24@0:8q16  imp=0x7ffb08f9867c
      - maxTransferRate  : Q16@0:8  imp=0x7ffb08f98688
      - newComputePipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ffb08f98694
      - newDynamicLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ffb08f986a0
      - newSharedTextureWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f986ac
      - accelerationStructureSizesWithDescriptor:  : {?=QQQ}24@0:8@16  imp=0x7ffb08f986b8
      - architecture  : @16@0:8  imp=0x7ffb08f986c4
      - areBarycentricCoordsSupported  : c16@0:8  imp=0x7ffb08f986d0
      - areProgrammableSamplePositionsSupported  : c16@0:8  imp=0x7ffb08f986dc
      - areRasterOrderGroupsSupported  : c16@0:8  imp=0x7ffb08f986e8
      - argumentBuffersSupport  : Q16@0:8  imp=0x7ffb08f986f4
      - counterSets  : @16@0:8  imp=0x7ffb08f98700
      - currentAllocatedSize  : Q16@0:8  imp=0x7ffb08f9870c
      - getDefaultSamplePositions:count:  : v32@0:8^{?=ff}16Q24  imp=0x7ffb08f98718
      - hasUnifiedMemory  : c16@0:8  imp=0x7ffb08f98724
      - heapAccelerationStructureSizeAndAlignWithDescriptor:  : {?=QQ}24@0:8@16  imp=0x7ffb08f98730
      - heapAccelerationStructureSizeAndAlignWithSize:  : {?=QQ}24@0:8Q16  imp=0x7ffb08f9873c
      - heapBufferSizeAndAlignWithLength:options:  : {?=QQ}32@0:8Q16Q24  imp=0x7ffb08f98748
      - heapTextureSizeAndAlignWithDescriptor:  : {?=QQ}24@0:8@16  imp=0x7ffb08f98754
      - isDepth24Stencil8PixelFormatSupported  : c16@0:8  imp=0x7ffb08f98760
      - isHeadless  : c16@0:8  imp=0x7ffb08f9876c
      - isLowPower  : c16@0:8  imp=0x7ffb08f98778
      - isRemovable  : c16@0:8  imp=0x7ffb08f98784
      - location  : Q16@0:8  imp=0x7ffb08f98790
      - locationNumber  : Q16@0:8  imp=0x7ffb08f9879c
      - maxArgumentBufferSamplerCount  : Q16@0:8  imp=0x7ffb08f987a8
      - maxThreadgroupMemoryLength  : Q16@0:8  imp=0x7ffb08f987b4
      - maxThreadsPerThreadgroup  : {?=QQQ}16@0:8  imp=0x7ffb08f987c0
      - maximumConcurrentCompilationTaskCount  : Q16@0:8  imp=0x7ffb08f987cc
      - minimumLinearTextureAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ffb08f987d8
      - minimumTextureBufferAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ffb08f987e4
      - newAccelerationStructureWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f987f0
      - newAccelerationStructureWithSize:  : @24@0:8Q16  imp=0x7ffb08f987fc
      - newArgumentEncoderWithArguments:  : @24@0:8@16  imp=0x7ffb08f98808
      - newArgumentEncoderWithBufferBinding:  : @24@0:8@16  imp=0x7ffb08f98814
      - newBinaryArchiveWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb08f98820
      - newBufferWithBytes:length:options:  : @40@0:8r^v16Q24Q32  imp=0x7ffb08f9882c
      - newBufferWithBytesNoCopy:length:options:deallocator:  : @48@0:8^v16Q24Q32@?40  imp=0x7ffb08f98838
      - newBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ffb08f98844
      - newCommandQueueWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f98850
      - newCommandQueueWithMaxCommandBufferCount:  : @24@0:8Q16  imp=0x7ffb08f9885c
      - newComputePipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ffb08f98868
      - newComputePipelineStateWithFunction:completionHandler:  : v32@0:8@16@?24  imp=0x7ffb08f98874
      - newComputePipelineStateWithFunction:error:  : @32@0:8@16^@24  imp=0x7ffb08f98880
      - newComputePipelineStateWithFunction:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ffb08f9888c
      - newComputePipelineStateWithFunction:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ffb08f98898
      - newCounterSampleBufferWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb08f988a4
      - newDefaultLibrary  : @16@0:8  imp=0x7ffb08f988b0
      - newDefaultLibraryWithBundle:error:  : @32@0:8@16^@24  imp=0x7ffb08f988bc
      - newDepthStencilStateWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f988c8
      - newDynamicLibrary:error:  : @32@0:8@16^@24  imp=0x7ffb08f988d4
      - newEvent  : @16@0:8  imp=0x7ffb08f988e0
      - newFence  : @16@0:8  imp=0x7ffb08f988ec
      - newHeapWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f988f8
      - newIOCommandQueueWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb08f98904
      - newIOFileHandleWithURL:compressionMethod:error:  : @40@0:8@16q24^@32  imp=0x7ffb08f98910
      - newIOFileHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ffb08f9891c
      - newIOHandleWithURL:compressionMethod:error:  : @40@0:8@16q24^@32  imp=0x7ffb08f98928
      - newIOHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ffb08f98934
      - newLibraryWithData:error:  : @32@0:8@16^@24  imp=0x7ffb08f98940
      - newLibraryWithFile:error:  : @32@0:8@16^@24  imp=0x7ffb08f9894c
      - newLibraryWithSource:options:completionHandler:  : v40@0:8@16@24@?32  imp=0x7ffb08f98958
      - newLibraryWithSource:options:error:  : @40@0:8@16@24^@32  imp=0x7ffb08f98964
      - newLibraryWithStitchedDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ffb08f98970
      - newLibraryWithStitchedDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb08f9897c
      - newLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ffb08f98988
      - newLogStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb08f98994
      - newRasterizationRateMapWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f989a0
      - newRenderPipelineStateWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ffb08f989ac
      - newRenderPipelineStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb08f989b8
      - newRenderPipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ffb08f989c4
      - newRenderPipelineStateWithMeshDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ffb08f989d0
      - newRenderPipelineStateWithMeshDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ffb08f989dc
      - newRenderPipelineStateWithTileDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ffb08f989e8
      - newRenderPipelineStateWithTileDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ffb08f989f4
      - newResidencySetWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb08f98a00
      - newSamplerStateWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f98a0c
      - newSharedEvent  : @16@0:8  imp=0x7ffb08f98a18
      - newSharedEventWithHandle:  : @24@0:8@16  imp=0x7ffb08f98a24
      - newSharedTextureWithHandle:  : @24@0:8@16  imp=0x7ffb08f98a30
      - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f98a3c
      - newTextureWithDescriptor:iosurface:plane:  : @40@0:8@16^{__IOSurface=}24Q32  imp=0x7ffb08f98a48
      - peerCount  : I16@0:8  imp=0x7ffb08f98a54
      - peerGroupID  : Q16@0:8  imp=0x7ffb08f98a60
      - peerIndex  : I16@0:8  imp=0x7ffb08f98a6c
      - readWriteTextureSupport  : Q16@0:8  imp=0x7ffb08f98a78
      - recommendedMaxWorkingSetSize  : Q16@0:8  imp=0x7ffb08f98a84
      - registryID  : Q16@0:8  imp=0x7ffb08f98a90
      - sampleTimestamps:gpuTimestamp:  : v32@0:8^Q16^Q24  imp=0x7ffb08f98a9c
      - setShouldMaximizeConcurrentCompilation:  : v20@0:8c16  imp=0x7ffb08f98aa8
      - shouldMaximizeConcurrentCompilation  : c16@0:8  imp=0x7ffb08f98ab4
      - sparseTileSizeInBytes  : Q16@0:8  imp=0x7ffb08f98ac0
      - sparseTileSizeInBytesForSparsePageSize:  : Q24@0:8q16  imp=0x7ffb08f98acc
      - sparseTileSizeWithTextureType:pixelFormat:sampleCount:  : {?=QQQ}40@0:8Q16Q24Q32  imp=0x7ffb08f98ad8
      - sparseTileSizeWithTextureType:pixelFormat:sampleCount:sparsePageSize:  : {?=QQQ}48@0:8Q16Q24Q32q40  imp=0x7ffb08f98ae4
      - supports32BitFloatFiltering  : c16@0:8  imp=0x7ffb08f98af0
      - supports32BitMSAA  : c16@0:8  imp=0x7ffb08f98afc
      - supportsBCTextureCompression  : c16@0:8  imp=0x7ffb08f98b08
      - supportsCounterSampling:  : c24@0:8Q16  imp=0x7ffb08f98b14
      - supportsDynamicLibraries  : c16@0:8  imp=0x7ffb08f98b20
      - supportsFeatureSet:  : c24@0:8Q16  imp=0x7ffb08f98b2c
      - supportsFunctionPointers  : c16@0:8  imp=0x7ffb08f98b38
      - supportsFunctionPointersFromRender  : c16@0:8  imp=0x7ffb08f98b44
      - supportsPrimitiveMotionBlur  : c16@0:8  imp=0x7ffb08f98b50
      - supportsPullModelInterpolation  : c16@0:8  imp=0x7ffb08f98b5c
      - supportsQueryTextureLOD  : c16@0:8  imp=0x7ffb08f98b68
      - supportsRasterizationRateMapWithLayerCount:  : c24@0:8Q16  imp=0x7ffb08f98b74
      - supportsRaytracing  : c16@0:8  imp=0x7ffb08f98b80
      - supportsRaytracingFromRender  : c16@0:8  imp=0x7ffb08f98b8c
      - supportsRenderDynamicLibraries  : c16@0:8  imp=0x7ffb08f98b98
      - supportsShaderBarycentricCoordinates  : c16@0:8  imp=0x7ffb08f98ba4
      - supportsTextureSampleCount:  : c24@0:8Q16  imp=0x7ffb08f98bb0
      - supportsVertexAmplificationCount:  : c24@0:8Q16  imp=0x7ffb08f98bbc
  optional_instance (2):
      - convertSparsePixelRegions:toTileRegions:withTileSize:alignmentMode:numRegions:  : v72@0:8r^{?={?=QQQ}{?=QQQ}}16^{?={?=QQQ}{?=QQQ}}24{?=QQQ}32Q56Q64  imp=0x7ffb08f9bad8
      - convertSparseTileRegions:toPixelRegions:withTileSize:numRegions:  : v64@0:8r^{?={?=QQQ}{?=QQQ}}16^{?={?=QQQ}{?=QQQ}}24{?=QQQ}32Q56  imp=0x7ffb08f9bae4
  property name : T@"NSString",R
  property registryID : TQ,R
  property architecture : T@"MTLArchitecture",R
  property maxThreadsPerThreadgroup : T{?=QQQ},R
  property lowPower : Tc,R,GisLowPower
  property headless : Tc,R,GisHeadless
  property removable : Tc,R,GisRemovable
  property hasUnifiedMemory : Tc,R
  property recommendedMaxWorkingSetSize : TQ,R
  property location : TQ,R
  property locationNumber : TQ,R
  property maxTransferRate : TQ,R
  property depth24Stencil8PixelFormatSupported : Tc,R,GisDepth24Stencil8PixelFormatSupported
  property readWriteTextureSupport : TQ,R
  property argumentBuffersSupport : TQ,R
  property rasterOrderGroupsSupported : Tc,R,GareRasterOrderGroupsSupported
  property supports32BitFloatFiltering : Tc,R
  property supports32BitMSAA : Tc,R
  property supportsQueryTextureLOD : Tc,R
  property supportsBCTextureCompression : Tc,R
  property supportsPullModelInterpolation : Tc,R
  property barycentricCoordsSupported : Tc,R,GareBarycentricCoordsSupported
  property supportsShaderBarycentricCoordinates : Tc,R
  property currentAllocatedSize : TQ,R
  property maxThreadgroupMemoryLength : TQ,R
  property maxArgumentBufferSamplerCount : TQ,R
  property programmableSamplePositionsSupported : Tc,R,GareProgrammableSamplePositionsSupported
  property peerGroupID : TQ,R
  property peerIndex : TI,R
  property peerCount : TI,R
  property sparseTileSizeInBytes : TQ,R
  property maxBufferLength : TQ,R
  property counterSets : T@"NSArray",R
  property supportsDynamicLibraries : Tc,R
  property supportsRenderDynamicLibraries : Tc,R
  property supportsRaytracing : Tc,R
  property supportsFunctionPointers : Tc,R
  property supportsFunctionPointersFromRender : Tc,R
  property supportsRaytracingFromRender : Tc,R
  property supportsPrimitiveMotionBlur : Tc,R
  property shouldMaximizeConcurrentCompilation : Tc
  property maximumConcurrentCompilationTaskCount : TQ,R

## MTLDeviceSPI
  required_instance (392):
      - vendorName  : @16@0:8  imp=0x7ffb08f98bd0
      - GPUBVHBuilder  : @16@0:8  imp=0x7ffb08f98bdc
      - isBCTextureCompressionSupported  : c16@0:8  imp=0x7ffb08f98be8
      - maxTileSamplers  : Q16@0:8  imp=0x7ffb08f98bf4
      - minConstantBufferAlignmentBytes  : Q16@0:8  imp=0x7ffb08f98c00
      - newDynamicLibraryFromURL:error:  : @32@0:8@16^@24  imp=0x7ffb08f98c0c
      - supportsBGR10A2  : c16@0:8  imp=0x7ffb08f98c18
      - supportsInvariantVertexPosition  : c16@0:8  imp=0x7ffb08f98c24
      - supportsMemorylessRenderTargets  : c16@0:8  imp=0x7ffb08f98c30
      - supportsStreamingCodecSignaling  : c16@0:8  imp=0x7ffb08f98c3c
      - supportsViewportAndScissorArray  : c16@0:8  imp=0x7ffb08f98c48
      - acceleratorPort  : I16@0:8  imp=0x7ffb08f98c54
      - defaultTextureWriteRoundingMode  : q16@0:8  imp=0x7ffb08f98c60
      - maxInterpolants  : Q16@0:8  imp=0x7ffb08f98c6c
      - maxTileTextures  : Q16@0:8  imp=0x7ffb08f98c78
      - newDynamicLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ffb08f98c84
      - supportsBufferWithAddressRanges  : c16@0:8  imp=0x7ffb08f98c90
      - supportsIndirectDrawAndDispatch  : c16@0:8  imp=0x7ffb08f98c9c
      - supportsLargeFramebufferConfigs  : c16@0:8  imp=0x7ffb08f98ca8
      - supportsTextureOutOfBoundsReads  : c16@0:8  imp=0x7ffb08f98cb4
      - supportsWritableArrayOfTextures  : c16@0:8  imp=0x7ffb08f98cc0
      - _deviceWrapper  : @16@0:8  imp=0x7ffb08f98ccc
      - _registerInterestNotification  : c16@0:8  imp=0x7ffb08f98cd8
      - _removeRequested  : v16@0:8  imp=0x7ffb08f98ce4
      - _setDeviceWrapper:  : v24@0:8@16  imp=0x7ffb08f98cf0
      - _wasRemoved  : v16@0:8  imp=0x7ffb08f98cfc
      - allowLibrariesFromOtherPlatforms  : v16@0:8  imp=0x7ffb08f98d08
      - areGPUAssertionsEnabled  : c16@0:8  imp=0x7ffb08f98d14
      - areWritableHeapsEnabled  : c16@0:8  imp=0x7ffb08f98d20
      - bufferRobustnessSupport  : Q16@0:8  imp=0x7ffb08f98d2c
      - commandBufferErrorOptions  : Q16@0:8  imp=0x7ffb08f98d38
      - commandQueueLimit  : Q16@0:8  imp=0x7ffb08f98d44
      - compilerPropagatesThreadPriority:  : v20@0:8B16  imp=0x7ffb08f98d50
      - currentCommandQueueCount  : Q16@0:8  imp=0x7ffb08f98d5c
      - currentPerformanceState  : q16@0:8  imp=0x7ffb08f98d68
      - dedicatedMemorySize  : Q16@0:8  imp=0x7ffb08f98d74
      - deserializeInstanceAccelerationStructure:fromBytes:primitiveAccelerationStructures:withDescriptor:  : v48@0:8@16r^v24@32@40  imp=0x7ffb08f98d80
      - deserializeInstanceAccelerationStructureFromBytes:primitiveAccelerationStructures:withDescriptor:  : @40@0:8^v16@24@32  imp=0x7ffb08f98d8c
      - deserializePrimitiveAccelerationStructure:fromBytes:withDescriptor:  : v40@0:8@16r^v24@32  imp=0x7ffb08f98d98
      - deserializePrimitiveAccelerationStructureFromBytes:withDescriptor:  : @32@0:8^v16@24  imp=0x7ffb08f98da4
      - deviceCreationFlags  : Q16@0:8  imp=0x7ffb08f98db0
      - deviceLinearReadOnlyTextureAlignmentBytes  : Q16@0:8  imp=0x7ffb08f98dbc
      - deviceLinearTextureAlignmentBytes  : Q16@0:8  imp=0x7ffb08f98dc8
      - deviceOrFeatureProfileSupportsFeatureSet:  : c24@0:8Q16  imp=0x7ffb08f98dd4
      - deviceSupportsFeatureSet:  : c24@0:8Q16  imp=0x7ffb08f98de0
      - doubleFPConfig  : Q16@0:8  imp=0x7ffb08f98dec
      - familyName  : @16@0:8  imp=0x7ffb08f98df8
      - featureProfile  : Q16@0:8  imp=0x7ffb08f98e04
      - getCompilerConnectionManager:  : ^{MTLCompilerConnectionManager=}20@0:8i16  imp=0x7ffb08f98e10
      - getMostCompatibleArchitecture:  : @24@0:8@16  imp=0x7ffb08f98e1c
      - halfFPConfig  : Q16@0:8  imp=0x7ffb08f98e28
      - indirectArgumentBufferCapabilities  : {IndirectArgumentBufferCapabilities=b1b1b1b29}16@0:8  imp=0x7ffb08f98e34
      - iosurfaceReadOnlyTextureAlignmentBytes  : Q16@0:8  imp=0x7ffb08f98e40
      - iosurfaceTextureAlignmentBytes  : Q16@0:8  imp=0x7ffb08f98e4c
      - isAnisoSampleFixSupported  : c16@0:8  imp=0x7ffb08f98e58
      - isCompatibleWithAccelerationStructure:  : c24@0:8{?=II}16  imp=0x7ffb08f98e64
      - isFixedLinePointFillDepthGradientSupported  : c16@0:8  imp=0x7ffb08f98e70
      - isFloat32FilteringSupported  : c16@0:8  imp=0x7ffb08f98e7c
      - isLargeMRTSupported  : c16@0:8  imp=0x7ffb08f98e88
      - isMagicMipmapSupported  : c16@0:8  imp=0x7ffb08f98e94
      - isMsaa32bSupported  : c16@0:8  imp=0x7ffb08f98ea0
      - isPlacementHeapSupported  : c16@0:8  imp=0x7ffb08f98eac
      - isRTZRoundingSupported  : c16@0:8  imp=0x7ffb08f98eb8
      - isVendorSliceCompatibleWithDeploymentTarget:platform:sdkVersion:compilerPluginVersion:  : c32@0:8I16I20I24I28  imp=0x7ffb08f98ec4
      - latestSupportedGenericBVHVersion  : Q16@0:8  imp=0x7ffb08f98ed0
      - libraryCacheStats  : {?=II}16@0:8  imp=0x7ffb08f98edc
      - limits  : r^{?=IIIIIIIIIIIIIIIIIIIIIIIIIIffIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIQ}16@0:8  imp=0x7ffb08f98ee8
      - linearTextureAlignmentBytes  : Q16@0:8  imp=0x7ffb08f98ef4
      - linearTextureArrayAlignmentBytes  : Q16@0:8  imp=0x7ffb08f98f00
      - linearTextureArrayAlignmentSlice  : Q16@0:8  imp=0x7ffb08f98f0c
      - loadDynamicLibrariesForComputeDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb08f98f18
      - loadDynamicLibrariesForComputeDescriptor:options:error:  : @40@0:8@16Q24^@32  imp=0x7ffb08f98f24
      - loadDynamicLibrariesForFunction:insertLibraries:error:  : @40@0:8@16@24^@32  imp=0x7ffb08f98f30
      - loadDynamicLibrariesForFunction:insertLibraries:options:error:  : @48@0:8@16@24Q32^@40  imp=0x7ffb08f98f3c
      - maxAccelerationStructureLevels  : Q16@0:8  imp=0x7ffb08f98f48
      - maxAccelerationStructureTraversalDepth  : Q16@0:8  imp=0x7ffb08f98f54
      - maxColorAttachments  : Q16@0:8  imp=0x7ffb08f98f60
      - maxComputeAttributes  : Q16@0:8  imp=0x7ffb08f98f6c
      - maxComputeBuffers  : Q16@0:8  imp=0x7ffb08f98f78
      - maxComputeInlineDataSize  : Q16@0:8  imp=0x7ffb08f98f84
      - maxComputeLocalMemorySizes  : Q16@0:8  imp=0x7ffb08f98f90
      - maxComputeSamplers  : Q16@0:8  imp=0x7ffb08f98f9c
      - maxComputeTextures  : Q16@0:8  imp=0x7ffb08f98fa8
      - maxComputeThreadgroupMemory  : Q16@0:8  imp=0x7ffb08f98fb4
      - maxComputeThreadgroupMemoryAlignmentBytes  : Q16@0:8  imp=0x7ffb08f98fc0
      - maxConcurrentExecutingCompilationTasks  : Q16@0:8  imp=0x7ffb08f98fcc
      - maxConstantBufferArguments  : Q16@0:8  imp=0x7ffb08f98fd8
      - maxCustomSamplePositions  : Q16@0:8  imp=0x7ffb08f98fe4
      - maxFenceInstances  : Q16@0:8  imp=0x7ffb08f98ff0
      - maxFragmentBuffers  : Q16@0:8  imp=0x7ffb08f98ffc
      - maxFragmentInlineDataSize  : Q16@0:8  imp=0x7ffb08f99008
      - maxFragmentSamplers  : Q16@0:8  imp=0x7ffb08f99014
      - maxFragmentTextures  : Q16@0:8  imp=0x7ffb08f99020
      - maxFramebufferStorageBits  : Q16@0:8  imp=0x7ffb08f9902c
      - maxFunctionConstantIndices  : Q16@0:8  imp=0x7ffb08f99038
      - maxIOCommandsInFlight  : Q16@0:8  imp=0x7ffb08f99044
      - maxIndirectBuffers  : Q16@0:8  imp=0x7ffb08f99050
      - maxIndirectSamplers  : Q16@0:8  imp=0x7ffb08f9905c
      - maxIndirectSamplersPerDevice  : Q16@0:8  imp=0x7ffb08f99068
      - maxIndirectTextures  : Q16@0:8  imp=0x7ffb08f99074
      - maxInterpolatedComponents  : Q16@0:8  imp=0x7ffb08f99080
      - maxLineWidth  : f16@0:8  imp=0x7ffb08f9908c
      - maxPointSize  : f16@0:8  imp=0x7ffb08f99098
      - maxPredicatedNestingDepth  : Q16@0:8  imp=0x7ffb08f990a4
      - maxRasterizationRateLayerCount  : Q16@0:8  imp=0x7ffb08f990b0
      - maxTessellationFactor  : Q16@0:8  imp=0x7ffb08f990bc
      - maxTextureBufferWidth  : Q16@0:8  imp=0x7ffb08f990c8
      - maxTextureDepth3D  : Q16@0:8  imp=0x7ffb08f990d4
      - maxTextureDimensionCube  : Q16@0:8  imp=0x7ffb08f990e0
      - maxTextureHeight2D  : Q16@0:8  imp=0x7ffb08f990ec
      - maxTextureHeight3D  : Q16@0:8  imp=0x7ffb08f990f8
      - maxTextureLayers  : Q16@0:8  imp=0x7ffb08f99104
      - maxTextureWidth1D  : Q16@0:8  imp=0x7ffb08f99110
      - maxTextureWidth2D  : Q16@0:8  imp=0x7ffb08f9911c
      - maxTextureWidth3D  : Q16@0:8  imp=0x7ffb08f99128
      - maxTileBuffers  : Q16@0:8  imp=0x7ffb08f99134
      - maxTileInlineDataSize  : Q16@0:8  imp=0x7ffb08f99140
      - maxTotalComputeThreadsPerThreadgroup  : Q16@0:8  imp=0x7ffb08f9914c
      - maxVertexAmplificationCount  : Q16@0:8  imp=0x7ffb08f99158
      - maxVertexAmplificationFactor  : Q16@0:8  imp=0x7ffb08f99164
      - maxVertexAttributes  : Q16@0:8  imp=0x7ffb08f99170
      - maxVertexBuffers  : Q16@0:8  imp=0x7ffb08f9917c
      - maxVertexInlineDataSize  : Q16@0:8  imp=0x7ffb08f99188
      - maxVertexSamplers  : Q16@0:8  imp=0x7ffb08f99194
      - maxVertexTextures  : Q16@0:8  imp=0x7ffb08f991a0
      - maxViewportCount  : Q16@0:8  imp=0x7ffb08f991ac
      - maxVisibilityQueryOffset  : Q16@0:8  imp=0x7ffb08f991b8
      - metalAssertionsEnabled  : c16@0:8  imp=0x7ffb08f991c4
      - minBufferNoCopyAlignmentBytes  : Q16@0:8  imp=0x7ffb08f991d0
      - minLinearTextureAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ffb08f991dc
      - minLinearTextureBaseAddressAlignmentForDescriptor:  : Q24@0:8@16  imp=0x7ffb08f991e8
      - minLinearTexturePitchAlignmentForDescriptor:mustMatchExactly:  : Q32@0:8@16^Q24  imp=0x7ffb08f991f4
      - minTilePixels  : Q16@0:8  imp=0x7ffb08f99200
      - motionEstimatorCapabilities  : @16@0:8  imp=0x7ffb08f9920c
      - newAccelerationStructureWithBuffer:offset:  : @32@0:8@16Q24  imp=0x7ffb08f99218
      - newAccelerationStructureWithBuffer:offset:resourceIndex:  : @40@0:8@16Q24Q32  imp=0x7ffb08f99224
      - newAccelerationStructureWithSize:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ffb08f99230
      - newAccelerationStructureWithSize:withDescriptor:  : @32@0:8Q16@24  imp=0x7ffb08f9923c
      - newArgumentEncoderWithLayout:  : @24@0:8@16  imp=0x7ffb08f99248
      - newBinaryArchiveWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb08f99254
      - newBinaryLibraryWithOptions:url:error:  : @40@0:8Q16@24^@32  imp=0x7ffb08f99260
      - newCommandQueueWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f9926c
      - newDynamicLibrary:computeDescriptor:error:  : @40@0:8@16@24^@32  imp=0x7ffb08f99278
      - newDynamicLibrary:error:  : @32@0:8@16^@24  imp=0x7ffb08f99284
      - newDynamicLibraryWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb08f99290
      - newDynamicLibraryWithURL:options:error:  : @40@0:8@16Q24^@32  imp=0x7ffb08f9929c
      - newEventWithOptions:  : @24@0:8q16  imp=0x7ffb08f992a8
      - newIndirectArgumentBufferLayoutWithStructType:  : @24@0:8@16  imp=0x7ffb08f992b4
      - newIndirectCommandBufferWithDescriptor:maxCount:options:  : @40@0:8@16Q24Q32  imp=0x7ffb08f992c0
      - newIndirectComputeCommandEncoderWithBuffer:  : @24@0:8@16  imp=0x7ffb08f992cc
      - newIndirectRenderCommandEncoderWithBuffer:  : @24@0:8@16  imp=0x7ffb08f992d8
      - newIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f992e4
      - newPerformanceStateAssertion:error:  : @32@0:8q16^@24  imp=0x7ffb08f992f0
      - newPrecompiledComputePipelineStateWithDescriptor:options:pipelineCache:completionHandler:  : v48@0:8@16Q24@32@?40  imp=0x7ffb08f992fc
      - newPrecompiledRenderPipelineStateWithDescriptor:options:pipelineCache:completionHandler:  : v48@0:8@16Q24@32@?40  imp=0x7ffb08f99308
      - newProfileWithExecutionSize:  : @24@0:8Q16  imp=0x7ffb08f99314
      - newRasterizationRateMapWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f99320
      - newRenderPipelineStateWithMeshDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ffb08f9932c
      - newRenderPipelineStateWithMeshDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb08f99338
      - newRenderPipelineStateWithMeshDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ffb08f99344
      - newRenderPipelineStateWithMeshDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ffb08f99350
      - newSharedEventWithMachPort:  : @20@0:8I16  imp=0x7ffb08f9935c
      - newSharedEventWithOptions:  : @24@0:8q16  imp=0x7ffb08f99368
      - newTextureWithDescriptor:iosurface:plane:  : @40@0:8@16^{__IOSurface=}24Q32  imp=0x7ffb08f99374
      - newTextureWithDescriptor:iosurface:plane:slice:  : @48@0:8@16^{__IOSurface=}24Q32Q40  imp=0x7ffb08f99380
      - newTextureWithSurface:buffer:  : @32@0:8Q16Q24  imp=0x7ffb08f9938c
      - newTiledTextureWithBytesNoCopy:length:deallocator:descriptor:offset:bytesPerRow:  : @64@0:8^v16Q24@?32@40Q48Q56  imp=0x7ffb08f99398
      - newTiledTextureWithBytesNoCopy:length:descriptor:offset:bytesPerRow:  : @56@0:8^v16Q24@32Q40Q48  imp=0x7ffb08f993a4
      - newVisibleFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f993b0
      - pipelineCacheStats  : {?=II}16@0:8  imp=0x7ffb08f993bc
      - pluginData  : @16@0:8  imp=0x7ffb08f993c8
      - productName  : @16@0:8  imp=0x7ffb08f993d4
      - requiredLinearTextureBytesPerRowForDescriptor:  : Q24@0:8@16  imp=0x7ffb08f993e0
      - requiresBFloat16Emulation  : c16@0:8  imp=0x7ffb08f993ec
      - requiresMeshShaderEmulation  : c16@0:8  imp=0x7ffb08f993f8
      - requiresRaytracingEmulation  : c16@0:8  imp=0x7ffb08f99404
      - samplerReductionModeSupport  : Q16@0:8  imp=0x7ffb08f99410
      - setCommandBufferErrorOptions:  : v24@0:8Q16  imp=0x7ffb08f9941c
      - setCompilerProcessesCount:  : c20@0:8i16  imp=0x7ffb08f99428
      - setGPUAssertionsEnabled:  : v20@0:8c16  imp=0x7ffb08f99434
      - setMetalAssertionsEnabled:  : v20@0:8c16  imp=0x7ffb08f99440
      - setPluginData:  : v24@0:8@16  imp=0x7ffb08f9944c
      - setWritableHeapsEnabled:  : v20@0:8c16  imp=0x7ffb08f99458
      - sharedMemorySize  : Q16@0:8  imp=0x7ffb08f99464
      - singleFPConfig  : Q16@0:8  imp=0x7ffb08f99470
      - supportPriorityBand  : c16@0:8  imp=0x7ffb08f9947c
      - supports2DLinearTexArraySPI  : c16@0:8  imp=0x7ffb08f99488
      - supports32BitFloatFiltering  : c16@0:8  imp=0x7ffb08f99494
      - supports32BitMSAA  : c16@0:8  imp=0x7ffb08f994a0
      - supports32bpcMSAATextures  : c16@0:8  imp=0x7ffb08f994ac
      - supports3DASTCTextures  : c16@0:8  imp=0x7ffb08f994b8
      - supports3DBCTextures  : c16@0:8  imp=0x7ffb08f994c4
      - supportsASTCHDRTextureCompression  : c16@0:8  imp=0x7ffb08f994d0
      - supportsASTCTextureCompression  : c16@0:8  imp=0x7ffb08f994dc
      - supportsAlphaYUVFormats  : c16@0:8  imp=0x7ffb08f994e8
      - supportsAnisoSampleFix  : c16@0:8  imp=0x7ffb08f994f4
      - supportsArgumentBuffers  : c16@0:8  imp=0x7ffb08f99500
      - supportsArgumentBuffersTier2  : c16@0:8  imp=0x7ffb08f9950c
      - supportsArrayOfSamplers  : c16@0:8  imp=0x7ffb08f99518
      - supportsArrayOfTextures  : c16@0:8  imp=0x7ffb08f99524
      - supportsAtomicFloat  : c16@0:8  imp=0x7ffb08f99530
      - supportsAtomicUlongVoidMinMax  : c16@0:8  imp=0x7ffb08f9953c
      - supportsBCTextureCompression  : c16@0:8  imp=0x7ffb08f99548
      - supportsBaseVertexInstanceDrawing  : c16@0:8  imp=0x7ffb08f99554
      - supportsBfloat16Buffers  : c16@0:8  imp=0x7ffb08f99560
      - supportsBfloat16Format  : c16@0:8  imp=0x7ffb08f9956c
      - supportsBinaryArchives  : c16@0:8  imp=0x7ffb08f99578
      - supportsBinaryLibraries  : c16@0:8  imp=0x7ffb08f99584
      - supportsBlackOrWhiteSamplerBorderColors  : c16@0:8  imp=0x7ffb08f99590
      - supportsBufferBoundsChecking  : c16@0:8  imp=0x7ffb08f9959c
      - supportsBufferPrefetchStatistics  : c16@0:8  imp=0x7ffb08f995a8
      - supportsBufferWithIOSurface  : c16@0:8  imp=0x7ffb08f995b4
      - supportsBufferlessClientStorageTexture  : c16@0:8  imp=0x7ffb08f995c0
      - supportsCMPIndirectCommandBuffers  : c16@0:8  imp=0x7ffb08f995cc
      - supportsColorSpaceConversionMatrixSelection  : c16@0:8  imp=0x7ffb08f995d8
      - supportsCombinedMSAAStoreAndResolveAction  : c16@0:8  imp=0x7ffb08f995e4
      - supportsCommandBufferJump  : c16@0:8  imp=0x7ffb08f995f0
      - supportsCompressedTextureViewSPI  : c16@0:8  imp=0x7ffb08f995fc
      - supportsComputeCompressedTextureWrite  : c16@0:8  imp=0x7ffb08f99608
      - supportsComputeMemoryBarrier  : c16@0:8  imp=0x7ffb08f99614
      - supportsConcurrentComputeDispatch  : c16@0:8  imp=0x7ffb08f99620
      - supportsConditionalLoadStore  : c16@0:8  imp=0x7ffb08f9962c
      - supportsCountingOcclusionQuery  : c16@0:8  imp=0x7ffb08f99638
      - supportsCustomBorderColor  : c16@0:8  imp=0x7ffb08f99644
      - supportsDeadlineProfile  : c16@0:8  imp=0x7ffb08f99650
      - supportsDepthClipMode  : c16@0:8  imp=0x7ffb08f9965c
      - supportsDepthClipModeClampExtended  : c16@0:8  imp=0x7ffb08f99668
      - supportsDeviceCoherency  : c16@0:8  imp=0x7ffb08f99674
      - supportsDevicePartitioning  : c16@0:8  imp=0x7ffb08f99680
      - supportsDynamicAttributeStride  : c16@0:8  imp=0x7ffb08f9968c
      - supportsDynamicControlPointCount  : c16@0:8  imp=0x7ffb08f99698
      - supportsDynamicLibraries  : c16@0:8  imp=0x7ffb08f996a4
      - supportsExplicitVisibilityGroups  : c16@0:8  imp=0x7ffb08f996b0
      - supportsExtendedSamplerLODBiasRange  : c16@0:8  imp=0x7ffb08f996bc
      - supportsExtendedVertexFormats  : c16@0:8  imp=0x7ffb08f996c8
      - supportsExtendedXR10Formats  : c16@0:8  imp=0x7ffb08f996d4
      - supportsExtendedYUVFormats  : c16@0:8  imp=0x7ffb08f996e0
      - supportsFP32TessFactors  : c16@0:8  imp=0x7ffb08f996ec
      - supportsFastMathInfNaNPropagation  : c16@0:8  imp=0x7ffb08f996f8
      - supportsFillTexture  : c16@0:8  imp=0x7ffb08f99704
      - supportsFixedLinePointFillDepthGradient  : c16@0:8  imp=0x7ffb08f99710
      - supportsFloat16BCubicFiltering  : c16@0:8  imp=0x7ffb08f9971c
      - supportsFloat16InfNanFiltering  : c16@0:8  imp=0x7ffb08f99728
      - supportsForceSeamsOnCubemaps  : c16@0:8  imp=0x7ffb08f99734
      - supportsForkJoin  : c16@0:8  imp=0x7ffb08f99740
      - supportsFragmentBufferWrites  : c16@0:8  imp=0x7ffb08f9974c
      - supportsFragmentOnlyEncoders  : c16@0:8  imp=0x7ffb08f99758
      - supportsFunctionPointers  : c16@0:8  imp=0x7ffb08f99764
      - supportsFunctionPointersFromMesh  : c16@0:8  imp=0x7ffb08f99770
      - supportsFunctionPointersFromRender  : c16@0:8  imp=0x7ffb08f9977c
      - supportsGFXIndirectCommandBuffers  : c16@0:8  imp=0x7ffb08f99788
      - supportsGPUStatistics  : c16@0:8  imp=0x7ffb08f99794
      - supportsGlobalVariableBindingInDylibs  : c16@0:8  imp=0x7ffb08f997a0
      - supportsGlobalVariableBindings  : c16@0:8  imp=0x7ffb08f997ac
      - supportsGlobalVariableRelocation  : c16@0:8  imp=0x7ffb08f997b8
      - supportsGlobalVariableRelocationCompute  : c16@0:8  imp=0x7ffb08f997c4
      - supportsGlobalVariableRelocationRender  : c16@0:8  imp=0x7ffb08f997d0
      - supportsHeapAccelerationStructureAllocation  : c16@0:8  imp=0x7ffb08f997dc
      - supportsHeapWithAddressRanges  : c16@0:8  imp=0x7ffb08f997e8
      - supportsIABHashForTools  : c16@0:8  imp=0x7ffb08f997f4
      - supportsImageBlockSampleCoverageControl  : c16@0:8  imp=0x7ffb08f99800
      - supportsImageBlocks  : c16@0:8  imp=0x7ffb08f9980c
      - supportsIndirectStageInRegion  : c16@0:8  imp=0x7ffb08f99818
      - supportsIndirectTessellation  : c16@0:8  imp=0x7ffb08f99824
      - supportsIndirectTextures  : c16@0:8  imp=0x7ffb08f99830
      - supportsIndirectWritableTextures  : c16@0:8  imp=0x7ffb08f9983c
      - supportsInt64  : c16@0:8  imp=0x7ffb08f99848
      - supportsInterchangeTiled  : c16@0:8  imp=0x7ffb08f99854
      - supportsLateEvalEvent  : c16@0:8  imp=0x7ffb08f99860
      - supportsLayeredRendering  : c16@0:8  imp=0x7ffb08f9986c
      - supportsLimitedYUVFormats  : c16@0:8  imp=0x7ffb08f99878
      - supportsLinearTexture2DArray  : c16@0:8  imp=0x7ffb08f99884
      - supportsLinearTextureFromSharedBuffer  : c16@0:8  imp=0x7ffb08f99890
      - supportsLossyCompression  : c16@0:8  imp=0x7ffb08f9989c
      - supportsMSAADepthResolve  : c16@0:8  imp=0x7ffb08f998a8
      - supportsMSAADepthResolveFilter  : c16@0:8  imp=0x7ffb08f998b4
      - supportsMSAAStencilResolve  : c16@0:8  imp=0x7ffb08f998c0
      - supportsMSAAStencilResolveFilter  : c16@0:8  imp=0x7ffb08f998cc
      - supportsMemoryOrderAtomics  : c16@0:8  imp=0x7ffb08f998d8
      - supportsMeshRenderDynamicLibraries  : c16@0:8  imp=0x7ffb08f998e4
      - supportsMeshShaders  : c16@0:8  imp=0x7ffb08f998f0
      - supportsMeshShadersInICB  : c16@0:8  imp=0x7ffb08f998fc
      - supportsMipLevelsSmallerThanBlockSize  : c16@0:8  imp=0x7ffb08f99908
      - supportsMirrorClampToEdgeSamplerMode  : c16@0:8  imp=0x7ffb08f99914
      - supportsMutableTier1ArgumentBuffers  : c16@0:8  imp=0x7ffb08f99920
      - supportsNativeHardwareFP16  : c16@0:8  imp=0x7ffb08f9992c
      - supportsNonPrivateDepthStencilTextures  : c16@0:8  imp=0x7ffb08f99938
      - supportsNonPrivateMSAATextures  : c16@0:8  imp=0x7ffb08f99944
      - supportsNonSquareTileShaders  : c16@0:8  imp=0x7ffb08f99950
      - supportsNonUniformThreadgroupSize  : c16@0:8  imp=0x7ffb08f9995c
      - supportsNonZeroTextureWriteLOD  : c16@0:8  imp=0x7ffb08f99968
      - supportsNorm16BCubicFiltering  : c16@0:8  imp=0x7ffb08f99974
      - supportsOpenCLTextureWriteSwizzles  : c16@0:8  imp=0x7ffb08f99980
      - supportsPacked32TextureBufferWrites  : c16@0:8  imp=0x7ffb08f9998c
      - supportsPartialRenderMemoryBarrier  : c16@0:8  imp=0x7ffb08f99998
      - supportsPerPlaneCompression  : c16@0:8  imp=0x7ffb08f999a4
      - supportsPerformanceStateAssertion  : c16@0:8  imp=0x7ffb08f999b0
      - supportsPipelineLibraries  : c16@0:8  imp=0x7ffb08f999bc
      - supportsPlacementHeaps  : c16@0:8  imp=0x7ffb08f999c8
      - supportsPostDepthCoverage  : c16@0:8  imp=0x7ffb08f999d4
      - supportsPrimitiveMotionBlur  : c16@0:8  imp=0x7ffb08f999e0
      - supportsPrimitiveRestartOverride  : c16@0:8  imp=0x7ffb08f999ec
      - supportsProgrammableBlending  : c16@0:8  imp=0x7ffb08f999f8
      - supportsProgrammableSamplePositions  : c16@0:8  imp=0x7ffb08f99a04
      - supportsPublicXR10Formats  : c16@0:8  imp=0x7ffb08f99a10
      - supportsPullModelInterpolation  : c16@0:8  imp=0x7ffb08f99a1c
      - supportsQuadGroup  : c16@0:8  imp=0x7ffb08f99a28
      - supportsQuadReduction  : c16@0:8  imp=0x7ffb08f99a34
      - supportsQuadShufflesAndBroadcast  : c16@0:8  imp=0x7ffb08f99a40
      - supportsQueryTextureLOD  : c16@0:8  imp=0x7ffb08f99a4c
      - supportsRGBA10A2Gamma  : c16@0:8  imp=0x7ffb08f99a58
      - supportsRTZRounding  : c16@0:8  imp=0x7ffb08f99a64
      - supportsRasterOrderGroups  : c16@0:8  imp=0x7ffb08f99a70
      - supportsRasterOrderGroupsColorAttachment  : c16@0:8  imp=0x7ffb08f99a7c
      - supportsRasterizationRateMapWithLayerCount:  : c24@0:8Q16  imp=0x7ffb08f99a88
      - supportsRayTracingAccelerationStructureCPUDeserialization  : c16@0:8  imp=0x7ffb08f99a94
      - supportsRayTracingBuffersFromTables  : c16@0:8  imp=0x7ffb08f99aa0
      - supportsRayTracingCurves  : c16@0:8  imp=0x7ffb08f99aac
      - supportsRayTracingDirectIntersectionResultAccess  : c16@0:8  imp=0x7ffb08f99ab8
      - supportsRayTracingExtendedVertexFormats  : c16@0:8  imp=0x7ffb08f99ac4
      - supportsRayTracingGPUTableUpdateBuffers  : c16@0:8  imp=0x7ffb08f99ad0
      - supportsRayTracingICBs  : c16@0:8  imp=0x7ffb08f99adc
      - supportsRayTracingIndirectInstanceAccelerationStructureBuild  : c16@0:8  imp=0x7ffb08f99ae8
      - supportsRayTracingMatrixLayout  : c16@0:8  imp=0x7ffb08f99af4
      - supportsRayTracingMultiLevelInstancing  : c16@0:8  imp=0x7ffb08f99b00
      - supportsRayTracingPerComponentMotionInterpolation  : c16@0:8  imp=0x7ffb08f99b0c
      - supportsRayTracingPerPrimitiveData  : c16@0:8  imp=0x7ffb08f99b18
      - supportsRayTracingTraversalMetrics  : c16@0:8  imp=0x7ffb08f99b24
      - supportsRaytracingFromRender  : c16@0:8  imp=0x7ffb08f99b30
      - supportsReadWriteBufferArguments  : c16@0:8  imp=0x7ffb08f99b3c
      - supportsReadWriteTextureArguments  : c16@0:8  imp=0x7ffb08f99b48
      - supportsReadWriteTextureArgumentsTier2  : c16@0:8  imp=0x7ffb08f99b54
      - supportsReadWriteTextureCubeArguments  : c16@0:8  imp=0x7ffb08f99b60
      - supportsRelaxedTextureViewRequirements  : c16@0:8  imp=0x7ffb08f99b6c
      - supportsRenderDynamicLibraries  : c16@0:8  imp=0x7ffb08f99b78
      - supportsRenderMemoryBarrier  : c16@0:8  imp=0x7ffb08f99b84
      - supportsRenderPassWithoutRenderTarget  : c16@0:8  imp=0x7ffb08f99b90
      - supportsRenderTargetTextureRotation  : c16@0:8  imp=0x7ffb08f99b9c
      - supportsRenderTextureWrites  : c16@0:8  imp=0x7ffb08f99ba8
      - supportsRenderToLinearTextures  : c16@0:8  imp=0x7ffb08f99bb4
      - supportsResourceDetachBacking  : c16@0:8  imp=0x7ffb08f99bc0
      - supportsResourceHeaps  : c16@0:8  imp=0x7ffb08f99bcc
      - supportsSIMDGroup  : c16@0:8  imp=0x7ffb08f99bd8
      - supportsSIMDGroupMatrix  : c16@0:8  imp=0x7ffb08f99be4
      - supportsSIMDReduction  : c16@0:8  imp=0x7ffb08f99bf0
      - supportsSIMDShuffleAndFill  : c16@0:8  imp=0x7ffb08f99bfc
      - supportsSIMDShufflesAndBroadcast  : c16@0:8  imp=0x7ffb08f99c08
      - supportsSRGBwrites  : c16@0:8  imp=0x7ffb08f99c14
      - supportsSampleCount:  : c24@0:8Q16  imp=0x7ffb08f99c20
      - supportsSamplerAddressModeClampToHalfBorder  : c16@0:8  imp=0x7ffb08f99c2c
      - supportsSamplerCompareFunction  : c16@0:8  imp=0x7ffb08f99c38
      - supportsSamplerReductionMode  : c16@0:8  imp=0x7ffb08f99c44
      - supportsSeparateDepthStencil  : c16@0:8  imp=0x7ffb08f99c50
      - supportsSeparateVisibilityAndShadingRate  : c16@0:8  imp=0x7ffb08f99c5c
      - supportsSetThreadgroupPackingDisabled  : c16@0:8  imp=0x7ffb08f99c68
      - supportsShaderBarycentricCoordinates  : c16@0:8  imp=0x7ffb08f99c74
      - supportsShaderLODAverage  : c16@0:8  imp=0x7ffb08f99c80
      - supportsShaderMinLODClamp  : c16@0:8  imp=0x7ffb08f99c8c
      - supportsSharedFunctionTables  : c16@0:8  imp=0x7ffb08f99c98
      - supportsSharedStorageHeapResources  : c16@0:8  imp=0x7ffb08f99ca4
      - supportsSharedStorageTextures  : c16@0:8  imp=0x7ffb08f99cb0
      - supportsSharedTextureHandles  : c16@0:8  imp=0x7ffb08f99cbc
      - supportsSparseDepthAttachments  : c16@0:8  imp=0x7ffb08f99cc8
      - supportsSparseHeaps  : c16@0:8  imp=0x7ffb08f99cd4
      - supportsSparseTextures  : c16@0:8  imp=0x7ffb08f99ce0
      - supportsStackOverflowErrorCode  : c16@0:8  imp=0x7ffb08f99cec
      - supportsStatefulDynamicLibraries  : c16@0:8  imp=0x7ffb08f99cf8
      - supportsStencilFeedback  : c16@0:8  imp=0x7ffb08f99d04
      - supportsTLS  : c16@0:8  imp=0x7ffb08f99d10
      - supportsTessellation  : c16@0:8  imp=0x7ffb08f99d1c
      - supportsTexture2DMultisampleArray  : c16@0:8  imp=0x7ffb08f99d28
      - supportsTextureCubeArray  : c16@0:8  imp=0x7ffb08f99d34
      - supportsTextureSwizzle  : c16@0:8  imp=0x7ffb08f99d40
      - supportsTextureWriteRoundingMode:  : c24@0:8q16  imp=0x7ffb08f99d4c
      - supportsTileShaders  : c16@0:8  imp=0x7ffb08f99d58
      - supportsUnalignedVertexFetch  : c16@0:8  imp=0x7ffb08f99d64
      - supportsVariableRateRasterization  : c16@0:8  imp=0x7ffb08f99d70
      - supportsVertexAmplification  : c16@0:8  imp=0x7ffb08f99d7c
      - supportsVirtualSubstreams  : c16@0:8  imp=0x7ffb08f99d88
      - supportsYCBCRFormats  : c16@0:8  imp=0x7ffb08f99d94
      - supportsYCBCRFormats12  : c16@0:8  imp=0x7ffb08f99da0
      - supportsYCBCRFormatsPQ  : c16@0:8  imp=0x7ffb08f99dac
      - supportsYCBCRFormatsXR  : c16@0:8  imp=0x7ffb08f99db8
      - supportsYCBCRPackedFormats12  : c16@0:8  imp=0x7ffb08f99dc4
      - supportsYCBCRPackedFormatsPQ  : c16@0:8  imp=0x7ffb08f99dd0
      - supportsYCBCRPackedFormatsXR  : c16@0:8  imp=0x7ffb08f99ddc
      - targetDeviceArchitecture  : @16@0:8  imp=0x7ffb08f99de8
      - targetDeviceInfo  : r^{MTLTargetDeviceArch=QI*}16@0:8  imp=0x7ffb08f99df4
      - unloadShaderCaches  : v16@0:8  imp=0x7ffb08f99e00
      - validateDynamicLibrary:state:error:  : c36@0:8@16c24^@28  imp=0x7ffb08f99e0c
      - validateDynamicLibraryDescriptor:error:  : c32@0:8@16^@24  imp=0x7ffb08f99e18
      - validateDynamicLibraryURL:error:  : c32@0:8@16^@24  imp=0x7ffb08f99e24
  optional_instance (80):
      - newBufferWithBytesNoCopy:length:options:gpuAddress:deallocator:  : @56@0:8^v16Q24Q32Q40@?48  imp=0x7ffb08f9baf8
      - newLibraryWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb08f9bb04
      - tileSizeWithSparsePageSize:textureType:pixelFormat:sampleCount:  : {?=QQQ}48@0:8q16Q24Q32Q40  imp=0x7ffb08f9bb10
      - compileVisibleFunction:withDescriptor:completionHandler:  : v40@0:8@16@24@?32  imp=0x7ffb08f9bb1c
      - compileVisibleFunction:withDescriptor:destinationBinaryArchive:error:  : v48@0:8@16@24@32^@40  imp=0x7ffb08f9bb28
      - compileVisibleFunction:withDescriptor:error:  : v40@0:8@16@24^@32  imp=0x7ffb08f9bb34
      - copyIOSurfaceSharedTextureProperties:  : @24@0:8@16  imp=0x7ffb08f9bb40
      - deserializeCompileTimeStats:addToDictionary:  : v32@0:8@16@24  imp=0x7ffb08f9bb4c
      - endCollectingPipelineDescriptors  : @16@0:8  imp=0x7ffb08f9bb58
      - getBVHBuilderLock  : ^{os_unfair_lock_s=I}16@0:8  imp=0x7ffb08f9bb64
      - getRawBVHBuilderPtr  : @16@0:8  imp=0x7ffb08f9bb70
      - getShaderCacheKeys  : ^v16@0:8  imp=0x7ffb08f9bb7c
      - getSurfaceMode:width:height:forId:  : i44@0:8^Q16^I24^I32I40  imp=0x7ffb08f9bb88
      - indirectArgumentBufferDecodingData  : @16@0:8  imp=0x7ffb08f9bb94
      - isASTCPixelFormatsSupported  : c16@0:8  imp=0x7ffb08f9bba0
      - isClampToHalfBorderSupported  : c16@0:8  imp=0x7ffb08f9bbac
      - isCustomBorderColorSupported  : c16@0:8  imp=0x7ffb08f9bbb8
      - isFramebufferReadSupported  : c16@0:8  imp=0x7ffb08f9bbc4
      - isQuadDataSharingSupported  : c16@0:8  imp=0x7ffb08f9bbd0
      - isRGB10A2GammaSupported  : c16@0:8  imp=0x7ffb08f9bbdc
      - isSystemDefaultDevice  : c16@0:8  imp=0x7ffb08f9bbe8
      - mapShaderSampleBufferWithBuffer:capacity:size:  : c40@0:8^{?=III}16Q24Q32  imp=0x7ffb08f9bbf4
      - maximumComputeSubstreams  : I16@0:8  imp=0x7ffb08f9bc00
      - newBufferWithBytes:length:options:gpuAddress:  : @48@0:8r^v16Q24Q32Q40  imp=0x7ffb08f9bc0c
      - newBufferWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f9bc18
      - newBufferWithIOSurface:  : @24@0:8^{__IOSurface=}16  imp=0x7ffb08f9bc24
      - newBufferWithLength:options:gpuAddress:  : @40@0:8Q16Q24Q32  imp=0x7ffb08f9bc30
      - newComputePipelineDescriptorWithSerializedData:deserializationContext:  : @32@0:8@16@24  imp=0x7ffb08f9bc3c
      - newComputePipelineStateWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ffb08f9bc48
      - newComputePipelineStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb08f9bc54
      - newComputePipelineStateWithImageFilterFunctionsSPI:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ffb08f9bc60
      - newDagStringWithGraphs:  : @24@0:8@16  imp=0x7ffb08f9bc6c
      - newFunctionWithGLCoreIR:functionType:  : @32@0:8^v16Q24  imp=0x7ffb08f9bc78
      - newFunctionWithGLCoreIR:inputsDescription:functionType:  : @40@0:8^v16@24Q32  imp=0x7ffb08f9bc84
      - newFunctionWithGLESIR:functionType:  : @32@0:8^v16Q24  imp=0x7ffb08f9bc90
      - newFunctionWithGLESIR:inputsDescription:functionType:  : @40@0:8^v16@24Q32  imp=0x7ffb08f9bc9c
      - newFunctionWithGLIR:functionType:  : @32@0:8^v16Q24  imp=0x7ffb08f9bca8
      - newFunctionWithGLIR:inputsDescription:functionType:  : @40@0:8^v16@24Q32  imp=0x7ffb08f9bcb4
      - newGLDrawable  : @16@0:8  imp=0x7ffb08f9bcc0
      - newIndirectArgumentEncoderWithArguments:  : @24@0:8@16  imp=0x7ffb08f9bccc
      - newIndirectArgumentEncoderWithLayout:  : @24@0:8@16  imp=0x7ffb08f9bcd8
      - newLateEvalEvent  : @16@0:8  imp=0x7ffb08f9bce4
      - newLibraryWithCIFilters:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ffb08f9bcf0
      - newLibraryWithCIFiltersForComputePipeline:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ffb08f9bcfc
      - newLibraryWithDAG:functions:error:  : @40@0:8@16@24^@32  imp=0x7ffb08f9bd08
      - newLibraryWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ffb08f9bd14
      - newLibraryWithDescriptorSPI:error:  : @32@0:8@16^@24  imp=0x7ffb08f9bd20
      - newLibraryWithGraphs:functions:error:  : @40@0:8@16@24^@32  imp=0x7ffb08f9bd2c
      - newLibraryWithGraphsSPI:functions:error:  : @40@0:8@16@24^@32  imp=0x7ffb08f9bd38
      - newLibraryWithImageFilterFunctionsSPI:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ffb08f9bd44
      - newLibraryWithStitchedDescriptorSPI:error:  : @32@0:8@16^@24  imp=0x7ffb08f9bd50
      - newMotionEstimationPipelineWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f9bd5c
      - newPipelineLibraryWithFilePath:error:  : @32@0:8@16^@24  imp=0x7ffb08f9bd68
      - newRenderPipelineDescriptorWithSerializedData:deserializationContext:  : @32@0:8@16@24  imp=0x7ffb08f9bd74
      - newRenderPipelineStateWithTileDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ffb08f9bd80
      - newRenderPipelineStateWithTileDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb08f9bd8c
      - newResourceGroupFromResources:count:  : @32@0:8r^@16Q24  imp=0x7ffb08f9bd98
      - newStructTypeWithSerializedData:  : @24@0:8@16  imp=0x7ffb08f9bda4
      - newTextureLayoutWithDescriptor:isHeapOrBufferBacked:  : @28@0:8@16c24  imp=0x7ffb08f9bdb0
      - newTextureWithBytesNoCopy:length:descriptor:deallocator:  : @48@0:8^v16Q24@32@?40  imp=0x7ffb08f9bdbc
      - newTileRenderPipelineDescriptorWithSerializedData:deserializationContext:  : @32@0:8@16@24  imp=0x7ffb08f9bdc8
      - reserveGPUAddressRange:  : c32@0:8{_NSRange=QQ}16  imp=0x7ffb08f9bdd4
      - reserveResourceIndicesForResourceType:indices:indexCount:  : v40@0:8Q16^Q24Q32  imp=0x7ffb08f9bde0
      - resourcePatchingTypeForResourceType:  : Q24@0:8Q16  imp=0x7ffb08f9bdec
      - serializeComputePipelineDescriptor:  : @24@0:8@16  imp=0x7ffb08f9bdf8
      - serializeRenderPipelineDescriptor:  : @24@0:8@16  imp=0x7ffb08f9be04
      - serializeStructType:  : @24@0:8@16  imp=0x7ffb08f9be10
      - serializeStructType:version:  : @28@0:8@16I24  imp=0x7ffb08f9be1c
      - serializeTileRenderPipelineDescriptor:  : @24@0:8@16  imp=0x7ffb08f9be28
      - setIndirectArgumentBufferDecodingData:  : v24@0:8@16  imp=0x7ffb08f9be34
      - setRawBVHBuilderPtr:  : v24@0:8@16  imp=0x7ffb08f9be40
      - setShaderDebugInfoCaching:  : v20@0:8c16  imp=0x7ffb08f9be4c
      - setupMPSFunctionTable:  : v24@0:8^{MPSFunctionTable=}16  imp=0x7ffb08f9be58
      - shaderDebugInfoCaching  : c16@0:8  imp=0x7ffb08f9be64
      - sparseTexturesSupport  : Q16@0:8  imp=0x7ffb08f9be70
      - startCollectingPipelineDescriptors  : v16@0:8  imp=0x7ffb08f9be7c
      - startCollectingPipelineDescriptorsUsingPrefixForNames:  : v24@0:8@16  imp=0x7ffb08f9be88
      - supportsPrimitiveType:  : c24@0:8Q16  imp=0x7ffb08f9be94
      - unmapShaderSampleBuffer  : v16@0:8  imp=0x7ffb08f9bea0
      - writeMeshShaderEmulatorDataStructureHeader:meshShaderPSO:scalingFactor:  : v40@0:8^{?=IIIIIIIIIIIIIIIIIIIIIIIIIIII[4I]}16@24Q32  imp=0x7ffb08f9beac
  property supportsBufferlessClientStorageTexture : Tc,R,N
  property supportsComputeMemoryBarrier : Tc,R,N
  property supportsRenderMemoryBarrier : Tc,R,N
  property supportsPartialRenderMemoryBarrier : Tc,R,N
  property supportsArgumentBuffersTier2 : Tc,R,N
  property supportsReadWriteTextureArgumentsTier2 : Tc,R,N
  property supportsStreamingCodecSignaling : Tc,R,N
  property supportsProgrammableSamplePositions : Tc,R,N
  property supportsLargeFramebufferConfigs : Tc,R,N
  property supportsCustomBorderColor : Tc,R,N
  property supportsSamplerAddressModeClampToHalfBorder : Tc,R,N
  property supportsBCTextureCompression : Tc,R,N
  property supports3DBCTextures : Tc,R,N
  property supportsRGBA10A2Gamma : Tc,R,N
  property supportsBGR10A2 : Tc,R,N
  property supportsPrimitiveRestartOverride : Tc,R,N
  property supportsGlobalVariableRelocation : Tc,R,N
  property supportsGlobalVariableRelocationRender : Tc,R,N
  property supportsGlobalVariableRelocationCompute : Tc,R,N
  property supportsTLS : Tc,R,N
  property supportsGlobalVariableBindings : Tc,R,N
  property supportsGlobalVariableBindingInDylibs : Tc,R,N
  property supports32bpcMSAATextures : Tc,R,N
  property supports32BitMSAA : Tc,R,N
  property supports32BitFloatFiltering : Tc,R,N
  property supportsQueryTextureLOD : Tc,R,N
  property supportsVertexAmplification : Tc,R,N
  property supportsSamplerReductionMode : Tc,R,N
  property supportsPlacementHeaps : Tc,R,N
  property supportsOpenCLTextureWriteSwizzles : Tc,R,N
  property supportsPullModelInterpolation : Tc,R,N
  property supportsInt64 : Tc,R,N
  property supportsFixedLinePointFillDepthGradient : Tc,R,N
  property supportsLateEvalEvent : Tc,R,N
  property supportsNonZeroTextureWriteLOD : Tc,R,N
  property supportsSharedTextureHandles : Tc,R,N
  property supportsBufferPrefetchStatistics : Tc,R,N
  property supportsLimitedYUVFormats : Tc,R,N
  property supportsNonPrivateDepthStencilTextures : Tc,R,N
  property supportsNonPrivateMSAATextures : Tc,R,N
  property supportsSharedStorageHeapResources : Tc,R,N
  property supportsSharedStorageTextures : Tc,R,N
  property supportsLinearTextureFromSharedBuffer : Tc,R,N
  property supportsPipelineLibraries : Tc,R,N
  property supportsFragmentOnlyEncoders : Tc,R,N
  property supportsBufferWithIOSurface : Tc,R,N
  property supportsProgrammableBlending : Tc,R,N
  property supportsRenderToLinearTextures : Tc,R,N
  property supportsMemorylessRenderTargets : Tc,R,N
  property supportsFastMathInfNaNPropagation : Tc,R,N
  property supportsInvariantVertexPosition : Tc,R,N
  property supportsShaderLODAverage : Tc,R,N
  property supportsRelaxedTextureViewRequirements : Tc,R,N
  property supportsSeparateDepthStencil : Tc,R,N
  property supportsGPUStatistics : Tc,R,N
  property supportsCompressedTextureViewSPI : Tc,R,N
  property supportsRenderTargetTextureRotation : Tc,R,N
  property supportsDynamicControlPointCount : Tc,R,N
  property supportsIABHashForTools : Tc,R,N
  property supportsBinaryArchives : Tc,R,N
  property supportsBinaryLibraries : Tc,R,N
  property supportsDeadlineProfile : Tc,R,N
  property supportsFillTexture : Tc,R,N
  property supportsSetThreadgroupPackingDisabled : Tc,R,N
  property supportsASTCTextureCompression : Tc,R,N
  property supportsExtendedYUVFormats : Tc,R,N
  property supportsPublicXR10Formats : Tc,R,N
  property supportsSRGBwrites : Tc,R,N
  property supportsDepthClipMode : Tc,R,N
  property supportsResourceHeaps : Tc,R,N
  property supportsArgumentBuffers : Tc,R,N
  property supportsPacked32TextureBufferWrites : Tc,R,N
  property supports3DASTCTextures : Tc,R,N
  property supportsExtendedXR10Formats : Tc,R,N
  property supportsFragmentBufferWrites : Tc,R,N
  property supportsCountingOcclusionQuery : Tc,R,N
  property supportsBaseVertexInstanceDrawing : Tc,R,N
  property supportsIndirectDrawAndDispatch : Tc,R,N
  property supportsTessellation : Tc,R,N
  property supportsReadWriteBufferArguments : Tc,R,N
  property supportsArrayOfTextures : Tc,R,N
  property supportsArrayOfSamplers : Tc,R,N
  property supportsCombinedMSAAStoreAndResolveAction : Tc,R,N
  property supportsMutableTier1ArgumentBuffers : Tc,R,N
  property supportsSamplerCompareFunction : Tc,R,N
  property supportsMSAADepthResolve : Tc,R,N
  property supportsMSAAStencilResolve : Tc,R,N
  property supportsMSAADepthResolveFilter : Tc,R,N
  property supportsGFXIndirectCommandBuffers : Tc,R,N
  property supportsCMPIndirectCommandBuffers : Tc,R,N
  property supportsIndirectStageInRegion : Tc,R,N
  property supportsIndirectTextures : Tc,R,N
  property supportsNorm16BCubicFiltering : Tc,R,N
  property supportsTextureOutOfBoundsReads : Tc,R,N
  property supportsTextureSwizzle : Tc,R,N
  property supportsAlphaYUVFormats : Tc,R,N
  property supportsMemoryOrderAtomics : Tc,R,N
  property supportsQuadGroup : Tc,R,N
  property supportsRenderTextureWrites : Tc,R,N
  property supportsImageBlocks : Tc,R,N
  property supportsTileShaders : Tc,R,N
  property supportsImageBlockSampleCoverageControl : Tc,R,N
  property supportsNativeHardwareFP16 : Tc,R,N
  property supportsPostDepthCoverage : Tc,R,N
  property supportsMipLevelsSmallerThanBlockSize : Tc,R,N
  property supportsNonUniformThreadgroupSize : Tc,R,N
  property supportsReadWriteTextureArguments : Tc,R,N
  property supportsReadWriteTextureCubeArguments : Tc,R,N
  property supportsTextureCubeArray : Tc,R,N
  property supportsQuadShufflesAndBroadcast : Tc,R,N
  property supportsConcurrentComputeDispatch : Tc,R,N
  property supportsRenderPassWithoutRenderTarget : Tc,R,N
  property supportsRasterOrderGroups : Tc,R,N
  property supportsRasterOrderGroupsColorAttachment : Tc,R,N
  property supportsDynamicAttributeStride : Tc,R,N
  property supportsLinearTexture2DArray : Tc,R,N
  property supportsNonSquareTileShaders : Tc,R,N
  property supportsSeparateVisibilityAndShadingRate : Tc,R,N
  property supports2DLinearTexArraySPI : Tc,R,N
  property supportsLayeredRendering : Tc,R,N
  property supportsViewportAndScissorArray : Tc,R,N
  property supportsIndirectTessellation : Tc,R,N
  property supportsMSAAStencilResolveFilter : Tc,R,N
  property supportsStencilFeedback : Tc,R,N
  property supportsFP32TessFactors : Tc,R,N
  property supportsUnalignedVertexFetch : Tc,R,N
  property supportsExtendedVertexFormats : Tc,R,N
  property supportsResourceDetachBacking : Tc,R,N
  property supportsBufferWithAddressRanges : Tc,R,N
  property supportsHeapWithAddressRanges : Tc,R,N
  property supportsSIMDGroup : Tc,R,N
  property supportsShaderMinLODClamp : Tc,R,N
  property supportsSIMDShufflesAndBroadcast : Tc,R,N
  property supportsWritableArrayOfTextures : Tc,R,N
  property supportsVariableRateRasterization : Tc,R,N
  property supportsYCBCRFormats : Tc,R,N
  property supportsYCBCRFormatsPQ : Tc,R,N
  property supportsYCBCRFormats12 : Tc,R,N
  property supportsYCBCRFormatsXR : Tc,R,N
  property supportsASTCHDRTextureCompression : Tc,R,N
  property supportsSparseTextures : Tc,R,N
  property supportsSparseHeaps : Tc,R,N
  property supportsIndirectWritableTextures : Tc,R,N
  property supportsFunctionPointers : Tc,R,N
  property supportsDynamicLibraries : Tc,R,N
  property supportsStatefulDynamicLibraries : Tc,R,N
  property supportsRenderDynamicLibraries : Tc,R,N
  property supportsFunctionPointersFromRender : Tc,R,N
  property supportsSharedFunctionTables : Tc,R,N
  property supportsRaytracingFromRender : Tc,R,N
  property supportsPrimitiveMotionBlur : Tc,R,N
  property supportsRayTracingExtendedVertexFormats : Tc,R,N
  property supportsHeapAccelerationStructureAllocation : Tc,R,N
  property supportsRayTracingPerPrimitiveData : Tc,R,N
  property supportsRayTracingTraversalMetrics : Tc,R,N
  property supportsRayTracingBuffersFromTables : Tc,R,N
  property supportsRayTracingAccelerationStructureCPUDeserialization : Tc,R,N
  property supportsRayTracingMultiLevelInstancing : Tc,R,N
  property supportsRayTracingIndirectInstanceAccelerationStructureBuild : Tc,R,N
  property supportsRayTracingGPUTableUpdateBuffers : Tc,R,N
  property supportsRayTracingCurves : Tc,R,N
  property supportsShaderBarycentricCoordinates : Tc,R,N
  property supportsBlackOrWhiteSamplerBorderColors : Tc,R,N
  property supportsMirrorClampToEdgeSamplerMode : Tc,R,N
  property supportsSIMDReduction : Tc,R,N
  property supportsDepthClipModeClampExtended : Tc,R,N
  property supportsTexture2DMultisampleArray : Tc,R,N
  property supportsForceSeamsOnCubemaps : Tc,R,N
  property supportsFloat16BCubicFiltering : Tc,R,N
  property supportsFloat16InfNanFiltering : Tc,R,N
  property supportsRTZRounding : Tc,R,N
  property supportsAnisoSampleFix : Tc,R,N
  property supportsYCBCRPackedFormatsPQ : Tc,R,N
  property supportsYCBCRPackedFormats12 : Tc,R,N
  property supportsYCBCRPackedFormatsXR : Tc,R,N
  property supportsBufferBoundsChecking : Tc,R,N
  property supportsForkJoin : Tc,R,N
  property supportsDevicePartitioning : Tc,R,N
  property supportsComputeCompressedTextureWrite : Tc,R,N
  property supportsSIMDGroupMatrix : Tc,R,N
  property supportsInterchangeTiled : Tc,R,N
  property supportsQuadReduction : Tc,R,N
  property supportsVirtualSubstreams : Tc,R,N
  property supportsSIMDShuffleAndFill : Tc,R,N
  property supportsBfloat16Format : Tc,R,N
  property supportsSparseDepthAttachments : Tc,R,N
  property supportsAtomicUlongVoidMinMax : Tc,R,N
  property supportsLossyCompression : Tc,R,N
  property supportsAtomicFloat : Tc,R,N
  property supportsMeshShaders : Tc,R,N
  property supportsFunctionPointersFromMesh : Tc,R,N
  property supportsMeshShadersInICB : Tc,R,N
  property supportsMeshRenderDynamicLibraries : Tc,R,N
  property supportsBfloat16Buffers : Tc,R,N
  property supportsCommandBufferJump : Tc,R,N
  property supportsColorSpaceConversionMatrixSelection : Tc,R,N
  property supportsPerPlaneCompression : Tc,R,N
  property supportsConditionalLoadStore : Tc,R,N
  property supportsStackOverflowErrorCode : Tc,R,N
  property supportsRayTracingICBs : Tc,R,N
  property supportsPerformanceStateAssertion : Tc,R,N
  property supportsExplicitVisibilityGroups : Tc,R,N
  property supportsRayTracingMatrixLayout : Tc,R,N
  property supportsRayTracingDirectIntersectionResultAccess : Tc,R,N
  property supportsRayTracingPerComponentMotionInterpolation : Tc,R,N
  property supportsExtendedSamplerLODBiasRange : Tc,R,N
  property supportsDeviceCoherency : Tc,R,N
  property bufferRobustnessSupport : TQ,R
  property deviceCreationFlags : TQ,R
  property gpuAssertionsEnabled : Tc,GareGPUAssertionsEnabled,SsetGPUAssertionsEnabled:
  property writableHeapsEnabled : Tc,GareWritableHeapsEnabled,SsetWritableHeapsEnabled:
  property commandBufferErrorOptions : TQ,N
  property BCTextureCompressionSupported : Tc,R,GisBCTextureCompressionSupported
  property targetDeviceInfo : Tr^{MTLTargetDeviceArch=QI*},R
  property targetDeviceArchitecture : T@"MTLTargetDeviceArchitecture",R
  property shaderDebugInfoCaching : Tc,?
  property systemDefaultDevice : Tc,?,R,GisSystemDefaultDevice
  property ASTCPixelFormatsSupported : Tc,?,R,GisASTCPixelFormatsSupported
  property framebufferReadSupported : Tc,?,R,GisFramebufferReadSupported
  property magicMipmapSupported : Tc,R,GisMagicMipmapSupported
  property halfFPConfig : TQ,R
  property singleFPConfig : TQ,R
  property doubleFPConfig : TQ,R
  property metalAssertionsEnabled : Tc,N
  property featureProfile : TQ,R
  property limits : Tr^{?=IIIIIIIIIIIIIIIIIIIIIIIIIIffIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIQ},R
  property maxFramebufferStorageBits : TQ,R
  property linearTextureArrayAlignmentBytes : TQ,R
  property linearTextureArrayAlignmentSlice : TQ,R
  property maxTileBuffers : TQ,R
  property maxTileTextures : TQ,R
  property maxTileSamplers : TQ,R
  property maxTileInlineDataSize : TQ,R
  property minTilePixels : TQ,R
  property maxColorAttachments : TQ,R
  property maxVertexAttributes : TQ,R
  property maxVertexBuffers : TQ,R
  property maxVertexTextures : TQ,R
  property maxVertexSamplers : TQ,R
  property maxVertexInlineDataSize : TQ,R
  property maxInterpolants : TQ,R
  property maxFragmentBuffers : TQ,R
  property maxFragmentTextures : TQ,R
  property maxFragmentSamplers : TQ,R
  property maxFragmentInlineDataSize : TQ,R
  property maxComputeBuffers : TQ,R
  property maxComputeTextures : TQ,R
  property maxComputeSamplers : TQ,R
  property maxComputeInlineDataSize : TQ,R
  property maxComputeLocalMemorySizes : TQ,R
  property maxTotalComputeThreadsPerThreadgroup : TQ,R
  property maxComputeThreadgroupMemory : TQ,R
  property maxLineWidth : Tf,R
  property maxPointSize : Tf,R
  property maxVisibilityQueryOffset : TQ,R
  property minConstantBufferAlignmentBytes : TQ,R
  property minBufferNoCopyAlignmentBytes : TQ,R
  property maxTextureWidth1D : TQ,R
  property maxTextureWidth2D : TQ,R
  property maxTextureHeight2D : TQ,R
  property maxTextureWidth3D : TQ,R
  property maxTextureHeight3D : TQ,R
  property maxTextureDepth3D : TQ,R
  property maxTextureDimensionCube : TQ,R
  property maxTextureLayers : TQ,R
  property linearTextureAlignmentBytes : TQ,R
  property iosurfaceTextureAlignmentBytes : TQ,R
  property iosurfaceReadOnlyTextureAlignmentBytes : TQ,R
  property deviceLinearTextureAlignmentBytes : TQ,R
  property deviceLinearReadOnlyTextureAlignmentBytes : TQ,R
  property maxFunctionConstantIndices : TQ,R
  property maxComputeThreadgroupMemoryAlignmentBytes : TQ,R
  property maxInterpolatedComponents : TQ,R
  property maxTessellationFactor : TQ,R
  property maxIndirectBuffers : TQ,R
  property maxIndirectTextures : TQ,R
  property maxIndirectSamplers : TQ,R
  property maxIndirectSamplersPerDevice : TQ,R
  property maxFenceInstances : TQ,R
  property maxViewportCount : TQ,R
  property maxCustomSamplePositions : TQ,R
  property maxVertexAmplificationFactor : TQ,R
  property maxVertexAmplificationCount : TQ,R
  property maxTextureBufferWidth : TQ,R
  property maxComputeAttributes : TQ,R
  property maxIOCommandsInFlight : TQ,R
  property maxPredicatedNestingDepth : TQ,R
  property maxAccelerationStructureLevels : TQ,R
  property maxConstantBufferArguments : TQ,R
  property acceleratorPort : TI,R
  property supportPriorityBand : Tc,R
  property sharedMemorySize : TQ,R
  property dedicatedMemorySize : TQ,R
  property currentCommandQueueCount : TQ,R
  property commandQueueLimit : TQ,R
  property indirectArgumentBufferCapabilities : T{IndirectArgumentBufferCapabilities=b1b1b1b29},R
  property quadDataSharingSupported : Tc,?,R,GisQuadDataSharingSupported
  property sparseTexturesSupport : TQ,?,R
  property float32FilteringSupported : Tc,R,GisFloat32FilteringSupported
  property msaa32bSupported : Tc,R,GisMsaa32bSupported
  property RTZRoundingSupported : Tc,R,GisRTZRoundingSupported
  property defaultTextureWriteRoundingMode : Tq,R
  property AnisoSampleFixSupported : Tc,R,GisAnisoSampleFixSupported
  property FixedLinePointFillDepthGradientSupported : Tc,R,GisFixedLinePointFillDepthGradientSupported
  property samplerReductionModeSupport : TQ,R
  property largeMRTSupported : Tc,R,GisLargeMRTSupported
  property maxRasterizationRateLayerCount : TQ,R
  property RGB10A2GammaSupported : Tc,?,R,GisRGB10A2GammaSupported
  property CustomBorderColorSupported : Tc,?,R,GisCustomBorderColorSupported
  property ClampToHalfBorderSupported : Tc,?,R,GisClampToHalfBorderSupported
  property placementHeapSupported : Tc,R,GisPlacementHeapSupported
  property GPUBVHBuilder : T@"MTLGPUBVHBuilder",R
  property requiresRaytracingEmulation : Tc,R
  property latestSupportedGenericBVHVersion : TQ,R
  property pluginData : T@"NSDictionary",C,N
  property requiresMeshShaderEmulation : Tc,R
  property currentPerformanceState : Tq,R,N
  property maxConcurrentExecutingCompilationTasks : TQ,R
  property maxAccelerationStructureTraversalDepth : TQ,R
  property requiresBFloat16Emulation : Tc,R

## MTLHeap
  required_instance (21):
      - type  : q16@0:8  imp=0x7ffb08f99e38
      - resourceOptions  : Q16@0:8  imp=0x7ffb08f99e44
      - cpuCacheMode  : Q16@0:8  imp=0x7ffb08f99e50
      - currentAllocatedSize  : Q16@0:8  imp=0x7ffb08f99e5c
      - device  : @16@0:8  imp=0x7ffb08f99e68
      - hazardTrackingMode  : Q16@0:8  imp=0x7ffb08f99e74
      - label  : @16@0:8  imp=0x7ffb08f99e80
      - maxAvailableSizeWithAlignment:  : Q24@0:8Q16  imp=0x7ffb08f99e8c
      - newAccelerationStructureWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f99e98
      - newAccelerationStructureWithDescriptor:offset:  : @32@0:8@16Q24  imp=0x7ffb08f99ea4
      - newAccelerationStructureWithSize:  : @24@0:8Q16  imp=0x7ffb08f99eb0
      - newAccelerationStructureWithSize:offset:  : @32@0:8Q16Q24  imp=0x7ffb08f99ebc
      - newBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ffb08f99ec8
      - newBufferWithLength:options:offset:  : @40@0:8Q16Q24Q32  imp=0x7ffb08f99ed4
      - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f99ee0
      - newTextureWithDescriptor:offset:  : @32@0:8@16Q24  imp=0x7ffb08f99eec
      - setLabel:  : v24@0:8@16  imp=0x7ffb08f99ef8
      - setPurgeableState:  : Q24@0:8Q16  imp=0x7ffb08f99f04
      - size  : Q16@0:8  imp=0x7ffb08f99f10
      - storageMode  : Q16@0:8  imp=0x7ffb08f99f1c
      - usedSize  : Q16@0:8  imp=0x7ffb08f99f28
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property storageMode : TQ,R
  property cpuCacheMode : TQ,R
  property hazardTrackingMode : TQ,R
  property resourceOptions : TQ,R
  property size : TQ,R
  property usedSize : TQ,R
  property currentAllocatedSize : TQ,R
  property type : Tq,R

## MTLHeapSPI
  required_instance (5):
      - formattedDescription:  : @24@0:8Q16  imp=0x7ffb08f99f40
      - memoryPoolId  : Q16@0:8  imp=0x7ffb08f99f4c
      - newAccelerationStructureWithSize:offset:resourceIndex:  : @40@0:8Q16Q24Q32  imp=0x7ffb08f99f58
      - newAccelerationStructureWithSize:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ffb08f99f64
      - unfilteredResourceOptions  : Q16@0:8  imp=0x7ffb08f99f70
  optional_instance (4):
      - detachBacking  : c16@0:8  imp=0x7ffb08f9bec0
      - gpuAddress  : Q16@0:8  imp=0x7ffb08f9becc
      - protectionOptions  : Q16@0:8  imp=0x7ffb08f9bed8
      - replaceBackingWithRanges:readOnly:  : c28@0:8@16c24  imp=0x7ffb08f9bee4
  property unfilteredResourceOptions : TQ,R
  property gpuAddress : TQ,?,R,N
  property protectionOptions : TQ,?,R,N
  property memoryPoolId : TQ,R,N

## MTLIndirectArgumentEncoder
  required_instance (15):
      - setRenderPipelineState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08f99f88
      - alignment  : Q16@0:8  imp=0x7ffb08f99f94
      - constantDataAtIndex:  : ^v24@0:8Q16  imp=0x7ffb08f99fa0
      - device  : @16@0:8  imp=0x7ffb08f99fac
      - encodedLength  : Q16@0:8  imp=0x7ffb08f99fb8
      - label  : @16@0:8  imp=0x7ffb08f99fc4
      - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08f99fd0
      - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08f99fdc
      - setLabel:  : v24@0:8@16  imp=0x7ffb08f99fe8
      - setRenderPipelineStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08f99ff4
      - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08f9a000
      - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08f9a00c
      - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08f9a018
      - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08f9a024
      - setIndirectArgumentBuffer:offset:  : v32@0:8@16Q24  imp=0x7ffb08f9a030
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property encodedLength : TQ,R
  property alignment : TQ,R

## MTLIndirectArgumentEncoderSPI
  required_instance (1):
      - layout  : @16@0:8  imp=0x7ffb08f9a048
  property layout : T@"_MTLIndirectArgumentBufferLayout",R,N

## MTLIndirectCommandBuffer
  required_instance (5):
      - resetWithRange:  : v32@0:8{_NSRange=QQ}16  imp=0x7ffb08f9a060
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ffb08f9a06c
      - indirectComputeCommandAtIndex:  : @24@0:8Q16  imp=0x7ffb08f9a078
      - indirectRenderCommandAtIndex:  : @24@0:8Q16  imp=0x7ffb08f9a084
      - size  : Q16@0:8  imp=0x7ffb08f9a090
  property size : TQ,R
  property gpuResourceID : T{MTLResourceID=Q},R

## MTLIndirectCommandBufferSPI
  required_instance (4):
      - uniqueIdentifier  : Q16@0:8  imp=0x7ffb08f9a0a8
      - getHeader:headerSize:  : v32@0:8^^v16^Q24  imp=0x7ffb08f9a0b4
      - gpuHandle  : Q16@0:8  imp=0x7ffb08f9a0c0
      - storageMode  : Q16@0:8  imp=0x7ffb08f9a0cc
  optional_instance (2):
      - gpuAddress  : Q16@0:8  imp=0x7ffb08f9bef8
      - resourceIndex  : Q16@0:8  imp=0x7ffb08f9bf04
  property uniqueIdentifier : TQ,R
  property storageMode : TQ,R
  property gpuAddress : TQ,?,R,N
  property resourceIndex : TQ,?,R,N
  property gpuHandle : TQ,R

## MTLIndirectComputeCommand
  required_instance (11):
      - setKernelBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08f9a0e0
      - clearBarrier  : v16@0:8  imp=0x7ffb08f9a0ec
      - concurrentDispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb08f9a0f8
      - concurrentDispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb08f9a104
      - reset  : v16@0:8  imp=0x7ffb08f9a110
      - setBarrier  : v16@0:8  imp=0x7ffb08f9a11c
      - setComputePipelineState:  : v24@0:8@16  imp=0x7ffb08f9a128
      - setImageblockWidth:height:  : v32@0:8Q16Q24  imp=0x7ffb08f9a134
      - setKernelBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb08f9a140
      - setStageInRegion:  : v64@0:8{?={?=QQQ}{?=QQQ}}16  imp=0x7ffb08f9a14c
      - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08f9a158

## MTLIndirectComputeCommandSPI
  required_instance (12):
      - dispatchThreadgroupsArguments  : @16@0:8  imp=0x7ffb08f9a170
      - dispatchThreadsArguments  : @16@0:8  imp=0x7ffb08f9a17c
      - getCommandType  : Q16@0:8  imp=0x7ffb08f9a188
      - getImageBlockSize  : @16@0:8  imp=0x7ffb08f9a194
      - getKernelAttributeStrideAtIndex:  : Q24@0:8Q16  imp=0x7ffb08f9a1a0
      - getKernelBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb08f9a1ac
      - getKernelBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ffb08f9a1b8
      - getOptimizedStatus  : Q16@0:8  imp=0x7ffb08f9a1c4
      - getPipelineStateUniqueIdentifier  : Q16@0:8  imp=0x7ffb08f9a1d0
      - getStageInRegion  : {?={?=QQQ}{?=QQQ}}16@0:8  imp=0x7ffb08f9a1dc
      - getThreadgroupMemoryLengthAtIndex:  : Q24@0:8Q16  imp=0x7ffb08f9a1e8
      - hasBarrier  : c16@0:8  imp=0x7ffb08f9a1f4

## MTLIndirectRenderCommand
  required_instance (16):
      - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08f9a208
      - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08f9a214
      - clearBarrier  : v16@0:8  imp=0x7ffb08f9a220
      - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:  : v112@0:8Q16Q24Q32@40Q48@56Q64Q72Q80@88Q96Q104  imp=0x7ffb08f9a22c
      - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ffb08f9a238
      - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb08f9a244
      - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb08f9a250
      - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:  : v96@0:8Q16Q24Q32@40Q48Q56Q64@72Q80Q88  imp=0x7ffb08f9a25c
      - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ffb08f9a268
      - reset  : v16@0:8  imp=0x7ffb08f9a274
      - setBarrier  : v16@0:8  imp=0x7ffb08f9a280
      - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08f9a28c
      - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08f9a298
      - setObjectThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08f9a2a4
      - setRenderPipelineState:  : v24@0:8@16  imp=0x7ffb08f9a2b0
      - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb08f9a2bc

## MTLIndirectRenderCommandSPI
  required_instance (25):
      - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08f9a2d0
      - clearBarrier  : v16@0:8  imp=0x7ffb08f9a2dc
      - drawArguments  : @16@0:8  imp=0x7ffb08f9a2e8
      - drawIndexedArguments  : @16@0:8  imp=0x7ffb08f9a2f4
      - drawIndexedPatchesArguments  : @16@0:8  imp=0x7ffb08f9a300
      - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb08f9a30c
      - drawMeshThreadgroupsArguments  : @16@0:8  imp=0x7ffb08f9a318
      - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb08f9a324
      - drawMeshThreadsArguments  : @16@0:8  imp=0x7ffb08f9a330
      - drawPatchesArguments  : @16@0:8  imp=0x7ffb08f9a33c
      - getCommandType  : Q16@0:8  imp=0x7ffb08f9a348
      - getFragmentBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb08f9a354
      - getFragmentBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ffb08f9a360
      - getMeshBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb08f9a36c
      - getObjectBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb08f9a378
      - getObjectThreadgroupMemoryLengthAtIndex:  : Q24@0:8Q16  imp=0x7ffb08f9a384
      - getOptimizedStatus  : Q16@0:8  imp=0x7ffb08f9a390
      - getPipelineStateUniqueIdentifier  : Q16@0:8  imp=0x7ffb08f9a39c
      - getTessellationFactorArguments  : @16@0:8  imp=0x7ffb08f9a3a8
      - getVertexAttributeStrideAtIndex:  : Q24@0:8Q16  imp=0x7ffb08f9a3b4
      - getVertexBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb08f9a3c0
      - getVertexBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ffb08f9a3cc
      - hasBarrier  : c16@0:8  imp=0x7ffb08f9a3d8
      - setBarrier  : v16@0:8  imp=0x7ffb08f9a3e4
      - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08f9a3f0

## MTLMotionEstimationPipeline
  required_instance (2):
      - textureHeight  : Q16@0:8  imp=0x7ffb08f9a408
      - textureWidth  : Q16@0:8  imp=0x7ffb08f9a414
  property textureWidth : TQ,R,N
  property textureHeight : TQ,R,N

## MTLParallelRenderCommandEncoder
  required_instance (7):
      - renderCommandEncoder  : @16@0:8  imp=0x7ffb08f9a428
      - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08f9a434
      - setColorStoreActionOptions:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08f9a440
      - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ffb08f9a44c
      - setDepthStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb08f9a458
      - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ffb08f9a464
      - setStencilStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb08f9a470

## MTLParallelRenderCommandEncoderSPI
  required_instance (2):
      - separateCommits  : c16@0:8  imp=0x7ffb08f9a488
      - setSeparateCommits:  : v20@0:8c16  imp=0x7ffb08f9a494
  optional_instance (1):
      - sampledRenderCommandEncoderWithProgramInfoBuffer:capacity:  : @32@0:8^(?={?=b8b24IQQ}{?=b8b24IQQ})16Q24  imp=0x7ffb08f9bf18
  property separateCommits : Tc

## MTLPerformanceStateAssertion
  required_instance (2):
      - requestedPerformanceState  : q16@0:8  imp=0x7ffb08f9a4a8
      - wasPerformanceStateAssertionMaintained  : c16@0:8  imp=0x7ffb08f9a4b4
  property requestedPerformanceState : Tq,R
  property wasPerformanceStateAssertionMaintained : Tc,R

## MTLPipelineStateWithProgramAddressTable
  required_instance (1):
      - pipelineBinaries  : @16@0:8  imp=0x7ffb08f9a4c8

## MTLRasterizationRateMap
  required_instance (10):
      - copyParameterDataToBuffer:offset:  : v32@0:8@16Q24  imp=0x7ffb08f9a4e0
      - device  : @16@0:8  imp=0x7ffb08f9a4ec
      - label  : @16@0:8  imp=0x7ffb08f9a4f8
      - layerCount  : Q16@0:8  imp=0x7ffb08f9a504
      - mapPhysicalToScreenCoordinates:forLayer:  : {?=ff}32@0:8{?=ff}16Q24  imp=0x7ffb08f9a510
      - mapScreenToPhysicalCoordinates:forLayer:  : {?=ff}32@0:8{?=ff}16Q24  imp=0x7ffb08f9a51c
      - parameterBufferSizeAndAlign  : {?=QQ}16@0:8  imp=0x7ffb08f9a528
      - physicalGranularity  : {?=QQQ}16@0:8  imp=0x7ffb08f9a534
      - physicalSizeForLayer:  : {?=QQQ}24@0:8Q16  imp=0x7ffb08f9a540
      - screenSize  : {?=QQQ}16@0:8  imp=0x7ffb08f9a54c
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",R
  property screenSize : T{?=QQQ},R
  property physicalGranularity : T{?=QQQ},R
  property layerCount : TQ,R
  property parameterBufferSizeAndAlign : T{?=QQ},R

## MTLRenderCommandEncoder
  required_instance (129):
      - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08f9a560
      - setScissorRect:  : v48@0:8{?=QQQQ}16  imp=0x7ffb08f9a56c
      - setTileSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08f9a578
      - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08f9a584
      - useHeap:stages:  : v32@0:8@16Q24  imp=0x7ffb08f9a590
      - setMeshSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08f9a59c
      - setVisibilityResultMode:offset:  : v32@0:8Q16Q24  imp=0x7ffb08f9a5a8
      - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ffb08f9a5b4
      - dispatchThreadsPerTile:  : v40@0:8{?=QQQ}16  imp=0x7ffb08f9a5c0
      - drawIndexedPatches:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v72@0:8Q16@24Q32@40Q48@56Q64  imp=0x7ffb08f9a5cc
      - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:  : v88@0:8Q16Q24Q32@40Q48@56Q64Q72Q80  imp=0x7ffb08f9a5d8
      - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:  : v56@0:8Q16Q24Q32@40Q48  imp=0x7ffb08f9a5e4
      - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:  : v64@0:8Q16Q24Q32@40Q48Q56  imp=0x7ffb08f9a5f0
      - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ffb08f9a5fc
      - drawIndexedPrimitives:indexType:indexBuffer:indexBufferOffset:indirectBuffer:indirectBufferOffset:  : v64@0:8Q16Q24@32Q40@48Q56  imp=0x7ffb08f9a608
      - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb08f9a614
      - drawMeshThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v80@0:8@16Q24{?=QQQ}32{?=QQQ}56  imp=0x7ffb08f9a620
      - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb08f9a62c
      - drawPatches:patchIndexBuffer:patchIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v56@0:8Q16@24Q32@40Q48  imp=0x7ffb08f9a638
      - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:  : v72@0:8Q16Q24Q32@40Q48Q56Q64  imp=0x7ffb08f9a644
      - drawPrimitives:indirectBuffer:indirectBufferOffset:  : v40@0:8Q16@24Q32  imp=0x7ffb08f9a650
      - drawPrimitives:vertexStart:vertexCount:  : v40@0:8Q16Q24Q32  imp=0x7ffb08f9a65c
      - drawPrimitives:vertexStart:vertexCount:instanceCount:  : v48@0:8Q16Q24Q32Q40  imp=0x7ffb08f9a668
      - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ffb08f9a674
      - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb08f9a680
      - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb08f9a68c
      - memoryBarrierWithResources:count:afterStages:beforeStages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ffb08f9a698
      - memoryBarrierWithScope:afterStages:beforeStages:  : v40@0:8Q16Q24Q32  imp=0x7ffb08f9a6a4
      - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb08f9a6b0
      - setBlendColorRed:green:blue:alpha:  : v32@0:8f16f20f24f28  imp=0x7ffb08f9a6bc
      - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08f9a6c8
      - setColorStoreActionOptions:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08f9a6d4
      - setCullMode:  : v24@0:8Q16  imp=0x7ffb08f9a6e0
      - setDepthBias:slopeScale:clamp:  : v28@0:8f16f20f24  imp=0x7ffb08f9a6ec
      - setDepthClipMode:  : v24@0:8Q16  imp=0x7ffb08f9a6f8
      - setDepthStencilState:  : v24@0:8@16  imp=0x7ffb08f9a704
      - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ffb08f9a710
      - setDepthStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb08f9a71c
      - setFragmentAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08f9a728
      - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08f9a734
      - setFragmentBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08f9a740
      - setFragmentBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08f9a74c
      - setFragmentBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb08f9a758
      - setFragmentIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08f9a764
      - setFragmentIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08f9a770
      - setFragmentSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08f9a77c
      - setFragmentSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb08f9a788
      - setFragmentSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb08f9a794
      - setFragmentSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08f9a7a0
      - setFragmentTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08f9a7ac
      - setFragmentTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08f9a7b8
      - setFragmentVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08f9a7c4
      - setFragmentVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08f9a7d0
      - setFrontFacingWinding:  : v24@0:8Q16  imp=0x7ffb08f9a7dc
      - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08f9a7e8
      - setMeshBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08f9a7f4
      - setMeshBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08f9a800
      - setMeshBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb08f9a80c
      - setMeshSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08f9a818
      - setMeshSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb08f9a824
      - setMeshSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb08f9a830
      - setMeshTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08f9a83c
      - setMeshTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08f9a848
      - setObjectBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08f9a854
      - setObjectBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08f9a860
      - setObjectBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb08f9a86c
      - setObjectSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08f9a878
      - setObjectSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb08f9a884
      - setObjectSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb08f9a890
      - setObjectSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08f9a89c
      - setObjectTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08f9a8a8
      - setObjectTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08f9a8b4
      - setObjectThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08f9a8c0
      - setRenderPipelineState:  : v24@0:8@16  imp=0x7ffb08f9a8cc
      - setScissorRects:count:  : v32@0:8r^{?=QQQQ}16Q24  imp=0x7ffb08f9a8d8
      - setStencilFrontReferenceValue:backReferenceValue:  : v24@0:8I16I20  imp=0x7ffb08f9a8e4
      - setStencilReferenceValue:  : v20@0:8I16  imp=0x7ffb08f9a8f0
      - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ffb08f9a8fc
      - setStencilStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb08f9a908
      - setTessellationFactorBuffer:offset:instanceStride:  : v40@0:8@16Q24Q32  imp=0x7ffb08f9a914
      - setTessellationFactorScale:  : v20@0:8f16  imp=0x7ffb08f9a920
      - setThreadgroupMemoryLength:offset:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffb08f9a92c
      - setTileAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08f9a938
      - setTileBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08f9a944
      - setTileBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08f9a950
      - setTileBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08f9a95c
      - setTileBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb08f9a968
      - setTileIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08f9a974
      - setTileIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08f9a980
      - setTileSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08f9a98c
      - setTileSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb08f9a998
      - setTileSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb08f9a9a4
      - setTileTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08f9a9b0
      - setTileTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08f9a9bc
      - setTileVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08f9a9c8
      - setTileVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08f9a9d4
      - setTriangleFillMode:  : v24@0:8Q16  imp=0x7ffb08f9a9e0
      - setVertexAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08f9a9ec
      - setVertexAmplificationCount:viewMappings:  : v32@0:8Q16r^{?=II}24  imp=0x7ffb08f9a9f8
      - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb08f9aa04
      - setVertexBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08f9aa10
      - setVertexBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffb08f9aa1c
      - setVertexBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ffb08f9aa28
      - setVertexBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08f9aa34
      - setVertexBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb08f9aa40
      - setVertexBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ffb08f9aa4c
      - setVertexIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08f9aa58
      - setVertexIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08f9aa64
      - setVertexSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08f9aa70
      - setVertexSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb08f9aa7c
      - setVertexSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb08f9aa88
      - setVertexSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08f9aa94
      - setVertexTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08f9aaa0
      - setVertexTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08f9aaac
      - setVertexVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08f9aab8
      - setVertexVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08f9aac4
      - setViewport:  : v64@0:8{?=dddddd}16  imp=0x7ffb08f9aad0
      - setViewports:count:  : v32@0:8r^{?=dddddd}16Q24  imp=0x7ffb08f9aadc
      - textureBarrier  : v16@0:8  imp=0x7ffb08f9aae8
      - tileHeight  : Q16@0:8  imp=0x7ffb08f9aaf4
      - tileWidth  : Q16@0:8  imp=0x7ffb08f9ab00
      - updateFence:afterStages:  : v32@0:8@16Q24  imp=0x7ffb08f9ab0c
      - useHeap:  : v24@0:8@16  imp=0x7ffb08f9ab18
      - useHeaps:count:stages:  : v40@0:8r^@16Q24Q32  imp=0x7ffb08f9ab24
      - useResource:usage:  : v32@0:8@16Q24  imp=0x7ffb08f9ab30
      - useResource:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ffb08f9ab3c
      - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ffb08f9ab48
      - useResources:count:usage:stages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ffb08f9ab54
      - waitForFence:beforeStages:  : v32@0:8@16Q24  imp=0x7ffb08f9ab60
  property tileWidth : TQ,R
  property tileHeight : TQ,R

## MTLRenderCommandEncoderSPI
  required_instance (36):
      - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08f9ab78
      - setMeshSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08f9ab84
      - addSplitHandler:  : v24@0:8@?16  imp=0x7ffb08f9ab90
      - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb08f9ab9c
      - drawMeshThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v80@0:8@16Q24{?=QQQ}32{?=QQQ}56  imp=0x7ffb08f9aba8
      - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb08f9abb4
      - isMemorylessRender  : c16@0:8  imp=0x7ffb08f9abc0
      - setDepthClipModeSPI:  : v24@0:8Q16  imp=0x7ffb08f9abcc
      - setFragmentTexture:atTextureIndex:samplerState:atSamplerIndex:  : v48@0:8@16Q24@32Q40  imp=0x7ffb08f9abd8
      - setLineWidth:  : v20@0:8f16  imp=0x7ffb08f9abe4
      - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08f9abf0
      - setMeshBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08f9abfc
      - setMeshBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08f9ac08
      - setMeshBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb08f9ac14
      - setMeshSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08f9ac20
      - setMeshSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb08f9ac2c
      - setMeshSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb08f9ac38
      - setMeshTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08f9ac44
      - setMeshTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08f9ac50
      - setMeshVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08f9ac5c
      - setMeshVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08f9ac68
      - setObjectBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08f9ac74
      - setObjectBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08f9ac80
      - setObjectBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb08f9ac8c
      - setObjectSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08f9ac98
      - setObjectSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb08f9aca4
      - setObjectSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb08f9acb0
      - setObjectSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08f9acbc
      - setObjectTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08f9acc8
      - setObjectTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08f9acd4
      - setObjectThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08f9ace0
      - setObjectVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08f9acec
      - setObjectVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08f9acf8
      - setVertexAmplificationMode:value:  : v32@0:8Q16Q24  imp=0x7ffb08f9ad04
      - useResidencySet:  : v24@0:8@16  imp=0x7ffb08f9ad10
      - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ffb08f9ad1c
  optional_instance (30):
      - setDepthCleared  : v16@0:8  imp=0x7ffb08f9bf30
      - dispatchThreadsPerTile:inRegion:  : v88@0:8{?=QQQ}16{?={?=QQQ}{?=QQQ}}40  imp=0x7ffb08f9bf3c
      - dispatchThreadsPerTile:inRegion:withRenderTargetArrayIndex:  : v92@0:8{?=QQQ}16{?={?=QQQ}{?=QQQ}}40I88  imp=0x7ffb08f9bf48
      - enableNullBufferBinds:  : v20@0:8c16  imp=0x7ffb08f9bf54
      - setAlphaTestReferenceValue:  : v20@0:8f16  imp=0x7ffb08f9bf60
      - setClipPlane:p2:p3:p4:atIndex:  : v40@0:8f16f20f24f28Q32  imp=0x7ffb08f9bf6c
      - setColorResolveTexture:slice:depthPlane:level:atIndex:  : v56@0:8@16Q24Q32Q40Q48  imp=0x7ffb08f9bf78
      - setColorResolveTexture:slice:depthPlane:level:yInvert:atIndex:  : v60@0:8@16Q24Q32Q40c48Q52  imp=0x7ffb08f9bf84
      - setCommandDataCorruptModeSPI:  : v24@0:8Q16  imp=0x7ffb08f9bf90
      - setDepthResolveTexture:slice:depthPlane:level:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb08f9bf9c
      - setDepthResolveTexture:slice:depthPlane:level:yInvert:  : v52@0:8@16Q24Q32Q40c48  imp=0x7ffb08f9bfa8
      - setFragmentSamplerState:lodMinClamp:lodMaxClamp:lodBias:atIndex:  : v44@0:8@16f24f28f32Q36  imp=0x7ffb08f9bfb4
      - setMeshAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08f9bfc0
      - setMeshIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08f9bfcc
      - setMeshIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08f9bfd8
      - setObjectAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08f9bfe4
      - setObjectIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08f9bff0
      - setObjectIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08f9bffc
      - setPointSize:  : v20@0:8f16  imp=0x7ffb08f9c008
      - setPrimitiveRestartEnabled:  : v20@0:8c16  imp=0x7ffb08f9c014
      - setPrimitiveRestartEnabled:index:  : v28@0:8c16Q20  imp=0x7ffb08f9c020
      - setProvokingVertexMode:  : v24@0:8Q16  imp=0x7ffb08f9c02c
      - setStencilCleared  : v16@0:8  imp=0x7ffb08f9c038
      - setStencilResolveTexture:slice:depthPlane:level:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb08f9c044
      - setStencilResolveTexture:slice:depthPlane:level:yInvert:  : v52@0:8@16Q24Q32Q40c48  imp=0x7ffb08f9c050
      - setTransformFeedbackState:  : v24@0:8Q16  imp=0x7ffb08f9c05c
      - setTriangleFrontFillMode:backFillMode:  : v32@0:8Q16Q24  imp=0x7ffb08f9c068
      - setVertexSamplerState:lodMinClamp:lodMaxClamp:lodBias:atIndex:  : v44@0:8@16f24f28f32Q36  imp=0x7ffb08f9c074
      - setViewportTransformEnabled:  : v20@0:8c16  imp=0x7ffb08f9c080
      - useResourceGroup:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ffb08f9c08c

## MTLRenderPipelineState
  required_instance (18):
      - maxTotalThreadgroupsPerMeshGrid  : Q16@0:8  imp=0x7ffb08f9ad30
      - device  : @16@0:8  imp=0x7ffb08f9ad3c
      - functionHandleWithFunction:stage:  : @32@0:8@16Q24  imp=0x7ffb08f9ad48
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ffb08f9ad54
      - imageblockMemoryLengthForDimensions:  : Q40@0:8{?=QQQ}16  imp=0x7ffb08f9ad60
      - imageblockSampleLength  : Q16@0:8  imp=0x7ffb08f9ad6c
      - label  : @16@0:8  imp=0x7ffb08f9ad78
      - maxTotalThreadsPerMeshThreadgroup  : Q16@0:8  imp=0x7ffb08f9ad84
      - maxTotalThreadsPerObjectThreadgroup  : Q16@0:8  imp=0x7ffb08f9ad90
      - maxTotalThreadsPerThreadgroup  : Q16@0:8  imp=0x7ffb08f9ad9c
      - meshThreadExecutionWidth  : Q16@0:8  imp=0x7ffb08f9ada8
      - newIntersectionFunctionTableWithDescriptor:stage:  : @32@0:8@16Q24  imp=0x7ffb08f9adb4
      - newRenderPipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ffb08f9adc0
      - newVisibleFunctionTableWithDescriptor:stage:  : @32@0:8@16Q24  imp=0x7ffb08f9adcc
      - objectThreadExecutionWidth  : Q16@0:8  imp=0x7ffb08f9add8
      - shaderValidation  : q16@0:8  imp=0x7ffb08f9ade4
      - supportIndirectCommandBuffers  : c16@0:8  imp=0x7ffb08f9adf0
      - threadgroupSizeMatchesTileSize  : c16@0:8  imp=0x7ffb08f9adfc
  property label : T@"NSString",R
  property device : T@"<MTLDevice>",R
  property maxTotalThreadsPerThreadgroup : TQ,R
  property threadgroupSizeMatchesTileSize : Tc,R
  property imageblockSampleLength : TQ,R
  property supportIndirectCommandBuffers : Tc,R
  property maxTotalThreadsPerObjectThreadgroup : TQ,R
  property maxTotalThreadsPerMeshThreadgroup : TQ,R
  property objectThreadExecutionWidth : TQ,R
  property meshThreadExecutionWidth : TQ,R
  property maxTotalThreadgroupsPerMeshGrid : TQ,R
  property gpuResourceID : T{MTLResourceID=Q},R
  property shaderValidation : Tq,R,N

## MTLRenderPipelineStateSPI
  required_instance (60):
      - uniqueIdentifier  : Q16@0:8  imp=0x7ffb08f9ae10
      - setEmulationMeshMaxVertexCount:  : v24@0:8Q16  imp=0x7ffb08f9ae1c
      - tileFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ffb08f9ae28
      - meshFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ffb08f9ae34
      - allocatedSize  : Q16@0:8  imp=0x7ffb08f9ae40
      - emulationMeshMaxPrimitiveCount  : Q16@0:8  imp=0x7ffb08f9ae4c
      - emulationMeshMaxVertexCount  : Q16@0:8  imp=0x7ffb08f9ae58
      - emulationMeshPrefixSum1PSO  : @16@0:8  imp=0x7ffb08f9ae64
      - emulationMeshPrefixSum2PSO  : @16@0:8  imp=0x7ffb08f9ae70
      - emulationMeshPrefixSum3PSO  : @16@0:8  imp=0x7ffb08f9ae7c
      - emulationMeshShaderIntermediateBufferSlot  : Q16@0:8  imp=0x7ffb08f9ae88
      - emulationMeshShaderPSO  : @16@0:8  imp=0x7ffb08f9ae94
      - emulationMeshSize  : Q16@0:8  imp=0x7ffb08f9aea0
      - emulationNoObjectPrefixSumPSO  : @16@0:8  imp=0x7ffb08f9aeac
      - emulationObjectPrefixSumPSO  : @16@0:8  imp=0x7ffb08f9aeb8
      - emulationObjectShaderIntermediateBufferSlot  : Q16@0:8  imp=0x7ffb08f9aec4
      - emulationObjectShaderPSO  : @16@0:8  imp=0x7ffb08f9aed0
      - emulationPayloadMemoryLength  : Q16@0:8  imp=0x7ffb08f9aedc
      - emulationPrimitiveTopology  : Q16@0:8  imp=0x7ffb08f9aee8
      - emulationVertexShaderIntermediateBufferSlot  : Q16@0:8  imp=0x7ffb08f9aef4
      - fragmentDebugInstrumentationData  : @16@0:8  imp=0x7ffb08f9af00
      - fragmentFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ffb08f9af0c
      - getFragmentShaderTelemetryID  : I16@0:8  imp=0x7ffb08f9af18
      - getVertexShaderTelemetryID  : I16@0:8  imp=0x7ffb08f9af24
      - gpuHandle  : Q16@0:8  imp=0x7ffb08f9af30
      - maxTotalThreadsPerMeshThreadgroup  : Q16@0:8  imp=0x7ffb08f9af3c
      - maxTotalThreadsPerObjectThreadgroup  : Q16@0:8  imp=0x7ffb08f9af48
      - meshDebugInstrumentationData  : @16@0:8  imp=0x7ffb08f9af54
      - meshThreadExecutionWidth  : Q16@0:8  imp=0x7ffb08f9af60
      - newFragmentIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f9af6c
      - newFragmentShaderDebugInfo  : @16@0:8  imp=0x7ffb08f9af78
      - newRenderPipelineStateWithAdditionalBinaryFunctions:fragmentAdditionalBinaryFunctions:error:  : @40@0:8@16@24^@32  imp=0x7ffb08f9af84
      - newTileIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f9af90
      - newTileRenderPipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ffb08f9af9c
      - newVertexIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f9afa8
      - newVertexShaderDebugInfo  : @16@0:8  imp=0x7ffb08f9afb4
      - newVisibleFunctionTableFromFragmentStageWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f9afc0
      - newVisibleFunctionTableFromMeshStageWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f9afcc
      - newVisibleFunctionTableFromObjectStageWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f9afd8
      - newVisibleFunctionTableFromTileStageWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f9afe4
      - newVisibleFunctionTableFromVertexStageWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f9aff0
      - objectDebugInstrumentationData  : @16@0:8  imp=0x7ffb08f9affc
      - objectFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ffb08f9b008
      - objectThreadExecutionWidth  : Q16@0:8  imp=0x7ffb08f9b014
      - setEmulationMeshMaxPrimitiveCount:  : v24@0:8Q16  imp=0x7ffb08f9b020
      - setEmulationMeshShaderIntermediateBufferSlot:  : v24@0:8Q16  imp=0x7ffb08f9b02c
      - setEmulationMeshShaderPSO:  : v24@0:8@16  imp=0x7ffb08f9b038
      - setEmulationMeshSize:  : v24@0:8Q16  imp=0x7ffb08f9b044
      - setEmulationObjectShaderIntermediateBufferSlot:  : v24@0:8Q16  imp=0x7ffb08f9b050
      - setEmulationObjectShaderPSO:  : v24@0:8@16  imp=0x7ffb08f9b05c
      - setEmulationPayloadMemoryLength:  : v24@0:8Q16  imp=0x7ffb08f9b068
      - setEmulationPrimitiveTopology:  : v24@0:8Q16  imp=0x7ffb08f9b074
      - setEmulationVertexShaderIntermediateBufferSlot:  : v24@0:8Q16  imp=0x7ffb08f9b080
      - setUsesMeshShaderEmulation:  : v20@0:8c16  imp=0x7ffb08f9b08c
      - shaderValidationState  : q16@0:8  imp=0x7ffb08f9b098
      - textureWriteRoundingMode  : q16@0:8  imp=0x7ffb08f9b0a4
      - tileDebugInstrumentationData  : @16@0:8  imp=0x7ffb08f9b0b0
      - usesMeshShaderEmulation  : c16@0:8  imp=0x7ffb08f9b0bc
      - vertexDebugInstrumentationData  : @16@0:8  imp=0x7ffb08f9b0c8
      - vertexFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ffb08f9b0d4
  optional_instance (5):
      - explicitVisibilityGroupID  : I16@0:8  imp=0x7ffb08f9c0a0
      - gpuAddress  : Q16@0:8  imp=0x7ffb08f9c0ac
      - newMeshIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f9c0b8
      - newObjectIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb08f9c0c4
      - resourceIndex  : Q16@0:8  imp=0x7ffb08f9c0d0
  property resourceIndex : TQ,?,R,N
  property gpuAddress : TQ,?,R,N
  property textureWriteRoundingMode : Tq,R
  property allocatedSize : TQ,R,N
  property shaderValidationState : Tq,R,N
  property uniqueIdentifier : TQ,R
  property vertexDebugInstrumentationData : T@"MTLDebugInstrumentationData",R,&,N
  property fragmentDebugInstrumentationData : T@"MTLDebugInstrumentationData",R,&,N
  property tileDebugInstrumentationData : T@"MTLDebugInstrumentationData",R,&,N
  property objectDebugInstrumentationData : T@"MTLDebugInstrumentationData",R,&,N
  property meshDebugInstrumentationData : T@"MTLDebugInstrumentationData",R,&,N
  property emulationObjectShaderPSO : T@"<MTLComputePipelineState>",&,N
  property emulationObjectPrefixSumPSO : T@"<MTLComputePipelineState>",R,&,N
  property emulationNoObjectPrefixSumPSO : T@"<MTLComputePipelineState>",R,&,N
  property emulationMeshShaderPSO : T@"<MTLComputePipelineState>",&,N
  property emulationMeshPrefixSum1PSO : T@"<MTLComputePipelineState>",R,&,N
  property emulationMeshPrefixSum2PSO : T@"<MTLComputePipelineState>",R,&,N
  property emulationMeshPrefixSum3PSO : T@"<MTLComputePipelineState>",R,&,N
  property emulationMeshSize : TQ,N
  property emulationMeshMaxVertexCount : TQ,N
  property emulationMeshMaxPrimitiveCount : TQ,N
  property emulationObjectShaderIntermediateBufferSlot : TQ,N
  property emulationMeshShaderIntermediateBufferSlot : TQ,N
  property emulationVertexShaderIntermediateBufferSlot : TQ,N
  property emulationPrimitiveTopology : TQ,N
  property emulationPayloadMemoryLength : TQ,N
  property usesMeshShaderEmulation : Tc,N
  property maxTotalThreadsPerObjectThreadgroup : TQ,R
  property maxTotalThreadsPerMeshThreadgroup : TQ,R
  property objectThreadExecutionWidth : TQ,R
  property meshThreadExecutionWidth : TQ,R
  property explicitVisibilityGroupID : TI,?,R,N
  property gpuHandle : TQ,R

## MTLResource
  required_instance (14):
      - resourceOptions  : Q16@0:8  imp=0x7ffb08f9b0e8
      - allocatedSize  : Q16@0:8  imp=0x7ffb08f9b0f4
      - cpuCacheMode  : Q16@0:8  imp=0x7ffb08f9b100
      - device  : @16@0:8  imp=0x7ffb08f9b10c
      - hazardTrackingMode  : Q16@0:8  imp=0x7ffb08f9b118
      - heap  : @16@0:8  imp=0x7ffb08f9b124
      - heapOffset  : Q16@0:8  imp=0x7ffb08f9b130
      - isAliasable  : c16@0:8  imp=0x7ffb08f9b13c
      - label  : @16@0:8  imp=0x7ffb08f9b148
      - makeAliasable  : v16@0:8  imp=0x7ffb08f9b154
      - setLabel:  : v24@0:8@16  imp=0x7ffb08f9b160
      - setOwnerWithIdentity:  : i20@0:8I16  imp=0x7ffb08f9b16c
      - setPurgeableState:  : Q24@0:8Q16  imp=0x7ffb08f9b178
      - storageMode  : Q16@0:8  imp=0x7ffb08f9b184
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property cpuCacheMode : TQ,R
  property storageMode : TQ,R
  property hazardTrackingMode : TQ,R
  property resourceOptions : TQ,R
  property heap : T@"<MTLHeap>",R
  property heapOffset : TQ,R
  property allocatedSize : TQ,R

## MTLResourceSPI
  required_instance (12):
      - isWriteComplete  : c16@0:8  imp=0x7ffb08f9b198
      - allocationID  : Q16@0:8  imp=0x7ffb08f9b1a4
      - doesAliasAllResources:count:  : c32@0:8r^@16Q24  imp=0x7ffb08f9b1b0
      - doesAliasAnyResources:count:  : c32@0:8r^@16Q24  imp=0x7ffb08f9b1bc
      - doesAliasResource:  : c24@0:8@16  imp=0x7ffb08f9b1c8
      - isComplete  : c16@0:8  imp=0x7ffb08f9b1d4
      - isPurgeable  : c16@0:8  imp=0x7ffb08f9b1e0
      - protectionOptions  : Q16@0:8  imp=0x7ffb08f9b1ec
      - responsibleProcess  : i16@0:8  imp=0x7ffb08f9b1f8
      - setResponsibleProcess:  : v20@0:8i16  imp=0x7ffb08f9b204
      - unfilteredResourceOptions  : Q16@0:8  imp=0x7ffb08f9b210
      - waitUntilComplete  : v16@0:8  imp=0x7ffb08f9b21c
  optional_instance (1):
      - setOwnerWithIdentity:  : i20@0:8I16  imp=0x7ffb08f9c0e8
  property responsibleProcess : Ti
  property allocationID : TQ,R
  property protectionOptions : TQ,R
  property unfilteredResourceOptions : TQ,R

## MTLTexture
  required_instance (34):
      - swizzle  : {?=CCCC}16@0:8  imp=0x7ffb08f9b230
      - compressionType  : q16@0:8  imp=0x7ffb08f9b23c
      - allowGPUOptimizedContents  : c16@0:8  imp=0x7ffb08f9b248
      - arrayLength  : Q16@0:8  imp=0x7ffb08f9b254
      - buffer  : @16@0:8  imp=0x7ffb08f9b260
      - bufferBytesPerRow  : Q16@0:8  imp=0x7ffb08f9b26c
      - bufferOffset  : Q16@0:8  imp=0x7ffb08f9b278
      - depth  : Q16@0:8  imp=0x7ffb08f9b284
      - getBytes:bytesPerRow:bytesPerImage:fromRegion:mipmapLevel:slice:  : v104@0:8^v16Q24Q32{?={?=QQQ}{?=QQQ}}40Q88Q96  imp=0x7ffb08f9b290
      - getBytes:bytesPerRow:fromRegion:mipmapLevel:  : v88@0:8^v16Q24{?={?=QQQ}{?=QQQ}}32Q80  imp=0x7ffb08f9b29c
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ffb08f9b2a8
      - height  : Q16@0:8  imp=0x7ffb08f9b2b4
      - iosurface  : ^{__IOSurface=}16@0:8  imp=0x7ffb08f9b2c0
      - iosurfacePlane  : Q16@0:8  imp=0x7ffb08f9b2cc
      - isFramebufferOnly  : c16@0:8  imp=0x7ffb08f9b2d8
      - isShareable  : c16@0:8  imp=0x7ffb08f9b2e4
      - mipmapLevelCount  : Q16@0:8  imp=0x7ffb08f9b2f0
      - newRemoteTextureViewForDevice:  : @24@0:8@16  imp=0x7ffb08f9b2fc
      - newSharedTextureHandle  : @16@0:8  imp=0x7ffb08f9b308
      - newTextureViewWithPixelFormat:  : @24@0:8Q16  imp=0x7ffb08f9b314
      - newTextureViewWithPixelFormat:textureType:levels:slices:  : @64@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48  imp=0x7ffb08f9b320
      - newTextureViewWithPixelFormat:textureType:levels:slices:swizzle:  : @68@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48{?=CCCC}64  imp=0x7ffb08f9b32c
      - parentRelativeLevel  : Q16@0:8  imp=0x7ffb08f9b338
      - parentRelativeSlice  : Q16@0:8  imp=0x7ffb08f9b344
      - parentTexture  : @16@0:8  imp=0x7ffb08f9b350
      - pixelFormat  : Q16@0:8  imp=0x7ffb08f9b35c
      - remoteStorageTexture  : @16@0:8  imp=0x7ffb08f9b368
      - replaceRegion:mipmapLevel:slice:withBytes:bytesPerRow:bytesPerImage:  : v104@0:8{?={?=QQQ}{?=QQQ}}16Q64Q72r^v80Q88Q96  imp=0x7ffb08f9b374
      - replaceRegion:mipmapLevel:withBytes:bytesPerRow:  : v88@0:8{?={?=QQQ}{?=QQQ}}16Q64r^v72Q80  imp=0x7ffb08f9b380
      - rootResource  : @16@0:8  imp=0x7ffb08f9b38c
      - sampleCount  : Q16@0:8  imp=0x7ffb08f9b398
      - textureType  : Q16@0:8  imp=0x7ffb08f9b3a4
      - usage  : Q16@0:8  imp=0x7ffb08f9b3b0
      - width  : Q16@0:8  imp=0x7ffb08f9b3bc
  optional_instance (3):
      - tailSizeInBytes  : Q16@0:8  imp=0x7ffb08f9c100
      - firstMipmapInTail  : Q16@0:8  imp=0x7ffb08f9c10c
      - isSparse  : c16@0:8  imp=0x7ffb08f9c118
  property rootResource : T@"<MTLResource>",R
  property parentTexture : T@"<MTLTexture>",R
  property parentRelativeLevel : TQ,R
  property parentRelativeSlice : TQ,R
  property buffer : T@"<MTLBuffer>",R
  property bufferOffset : TQ,R
  property bufferBytesPerRow : TQ,R
  property iosurface : T^{__IOSurface=},R
  property iosurfacePlane : TQ,R
  property textureType : TQ,R
  property pixelFormat : TQ,R
  property width : TQ,R
  property height : TQ,R
  property depth : TQ,R
  property mipmapLevelCount : TQ,R
  property sampleCount : TQ,R
  property arrayLength : TQ,R
  property usage : TQ,R
  property shareable : Tc,R,GisShareable
  property framebufferOnly : Tc,R,GisFramebufferOnly
  property firstMipmapInTail : TQ,?,R
  property tailSizeInBytes : TQ,?,R
  property isSparse : Tc,?,R
  property allowGPUOptimizedContents : Tc,R
  property compressionType : Tq,R
  property gpuResourceID : T{MTLResourceID=Q},R
  property remoteStorageTexture : T@"<MTLTexture>",R
  property swizzle : T{?=CCCC},R,N

## MTLTextureImplementation
  required_instance (1):
      - formattedDescription:  : @24@0:8Q16  imp=0x7ffb08f9b3d0

## MTLTextureSPI
  required_instance (12):
      - colorSpaceConversionMatrix  : Q16@0:8  imp=0x7ffb08f9b3e8
      - compressionFeedback  : q16@0:8  imp=0x7ffb08f9b3f4
      - compressionFootprint  : Q16@0:8  imp=0x7ffb08f9b400
      - didModifyData  : v16@0:8  imp=0x7ffb08f9b40c
      - gpuHandle  : Q16@0:8  imp=0x7ffb08f9b418
      - iosurface  : ^{__IOSurface=}16@0:8  imp=0x7ffb08f9b424
      - iosurfacePlane  : Q16@0:8  imp=0x7ffb08f9b430
      - isCompressed  : c16@0:8  imp=0x7ffb08f9b43c
      - isDrawable  : c16@0:8  imp=0x7ffb08f9b448
      - numFaces  : Q16@0:8  imp=0x7ffb08f9b454
      - rotation  : Q16@0:8  imp=0x7ffb08f9b460
      - swizzleKey  : I16@0:8  imp=0x7ffb08f9b46c
  optional_instance (10):
      - uniqueIdentifier  : Q16@0:8  imp=0x7ffb08f9c130
      - canGenerateMipmapLevels  : c16@0:8  imp=0x7ffb08f9c13c
      - generateMipmapLevel:slice:  : v32@0:8Q16Q24  imp=0x7ffb08f9c148
      - gpuAddress  : Q16@0:8  imp=0x7ffb08f9c154
      - newCompressedTextureViewWithPixelFormat:textureType:level:slice:  : @48@0:8Q16Q24Q32Q40  imp=0x7ffb08f9c160
      - newTextureViewWithPixelFormat:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ffb08f9c16c
      - newTextureViewWithPixelFormat:textureType:levels:slices:resourceIndex:  : @72@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48Q64  imp=0x7ffb08f9c178
      - newTextureViewWithPixelFormat:textureType:levels:slices:swizzle:resourceIndex:  : @76@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48{?=CCCC}64Q68  imp=0x7ffb08f9c184
      - resourceIndex  : Q16@0:8  imp=0x7ffb08f9c190
      - sparseSurfaceDefaultValue  : Q16@0:8  imp=0x7ffb08f9c19c
  property iosurface : T^{__IOSurface=},R
  property iosurfacePlane : TQ,R
  property rotation : TQ,R
  property isCompressed : Tc,R
  property compressionFeedback : Tq,R
  property uniqueIdentifier : TQ,?,R
  property resourceIndex : TQ,?,R,N
  property gpuAddress : TQ,?,R,N
  property swizzleKey : TI,R
  property numFaces : TQ,R
  property isDrawable : Tc,R
  property sparseSurfaceDefaultValue : TQ,?,R
  property compressionFootprint : TQ,R,N
  property colorSpaceConversionMatrix : TQ,R,N
  property gpuHandle : TQ,R

## MTLVideoCommandEncoderSPI
  required_instance (4):
      - generateMotionVectorsForTexture:previousTexture:resultBuffer:bufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ffb08f9b480
      - setMotionEstimationPipeline:  : v24@0:8@16  imp=0x7ffb08f9b48c
      - updateFence:  : v24@0:8@16  imp=0x7ffb08f9b498
      - waitForFence:  : v24@0:8@16  imp=0x7ffb08f9b4a4

## NSObject
  required_instance (19):
      - release  : Vv16@0:8  imp=0x7ffb08f9b4b8
      - isProxy  : c16@0:8  imp=0x7ffb08f9b4c4
      - autorelease  : @16@0:8  imp=0x7ffb08f9b4d0
      - class  : #16@0:8  imp=0x7ffb08f9b4dc
      - conformsToProtocol:  : c24@0:8@16  imp=0x7ffb08f9b4e8
      - description  : @16@0:8  imp=0x7ffb08f9b4f4
      - hash  : Q16@0:8  imp=0x7ffb08f9b500
      - isEqual:  : c24@0:8@16  imp=0x7ffb08f9b50c
      - isKindOfClass:  : c24@0:8#16  imp=0x7ffb08f9b518
      - isMemberOfClass:  : c24@0:8#16  imp=0x7ffb08f9b524
      - performSelector:  : @24@0:8:16  imp=0x7ffb08f9b530
      - performSelector:withObject:  : @32@0:8:16@24  imp=0x7ffb08f9b53c
      - performSelector:withObject:withObject:  : @40@0:8:16@24@32  imp=0x7ffb08f9b548
      - respondsToSelector:  : c24@0:8:16  imp=0x7ffb08f9b554
      - retain  : @16@0:8  imp=0x7ffb08f9b560
      - retainCount  : Q16@0:8  imp=0x7ffb08f9b56c
      - self  : @16@0:8  imp=0x7ffb08f9b578
      - superclass  : #16@0:8  imp=0x7ffb08f9b584
      - zone  : ^{_NSZone=}16@0:8  imp=0x7ffb08f9b590
  optional_instance (1):
      - debugDescription  : @16@0:8  imp=0x7ffb08f9c1b0
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C

## RDSXPCControlProtocol
  required_instance (1):
      - setGPU:clockMode:withReply:  : v40@0:8@16@24@?32  imp=0x7ffb08f9c1c8

## RDSXPCProfileProtocol
  required_instance (10):
      - writeTraceData:  : v24@0:8@16  imp=0x7ffb08f9c1e0
      - connectClientWithInfo:andReply:  : v32@0:8@16@?24  imp=0x7ffb08f9c1ec
      - isTracePending:  : v24@0:8@?16  imp=0x7ffb08f9c1f8
      - abortTrace  : v16@0:8  imp=0x7ffb08f9c204
      - beginTrace  : v16@0:8  imp=0x7ffb08f9c210
      - disableTraces  : v16@0:8  imp=0x7ffb08f9c21c
      - driverTickWithReply:  : v24@0:8@?16  imp=0x7ffb08f9c228
      - endTrace  : v16@0:8  imp=0x7ffb08f9c234
      - getClientId:  : v24@0:8@?16  imp=0x7ffb08f9c240
      - isProfilingEnabled:  : v24@0:8@?16  imp=0x7ffb08f9c24c
