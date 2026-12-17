# ObjC ABI: /System/Library/Extensions/AMDMTLBronzeDriver.bundle/Contents/MacOS/AMDMTLBronzeDriver

- image base: 0x7ffb08300000
- rebase pointers: <sharedRegionStart base=0x7ff800000000>
- classes: 36 (undecodable class pointers: 0)
- methods: 2250 (undecodable entries: 0)
- protocols: 50 (undecodable: 0)
- ivars: 88 (undecodable: 0)
- properties: 1236
- categories: 0

## AMD_MTLLibrary : NSObject

- address: 0x7ffb434558c0  ro: 0x7ffb4129e860
- instance size: 208  ivar start: 8  flags: 0x4
  ivar _amd : {AmdMtlLibraryMembersRec="gpuMem"{AMDPPMemBlockRec=""(?="host"^{AMDPPMemObjRec}"hostHeader"^{AMDPPMemObjHeaderRec})"offset"I"dataSize"I"prev"^{AMDPPMemBlockRec}"next"^{AMDPPMemBlockRec}}"reloc"{vector<AMDMTLRelocationEntry, std::allocator<AMDMTLRelocationEntry>>="__begin_"^{AMDMTLRelocationEntry}"__end_"^{AMDMTLRelocationEntry}"__end_cap_"{__compressed_pair<AMDMTLRelocationEntry *, std::allocator<AMDMTLRelocationEntry>>="__value_"^{AMDMTLRelocationEntry}}}"syms"{vector<AMDMTLSymbolEntry, std::allocator<AMDMTLSymbolEntry>>="__begin_"^{AMDMTLSymbolEntry}"__end_"^{AMDMTLSymbolEntry}"__end_cap_"{__compressed_pair<AMDMTLSymbolEntry *, std::allocator<AMDMTLSymbolEntry>>="__value_"^{AMDMTLSymbolEntry}}}"strings"{vector<char, std::allocator<char>>="__begin_"*"__end_"*"__end_cap_"{__compressed_pair<char *, std::allocator<char>>="__value_"*}}"maxComputeVGPRs"S"maxComputeSGPRs"S"scratchSizeOfEntryFunc"I"maxScratchSizeOfLibFuncs"I"lastUsedTexture"C"lastUsedSampler"C"lastUsedBuffer"C"lastUsedBufferStride"C"lastUsedLDS"C"staticThreadgroupMemoryLength"I"maxThreadPerGroup"I"hasEntryFunc"C"OSVersion"[3C]"maxStackCallDepth"I"usesRaytracing"B"resourceDirtyMask"{?="textureUsage"[4Q]"dirtyBuffers"[1I]"LDSUsgBitMask"[1I]}"packedBinary"@"NSObject<OS_dispatch_data>""traceData"^{AMD_MtlRgpShaderLibrary}} @ 8 (size 200)
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ffb083d4e5d
    - .cxx_destruct  : v16@0:8  imp=0x7ffb083d593a
    - .cxx_construct  : @16@0:8  imp=0x7ffb083d5986
    - initWithPackedBinary:  : @24@0:8@16  imp=0x7ffb083d4e04

## BronzeAmdMtlBlitCmdEncoderTokeniser : NSObject

- address: 0x7ffb43454fb0  ro: 0x7ffb412955c0
- instance size: 41  ivar start: 8  flags: 0x4
  ivar label : {atomic<NSString *>="__a_"{__cxx_atomic_impl<NSString *, std::__cxx_atomic_base_impl<NSString *>>="__a_value"A@}} @ 8 (size 8)
  ivar owner : @"<MTLCommandBuffer>" @ 16 (size 8)
  ivar interposer : ^v @ 24 (size 8)
  ivar tokens : @"NSMutableArray" @ 32 (size 8)
  ivar bComplete : B @ 40 (size 1)
  instance methods (37):
    - dealloc  : v16@0:8  imp=0x7ffb0831ba7c
    - .cxx_construct  : @16@0:8  imp=0x7ffb0831d1b2
    - pushDebugGroup:  : v24@0:8@16  imp=0x7ffb0831bd8b
    - synchronizeTexture:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ffb0831beef
    - commandBuffer  : @16@0:8  imp=0x7ffb0831bbe0
    - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v120@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96  imp=0x7ffb0831c0da
    - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:options:  : v128@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96Q120  imp=0x7ffb0831c214
    - copyFromBuffer:sourceOffset:toBuffer:destinationOffset:size:  : v56@0:8@16Q24@32Q40Q48  imp=0x7ffb0831c86c
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:  : v120@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112  imp=0x7ffb0831c369
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:options:  : v128@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112Q120  imp=0x7ffb0831c4a3
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v136@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112  imp=0x7ffb0831bf8a
    - copyFromTexture:sourceSlice:sourceLevel:toTexture:destinationSlice:destinationLevel:sliceCount:levelCount:  : v80@0:8@16Q24Q32@40Q48Q56Q64Q72  imp=0x7ffb0831c713
    - copyFromTexture:toTexture:  : v32@0:8@16@24  imp=0x7ffb0831c7d9
    - copyIndirectCommandBuffer:sourceRange:destination:destinationIndex:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ffb0831cf01
    - device  : @16@0:8  imp=0x7ffb0831bbf4
    - endEncoding  : v16@0:8  imp=0x7ffb0831bcae
    - fillBuffer:range:value:  : v44@0:8@16{_NSRange=QQ}24C40  imp=0x7ffb0831c66f
    - generateMipmapsForTexture:  : v24@0:8@16  imp=0x7ffb0831c5e4
    - getTextureAccessCounters:region:mipLevel:slice:resetCounters:countersBuffer:countersBufferOffset:  : v108@0:8@16{?={?=QQQ}{?=QQQ}}24Q72Q80c88@92Q100  imp=0x7ffb0831ca3f
    - insertDebugSignpost:  : v24@0:8@16  imp=0x7ffb0831bd00
    - label  : @16@0:8  imp=0x7ffb0831bc0a
    - optimizeContentsForCPUAccess:  : v24@0:8@16  imp=0x7ffb0831cd40
    - optimizeContentsForCPUAccess:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ffb0831cdcb
    - optimizeContentsForGPUAccess:  : v24@0:8@16  imp=0x7ffb0831cc1a
    - optimizeContentsForGPUAccess:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ffb0831cca5
    - optimizeIndirectCommandBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb0831cfbe
    - popDebugGroup  : v16@0:8  imp=0x7ffb0831be16
    - resetCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb0831ce66
    - resetTextureAccessCounters:region:mipLevel:slice:  : v88@0:8@16{?={?=QQQ}{?=QQQ}}24Q72Q80  imp=0x7ffb0831cb47
    - resolveCounters:inRange:destinationBuffer:destinationOffset:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ffb0831d0f5
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb0831d059
    - setLabel:  : v24@0:8@16  imp=0x7ffb0831bc14
    - synchronizeResource:  : v24@0:8@16  imp=0x7ffb0831be64
    - updateFence:  : v24@0:8@16  imp=0x7ffb0831c929
    - waitForFence:  : v24@0:8@16  imp=0x7ffb0831c9b4
    - encode  : v16@0:8  imp=0x7ffb0831bab7
    - initWithOwner:withInterposer:  : @32@0:8@16^v24  imp=0x7ffb0831ba0f

## BronzeAmdMtlCALayerOverlayPresentData : NSObject

- address: 0x7ffb43455050  ro: 0x7ffb41295b28
- instance size: 16  ivar start: 8  flags: 0x0
  ivar block : @? @ 8 (size 8)
  instance methods (2):
    - dealloc  : v16@0:8  imp=0x7ffb08322e54
    - init  : @16@0:8  imp=0x7ffb08322e18

## BronzeAmdMtlCALayerSqttPresentData : NSObject

- address: 0x7ffb43455640  ro: 0x7ffb4129d260
- instance size: 16  ivar start: 8  flags: 0x0
  ivar block : @? @ 8 (size 8)
  instance methods (2):
    - dealloc  : v16@0:8  imp=0x7ffb083cb00e
    - init  : @16@0:8  imp=0x7ffb083cafd2

## BronzeAmdMtlCmdBufferTokeniser : NSObject

- address: 0x7ffb43455370  ro: 0x7ffb4129a430
- instance size: 97  ivar start: 8  flags: 0x4
  ivar mutex : {mutex="__m_"{_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]}} @ 8 (size 64)
  ivar tokens : @"NSMutableArray" @ 72 (size 8)
  ivar semaphore : @"NSObject<OS_dispatch_semaphore>" @ 80 (size 8)
  ivar semaphore1 : @"NSObject<OS_dispatch_semaphore>" @ 88 (size 8)
  ivar passThrough : B @ 96 (size 1)
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ffb0837f8a2
    - init  : @16@0:8  imp=0x7ffb0837f838
    - .cxx_destruct  : v16@0:8  imp=0x7ffb0837f8ef
    - .cxx_construct  : @16@0:8  imp=0x7ffb0837f8fd

## BronzeAmdMtlComputeCmdEncoderTokeniser : NSObject

- address: 0x7ffb434555f0  ro: 0x7ffb4129d1a8
- instance size: 64  ivar start: 8  flags: 0x4
  ivar label : {atomic<NSString *>="__a_"{__cxx_atomic_impl<NSString *, std::__cxx_atomic_base_impl<NSString *>>="__a_value"A@}} @ 8 (size 8)
  ivar owner : @"<MTLCommandBuffer>" @ 16 (size 8)
  ivar interposer : ^v @ 24 (size 8)
  ivar tokens : @"NSMutableArray" @ 32 (size 8)
  ivar dispatchType : Q @ 40 (size 8)
  ivar bComplete : B @ 48 (size 1)
  ivar executionData : ^v @ 56 (size 8)
  instance methods (46):
    - dealloc  : v16@0:8  imp=0x7ffb083c5a07
    - .cxx_construct  : @16@0:8  imp=0x7ffb083c7931
    - pushDebugGroup:  : v24@0:8@16  imp=0x7ffb083c5d1d
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ffb083c6fe7
    - commandBuffer  : @16@0:8  imp=0x7ffb083c5b72
    - device  : @16@0:8  imp=0x7ffb083c5b86
    - dispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb083c69f1
    - dispatchThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerThreadgroup:  : v56@0:8@16Q24{?=QQQ}32  imp=0x7ffb083c6ac8
    - dispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb083c6b89
    - dispatchType  : Q16@0:8  imp=0x7ffb083c5df6
    - endEncoding  : v16@0:8  imp=0x7ffb083c5c40
    - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb083c71dc
    - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb083c7108
    - insertDebugSignpost:  : v24@0:8@16  imp=0x7ffb083c5c92
    - label  : @16@0:8  imp=0x7ffb083c5b9c
    - memoryBarrierWithResources:count:  : v32@0:8r^@16Q24  imp=0x7ffb083c733b
    - memoryBarrierWithScope:  : v24@0:8Q16  imp=0x7ffb083c72b0
    - popDebugGroup  : v16@0:8  imp=0x7ffb083c5da8
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb083c7464
    - setAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb083c789e
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb083c5f68
    - setBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb083c6003
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb083c6096
    - setBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb083c5e8b
    - setComputePipelineState:  : v24@0:8@16  imp=0x7ffb083c5e00
    - setIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb083c76cd
    - setIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb083c7760
    - setLabel:  : v24@0:8@16  imp=0x7ffb083c5ba6
    - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb083c63e3
    - setSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb083c65b0
    - setSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb083c6657
    - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb083c6476
    - setStageInRegion:  : v64@0:8{?={?=QQQ}{?=QQQ}}16  imp=0x7ffb083c68a3
    - setStageInRegionWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ffb083c695e
    - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb083c6216
    - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb083c62a9
    - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb083c6810
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb083c7500
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb083c7593
    - updateFence:  : v24@0:8@16  imp=0x7ffb083c6c60
    - useHeap:  : v24@0:8@16  imp=0x7ffb083c6f5c
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ffb083c6d91
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ffb083c6e24
    - waitForFence:  : v24@0:8@16  imp=0x7ffb083c6ceb
    - encode  : v16@0:8  imp=0x7ffb083c5a42
    - initWithDispatchType:andOwner:withInterposer:  : @40@0:8Q16@24^v32  imp=0x7ffb083c5964

## BronzeAmdMtlParallelRenderCmdEncoderTokeniser : NSObject

- address: 0x7ffb434554b0  ro: 0x7ffb4129af78
- instance size: 216  ivar start: 8  flags: 0x4
  ivar mutex : {mutex="__m_"{_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]}} @ 8 (size 64)
  ivar label : {atomic<NSString *>="__a_"{__cxx_atomic_impl<NSString *, std::__cxx_atomic_base_impl<NSString *>>="__a_value"A@}} @ 72 (size 8)
  ivar owner : @"<MTLCommandBuffer>" @ 80 (size 8)
  ivar interposer : ^v @ 88 (size 8)
  ivar descriptor : @"MTLRenderPassDescriptor" @ 96 (size 8)
  ivar tokens : @"NSMutableArray" @ 104 (size 8)
  ivar bComplete : B @ 112 (size 1)
  ivar members : {AmdMtlParallelRenderCmdMembers="children"{Vector<AmdMtlCmdEncoderExecutionData *, 8U, Util::GenericAllocator>="_vptr$Vector"^^?"m_data"[8{type="__lx"[8C]}]"m_pData"^^{AmdMtlCmdEncoderExecutionData}"m_numElements"I"m_maxCapacity"I"m_pAllocator"^{GenericAllocator}}} @ 120 (size 96)
  instance methods (20):
    - dealloc  : v16@0:8  imp=0x7ffb08391604
    - .cxx_destruct  : v16@0:8  imp=0x7ffb0839214f
    - .cxx_construct  : @16@0:8  imp=0x7ffb08392173
    - pushDebugGroup:  : v24@0:8@16  imp=0x7ffb08391a1f
    - commandBuffer  : @16@0:8  imp=0x7ffb083917dc
    - device  : @16@0:8  imp=0x7ffb083917f0
    - endEncoding  : v16@0:8  imp=0x7ffb083918d8
    - insertDebugSignpost:  : v24@0:8@16  imp=0x7ffb08391973
    - label  : @16@0:8  imp=0x7ffb08391806
    - popDebugGroup  : v16@0:8  imp=0x7ffb08391aca
    - renderCommandEncoder  : @16@0:8  imp=0x7ffb08391b72
    - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08391d3d
    - setColorStoreActionOptions:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08391f46
    - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ffb08391df0
    - setDepthStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb08391ff9
    - setLabel:  : v24@0:8@16  imp=0x7ffb08391810
    - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ffb08391e9b
    - setStencilStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb083920a4
    - encode  : v16@0:8  imp=0x7ffb0839164e
    - initWithDescriptor:andOwner:withInterposer:  : @40@0:8@16@24^v32  imp=0x7ffb0839157d

## BronzeAmdMtlRenderCmdEncoderTokeniser : NSObject

- address: 0x7ffb43455460  ro: 0x7ffb4129ade0
- instance size: 64  ivar start: 8  flags: 0x4
  ivar label : {atomic<NSString *>="__a_"{__cxx_atomic_impl<NSString *, std::__cxx_atomic_base_impl<NSString *>>="__a_value"A@}} @ 8 (size 8)
  ivar owner : @"<MTLCommandBuffer>" @ 16 (size 8)
  ivar interposer : ^v @ 24 (size 8)
  ivar tokens : @"NSMutableArray" @ 32 (size 8)
  ivar bComplete : B @ 40 (size 1)
  ivar descriptor : @"MTLRenderPassDescriptor" @ 48 (size 8)
  ivar executionData : ^v @ 56 (size 8)
  instance methods (89):
    - dealloc  : v16@0:8  imp=0x7ffb0838526b
    - .cxx_construct  : @16@0:8  imp=0x7ffb08389375
    - pushDebugGroup:  : v24@0:8@16  imp=0x7ffb083856a4
    - setScissorRect:  : v48@0:8{?=QQQQ}16  imp=0x7ffb08386a36
    - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb083859d1
    - useHeap:stages:  : v32@0:8@16Q24  imp=0x7ffb08388d80
    - setVisibilityResultMode:offset:  : v32@0:8Q16Q24  imp=0x7ffb08387814
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ffb08388c57
    - commandBuffer  : @16@0:8  imp=0x7ffb083854f9
    - device  : @16@0:8  imp=0x7ffb0838550d
    - drawIndexedPatches:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v72@0:8Q16@24Q32@40Q48@56Q64  imp=0x7ffb083886c4
    - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:  : v88@0:8Q16Q24Q32@40Q48@56Q64Q72Q80  imp=0x7ffb083885e4
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:  : v56@0:8Q16Q24Q32@40Q48  imp=0x7ffb08387df7
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:  : v64@0:8Q16Q24Q32@40Q48Q56  imp=0x7ffb08387d37
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ffb08387f71
    - drawIndexedPrimitives:indexType:indexBuffer:indexBufferOffset:indirectBuffer:indirectBufferOffset:  : v64@0:8Q16Q24@32Q40@48Q56  imp=0x7ffb083880d2
    - drawPatches:patchIndexBuffer:patchIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v56@0:8Q16@24Q32@40Q48  imp=0x7ffb08388527
    - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:  : v72@0:8Q16Q24Q32@40Q48Q56Q64  imp=0x7ffb08388455
    - drawPrimitives:indirectBuffer:indirectBufferOffset:  : v40@0:8Q16@24Q32  imp=0x7ffb08388037
    - drawPrimitives:vertexStart:vertexCount:  : v40@0:8Q16Q24Q32  imp=0x7ffb08387c9c
    - drawPrimitives:vertexStart:vertexCount:instanceCount:  : v48@0:8Q16Q24Q32Q40  imp=0x7ffb08387bf9
    - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ffb08387eb4
    - endEncoding  : v16@0:8  imp=0x7ffb083855c7
    - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb08389020
    - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb08388f4b
    - insertDebugSignpost:  : v24@0:8@16  imp=0x7ffb08385619
    - label  : @16@0:8  imp=0x7ffb08385523
    - memoryBarrierWithResources:count:afterStages:beforeStages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ffb0838918f
    - memoryBarrierWithScope:afterStages:beforeStages:  : v40@0:8Q16Q24Q32  imp=0x7ffb083890f4
    - popDebugGroup  : v16@0:8  imp=0x7ffb0838572f
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb083892d9
    - setBlendColorRed:green:blue:alpha:  : v32@0:8f16f20f24f28  imp=0x7ffb083875c6
    - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb083878a7
    - setColorStoreActionOptions:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08387a50
    - setCullMode:  : v24@0:8Q16  imp=0x7ffb0838687f
    - setDepthBias:slopeScale:clamp:  : v28@0:8f16f20f24  imp=0x7ffb08386995
    - setDepthClipMode:  : v24@0:8Q16  imp=0x7ffb0838690a
    - setDepthStencilState:  : v24@0:8@16  imp=0x7ffb08387671
    - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ffb0838793a
    - setDepthStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb08387ae3
    - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08386d27
    - setFragmentBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08386dc2
    - setFragmentBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08386e55
    - setFragmentBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb08386c4a
    - setFragmentSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08387199
    - setFragmentSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb08387366
    - setFragmentSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb0838740d
    - setFragmentSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0838722c
    - setFragmentTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08386fcc
    - setFragmentTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0838705f
    - setFrontFacingWinding:  : v24@0:8Q16  imp=0x7ffb0838671e
    - setLabel:  : v24@0:8@16  imp=0x7ffb0838552d
    - setRenderPipelineState:  : v24@0:8@16  imp=0x7ffb0838577d
    - setScissorRects:count:  : v32@0:8r^{?=QQQQ}16Q24  imp=0x7ffb08386adc
    - setStencilFrontReferenceValue:backReferenceValue:  : v24@0:8I16I20  imp=0x7ffb08387785
    - setStencilReferenceValue:  : v20@0:8I16  imp=0x7ffb083876fc
    - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ffb083879c5
    - setStencilStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb08387b6e
    - setTessellationFactorBuffer:offset:instanceStride:  : v40@0:8@16Q24Q32  imp=0x7ffb0838832d
    - setTessellationFactorScale:  : v20@0:8f16  imp=0x7ffb083883c8
    - setTriangleFillMode:  : v24@0:8Q16  imp=0x7ffb08386bbf
    - setVertexAmplificationCount:viewMappings:  : v32@0:8Q16r^{?=II}24  imp=0x7ffb083867a9
    - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb08385a6c
    - setVertexBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08385b0f
    - setVertexBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffb08385ba2
    - setVertexBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ffb08385dbd
    - setVertexBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08385c3d
    - setVertexBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb08385808
    - setVertexBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ffb083858e5
    - setVertexSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0838613e
    - setVertexSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb0838630b
    - setVertexSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb083863b2
    - setVertexSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb083861d1
    - setVertexTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08385f71
    - setVertexTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08386004
    - setViewport:  : v64@0:8{?=dddddd}16  imp=0x7ffb0838656b
    - setViewports:count:  : v32@0:8r^{?=dddddd}16Q24  imp=0x7ffb08386626
    - textureBarrier  : v16@0:8  imp=0x7ffb08388195
    - updateFence:afterStages:  : v32@0:8@16Q24  imp=0x7ffb083881e3
    - useHeap:  : v24@0:8@16  imp=0x7ffb08388bcc
    - useHeaps:count:stages:  : v40@0:8r^@16Q24Q32  imp=0x7ffb08388e13
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ffb0838881c
    - useResource:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ffb083889e7
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ffb083888af
    - useResources:count:usage:stages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ffb08388a82
    - waitForFence:beforeStages:  : v32@0:8@16Q24  imp=0x7ffb08388276
    - encode  : v16@0:8  imp=0x7ffb083852b5
    - initWithDescriptor:andOwner:withInterposer:  : @40@0:8@16@24^v32  imp=0x7ffb083851b8
    - innerEncode:  : v24@0:8@16  imp=0x7ffb083853e5

## BronzeGfxMtlFunctionVariant : MTLFunctionVariant

- address: 0x7ffb43455690  ro: 0x7ffb4129d318
- instance size: 560  ivar start: 32  flags: 0x0
  ivar m_members : {BronzeGfxFunctionVariantMembersRec="shader"(?="pixel"^{BronzeHwPixelShaderRec}"vertex"^{BronzeHwVertexShaderRec}"common"^{BronzeHwShaderCommonRec})"lib"@"BronzeMTLLibrary""stats"{_SC_SHADERSTATS="uNumInst"I"uNumVGPR"I"uNumVALUInst"I"uNumVMemInst"I"uNumPosFetchBytes"I"uNumParamFetchBytes"I"uNumDSInst"I"uNumExportInst"I"uNumSGPR"I"uNumCFlowInst"I"uNumSALUInst"I"uNumSMemInst"I"f64SchedScores"[3d]"uNumInterpInst"I"uNumTransInst"I"uNumAtomicOper"I"uNumBranchInst"I"uNumLocalAtomicOper"I"uNumGlobalAtomicOper"I"uNumLocalLoads"I"uNumGlobalLoads"I"uNumLocalStores"I"uNumGlobalStores"I"uNumWait"I"uNumTexReads"I"uNumTexWrites"I"uNumTexAtomics"I"uNumF16Inst"I"uNumF32Inst"I"uNumInt16Inst"I"uNumInt32Inst"I"uNumIntInst"I"uNumFpInst"I"uMemSizePerThread"I"uNumCompilerSpills"I"uNumCompilerVectorSpills"I"uNumCompilerScalarSpills"I"uNumSMovInst"I"uNumVMovInst"I"uNumMovInst"I"uNumDualInst"I"modelNumInst"I"modelVALUInst"I"modelVMemInst"I"modelSALUInst"I"modelSMemInst"I"modelCFlowInst"I"modelExportInst"I"modelVectorInst"I"modelScalarInst"I"modelInterpInst"I"modelTransInst"I"modelWaveCount"I"modelNumVgpr"I"modelNumSgpr"I"modelWaveSizeDecision"I"modelCullingDecision"I"modelDuplicatedVALUCount"I"modelDuplicatedVMemCount"I"modelAsVALUCount"I"modelAsVMemCount"I"numTotalInstIR"I"costTotalInstIR"I"numVectorInstIR"I"costVectorInstIR"I"numScalarInstIR"I"costScalarInstIR"I"numUniformInstIR"I"costUniformInstIR"I"numVMemInstIR"I"costVMemInstIR"I"numVALUInstIR"I"costVALUInstIR"I"numBasicBlocksIR"I"costBasicBlocksIR"I"numExportInstIR"I"costExportInstIR"I"numCFlowInstIR"I"costCFlowInstIR"I"numSALUInstIR"I"costSALUInstIR"I"numSMemInstIR"I"costSMemInstIR"I"VRegPred"I"SRegPred"I"LDSBarrierCount"I"WorkgroupSize"I"uNumSlowMemOps"I"uNumVMemBytes"I"uNumEstCycles"I"uNumEstWeight"I"uNumParameterExports"I"uNumPositionExports"I"pConfidence"I"pThreshold"I"uMaxPath"I"uMaxAlus"I"uMaxMems"I"uMinPath"I"uMinAlus"I"uMinMems"I}"statsCompileTime"I"shaderType"I"objectHeaderByteSize"I"isaSize"I"instrSet"I"functionVariantStage"I"usesBaryCoords"b1"usesFragPrimId"b1"isPostTessVertex"b1"patchType"b1"usesSampleCount"b1"usesSamplePos"b1"reserved"b26"isaMD5Hash"[2Q]"airHash"I"ilFunctionName"[32c]} @ 32 (size 528)
  instance methods (2):
    - dealloc  : v16@0:8  imp=0x7ffb083cbc08
    - initWithCompilerOutput:shaderType:device:ppMemMgr:pipelineStatisticsOutput:  : @52@0:8@16i24@28^{AMDPPMemMgrRec=}36@44  imp=0x7ffb083cb507

## BronzeMTLLibrary : AMD_MTLLibrary

- address: 0x7ffb434555a0  ro: 0x7ffb4129d030
- instance size: 212  ivar start: 208  flags: 0x0
  ivar _gfx10 : {BronzeMtlLibraryMembersRec="numFuncs"I} @ 208 (size 4)
  instance methods (2):
    - cloneFromLib:withDevice:  : @32@0:8@16@24  imp=0x7ffb083aa624
    - initWithDevice:packedBinary:  : @32@0:8@16@24  imp=0x7ffb083aa0c6

## BronzeMotionEstimationPipeline : NSObject

- address: 0x7ffb43455780  ro: 0x7ffb4129dd98
- instance size: 24  ivar start: 8  flags: 0x0
  ivar _textureWidth : Q @ 8 (size 8)
  ivar _textureHeight : Q @ 16 (size 8)
  property textureWidth : TQ,R,N,V_textureWidth
  property textureHeight : TQ,R,N,V_textureHeight
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (3):
    - textureHeight  : Q16@0:8  imp=0x7ffb083d3208
    - textureWidth  : Q16@0:8  imp=0x7ffb083d31fe
    - initWithDescriptor:  : @24@0:8@16  imp=0x7ffb083d318e

## BronzeMtlBlitCmdEncoder : MTLIOAccelBlitCommandEncoder

- address: 0x7ffb43455190  ro: 0x7ffb412977b0
- instance size: 424  ivar start: 120  flags: 0x4
  ivar m_members : {BronzeBlitCmdEncoderMembersRec="cmdBuffer"@"BronzeMtlCmdBuffer""ubmInterface"^{BronzeUBMInterfaceRec}"statsMgr"^{BronzeMtlStatistics}"pSpotTracer"^{BronzeMtlSpotTracer}"pCmdBufInfo"^{BronzeCmdBufInfoRec}"knownExpandedVec"^{AMDBitVectorRec}"deviceMembers"^{BronzeDeviceMembersRec}"scratchBuffer"@"MTLIOAccelResource""currentResources"[11{BronzeResourceBindInfoRec="rsrc"@"MTLIOAccelResource""index"I"usageFlags"I}]"inSegment"b1"viBasedHw"b1"untrackedRsrcUsed"b1"currentChannel"b3"usedChannelsMask"b8"counterSampling"b3"reserved"b15"apiLayerData"^v"rgpEventType"Q"cmdBufGlblTraceObjID"Q"amdMtlDeviceRef"^{__IOAccelDevice}"vectorMap"{vector<std::pair<MTLIOAccelResource *, unsigned char>, std::allocator<std::pair<MTLIOAccelResource *, unsigned char>>>="__begin_"^v"__end_"^v"__end_cap_"{__compressed_pair<std::pair<MTLIOAccelResource *, unsigned char> *, std::allocator<std::pair<MTLIOAccelResource *, unsigned char>>>="__value_"^v}}} @ 120 (size 304)
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (25):
    - .cxx_destruct  : v16@0:8  imp=0x7ffb0834f5a3
    - .cxx_construct  : @16@0:8  imp=0x7ffb0834f5ce
    - synchronizeTexture:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ffb08345083
    - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v120@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96  imp=0x7ffb083480ea
    - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:options:  : v128@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96Q120  imp=0x7ffb083470bc
    - copyFromBuffer:sourceOffset:toBuffer:destinationOffset:size:  : v56@0:8@16Q24@32Q40Q48  imp=0x7ffb0834e01b
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:  : v120@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112  imp=0x7ffb0834b88c
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:options:  : v128@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112Q120  imp=0x7ffb0834953d
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v136@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112  imp=0x7ffb083451c4
    - copyFromTexture:sourceSlice:sourceLevel:toTexture:destinationSlice:destinationLevel:sliceCount:levelCount:  : v80@0:8@16Q24Q32@40Q48Q56Q64Q72  imp=0x7ffb08346132
    - copyIndirectCommandBuffer:sourceRange:destination:destinationIndex:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ffb0834e038
    - endEncoding  : v16@0:8  imp=0x7ffb0834f250
    - endEncodingAndRetrieveProgramAddressTable  : @16@0:8  imp=0x7ffb0834f402
    - fillBuffer:range:value:  : v44@0:8@16{_NSRange=QQ}24C40  imp=0x7ffb0834dd91
    - generateMipmapsForTexture:  : v24@0:8@16  imp=0x7ffb0834d91a
    - optimizeIndirectCommandBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb0834e714
    - resetCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb0834e3c7
    - resolveCounters:inRange:destinationBuffer:destinationOffset:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ffb083445fe
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb08344568
    - synchronizeResource:  : v24@0:8@16  imp=0x7ffb08344fcb
    - updateFence:  : v24@0:8@16  imp=0x7ffb0834ed29
    - waitForFence:  : v24@0:8@16  imp=0x7ffb0834eea0
    - initWithCommandBuffer:  : @24@0:8@16  imp=0x7ffb0834efde
    - dirtyTsQueryBuffer  : v16@0:8  imp=0x7ffb0834f53a
    - getTimestampAtOffset:  : v24@0:8Q16  imp=0x7ffb0834f417

## BronzeMtlBuffer : MTLIOAccelBuffer

- address: 0x7ffb43455000  ro: 0x7ffb41295a70
- instance size: 392  ivar start: 376  flags: 0x0
  ivar m_members : {BronzeBufferMembersRec="device"@"BronzeMtlDevice""apiLayerData"^v} @ 376 (size 16)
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
  instance methods (9):
    - dealloc  : v16@0:8  imp=0x7ffb08322ada
    - didModifyRange:  : v32@0:8{_NSRange=QQ}16  imp=0x7ffb08322a2e
    - newTextureWithDescriptor:offset:bytesPerRow:  : @40@0:8@16Q24Q32  imp=0x7ffb083229a0
    - newTiledTextureWithDescriptor:offset:bytesPerRow:  : @40@0:8@16Q24Q32  imp=0x7ffb083229e7
    - initWithDevice:pointer:length:options:sysMemSize:vidMemSize:gpuAddress:args:argsSize:deallocator:  : @92@0:8@16^v24Q32Q40Q48Q56Q64^{IOAccelNewResourceArgs={IOAccelNewResourceData=IISSSSQQCCCCIQQQ(?={?=QQQQI}{?=II[3Q]}{?=IIII[2Q]}{?=II[3Q]})}}72I80@?84  imp=0x7ffb08322a5d
    - initWithMasterBuffer:heapIndex:bufferIndex:bufferOffset:length:  : @44@0:8@16s24s28i32Q36  imp=0x7ffb08322aab
    - initInternalWithDevice:pointer:length:options:deallocator:  : @56@0:8@16^v24Q32Q40@?48  imp=0x7ffb083227e2
    - initInternalWithDevice:pointer:length:options:deallocator:pinnedGPUAddress:  : @64@0:8@16^v24Q32Q40@?48Q56  imp=0x7ffb083227fe
    - initWithDevice:iosurface:  : @32@0:8@16^{__IOSurface=}24  imp=0x7ffb0832290f

## BronzeMtlCmdBuffer : MTLIOAccelCommandBuffer

- address: 0x7ffb43455320  ro: 0x7ffb4129a2f8
- instance size: 1536  ivar start: 736  flags: 0x4
  ivar cmdBufInfo : {BronzeCmdBufInfoRec="storage"^{MTLIOAccelCommandBufferStorage}"cmdRsrcInfo"^{MTLIOAccelCommandBufferResourceInfo}"rsrcList"^{IOAccelResourceList}"apiRsrcList"@"MTLResourceList""internalRsrcList"@"MTLResourceList""preSplitSegmentCallback"^?"postSplitSegmentCallback"^?"callbackHandle"^v"segmentStartHwPtr"^I"currRsrc"^{BronzeResourceBindInfoRec}"minCmdBufDwords"I"reservedDwords"I"numCurrRsrc"I"condBranchDwords"I"basicBlocks"{vector<AMDMtlCmdBufBasicBlock, std::allocator<AMDMtlCmdBufBasicBlock>>="__begin_"^{AMDMtlCmdBufBasicBlock}"__end_"^{AMDMtlCmdBufBasicBlock}"__end_cap_"{__compressed_pair<AMDMtlCmdBufBasicBlock *, std::allocator<AMDMtlCmdBufBasicBlock>>="__value_"^{AMDMtlCmdBufBasicBlock}}}"cfgNodes"{vector<AMDMtlCmdBufCfgNode, std::allocator<AMDMtlCmdBufCfgNode>>="__begin_"^{AMDMtlCmdBufCfgNode}"__end_"^{AMDMtlCmdBufCfgNode}"__end_cap_"{__compressed_pair<AMDMtlCmdBufCfgNode *, std::allocator<AMDMtlCmdBufCfgNode>>="__value_"^{AMDMtlCmdBufCfgNode}}}"indirectRsrc"^v"submitChannel"i"mtlCmdBuf"@"BronzeMtlCmdBuffer""viBasedHw"b1"ciViBasedHw"b1"reserved"b30"totalRsrcGroupCount"I"rsrcGroupsRemoved"I"ubmNumCmdDwordsPre"I"ubmNumCmdDwordsPost"I"ubmCmdDwordsPre"[32I]"ubmCmdDwordsPost"[32I]"device"@"<MTLDevice>"} @ 736 (size 456)
  ivar m_members : {BronzeCmdBufferMembersRec=""(?="mtlEncoder"@"<MTLCommandEncoder>""renderEncoder"@"BronzeMtlRenderCmdEncoder""computeEncoder"@"BronzeMtlComputeCmdEncoder""blitEncoder"@"BronzeMtlBlitCmdEncoder")"statsMgr"^{BronzeMtlStatistics}"cmdBufIndex"I"encoderIndex"I"cmdCount"I"presentEncoded"I"pThreadTrace"^{AMD_MtlThreadTrace}"computeOnGfxChannel"B"knownExpandedVec"^{AMDBitVectorRec}"rsrcMgr"^{BronzeRsrcMgrRec}"hSurfSyncMgr"^{BronzeSurfSyncMgrRec}"timestampQueryBuffer"@"MTLIOAccelResource""renderedToVec"^{AMDBitVectorRec}"stats"[6Q]"indirectRsrcVec"{vector<BronzeResourceBindInfoRec, std::allocator<BronzeResourceBindInfoRec>>="__begin_"^{BronzeResourceBindInfoRec}"__end_"^{BronzeResourceBindInfoRec}"__end_cap_"{__compressed_pair<BronzeResourceBindInfoRec *, std::allocator<BronzeResourceBindInfoRec>>="__value_"^{BronzeResourceBindInfoRec}}}"encoderUpdateFence"{vector<unsigned int, std::allocator<unsigned int>>="__begin_"^I"__end_"^I"__end_cap_"{__compressed_pair<unsigned int *, std::allocator<unsigned int>>="__value_"^I}}"fenceChannelBitmap"I"encoderWaitFence"{vector<unsigned int, std::allocator<unsigned int>>="__begin_"^I"__end_"^I"__end_cap_"{__compressed_pair<unsigned int *, std::allocator<unsigned int>>="__value_"^I}}"segmentOffsets"[9I]"currISAILHashTokensToSend"I"parentCmdBuffer"@"BronzeMtlCmdBuffer""lock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}"lastEncoderClass"#"apiLayerData"^v"computePartialFlushSkipPtr"^I"globalRsrcListOffsets"{vector<unsigned long long, std::allocator<unsigned long long>>="__begin_"^Q"__end_"^Q"__end_cap_"{__compressed_pair<unsigned long long *, std::allocator<unsigned long long>>="__value_"^Q}}"rsrcIndirectTableGpuAddr"Q"rsrcIndirectTableCpuPtr"^v"rsrcIndirectTableRsrc"@"MTLIOAccelResource"} @ 1192 (size 344)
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
  instance methods (20):
    - dealloc  : v16@0:8  imp=0x7ffb0837e8f6
    - .cxx_destruct  : v16@0:8  imp=0x7ffb0837f710
    - .cxx_construct  : @16@0:8  imp=0x7ffb0837f7c4
    - blitCommandEncoder  : @16@0:8  imp=0x7ffb0837e4fc
    - commit  : v16@0:8  imp=0x7ffb0837eb81
    - computeCommandEncoder  : @16@0:8  imp=0x7ffb0837e622
    - computeCommandEncoderWithDispatchType:  : @24@0:8Q16  imp=0x7ffb0837e679
    - encodeSignalEvent:value:  : v32@0:8@16Q24  imp=0x7ffb0837ea9d
    - parallelRenderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb0837e704
    - presentDrawable:  : v24@0:8@16  imp=0x7ffb0837e9c7
    - presentDrawable:atTime:  : v32@0:8@16d24  imp=0x7ffb0837ea2d
    - renderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb0837e532
    - resourceStateCommandEncoder  : @16@0:8  imp=0x7ffb0837e744
    - setLabel:  : v24@0:8@16  imp=0x7ffb0837e46e
    - videoCommandEncoder  : @16@0:8  imp=0x7ffb0837e6ce
    - initWithQueue:retainedReferences:  : @28@0:8@16c24  imp=0x7ffb0837e74c
    - initWithQueue:retainedReferences:synchronousDebugMode:  : @32@0:8@16c24c28  imp=0x7ffb0837e77b
    - postProcessSamples:toUserDst:numSamples:  : v40@0:8^{MTLStatSampleRec=^vQ[0Q]}16^Q24Q32  imp=0x7ffb0837ed95
    - setCurrentCommandEncoder:  : v24@0:8@16  imp=0x7ffb0837e49d
    - setQueryBuffer:  : v24@0:8@16  imp=0x7ffb0837edb4

## BronzeMtlCmdQueue : MTLIOAccelCommandQueue

- address: 0x7ffb43455a50  ro: 0x7ffb412a4240
- instance size: 744  ivar start: 712  flags: 0x0
  ivar m_members : {BronzeCmdQueueMembersRec="m_requestedCounters"@"NSArray""m_statsMgr"^{BronzeMtlStatistics}"m_cmdQueueLock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}"apiLayerData"^v} @ 712 (size 32)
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
    - dealloc  : v16@0:8  imp=0x7ffb08422cdf
    - availableCounters  : @16@0:8  imp=0x7ffb084226f9
    - commandBuffer  : @16@0:8  imp=0x7ffb0842262a
    - commandBufferWithUnretainedReferences  : @16@0:8  imp=0x7ffb08422665
    - getRequestedCounters  : @16@0:8  imp=0x7ffb08422872
    - insertDebugCaptureBoundary  : v16@0:8  imp=0x7ffb0842269d
    - requestCounters:  : i24@0:8@16  imp=0x7ffb08422780
    - subdivideCounterList:  : @24@0:8@16  imp=0x7ffb08422883
    - submitCommandBuffers:count:  : v32@0:8r^@16Q24  imp=0x7ffb084226ca

## BronzeMtlComputeCmdEncoder : MTLIOAccelComputeCommandEncoder

- address: 0x7ffb434550a0  ro: 0x7ffb41296260
- instance size: 3400  ivar start: 120  flags: 0x0
  ivar m_members : {BronzeComputeCmdEncoderMembersRec="cmdBuffer"@"BronzeMtlCmdBuffer""cmdBufInfo"^{BronzeCmdBufInfoRec}"rsrcMgr"^{BronzeRsrcMgrRec}"knownExpandedVec"^{AMDBitVectorRec}"computePipelineState"@"BronzeMtlComputePipelineState""computePipelineStateMembers"^{BronzeComputePipelineStateMembersRec}"computeVariantMembers"^{BronzeMtlComputeVariantMembersRec}"isCurrPsoUseIndirectCmdBuffer"B"computeResources"[180{BronzeResourceBindInfoRec="rsrc"@"MTLIOAccelResource""index"I"usageFlags"I}]"dynamicThreadgroupMemoryLength"[32I]"stageInRegion"{?="origin"{?="x"Q"y"Q"z"Q}"size"{?="width"Q"height"Q"depth"Q}}"computeStageInRegion"{ComputeStageInRangeRec="originX"I"originY"I"originZ"I"sizeX"I"sizeY"I"sizeZ"I}"isIndirectStageIn"b1"counterSampling"b3"icbTracing"b1"reserved"b27"stageInIndirectBuffer"@"<MTLBuffer>""stageInIndirectBufferOffset"Q"statsMgr"^{BronzeMtlStatistics}"pSPMTracer"^{BronzeMtlSpmTracer}"pSpotTracer"^{BronzeMtlSpotTracer}"cmdBufGlblTraceObjID"Q"amdMtlDeviceRef"^{__IOAccelDevice}"dispatch_Type"Q"deviceMembers"^{BronzeDeviceMembersRec}"prevIcbPsoResourceListCount"I"prevIcbRodataResourceListCount"I"prevIcbScratchResourceListCount"I"shaderRsrc"@"MTLIOAccelResource""tempBufRsrc"@"MTLIOAccelResource""cmdBufRsrc"@"MTLIOAccelResource""tempOffset"I"cmdBufOffset"I"apiLayerData"^v} @ 120 (size 3280)
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  property dispatchType : TQ,R
  instance methods (43):
    - dealloc  : v16@0:8  imp=0x7ffb0832f873
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ffb0832d4bb
    - dispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb0832c002
    - dispatchThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerThreadgroup:  : v56@0:8@16Q24{?=QQQ}32  imp=0x7ffb0832ce44
    - dispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb0832ccfb
    - dispatchType  : Q16@0:8  imp=0x7ffb0832b458
    - endEncoding  : v16@0:8  imp=0x7ffb0832f0b7
    - endEncodingAndRetrieveProgramAddressTable  : @16@0:8  imp=0x7ffb0832ed04
    - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb0832e0c6
    - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb0832d533
    - memoryBarrierWithResources:count:  : v32@0:8r^@16Q24  imp=0x7ffb0832cfe3
    - memoryBarrierWithScope:  : v24@0:8Q16  imp=0x7ffb0832cf64
    - newKernelDebugInfo  : @16@0:8  imp=0x7ffb0832ed9e
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb0832ed19
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0832b602
    - setBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb0832b793
    - setBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb0832b67a
    - setBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffb0832b97d
    - setBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ffb0832b852
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb0832b6c4
    - setBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb0832b572
    - setBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ffb0832ba03
    - setComputePipelineState:  : v24@0:8@16  imp=0x7ffb0832b46d
    - setImageblockWidth:height:  : v32@0:8Q16Q24  imp=0x7ffb0832d521
    - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0832bc09
    - setSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb0832bcb2
    - setSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb0832bd69
    - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0832bc3a
    - setStageInRegion:  : v64@0:8{?={?=QQQ}{?=QQQ}}16  imp=0x7ffb0832beb2
    - setStageInRegionWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ffb0832bf83
    - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0832bac4
    - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0832bbaa
    - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb0832be8b
    - updateFence:  : v24@0:8@16  imp=0x7ffb0832d0fc
    - useHeap:  : v24@0:8@16  imp=0x7ffb0832d493
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ffb0832d3b7
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ffb0832d43d
    - waitForFence:  : v24@0:8@16  imp=0x7ffb0832d279
    - initWithCommandBuffer:  : @24@0:8@16  imp=0x7ffb0832edaf
    - useComputePipelineStates:count:  : v32@0:8r^@16Q24  imp=0x7ffb0832d52d
    - dirtyTsQueryBuffer  : v16@0:8  imp=0x7ffb0832f9ae
    - getTimestampAtOffset:  : v24@0:8Q16  imp=0x7ffb0832f8a2
    - useComputePipelineState:  : v24@0:8@16  imp=0x7ffb0832d527

## BronzeMtlComputePipelineState : _MTLComputePipelineState

- address: 0x7ffb434551e0  ro: 0x7ffb41297f18
- instance size: 480  ivar start: 64  flags: 0x4
  ivar m_members : {BronzeComputePipelineStateMembersRec="scratchBuffer"@"MTLIOAccelResource""variant"@"BronzeMtlComputeVariant""staticThreadgroupMemoryLength"I"psoInternalBuffer"{AMDPPMemBlockRec=""(?="host"^{AMDPPMemObjRec}"hostHeader"^{AMDPPMemObjHeaderRec})"offset"I"dataSize"I"prev"^{AMDPPMemBlockRec}"next"^{AMDPPMemBlockRec}}"cmdBufGpuAddr"Q"cmdBufDwords"Q"globalTableGpuAddr"Q"scratchBufferSRD"(SI_HwVertexBufRsrcDescRec=""{?="SQ_BUF_RSRC_WORD0"(SQ_BUF_RSRC_WORD0="bitfields"{?="BASE_ADDRESS"b32}"bits"{?="BASE_ADDRESS"b32}"u32All"I"i32All"i"f32All"f)"SQ_BUF_RSRC_WORD1"(SQ_BUF_RSRC_WORD1="bitfields"{?="BASE_ADDRESS_HI"b16"STRIDE"b14"CACHE_SWIZZLE"b1"SWIZZLE_ENABLE"b1}"bits"{?="BASE_ADDRESS_HI"b16"STRIDE"b14"CACHE_SWIZZLE"b1"SWIZZLE_ENABLE"b1}"u32All"I"i32All"i"f32All"f)"SQ_BUF_RSRC_WORD2"(SQ_BUF_RSRC_WORD2="bitfields"{?="NUM_RECORDS"b32}"bits"{?="NUM_RECORDS"b32}"u32All"I"i32All"i"f32All"f)"SQ_BUF_RSRC_WORD3"(SQ_BUF_RSRC_WORD3="bitfields"{?="DST_SEL_X"b3"DST_SEL_Y"b3"DST_SEL_Z"b3"DST_SEL_W"b3"NUM_FORMAT"b3"DATA_FORMAT"b4"ELEMENT_SIZE"b2"INDEX_STRIDE"b2"ADD_TID_ENABLE"b1"ATC__CI__VI"b1"HASH_ENABLE"b1"HEAP"b1"MTYPE__CI__VI"b3"TYPE"b2}"bits"{?="DST_SEL_X"b3"DST_SEL_Y"b3"DST_SEL_Z"b3"DST_SEL_W"b3"NUM_FORMAT"b3"DATA_FORMAT"b4"ELEMENT_SIZE"b2"INDEX_STRIDE"b2"ADD_TID_ENABLE"b1"ATC__CI__VI"b1"HASH_ENABLE"b1"HEAP"b1"MTYPE__CI__VI"b3"TYPE"b2}"u32All"I"i32All"i"f32All"f)}"u32All"[4I])"psoRegs"{?="validMask"S"unused"S"regs"[16I]}"icbCapable"c"psoHwShRegs"{BronzeComputePipelineHwShRegsRec="COMPUTE_PGM_LO"(COMPUTE_PGM_LO="bitfields"{?="DATA"b32}"bits"{?="DATA"b32}"u32All"I"i32All"i"f32All"f)"COMPUTE_PGM_HI"(COMPUTE_PGM_HI="bitfields"{?="DATA"b8"INST_ATC__CI__VI"b1""b23}"bits"{?="DATA"b8"INST_ATC__CI__VI"b1""b23}"u32All"I"i32All"i"f32All"f)"COMPUTE_PGM_RSRC1"(COMPUTE_PGM_RSRC1="bitfields"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"BULKY__CI__VI"b1"CDBG_USER__CI__VI"b1""b6}"bits"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"BULKY__CI__VI"b1"CDBG_USER__CI__VI"b1""b6}"u32All"I"i32All"i"f32All"f)"COMPUTE_PGM_RSRC2"(COMPUTE_PGM_RSRC2="bitfields"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"TGID_X_EN"b1"TGID_Y_EN"b1"TGID_Z_EN"b1"TG_SIZE_EN"b1"TIDIG_COMP_CNT"b2"EXCP_EN_MSB__CI__VI"b2"LDS_SIZE"b9"EXCP_EN"b7""b1}"bits"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"TGID_X_EN"b1"TGID_Y_EN"b1"TGID_Z_EN"b1"TG_SIZE_EN"b1"TIDIG_COMP_CNT"b2"EXCP_EN_MSB__CI__VI"b2"LDS_SIZE"b9"EXCP_EN"b7""b1}"u32All"I"i32All"i"f32All"f)"COMPUTE_RESOURCE_LIMITS"(COMPUTE_RESOURCE_LIMITS="bitfields"{?="WAVES_PER_SH"b10""b2"TG_PER_CU"b4"LOCK_THRESHOLD"b6"SIMD_DEST_CNTL"b1"FORCE_SIMD_DIST__CI__VI"b1"CU_GROUP_COUNT__CI__VI"b3""b5}"bits"{?="WAVES_PER_SH"b10""b2"TG_PER_CU"b4"LOCK_THRESHOLD"b6"SIMD_DEST_CNTL"b1"FORCE_SIMD_DIST__CI__VI"b1"CU_GROUP_COUNT__CI__VI"b3""b5}"u32All"I"i32All"i"f32All"f)"COMPUTE_STATIC_THREAD_MGMT_SE0"(COMPUTE_STATIC_THREAD_MGMT_SE0="bitfields"{?="SH0_CU_EN"b16"SH1_CU_EN"b16}"bits"{?="SH0_CU_EN"b16"SH1_CU_EN"b16}"u32All"I"i32All"i"f32All"f)"COMPUTE_STATIC_THREAD_MGMT_SE1"(COMPUTE_STATIC_THREAD_MGMT_SE1="bitfields"{?="SH0_CU_EN"b16"SH1_CU_EN"b16}"bits"{?="SH0_CU_EN"b16"SH1_CU_EN"b16}"u32All"I"i32All"i"f32All"f)"COMPUTE_TMPRING_SIZE"(COMPUTE_TMPRING_SIZE="bitfields"{?="WAVES"b12"WAVESIZE"b13""b7}"bits"{?="WAVES"b12"WAVESIZE"b13""b7}"u32All"I"i32All"i"f32All"f)"COMPUTE_STATIC_THREAD_MGMT_SE2__CI__VI"(COMPUTE_STATIC_THREAD_MGMT_SE2__CI__VI="bitfields"{?="SH0_CU_EN"b16"SH1_CU_EN"b16}"bits"{?="SH0_CU_EN"b16"SH1_CU_EN"b16}"u32All"I"i32All"i"f32All"f)"COMPUTE_STATIC_THREAD_MGMT_SE3__CI__VI"(COMPUTE_STATIC_THREAD_MGMT_SE3__CI__VI="bitfields"{?="SH0_CU_EN"b16"SH1_CU_EN"b16}"bits"{?="SH0_CU_EN"b16"SH1_CU_EN"b16}"u32All"I"i32All"i"f32All"f)}"traceData"^{AMD_MtlRgpPipeline}"psoCmds"[32I]"psoAllocatedSize"Q"libs"{vector<AMD_MTLLibrary *, std::allocator<AMD_MTLLibrary *>>="__begin_"^@"__end_"^@"__end_cap_"{__compressed_pair<AMD_MTLLibrary **, std::allocator<AMD_MTLLibrary *>>="__value_"^@}}"rsrcIndex"Q"isRsrcIndexReserved"b1"reserved"b31} @ 64 (size 392)
  ivar maxTotalThreadsPerThreadgroup : Q @ 456 (size 8)
  ivar threadExecutionWidth : Q @ 464 (size 8)
  ivar staticThreadgroupMemoryLength : Q @ 472 (size 8)
  property textureWriteRoundingMode : Tq,R
  property staticThreadgroupMemoryLength : TQ,R,VstaticThreadgroupMemoryLength
  property resourceIndex : TQ,?,R,N
  property gpuAddress : TQ,?,R,N
  property allocatedSize : TQ,R,N
  property uniqueIdentifier : TQ,R
  property debugInstrumentationData : T@"MTLDebugInstrumentationData",R,&,N
  property gpuHandle : TQ,R
  property shaderValidationState : Tq,R,N
  property label : T@"NSString",R
  property device : T@"<MTLDevice>",R
  property maxTotalThreadsPerThreadgroup : TQ,R,VmaxTotalThreadsPerThreadgroup
  property threadExecutionWidth : TQ,R,VthreadExecutionWidth
  property supportIndirectCommandBuffers : Tc,R
  property gpuResourceID : T{MTLResourceID=Q},R
  property shaderValidation : Tq,R,N
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (18):
    - dealloc  : v16@0:8  imp=0x7ffb083523c4
    - .cxx_destruct  : v16@0:8  imp=0x7ffb083526a7
    - .cxx_construct  : @16@0:8  imp=0x7ffb083526d2
    - uniqueIdentifier  : Q16@0:8  imp=0x7ffb083524d6
    - allocatedSize  : Q16@0:8  imp=0x7ffb08352500
    - functionHandleWithFunction:  : @24@0:8@16  imp=0x7ffb08352515
    - imageblockMemoryLengthForDimensions:  : Q40@0:8{?=QQQ}16  imp=0x7ffb08352544
    - maxTotalThreadsPerThreadgroup  : Q16@0:8  imp=0x7ffb08352674
    - newComputePipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ffb08352586
    - newIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb083525b5
    - newVisibleFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb083525e4
    - pipelineBinaries  : @16@0:8  imp=0x7ffb08352613
    - resourceIndex  : Q16@0:8  imp=0x7ffb083524eb
    - staticThreadgroupMemoryLength  : Q16@0:8  imp=0x7ffb08352696
    - threadExecutionWidth  : Q16@0:8  imp=0x7ffb08352685
    - initComputePsoInternalBuffer:isICB:computePipelineSrd:  : v36@0:8@16c24^(ComputePipelineSRD={?=b1b7b24[8I][7I]}[16I])28  imp=0x7ffb08351c74
    - initHwShRegs:  : v24@0:8@16  imp=0x7ffb0835198e
    - initWithDevice:pipelineDescriptor:computeVariant:  : @40@0:8@16@24@32  imp=0x7ffb08351f84

## BronzeMtlComputeVariant : MTLFunctionVariant

- address: 0x7ffb43454f60  ro: 0x7ffb41295488
- instance size: 696  ivar start: 32  flags: 0x0
  ivar m_members : {BronzeMtlComputeVariantMembersRec="computeKernel"^{BronzeHwShaderCommonRec}"constState"^{BronzeRsrcMgrConstStateRec}"compute_pgm_rsrc1"I"compute_pgm_rsrc2"I"orderedAppendEnable"I"resourceDirtyMask"{?="textureUsage"[4Q]"dirtyBuffers"[1I]"LDSUsgBitMask"[1I]}"staticThreadgroupMemoryLength"I"stats"{_SC_SHADERSTATS="uNumInst"I"uNumVGPR"I"uNumVALUInst"I"uNumVMemInst"I"uNumPosFetchBytes"I"uNumParamFetchBytes"I"uNumDSInst"I"uNumExportInst"I"uNumSGPR"I"uNumCFlowInst"I"uNumSALUInst"I"uNumSMemInst"I"f64SchedScores"[3d]"uNumInterpInst"I"uNumTransInst"I"uNumAtomicOper"I"uNumBranchInst"I"uNumLocalAtomicOper"I"uNumGlobalAtomicOper"I"uNumLocalLoads"I"uNumGlobalLoads"I"uNumLocalStores"I"uNumGlobalStores"I"uNumWait"I"uNumTexReads"I"uNumTexWrites"I"uNumTexAtomics"I"uNumF16Inst"I"uNumF32Inst"I"uNumInt16Inst"I"uNumInt32Inst"I"uNumIntInst"I"uNumFpInst"I"uMemSizePerThread"I"uNumCompilerSpills"I"uNumCompilerVectorSpills"I"uNumCompilerScalarSpills"I"uNumSMovInst"I"uNumVMovInst"I"uNumMovInst"I"uNumDualInst"I"modelNumInst"I"modelVALUInst"I"modelVMemInst"I"modelSALUInst"I"modelSMemInst"I"modelCFlowInst"I"modelExportInst"I"modelVectorInst"I"modelScalarInst"I"modelInterpInst"I"modelTransInst"I"modelWaveCount"I"modelNumVgpr"I"modelNumSgpr"I"modelWaveSizeDecision"I"modelCullingDecision"I"modelDuplicatedVALUCount"I"modelDuplicatedVMemCount"I"modelAsVALUCount"I"modelAsVMemCount"I"numTotalInstIR"I"costTotalInstIR"I"numVectorInstIR"I"costVectorInstIR"I"numScalarInstIR"I"costScalarInstIR"I"numUniformInstIR"I"costUniformInstIR"I"numVMemInstIR"I"costVMemInstIR"I"numVALUInstIR"I"costVALUInstIR"I"numBasicBlocksIR"I"costBasicBlocksIR"I"numExportInstIR"I"costExportInstIR"I"numCFlowInstIR"I"costCFlowInstIR"I"numSALUInstIR"I"costSALUInstIR"I"numSMemInstIR"I"costSMemInstIR"I"VRegPred"I"SRegPred"I"LDSBarrierCount"I"WorkgroupSize"I"uNumSlowMemOps"I"uNumVMemBytes"I"uNumEstCycles"I"uNumEstWeight"I"uNumParameterExports"I"uNumPositionExports"I"pConfidence"I"pThreshold"I"uMaxPath"I"uMaxAlus"I"uMaxMems"I"uMinPath"I"uMinAlus"I"uMinMems"I}"statsCompileTime"I"shaderType"I"objectHeaderByteSize"I"isaSize"I"instrSet"I"entryIsaOffset"Q"isaMD5Hash"[2Q]"ilMD5Hash"[2Q]"airHash"I"ilFunctionName"[32c]"maxTotalThreadsPerThreadgroup"I"scratchMemoryAllocationSize"I"roDataDescGpuAddr"Q"roDataDesc"(SI_HwVertexBufRsrcDescRec=""{?="SQ_BUF_RSRC_WORD0"(SQ_BUF_RSRC_WORD0="bitfields"{?="BASE_ADDRESS"b32}"bits"{?="BASE_ADDRESS"b32}"u32All"I"i32All"i"f32All"f)"SQ_BUF_RSRC_WORD1"(SQ_BUF_RSRC_WORD1="bitfields"{?="BASE_ADDRESS_HI"b16"STRIDE"b14"CACHE_SWIZZLE"b1"SWIZZLE_ENABLE"b1}"bits"{?="BASE_ADDRESS_HI"b16"STRIDE"b14"CACHE_SWIZZLE"b1"SWIZZLE_ENABLE"b1}"u32All"I"i32All"i"f32All"f)"SQ_BUF_RSRC_WORD2"(SQ_BUF_RSRC_WORD2="bitfields"{?="NUM_RECORDS"b32}"bits"{?="NUM_RECORDS"b32}"u32All"I"i32All"i"f32All"f)"SQ_BUF_RSRC_WORD3"(SQ_BUF_RSRC_WORD3="bitfields"{?="DST_SEL_X"b3"DST_SEL_Y"b3"DST_SEL_Z"b3"DST_SEL_W"b3"NUM_FORMAT"b3"DATA_FORMAT"b4"ELEMENT_SIZE"b2"INDEX_STRIDE"b2"ADD_TID_ENABLE"b1"ATC__CI__VI"b1"HASH_ENABLE"b1"HEAP"b1"MTYPE__CI__VI"b3"TYPE"b2}"bits"{?="DST_SEL_X"b3"DST_SEL_Y"b3"DST_SEL_Z"b3"DST_SEL_W"b3"NUM_FORMAT"b3"DATA_FORMAT"b4"ELEMENT_SIZE"b2"INDEX_STRIDE"b2"ADD_TID_ENABLE"b1"ATC__CI__VI"b1"HASH_ENABLE"b1"HEAP"b1"MTYPE__CI__VI"b3"TYPE"b2}"u32All"I"i32All"i"f32All"f)}"u32All"[4I])"usesComputePipelineState"I"lib"@"AMD_MTLLibrary""device"@"BronzeMtlDevice"} @ 32 (size 664)
  instance methods (3):
    - dealloc  : v16@0:8  imp=0x7ffb08317296
    - initWithCompilerOutput:device:ppMemMgr:pipelineStatisticsOutput:  : @48@0:8@16@24^{AMDPPMemMgrRec=}32@40  imp=0x7ffb08316c05
    - pipelinePerformanceStatisticsFromCompileTimeOutput:device:  : @32@0:8@16@24  imp=0x7ffb08316050

## BronzeMtlCounterSampleBuffer : NSObject

- address: 0x7ffb434550f0  ro: 0x7ffb41297030
- instance size: 64  ivar start: 8  flags: 0x0
  ivar m_members : {BronzeCounterSampleBufferMembersRec="buffer"@"MTLIOAccelResource""counterSet"@"BronzeMtlCounterSet"""{?="isTimestamp"b1"isStageUtil"b1"isStatistic"b1"reserved"b29}} @ 8 (size 24)
  ivar _device : @"<MTLDevice>" @ 32 (size 8)
  ivar _name : @"NSString" @ 40 (size 8)
  ivar _label : @"NSString" @ 48 (size 8)
  ivar _sampleCount : Q @ 56 (size 8)
  property device : T@"<MTLDevice>",R,V_device
  property label : T@"NSString",R,V_label
  property sampleCount : TQ,R,V_sampleCount
  property name : T@"NSString",R,V_name
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (7):
    - dealloc  : v16@0:8  imp=0x7ffb083418e3
    - name  : @16@0:8  imp=0x7ffb08341fa5
    - device  : @16@0:8  imp=0x7ffb08341f9b
    - label  : @16@0:8  imp=0x7ffb08341faf
    - resolveCounterRange:  : @32@0:8{_NSRange=QQ}16  imp=0x7ffb08341ea6
    - sampleCount  : Q16@0:8  imp=0x7ffb08341fb9
    - initInternalWithDevice:withDescriptor:  : @32@0:8@16@24  imp=0x7ffb08341740

## BronzeMtlCounterSet : MTLCounterSetInternal

- address: 0x7ffb43455140  ro: 0x7ffb412970e8
- instance size: 168  ivar start: 32  flags: 0x0
  ivar _cusn : {BronzeCounterSetMembersRec="apiBytesPerSample"S"hwBytesPerSample"S"sampleMask"S"unused"S"shaderCode"^I"shaderBytes"I"rsrc1"I"rsrc2"I"cgRefClockFreq"I"bufferTable"I"firstUserDataReg"I"numControlDwords"I"controlDWords"[10I]"sampleFunc"^?"cpuResolveFunc"^?"counterAttributes"^(BronzeCounterAttributes)"hwCounters"^{BronzeGpuHWCounters}"hwInfo"^{BronzeHwInfoRec}"hwPerfCounterInfo"^{BronzeHwPerfCounterInfoRec}} @ 32 (size 136)
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ffb08343b46
    - initStageUtilWithDevice:  : @24@0:8@16  imp=0x7ffb08342262
    - initStatisticWithDevice:  : @24@0:8@16  imp=0x7ffb0834309b
    - initTimestampWithDevice:  : @24@0:8@16  imp=0x7ffb08341fc3

## BronzeMtlDepthStencilState : _MTLDepthStencilState

- address: 0x7ffb43455280  ro: 0x7ffb41298ff0
- instance size: 40  ivar start: 24  flags: 0x0
  ivar m_members : {BronzeDepthStencilStateMembersRec="depthStencilHwCtxRegs"{BronzeDepthStencilHwCtxRegsRec="DB_STENCIL_CONTROL"(DB_STENCIL_CONTROL="bitfields"{?="STENCILFAIL"b4"STENCILZPASS"b4"STENCILZFAIL"b4"STENCILFAIL_BF"b4"STENCILZPASS_BF"b4"STENCILZFAIL_BF"b4""b8}"bits"{?="STENCILFAIL"b4"STENCILZPASS"b4"STENCILZFAIL"b4"STENCILFAIL_BF"b4"STENCILZPASS_BF"b4"STENCILZFAIL_BF"b4""b8}"u32All"I"i32All"i"f32All"f)"DB_STENCILREFMASK"(DB_STENCILREFMASK="bitfields"{?="STENCILTESTVAL"b8"STENCILMASK"b8"STENCILWRITEMASK"b8"STENCILOPVAL"b8}"bits"{?="STENCILTESTVAL"b8"STENCILMASK"b8"STENCILWRITEMASK"b8"STENCILOPVAL"b8}"u32All"I"i32All"i"f32All"f)"DB_STENCILREFMASK_BF"(DB_STENCILREFMASK_BF="bitfields"{?="STENCILTESTVAL_BF"b8"STENCILMASK_BF"b8"STENCILWRITEMASK_BF"b8"STENCILOPVAL_BF"b8}"bits"{?="STENCILTESTVAL_BF"b8"STENCILMASK_BF"b8"STENCILWRITEMASK_BF"b8"STENCILOPVAL_BF"b8}"u32All"I"i32All"i"f32All"f)"DB_DEPTH_CONTROL"(DB_DEPTH_CONTROL="bitfields"{?="STENCIL_ENABLE"b1"Z_ENABLE"b1"Z_WRITE_ENABLE"b1"DEPTH_BOUNDS_ENABLE"b1"ZFUNC"b3"BACKFACE_ENABLE"b1"STENCILFUNC"b3""b9"STENCILFUNC_BF"b3""b7"ENABLE_COLOR_WRITES_ON_DEPTH_FAIL"b1"DISABLE_COLOR_WRITES_ON_DEPTH_PASS"b1}"bits"{?="STENCIL_ENABLE"b1"Z_ENABLE"b1"Z_WRITE_ENABLE"b1"DEPTH_BOUNDS_ENABLE"b1"ZFUNC"b3"BACKFACE_ENABLE"b1"STENCILFUNC"b3""b9"STENCILFUNC_BF"b3""b7"ENABLE_COLOR_WRITES_ON_DEPTH_FAIL"b1"DISABLE_COLOR_WRITES_ON_DEPTH_PASS"b1}"u32All"I"i32All"i"f32All"f)}} @ 24 (size 16)
  property label : T@"NSString",R
  property device : T@"<MTLDevice>",R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (1):
    - initWithDevice:depthStencilDescriptor:  : @32@0:8@16@24  imp=0x7ffb08355834

## BronzeMtlDevice : MTLIOAccelDevice

- address: 0x7ffb43455a00  ro: 0x7ffb412a39c0
- instance size: 64400  ivar start: 54368  flags: 0x4
  ivar m_members : {BronzeDeviceMembersRec="hwInfo"{BronzeHwInfoRec="common"{AMDCommonHwInfoRec="gpuFamily"I"gfxIPVersion"I"rtIPVersion"I"asicID"I"asicRev"I"vramSize"I"vramBitWidth"I"cgRefClkFreq"I"refClkFreq"I"sysClkFreq"I"memClkFreq"I"uCodeVersionPFP"I"uCodeVersionME"I"uCodeVersionCE"I"uCodeVersionSDMA0"I"uCodeVersionSDMA1"I""(?="activeCUMask"[4I]"activeCUMasks"[4[2I]])"numComputeUnits"I"totalNumComputeUnits"I"numWavesPerSIMD"I"numPhysicalSGPRsPerSIMD"I"numPhysicalVGPRsPerSIMD"I"numRasterBackEnds"I"numShaderEngines"I"activeShaderEngineMask"I"numShaderArrays"I"numGsWavesPerVGT"I"numOffChipLdsBuffersPerSE"I"numParameterCacheLines"I"numTCC"I"numSDP"I"numSDMAEngines"I"firstActiveCUIdx"I"usesHBM"b1"supportsRBPlus"b1"supportsCMask"b1"supportsFMask"b1"isMobile"b1"isAPU"b1"isValid"b1"reserved"b25}"asicID"I"asicRev"I"vramSize"I"refClkFreq"S"sysClkFreq"S"uCodeVersionPFP"I"uCodeVersionME"I"uCodeVersionCE"I"paScRasterConfig"I"paScRasterConfig1"I"numShaderEngines"C"numShaderArrays"C"numComputeUnits"C"numRasterBackEnds"C"totalNumComputeUnits"I"spiVsLateAllocLimit"I"cgRefClkFreq"S"chip"{?="isTahiti"b1"isPitcairn"b1"isVerde"b1"isUnknownSI"b1"isBonaire"b1"isHawaii"b1"isUnknownCI"b1"isTonga"b1"isFiji"b1"isEllesmere"b1"isBaffin"b1"isLexa"b1"isUnknownVI"b1"isSouthernIslandsFamily"b1"isSeaIslandsFamily"b1"isVolcanicIslandsFamily"b1"isCiViBased"b1"isMobile"b1"supportsSpiVsLateAlloc"b1"supportsOutOfOrderPrims"b1"supportsDistributedTess"b1"supportsSmallPrimFilter"b1"supportsDegenPrimFilter"b1"usesHighBandwidthMemory"b1"reserved"b8}"hwWorkArounds"{BronzeHwWorkAroundsRec="cbFMaskAddressError"b1"cbDCCThickTilingHang"b1"cbDCCOverWriteCombCorruption"b1"cpDispOver4KThreadGroups"b1"dbReZStencilCorruption"b1"dbHtileIncorrectPadding"b1"dbOverrasterInEarlyZ"b1"dbTcCompatibilityHang"b1"iaIndexType"b1"paLineSmallPrimFilterBroken"b1"scOutOfOrderPrimsHang"b1"spiNullWaveHang"b1"spiPersistentStateHang"b1"spiLoadBalCUMaskHang"b1"spiPgmRsrcLS2State"b1"spiSGPRInit"b1"sqReadLaneSMRD"b1"sqVCCZBitSMRD"b1"sqVINTRPReadLane"b1"sqSMemBufferAddrClamp"b1"sxZExportCorruption"b1"tcpMipmapSwizzlePad"b1"tcpLocalWriteCorruption"b1"vgtGSDeadlockHang"b1"vgtGSVSRingOverflowHang"b1"vgtSpiVsWaveHang"b1"vgtManyInstancesHang"b1"miscCoalesceStore"b1"pixelPipeStatCntl"b1"miscOffChipGSHang"b1"spareBits"b2}}"addrLibInterface"{BronzeAddrLibInterfaceRec="handle"^v"gbTileModeTable"^(GB_TILE_MODE0)"gbMacroTileModeTable"^(GB_MACROTILE_MODE0__CI__VI)"numGBTileModeEntries"I"numGBMacroTileModeEntries"I"tileIndexLinearGeneral"i"tileIndexLinearAligned"i}"zpassStagingBuffer"@"MTLIOAccelResource""ubmInterface"{BronzeUBMInterfaceRec="handle"^v"deviceHandle"^v"gbTileModeTable"^(GB_TILE_MODE0)"gbMacroTileModeTable"^(GB_MACROTILE_MODE0__CI__VI)"numGBTileModeEntries"I"numGBMacroTileModeEntries"I"device"@"<MTLDevice>""ubmClientContext"{BronzeUBMClientContextRec="cmdBufferInfo"^{BronzeCmdBufInfoRec}"flags"{RgpSqttMarkerLayoutTransitionFlags=""(?=""{?="depthStencilExpand"b1"htileHiZRangeExpand"b1"depthStencilResummarize"b1"dccDecompress"b1"fmaskDecompress"b1"fastClearEliminate"b1"fmaskColorExpand"b1"initMaskRam"b1}"dword01"I)}"barrierReason"I"eventType"I"space"I}"lock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}"ubmBuffers"[2@"MTLIOAccelResource"]}"cpuTexInterface"^{BronzeCpuTexInterfaceRec}"rsrcMgrStack"^^{BronzeRsrcMgrRec}"rsrcMgrStackTop"I"rsrcMgrStackSize"I"rsrcMgrStackLock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}"videoEncoderSessionId"I"videoEncoderSessionActive"I"motionEstimatorCapabilities"@"MTLMotionEstimatorCapabilities""motionEstimationBuffer"@"MTLIOAccelResource""staticHwCtxRegs"{BronzeStaticHwCtxRegsRec="CB_DCC_CONTROL"(CB_DCC_CONTROL__VI="bitfields"{?="OVERWRITE_COMBINER_DISABLE"b1"OVERWRITE_COMBINER_MRT_SHARING_DISABLE"b1"OVERWRITE_COMBINER_WATERMARK"b5""b25}"bits"{?="OVERWRITE_COMBINER_DISABLE"b1"OVERWRITE_COMBINER_MRT_SHARING_DISABLE"b1"OVERWRITE_COMBINER_WATERMARK"b5""b25}"u32All"I"i32All"i"f32All"f)"DB_RENDER_CONTROL"(DB_RENDER_CONTROL="bitfields"{?="DEPTH_CLEAR_ENABLE"b1"STENCIL_CLEAR_ENABLE"b1"DEPTH_COPY"b1"STENCIL_COPY"b1"RESUMMARIZE_ENABLE"b1"STENCIL_COMPRESS_DISABLE"b1"DEPTH_COMPRESS_DISABLE"b1"COPY_CENTROID"b1"COPY_SAMPLE"b4"DECOMPRESS_ENABLE__VI"b1""b19}"bits"{?="DEPTH_CLEAR_ENABLE"b1"STENCIL_CLEAR_ENABLE"b1"DEPTH_COPY"b1"STENCIL_COPY"b1"RESUMMARIZE_ENABLE"b1"STENCIL_COMPRESS_DISABLE"b1"DEPTH_COMPRESS_DISABLE"b1"COPY_CENTROID"b1"COPY_SAMPLE"b4"DECOMPRESS_ENABLE__VI"b1""b19}"u32All"I"i32All"i"f32All"f)"PA_SC_WINDOW_OFFSET"(PA_SC_WINDOW_OFFSET="bitfields"{?="WINDOW_X_OFFSET"b16"WINDOW_Y_OFFSET"b16}"bits"{?="WINDOW_X_OFFSET"b16"WINDOW_Y_OFFSET"b16}"u32All"I"i32All"i"f32All"f)"PA_SC_CLIPRECT_RULE"(PA_SC_CLIPRECT_RULE="bitfields"{?="CLIP_RULE"b16""b16}"bits"{?="CLIP_RULE"b16""b16}"u32All"I"i32All"i"f32All"f)"PA_SC_EDGERULE"(PA_SC_EDGERULE="bitfields"{?="ER_TRI"b4"ER_POINT"b4"ER_RECT"b4"ER_LINE_LR"b6"ER_LINE_RL"b6"ER_LINE_TB"b4"ER_LINE_BT"b4}"bits"{?="ER_TRI"b4"ER_POINT"b4"ER_RECT"b4"ER_LINE_LR"b6"ER_LINE_RL"b6"ER_LINE_TB"b4"ER_LINE_BT"b4}"u32All"I"i32All"i"f32All"f)"PA_SU_HARDWARE_SCREEN_OFFSET"(PA_SU_HARDWARE_SCREEN_OFFSET="bitfields"{?="HW_SCREEN_OFFSET_X"b9""b7"HW_SCREEN_OFFSET_Y"b9""b7}"bits"{?="HW_SCREEN_OFFSET_X"b9""b7"HW_SCREEN_OFFSET_Y"b9""b7}"u32All"I"i32All"i"f32All"f)"PA_SC_RASTER_CONFIG"(PA_SC_RASTER_CONFIG="bitfields"{?="RB_MAP_PKR0"b2"RB_MAP_PKR1"b2"RB_XSEL2"b2"RB_XSEL"b1"RB_YSEL"b1"PKR_MAP"b2"PKR_XSEL"b2"PKR_YSEL"b2"PKR_XSEL2__CI__VI"b2"SC_MAP"b2"SC_XSEL"b2"SC_YSEL"b2""b2"SE_MAP"b2"SE_XSEL"b2"SE_YSEL"b2""b2}"bits"{?="RB_MAP_PKR0"b2"RB_MAP_PKR1"b2"RB_XSEL2"b2"RB_XSEL"b1"RB_YSEL"b1"PKR_MAP"b2"PKR_XSEL"b2"PKR_YSEL"b2"PKR_XSEL2__CI__VI"b2"SC_MAP"b2"SC_XSEL"b2"SC_YSEL"b2""b2"SE_MAP"b2"SE_XSEL"b2"SE_YSEL"b2""b2}"u32All"I"i32All"i"f32All"f)"PA_SC_RASTER_CONFIG_1"(PA_SC_RASTER_CONFIG_1__CI__VI="bitfields"{?="SE_PAIR_MAP"b2"SE_PAIR_XSEL"b2"SE_PAIR_YSEL"b2""b26}"bits"{?="SE_PAIR_MAP"b2"SE_PAIR_XSEL"b2"SE_PAIR_YSEL"b2""b26}"u32All"I"i32All"i"f32All"f)"PA_CL_POINT_X_RAD"(PA_CL_POINT_X_RAD="bitfields"{?="DATA_REGISTER"b32}"bits"{?="DATA_REGISTER"b32}"u32All"I"i32All"i"f32All"f)"PA_CL_POINT_Y_RAD"(PA_CL_POINT_Y_RAD="bitfields"{?="DATA_REGISTER"b32}"bits"{?="DATA_REGISTER"b32}"u32All"I"i32All"i"f32All"f)"PA_CL_POINT_SIZE"(PA_CL_POINT_SIZE="bitfields"{?="DATA_REGISTER"b32}"bits"{?="DATA_REGISTER"b32}"u32All"I"i32All"i"f32All"f)"PA_CL_POINT_CULL_RAD"(PA_CL_POINT_CULL_RAD="bitfields"{?="DATA_REGISTER"b32}"bits"{?="DATA_REGISTER"b32}"u32All"I"i32All"i"f32All"f)"PA_CL_VTE_CNTL"(PA_CL_VTE_CNTL="bitfields"{?="VPORT_X_SCALE_ENA"b1"VPORT_X_OFFSET_ENA"b1"VPORT_Y_SCALE_ENA"b1"VPORT_Y_OFFSET_ENA"b1"VPORT_Z_SCALE_ENA"b1"VPORT_Z_OFFSET_ENA"b1""b2"VTX_XY_FMT"b1"VTX_Z_FMT"b1"VTX_W0_FMT"b1"PERFCOUNTER_REF"b1""b20}"bits"{?="VPORT_X_SCALE_ENA"b1"VPORT_X_OFFSET_ENA"b1"VPORT_Y_SCALE_ENA"b1"VPORT_Y_OFFSET_ENA"b1"VPORT_Z_SCALE_ENA"b1"VPORT_Z_OFFSET_ENA"b1""b2"VTX_XY_FMT"b1"VTX_Z_FMT"b1"VTX_W0_FMT"b1"PERFCOUNTER_REF"b1""b20}"u32All"I"i32All"i"f32All"f)"PA_CL_NANINF_CNTL"(PA_CL_NANINF_CNTL="bitfields"{?="VTE_XY_INF_DISCARD"b1"VTE_Z_INF_DISCARD"b1"VTE_W_INF_DISCARD"b1"VTE_0XNANINF_IS_0"b1"VTE_XY_NAN_RETAIN"b1"VTE_Z_NAN_RETAIN"b1"VTE_W_NAN_RETAIN"b1"VTE_W_RECIP_NAN_IS_0"b1"VS_XY_NAN_TO_INF"b1"VS_XY_INF_RETAIN"b1"VS_Z_NAN_TO_INF"b1"VS_Z_INF_RETAIN"b1"VS_W_NAN_TO_INF"b1"VS_W_INF_RETAIN"b1"VS_CLIP_DIST_INF_DISCARD"b1""b5"VTE_NO_OUTPUT_NEG_0"b1""b11}"bits"{?="VTE_XY_INF_DISCARD"b1"VTE_Z_INF_DISCARD"b1"VTE_W_INF_DISCARD"b1"VTE_0XNANINF_IS_0"b1"VTE_XY_NAN_RETAIN"b1"VTE_Z_NAN_RETAIN"b1"VTE_W_NAN_RETAIN"b1"VTE_W_RECIP_NAN_IS_0"b1"VS_XY_NAN_TO_INF"b1"VS_XY_INF_RETAIN"b1"VS_Z_NAN_TO_INF"b1"VS_Z_INF_RETAIN"b1"VS_W_NAN_TO_INF"b1"VS_W_INF_RETAIN"b1"VS_CLIP_DIST_INF_DISCARD"b1""b5"VTE_NO_OUTPUT_NEG_0"b1""b11}"u32All"I"i32All"i"f32All"f)"PA_SU_SMALL_PRIM_FILTER_CNTL__VI"(PA_SU_SMALL_PRIM_FILTER_CNTL__VI="bitfields"{?="SMALL_PRIM_FILTER_ENABLE"b1"TRIANGLE_FILTER_DISABLE"b1"LINE_FILTER_DISABLE"b1"POINT_FILTER_DISABLE"b1"RECTANGLE_FILTER_DISABLE"b1""b27}"bits"{?="SMALL_PRIM_FILTER_ENABLE"b1"TRIANGLE_FILTER_DISABLE"b1"LINE_FILTER_DISABLE"b1"POINT_FILTER_DISABLE"b1"RECTANGLE_FILTER_DISABLE"b1""b27}"u32All"I"i32All"i"f32All"f)"PA_SU_POINT_MINMAX"(PA_SU_POINT_MINMAX="bitfields"{?="MIN_SIZE"b16"MAX_SIZE"b16}"bits"{?="MIN_SIZE"b16"MAX_SIZE"b16}"u32All"I"i32All"i"f32All"f)"PA_SC_LINE_STIPPLE"(PA_SC_LINE_STIPPLE="bitfields"{?="LINE_PATTERN"b16"REPEAT_COUNT"b8""b4"PATTERN_BIT_ORDER"b1"AUTO_RESET_CNTL"b2""b1}"bits"{?="LINE_PATTERN"b16"REPEAT_COUNT"b8""b4"PATTERN_BIT_ORDER"b1"AUTO_RESET_CNTL"b2""b1}"u32All"I"i32All"i"f32All"f)"PA_SC_CENTROID_PRIORITY_0"(PA_SC_CENTROID_PRIORITY_0="bitfields"{?="DISTANCE_0"b4"DISTANCE_1"b4"DISTANCE_2"b4"DISTANCE_3"b4"DISTANCE_4"b4"DISTANCE_5"b4"DISTANCE_6"b4"DISTANCE_7"b4}"bits"{?="DISTANCE_0"b4"DISTANCE_1"b4"DISTANCE_2"b4"DISTANCE_3"b4"DISTANCE_4"b4"DISTANCE_5"b4"DISTANCE_6"b4"DISTANCE_7"b4}"u32All"I"i32All"i"f32All"f)"PA_SC_CENTROID_PRIORITY_1"(PA_SC_CENTROID_PRIORITY_1="bitfields"{?="DISTANCE_8"b4"DISTANCE_9"b4"DISTANCE_10"b4"DISTANCE_11"b4"DISTANCE_12"b4"DISTANCE_13"b4"DISTANCE_14"b4"DISTANCE_15"b4}"bits"{?="DISTANCE_8"b4"DISTANCE_9"b4"DISTANCE_10"b4"DISTANCE_11"b4"DISTANCE_12"b4"DISTANCE_13"b4"DISTANCE_14"b4"DISTANCE_15"b4}"u32All"I"i32All"i"f32All"f)"PA_SC_LINE_CNTL"(PA_SC_LINE_CNTL="bitfields"{?=""b9"EXPAND_LINE_WIDTH"b1"LAST_PIXEL"b1"PERPENDICULAR_ENDCAP_ENA"b1"DX10_DIAMOND_TEST_ENA"b1""b19}"bits"{?=""b9"EXPAND_LINE_WIDTH"b1"LAST_PIXEL"b1"PERPENDICULAR_ENDCAP_ENA"b1"DX10_DIAMOND_TEST_ENA"b1""b19}"u32All"I"i32All"i"f32All"f)"PA_SU_VTX_CNTL"(PA_SU_VTX_CNTL="bitfields"{?="PIX_CENTER"b1"ROUND_MODE"b2"QUANT_MODE"b3""b26}"bits"{?="PIX_CENTER"b1"ROUND_MODE"b2"QUANT_MODE"b3""b26}"u32All"I"i32All"i"f32All"f)"SPI_WAVE_MGMT_1"(SPI_WAVE_MGMT_1__SI="bitfields"{?="NUM_PS_WAVES"b6"NUM_VS_WAVES"b6"NUM_GS_WAVES"b6"NUM_ES_WAVES"b6"NUM_HS_WAVES"b6""b2}"bits"{?="NUM_PS_WAVES"b6"NUM_VS_WAVES"b6"NUM_GS_WAVES"b6"NUM_ES_WAVES"b6"NUM_HS_WAVES"b6""b2}"u32All"I"i32All"i"f32All"f)"SPI_WAVE_MGMT_2"(SPI_WAVE_MGMT_2__SI="bitfields"{?="NUM_LS_WAVES"b6""b26}"bits"{?="NUM_LS_WAVES"b6""b26}"u32All"I"i32All"i"f32All"f)"VGT_MAX_VTX_INDX"(VGT_MAX_VTX_INDX="bitfields"{?="MAX_INDX"b32}"bits"{?="MAX_INDX"b32}"u32All"I"i32All"i"f32All"f)"VGT_MIN_VTX_INDX"(VGT_MIN_VTX_INDX="bitfields"{?="MIN_INDX"b32}"bits"{?="MIN_INDX"b32}"u32All"I"i32All"i"f32All"f)"VGT_INDX_OFFSET"(VGT_INDX_OFFSET="bitfields"{?="INDX_OFFSET"b32}"bits"{?="INDX_OFFSET"b32}"u32All"I"i32All"i"f32All"f)"VGT_OUTPUT_PATH_CNTL"(VGT_OUTPUT_PATH_CNTL="bitfields"{?="PATH_SELECT"b3""b29}"bits"{?="PATH_SELECT"b3""b29}"u32All"I"i32All"i"f32All"f)"VGT_GS_MODE"(VGT_GS_MODE="bitfields"{?="MODE"b3"RESERVED_0__VI"b1"CUT_MODE"b2"RESERVED_1__VI"b5"GS_C_PACK_EN"b1"RESERVED_2__VI"b1"ES_PASSTHRU"b1"COMPUTE_MODE"b1"FAST_COMPUTE_MODE"b1"ELEMENT_INFO_EN"b1"PARTIAL_THD_AT_EOI"b1"SUPPRESS_CUTS"b1"ES_WRITE_OPTIMIZE"b1"GS_WRITE_OPTIMIZE"b1"ONCHIP__CI__VI"b2""b9}"bits"{?="MODE"b3"RESERVED_0__VI"b1"CUT_MODE"b2"RESERVED_1__VI"b5"GS_C_PACK_EN"b1"RESERVED_2__VI"b1"ES_PASSTHRU"b1"COMPUTE_MODE"b1"FAST_COMPUTE_MODE"b1"ELEMENT_INFO_EN"b1"PARTIAL_THD_AT_EOI"b1"SUPPRESS_CUTS"b1"ES_WRITE_OPTIMIZE"b1"GS_WRITE_OPTIMIZE"b1"ONCHIP__CI__VI"b2""b9}"u32All"I"i32All"i"f32All"f)"VGT_GS_ONCHIP_CNTL"(VGT_GS_ONCHIP_CNTL__CI__VI="bitfields"{?="ES_VERTS_PER_SUBGRP"b11"GS_PRIMS_PER_SUBGRP"b11""b10}"bits"{?="ES_VERTS_PER_SUBGRP"b11"GS_PRIMS_PER_SUBGRP"b11""b10}"u32All"I"i32All"i"f32All"f)"VGT_GS_PER_ES"(VGT_GS_PER_ES="bitfields"{?="GS_PER_ES"b11""b21}"bits"{?="GS_PER_ES"b11""b21}"u32All"I"i32All"i"f32All"f)"VGT_ES_PER_GS"(VGT_ES_PER_GS="bitfields"{?="ES_PER_GS"b11""b21}"bits"{?="ES_PER_GS"b11""b21}"u32All"I"i32All"i"f32All"f)"VGT_GS_PER_VS"(VGT_GS_PER_VS="bitfields"{?="GS_PER_VS"b4""b28}"bits"{?="GS_PER_VS"b4""b28}"u32All"I"i32All"i"f32All"f)"VGT_GS_OUT_PRIM_TYPE"(VGT_GS_OUT_PRIM_TYPE="bitfields"{?="OUTPRIM_TYPE"b6""b2"OUTPRIM_TYPE_1"b6""b2"OUTPRIM_TYPE_2"b6"OUTPRIM_TYPE_3"b6""b3"UNIQUE_TYPE_PER_STREAM"b1}"bits"{?="OUTPRIM_TYPE"b6""b2"OUTPRIM_TYPE_1"b6""b2"OUTPRIM_TYPE_2"b6"OUTPRIM_TYPE_3"b6""b3"UNIQUE_TYPE_PER_STREAM"b1}"u32All"I"i32All"i"f32All"f)"VGT_PRIMITIVEID_RESET"(VGT_PRIMITIVEID_RESET="bitfields"{?="VALUE"b32}"bits"{?="VALUE"b32}"u32All"I"i32All"i"f32All"f)"VGT_MULTI_PRIM_IB_RESET_EN"(VGT_MULTI_PRIM_IB_RESET_EN="bitfields"{?="RESET_EN"b1""b31}"bits"{?="RESET_EN"b1""b31}"u32All"I"i32All"i"f32All"f)"VGT_INSTANCE_STEP_RATE_0"(VGT_INSTANCE_STEP_RATE_0="bitfields"{?="STEP_RATE"b32}"bits"{?="STEP_RATE"b32}"u32All"I"i32All"i"f32All"f)"VGT_INSTANCE_STEP_RATE_1"(VGT_INSTANCE_STEP_RATE_1="bitfields"{?="STEP_RATE"b32}"bits"{?="STEP_RATE"b32}"u32All"I"i32All"i"f32All"f)"VGT_VTX_CNT_EN"(VGT_VTX_CNT_EN="bitfields"{?="VTX_CNT_EN"b1""b31}"bits"{?="VTX_CNT_EN"b1""b31}"u32All"I"i32All"i"f32All"f)"VGT_STRMOUT_CONFIG"(VGT_STRMOUT_CONFIG="bitfields"{?="STREAMOUT_0_EN"b1"STREAMOUT_1_EN"b1"STREAMOUT_2_EN"b1"STREAMOUT_3_EN"b1"RAST_STREAM"b3""b1"RAST_STREAM_MASK"b4""b19"USE_RAST_STREAM_MASK"b1}"bits"{?="STREAMOUT_0_EN"b1"STREAMOUT_1_EN"b1"STREAMOUT_2_EN"b1"STREAMOUT_3_EN"b1"RAST_STREAM"b3""b1"RAST_STREAM_MASK"b4""b19"USE_RAST_STREAM_MASK"b1}"u32All"I"i32All"i"f32All"f)"VGT_STRMOUT_BUFFER_CONFIG"(VGT_STRMOUT_BUFFER_CONFIG="bitfields"{?="STREAM_0_BUFFER_EN"b4"STREAM_1_BUFFER_EN"b4"STREAM_2_BUFFER_EN"b4"STREAM_3_BUFFER_EN"b4""b16}"bits"{?="STREAM_0_BUFFER_EN"b4"STREAM_1_BUFFER_EN"b4"STREAM_2_BUFFER_EN"b4"STREAM_3_BUFFER_EN"b4""b16}"u32All"I"i32All"i"f32All"f)"VGT_VERTEX_REUSE_BLOCK_CNTL"(VGT_VERTEX_REUSE_BLOCK_CNTL="bitfields"{?="VTX_REUSE_DEPTH"b8""b24}"bits"{?="VTX_REUSE_DEPTH"b8""b24}"u32All"I"i32All"i"f32All"f)"VGT_OUT_DEALLOC_CNTL"(VGT_OUT_DEALLOC_CNTL="bitfields"{?="DEALLOC_DIST"b7""b25}"bits"{?="DEALLOC_DIST"b7""b25}"u32All"I"i32All"i"f32All"f)}"shaderMemMgr"^{AMDPPMemMgrRec}"amdCompiler"@"MTLCompiler""deferredExpandControlMemMgr"^{AMDPPMemMgrRec}"pipelineRetain"^?"pipelineRelease"^?"dispatchTable"^{BronzeDeviceDispatchTableRec}"drawDispatchTable"^{BronzeDrawDispatchTableRec}"scratchBufferArray"@"NSMutableArray""lock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}"hwPerfCounterInfo"{BronzeHwPerfCounterInfoRec="isInitialized"B"blockInfo"[28{BronzeHwPerfCtrBlockInfo="id"i"name"*"indexing"B"numCounters"S"maxEventId"S"numShaderEngines"S"numShaderArrays"S"numInstances"S"regInfo"[16{BronzeHwPerfCtrRegInfo="perfSel0RegAddr"I"perfSel1RegAddr"I"perfCountLoAddr"I"perfCountHiAddr"I}]}]"mcBlockInfo"{BronzeHWPerfCtrMcBlockInfo="mcConfigRegAddr"I"writeEnableMask"I"readEnableShift"I}}"lazyInit"B"kernelHwInfoValues"{_sAMD_GET_HW_INFO_VALUES="pciConfig"{_sAMD_PCI_CONFIG_INFO="deviceID"S"revisionID"S"subSystemVendorID"S"subSystemID"S}"chipRev"Q"deviceID"Q""(?="numRasterPipes"Q"numRasterBackends"Q)""(?="numShaderPipes"Q"numComputeUnits"Q)""(?="activeCUs"[6[2Q]]"activeCUs__CI"[4Q])"numActiveSEs"I"activeSEMask"I"numShaderArrays"I"numTotalComputeUnits"I"enabledRbMask"I"__DEPRECATED__enabledRbPerSa"I"globalGBReg1"Q"backEndDisableField"Q"numBanksField"Q"numRanksField"Q"refClkFreq"Q"sysClkFreq"Q"memClkFreq"Q"cgRefClkFreq"Q"vramSize"Q"vramType"I"vramBitWidth"I"uCodeVersionPFP"Q"uCodeVersionME"Q"uCodeVersionCE"Q"uCodeVersionSDMA0"Q"uCodeVersionSDMA1"Q"subSystemID"Q"paScRasterCfg"I"paScRasterCfg1"I"numberOfGbTileModes"I"gbTileModeTable"[32I]"numberOfGbMacroTileModes"I"gbMacroTileModeTable"[16I]"clearStateBufferSize"I"clearStateBufferMCAddress"Q"deviceBits"(?=""{?="pcieTunnelled"b1"paScTileSteeringOverrideEnable"b1"reserved"b30}"u32All"I)"csim_deviceBits"I}"lsHsMgr"^{BronzeLsHsMgrRec}"pThreadTrace"^{AMD_MtlThreadTrace}"pSPMTracer"^{BronzeMtlSpmTracer}"amdMtldeviceRef"^{__IOAccelDevice}"psoCtxRegRegistry"^{AMDUniqueRegistryRec}"globalRenderStateRsrc"@"MTLIOAccelResource""gfxInheritArgsConstState"^{BronzeRsrcMgrConstStateRec}"computeInheritArgsConstState"^{BronzeRsrcMgrConstStateRec}"pSpotTracer"^{BronzeMtlSpotTracer}""(?=""{?="knownExpandedTracker"{?="vectorStack"^{AMDBitVectorRec}"allocatedBits"^{AMDBitVectorRec}}"renderTargetTracker"{?="vectorStack"^{AMDBitVectorRec}"allocatedBits"^{AMDBitVectorRec}}}"bitClassTracker"[9{?="vectorStack"^{AMDBitVectorRec}"allocatedBits"^{AMDBitVectorRec}}])"minDeviceGFXscale"I"medDeviceGFXscale"I"maxDeviceGFXscale"I"minDeviceMEMscale"I"medDeviceMEMscale"I"maxDeviceMEMscale"I"engineClockScale"I"memoryClockScale"I"profiler"{AMDMtlProfiler="device"@"BronzeMtlDevice""sharedRef"^{__IOAccelShared}"defaultRingBuffer"@"BronzeMtlBuffer""kernelRingBuffer"@"BronzeMtlBuffer""spiConfigCntlRegister"I"spiConfigCntlDefault"I"spiConfigCntlEnabled"I"engineClockScale"I"memoryClockScale"I"clockMode"i"flags"(?=""{?="spiConfigEnabled"b1"kmdProfilingEnabled"b1"gfxOffEnabled"b1"spiRefCount"b4"kmdRefCount"b4"dumpPM4Enabled"b1"reserved"b3}"u16All"S)}"frameCounter"{AMDMtlFrameCounter="lastFrameBuffer"@"<MTLTexture>""lastFrameCmdBuffer"@"BronzeMtlCmdBuffer""frameCount"I"cmdBufCount"I"frameCountMode"C}"devDriver"^{AMDMtlDevDriver}"deviceSettings"{Bronze_DeviceSettings="allowClipGuardband"b1"writeOutOfBoundViewports"b1"disable4xPrimRate"b1"enableIndexedRsrc"b1"reserved"b28"mtlCmdBufIsaHashCountLimit"I"enableSharedHeaps"B}"renderTargetSwizzleIdx"S"textureSwizzleIdx"S"icbRenderPsoResourceList"{vector<MTLIOAccelResource *, std::allocator<MTLIOAccelResource *>>="__begin_"^@"__end_"^@"__end_cap_"{__compressed_pair<MTLIOAccelResource **, std::allocator<MTLIOAccelResource *>>="__value_"^@}}"icbRenderScratchResourceList"{vector<MTLIOAccelResource *, std::allocator<MTLIOAccelResource *>>="__begin_"^@"__end_"^@"__end_cap_"{__compressed_pair<MTLIOAccelResource **, std::allocator<MTLIOAccelResource *>>="__value_"^@}}"icbComputePsoResourceList"{vector<MTLIOAccelResource *, std::allocator<MTLIOAccelResource *>>="__begin_"^@"__end_"^@"__end_cap_"{__compressed_pair<MTLIOAccelResource **, std::allocator<MTLIOAccelResource *>>="__value_"^@}}"icbComputeRodataResourceList"{vector<MTLIOAccelResource *, std::allocator<MTLIOAccelResource *>>="__begin_"^@"__end_"^@"__end_cap_"{__compressed_pair<MTLIOAccelResource **, std::allocator<MTLIOAccelResource *>>="__value_"^@}}"icbComputeScratchResourceList"{vector<MTLIOAccelResource *, std::allocator<MTLIOAccelResource *>>="__begin_"^@"__end_"^@"__end_cap_"{__compressed_pair<MTLIOAccelResource **, std::allocator<MTLIOAccelResource *>>="__value_"^@}}"internalShaders"^{BronzeInternalShadersRec}"internalFences"[9@"MTLIOAccelFence"]"meshIntermediateBuffer"@"BronzeMtlBuffer""apiLayerData"^v"globalSrdTables"[7@"MTLIOAccelResource"]"globalSrdTableStamp"Q"globalSrdTableLock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}"deviceArch"{MTLTargetDeviceArch="deviceType"Q"driverVersion"I"extension"*}"scDylib"^v"internalComputePSOs"[1@"BronzeMtlComputePipelineState"]"internalPsoLock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}} @ 54368 (size 9976)
  ivar mDepth24Stencil8Support : c @ 64344 (size 1)
  ivar metalAssertionsEnabled : c @ 64345 (size 1)
  ivar programmableSamplePositionsSupported : c @ 64346 (size 1)
  ivar barycentricCoordsSupported : c @ 64347 (size 1)
  ivar maxThreadgroupMemoryLength : Q @ 64352 (size 8)
  ivar maxBufferLength : Q @ 64360 (size 8)
  ivar _counterSets : @"NSArray" @ 64368 (size 8)
  ivar maxThreadsPerThreadgroup : {?="width"Q"height"Q"depth"Q} @ 64376 (size 24)
  property maxThreadgroupMemoryLength : TQ,R,VmaxThreadgroupMemoryLength
  property maxBufferLength : TQ,R,VmaxBufferLength
  property counterSets : T@"NSArray",R,V_counterSets
  property indirectArgumentBufferCapabilities : T{IndirectArgumentBufferCapabilities=b1b1b1b29},R
  property quadDataSharingSupported : Tc,R,GisQuadDataSharingSupported
  property readWriteTextureSupport : TQ,R
  property indirectArgumentBuffersSupport : TQ,R
  property rasterOrderGroupsSupported : Tc,R,GareRasterOrderGroupsSupported
  property float32FilteringSupported : Tc,R,GisFloat32FilteringSupported
  property supportsVertexAmplification : Tc,R
  property maxVertexAmplificationCount : TQ,R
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
  property sparseTexturesSupport : TQ,?,R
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
  property depth24Stencil8PixelFormatSupported : Tc,R,GisDepth24Stencil8PixelFormatSupported,VmDepth24Stencil8Support
  property argumentBuffersSupport : TQ,R
  property barycentricCoordsSupported : Tc,R,GareBarycentricCoordsSupported,VbarycentricCoordsSupported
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
  instance methods (135):
    - dealloc  : v16@0:8  imp=0x7ffb0841c590
    - .cxx_destruct  : v16@0:8  imp=0x7ffb0841f77d
    - .cxx_construct  : @16@0:8  imp=0x7ffb0841f81c
    - vendorName  : @16@0:8  imp=0x7ffb0841e13b
    - maxBufferLength  : Q16@0:8  imp=0x7ffb0841f75b
    - newCommandQueue  : @16@0:8  imp=0x7ffb084195b9
    - newIndirectCommandBufferWithDescriptor:maxCommandCount:options:  : @40@0:8@16Q24Q32  imp=0x7ffb0841a07b
    - architecture  : @16@0:8  imp=0x7ffb08418b33
    - areBarycentricCoordsSupported  : c16@0:8  imp=0x7ffb0841f76c
    - areProgrammableSamplePositionsSupported  : c16@0:8  imp=0x7ffb0841f739
    - areRasterOrderGroupsSupported  : c16@0:8  imp=0x7ffb08419ecb
    - copyIOSurfaceSharedTextureProperties:  : @24@0:8@16  imp=0x7ffb08419561
    - counterSets  : @16@0:8  imp=0x7ffb08418ac9
    - deviceSupportsFeatureSet:  : c24@0:8Q16  imp=0x7ffb084194cc
    - doubleFPConfig  : Q16@0:8  imp=0x7ffb08418aae
    - familyName  : @16@0:8  imp=0x7ffb084193db
    - featureProfile  : Q16@0:8  imp=0x7ffb0841e148
    - getDefaultSamplePositions:count:  : v32@0:8^{?=ff}16Q24  imp=0x7ffb084194de
    - getMostCompatibleArchitecture:  : @24@0:8@16  imp=0x7ffb0841ee21
    - halfFPConfig  : Q16@0:8  imp=0x7ffb08418a98
    - heapBufferSizeAndAlignWithLength:options:  : {?=QQ}32@0:8Q16Q24  imp=0x7ffb08419e25
    - heapTextureSizeAndAlignWithDescriptor:  : {?=QQ}24@0:8@16  imp=0x7ffb08419daf
    - indirectArgumentBufferCapabilities  : {IndirectArgumentBufferCapabilities=b1b1b1b29}16@0:8  imp=0x7ffb08419eb5
    - indirectArgumentBufferDecodingData  : @16@0:8  imp=0x7ffb08419ea2
    - isDepth24Stencil8PixelFormatSupported  : c16@0:8  imp=0x7ffb0841f728
    - isFloat32FilteringSupported  : c16@0:8  imp=0x7ffb08419ed3
    - isMagicMipmapSupported  : c16@0:8  imp=0x7ffb08418a54
    - isQuadDataSharingSupported  : c16@0:8  imp=0x7ffb08419ec0
    - maxThreadgroupMemoryLength  : Q16@0:8  imp=0x7ffb0841f74a
    - maxThreadsPerThreadgroup  : {?=QQQ}16@0:8  imp=0x7ffb0841f6fc
    - maxVertexAmplificationCount  : Q16@0:8  imp=0x7ffb0841e197
    - metalAssertionsEnabled  : c16@0:8  imp=0x7ffb0841f6db
    - minLinearTextureAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ffb084199fe
    - minimumTextureBufferAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ffb08419a39
    - motionEstimatorCapabilities  : @16@0:8  imp=0x7ffb0841caa9
    - newArgumentEncoderWithBufferBinding:  : @24@0:8@16  imp=0x7ffb08419cc5
    - newArgumentEncoderWithLayout:  : @24@0:8@16  imp=0x7ffb08419e67
    - newBufferWithBytes:length:options:  : @40@0:8r^v16Q24Q32  imp=0x7ffb08419834
    - newBufferWithBytesNoCopy:length:options:deallocator:  : @48@0:8^v16Q24Q32@?40  imp=0x7ffb084198fe
    - newBufferWithDescriptor:  : @24@0:8@16  imp=0x7ffb0841965c
    - newBufferWithIOSurface:  : @24@0:8^{__IOSurface=}16  imp=0x7ffb08419977
    - newBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ffb084197c6
    - newCommandQueueWithMaxCommandBufferCount:  : @24@0:8Q16  imp=0x7ffb08419608
    - newCounterSampleBufferWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb08419bf4
    - newDepthStencilStateWithDescriptor:  : @24@0:8@16  imp=0x7ffb084199cb
    - newHeapWithDescriptor:  : @24@0:8@16  imp=0x7ffb08419d3d
    - newIndirectArgumentBufferLayoutWithStructType:  : @24@0:8@16  imp=0x7ffb08419e33
    - newIndirectCommandBufferWithDescriptor:maxCount:options:  : @40@0:8@16Q24Q32  imp=0x7ffb08419e9a
    - newIndirectComputeCommandEncoderWithBuffer:  : @24@0:8@16  imp=0x7ffb0841a0ca
    - newIndirectRenderCommandEncoderWithBuffer:  : @24@0:8@16  imp=0x7ffb0841a0c2
    - newMotionEstimationPipelineWithDescriptor:  : @24@0:8@16  imp=0x7ffb0841caff
    - newRenderPipelineStateWithTileDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ffb084195a8
    - newRenderPipelineStateWithTileDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ffb084195a0
    - newSamplerStateWithDescriptor:  : @24@0:8@16  imp=0x7ffb08419ba0
    - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ffb08419a71
    - newTextureWithDescriptor:iosurface:plane:  : @40@0:8@16^{__IOSurface=}24Q32  imp=0x7ffb08419ac5
    - newTextureWithSurface:buffer:  : @32@0:8Q16Q24  imp=0x7ffb08419b3d
    - newVisibleFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb0841ee19
    - productName  : @16@0:8  imp=0x7ffb0841943e
    - readWriteTextureSupport  : Q16@0:8  imp=0x7ffb08419ede
    - requiresRaytracingEmulation  : c16@0:8  imp=0x7ffb0841e184
    - reserveResourceIndicesForResourceType:indices:indexCount:  : v40@0:8Q16^Q24Q32  imp=0x7ffb08419fef
    - resourcePatchingTypeForResourceType:  : Q24@0:8Q16  imp=0x7ffb0841a04f
    - sampleTimestamps:gpuTimestamp:  : v32@0:8^Q16^Q24  imp=0x7ffb08419c27
    - samplerReductionModeSupport  : Q16@0:8  imp=0x7ffb08418a8d
    - setIndirectArgumentBufferDecodingData:  : v24@0:8@16  imp=0x7ffb08419eaf
    - setMetalAssertionsEnabled:  : v20@0:8c16  imp=0x7ffb0841f6ec
    - singleFPConfig  : Q16@0:8  imp=0x7ffb08418aa3
    - sparseTileSizeInBytesForSparsePageSize:  : Q24@0:8q16  imp=0x7ffb0841e1b1
    - sparseTileSizeWithTextureType:pixelFormat:sampleCount:  : {?=QQQ}40@0:8Q16Q24Q32  imp=0x7ffb08419587
    - sparseTileSizeWithTextureType:pixelFormat:sampleCount:sparsePageSize:  : {?=QQQ}48@0:8Q16Q24Q32q40  imp=0x7ffb0841e1b9
    - supportsCommandBufferJump  : c16@0:8  imp=0x7ffb08418a5f
    - supportsDynamicLibraries  : c16@0:8  imp=0x7ffb08418ab9
    - supportsInt64  : c16@0:8  imp=0x7ffb0841e169
    - supportsMeshShaders  : c16@0:8  imp=0x7ffb084195ae
    - supportsPrimitiveMotionBlur  : c16@0:8  imp=0x7ffb0841e174
    - supportsPrimitiveType:  : c24@0:8Q16  imp=0x7ffb0841a39e
    - supportsPullModelInterpolation  : c16@0:8  imp=0x7ffb0841e153
    - supportsRaytracing  : c16@0:8  imp=0x7ffb0841e17c
    - supportsSampleCount:  : c24@0:8Q16  imp=0x7ffb084194a1
    - supportsShaderBarycentricCoordinates  : c16@0:8  imp=0x7ffb0841e15e
    - supportsSharedStorageHeapResources  : c16@0:8  imp=0x7ffb08418a67
    - supportsStatefulDynamicLibraries  : c16@0:8  imp=0x7ffb08418ac1
    - supportsVertexAmplification  : c16@0:8  imp=0x7ffb0841e18c
    - supportsVertexAmplificationCount:  : c24@0:8Q16  imp=0x7ffb0841e1a2
    - targetDeviceArchitecture  : @16@0:8  imp=0x7ffb0841e0ea
    - targetDeviceInfo  : r^{MTLTargetDeviceArch=QI*}16@0:8  imp=0x7ffb0841e0d4
    - freeVisibleFunctionKey:keySize:  : v32@0:8^v16Q24  imp=0x7ffb0841ee05
    - freeComputeFunctionKey:keySize:  : v32@0:8^v16Q24  imp=0x7ffb0841e4de
    - compiler  : @16@0:8  imp=0x7ffb0841a0d2
    - computeFunctionKeyWithComputePipelineDescriptor:options:keySize:  : ^v40@0:8@16Q24^Q32  imp=0x7ffb0841e1d2
    - computeVariantWithCompilerOutput:pipelineStatisticsOutput:  : @32@0:8@16@24  imp=0x7ffb0841bef7
    - fragmentFunctionKeyWithRenderPipelineDescriptor:options:previousStateVariant:fragmentKeySize:  : ^v48@0:8@16Q24@32^Q40  imp=0x7ffb0841e510
    - fragmentVariantWithCompilerOutput:pipelineStatisticsOutput:  : @32@0:8@16@24  imp=0x7ffb0841a3ad
    - freeFragmentFunctionKey:fragmentKeySize:  : v32@0:8^v16Q24  imp=0x7ffb0841ed88
    - freeMeshFunctionKey:meshKeySize:  : v32@0:8^v16Q24  imp=0x7ffb0841f6c7
    - freeObjectFunctionKey:objectKeySize:  : v32@0:8^v16Q24  imp=0x7ffb0841f5fd
    - freeVertexFunctionKey:vertexKeySize:  : v32@0:8^v16Q24  imp=0x7ffb0841ed9c
    - getComputeFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ffb0841ef20
    - getConstantSamplersBitmasks:uniqueIdentifiers:constantSamplerCount:forComputeVariant:  : v48@0:8^^Q16^^Q24^Q32@40  imp=0x7ffb0841c4b3
    - getConstantSamplersBitmasks:uniqueIdentifiers:constantSamplerCount:forVertexVariant:fragmentVariant:  : v56@0:8^^Q16^^Q24^Q32@40@48  imp=0x7ffb0841c016
    - getFragmentFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ffb0841f0e8
    - getIntersectionFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ffb0841f477
    - getMeshFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ffb0841f395
    - getObjectFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ffb0841f38d
    - getVertexFunctionDriverData:function:compilerOptions:nextStageVariant:driverDataSize:  : ^v56@0:8r^v16@24^*32@40^Q48  imp=0x7ffb0841eea8
    - getVertexFunctionId:compilerOptions:compilerOptionsSize:compiledFragmentVariant:  : *48@0:8r^v16^*24Q32@40  imp=0x7ffb0841eff0
    - getVisibleFunctionId:compilerOptions:compilerOptionsSize:  : *40@0:8r^v16^*24Q32  imp=0x7ffb0841f3a7
    - initWithAcceleratorPort:  : @20@0:8I16  imp=0x7ffb0841cc26
    - libraryKeyWithComputePipelineDescriptor:options:keySize:  : ^v40@0:8@16Q24^Q32  imp=0x7ffb0841bee5
    - llvmVersion  : i16@0:8  imp=0x7ffb0841e4fa
    - meshFunctionKeyWithRenderPipelineDescriptor:options:nextStageVariant:meshKeySize:  : ^v48@0:8@16Q24@32^Q40  imp=0x7ffb0841f611
    - newComputePipelineWithDescriptor:variant:  : @32@0:8@16@24  imp=0x7ffb0841bf96
    - newRenderPipelineWithDescriptor:vertexVariant:fragmentVariant:  : @40@0:8@16@24@32  imp=0x7ffb0841a504
    - objectFunctionKeyWithRenderPipelineDescriptor:options:nextStageVariant:objectKeySize:  : ^v48@0:8@16Q24@32^Q40  imp=0x7ffb0841f547
    - pipelineFlagsWithComputeVariant:  : {?=b1b1b1b1b1b59}24@0:8@16  imp=0x7ffb0841e4f2
    - pipelineFlagsWithVertexVariant:fragmentVariant:  : {?=b1b1b1b1b1b1b1b1b1b1b1b53}32@0:8@16@24  imp=0x7ffb0841a594
    - pipelinePerformanceStatisticsWithComputeVariant:compileTimeOutput:  : @32@0:8@16@24  imp=0x7ffb0841bff8
    - pipelinePerformanceStatisticsWithVertexVariant:fragmentVariant:vertexCompileTimeOutput:fragmentCompileTimeOutput:  : @48@0:8@16@24@32@40  imp=0x7ffb0841a59c
    - vertexFunctionKeyWithRenderPipelineDescriptor:options:nextStageVariant:vertexKeySize:  : ^v48@0:8@16Q24@32^Q40  imp=0x7ffb0841ea2d
    - vertexVariantWithCompilerOutput:pipelineStatisticsOutput:  : @32@0:8@16@24  imp=0x7ffb0841a457
    - visibleFunctionKey:withFunctionDescriptor:keySize:  : ^v40@0:8@16@24^Q32  imp=0x7ffb0841edb0
    - receive:  : v24@0:8@16  imp=0x7ffb0841d503
    - tileSizeWithTextureType:pixelFormat:sampleCount:  : {?=QQQ}40@0:8Q16Q24Q32  imp=0x7ffb0841956e
    - amdMtl_PostInit  : v16@0:8  imp=0x7ffb0841d2cb
    - amdMtlBronzeLazyInit  : c16@0:8  imp=0x7ffb0841d0da
    - getAMDMtlClkScale:memClkScale:  : v32@0:8^f16^f24  imp=0x7ffb08419235
    - getTimestampFrequency  : Q16@0:8  imp=0x7ffb08419286
    - indirectArgumentBuffersSupport  : Q16@0:8  imp=0x7ffb08419ee9
    - queryAMDMtlClk  : i16@0:8  imp=0x7ffb08418cdb
    - queryAMDMtlClkCaps  : @16@0:8  imp=0x7ffb08418d82
    - queryGpuInfo  : @16@0:8  imp=0x7ffb0841d51f
    - setAMDMtlClk:  : B20@0:8i16  imp=0x7ffb08418bb2
    - setDefaultAMDMtlClk  : B16@0:8  imp=0x7ffb08418c52
    - systemDefaultDevice  : c16@0:8  imp=0x7ffb08418a82
  class methods (2):
    - initialize  : v16@0:8  imp=0x7ffb0841d4ca
    - registerDevices  : v16@0:8  imp=0x7ffb08418a7c

## BronzeMtlHeap : MTLIOAccelHeap

- address: 0x7ffb43455410  ro: 0x7ffb4129ac68
- instance size: 196  ivar start: 184  flags: 0x0
  ivar m_members : {BronzeHeapMembersRec="baseAlign"I"renderTargetId"S"flags"(?="bits"I""{?="placementHeap"b1"rtidValid"b1"reserved"b30})} @ 184 (size 12)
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
    - newBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ffb08384eff
    - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ffb08384f80
    - setPurgeableState:  : Q24@0:8Q16  imp=0x7ffb08385188
    - newBufferWithLength:options:atOffset:  : @40@0:8Q16Q24Q32  imp=0x7ffb083850e5
    - newTextureWithDescriptor:atOffset:  : @32@0:8@16Q24  imp=0x7ffb08385166
    - initInternalWithDevice:withDescriptor:  : @32@0:8@16@24  imp=0x7ffb08384d46

## BronzeMtlIndirectArgumentBufferEncoder : MTLIOAccelIndirectArgumentEncoder

- address: 0x7ffb43455870  ro: 0x7ffb4129e7a8
- instance size: 88  ivar start: 40  flags: 0x0
  ivar IABEncoderMember : {BronzeMtlIndirectArgumentBufferEncoderMembers="IABBuffer"@"BronzeMtlBuffer""IABoffset"Q"m_layout"^{BronzeIndirectArgumentBufferLayoutMembers}"_encodedLength"Q} @ 40 (size 32)
  ivar _encodedLength : Q @ 72 (size 8)
  ivar _alignment : Q @ 80 (size 8)
  property encodedLength : TQ,R,V_encodedLength
  property alignment : TQ,R,V_alignment
  property layout : T@"_MTLIndirectArgumentBufferLayout",R,N
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (17):
    - setRenderPipelineState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb083d44e7
    - alignment  : Q16@0:8  imp=0x7ffb083d47ad
    - constantDataAtIndex:  : ^v24@0:8Q16  imp=0x7ffb083d44b3
    - encodedLength  : Q16@0:8  imp=0x7ffb083d479c
    - setArgumentBuffer:offset:  : v32@0:8@16Q24  imp=0x7ffb083d423a
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb083d4250
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb083d4296
    - setComputePipelineState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb083d45d4
    - setComputePipelineStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb083d4656
    - setIndirectCommandBuffer:atIndex:  : v32@0:8@16Q24  imp=0x7ffb083d46c1
    - setIndirectCommandBuffers:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb083d4719
    - setRenderPipelineStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb083d4569
    - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb083d43e0
    - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb083d4434
    - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb083d430b
    - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb083d4360
    - initWithLayout:device:  : @32@0:8@16@24  imp=0x7ffb083d41a8

## BronzeMtlIndirectArgumentBufferLayout : _MTLIndirectArgumentBufferLayout

- address: 0x7ffb43455820  ro: 0x7ffb4129e4f0
- instance size: 64  ivar start: 16  flags: 0x4
  ivar m_member : {BronzeIndirectArgumentBufferLayoutMembers="layoutMap"{vector<BronzeIndirectArgumentBufferLayoutMembersRec, std::allocator<BronzeIndirectArgumentBufferLayoutMembersRec>>="__begin_"^{BronzeIndirectArgumentBufferLayoutMembersRec}"__end_"^{BronzeIndirectArgumentBufferLayoutMembersRec}"__end_cap_"{__compressed_pair<BronzeIndirectArgumentBufferLayoutMembersRec *, std::allocator<BronzeIndirectArgumentBufferLayoutMembersRec>>="__value_"^{BronzeIndirectArgumentBufferLayoutMembersRec}}}} @ 16 (size 24)
  ivar _bufferLayoutMatchesFrontEndLayout : c @ 40 (size 1)
  ivar _encodedLength : Q @ 48 (size 8)
  ivar _alignment : Q @ 56 (size 8)
  property bufferLayoutMatchesFrontEndLayout : Tc,R,V_bufferLayoutMatchesFrontEndLayout
  property encodedLength : TQ,R,V_encodedLength
  property alignment : TQ,R,V_alignment
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (14):
    - dealloc  : v16@0:8  imp=0x7ffb083d3c47
    - init  : @16@0:8  imp=0x7ffb083d3bea
    - .cxx_destruct  : v16@0:8  imp=0x7ffb083d4162
    - .cxx_construct  : @16@0:8  imp=0x7ffb083d4186
    - alignment  : Q16@0:8  imp=0x7ffb083d4151
    - encodedLength  : Q16@0:8  imp=0x7ffb083d412f
    - bufferLayoutMatchesFrontEndLayout  : c16@0:8  imp=0x7ffb083d4140
    - constantOffsetAtIndex:  : Q24@0:8Q16  imp=0x7ffb083d4094
    - uniqueIdentifierForComputePipelineAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ffb083d40ec
    - uniqueIdentifierForRenderPipelineAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ffb083d40a9
    - uniqueIdentifierForSamplerAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ffb083d4051
    - uniqueIdentifierForTextureAtIndex:inIndirectArgumentBuffer:atOffset:  : Q40@0:8Q16@24Q32  imp=0x7ffb083d400e
    - virtualAddressForBufferAtIndex:inIndirectArgumentBuffer:atOffset:  : ^v40@0:8Q16@24Q32  imp=0x7ffb083d3fcb
    - buildLayoutfromStructType:  : v24@0:8@16  imp=0x7ffb083d3c86

## BronzeMtlIndirectCmdBuffer : MTLIOAccelIndirectCommandBuffer

- address: 0x7ffb434552d0  ro: 0x7ffb412998b0
- instance size: 648  ivar start: 400  flags: 0x0
  ivar _amdIcb : {BronzeMtlIndirectCmdBufferMembers="device"@"BronzeMtlDevice""flags"{?="setsPso"b1"setsBuffers"b1"isCompute"b1"usesTess"b1"iaMultiVgtIsConst"b1"noPrimReset"b1"isRsrcIndexReserved"b1"unused"b25}"IA_MULTI_VGT"I"numOptRanges"C"optimizeRanges"[3{?="dwordOffset"C"dwordCount"C}]"resetCmdInfo"{?="byteOffset"S"numDwords"S"dwords"[52I]}"rsrcIndex"Q} @ 400 (size 248)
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
    - dealloc  : v16@0:8  imp=0x7ffb083783b5
    - uniqueIdentifier  : Q16@0:8  imp=0x7ffb0837848d
    - resetWithRange:  : v32@0:8{_NSRange=QQ}16  imp=0x7ffb08378335
    - indirectComputeCommandAtIndex:  : @24@0:8Q16  imp=0x7ffb08377e99
    - indirectRenderCommandAtIndex:  : @24@0:8Q16  imp=0x7ffb08377d7c
    - resourceIndex  : Q16@0:8  imp=0x7ffb083784a2
    - supportDynamicAttributeStride  : c16@0:8  imp=0x7ffb08377d74
    - initWithDescriptor:device:maxCount:options:  : @48@0:8@16@24Q32Q40  imp=0x7ffb08377fc3
    - initializeCommands  : v16@0:8  imp=0x7ffb08378309

## BronzeMtlIndirectComputeCmd : NSObject

- address: 0x7ffb43455758  ro: 0x7ffb4129d918
- instance size: 56  ivar start: 8  flags: 0x0
  ivar m_members : {BronzeMtlIndirectComputeCmdMembers="icb"@"BronzeMtlBuffer""icbHeader"^{IndirectCommandBufferHeader}"cmdIndex"I"device"@"BronzeMtlDevice""cmdBuf"Q"tblBuf"Q} @ 8 (size 48)
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (25):
    - setKernelBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb083d11a6
    - clearBarrier  : v16@0:8  imp=0x7ffb083d16bd
    - concurrentDispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb083d1324
    - concurrentDispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb083d1584
    - dispatchThreadgroupsArguments  : @16@0:8  imp=0x7ffb083d1a68
    - dispatchThreadsArguments  : @16@0:8  imp=0x7ffb083d1828
    - getCommandType  : Q16@0:8  imp=0x7ffb083d1778
    - getImageBlockSize  : @16@0:8  imp=0x7ffb083d1cff
    - getKernelAttributeStrideAtIndex:  : Q24@0:8Q16  imp=0x7ffb083d1760
    - getKernelBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb083d1d07
    - getKernelBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ffb083d1748
    - getOptimizedStatus  : Q16@0:8  imp=0x7ffb083d1cf7
    - getPipelineStateUniqueIdentifier  : Q16@0:8  imp=0x7ffb083d1bf3
    - getStageInRegion  : {?={?=QQQ}{?=QQQ}}16@0:8  imp=0x7ffb083d17f8
    - getThreadgroupMemoryLengthAtIndex:  : Q24@0:8Q16  imp=0x7ffb083d1c6a
    - hasBarrier  : c16@0:8  imp=0x7ffb083d1c93
    - reset  : v16@0:8  imp=0x7ffb083d1713
    - setBarrier  : v16@0:8  imp=0x7ffb083d15ec
    - setComputePipelineState:  : v24@0:8@16  imp=0x7ffb083d10bc
    - setImageblockWidth:height:  : v32@0:8Q16Q24  imp=0x7ffb083d173a
    - setKernelBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb083d11d9
    - setStageInRegion:  : v64@0:8{?={?=QQQ}{?=QQQ}}16  imp=0x7ffb083d12e7
    - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb083d1228
    - getPipelineState  : @16@0:8  imp=0x7ffb083d1740
    - initWithBuffer:device:atIndex:  : @36@0:8@16@24I32  imp=0x7ffb083d1052

## BronzeMtlIndirectRenderCmd : MTLIOAccelIndirectRenderCommand

- address: 0x7ffb43455938  ro: 0x7ffb4129edc8
- instance size: 56  ivar start: 8  flags: 0x0
  ivar m_members : {BronzeMtlIndirectRenderCmdMembers="icb"@"BronzeMtlBuffer""icbHeader"^{IndirectCommandBufferHeader}"device"@"BronzeMtlDevice""cmdBuf"Q"tblBuf"Q"cmdIndex"I} @ 8 (size 48)
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (65):
    - objectAtIndexedSubscript:  : @24@0:8Q16  imp=0x7ffb083d80e6
    - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb083d76d3
    - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb083d6b39
    - setMeshSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb083d7739
    - clearBarrier  : v16@0:8  imp=0x7ffb083d7793
    - drawArguments  : @16@0:8  imp=0x7ffb083d7bdb
    - drawIndexedArguments  : @16@0:8  imp=0x7ffb083d7cb1
    - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:  : v112@0:8Q16Q24Q32@40Q48@56Q64Q72Q80@88Q96Q104  imp=0x7ffb083d7503
    - drawIndexedPatchesArguments  : @16@0:8  imp=0x7ffb083d7ef4
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ffb083d6e2f
    - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb083d775d
    - drawMeshThreadgroupsArguments  : @16@0:8  imp=0x7ffb083d777b
    - drawMeshThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v80@0:8@16Q24{?=QQQ}32{?=QQQ}56  imp=0x7ffb083d7769
    - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb083d7763
    - drawMeshThreadsArguments  : @16@0:8  imp=0x7ffb083d7781
    - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:  : v96@0:8Q16Q24Q32@40Q48Q56Q64@72Q80Q88  imp=0x7ffb083d71ee
    - drawPatchesArguments  : @16@0:8  imp=0x7ffb083d7df2
    - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ffb083d6c46
    - getCommandType  : Q16@0:8  imp=0x7ffb083d7b64
    - getFragmentBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb083d80b4
    - getFragmentBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ffb083d77c4
    - getMeshBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb083d7775
    - getObjectBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb083d776f
    - getObjectThreadgroupMemoryLengthAtIndex:  : Q24@0:8Q16  imp=0x7ffb083d7787
    - getOptimizedStatus  : Q16@0:8  imp=0x7ffb083d80a0
    - getPipelineStateUniqueIdentifier  : Q16@0:8  imp=0x7ffb083d8021
    - getTessellationFactorArguments  : @16@0:8  imp=0x7ffb083d7827
    - getVertexAttributeStrideAtIndex:  : Q24@0:8Q16  imp=0x7ffb083d77e7
    - getVertexBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb083d80c6
    - getVertexBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ffb083d77a1
    - hasBarrier  : c16@0:8  imp=0x7ffb083d80de
    - reset  : v16@0:8  imp=0x7ffb083d76ac
    - setBarrier  : v16@0:8  imp=0x7ffb083d778d
    - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb083d6bfd
    - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb083d7715
    - setMeshBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb083d771b
    - setMeshBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb083d7721
    - setMeshBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb083d770f
    - setMeshSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb083d7733
    - setMeshSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb083d773f
    - setMeshSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb083d7745
    - setMeshTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb083d7727
    - setMeshTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb083d772d
    - setObjectBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb083d76d9
    - setObjectBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb083d76df
    - setObjectBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb083d76cd
    - setObjectSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb083d76f1
    - setObjectSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb083d76fd
    - setObjectSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb083d7703
    - setObjectSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb083d76f7
    - setObjectTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb083d76e5
    - setObjectTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb083d76eb
    - setObjectThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb083d7709
    - setRenderPipelineState:  : v24@0:8@16  imp=0x7ffb083d6adb
    - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb083d6b82
    - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:tessellationFactorBufferScale:  : v116@0:8Q16Q24Q32@40Q48@56Q64Q72Q80@88Q96Q104f112  imp=0x7ffb083d7362
    - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:tessellationFactorBufferScale:  : v100@0:8Q16Q24Q32@40Q48Q56Q64@72Q80Q88f96  imp=0x7ffb083d7082
    - drawMeshThreadgroups:  : v40@0:8{?=QQQ}16  imp=0x7ffb083d774b
    - drawMeshThreadgroupsWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ffb083d7751
    - drawMeshThreads:  : v40@0:8{?=QQQ}16  imp=0x7ffb083d7757
    - getPipelineState  : @16@0:8  imp=0x7ffb083d7799
    - drawMeshArguments  : ^{?=[3I]}16@0:8  imp=0x7ffb083d80d8
    - getMeshBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ffb083d80ae
    - getObjectBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ffb083d80a8
    - initWithBuffer:device:atIndex:  : @36@0:8@16@24I32  imp=0x7ffb083d6a65

## BronzeMtlParallelRenderCmdEncoder : _MTLParallelRenderCommandEncoder

- address: 0x7ffb43455960  ro: 0x7ffb4129f410
- instance size: 1001  ivar start: 232  flags: 0x0
  ivar m_members : {BronzeParallelRenderCmdEncoderMembersRec="cmdBuffer"@"MTLIOAccelCommandBuffer<MTLCommandBuffer>""cmdBufInfo"^{BronzeCmdBufInfoRec}"statsMgr"^{BronzeMtlStatistics}"currentResources"[4{BronzeResourceBindInfoRec="rsrc"@"MTLIOAccelResource""index"I"usageFlags"I}]"numRenderEncoders"I"internalRenderPassDescriptor"@"MTLRenderPassDescriptor""loadStoreInfo"{?="attachments"[10{?="texture"@"BronzeMtlTexture""resolveTexture"@"BronzeMtlTexture""layer"S"level"C"loadAction"C"resolveLayer"S"resolveLevel"C"storeAction"Q"storeActionOptions"Q"depthResolveFilter"Q"stencilResolveFilter"Q}]"packedColorClearValues"[8[2I]]"colorsValid"C"colorsFastCleared"C"colorsNeedingExpand"C"nonTcClearColor"C"depthClearValue"f"depthValid"C"depthFastCleared"C"depthNeedsExpand"C"stencilClearValue"C"stencilValid"C"stencilFastCleared"C"stencilNeedsExpand"C"rtLength"I}"apiLayerData"^v"storeActionsNeeded"b1"reserved"b31} @ 232 (size 768)
  ivar separateCommits : c @ 1000 (size 1)
  property separateCommits : Tc,VseparateCommits
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (12):
    - separateCommits  : c16@0:8  imp=0x7ffb083d88fb
    - endEncoding  : v16@0:8  imp=0x7ffb083d858a
    - endEncodingAndRetrieveProgramAddressTable  : @16@0:8  imp=0x7ffb083d88e6
    - renderCommandEncoder  : @16@0:8  imp=0x7ffb083d820f
    - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb083d8846
    - setColorStoreActionOptions:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb083d88a3
    - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ffb083d8879
    - setDepthStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb083d88bc
    - setSeparateCommits:  : v20@0:8c16  imp=0x7ffb083d890c
    - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ffb083d888e
    - setStencilStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb083d88d1
    - initWithCommandBuffer:renderPassDescriptor:  : @32@0:8@16@24  imp=0x7ffb083d8290

## BronzeMtlRenderCmdEncoder : MTLIOAccelRenderCommandEncoder

- address: 0x7ffb43455500  ro: 0x7ffb4129bc18
- instance size: 16032  ivar start: 128  flags: 0x0
  ivar m_members : {BronzeRenderCmdEncoderMembersRec="cmdBuffer"@"BronzeMtlCmdBuffer""cmdBufInfo"^{BronzeCmdBufInfoRec}"rsrcMgr"^{BronzeRsrcMgrRec}"knownExpandedVec"^{AMDBitVectorRec}"renderedToVec"^{AMDBitVectorRec}"deferredPrepare"{BronzeTextureBitMapRec=""(?="bits"[8I]""{?="vertexBits"[4I]"fragmentBits"[4I]}""{?="vertexAll"T"fragmentAll"T})}"pipelineTextures"{BronzeTextureBitMapRec=""(?="bits"[8I]""{?="vertexBits"[4I]"fragmentBits"[4I]}""{?="vertexAll"T"fragmentAll"T})}"apiLayerData"^v"renderedToVecSize"b16"umm"b48"hSurfSyncMgr"^{BronzeSurfSyncMgrRec}"vpScissorRects"[16{BronzeScissorRectRec="left"I"right"I"top"I"bottom"I}]"viewportCount"I"apiScissorRects"[16{BronzeScissorRectRec="left"I"right"I"top"I"bottom"I}]"scissorRectCount"I"constState"^{BronzeRsrcMgrConstStateRec}"statsMgr"^{BronzeMtlStatistics}"pSPMTracer"^{BronzeMtlSpmTracer}"pSpotTracer"^{BronzeMtlSpotTracer}"drawSeqRegs"{?="VGT_PRIMITIVE_TYPE"(VGT_PRIMITIVE_TYPE="bitfields"{?="PRIM_TYPE"b6""b26}"bits"{?="PRIM_TYPE"b6""b26}"u32All"I"i32All"i"f32All"f)""(?="VGT_DMA_INDEX_TYPE"(VGT_DMA_INDEX_TYPE__SI__CI="bitfields"{?="INDEX_TYPE"b2"SWAP_MODE"b2"BUF_TYPE__CI"b2"RDREQ_POLICY__CI"b2"ATC__CI"b1"NOT_EOP__CI"b1"REQ_PATH__CI"b1""b21}"bits"{?="INDEX_TYPE"b2"SWAP_MODE"b2"BUF_TYPE__CI"b2"RDREQ_POLICY__CI"b2"ATC__CI"b1"NOT_EOP__CI"b1"REQ_PATH__CI"b1""b21}"u32All"I"i32All"i"f32All"f)"VGT_DMA_INDEX_TYPE_VI"(VGT_DMA_INDEX_TYPE__VI="bitfields"{?="INDEX_TYPE"b2"SWAP_MODE"b2"BUF_TYPE"b2"RDREQ_POLICY"b1""b2"NOT_EOP"b1"REQ_PATH"b1"MTYPE"b2""b19}"bits"{?="INDEX_TYPE"b2"SWAP_MODE"b2"BUF_TYPE"b2"RDREQ_POLICY"b1""b2"NOT_EOP"b1"REQ_PATH"b1"MTYPE"b2""b19}"u32All"I"i32All"i"f32All"f)"VGT_INDEX_TYPE"(VGT_INDEX_TYPE="bitfields"{?="INDEX_TYPE"b2""b30}"bits"{?="INDEX_TYPE"b2""b30}"u32All"I"i32All"i"f32All"f))"VGT_NUM_INSTANCES"(VGT_NUM_INSTANCES="bitfields"{?="NUM_INSTANCES"b32}"bits"{?="NUM_INSTANCES"b32}"u32All"I"i32All"i"f32All"f)""(?="VGT_DMA_SIZE"(VGT_DMA_SIZE="bitfields"{?="NUM_INDICES"b32}"bits"{?="NUM_INDICES"b32}"u32All"I"i32All"i"f32All"f)"VGT_NUM_INDICES"(VGT_NUM_INDICES="bitfields"{?="NUM_INDICES"b32}"bits"{?="NUM_INDICES"b32}"u32All"I"i32All"i"f32All"f))"VGT_DRAW_INITIATOR"(VGT_DRAW_INITIATOR="bitfields"{?="SOURCE_SELECT"b2"MAJOR_MODE"b2"SPRITE_EN_R6XX"b1"NOT_EOP"b1"USE_OPAQUE"b1""b25}"bits"{?="SOURCE_SELECT"b2"MAJOR_MODE"b2"SPRITE_EN_R6XX"b1"NOT_EOP"b1"USE_OPAQUE"b1""b25}"u32All"I"i32All"i"f32All"f)}"renderEncoderHwCfgRegs"{BronzeRenderEncoderHwCfgRegsRec="VGT_TF_RING_SIZE"(VGT_TF_RING_SIZE="bitfields"{?="SIZE"b16""b16}"bits"{?="SIZE"b16""b16}"u32All"I"i32All"i"f32All"f)"VGT_TF_MEMORY_BASE"(VGT_TF_MEMORY_BASE="bitfields"{?="BASE"b32}"bits"{?="BASE"b32}"u32All"I"i32All"i"f32All"f)"VGT_HS_OFFCHIP_PARAM"(VGT_HS_OFFCHIP_PARAM="bitfields"{?="OFFCHIP_BUFFERING"b9"OFFCHIP_GRANULARITY__CI__VI"b2""b21}"bits"{?="OFFCHIP_BUFFERING"b9"OFFCHIP_GRANULARITY__CI__VI"b2""b21}"u32All"I"i32All"i"f32All"f)}"renderPipelineHwShRegs"{BronzeRenderPipelineHwShRegsRec="SPI_SHADER_PGM_RSRC3_PS"(SPI_SHADER_PGM_RSRC3_PS__CI__VI="bitfields"{?="CU_EN"b16"WAVE_LIMIT"b6"LOCK_LOW_THRESHOLD"b4""b6}"bits"{?="CU_EN"b16"WAVE_LIMIT"b6"LOCK_LOW_THRESHOLD"b4""b6}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_LO_PS"(SPI_SHADER_PGM_LO_PS="bitfields"{?="MEM_BASE"b32}"bits"{?="MEM_BASE"b32}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_HI_PS"(SPI_SHADER_PGM_HI_PS="bitfields"{?="MEM_BASE"b8""b24}"bits"{?="MEM_BASE"b8""b24}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC1_PS"(SPI_SHADER_PGM_RSRC1_PS="bitfields"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"CU_GROUP_DISABLE"b1"CACHE_CTL__CI__VI"b3"CDBG_USER__CI__VI"b1""b3}"bits"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"CU_GROUP_DISABLE"b1"CACHE_CTL__CI__VI"b3"CDBG_USER__CI__VI"b1""b3}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC2_PS"(SPI_SHADER_PGM_RSRC2_PS="bitfields"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"WAVE_CNT_EN"b1"EXTRA_LDS_SIZE"b8"EXCP_EN"b9""b7}"bits"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"WAVE_CNT_EN"b1"EXTRA_LDS_SIZE"b8"EXCP_EN"b9""b7}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC3_VS"(SPI_SHADER_PGM_RSRC3_VS__CI__VI="bitfields"{?="CU_EN"b16"WAVE_LIMIT"b6"LOCK_LOW_THRESHOLD"b4""b6}"bits"{?="CU_EN"b16"WAVE_LIMIT"b6"LOCK_LOW_THRESHOLD"b4""b6}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_LATE_ALLOC_VS"(SPI_SHADER_LATE_ALLOC_VS__CI__VI="bitfields"{?="LIMIT"b6""b26}"bits"{?="LIMIT"b6""b26}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_LO_VS"(SPI_SHADER_PGM_LO_VS="bitfields"{?="MEM_BASE"b32}"bits"{?="MEM_BASE"b32}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_HI_VS"(SPI_SHADER_PGM_HI_VS="bitfields"{?="MEM_BASE"b8""b24}"bits"{?="MEM_BASE"b8""b24}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC1_VS"(SPI_SHADER_PGM_RSRC1_VS="bitfields"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"VGPR_COMP_CNT"b2"CU_GROUP_ENABLE"b1"CACHE_CTL__CI__VI"b3"CDBG_USER__CI__VI"b1""b1}"bits"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"VGPR_COMP_CNT"b2"CU_GROUP_ENABLE"b1"CACHE_CTL__CI__VI"b3"CDBG_USER__CI__VI"b1""b1}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC2_VS"(SPI_SHADER_PGM_RSRC2_VS="bitfields"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"OC_LDS_EN"b1"SO_BASE0_EN"b1"SO_BASE1_EN"b1"SO_BASE2_EN"b1"SO_BASE3_EN"b1"SO_EN"b1"EXCP_EN"b9""b2"DISPATCH_DRAW_EN__VI"b1""b7}"bits"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"OC_LDS_EN"b1"SO_BASE0_EN"b1"SO_BASE1_EN"b1"SO_BASE2_EN"b1"SO_BASE3_EN"b1"SO_EN"b1"EXCP_EN"b9""b2"DISPATCH_DRAW_EN__VI"b1""b7}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC3_HS"(SPI_SHADER_PGM_RSRC3_HS__CI__VI="bitfields"{?="WAVE_LIMIT"b6"LOCK_LOW_THRESHOLD"b4"GROUP_FIFO_DEPTH__VI"b6""b16}"bits"{?="WAVE_LIMIT"b6"LOCK_LOW_THRESHOLD"b4"GROUP_FIFO_DEPTH__VI"b6""b16}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_LO_HS"(SPI_SHADER_PGM_LO_HS="bitfields"{?="MEM_BASE"b32}"bits"{?="MEM_BASE"b32}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_HI_HS"(SPI_SHADER_PGM_HI_HS="bitfields"{?="MEM_BASE"b8""b24}"bits"{?="MEM_BASE"b8""b24}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC1_HS"(SPI_SHADER_PGM_RSRC1_HS="bitfields"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"CACHE_CTL__CI__VI"b3"CDBG_USER__CI__VI"b1""b4}"bits"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"CACHE_CTL__CI__VI"b3"CDBG_USER__CI__VI"b1""b4}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC2_HS"(SPI_SHADER_PGM_RSRC2_HS="bitfields"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"OC_LDS_EN"b1"TG_SIZE_EN"b1"EXCP_EN"b9""b14}"bits"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"OC_LDS_EN"b1"TG_SIZE_EN"b1"EXCP_EN"b9""b14}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC3_LS"(SPI_SHADER_PGM_RSRC3_LS__CI__VI="bitfields"{?="CU_EN"b16"WAVE_LIMIT"b6"LOCK_LOW_THRESHOLD"b4"GROUP_FIFO_DEPTH__VI"b6}"bits"{?="CU_EN"b16"WAVE_LIMIT"b6"LOCK_LOW_THRESHOLD"b4"GROUP_FIFO_DEPTH__VI"b6}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_LO_LS"(SPI_SHADER_PGM_LO_LS="bitfields"{?="MEM_BASE"b32}"bits"{?="MEM_BASE"b32}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_HI_LS"(SPI_SHADER_PGM_HI_LS="bitfields"{?="MEM_BASE"b8""b24}"bits"{?="MEM_BASE"b8""b24}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC1_LS"(SPI_SHADER_PGM_RSRC1_LS="bitfields"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"VGPR_COMP_CNT"b2"CACHE_CTL__CI__VI"b3"CDBG_USER__CI__VI"b1""b2}"bits"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"VGPR_COMP_CNT"b2"CACHE_CTL__CI__VI"b3"CDBG_USER__CI__VI"b1""b2}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC2_LS"(SPI_SHADER_PGM_RSRC2_LS="bitfields"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"LDS_SIZE"b9"EXCP_EN"b9""b7}"bits"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"LDS_SIZE"b9"EXCP_EN"b9""b7}"u32All"I"i32All"i"f32All"f)}"renderEncoderHwCtxRegs"{BronzeRenderEncoderHwCtxRegsRec="CB_BLEND_RED"(CB_BLEND_RED="bitfields"{?="BLEND_RED"b32}"bits"{?="BLEND_RED"b32}"u32All"I"i32All"i"f32All"f)"CB_BLEND_GREEN"(CB_BLEND_GREEN="bitfields"{?="BLEND_GREEN"b32}"bits"{?="BLEND_GREEN"b32}"u32All"I"i32All"i"f32All"f)"CB_BLEND_BLUE"(CB_BLEND_BLUE="bitfields"{?="BLEND_BLUE"b32}"bits"{?="BLEND_BLUE"b32}"u32All"I"i32All"i"f32All"f)"CB_BLEND_ALPHA"(CB_BLEND_ALPHA="bitfields"{?="BLEND_ALPHA"b32}"bits"{?="BLEND_ALPHA"b32}"u32All"I"i32All"i"f32All"f)"DB_COUNT_CONTROL"(DB_COUNT_CONTROL="bitfields"{?="ZPASS_INCREMENT_DISABLE"b1"PERFECT_ZPASS_COUNTS"b1""b2"SAMPLE_RATE"b3""b1"ZPASS_ENABLE__CI__VI"b4"ZFAIL_ENABLE__CI__VI"b4"SFAIL_ENABLE__CI__VI"b4"DBFAIL_ENABLE__CI__VI"b4"SLICE_EVEN_ENABLE__CI__VI"b4"SLICE_ODD_ENABLE__CI__VI"b4}"bits"{?="ZPASS_INCREMENT_DISABLE"b1"PERFECT_ZPASS_COUNTS"b1""b2"SAMPLE_RATE"b3""b1"ZPASS_ENABLE__CI__VI"b4"ZFAIL_ENABLE__CI__VI"b4"SFAIL_ENABLE__CI__VI"b4"DBFAIL_ENABLE__CI__VI"b4"SLICE_EVEN_ENABLE__CI__VI"b4"SLICE_ODD_ENABLE__CI__VI"b4}"u32All"I"i32All"i"f32All"f)"DB_DEPTH_BOUNDS_MIN"(DB_DEPTH_BOUNDS_MIN="bitfields"{?="MIN"b32}"bits"{?="MIN"b32}"u32All"I"i32All"i"f32All"f)"DB_DEPTH_BOUNDS_MAX"(DB_DEPTH_BOUNDS_MAX="bitfields"{?="MAX"b32}"bits"{?="MAX"b32}"u32All"I"i32All"i"f32All"f)"DB_STENCIL_CONTROL"(DB_STENCIL_CONTROL="bitfields"{?="STENCILFAIL"b4"STENCILZPASS"b4"STENCILZFAIL"b4"STENCILFAIL_BF"b4"STENCILZPASS_BF"b4"STENCILZFAIL_BF"b4""b8}"bits"{?="STENCILFAIL"b4"STENCILZPASS"b4"STENCILZFAIL"b4"STENCILFAIL_BF"b4"STENCILZPASS_BF"b4"STENCILZFAIL_BF"b4""b8}"u32All"I"i32All"i"f32All"f)"DB_STENCILREFMASK"(DB_STENCILREFMASK="bitfields"{?="STENCILTESTVAL"b8"STENCILMASK"b8"STENCILWRITEMASK"b8"STENCILOPVAL"b8}"bits"{?="STENCILTESTVAL"b8"STENCILMASK"b8"STENCILWRITEMASK"b8"STENCILOPVAL"b8}"u32All"I"i32All"i"f32All"f)"DB_STENCILREFMASK_BF"(DB_STENCILREFMASK_BF="bitfields"{?="STENCILTESTVAL_BF"b8"STENCILMASK_BF"b8"STENCILWRITEMASK_BF"b8"STENCILOPVAL_BF"b8}"bits"{?="STENCILTESTVAL_BF"b8"STENCILMASK_BF"b8"STENCILWRITEMASK_BF"b8"STENCILOPVAL_BF"b8}"u32All"I"i32All"i"f32All"f)"DB_DEPTH_CONTROL"(DB_DEPTH_CONTROL="bitfields"{?="STENCIL_ENABLE"b1"Z_ENABLE"b1"Z_WRITE_ENABLE"b1"DEPTH_BOUNDS_ENABLE"b1"ZFUNC"b3"BACKFACE_ENABLE"b1"STENCILFUNC"b3""b9"STENCILFUNC_BF"b3""b7"ENABLE_COLOR_WRITES_ON_DEPTH_FAIL"b1"DISABLE_COLOR_WRITES_ON_DEPTH_PASS"b1}"bits"{?="STENCIL_ENABLE"b1"Z_ENABLE"b1"Z_WRITE_ENABLE"b1"DEPTH_BOUNDS_ENABLE"b1"ZFUNC"b3"BACKFACE_ENABLE"b1"STENCILFUNC"b3""b9"STENCILFUNC_BF"b3""b7"ENABLE_COLOR_WRITES_ON_DEPTH_FAIL"b1"DISABLE_COLOR_WRITES_ON_DEPTH_PASS"b1}"u32All"I"i32All"i"f32All"f)"DB_SRESULTS_COMPARE_STATE0"(DB_SRESULTS_COMPARE_STATE0="bitfields"{?="COMPAREFUNC0"b3""b1"COMPAREVALUE0"b8"COMPAREMASK0"b8""b4"ENABLE0"b1""b7}"bits"{?="COMPAREFUNC0"b3""b1"COMPAREVALUE0"b8"COMPAREMASK0"b8""b4"ENABLE0"b1""b7}"u32All"I"i32All"i"f32All"f)"DB_SRESULTS_COMPARE_STATE1"(DB_SRESULTS_COMPARE_STATE1="bitfields"{?="COMPAREFUNC1"b3""b1"COMPAREVALUE1"b8"COMPAREMASK1"b8""b4"ENABLE1"b1""b7}"bits"{?="COMPAREFUNC1"b3""b1"COMPAREVALUE1"b8"COMPAREMASK1"b8""b4"ENABLE1"b1""b7}"u32All"I"i32All"i"f32All"f)"IA_MULTI_VGT_PARAM"(IA_MULTI_VGT_PARAM="bitfields"{?="PRIMGROUP_SIZE"b16"PARTIAL_VS_WAVE_ON"b1"SWITCH_ON_EOP"b1"PARTIAL_ES_WAVE_ON"b1"SWITCH_ON_EOI"b1"WD_SWITCH_ON_EOP__CI__VI"b1""b7"MAX_PRIMGRP_IN_WAVE__VI"b4}"bits"{?="PRIMGROUP_SIZE"b16"PARTIAL_VS_WAVE_ON"b1"SWITCH_ON_EOP"b1"PARTIAL_ES_WAVE_ON"b1"SWITCH_ON_EOI"b1"WD_SWITCH_ON_EOP__CI__VI"b1""b7"MAX_PRIMGRP_IN_WAVE__VI"b4}"u32All"I"i32All"i"f32All"f)"PA_SC_SCREEN_SCISSOR_BR"(PA_SC_SCREEN_SCISSOR_BR="bitfields"{?="BR_X"b16"BR_Y"b16}"bits"{?="BR_X"b16"BR_Y"b16}"u32All"I"i32All"i"f32All"f)"PA_SC_WINDOW_SCISSOR_TL"(PA_SC_WINDOW_SCISSOR_TL="bitfields"{?="TL_X"b15""b1"TL_Y"b15"WINDOW_OFFSET_DISABLE"b1}"bits"{?="TL_X"b15""b1"TL_Y"b15"WINDOW_OFFSET_DISABLE"b1}"u32All"I"i32All"i"f32All"f)"PA_SC_WINDOW_SCISSOR_BR"(PA_SC_WINDOW_SCISSOR_BR="bitfields"{?="BR_X"b15""b1"BR_Y"b15""b1}"bits"{?="BR_X"b15""b1"BR_Y"b15""b1}"u32All"I"i32All"i"f32All"f)"PA_SC_GENERIC_SCISSOR_TL"(PA_SC_GENERIC_SCISSOR_TL="bitfields"{?="TL_X"b15""b1"TL_Y"b15"WINDOW_OFFSET_DISABLE"b1}"bits"{?="TL_X"b15""b1"TL_Y"b15"WINDOW_OFFSET_DISABLE"b1}"u32All"I"i32All"i"f32All"f)"PA_SC_GENERIC_SCISSOR_BR"(PA_SC_GENERIC_SCISSOR_BR="bitfields"{?="BR_X"b15""b1"BR_Y"b15""b1}"bits"{?="BR_X"b15""b1"BR_Y"b15""b1}"u32All"I"i32All"i"f32All"f)"PaVPortScissorRegs"[16(SI_PaVPortScissorRegsRec=""{?="PA_SC_VPORT_SCISSOR_TL"(PA_SC_VPORT_SCISSOR_0_TL="bitfields"{?="TL_X"b15""b1"TL_Y"b15"WINDOW_OFFSET_DISABLE"b1}"bits"{?="TL_X"b15""b1"TL_Y"b15"WINDOW_OFFSET_DISABLE"b1}"u32All"I"i32All"i"f32All"f)"PA_SC_VPORT_SCISSOR_BR"(PA_SC_VPORT_SCISSOR_0_BR="bitfields"{?="BR_X"b15""b1"BR_Y"b15""b1}"bits"{?="BR_X"b15""b1"BR_Y"b15""b1}"u32All"I"i32All"i"f32All"f)}"u32All"[2I])]"PaVPortZMinMaxRegs"[16(SI_PaVPortZMinMaxRegsRec=""{?="PA_SC_VPORT_ZMIN"(PA_SC_VPORT_ZMIN_0="bitfields"{?="VPORT_ZMIN"b32}"bits"{?="VPORT_ZMIN"b32}"u32All"I"i32All"i"f32All"f)"PA_SC_VPORT_ZMAX"(PA_SC_VPORT_ZMAX_0="bitfields"{?="VPORT_ZMAX"b32}"bits"{?="VPORT_ZMAX"b32}"u32All"I"i32All"i"f32All"f)}"u32All"[2I])]"PaVPortScaleOffsetRegs"[16(SI_PaVPortScaleOffsetRegsVPortScaleOffsetRegsRec=""{?="PA_CL_VPORT_XSCALE"(PA_CL_VPORT_XSCALE="bitfields"{?="VPORT_XSCALE"b32}"bits"{?="VPORT_XSCALE"b32}"u32All"I"i32All"i"f32All"f)"PA_CL_VPORT_XOFFSET"(PA_CL_VPORT_XOFFSET="bitfields"{?="VPORT_XOFFSET"b32}"bits"{?="VPORT_XOFFSET"b32}"u32All"I"i32All"i"f32All"f)"PA_CL_VPORT_YSCALE"(PA_CL_VPORT_YSCALE="bitfields"{?="VPORT_YSCALE"b32}"bits"{?="VPORT_YSCALE"b32}"u32All"I"i32All"i"f32All"f)"PA_CL_VPORT_YOFFSET"(PA_CL_VPORT_YOFFSET="bitfields"{?="VPORT_YOFFSET"b32}"bits"{?="VPORT_YOFFSET"b32}"u32All"I"i32All"i"f32All"f)"PA_CL_VPORT_ZSCALE"(PA_CL_VPORT_ZSCALE="bitfields"{?="VPORT_ZSCALE"b32}"bits"{?="VPORT_ZSCALE"b32}"u32All"I"i32All"i"f32All"f)"PA_CL_VPORT_ZOFFSET"(PA_CL_VPORT_ZOFFSET="bitfields"{?="VPORT_ZOFFSET"b32}"bits"{?="VPORT_ZOFFSET"b32}"u32All"I"i32All"i"f32All"f)}"u32All"[6I])]"PA_CL_CLIP_CNTL"(PA_CL_CLIP_CNTL="bitfields"{?="UCP_ENA_0"b1"UCP_ENA_1"b1"UCP_ENA_2"b1"UCP_ENA_3"b1"UCP_ENA_4"b1"UCP_ENA_5"b1""b7"PS_UCP_Y_SCALE_NEG"b1"PS_UCP_MODE"b2"CLIP_DISABLE"b1"UCP_CULL_ONLY_ENA"b1"BOUNDARY_EDGE_FLAG_ENA"b1"DX_CLIP_SPACE_DEF"b1"DIS_CLIP_ERR_DETECT"b1"VTX_KILL_OR"b1"DX_RASTERIZATION_KILL"b1""b1"DX_LINEAR_ATTR_CLIP_ENA"b1"VTE_VPORT_PROVOKE_DISABLE"b1"ZCLIP_NEAR_DISABLE"b1"ZCLIP_FAR_DISABLE"b1""b4}"bits"{?="UCP_ENA_0"b1"UCP_ENA_1"b1"UCP_ENA_2"b1"UCP_ENA_3"b1"UCP_ENA_4"b1"UCP_ENA_5"b1""b7"PS_UCP_Y_SCALE_NEG"b1"PS_UCP_MODE"b2"CLIP_DISABLE"b1"UCP_CULL_ONLY_ENA"b1"BOUNDARY_EDGE_FLAG_ENA"b1"DX_CLIP_SPACE_DEF"b1"DIS_CLIP_ERR_DETECT"b1"VTX_KILL_OR"b1"DX_RASTERIZATION_KILL"b1""b1"DX_LINEAR_ATTR_CLIP_ENA"b1"VTE_VPORT_PROVOKE_DISABLE"b1"ZCLIP_NEAR_DISABLE"b1"ZCLIP_FAR_DISABLE"b1""b4}"u32All"I"i32All"i"f32All"f)"PA_SU_SC_MODE_CNTL"(PA_SU_SC_MODE_CNTL="bitfields"{?="CULL_FRONT"b1"CULL_BACK"b1"FACE"b1"POLY_MODE"b2"POLYMODE_FRONT_PTYPE"b3"POLYMODE_BACK_PTYPE"b3"POLY_OFFSET_FRONT_ENABLE"b1"POLY_OFFSET_BACK_ENABLE"b1"POLY_OFFSET_PARA_ENABLE"b1""b2"VTX_WINDOW_OFFSET_ENABLE"b1""b2"PROVOKING_VTX_LAST"b1"PERSP_CORR_DIS"b1"MULTI_PRIM_IB_ENA"b1""b10}"bits"{?="CULL_FRONT"b1"CULL_BACK"b1"FACE"b1"POLY_MODE"b2"POLYMODE_FRONT_PTYPE"b3"POLYMODE_BACK_PTYPE"b3"POLY_OFFSET_FRONT_ENABLE"b1"POLY_OFFSET_BACK_ENABLE"b1"POLY_OFFSET_PARA_ENABLE"b1""b2"VTX_WINDOW_OFFSET_ENABLE"b1""b2"PROVOKING_VTX_LAST"b1"PERSP_CORR_DIS"b1"MULTI_PRIM_IB_ENA"b1""b10}"u32All"I"i32All"i"f32All"f)"PA_SU_LINE_CNTL"(PA_SU_LINE_CNTL="bitfields"{?="WIDTH"b16""b16}"bits"{?="WIDTH"b16""b16}"u32All"I"i32All"i"f32All"f)"PA_SU_POINT_SIZE"(PA_SU_POINT_SIZE="bitfields"{?="HEIGHT"b16"WIDTH"b16}"bits"{?="HEIGHT"b16"WIDTH"b16}"u32All"I"i32All"i"f32All"f)"PA_SC_MODE_CNTL_0"(PA_SC_MODE_CNTL_0="bitfields"{?="MSAA_ENABLE"b1"VPORT_SCISSOR_ENABLE"b1"LINE_STIPPLE_ENABLE"b1"SEND_UNLIT_STILES_TO_PKR"b1""b28}"bits"{?="MSAA_ENABLE"b1"VPORT_SCISSOR_ENABLE"b1"LINE_STIPPLE_ENABLE"b1"SEND_UNLIT_STILES_TO_PKR"b1""b28}"u32All"I"i32All"i"f32All"f)"PA_SC_MODE_CNTL_1"(PA_SC_MODE_CNTL_1="bitfields"{?="WALK_SIZE"b1"WALK_ALIGNMENT"b1"WALK_ALIGN8_PRIM_FITS_ST"b1"WALK_FENCE_ENABLE"b1"WALK_FENCE_SIZE"b3"SUPERTILE_WALK_ORDER_ENABLE"b1"TILE_WALK_ORDER_ENABLE"b1"TILE_COVER_DISABLE"b1"TILE_COVER_NO_SCISSOR"b1"ZMM_LINE_EXTENT"b1"ZMM_LINE_OFFSET"b1"ZMM_RECT_EXTENT"b1"KILL_PIX_POST_HI_Z"b1"KILL_PIX_POST_DETAIL_MASK"b1"PS_ITER_SAMPLE"b1"MULTI_SHADER_ENGINE_PRIM_DISCARD_ENABLE"b1"MULTI_GPU_SUPERTILE_ENABLE"b1"GPU_ID_OVERRIDE_ENABLE"b1"GPU_ID_OVERRIDE"b4"MULTI_GPU_PRIM_DISCARD_ENABLE"b1"FORCE_EOV_CNTDWN_ENABLE"b1"FORCE_EOV_REZ_ENABLE"b1"OUT_OF_ORDER_PRIMITIVE_ENABLE"b1"OUT_OF_ORDER_WATER_MARK"b3""b1}"bits"{?="WALK_SIZE"b1"WALK_ALIGNMENT"b1"WALK_ALIGN8_PRIM_FITS_ST"b1"WALK_FENCE_ENABLE"b1"WALK_FENCE_SIZE"b3"SUPERTILE_WALK_ORDER_ENABLE"b1"TILE_WALK_ORDER_ENABLE"b1"TILE_COVER_DISABLE"b1"TILE_COVER_NO_SCISSOR"b1"ZMM_LINE_EXTENT"b1"ZMM_LINE_OFFSET"b1"ZMM_RECT_EXTENT"b1"KILL_PIX_POST_HI_Z"b1"KILL_PIX_POST_DETAIL_MASK"b1"PS_ITER_SAMPLE"b1"MULTI_SHADER_ENGINE_PRIM_DISCARD_ENABLE"b1"MULTI_GPU_SUPERTILE_ENABLE"b1"GPU_ID_OVERRIDE_ENABLE"b1"GPU_ID_OVERRIDE"b4"MULTI_GPU_PRIM_DISCARD_ENABLE"b1"FORCE_EOV_CNTDWN_ENABLE"b1"FORCE_EOV_REZ_ENABLE"b1"OUT_OF_ORDER_PRIMITIVE_ENABLE"b1"OUT_OF_ORDER_WATER_MARK"b3""b1}"u32All"I"i32All"i"f32All"f)"PA_SU_POLY_OFFSET_DB_FMT_CNTL"(PA_SU_POLY_OFFSET_DB_FMT_CNTL="bitfields"{?="POLY_OFFSET_NEG_NUM_DB_BITS"b8"POLY_OFFSET_DB_IS_FLOAT_FMT"b1""b23}"bits"{?="POLY_OFFSET_NEG_NUM_DB_BITS"b8"POLY_OFFSET_DB_IS_FLOAT_FMT"b1""b23}"u32All"I"i32All"i"f32All"f)"PA_SU_POLY_OFFSET_CLAMP"(PA_SU_POLY_OFFSET_CLAMP="bitfields"{?="CLAMP"b32}"bits"{?="CLAMP"b32}"u32All"I"i32All"i"f32All"f)"PA_SU_POLY_OFFSET_FRONT_SCALE"(PA_SU_POLY_OFFSET_FRONT_SCALE="bitfields"{?="SCALE"b32}"bits"{?="SCALE"b32}"u32All"I"i32All"i"f32All"f)"PA_SU_POLY_OFFSET_FRONT_OFFSET"(PA_SU_POLY_OFFSET_FRONT_OFFSET="bitfields"{?="OFFSET"b32}"bits"{?="OFFSET"b32}"u32All"I"i32All"i"f32All"f)"PA_SU_POLY_OFFSET_BACK_SCALE"(PA_SU_POLY_OFFSET_BACK_SCALE="bitfields"{?="SCALE"b32}"bits"{?="SCALE"b32}"u32All"I"i32All"i"f32All"f)"PA_SU_POLY_OFFSET_BACK_OFFSET"(PA_SU_POLY_OFFSET_BACK_OFFSET="bitfields"{?="OFFSET"b32}"bits"{?="OFFSET"b32}"u32All"I"i32All"i"f32All"f)"PA_CL_GB_VERT_CLIP_ADJ"(PA_CL_GB_VERT_CLIP_ADJ="bitfields"{?="DATA_REGISTER"b32}"bits"{?="DATA_REGISTER"b32}"u32All"I"i32All"i"f32All"f)"PA_CL_GB_VERT_DISC_ADJ"(PA_CL_GB_VERT_DISC_ADJ="bitfields"{?="DATA_REGISTER"b32}"bits"{?="DATA_REGISTER"b32}"u32All"I"i32All"i"f32All"f)"PA_CL_GB_HORZ_CLIP_ADJ"(PA_CL_GB_HORZ_CLIP_ADJ="bitfields"{?="DATA_REGISTER"b32}"bits"{?="DATA_REGISTER"b32}"u32All"I"i32All"i"f32All"f)"PA_CL_GB_HORZ_DISC_ADJ"(PA_CL_GB_HORZ_DISC_ADJ="bitfields"{?="DATA_REGISTER"b32}"bits"{?="DATA_REGISTER"b32}"u32All"I"i32All"i"f32All"f)"PA_SC_AA_SAMPLE_LOCS_PIXEL_X0Y0"[4(PA_SC_AA_SAMPLE_LOCS_PIXEL_X0Y0_0="bitfields"{?="S0_X"b4"S0_Y"b4"S1_X"b4"S1_Y"b4"S2_X"b4"S2_Y"b4"S3_X"b4"S3_Y"b4}"bits"{?="S0_X"b4"S0_Y"b4"S1_X"b4"S1_Y"b4"S2_X"b4"S2_Y"b4"S3_X"b4"S3_Y"b4}"u32All"I"i32All"i"f32All"f)]"PA_SC_AA_SAMPLE_LOCS_PIXEL_X1Y0"[4(PA_SC_AA_SAMPLE_LOCS_PIXEL_X1Y0_0="bitfields"{?="S0_X"b4"S0_Y"b4"S1_X"b4"S1_Y"b4"S2_X"b4"S2_Y"b4"S3_X"b4"S3_Y"b4}"bits"{?="S0_X"b4"S0_Y"b4"S1_X"b4"S1_Y"b4"S2_X"b4"S2_Y"b4"S3_X"b4"S3_Y"b4}"u32All"I"i32All"i"f32All"f)]"PA_SC_AA_SAMPLE_LOCS_PIXEL_X0Y1"[4(PA_SC_AA_SAMPLE_LOCS_PIXEL_X0Y1_0="bitfields"{?="S0_X"b4"S0_Y"b4"S1_X"b4"S1_Y"b4"S2_X"b4"S2_Y"b4"S3_X"b4"S3_Y"b4}"bits"{?="S0_X"b4"S0_Y"b4"S1_X"b4"S1_Y"b4"S2_X"b4"S2_Y"b4"S3_X"b4"S3_Y"b4}"u32All"I"i32All"i"f32All"f)]"PA_SC_AA_SAMPLE_LOCS_PIXEL_X1Y1"[4(PA_SC_AA_SAMPLE_LOCS_PIXEL_X1Y1_0="bitfields"{?="S0_X"b4"S0_Y"b4"S1_X"b4"S1_Y"b4"S2_X"b4"S2_Y"b4"S3_X"b4"S3_Y"b4}"bits"{?="S0_X"b4"S0_Y"b4"S1_X"b4"S1_Y"b4"S2_X"b4"S2_Y"b4"S3_X"b4"S3_Y"b4}"u32All"I"i32All"i"f32All"f)]"VGT_MULTI_PRIM_IB_RESET_INDX"(VGT_MULTI_PRIM_IB_RESET_INDX="bitfields"{?="RESET_INDX"b32}"bits"{?="RESET_INDX"b32}"u32All"I"i32All"i"f32All"f)"VGT_MULTI_PRIM_IB_RESET_EN"(VGT_MULTI_PRIM_IB_RESET_EN="bitfields"{?="RESET_EN"b1""b31}"bits"{?="RESET_EN"b1""b31}"u32All"I"i32All"i"f32All"f)"hwCBRegs"[8(SI_HwCBRegsRec=""{?="CB_COLOR_BASE"(CB_COLOR0_BASE="bitfields"{?="BASE_256B"b32}"bits"{?="BASE_256B"b32}"u32All"I"i32All"i"f32All"f)"CB_COLOR_PITCH"(CB_COLOR0_PITCH="bitfields"{?="TILE_MAX"b11""b9"FMASK_TILE_MAX__CI__VI"b11""b1}"bits"{?="TILE_MAX"b11""b9"FMASK_TILE_MAX__CI__VI"b11""b1}"u32All"I"i32All"i"f32All"f)"CB_COLOR_SLICE"(CB_COLOR0_SLICE="bitfields"{?="TILE_MAX"b22""b10}"bits"{?="TILE_MAX"b22""b10}"u32All"I"i32All"i"f32All"f)"CB_COLOR_VIEW"(CB_COLOR0_VIEW="bitfields"{?="SLICE_START"b11""b2"SLICE_MAX"b11""b8}"bits"{?="SLICE_START"b11""b2"SLICE_MAX"b11""b8}"u32All"I"i32All"i"f32All"f)"CB_COLOR_INFO"(CB_COLOR0_INFO="bitfields"{?="ENDIAN"b2"FORMAT"b5"LINEAR_GENERAL"b1"NUMBER_TYPE"b3"COMP_SWAP"b2"FAST_CLEAR"b1"COMPRESSION"b1"BLEND_CLAMP"b1"BLEND_BYPASS"b1"SIMPLE_FLOAT"b1"ROUND_MODE"b1"CMASK_IS_LINEAR"b1"BLEND_OPT_DONT_RD_DST"b3"BLEND_OPT_DISCARD_PIXEL"b3"FMASK_COMPRESSION_DISABLE__CI__VI"b1"FMASK_COMPRESS_1FRAG_ONLY__VI"b1"DCC_ENABLE__VI"b1"CMASK_ADDR_TYPE__VI"b2""b1}"bits"{?="ENDIAN"b2"FORMAT"b5"LINEAR_GENERAL"b1"NUMBER_TYPE"b3"COMP_SWAP"b2"FAST_CLEAR"b1"COMPRESSION"b1"BLEND_CLAMP"b1"BLEND_BYPASS"b1"SIMPLE_FLOAT"b1"ROUND_MODE"b1"CMASK_IS_LINEAR"b1"BLEND_OPT_DONT_RD_DST"b3"BLEND_OPT_DISCARD_PIXEL"b3"FMASK_COMPRESSION_DISABLE__CI__VI"b1"FMASK_COMPRESS_1FRAG_ONLY__VI"b1"DCC_ENABLE__VI"b1"CMASK_ADDR_TYPE__VI"b2""b1}"u32All"I"i32All"i"f32All"f)"CB_COLOR_ATTRIB"(CB_COLOR0_ATTRIB="bitfields"{?="TILE_MODE_INDEX"b5"FMASK_TILE_MODE_INDEX"b5"FMASK_BANK_HEIGHT"b2"NUM_SAMPLES"b3"NUM_FRAGMENTS"b2"FORCE_DST_ALPHA_1"b1""b14}"bits"{?="TILE_MODE_INDEX"b5"FMASK_TILE_MODE_INDEX"b5"FMASK_BANK_HEIGHT"b2"NUM_SAMPLES"b3"NUM_FRAGMENTS"b2"FORCE_DST_ALPHA_1"b1""b14}"u32All"I"i32All"i"f32All"f)"CB_COLOR_DCC_CONTROL"(CB_COLOR0_DCC_CONTROL__VI="bitfields"{?="OVERWRITE_COMBINER_DISABLE"b1"KEY_CLEAR_ENABLE"b1"MAX_UNCOMPRESSED_BLOCK_SIZE"b2"MIN_COMPRESSED_BLOCK_SIZE"b1"MAX_COMPRESSED_BLOCK_SIZE"b2"COLOR_TRANSFORM"b2"INDEPENDENT_64B_BLOCKS"b1"LOSSY_RGB_PRECISION"b4"LOSSY_ALPHA_PRECISION"b4""b14}"bits"{?="OVERWRITE_COMBINER_DISABLE"b1"KEY_CLEAR_ENABLE"b1"MAX_UNCOMPRESSED_BLOCK_SIZE"b2"MIN_COMPRESSED_BLOCK_SIZE"b1"MAX_COMPRESSED_BLOCK_SIZE"b2"COLOR_TRANSFORM"b2"INDEPENDENT_64B_BLOCKS"b1"LOSSY_RGB_PRECISION"b4"LOSSY_ALPHA_PRECISION"b4""b14}"u32All"I"i32All"i"f32All"f)"CB_COLOR_CMASK"(CB_COLOR0_CMASK="bitfields"{?="BASE_256B"b32}"bits"{?="BASE_256B"b32}"u32All"I"i32All"i"f32All"f)"CB_COLOR_CMASK_SLICE"(CB_COLOR0_CMASK_SLICE="bitfields"{?="TILE_MAX"b14""b18}"bits"{?="TILE_MAX"b14""b18}"u32All"I"i32All"i"f32All"f)"CB_COLOR_FMASK"(CB_COLOR0_FMASK="bitfields"{?="BASE_256B"b32}"bits"{?="BASE_256B"b32}"u32All"I"i32All"i"f32All"f)"CB_COLOR_FMASK_SLICE"(CB_COLOR0_FMASK_SLICE="bitfields"{?="TILE_MAX"b22""b10}"bits"{?="TILE_MAX"b22""b10}"u32All"I"i32All"i"f32All"f)"CB_COLOR_CLEAR_WORD0"(CB_COLOR0_CLEAR_WORD0="bitfields"{?="CLEAR_WORD0"b32}"bits"{?="CLEAR_WORD0"b32}"u32All"I"i32All"i"f32All"f)"CB_COLOR_CLEAR_WORD1"(CB_COLOR0_CLEAR_WORD1="bitfields"{?="CLEAR_WORD1"b32}"bits"{?="CLEAR_WORD1"b32}"u32All"I"i32All"i"f32All"f)"CB_COLOR_DCC_BASE"(CB_COLOR0_DCC_BASE__VI="bitfields"{?="BASE_256B"b32}"bits"{?="BASE_256B"b32}"u32All"I"i32All"i"f32All"f)}"u32All"[14I])]"hwDBRegs"(SI_HwDBRegsRec=""{?="DB_DEPTH_INFO"(DB_DEPTH_INFO="bitfields"{?="ADDR5_SWIZZLE_MASK"b4"ARRAY_MODE__CI__VI"b4"PIPE_CONFIG__CI__VI"b5"BANK_WIDTH__CI__VI"b2"BANK_HEIGHT__CI__VI"b2"MACRO_TILE_ASPECT__CI__VI"b2"NUM_BANKS__CI__VI"b2""b11}"bits"{?="ADDR5_SWIZZLE_MASK"b4"ARRAY_MODE__CI__VI"b4"PIPE_CONFIG__CI__VI"b5"BANK_WIDTH__CI__VI"b2"BANK_HEIGHT__CI__VI"b2"MACRO_TILE_ASPECT__CI__VI"b2"NUM_BANKS__CI__VI"b2""b11}"u32All"I"i32All"i"f32All"f)"DB_Z_INFO"(DB_Z_INFO="bitfields"{?="FORMAT"b2"NUM_SAMPLES"b2""b9"TILE_SPLIT__CI__VI"b3""b4"TILE_MODE_INDEX"b3"DECOMPRESS_ON_N_ZPLANES__VI"b4"ALLOW_EXPCLEAR"b1"READ_SIZE"b1"TILE_SURFACE_ENABLE"b1"CLEAR_DISALLOWED__VI"b1"ZRANGE_PRECISION"b1}"bits"{?="FORMAT"b2"NUM_SAMPLES"b2""b9"TILE_SPLIT__CI__VI"b3""b4"TILE_MODE_INDEX"b3"DECOMPRESS_ON_N_ZPLANES__VI"b4"ALLOW_EXPCLEAR"b1"READ_SIZE"b1"TILE_SURFACE_ENABLE"b1"CLEAR_DISALLOWED__VI"b1"ZRANGE_PRECISION"b1}"u32All"I"i32All"i"f32All"f)"DB_STENCIL_INFO"(DB_STENCIL_INFO="bitfields"{?="FORMAT"b1""b12"TILE_SPLIT__CI__VI"b3""b4"TILE_MODE_INDEX"b3""b4"ALLOW_EXPCLEAR"b1""b1"TILE_STENCIL_DISABLE"b1"CLEAR_DISALLOWED__VI"b1""b1}"bits"{?="FORMAT"b1""b12"TILE_SPLIT__CI__VI"b3""b4"TILE_MODE_INDEX"b3""b4"ALLOW_EXPCLEAR"b1""b1"TILE_STENCIL_DISABLE"b1"CLEAR_DISALLOWED__VI"b1""b1}"u32All"I"i32All"i"f32All"f)"DB_Z_READ_BASE"(DB_Z_READ_BASE="bitfields"{?="BASE_256B"b32}"bits"{?="BASE_256B"b32}"u32All"I"i32All"i"f32All"f)"DB_STENCIL_READ_BASE"(DB_STENCIL_READ_BASE="bitfields"{?="BASE_256B"b32}"bits"{?="BASE_256B"b32}"u32All"I"i32All"i"f32All"f)"DB_Z_WRITE_BASE"(DB_Z_WRITE_BASE="bitfields"{?="BASE_256B"b32}"bits"{?="BASE_256B"b32}"u32All"I"i32All"i"f32All"f)"DB_STENCIL_WRITE_BASE"(DB_STENCIL_WRITE_BASE="bitfields"{?="BASE_256B"b32}"bits"{?="BASE_256B"b32}"u32All"I"i32All"i"f32All"f)"DB_DEPTH_SIZE"(DB_DEPTH_SIZE="bitfields"{?="PITCH_TILE_MAX"b11"HEIGHT_TILE_MAX"b11""b10}"bits"{?="PITCH_TILE_MAX"b11"HEIGHT_TILE_MAX"b11""b10}"u32All"I"i32All"i"f32All"f)"DB_DEPTH_SLICE"(DB_DEPTH_SLICE="bitfields"{?="SLICE_TILE_MAX"b22""b10}"bits"{?="SLICE_TILE_MAX"b22""b10}"u32All"I"i32All"i"f32All"f)"DB_STENCIL_CLEAR"(DB_STENCIL_CLEAR="bitfields"{?="CLEAR"b8""b24}"bits"{?="CLEAR"b8""b24}"u32All"I"i32All"i"f32All"f)"DB_DEPTH_CLEAR"(DB_DEPTH_CLEAR="bitfields"{?="DEPTH_CLEAR"b32}"bits"{?="DEPTH_CLEAR"b32}"u32All"I"i32All"i"f32All"f)"DB_DEPTH_VIEW"(DB_DEPTH_VIEW="bitfields"{?="SLICE_START"b11""b2"SLICE_MAX"b11"Z_READ_ONLY"b1"STENCIL_READ_ONLY"b1""b6}"bits"{?="SLICE_START"b11""b2"SLICE_MAX"b11"Z_READ_ONLY"b1"STENCIL_READ_ONLY"b1""b6}"u32All"I"i32All"i"f32All"f)"DB_HTILE_DATA_BASE"(DB_HTILE_DATA_BASE="bitfields"{?="BASE_256B"b32}"bits"{?="BASE_256B"b32}"u32All"I"i32All"i"f32All"f)"DB_HTILE_SURFACE"(DB_HTILE_SURFACE="bitfields"{?="LINEAR"b1"FULL_CACHE"b1"HTILE_USES_PRELOAD_WIN"b1"PRELOAD"b1"PREFETCH_WIDTH"b6"PREFETCH_HEIGHT"b6"DST_OUTSIDE_ZERO_TO_ONE"b1"TC_COMPATIBLE__VI"b1""b14}"bits"{?="LINEAR"b1"FULL_CACHE"b1"HTILE_USES_PRELOAD_WIN"b1"PRELOAD"b1"PREFETCH_WIDTH"b6"PREFETCH_HEIGHT"b6"DST_OUTSIDE_ZERO_TO_ONE"b1"TC_COMPATIBLE__VI"b1""b14}"u32All"I"i32All"i"f32All"f)"DB_PRELOAD_CONTROL"(DB_PRELOAD_CONTROL="bitfields"{?="START_X"b8"START_Y"b8"MAX_X"b8"MAX_Y"b8}"bits"{?="START_X"b8"START_Y"b8"MAX_X"b8"MAX_Y"b8}"u32All"I"i32All"i"f32All"f)}"u32All"[15I])}"renderPipelineHwCtxRegs"{BronzeRenderPipelineHwCtxRegsRec="CB_TARGET_MASK"(CB_TARGET_MASK="bitfields"{?="TARGET0_ENABLE"b4"TARGET1_ENABLE"b4"TARGET2_ENABLE"b4"TARGET3_ENABLE"b4"TARGET4_ENABLE"b4"TARGET5_ENABLE"b4"TARGET6_ENABLE"b4"TARGET7_ENABLE"b4}"bits"{?="TARGET0_ENABLE"b4"TARGET1_ENABLE"b4"TARGET2_ENABLE"b4"TARGET3_ENABLE"b4"TARGET4_ENABLE"b4"TARGET5_ENABLE"b4"TARGET6_ENABLE"b4"TARGET7_ENABLE"b4}"u32All"I"i32All"i"f32All"f)"CB_SHADER_MASK"(CB_SHADER_MASK="bitfields"{?="OUTPUT0_ENABLE"b4"OUTPUT1_ENABLE"b4"OUTPUT2_ENABLE"b4"OUTPUT3_ENABLE"b4"OUTPUT4_ENABLE"b4"OUTPUT5_ENABLE"b4"OUTPUT6_ENABLE"b4"OUTPUT7_ENABLE"b4}"bits"{?="OUTPUT0_ENABLE"b4"OUTPUT1_ENABLE"b4"OUTPUT2_ENABLE"b4"OUTPUT3_ENABLE"b4"OUTPUT4_ENABLE"b4"OUTPUT5_ENABLE"b4"OUTPUT6_ENABLE"b4"OUTPUT7_ENABLE"b4}"u32All"I"i32All"i"f32All"f)"CB_BLEND_CONTROL_MRT"[8(CB_BLEND0_CONTROL="bitfields"{?="COLOR_SRCBLEND"b5"COLOR_COMB_FCN"b3"COLOR_DESTBLEND"b5""b3"ALPHA_SRCBLEND"b5"ALPHA_COMB_FCN"b3"ALPHA_DESTBLEND"b5"SEPARATE_ALPHA_BLEND"b1"ENABLE"b1"DISABLE_ROP3"b1}"bits"{?="COLOR_SRCBLEND"b5"COLOR_COMB_FCN"b3"COLOR_DESTBLEND"b5""b3"ALPHA_SRCBLEND"b5"ALPHA_COMB_FCN"b3"ALPHA_DESTBLEND"b5"SEPARATE_ALPHA_BLEND"b1"ENABLE"b1"DISABLE_ROP3"b1}"u32All"I"i32All"i"f32All"f)]"CB_COLOR_CONTROL"(CB_COLOR_CONTROL="bitfields"{?="DISABLE_DUAL_QUAD__VI"b1""b2"DEGAMMA_ENABLE"b1"MODE"b3""b9"ROP3"b8""b8}"bits"{?="DISABLE_DUAL_QUAD__VI"b1""b2"DEGAMMA_ENABLE"b1"MODE"b3""b9"ROP3"b8""b8}"u32All"I"i32All"i"f32All"f)"DB_RENDER_OVERRIDE"(DB_RENDER_OVERRIDE="bitfields"{?="FORCE_HIZ_ENABLE"b2"FORCE_HIS_ENABLE0"b2"FORCE_HIS_ENABLE1"b2"FORCE_SHADER_Z_ORDER"b1"FAST_Z_DISABLE"b1"FAST_STENCIL_DISABLE"b1"NOOP_CULL_DISABLE"b1"FORCE_COLOR_KILL"b1"FORCE_Z_READ"b1"FORCE_STENCIL_READ"b1"FORCE_FULL_Z_RANGE"b2"FORCE_QC_SMASK_CONFLICT"b1"DISABLE_VIEWPORT_CLAMP"b1"IGNORE_SC_ZRANGE"b1"DISABLE_FULLY_COVERED"b1"FORCE_Z_LIMIT_SUMM"b2"MAX_TILES_IN_DTT"b5"DISABLE_TILE_RATE_TILES"b1"FORCE_Z_DIRTY"b1"FORCE_STENCIL_DIRTY"b1"FORCE_Z_VALID"b1"FORCE_STENCIL_VALID"b1"PRESERVE_COMPRESSION"b1}"bits"{?="FORCE_HIZ_ENABLE"b2"FORCE_HIS_ENABLE0"b2"FORCE_HIS_ENABLE1"b2"FORCE_SHADER_Z_ORDER"b1"FAST_Z_DISABLE"b1"FAST_STENCIL_DISABLE"b1"NOOP_CULL_DISABLE"b1"FORCE_COLOR_KILL"b1"FORCE_Z_READ"b1"FORCE_STENCIL_READ"b1"FORCE_FULL_Z_RANGE"b2"FORCE_QC_SMASK_CONFLICT"b1"DISABLE_VIEWPORT_CLAMP"b1"IGNORE_SC_ZRANGE"b1"DISABLE_FULLY_COVERED"b1"FORCE_Z_LIMIT_SUMM"b2"MAX_TILES_IN_DTT"b5"DISABLE_TILE_RATE_TILES"b1"FORCE_Z_DIRTY"b1"FORCE_STENCIL_DIRTY"b1"FORCE_Z_VALID"b1"FORCE_STENCIL_VALID"b1"PRESERVE_COMPRESSION"b1}"u32All"I"i32All"i"f32All"f)"DB_RENDER_OVERRIDE2"(DB_RENDER_OVERRIDE2="bitfields"{?="PARTIAL_SQUAD_LAUNCH_CONTROL"b2"PARTIAL_SQUAD_LAUNCH_COUNTDOWN"b3"DISABLE_ZMASK_EXPCLEAR_OPTIMIZATION"b1"DISABLE_SMEM_EXPCLEAR_OPTIMIZATION"b1"DISABLE_COLOR_ON_VALIDATION"b1"DECOMPRESS_Z_ON_FLUSH"b1"DISABLE_REG_SNOOP"b1"DEPTH_BOUNDS_HIER_DEPTH_DISABLE"b1"SEPARATE_HIZS_FUNC_ENABLE__CI__VI"b1"HIZ_ZFUNC__CI__VI"b3"HIS_SFUNC_FF__CI__VI"b3"HIS_SFUNC_BF__CI__VI"b3"PRESERVE_ZRANGE__CI__VI"b1"PRESERVE_SRESULTS__CI__VI"b1"DISABLE_FAST_PASS__CI__VI"b1""b8}"bits"{?="PARTIAL_SQUAD_LAUNCH_CONTROL"b2"PARTIAL_SQUAD_LAUNCH_COUNTDOWN"b3"DISABLE_ZMASK_EXPCLEAR_OPTIMIZATION"b1"DISABLE_SMEM_EXPCLEAR_OPTIMIZATION"b1"DISABLE_COLOR_ON_VALIDATION"b1"DECOMPRESS_Z_ON_FLUSH"b1"DISABLE_REG_SNOOP"b1"DEPTH_BOUNDS_HIER_DEPTH_DISABLE"b1"SEPARATE_HIZS_FUNC_ENABLE__CI__VI"b1"HIZ_ZFUNC__CI__VI"b3"HIS_SFUNC_FF__CI__VI"b3"HIS_SFUNC_BF__CI__VI"b3"PRESERVE_ZRANGE__CI__VI"b1"PRESERVE_SRESULTS__CI__VI"b1"DISABLE_FAST_PASS__CI__VI"b1""b8}"u32All"I"i32All"i"f32All"f)"DB_EQAA"(DB_EQAA="bitfields"{?="MAX_ANCHOR_SAMPLES"b3""b1"PS_ITER_SAMPLES"b3""b1"MASK_EXPORT_NUM_SAMPLES"b3""b1"ALPHA_TO_MASK_NUM_SAMPLES"b3""b1"HIGH_QUALITY_INTERSECTIONS"b1"INCOHERENT_EQAA_READS"b1"INTERPOLATE_COMP_Z"b1"INTERPOLATE_SRC_Z"b1"STATIC_ANCHOR_ASSOCIATIONS"b1"ALPHA_TO_MASK_EQAA_DISABLE"b1""b2"OVERRASTERIZATION_AMOUNT"b3"ENABLE_POSTZ_OVERRASTERIZATION"b1""b4}"bits"{?="MAX_ANCHOR_SAMPLES"b3""b1"PS_ITER_SAMPLES"b3""b1"MASK_EXPORT_NUM_SAMPLES"b3""b1"ALPHA_TO_MASK_NUM_SAMPLES"b3""b1"HIGH_QUALITY_INTERSECTIONS"b1"INCOHERENT_EQAA_READS"b1"INTERPOLATE_COMP_Z"b1"INTERPOLATE_SRC_Z"b1"STATIC_ANCHOR_ASSOCIATIONS"b1"ALPHA_TO_MASK_EQAA_DISABLE"b1""b2"OVERRASTERIZATION_AMOUNT"b3"ENABLE_POSTZ_OVERRASTERIZATION"b1""b4}"u32All"I"i32All"i"f32All"f)"DB_SHADER_CONTROL"(DB_SHADER_CONTROL="bitfields"{?="Z_EXPORT_ENABLE"b1"STENCIL_TEST_VAL_EXPORT_ENABLE"b1"STENCIL_OP_VAL_EXPORT_ENABLE"b1""b1"Z_ORDER"b2"KILL_ENABLE"b1"COVERAGE_TO_MASK_ENABLE"b1"MASK_EXPORT_ENABLE"b1"EXEC_ON_HIER_FAIL"b1"EXEC_ON_NOOP"b1"ALPHA_TO_MASK_DISABLE"b1"DEPTH_BEFORE_SHADER"b1"CONSERVATIVE_Z_EXPORT"b2"DUAL_QUAD_DISABLE__VI"b1""b16}"bits"{?="Z_EXPORT_ENABLE"b1"STENCIL_TEST_VAL_EXPORT_ENABLE"b1"STENCIL_OP_VAL_EXPORT_ENABLE"b1""b1"Z_ORDER"b2"KILL_ENABLE"b1"COVERAGE_TO_MASK_ENABLE"b1"MASK_EXPORT_ENABLE"b1"EXEC_ON_HIER_FAIL"b1"EXEC_ON_NOOP"b1"ALPHA_TO_MASK_DISABLE"b1"DEPTH_BEFORE_SHADER"b1"CONSERVATIVE_Z_EXPORT"b2"DUAL_QUAD_DISABLE__VI"b1""b16}"u32All"I"i32All"i"f32All"f)"VGT_TF_PARAM"(VGT_TF_PARAM="bitfields"{?="TYPE"b2"PARTITIONING"b3"TOPOLOGY"b3""b1"DEPRECATED"b1"NUM_DS_WAVES_PER_SIMD"b4"DISABLE_DONUTS"b1"RDREQ_POLICY__CI__VI"b2"DISTRIBUTION_MODE__VI"b2"MTYPE__VI"b2""b11}"bits"{?="TYPE"b2"PARTITIONING"b3"TOPOLOGY"b3""b1"DEPRECATED"b1"NUM_DS_WAVES_PER_SIMD"b4"DISABLE_DONUTS"b1"RDREQ_POLICY__CI__VI"b2"DISTRIBUTION_MODE__VI"b2"MTYPE__VI"b2""b11}"u32All"I"i32All"i"f32All"f)"DB_ALPHA_TO_MASK"(DB_ALPHA_TO_MASK="bitfields"{?="ALPHA_TO_MASK_ENABLE"b1""b7"ALPHA_TO_MASK_OFFSET0"b2"ALPHA_TO_MASK_OFFSET1"b2"ALPHA_TO_MASK_OFFSET2"b2"ALPHA_TO_MASK_OFFSET3"b2"OFFSET_ROUND"b1""b15}"bits"{?="ALPHA_TO_MASK_ENABLE"b1""b7"ALPHA_TO_MASK_OFFSET0"b2"ALPHA_TO_MASK_OFFSET1"b2"ALPHA_TO_MASK_OFFSET2"b2"ALPHA_TO_MASK_OFFSET3"b2"OFFSET_ROUND"b1""b15}"u32All"I"i32All"i"f32All"f)"PA_CL_VS_OUT_CNTL"(PA_CL_VS_OUT_CNTL="bitfields"{?="CLIP_DIST_ENA_0"b1"CLIP_DIST_ENA_1"b1"CLIP_DIST_ENA_2"b1"CLIP_DIST_ENA_3"b1"CLIP_DIST_ENA_4"b1"CLIP_DIST_ENA_5"b1"CLIP_DIST_ENA_6"b1"CLIP_DIST_ENA_7"b1"CULL_DIST_ENA_0"b1"CULL_DIST_ENA_1"b1"CULL_DIST_ENA_2"b1"CULL_DIST_ENA_3"b1"CULL_DIST_ENA_4"b1"CULL_DIST_ENA_5"b1"CULL_DIST_ENA_6"b1"CULL_DIST_ENA_7"b1"USE_VTX_POINT_SIZE"b1"USE_VTX_EDGE_FLAG"b1"USE_VTX_RENDER_TARGET_INDX"b1"USE_VTX_VIEWPORT_INDX"b1"USE_VTX_KILL_FLAG"b1"VS_OUT_MISC_VEC_ENA"b1"VS_OUT_CCDIST0_VEC_ENA"b1"VS_OUT_CCDIST1_VEC_ENA"b1"VS_OUT_MISC_SIDE_BUS_ENA"b1"USE_VTX_GS_CUT_FLAG"b1"USE_VTX_LINE_WIDTH__VI"b1""b5}"bits"{?="CLIP_DIST_ENA_0"b1"CLIP_DIST_ENA_1"b1"CLIP_DIST_ENA_2"b1"CLIP_DIST_ENA_3"b1"CLIP_DIST_ENA_4"b1"CLIP_DIST_ENA_5"b1"CLIP_DIST_ENA_6"b1"CLIP_DIST_ENA_7"b1"CULL_DIST_ENA_0"b1"CULL_DIST_ENA_1"b1"CULL_DIST_ENA_2"b1"CULL_DIST_ENA_3"b1"CULL_DIST_ENA_4"b1"CULL_DIST_ENA_5"b1"CULL_DIST_ENA_6"b1"CULL_DIST_ENA_7"b1"USE_VTX_POINT_SIZE"b1"USE_VTX_EDGE_FLAG"b1"USE_VTX_RENDER_TARGET_INDX"b1"USE_VTX_VIEWPORT_INDX"b1"USE_VTX_KILL_FLAG"b1"VS_OUT_MISC_VEC_ENA"b1"VS_OUT_CCDIST0_VEC_ENA"b1"VS_OUT_CCDIST1_VEC_ENA"b1"VS_OUT_MISC_SIDE_BUS_ENA"b1"USE_VTX_GS_CUT_FLAG"b1"USE_VTX_LINE_WIDTH__VI"b1""b5}"u32All"I"i32All"i"f32All"f)"PA_SC_AA_CONFIG"(PA_SC_AA_CONFIG="bitfields"{?="MSAA_NUM_SAMPLES"b3""b1"AA_MASK_CENTROID_DTMN"b1""b8"MAX_SAMPLE_DIST"b4""b3"MSAA_EXPOSED_SAMPLES"b3""b1"DETAIL_TO_EXPOSED_MODE"b2""b6}"bits"{?="MSAA_NUM_SAMPLES"b3""b1"AA_MASK_CENTROID_DTMN"b1""b8"MAX_SAMPLE_DIST"b4""b3"MSAA_EXPOSED_SAMPLES"b3""b1"DETAIL_TO_EXPOSED_MODE"b2""b6}"u32All"I"i32All"i"f32All"f)"PA_SC_AA_MASK_X0Y0_X1Y0"(PA_SC_AA_MASK_X0Y0_X1Y0="bitfields"{?="AA_MASK_X0Y0"b16"AA_MASK_X1Y0"b16}"bits"{?="AA_MASK_X0Y0"b16"AA_MASK_X1Y0"b16}"u32All"I"i32All"i"f32All"f)"PA_SC_AA_MASK_X0Y1_X1Y1"(PA_SC_AA_MASK_X0Y1_X1Y1="bitfields"{?="AA_MASK_X0Y1"b16"AA_MASK_X1Y1"b16}"bits"{?="AA_MASK_X0Y1"b16"AA_MASK_X1Y1"b16}"u32All"I"i32All"i"f32All"f)"VGT_PRIMITIVEID_EN"(VGT_PRIMITIVEID_EN="bitfields"{?="PRIMITIVEID_EN"b1"DISABLE_RESET_ON_EOI"b1""b30}"bits"{?="PRIMITIVEID_EN"b1"DISABLE_RESET_ON_EOI"b1""b30}"u32All"I"i32All"i"f32All"f)"VGT_REUSE_OFF"(VGT_REUSE_OFF="bitfields"{?="REUSE_OFF"b1""b31}"bits"{?="REUSE_OFF"b1""b31}"u32All"I"i32All"i"f32All"f)"VGT_HOS_MAX_TESS_LEVEL"(VGT_HOS_MAX_TESS_LEVEL="bitfields"{?="MAX_TESS"b32}"bits"{?="MAX_TESS"b32}"u32All"I"i32All"i"f32All"f)"VGT_HOS_MIN_TESS_LEVEL"(VGT_HOS_MIN_TESS_LEVEL="bitfields"{?="MIN_TESS"b32}"bits"{?="MIN_TESS"b32}"u32All"I"i32All"i"f32All"f)"VGT_TESS_DISTRIBUTION"(VGT_TESS_DISTRIBUTION__VI="bitfields"{?="ACCUM_ISOLINE"b8"ACCUM_TRI"b8"ACCUM_QUAD"b8"DONUT_SPLIT"b5"TRAP_SPLIT"b3}"bits"{?="ACCUM_ISOLINE"b8"ACCUM_TRI"b8"ACCUM_QUAD"b8"DONUT_SPLIT"b5"TRAP_SPLIT"b3}"u32All"I"i32All"i"f32All"f)"VGT_SHADER_STAGES_EN"(VGT_SHADER_STAGES_EN="bitfields"{?="LS_EN"b2"HS_EN"b1"ES_EN"b2"GS_EN"b1"VS_EN"b2"DYNAMIC_HS"b1"DISPATCH_DRAW_EN__VI"b1"DIS_DEALLOC_ACCUM_0__VI"b1"DIS_DEALLOC_ACCUM_1__VI"b1"VS_WAVE_ID_EN__VI"b1""b19}"bits"{?="LS_EN"b2"HS_EN"b1"ES_EN"b2"GS_EN"b1"VS_EN"b2"DYNAMIC_HS"b1"DISPATCH_DRAW_EN__VI"b1"DIS_DEALLOC_ACCUM_0__VI"b1"DIS_DEALLOC_ACCUM_1__VI"b1"VS_WAVE_ID_EN__VI"b1""b19}"u32All"I"i32All"i"f32All"f)"VGT_LS_HS_CONFIG"(VGT_LS_HS_CONFIG="bitfields"{?="NUM_PATCHES"b8"HS_NUM_INPUT_CP"b6"HS_NUM_OUTPUT_CP"b6""b12}"bits"{?="NUM_PATCHES"b8"HS_NUM_INPUT_CP"b6"HS_NUM_OUTPUT_CP"b6""b12}"u32All"I"i32All"i"f32All"f)"SPI_PS_INPUT_CNTL"[32(SPI_PS_INPUT_CNTL_0="bitfields"{?="OFFSET"b6""b2"DEFAULT_VAL"b2"FLAT_SHADE"b1""b2"CYL_WRAP"b4"PT_SPRITE_TEX"b1"DUP__CI__VI"b1"FP16_INTERP_MODE__VI"b1"USE_DEFAULT_ATTR1__VI"b1"DEFAULT_VAL_ATTR1__VI"b2"PT_SPRITE_TEX_ATTR1__VI"b1"ATTR0_VALID__VI"b1"ATTR1_VALID__VI"b1""b6}"bits"{?="OFFSET"b6""b2"DEFAULT_VAL"b2"FLAT_SHADE"b1""b2"CYL_WRAP"b4"PT_SPRITE_TEX"b1"DUP__CI__VI"b1"FP16_INTERP_MODE__VI"b1"USE_DEFAULT_ATTR1__VI"b1"DEFAULT_VAL_ATTR1__VI"b2"PT_SPRITE_TEX_ATTR1__VI"b1"ATTR0_VALID__VI"b1"ATTR1_VALID__VI"b1""b6}"u32All"I"i32All"i"f32All"f)]"SPI_VS_OUT_CONFIG"(SPI_VS_OUT_CONFIG="bitfields"{?=""b1"VS_EXPORT_COUNT"b5"VS_HALF_PACK"b1"VS_EXPORTS_FOG"b1"VS_OUT_FOG_VEC_ADDR"b5""b19}"bits"{?=""b1"VS_EXPORT_COUNT"b5"VS_HALF_PACK"b1"VS_EXPORTS_FOG"b1"VS_OUT_FOG_VEC_ADDR"b5""b19}"u32All"I"i32All"i"f32All"f)"SPI_PS_INPUT_ENA"(SPI_PS_INPUT_ENA="bitfields"{?="PERSP_SAMPLE_ENA"b1"PERSP_CENTER_ENA"b1"PERSP_CENTROID_ENA"b1"PERSP_PULL_MODEL_ENA"b1"LINEAR_SAMPLE_ENA"b1"LINEAR_CENTER_ENA"b1"LINEAR_CENTROID_ENA"b1"LINE_STIPPLE_TEX_ENA"b1"POS_X_FLOAT_ENA"b1"POS_Y_FLOAT_ENA"b1"POS_Z_FLOAT_ENA"b1"POS_W_FLOAT_ENA"b1"FRONT_FACE_ENA"b1"ANCILLARY_ENA"b1"SAMPLE_COVERAGE_ENA"b1"POS_FIXED_PT_ENA"b1""b16}"bits"{?="PERSP_SAMPLE_ENA"b1"PERSP_CENTER_ENA"b1"PERSP_CENTROID_ENA"b1"PERSP_PULL_MODEL_ENA"b1"LINEAR_SAMPLE_ENA"b1"LINEAR_CENTER_ENA"b1"LINEAR_CENTROID_ENA"b1"LINE_STIPPLE_TEX_ENA"b1"POS_X_FLOAT_ENA"b1"POS_Y_FLOAT_ENA"b1"POS_Z_FLOAT_ENA"b1"POS_W_FLOAT_ENA"b1"FRONT_FACE_ENA"b1"ANCILLARY_ENA"b1"SAMPLE_COVERAGE_ENA"b1"POS_FIXED_PT_ENA"b1""b16}"u32All"I"i32All"i"f32All"f)"SPI_PS_INPUT_ADDR"(SPI_PS_INPUT_ADDR="bitfields"{?="PERSP_SAMPLE_ENA"b1"PERSP_CENTER_ENA"b1"PERSP_CENTROID_ENA"b1"PERSP_PULL_MODEL_ENA"b1"LINEAR_SAMPLE_ENA"b1"LINEAR_CENTER_ENA"b1"LINEAR_CENTROID_ENA"b1"LINE_STIPPLE_TEX_ENA"b1"POS_X_FLOAT_ENA"b1"POS_Y_FLOAT_ENA"b1"POS_Z_FLOAT_ENA"b1"POS_W_FLOAT_ENA"b1"FRONT_FACE_ENA"b1"ANCILLARY_ENA"b1"SAMPLE_COVERAGE_ENA"b1"POS_FIXED_PT_ENA"b1""b16}"bits"{?="PERSP_SAMPLE_ENA"b1"PERSP_CENTER_ENA"b1"PERSP_CENTROID_ENA"b1"PERSP_PULL_MODEL_ENA"b1"LINEAR_SAMPLE_ENA"b1"LINEAR_CENTER_ENA"b1"LINEAR_CENTROID_ENA"b1"LINE_STIPPLE_TEX_ENA"b1"POS_X_FLOAT_ENA"b1"POS_Y_FLOAT_ENA"b1"POS_Z_FLOAT_ENA"b1"POS_W_FLOAT_ENA"b1"FRONT_FACE_ENA"b1"ANCILLARY_ENA"b1"SAMPLE_COVERAGE_ENA"b1"POS_FIXED_PT_ENA"b1""b16}"u32All"I"i32All"i"f32All"f)"SPI_INTERP_CONTROL_0"(SPI_INTERP_CONTROL_0="bitfields"{?="FLAT_SHADE_ENA"b1"PNT_SPRITE_ENA"b1"PNT_SPRITE_OVRD_X"b3"PNT_SPRITE_OVRD_Y"b3"PNT_SPRITE_OVRD_Z"b3"PNT_SPRITE_OVRD_W"b3"PNT_SPRITE_TOP_1"b1""b17}"bits"{?="FLAT_SHADE_ENA"b1"PNT_SPRITE_ENA"b1"PNT_SPRITE_OVRD_X"b3"PNT_SPRITE_OVRD_Y"b3"PNT_SPRITE_OVRD_Z"b3"PNT_SPRITE_OVRD_W"b3"PNT_SPRITE_TOP_1"b1""b17}"u32All"I"i32All"i"f32All"f)"SPI_PS_IN_CONTROL"(SPI_PS_IN_CONTROL="bitfields"{?="NUM_INTERP"b6"PARAM_GEN"b1"FOG_ADDR__SI"b7"BC_OPTIMIZE_DISABLE"b1"PASS_FOG_THROUGH_PS__SI"b1""b16}"bits"{?="NUM_INTERP"b6"PARAM_GEN"b1"FOG_ADDR__SI"b7"BC_OPTIMIZE_DISABLE"b1"PASS_FOG_THROUGH_PS__SI"b1""b16}"u32All"I"i32All"i"f32All"f)"SPI_BARYC_CNTL"(SPI_BARYC_CNTL="bitfields"{?="PERSP_CENTER_CNTL"b1""b3"PERSP_CENTROID_CNTL"b1""b3"LINEAR_CENTER_CNTL"b1""b3"LINEAR_CENTROID_CNTL"b1""b3"POS_FLOAT_LOCATION"b2""b2"POS_FLOAT_ULC"b1""b3"FRONT_FACE_ALL_BITS"b1""b7}"bits"{?="PERSP_CENTER_CNTL"b1""b3"PERSP_CENTROID_CNTL"b1""b3"LINEAR_CENTER_CNTL"b1""b3"LINEAR_CENTROID_CNTL"b1""b3"POS_FLOAT_LOCATION"b2""b2"POS_FLOAT_ULC"b1""b3"FRONT_FACE_ALL_BITS"b1""b7}"u32All"I"i32All"i"f32All"f)"SPI_TMPRING_SIZE"(SPI_TMPRING_SIZE="bitfields"{?="WAVES"b12"WAVESIZE"b13""b7}"bits"{?="WAVES"b12"WAVESIZE"b13""b7}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_POS_FORMAT"(SPI_SHADER_POS_FORMAT="bitfields"{?="POS0_EXPORT_FORMAT"b4"POS1_EXPORT_FORMAT"b4"POS2_EXPORT_FORMAT"b4"POS3_EXPORT_FORMAT"b4""b16}"bits"{?="POS0_EXPORT_FORMAT"b4"POS1_EXPORT_FORMAT"b4"POS2_EXPORT_FORMAT"b4"POS3_EXPORT_FORMAT"b4""b16}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_Z_FORMAT"(SPI_SHADER_Z_FORMAT="bitfields"{?="Z_EXPORT_FORMAT"b4""b28}"bits"{?="Z_EXPORT_FORMAT"b4""b28}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_COL_FORMAT"(SPI_SHADER_COL_FORMAT="bitfields"{?="COL0_EXPORT_FORMAT"b4"COL1_EXPORT_FORMAT"b4"COL2_EXPORT_FORMAT"b4"COL3_EXPORT_FORMAT"b4"COL4_EXPORT_FORMAT"b4"COL5_EXPORT_FORMAT"b4"COL6_EXPORT_FORMAT"b4"COL7_EXPORT_FORMAT"b4}"bits"{?="COL0_EXPORT_FORMAT"b4"COL1_EXPORT_FORMAT"b4"COL2_EXPORT_FORMAT"b4"COL3_EXPORT_FORMAT"b4"COL4_EXPORT_FORMAT"b4"COL5_EXPORT_FORMAT"b4"COL6_EXPORT_FORMAT"b4"COL7_EXPORT_FORMAT"b4}"u32All"I"i32All"i"f32All"f)}"currPsoRegsId"I"currPsoPartialRegKey"{?=""(?="u16All"S""{?="DX_RASTERIZATION_KILL"b1"MSAA_ENABLE"b1"PS_ITER_SAMPLE"b1"FORCE_DST_ALPHA_1"b1"unused"b12})}"forceOnEopPrimTypeMask"I"initIaMultiVgtParam"I"baseVertex"I"baseInstance"I"lastDrawBaseStage"C"currDrawBaseStage"C"numShaderEngines"C"currMtlIndexType"C"currResetIndex"I"indexBufGpuAddr"Q"sizeOfIndexBuffer"I"currMtlCPIndexType"C"tessConstsDirty"C"cpIndexBufGpuAddr"Q"tessConsts"{?="scaleFactor"f"instanceStride"I}"mtlPipelineState"@"BronzeMtlRenderPipelineState""deviceMembers"^{BronzeDeviceMembersRec}"dispatchTable"^{BronzeDeviceDispatchTableRec}"drawDispatchTable"{BronzeDrawDispatchTableRec="drawAutoIndexPrims"^?"drawIndexPrims"^?"drawAutoIndexPrimsIndirect"^?"drawIndexPrimsIndirect"^?}"currentResources"[696{BronzeResourceBindInfoRec="rsrc"@"MTLIOAccelResource""index"I"usageFlags"I}]"splitHandlers"^v"ampViewMappings"[2{?="viewportArrayIndexOffset"I"renderTargetArrayIndexOffset"I}]""(?="useDrawLoop"C""{?="vsUsesDrawLoop"b1"psUsesDrawLoop"b1})"hasDepthAttachment"b1"hasStencilAttachment"b1"depthWasWrittenTo"b1"maxInterpolantsUsed"b6"shadersWriteToResources"b1"forceDstAlphaToOne"b1"forceEopOnNonResetPrims"b1"forceSyncAtEndEncoding"b1"usingViewportArrayIndex"b1"usingCustomSamplePositions"b1"currPsoUseIndirectCmdBuffer"b1"amplificationCount"b2"drawLoopInit"b1"counterSampling"b3"reserved"b42"dirtyFlags"(?=""{?="scissorDirty"b1"drawLoopDirty"b1"bufStridesDirty"b1"reserved"b29}"value"I)"renderTargetsExpanded"C"vgtReuseOffPrimTypes"C"restartEnableAutoIndexedPrimTypes"I"restartEnabledIndexedPrimTypes"I"canUse4xPrimTypesRestartEnabled"C"canUse4xPrimTypesRestartDisabled"C"zpassInfo"{?="dbCountControlPtr"^I"stagingAddress"Q"resultBaseAddress"Q"resultOffset"I"mode"Q"initClearOffset"C"hwIsCiViBased"C"numSamples"S"ringTail"I"resultOffsets"[256I]}"loadStoreInfo"{?="attachments"[10{?="texture"@"BronzeMtlTexture""resolveTexture"@"BronzeMtlTexture""layer"S"level"C"loadAction"C"resolveLayer"S"resolveLevel"C"storeAction"Q"storeActionOptions"Q"depthResolveFilter"Q"stencilResolveFilter"Q}]"packedColorClearValues"[8[2I]]"colorsValid"C"colorsFastCleared"C"colorsNeedingExpand"C"nonTcClearColor"C"depthClearValue"f"depthValid"C"depthFastCleared"C"depthNeedsExpand"C"stencilClearValue"C"stencilValid"C"stencilFastCleared"C"stencilNeedsExpand"C"rtLength"I}"prevIcbPsoResourceListCount"I"prevIcbScratchResourceListCount"I"cmdBufGlblTraceObjID"Q"amdMtlDeviceRef"^{__IOAccelDevice}"shaderRsrc"@"MTLIOAccelResource""tempBufRsrc"@"MTLIOAccelResource""cmdBufRsrc"@"MTLIOAccelResource""sampleCentroidLUT"@"MTLIOAccelResource""shaderOffset"I"tempOffset"I"cmdBufOffset"I"sampleCentroidLUTOffset"I"renderTargetWidth"I"renderTargetHeight"I"renderTargetsId"[8S]"rtWithDCCThatMightNeedExpandMask"I"objectShaderRsrcMgr"^{BronzeRsrcMgrRec}"meshShaderRsrcMgr"^{BronzeRsrcMgrRec}"dispatchRsrcMgr"^{BronzeRsrcMgrRec}"currStageRsrcMgr"^{BronzeRsrcMgrRec}"meshIntermediateBuffer"@"BronzeMtlBuffer""dynamicObjectThreadgroupMemoryLength"[32I]"dynamicMeshThreadgroupMemoryLength"[32I]"meshEmuHeader"^{?}} @ 128 (size 15904)
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  property tileWidth : TQ,R
  property tileHeight : TQ,R
  instance methods (144):
    - dealloc  : v16@0:8  imp=0x7ffb0839c3f4
    - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb083979bf
    - setScissorRect:  : v48@0:8{?=QQQQ}16  imp=0x7ffb08394b01
    - setTileSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb083978de
    - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0839384b
    - useHeap:stages:  : v32@0:8@16Q24  imp=0x7ffb0839662b
    - setMeshSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08398481
    - setVisibilityResultMode:offset:  : v32@0:8Q16Q24  imp=0x7ffb083951ce
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ffb08396549
    - addSplitHandler:  : v24@0:8@?16  imp=0x7ffb08392aef
    - dispatchThreadsPerTile:  : v40@0:8{?=QQQ}16  imp=0x7ffb083978b4
    - drawIndexedPatches:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v72@0:8Q16@24Q32@40Q48@56Q64  imp=0x7ffb083960ad
    - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:  : v88@0:8Q16Q24Q32@40Q48@56Q64Q72Q80  imp=0x7ffb08395f6e
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:  : v56@0:8Q16Q24Q32@40Q48  imp=0x7ffb08395816
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:  : v64@0:8Q16Q24Q32@40Q48Q56  imp=0x7ffb0839559e
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ffb08395a9a
    - drawIndexedPrimitives:indexType:indexBuffer:indexBufferOffset:indirectBuffer:indirectBufferOffset:  : v64@0:8Q16Q24@32Q40@48Q56  imp=0x7ffb08395b7e
    - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb08399e89
    - drawMeshThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v80@0:8@16Q24{?=QQQ}32{?=QQQ}56  imp=0x7ffb0839a271
    - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb0839a018
    - drawPatches:patchIndexBuffer:patchIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v56@0:8Q16@24Q32@40Q48  imp=0x7ffb08395ebc
    - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:  : v72@0:8Q16Q24Q32@40Q48Q56Q64  imp=0x7ffb08395d71
    - drawPrimitives:indirectBuffer:indirectBufferOffset:  : v40@0:8Q16@24Q32  imp=0x7ffb0839598d
    - drawPrimitives:vertexStart:vertexCount:  : v40@0:8Q16Q24Q32  imp=0x7ffb083954ff
    - drawPrimitives:vertexStart:vertexCount:instanceCount:  : v48@0:8Q16Q24Q32Q40  imp=0x7ffb0839538e
    - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ffb083958e3
    - endEncoding  : v16@0:8  imp=0x7ffb0839c04c
    - endEncodingAndRetrieveProgramAddressTable  : @16@0:8  imp=0x7ffb083928ee
    - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb08396d1d
    - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb083966d8
    - isMemorylessRender  : c16@0:8  imp=0x7ffb0839305e
    - memoryBarrierWithResources:count:afterStages:beforeStages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ffb08392efc
    - memoryBarrierWithScope:afterStages:beforeStages:  : v40@0:8Q16Q24Q32  imp=0x7ffb08392e60
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb08392903
    - setBlendColorRed:green:blue:alpha:  : v32@0:8f16f20f24f28  imp=0x7ffb08394eab
    - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb0839525c
    - setColorStoreActionOptions:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb083952b9
    - setCullMode:  : v24@0:8Q16  imp=0x7ffb0839491e
    - setDepthBias:slopeScale:clamp:  : v28@0:8f16f20f24  imp=0x7ffb08394a35
    - setDepthClipMode:  : v24@0:8Q16  imp=0x7ffb083949aa
    - setDepthStencilState:  : v24@0:8@16  imp=0x7ffb08394f59
    - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ffb0839528f
    - setDepthStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb083952d2
    - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb083938c6
    - setFragmentBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb0839398e
    - setFragmentBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08393aad
    - setFragmentBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb083937b8
    - setFragmentSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08394c29
    - setFragmentSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb08394cd2
    - setFragmentSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb08394d89
    - setFragmentSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08394c5a
    - setFragmentTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08393fb7
    - setFragmentTexture:atTextureIndex:samplerState:atSamplerIndex:  : v48@0:8@16Q24@32Q40  imp=0x7ffb08394097
    - setFragmentTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08394035
    - setFrontFacingWinding:  : v24@0:8Q16  imp=0x7ffb0839489a
    - setLineWidth:  : v20@0:8f16  imp=0x7ffb0839298d
    - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08398127
    - setMeshBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb083981c9
    - setMeshBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb0839824c
    - setMeshBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb08398066
    - setMeshSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08398414
    - setMeshSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb08398519
    - setMeshSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb08398627
    - setMeshTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08398342
    - setMeshTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08398394
    - setObjectBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08397a63
    - setObjectBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08397ae8
    - setObjectBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb083978fc
    - setObjectSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08397cb2
    - setObjectSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb08397db7
    - setObjectSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb08397ec4
    - setObjectSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08397d1f
    - setObjectTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08397be0
    - setObjectTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08397c32
    - setObjectThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb0839800b
    - setPointSize:  : v20@0:8f16  imp=0x7ffb0839c70e
    - setPrimitiveRestartEnabled:  : v20@0:8c16  imp=0x7ffb0839c61b
    - setPrimitiveRestartEnabled:index:  : v28@0:8c16Q20  imp=0x7ffb0839c64d
    - setProvokingVertexMode:  : v24@0:8Q16  imp=0x7ffb0839c685
    - setRenderPipelineState:  : v24@0:8@16  imp=0x7ffb08393066
    - setScissorRects:count:  : v32@0:8r^{?=QQQQ}16Q24  imp=0x7ffb08394be0
    - setStencilFrontReferenceValue:backReferenceValue:  : v24@0:8I16I20  imp=0x7ffb0839513e
    - setStencilReferenceValue:  : v20@0:8I16  imp=0x7ffb0839509b
    - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ffb083952a4
    - setStencilStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb083952e7
    - setTessellationFactorBuffer:offset:instanceStride:  : v40@0:8@16Q24Q32  imp=0x7ffb08395c52
    - setTessellationFactorScale:  : v20@0:8f16  imp=0x7ffb08395d22
    - setThreadgroupMemoryLength:offset:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffb083978ba
    - setTileBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb083978c0
    - setTileBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb083978c6
    - setTileBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb083978cc
    - setTileBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb083978d2
    - setTileSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb083978d8
    - setTileSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb083978e4
    - setTileSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb083978ea
    - setTileTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb083978f0
    - setTileTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb083978f6
    - setTriangleFillMode:  : v24@0:8Q16  imp=0x7ffb08394c15
    - setTriangleFrontFillMode:backFillMode:  : v32@0:8Q16Q24  imp=0x7ffb08394bfe
    - setVertexAmplificationCount:viewMappings:  : v32@0:8Q16r^{?=II}24  imp=0x7ffb08395302
    - setVertexAmplificationMode:value:  : v32@0:8Q16Q24  imp=0x7ffb083952fc
    - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb08393b7f
    - setVertexBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08393941
    - setVertexBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffb08393d6f
    - setVertexBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ffb08393c41
    - setVertexBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb083939db
    - setVertexBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb08393725
    - setVertexBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ffb08393df8
    - setVertexSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb0839409d
    - setVertexSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb08394146
    - setVertexSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb083941fd
    - setVertexSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb083940ce
    - setVertexTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08393ebc
    - setVertexTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08393fd0
    - setViewport:  : v64@0:8{?=dddddd}16  imp=0x7ffb0839431f
    - setViewports:count:  : v32@0:8r^{?=dddddd}16Q24  imp=0x7ffb08394884
    - textureBarrier  : v16@0:8  imp=0x7ffb08392c21
    - tileHeight  : Q16@0:8  imp=0x7ffb0839225a
    - tileWidth  : Q16@0:8  imp=0x7ffb08392252
    - updateFence:afterStages:  : v32@0:8@16Q24  imp=0x7ffb0839617f
    - useHeap:  : v24@0:8@16  imp=0x7ffb08396510
    - useHeaps:count:stages:  : v40@0:8r^@16Q24Q32  imp=0x7ffb08396664
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ffb0839641c
    - useResource:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ffb083965bd
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ffb083964b9
    - useResources:count:usage:stages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ffb083965d4
    - waitForFence:beforeStages:  : v32@0:8@16Q24  imp=0x7ffb083962de
    - initWithCommandBuffer:descriptor:  : @32@0:8@16@24  imp=0x7ffb0839b13f
    - drawMeshThreadgroups:  : v40@0:8{?=QQQ}16  imp=0x7ffb0839998a
    - drawMeshThreadgroupsWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ffb08399b23
    - drawMeshThreads:  : v40@0:8{?=QQQ}16  imp=0x7ffb08399cd0
    - amdMtl_MeshShaderInitialization  : v16@0:8  imp=0x7ffb0839876e
    - amdMtl_HWL_ComputeDispatch:pipelineState:rsrcMgr:threadgroupsPerGrid:threadsPerThreadgroup:indirectBuffer:indirectBufferOffset:numThreadPartial:perfStatsEnabled:tgMemLengths:  : v88@0:8c16@20^{BronzeRsrcMgrRec=(?={?=^{BronzeSRDMgrRec}^{BronzeSRDMgrRec}^{BronzeSRDMgrRec}^{BronzeSRDMgrRec}^{BronzeSRDMgrRec}^{BronzeSRDMgrRec}^{BronzeSRDMgrRec}^{BronzeSRDMgrRec}^{BronzeSRDMgrRec}^{BronzeSRDMgrRec}^{BronzeSRDMgrRec}}[0^{BronzeSRDMgrRec}])}28^{?=QQQ}36^{?=QQQ}44@52Q60^{?=QQQ}68c76r^I80  imp=0x7ffb0839a40e
    - amdMtl_MeshShaderDeInit  : v16@0:8  imp=0x7ffb08398861
    - dirtyTsQueryBuffer  : v16@0:8  imp=0x7ffb0839c5a2
    - drawEmulatedVertices  : v16@0:8  imp=0x7ffb08398f0e
    - drawMeshShaderEmulationCommon:  : v160@0:8{MeshShaderEmulationData={?=QQQ}{?=QQQ}{?=QQQ}@I{?=QQQ}iB{?=IIII}II}16  imp=0x7ffb08399893
    - executeMeshShaderEmulation:  : B160@0:8{MeshShaderEmulationData={?=QQQ}{?=QQQ}{?=QQQ}@I{?=QQQ}iB{?=IIII}II}16  imp=0x7ffb08398fb6
    - executeObjectShaderEmulation:  : B160@0:8{MeshShaderEmulationData={?=QQQ}{?=QQQ}{?=QQQ}@I{?=QQQ}iB{?=IIII}II}16  imp=0x7ffb08398ca6
    - getTimestampAtOffset:  : v24@0:8Q16  imp=0x7ffb0839c496
    - initializeMeshHeader:  : B24@0:8^{MeshShaderEmulationData={?=QQQ}{?=QQQ}{?=QQQ}@I{?=QQQ}iB{?=IIII}II}16  imp=0x7ffb0839890d
    - setDepthBoundsTestAMD:minDepth:maxDepth:  : v28@0:8B16f20f24  imp=0x7ffb08392a1f
    - setDepthTestMinBound:maxBound:  : v24@0:8f16f20  imp=0x7ffb08394afb
    - updateMeshHeader  : v16@0:8  imp=0x7ffb08398c06

## BronzeMtlRenderPipelineState : _MTLRenderPipelineState

- address: 0x7ffb43455230  ro: 0x7ffb41298b90
- instance size: 1208  ivar start: 152  flags: 0x4
  ivar m_members : {BronzeRenderPipelineStateMembersRec="renderPipelineHwCtxRegs"{BronzeRenderPipelineHwCtxRegsRec="CB_TARGET_MASK"(CB_TARGET_MASK="bitfields"{?="TARGET0_ENABLE"b4"TARGET1_ENABLE"b4"TARGET2_ENABLE"b4"TARGET3_ENABLE"b4"TARGET4_ENABLE"b4"TARGET5_ENABLE"b4"TARGET6_ENABLE"b4"TARGET7_ENABLE"b4}"bits"{?="TARGET0_ENABLE"b4"TARGET1_ENABLE"b4"TARGET2_ENABLE"b4"TARGET3_ENABLE"b4"TARGET4_ENABLE"b4"TARGET5_ENABLE"b4"TARGET6_ENABLE"b4"TARGET7_ENABLE"b4}"u32All"I"i32All"i"f32All"f)"CB_SHADER_MASK"(CB_SHADER_MASK="bitfields"{?="OUTPUT0_ENABLE"b4"OUTPUT1_ENABLE"b4"OUTPUT2_ENABLE"b4"OUTPUT3_ENABLE"b4"OUTPUT4_ENABLE"b4"OUTPUT5_ENABLE"b4"OUTPUT6_ENABLE"b4"OUTPUT7_ENABLE"b4}"bits"{?="OUTPUT0_ENABLE"b4"OUTPUT1_ENABLE"b4"OUTPUT2_ENABLE"b4"OUTPUT3_ENABLE"b4"OUTPUT4_ENABLE"b4"OUTPUT5_ENABLE"b4"OUTPUT6_ENABLE"b4"OUTPUT7_ENABLE"b4}"u32All"I"i32All"i"f32All"f)"CB_BLEND_CONTROL_MRT"[8(CB_BLEND0_CONTROL="bitfields"{?="COLOR_SRCBLEND"b5"COLOR_COMB_FCN"b3"COLOR_DESTBLEND"b5""b3"ALPHA_SRCBLEND"b5"ALPHA_COMB_FCN"b3"ALPHA_DESTBLEND"b5"SEPARATE_ALPHA_BLEND"b1"ENABLE"b1"DISABLE_ROP3"b1}"bits"{?="COLOR_SRCBLEND"b5"COLOR_COMB_FCN"b3"COLOR_DESTBLEND"b5""b3"ALPHA_SRCBLEND"b5"ALPHA_COMB_FCN"b3"ALPHA_DESTBLEND"b5"SEPARATE_ALPHA_BLEND"b1"ENABLE"b1"DISABLE_ROP3"b1}"u32All"I"i32All"i"f32All"f)]"CB_COLOR_CONTROL"(CB_COLOR_CONTROL="bitfields"{?="DISABLE_DUAL_QUAD__VI"b1""b2"DEGAMMA_ENABLE"b1"MODE"b3""b9"ROP3"b8""b8}"bits"{?="DISABLE_DUAL_QUAD__VI"b1""b2"DEGAMMA_ENABLE"b1"MODE"b3""b9"ROP3"b8""b8}"u32All"I"i32All"i"f32All"f)"DB_RENDER_OVERRIDE"(DB_RENDER_OVERRIDE="bitfields"{?="FORCE_HIZ_ENABLE"b2"FORCE_HIS_ENABLE0"b2"FORCE_HIS_ENABLE1"b2"FORCE_SHADER_Z_ORDER"b1"FAST_Z_DISABLE"b1"FAST_STENCIL_DISABLE"b1"NOOP_CULL_DISABLE"b1"FORCE_COLOR_KILL"b1"FORCE_Z_READ"b1"FORCE_STENCIL_READ"b1"FORCE_FULL_Z_RANGE"b2"FORCE_QC_SMASK_CONFLICT"b1"DISABLE_VIEWPORT_CLAMP"b1"IGNORE_SC_ZRANGE"b1"DISABLE_FULLY_COVERED"b1"FORCE_Z_LIMIT_SUMM"b2"MAX_TILES_IN_DTT"b5"DISABLE_TILE_RATE_TILES"b1"FORCE_Z_DIRTY"b1"FORCE_STENCIL_DIRTY"b1"FORCE_Z_VALID"b1"FORCE_STENCIL_VALID"b1"PRESERVE_COMPRESSION"b1}"bits"{?="FORCE_HIZ_ENABLE"b2"FORCE_HIS_ENABLE0"b2"FORCE_HIS_ENABLE1"b2"FORCE_SHADER_Z_ORDER"b1"FAST_Z_DISABLE"b1"FAST_STENCIL_DISABLE"b1"NOOP_CULL_DISABLE"b1"FORCE_COLOR_KILL"b1"FORCE_Z_READ"b1"FORCE_STENCIL_READ"b1"FORCE_FULL_Z_RANGE"b2"FORCE_QC_SMASK_CONFLICT"b1"DISABLE_VIEWPORT_CLAMP"b1"IGNORE_SC_ZRANGE"b1"DISABLE_FULLY_COVERED"b1"FORCE_Z_LIMIT_SUMM"b2"MAX_TILES_IN_DTT"b5"DISABLE_TILE_RATE_TILES"b1"FORCE_Z_DIRTY"b1"FORCE_STENCIL_DIRTY"b1"FORCE_Z_VALID"b1"FORCE_STENCIL_VALID"b1"PRESERVE_COMPRESSION"b1}"u32All"I"i32All"i"f32All"f)"DB_RENDER_OVERRIDE2"(DB_RENDER_OVERRIDE2="bitfields"{?="PARTIAL_SQUAD_LAUNCH_CONTROL"b2"PARTIAL_SQUAD_LAUNCH_COUNTDOWN"b3"DISABLE_ZMASK_EXPCLEAR_OPTIMIZATION"b1"DISABLE_SMEM_EXPCLEAR_OPTIMIZATION"b1"DISABLE_COLOR_ON_VALIDATION"b1"DECOMPRESS_Z_ON_FLUSH"b1"DISABLE_REG_SNOOP"b1"DEPTH_BOUNDS_HIER_DEPTH_DISABLE"b1"SEPARATE_HIZS_FUNC_ENABLE__CI__VI"b1"HIZ_ZFUNC__CI__VI"b3"HIS_SFUNC_FF__CI__VI"b3"HIS_SFUNC_BF__CI__VI"b3"PRESERVE_ZRANGE__CI__VI"b1"PRESERVE_SRESULTS__CI__VI"b1"DISABLE_FAST_PASS__CI__VI"b1""b8}"bits"{?="PARTIAL_SQUAD_LAUNCH_CONTROL"b2"PARTIAL_SQUAD_LAUNCH_COUNTDOWN"b3"DISABLE_ZMASK_EXPCLEAR_OPTIMIZATION"b1"DISABLE_SMEM_EXPCLEAR_OPTIMIZATION"b1"DISABLE_COLOR_ON_VALIDATION"b1"DECOMPRESS_Z_ON_FLUSH"b1"DISABLE_REG_SNOOP"b1"DEPTH_BOUNDS_HIER_DEPTH_DISABLE"b1"SEPARATE_HIZS_FUNC_ENABLE__CI__VI"b1"HIZ_ZFUNC__CI__VI"b3"HIS_SFUNC_FF__CI__VI"b3"HIS_SFUNC_BF__CI__VI"b3"PRESERVE_ZRANGE__CI__VI"b1"PRESERVE_SRESULTS__CI__VI"b1"DISABLE_FAST_PASS__CI__VI"b1""b8}"u32All"I"i32All"i"f32All"f)"DB_EQAA"(DB_EQAA="bitfields"{?="MAX_ANCHOR_SAMPLES"b3""b1"PS_ITER_SAMPLES"b3""b1"MASK_EXPORT_NUM_SAMPLES"b3""b1"ALPHA_TO_MASK_NUM_SAMPLES"b3""b1"HIGH_QUALITY_INTERSECTIONS"b1"INCOHERENT_EQAA_READS"b1"INTERPOLATE_COMP_Z"b1"INTERPOLATE_SRC_Z"b1"STATIC_ANCHOR_ASSOCIATIONS"b1"ALPHA_TO_MASK_EQAA_DISABLE"b1""b2"OVERRASTERIZATION_AMOUNT"b3"ENABLE_POSTZ_OVERRASTERIZATION"b1""b4}"bits"{?="MAX_ANCHOR_SAMPLES"b3""b1"PS_ITER_SAMPLES"b3""b1"MASK_EXPORT_NUM_SAMPLES"b3""b1"ALPHA_TO_MASK_NUM_SAMPLES"b3""b1"HIGH_QUALITY_INTERSECTIONS"b1"INCOHERENT_EQAA_READS"b1"INTERPOLATE_COMP_Z"b1"INTERPOLATE_SRC_Z"b1"STATIC_ANCHOR_ASSOCIATIONS"b1"ALPHA_TO_MASK_EQAA_DISABLE"b1""b2"OVERRASTERIZATION_AMOUNT"b3"ENABLE_POSTZ_OVERRASTERIZATION"b1""b4}"u32All"I"i32All"i"f32All"f)"DB_SHADER_CONTROL"(DB_SHADER_CONTROL="bitfields"{?="Z_EXPORT_ENABLE"b1"STENCIL_TEST_VAL_EXPORT_ENABLE"b1"STENCIL_OP_VAL_EXPORT_ENABLE"b1""b1"Z_ORDER"b2"KILL_ENABLE"b1"COVERAGE_TO_MASK_ENABLE"b1"MASK_EXPORT_ENABLE"b1"EXEC_ON_HIER_FAIL"b1"EXEC_ON_NOOP"b1"ALPHA_TO_MASK_DISABLE"b1"DEPTH_BEFORE_SHADER"b1"CONSERVATIVE_Z_EXPORT"b2"DUAL_QUAD_DISABLE__VI"b1""b16}"bits"{?="Z_EXPORT_ENABLE"b1"STENCIL_TEST_VAL_EXPORT_ENABLE"b1"STENCIL_OP_VAL_EXPORT_ENABLE"b1""b1"Z_ORDER"b2"KILL_ENABLE"b1"COVERAGE_TO_MASK_ENABLE"b1"MASK_EXPORT_ENABLE"b1"EXEC_ON_HIER_FAIL"b1"EXEC_ON_NOOP"b1"ALPHA_TO_MASK_DISABLE"b1"DEPTH_BEFORE_SHADER"b1"CONSERVATIVE_Z_EXPORT"b2"DUAL_QUAD_DISABLE__VI"b1""b16}"u32All"I"i32All"i"f32All"f)"VGT_TF_PARAM"(VGT_TF_PARAM="bitfields"{?="TYPE"b2"PARTITIONING"b3"TOPOLOGY"b3""b1"DEPRECATED"b1"NUM_DS_WAVES_PER_SIMD"b4"DISABLE_DONUTS"b1"RDREQ_POLICY__CI__VI"b2"DISTRIBUTION_MODE__VI"b2"MTYPE__VI"b2""b11}"bits"{?="TYPE"b2"PARTITIONING"b3"TOPOLOGY"b3""b1"DEPRECATED"b1"NUM_DS_WAVES_PER_SIMD"b4"DISABLE_DONUTS"b1"RDREQ_POLICY__CI__VI"b2"DISTRIBUTION_MODE__VI"b2"MTYPE__VI"b2""b11}"u32All"I"i32All"i"f32All"f)"DB_ALPHA_TO_MASK"(DB_ALPHA_TO_MASK="bitfields"{?="ALPHA_TO_MASK_ENABLE"b1""b7"ALPHA_TO_MASK_OFFSET0"b2"ALPHA_TO_MASK_OFFSET1"b2"ALPHA_TO_MASK_OFFSET2"b2"ALPHA_TO_MASK_OFFSET3"b2"OFFSET_ROUND"b1""b15}"bits"{?="ALPHA_TO_MASK_ENABLE"b1""b7"ALPHA_TO_MASK_OFFSET0"b2"ALPHA_TO_MASK_OFFSET1"b2"ALPHA_TO_MASK_OFFSET2"b2"ALPHA_TO_MASK_OFFSET3"b2"OFFSET_ROUND"b1""b15}"u32All"I"i32All"i"f32All"f)"PA_CL_VS_OUT_CNTL"(PA_CL_VS_OUT_CNTL="bitfields"{?="CLIP_DIST_ENA_0"b1"CLIP_DIST_ENA_1"b1"CLIP_DIST_ENA_2"b1"CLIP_DIST_ENA_3"b1"CLIP_DIST_ENA_4"b1"CLIP_DIST_ENA_5"b1"CLIP_DIST_ENA_6"b1"CLIP_DIST_ENA_7"b1"CULL_DIST_ENA_0"b1"CULL_DIST_ENA_1"b1"CULL_DIST_ENA_2"b1"CULL_DIST_ENA_3"b1"CULL_DIST_ENA_4"b1"CULL_DIST_ENA_5"b1"CULL_DIST_ENA_6"b1"CULL_DIST_ENA_7"b1"USE_VTX_POINT_SIZE"b1"USE_VTX_EDGE_FLAG"b1"USE_VTX_RENDER_TARGET_INDX"b1"USE_VTX_VIEWPORT_INDX"b1"USE_VTX_KILL_FLAG"b1"VS_OUT_MISC_VEC_ENA"b1"VS_OUT_CCDIST0_VEC_ENA"b1"VS_OUT_CCDIST1_VEC_ENA"b1"VS_OUT_MISC_SIDE_BUS_ENA"b1"USE_VTX_GS_CUT_FLAG"b1"USE_VTX_LINE_WIDTH__VI"b1""b5}"bits"{?="CLIP_DIST_ENA_0"b1"CLIP_DIST_ENA_1"b1"CLIP_DIST_ENA_2"b1"CLIP_DIST_ENA_3"b1"CLIP_DIST_ENA_4"b1"CLIP_DIST_ENA_5"b1"CLIP_DIST_ENA_6"b1"CLIP_DIST_ENA_7"b1"CULL_DIST_ENA_0"b1"CULL_DIST_ENA_1"b1"CULL_DIST_ENA_2"b1"CULL_DIST_ENA_3"b1"CULL_DIST_ENA_4"b1"CULL_DIST_ENA_5"b1"CULL_DIST_ENA_6"b1"CULL_DIST_ENA_7"b1"USE_VTX_POINT_SIZE"b1"USE_VTX_EDGE_FLAG"b1"USE_VTX_RENDER_TARGET_INDX"b1"USE_VTX_VIEWPORT_INDX"b1"USE_VTX_KILL_FLAG"b1"VS_OUT_MISC_VEC_ENA"b1"VS_OUT_CCDIST0_VEC_ENA"b1"VS_OUT_CCDIST1_VEC_ENA"b1"VS_OUT_MISC_SIDE_BUS_ENA"b1"USE_VTX_GS_CUT_FLAG"b1"USE_VTX_LINE_WIDTH__VI"b1""b5}"u32All"I"i32All"i"f32All"f)"PA_SC_AA_CONFIG"(PA_SC_AA_CONFIG="bitfields"{?="MSAA_NUM_SAMPLES"b3""b1"AA_MASK_CENTROID_DTMN"b1""b8"MAX_SAMPLE_DIST"b4""b3"MSAA_EXPOSED_SAMPLES"b3""b1"DETAIL_TO_EXPOSED_MODE"b2""b6}"bits"{?="MSAA_NUM_SAMPLES"b3""b1"AA_MASK_CENTROID_DTMN"b1""b8"MAX_SAMPLE_DIST"b4""b3"MSAA_EXPOSED_SAMPLES"b3""b1"DETAIL_TO_EXPOSED_MODE"b2""b6}"u32All"I"i32All"i"f32All"f)"PA_SC_AA_MASK_X0Y0_X1Y0"(PA_SC_AA_MASK_X0Y0_X1Y0="bitfields"{?="AA_MASK_X0Y0"b16"AA_MASK_X1Y0"b16}"bits"{?="AA_MASK_X0Y0"b16"AA_MASK_X1Y0"b16}"u32All"I"i32All"i"f32All"f)"PA_SC_AA_MASK_X0Y1_X1Y1"(PA_SC_AA_MASK_X0Y1_X1Y1="bitfields"{?="AA_MASK_X0Y1"b16"AA_MASK_X1Y1"b16}"bits"{?="AA_MASK_X0Y1"b16"AA_MASK_X1Y1"b16}"u32All"I"i32All"i"f32All"f)"VGT_PRIMITIVEID_EN"(VGT_PRIMITIVEID_EN="bitfields"{?="PRIMITIVEID_EN"b1"DISABLE_RESET_ON_EOI"b1""b30}"bits"{?="PRIMITIVEID_EN"b1"DISABLE_RESET_ON_EOI"b1""b30}"u32All"I"i32All"i"f32All"f)"VGT_REUSE_OFF"(VGT_REUSE_OFF="bitfields"{?="REUSE_OFF"b1""b31}"bits"{?="REUSE_OFF"b1""b31}"u32All"I"i32All"i"f32All"f)"VGT_HOS_MAX_TESS_LEVEL"(VGT_HOS_MAX_TESS_LEVEL="bitfields"{?="MAX_TESS"b32}"bits"{?="MAX_TESS"b32}"u32All"I"i32All"i"f32All"f)"VGT_HOS_MIN_TESS_LEVEL"(VGT_HOS_MIN_TESS_LEVEL="bitfields"{?="MIN_TESS"b32}"bits"{?="MIN_TESS"b32}"u32All"I"i32All"i"f32All"f)"VGT_TESS_DISTRIBUTION"(VGT_TESS_DISTRIBUTION__VI="bitfields"{?="ACCUM_ISOLINE"b8"ACCUM_TRI"b8"ACCUM_QUAD"b8"DONUT_SPLIT"b5"TRAP_SPLIT"b3}"bits"{?="ACCUM_ISOLINE"b8"ACCUM_TRI"b8"ACCUM_QUAD"b8"DONUT_SPLIT"b5"TRAP_SPLIT"b3}"u32All"I"i32All"i"f32All"f)"VGT_SHADER_STAGES_EN"(VGT_SHADER_STAGES_EN="bitfields"{?="LS_EN"b2"HS_EN"b1"ES_EN"b2"GS_EN"b1"VS_EN"b2"DYNAMIC_HS"b1"DISPATCH_DRAW_EN__VI"b1"DIS_DEALLOC_ACCUM_0__VI"b1"DIS_DEALLOC_ACCUM_1__VI"b1"VS_WAVE_ID_EN__VI"b1""b19}"bits"{?="LS_EN"b2"HS_EN"b1"ES_EN"b2"GS_EN"b1"VS_EN"b2"DYNAMIC_HS"b1"DISPATCH_DRAW_EN__VI"b1"DIS_DEALLOC_ACCUM_0__VI"b1"DIS_DEALLOC_ACCUM_1__VI"b1"VS_WAVE_ID_EN__VI"b1""b19}"u32All"I"i32All"i"f32All"f)"VGT_LS_HS_CONFIG"(VGT_LS_HS_CONFIG="bitfields"{?="NUM_PATCHES"b8"HS_NUM_INPUT_CP"b6"HS_NUM_OUTPUT_CP"b6""b12}"bits"{?="NUM_PATCHES"b8"HS_NUM_INPUT_CP"b6"HS_NUM_OUTPUT_CP"b6""b12}"u32All"I"i32All"i"f32All"f)"SPI_PS_INPUT_CNTL"[32(SPI_PS_INPUT_CNTL_0="bitfields"{?="OFFSET"b6""b2"DEFAULT_VAL"b2"FLAT_SHADE"b1""b2"CYL_WRAP"b4"PT_SPRITE_TEX"b1"DUP__CI__VI"b1"FP16_INTERP_MODE__VI"b1"USE_DEFAULT_ATTR1__VI"b1"DEFAULT_VAL_ATTR1__VI"b2"PT_SPRITE_TEX_ATTR1__VI"b1"ATTR0_VALID__VI"b1"ATTR1_VALID__VI"b1""b6}"bits"{?="OFFSET"b6""b2"DEFAULT_VAL"b2"FLAT_SHADE"b1""b2"CYL_WRAP"b4"PT_SPRITE_TEX"b1"DUP__CI__VI"b1"FP16_INTERP_MODE__VI"b1"USE_DEFAULT_ATTR1__VI"b1"DEFAULT_VAL_ATTR1__VI"b2"PT_SPRITE_TEX_ATTR1__VI"b1"ATTR0_VALID__VI"b1"ATTR1_VALID__VI"b1""b6}"u32All"I"i32All"i"f32All"f)]"SPI_VS_OUT_CONFIG"(SPI_VS_OUT_CONFIG="bitfields"{?=""b1"VS_EXPORT_COUNT"b5"VS_HALF_PACK"b1"VS_EXPORTS_FOG"b1"VS_OUT_FOG_VEC_ADDR"b5""b19}"bits"{?=""b1"VS_EXPORT_COUNT"b5"VS_HALF_PACK"b1"VS_EXPORTS_FOG"b1"VS_OUT_FOG_VEC_ADDR"b5""b19}"u32All"I"i32All"i"f32All"f)"SPI_PS_INPUT_ENA"(SPI_PS_INPUT_ENA="bitfields"{?="PERSP_SAMPLE_ENA"b1"PERSP_CENTER_ENA"b1"PERSP_CENTROID_ENA"b1"PERSP_PULL_MODEL_ENA"b1"LINEAR_SAMPLE_ENA"b1"LINEAR_CENTER_ENA"b1"LINEAR_CENTROID_ENA"b1"LINE_STIPPLE_TEX_ENA"b1"POS_X_FLOAT_ENA"b1"POS_Y_FLOAT_ENA"b1"POS_Z_FLOAT_ENA"b1"POS_W_FLOAT_ENA"b1"FRONT_FACE_ENA"b1"ANCILLARY_ENA"b1"SAMPLE_COVERAGE_ENA"b1"POS_FIXED_PT_ENA"b1""b16}"bits"{?="PERSP_SAMPLE_ENA"b1"PERSP_CENTER_ENA"b1"PERSP_CENTROID_ENA"b1"PERSP_PULL_MODEL_ENA"b1"LINEAR_SAMPLE_ENA"b1"LINEAR_CENTER_ENA"b1"LINEAR_CENTROID_ENA"b1"LINE_STIPPLE_TEX_ENA"b1"POS_X_FLOAT_ENA"b1"POS_Y_FLOAT_ENA"b1"POS_Z_FLOAT_ENA"b1"POS_W_FLOAT_ENA"b1"FRONT_FACE_ENA"b1"ANCILLARY_ENA"b1"SAMPLE_COVERAGE_ENA"b1"POS_FIXED_PT_ENA"b1""b16}"u32All"I"i32All"i"f32All"f)"SPI_PS_INPUT_ADDR"(SPI_PS_INPUT_ADDR="bitfields"{?="PERSP_SAMPLE_ENA"b1"PERSP_CENTER_ENA"b1"PERSP_CENTROID_ENA"b1"PERSP_PULL_MODEL_ENA"b1"LINEAR_SAMPLE_ENA"b1"LINEAR_CENTER_ENA"b1"LINEAR_CENTROID_ENA"b1"LINE_STIPPLE_TEX_ENA"b1"POS_X_FLOAT_ENA"b1"POS_Y_FLOAT_ENA"b1"POS_Z_FLOAT_ENA"b1"POS_W_FLOAT_ENA"b1"FRONT_FACE_ENA"b1"ANCILLARY_ENA"b1"SAMPLE_COVERAGE_ENA"b1"POS_FIXED_PT_ENA"b1""b16}"bits"{?="PERSP_SAMPLE_ENA"b1"PERSP_CENTER_ENA"b1"PERSP_CENTROID_ENA"b1"PERSP_PULL_MODEL_ENA"b1"LINEAR_SAMPLE_ENA"b1"LINEAR_CENTER_ENA"b1"LINEAR_CENTROID_ENA"b1"LINE_STIPPLE_TEX_ENA"b1"POS_X_FLOAT_ENA"b1"POS_Y_FLOAT_ENA"b1"POS_Z_FLOAT_ENA"b1"POS_W_FLOAT_ENA"b1"FRONT_FACE_ENA"b1"ANCILLARY_ENA"b1"SAMPLE_COVERAGE_ENA"b1"POS_FIXED_PT_ENA"b1""b16}"u32All"I"i32All"i"f32All"f)"SPI_INTERP_CONTROL_0"(SPI_INTERP_CONTROL_0="bitfields"{?="FLAT_SHADE_ENA"b1"PNT_SPRITE_ENA"b1"PNT_SPRITE_OVRD_X"b3"PNT_SPRITE_OVRD_Y"b3"PNT_SPRITE_OVRD_Z"b3"PNT_SPRITE_OVRD_W"b3"PNT_SPRITE_TOP_1"b1""b17}"bits"{?="FLAT_SHADE_ENA"b1"PNT_SPRITE_ENA"b1"PNT_SPRITE_OVRD_X"b3"PNT_SPRITE_OVRD_Y"b3"PNT_SPRITE_OVRD_Z"b3"PNT_SPRITE_OVRD_W"b3"PNT_SPRITE_TOP_1"b1""b17}"u32All"I"i32All"i"f32All"f)"SPI_PS_IN_CONTROL"(SPI_PS_IN_CONTROL="bitfields"{?="NUM_INTERP"b6"PARAM_GEN"b1"FOG_ADDR__SI"b7"BC_OPTIMIZE_DISABLE"b1"PASS_FOG_THROUGH_PS__SI"b1""b16}"bits"{?="NUM_INTERP"b6"PARAM_GEN"b1"FOG_ADDR__SI"b7"BC_OPTIMIZE_DISABLE"b1"PASS_FOG_THROUGH_PS__SI"b1""b16}"u32All"I"i32All"i"f32All"f)"SPI_BARYC_CNTL"(SPI_BARYC_CNTL="bitfields"{?="PERSP_CENTER_CNTL"b1""b3"PERSP_CENTROID_CNTL"b1""b3"LINEAR_CENTER_CNTL"b1""b3"LINEAR_CENTROID_CNTL"b1""b3"POS_FLOAT_LOCATION"b2""b2"POS_FLOAT_ULC"b1""b3"FRONT_FACE_ALL_BITS"b1""b7}"bits"{?="PERSP_CENTER_CNTL"b1""b3"PERSP_CENTROID_CNTL"b1""b3"LINEAR_CENTER_CNTL"b1""b3"LINEAR_CENTROID_CNTL"b1""b3"POS_FLOAT_LOCATION"b2""b2"POS_FLOAT_ULC"b1""b3"FRONT_FACE_ALL_BITS"b1""b7}"u32All"I"i32All"i"f32All"f)"SPI_TMPRING_SIZE"(SPI_TMPRING_SIZE="bitfields"{?="WAVES"b12"WAVESIZE"b13""b7}"bits"{?="WAVES"b12"WAVESIZE"b13""b7}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_POS_FORMAT"(SPI_SHADER_POS_FORMAT="bitfields"{?="POS0_EXPORT_FORMAT"b4"POS1_EXPORT_FORMAT"b4"POS2_EXPORT_FORMAT"b4"POS3_EXPORT_FORMAT"b4""b16}"bits"{?="POS0_EXPORT_FORMAT"b4"POS1_EXPORT_FORMAT"b4"POS2_EXPORT_FORMAT"b4"POS3_EXPORT_FORMAT"b4""b16}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_Z_FORMAT"(SPI_SHADER_Z_FORMAT="bitfields"{?="Z_EXPORT_FORMAT"b4""b28}"bits"{?="Z_EXPORT_FORMAT"b4""b28}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_COL_FORMAT"(SPI_SHADER_COL_FORMAT="bitfields"{?="COL0_EXPORT_FORMAT"b4"COL1_EXPORT_FORMAT"b4"COL2_EXPORT_FORMAT"b4"COL3_EXPORT_FORMAT"b4"COL4_EXPORT_FORMAT"b4"COL5_EXPORT_FORMAT"b4"COL6_EXPORT_FORMAT"b4"COL7_EXPORT_FORMAT"b4}"bits"{?="COL0_EXPORT_FORMAT"b4"COL1_EXPORT_FORMAT"b4"COL2_EXPORT_FORMAT"b4"COL3_EXPORT_FORMAT"b4"COL4_EXPORT_FORMAT"b4"COL5_EXPORT_FORMAT"b4"COL6_EXPORT_FORMAT"b4"COL7_EXPORT_FORMAT"b4}"u32All"I"i32All"i"f32All"f)}"renderPipelineHwShRegs"{BronzeRenderPipelineHwShRegsRec="SPI_SHADER_PGM_RSRC3_PS"(SPI_SHADER_PGM_RSRC3_PS__CI__VI="bitfields"{?="CU_EN"b16"WAVE_LIMIT"b6"LOCK_LOW_THRESHOLD"b4""b6}"bits"{?="CU_EN"b16"WAVE_LIMIT"b6"LOCK_LOW_THRESHOLD"b4""b6}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_LO_PS"(SPI_SHADER_PGM_LO_PS="bitfields"{?="MEM_BASE"b32}"bits"{?="MEM_BASE"b32}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_HI_PS"(SPI_SHADER_PGM_HI_PS="bitfields"{?="MEM_BASE"b8""b24}"bits"{?="MEM_BASE"b8""b24}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC1_PS"(SPI_SHADER_PGM_RSRC1_PS="bitfields"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"CU_GROUP_DISABLE"b1"CACHE_CTL__CI__VI"b3"CDBG_USER__CI__VI"b1""b3}"bits"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"CU_GROUP_DISABLE"b1"CACHE_CTL__CI__VI"b3"CDBG_USER__CI__VI"b1""b3}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC2_PS"(SPI_SHADER_PGM_RSRC2_PS="bitfields"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"WAVE_CNT_EN"b1"EXTRA_LDS_SIZE"b8"EXCP_EN"b9""b7}"bits"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"WAVE_CNT_EN"b1"EXTRA_LDS_SIZE"b8"EXCP_EN"b9""b7}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC3_VS"(SPI_SHADER_PGM_RSRC3_VS__CI__VI="bitfields"{?="CU_EN"b16"WAVE_LIMIT"b6"LOCK_LOW_THRESHOLD"b4""b6}"bits"{?="CU_EN"b16"WAVE_LIMIT"b6"LOCK_LOW_THRESHOLD"b4""b6}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_LATE_ALLOC_VS"(SPI_SHADER_LATE_ALLOC_VS__CI__VI="bitfields"{?="LIMIT"b6""b26}"bits"{?="LIMIT"b6""b26}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_LO_VS"(SPI_SHADER_PGM_LO_VS="bitfields"{?="MEM_BASE"b32}"bits"{?="MEM_BASE"b32}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_HI_VS"(SPI_SHADER_PGM_HI_VS="bitfields"{?="MEM_BASE"b8""b24}"bits"{?="MEM_BASE"b8""b24}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC1_VS"(SPI_SHADER_PGM_RSRC1_VS="bitfields"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"VGPR_COMP_CNT"b2"CU_GROUP_ENABLE"b1"CACHE_CTL__CI__VI"b3"CDBG_USER__CI__VI"b1""b1}"bits"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"VGPR_COMP_CNT"b2"CU_GROUP_ENABLE"b1"CACHE_CTL__CI__VI"b3"CDBG_USER__CI__VI"b1""b1}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC2_VS"(SPI_SHADER_PGM_RSRC2_VS="bitfields"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"OC_LDS_EN"b1"SO_BASE0_EN"b1"SO_BASE1_EN"b1"SO_BASE2_EN"b1"SO_BASE3_EN"b1"SO_EN"b1"EXCP_EN"b9""b2"DISPATCH_DRAW_EN__VI"b1""b7}"bits"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"OC_LDS_EN"b1"SO_BASE0_EN"b1"SO_BASE1_EN"b1"SO_BASE2_EN"b1"SO_BASE3_EN"b1"SO_EN"b1"EXCP_EN"b9""b2"DISPATCH_DRAW_EN__VI"b1""b7}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC3_HS"(SPI_SHADER_PGM_RSRC3_HS__CI__VI="bitfields"{?="WAVE_LIMIT"b6"LOCK_LOW_THRESHOLD"b4"GROUP_FIFO_DEPTH__VI"b6""b16}"bits"{?="WAVE_LIMIT"b6"LOCK_LOW_THRESHOLD"b4"GROUP_FIFO_DEPTH__VI"b6""b16}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_LO_HS"(SPI_SHADER_PGM_LO_HS="bitfields"{?="MEM_BASE"b32}"bits"{?="MEM_BASE"b32}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_HI_HS"(SPI_SHADER_PGM_HI_HS="bitfields"{?="MEM_BASE"b8""b24}"bits"{?="MEM_BASE"b8""b24}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC1_HS"(SPI_SHADER_PGM_RSRC1_HS="bitfields"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"CACHE_CTL__CI__VI"b3"CDBG_USER__CI__VI"b1""b4}"bits"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"CACHE_CTL__CI__VI"b3"CDBG_USER__CI__VI"b1""b4}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC2_HS"(SPI_SHADER_PGM_RSRC2_HS="bitfields"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"OC_LDS_EN"b1"TG_SIZE_EN"b1"EXCP_EN"b9""b14}"bits"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"OC_LDS_EN"b1"TG_SIZE_EN"b1"EXCP_EN"b9""b14}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC3_LS"(SPI_SHADER_PGM_RSRC3_LS__CI__VI="bitfields"{?="CU_EN"b16"WAVE_LIMIT"b6"LOCK_LOW_THRESHOLD"b4"GROUP_FIFO_DEPTH__VI"b6}"bits"{?="CU_EN"b16"WAVE_LIMIT"b6"LOCK_LOW_THRESHOLD"b4"GROUP_FIFO_DEPTH__VI"b6}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_LO_LS"(SPI_SHADER_PGM_LO_LS="bitfields"{?="MEM_BASE"b32}"bits"{?="MEM_BASE"b32}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_HI_LS"(SPI_SHADER_PGM_HI_LS="bitfields"{?="MEM_BASE"b8""b24}"bits"{?="MEM_BASE"b8""b24}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC1_LS"(SPI_SHADER_PGM_RSRC1_LS="bitfields"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"VGPR_COMP_CNT"b2"CACHE_CTL__CI__VI"b3"CDBG_USER__CI__VI"b1""b2}"bits"{?="VGPRS"b6"SGPRS"b4"PRIORITY"b2"FLOAT_MODE"b8"PRIV"b1"DX10_CLAMP"b1"DEBUG_MODE"b1"IEEE_MODE"b1"VGPR_COMP_CNT"b2"CACHE_CTL__CI__VI"b3"CDBG_USER__CI__VI"b1""b2}"u32All"I"i32All"i"f32All"f)"SPI_SHADER_PGM_RSRC2_LS"(SPI_SHADER_PGM_RSRC2_LS="bitfields"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"LDS_SIZE"b9"EXCP_EN"b9""b7}"bits"{?="SCRATCH_EN"b1"USER_SGPR"b5"TRAP_PRESENT"b1"LDS_SIZE"b9"EXCP_EN"b9""b7}"u32All"I"i32All"i"f32All"f)}"renderEncoderHwCfgRegs"{BronzeRenderEncoderHwCfgRegsRec="VGT_TF_RING_SIZE"(VGT_TF_RING_SIZE="bitfields"{?="SIZE"b16""b16}"bits"{?="SIZE"b16""b16}"u32All"I"i32All"i"f32All"f)"VGT_TF_MEMORY_BASE"(VGT_TF_MEMORY_BASE="bitfields"{?="BASE"b32}"bits"{?="BASE"b32}"u32All"I"i32All"i"f32All"f)"VGT_HS_OFFCHIP_PARAM"(VGT_HS_OFFCHIP_PARAM="bitfields"{?="OFFCHIP_BUFFERING"b9"OFFCHIP_GRANULARITY__CI__VI"b2""b21}"bits"{?="OFFCHIP_BUFFERING"b9"OFFCHIP_GRANULARITY__CI__VI"b2""b21}"u32All"I"i32All"i"f32All"f)}"hwScratchBufferSrd"(SI_HwVertexBufRsrcDescRec=""{?="SQ_BUF_RSRC_WORD0"(SQ_BUF_RSRC_WORD0="bitfields"{?="BASE_ADDRESS"b32}"bits"{?="BASE_ADDRESS"b32}"u32All"I"i32All"i"f32All"f)"SQ_BUF_RSRC_WORD1"(SQ_BUF_RSRC_WORD1="bitfields"{?="BASE_ADDRESS_HI"b16"STRIDE"b14"CACHE_SWIZZLE"b1"SWIZZLE_ENABLE"b1}"bits"{?="BASE_ADDRESS_HI"b16"STRIDE"b14"CACHE_SWIZZLE"b1"SWIZZLE_ENABLE"b1}"u32All"I"i32All"i"f32All"f)"SQ_BUF_RSRC_WORD2"(SQ_BUF_RSRC_WORD2="bitfields"{?="NUM_RECORDS"b32}"bits"{?="NUM_RECORDS"b32}"u32All"I"i32All"i"f32All"f)"SQ_BUF_RSRC_WORD3"(SQ_BUF_RSRC_WORD3="bitfields"{?="DST_SEL_X"b3"DST_SEL_Y"b3"DST_SEL_Z"b3"DST_SEL_W"b3"NUM_FORMAT"b3"DATA_FORMAT"b4"ELEMENT_SIZE"b2"INDEX_STRIDE"b2"ADD_TID_ENABLE"b1"ATC__CI__VI"b1"HASH_ENABLE"b1"HEAP"b1"MTYPE__CI__VI"b3"TYPE"b2}"bits"{?="DST_SEL_X"b3"DST_SEL_Y"b3"DST_SEL_Z"b3"DST_SEL_W"b3"NUM_FORMAT"b3"DATA_FORMAT"b4"ELEMENT_SIZE"b2"INDEX_STRIDE"b2"ADD_TID_ENABLE"b1"ATC__CI__VI"b1"HASH_ENABLE"b1"HEAP"b1"MTYPE__CI__VI"b3"TYPE"b2}"u32All"I"i32All"i"f32All"f)}"u32All"[4I])"rasterizationEnabled"b1"hasPixelShader"b1"msaaEnabled"b1"sampleRate"b3"numPsInputs"b8"sampleShadingUsed"b1"alphaToOneEnabled"b1"usesSampleCount"b1"usesSamplePos"b1"shaderWriteToRsrc"b1"useIndirectCmdBuffer"b1"maxVertexAmplificationCount"b4"vsUsesDrawLoop"b1"psUsesDrawLoop"b1"usesTess"b1"patchType"b1"tessCPIndexType"b2"usesPrimitiveId"b1"isRsrcIndexReserved"b1"partialRegKey"{?=""(?="u16All"S""{?="DX_RASTERIZATION_KILL"b1"MSAA_ENABLE"b1"PS_ITER_SAMPLE"b1"FORCE_DST_ALPHA_1"b1"unused"b12})}"PRIMGROUP_SIZE"I"ctxRegsId"I"cmdBufGpuAddr"Q"cmdBufGpuMem"^I"cmdBufDwords"I"maxPipelineChildren"I"dirtyResources"[10I]"readTextures"[10I]"hwShaderBuffers"[4@"MTLIOAccelResource"]"hwScratchBuffer"@"MTLIOAccelResource""constState"^{BronzeRsrcMgrConstStateRec}"tfBufDesc"(SI_HwVertexBufRsrcDescRec=""{?="SQ_BUF_RSRC_WORD0"(SQ_BUF_RSRC_WORD0="bitfields"{?="BASE_ADDRESS"b32}"bits"{?="BASE_ADDRESS"b32}"u32All"I"i32All"i"f32All"f)"SQ_BUF_RSRC_WORD1"(SQ_BUF_RSRC_WORD1="bitfields"{?="BASE_ADDRESS_HI"b16"STRIDE"b14"CACHE_SWIZZLE"b1"SWIZZLE_ENABLE"b1}"bits"{?="BASE_ADDRESS_HI"b16"STRIDE"b14"CACHE_SWIZZLE"b1"SWIZZLE_ENABLE"b1}"u32All"I"i32All"i"f32All"f)"SQ_BUF_RSRC_WORD2"(SQ_BUF_RSRC_WORD2="bitfields"{?="NUM_RECORDS"b32}"bits"{?="NUM_RECORDS"b32}"u32All"I"i32All"i"f32All"f)"SQ_BUF_RSRC_WORD3"(SQ_BUF_RSRC_WORD3="bitfields"{?="DST_SEL_X"b3"DST_SEL_Y"b3"DST_SEL_Z"b3"DST_SEL_W"b3"NUM_FORMAT"b3"DATA_FORMAT"b4"ELEMENT_SIZE"b2"INDEX_STRIDE"b2"ADD_TID_ENABLE"b1"ATC__CI__VI"b1"HASH_ENABLE"b1"HEAP"b1"MTYPE__CI__VI"b3"TYPE"b2}"bits"{?="DST_SEL_X"b3"DST_SEL_Y"b3"DST_SEL_Z"b3"DST_SEL_W"b3"NUM_FORMAT"b3"DATA_FORMAT"b4"ELEMENT_SIZE"b2"INDEX_STRIDE"b2"ADD_TID_ENABLE"b1"ATC__CI__VI"b1"HASH_ENABLE"b1"HEAP"b1"MTYPE__CI__VI"b3"TYPE"b2}"u32All"I"i32All"i"f32All"f)}"u32All"[4I])"tfOffChipLdsBufDesc"(SI_HwVertexBufRsrcDescRec=""{?="SQ_BUF_RSRC_WORD0"(SQ_BUF_RSRC_WORD0="bitfields"{?="BASE_ADDRESS"b32}"bits"{?="BASE_ADDRESS"b32}"u32All"I"i32All"i"f32All"f)"SQ_BUF_RSRC_WORD1"(SQ_BUF_RSRC_WORD1="bitfields"{?="BASE_ADDRESS_HI"b16"STRIDE"b14"CACHE_SWIZZLE"b1"SWIZZLE_ENABLE"b1}"bits"{?="BASE_ADDRESS_HI"b16"STRIDE"b14"CACHE_SWIZZLE"b1"SWIZZLE_ENABLE"b1}"u32All"I"i32All"i"f32All"f)"SQ_BUF_RSRC_WORD2"(SQ_BUF_RSRC_WORD2="bitfields"{?="NUM_RECORDS"b32}"bits"{?="NUM_RECORDS"b32}"u32All"I"i32All"i"f32All"f)"SQ_BUF_RSRC_WORD3"(SQ_BUF_RSRC_WORD3="bitfields"{?="DST_SEL_X"b3"DST_SEL_Y"b3"DST_SEL_Z"b3"DST_SEL_W"b3"NUM_FORMAT"b3"DATA_FORMAT"b4"ELEMENT_SIZE"b2"INDEX_STRIDE"b2"ADD_TID_ENABLE"b1"ATC__CI__VI"b1"HASH_ENABLE"b1"HEAP"b1"MTYPE__CI__VI"b3"TYPE"b2}"bits"{?="DST_SEL_X"b3"DST_SEL_Y"b3"DST_SEL_Z"b3"DST_SEL_W"b3"NUM_FORMAT"b3"DATA_FORMAT"b4"ELEMENT_SIZE"b2"INDEX_STRIDE"b2"ADD_TID_ENABLE"b1"ATC__CI__VI"b1"HASH_ENABLE"b1"HEAP"b1"MTYPE__CI__VI"b3"TYPE"b2}"u32All"I"i32All"i"f32All"f)}"u32All"[4I])"constUserDataRegs"[4{?="validMask"S"unused"S"regs"[16I]}]"psoMemBuf"{AMDPPMemBlockRec=""(?="host"^{AMDPPMemObjRec}"hostHeader"^{AMDPPMemObjHeaderRec})"offset"I"dataSize"I"prev"^{AMDPPMemBlockRec}"next"^{AMDPPMemBlockRec}}"traceData"^{AMD_MtlRgpPipeline}"vertexVariant"@"BronzeGfxMtlFunctionVariant""fragmentVariant"@"BronzeGfxMtlFunctionVariant""libs"{vector<AMD_MTLLibrary *, std::allocator<AMD_MTLLibrary *>>="__begin_"^@"__end_"^@"__end_cap_"{__compressed_pair<AMD_MTLLibrary **, std::allocator<AMD_MTLLibrary *>>="__value_"^@}}"psoAllocatedSize"Q"rsrcIndex"Q"isaMD5HashVS"[2Q]"isaMD5HashPS"[2Q]"ilFunctionNameVS"[32c]"ilFunctionNamePS"[32c]} @ 152 (size 1056)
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
  instance methods (12):
    - dealloc  : v16@0:8  imp=0x7ffb0835288e
    - .cxx_destruct  : v16@0:8  imp=0x7ffb08354cd9
    - .cxx_construct  : @16@0:8  imp=0x7ffb08354d04
    - uniqueIdentifier  : Q16@0:8  imp=0x7ffb08354c17
    - allocatedSize  : Q16@0:8  imp=0x7ffb08354c63
    - newFragmentShaderDebugInfo  : @16@0:8  imp=0x7ffb08354c52
    - newVertexShaderDebugInfo  : @16@0:8  imp=0x7ffb08354c41
    - pipelineBinaries  : @16@0:8  imp=0x7ffb08354c78
    - resourceIndex  : Q16@0:8  imp=0x7ffb08354c2c
    - initWithDevice:meshRenderPipelineStateDescriptor:objectThreadExecutionWidth:meshThreadExecutionWidth:  : @48@0:8@16@24Q32Q40  imp=0x7ffb08354bf2
    - initWithDevice:pipelineStateDescriptor:vertexVariant:fragmentVariant:  : @48@0:8@16@24@32@40  imp=0x7ffb08352b2e
    - initWithDevice:pipelineStateDescriptor:objectVariant:meshVariant:  : @48@0:8@16@24@32@40  imp=0x7ffb08354bcd

## BronzeMtlSampler : _MTLSamplerState

- address: 0x7ffb434553c0  ro: 0x7ffb4129a520
- instance size: 72  ivar start: 48  flags: 0x0
  ivar m_samplerConsts : (SI_HwTexImgSampDescRec=""{?="SQ_IMG_SAMP_WORD0"(SQ_IMG_SAMP_WORD0="bitfields"{?="CLAMP_X"b3"CLAMP_Y"b3"CLAMP_Z"b3"MAX_ANISO_RATIO"b3"DEPTH_COMPARE_FUNC"b3"FORCE_UNNORMALIZED"b1"ANISO_THRESHOLD"b3"MC_COORD_TRUNC"b1"FORCE_DEGAMMA"b1"ANISO_BIAS"b6"TRUNC_COORD"b1"DISABLE_CUBE_WRAP"b1"FILTER_MODE"b2"COMPAT_MODE__VI"b1}"bits"{?="CLAMP_X"b3"CLAMP_Y"b3"CLAMP_Z"b3"MAX_ANISO_RATIO"b3"DEPTH_COMPARE_FUNC"b3"FORCE_UNNORMALIZED"b1"ANISO_THRESHOLD"b3"MC_COORD_TRUNC"b1"FORCE_DEGAMMA"b1"ANISO_BIAS"b6"TRUNC_COORD"b1"DISABLE_CUBE_WRAP"b1"FILTER_MODE"b2"COMPAT_MODE__VI"b1}"u32All"I"i32All"i"f32All"f)"SQ_IMG_SAMP_WORD1"(SQ_IMG_SAMP_WORD1="bitfields"{?="MIN_LOD"b12"MAX_LOD"b12"PERF_MIP"b4"PERF_Z"b4}"bits"{?="MIN_LOD"b12"MAX_LOD"b12"PERF_MIP"b4"PERF_Z"b4}"u32All"I"i32All"i"f32All"f)"SQ_IMG_SAMP_WORD2"(SQ_IMG_SAMP_WORD2="bitfields"{?="LOD_BIAS"b14"LOD_BIAS_SEC"b6"XY_MAG_FILTER"b2"XY_MIN_FILTER"b2"Z_FILTER"b2"MIP_FILTER"b2"MIP_POINT_PRECLAMP"b1"DISABLE_LSB_CEIL"b1"FILTER_PREC_FIX"b1"ANISO_OVERRIDE__VI"b1}"bits"{?="LOD_BIAS"b14"LOD_BIAS_SEC"b6"XY_MAG_FILTER"b2"XY_MIN_FILTER"b2"Z_FILTER"b2"MIP_FILTER"b2"MIP_POINT_PRECLAMP"b1"DISABLE_LSB_CEIL"b1"FILTER_PREC_FIX"b1"ANISO_OVERRIDE__VI"b1}"u32All"I"i32All"i"f32All"f)"SQ_IMG_SAMP_WORD3"(SQ_IMG_SAMP_WORD3="bitfields"{?="BORDER_COLOR_PTR"b12""b18"BORDER_COLOR_TYPE"b2}"bits"{?="BORDER_COLOR_PTR"b12""b18"BORDER_COLOR_TYPE"b2}"u32All"I"i32All"i"f32All"f)}"u32All"[4I]) @ 48 (size 16)
  ivar rsrcIndex : Q @ 64 (size 8)
  property uniqueIdentifier : TQ,R
  instance methods (3):
    - uniqueIdentifier  : Q16@0:8  imp=0x7ffb08382bd5
    - resourceIndex  : Q16@0:8  imp=0x7ffb08382be6
    - initWithDevice:samplerDescriptor:  : @32@0:8@16@24  imp=0x7ffb08382820

## BronzeMtlTexture : MTLIOAccelTexture

- address: 0x7ffb43455550  ro: 0x7ffb4129cf78
- instance size: 624  ivar start: 536  flags: 0x0
  ivar m_members : {BronzeTextureMembersRec="mipHeaders"^{ATIMipmapBufferHeader}"atiFormat"b8"numLevels"b5"samplesLog2"b3"hasStencilMipHeaders"b1"sRGB"b1"isTexView"b1"canDeferExpand"b1"expandOnTexBind"b1"stencilMipHeaderIdx"b5"shaderRead"b1"shaderWrite"b1"renderTarget"b1"pixelFormatView"b1"is24to32f"b1"canDeferSync"b1"isCube"b1"isCubeArray"b1"stencilOnlySupport"b1"isRsrcIndexReserved"b1"isShared"b1"reserved"b27"viewBaseSlice"S"viewLastSlice"S"viewBaseLevel"S"viewLastLevel"S"numBaseLevels"S"numBaseSlices"S"baseSwizzle"S"renderTargetId"S"mgr"^{BronzeCompressionMgrRec}"apiLayerData"^v"hTileInfo"^{BronzeTextureHTileInfoRec}"dccInfo"^{BronzeTextureDccInfoRec}"cMaskInfo"^{BronzeTextureCMaskInfoRec}"fMaskInfo"^{BronzeTextureFMaskInfoRec}"rsrcIndex"Q} @ 536 (size 88)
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
  instance methods (24):
    - dealloc  : v16@0:8  imp=0x7ffb083a1b33
    - uniqueIdentifier  : Q16@0:8  imp=0x7ffb083a4c9a
    - getBytes:bytesPerRow:bytesPerImage:fromRegion:mipmapLevel:slice:  : v104@0:8^v16Q24Q32{?={?=QQQ}{?=QQQ}}40Q88Q96  imp=0x7ffb083a3fd7
    - getBytes:bytesPerRow:fromRegion:mipmapLevel:  : v88@0:8^v16Q24{?={?=QQQ}{?=QQQ}}32Q80  imp=0x7ffb083a4291
    - isSparse  : c16@0:8  imp=0x7ffb083a4cbe
    - newTextureViewWithPixelFormat:  : @24@0:8Q16  imp=0x7ffb083a4a00
    - newTextureViewWithPixelFormat:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ffb083a4a36
    - newTextureViewWithPixelFormat:textureType:levels:slices:  : @64@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48  imp=0x7ffb083a4b0b
    - newTextureViewWithPixelFormat:textureType:levels:slices:resourceIndex:  : @72@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48Q64  imp=0x7ffb083a4a78
    - newTextureViewWithPixelFormat:textureType:levels:slices:swizzle:  : @68@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48{?=CCCC}64  imp=0x7ffb083a4b9e
    - newTextureViewWithPixelFormat:textureType:levels:slices:swizzle:resourceIndex:  : @76@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48{?=CCCC}64Q68  imp=0x7ffb083a4c1c
    - replaceRegion:mipmapLevel:slice:withBytes:bytesPerRow:bytesPerImage:  : v104@0:8{?={?=QQQ}{?=QQQ}}16Q64Q72r^v80Q88Q96  imp=0x7ffb083a44e1
    - replaceRegion:mipmapLevel:withBytes:bytesPerRow:  : v88@0:8{?={?=QQQ}{?=QQQ}}16Q64r^v72Q80  imp=0x7ffb083a47b3
    - resourceIndex  : Q16@0:8  imp=0x7ffb083a4cac
    - setPurgeableState:  : Q24@0:8Q16  imp=0x7ffb083a1cf3
    - initWithHeap:resource:offset:length:device:descriptor:  : @64@0:8@16@24Q32Q40@48@56  imp=0x7ffb083a5fa4
    - initWithTexture:pixelFormat:resourceIndex:  : @40@0:8@16Q24Q32  imp=0x7ffb083a4cc6
    - initWithTexture:pixelFormat:textureType:levels:slices:swizzle:resourceIndex:  : @84@0:8@16Q24Q32{_NSRange=QQ}40{_NSRange=QQ}56{?=CCCC}72Q76  imp=0x7ffb083a540d
    - initIOAccelSurfaceBufferWithDevice:surface:buffer:  : @40@0:8@16Q24Q32  imp=0x7ffb083a6ce3
    - initIOSurfaceWithDevice:descriptor:iosurface:plane:field:  : @48@0:8@16@24^{__IOSurface=}32I40I44  imp=0x7ffb083a695f
    - initInternalWithDevice:descriptor:  : @32@0:8@16@24  imp=0x7ffb083a59bc
    - initShareableWithDevice:descriptor:iosurface:plane:field:  : @48@0:8@16@24^{__IOSurface=}32I40I44  imp=0x7ffb083a641c
    - initTiledWithBuffer:descriptor:offset:rowBytes:  : @40@0:8@16@24I32I36  imp=0x7ffb083a7371
    - initWithBuffer:descriptor:offset:rowBytes:  : @40@0:8@16@24I32I36  imp=0x7ffb083a6ea7

## Bronze_MtlVideoCmdEncoder : _MTLCommandEncoder

- address: 0x7ffb434557d0  ro: 0x7ffb4129e070
- instance size: 240  ivar start: 120  flags: 0x0
  ivar m_members : {BronzeVideoCmdEncoderMembersRec="cmdBuffer"@"BronzeMtlCmdBuffer""hwCmdBufInfo"^{BronzeCmdBufInfoRec}"currentResources"[4{BronzeResourceBindInfoRec="rsrc"@"MTLIOAccelResource""index"I"usageFlags"I}]"imageWidth"I"imageHeight"I"sessionId"I"feedBackIndex"I"qp"I"frameNumber"I"searchRangeX"I"searchRangeY"I"motionEstimationBuffer"@"MTLIOAccelResource"} @ 120 (size 120)
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (7):
    - dealloc  : v16@0:8  imp=0x7ffb083d3bb5
    - endEncoding  : v16@0:8  imp=0x7ffb083d3b71
    - generateMotionVectorsForTexture:previousTexture:resultBuffer:bufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ffb083d3435
    - setMotionEstimationPipeline:  : v24@0:8@16  imp=0x7ffb083d33e9
    - updateFence:  : v24@0:8@16  imp=0x7ffb083d3b10
    - waitForFence:  : v24@0:8@16  imp=0x7ffb083d3adc
    - initWithCommandBuffer:  : @24@0:8@16  imp=0x7ffb083d3251

## SIAmdMtlDevDriverControl : NSObject

- address: 0x7ffb434556e0  ro: 0x7ffb4129d3f0
- instance size: 16  ivar start: 8  flags: 0x0
  ivar devDriver : ^{AMDMtlDevDriver={Device=@^{BronzeDeviceMembersRec}}{os_unfair_lock_s=I}@@@idIB} @ 8 (size 8)
  instance methods (3):
    - init  : @16@0:8  imp=0x7ffb083cbebe
    - applicationWillTerminate:  : v24@0:8@16  imp=0x7ffb083cbf3b
    - setGPU:clockMode:withReply:  : v40@0:8@16@24@?32  imp=0x7ffb083cbfe6

## SIAmdMtlRtLeakBufferDealloc : NSObject

- address: 0x7ffb434559b0  ro: 0x7ffb4129f4e8
- instance size: 24  ivar start: 8  flags: 0x0
  ivar ptr : ^v @ 8 (size 8)
  ivar len : Q @ 16 (size 8)
  instance methods (1):
    - dealloc  : v16@0:8  imp=0x7ffb083d9c26

# Protocols

## AmdCLKSPIPrivateDevice
  required_instance (5):
      - getAMDMtlClkScale:memClkScale:  : v32@0:8^f16^f24  imp=0x7ffb084926f0
      - queryAMDMtlClk  : i16@0:8  imp=0x7ffb084926fc
      - queryAMDMtlClkCaps  : @16@0:8  imp=0x7ffb08492708
      - setAMDMtlClk:  : B20@0:8i16  imp=0x7ffb08492714
      - setDefaultAMDMtlClk  : B16@0:8  imp=0x7ffb08492720

## AmdDevDriverSPIPrivateDevice
  required_instance (1):
      - queryGpuInfo  : @16@0:8  imp=0x7ffb08492738

## AmdPrivateCommandBuffer
  required_instance (1):
      - setQueryBuffer:  : v24@0:8@16  imp=0x7ffb08492750

## AmdPrivateCommandEncoder
  required_instance (2):
      - dirtyTsQueryBuffer  : v16@0:8  imp=0x7ffb08492768
      - getTimestampAtOffset:  : v24@0:8Q16  imp=0x7ffb08492774

## AmdPrivateDevice
  required_instance (1):
      - getTimestampFrequency  : Q16@0:8  imp=0x7ffb08492788

## MTLAllocation
  required_instance (1):
      - allocatedSize  : Q16@0:8  imp=0x7ffb084927a0
  property allocatedSize : TQ,R

## MTLBlitCommandEncoder
  required_instance (23):
      - synchronizeTexture:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ffb084927b8
      - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v120@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96  imp=0x7ffb084927c4
      - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:options:  : v128@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96Q120  imp=0x7ffb084927d0
      - copyFromBuffer:sourceOffset:toBuffer:destinationOffset:size:  : v56@0:8@16Q24@32Q40Q48  imp=0x7ffb084927dc
      - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:  : v120@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112  imp=0x7ffb084927e8
      - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:options:  : v128@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112Q120  imp=0x7ffb084927f4
      - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v136@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112  imp=0x7ffb08492800
      - copyFromTexture:sourceSlice:sourceLevel:toTexture:destinationSlice:destinationLevel:sliceCount:levelCount:  : v80@0:8@16Q24Q32@40Q48Q56Q64Q72  imp=0x7ffb0849280c
      - copyFromTexture:toTexture:  : v32@0:8@16@24  imp=0x7ffb08492818
      - copyIndirectCommandBuffer:sourceRange:destination:destinationIndex:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ffb08492824
      - fillBuffer:range:value:  : v44@0:8@16{_NSRange=QQ}24C40  imp=0x7ffb08492830
      - generateMipmapsForTexture:  : v24@0:8@16  imp=0x7ffb0849283c
      - optimizeContentsForCPUAccess:  : v24@0:8@16  imp=0x7ffb08492848
      - optimizeContentsForCPUAccess:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ffb08492854
      - optimizeContentsForGPUAccess:  : v24@0:8@16  imp=0x7ffb08492860
      - optimizeContentsForGPUAccess:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ffb0849286c
      - optimizeIndirectCommandBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb08492878
      - resetCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb08492884
      - resolveCounters:inRange:destinationBuffer:destinationOffset:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ffb08492890
      - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb0849289c
      - synchronizeResource:  : v24@0:8@16  imp=0x7ffb084928a8
      - updateFence:  : v24@0:8@16  imp=0x7ffb084928b4
      - waitForFence:  : v24@0:8@16  imp=0x7ffb084928c0
  optional_instance (2):
      - getTextureAccessCounters:region:mipLevel:slice:resetCounters:countersBuffer:countersBufferOffset:  : v108@0:8@16{?={?=QQQ}{?=QQQ}}24Q72Q80c88@92Q100  imp=0x7ffb084960d8
      - resetTextureAccessCounters:region:mipLevel:slice:  : v88@0:8@16{?={?=QQQ}{?=QQQ}}24Q72Q80  imp=0x7ffb084960e4

## MTLBuffer
  required_instance (9):
      - length  : Q16@0:8  imp=0x7ffb084928d8
      - didModifyRange:  : v32@0:8{_NSRange=QQ}16  imp=0x7ffb084928e4
      - addDebugMarker:range:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb084928f0
      - contents  : ^v16@0:8  imp=0x7ffb084928fc
      - gpuAddress  : Q16@0:8  imp=0x7ffb08492908
      - newRemoteBufferViewForDevice:  : @24@0:8@16  imp=0x7ffb08492914
      - newTextureWithDescriptor:offset:bytesPerRow:  : @40@0:8@16Q24Q32  imp=0x7ffb08492920
      - remoteStorageBuffer  : @16@0:8  imp=0x7ffb0849292c
      - removeAllDebugMarkers  : v16@0:8  imp=0x7ffb08492938
  property length : TQ,R
  property remoteStorageBuffer : T@"<MTLBuffer>",R
  property gpuAddress : TQ,R

## MTLCommandBuffer
  required_instance (39):
      - error  : @16@0:8  imp=0x7ffb08492950
      - GPUStartTime  : d16@0:8  imp=0x7ffb0849295c
      - enqueue  : v16@0:8  imp=0x7ffb08492968
      - kernelStartTime  : d16@0:8  imp=0x7ffb08492974
      - pushDebugGroup:  : v24@0:8@16  imp=0x7ffb08492980
      - GPUEndTime  : d16@0:8  imp=0x7ffb0849298c
      - accelerationStructureCommandEncoder  : @16@0:8  imp=0x7ffb08492998
      - accelerationStructureCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb084929a4
      - addCompletedHandler:  : v24@0:8@?16  imp=0x7ffb084929b0
      - addScheduledHandler:  : v24@0:8@?16  imp=0x7ffb084929bc
      - blitCommandEncoder  : @16@0:8  imp=0x7ffb084929c8
      - blitCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb084929d4
      - commandQueue  : @16@0:8  imp=0x7ffb084929e0
      - commit  : v16@0:8  imp=0x7ffb084929ec
      - computeCommandEncoder  : @16@0:8  imp=0x7ffb084929f8
      - computeCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb08492a04
      - computeCommandEncoderWithDispatchType:  : @24@0:8Q16  imp=0x7ffb08492a10
      - device  : @16@0:8  imp=0x7ffb08492a1c
      - encodeSignalEvent:value:  : v32@0:8@16Q24  imp=0x7ffb08492a28
      - encodeWaitForEvent:value:  : v32@0:8@16Q24  imp=0x7ffb08492a34
      - errorOptions  : Q16@0:8  imp=0x7ffb08492a40
      - kernelEndTime  : d16@0:8  imp=0x7ffb08492a4c
      - label  : @16@0:8  imp=0x7ffb08492a58
      - logs  : @16@0:8  imp=0x7ffb08492a64
      - parallelRenderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb08492a70
      - popDebugGroup  : v16@0:8  imp=0x7ffb08492a7c
      - presentDrawable:  : v24@0:8@16  imp=0x7ffb08492a88
      - presentDrawable:afterMinimumDuration:  : v32@0:8@16d24  imp=0x7ffb08492a94
      - presentDrawable:atTime:  : v32@0:8@16d24  imp=0x7ffb08492aa0
      - renderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb08492aac
      - resourceStateCommandEncoder  : @16@0:8  imp=0x7ffb08492ab8
      - resourceStateCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ffb08492ac4
      - retainedReferences  : c16@0:8  imp=0x7ffb08492ad0
      - setLabel:  : v24@0:8@16  imp=0x7ffb08492adc
      - status  : Q16@0:8  imp=0x7ffb08492ae8
      - useResidencySet:  : v24@0:8@16  imp=0x7ffb08492af4
      - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ffb08492b00
      - waitUntilCompleted  : v16@0:8  imp=0x7ffb08492b0c
      - waitUntilScheduled  : v16@0:8  imp=0x7ffb08492b18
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
      - deadlineProfile  : @16@0:8  imp=0x7ffb08492b30
      - addPurgedHeap:  : v24@0:8@16  imp=0x7ffb08492b3c
      - addPurgedResource:  : v24@0:8@16  imp=0x7ffb08492b48
      - commitAndWaitUntilSubmittedWithDeadline:  : c24@0:8Q16  imp=0x7ffb08492b54
      - commitWithDeadline:  : v24@0:8Q16  imp=0x7ffb08492b60
      - encodeConditionalAbortEvent:  : v24@0:8@16  imp=0x7ffb08492b6c
      - encodeDashboardFinalizeForResourceGroup:dashboard:value:forIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb08492b78
      - encodeDashboardFinalizeForResourceGroup:dashboard:values:indices:count:  : v56@0:8@16Q24r^Q32r^Q40Q48  imp=0x7ffb08492b84
      - encodeDashboardTagForResourceGroup:  : v24@0:8@16  imp=0x7ffb08492b90
      - encodeSignalEvent:value:agentMask:  : v40@0:8@16Q24Q32  imp=0x7ffb08492b9c
      - isProfilingEnabled  : c16@0:8  imp=0x7ffb08492ba8
      - presentDrawable:options:  : v32@0:8@16@24  imp=0x7ffb08492bb4
      - profilingResults  : @16@0:8  imp=0x7ffb08492bc0
      - setLogs:  : v24@0:8@16  imp=0x7ffb08492bcc
      - setProfilingEnabled:  : v20@0:8c16  imp=0x7ffb08492bd8
      - setResponsibleTaskIDs:count:  : v28@0:8r^I16I24  imp=0x7ffb08492be4
      - setSharedIndirectionTable:  : v20@0:8c16  imp=0x7ffb08492bf0
      - sharedIndirectionTable  : c16@0:8  imp=0x7ffb08492bfc
      - userDictionary  : @16@0:8  imp=0x7ffb08492c08
  optional_instance (32):
      - GPUStartTime  : d16@0:8  imp=0x7ffb084960f8
      - kernelStartTime  : d16@0:8  imp=0x7ffb08496104
      - setPrivateData:  : v24@0:8@16  imp=0x7ffb08496110
      - GPUEndTime  : d16@0:8  imp=0x7ffb0849611c
      - doCorruptCBSPI:  : v20@0:8i16  imp=0x7ffb08496128
      - commitAndHold  : v16@0:8  imp=0x7ffb08496134
      - commitAndWaitUntilSubmitted  : c16@0:8  imp=0x7ffb08496140
      - computeCommandEncoderWithDispatchType:substreamCount:  : @28@0:8Q16I24  imp=0x7ffb0849614c
      - configWithCommandBufferDescriptor:  : v24@0:8@16  imp=0x7ffb08496158
      - debugBufferContentsWithLength:  : ^v24@0:8^Q16  imp=0x7ffb08496164
      - debugCommandEncoder  : @16@0:8  imp=0x7ffb08496170
      - dropResourceGroups:count:  : v32@0:8r^@16Q24  imp=0x7ffb0849617c
      - encodeCacheHintFinalize:resourceGroups:count:  : v40@0:8Q16r^@24Q32  imp=0x7ffb08496188
      - encodeCacheHintTag:resourceGroups:count:  : v40@0:8Q16r^@24Q32  imp=0x7ffb08496194
      - encodeSignalEventScheduled:value:  : v32@0:8@16Q24  imp=0x7ffb084961a0
      - encodeWaitForEvent:value:timeout:  : v36@0:8@16Q24I32  imp=0x7ffb084961ac
      - getListIndex  : Q16@0:8  imp=0x7ffb084961b8
      - globalTraceObjectID  : Q16@0:8  imp=0x7ffb084961c4
      - kernelEndTime  : d16@0:8  imp=0x7ffb084961d0
      - privateData  : @16@0:8  imp=0x7ffb084961dc
      - privateDataOffset  : Q16@0:8  imp=0x7ffb084961e8
      - privateLoggingBuffer  : @16@0:8  imp=0x7ffb084961f4
      - protectionOptions  : Q16@0:8  imp=0x7ffb08496200
      - sampledComputeCommandEncoderWithDescriptor:programInfoBuffer:capacity:  : @40@0:8@16^(?={?=b8b24IQQ}{?=b8b24IQQ})24Q32  imp=0x7ffb0849620c
      - sampledComputeCommandEncoderWithDispatchType:programInfoBuffer:capacity:  : @40@0:8Q16^(?={?=b8b24IQQ}{?=b8b24IQQ})24Q32  imp=0x7ffb08496218
      - sampledComputeCommandEncoderWithProgramInfoBuffer:capacity:  : @32@0:8^(?={?=b8b24IQQ}{?=b8b24IQQ})16Q24  imp=0x7ffb08496224
      - sampledRenderCommandEncoderWithDescriptor:programInfoBuffer:capacity:  : @40@0:8@16^(?={?=b8b24IQQ}{?=b8b24IQQ})24Q32  imp=0x7ffb08496230
      - setPrivateDataOffset:  : v24@0:8Q16  imp=0x7ffb0849623c
      - setPrivateLoggingBuffer:  : v24@0:8@16  imp=0x7ffb08496248
      - setProtectionOptions:  : v24@0:8Q16  imp=0x7ffb08496254
      - setResourceGroups:count:  : v32@0:8r^@16Q24  imp=0x7ffb08496260
      - videoCommandEncoder  : @16@0:8  imp=0x7ffb0849626c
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
      - pushDebugGroup:  : v24@0:8@16  imp=0x7ffb08492c20
      - device  : @16@0:8  imp=0x7ffb08492c2c
      - endEncoding  : v16@0:8  imp=0x7ffb08492c38
      - insertDebugSignpost:  : v24@0:8@16  imp=0x7ffb08492c44
      - label  : @16@0:8  imp=0x7ffb08492c50
      - popDebugGroup  : v16@0:8  imp=0x7ffb08492c5c
      - setLabel:  : v24@0:8@16  imp=0x7ffb08492c68
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C

## MTLCommandEncoderSPI
  required_instance (1):
      - endEncodingAndRetrieveProgramAddressTable  : @16@0:8  imp=0x7ffb08492c80

## MTLCommandQueue
  required_instance (11):
      - addResidencySet:  : v24@0:8@16  imp=0x7ffb08492c98
      - addResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ffb08492ca4
      - commandBuffer  : @16@0:8  imp=0x7ffb08492cb0
      - commandBufferWithDescriptor:  : @24@0:8@16  imp=0x7ffb08492cbc
      - commandBufferWithUnretainedReferences  : @16@0:8  imp=0x7ffb08492cc8
      - device  : @16@0:8  imp=0x7ffb08492cd4
      - insertDebugCaptureBoundary  : v16@0:8  imp=0x7ffb08492ce0
      - label  : @16@0:8  imp=0x7ffb08492cec
      - removeResidencySet:  : v24@0:8@16  imp=0x7ffb08492cf8
      - removeResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ffb08492d04
      - setLabel:  : v24@0:8@16  imp=0x7ffb08492d10
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R

## MTLCommandQueueSPI
  required_instance (25):
      - finish  : v16@0:8  imp=0x7ffb08492d28
      - completionQueue  : @16@0:8  imp=0x7ffb08492d34
      - disableCrossQueueHazardTracking  : c16@0:8  imp=0x7ffb08492d40
      - setGPUPriority:  : c24@0:8Q16  imp=0x7ffb08492d4c
      - backgroundTrackingPID  : i16@0:8  imp=0x7ffb08492d58
      - commitQueue  : @16@0:8  imp=0x7ffb08492d64
      - commitSynchronously  : c16@0:8  imp=0x7ffb08492d70
      - commitsWithQoS  : c16@0:8  imp=0x7ffb08492d7c
      - executionEnabled  : c16@0:8  imp=0x7ffb08492d88
      - getBackgroundGPUPriority  : Q16@0:8  imp=0x7ffb08492d94
      - getGPUPriority  : Q16@0:8  imp=0x7ffb08492da0
      - isOpenGLQueue  : c16@0:8  imp=0x7ffb08492dac
      - isProfilingEnabled  : c16@0:8  imp=0x7ffb08492db8
      - maxCommandBufferCount  : Q16@0:8  imp=0x7ffb08492dc4
      - qosLevel  : Q16@0:8  imp=0x7ffb08492dd0
      - setBackgroundGPUPriority:  : c24@0:8Q16  imp=0x7ffb08492ddc
      - setBackgroundGPUPriority:offset:  : c28@0:8Q16S24  imp=0x7ffb08492de8
      - setBackgroundTrackingPID:  : v20@0:8i16  imp=0x7ffb08492df4
      - setCompletionQueue:  : v24@0:8@16  imp=0x7ffb08492e00
      - setExecutionEnabled:  : v20@0:8c16  imp=0x7ffb08492e0c
      - setGPUPriority:offset:  : c28@0:8Q16S24  imp=0x7ffb08492e18
      - setProfilingEnabled:  : v20@0:8c16  imp=0x7ffb08492e24
      - setSkipRender:  : v20@0:8c16  imp=0x7ffb08492e30
      - setSubmissionQueue:  : v24@0:8@16  imp=0x7ffb08492e3c
      - skipRender  : c16@0:8  imp=0x7ffb08492e48
  optional_instance (22):
      - StatOptions  : Q16@0:8  imp=0x7ffb08496280
      - setCounterInfo:  : v24@0:8@16  imp=0x7ffb0849628c
      - setStatOptions:  : v24@0:8Q16  imp=0x7ffb08496298
      - StatLocations  : Q16@0:8  imp=0x7ffb084962a4
      - setStatEnabled:  : v20@0:8c16  imp=0x7ffb084962b0
      - addPerfSampleHandler:  : v24@0:8@?16  imp=0x7ffb084962bc
      - availableCounters  : @16@0:8  imp=0x7ffb084962c8
      - availableCountersAndDict  : @16@0:8  imp=0x7ffb084962d4
      - counterInfo  : @16@0:8  imp=0x7ffb084962e0
      - dispatchAvailableCompletionNotifications  : v16@0:8  imp=0x7ffb084962ec
      - getRequestedCounters  : @16@0:8  imp=0x7ffb084962f8
      - getStatLocations  : Q16@0:8  imp=0x7ffb08496304
      - getStatOptions  : Q16@0:8  imp=0x7ffb08496310
      - isStatEnabled  : c16@0:8  imp=0x7ffb0849631c
      - numInternalSampleCounters  : Q16@0:8  imp=0x7ffb08496328
      - numRequestedCounters  : Q16@0:8  imp=0x7ffb08496334
      - requestCounters:  : i24@0:8@16  imp=0x7ffb08496340
      - requestCounters:withIndex:  : i32@0:8@16Q24  imp=0x7ffb0849634c
      - setNumInternalSampleCounters:  : v24@0:8Q16  imp=0x7ffb08496358
      - setNumRequestedCounters:  : v24@0:8Q16  imp=0x7ffb08496364
      - setStatLocations:  : v24@0:8Q16  imp=0x7ffb08496370
      - subdivideCounterList:  : @24@0:8@16  imp=0x7ffb0849637c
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
      - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ffb08492e60
      - dispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb08492e6c
      - dispatchThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerThreadgroup:  : v56@0:8@16Q24{?=QQQ}32  imp=0x7ffb08492e78
      - dispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb08492e84
      - dispatchType  : Q16@0:8  imp=0x7ffb08492e90
      - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb08492e9c
      - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb08492ea8
      - memoryBarrierWithResources:count:  : v32@0:8r^@16Q24  imp=0x7ffb08492eb4
      - memoryBarrierWithScope:  : v24@0:8Q16  imp=0x7ffb08492ec0
      - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb08492ecc
      - setAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08492ed8
      - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08492ee4
      - setBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb08492ef0
      - setBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08492efc
      - setBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffb08492f08
      - setBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ffb08492f14
      - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08492f20
      - setBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb08492f2c
      - setBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ffb08492f38
      - setComputePipelineState:  : v24@0:8@16  imp=0x7ffb08492f44
      - setImageblockWidth:height:  : v32@0:8Q16Q24  imp=0x7ffb08492f50
      - setIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08492f5c
      - setIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08492f68
      - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08492f74
      - setSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb08492f80
      - setSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb08492f8c
      - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08492f98
      - setStageInRegion:  : v64@0:8{?={?=QQQ}{?=QQQ}}16  imp=0x7ffb08492fa4
      - setStageInRegionWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ffb08492fb0
      - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08492fbc
      - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08492fc8
      - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08492fd4
      - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08492fe0
      - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08492fec
      - updateFence:  : v24@0:8@16  imp=0x7ffb08492ff8
      - useHeap:  : v24@0:8@16  imp=0x7ffb08493004
      - useResource:usage:  : v32@0:8@16Q24  imp=0x7ffb08493010
      - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ffb0849301c
      - waitForFence:  : v24@0:8@16  imp=0x7ffb08493028
  property dispatchType : TQ,R

## MTLComputeCommandEncoderSPI
  required_instance (6):
      - setThreadgroupDistributionMode:  : v24@0:8q16  imp=0x7ffb08493040
      - newKernelDebugInfo  : @16@0:8  imp=0x7ffb0849304c
      - setThreadgroupDistributionModeWithClusterGroupIndex:  : v20@0:8I16  imp=0x7ffb08493058
      - setThreadgroupPackingDisabled:  : v20@0:8c16  imp=0x7ffb08493064
      - useResidencySet:  : v24@0:8@16  imp=0x7ffb08493070
      - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ffb0849307c
  optional_instance (19):
      - encodeStartElse  : v16@0:8  imp=0x7ffb08496390
      - signalProgress:  : v20@0:8I16  imp=0x7ffb0849639c
      - beginVirtualSubstream  : v16@0:8  imp=0x7ffb084963a8
      - dispatchThreadsWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ffb084963b4
      - enableNullBufferBinds:  : v20@0:8c16  imp=0x7ffb084963c0
      - encodeEndDoWhile:offset:comparison:referenceValue:  : c44@0:8@16Q24Q32I40  imp=0x7ffb084963cc
      - encodeEndIf  : c16@0:8  imp=0x7ffb084963d8
      - encodeEndWhile  : c16@0:8  imp=0x7ffb084963e4
      - encodeStartDoWhile  : v16@0:8  imp=0x7ffb084963f0
      - encodeStartIf:offset:comparison:referenceValue:  : v44@0:8@16Q24Q32I40  imp=0x7ffb084963fc
      - encodeStartWhile:offset:comparison:referenceValue:  : v44@0:8@16Q24Q32I40  imp=0x7ffb08496408
      - endVirtualSubstream  : v16@0:8  imp=0x7ffb08496414
      - insertCompressedTextureReinterpretationFlush  : v16@0:8  imp=0x7ffb08496420
      - insertUncompressedToCompressedFlush  : v16@0:8  imp=0x7ffb0849642c
      - nextVirtualSubstream  : Q16@0:8  imp=0x7ffb08496438
      - setSubstream:  : v20@0:8I16  imp=0x7ffb08496444
      - useResourceGroup:usage:  : v32@0:8@16Q24  imp=0x7ffb08496450
      - waitForProgress:  : v20@0:8I16  imp=0x7ffb0849645c
      - waitForVirtualSubstream:  : v24@0:8Q16  imp=0x7ffb08496468

## MTLComputePipelineState
  required_instance (13):
      - device  : @16@0:8  imp=0x7ffb08493090
      - functionHandleWithFunction:  : @24@0:8@16  imp=0x7ffb0849309c
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ffb084930a8
      - imageblockMemoryLengthForDimensions:  : Q40@0:8{?=QQQ}16  imp=0x7ffb084930b4
      - label  : @16@0:8  imp=0x7ffb084930c0
      - maxTotalThreadsPerThreadgroup  : Q16@0:8  imp=0x7ffb084930cc
      - newComputePipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ffb084930d8
      - newIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb084930e4
      - newVisibleFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb084930f0
      - shaderValidation  : q16@0:8  imp=0x7ffb084930fc
      - staticThreadgroupMemoryLength  : Q16@0:8  imp=0x7ffb08493108
      - supportIndirectCommandBuffers  : c16@0:8  imp=0x7ffb08493114
      - threadExecutionWidth  : Q16@0:8  imp=0x7ffb08493120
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
      - uniqueIdentifier  : Q16@0:8  imp=0x7ffb08493138
      - allocatedSize  : Q16@0:8  imp=0x7ffb08493144
      - debugInstrumentationData  : @16@0:8  imp=0x7ffb08493150
      - getComputeKernelTelemetryID  : I16@0:8  imp=0x7ffb0849315c
      - gpuHandle  : Q16@0:8  imp=0x7ffb08493168
      - shaderValidationState  : q16@0:8  imp=0x7ffb08493174
      - staticThreadgroupMemoryLength  : Q16@0:8  imp=0x7ffb08493180
      - textureWriteRoundingMode  : q16@0:8  imp=0x7ffb0849318c
  optional_instance (2):
      - gpuAddress  : Q16@0:8  imp=0x7ffb08496480
      - resourceIndex  : Q16@0:8  imp=0x7ffb0849648c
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
      - device  : @16@0:8  imp=0x7ffb084931a0
      - label  : @16@0:8  imp=0x7ffb084931ac
      - resolveCounterRange:  : @32@0:8{_NSRange=QQ}16  imp=0x7ffb084931b8
      - sampleCount  : Q16@0:8  imp=0x7ffb084931c4
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",R
  property sampleCount : TQ,R

## MTLDepthStencilState
  required_instance (2):
      - device  : @16@0:8  imp=0x7ffb084931d8
      - label  : @16@0:8  imp=0x7ffb084931e4
  property label : T@"NSString",R
  property device : T@"<MTLDevice>",R

## MTLDevice
  required_instance (118):
      - name  : @16@0:8  imp=0x7ffb084931f8
      - maxBufferLength  : Q16@0:8  imp=0x7ffb08493204
      - newCommandQueue  : @16@0:8  imp=0x7ffb08493210
      - newIndirectCommandBufferWithDescriptor:maxCommandCount:options:  : @40@0:8@16Q24Q32  imp=0x7ffb0849321c
      - newRenderPipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ffb08493228
      - supportsFamily:  : c24@0:8q16  imp=0x7ffb08493234
      - maxTransferRate  : Q16@0:8  imp=0x7ffb08493240
      - newComputePipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ffb0849324c
      - newDynamicLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ffb08493258
      - newSharedTextureWithDescriptor:  : @24@0:8@16  imp=0x7ffb08493264
      - accelerationStructureSizesWithDescriptor:  : {?=QQQ}24@0:8@16  imp=0x7ffb08493270
      - architecture  : @16@0:8  imp=0x7ffb0849327c
      - areBarycentricCoordsSupported  : c16@0:8  imp=0x7ffb08493288
      - areProgrammableSamplePositionsSupported  : c16@0:8  imp=0x7ffb08493294
      - areRasterOrderGroupsSupported  : c16@0:8  imp=0x7ffb084932a0
      - argumentBuffersSupport  : Q16@0:8  imp=0x7ffb084932ac
      - counterSets  : @16@0:8  imp=0x7ffb084932b8
      - currentAllocatedSize  : Q16@0:8  imp=0x7ffb084932c4
      - getDefaultSamplePositions:count:  : v32@0:8^{?=ff}16Q24  imp=0x7ffb084932d0
      - hasUnifiedMemory  : c16@0:8  imp=0x7ffb084932dc
      - heapAccelerationStructureSizeAndAlignWithDescriptor:  : {?=QQ}24@0:8@16  imp=0x7ffb084932e8
      - heapAccelerationStructureSizeAndAlignWithSize:  : {?=QQ}24@0:8Q16  imp=0x7ffb084932f4
      - heapBufferSizeAndAlignWithLength:options:  : {?=QQ}32@0:8Q16Q24  imp=0x7ffb08493300
      - heapTextureSizeAndAlignWithDescriptor:  : {?=QQ}24@0:8@16  imp=0x7ffb0849330c
      - isDepth24Stencil8PixelFormatSupported  : c16@0:8  imp=0x7ffb08493318
      - isHeadless  : c16@0:8  imp=0x7ffb08493324
      - isLowPower  : c16@0:8  imp=0x7ffb08493330
      - isRemovable  : c16@0:8  imp=0x7ffb0849333c
      - location  : Q16@0:8  imp=0x7ffb08493348
      - locationNumber  : Q16@0:8  imp=0x7ffb08493354
      - maxArgumentBufferSamplerCount  : Q16@0:8  imp=0x7ffb08493360
      - maxThreadgroupMemoryLength  : Q16@0:8  imp=0x7ffb0849336c
      - maxThreadsPerThreadgroup  : {?=QQQ}16@0:8  imp=0x7ffb08493378
      - maximumConcurrentCompilationTaskCount  : Q16@0:8  imp=0x7ffb08493384
      - minimumLinearTextureAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ffb08493390
      - minimumTextureBufferAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ffb0849339c
      - newAccelerationStructureWithDescriptor:  : @24@0:8@16  imp=0x7ffb084933a8
      - newAccelerationStructureWithSize:  : @24@0:8Q16  imp=0x7ffb084933b4
      - newArgumentEncoderWithArguments:  : @24@0:8@16  imp=0x7ffb084933c0
      - newArgumentEncoderWithBufferBinding:  : @24@0:8@16  imp=0x7ffb084933cc
      - newBinaryArchiveWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb084933d8
      - newBufferWithBytes:length:options:  : @40@0:8r^v16Q24Q32  imp=0x7ffb084933e4
      - newBufferWithBytesNoCopy:length:options:deallocator:  : @48@0:8^v16Q24Q32@?40  imp=0x7ffb084933f0
      - newBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ffb084933fc
      - newCommandQueueWithDescriptor:  : @24@0:8@16  imp=0x7ffb08493408
      - newCommandQueueWithMaxCommandBufferCount:  : @24@0:8Q16  imp=0x7ffb08493414
      - newComputePipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ffb08493420
      - newComputePipelineStateWithFunction:completionHandler:  : v32@0:8@16@?24  imp=0x7ffb0849342c
      - newComputePipelineStateWithFunction:error:  : @32@0:8@16^@24  imp=0x7ffb08493438
      - newComputePipelineStateWithFunction:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ffb08493444
      - newComputePipelineStateWithFunction:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ffb08493450
      - newCounterSampleBufferWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb0849345c
      - newDefaultLibrary  : @16@0:8  imp=0x7ffb08493468
      - newDefaultLibraryWithBundle:error:  : @32@0:8@16^@24  imp=0x7ffb08493474
      - newDepthStencilStateWithDescriptor:  : @24@0:8@16  imp=0x7ffb08493480
      - newDynamicLibrary:error:  : @32@0:8@16^@24  imp=0x7ffb0849348c
      - newEvent  : @16@0:8  imp=0x7ffb08493498
      - newFence  : @16@0:8  imp=0x7ffb084934a4
      - newHeapWithDescriptor:  : @24@0:8@16  imp=0x7ffb084934b0
      - newIOCommandQueueWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb084934bc
      - newIOFileHandleWithURL:compressionMethod:error:  : @40@0:8@16q24^@32  imp=0x7ffb084934c8
      - newIOFileHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ffb084934d4
      - newIOHandleWithURL:compressionMethod:error:  : @40@0:8@16q24^@32  imp=0x7ffb084934e0
      - newIOHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ffb084934ec
      - newLibraryWithData:error:  : @32@0:8@16^@24  imp=0x7ffb084934f8
      - newLibraryWithFile:error:  : @32@0:8@16^@24  imp=0x7ffb08493504
      - newLibraryWithSource:options:completionHandler:  : v40@0:8@16@24@?32  imp=0x7ffb08493510
      - newLibraryWithSource:options:error:  : @40@0:8@16@24^@32  imp=0x7ffb0849351c
      - newLibraryWithStitchedDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ffb08493528
      - newLibraryWithStitchedDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb08493534
      - newLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ffb08493540
      - newLogStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb0849354c
      - newRasterizationRateMapWithDescriptor:  : @24@0:8@16  imp=0x7ffb08493558
      - newRenderPipelineStateWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ffb08493564
      - newRenderPipelineStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb08493570
      - newRenderPipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ffb0849357c
      - newRenderPipelineStateWithMeshDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ffb08493588
      - newRenderPipelineStateWithMeshDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ffb08493594
      - newRenderPipelineStateWithTileDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ffb084935a0
      - newRenderPipelineStateWithTileDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ffb084935ac
      - newResidencySetWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb084935b8
      - newSamplerStateWithDescriptor:  : @24@0:8@16  imp=0x7ffb084935c4
      - newSharedEvent  : @16@0:8  imp=0x7ffb084935d0
      - newSharedEventWithHandle:  : @24@0:8@16  imp=0x7ffb084935dc
      - newSharedTextureWithHandle:  : @24@0:8@16  imp=0x7ffb084935e8
      - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ffb084935f4
      - newTextureWithDescriptor:iosurface:plane:  : @40@0:8@16^{__IOSurface=}24Q32  imp=0x7ffb08493600
      - peerCount  : I16@0:8  imp=0x7ffb0849360c
      - peerGroupID  : Q16@0:8  imp=0x7ffb08493618
      - peerIndex  : I16@0:8  imp=0x7ffb08493624
      - readWriteTextureSupport  : Q16@0:8  imp=0x7ffb08493630
      - recommendedMaxWorkingSetSize  : Q16@0:8  imp=0x7ffb0849363c
      - registryID  : Q16@0:8  imp=0x7ffb08493648
      - sampleTimestamps:gpuTimestamp:  : v32@0:8^Q16^Q24  imp=0x7ffb08493654
      - setShouldMaximizeConcurrentCompilation:  : v20@0:8c16  imp=0x7ffb08493660
      - shouldMaximizeConcurrentCompilation  : c16@0:8  imp=0x7ffb0849366c
      - sparseTileSizeInBytes  : Q16@0:8  imp=0x7ffb08493678
      - sparseTileSizeInBytesForSparsePageSize:  : Q24@0:8q16  imp=0x7ffb08493684
      - sparseTileSizeWithTextureType:pixelFormat:sampleCount:  : {?=QQQ}40@0:8Q16Q24Q32  imp=0x7ffb08493690
      - sparseTileSizeWithTextureType:pixelFormat:sampleCount:sparsePageSize:  : {?=QQQ}48@0:8Q16Q24Q32q40  imp=0x7ffb0849369c
      - supports32BitFloatFiltering  : c16@0:8  imp=0x7ffb084936a8
      - supports32BitMSAA  : c16@0:8  imp=0x7ffb084936b4
      - supportsBCTextureCompression  : c16@0:8  imp=0x7ffb084936c0
      - supportsCounterSampling:  : c24@0:8Q16  imp=0x7ffb084936cc
      - supportsDynamicLibraries  : c16@0:8  imp=0x7ffb084936d8
      - supportsFeatureSet:  : c24@0:8Q16  imp=0x7ffb084936e4
      - supportsFunctionPointers  : c16@0:8  imp=0x7ffb084936f0
      - supportsFunctionPointersFromRender  : c16@0:8  imp=0x7ffb084936fc
      - supportsPrimitiveMotionBlur  : c16@0:8  imp=0x7ffb08493708
      - supportsPullModelInterpolation  : c16@0:8  imp=0x7ffb08493714
      - supportsQueryTextureLOD  : c16@0:8  imp=0x7ffb08493720
      - supportsRasterizationRateMapWithLayerCount:  : c24@0:8Q16  imp=0x7ffb0849372c
      - supportsRaytracing  : c16@0:8  imp=0x7ffb08493738
      - supportsRaytracingFromRender  : c16@0:8  imp=0x7ffb08493744
      - supportsRenderDynamicLibraries  : c16@0:8  imp=0x7ffb08493750
      - supportsShaderBarycentricCoordinates  : c16@0:8  imp=0x7ffb0849375c
      - supportsTextureSampleCount:  : c24@0:8Q16  imp=0x7ffb08493768
      - supportsVertexAmplificationCount:  : c24@0:8Q16  imp=0x7ffb08493774
  optional_instance (2):
      - convertSparsePixelRegions:toTileRegions:withTileSize:alignmentMode:numRegions:  : v72@0:8r^{?={?=QQQ}{?=QQQ}}16^{?={?=QQQ}{?=QQQ}}24{?=QQQ}32Q56Q64  imp=0x7ffb084964a0
      - convertSparseTileRegions:toPixelRegions:withTileSize:numRegions:  : v64@0:8r^{?={?=QQQ}{?=QQQ}}16^{?={?=QQQ}{?=QQQ}}24{?=QQQ}32Q56  imp=0x7ffb084964ac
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
      - vendorName  : @16@0:8  imp=0x7ffb08493788
      - GPUBVHBuilder  : @16@0:8  imp=0x7ffb08493794
      - isBCTextureCompressionSupported  : c16@0:8  imp=0x7ffb084937a0
      - maxTileSamplers  : Q16@0:8  imp=0x7ffb084937ac
      - minConstantBufferAlignmentBytes  : Q16@0:8  imp=0x7ffb084937b8
      - newDynamicLibraryFromURL:error:  : @32@0:8@16^@24  imp=0x7ffb084937c4
      - supportsBGR10A2  : c16@0:8  imp=0x7ffb084937d0
      - supportsInvariantVertexPosition  : c16@0:8  imp=0x7ffb084937dc
      - supportsMemorylessRenderTargets  : c16@0:8  imp=0x7ffb084937e8
      - supportsStreamingCodecSignaling  : c16@0:8  imp=0x7ffb084937f4
      - supportsViewportAndScissorArray  : c16@0:8  imp=0x7ffb08493800
      - acceleratorPort  : I16@0:8  imp=0x7ffb0849380c
      - defaultTextureWriteRoundingMode  : q16@0:8  imp=0x7ffb08493818
      - maxInterpolants  : Q16@0:8  imp=0x7ffb08493824
      - maxTileTextures  : Q16@0:8  imp=0x7ffb08493830
      - newDynamicLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ffb0849383c
      - supportsBufferWithAddressRanges  : c16@0:8  imp=0x7ffb08493848
      - supportsIndirectDrawAndDispatch  : c16@0:8  imp=0x7ffb08493854
      - supportsLargeFramebufferConfigs  : c16@0:8  imp=0x7ffb08493860
      - supportsTextureOutOfBoundsReads  : c16@0:8  imp=0x7ffb0849386c
      - supportsWritableArrayOfTextures  : c16@0:8  imp=0x7ffb08493878
      - _deviceWrapper  : @16@0:8  imp=0x7ffb08493884
      - _registerInterestNotification  : c16@0:8  imp=0x7ffb08493890
      - _removeRequested  : v16@0:8  imp=0x7ffb0849389c
      - _setDeviceWrapper:  : v24@0:8@16  imp=0x7ffb084938a8
      - _wasRemoved  : v16@0:8  imp=0x7ffb084938b4
      - allowLibrariesFromOtherPlatforms  : v16@0:8  imp=0x7ffb084938c0
      - areGPUAssertionsEnabled  : c16@0:8  imp=0x7ffb084938cc
      - areWritableHeapsEnabled  : c16@0:8  imp=0x7ffb084938d8
      - bufferRobustnessSupport  : Q16@0:8  imp=0x7ffb084938e4
      - commandBufferErrorOptions  : Q16@0:8  imp=0x7ffb084938f0
      - commandQueueLimit  : Q16@0:8  imp=0x7ffb084938fc
      - compilerPropagatesThreadPriority:  : v20@0:8B16  imp=0x7ffb08493908
      - currentCommandQueueCount  : Q16@0:8  imp=0x7ffb08493914
      - currentPerformanceState  : q16@0:8  imp=0x7ffb08493920
      - dedicatedMemorySize  : Q16@0:8  imp=0x7ffb0849392c
      - deserializeInstanceAccelerationStructure:fromBytes:primitiveAccelerationStructures:withDescriptor:  : v48@0:8@16r^v24@32@40  imp=0x7ffb08493938
      - deserializeInstanceAccelerationStructureFromBytes:primitiveAccelerationStructures:withDescriptor:  : @40@0:8^v16@24@32  imp=0x7ffb08493944
      - deserializePrimitiveAccelerationStructure:fromBytes:withDescriptor:  : v40@0:8@16r^v24@32  imp=0x7ffb08493950
      - deserializePrimitiveAccelerationStructureFromBytes:withDescriptor:  : @32@0:8^v16@24  imp=0x7ffb0849395c
      - deviceCreationFlags  : Q16@0:8  imp=0x7ffb08493968
      - deviceLinearReadOnlyTextureAlignmentBytes  : Q16@0:8  imp=0x7ffb08493974
      - deviceLinearTextureAlignmentBytes  : Q16@0:8  imp=0x7ffb08493980
      - deviceOrFeatureProfileSupportsFeatureSet:  : c24@0:8Q16  imp=0x7ffb0849398c
      - deviceSupportsFeatureSet:  : c24@0:8Q16  imp=0x7ffb08493998
      - doubleFPConfig  : Q16@0:8  imp=0x7ffb084939a4
      - familyName  : @16@0:8  imp=0x7ffb084939b0
      - featureProfile  : Q16@0:8  imp=0x7ffb084939bc
      - getCompilerConnectionManager:  : ^{MTLCompilerConnectionManager=}20@0:8i16  imp=0x7ffb084939c8
      - getMostCompatibleArchitecture:  : @24@0:8@16  imp=0x7ffb084939d4
      - halfFPConfig  : Q16@0:8  imp=0x7ffb084939e0
      - indirectArgumentBufferCapabilities  : {IndirectArgumentBufferCapabilities=b1b1b1b29}16@0:8  imp=0x7ffb084939ec
      - iosurfaceReadOnlyTextureAlignmentBytes  : Q16@0:8  imp=0x7ffb084939f8
      - iosurfaceTextureAlignmentBytes  : Q16@0:8  imp=0x7ffb08493a04
      - isAnisoSampleFixSupported  : c16@0:8  imp=0x7ffb08493a10
      - isCompatibleWithAccelerationStructure:  : c24@0:8{?=II}16  imp=0x7ffb08493a1c
      - isFixedLinePointFillDepthGradientSupported  : c16@0:8  imp=0x7ffb08493a28
      - isFloat32FilteringSupported  : c16@0:8  imp=0x7ffb08493a34
      - isLargeMRTSupported  : c16@0:8  imp=0x7ffb08493a40
      - isMagicMipmapSupported  : c16@0:8  imp=0x7ffb08493a4c
      - isMsaa32bSupported  : c16@0:8  imp=0x7ffb08493a58
      - isPlacementHeapSupported  : c16@0:8  imp=0x7ffb08493a64
      - isRTZRoundingSupported  : c16@0:8  imp=0x7ffb08493a70
      - isVendorSliceCompatibleWithDeploymentTarget:platform:sdkVersion:compilerPluginVersion:  : c32@0:8I16I20I24I28  imp=0x7ffb08493a7c
      - latestSupportedGenericBVHVersion  : Q16@0:8  imp=0x7ffb08493a88
      - libraryCacheStats  : {?=II}16@0:8  imp=0x7ffb08493a94
      - limits  : r^{?=IIIIIIIIIIIIIIIIIIIIIIIIIIffIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIQ}16@0:8  imp=0x7ffb08493aa0
      - linearTextureAlignmentBytes  : Q16@0:8  imp=0x7ffb08493aac
      - linearTextureArrayAlignmentBytes  : Q16@0:8  imp=0x7ffb08493ab8
      - linearTextureArrayAlignmentSlice  : Q16@0:8  imp=0x7ffb08493ac4
      - loadDynamicLibrariesForComputeDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb08493ad0
      - loadDynamicLibrariesForComputeDescriptor:options:error:  : @40@0:8@16Q24^@32  imp=0x7ffb08493adc
      - loadDynamicLibrariesForFunction:insertLibraries:error:  : @40@0:8@16@24^@32  imp=0x7ffb08493ae8
      - loadDynamicLibrariesForFunction:insertLibraries:options:error:  : @48@0:8@16@24Q32^@40  imp=0x7ffb08493af4
      - maxAccelerationStructureLevels  : Q16@0:8  imp=0x7ffb08493b00
      - maxAccelerationStructureTraversalDepth  : Q16@0:8  imp=0x7ffb08493b0c
      - maxColorAttachments  : Q16@0:8  imp=0x7ffb08493b18
      - maxComputeAttributes  : Q16@0:8  imp=0x7ffb08493b24
      - maxComputeBuffers  : Q16@0:8  imp=0x7ffb08493b30
      - maxComputeInlineDataSize  : Q16@0:8  imp=0x7ffb08493b3c
      - maxComputeLocalMemorySizes  : Q16@0:8  imp=0x7ffb08493b48
      - maxComputeSamplers  : Q16@0:8  imp=0x7ffb08493b54
      - maxComputeTextures  : Q16@0:8  imp=0x7ffb08493b60
      - maxComputeThreadgroupMemory  : Q16@0:8  imp=0x7ffb08493b6c
      - maxComputeThreadgroupMemoryAlignmentBytes  : Q16@0:8  imp=0x7ffb08493b78
      - maxConcurrentExecutingCompilationTasks  : Q16@0:8  imp=0x7ffb08493b84
      - maxConstantBufferArguments  : Q16@0:8  imp=0x7ffb08493b90
      - maxCustomSamplePositions  : Q16@0:8  imp=0x7ffb08493b9c
      - maxFenceInstances  : Q16@0:8  imp=0x7ffb08493ba8
      - maxFragmentBuffers  : Q16@0:8  imp=0x7ffb08493bb4
      - maxFragmentInlineDataSize  : Q16@0:8  imp=0x7ffb08493bc0
      - maxFragmentSamplers  : Q16@0:8  imp=0x7ffb08493bcc
      - maxFragmentTextures  : Q16@0:8  imp=0x7ffb08493bd8
      - maxFramebufferStorageBits  : Q16@0:8  imp=0x7ffb08493be4
      - maxFunctionConstantIndices  : Q16@0:8  imp=0x7ffb08493bf0
      - maxIOCommandsInFlight  : Q16@0:8  imp=0x7ffb08493bfc
      - maxIndirectBuffers  : Q16@0:8  imp=0x7ffb08493c08
      - maxIndirectSamplers  : Q16@0:8  imp=0x7ffb08493c14
      - maxIndirectSamplersPerDevice  : Q16@0:8  imp=0x7ffb08493c20
      - maxIndirectTextures  : Q16@0:8  imp=0x7ffb08493c2c
      - maxInterpolatedComponents  : Q16@0:8  imp=0x7ffb08493c38
      - maxLineWidth  : f16@0:8  imp=0x7ffb08493c44
      - maxPointSize  : f16@0:8  imp=0x7ffb08493c50
      - maxPredicatedNestingDepth  : Q16@0:8  imp=0x7ffb08493c5c
      - maxRasterizationRateLayerCount  : Q16@0:8  imp=0x7ffb08493c68
      - maxTessellationFactor  : Q16@0:8  imp=0x7ffb08493c74
      - maxTextureBufferWidth  : Q16@0:8  imp=0x7ffb08493c80
      - maxTextureDepth3D  : Q16@0:8  imp=0x7ffb08493c8c
      - maxTextureDimensionCube  : Q16@0:8  imp=0x7ffb08493c98
      - maxTextureHeight2D  : Q16@0:8  imp=0x7ffb08493ca4
      - maxTextureHeight3D  : Q16@0:8  imp=0x7ffb08493cb0
      - maxTextureLayers  : Q16@0:8  imp=0x7ffb08493cbc
      - maxTextureWidth1D  : Q16@0:8  imp=0x7ffb08493cc8
      - maxTextureWidth2D  : Q16@0:8  imp=0x7ffb08493cd4
      - maxTextureWidth3D  : Q16@0:8  imp=0x7ffb08493ce0
      - maxTileBuffers  : Q16@0:8  imp=0x7ffb08493cec
      - maxTileInlineDataSize  : Q16@0:8  imp=0x7ffb08493cf8
      - maxTotalComputeThreadsPerThreadgroup  : Q16@0:8  imp=0x7ffb08493d04
      - maxVertexAmplificationCount  : Q16@0:8  imp=0x7ffb08493d10
      - maxVertexAmplificationFactor  : Q16@0:8  imp=0x7ffb08493d1c
      - maxVertexAttributes  : Q16@0:8  imp=0x7ffb08493d28
      - maxVertexBuffers  : Q16@0:8  imp=0x7ffb08493d34
      - maxVertexInlineDataSize  : Q16@0:8  imp=0x7ffb08493d40
      - maxVertexSamplers  : Q16@0:8  imp=0x7ffb08493d4c
      - maxVertexTextures  : Q16@0:8  imp=0x7ffb08493d58
      - maxViewportCount  : Q16@0:8  imp=0x7ffb08493d64
      - maxVisibilityQueryOffset  : Q16@0:8  imp=0x7ffb08493d70
      - metalAssertionsEnabled  : c16@0:8  imp=0x7ffb08493d7c
      - minBufferNoCopyAlignmentBytes  : Q16@0:8  imp=0x7ffb08493d88
      - minLinearTextureAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ffb08493d94
      - minLinearTextureBaseAddressAlignmentForDescriptor:  : Q24@0:8@16  imp=0x7ffb08493da0
      - minLinearTexturePitchAlignmentForDescriptor:mustMatchExactly:  : Q32@0:8@16^Q24  imp=0x7ffb08493dac
      - minTilePixels  : Q16@0:8  imp=0x7ffb08493db8
      - motionEstimatorCapabilities  : @16@0:8  imp=0x7ffb08493dc4
      - newAccelerationStructureWithBuffer:offset:  : @32@0:8@16Q24  imp=0x7ffb08493dd0
      - newAccelerationStructureWithBuffer:offset:resourceIndex:  : @40@0:8@16Q24Q32  imp=0x7ffb08493ddc
      - newAccelerationStructureWithSize:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ffb08493de8
      - newAccelerationStructureWithSize:withDescriptor:  : @32@0:8Q16@24  imp=0x7ffb08493df4
      - newArgumentEncoderWithLayout:  : @24@0:8@16  imp=0x7ffb08493e00
      - newBinaryArchiveWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb08493e0c
      - newBinaryLibraryWithOptions:url:error:  : @40@0:8Q16@24^@32  imp=0x7ffb08493e18
      - newCommandQueueWithDescriptor:  : @24@0:8@16  imp=0x7ffb08493e24
      - newDynamicLibrary:computeDescriptor:error:  : @40@0:8@16@24^@32  imp=0x7ffb08493e30
      - newDynamicLibrary:error:  : @32@0:8@16^@24  imp=0x7ffb08493e3c
      - newDynamicLibraryWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb08493e48
      - newDynamicLibraryWithURL:options:error:  : @40@0:8@16Q24^@32  imp=0x7ffb08493e54
      - newEventWithOptions:  : @24@0:8q16  imp=0x7ffb08493e60
      - newIndirectArgumentBufferLayoutWithStructType:  : @24@0:8@16  imp=0x7ffb08493e6c
      - newIndirectCommandBufferWithDescriptor:maxCount:options:  : @40@0:8@16Q24Q32  imp=0x7ffb08493e78
      - newIndirectComputeCommandEncoderWithBuffer:  : @24@0:8@16  imp=0x7ffb08493e84
      - newIndirectRenderCommandEncoderWithBuffer:  : @24@0:8@16  imp=0x7ffb08493e90
      - newIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb08493e9c
      - newPerformanceStateAssertion:error:  : @32@0:8q16^@24  imp=0x7ffb08493ea8
      - newPrecompiledComputePipelineStateWithDescriptor:options:pipelineCache:completionHandler:  : v48@0:8@16Q24@32@?40  imp=0x7ffb08493eb4
      - newPrecompiledRenderPipelineStateWithDescriptor:options:pipelineCache:completionHandler:  : v48@0:8@16Q24@32@?40  imp=0x7ffb08493ec0
      - newProfileWithExecutionSize:  : @24@0:8Q16  imp=0x7ffb08493ecc
      - newRasterizationRateMapWithDescriptor:  : @24@0:8@16  imp=0x7ffb08493ed8
      - newRenderPipelineStateWithMeshDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ffb08493ee4
      - newRenderPipelineStateWithMeshDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb08493ef0
      - newRenderPipelineStateWithMeshDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ffb08493efc
      - newRenderPipelineStateWithMeshDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ffb08493f08
      - newSharedEventWithMachPort:  : @20@0:8I16  imp=0x7ffb08493f14
      - newSharedEventWithOptions:  : @24@0:8q16  imp=0x7ffb08493f20
      - newTextureWithDescriptor:iosurface:plane:  : @40@0:8@16^{__IOSurface=}24Q32  imp=0x7ffb08493f2c
      - newTextureWithDescriptor:iosurface:plane:slice:  : @48@0:8@16^{__IOSurface=}24Q32Q40  imp=0x7ffb08493f38
      - newTextureWithSurface:buffer:  : @32@0:8Q16Q24  imp=0x7ffb08493f44
      - newTiledTextureWithBytesNoCopy:length:deallocator:descriptor:offset:bytesPerRow:  : @64@0:8^v16Q24@?32@40Q48Q56  imp=0x7ffb08493f50
      - newTiledTextureWithBytesNoCopy:length:descriptor:offset:bytesPerRow:  : @56@0:8^v16Q24@32Q40Q48  imp=0x7ffb08493f5c
      - newVisibleFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb08493f68
      - pipelineCacheStats  : {?=II}16@0:8  imp=0x7ffb08493f74
      - pluginData  : @16@0:8  imp=0x7ffb08493f80
      - productName  : @16@0:8  imp=0x7ffb08493f8c
      - requiredLinearTextureBytesPerRowForDescriptor:  : Q24@0:8@16  imp=0x7ffb08493f98
      - requiresBFloat16Emulation  : c16@0:8  imp=0x7ffb08493fa4
      - requiresMeshShaderEmulation  : c16@0:8  imp=0x7ffb08493fb0
      - requiresRaytracingEmulation  : c16@0:8  imp=0x7ffb08493fbc
      - samplerReductionModeSupport  : Q16@0:8  imp=0x7ffb08493fc8
      - setCommandBufferErrorOptions:  : v24@0:8Q16  imp=0x7ffb08493fd4
      - setCompilerProcessesCount:  : c20@0:8i16  imp=0x7ffb08493fe0
      - setGPUAssertionsEnabled:  : v20@0:8c16  imp=0x7ffb08493fec
      - setMetalAssertionsEnabled:  : v20@0:8c16  imp=0x7ffb08493ff8
      - setPluginData:  : v24@0:8@16  imp=0x7ffb08494004
      - setWritableHeapsEnabled:  : v20@0:8c16  imp=0x7ffb08494010
      - sharedMemorySize  : Q16@0:8  imp=0x7ffb0849401c
      - singleFPConfig  : Q16@0:8  imp=0x7ffb08494028
      - supportPriorityBand  : c16@0:8  imp=0x7ffb08494034
      - supports2DLinearTexArraySPI  : c16@0:8  imp=0x7ffb08494040
      - supports32BitFloatFiltering  : c16@0:8  imp=0x7ffb0849404c
      - supports32BitMSAA  : c16@0:8  imp=0x7ffb08494058
      - supports32bpcMSAATextures  : c16@0:8  imp=0x7ffb08494064
      - supports3DASTCTextures  : c16@0:8  imp=0x7ffb08494070
      - supports3DBCTextures  : c16@0:8  imp=0x7ffb0849407c
      - supportsASTCHDRTextureCompression  : c16@0:8  imp=0x7ffb08494088
      - supportsASTCTextureCompression  : c16@0:8  imp=0x7ffb08494094
      - supportsAlphaYUVFormats  : c16@0:8  imp=0x7ffb084940a0
      - supportsAnisoSampleFix  : c16@0:8  imp=0x7ffb084940ac
      - supportsArgumentBuffers  : c16@0:8  imp=0x7ffb084940b8
      - supportsArgumentBuffersTier2  : c16@0:8  imp=0x7ffb084940c4
      - supportsArrayOfSamplers  : c16@0:8  imp=0x7ffb084940d0
      - supportsArrayOfTextures  : c16@0:8  imp=0x7ffb084940dc
      - supportsAtomicFloat  : c16@0:8  imp=0x7ffb084940e8
      - supportsAtomicUlongVoidMinMax  : c16@0:8  imp=0x7ffb084940f4
      - supportsBCTextureCompression  : c16@0:8  imp=0x7ffb08494100
      - supportsBaseVertexInstanceDrawing  : c16@0:8  imp=0x7ffb0849410c
      - supportsBfloat16Buffers  : c16@0:8  imp=0x7ffb08494118
      - supportsBfloat16Format  : c16@0:8  imp=0x7ffb08494124
      - supportsBinaryArchives  : c16@0:8  imp=0x7ffb08494130
      - supportsBinaryLibraries  : c16@0:8  imp=0x7ffb0849413c
      - supportsBlackOrWhiteSamplerBorderColors  : c16@0:8  imp=0x7ffb08494148
      - supportsBufferBoundsChecking  : c16@0:8  imp=0x7ffb08494154
      - supportsBufferPrefetchStatistics  : c16@0:8  imp=0x7ffb08494160
      - supportsBufferWithIOSurface  : c16@0:8  imp=0x7ffb0849416c
      - supportsBufferlessClientStorageTexture  : c16@0:8  imp=0x7ffb08494178
      - supportsCMPIndirectCommandBuffers  : c16@0:8  imp=0x7ffb08494184
      - supportsColorSpaceConversionMatrixSelection  : c16@0:8  imp=0x7ffb08494190
      - supportsCombinedMSAAStoreAndResolveAction  : c16@0:8  imp=0x7ffb0849419c
      - supportsCommandBufferJump  : c16@0:8  imp=0x7ffb084941a8
      - supportsCompressedTextureViewSPI  : c16@0:8  imp=0x7ffb084941b4
      - supportsComputeCompressedTextureWrite  : c16@0:8  imp=0x7ffb084941c0
      - supportsComputeMemoryBarrier  : c16@0:8  imp=0x7ffb084941cc
      - supportsConcurrentComputeDispatch  : c16@0:8  imp=0x7ffb084941d8
      - supportsConditionalLoadStore  : c16@0:8  imp=0x7ffb084941e4
      - supportsCountingOcclusionQuery  : c16@0:8  imp=0x7ffb084941f0
      - supportsCustomBorderColor  : c16@0:8  imp=0x7ffb084941fc
      - supportsDeadlineProfile  : c16@0:8  imp=0x7ffb08494208
      - supportsDepthClipMode  : c16@0:8  imp=0x7ffb08494214
      - supportsDepthClipModeClampExtended  : c16@0:8  imp=0x7ffb08494220
      - supportsDeviceCoherency  : c16@0:8  imp=0x7ffb0849422c
      - supportsDevicePartitioning  : c16@0:8  imp=0x7ffb08494238
      - supportsDynamicAttributeStride  : c16@0:8  imp=0x7ffb08494244
      - supportsDynamicControlPointCount  : c16@0:8  imp=0x7ffb08494250
      - supportsDynamicLibraries  : c16@0:8  imp=0x7ffb0849425c
      - supportsExplicitVisibilityGroups  : c16@0:8  imp=0x7ffb08494268
      - supportsExtendedSamplerLODBiasRange  : c16@0:8  imp=0x7ffb08494274
      - supportsExtendedVertexFormats  : c16@0:8  imp=0x7ffb08494280
      - supportsExtendedXR10Formats  : c16@0:8  imp=0x7ffb0849428c
      - supportsExtendedYUVFormats  : c16@0:8  imp=0x7ffb08494298
      - supportsFP32TessFactors  : c16@0:8  imp=0x7ffb084942a4
      - supportsFastMathInfNaNPropagation  : c16@0:8  imp=0x7ffb084942b0
      - supportsFillTexture  : c16@0:8  imp=0x7ffb084942bc
      - supportsFixedLinePointFillDepthGradient  : c16@0:8  imp=0x7ffb084942c8
      - supportsFloat16BCubicFiltering  : c16@0:8  imp=0x7ffb084942d4
      - supportsFloat16InfNanFiltering  : c16@0:8  imp=0x7ffb084942e0
      - supportsForceSeamsOnCubemaps  : c16@0:8  imp=0x7ffb084942ec
      - supportsForkJoin  : c16@0:8  imp=0x7ffb084942f8
      - supportsFragmentBufferWrites  : c16@0:8  imp=0x7ffb08494304
      - supportsFragmentOnlyEncoders  : c16@0:8  imp=0x7ffb08494310
      - supportsFunctionPointers  : c16@0:8  imp=0x7ffb0849431c
      - supportsFunctionPointersFromMesh  : c16@0:8  imp=0x7ffb08494328
      - supportsFunctionPointersFromRender  : c16@0:8  imp=0x7ffb08494334
      - supportsGFXIndirectCommandBuffers  : c16@0:8  imp=0x7ffb08494340
      - supportsGPUStatistics  : c16@0:8  imp=0x7ffb0849434c
      - supportsGlobalVariableBindingInDylibs  : c16@0:8  imp=0x7ffb08494358
      - supportsGlobalVariableBindings  : c16@0:8  imp=0x7ffb08494364
      - supportsGlobalVariableRelocation  : c16@0:8  imp=0x7ffb08494370
      - supportsGlobalVariableRelocationCompute  : c16@0:8  imp=0x7ffb0849437c
      - supportsGlobalVariableRelocationRender  : c16@0:8  imp=0x7ffb08494388
      - supportsHeapAccelerationStructureAllocation  : c16@0:8  imp=0x7ffb08494394
      - supportsHeapWithAddressRanges  : c16@0:8  imp=0x7ffb084943a0
      - supportsIABHashForTools  : c16@0:8  imp=0x7ffb084943ac
      - supportsImageBlockSampleCoverageControl  : c16@0:8  imp=0x7ffb084943b8
      - supportsImageBlocks  : c16@0:8  imp=0x7ffb084943c4
      - supportsIndirectStageInRegion  : c16@0:8  imp=0x7ffb084943d0
      - supportsIndirectTessellation  : c16@0:8  imp=0x7ffb084943dc
      - supportsIndirectTextures  : c16@0:8  imp=0x7ffb084943e8
      - supportsIndirectWritableTextures  : c16@0:8  imp=0x7ffb084943f4
      - supportsInt64  : c16@0:8  imp=0x7ffb08494400
      - supportsInterchangeTiled  : c16@0:8  imp=0x7ffb0849440c
      - supportsLateEvalEvent  : c16@0:8  imp=0x7ffb08494418
      - supportsLayeredRendering  : c16@0:8  imp=0x7ffb08494424
      - supportsLimitedYUVFormats  : c16@0:8  imp=0x7ffb08494430
      - supportsLinearTexture2DArray  : c16@0:8  imp=0x7ffb0849443c
      - supportsLinearTextureFromSharedBuffer  : c16@0:8  imp=0x7ffb08494448
      - supportsLossyCompression  : c16@0:8  imp=0x7ffb08494454
      - supportsMSAADepthResolve  : c16@0:8  imp=0x7ffb08494460
      - supportsMSAADepthResolveFilter  : c16@0:8  imp=0x7ffb0849446c
      - supportsMSAAStencilResolve  : c16@0:8  imp=0x7ffb08494478
      - supportsMSAAStencilResolveFilter  : c16@0:8  imp=0x7ffb08494484
      - supportsMemoryOrderAtomics  : c16@0:8  imp=0x7ffb08494490
      - supportsMeshRenderDynamicLibraries  : c16@0:8  imp=0x7ffb0849449c
      - supportsMeshShaders  : c16@0:8  imp=0x7ffb084944a8
      - supportsMeshShadersInICB  : c16@0:8  imp=0x7ffb084944b4
      - supportsMipLevelsSmallerThanBlockSize  : c16@0:8  imp=0x7ffb084944c0
      - supportsMirrorClampToEdgeSamplerMode  : c16@0:8  imp=0x7ffb084944cc
      - supportsMutableTier1ArgumentBuffers  : c16@0:8  imp=0x7ffb084944d8
      - supportsNativeHardwareFP16  : c16@0:8  imp=0x7ffb084944e4
      - supportsNonPrivateDepthStencilTextures  : c16@0:8  imp=0x7ffb084944f0
      - supportsNonPrivateMSAATextures  : c16@0:8  imp=0x7ffb084944fc
      - supportsNonSquareTileShaders  : c16@0:8  imp=0x7ffb08494508
      - supportsNonUniformThreadgroupSize  : c16@0:8  imp=0x7ffb08494514
      - supportsNonZeroTextureWriteLOD  : c16@0:8  imp=0x7ffb08494520
      - supportsNorm16BCubicFiltering  : c16@0:8  imp=0x7ffb0849452c
      - supportsOpenCLTextureWriteSwizzles  : c16@0:8  imp=0x7ffb08494538
      - supportsPacked32TextureBufferWrites  : c16@0:8  imp=0x7ffb08494544
      - supportsPartialRenderMemoryBarrier  : c16@0:8  imp=0x7ffb08494550
      - supportsPerPlaneCompression  : c16@0:8  imp=0x7ffb0849455c
      - supportsPerformanceStateAssertion  : c16@0:8  imp=0x7ffb08494568
      - supportsPipelineLibraries  : c16@0:8  imp=0x7ffb08494574
      - supportsPlacementHeaps  : c16@0:8  imp=0x7ffb08494580
      - supportsPostDepthCoverage  : c16@0:8  imp=0x7ffb0849458c
      - supportsPrimitiveMotionBlur  : c16@0:8  imp=0x7ffb08494598
      - supportsPrimitiveRestartOverride  : c16@0:8  imp=0x7ffb084945a4
      - supportsProgrammableBlending  : c16@0:8  imp=0x7ffb084945b0
      - supportsProgrammableSamplePositions  : c16@0:8  imp=0x7ffb084945bc
      - supportsPublicXR10Formats  : c16@0:8  imp=0x7ffb084945c8
      - supportsPullModelInterpolation  : c16@0:8  imp=0x7ffb084945d4
      - supportsQuadGroup  : c16@0:8  imp=0x7ffb084945e0
      - supportsQuadReduction  : c16@0:8  imp=0x7ffb084945ec
      - supportsQuadShufflesAndBroadcast  : c16@0:8  imp=0x7ffb084945f8
      - supportsQueryTextureLOD  : c16@0:8  imp=0x7ffb08494604
      - supportsRGBA10A2Gamma  : c16@0:8  imp=0x7ffb08494610
      - supportsRTZRounding  : c16@0:8  imp=0x7ffb0849461c
      - supportsRasterOrderGroups  : c16@0:8  imp=0x7ffb08494628
      - supportsRasterOrderGroupsColorAttachment  : c16@0:8  imp=0x7ffb08494634
      - supportsRasterizationRateMapWithLayerCount:  : c24@0:8Q16  imp=0x7ffb08494640
      - supportsRayTracingAccelerationStructureCPUDeserialization  : c16@0:8  imp=0x7ffb0849464c
      - supportsRayTracingBuffersFromTables  : c16@0:8  imp=0x7ffb08494658
      - supportsRayTracingCurves  : c16@0:8  imp=0x7ffb08494664
      - supportsRayTracingDirectIntersectionResultAccess  : c16@0:8  imp=0x7ffb08494670
      - supportsRayTracingExtendedVertexFormats  : c16@0:8  imp=0x7ffb0849467c
      - supportsRayTracingGPUTableUpdateBuffers  : c16@0:8  imp=0x7ffb08494688
      - supportsRayTracingICBs  : c16@0:8  imp=0x7ffb08494694
      - supportsRayTracingIndirectInstanceAccelerationStructureBuild  : c16@0:8  imp=0x7ffb084946a0
      - supportsRayTracingMatrixLayout  : c16@0:8  imp=0x7ffb084946ac
      - supportsRayTracingMultiLevelInstancing  : c16@0:8  imp=0x7ffb084946b8
      - supportsRayTracingPerComponentMotionInterpolation  : c16@0:8  imp=0x7ffb084946c4
      - supportsRayTracingPerPrimitiveData  : c16@0:8  imp=0x7ffb084946d0
      - supportsRayTracingTraversalMetrics  : c16@0:8  imp=0x7ffb084946dc
      - supportsRaytracingFromRender  : c16@0:8  imp=0x7ffb084946e8
      - supportsReadWriteBufferArguments  : c16@0:8  imp=0x7ffb084946f4
      - supportsReadWriteTextureArguments  : c16@0:8  imp=0x7ffb08494700
      - supportsReadWriteTextureArgumentsTier2  : c16@0:8  imp=0x7ffb0849470c
      - supportsReadWriteTextureCubeArguments  : c16@0:8  imp=0x7ffb08494718
      - supportsRelaxedTextureViewRequirements  : c16@0:8  imp=0x7ffb08494724
      - supportsRenderDynamicLibraries  : c16@0:8  imp=0x7ffb08494730
      - supportsRenderMemoryBarrier  : c16@0:8  imp=0x7ffb0849473c
      - supportsRenderPassWithoutRenderTarget  : c16@0:8  imp=0x7ffb08494748
      - supportsRenderTargetTextureRotation  : c16@0:8  imp=0x7ffb08494754
      - supportsRenderTextureWrites  : c16@0:8  imp=0x7ffb08494760
      - supportsRenderToLinearTextures  : c16@0:8  imp=0x7ffb0849476c
      - supportsResourceDetachBacking  : c16@0:8  imp=0x7ffb08494778
      - supportsResourceHeaps  : c16@0:8  imp=0x7ffb08494784
      - supportsSIMDGroup  : c16@0:8  imp=0x7ffb08494790
      - supportsSIMDGroupMatrix  : c16@0:8  imp=0x7ffb0849479c
      - supportsSIMDReduction  : c16@0:8  imp=0x7ffb084947a8
      - supportsSIMDShuffleAndFill  : c16@0:8  imp=0x7ffb084947b4
      - supportsSIMDShufflesAndBroadcast  : c16@0:8  imp=0x7ffb084947c0
      - supportsSRGBwrites  : c16@0:8  imp=0x7ffb084947cc
      - supportsSampleCount:  : c24@0:8Q16  imp=0x7ffb084947d8
      - supportsSamplerAddressModeClampToHalfBorder  : c16@0:8  imp=0x7ffb084947e4
      - supportsSamplerCompareFunction  : c16@0:8  imp=0x7ffb084947f0
      - supportsSamplerReductionMode  : c16@0:8  imp=0x7ffb084947fc
      - supportsSeparateDepthStencil  : c16@0:8  imp=0x7ffb08494808
      - supportsSeparateVisibilityAndShadingRate  : c16@0:8  imp=0x7ffb08494814
      - supportsSetThreadgroupPackingDisabled  : c16@0:8  imp=0x7ffb08494820
      - supportsShaderBarycentricCoordinates  : c16@0:8  imp=0x7ffb0849482c
      - supportsShaderLODAverage  : c16@0:8  imp=0x7ffb08494838
      - supportsShaderMinLODClamp  : c16@0:8  imp=0x7ffb08494844
      - supportsSharedFunctionTables  : c16@0:8  imp=0x7ffb08494850
      - supportsSharedStorageHeapResources  : c16@0:8  imp=0x7ffb0849485c
      - supportsSharedStorageTextures  : c16@0:8  imp=0x7ffb08494868
      - supportsSharedTextureHandles  : c16@0:8  imp=0x7ffb08494874
      - supportsSparseDepthAttachments  : c16@0:8  imp=0x7ffb08494880
      - supportsSparseHeaps  : c16@0:8  imp=0x7ffb0849488c
      - supportsSparseTextures  : c16@0:8  imp=0x7ffb08494898
      - supportsStackOverflowErrorCode  : c16@0:8  imp=0x7ffb084948a4
      - supportsStatefulDynamicLibraries  : c16@0:8  imp=0x7ffb084948b0
      - supportsStencilFeedback  : c16@0:8  imp=0x7ffb084948bc
      - supportsTLS  : c16@0:8  imp=0x7ffb084948c8
      - supportsTessellation  : c16@0:8  imp=0x7ffb084948d4
      - supportsTexture2DMultisampleArray  : c16@0:8  imp=0x7ffb084948e0
      - supportsTextureCubeArray  : c16@0:8  imp=0x7ffb084948ec
      - supportsTextureSwizzle  : c16@0:8  imp=0x7ffb084948f8
      - supportsTextureWriteRoundingMode:  : c24@0:8q16  imp=0x7ffb08494904
      - supportsTileShaders  : c16@0:8  imp=0x7ffb08494910
      - supportsUnalignedVertexFetch  : c16@0:8  imp=0x7ffb0849491c
      - supportsVariableRateRasterization  : c16@0:8  imp=0x7ffb08494928
      - supportsVertexAmplification  : c16@0:8  imp=0x7ffb08494934
      - supportsVirtualSubstreams  : c16@0:8  imp=0x7ffb08494940
      - supportsYCBCRFormats  : c16@0:8  imp=0x7ffb0849494c
      - supportsYCBCRFormats12  : c16@0:8  imp=0x7ffb08494958
      - supportsYCBCRFormatsPQ  : c16@0:8  imp=0x7ffb08494964
      - supportsYCBCRFormatsXR  : c16@0:8  imp=0x7ffb08494970
      - supportsYCBCRPackedFormats12  : c16@0:8  imp=0x7ffb0849497c
      - supportsYCBCRPackedFormatsPQ  : c16@0:8  imp=0x7ffb08494988
      - supportsYCBCRPackedFormatsXR  : c16@0:8  imp=0x7ffb08494994
      - targetDeviceArchitecture  : @16@0:8  imp=0x7ffb084949a0
      - targetDeviceInfo  : r^{MTLTargetDeviceArch=QI*}16@0:8  imp=0x7ffb084949ac
      - unloadShaderCaches  : v16@0:8  imp=0x7ffb084949b8
      - validateDynamicLibrary:state:error:  : c36@0:8@16c24^@28  imp=0x7ffb084949c4
      - validateDynamicLibraryDescriptor:error:  : c32@0:8@16^@24  imp=0x7ffb084949d0
      - validateDynamicLibraryURL:error:  : c32@0:8@16^@24  imp=0x7ffb084949dc
  optional_instance (80):
      - newBufferWithBytesNoCopy:length:options:gpuAddress:deallocator:  : @56@0:8^v16Q24Q32Q40@?48  imp=0x7ffb084964c0
      - newLibraryWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb084964cc
      - tileSizeWithSparsePageSize:textureType:pixelFormat:sampleCount:  : {?=QQQ}48@0:8q16Q24Q32Q40  imp=0x7ffb084964d8
      - compileVisibleFunction:withDescriptor:completionHandler:  : v40@0:8@16@24@?32  imp=0x7ffb084964e4
      - compileVisibleFunction:withDescriptor:destinationBinaryArchive:error:  : v48@0:8@16@24@32^@40  imp=0x7ffb084964f0
      - compileVisibleFunction:withDescriptor:error:  : v40@0:8@16@24^@32  imp=0x7ffb084964fc
      - copyIOSurfaceSharedTextureProperties:  : @24@0:8@16  imp=0x7ffb08496508
      - deserializeCompileTimeStats:addToDictionary:  : v32@0:8@16@24  imp=0x7ffb08496514
      - endCollectingPipelineDescriptors  : @16@0:8  imp=0x7ffb08496520
      - getBVHBuilderLock  : ^{os_unfair_lock_s=I}16@0:8  imp=0x7ffb0849652c
      - getRawBVHBuilderPtr  : @16@0:8  imp=0x7ffb08496538
      - getShaderCacheKeys  : ^v16@0:8  imp=0x7ffb08496544
      - getSurfaceMode:width:height:forId:  : i44@0:8^Q16^I24^I32I40  imp=0x7ffb08496550
      - indirectArgumentBufferDecodingData  : @16@0:8  imp=0x7ffb0849655c
      - isASTCPixelFormatsSupported  : c16@0:8  imp=0x7ffb08496568
      - isClampToHalfBorderSupported  : c16@0:8  imp=0x7ffb08496574
      - isCustomBorderColorSupported  : c16@0:8  imp=0x7ffb08496580
      - isFramebufferReadSupported  : c16@0:8  imp=0x7ffb0849658c
      - isQuadDataSharingSupported  : c16@0:8  imp=0x7ffb08496598
      - isRGB10A2GammaSupported  : c16@0:8  imp=0x7ffb084965a4
      - isSystemDefaultDevice  : c16@0:8  imp=0x7ffb084965b0
      - mapShaderSampleBufferWithBuffer:capacity:size:  : c40@0:8^{?=III}16Q24Q32  imp=0x7ffb084965bc
      - maximumComputeSubstreams  : I16@0:8  imp=0x7ffb084965c8
      - newBufferWithBytes:length:options:gpuAddress:  : @48@0:8r^v16Q24Q32Q40  imp=0x7ffb084965d4
      - newBufferWithDescriptor:  : @24@0:8@16  imp=0x7ffb084965e0
      - newBufferWithIOSurface:  : @24@0:8^{__IOSurface=}16  imp=0x7ffb084965ec
      - newBufferWithLength:options:gpuAddress:  : @40@0:8Q16Q24Q32  imp=0x7ffb084965f8
      - newComputePipelineDescriptorWithSerializedData:deserializationContext:  : @32@0:8@16@24  imp=0x7ffb08496604
      - newComputePipelineStateWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ffb08496610
      - newComputePipelineStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb0849661c
      - newComputePipelineStateWithImageFilterFunctionsSPI:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ffb08496628
      - newDagStringWithGraphs:  : @24@0:8@16  imp=0x7ffb08496634
      - newFunctionWithGLCoreIR:functionType:  : @32@0:8^v16Q24  imp=0x7ffb08496640
      - newFunctionWithGLCoreIR:inputsDescription:functionType:  : @40@0:8^v16@24Q32  imp=0x7ffb0849664c
      - newFunctionWithGLESIR:functionType:  : @32@0:8^v16Q24  imp=0x7ffb08496658
      - newFunctionWithGLESIR:inputsDescription:functionType:  : @40@0:8^v16@24Q32  imp=0x7ffb08496664
      - newFunctionWithGLIR:functionType:  : @32@0:8^v16Q24  imp=0x7ffb08496670
      - newFunctionWithGLIR:inputsDescription:functionType:  : @40@0:8^v16@24Q32  imp=0x7ffb0849667c
      - newGLDrawable  : @16@0:8  imp=0x7ffb08496688
      - newIndirectArgumentEncoderWithArguments:  : @24@0:8@16  imp=0x7ffb08496694
      - newIndirectArgumentEncoderWithLayout:  : @24@0:8@16  imp=0x7ffb084966a0
      - newLateEvalEvent  : @16@0:8  imp=0x7ffb084966ac
      - newLibraryWithCIFilters:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ffb084966b8
      - newLibraryWithCIFiltersForComputePipeline:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ffb084966c4
      - newLibraryWithDAG:functions:error:  : @40@0:8@16@24^@32  imp=0x7ffb084966d0
      - newLibraryWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ffb084966dc
      - newLibraryWithDescriptorSPI:error:  : @32@0:8@16^@24  imp=0x7ffb084966e8
      - newLibraryWithGraphs:functions:error:  : @40@0:8@16@24^@32  imp=0x7ffb084966f4
      - newLibraryWithGraphsSPI:functions:error:  : @40@0:8@16@24^@32  imp=0x7ffb08496700
      - newLibraryWithImageFilterFunctionsSPI:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ffb0849670c
      - newLibraryWithStitchedDescriptorSPI:error:  : @32@0:8@16^@24  imp=0x7ffb08496718
      - newMotionEstimationPipelineWithDescriptor:  : @24@0:8@16  imp=0x7ffb08496724
      - newPipelineLibraryWithFilePath:error:  : @32@0:8@16^@24  imp=0x7ffb08496730
      - newRenderPipelineDescriptorWithSerializedData:deserializationContext:  : @32@0:8@16@24  imp=0x7ffb0849673c
      - newRenderPipelineStateWithTileDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ffb08496748
      - newRenderPipelineStateWithTileDescriptor:error:  : @32@0:8@16^@24  imp=0x7ffb08496754
      - newResourceGroupFromResources:count:  : @32@0:8r^@16Q24  imp=0x7ffb08496760
      - newStructTypeWithSerializedData:  : @24@0:8@16  imp=0x7ffb0849676c
      - newTextureLayoutWithDescriptor:isHeapOrBufferBacked:  : @28@0:8@16c24  imp=0x7ffb08496778
      - newTextureWithBytesNoCopy:length:descriptor:deallocator:  : @48@0:8^v16Q24@32@?40  imp=0x7ffb08496784
      - newTileRenderPipelineDescriptorWithSerializedData:deserializationContext:  : @32@0:8@16@24  imp=0x7ffb08496790
      - reserveGPUAddressRange:  : c32@0:8{_NSRange=QQ}16  imp=0x7ffb0849679c
      - reserveResourceIndicesForResourceType:indices:indexCount:  : v40@0:8Q16^Q24Q32  imp=0x7ffb084967a8
      - resourcePatchingTypeForResourceType:  : Q24@0:8Q16  imp=0x7ffb084967b4
      - serializeComputePipelineDescriptor:  : @24@0:8@16  imp=0x7ffb084967c0
      - serializeRenderPipelineDescriptor:  : @24@0:8@16  imp=0x7ffb084967cc
      - serializeStructType:  : @24@0:8@16  imp=0x7ffb084967d8
      - serializeStructType:version:  : @28@0:8@16I24  imp=0x7ffb084967e4
      - serializeTileRenderPipelineDescriptor:  : @24@0:8@16  imp=0x7ffb084967f0
      - setIndirectArgumentBufferDecodingData:  : v24@0:8@16  imp=0x7ffb084967fc
      - setRawBVHBuilderPtr:  : v24@0:8@16  imp=0x7ffb08496808
      - setShaderDebugInfoCaching:  : v20@0:8c16  imp=0x7ffb08496814
      - setupMPSFunctionTable:  : v24@0:8^{MPSFunctionTable=}16  imp=0x7ffb08496820
      - shaderDebugInfoCaching  : c16@0:8  imp=0x7ffb0849682c
      - sparseTexturesSupport  : Q16@0:8  imp=0x7ffb08496838
      - startCollectingPipelineDescriptors  : v16@0:8  imp=0x7ffb08496844
      - startCollectingPipelineDescriptorsUsingPrefixForNames:  : v24@0:8@16  imp=0x7ffb08496850
      - supportsPrimitiveType:  : c24@0:8Q16  imp=0x7ffb0849685c
      - unmapShaderSampleBuffer  : v16@0:8  imp=0x7ffb08496868
      - writeMeshShaderEmulatorDataStructureHeader:meshShaderPSO:scalingFactor:  : v40@0:8^{?=IIIIIIIIIIIIIIIIIIIIIIIIIIII[4I]}16@24Q32  imp=0x7ffb08496874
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
      - type  : q16@0:8  imp=0x7ffb084949f0
      - resourceOptions  : Q16@0:8  imp=0x7ffb084949fc
      - cpuCacheMode  : Q16@0:8  imp=0x7ffb08494a08
      - currentAllocatedSize  : Q16@0:8  imp=0x7ffb08494a14
      - device  : @16@0:8  imp=0x7ffb08494a20
      - hazardTrackingMode  : Q16@0:8  imp=0x7ffb08494a2c
      - label  : @16@0:8  imp=0x7ffb08494a38
      - maxAvailableSizeWithAlignment:  : Q24@0:8Q16  imp=0x7ffb08494a44
      - newAccelerationStructureWithDescriptor:  : @24@0:8@16  imp=0x7ffb08494a50
      - newAccelerationStructureWithDescriptor:offset:  : @32@0:8@16Q24  imp=0x7ffb08494a5c
      - newAccelerationStructureWithSize:  : @24@0:8Q16  imp=0x7ffb08494a68
      - newAccelerationStructureWithSize:offset:  : @32@0:8Q16Q24  imp=0x7ffb08494a74
      - newBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ffb08494a80
      - newBufferWithLength:options:offset:  : @40@0:8Q16Q24Q32  imp=0x7ffb08494a8c
      - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ffb08494a98
      - newTextureWithDescriptor:offset:  : @32@0:8@16Q24  imp=0x7ffb08494aa4
      - setLabel:  : v24@0:8@16  imp=0x7ffb08494ab0
      - setPurgeableState:  : Q24@0:8Q16  imp=0x7ffb08494abc
      - size  : Q16@0:8  imp=0x7ffb08494ac8
      - storageMode  : Q16@0:8  imp=0x7ffb08494ad4
      - usedSize  : Q16@0:8  imp=0x7ffb08494ae0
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
      - formattedDescription:  : @24@0:8Q16  imp=0x7ffb08494af8
      - memoryPoolId  : Q16@0:8  imp=0x7ffb08494b04
      - newAccelerationStructureWithSize:offset:resourceIndex:  : @40@0:8Q16Q24Q32  imp=0x7ffb08494b10
      - newAccelerationStructureWithSize:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ffb08494b1c
      - unfilteredResourceOptions  : Q16@0:8  imp=0x7ffb08494b28
  optional_instance (4):
      - detachBacking  : c16@0:8  imp=0x7ffb08496888
      - gpuAddress  : Q16@0:8  imp=0x7ffb08496894
      - protectionOptions  : Q16@0:8  imp=0x7ffb084968a0
      - replaceBackingWithRanges:readOnly:  : c28@0:8@16c24  imp=0x7ffb084968ac
  property unfilteredResourceOptions : TQ,R
  property gpuAddress : TQ,?,R,N
  property protectionOptions : TQ,?,R,N
  property memoryPoolId : TQ,R,N

## MTLIndirectArgumentEncoder
  required_instance (15):
      - setRenderPipelineState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08494b40
      - alignment  : Q16@0:8  imp=0x7ffb08494b4c
      - constantDataAtIndex:  : ^v24@0:8Q16  imp=0x7ffb08494b58
      - device  : @16@0:8  imp=0x7ffb08494b64
      - encodedLength  : Q16@0:8  imp=0x7ffb08494b70
      - label  : @16@0:8  imp=0x7ffb08494b7c
      - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08494b88
      - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08494b94
      - setLabel:  : v24@0:8@16  imp=0x7ffb08494ba0
      - setRenderPipelineStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08494bac
      - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08494bb8
      - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08494bc4
      - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08494bd0
      - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08494bdc
      - setIndirectArgumentBuffer:offset:  : v32@0:8@16Q24  imp=0x7ffb08494be8
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property encodedLength : TQ,R
  property alignment : TQ,R

## MTLIndirectArgumentEncoderSPI
  required_instance (1):
      - layout  : @16@0:8  imp=0x7ffb08494c00
  property layout : T@"_MTLIndirectArgumentBufferLayout",R,N

## MTLIndirectCommandBuffer
  required_instance (5):
      - resetWithRange:  : v32@0:8{_NSRange=QQ}16  imp=0x7ffb08494c18
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ffb08494c24
      - indirectComputeCommandAtIndex:  : @24@0:8Q16  imp=0x7ffb08494c30
      - indirectRenderCommandAtIndex:  : @24@0:8Q16  imp=0x7ffb08494c3c
      - size  : Q16@0:8  imp=0x7ffb08494c48
  property size : TQ,R
  property gpuResourceID : T{MTLResourceID=Q},R

## MTLIndirectCommandBufferSPI
  required_instance (4):
      - uniqueIdentifier  : Q16@0:8  imp=0x7ffb08494c60
      - getHeader:headerSize:  : v32@0:8^^v16^Q24  imp=0x7ffb08494c6c
      - gpuHandle  : Q16@0:8  imp=0x7ffb08494c78
      - storageMode  : Q16@0:8  imp=0x7ffb08494c84
  optional_instance (2):
      - gpuAddress  : Q16@0:8  imp=0x7ffb084968c0
      - resourceIndex  : Q16@0:8  imp=0x7ffb084968cc
  property uniqueIdentifier : TQ,R
  property storageMode : TQ,R
  property gpuAddress : TQ,?,R,N
  property resourceIndex : TQ,?,R,N
  property gpuHandle : TQ,R

## MTLIndirectComputeCommand
  required_instance (11):
      - setKernelBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08494c98
      - clearBarrier  : v16@0:8  imp=0x7ffb08494ca4
      - concurrentDispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb08494cb0
      - concurrentDispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffb08494cbc
      - reset  : v16@0:8  imp=0x7ffb08494cc8
      - setBarrier  : v16@0:8  imp=0x7ffb08494cd4
      - setComputePipelineState:  : v24@0:8@16  imp=0x7ffb08494ce0
      - setImageblockWidth:height:  : v32@0:8Q16Q24  imp=0x7ffb08494cec
      - setKernelBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb08494cf8
      - setStageInRegion:  : v64@0:8{?={?=QQQ}{?=QQQ}}16  imp=0x7ffb08494d04
      - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08494d10

## MTLIndirectComputeCommandSPI
  required_instance (12):
      - dispatchThreadgroupsArguments  : @16@0:8  imp=0x7ffb08494d28
      - dispatchThreadsArguments  : @16@0:8  imp=0x7ffb08494d34
      - getCommandType  : Q16@0:8  imp=0x7ffb08494d40
      - getImageBlockSize  : @16@0:8  imp=0x7ffb08494d4c
      - getKernelAttributeStrideAtIndex:  : Q24@0:8Q16  imp=0x7ffb08494d58
      - getKernelBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb08494d64
      - getKernelBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ffb08494d70
      - getOptimizedStatus  : Q16@0:8  imp=0x7ffb08494d7c
      - getPipelineStateUniqueIdentifier  : Q16@0:8  imp=0x7ffb08494d88
      - getStageInRegion  : {?={?=QQQ}{?=QQQ}}16@0:8  imp=0x7ffb08494d94
      - getThreadgroupMemoryLengthAtIndex:  : Q24@0:8Q16  imp=0x7ffb08494da0
      - hasBarrier  : c16@0:8  imp=0x7ffb08494dac

## MTLIndirectRenderCommand
  required_instance (16):
      - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08494dc0
      - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08494dcc
      - clearBarrier  : v16@0:8  imp=0x7ffb08494dd8
      - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:  : v112@0:8Q16Q24Q32@40Q48@56Q64Q72Q80@88Q96Q104  imp=0x7ffb08494de4
      - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ffb08494df0
      - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb08494dfc
      - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb08494e08
      - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:  : v96@0:8Q16Q24Q32@40Q48Q56Q64@72Q80Q88  imp=0x7ffb08494e14
      - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ffb08494e20
      - reset  : v16@0:8  imp=0x7ffb08494e2c
      - setBarrier  : v16@0:8  imp=0x7ffb08494e38
      - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08494e44
      - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08494e50
      - setObjectThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08494e5c
      - setRenderPipelineState:  : v24@0:8@16  imp=0x7ffb08494e68
      - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb08494e74

## MTLIndirectRenderCommandSPI
  required_instance (25):
      - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08494e88
      - clearBarrier  : v16@0:8  imp=0x7ffb08494e94
      - drawArguments  : @16@0:8  imp=0x7ffb08494ea0
      - drawIndexedArguments  : @16@0:8  imp=0x7ffb08494eac
      - drawIndexedPatchesArguments  : @16@0:8  imp=0x7ffb08494eb8
      - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb08494ec4
      - drawMeshThreadgroupsArguments  : @16@0:8  imp=0x7ffb08494ed0
      - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb08494edc
      - drawMeshThreadsArguments  : @16@0:8  imp=0x7ffb08494ee8
      - drawPatchesArguments  : @16@0:8  imp=0x7ffb08494ef4
      - getCommandType  : Q16@0:8  imp=0x7ffb08494f00
      - getFragmentBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb08494f0c
      - getFragmentBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ffb08494f18
      - getMeshBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb08494f24
      - getObjectBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb08494f30
      - getObjectThreadgroupMemoryLengthAtIndex:  : Q24@0:8Q16  imp=0x7ffb08494f3c
      - getOptimizedStatus  : Q16@0:8  imp=0x7ffb08494f48
      - getPipelineStateUniqueIdentifier  : Q16@0:8  imp=0x7ffb08494f54
      - getTessellationFactorArguments  : @16@0:8  imp=0x7ffb08494f60
      - getVertexAttributeStrideAtIndex:  : Q24@0:8Q16  imp=0x7ffb08494f6c
      - getVertexBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ffb08494f78
      - getVertexBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ffb08494f84
      - hasBarrier  : c16@0:8  imp=0x7ffb08494f90
      - setBarrier  : v16@0:8  imp=0x7ffb08494f9c
      - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08494fa8

## MTLMotionEstimationPipeline
  required_instance (2):
      - textureHeight  : Q16@0:8  imp=0x7ffb08494fc0
      - textureWidth  : Q16@0:8  imp=0x7ffb08494fcc
  property textureWidth : TQ,R,N
  property textureHeight : TQ,R,N

## MTLParallelRenderCommandEncoder
  required_instance (7):
      - renderCommandEncoder  : @16@0:8  imp=0x7ffb08494fe0
      - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08494fec
      - setColorStoreActionOptions:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08494ff8
      - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ffb08495004
      - setDepthStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb08495010
      - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ffb0849501c
      - setStencilStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb08495028

## MTLParallelRenderCommandEncoderSPI
  required_instance (2):
      - separateCommits  : c16@0:8  imp=0x7ffb08495040
      - setSeparateCommits:  : v20@0:8c16  imp=0x7ffb0849504c
  optional_instance (1):
      - sampledRenderCommandEncoderWithProgramInfoBuffer:capacity:  : @32@0:8^(?={?=b8b24IQQ}{?=b8b24IQQ})16Q24  imp=0x7ffb084968e0
  property separateCommits : Tc

## MTLPipelineStateWithProgramAddressTable
  required_instance (1):
      - pipelineBinaries  : @16@0:8  imp=0x7ffb08495060

## MTLRenderCommandEncoder
  required_instance (129):
      - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08495078
      - setScissorRect:  : v48@0:8{?=QQQQ}16  imp=0x7ffb08495084
      - setTileSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08495090
      - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0849509c
      - useHeap:stages:  : v32@0:8@16Q24  imp=0x7ffb084950a8
      - setMeshSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb084950b4
      - setVisibilityResultMode:offset:  : v32@0:8Q16Q24  imp=0x7ffb084950c0
      - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ffb084950cc
      - dispatchThreadsPerTile:  : v40@0:8{?=QQQ}16  imp=0x7ffb084950d8
      - drawIndexedPatches:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v72@0:8Q16@24Q32@40Q48@56Q64  imp=0x7ffb084950e4
      - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:  : v88@0:8Q16Q24Q32@40Q48@56Q64Q72Q80  imp=0x7ffb084950f0
      - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:  : v56@0:8Q16Q24Q32@40Q48  imp=0x7ffb084950fc
      - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:  : v64@0:8Q16Q24Q32@40Q48Q56  imp=0x7ffb08495108
      - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ffb08495114
      - drawIndexedPrimitives:indexType:indexBuffer:indexBufferOffset:indirectBuffer:indirectBufferOffset:  : v64@0:8Q16Q24@32Q40@48Q56  imp=0x7ffb08495120
      - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb0849512c
      - drawMeshThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v80@0:8@16Q24{?=QQQ}32{?=QQQ}56  imp=0x7ffb08495138
      - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb08495144
      - drawPatches:patchIndexBuffer:patchIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v56@0:8Q16@24Q32@40Q48  imp=0x7ffb08495150
      - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:  : v72@0:8Q16Q24Q32@40Q48Q56Q64  imp=0x7ffb0849515c
      - drawPrimitives:indirectBuffer:indirectBufferOffset:  : v40@0:8Q16@24Q32  imp=0x7ffb08495168
      - drawPrimitives:vertexStart:vertexCount:  : v40@0:8Q16Q24Q32  imp=0x7ffb08495174
      - drawPrimitives:vertexStart:vertexCount:instanceCount:  : v48@0:8Q16Q24Q32Q40  imp=0x7ffb08495180
      - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ffb0849518c
      - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffb08495198
      - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffb084951a4
      - memoryBarrierWithResources:count:afterStages:beforeStages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ffb084951b0
      - memoryBarrierWithScope:afterStages:beforeStages:  : v40@0:8Q16Q24Q32  imp=0x7ffb084951bc
      - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffb084951c8
      - setBlendColorRed:green:blue:alpha:  : v32@0:8f16f20f24f28  imp=0x7ffb084951d4
      - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb084951e0
      - setColorStoreActionOptions:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb084951ec
      - setCullMode:  : v24@0:8Q16  imp=0x7ffb084951f8
      - setDepthBias:slopeScale:clamp:  : v28@0:8f16f20f24  imp=0x7ffb08495204
      - setDepthClipMode:  : v24@0:8Q16  imp=0x7ffb08495210
      - setDepthStencilState:  : v24@0:8@16  imp=0x7ffb0849521c
      - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ffb08495228
      - setDepthStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb08495234
      - setFragmentAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08495240
      - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0849524c
      - setFragmentBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08495258
      - setFragmentBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08495264
      - setFragmentBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb08495270
      - setFragmentIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb0849527c
      - setFragmentIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08495288
      - setFragmentSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08495294
      - setFragmentSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb084952a0
      - setFragmentSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb084952ac
      - setFragmentSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb084952b8
      - setFragmentTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb084952c4
      - setFragmentTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb084952d0
      - setFragmentVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb084952dc
      - setFragmentVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb084952e8
      - setFrontFacingWinding:  : v24@0:8Q16  imp=0x7ffb084952f4
      - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08495300
      - setMeshBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb0849530c
      - setMeshBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08495318
      - setMeshBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb08495324
      - setMeshSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08495330
      - setMeshSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb0849533c
      - setMeshSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb08495348
      - setMeshTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08495354
      - setMeshTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08495360
      - setObjectBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb0849536c
      - setObjectBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08495378
      - setObjectBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb08495384
      - setObjectSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08495390
      - setObjectSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb0849539c
      - setObjectSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb084953a8
      - setObjectSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb084953b4
      - setObjectTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb084953c0
      - setObjectTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb084953cc
      - setObjectThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb084953d8
      - setRenderPipelineState:  : v24@0:8@16  imp=0x7ffb084953e4
      - setScissorRects:count:  : v32@0:8r^{?=QQQQ}16Q24  imp=0x7ffb084953f0
      - setStencilFrontReferenceValue:backReferenceValue:  : v24@0:8I16I20  imp=0x7ffb084953fc
      - setStencilReferenceValue:  : v20@0:8I16  imp=0x7ffb08495408
      - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ffb08495414
      - setStencilStoreActionOptions:  : v24@0:8Q16  imp=0x7ffb08495420
      - setTessellationFactorBuffer:offset:instanceStride:  : v40@0:8@16Q24Q32  imp=0x7ffb0849542c
      - setTessellationFactorScale:  : v20@0:8f16  imp=0x7ffb08495438
      - setThreadgroupMemoryLength:offset:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffb08495444
      - setTileAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08495450
      - setTileBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb0849545c
      - setTileBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08495468
      - setTileBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08495474
      - setTileBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb08495480
      - setTileIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb0849548c
      - setTileIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08495498
      - setTileSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb084954a4
      - setTileSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb084954b0
      - setTileSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb084954bc
      - setTileTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb084954c8
      - setTileTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb084954d4
      - setTileVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb084954e0
      - setTileVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb084954ec
      - setTriangleFillMode:  : v24@0:8Q16  imp=0x7ffb084954f8
      - setVertexAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08495504
      - setVertexAmplificationCount:viewMappings:  : v32@0:8Q16r^{?=II}24  imp=0x7ffb08495510
      - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb0849551c
      - setVertexBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08495528
      - setVertexBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffb08495534
      - setVertexBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ffb08495540
      - setVertexBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb0849554c
      - setVertexBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb08495558
      - setVertexBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ffb08495564
      - setVertexIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08495570
      - setVertexIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb0849557c
      - setVertexSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08495588
      - setVertexSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb08495594
      - setVertexSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb084955a0
      - setVertexSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb084955ac
      - setVertexTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb084955b8
      - setVertexTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb084955c4
      - setVertexVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb084955d0
      - setVertexVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb084955dc
      - setViewport:  : v64@0:8{?=dddddd}16  imp=0x7ffb084955e8
      - setViewports:count:  : v32@0:8r^{?=dddddd}16Q24  imp=0x7ffb084955f4
      - textureBarrier  : v16@0:8  imp=0x7ffb08495600
      - tileHeight  : Q16@0:8  imp=0x7ffb0849560c
      - tileWidth  : Q16@0:8  imp=0x7ffb08495618
      - updateFence:afterStages:  : v32@0:8@16Q24  imp=0x7ffb08495624
      - useHeap:  : v24@0:8@16  imp=0x7ffb08495630
      - useHeaps:count:stages:  : v40@0:8r^@16Q24Q32  imp=0x7ffb0849563c
      - useResource:usage:  : v32@0:8@16Q24  imp=0x7ffb08495648
      - useResource:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ffb08495654
      - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ffb08495660
      - useResources:count:usage:stages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ffb0849566c
      - waitForFence:beforeStages:  : v32@0:8@16Q24  imp=0x7ffb08495678
  property tileWidth : TQ,R
  property tileHeight : TQ,R

## MTLRenderCommandEncoderAMD
  required_instance (1):
      - setDepthBoundsTestAMD:minDepth:maxDepth:  : v28@0:8B16f20f24  imp=0x7ffb08495690

## MTLRenderCommandEncoderSPI
  required_instance (36):
      - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb084956a8
      - setMeshSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb084956b4
      - addSplitHandler:  : v24@0:8@?16  imp=0x7ffb084956c0
      - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb084956cc
      - drawMeshThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v80@0:8@16Q24{?=QQQ}32{?=QQQ}56  imp=0x7ffb084956d8
      - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffb084956e4
      - isMemorylessRender  : c16@0:8  imp=0x7ffb084956f0
      - setDepthClipModeSPI:  : v24@0:8Q16  imp=0x7ffb084956fc
      - setFragmentTexture:atTextureIndex:samplerState:atSamplerIndex:  : v48@0:8@16Q24@32Q40  imp=0x7ffb08495708
      - setLineWidth:  : v20@0:8f16  imp=0x7ffb08495714
      - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffb08495720
      - setMeshBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb0849572c
      - setMeshBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb08495738
      - setMeshBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb08495744
      - setMeshSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08495750
      - setMeshSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb0849575c
      - setMeshSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb08495768
      - setMeshTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb08495774
      - setMeshTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08495780
      - setMeshVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb0849578c
      - setMeshVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08495798
      - setObjectBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb084957a4
      - setObjectBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffb084957b0
      - setObjectBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffb084957bc
      - setObjectSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffb084957c8
      - setObjectSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffb084957d4
      - setObjectSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffb084957e0
      - setObjectSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb084957ec
      - setObjectTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffb084957f8
      - setObjectTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08495804
      - setObjectThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffb08495810
      - setObjectVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb0849581c
      - setObjectVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb08495828
      - setVertexAmplificationMode:value:  : v32@0:8Q16Q24  imp=0x7ffb08495834
      - useResidencySet:  : v24@0:8@16  imp=0x7ffb08495840
      - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ffb0849584c
  optional_instance (30):
      - setDepthCleared  : v16@0:8  imp=0x7ffb084968f8
      - dispatchThreadsPerTile:inRegion:  : v88@0:8{?=QQQ}16{?={?=QQQ}{?=QQQ}}40  imp=0x7ffb08496904
      - dispatchThreadsPerTile:inRegion:withRenderTargetArrayIndex:  : v92@0:8{?=QQQ}16{?={?=QQQ}{?=QQQ}}40I88  imp=0x7ffb08496910
      - enableNullBufferBinds:  : v20@0:8c16  imp=0x7ffb0849691c
      - setAlphaTestReferenceValue:  : v20@0:8f16  imp=0x7ffb08496928
      - setClipPlane:p2:p3:p4:atIndex:  : v40@0:8f16f20f24f28Q32  imp=0x7ffb08496934
      - setColorResolveTexture:slice:depthPlane:level:atIndex:  : v56@0:8@16Q24Q32Q40Q48  imp=0x7ffb08496940
      - setColorResolveTexture:slice:depthPlane:level:yInvert:atIndex:  : v60@0:8@16Q24Q32Q40c48Q52  imp=0x7ffb0849694c
      - setCommandDataCorruptModeSPI:  : v24@0:8Q16  imp=0x7ffb08496958
      - setDepthResolveTexture:slice:depthPlane:level:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb08496964
      - setDepthResolveTexture:slice:depthPlane:level:yInvert:  : v52@0:8@16Q24Q32Q40c48  imp=0x7ffb08496970
      - setFragmentSamplerState:lodMinClamp:lodMaxClamp:lodBias:atIndex:  : v44@0:8@16f24f28f32Q36  imp=0x7ffb0849697c
      - setMeshAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08496988
      - setMeshIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb08496994
      - setMeshIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb084969a0
      - setObjectAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb084969ac
      - setObjectIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffb084969b8
      - setObjectIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffb084969c4
      - setPointSize:  : v20@0:8f16  imp=0x7ffb084969d0
      - setPrimitiveRestartEnabled:  : v20@0:8c16  imp=0x7ffb084969dc
      - setPrimitiveRestartEnabled:index:  : v28@0:8c16Q20  imp=0x7ffb084969e8
      - setProvokingVertexMode:  : v24@0:8Q16  imp=0x7ffb084969f4
      - setStencilCleared  : v16@0:8  imp=0x7ffb08496a00
      - setStencilResolveTexture:slice:depthPlane:level:  : v48@0:8@16Q24Q32Q40  imp=0x7ffb08496a0c
      - setStencilResolveTexture:slice:depthPlane:level:yInvert:  : v52@0:8@16Q24Q32Q40c48  imp=0x7ffb08496a18
      - setTransformFeedbackState:  : v24@0:8Q16  imp=0x7ffb08496a24
      - setTriangleFrontFillMode:backFillMode:  : v32@0:8Q16Q24  imp=0x7ffb08496a30
      - setVertexSamplerState:lodMinClamp:lodMaxClamp:lodBias:atIndex:  : v44@0:8@16f24f28f32Q36  imp=0x7ffb08496a3c
      - setViewportTransformEnabled:  : v20@0:8c16  imp=0x7ffb08496a48
      - useResourceGroup:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ffb08496a54

## MTLRenderPipelineState
  required_instance (18):
      - maxTotalThreadgroupsPerMeshGrid  : Q16@0:8  imp=0x7ffb08495860
      - device  : @16@0:8  imp=0x7ffb0849586c
      - functionHandleWithFunction:stage:  : @32@0:8@16Q24  imp=0x7ffb08495878
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ffb08495884
      - imageblockMemoryLengthForDimensions:  : Q40@0:8{?=QQQ}16  imp=0x7ffb08495890
      - imageblockSampleLength  : Q16@0:8  imp=0x7ffb0849589c
      - label  : @16@0:8  imp=0x7ffb084958a8
      - maxTotalThreadsPerMeshThreadgroup  : Q16@0:8  imp=0x7ffb084958b4
      - maxTotalThreadsPerObjectThreadgroup  : Q16@0:8  imp=0x7ffb084958c0
      - maxTotalThreadsPerThreadgroup  : Q16@0:8  imp=0x7ffb084958cc
      - meshThreadExecutionWidth  : Q16@0:8  imp=0x7ffb084958d8
      - newIntersectionFunctionTableWithDescriptor:stage:  : @32@0:8@16Q24  imp=0x7ffb084958e4
      - newRenderPipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ffb084958f0
      - newVisibleFunctionTableWithDescriptor:stage:  : @32@0:8@16Q24  imp=0x7ffb084958fc
      - objectThreadExecutionWidth  : Q16@0:8  imp=0x7ffb08495908
      - shaderValidation  : q16@0:8  imp=0x7ffb08495914
      - supportIndirectCommandBuffers  : c16@0:8  imp=0x7ffb08495920
      - threadgroupSizeMatchesTileSize  : c16@0:8  imp=0x7ffb0849592c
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
      - uniqueIdentifier  : Q16@0:8  imp=0x7ffb08495940
      - setEmulationMeshMaxVertexCount:  : v24@0:8Q16  imp=0x7ffb0849594c
      - tileFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ffb08495958
      - meshFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ffb08495964
      - allocatedSize  : Q16@0:8  imp=0x7ffb08495970
      - emulationMeshMaxPrimitiveCount  : Q16@0:8  imp=0x7ffb0849597c
      - emulationMeshMaxVertexCount  : Q16@0:8  imp=0x7ffb08495988
      - emulationMeshPrefixSum1PSO  : @16@0:8  imp=0x7ffb08495994
      - emulationMeshPrefixSum2PSO  : @16@0:8  imp=0x7ffb084959a0
      - emulationMeshPrefixSum3PSO  : @16@0:8  imp=0x7ffb084959ac
      - emulationMeshShaderIntermediateBufferSlot  : Q16@0:8  imp=0x7ffb084959b8
      - emulationMeshShaderPSO  : @16@0:8  imp=0x7ffb084959c4
      - emulationMeshSize  : Q16@0:8  imp=0x7ffb084959d0
      - emulationNoObjectPrefixSumPSO  : @16@0:8  imp=0x7ffb084959dc
      - emulationObjectPrefixSumPSO  : @16@0:8  imp=0x7ffb084959e8
      - emulationObjectShaderIntermediateBufferSlot  : Q16@0:8  imp=0x7ffb084959f4
      - emulationObjectShaderPSO  : @16@0:8  imp=0x7ffb08495a00
      - emulationPayloadMemoryLength  : Q16@0:8  imp=0x7ffb08495a0c
      - emulationPrimitiveTopology  : Q16@0:8  imp=0x7ffb08495a18
      - emulationVertexShaderIntermediateBufferSlot  : Q16@0:8  imp=0x7ffb08495a24
      - fragmentDebugInstrumentationData  : @16@0:8  imp=0x7ffb08495a30
      - fragmentFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ffb08495a3c
      - getFragmentShaderTelemetryID  : I16@0:8  imp=0x7ffb08495a48
      - getVertexShaderTelemetryID  : I16@0:8  imp=0x7ffb08495a54
      - gpuHandle  : Q16@0:8  imp=0x7ffb08495a60
      - maxTotalThreadsPerMeshThreadgroup  : Q16@0:8  imp=0x7ffb08495a6c
      - maxTotalThreadsPerObjectThreadgroup  : Q16@0:8  imp=0x7ffb08495a78
      - meshDebugInstrumentationData  : @16@0:8  imp=0x7ffb08495a84
      - meshThreadExecutionWidth  : Q16@0:8  imp=0x7ffb08495a90
      - newFragmentIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb08495a9c
      - newFragmentShaderDebugInfo  : @16@0:8  imp=0x7ffb08495aa8
      - newRenderPipelineStateWithAdditionalBinaryFunctions:fragmentAdditionalBinaryFunctions:error:  : @40@0:8@16@24^@32  imp=0x7ffb08495ab4
      - newTileIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb08495ac0
      - newTileRenderPipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ffb08495acc
      - newVertexIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb08495ad8
      - newVertexShaderDebugInfo  : @16@0:8  imp=0x7ffb08495ae4
      - newVisibleFunctionTableFromFragmentStageWithDescriptor:  : @24@0:8@16  imp=0x7ffb08495af0
      - newVisibleFunctionTableFromMeshStageWithDescriptor:  : @24@0:8@16  imp=0x7ffb08495afc
      - newVisibleFunctionTableFromObjectStageWithDescriptor:  : @24@0:8@16  imp=0x7ffb08495b08
      - newVisibleFunctionTableFromTileStageWithDescriptor:  : @24@0:8@16  imp=0x7ffb08495b14
      - newVisibleFunctionTableFromVertexStageWithDescriptor:  : @24@0:8@16  imp=0x7ffb08495b20
      - objectDebugInstrumentationData  : @16@0:8  imp=0x7ffb08495b2c
      - objectFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ffb08495b38
      - objectThreadExecutionWidth  : Q16@0:8  imp=0x7ffb08495b44
      - setEmulationMeshMaxPrimitiveCount:  : v24@0:8Q16  imp=0x7ffb08495b50
      - setEmulationMeshShaderIntermediateBufferSlot:  : v24@0:8Q16  imp=0x7ffb08495b5c
      - setEmulationMeshShaderPSO:  : v24@0:8@16  imp=0x7ffb08495b68
      - setEmulationMeshSize:  : v24@0:8Q16  imp=0x7ffb08495b74
      - setEmulationObjectShaderIntermediateBufferSlot:  : v24@0:8Q16  imp=0x7ffb08495b80
      - setEmulationObjectShaderPSO:  : v24@0:8@16  imp=0x7ffb08495b8c
      - setEmulationPayloadMemoryLength:  : v24@0:8Q16  imp=0x7ffb08495b98
      - setEmulationPrimitiveTopology:  : v24@0:8Q16  imp=0x7ffb08495ba4
      - setEmulationVertexShaderIntermediateBufferSlot:  : v24@0:8Q16  imp=0x7ffb08495bb0
      - setUsesMeshShaderEmulation:  : v20@0:8c16  imp=0x7ffb08495bbc
      - shaderValidationState  : q16@0:8  imp=0x7ffb08495bc8
      - textureWriteRoundingMode  : q16@0:8  imp=0x7ffb08495bd4
      - tileDebugInstrumentationData  : @16@0:8  imp=0x7ffb08495be0
      - usesMeshShaderEmulation  : c16@0:8  imp=0x7ffb08495bec
      - vertexDebugInstrumentationData  : @16@0:8  imp=0x7ffb08495bf8
      - vertexFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ffb08495c04
  optional_instance (5):
      - explicitVisibilityGroupID  : I16@0:8  imp=0x7ffb08496a68
      - gpuAddress  : Q16@0:8  imp=0x7ffb08496a74
      - newMeshIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb08496a80
      - newObjectIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ffb08496a8c
      - resourceIndex  : Q16@0:8  imp=0x7ffb08496a98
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
      - resourceOptions  : Q16@0:8  imp=0x7ffb08495c18
      - allocatedSize  : Q16@0:8  imp=0x7ffb08495c24
      - cpuCacheMode  : Q16@0:8  imp=0x7ffb08495c30
      - device  : @16@0:8  imp=0x7ffb08495c3c
      - hazardTrackingMode  : Q16@0:8  imp=0x7ffb08495c48
      - heap  : @16@0:8  imp=0x7ffb08495c54
      - heapOffset  : Q16@0:8  imp=0x7ffb08495c60
      - isAliasable  : c16@0:8  imp=0x7ffb08495c6c
      - label  : @16@0:8  imp=0x7ffb08495c78
      - makeAliasable  : v16@0:8  imp=0x7ffb08495c84
      - setLabel:  : v24@0:8@16  imp=0x7ffb08495c90
      - setOwnerWithIdentity:  : i20@0:8I16  imp=0x7ffb08495c9c
      - setPurgeableState:  : Q24@0:8Q16  imp=0x7ffb08495ca8
      - storageMode  : Q16@0:8  imp=0x7ffb08495cb4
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
      - isWriteComplete  : c16@0:8  imp=0x7ffb08495cc8
      - allocationID  : Q16@0:8  imp=0x7ffb08495cd4
      - doesAliasAllResources:count:  : c32@0:8r^@16Q24  imp=0x7ffb08495ce0
      - doesAliasAnyResources:count:  : c32@0:8r^@16Q24  imp=0x7ffb08495cec
      - doesAliasResource:  : c24@0:8@16  imp=0x7ffb08495cf8
      - isComplete  : c16@0:8  imp=0x7ffb08495d04
      - isPurgeable  : c16@0:8  imp=0x7ffb08495d10
      - protectionOptions  : Q16@0:8  imp=0x7ffb08495d1c
      - responsibleProcess  : i16@0:8  imp=0x7ffb08495d28
      - setResponsibleProcess:  : v20@0:8i16  imp=0x7ffb08495d34
      - unfilteredResourceOptions  : Q16@0:8  imp=0x7ffb08495d40
      - waitUntilComplete  : v16@0:8  imp=0x7ffb08495d4c
  optional_instance (1):
      - setOwnerWithIdentity:  : i20@0:8I16  imp=0x7ffb08496ab0
  property responsibleProcess : Ti
  property allocationID : TQ,R
  property protectionOptions : TQ,R
  property unfilteredResourceOptions : TQ,R

## MTLTexture
  required_instance (34):
      - swizzle  : {?=CCCC}16@0:8  imp=0x7ffb08495d60
      - compressionType  : q16@0:8  imp=0x7ffb08495d6c
      - allowGPUOptimizedContents  : c16@0:8  imp=0x7ffb08495d78
      - arrayLength  : Q16@0:8  imp=0x7ffb08495d84
      - buffer  : @16@0:8  imp=0x7ffb08495d90
      - bufferBytesPerRow  : Q16@0:8  imp=0x7ffb08495d9c
      - bufferOffset  : Q16@0:8  imp=0x7ffb08495da8
      - depth  : Q16@0:8  imp=0x7ffb08495db4
      - getBytes:bytesPerRow:bytesPerImage:fromRegion:mipmapLevel:slice:  : v104@0:8^v16Q24Q32{?={?=QQQ}{?=QQQ}}40Q88Q96  imp=0x7ffb08495dc0
      - getBytes:bytesPerRow:fromRegion:mipmapLevel:  : v88@0:8^v16Q24{?={?=QQQ}{?=QQQ}}32Q80  imp=0x7ffb08495dcc
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ffb08495dd8
      - height  : Q16@0:8  imp=0x7ffb08495de4
      - iosurface  : ^{__IOSurface=}16@0:8  imp=0x7ffb08495df0
      - iosurfacePlane  : Q16@0:8  imp=0x7ffb08495dfc
      - isFramebufferOnly  : c16@0:8  imp=0x7ffb08495e08
      - isShareable  : c16@0:8  imp=0x7ffb08495e14
      - mipmapLevelCount  : Q16@0:8  imp=0x7ffb08495e20
      - newRemoteTextureViewForDevice:  : @24@0:8@16  imp=0x7ffb08495e2c
      - newSharedTextureHandle  : @16@0:8  imp=0x7ffb08495e38
      - newTextureViewWithPixelFormat:  : @24@0:8Q16  imp=0x7ffb08495e44
      - newTextureViewWithPixelFormat:textureType:levels:slices:  : @64@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48  imp=0x7ffb08495e50
      - newTextureViewWithPixelFormat:textureType:levels:slices:swizzle:  : @68@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48{?=CCCC}64  imp=0x7ffb08495e5c
      - parentRelativeLevel  : Q16@0:8  imp=0x7ffb08495e68
      - parentRelativeSlice  : Q16@0:8  imp=0x7ffb08495e74
      - parentTexture  : @16@0:8  imp=0x7ffb08495e80
      - pixelFormat  : Q16@0:8  imp=0x7ffb08495e8c
      - remoteStorageTexture  : @16@0:8  imp=0x7ffb08495e98
      - replaceRegion:mipmapLevel:slice:withBytes:bytesPerRow:bytesPerImage:  : v104@0:8{?={?=QQQ}{?=QQQ}}16Q64Q72r^v80Q88Q96  imp=0x7ffb08495ea4
      - replaceRegion:mipmapLevel:withBytes:bytesPerRow:  : v88@0:8{?={?=QQQ}{?=QQQ}}16Q64r^v72Q80  imp=0x7ffb08495eb0
      - rootResource  : @16@0:8  imp=0x7ffb08495ebc
      - sampleCount  : Q16@0:8  imp=0x7ffb08495ec8
      - textureType  : Q16@0:8  imp=0x7ffb08495ed4
      - usage  : Q16@0:8  imp=0x7ffb08495ee0
      - width  : Q16@0:8  imp=0x7ffb08495eec
  optional_instance (3):
      - tailSizeInBytes  : Q16@0:8  imp=0x7ffb08496ac8
      - firstMipmapInTail  : Q16@0:8  imp=0x7ffb08496ad4
      - isSparse  : c16@0:8  imp=0x7ffb08496ae0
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
      - formattedDescription:  : @24@0:8Q16  imp=0x7ffb08495f00

## MTLTextureSPI
  required_instance (12):
      - colorSpaceConversionMatrix  : Q16@0:8  imp=0x7ffb08495f18
      - compressionFeedback  : q16@0:8  imp=0x7ffb08495f24
      - compressionFootprint  : Q16@0:8  imp=0x7ffb08495f30
      - didModifyData  : v16@0:8  imp=0x7ffb08495f3c
      - gpuHandle  : Q16@0:8  imp=0x7ffb08495f48
      - iosurface  : ^{__IOSurface=}16@0:8  imp=0x7ffb08495f54
      - iosurfacePlane  : Q16@0:8  imp=0x7ffb08495f60
      - isCompressed  : c16@0:8  imp=0x7ffb08495f6c
      - isDrawable  : c16@0:8  imp=0x7ffb08495f78
      - numFaces  : Q16@0:8  imp=0x7ffb08495f84
      - rotation  : Q16@0:8  imp=0x7ffb08495f90
      - swizzleKey  : I16@0:8  imp=0x7ffb08495f9c
  optional_instance (10):
      - uniqueIdentifier  : Q16@0:8  imp=0x7ffb08496af8
      - canGenerateMipmapLevels  : c16@0:8  imp=0x7ffb08496b04
      - generateMipmapLevel:slice:  : v32@0:8Q16Q24  imp=0x7ffb08496b10
      - gpuAddress  : Q16@0:8  imp=0x7ffb08496b1c
      - newCompressedTextureViewWithPixelFormat:textureType:level:slice:  : @48@0:8Q16Q24Q32Q40  imp=0x7ffb08496b28
      - newTextureViewWithPixelFormat:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ffb08496b34
      - newTextureViewWithPixelFormat:textureType:levels:slices:resourceIndex:  : @72@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48Q64  imp=0x7ffb08496b40
      - newTextureViewWithPixelFormat:textureType:levels:slices:swizzle:resourceIndex:  : @76@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48{?=CCCC}64Q68  imp=0x7ffb08496b4c
      - resourceIndex  : Q16@0:8  imp=0x7ffb08496b58
      - sparseSurfaceDefaultValue  : Q16@0:8  imp=0x7ffb08496b64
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
      - generateMotionVectorsForTexture:previousTexture:resultBuffer:bufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ffb08495fb0
      - setMotionEstimationPipeline:  : v24@0:8@16  imp=0x7ffb08495fbc
      - updateFence:  : v24@0:8@16  imp=0x7ffb08495fc8
      - waitForFence:  : v24@0:8@16  imp=0x7ffb08495fd4

## NSObject
  required_instance (19):
      - release  : Vv16@0:8  imp=0x7ffb08495fe8
      - isProxy  : c16@0:8  imp=0x7ffb08495ff4
      - autorelease  : @16@0:8  imp=0x7ffb08496000
      - class  : #16@0:8  imp=0x7ffb0849600c
      - conformsToProtocol:  : c24@0:8@16  imp=0x7ffb08496018
      - description  : @16@0:8  imp=0x7ffb08496024
      - hash  : Q16@0:8  imp=0x7ffb08496030
      - isEqual:  : c24@0:8@16  imp=0x7ffb0849603c
      - isKindOfClass:  : c24@0:8#16  imp=0x7ffb08496048
      - isMemberOfClass:  : c24@0:8#16  imp=0x7ffb08496054
      - performSelector:  : @24@0:8:16  imp=0x7ffb08496060
      - performSelector:withObject:  : @32@0:8:16@24  imp=0x7ffb0849606c
      - performSelector:withObject:withObject:  : @40@0:8:16@24@32  imp=0x7ffb08496078
      - respondsToSelector:  : c24@0:8:16  imp=0x7ffb08496084
      - retain  : @16@0:8  imp=0x7ffb08496090
      - retainCount  : Q16@0:8  imp=0x7ffb0849609c
      - self  : @16@0:8  imp=0x7ffb084960a8
      - superclass  : #16@0:8  imp=0x7ffb084960b4
      - zone  : ^{_NSZone=}16@0:8  imp=0x7ffb084960c0
  optional_instance (1):
      - debugDescription  : @16@0:8  imp=0x7ffb08496b78
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C

## RDSXPCControlProtocol
  required_instance (1):
      - setGPU:clockMode:withReply:  : v40@0:8@16@24@?32  imp=0x7ffb08496b90

## RDSXPCProfileProtocol
  required_instance (10):
      - writeTraceData:  : v24@0:8@16  imp=0x7ffb08496ba8
      - connectClientWithInfo:andReply:  : v32@0:8@16@?24  imp=0x7ffb08496bb4
      - isTracePending:  : v24@0:8@?16  imp=0x7ffb08496bc0
      - abortTrace  : v16@0:8  imp=0x7ffb08496bcc
      - beginTrace  : v16@0:8  imp=0x7ffb08496bd8
      - disableTraces  : v16@0:8  imp=0x7ffb08496be4
      - driverTickWithReply:  : v24@0:8@?16  imp=0x7ffb08496bf0
      - endTrace  : v16@0:8  imp=0x7ffb08496bfc
      - getClientId:  : v24@0:8@?16  imp=0x7ffb08496c08
      - isProfilingEnabled:  : v24@0:8@?16  imp=0x7ffb08496c14
