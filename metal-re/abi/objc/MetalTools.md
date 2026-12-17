# ObjC ABI: /System/Library/PrivateFrameworks/MetalTools.framework/Versions/A/MetalTools

- image base: 0x7ff8026f0000
- rebase pointers: <sharedRegionStart base=0x7ff800000000>
- classes: 195 (undecodable class pointers: 0)
- methods: 6881 (undecodable entries: 0)
- protocols: 101 (undecodable: 0)
- ivars: 859 (undecodable: 0)
- properties: 2360
- categories: 0

## MTLCountersBlitCommandEncoder : MTLToolsBlitCommandEncoder

- address: 0x7ff843af6048  ro: 0x7ff8403b81c8
- instance size: 56  ivar start: 48  flags: 0x0
  ivar _traceEncoder : @"MTLCountersTraceBlitCommandEncoder" @ 48 (size 8)
  instance methods (30):
    - dealloc  : v16@0:8  imp=0x7ff8027fd483
    - pushDebugGroup:  : v24@0:8@16  imp=0x7ff8027fd518
    - synchronizeTexture:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ff8027fdfb8
    - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v120@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96  imp=0x7ff8027fd77e
    - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:options:  : v128@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96Q120  imp=0x7ff8027fd83a
    - copyFromBuffer:sourceOffset:toBuffer:destinationOffset:size:  : v56@0:8@16Q24@32Q40Q48  imp=0x7ff8027fde47
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:  : v120@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112  imp=0x7ff8027fd8fd
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:options:  : v128@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112Q120  imp=0x7ff8027fd9aa
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v136@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112  imp=0x7ff8027fd60c
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:options:  : v144@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112Q136  imp=0x7ff8027fd6bf
    - copyFromTexture:sourceSlice:sourceLevel:toTexture:destinationSlice:destinationLevel:sliceCount:levelCount:  : v80@0:8@16Q24Q32@40Q48Q56Q64Q72  imp=0x7ff8027fdd5f
    - copyFromTexture:toTexture:  : v32@0:8@16@24  imp=0x7ff8027fdde5
    - endEncoding  : v16@0:8  imp=0x7ff8027fdf6a
    - fillBuffer:range:pattern4:  : v44@0:8@16{_NSRange=QQ}24I40  imp=0x7ff8027fdb19
    - fillBuffer:range:value:  : v44@0:8@16{_NSRange=QQ}24C40  imp=0x7ff8027fdaa7
    - fillTexture:level:slice:region:bytes:length:  : v104@0:8@16Q24Q32{?={?=QQQ}{?=QQQ}}40r^v88Q96  imp=0x7ff8027fdb8b
    - fillTexture:level:slice:region:color:  : v120@0:8@16Q24Q32{?={?=QQQ}{?=QQQ}}40{?=dddd}88  imp=0x7ff8027fdc26
    - fillTexture:level:slice:region:color:pixelFormat:  : v128@0:8@16Q24Q32{?={?=QQQ}{?=QQQ}}40{?=dddd}88Q120  imp=0x7ff8027fdcbe
    - generateMipmapsForTexture:  : v24@0:8@16  imp=0x7ff8027fda54
    - initWithBlitCommandEncoder:commandBuffer:descriptor:  : @40@0:8@16@24@32  imp=0x7ff8027fd404
    - insertDebugSignpost:  : v24@0:8@16  imp=0x7ff8027fd4c5
    - optimizeContentsForCPUAccess:  : v24@0:8@16  imp=0x7ff8027fe130
    - optimizeContentsForCPUAccess:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ff8027fe183
    - optimizeContentsForGPUAccess:  : v24@0:8@16  imp=0x7ff8027fe074
    - optimizeContentsForGPUAccess:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ff8027fe0c7
    - popDebugGroup  : v16@0:8  imp=0x7ff8027fd56b
    - setLabel:  : v24@0:8@16  imp=0x7ff8027fd5b9
    - synchronizeResource:  : v24@0:8@16  imp=0x7ff8027fe021
    - updateFence:  : v24@0:8@16  imp=0x7ff8027fdec4
    - waitForFence:  : v24@0:8@16  imp=0x7ff8027fdf17

## MTLCountersCommandBuffer : MTLToolsCommandBuffer

- address: 0x7ff843af53c8  ro: 0x7ff8403ad870
- instance size: 152  ivar start: 144  flags: 0x0
  ivar _traceBuffer : @"MTLCountersTraceCommandBuffer" @ 144 (size 8)
  property traceBuffer : T@"MTLCountersTraceCommandBuffer",R,N,V_traceBuffer
  instance methods (22):
    - dealloc  : v16@0:8  imp=0x7ff8027d65ac
    - addPurgedHeap:  : v24@0:8@16  imp=0x7ff8027d707a
    - addPurgedResource:  : v24@0:8@16  imp=0x7ff8027d7049
    - blitCommandEncoder  : @16@0:8  imp=0x7ff8027d6831
    - blitCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff8027d6a8b
    - computeCommandEncoder  : @16@0:8  imp=0x7ff8027d695e
    - computeCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff8027d69f3
    - computeCommandEncoderWithDispatchType:  : @24@0:8Q16  imp=0x7ff8027d6b23
    - initWithCommandBuffer:commandQueue:descriptor:  : @40@0:8@16@24@32  imp=0x7ff8027d64da
    - parallelRenderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff8027d6bbb
    - presentDrawable:  : v24@0:8@16  imp=0x7ff8027d7147
    - presentDrawable:atTime:  : v32@0:8@16d24  imp=0x7ff8027d719a
    - renderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff8027d68c6
    - resourceStateCommandEncoder  : @16@0:8  imp=0x7ff8027d6fb4
    - resourceStateCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff8027d6f1c
    - sampledComputeCommandEncoderWithDescriptor:programInfoBuffer:capacity:  : @40@0:8@16^(?={?=b8b24IQQ}{?=b8b24IQQ})24Q32  imp=0x7ff8027d6e68
    - sampledComputeCommandEncoderWithDispatchType:programInfoBuffer:capacity:  : @40@0:8Q16^(?={?=b8b24IQQ}{?=b8b24IQQ})24Q32  imp=0x7ff8027d6db4
    - sampledComputeCommandEncoderWithProgramInfoBuffer:capacity:  : @32@0:8^(?={?=b8b24IQQ}{?=b8b24IQQ})16Q24  imp=0x7ff8027d6d07
    - sampledRenderCommandEncoderWithDescriptor:programInfoBuffer:capacity:  : @40@0:8@16^(?={?=b8b24IQQ}{?=b8b24IQQ})24Q32  imp=0x7ff8027d6c53
    - traceBuffer  : @16@0:8  imp=0x7ff8027d71ff
    - waitUntilCompleted  : v16@0:8  imp=0x7ff8027d70f9
    - waitUntilScheduled  : v16@0:8  imp=0x7ff8027d70ab

## MTLCountersCommandQueue : MTLToolsCommandQueue

- address: 0x7ff843af4d88  ro: 0x7ff8403a07a0
- instance size: 96  ivar start: 88  flags: 0x0
  ivar _tracePath : @"NSString" @ 88 (size 8)
  property tracePath : T@"NSString",R,N,V_tracePath
  instance methods (5):
    - commandBuffer  : @16@0:8  imp=0x7ff80279d331
    - commandBufferWithDescriptor:  : @24@0:8@16  imp=0x7ff80279d45b
    - commandBufferWithUnretainedReferences  : @16@0:8  imp=0x7ff80279d3c6
    - initWithCommandQueue:device:  : @32@0:8@16@24  imp=0x7ff80279ce7b
    - tracePath  : @16@0:8  imp=0x7ff80279d522

## MTLCountersComputeCommandEncoder : MTLToolsComputeCommandEncoder

- address: 0x7ff843af3bb8  ro: 0x7ff84038e970
- instance size: 64  ivar start: 52  flags: 0x0
  ivar _APITimingEnabled : B @ 52 (size 1)
  ivar _traceEncoder : @"MTLCountersTraceComputeCommandEncoder" @ 56 (size 8)
  instance methods (38):
    - dealloc  : v16@0:8  imp=0x7ff80272dfc0
    - pushDebugGroup:  : v24@0:8@16  imp=0x7ff80272e0b8
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ff80272f6f9
    - dispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ff80272ef0b
    - dispatchThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerThreadgroup:  : v56@0:8@16Q24{?=QQQ}32  imp=0x7ff80272efe8
    - dispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ff80272f0cc
    - dispatchThreadsWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ff80272f1a9
    - endEncoding  : v16@0:8  imp=0x7ff80272f3e5
    - initWithComputeCommandEncoder:commandBuffer:descriptor:  : @40@0:8@16@24@32  imp=0x7ff80272df1a
    - insertDebugSignpost:  : v24@0:8@16  imp=0x7ff80272e002
    - memoryBarrierWithResources:count:  : v32@0:8r^@16Q24  imp=0x7ff80272f87f
    - memoryBarrierWithScope:  : v24@0:8Q16  imp=0x7ff80272f7c9
    - popDebugGroup  : v16@0:8  imp=0x7ff80272e16e
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80272e468
    - setBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80272e54c
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff80272e61c
    - setBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff80272e384
    - setComputePipelineState:  : v24@0:8@16  imp=0x7ff80272e2ce
    - setImageBlockWidth:height:  : v32@0:8Q16Q24  imp=0x7ff80272ed27
    - setIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80272fb03
    - setIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80272fbd3
    - setLabel:  : v24@0:8@16  imp=0x7ff80272e218
    - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff80272e8c3
    - setSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ff80272ea77
    - setSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ff80272eb65
    - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80272e993
    - setStageInRegion:  : v64@0:8{?={?=QQQ}{?=QQQ}}16  imp=0x7ff80272ed67
    - setStageInRegionWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ff80272ee3b
    - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff80272e70f
    - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80272e7df
    - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80272ec57
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80272f94f
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80272fa1f
    - updateFence:  : v24@0:8@16  imp=0x7ff80272f279
    - useHeap:  : v24@0:8@16  imp=0x7ff80272f643
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ff80272f48f
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ff80272f55f
    - waitForFence:  : v24@0:8@16  imp=0x7ff80272f32f

## MTLCountersDevice : MTLToolsDevice

- address: 0x7ff843af4a68  ro: 0x7ff84039cac8
- instance size: 113  ivar start: 112  flags: 0x0
  ivar _APITimingEnabled : c @ 112 (size 1)
  property APITimingEnabled : Tc,R,N,V_APITimingEnabled
  instance methods (72):
    - dealloc  : v16@0:8  imp=0x7ff802781084
    - newCommandQueue  : @16@0:8  imp=0x7ff802781242
    - newDynamicLibraryFromURL:error:  : @32@0:8@16^@24  imp=0x7ff802781b6a
    - newRenderPipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff802781c7e
    - APITimingEnabled  : c16@0:8  imp=0x7ff8027822ed
    - newComputePipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff802781d03
    - newDynamicLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ff802781aa5
    - newLibraryWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80278192a
    - _newRenderPipelineStateWithTileDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff802781ffa
    - _newRenderPipelineStateWithTileDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff802781f3a
    - areWritableHeapsEnabled  : c16@0:8  imp=0x7ff802782293
    - initWithBaseObject:parent:  : @32@0:8@16@24  imp=0x7ff802781030
    - newBufferWithBytes:length:options:  : @40@0:8r^v16Q24Q32  imp=0x7ff80278143a
    - newBufferWithBytesNoCopy:length:options:deallocator:  : @48@0:8^v16Q24Q32@?40  imp=0x7ff80278147f
    - newBufferWithDescriptor:  : @24@0:8@16  imp=0x7ff8027814d3
    - newBufferWithIOSurface:  : @24@0:8^{__IOSurface=}16  imp=0x7ff8027821ba
    - newBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ff8027813fa
    - newCommandQueueWithDescriptor:  : @24@0:8@16  imp=0x7ff802781325
    - newCommandQueueWithMaxCommandBufferCount:  : @24@0:8Q16  imp=0x7ff8027812ac
    - newComputePipelineStateWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff802781d57
    - newComputePipelineStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff802781cc3
    - newComputePipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff802781d97
    - newComputePipelineStateWithFunction:completionHandler:  : v32@0:8@16@?24  imp=0x7ff802781e70
    - newComputePipelineStateWithFunction:error:  : @32@0:8@16^@24  imp=0x7ff802781ddc
    - newComputePipelineStateWithFunction:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff802781eb0
    - newComputePipelineStateWithFunction:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff802781e1c
    - newComputePipelineStateWithImageFilterFunctionsSPI:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ff802781ef5
    - newDagStringWithGraphs:  : @24@0:8@16  imp=0x7ff8027819a5
    - newDefaultLibrary  : @16@0:8  imp=0x7ff80278162b
    - newDefaultLibraryWithBundle:error:  : @32@0:8@16^@24  imp=0x7ff802781656
    - newDepthStencilStateWithDescriptor:  : @24@0:8@16  imp=0x7ff802781558
    - newDynamicLibrary:computeDescriptor:error:  : @40@0:8@16@24^@32  imp=0x7ff802781b25
    - newDynamicLibrary:error:  : @32@0:8@16^@24  imp=0x7ff802781ae5
    - newFence  : @16@0:8  imp=0x7ff80278139e
    - newFunctionWithGLCoreIR:functionType:  : @32@0:8^v16Q24  imp=0x7ff8027810b3
    - newFunctionWithGLCoreIR:inputsDescription:functionType:  : @40@0:8^v16@24Q32  imp=0x7ff8027810f3
    - newFunctionWithGLESIR:functionType:  : @32@0:8^v16Q24  imp=0x7ff802781138
    - newFunctionWithGLESIR:inputsDescription:functionType:  : @40@0:8^v16@24Q32  imp=0x7ff802781178
    - newFunctionWithGLIR:functionType:  : @32@0:8^v16Q24  imp=0x7ff8027811bd
    - newFunctionWithGLIR:inputsDescription:functionType:  : @40@0:8^v16@24Q32  imp=0x7ff8027811fd
    - newHeapWithDescriptor:  : @24@0:8@16  imp=0x7ff8027813c9
    - newLibraryWithCIFilters:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ff8027819d6
    - newLibraryWithCIFiltersForComputePipeline:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ff802781a60
    - newLibraryWithDAG:functions:error:  : @40@0:8@16@24^@32  imp=0x7ff8027817e0
    - newLibraryWithData:error:  : @32@0:8@16^@24  imp=0x7ff802781716
    - newLibraryWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80278193c
    - newLibraryWithDescriptorSPI:error:  : @32@0:8@16^@24  imp=0x7ff80278194e
    - newLibraryWithFile:error:  : @32@0:8@16^@24  imp=0x7ff802781696
    - newLibraryWithGraphs:functions:error:  : @40@0:8@16@24^@32  imp=0x7ff802781825
    - newLibraryWithGraphsSPI:functions:error:  : @40@0:8@16@24^@32  imp=0x7ff802781960
    - newLibraryWithImageFilterFunctionsSPI:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ff802781a1b
    - newLibraryWithSource:options:completionHandler:  : v40@0:8@16@24@?32  imp=0x7ff80278179b
    - newLibraryWithSource:options:error:  : @40@0:8@16@24^@32  imp=0x7ff802781756
    - newLibraryWithStitchedDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff8027818aa
    - newLibraryWithStitchedDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80278186a
    - newLibraryWithStitchedDescriptorSPI:error:  : @32@0:8@16^@24  imp=0x7ff8027818ea
    - newLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ff8027816d6
    - newRenderPipelineStateWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff802781c3e
    - newRenderPipelineStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff802781baa
    - newRenderPipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff802781bea
    - newRenderPipelineStateWithTileDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff8027820b4
    - newRenderPipelineStateWithTileDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff802781fba
    - newRenderPipelineStateWithTileDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff802782117
    - newRenderPipelineStateWithTileDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff802781fe8
    - newSamplerStateWithDescriptor:  : @24@0:8@16  imp=0x7ff8027815fa
    - newTextureWithBytesNoCopy:length:descriptor:deallocator:  : @48@0:8^v16Q24@32@?40  imp=0x7ff802781504
    - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ff802781589
    - newTextureWithDescriptor:iosurface:plane:  : @40@0:8@16^{__IOSurface=}24Q32  imp=0x7ff802782175
    - newTextureWithSurface:buffer:  : @32@0:8Q16Q24  imp=0x7ff8027815ba
    - newTiledTextureWithBytesNoCopy:length:deallocator:descriptor:offset:bytesPerRow:  : @64@0:8^v16Q24@?32@40Q48Q56  imp=0x7ff80278223f
    - newTiledTextureWithBytesNoCopy:length:descriptor:offset:bytesPerRow:  : @56@0:8^v16Q24@32Q40Q48  imp=0x7ff8027821eb
    - setWritableHeapsEnabled:  : v20@0:8c16  imp=0x7ff8027822be

## MTLCountersParallelRenderCommandEncoder : MTLToolsParallelRenderCommandEncoder

- address: 0x7ff843af4428  ro: 0x7ff840398170
- instance size: 48  ivar start: 48  flags: 0x0
  instance methods (6):
    - initWithBaseRenderPass:commandBuffer:descriptor:  : @40@0:8@16@24@32  imp=0x7ff8027564b7
    - renderCommandEncoder  : @16@0:8  imp=0x7ff802756590
    - sampledRenderCommandEncoderWithProgramInfoBuffer:capacity:  : @32@0:8^(?={?=b8b24IQQ}{?=b8b24IQQ})16Q24  imp=0x7ff8027564e6
    - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802756622
    - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ff802756662
    - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ff802756693

## MTLCountersRenderCommandEncoder : MTLToolsRenderCommandEncoder

- address: 0x7ff843af3398  ro: 0x7ff84037fa40
- instance size: 64  ivar start: 52  flags: 0x0
  ivar _APITimingEnabled : B @ 52 (size 1)
  ivar _traceEncoder : @"MTLCountersTraceRenderCommandEncoder" @ 56 (size 8)
  instance methods (98):
    - dealloc  : v16@0:8  imp=0x7ff8026fe375
    - pushDebugGroup:  : v24@0:8@16  imp=0x7ff8026fe46d
    - setScissorRect:  : v48@0:8{?=QQQQ}16  imp=0x7ff802700c73
    - setTileSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80270013f
    - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8026fe81d
    - setVisibilityResultMode:offset:  : v32@0:8Q16Q24  imp=0x7ff8027013b3
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ff8027006ce
    - _initWithCommandBuffer:  : v24@0:8@16  imp=0x7ff8026fe237
    - dispatchThreadsPerTile:  : v40@0:8{?=QQQ}16  imp=0x7ff80270021d
    - drawIndexedPatches:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v72@0:8Q16@24Q32@40Q48@56Q64  imp=0x7ff802702742
    - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:  : v88@0:8Q16Q24Q32@40Q48@56Q64Q72Q80  imp=0x7ff802702613
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:  : v56@0:8Q16Q24Q32@40Q48  imp=0x7ff802701a48
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:  : v64@0:8Q16Q24Q32@40Q48Q56  imp=0x7ff80270193b
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ff802701c52
    - drawIndexedPrimitives:indexType:indexBuffer:indexBufferOffset:indirectBuffer:indirectBufferOffset:  : v64@0:8Q16Q24@32Q40@48Q56  imp=0x7ff802701e56
    - drawPatches:patchIndexBuffer:patchIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v56@0:8Q16@24Q32@40Q48  imp=0x7ff80270250e
    - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:  : v72@0:8Q16Q24Q32@40Q48Q56Q64  imp=0x7ff8027023f4
    - drawPrimitives:indirectBuffer:indirectBufferOffset:  : v40@0:8Q16@24Q32  imp=0x7ff802701d72
    - drawPrimitives:vertexStart:vertexCount:  : v40@0:8Q16Q24Q32  imp=0x7ff802701857
    - drawPrimitives:vertexStart:vertexCount:instanceCount:  : v48@0:8Q16Q24Q32Q40  imp=0x7ff802701764
    - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ff802701b4d
    - endEncoding  : v16@0:8  imp=0x7ff8027021ad
    - initWithRenderCommandEncoder:parent:  : @32@0:8@16@24  imp=0x7ff8026fe2ae
    - initWithRenderCommandEncoder:parent:descriptor:  : @40@0:8@16@24@32  imp=0x7ff8026fe31c
    - insertDebugSignpost:  : v24@0:8@16  imp=0x7ff8026fe3b7
    - memoryBarrierWithResources:count:afterStages:beforeStages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ff802702940
    - memoryBarrierWithScope:afterStages:beforeStages:  : v40@0:8Q16Q24Q32  imp=0x7ff80270285c
    - popDebugGroup  : v16@0:8  imp=0x7ff8026fe523
    - setBlendColorRed:green:blue:alpha:  : v32@0:8f16f20f24f28  imp=0x7ff802701483
    - setColorResolveTexture:slice:depthPlane:level:atIndex:  : v56@0:8@16Q24Q32Q40Q48  imp=0x7ff80270156c
    - setColorResolveTexture:slice:depthPlane:level:yInvert:atIndex:  : v60@0:8@16Q24Q32Q40c48Q52  imp=0x7ff8027015c0
    - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802701177
    - setCullMode:  : v24@0:8Q16  imp=0x7ff8027009f8
    - setDepthBias:slopeScale:clamp:  : v28@0:8f16f20f24  imp=0x7ff802700b99
    - setDepthClipMode:  : v24@0:8Q16  imp=0x7ff802700aae
    - setDepthResolveTexture:slice:depthPlane:level:  : v48@0:8@16Q24Q32Q40  imp=0x7ff802701614
    - setDepthResolveTexture:slice:depthPlane:level:yInvert:  : v52@0:8@16Q24Q32Q40c48  imp=0x7ff802701668
    - setDepthStencilState:  : v24@0:8@16  imp=0x7ff802700f41
    - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ff802701247
    - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8026ff4ac
    - setFragmentBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff8026ff590
    - setFragmentBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff8026ff660
    - setFragmentBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff8026ff3c8
    - setFragmentSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff8026ff907
    - setFragmentSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ff8026ffabb
    - setFragmentSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ff8026ffba9
    - setFragmentSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8026ff9d7
    - setFragmentTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff8026ff753
    - setFragmentTexture:atTextureIndex:samplerState:atSamplerIndex:  : v48@0:8@16Q24@32Q40  imp=0x7ff8026ffc9b
    - setFragmentTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8026ff823
    - setFrontFacingWinding:  : v24@0:8Q16  imp=0x7ff802700942
    - setLabel:  : v24@0:8@16  imp=0x7ff8026fe5cd
    - setLineWidth:  : v20@0:8f16  imp=0x7ff802700b64
    - setRenderPipelineState:  : v24@0:8@16  imp=0x7ff8026fe683
    - setScissorRects:count:  : v32@0:8r^{?=QQQQ}16Q24  imp=0x7ff802700d3b
    - setStencilFrontReferenceValue:backReferenceValue:  : v24@0:8I16I20  imp=0x7ff8027010aa
    - setStencilReferenceValue:  : v20@0:8I16  imp=0x7ff802700ff7
    - setStencilResolveTexture:slice:depthPlane:level:  : v48@0:8@16Q24Q32Q40  imp=0x7ff8027016bc
    - setStencilResolveTexture:slice:depthPlane:level:yInvert:  : v52@0:8@16Q24Q32Q40c48  imp=0x7ff802701710
    - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ff8027012fd
    - setTessellationFactorBuffer:offset:instanceStride:  : v40@0:8@16Q24Q32  imp=0x7ff802702257
    - setTessellationFactorScale:  : v20@0:8f16  imp=0x7ff80270233b
    - setThreadgroupMemoryLength:offset:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ff802700248
    - setTileBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8026ffdd3
    - setTileBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff8026ffeb7
    - setTileBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff8026fff87
    - setTileBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff8026ffcef
    - setTileSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027000ff
    - setTileSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ff802700184
    - setTileSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ff8027001d8
    - setTileTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff80270007a
    - setTileTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027000ba
    - setTriangleFillMode:  : v24@0:8Q16  imp=0x7ff802700e8b
    - setVertexAmplificationCount:viewMappings:  : v32@0:8Q16r^{?=II}24  imp=0x7ff802700e4b
    - setVertexAmplificationMode:value:  : v32@0:8Q16Q24  imp=0x7ff802700e0b
    - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff8026febb7
    - setVertexBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff8026fe901
    - setVertexBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ff8026fecaa
    - setVertexBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ff8026fed8e
    - setVertexBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff8026fe9d1
    - setVertexBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff8026fe739
    - setVertexBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ff8026feac4
    - setVertexSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff8026ff034
    - setVertexSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ff8026ff1e8
    - setVertexSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ff8026ff2d6
    - setVertexSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8026ff104
    - setVertexTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff8026fee80
    - setVertexTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8026fef50
    - setViewport:  : v64@0:8{?=dddddd}16  imp=0x7ff80270079e
    - setViewports:count:  : v32@0:8r^{?=dddddd}16Q24  imp=0x7ff802700872
    - textureBarrier  : v16@0:8  imp=0x7ff802702103
    - updateFence:afterStages:  : v32@0:8@16Q24  imp=0x7ff802701f63
    - useHeap:  : v24@0:8@16  imp=0x7ff802700618
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ff80270028d
    - useResource:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ff802700441
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ff80270035d
    - useResources:count:usage:stages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ff802700525
    - waitForFence:beforeStages:  : v32@0:8@16Q24  imp=0x7ff802702033

## MTLCountersResourceStateCommandEncoder : MTLToolsResourceStateCommandEncoder

- address: 0x7ff843af5148  ro: 0x7ff8403a9e98
- instance size: 56  ivar start: 48  flags: 0x0
  ivar _traceEncoder : @"MTLCountersTraceResourceStateCommandEncoder" @ 48 (size 8)
  instance methods (14):
    - dealloc  : v16@0:8  imp=0x7ff8027b2d36
    - pushDebugGroup:  : v24@0:8@16  imp=0x7ff8027b2dcb
    - updateTextureMappings:mode:regions:mipLevels:slices:numRegions:  : v64@0:8@16Q24r^{?={?=QQQ}{?=QQQ}}32r^Q40r^Q48Q56  imp=0x7ff8027b2ebf
    - copyMappingStateFromTexture:mipLevel:slice:toBuffer:offset:numTiles:  : v64@0:8@16Q24Q32@40Q48Q56  imp=0x7ff8027b303d
    - endEncoding  : v16@0:8  imp=0x7ff8027b3213
    - initWithResourceStateCommandEncoder:commandBuffer:descriptor:  : @40@0:8@16@24@32  imp=0x7ff8027b2cb7
    - insertDebugSignpost:  : v24@0:8@16  imp=0x7ff8027b2d78
    - moveTextureMappingsFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v136@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112  imp=0x7ff8027b30ba
    - popDebugGroup  : v16@0:8  imp=0x7ff8027b2e1e
    - setLabel:  : v24@0:8@16  imp=0x7ff8027b2e6c
    - updateFence:  : v24@0:8@16  imp=0x7ff8027b316d
    - updateTextureMapping:mode:indirectBuffer:indirectBufferOffset:  : v48@0:8@16Q24@32Q40  imp=0x7ff8027b2fcb
    - updateTextureMapping:mode:region:mipLevel:slice:  : v96@0:8@16Q24{?={?=QQQ}{?=QQQ}}32Q80Q88  imp=0x7ff8027b2f3c
    - waitForFence:  : v24@0:8@16  imp=0x7ff8027b31c0

## MTLCountersTraceBlitCommandEncoder : MTLCountersTraceCommandEncoder

- address: 0x7ff843af4158  ro: 0x7ff8403941c8
- instance size: 48  ivar start: 48  flags: 0x10
  instance methods (26):
    - synchronizeTexture:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ff802748bd4
    - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v120@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96  imp=0x7ff8027471dc
    - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:options:  : v128@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96Q120  imp=0x7ff8027473e7
    - copyFromBuffer:sourceOffset:toBuffer:destinationOffset:size:  : v56@0:8@16Q24@32Q40Q48  imp=0x7ff802747121
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:  : v120@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112  imp=0x7ff802747c44
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:options:  : v128@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112Q120  imp=0x7ff802747f06
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v136@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112  imp=0x7ff8027476fc
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:options:  : v144@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112Q136  imp=0x7ff802747931
    - copyFromTexture:sourceSlice:sourceLevel:toTexture:destinationSlice:destinationLevel:sliceCount:levelCount:  : v80@0:8@16Q24Q32@40Q48Q56Q64Q72  imp=0x7ff8027488ca
    - copyFromTexture:toTexture:  : v32@0:8@16@24  imp=0x7ff802748a4c
    - fillBuffer:range:pattern4:  : v44@0:8@16{_NSRange=QQ}24I40  imp=0x7ff802748227
    - fillBuffer:range:value:  : v44@0:8@16{_NSRange=QQ}24C40  imp=0x7ff802748126
    - fillTexture:level:slice:region:bytes:length:  : v104@0:8@16Q24Q32{?={?=QQQ}{?=QQQ}}40r^v88Q96  imp=0x7ff802748327
    - fillTexture:level:slice:region:color:  : v120@0:8@16Q24Q32{?={?=QQQ}{?=QQQ}}40{?=dddd}88  imp=0x7ff8027484c6
    - fillTexture:level:slice:region:color:pixelFormat:  : v128@0:8@16Q24Q32{?={?=QQQ}{?=QQQ}}40{?=dddd}88Q120  imp=0x7ff80274870b
    - generateMipmapsForTexture:  : v24@0:8@16  imp=0x7ff802748ada
    - getTextureAccessCounters:region:mipLevel:slice:resetCounters:countersBuffer:countersBufferOffset:  : v108@0:8@16{?={?=QQQ}{?=QQQ}}24Q72Q80c88@92Q100  imp=0x7ff802748f93
    - init:  : @24@0:8^{BinaryBuffer=^^?{StreamBuffer=***}{mach_timebase_info=II}}16  imp=0x7ff8027470ed
    - optimizeContentsForCPUAccess:  : v24@0:8@16  imp=0x7ff802748e7d
    - optimizeContentsForCPUAccess:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ff802748efa
    - optimizeContentsForGPUAccess:  : v24@0:8@16  imp=0x7ff802748d67
    - optimizeContentsForGPUAccess:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ff802748de4
    - resetTextureAccessCounters:region:mipLevel:slice:  : v88@0:8@16{?={?=QQQ}{?=QQQ}}24Q72Q80  imp=0x7ff802749139
    - synchronizeResource:  : v24@0:8@16  imp=0x7ff802748b57
    - updateFence:  : v24@0:8@16  imp=0x7ff802748c6d
    - waitForFence:  : v24@0:8@16  imp=0x7ff802748cea

## MTLCountersTraceCommandBuffer : NSObject

- address: 0x7ff843af4298  ro: 0x7ff8403944b0
- instance size: 104  ivar start: 8  flags: 0x14
  ivar _commands : {BinaryBuffer="_vptr$AppendBuffer"^^?"stream"{StreamBuffer="bytes"*"pWrite"*"pEnd"*}"_timebase"{mach_timebase_info="numer"I"denom"I}} @ 8 (size 40)
  ivar _encoders : @"NSMutableArray" @ 48 (size 8)
  ivar _samples : {AppendBuffer="_vptr$AppendBuffer"^^?"stream"{StreamBuffer="bytes"*"pWrite"*"pEnd"*}} @ 56 (size 32)
  ivar _flags : Q @ 88 (size 8)
  ivar _timestamp : Q @ 96 (size 8)
  instance methods (13):
    - dealloc  : v16@0:8  imp=0x7ff80274ecc8
    - .cxx_construct  : @16@0:8  imp=0x7ff802750706
    - appendSamples:length:  : v32@0:8r^v16Q24  imp=0x7ff80274ee87
    - blitCommandEncoder  : @16@0:8  imp=0x7ff80274ed03
    - computeCommandEncoder  : @16@0:8  imp=0x7ff80274ed5a
    - init:  : @20@0:8B16  imp=0x7ff80274ec66
    - presentDrawable:  : v24@0:8@16  imp=0x7ff80274ee73
    - presentDrawable:atTime:  : v32@0:8@16d24  imp=0x7ff80274ee7d
    - renderCommandEncoder  : @16@0:8  imp=0x7ff80274edb1
    - resourceStateCommandEncoder  : @16@0:8  imp=0x7ff80274ee08
    - saveCommandBuffer:queue:profilingResults:  : v40@0:8r^v16@24@32  imp=0x7ff80274eea0
    - waitUntilCompleted  : v16@0:8  imp=0x7ff80274ee69
    - waitUntilScheduled  : v16@0:8  imp=0x7ff80274ee5f

## MTLCountersTraceCommandEncoder : NSObject

- address: 0x7ff843af4108  ro: 0x7ff840394138
- instance size: 48  ivar start: 8  flags: 0x10
  ivar _timer : Q @ 8 (size 8)
  ivar _stream : ^{BinaryBuffer=^^?{StreamBuffer=***}{mach_timebase_info=II}} @ 16 (size 8)
  ivar _flags : Q @ 24 (size 8)
  ivar _segment : {_NSRange="location"Q"length"Q} @ 32 (size 16)
  property flags : TQ,R,N,V_flags
  property segment : T{_NSRange=QQ},R,N,V_segment
  instance methods (8):
    - pushDebugGroup:  : v24@0:8@16  imp=0x7ff802746ff9
    - segment  : {_NSRange=QQ}16@0:8  imp=0x7ff8027470df
    - endEncoding  : v16@0:8  imp=0x7ff8027470b4
    - flags  : Q16@0:8  imp=0x7ff8027470d5
    - init:flags:  : @32@0:8^{BinaryBuffer=^^?{StreamBuffer=***}{mach_timebase_info=II}}16Q24  imp=0x7ff802746da0
    - insertDebugSignpost:  : v24@0:8@16  imp=0x7ff802746dfe
    - popDebugGroup  : v16@0:8  imp=0x7ff80274701f
    - setLabel:  : v24@0:8@16  imp=0x7ff80274708e

## MTLCountersTraceComputeCommandEncoder : MTLCountersTraceCommandEncoder

- address: 0x7ff843af41a8  ro: 0x7ff840394258
- instance size: 48  ivar start: 48  flags: 0x10
  instance methods (31):
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ff80274a6b0
    - dispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ff8027491dc
    - dispatchThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerThreadgroup:  : v56@0:8@16Q24{?=QQQ}32  imp=0x7ff802749312
    - dispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ff802749441
    - dispatchThreadsWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ff802749461
    - init:  : @24@0:8^{BinaryBuffer=^^?{StreamBuffer=***}{mach_timebase_info=II}}16  imp=0x7ff8027491a8
    - memoryBarrierWithResources:count:  : v32@0:8r^@16Q24  imp=0x7ff80274ac16
    - memoryBarrierWithScope:  : v24@0:8Q16  imp=0x7ff80274ab77
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802749545
    - setBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802749645
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff802749729
    - setBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff802749ac3
    - setComputePipelineState:  : v24@0:8@16  imp=0x7ff802749aff
    - setIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80274acc5
    - setIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80274acf9
    - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff802749b9e
    - setSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ff802749bd3
    - setSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ff802749f71
    - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802749cfd
    - setStageInRegion:  : v64@0:8{?={?=QQQ}{?=QQQ}}16  imp=0x7ff80274a396
    - setStageInRegionWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ff80274a4cd
    - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff80274a2f1
    - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80274a325
    - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80274a365
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80274ac51
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80274ac85
    - updateFence:  : v24@0:8@16  imp=0x7ff80274a4d3
    - useHeap:  : v24@0:8@16  imp=0x7ff80274a611
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ff80274a8db
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ff80274a90f
    - waitForFence:  : v24@0:8@16  imp=0x7ff80274a572

## MTLCountersTraceRenderCommandEncoder : MTLCountersTraceCommandEncoder

- address: 0x7ff843af41f8  ro: 0x7ff8403942e8
- instance size: 48  ivar start: 48  flags: 0x10
  instance methods (82):
    - setScissorRect:  : v48@0:8{?=QQQQ}16  imp=0x7ff80274c560
    - setTileSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80274e2a1
    - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80274c885
    - useHeap:stages:  : v32@0:8@16Q24  imp=0x7ff80274d6d9
    - setVisibilityResultMode:offset:  : v32@0:8Q16Q24  imp=0x7ff80274cc1c
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ff80274d70d
    - dispatchThreadsPerTile:  : v40@0:8{?=QQQ}16  imp=0x7ff80274e69d
    - drawIndexedPatches:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v72@0:8Q16@24Q32@40Q48@56Q64  imp=0x7ff80274bc2a
    - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:  : v88@0:8Q16Q24Q32@40Q48@56Q64Q72Q80  imp=0x7ff80274b91a
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:  : v56@0:8Q16Q24Q32@40Q48  imp=0x7ff80274b1d1
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:  : v64@0:8Q16Q24Q32@40Q48Q56  imp=0x7ff80274b314
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56Q64Q72  imp=0x7ff80274b47b
    - drawIndexedPrimitives:indexType:indexBuffer:indexBufferOffset:indirectBuffer:indirectBufferOffset:  : v64@0:8Q16Q24@32Q40@48Q56  imp=0x7ff80274b629
    - drawPatches:patchIndexBuffer:patchIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v56@0:8Q16@24Q32@40Q48  imp=0x7ff80274bae5
    - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:  : v72@0:8Q16Q24Q32@40Q48Q56Q64  imp=0x7ff80274b793
    - drawPrimitives:indirectBuffer:indirectBufferOffset:  : v40@0:8Q16@24Q32  imp=0x7ff80274b0d1
    - drawPrimitives:vertexStart:vertexCount:  : v40@0:8Q16Q24Q32  imp=0x7ff80274ad6d
    - drawPrimitives:vertexStart:vertexCount:instanceCount:  : v48@0:8Q16Q24Q32Q40  imp=0x7ff80274ae6c
    - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ff80274af90
    - init:  : @24@0:8^{BinaryBuffer=^^?{StreamBuffer=***}{mach_timebase_info=II}}16  imp=0x7ff80274ad39
    - memoryBarrierWithResources:count:afterStages:beforeStages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ff80274e0c9
    - memoryBarrierWithScope:afterStages:beforeStages:  : v40@0:8Q16Q24Q32  imp=0x7ff80274e08e
    - setBlendColorRed:green:blue:alpha:  : v32@0:8f16f20f24f28  imp=0x7ff80274bdb2
    - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80274d463
    - setCullMode:  : v24@0:8Q16  imp=0x7ff80274bedf
    - setDepthBias:slopeScale:clamp:  : v28@0:8f16f20f24  imp=0x7ff80274bf7e
    - setDepthClipMode:  : v24@0:8Q16  imp=0x7ff80274c087
    - setDepthStencilState:  : v24@0:8@16  imp=0x7ff80274c126
    - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ff80274d497
    - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80274c1c5
    - setFragmentBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80274c200
    - setFragmentBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff80274c231
    - setFragmentBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff80274c27b
    - setFragmentSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff80274c2b6
    - setFragmentSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ff80274c2e7
    - setFragmentSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ff80274c36a
    - setFragmentSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80274c32e
    - setFragmentTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff80274c3b5
    - setFragmentTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80274c3e6
    - setFrontFacingWinding:  : v24@0:8Q16  imp=0x7ff80274c422
    - setRenderPipelineState:  : v24@0:8@16  imp=0x7ff80274c4c1
    - setScissorRects:count:  : v32@0:8r^{?=QQQQ}16Q24  imp=0x7ff80274d0f6
    - setStencilFrontReferenceValue:backReferenceValue:  : v24@0:8I16I20  imp=0x7ff80274c665
    - setStencilReferenceValue:  : v20@0:8I16  imp=0x7ff80274c748
    - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ff80274d536
    - setTessellationFactorBuffer:offset:instanceStride:  : v40@0:8@16Q24Q32  imp=0x7ff80274cc51
    - setTessellationFactorScale:  : v20@0:8f16  imp=0x7ff80274cc8c
    - setThreadgroupMemoryLength:offset:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ff80274e72e
    - setTileBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80274e14d
    - setTileBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80274e188
    - setTileBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff80274e1b9
    - setTileBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff80274e119
    - setTileSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff80274e270
    - setTileSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ff80274e2dd
    - setTileSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ff80274e324
    - setTileTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff80274e203
    - setTileTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80274e234
    - setTriangleFillMode:  : v24@0:8Q16  imp=0x7ff80274c7e6
    - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff80274dada
    - setVertexBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80274c8c0
    - setVertexBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ff80274dbff
    - setVertexBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ff80274dc3a
    - setVertexBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff80274c8f1
    - setVertexBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff80274c93b
    - setVertexBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ff80274dfb1
    - setVertexSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff80274c976
    - setVertexSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ff80274c9a7
    - setVertexSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ff80274ca2a
    - setVertexSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80274c9ee
    - setVertexTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff80274ca75
    - setVertexTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80274caa6
    - setViewport:  : v64@0:8{?=dddddd}16  imp=0x7ff80274cae2
    - setViewports:count:  : v32@0:8r^{?=dddddd}16Q24  imp=0x7ff80274cd2c
    - textureBarrier  : v16@0:8  imp=0x7ff80274dffd
    - updateFence:afterStages:  : v32@0:8@16Q24  imp=0x7ff80274d5d5
    - useHeap:  : v24@0:8@16  imp=0x7ff80274d63a
    - useHeaps:count:stages:  : v40@0:8r^@16Q24Q32  imp=0x7ff80274d745
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ff80274d789
    - useResource:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ff80274d7ba
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ff80274d7f7
    - useResources:count:usage:stages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ff80274d839
    - waitForFence:beforeStages:  : v32@0:8@16Q24  imp=0x7ff80274d609

## MTLCountersTraceResourceStateCommandEncoder : MTLCountersTraceCommandEncoder

- address: 0x7ff843af4248  ro: 0x7ff840394378
- instance size: 48  ivar start: 48  flags: 0x10
  instance methods (8):
    - updateTextureMappings:mode:regions:mipLevels:slices:numRegions:  : v64@0:8@16Q24r^{?={?=QQQ}{?=QQQ}}32r^Q40r^Q48Q56  imp=0x7ff80274e768
    - copyMappingStateFromTexture:mipLevel:slice:toBuffer:offset:numTiles:  : v64@0:8@16Q24Q32@40Q48Q56  imp=0x7ff80274ea27
    - init:  : @24@0:8^{BinaryBuffer=^^?{StreamBuffer=***}{mach_timebase_info=II}}16  imp=0x7ff80274e734
    - moveTextureMappingsFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v136@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112  imp=0x7ff80274eaf8
    - updateFence:  : v24@0:8@16  imp=0x7ff80274eb6c
    - updateTextureMapping:mode:indirectBuffer:indirectBufferOffset:  : v48@0:8@16Q24@32Q40  imp=0x7ff80274e98e
    - updateTextureMapping:mode:region:mipLevel:slice:  : v96@0:8@16Q24{?={?=QQQ}{?=QQQ}}32Q80Q88  imp=0x7ff80274e827
    - waitForFence:  : v24@0:8@16  imp=0x7ff80274ebe9

## MTLDebugAccelerationStructure : MTLToolsAccelerationStructure

- address: 0x7ff843af5be8  ro: 0x7ff8403b4890
- instance size: 80  ivar start: 64  flags: 0x0
  ivar _purgeableStateToken : {atomic<int>="__a_"{__cxx_atomic_impl<int, std::__cxx_atomic_base_impl<int>>="__a_value"Ai}} @ 64 (size 4)
  ivar _purgeableStateHasBeenSet : B @ 68 (size 1)
  ivar _debugBuffer : @"MTLDebugBuffer" @ 72 (size 8)
  instance methods (10):
    - dealloc  : v16@0:8  imp=0x7ff8027f9345
    - description  : @16@0:8  imp=0x7ff8027f94a4
    - initWithBaseObject:parent:heap:  : @40@0:8@16@24@32  imp=0x7ff8027f9276
    - purgeableStateValidForRendering  : c16@0:8  imp=0x7ff8027f9444
    - buffer  : @16@0:8  imp=0x7ff8027f919b
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff8027f9475
    - initWithBaseObject:parent:  : @32@0:8@16@24  imp=0x7ff8027f91ac
    - lockPurgeableState  : v16@0:8  imp=0x7ff8027f9422
    - setPurgeableState:  : Q24@0:8Q16  imp=0x7ff8027f9387
    - unlockPurgeableState  : v16@0:8  imp=0x7ff8027f9433

## MTLDebugAccelerationStructureCommandEncoder : MTLToolsAccelerationStructureCommandEncoder

- address: 0x7ff843af4bf8  ro: 0x7ff84039f640
- instance size: 51  ivar start: 48  flags: 0x0
  ivar canDealloc : c @ 48 (size 1)
  ivar canEndEncoding : c @ 49 (size 1)
  ivar hasEndedEncoding : c @ 50 (size 1)
  instance methods (30):
    - serializeAccelerationStructure:toBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff802797eb6
    - buildAccelerationStructure:descriptor:scratchBuffer:scratchBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff8027966d0
    - checkEncoderState  : c16@0:8  imp=0x7ff802792e17
    - copyAccelerationStructure:toAccelerationStructure:  : v32@0:8@16@24  imp=0x7ff802796e2e
    - copyAndCompactAccelerationStructure:toAccelerationStructure:  : v32@0:8@16@24  imp=0x7ff802797170
    - deserializeAccelerationStructure:fromBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff802797f7d
    - deserializeAccelerationStructure:primitiveAccelerationStructures:fromBuffer:serializedBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff802798044
    - deserializeInstanceAccelerationStructure:primitiveAccelerationStructures:fromBuffer:serializedBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff80279793c
    - deserializeInstanceAccelerationStructure:primitiveAccelerationStructures:fromBuffer:serializedBufferOffset:withDescriptor:  : v56@0:8@16@24@32Q40@48  imp=0x7ff802797c88
    - deserializePrimitiveAccelerationStructure:fromBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80279781a
    - deserializePrimitiveAccelerationStructure:fromBuffer:serializedBufferOffset:withDescriptor:  : v48@0:8@16@24Q32@40  imp=0x7ff802797b50
    - initWithAccelerationStructureCommandEncoder:parent:  : @32@0:8@16@24  imp=0x7ff802792de8
    - refitAccelerationStructure:descriptor:destination:scratchBuffer:scratchBufferOffset:  : v56@0:8@16@24@32@40Q48  imp=0x7ff802796ce1
    - refitAccelerationStructure:descriptor:destination:scratchBuffer:scratchBufferOffset:options:  : v64@0:8@16@24@32@40Q48Q56  imp=0x7ff802796d8e
    - serializeInstanceAccelerationStructure:primitiveAccelerationStructures:toBuffer:serializedBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff802797609
    - serializePrimitiveAccelerationStructure:toBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff8027974e7
    - validateRefit:descriptor:destination:scratchBuffer:scratchBufferOffset:options:  : v64@0:8@16@24@32@40Q48Q56  imp=0x7ff8027968b1
    - writeAccelerationStructureSerializationData:toBuffer:offset:  : v40@0:8@16@24Q32  imp=0x7ff802798936
    - writeAccelerationStructureTraversalDepth:toBuffer:offset:  : v40@0:8@16@24Q32  imp=0x7ff802798a70
    - writeCompactedAccelerationStructureSize:toBuffer:offset:  : v40@0:8@16@24Q32  imp=0x7ff802796eea
    - writeCompactedAccelerationStructureSize:toBuffer:offset:sizeDataType:  : v48@0:8@16@24Q32Q40  imp=0x7ff802797004
    - writeDeserializedAccelerationStructureSize:serializedOffset:toBuffer:sizeBufferOffset:  : v48@0:8@16Q24@32Q40  imp=0x7ff802797310
    - writeDeserializedPrimitiveAccelerationStructureSizes:serializedOffset:toBuffer:sizesBufferOffset:  : v48@0:8@16Q24@32Q40  imp=0x7ff802797408
    - writeGenericBVHStructureOfAccelerationStructure:headerBuffer:headerBufferOffset:innerNodeBuffer:innerNodeBufferOffset:leafNodeBuffer:leafNodeBufferOffset:primitiveBuffer:primitiveBufferOffset:geometryBuffer:geometryOffset:instanceTransformBuffer:instanceTransformOffset:controlPointBuffer:controlPointBufferOffset:  : v136@0:8@16@24Q32@40Q48@56Q64@72Q80@88Q96@104Q112@120Q128  imp=0x7ff802798746
    - writeGenericBVHStructureOfAccelerationStructure:into:  : c32@0:8@16@24  imp=0x7ff802798427
    - writeGenericBVHStructureSizesOfAccelerationStructure:into:  : c32@0:8@16@24  imp=0x7ff802798393
    - writeGenericBVHStructureSizesOfAccelerationStructure:toBuffer:sizesBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80279867f
    - writeGeometryOfAccelerationStructure:toBuffer:geometryBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff8027982cc
    - writeGeometrySizeOfAccelerationStructure:toBuffer:sizeBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff802798205
    - writeSerializedAccelerationStructureSize:toBuffer:sizeBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80279722c

## MTLDebugArgumentEncoder : MTLToolsArgumentEncoder

- address: 0x7ff843af23a8  ro: 0x7ff8403a7a00
- instance size: 64  ivar start: 40  flags: 0x0
  ivar _currentBuffer : @"<MTLBuffer>" @ 40 (size 8)
  ivar _currentOffset : Q @ 48 (size 8)
  ivar _reflectionParser : ^v @ 56 (size 8)
  instance methods (28):
    - dealloc  : v16@0:8  imp=0x7ff8027a2e7e
    - setRenderPipelineState:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027a3cf8
    - constantDataAtIndex:  : ^v24@0:8Q16  imp=0x7ff8027a3c1a
    - initWithBaseObject:structType:parent:  : @40@0:8@16@24@32  imp=0x7ff8027a2df5
    - newArgumentEncoderForBufferAtIndex:  : @24@0:8Q16  imp=0x7ff8027a4604
    - setAccelerationStructure:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027a473d
    - setArgumentBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff8027a319e
    - setArgumentBuffer:startOffset:arrayElement:  : v40@0:8@16Q24Q32  imp=0x7ff8027a31b7
    - setArgumentBuffer:startOffset:elementIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8027a2efe
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8027a31c9
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff8027a33c4
    - setComputePipelineState:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027a4036
    - setComputePipelineStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027a41af
    - setIndirectCommandBuffer:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027a4374
    - setIndirectCommandBuffers:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027a4479
    - setIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8027a4a59
    - setIntersectionFunctionTable:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027a4f93
    - setIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027a4b6b
    - setIntersectionFunctionTables:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027a50a5
    - setRenderPipelineStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027a3e71
    - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027a38ef
    - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027a3a3e
    - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027a3668
    - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027a376d
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8027a47bc
    - setVisibleFunctionTable:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027a4cf6
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027a48ce
    - setVisibleFunctionTables:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027a4e08

## MTLDebugBinaryArchive : MTLToolsBinaryArchive

- address: 0x7ff843af4a18  ro: 0x7ff84039c9f8
- instance size: 36  ivar start: 36  flags: 0x0
  instance methods (10):
    - addComputePipelineFunctionsWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff802780c58
    - addComputePipelineFunctionsWithDescriptor:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff802780b67
    - addMeshRenderPipelineFunctionsWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff802780e22
    - addMeshRenderPipelineFunctionsWithDescriptor:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff802780d54
    - addRenderPipelineFunctionsWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff802780d3d
    - addRenderPipelineFunctionsWithDescriptor:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff802780c6f
    - addTileRenderPipelineFunctionsWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff802780f31
    - addTileRenderPipelineFunctionsWithDescriptor:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff802780e39
    - serializeToURL:error:  : c32@0:8@16^@24  imp=0x7ff802780f48
    - serializeToURL:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff802780fb7

## MTLDebugBlitCommandEncoder : MTLToolsBlitCommandEncoder

- address: 0x7ff843af23d0  ro: 0x7ff84039a690
- instance size: 112  ivar start: 52  flags: 0x4
  ivar canDealloc : c @ 52 (size 1)
  ivar canEndEncoding : c @ 53 (size 1)
  ivar hasEndEncoding : c @ 54 (size 1)
  ivar updatedFences : {deque<id, std::allocator<id>>="__map_"{__split_buffer<id *, std::allocator<id *>>="__first_"^^@"__begin_"^^@"__end_"^^@"__end_cap_"{__compressed_pair<id **, std::allocator<id *>>="__value_"^^@}}"__start_"Q"__size_"{__compressed_pair<unsigned long, std::allocator<id>>="__value_"Q}} @ 56 (size 48)
  ivar _commandBuffer : @"MTLDebugCommandBuffer" @ 104 (size 8)
  instance methods (46):
    - dealloc  : v16@0:8  imp=0x7ff802764f05
    - .cxx_destruct  : v16@0:8  imp=0x7ff80276f0cc
    - .cxx_construct  : @16@0:8  imp=0x7ff80276f0dd
    - synchronizeTexture:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ff80276a95f
    - _setDefaults  : v16@0:8  imp=0x7ff802764d78
    - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v120@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96  imp=0x7ff8027683a7
    - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:options:  : v128@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96Q120  imp=0x7ff80276855d
    - copyFromBuffer:sourceOffset:toBuffer:destinationOffset:size:  : v56@0:8@16Q24@32Q40Q48  imp=0x7ff80276a240
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:  : v120@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112  imp=0x7ff802769586
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:options:  : v128@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112Q120  imp=0x7ff802769757
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v136@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112  imp=0x7ff802766f48
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:options:  : v144@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112Q136  imp=0x7ff8027670df
    - copyFromTexture:sourceSlice:sourceLevel:toTexture:destinationSlice:destinationLevel:sliceCount:levelCount:  : v80@0:8@16Q24Q32@40Q48Q56Q64Q72  imp=0x7ff80276dc54
    - copyFromTexture:toTexture:  : v32@0:8@16@24  imp=0x7ff80276e2c0
    - copyIndirectCommandBuffer:sourceRange:destination:destinationIndex:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ff80276c6ca
    - endEncoding  : v16@0:8  imp=0x7ff80276a8f5
    - fillBuffer:range:pattern4:  : v44@0:8@16{_NSRange=QQ}24I40  imp=0x7ff802769f84
    - fillBuffer:range:value:  : v44@0:8@16{_NSRange=QQ}24C40  imp=0x7ff802769d14
    - fillTexture:level:slice:region:bytes:length:  : v104@0:8@16Q24Q32{?={?=QQQ}{?=QQQ}}40r^v88Q96  imp=0x7ff80276ce7c
    - fillTexture:level:slice:region:color:  : v120@0:8@16Q24Q32{?={?=QQQ}{?=QQQ}}40{?=dddd}88  imp=0x7ff80276d899
    - fillTexture:level:slice:region:color:pixelFormat:  : v128@0:8@16Q24Q32{?={?=QQQ}{?=QQQ}}40{?=dddd}88Q120  imp=0x7ff80276da3b
    - generateMipmapsForTexture:  : v24@0:8@16  imp=0x7ff802769a63
    - getTextureAccessCounters:region:mipLevel:slice:resetCounters:countersBuffer:countersBufferOffset:  : v108@0:8@16{?={?=QQQ}{?=QQQ}}24Q72Q80c88@92Q100  imp=0x7ff80276aea0
    - initWithBlitCommandEncoder:commandBuffer:descriptor:  : @40@0:8@16@24@32  imp=0x7ff802764e13
    - internalValidateCopyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:options:  : v144@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112Q136  imp=0x7ff80276545c
    - invalidateCompressedTexture:  : v24@0:8@16  imp=0x7ff80276ed8d
    - invalidateCompressedTexture:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ff80276eeb6
    - optimizeContentsForCPUAccess:  : v24@0:8@16  imp=0x7ff80276ba71
    - optimizeContentsForCPUAccess:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ff80276bc2e
    - optimizeContentsForGPUAccess:  : v24@0:8@16  imp=0x7ff80276b628
    - optimizeContentsForGPUAccess:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ff80276b7e5
    - optimizeIndirectCommandBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff80276cc1b
    - pageoffResource:  : v24@0:8@16  imp=0x7ff802765013
    - pageoffTexture:slice:mipmapLevel:  : v40@0:8@16Q24Q32  imp=0x7ff8027651d0
    - resetCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff80276beba
    - resetTextureAccessCounters:region:mipLevel:slice:  : v88@0:8@16{?={?=QQQ}{?=QQQ}}24Q72Q80  imp=0x7ff80276b153
    - resolveCounters:inRange:destinationBuffer:destinationOffset:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ff80276eaab
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ff80276e887
    - synchronizeResource:  : v24@0:8@16  imp=0x7ff80276ac58
    - updateFence:  : v24@0:8@16  imp=0x7ff80276a6f7
    - validateCopyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:options:  : v128@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96Q120  imp=0x7ff80276766f
    - validateCopyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:options:  : v128@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112Q120  imp=0x7ff80276884c
    - validateCopyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:options:move:  : v148@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112Q136c144  imp=0x7ff802766b55
    - validateCopyFromTexture:sourceSlice:sourceLevel:sourceSize:toTexture:destinationSlice:destinationLevel:options:sliceCount:levelCount:  : v112@0:8@16Q24Q32{?=QQQ}40@64Q72Q80Q88Q96Q104  imp=0x7ff802766dc9
    - validateTextureAccess:region:mipLevel:slice:  : v88@0:8@16{?={?=QQQ}{?=QQQ}}24Q72Q80  imp=0x7ff80276b219
    - waitForFence:  : v24@0:8@16  imp=0x7ff80276a7fb

## MTLDebugBuffer : MTLToolsBuffer

- address: 0x7ff843af23f8  ro: 0x7ff84039ab18
- instance size: 112  ivar start: 64  flags: 0x0
  ivar _common : @"MTLDebugResource" @ 64 (size 8)
  ivar _length : Q @ 72 (size 8)
  ivar _debugDevice : @"MTLDebugDevice" @ 80 (size 8)
  ivar _debugMarkers : @"NSMutableArray" @ 88 (size 8)
  ivar _purgeableStateToken : {atomic<int>="__a_"{__cxx_atomic_impl<int, std::__cxx_atomic_base_impl<int>>="__a_value"Ai}} @ 96 (size 4)
  ivar _purgeableStateHasBeenSet : B @ 100 (size 1)
  ivar _isContentExposedToCPU : c @ 101 (size 1)
  ivar _pointer : r^v @ 104 (size 8)
  property common : T@"MTLDebugResource",R,N,V_common
  property pointer : Tr^v,R,N,V_pointer
  property isContentExposedToCPU : Tc,N,V_isContentExposedToCPU
  instance methods (35):
    - dealloc  : v16@0:8  imp=0x7ff8027709da
    - description  : @16@0:8  imp=0x7ff802770bf5
    - length  : Q16@0:8  imp=0x7ff80277076a
    - didModifyRange:  : v32@0:8{_NSRange=QQ}16  imp=0x7ff802771da4
    - pointer  : r^v16@0:8  imp=0x7ff8027722e7
    - purgeableStateValidForRendering  : c16@0:8  imp=0x7ff802772048
    - addDebugMarker:range:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff802771f1b
    - common  : @16@0:8  imp=0x7ff8027722d6
    - contents  : ^v16@0:8  imp=0x7ff802771e92
    - copyDebugMarkers  : @16@0:8  imp=0x7ff802771ed8
    - detachBacking  : c16@0:8  imp=0x7ff802772079
    - doesAliasAllResources:count:  : c32@0:8r^@16Q24  imp=0x7ff802770bbb
    - doesAliasAnyResources:count:  : c32@0:8r^@16Q24  imp=0x7ff802770bd8
    - doesAliasResource:  : c24@0:8@16  imp=0x7ff802770a5d
    - gpuAddress  : Q16@0:8  imp=0x7ff802770ad8
    - initWithBuffer:device:bytes:options:  : @48@0:8@16@24r^v32Q40  imp=0x7ff8027708fa
    - initWithBuffer:device:options:  : @40@0:8@16@24Q32  imp=0x7ff80277077b
    - initWithBuffer:heap:device:options:  : @48@0:8@16@24@32Q40  imp=0x7ff802770839
    - isContentExposedToCPU  : c16@0:8  imp=0x7ff8027722f8
    - lockPurgeableState  : v16@0:8  imp=0x7ff802772026
    - makeAliasable  : v16@0:8  imp=0x7ff802770a7a
    - newLinearTextureWithDescriptor:offset:bytesPerRow:bytesPerImage:  : @48@0:8@16Q24Q32Q40  imp=0x7ff802771778
    - newTextureWithDescriptor:offset:bytesPerRow:  : @40@0:8@16Q24Q32  imp=0x7ff802770c09
    - newTiledTextureWithDescriptor:offset:bytesPerRow:  : @40@0:8@16Q24Q32  imp=0x7ff8027715db
    - parentGPUAddress  : Q16@0:8  imp=0x7ff802770b03
    - parentGPUSize  : Q16@0:8  imp=0x7ff802770b5f
    - removeAllDebugMarkers  : v16@0:8  imp=0x7ff802771fdd
    - replaceBackingWithBytesNoCopy:length:deallocator:  : c40@0:8^v16Q24@?32  imp=0x7ff8027720d8
    - replaceBackingWithRanges:readOnly:  : c28@0:8@16c24  imp=0x7ff8027721d2
    - resourceIndex  : Q16@0:8  imp=0x7ff802770a32
    - setIsContentExposedToCPU:  : v20@0:8c16  imp=0x7ff802772309
    - setParentGPUAddress:  : v24@0:8Q16  imp=0x7ff802770b2e
    - setParentGPUSize:  : v24@0:8Q16  imp=0x7ff802770b8a
    - setPurgeableState:  : Q24@0:8Q16  imp=0x7ff802771d09
    - unlockPurgeableState  : v16@0:8  imp=0x7ff802772037

## MTLDebugBufferMarker : NSObject

- address: 0x7ff843af2420  ro: 0x7ff84039a8a8
- instance size: 32  ivar start: 8  flags: 0x0
  ivar _label : @"NSString" @ 8 (size 8)
  ivar _range : {_NSRange="location"Q"length"Q} @ 16 (size 16)
  property label : T@"NSString",C,N,V_label
  property range : T{_NSRange=QQ},N,V_range
  instance methods (5):
    - dealloc  : v16@0:8  imp=0x7ff8027706fa
    - label  : @16@0:8  imp=0x7ff802770735
    - range  : {_NSRange=QQ}16@0:8  imp=0x7ff80277074e
    - setLabel:  : v24@0:8@16  imp=0x7ff80277073f
    - setRange:  : v32@0:8{_NSRange=QQ}16  imp=0x7ff80277075c

## MTLDebugCommandBuffer : MTLToolsCommandBuffer

- address: 0x7ff843af2448  ro: 0x7ff84039c0a8
- instance size: 1248  ivar start: 144  flags: 0x4
  ivar _currentEncoder : @"_MTLCommandEncoder" @ 144 (size 8)
  ivar _attachmentSet : {unordered_multiset<AttachmentDescriptorSimple, AttachmentDescriptorSimple::hash_t, AttachmentDescriptorSimple::equal_t, std::allocator<AttachmentDescriptorSimple>>="__table_"{__hash_table<AttachmentDescriptorSimple, AttachmentDescriptorSimple::hash_t, AttachmentDescriptorSimple::equal_t, std::allocator<AttachmentDescriptorSimple>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<AttachmentDescriptorSimple, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<AttachmentDescriptorSimple, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<AttachmentDescriptorSimple, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<AttachmentDescriptorSimple, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<AttachmentDescriptorSimple, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<AttachmentDescriptorSimple, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<AttachmentDescriptorSimple, void *> *>, std::allocator<std::__hash_node<AttachmentDescriptorSimple, void *>>>="__value_"{__hash_node_base<std::__hash_node<AttachmentDescriptorSimple, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, AttachmentDescriptorSimple::hash_t>="__value_"Q}"__p3_"{__compressed_pair<float, AttachmentDescriptorSimple::equal_t>="__value_"f}}} @ 152 (size 40)
  ivar _prevAttachments : {array<AttachmentDescriptorSimple, 8UL>="__elems_"[8{AttachmentDescriptorSimple="texture"^v"level"Q"sliceRange"{_NSRange="location"Q"length"Q}"depthPlaneRange"{_NSRange="location"Q"length"Q}"storeAction"Q}]} @ 192 (size 448)
  ivar _currAttachments : {array<AttachmentDescriptorSimple, 8UL>="__elems_"[8{AttachmentDescriptorSimple="texture"^v"level"Q"sliceRange"{_NSRange="location"Q"length"Q}"depthPlaneRange"{_NSRange="location"Q"length"Q}"storeAction"Q}]} @ 640 (size 448)
  ivar _purgeableObjectsLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 1088 (size 4)
  ivar _referencedPurgeableObjects : {unordered_set<id<MTLDebugResourcePurgeable>, std::hash<id<MTLDebugResourcePurgeable>>, std::equal_to<id<MTLDebugResourcePurgeable>>, std::allocator<id<MTLDebugResourcePurgeable>>>="__table_"{__hash_table<id<MTLDebugResourcePurgeable>, std::hash<id<MTLDebugResourcePurgeable>>, std::equal_to<id<MTLDebugResourcePurgeable>>, std::allocator<id<MTLDebugResourcePurgeable>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<id<MTLDebugResourcePurgeable>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<id<MTLDebugResourcePurgeable>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<id<MTLDebugResourcePurgeable>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<id<MTLDebugResourcePurgeable>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<id<MTLDebugResourcePurgeable>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<id<MTLDebugResourcePurgeable>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<id<MTLDebugResourcePurgeable>, void *> *>, std::allocator<std::__hash_node<id<MTLDebugResourcePurgeable>, void *>>>="__value_"{__hash_node_base<std::__hash_node<id<MTLDebugResourcePurgeable>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::hash<id<MTLDebugResourcePurgeable>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::equal_to<id<MTLDebugResourcePurgeable>>>="__value_"f}}} @ 1096 (size 40)
  ivar _retainedObjectsLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 1136 (size 4)
  ivar _externallyRetainedObjects : {unordered_set<MTLToolsObject *, std::hash<MTLToolsObject *>, std::equal_to<MTLToolsObject *>, std::allocator<MTLToolsObject *>>="__table_"{__hash_table<MTLToolsObject *, std::hash<MTLToolsObject *>, std::equal_to<MTLToolsObject *>, std::allocator<MTLToolsObject *>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<MTLToolsObject *, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<MTLToolsObject *, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<MTLToolsObject *, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<MTLToolsObject *, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<MTLToolsObject *, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<MTLToolsObject *, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<MTLToolsObject *, void *> *>, std::allocator<std::__hash_node<MTLToolsObject *, void *>>>="__value_"{__hash_node_base<std::__hash_node<MTLToolsObject *, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::hash<MTLToolsObject *>>="__value_"Q}"__p3_"{__compressed_pair<float, std::equal_to<MTLToolsObject *>>="__value_"f}}} @ 1144 (size 40)
  ivar _internallyRetainedObjects : {unordered_set<MTLToolsObject *, std::hash<MTLToolsObject *>, std::equal_to<MTLToolsObject *>, std::allocator<MTLToolsObject *>>="__table_"{__hash_table<MTLToolsObject *, std::hash<MTLToolsObject *>, std::equal_to<MTLToolsObject *>, std::allocator<MTLToolsObject *>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<MTLToolsObject *, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<MTLToolsObject *, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<MTLToolsObject *, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<MTLToolsObject *, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<MTLToolsObject *, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<MTLToolsObject *, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<MTLToolsObject *, void *> *>, std::allocator<std::__hash_node<MTLToolsObject *, void *>>>="__value_"{__hash_node_base<std::__hash_node<MTLToolsObject *, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::hash<MTLToolsObject *>>="__value_"Q}"__p3_"{__compressed_pair<float, std::equal_to<MTLToolsObject *>>="__value_"f}}} @ 1184 (size 40)
  ivar _referencedDeadObject : @"MTLToolsObject" @ 1224 (size 8)
  ivar _renderTargetAttachmentLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 1232 (size 4)
  ivar _didAddRenderTargetAttachments : c @ 1236 (size 1)
  ivar _renderTargetAttachments : @"NSMutableSet" @ 1240 (size 8)
  instance methods (54):
    - dealloc  : v16@0:8  imp=0x7ff802776198
    - .cxx_destruct  : v16@0:8  imp=0x7ff80277cd0a
    - .cxx_construct  : @16@0:8  imp=0x7ff80277cd55
    - _removeUsedRenderTargetsExcept:  : v24@0:8@16  imp=0x7ff80277b51c
    - addSynchronizationNotification:  : v24@0:8@?16  imp=0x7ff80277c133
    - useInternalResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff80277cc9e
    - doCorruptCBSPI:  : v20@0:8i16  imp=0x7ff80277c00d
    - accelerationStructureCommandEncoder  : @16@0:8  imp=0x7ff80277c218
    - accelerationStructureCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff80277c38f
    - addActiveRenderTargets:  : v24@0:8@16  imp=0x7ff80277caaa
    - addCompletedHandler:  : v24@0:8@?16  imp=0x7ff80277737f
    - addObject:retained:purgeable:  : v32@0:8@16c24c28  imp=0x7ff80277ae41
    - addPurgeableObject:  : v24@0:8@16  imp=0x7ff80277ad3f
    - addReferencedObject:internallyRetained:  : v28@0:8@16c24  imp=0x7ff80277aece
    - addScheduledHandler:  : v24@0:8@?16  imp=0x7ff8027773c6
    - blitCommandEncoder  : @16@0:8  imp=0x7ff8027766ae
    - blitCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff802779f77
    - commitWithDeadline:  : v24@0:8Q16  imp=0x7ff80277caf9
    - computeCommandEncoder  : @16@0:8  imp=0x7ff8027799a7
    - computeCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff802779b2c
    - computeCommandEncoderWithDispatchType:  : @24@0:8Q16  imp=0x7ff80277a7f1
    - debugBufferContentsWithLength:  : ^v24@0:8^Q16  imp=0x7ff80277c1e7
    - encodeDashboardFinalizeForResourceGroup:dashboard:value:forIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff80277c88f
    - encodeDashboardFinalizeForResourceGroup:dashboard:values:indices:count:  : v56@0:8@16Q24r^Q32r^Q40Q48  imp=0x7ff80277c995
    - encodeDashboardTagForResourceGroup:  : v24@0:8@16  imp=0x7ff80277c7cc
    - encodeSignalEvent:value:  : v32@0:8@16Q24  imp=0x7ff80277653c
    - encodeWaitForEvent:value:  : v32@0:8@16Q24  imp=0x7ff8027763cc
    - encodeWaitForEvent:value:timeout:  : v36@0:8@16Q24I32  imp=0x7ff802776480
    - executeSynchronizationNotifications:  : v20@0:8i16  imp=0x7ff80277c164
    - executeSynchronizationNotifications:scope:resources:count:  : v44@0:8i16Q20r^@28Q36  imp=0x7ff80277c193
    - initWithCommandBuffer:commandQueue:descriptor:  : @40@0:8@16@24@32  imp=0x7ff802776303
    - lockPurgeableObjects  : v16@0:8  imp=0x7ff80277bf05
    - parallelRenderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff80277a97c
    - postCompletionHandlers  : v16@0:8  imp=0x7ff80277b495
    - preCommit  : v16@0:8  imp=0x7ff80277b0ea
    - preCompletionHandlers  : v16@0:8  imp=0x7ff80277b419
    - removeAllReferencedObjects:  : v20@0:8c16  imp=0x7ff80277af4f
    - renderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff80277771e
    - resourceStateCommandEncoder  : @16@0:8  imp=0x7ff802776833
    - resourceStateCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff80277a3b4
    - sampledComputeCommandEncoderWithDescriptor:programInfoBuffer:capacity:  : @40@0:8@16^(?={?=b8b24IQQ}{?=b8b24IQQ})24Q32  imp=0x7ff80277b9c9
    - sampledComputeCommandEncoderWithDispatchType:programInfoBuffer:capacity:  : @40@0:8Q16^(?={?=b8b24IQQ}{?=b8b24IQQ})24Q32  imp=0x7ff80277bd65
    - sampledComputeCommandEncoderWithProgramInfoBuffer:capacity:  : @32@0:8^(?={?=b8b24IQQ}{?=b8b24IQQ})16Q24  imp=0x7ff80277bbcd
    - sampledRenderCommandEncoderWithDescriptor:programInfoBuffer:capacity:  : @40@0:8@16^(?={?=b8b24IQQ}{?=b8b24IQQ})24Q32  imp=0x7ff80277b7ab
    - testObjectReferenced:wasInternallyRetained:  : c32@0:8@16*24  imp=0x7ff80277aff6
    - unlockPurgeableObjects  : v16@0:8  imp=0x7ff80277bfac
    - unwrapMTLRenderPassDescriptor:  : @24@0:8@16  imp=0x7ff80277740d
    - useInternalResidencySet:  : v24@0:8@16  imp=0x7ff80277cc57
    - useResidencySet:  : v24@0:8@16  imp=0x7ff80277cba4
    - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff80277cbeb
    - validateStoreLoadTransition:atIndex:renderTargetArrayLength:  : v40@0:8@16Q24Q32  imp=0x7ff80277ab8d
    - videoCommandEncoder  : @16@0:8  imp=0x7ff80277c03c
    - waitUntilCompleted  : v16@0:8  imp=0x7ff80277664f
    - waitUntilScheduled  : v16@0:8  imp=0x7ff8027765f0

## MTLDebugCommandQueue : MTLToolsCommandQueue

- address: 0x7ff843af2470  ro: 0x7ff84039d030
- instance size: 92  ivar start: 88  flags: 0x0
  ivar _deadlineAwareState : i @ 88 (size 4)
  instance methods (13):
    - addInternalResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff8027862b4
    - addInternalResidencySet:  : v24@0:8@16  imp=0x7ff80278626d
    - addResidencySet:  : v24@0:8@16  imp=0x7ff802786107
    - addResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff80278614e
    - commandBuffer  : @16@0:8  imp=0x7ff802785e6b
    - commandBufferWithDescriptor:  : @24@0:8@16  imp=0x7ff802785f95
    - commandBufferWithUnretainedReferences  : @16@0:8  imp=0x7ff802785f00
    - insertDebugCaptureBoundary  : v16@0:8  imp=0x7ff802785e2a
    - removeInternalResidencySet:  : v24@0:8@16  imp=0x7ff802786320
    - removeInternalResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff802786367
    - removeResidencySet:  : v24@0:8@16  imp=0x7ff8027861ba
    - removeResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff802786201
    - validateDeadlineAwareness:  : v24@0:8@16  imp=0x7ff802786076

## MTLDebugComputeCommandEncoder : MTLToolsComputeCommandEncoder

- address: 0x7ff843af2498  ro: 0x7ff84039e778
- instance size: 18376  ivar start: 48  flags: 0x4
  ivar _buffers : [31{MTLDebugFunctionArgument="isValid"c"hasBeenUsed"c"type"Q"object"@"baseLevel"Q"bufferLength"Q"bufferOffset"Q"bufferAttributeStride"Q"threadgroupMemoryLength"Q"threadgroupMemoryOffset"Q"hasLodClamp"c"lodMinClamp"f"lodMaxClamp"f}] @ 48 (size 2728)
  ivar _textures : [128{MTLDebugFunctionArgument="isValid"c"hasBeenUsed"c"type"Q"object"@"baseLevel"Q"bufferLength"Q"bufferOffset"Q"bufferAttributeStride"Q"threadgroupMemoryLength"Q"threadgroupMemoryOffset"Q"hasLodClamp"c"lodMinClamp"f"lodMaxClamp"f}] @ 2776 (size 11264)
  ivar _samplers : [16{MTLDebugFunctionArgument="isValid"c"hasBeenUsed"c"type"Q"object"@"baseLevel"Q"bufferLength"Q"bufferOffset"Q"bufferAttributeStride"Q"threadgroupMemoryLength"Q"threadgroupMemoryOffset"Q"hasLodClamp"c"lodMinClamp"f"lodMaxClamp"f}] @ 14040 (size 1408)
  ivar _threadgroupMemoryLengths : [31{MTLDebugFunctionArgument="isValid"c"hasBeenUsed"c"type"Q"object"@"baseLevel"Q"bufferLength"Q"bufferOffset"Q"bufferAttributeStride"Q"threadgroupMemoryLength"Q"threadgroupMemoryOffset"Q"hasLodClamp"c"lodMinClamp"f"lodMaxClamp"f}] @ 15448 (size 2728)
  ivar _imageBlockSize : {?="width"Q"height"Q"depth"Q} @ 18176 (size 24)
  ivar _commandBuffer : @"MTLDebugCommandBuffer" @ 18200 (size 8)
  ivar canDealloc : c @ 18208 (size 1)
  ivar canEndEncoding : c @ 18209 (size 1)
  ivar canSetComputePipelineState : c @ 18210 (size 1)
  ivar hasEndEncoding : c @ 18211 (size 1)
  ivar hasSetComputePipelineState : c @ 18212 (size 1)
  ivar hasSetStageInRegion : c @ 18213 (size 1)
  ivar stageInRegion : {?="origin"{?="x"Q"y"Q"z"Q}"size"{?="width"Q"height"Q"depth"Q}} @ 18216 (size 48)
  ivar hasIndirectSetStageInRegion : c @ 18264 (size 1)
  ivar allowsNullBufferBinds : c @ 18265 (size 1)
  ivar updatedFences : {deque<id, std::allocator<id>>="__map_"{__split_buffer<id *, std::allocator<id *>>="__first_"^^@"__begin_"^^@"__end_"^^@"__end_cap_"{__compressed_pair<id **, std::allocator<id *>>="__value_"^^@}}"__start_"Q"__size_"{__compressed_pair<unsigned long, std::allocator<id>>="__value_"Q}} @ 18272 (size 48)
  ivar _activeSubstream : I @ 18320 (size 4)
  ivar _numSubstreams : I @ 18324 (size 4)
  ivar _progressLabels : {set<unsigned int, std::less<unsigned int>, std::allocator<unsigned int>>="__tree_"{__tree<unsigned int, std::less<unsigned int>, std::allocator<unsigned int>>="__begin_node_"^v"__pair1_"{__compressed_pair<std::__tree_end_node<std::__tree_node_base<void *> *>, std::allocator<std::__tree_node<unsigned int, void *>>>="__value_"{__tree_end_node<std::__tree_node_base<void *> *>="__left_"^v}}"__pair3_"{__compressed_pair<unsigned long, std::less<unsigned int>>="__value_"Q}}} @ 18328 (size 24)
  ivar _encodingVirtualSubstream : c @ 18352 (size 1)
  ivar _currentVirtualSubstreamIndex : i @ 18356 (size 4)
  ivar _encodedVirtualSubstreamDispatch : c @ 18360 (size 1)
  ivar _computePipelineState : @"<MTLComputePipelineState>" @ 18368 (size 8)
  property computePipelineState : T@"<MTLComputePipelineState>",R,N,V_computePipelineState
  instance methods (68):
    - dealloc  : v16@0:8  imp=0x7ff8027866ad
    - description  : @16@0:8  imp=0x7ff802786ca7
    - .cxx_destruct  : v16@0:8  imp=0x7ff80278e011
    - .cxx_construct  : @16@0:8  imp=0x7ff80278e043
    - signalProgress:  : v20@0:8I16  imp=0x7ff80278db40
    - _validateThreadsPerThreadgroup:  : v40@0:8{?=QQQ}16  imp=0x7ff802788fdd
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ff80278c77c
    - _setDefaults  : v16@0:8  imp=0x7ff8027863d4
    - _validateAllFunctionArguments  : v16@0:8  imp=0x7ff802788f20
    - beginVirtualSubstream  : v16@0:8  imp=0x7ff80278dcf2
    - computePipelineState  : @16@0:8  imp=0x7ff80278e000
    - dispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ff80278936d
    - dispatchThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerThreadgroup:  : v56@0:8@16Q24{?=QQQ}32  imp=0x7ff80278b4dc
    - dispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ff80278b8b3
    - dispatchThreadsWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ff80278bc52
    - enableNullBufferBinds:  : v20@0:8c16  imp=0x7ff80278cdcc
    - endEncoding  : v16@0:8  imp=0x7ff80278c1e1
    - endEncodingAndRetrieveProgramAddressTable  : @16@0:8  imp=0x7ff80278c21c
    - endEncoding_private  : v16@0:8  imp=0x7ff80278c15d
    - endVirtualSubstream  : v16@0:8  imp=0x7ff80278de0a
    - enumerateBuffersUsingBlock:  : v24@0:8@?16  imp=0x7ff80278c257
    - enumerateSamplersUsingBlock:  : v24@0:8@?16  imp=0x7ff80278c34f
    - enumerateTexturesUsingBlock:  : v24@0:8@?16  imp=0x7ff80278c302
    - enumerateThreadgroupMemoryLengthsUsingBlock:  : v24@0:8@?16  imp=0x7ff80278c39c
    - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80278cbc0
    - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff80278ca96
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff8027867bb
    - initWithComputeCommandEncoder:commandBuffer:descriptor:  : @40@0:8@16@24@32  imp=0x7ff80278655e
    - memoryBarrierWithResources:count:  : v32@0:8r^@16Q24  imp=0x7ff80278c934
    - memoryBarrierWithScope:  : v24@0:8Q16  imp=0x7ff80278c89c
    - nextVirtualSubstream  : Q16@0:8  imp=0x7ff80278dd83
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ff80278cc71
    - setAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80278ce4a
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802787031
    - setBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff80278704d
    - setBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802787327
    - setBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ff802787343
    - setBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ff80278762f
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff802787579
    - setBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff802786e13
    - setBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ff802786e2f
    - setComputePipelineState:  : v24@0:8@16  imp=0x7ff802786cbb
    - setImageblockWidth:height:  : v32@0:8Q16Q24  imp=0x7ff802788c66
    - setIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80278d58e
    - setIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80278d78d
    - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff802788050
    - setSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ff8027884f9
    - setSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ff80278872d
    - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80278822e
    - setStageInRegion:  : v64@0:8{?={?=QQQ}{?=QQQ}}16  imp=0x7ff802788e3c
    - setStageInRegionWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ff802788e9e
    - setSubstream:  : v20@0:8I16  imp=0x7ff80278da92
    - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff802787ab0
    - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802787d0b
    - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802788a88
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80278d008
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80278d260
    - updateFence:  : v24@0:8@16  imp=0x7ff80278bfcb
    - useHeap:  : v24@0:8@16  imp=0x7ff80278c6ff
    - useResidencySet:  : v24@0:8@16  imp=0x7ff80278df4d
    - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff80278df94
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ff80278c448
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ff80278c52d
    - validateFunctionTableUseResource:selectorName:  : v32@0:8@16@24  imp=0x7ff80278c3e9
    - validateStageInRegion:  : v40@0:8{?=QQQ}16  imp=0x7ff802788d3a
    - waitForFence:  : v24@0:8@16  imp=0x7ff80278c063
    - waitForProgress:  : v20@0:8I16  imp=0x7ff80278dc23
    - waitForVirtualSubstream:  : v24@0:8Q16  imp=0x7ff80278de82

## MTLDebugComputePipelineState : MTLToolsComputePipelineState

- address: 0x7ff843af24c0  ro: 0x7ff8403a0358
- instance size: 288  ivar start: 48  flags: 0x0
  ivar _maxThreadPositionInGrid : [3Q] @ 48 (size 24)
  ivar _maxThreadsPerGrid : [3Q] @ 72 (size 24)
  ivar _maxThreadPositionInThreadgroup : [3Q] @ 96 (size 24)
  ivar _maxThreadIndexInThreadgroup : [3Q] @ 120 (size 24)
  ivar _maxThreadsPerThreadgroup : [3Q] @ 144 (size 24)
  ivar _maxThreadgroupPositionInGrid : [3Q] @ 168 (size 24)
  ivar _maxThreadgroupsPerGrid : [3Q] @ 192 (size 24)
  ivar _maxStageInGridSize : [3Q] @ 216 (size 24)
  ivar _maxStageInGridOrigin : [3Q] @ 240 (size 24)
  ivar _function : @"<MTLFunction>" @ 264 (size 8)
  ivar _descriptor : @"MTLComputePipelineDescriptor" @ 272 (size 8)
  ivar _reflection : @"MTLComputePipelineReflection" @ 280 (size 8)
  property function : T@"<MTLFunction>",R,N,V_function
  property descriptor : T@"MTLComputePipelineDescriptor",R,N,V_descriptor
  property reflection : T@"MTLComputePipelineReflection",R,N,V_reflection
  property shaderValidation : Tq,R,N
  property shaderValidationState : Tq,R,N
  instance methods (17):
    - dealloc  : v16@0:8  imp=0x7ff802799a88
    - description  : @16@0:8  imp=0x7ff802799b69
    - descriptor  : @16@0:8  imp=0x7ff80279a4e6
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff802799ae0
    - function  : @16@0:8  imp=0x7ff80279a4d5
    - functionHandleToDebugFunctionHandle:parentFunction:  : @32@0:8@16@24  imp=0x7ff802799b7d
    - functionHandleWithFunction:  : @24@0:8@16  imp=0x7ff802799c52
    - initWithComputePipelineState:reflection:parent:descriptor:  : @48@0:8@16@24@32@40  imp=0x7ff8027996ac
    - isAncestorOf:  : B24@0:8@16  imp=0x7ff80279a264
    - newComputePipelineStateWithAdditionalBinaryFunctions:  : @24@0:8@16  imp=0x7ff802799cea
    - newComputePipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ff802799cfe
    - newIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff80279a19e
    - newVisibleFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff80279a09c
    - reflection  : @16@0:8  imp=0x7ff80279a4f7
    - shaderValidation  : q16@0:8  imp=0x7ff80279a37f
    - shaderValidationState  : q16@0:8  imp=0x7ff80279a42a
    - validateHandleForSetFunction:  : v24@0:8@16  imp=0x7ff80279a2fc

## MTLDebugCounterSampleBuffer : MTLToolsCounterSampleBuffer

- address: 0x7ff843af4978  ro: 0x7ff84039c8d8
- instance size: 56  ivar start: 40  flags: 0x0
  ivar _descriptor : @"MTLCounterSampleBufferDescriptor" @ 40 (size 8)
  ivar _storageMode : Q @ 48 (size 8)
  property descriptor : T@"MTLCounterSampleBufferDescriptor",R,N,V_descriptor
  property storageMode : TQ,R,N,V_storageMode
  instance methods (7):
    - dealloc  : v16@0:8  imp=0x7ff8027808da
    - description  : @16@0:8  imp=0x7ff802780a4b
    - descriptor  : @16@0:8  imp=0x7ff802780b16
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff802780928
    - initWithCounterSampleBuffer:device:descriptor:  : @40@0:8@16@24@32  imp=0x7ff80278085c
    - resolveCounterRange:  : @32@0:8{_NSRange=QQ}16  imp=0x7ff802780a5f
    - storageMode  : Q16@0:8  imp=0x7ff802780b27

## MTLDebugDeadlineProfile : MTLToolsDeadlineProfile

- address: 0x7ff843af4720  ro: 0x7ff84039b000
- instance size: 48  ivar start: 40  flags: 0x0
  ivar _commandQueue : @"MTLDebugCommandQueue" @ 40 (size 8)
  instance methods (1):
    - validateCommandQueue:  : v24@0:8@16  imp=0x7ff802775a38

## MTLDebugDepthStencilState : MTLToolsDepthStencilState

- address: 0x7ff843af24e8  ro: 0x7ff8403a8c80
- instance size: 48  ivar start: 36  flags: 0x0
  ivar _attachmentWriteMask : C @ 36 (size 1)
  ivar _descriptor : @"MTLDepthStencilDescriptor" @ 40 (size 8)
  property descriptor : T@"MTLDepthStencilDescriptor",R,N,V_descriptor
  property attachmentWriteMask : TC,R,N,V_attachmentWriteMask
  instance methods (6):
    - dealloc  : v16@0:8  imp=0x7ff8027b1bd1
    - description  : @16@0:8  imp=0x7ff8027b1c9c
    - attachmentWriteMask  : C16@0:8  imp=0x7ff8027b1cc1
    - descriptor  : @16@0:8  imp=0x7ff8027b1cb0
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff8027b1c13
    - initWithDepthStencilState:descriptor:device:  : @40@0:8@16@24@32  imp=0x7ff8027b1976

## MTLDebugDevice : MTLToolsDevice

- address: 0x7ff843af2510  ro: 0x7ff8403a82f0
- instance size: 299  ivar start: 112  flags: 0x4
  ivar _argumentBufferSamplers : {MTLSamplerDescriptorHashMap="_map"{unordered_map<std::array<unsigned long long, 3>, unsigned int, MTLSamplerDescriptorHashMap::hash_t, MTLSamplerDescriptorHashMap::equal_t, std::allocator<std::pair<const std::array<unsigned long long, 3>, unsigned int>>>="__table_"{__hash_table<std::__hash_value_type<std::array<unsigned long long, 3>, unsigned int>, std::__unordered_map_hasher<std::array<unsigned long long, 3>, std::__hash_value_type<std::array<unsigned long long, 3>, unsigned int>, MTLSamplerDescriptorHashMap::hash_t, MTLSamplerDescriptorHashMap::equal_t>, std::__unordered_map_equal<std::array<unsigned long long, 3>, std::__hash_value_type<std::array<unsigned long long, 3>, unsigned int>, MTLSamplerDescriptorHashMap::equal_t, MTLSamplerDescriptorHashMap::hash_t>, std::allocator<std::__hash_value_type<std::array<unsigned long long, 3>, unsigned int>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::array<unsigned long long, 3>, unsigned int>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::array<unsigned long long, 3>, unsigned int>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::array<unsigned long long, 3>, unsigned int>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::array<unsigned long long, 3>, unsigned int>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::array<unsigned long long, 3>, unsigned int>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::array<unsigned long long, 3>, unsigned int>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::array<unsigned long long, 3>, unsigned int>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<std::array<unsigned long long, 3>, unsigned int>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<std::array<unsigned long long, 3>, unsigned int>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<std::array<unsigned long long, 3>, std::__hash_value_type<std::array<unsigned long long, 3>, unsigned int>, MTLSamplerDescriptorHashMap::hash_t, MTLSamplerDescriptorHashMap::equal_t>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<std::array<unsigned long long, 3>, std::__hash_value_type<std::array<unsigned long long, 3>, unsigned int>, MTLSamplerDescriptorHashMap::equal_t, MTLSamplerDescriptorHashMap::hash_t>>="__value_"f}}}"_limit"I} @ 112 (size 48)
  ivar _referenceTrackingCommandBufferLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 160 (size 4)
  ivar _referenceTrackingCommandBuffers : {unordered_set<MTLDebugCommandBuffer *, std::hash<MTLDebugCommandBuffer *>, std::equal_to<MTLDebugCommandBuffer *>, std::allocator<MTLDebugCommandBuffer *>>="__table_"{__hash_table<MTLDebugCommandBuffer *, std::hash<MTLDebugCommandBuffer *>, std::equal_to<MTLDebugCommandBuffer *>, std::allocator<MTLDebugCommandBuffer *>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<MTLDebugCommandBuffer *, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<MTLDebugCommandBuffer *, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<MTLDebugCommandBuffer *, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<MTLDebugCommandBuffer *, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<MTLDebugCommandBuffer *, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<MTLDebugCommandBuffer *, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<MTLDebugCommandBuffer *, void *> *>, std::allocator<std::__hash_node<MTLDebugCommandBuffer *, void *>>>="__value_"{__hash_node_base<std::__hash_node<MTLDebugCommandBuffer *, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::hash<MTLDebugCommandBuffer *>>="__value_"Q}"__p3_"{__compressed_pair<float, std::equal_to<MTLDebugCommandBuffer *>>="__value_"f}}} @ 168 (size 40)
  ivar _checkerboardRTPipelineCache : {CheckerboardRenderTargetPipelineCache="_cacheLock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}"_library"@"<MTLLibrary>""_vertexFunction"@"<MTLFunction>""_depthStencilState"[2@"<MTLDepthStencilState>"]"_fConstants"@"MTLFunctionConstantValues""_cache"{unordered_map<MTLDebugCheckerboardFillHashKey, id<MTLRenderPipelineState>, MTLDebugCheckerboardFillHashKey::Hash, std::equal_to<MTLDebugCheckerboardFillHashKey>, std::allocator<std::pair<const MTLDebugCheckerboardFillHashKey, id<MTLRenderPipelineState>>>>="__table_"{__hash_table<std::__hash_value_type<MTLDebugCheckerboardFillHashKey, id<MTLRenderPipelineState>>, std::__unordered_map_hasher<MTLDebugCheckerboardFillHashKey, std::__hash_value_type<MTLDebugCheckerboardFillHashKey, id<MTLRenderPipelineState>>, MTLDebugCheckerboardFillHashKey::Hash, std::equal_to<MTLDebugCheckerboardFillHashKey>>, std::__unordered_map_equal<MTLDebugCheckerboardFillHashKey, std::__hash_value_type<MTLDebugCheckerboardFillHashKey, id<MTLRenderPipelineState>>, std::equal_to<MTLDebugCheckerboardFillHashKey>, MTLDebugCheckerboardFillHashKey::Hash>, std::allocator<std::__hash_value_type<MTLDebugCheckerboardFillHashKey, id<MTLRenderPipelineState>>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLDebugCheckerboardFillHashKey, id<MTLRenderPipelineState>>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLDebugCheckerboardFillHashKey, id<MTLRenderPipelineState>>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLDebugCheckerboardFillHashKey, id<MTLRenderPipelineState>>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLDebugCheckerboardFillHashKey, id<MTLRenderPipelineState>>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLDebugCheckerboardFillHashKey, id<MTLRenderPipelineState>>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLDebugCheckerboardFillHashKey, id<MTLRenderPipelineState>>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLDebugCheckerboardFillHashKey, id<MTLRenderPipelineState>>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<MTLDebugCheckerboardFillHashKey, id<MTLRenderPipelineState>>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<MTLDebugCheckerboardFillHashKey, id<MTLRenderPipelineState>>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<MTLDebugCheckerboardFillHashKey, std::__hash_value_type<MTLDebugCheckerboardFillHashKey, id<MTLRenderPipelineState>>, MTLDebugCheckerboardFillHashKey::Hash, std::equal_to<MTLDebugCheckerboardFillHashKey>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<MTLDebugCheckerboardFillHashKey, std::__hash_value_type<MTLDebugCheckerboardFillHashKey, id<MTLRenderPipelineState>>, std::equal_to<MTLDebugCheckerboardFillHashKey>, MTLDebugCheckerboardFillHashKey::Hash>>="__value_"f}}}} @ 208 (size 88)
  ivar _storeValidationEnabled : c @ 296 (size 1)
  ivar _relaxedTextureArrayBindingsEnabled : c @ 297 (size 1)
  ivar _loadValidationEnabled : c @ 298 (size 1)
  property loadValidationEnabled : Tc,R,V_loadValidationEnabled
  property storeValidationEnabled : Tc,R,V_storeValidationEnabled
  property relaxedTextureArrayBindingsEnabled : Tc,R,V_relaxedTextureArrayBindingsEnabled
  instance methods (153):
    - .cxx_destruct  : v16@0:8  imp=0x7ff8027b0d5c
    - .cxx_construct  : @16@0:8  imp=0x7ff8027b0d98
    - newCommandQueue  : @16@0:8  imp=0x7ff8027a5791
    - newDynamicLibraryFromURL:error:  : @32@0:8@16^@24  imp=0x7ff8027a82fb
    - newIndirectCommandBufferWithDescriptor:maxCommandCount:options:  : @40@0:8@16Q24Q32  imp=0x7ff8027a6fdf
    - newRenderPipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff8027a9cad
    - _newComputePipelineStateWithFunction:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff8027aac48
    - _newRenderPipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff8027a974f
    - getDynamicLibraryForBaseObject:  : @24@0:8@16  imp=0x7ff8027b0009
    - newComputePipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff8027aa284
    - newDynamicLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ff8027a830d
    - newLibraryWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff8027ac2d8
    - newSharedTextureWithDescriptor:  : @24@0:8@16  imp=0x7ff8027a5db6
    - _newComputePipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff8027aa65b
    - _newComputePipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff8027aa29d
    - _newComputePipelineStateWithFunction:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff8027aaa1b
    - _newRenderPipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff8027a9d12
    - _newRenderPipelineStateWithMeshDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff8027ab9f0
    - _newRenderPipelineStateWithMeshDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff8027ab595
    - _newRenderPipelineStateWithTileDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff8027ab18d
    - _newRenderPipelineStateWithTileDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff8027aae4c
    - accelerationStructureSizesWithDescriptor:  : {?=QQQ}24@0:8@16  imp=0x7ff8027aee94
    - addReferenceTrackingCommandBuffer:  : v24@0:8@16  imp=0x7ff8027aec41
    - areWritableHeapsEnabled  : c16@0:8  imp=0x7ff8027b0ccf
    - clearRenderEncoder:writeMask:withCheckerboard:  : v40@0:8@16Q24^f32  imp=0x7ff8027af9dd
    - deserializeInstanceAccelerationStructure:fromBytes:primitiveAccelerationStructures:withDescriptor:  : v48@0:8@16r^v24@32@40  imp=0x7ff8027af6dc
    - deserializeInstanceAccelerationStructureFromBytes:primitiveAccelerationStructures:withDescriptor:  : @40@0:8^v16@24@32  imp=0x7ff8027af449
    - deserializePrimitiveAccelerationStructure:fromBytes:withDescriptor:  : v40@0:8@16r^v24@32  imp=0x7ff8027af654
    - deserializePrimitiveAccelerationStructureFromBytes:withDescriptor:  : @32@0:8^v16@24  imp=0x7ff8027af3a5
    - getDepthStencilStateForBaseObject:descriptor:  : @32@0:8@16@24  imp=0x7ff8027b0132
    - getFunctionForBaseObject:library:  : @32@0:8@16@24  imp=0x7ff8027b009e
    - getSamplerStateForBaseObject:descriptor:  : @32@0:8@16@24  imp=0x7ff8027b01d2
    - heapAccelerationStructureSizeAndAlignWithDescriptor:  : {?=QQ}24@0:8@16  imp=0x7ff8027b02a2
    - heapAccelerationStructureSizeAndAlignWithSize:  : {?=QQ}24@0:8Q16  imp=0x7ff8027b0271
    - heapBufferSizeAndAlignWithLength:options:  : {?=QQ}32@0:8Q16Q24  imp=0x7ff8027a595b
    - heapTextureSizeAndAlignWithDescriptor:  : {?=QQ}24@0:8@16  imp=0x7ff8027a58ed
    - initWithBaseObject:parent:  : @32@0:8@16@24  imp=0x7ff8027a5559
    - loadDynamicLibrariesForComputeDescriptor:options:error:  : @40@0:8@16Q24^@32  imp=0x7ff8027a87a7
    - loadDynamicLibrariesForFunction:insertLibraries:options:error:  : @48@0:8@16@24Q32^@40  imp=0x7ff8027a88e9
    - loadValidationEnabled  : c16@0:8  imp=0x7ff8027b0d4b
    - minLinearTextureAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ff8027ad9ff
    - minimumLinearTextureAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ff8027adb35
    - newAccelerationStructureWithBuffer:offset:  : @32@0:8@16Q24  imp=0x7ff8027af0c5
    - newAccelerationStructureWithBuffer:offset:resourceIndex:  : @40@0:8@16Q24Q32  imp=0x7ff8027af22d
    - newAccelerationStructureWithDescriptor:  : @24@0:8@16  imp=0x7ff8027aef9d
    - newAccelerationStructureWithSize:  : @24@0:8Q16  imp=0x7ff8027aef17
    - newAccelerationStructureWithSize:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ff8027af03a
    - newAccelerationStructureWithSize:withDescriptor:  : @32@0:8Q16@24  imp=0x7ff8027af5d6
    - newArgumentEncoderWithArguments:  : @24@0:8@16  imp=0x7ff8027a75cc
    - newArgumentEncoderWithBufferBinding:  : @24@0:8@16  imp=0x7ff8027b02f7
    - newArgumentEncoderWithLayout:  : @24@0:8@16  imp=0x7ff8027a782f
    - newBinaryArchiveWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff8027a80b0
    - newBinaryLibraryWithOptions:url:error:  : @40@0:8Q16@24^@32  imp=0x7ff8027a824b
    - newBufferWithBytes:length:options:  : @40@0:8r^v16Q24Q32  imp=0x7ff8027a6a2b
    - newBufferWithBytesNoCopy:length:options:deallocator:  : @48@0:8^v16Q24Q32@?40  imp=0x7ff8027a6b8a
    - newBufferWithDescriptor:  : @24@0:8@16  imp=0x7ff8027a6cf7
    - newBufferWithIOSurface:  : @24@0:8^{__IOSurface=}16  imp=0x7ff8027ad8c8
    - newBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ff8027a692a
    - newCommandQueueWithDescriptor:  : @24@0:8@16  imp=0x7ff8027a5874
    - newCommandQueueWithMaxCommandBufferCount:  : @24@0:8Q16  imp=0x7ff8027a57fb
    - newComputePipelineStateWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff8027aa593
    - newComputePipelineStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff8027aa256
    - newComputePipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff8027aa5f6
    - newComputePipelineStateWithFunction:completionHandler:  : v32@0:8@16@?24  imp=0x7ff8027aab80
    - newComputePipelineStateWithFunction:error:  : @32@0:8@16^@24  imp=0x7ff8027aa9d4
    - newComputePipelineStateWithFunction:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff8027aabe3
    - newComputePipelineStateWithFunction:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff8027aaa02
    - newComputePipelineStateWithImageFilterFunctionsSPI:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ff8027ac592
    - newCounterSampleBufferWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff8027ae643
    - newDagStringWithGraphs:  : @24@0:8@16  imp=0x7ff8027ac30e
    - newDefaultLibrary  : @16@0:8  imp=0x7ff8027a8030
    - newDefaultLibraryWithBundle:error:  : @32@0:8@16^@24  imp=0x7ff8027a7f80
    - newDepthStencilStateWithDescriptor:  : @24@0:8@16  imp=0x7ff8027a7a6c
    - newDynamicLibrary:computeDescriptor:error:  : @40@0:8@16@24^@32  imp=0x7ff8027a8483
    - newDynamicLibrary:error:  : @32@0:8@16^@24  imp=0x7ff8027a865e
    - newDynamicLibraryWithURL:options:error:  : @40@0:8@16Q24^@32  imp=0x7ff8027a8324
    - newEvent  : @16@0:8  imp=0x7ff8027ae6f9
    - newFence  : @16@0:8  imp=0x7ff8027aebc1
    - newHeapWithDescriptor:  : @24@0:8@16  imp=0x7ff8027a5abb
    - newIOCommandQueueWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff8027b09ff
    - newIOFileHandleWithURL:compressionMethod:error:  : @40@0:8@16q24^@32  imp=0x7ff8027b09c9
    - newIOFileHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ff8027b09b7
    - newIOHandleWithURL:compressionMethod:error:  : @40@0:8@16q24^@32  imp=0x7ff8027b0692
    - newIOHandleWithURL:compressionType:error:  : @40@0:8@16q24^@32  imp=0x7ff8027b04f4
    - newIOHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ff8027b037f
    - newIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff8027af91c
    - newLateEvalEvent  : @16@0:8  imp=0x7ff8027ae8bf
    - newLibraryWithDAG:functions:error:  : @40@0:8@16@24^@32  imp=0x7ff8027abf52
    - newLibraryWithData:error:  : @32@0:8@16^@24  imp=0x7ff8027ad091
    - newLibraryWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff8027ac2ea
    - newLibraryWithDescriptorSPI:error:  : @32@0:8@16^@24  imp=0x7ff8027ac2fc
    - newLibraryWithFile:error:  : @32@0:8@16^@24  imp=0x7ff8027ac60c
    - newLibraryWithImageFilterFunctionsSPI:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ff8027ac33f
    - newLibraryWithSource:options:completionHandler:  : v40@0:8@16@24@?32  imp=0x7ff8027acc5d
    - newLibraryWithSource:options:error:  : @40@0:8@16@24^@32  imp=0x7ff8027ac805
    - newLibraryWithStitchedDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff8027ac1d5
    - newLibraryWithStitchedDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff8027ac141
    - newLibraryWithStitchedDescriptorSPI:error:  : @32@0:8@16^@24  imp=0x7ff8027ac2c6
    - newLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ff8027ac6e2
    - newMotionEstimationPipelineWithDescriptor:  : @24@0:8@16  imp=0x7ff8027ae358
    - newPipelineLibraryWithFilePath:error:  : @32@0:8@16^@24  imp=0x7ff8027ad13e
    - newProfileWithExecutionSize:  : @24@0:8Q16  imp=0x7ff8027aff07
    - newRasterizationRateMapWithDescriptor:  : @24@0:8@16  imp=0x7ff8027adb98
    - newRemoteBufferView:parentBuffer:  : @32@0:8@16@24  imp=0x7ff8027ae9c1
    - newRemoteTextureView:parentTexture:  : @32@0:8@16@24  imp=0x7ff8027aead6
    - newRenderPipelineStateWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff8027a9c4a
    - newRenderPipelineStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff8027a9c1c
    - newRenderPipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff8027a9c03
    - newRenderPipelineStateWithMeshDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff8027abe8a
    - newRenderPipelineStateWithMeshDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff8027ab9a9
    - newRenderPipelineStateWithMeshDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff8027abeed
    - newRenderPipelineStateWithMeshDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff8027ab9d7
    - newRenderPipelineStateWithTileDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff8027ab4cd
    - newRenderPipelineStateWithTileDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff8027ab146
    - newRenderPipelineStateWithTileDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff8027ab530
    - newRenderPipelineStateWithTileDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff8027ab174
    - newResidencySetWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff8027ad1f4
    - newSamplerStateWithDescriptor:  : @24@0:8@16  imp=0x7ff8027a7e71
    - newSharedEvent  : @16@0:8  imp=0x7ff8027ae763
    - newSharedEventWithHandle:  : @24@0:8@16  imp=0x7ff8027ae846
    - newSharedEventWithMachPort:  : @20@0:8I16  imp=0x7ff8027ae7cd
    - newSharedTextureWithHandle:  : @24@0:8@16  imp=0x7ff8027a649a
    - newSharedTextureWithHandle:withResourceIndex:  : @32@0:8@16Q24  imp=0x7ff8027a6525
    - newTextureLayoutWithDescriptor:isHeapOrBufferBacked:  : @28@0:8@16c24  imp=0x7ff8027ad953
    - newTextureWithBytesNoCopy:length:descriptor:deallocator:  : @48@0:8^v16Q24@32@?40  imp=0x7ff8027a78aa
    - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ff8027a7af9
    - newTextureWithDescriptor:iosurface:plane:  : @40@0:8@16^{__IOSurface=}24Q32  imp=0x7ff8027ad292
    - newTextureWithDescriptor:iosurface:plane:slice:  : @48@0:8@16^{__IOSurface=}24Q32Q40  imp=0x7ff8027ad591
    - newTextureWithSurface:buffer:  : @32@0:8Q16Q24  imp=0x7ff8027a7df3
    - newTiledTextureWithBytesNoCopy:length:deallocator:descriptor:offset:bytesPerRow:  : @64@0:8^v16Q24@?32@40Q48Q56  imp=0x7ff8027ae0db
    - newTiledTextureWithBytesNoCopy:length:descriptor:offset:bytesPerRow:  : @56@0:8^v16Q24@32Q40Q48  imp=0x7ff8027ade66
    - newUncachedIOFileHandleWithURL:compressionMethod:error:  : @40@0:8@16q24^@32  imp=0x7ff8027b09ed
    - newUncachedIOFileHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ff8027b09db
    - newUncachedIOHandleWithURL:compressionType:error:  : @40@0:8@16q24^@32  imp=0x7ff8027b0819
    - newUncachedIOHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ff8027b06a4
    - newVisibleFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff8027af868
    - notifyExternalReferencesNonZeroOnDealloc:  : v24@0:8@16  imp=0x7ff8027aecea
    - notifySamplerStateDeallocated:  : v24@0:8@16  imp=0x7ff8027a7f24
    - relaxedTextureArrayBindingsEnabled  : c16@0:8  imp=0x7ff8027b0d3a
    - removeReferenceTrackingCommandBuffer:  : v24@0:8@16  imp=0x7ff8027aec8f
    - setWritableHeapsEnabled:  : v20@0:8c16  imp=0x7ff8027b0cfa
    - storeValidationEnabled  : c16@0:8  imp=0x7ff8027b0d29
    - targetDeviceInfo  : r^{MTLTargetDeviceArch=QI*}16@0:8  imp=0x7ff8027ad9d4
    - validateAddressRanges:expectedTotalSize:context:  : v40@0:8@16Q24^{_MTLMessageContext=q*I@q@*}32  imp=0x7ff8027a599b
    - validateDynamicLibrary:state:error:  : c36@0:8@16c24^@28  imp=0x7ff8027a89d4
    - validateDynamicLibraryURL:error:  : c32@0:8@16^@24  imp=0x7ff8027a8a5b
    - validateImageblockTypes:reflection:context:  : v40@0:8@16@24^{_MTLMessageContext=q*I@q@*}32  imp=0x7ff8027a92bd
    - validateLinkedFunctions:context:  : v32@0:8@16^{_MTLMessageContext=q*I@q@*}24  imp=0x7ff8027a8ad1
    - validateMemorylessResource:context:  : v32@0:8@16^{_MTLMessageContext=q*I@q@*}24  imp=0x7ff8027a65b5
    - validateNewBufferArgs:options:context:  : v40@0:8Q16Q24^{_MTLMessageContext=q*I@q@*}32  imp=0x7ff8027a6884
    - validateRaytracing  : v16@0:8  imp=0x7ff8027aee76
    - validateResourceOptions:isTexture:isIOSurface:context:  : v40@0:8Q16c24c28^{_MTLMessageContext=q*I@q@*}32  imp=0x7ff8027a6699
    - writeMeshShaderEmulatorDataStructureHeader:meshShaderPSO:scalingFactor:  : v40@0:8^{?=IIIIIIIIIIIIIIIIIIIIIIIIIIII[4I]}16@24Q32  imp=0x7ff8027aff80
  class methods (1):
    - complainAboutSloppyTextureUsage  : c16@0:8  imp=0x7ff8027a554c

## MTLDebugDynamicLibrary : MTLToolsDynamicLibrary

- address: 0x7ff843af48d8  ro: 0x7ff84039c298
- instance size: 48  ivar start: 48  flags: 0x0
  instance methods (2):
    - serializeToURL:error:  : c32@0:8@16^@24  imp=0x7ff80277ff48
    - serializeToURL:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff80277ffb7

## MTLDebugEvent : MTLToolsEvent

- address: 0x7ff843af4fe0  ro: 0x7ff8403a9b78
- instance size: 36  ivar start: 36  flags: 0x0

## MTLDebugFunction : MTLToolsFunction

- address: 0x7ff843af2538  ro: 0x7ff8403aaab0
- instance size: 56  ivar start: 48  flags: 0x0
  ivar _constantValues : @"MTLFunctionConstantValues" @ 48 (size 8)
  property constantValues : T@"MTLFunctionConstantValues",&,V_constantValues
  instance methods (12):
    - dealloc  : v16@0:8  imp=0x7ff8027b59eb
    - importedSymbols  : @16@0:8  imp=0x7ff8027b5e5d
    - bitcodeData  : @16@0:8  imp=0x7ff8027b5eb3
    - constantValues  : @16@0:8  imp=0x7ff8027b5ede
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff8027b59de
    - importedLibraries  : @16@0:8  imp=0x7ff8027b5e88
    - newArgumentEncoderWithBufferIndex:  : @24@0:8Q16  imp=0x7ff8027b5dfa
    - newArgumentEncoderWithBufferIndex:pipelineLibrary:  : @32@0:8Q16@24  imp=0x7ff8027b5e0e
    - newArgumentEncoderWithBufferIndex:reflection:  : @32@0:8Q16^@24  imp=0x7ff8027b5e20
    - newArgumentEncoderWithBufferIndex:reflection:binaryArchives:  : @40@0:8Q16^@24@32  imp=0x7ff8027b5e4b
    - newArgumentEncoderWithBufferIndex:reflection:pipelineLibrary:  : @40@0:8Q16^@24@32  imp=0x7ff8027b5e35
    - setConstantValues:  : v24@0:8@16  imp=0x7ff8027b5ef4

## MTLDebugFunctionHandle : MTLToolsFunctionHandle

- address: 0x7ff843af4c98  ro: 0x7ff84039fba8
- instance size: 56  ivar start: 48  flags: 0x0
  ivar _stage : Q @ 48 (size 8)
  property stage : TQ,R,V_stage
  property functionType : TQ,R
  property name : T@"NSString",R
  property device : T@"<MTLDevice>",R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (2):
    - initWithBaseObject:parent:function:stage:  : @48@0:8@16@24@32Q40  imp=0x7ff802799654
    - stage  : Q16@0:8  imp=0x7ff802799698

## MTLDebugHeap : MTLToolsHeap

- address: 0x7ff843af2560  ro: 0x7ff8403b25a0
- instance size: 56  ivar start: 36  flags: 0x0
  ivar _purgeableStateToken : {atomic<int>="__a_"{__cxx_atomic_impl<int, std::__cxx_atomic_base_impl<int>>="__a_value"Ai}} @ 36 (size 4)
  ivar _purgeableStateHasBeenSet : B @ 40 (size 1)
  ivar _debugDevice : @"MTLDebugDevice" @ 48 (size 8)
  property debugDevice : T@"MTLDebugDevice",R,N,V_debugDevice
  instance methods (26):
    - _newDebugAccelerationStructure:  : @24@0:8@16  imp=0x7ff8027eebc6
    - purgeableStateValidForRendering  : c16@0:8  imp=0x7ff8027ee5a8
    - debugDevice  : @16@0:8  imp=0x7ff8027ef2e0
    - detachBacking  : c16@0:8  imp=0x7ff8027ef17d
    - initWithHeap:device:  : @32@0:8@16@24  imp=0x7ff8027ede38
    - lockPurgeableState  : v16@0:8  imp=0x7ff8027ee586
    - maxAvailableSizeWithAlignment:  : Q24@0:8Q16  imp=0x7ff8027ede96
    - newAccelerationStructureWithDescriptor:  : @24@0:8@16  imp=0x7ff8027eed1b
    - newAccelerationStructureWithDescriptor:offset:  : @32@0:8@16Q24  imp=0x7ff8027eeeb9
    - newAccelerationStructureWithSize:  : @24@0:8Q16  imp=0x7ff8027eec69
    - newAccelerationStructureWithSize:offset:  : @32@0:8Q16Q24  imp=0x7ff8027eed97
    - newAccelerationStructureWithSize:offset:resourceIndex:  : @40@0:8Q16Q24Q32  imp=0x7ff8027ef051
    - newAccelerationStructureWithSize:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ff8027eef9a
    - newBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ff8027edee6
    - newBufferWithLength:options:offset:  : @40@0:8Q16Q24Q32  imp=0x7ff8027ee6da
    - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ff8027ee134
    - newTextureWithDescriptor:offset:  : @32@0:8@16Q24  imp=0x7ff8027ee92c
    - replaceBackingWithRanges:readOnly:  : c28@0:8@16c24  imp=0x7ff8027ef1dc
    - setPurgeableState:  : Q24@0:8Q16  imp=0x7ff8027ee518
    - unlockPurgeableState  : v16@0:8  imp=0x7ff8027ee597
    - validateHeapResourceOptions:isTexture:isIOSurface:context:  : v40@0:8Q16c24c28^{_MTLMessageContext=q*I@q@*}32  imp=0x7ff8027edbd8
    - validateHeapTextureUsage:options:context:  : v40@0:8Q16Q24^{_MTLMessageContext=q*I@q@*}32  imp=0x7ff8027edd3c
    - validateOffset:withRequirements:  : v40@0:8Q16{?=QQ}24  imp=0x7ff8027ee5d9
    - validatePixelFormatWithHeap:context:  : v32@0:8Q16^{_MTLMessageContext=q*I@q@*}24  imp=0x7ff8027edb68
    - validateRaytracingHeap  : v16@0:8  imp=0x7ff8027eec14
    - validateTextureAtomicFlags:context:  : v32@0:8@16^{_MTLMessageContext=q*I@q@*}24  imp=0x7ff8027edd81

## MTLDebugIOCommandBuffer : MTLToolsIOCommandBuffer

- address: 0x7ff843af5e68  ro: 0x7ff8403b7e40
- instance size: 65  ivar start: 65  flags: 0x0
  instance methods (16):
    - internalValidateLoadBytes:size:sourceHandle:sourceHandleOffset:  : v48@0:8^v16Q24@32Q40  imp=0x7ff8027fb946
    - addCompletedHandler:  : v24@0:8@?16  imp=0x7ff8027fb470
    - commit  : v16@0:8  imp=0x7ff8027fc75c
    - encodeSignalEvent:value:  : v32@0:8@16Q24  imp=0x7ff8027fb509
    - encodeWaitForEvent:value:  : v32@0:8@16Q24  imp=0x7ff8027fb4b7
    - internalValidateEvent:  : v24@0:8@16  imp=0x7ff8027fb35c
    - internalValidateLoadBuffer:offset:size:sourceHandle:sourceHandleOffset:  : v56@0:8@16Q24Q32@40Q48  imp=0x7ff8027fb5ff
    - internalValidateLoadTexture:slice:level:size:sourceBytesPerRow:sourceBytesPerImage:destinationOrigin:sourceHandle:sourceHandleOffset:  : v120@0:8@16Q24Q32{?=QQQ}40Q64Q72{?=QQQ}80@104Q112  imp=0x7ff8027fbcdf
    - loadBuffer:offset:size:handle:handleOffset:  : v56@0:8@16Q24Q32@40Q48  imp=0x7ff8027fbbf3
    - loadBuffer:offset:size:sourceHandle:sourceHandleOffset:  : v56@0:8@16Q24Q32@40Q48  imp=0x7ff8027fbc69
    - loadBytes:size:sourceHandle:sourceHandleOffset:  : v48@0:8^v16Q24@32Q40  imp=0x7ff8027fbb8d
    - loadTexture:slice:level:size:bytesPerRow:bytesPerImage:dstOrigin:handle:handleOffset:  : v120@0:8@16Q24Q32{?=QQQ}40Q64Q72{?=QQQ}80@104Q112  imp=0x7ff8027fc586
    - loadTexture:slice:level:size:sourceBytesPerRow:sourceBytesPerImage:destinationOrigin:sourceHandle:sourceHandleOffset:  : v120@0:8@16Q24Q32{?=QQQ}40Q64Q72{?=QQQ}80@104Q112  imp=0x7ff8027fc671
    - signalEvent:value:  : v32@0:8@16Q24  imp=0x7ff8027fb5ad
    - tryCancel  : v16@0:8  imp=0x7ff8027fc827
    - waitForEvent:value:  : v32@0:8@16Q24  imp=0x7ff8027fb55b

## MTLDebugIOCommandQueue : MTLToolsIOCommandQueue

- address: 0x7ff843af5fd0  ro: 0x7ff8403b8080
- instance size: 36  ivar start: 36  flags: 0x0
  instance methods (4):
    - barrier  : v16@0:8  imp=0x7ff8027fcd26
    - commandBuffer  : @16@0:8  imp=0x7ff8027fcc3e
    - commandBufferWithUnretainedReferences  : @16@0:8  imp=0x7ff8027fccb2
    - globalTraceObjectID  : Q16@0:8  imp=0x7ff8027fcd51

## MTLDebugIOHandle : MTLToolsIOHandle

- address: 0x7ff843af5eb8  ro: 0x7ff8403b7ed0
- instance size: 36  ivar start: 36  flags: 0x0
  instance methods (8):
    - dealloc  : v16@0:8  imp=0x7ff8027fc930
    - decompress:size:offset:stagingBuffer:stagingBufferSize:  : q56@0:8^v16Q24Q32^v40Q48  imp=0x7ff8027fcab2
    - getHandleOffset:offset:  : Q32@0:8Q16Q24  imp=0x7ff8027fca72
    - globalTraceObjectID  : Q16@0:8  imp=0x7ff8027fc95f
    - initWithBaseObject:parent:  : @32@0:8@16@24  imp=0x7ff8027fc8f2
    - read:size:offset:stagingBuffer:stagingBufferSize:  : q56@0:8^v16Q24Q32^v40Q48  imp=0x7ff8027fc98a
    - readIntoStagingBuffer:offset:stagingBuffer:stagingBufferSize:  : ^v48@0:8Q16Q24^v32Q40  imp=0x7ff8027fc9de
    - stagingBufferSize:offset:  : Q32@0:8Q16Q24  imp=0x7ff8027fca32

## MTLDebugIOScratchBuffer : MTLToolsIOScratchBuffer

- address: 0x7ff843af5f30  ro: 0x7ff8403b7ff0
- instance size: 36  ivar start: 36  flags: 0x0

## MTLDebugIOScratchBufferAllocator : MTLToolsIOScratchBufferAllocator

- address: 0x7ff843af5f08  ro: 0x7ff8403b7f60
- instance size: 36  ivar start: 36  flags: 0x0
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ff8027fcb35
    - allocateScratchBufferWithMinimumSize:  : @24@0:8Q16  imp=0x7ff8027fcbd1
    - initWithBaseObject:parent:  : @32@0:8@16@24  imp=0x7ff8027fcb06
    - newScratchBufferWithMinimumSize:  : @24@0:8Q16  imp=0x7ff8027fcb64

## MTLDebugIndirectCommandBuffer : MTLToolsIndirectCommandBuffer

- address: 0x7ff843af4d38  ro: 0x7ff8403a06d0
- instance size: 97  ivar start: 56  flags: 0x0
  ivar _optimizedRangeList : @"NSMutableArray" @ 56 (size 8)
  ivar _desc : @"MTLIndirectCommandBufferDescriptor" @ 64 (size 8)
  ivar _maxCommandCount : Q @ 72 (size 8)
  ivar _iCB : @"<MTLIndirectCommandBuffer>" @ 80 (size 8)
  ivar _isRender : c @ 88 (size 1)
  ivar _purgeableStateToken : {atomic<int>="__a_"{__cxx_atomic_impl<int, std::__cxx_atomic_base_impl<int>>="__a_value"Ai}} @ 92 (size 4)
  ivar _purgeableStateHasBeenSet : B @ 96 (size 1)
  property optimizedRangeList : T@"NSMutableArray",R
  property descriptor : T@"MTLIndirectCommandBufferDescriptor",R
  instance methods (11):
    - dealloc  : v16@0:8  imp=0x7ff80279c788
    - purgeableStateValidForRendering  : c16@0:8  imp=0x7ff80279ce4a
    - resetWithRange:  : v32@0:8{_NSRange=QQ}16  imp=0x7ff80279cd7e
    - descriptor  : @16@0:8  imp=0x7ff80279c7ff
    - indirectComputeCommandAtIndex:  : @24@0:8Q16  imp=0x7ff80279cac1
    - indirectRenderCommandAtIndex:  : @24@0:8Q16  imp=0x7ff80279c915
    - initWithIndirectCommandBuffer:device:descriptor:maxCommandCount:options:  : @56@0:8@16@24@32Q40Q48  imp=0x7ff80279c810
    - lockPurgeableState  : v16@0:8  imp=0x7ff80279ce28
    - optimizedRangeList  : @16@0:8  imp=0x7ff80279c7ee
    - setPurgeableState:  : Q24@0:8Q16  imp=0x7ff80279cc6d
    - unlockPurgeableState  : v16@0:8  imp=0x7ff80279ce39

## MTLDebugIndirectComputeCommand : MTLToolsIndirectComputeCommand

- address: 0x7ff843af3028  ro: 0x7ff84037d248
- instance size: 64  ivar start: 40  flags: 0x0
  ivar _desc : @"MTLIndirectCommandBufferDescriptor" @ 40 (size 8)
  ivar _index : Q @ 48 (size 8)
  ivar _iCB : @"<MTLIndirectCommandBufferSPI>" @ 56 (size 8)
  property index : TQ,R
  property indirectCommandBuffer : T@"<MTLIndirectCommandBuffer>",R
  instance methods (10):
    - dealloc  : v16@0:8  imp=0x7ff8026f0f70
    - initWithBaseObject:descriptor:indexCount:indirectCommandBuffer:  : @48@0:8@16@24Q32@40  imp=0x7ff8026f0ed0
    - setKernelBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8026f1050
    - concurrentDispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ff8026f1153
    - concurrentDispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ff8026f11a7
    - index  : Q16@0:8  imp=0x7ff8026f0f4e
    - indirectCommandBuffer  : @16@0:8  imp=0x7ff8026f0f5f
    - setComputePipelineState:  : v24@0:8@16  imp=0x7ff8026f0fb2
    - setKernelBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff8026f106c
    - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ff8026f11fb

## MTLDebugIndirectRenderCommand : MTLToolsIndirectRenderCommand

- address: 0x7ff843af5698  ro: 0x7ff8403b0988
- instance size: 64  ivar start: 40  flags: 0x0
  ivar _desc : @"MTLIndirectCommandBufferDescriptor" @ 40 (size 8)
  ivar _index : Q @ 48 (size 8)
  ivar _iCB : @"<MTLIndirectCommandBufferSPI>" @ 56 (size 8)
  property index : TQ,R
  property indirectCommandBuffer : T@"<MTLIndirectCommandBuffer>",R
  instance methods (19):
    - dealloc  : v16@0:8  imp=0x7ff8027dd3f2
    - initWithBaseObject:descriptor:indexCount:indirectCommandBuffer:  : @48@0:8@16@24Q32@40  imp=0x7ff8027dd434
    - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8027ddeda
    - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8027dd4b2
    - clearBarrier  : v16@0:8  imp=0x7ff8027de1a7
    - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:  : v112@0:8Q16Q24Q32@40Q48@56Q64Q72Q80@88Q96Q104  imp=0x7ff8027ddcf7
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ff8027dd8b8
    - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ff8027de1fe
    - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ff8027de252
    - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:  : v96@0:8Q16Q24Q32@40Q48Q56Q64@72Q80Q88  imp=0x7ff8027ddb30
    - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ff8027dd79b
    - index  : Q16@0:8  imp=0x7ff8027dd3d0
    - indirectCommandBuffer  : @16@0:8  imp=0x7ff8027dd3e1
    - setBarrier  : v16@0:8  imp=0x7ff8027de150
    - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8027dd660
    - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8027de015
    - setObjectThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ff8027de2a8
    - setRenderPipelineState:  : v24@0:8@16  imp=0x7ff8027dda22
    - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff8027dd4ce

## MTLDebugIntersectionFunctionTable : MTLToolsIntersectionFunctionTable

- address: 0x7ff843af40b8  ro: 0x7ff840393ff8
- instance size: 96  ivar start: 64  flags: 0x0
  ivar _purgeableStateToken : {atomic<int>="__a_"{__cxx_atomic_impl<int, std::__cxx_atomic_base_impl<int>>="__a_value"Ai}} @ 64 (size 4)
  ivar _purgeableStateHasBeenSet : B @ 68 (size 1)
  ivar _functionCount : Q @ 72 (size 8)
  ivar _pipelineState : @"MTLToolsObject" @ 80 (size 8)
  ivar _stage : Q @ 88 (size 8)
  property functionCount : TQ,R,V_functionCount
  property stage : TQ,R,V_stage
  instance methods (18):
    - dealloc  : v16@0:8  imp=0x7ff802746582
    - description  : @16@0:8  imp=0x7ff802746d67
    - purgeableStateValidForRendering  : c16@0:8  imp=0x7ff8027467fa
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff802746c50
    - functionCount  : Q16@0:8  imp=0x7ff802746d7b
    - initWithBaseObject:parent:  : @32@0:8@16@24  imp=0x7ff8027466f2
    - initWithIntersectionFunctionTable:parent:descriptor:pipelineState:stage:  : @56@0:8@16@24@32@40Q48  imp=0x7ff80274664d
    - initWithIntersectionFunctionTable:parent:descriptor:stage:  : @48@0:8@16@24@32Q40  imp=0x7ff8027465c4
    - lockPurgeableState  : v16@0:8  imp=0x7ff8027467d8
    - setFunction:atIndex:  : v32@0:8@16Q24  imp=0x7ff80274682b
    - setFunctions:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027469c9
    - setOpaqueCurveIntersectionFunctionWithSignature:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802746b4f
    - setOpaqueCurveIntersectionFunctionWithSignature:withRange:  : v40@0:8Q16{_NSRange=QQ}24  imp=0x7ff802746bc8
    - setOpaqueTriangleIntersectionFunctionWithSignature:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802746a4e
    - setOpaqueTriangleIntersectionFunctionWithSignature:withRange:  : v40@0:8Q16{_NSRange=QQ}24  imp=0x7ff802746ac7
    - setPurgeableState:  : Q24@0:8Q16  imp=0x7ff80274673d
    - stage  : Q16@0:8  imp=0x7ff802746d8c
    - unlockPurgeableState  : v16@0:8  imp=0x7ff8027467e9

## MTLDebugLateEvalEvent : MTLToolsLateEvalEvent

- address: 0x7ff843af5080  ro: 0x7ff8403a9c98
- instance size: 36  ivar start: 36  flags: 0x0

## MTLDebugLibrary : MTLToolsLibrary

- address: 0x7ff843af2588  ro: 0x7ff8403aac40
- instance size: 80  ivar start: 40  flags: 0x0
  ivar _debugType : Q @ 40 (size 8)
  ivar _code : @ @ 48 (size 8)
  ivar _compileOptions : @"MTLCompileOptions" @ 56 (size 8)
  ivar _imageFilterFunctions : @"NSArray" @ 64 (size 8)
  ivar _imageFilterFunctionInfo : ^{?=BQ^{?}} @ 72 (size 8)
  property debugType : TQ,N,V_debugType
  property code : T@,C,N,V_code
  property compileOptions : T@"MTLCompileOptions",C,N,V_compileOptions
  property imageFilterFunctions : T@"NSArray",R,N,V_imageFilterFunctions
  property imageFilterFunctionInfo : T^{?=BQ^{?}},R,N,V_imageFilterFunctionInfo
  instance methods (20):
    - dealloc  : v16@0:8  imp=0x7ff8027b5f9c
    - code  : @16@0:8  imp=0x7ff8027b6e1b
    - compileOptions  : @16@0:8  imp=0x7ff8027b6e3d
    - copyConstantValues:  : @24@0:8@16  imp=0x7ff8027b646e
    - debugType  : Q16@0:8  imp=0x7ff8027b6df9
    - imageFilterFunctionInfo  : ^{?=BQ^{?}}16@0:8  imp=0x7ff8027b6e70
    - imageFilterFunctions  : @16@0:8  imp=0x7ff8027b6e5f
    - initWithLibrary:parent:type:code:options:  : @56@0:8@16@24Q32@40@48  imp=0x7ff8027b5f05
    - newFunctionWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff8027b670f
    - newFunctionWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff8027b68ea
    - newFunctionWithName:  : @24@0:8@16  imp=0x7ff8027b6090
    - newFunctionWithName:constantValues:completionHandler:  : v40@0:8@16@24@?32  imp=0x7ff8027b624b
    - newFunctionWithName:constantValues:error:  : @40@0:8@16@24^@32  imp=0x7ff8027b6189
    - newIntersectionFunctionWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff8027b6a06
    - newIntersectionFunctionWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff8027b6b4c
    - setCode:  : v24@0:8@16  imp=0x7ff8027b6e2c
    - setCompileOptions:  : v24@0:8@16  imp=0x7ff8027b6e4e
    - setDebugType:  : v24@0:8Q16  imp=0x7ff8027b6e0a
    - setImageFilterFunctions:imageFilterFunctionInfo:  : v32@0:8@16r^{?=BQ^{?}}24  imp=0x7ff8027b6c36
    - validateDescriptor:expectedClass:  : v32@0:8@16#24  imp=0x7ff8027b63eb

## MTLDebugMotionEstimationPipeline : MTLToolsMotionEstimationPipeline

- address: 0x7ff843af35c8  ro: 0x7ff840380ae0
- instance size: 48  ivar start: 40  flags: 0x0
  ivar _descriptor : @"MTLMotionEstimationPipelineDescriptor" @ 40 (size 8)
  property descriptor : T@"MTLMotionEstimationPipelineDescriptor",R,N,V_descriptor
  instance methods (3):
    - dealloc  : v16@0:8  imp=0x7ff8027093c0
    - descriptor  : @16@0:8  imp=0x7ff80270940e
    - initWithBaseObject:parent:descriptor:  : @40@0:8@16@24@32  imp=0x7ff802709362

## MTLDebugParallelRenderCommandEncoder : MTLToolsParallelRenderCommandEncoder

- address: 0x7ff843af25b0  ro: 0x7ff8403ab2d8
- instance size: 72  ivar start: 52  flags: 0x0
  ivar _unknownStoreActions : I @ 52 (size 4)
  ivar _attachmentWriteMask : {atomic<unsigned long long>="__a_"{__cxx_atomic_impl<unsigned long long, std::__cxx_atomic_base_impl<unsigned long long>>="__a_value"AQ}} @ 56 (size 8)
  ivar _descriptor : @"MTLRenderPassDescriptor" @ 64 (size 8)
  property descriptor : T@"MTLRenderPassDescriptor",R,C,N,V_descriptor
  instance methods (17):
    - dealloc  : v16@0:8  imp=0x7ff8027b77ac
    - description  : @16@0:8  imp=0x7ff8027b81c7
    - descriptor  : @16@0:8  imp=0x7ff8027b81db
    - endEncoding  : v16@0:8  imp=0x7ff8027b80b5
    - endEncodingAndRetrieveProgramAddressTable  : @16@0:8  imp=0x7ff8027b80f3
    - endEncoding_private  : v16@0:8  imp=0x7ff8027b7d6e
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff8027b8131
    - initWithBaseRenderPass:commandBuffer:descriptor:  : @40@0:8@16@24@32  imp=0x7ff8027b76a3
    - mergeAttachmentWriteMask:  : v24@0:8Q16  imp=0x7ff8027b77ee
    - renderCommandEncoder  : @16@0:8  imp=0x7ff8027b78b5
    - sampledRenderCommandEncoderWithProgramInfoBuffer:capacity:  : @32@0:8^(?={?=b8b24IQQ}{?=b8b24IQQ})16Q24  imp=0x7ff8027b7800
    - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ff8027b7952
    - setColorStoreActionOptions:atIndex:  : v32@0:8Q16Q24  imp=0x7ff8027b7b60
    - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ff8027b7a18
    - setDepthStoreActionOptions:  : v24@0:8Q16  imp=0x7ff8027b7c26
    - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ff8027b7abc
    - setStencilStoreActionOptions:  : v24@0:8Q16  imp=0x7ff8027b7cca

## MTLDebugPipelineLibrary : MTLToolsPipelineLibrary

- address: 0x7ff843af3b68  ro: 0x7ff84038e898
- instance size: 48  ivar start: 40  flags: 0x0
  ivar _filePath : @"NSString" @ 40 (size 8)
  property filePath : T@"NSString",C,N,V_filePath
  instance methods (6):
    - dealloc  : v16@0:8  imp=0x7ff80272deb6
    - filePath  : @16@0:8  imp=0x7ff80272def8
    - initWithLibrary:parent:filePath:  : @40@0:8@16@24@32  imp=0x7ff80272dbfe
    - newComputePipelineStateWithName:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff80272dc5c
    - newRenderPipelineStateWithName:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff80272dd89
    - setFilePath:  : v24@0:8@16  imp=0x7ff80272df09

## MTLDebugRenderCommandEncoder : MTLToolsRenderCommandEncoder

- address: 0x7ff843af25d8  ro: 0x7ff8403ad3c0
- instance size: 83616  ivar start: 52  flags: 0x4
  ivar _dirtyBits : I @ 52 (size 4)
  ivar _openGLModeEnabled : c @ 56 (size 1)
  ivar _vertexBuiltinArguments : ^{?=QQ} @ 64 (size 8)
  ivar _attachmentInfo : [10{?="pixelFormat"Q"sampleCount"Q}] @ 72 (size 160)
  ivar _previousRenderPipelineStateWithWritesToImageBlock : @"<MTLRenderPipelineState>" @ 232 (size 8)
  ivar _resolvedRasterSampleCount : Q @ 240 (size 8)
  ivar _vertexBuffers : [36{MTLDebugFunctionArgument="isValid"c"hasBeenUsed"c"type"Q"object"@"baseLevel"Q"bufferLength"Q"bufferOffset"Q"bufferAttributeStride"Q"threadgroupMemoryLength"Q"threadgroupMemoryOffset"Q"hasLodClamp"c"lodMinClamp"f"lodMaxClamp"f}] @ 248 (size 3168)
  ivar _vertexTextures : [128{MTLDebugFunctionArgument="isValid"c"hasBeenUsed"c"type"Q"object"@"baseLevel"Q"bufferLength"Q"bufferOffset"Q"bufferAttributeStride"Q"threadgroupMemoryLength"Q"threadgroupMemoryOffset"Q"hasLodClamp"c"lodMinClamp"f"lodMaxClamp"f}] @ 3416 (size 11264)
  ivar _vertexSamplers : [16{MTLDebugFunctionArgument="isValid"c"hasBeenUsed"c"type"Q"object"@"baseLevel"Q"bufferLength"Q"bufferOffset"Q"bufferAttributeStride"Q"threadgroupMemoryLength"Q"threadgroupMemoryOffset"Q"hasLodClamp"c"lodMinClamp"f"lodMaxClamp"f}] @ 14680 (size 1408)
  ivar _fragmentBuffers : [31{MTLDebugFunctionArgument="isValid"c"hasBeenUsed"c"type"Q"object"@"baseLevel"Q"bufferLength"Q"bufferOffset"Q"bufferAttributeStride"Q"threadgroupMemoryLength"Q"threadgroupMemoryOffset"Q"hasLodClamp"c"lodMinClamp"f"lodMaxClamp"f}] @ 16088 (size 2728)
  ivar _fragmentTextures : [128{MTLDebugFunctionArgument="isValid"c"hasBeenUsed"c"type"Q"object"@"baseLevel"Q"bufferLength"Q"bufferOffset"Q"bufferAttributeStride"Q"threadgroupMemoryLength"Q"threadgroupMemoryOffset"Q"hasLodClamp"c"lodMinClamp"f"lodMaxClamp"f}] @ 18816 (size 11264)
  ivar _fragmentSamplers : [16{MTLDebugFunctionArgument="isValid"c"hasBeenUsed"c"type"Q"object"@"baseLevel"Q"bufferLength"Q"bufferOffset"Q"bufferAttributeStride"Q"threadgroupMemoryLength"Q"threadgroupMemoryOffset"Q"hasLodClamp"c"lodMinClamp"f"lodMaxClamp"f}] @ 30080 (size 1408)
  ivar _tileBuffers : [31{MTLDebugFunctionArgument="isValid"c"hasBeenUsed"c"type"Q"object"@"baseLevel"Q"bufferLength"Q"bufferOffset"Q"bufferAttributeStride"Q"threadgroupMemoryLength"Q"threadgroupMemoryOffset"Q"hasLodClamp"c"lodMinClamp"f"lodMaxClamp"f}] @ 31488 (size 2728)
  ivar _tileTextures : [128{MTLDebugFunctionArgument="isValid"c"hasBeenUsed"c"type"Q"object"@"baseLevel"Q"bufferLength"Q"bufferOffset"Q"bufferAttributeStride"Q"threadgroupMemoryLength"Q"threadgroupMemoryOffset"Q"hasLodClamp"c"lodMinClamp"f"lodMaxClamp"f}] @ 34216 (size 11264)
  ivar _tileSamplers : [16{MTLDebugFunctionArgument="isValid"c"hasBeenUsed"c"type"Q"object"@"baseLevel"Q"bufferLength"Q"bufferOffset"Q"bufferAttributeStride"Q"threadgroupMemoryLength"Q"threadgroupMemoryOffset"Q"hasLodClamp"c"lodMinClamp"f"lodMaxClamp"f}] @ 45480 (size 1408)
  ivar _threadgroupMemoryArguments : [31{MTLDebugFunctionArgument="isValid"c"hasBeenUsed"c"type"Q"object"@"baseLevel"Q"bufferLength"Q"bufferOffset"Q"bufferAttributeStride"Q"threadgroupMemoryLength"Q"threadgroupMemoryOffset"Q"hasLodClamp"c"lodMinClamp"f"lodMaxClamp"f}] @ 46888 (size 2728)
  ivar _objectBuffers : [31{MTLDebugFunctionArgument="isValid"c"hasBeenUsed"c"type"Q"object"@"baseLevel"Q"bufferLength"Q"bufferOffset"Q"bufferAttributeStride"Q"threadgroupMemoryLength"Q"threadgroupMemoryOffset"Q"hasLodClamp"c"lodMinClamp"f"lodMaxClamp"f}] @ 49616 (size 2728)
  ivar _objectTextures : [128{MTLDebugFunctionArgument="isValid"c"hasBeenUsed"c"type"Q"object"@"baseLevel"Q"bufferLength"Q"bufferOffset"Q"bufferAttributeStride"Q"threadgroupMemoryLength"Q"threadgroupMemoryOffset"Q"hasLodClamp"c"lodMinClamp"f"lodMaxClamp"f}] @ 52344 (size 11264)
  ivar _objectSamplers : [16{MTLDebugFunctionArgument="isValid"c"hasBeenUsed"c"type"Q"object"@"baseLevel"Q"bufferLength"Q"bufferOffset"Q"bufferAttributeStride"Q"threadgroupMemoryLength"Q"threadgroupMemoryOffset"Q"hasLodClamp"c"lodMinClamp"f"lodMaxClamp"f}] @ 63608 (size 1408)
  ivar _objectThreadgroupMemoryLengths : [31{MTLDebugFunctionArgument="isValid"c"hasBeenUsed"c"type"Q"object"@"baseLevel"Q"bufferLength"Q"bufferOffset"Q"bufferAttributeStride"Q"threadgroupMemoryLength"Q"threadgroupMemoryOffset"Q"hasLodClamp"c"lodMinClamp"f"lodMaxClamp"f}] @ 65016 (size 2728)
  ivar _meshBuffers : [31{MTLDebugFunctionArgument="isValid"c"hasBeenUsed"c"type"Q"object"@"baseLevel"Q"bufferLength"Q"bufferOffset"Q"bufferAttributeStride"Q"threadgroupMemoryLength"Q"threadgroupMemoryOffset"Q"hasLodClamp"c"lodMinClamp"f"lodMaxClamp"f}] @ 67744 (size 2728)
  ivar _meshTextures : [128{MTLDebugFunctionArgument="isValid"c"hasBeenUsed"c"type"Q"object"@"baseLevel"Q"bufferLength"Q"bufferOffset"Q"bufferAttributeStride"Q"threadgroupMemoryLength"Q"threadgroupMemoryOffset"Q"hasLodClamp"c"lodMinClamp"f"lodMaxClamp"f}] @ 70472 (size 11264)
  ivar _meshSamplers : [16{MTLDebugFunctionArgument="isValid"c"hasBeenUsed"c"type"Q"object"@"baseLevel"Q"bufferLength"Q"bufferOffset"Q"bufferAttributeStride"Q"threadgroupMemoryLength"Q"threadgroupMemoryOffset"Q"hasLodClamp"c"lodMinClamp"f"lodMaxClamp"f}] @ 81736 (size 1408)
  ivar _encoderState : I @ 83144 (size 4)
  ivar _unknownStoreActions : I @ 83148 (size 4)
  ivar _visibilityOffsets : ^v @ 83152 (size 8)
  ivar _viewports : {vector<MTLViewport, std::allocator<MTLViewport>>="__begin_"^{?}"__end_"^{?}"__end_cap_"{__compressed_pair<MTLViewport *, std::allocator<MTLViewport>>="__value_"^{?}}} @ 83160 (size 24)
  ivar _scissorRects : {vector<MTLScissorRect, std::allocator<MTLScissorRect>>="__begin_"^{?}"__end_"^{?}"__end_cap_"{__compressed_pair<MTLScissorRect *, std::allocator<MTLScissorRect>>="__value_"^{?}}} @ 83184 (size 24)
  ivar _amplificationMode : Q @ 83208 (size 8)
  ivar _amplificationValue : Q @ 83216 (size 8)
  ivar _vertexAmplificationCount : Q @ 83224 (size 8)
  ivar _updatedFences : {deque<id, std::allocator<id>>="__map_"{__split_buffer<id *, std::allocator<id *>>="__first_"^^@"__begin_"^^@"__end_"^^@"__end_cap_"{__compressed_pair<id **, std::allocator<id *>>="__value_"^^@}}"__start_"Q"__size_"{__compressed_pair<unsigned long, std::allocator<id>>="__value_"Q}} @ 83232 (size 48)
  ivar _storingRenderTargets : @"NSMutableSet" @ 83280 (size 8)
  ivar _commandBuffer : @"MTLDebugCommandBuffer" @ 83288 (size 8)
  ivar _maxVertexBuffers : Q @ 83296 (size 8)
  ivar _attachmentWriteMask : Q @ 83304 (size 8)
  ivar _objectThreadsPerTG : {?="width"Q"height"Q"depth"Q} @ 83312 (size 24)
  ivar _meshThreadsPerTG : {?="width"Q"height"Q"depth"Q} @ 83336 (size 24)
  ivar _allowsNullBufferBinds : c @ 83360 (size 1)
  ivar _lineWidth : f @ 83364 (size 4)
  ivar _depthBias : f @ 83368 (size 4)
  ivar _depthBiasSlopeScale : f @ 83372 (size 4)
  ivar _depthBiasClamp : f @ 83376 (size 4)
  ivar _frontStencilRef : I @ 83380 (size 4)
  ivar _backStencilRef : I @ 83384 (size 4)
  ivar _blendColorRed : f @ 83388 (size 4)
  ivar _blendColorGreen : f @ 83392 (size 4)
  ivar _blendColorBlue : f @ 83396 (size 4)
  ivar _blendColorAlpha : f @ 83400 (size 4)
  ivar _tessellationFactorScale : f @ 83404 (size 4)
  ivar _descriptor : @"MTLRenderPassDescriptor" @ 83408 (size 8)
  ivar _frontFacingWinding : Q @ 83416 (size 8)
  ivar _cullMode : Q @ 83424 (size 8)
  ivar _depthClipMode : Q @ 83432 (size 8)
  ivar _triangleFillMode : Q @ 83440 (size 8)
  ivar _renderPipelineState : @"<MTLRenderPipelineState>" @ 83448 (size 8)
  ivar _peakPerSampleStorage : Q @ 83456 (size 8)
  ivar _resolvedSampleCount : Q @ 83464 (size 8)
  ivar _depthStencilState : @"<MTLDepthStencilState>" @ 83472 (size 8)
  ivar _defaultDepthStencilDescriptor : @"MTLDepthStencilDescriptor" @ 83480 (size 8)
  ivar _visibilityResultMode : Q @ 83488 (size 8)
  ivar _visibilityResultOffset : Q @ 83496 (size 8)
  ivar _width : Q @ 83504 (size 8)
  ivar _height : Q @ 83512 (size 8)
  ivar _tessellationFactorBufferInstanceStride : Q @ 83520 (size 8)
  ivar _tessellationFactorBufferArgument : {MTLDebugFunctionArgument="isValid"c"hasBeenUsed"c"type"Q"object"@"baseLevel"Q"bufferLength"Q"bufferOffset"Q"bufferAttributeStride"Q"threadgroupMemoryLength"Q"threadgroupMemoryOffset"Q"hasLodClamp"c"lodMinClamp"f"lodMaxClamp"f} @ 83528 (size 88)
  property attachmentWriteMask : TQ,R,N,V_attachmentWriteMask
  property descriptor : T@"MTLRenderPassDescriptor",R,C,N,V_descriptor
  property viewports : T^v,R,N
  property scissorRects : T^v,R,N
  property viewport : T{?=dddddd},R,N
  property scissorRect : T{?=QQQQ},R,N
  property frontFacingWinding : TQ,R,N,V_frontFacingWinding
  property cullMode : TQ,R,N,V_cullMode
  property depthClipMode : TQ,R,N,V_depthClipMode
  property lineWidth : Tf,R,N,V_lineWidth
  property depthBias : Tf,R,N,V_depthBias
  property depthBiasSlopeScale : Tf,R,N,V_depthBiasSlopeScale
  property depthBiasClamp : Tf,R,N,V_depthBiasClamp
  property triangleFillMode : TQ,R,N,V_triangleFillMode
  property renderPipelineState : T@"<MTLRenderPipelineState>",R,N,V_renderPipelineState
  property peakPerSampleStorage : TQ,R,N,V_peakPerSampleStorage
  property resolvedSampleCount : TQ,R,N,V_resolvedSampleCount
  property depthStencilState : T@"<MTLDepthStencilState>",R,N,V_depthStencilState
  property defaultDepthStencilDescriptor : T@"MTLDepthStencilDescriptor",R,N,V_defaultDepthStencilDescriptor
  property frontStencilRef : TI,R,N,V_frontStencilRef
  property backStencilRef : TI,R,N,V_backStencilRef
  property visibilityResultMode : TQ,R,N,V_visibilityResultMode
  property visibilityResultOffset : TQ,R,N,V_visibilityResultOffset
  property blendColorRed : Tf,R,N,V_blendColorRed
  property blendColorGreen : Tf,R,N,V_blendColorGreen
  property blendColorBlue : Tf,R,N,V_blendColorBlue
  property blendColorAlpha : Tf,R,N,V_blendColorAlpha
  property width : TQ,R,V_width
  property height : TQ,R,V_height
  property tessellationFactorBufferArgument : T{MTLDebugFunctionArgument=ccQ@QQQQQQcff},R,N,V_tessellationFactorBufferArgument
  property tessellationFactorBufferInstanceStride : TQ,R,N,V_tessellationFactorBufferInstanceStride
  property tessellationFactorScale : Tf,R,N,V_tessellationFactorScale
  instance methods (224):
    - dealloc  : v16@0:8  imp=0x7ff8027ba5ce
    - description  : @16@0:8  imp=0x7ff8027bb89b
    - .cxx_destruct  : v16@0:8  imp=0x7ff8027d534d
    - .cxx_construct  : @16@0:8  imp=0x7ff8027d53a6
    - _init  : v16@0:8  imp=0x7ff8027b9f47
    - blendColorGreen  : f16@0:8  imp=0x7ff8027d528e
    - frontStencilRef  : I16@0:8  imp=0x7ff8027d523a
    - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8027ccab3
    - setScissorRect:  : v48@0:8{?=QQQQ}16  imp=0x7ff8027c73b3
    - setTileSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027c2700
    - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8027bc558
    - useHeap:stages:  : v32@0:8@16Q24  imp=0x7ff8027c60ad
    - blendColorAlpha  : f16@0:8  imp=0x7ff8027d52b2
    - enumerateTileBuffersUsingBlock:  : v24@0:8@?16  imp=0x7ff8027b9565
    - setMeshSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027d04e3
    - setVisibilityResultMode:offset:  : v32@0:8Q16Q24  imp=0x7ff8027c903a
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ff8027c61f9
    - _dispatchThreadsPerTile:inRegion:withRenderTargetArrayIndex:  : v56@0:8{?=QQQ}16^{?={?=QQQ}{?=QQQ}}40^I48  imp=0x7ff8027c5290
    - _setDefaults  : v16@0:8  imp=0x7ff8027b95bd
    - _validateAllFunctionArguments:  : v24@0:8^{_MTLMessageContext=q*I@q@*}16  imp=0x7ff8027cb765
    - _validateDispatchThreadsPerTile:context:  : v48@0:8{?=QQQ}16^{_MTLMessageContext=q*I@q@*}40  imp=0x7ff8027c3232
    - attachmentWriteMask  : Q16@0:8  imp=0x7ff8027d5137
    - backStencilRef  : I16@0:8  imp=0x7ff8027d524a
    - blendColorBlue  : f16@0:8  imp=0x7ff8027d52a0
    - blendColorRed  : f16@0:8  imp=0x7ff8027d527c
    - cullMode  : Q16@0:8  imp=0x7ff8027d516a
    - defaultDepthStencilDescriptor  : @16@0:8  imp=0x7ff8027d5229
    - depthBias  : f16@0:8  imp=0x7ff8027d519e
    - depthBiasClamp  : f16@0:8  imp=0x7ff8027d51c2
    - depthBiasSlopeScale  : f16@0:8  imp=0x7ff8027d51b0
    - depthClipMode  : Q16@0:8  imp=0x7ff8027d517b
    - depthStencilState  : @16@0:8  imp=0x7ff8027d5218
    - descriptor  : @16@0:8  imp=0x7ff8027d5148
    - dispatchThreadsPerTile:  : v40@0:8{?=QQQ}16  imp=0x7ff8027c31b4
    - dispatchThreadsPerTile:inRegion:  : v88@0:8{?=QQQ}16{?={?=QQQ}{?=QQQ}}40  imp=0x7ff8027c31ca
    - dispatchThreadsPerTile:inRegion:withRenderTargetArrayIndex:  : v92@0:8{?=QQQ}16{?={?=QQQ}{?=QQQ}}40I88  imp=0x7ff8027c31fc
    - drawIndexedPatches:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v72@0:8Q16@24Q32@40Q48@56Q64  imp=0x7ff8027d29f2
    - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:  : v88@0:8Q16Q24Q32@40Q48@56Q64Q72Q80  imp=0x7ff8027d277a
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:  : v56@0:8Q16Q24Q32@40Q48  imp=0x7ff8027cbeb4
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:  : v64@0:8Q16Q24Q32@40Q48Q56  imp=0x7ff8027cbe02
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ff8027cc0cd
    - drawIndexedPrimitives:indexType:indexBuffer:indexBufferOffset:indirectBuffer:indirectBufferOffset:  : v64@0:8Q16Q24@32Q40@48Q56  imp=0x7ff8027cc5e9
    - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ff8027d1019
    - drawMeshThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v80@0:8@16Q24{?=QQQ}32{?=QQQ}56  imp=0x7ff8027d1153
    - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ff8027d10b6
    - drawPatches:patchIndexBuffer:patchIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v56@0:8Q16@24Q32@40Q48  imp=0x7ff8027d2578
    - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:  : v72@0:8Q16Q24Q32@40Q48Q56Q64  imp=0x7ff8027d1f58
    - drawPrimitives:indirectBuffer:indirectBufferOffset:  : v40@0:8Q16@24Q32  imp=0x7ff8027cc332
    - drawPrimitives:vertexStart:vertexCount:  : v40@0:8Q16Q24Q32  imp=0x7ff8027cbbcf
    - drawPrimitives:vertexStart:vertexCount:instanceCount:  : v48@0:8Q16Q24Q32Q40  imp=0x7ff8027cbb5d
    - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ff8027cbf67
    - enableNullBufferBinds:  : v20@0:8c16  imp=0x7ff8027d5006
    - endEncoding  : v16@0:8  imp=0x7ff8027d1baf
    - endEncodingAndRetrieveProgramAddressTable  : @16@0:8  imp=0x7ff8027d1bea
    - endEncoding_private  : v16@0:8  imp=0x7ff8027d150b
    - enumerateFragmentBuffersUsingBlock:  : v24@0:8@?16  imp=0x7ff8027b9523
    - enumerateFragmentSamplersUsingBlock:  : v24@0:8@?16  imp=0x7ff8027b954f
    - enumerateFragmentTexturesUsingBlock:  : v24@0:8@?16  imp=0x7ff8027b9539
    - enumerateThreadgroupMemoryUsingBlock:  : v24@0:8@?16  imp=0x7ff8027b95a7
    - enumerateTileSamplersUsingBlock:  : v24@0:8@?16  imp=0x7ff8027b9591
    - enumerateTileTexturesUsingBlock:  : v24@0:8@?16  imp=0x7ff8027b957b
    - enumerateVertexBuffersUsingBlock:  : v24@0:8@?16  imp=0x7ff8027b94d3
    - enumerateVertexSamplersUsingBlock:  : v24@0:8@?16  imp=0x7ff8027b950d
    - enumerateVertexTexturesUsingBlock:  : v24@0:8@?16  imp=0x7ff8027b94f7
    - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff8027d354b
    - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff8027d33e4
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff8027ba747
    - frontFacingWinding  : Q16@0:8  imp=0x7ff8027d5159
    - height  : Q16@0:8  imp=0x7ff8027d52d5
    - initWithRenderCommandEncoder:parallelRenderCommandEncoder:descriptor:  : @40@0:8@16@24@32  imp=0x7ff8027b9eb6
    - initWithRenderCommandEncoder:parent:descriptor:  : @40@0:8@16@24@32  imp=0x7ff8027b9e32
    - lineWidth  : f16@0:8  imp=0x7ff8027d518c
    - memoryBarrierWithResources:count:afterStages:beforeStages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ff8027d2f64
    - memoryBarrierWithScope:afterStages:beforeStages:  : v40@0:8Q16Q24Q32  imp=0x7ff8027d2d11
    - peakPerSampleStorage  : Q16@0:8  imp=0x7ff8027d51f6
    - renderPipelineState  : @16@0:8  imp=0x7ff8027d51e5
    - resolvedSampleCount  : Q16@0:8  imp=0x7ff8027d5207
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ff8027d35e8
    - scissorRect  : {?=QQQQ}16@0:8  imp=0x7ff8027b94a0
    - scissorRects  : ^v16@0:8  imp=0x7ff8027b9455
    - setAccelerationStructure:atBufferIndex:maxBuffers:buffers:buffersLength:stage:  : v64@0:8@16Q24Q32^{MTLDebugFunctionArgument=ccQ@QQQQQQcff}40Q48Q56  imp=0x7ff8027d4b9f
    - setBlendColorRed:green:blue:alpha:  : v32@0:8f16f20f24f28  imp=0x7ff8027c93c5
    - setColorResolveTexture:slice:depthPlane:level:atIndex:  : v56@0:8@16Q24Q32Q40Q48  imp=0x7ff8027c95d7
    - setColorResolveTexture:slice:depthPlane:level:yInvert:atIndex:  : v60@0:8@16Q24Q32Q40c48Q52  imp=0x7ff8027c97ab
    - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ff8027c884b
    - setColorStoreActionOptions:atIndex:  : v32@0:8Q16Q24  imp=0x7ff8027c8d14
    - setCullMode:  : v24@0:8Q16  imp=0x7ff8027c6d7d
    - setDepthBias:slopeScale:clamp:  : v28@0:8f16f20f24  imp=0x7ff8027c71f0
    - setDepthClipMode:  : v24@0:8Q16  imp=0x7ff8027c6ed7
    - setDepthResolveTexture:slice:depthPlane:level:  : v48@0:8@16Q24Q32Q40  imp=0x7ff8027c9982
    - setDepthResolveTexture:slice:depthPlane:level:yInvert:  : v52@0:8@16Q24Q32Q40c48  imp=0x7ff8027c9b28
    - setDepthStencilState:  : v24@0:8@16  imp=0x7ff8027c8073
    - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ff8027c89bf
    - setDepthStoreActionOptions:  : v24@0:8Q16  imp=0x7ff8027c8e88
    - setFragmentAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8027d4e14
    - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8027beabc
    - setFragmentBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff8027bedff
    - setFragmentBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff8027bf098
    - setFragmentBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff8027be8bb
    - setFragmentIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8027d49ed
    - setFragmentIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027d4a51
    - setFragmentSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027bfc1e
    - setFragmentSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ff8027c0276
    - setFragmentSamplerState:lodMinClamp:lodMaxClamp:lodBias:atIndex:  : v44@0:8@16f24f28f32Q36  imp=0x7ff8027c057f
    - setFragmentSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ff8027c0892
    - setFragmentSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027bfeca
    - setFragmentTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027bf543
    - setFragmentTexture:atTextureIndex:samplerState:atSamplerIndex:  : v48@0:8@16Q24@32Q40  imp=0x7ff8027c0cae
    - setFragmentTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027bf828
    - setFragmentVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8027d3f34
    - setFragmentVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027d3f98
    - setFrontFacingWinding:  : v24@0:8Q16  imp=0x7ff8027c6c23
    - setIntersectionFunctionTable:atBufferIndex:maxBuffers:buffers:buffersLength:stage:  : v64@0:8@16Q24Q32^{MTLDebugFunctionArgument=ccQ@QQQQQQcff}40Q48Q56  imp=0x7ff8027d4298
    - setIntersectionFunctionTables:withBufferRange:maxBuffers:buffers:buffersLength:stage:  : v72@0:8r^@16{_NSRange=QQ}24Q40^{MTLDebugFunctionArgument=ccQ@QQQQQQcff}48Q56Q64  imp=0x7ff8027d4594
    - setLineWidth:  : v20@0:8f16  imp=0x7ff8027c7054
    - setMeshAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8027d4fd6
    - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8027cefeb
    - setMeshBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff8027cf36c
    - setMeshBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff8027cf637
    - setMeshBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff8027cedbb
    - setMeshIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8027d4f71
    - setMeshIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027d4fa1
    - setMeshSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027d0229
    - setMeshSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ff8027d08c1
    - setMeshSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ff8027d0bd8
    - setMeshTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027cfb0b
    - setMeshTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027cfdfe
    - setMeshVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8027d41bf
    - setMeshVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027d4223
    - setObjectAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8027d4f41
    - setObjectBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff8027cce34
    - setObjectBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff8027cd0ff
    - setObjectBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff8027cc883
    - setObjectIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8027d4edc
    - setObjectIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027d4f0c
    - setObjectSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027cdcf4
    - setObjectSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ff8027ce38c
    - setObjectSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ff8027ce6a3
    - setObjectSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027cdfae
    - setObjectTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027cd5d6
    - setObjectTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027cd8c9
    - setObjectThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ff8027ceae4
    - setObjectVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8027d40e6
    - setObjectVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027d414a
    - setRenderPipelineState:  : v24@0:8@16  imp=0x7ff8027bbe11
    - setScissorRects:count:  : v32@0:8r^{?=QQQQ}16Q24  imp=0x7ff8027c767b
    - setStencilFrontReferenceValue:backReferenceValue:  : v24@0:8I16I20  imp=0x7ff8027c83be
    - setStencilReferenceValue:  : v20@0:8I16  imp=0x7ff8027c8264
    - setStencilResolveTexture:slice:depthPlane:level:  : v48@0:8@16Q24Q32Q40  imp=0x7ff8027c9ce0
    - setStencilResolveTexture:slice:depthPlane:level:yInvert:  : v52@0:8@16Q24Q32Q40c48  imp=0x7ff8027c9e86
    - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ff8027c8a98
    - setStencilStoreActionOptions:  : v24@0:8Q16  imp=0x7ff8027c8f61
    - setTessellationFactorBuffer:offset:instanceStride:  : v40@0:8@16Q24Q32  imp=0x7ff8027d1c25
    - setTessellationFactorScale:  : v20@0:8f16  imp=0x7ff8027d1ebc
    - setThreadgroupMemoryLength:offset:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ff8027c5412
    - setTileAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8027d4e78
    - setTileBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8027c1366
    - setTileBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff8027c169c
    - setTileBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff8027c193e
    - setTileBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff8027c116f
    - setTileIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8027d4ac6
    - setTileIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027d4b2a
    - setTileSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027c2461
    - setTileSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ff8027c2aa5
    - setTileSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ff8027c2da1
    - setTileTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027c1e17
    - setTileTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027c20b9
    - setTileVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8027d400d
    - setTileVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027d4071
    - setTransformFeedbackState:  : v24@0:8Q16  imp=0x7ff8027c792e
    - setTriangleFillMode:  : v24@0:8Q16  imp=0x7ff8027c7f14
    - setTriangleFrontFillMode:backFillMode:  : v32@0:8Q16Q24  imp=0x7ff8027c7e05
    - setVertexAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8027d4de4
    - setVertexAmplificationCount:viewMappings:  : v32@0:8Q16r^{?=II}24  imp=0x7ff8027c7c2f
    - setVertexAmplificationMode:value:  : v32@0:8Q16Q24  imp=0x7ff8027c79de
    - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff8027bc574
    - setVertexBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff8027bc8fd
    - setVertexBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ff8027bc919
    - setVertexBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ff8027bcc89
    - setVertexBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff8027bcbd3
    - setVertexBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff8027bc2b4
    - setVertexBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ff8027bc2d0
    - setVertexIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8027d4988
    - setVertexIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027d49b8
    - setVertexSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027bd82b
    - setVertexSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ff8027bde83
    - setVertexSamplerState:lodMinClamp:lodMaxClamp:lodBias:atIndex:  : v44@0:8@16f24f28f32Q36  imp=0x7ff8027be18c
    - setVertexSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ff8027be49f
    - setVertexSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027bdad7
    - setVertexTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027bd166
    - setVertexTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027bd435
    - setVertexVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8027d3ecf
    - setVertexVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027d3eff
    - setViewport:  : v64@0:8{?=dddddd}16  imp=0x7ff8027c655a
    - setViewports:count:  : v32@0:8r^{?=dddddd}16Q24  imp=0x7ff8027c6952
    - setVisibleFunctionTable:atBufferIndex:maxBuffers:buffers:buffersLength:stage:  : v64@0:8@16Q24Q32^{MTLDebugFunctionArgument=ccQ@QQQQQQcff}40Q48Q56  imp=0x7ff8027d37b0
    - setVisibleFunctionTables:withBufferRange:maxBuffers:buffers:buffersLength:stage:  : v72@0:8r^@16{_NSRange=QQ}24Q40^{MTLDebugFunctionArgument=ccQ@QQQQQQcff}48Q56Q64  imp=0x7ff8027d3a94
    - tessellationFactorBufferArgument  : {MTLDebugFunctionArgument=ccQ@QQQQQQcff}16@0:8  imp=0x7ff8027d52e6
    - tessellationFactorBufferInstanceStride  : Q16@0:8  imp=0x7ff8027d532a
    - tessellationFactorScale  : f16@0:8  imp=0x7ff8027d533b
    - textureBarrier  : v16@0:8  imp=0x7ff8027d2c8e
    - triangleFillMode  : Q16@0:8  imp=0x7ff8027d51d4
    - updateFence:afterStages:  : v32@0:8@16Q24  imp=0x7ff8027d12e1
    - updatePipelineData  : v16@0:8  imp=0x7ff8027ca03e
    - useHeap:  : v24@0:8@16  imp=0x7ff8027c6030
    - useHeaps:count:stages:  : v40@0:8r^@16Q24Q32  imp=0x7ff8027c6383
    - useResidencySet:  : v24@0:8@16  imp=0x7ff8027d5084
    - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff8027d50cb
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ff8027c576b
    - useResource:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ff8027c59a2
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ff8027c5b75
    - useResources:count:usage:stages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ff8027c5d6e
    - validateCommonDrawErrors:  : v24@0:8Q16  imp=0x7ff8027ca6e4
    - validateCommonDrawErrors:instanceCount:baseInstance:maxVertexID:  : v48@0:8Q16Q24Q32Q40  imp=0x7ff8027ca0b4
    - validateDrawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:function:  : v72@0:8Q16Q24Q32@40Q48Q56r*64  imp=0x7ff8027cbc3e
    - validateDrawPrimitives:vertexStart:vertexCount:instanceCount:function:  : v56@0:8Q16Q24Q32Q40r*48  imp=0x7ff8027cb9f2
    - validateFramebufferWithRenderPipelineState:context:  : v32@0:8@16^{_MTLMessageContext=q*I@q@*}24  imp=0x7ff8027bb8af
    - validateFunctionTableUseResource:stages:context:selectorName:  : v48@0:8@16Q24^{_MTLMessageContext=q*I@q@*}32@40  imp=0x7ff8027c58cc
    - viewport  : {?=dddddd}16@0:8  imp=0x7ff8027b9465
    - viewports  : ^v16@0:8  imp=0x7ff8027b9445
    - visibilityResultMode  : Q16@0:8  imp=0x7ff8027d525a
    - visibilityResultOffset  : Q16@0:8  imp=0x7ff8027d526b
    - waitForFence:beforeStages:  : v32@0:8@16Q24  imp=0x7ff8027d139f
    - width  : Q16@0:8  imp=0x7ff8027d52c4

## MTLDebugRenderPipelineState : MTLToolsRenderPipelineState

- address: 0x7ff843af2600  ro: 0x7ff8403b1768
- instance size: 760  ivar start: 40  flags: 0x0
  ivar _maxVertexCount : Q @ 40 (size 8)
  ivar _maxInstanceCount : Q @ 48 (size 8)
  ivar _maxPatchCount : Q @ 56 (size 8)
  ivar _rasterSampleCount : Q @ 64 (size 8)
  ivar _colorPixelFormat : [8Q] @ 72 (size 64)
  ivar _depthPixelFormat : Q @ 136 (size 8)
  ivar _stencilPixelFormat : Q @ 144 (size 8)
  ivar _vertexDescriptorLayoutCount : Q @ 152 (size 8)
  ivar _vertexDescriptorLayouts : [31{?="bufferIndex"Q"bufferStride"Q}] @ 160 (size 496)
  ivar _threadgroupSizeMatchesTileSize : c @ 656 (size 1)
  ivar _debugEmulationObjectShaderPSO : @"MTLDebugComputePipelineState" @ 664 (size 8)
  ivar _debugEmulationObjectPrefixSumPSO : @"MTLDebugComputePipelineState" @ 672 (size 8)
  ivar _debugEmulationNoObjectPrefixSumPSO : @"MTLDebugComputePipelineState" @ 680 (size 8)
  ivar _debugEmulationMeshShaderPSO : @"MTLDebugComputePipelineState" @ 688 (size 8)
  ivar _debugEmulationMeshPrefixSum1PSO : @"MTLDebugComputePipelineState" @ 696 (size 8)
  ivar _debugEmulationMeshPrefixSum2PSO : @"MTLDebugComputePipelineState" @ 704 (size 8)
  ivar _debugEmulationMeshPrefixSum3PSO : @"MTLDebugComputePipelineState" @ 712 (size 8)
  ivar _attachmentWriteMask : Q @ 720 (size 8)
  ivar _descriptor : @"MTLRenderPipelineDescriptor" @ 728 (size 8)
  ivar _reflection : @"MTLRenderPipelineReflection" @ 736 (size 8)
  ivar _tileDescriptor : @"MTLTileRenderPipelineDescriptor" @ 744 (size 8)
  ivar _meshDescriptor : @"MTLMeshRenderPipelineDescriptor" @ 752 (size 8)
  property rasterizationEnabled : Tc,R,N
  property descriptor : T@"MTLRenderPipelineDescriptor",R,N,V_descriptor
  property reflection : T@"MTLRenderPipelineReflection",R,N,V_reflection
  property attachmentWriteMask : TQ,R,N,V_attachmentWriteMask
  property tileDescriptor : T@"MTLTileRenderPipelineDescriptor",R,N,V_tileDescriptor
  property meshShaderPipeline : Tc,R,GisMeshShaderPipeline
  property meshDescriptor : T@"MTLMeshRenderPipelineDescriptor",R,N,V_meshDescriptor
  property shaderValidation : Tq,R,N
  property shaderValidationState : Tq,R,N
  instance methods (59):
    - dealloc  : v16@0:8  imp=0x7ff8027e6400
    - description  : @16@0:8  imp=0x7ff8027e6979
    - tileFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ff8027e7af4
    - meshFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ff8027e7b28
    - _findMasterStruct:includeImageBlockData:  : @28@0:8@16B24  imp=0x7ff8027e6191
    - _updateCachedMeshPipelineState  : v16@0:8  imp=0x7ff8027e8279
    - _updateCachedPipelineState  : v16@0:8  imp=0x7ff8027e650e
    - _updateCachedTilePipelineState  : v16@0:8  imp=0x7ff8027e60e7
    - _validateThreadgroupSize:stage:context:  : v40@0:8r^{?=QQQ}16Q24^{_MTLMessageContext=q*I@q@*}32  imp=0x7ff8027e83cf
    - attachmentWriteMask  : Q16@0:8  imp=0x7ff8027e885a
    - descriptor  : @16@0:8  imp=0x7ff8027e886b
    - emulationMeshPrefixSum1PSO  : @16@0:8  imp=0x7ff8027e86d1
    - emulationMeshPrefixSum2PSO  : @16@0:8  imp=0x7ff8027e86e2
    - emulationMeshPrefixSum3PSO  : @16@0:8  imp=0x7ff8027e86f3
    - emulationMeshShaderPSO  : @16@0:8  imp=0x7ff8027e8640
    - emulationNoObjectPrefixSumPSO  : @16@0:8  imp=0x7ff8027e862f
    - emulationObjectPrefixSumPSO  : @16@0:8  imp=0x7ff8027e861e
    - emulationObjectShaderPSO  : @16@0:8  imp=0x7ff8027e858d
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff8027e68f0
    - fragmentFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ff8027e7ada
    - functionHandleToDebugFunctionHandle:parentFunction:stage:  : @40@0:8@16@24Q32  imp=0x7ff8027e78b7
    - functionHandleWithFunction:stage:  : @32@0:8@16Q24  imp=0x7ff8027e7b42
    - functionHandleWithFunction:stage:selector:  : @40@0:8@16Q24:32  imp=0x7ff8027e7a15
    - initWithPipelineState:reflection:parent:descriptor:  : @48@0:8@16@24@32@40  imp=0x7ff8027e5ca4
    - initWithPipelineState:reflection:parent:meshDescriptor:  : @48@0:8@16@24@32@40  imp=0x7ff8027e7eda
    - initWithPipelineState:reflection:parent:tileDescriptor:  : @48@0:8@16@24@32@40  imp=0x7ff8027e6032
    - isAncestorOf:  : B24@0:8@16  imp=0x7ff8027e698d
    - isImageBlockLayoutInputCompatibleWithOutputOf:  : B24@0:8@16  imp=0x7ff8027e6334
    - isMeshShaderPipeline  : c16@0:8  imp=0x7ff8027e7e99
    - meshDescriptor  : @16@0:8  imp=0x7ff8027e889e
    - newFragmentIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff8027e7d1d
    - newIntersectionFunctionTableWithDescriptor:stage:  : @32@0:8@16Q24  imp=0x7ff8027e7d85
    - newIntersectionFunctionTableWithDescriptor:withStage:selector:  : @40@0:8@16Q24:32  imp=0x7ff8027e7c3e
    - newMeshIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff8027e7d6b
    - newObjectIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff8027e7d51
    - newRenderPipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ff8027e708c
    - newRenderPipelineStateWithAdditionalBinaryFunctions:fragmentAdditionalBinaryFunctions:error:  : @40@0:8@16@24^@32  imp=0x7ff8027e6ce9
    - newTileIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff8027e7d37
    - newTileRenderPipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ff8027e6f27
    - newVertexIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff8027e7d03
    - newVisibleFunctionTableFromFragmentStageWithDescriptor:  : @24@0:8@16  imp=0x7ff8027e7737
    - newVisibleFunctionTableFromMeshStageWithDescriptor:  : @24@0:8@16  imp=0x7ff8027e7785
    - newVisibleFunctionTableFromObjectStageWithDescriptor:  : @24@0:8@16  imp=0x7ff8027e776b
    - newVisibleFunctionTableFromTileStageWithDescriptor:  : @24@0:8@16  imp=0x7ff8027e7751
    - newVisibleFunctionTableFromVertexStageWithDescriptor:  : @24@0:8@16  imp=0x7ff8027e771d
    - newVisibleFunctionTableWithDescriptor:stage:  : @32@0:8@16Q24  imp=0x7ff8027e779f
    - newVisibleFunctionTableWithDescriptor:stage:selector:  : @40@0:8@16Q24:32  imp=0x7ff8027e7626
    - objectFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ff8027e7b0e
    - outputImageBlockData  : @16@0:8  imp=0x7ff8027e6281
    - rasterizationEnabled  : c16@0:8  imp=0x7ff8027e64d6
    - reflection  : @16@0:8  imp=0x7ff8027e887c
    - setEmulationMeshShaderPSO:  : v24@0:8@16  imp=0x7ff8027e8651
    - setEmulationObjectShaderPSO:  : v24@0:8@16  imp=0x7ff8027e859e
    - shaderValidation  : q16@0:8  imp=0x7ff8027e8704
    - shaderValidationState  : q16@0:8  imp=0x7ff8027e87af
    - tileDescriptor  : @16@0:8  imp=0x7ff8027e888d
    - validateBinaryFunctions:stage:  : @32@0:8@16Q24  imp=0x7ff8027e6aa8
    - validateHandleForSetFunction:  : v24@0:8@16  imp=0x7ff8027e6a25
    - vertexFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ff8027e7ac0

## MTLDebugRenderTargetAttachmentInfo : NSObject

- address: 0x7ff843af5328  ro: 0x7ff8403ac030
- instance size: 88  ivar start: 8  flags: 0x10
  ivar _attachmentTexture : @"<MTLTexture>" @ 8 (size 8)
  ivar _baseResolveTexture : @"<MTLTexture>" @ 16 (size 8)
  ivar _baseTexture : @"<MTLTexture>" @ 24 (size 8)
  ivar _renderTargetArrayLength : Q @ 32 (size 8)
  ivar _baseLevelOffset : Q @ 40 (size 8)
  ivar _resolveLevelOffset : Q @ 48 (size 8)
  ivar _baseSliceRangeOffset : {_NSRange="location"Q"length"Q} @ 56 (size 16)
  ivar _resolveSliceRangeOffset : {_NSRange="location"Q"length"Q} @ 72 (size 16)
  property attachmentTexture : T@"<MTLTexture>",R,N,V_attachmentTexture
  property baseResolveTexture : T@"<MTLTexture>",R,N,V_baseResolveTexture
  property baseTexture : T@"<MTLTexture>",R,N,V_baseTexture
  property renderTargetArrayLength : TQ,R,N,V_renderTargetArrayLength
  property baseLevelOffset : TQ,R,N,V_baseLevelOffset
  property resolveLevelOffset : TQ,R,N,V_resolveLevelOffset
  property baseSliceRangeOffset : T{_NSRange=QQ},R,N,V_baseSliceRangeOffset
  property resolveSliceRangeOffset : T{_NSRange=QQ},R,N,V_resolveSliceRangeOffset
  instance methods (12):
    - hash  : Q16@0:8  imp=0x7ff8027b8c93
    - isEqual:  : c24@0:8@16  imp=0x7ff8027b8ca1
    - baseLevelOffset  : Q16@0:8  imp=0x7ff8027b8d35
    - attachmentTexture  : @16@0:8  imp=0x7ff8027b8d0d
    - baseResolveTexture  : @16@0:8  imp=0x7ff8027b8d17
    - baseSliceRangeOffset  : {_NSRange=QQ}16@0:8  imp=0x7ff8027b8d49
    - baseTexture  : @16@0:8  imp=0x7ff8027b8d21
    - initWithDesc:renderTargetArrayLength:  : @32@0:8r^{MTLRenderPassAttachmentDescriptorPrivate=@QQQQQQ{?=dddd}dIQ@QQQQQQc}16Q24  imp=0x7ff8027b8980
    - intersectsTexture:  : Q24@0:8@16  imp=0x7ff8027b8b04
    - renderTargetArrayLength  : Q16@0:8  imp=0x7ff8027b8d2b
    - resolveLevelOffset  : Q16@0:8  imp=0x7ff8027b8d3f
    - resolveSliceRangeOffset  : {_NSRange=QQ}16@0:8  imp=0x7ff8027b8d57

## MTLDebugResidencySet : MTLToolsResidencySet

- address: 0x7ff843af3de8  ro: 0x7ff8403917f8
- instance size: 76  ivar start: 72  flags: 0x0
  ivar _accessStatus : {atomic<unsigned int>="__a_"{__cxx_atomic_impl<unsigned int, std::__cxx_atomic_base_impl<unsigned int>>="__a_value"AI}} @ 72 (size 4)
  instance methods (24):
    - allocationCount  : Q16@0:8  imp=0x7ff80273c418
    - addAllocation:  : v24@0:8@16  imp=0x7ff80273c1f5
    - addAllocations:count:  : v32@0:8r^@16Q24  imp=0x7ff80273bffc
    - allAllocations  : @16@0:8  imp=0x7ff80273c515
    - allCommittedAllocations  : @16@0:8  imp=0x7ff80273c58d
    - allocatedSize  : Q16@0:8  imp=0x7ff80273bdd7
    - clearWriteBit  : v16@0:8  imp=0x7ff80273c8be
    - commit  : v16@0:8  imp=0x7ff80273bede
    - containsAllocation:  : c24@0:8@16  imp=0x7ff80273c490
    - currentGeneration  : Q16@0:8  imp=0x7ff80273c687
    - endResidency  : v16@0:8  imp=0x7ff80273be4f
    - expiredGeneration  : Q16@0:8  imp=0x7ff80273c798
    - generationForAllocation:  : Q24@0:8@16  imp=0x7ff80273c605
    - initWithResidencySet:device:  : @32@0:8@16@24  imp=0x7ff80273bccc
    - removeAllAllocations  : v16@0:8  imp=0x7ff80273c389
    - removeAllocation:  : v24@0:8@16  imp=0x7ff80273c2ca
    - removeAllocations:count:  : v32@0:8r^@16Q24  imp=0x7ff80273c10c
    - requestResidency  : v16@0:8  imp=0x7ff80273bf6d
    - setCurrentGeneration:  : v24@0:8Q16  imp=0x7ff80273c6ff
    - setExpiredGeneration:  : v24@0:8Q16  imp=0x7ff80273c810
    - setWriteBit  : v16@0:8  imp=0x7ff80273c8a9
    - validateAllocation:  : v24@0:8@16  imp=0x7ff80273bd94
    - validateHeap:  : v24@0:8@16  imp=0x7ff80273bd0c
    - validateResource:  : v24@0:8@16  imp=0x7ff80273bd34

## MTLDebugResource : NSObject

- address: 0x7ff843af2628  ro: 0x7ff8403aec70
- instance size: 16  ivar start: 8  flags: 0x0
  ivar _baseObject : @ @ 8 (size 8)
  property baseObject : T@,R,V_baseObject
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (5):
    - baseObject  : @16@0:8  imp=0x7ff8027d7e35
    - doesAliasAllResources:count:  : c32@0:8r^@16Q24  imp=0x7ff8027d7a13
    - doesAliasAnyResources:count:  : c32@0:8r^@16Q24  imp=0x7ff8027d7c24
    - doesAliasResource:  : c24@0:8@16  imp=0x7ff8027d78f5
    - initWithBaseObject:  : @24@0:8@16  imp=0x7ff8027d78b8

## MTLDebugResourceStateCommandEncoder : MTLToolsResourceStateCommandEncoder

- address: 0x7ff843af4658  ro: 0x7ff84039a7a8
- instance size: 104  ivar start: 52  flags: 0x4
  ivar canDealloc : c @ 52 (size 1)
  ivar canEndEncoding : c @ 53 (size 1)
  ivar hasEndedEncoding : c @ 54 (size 1)
  ivar updatedFences : {deque<id, std::allocator<id>>="__map_"{__split_buffer<id *, std::allocator<id *>>="__first_"^^@"__begin_"^^@"__end_"^^@"__end_cap_"{__compressed_pair<id **, std::allocator<id *>>="__value_"^^@}}"__start_"Q"__size_"{__compressed_pair<unsigned long, std::allocator<id>>="__value_"Q}} @ 56 (size 48)
  instance methods (15):
    - dealloc  : v16@0:8  imp=0x7ff80276f555
    - .cxx_destruct  : v16@0:8  imp=0x7ff8027706c8
    - .cxx_construct  : @16@0:8  imp=0x7ff8027706d9
    - updateTextureMappings:mode:regions:mipLevels:slices:numRegions:  : v64@0:8@16Q24r^{?={?=QQQ}{?=QQQ}}32r^Q40r^Q48Q56  imp=0x7ff80276f9b0
    - _setDefaults  : v16@0:8  imp=0x7ff80276f3f0
    - checkEncoderState  : c16@0:8  imp=0x7ff80276f663
    - endEncoding  : v16@0:8  imp=0x7ff802770650
    - initWithResourceStateCommandEncoder:commandBuffer:descriptor:  : @40@0:8@16@24@32  imp=0x7ff80276f48b
    - moveTextureMappingsFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v136@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112  imp=0x7ff80276fe4e
    - updateFence:  : v24@0:8@16  imp=0x7ff8027704b4
    - updateTextureMapping:mode:indirectBuffer:indirectBufferOffset:  : v48@0:8@16Q24@32Q40  imp=0x7ff80276fd2f
    - updateTextureMapping:mode:region:mipLevel:slice:  : v96@0:8@16Q24{?={?=QQQ}{?=QQQ}}32Q80Q88  imp=0x7ff80276fb91
    - validateSparseTextureMappingMode:  : v24@0:8Q16  imp=0x7ff80276f679
    - validateTextureAccess:region:mipLevel:slice:  : v88@0:8@16{?={?=QQQ}{?=QQQ}}24Q72Q80  imp=0x7ff80276f68e
    - waitForFence:  : v24@0:8@16  imp=0x7ff802770551

## MTLDebugSamplerState : MTLToolsSamplerState

- address: 0x7ff843af2650  ro: 0x7ff8403b1848
- instance size: 48  ivar start: 40  flags: 0x0
  ivar _descriptor : @"MTLSamplerDescriptor" @ 40 (size 8)
  property descriptor : T@"MTLSamplerDescriptor",R,C,N,V_descriptor
  property gpuResourceID : T{MTLResourceID=Q},R
  instance methods (6):
    - dealloc  : v16@0:8  imp=0x7ff8027e8911
    - description  : @16@0:8  imp=0x7ff8027e89f6
    - descriptor  : @16@0:8  imp=0x7ff8027e8acc
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff8027e8971
    - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff8027e8a0a
    - initWithSamplerState:descriptor:device:  : @40@0:8@16@24@32  imp=0x7ff8027e88b0

## MTLDebugSharedEvent : MTLToolsSharedEvent

- address: 0x7ff843af5030  ro: 0x7ff8403a9c08
- instance size: 36  ivar start: 36  flags: 0x0

## MTLDebugTexture : MTLToolsTexture

- address: 0x7ff843af2678  ro: 0x7ff8403b3078
- instance size: 312  ivar start: 80  flags: 0x4
  ivar _pixelFormatInfo : {MTLPixelFormatInfo="name"*"flags"I"castClass"Q"type"(?="normal"{MTLNormalPixelFormatInfo="pixelBytes"Q"componentCount"C"alignment"C"pixelBytesRender"Q"pixelBytesRenderMSAA"Q}"compressed"{MTLCompressedPixelFormatInfo="blockBytes"Q"blockWidth"Q"blockHeight"Q"blockDepth"Q})} @ 80 (size 56)
  ivar _debugDevice : @"MTLDebugDevice" @ 136 (size 8)
  ivar _usageRequired : Q @ 144 (size 8)
  ivar _purgeableStateToken : {atomic<int>="__a_"{__cxx_atomic_impl<int, std::__cxx_atomic_base_impl<int>>="__a_value"Ai}} @ 152 (size 4)
  ivar _purgeableStateHasBeenSet : B @ 156 (size 1)
  ivar _subViewUseLock : {mutex="__m_"{_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]}} @ 160 (size 64)
  ivar _activeSubViews : {unordered_map<SubView, unsigned long, SubView::hash_t, SubView::equal_t, std::allocator<std::pair<const SubView, unsigned long>>>="__table_"{__hash_table<std::__hash_value_type<SubView, unsigned long>, std::__unordered_map_hasher<SubView, std::__hash_value_type<SubView, unsigned long>, SubView::hash_t, SubView::equal_t>, std::__unordered_map_equal<SubView, std::__hash_value_type<SubView, unsigned long>, SubView::equal_t, SubView::hash_t>, std::allocator<std::__hash_value_type<SubView, unsigned long>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<SubView, unsigned long>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<SubView, unsigned long>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<SubView, unsigned long>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<SubView, unsigned long>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<SubView, unsigned long>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<SubView, unsigned long>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<SubView, unsigned long>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<SubView, unsigned long>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<SubView, unsigned long>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<SubView, std::__hash_value_type<SubView, unsigned long>, SubView::hash_t, SubView::equal_t>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<SubView, std::__hash_value_type<SubView, unsigned long>, SubView::equal_t, SubView::hash_t>>="__value_"f}}} @ 224 (size 40)
  ivar _isLinearTexture : c @ 264 (size 1)
  ivar _common : @"MTLDebugResource" @ 272 (size 8)
  ivar _offset : Q @ 280 (size 8)
  ivar _bytesPerRow : Q @ 288 (size 8)
  ivar _bytesPerImage : Q @ 296 (size 8)
  ivar _plane : Q @ 304 (size 8)
  property common : T@"MTLDebugResource",R,N,V_common
  property offset : TQ,R,N,V_offset
  property bytesPerRow : TQ,R,N,V_bytesPerRow
  property bytesPerImage : TQ,R,N,V_bytesPerImage
  property plane : TQ,R,N,V_plane
  property isLinearTexture : Tc,R,N,V_isLinearTexture
  instance methods (40):
    - dealloc  : v16@0:8  imp=0x7ff8027f373f
    - description  : @16@0:8  imp=0x7ff8027f545c
    - .cxx_destruct  : v16@0:8  imp=0x7ff8027f64a4
    - .cxx_construct  : @16@0:8  imp=0x7ff8027f64d1
    - isLinearTexture  : c16@0:8  imp=0x7ff8027f6493
    - purgeableStateValidForRendering  : c16@0:8  imp=0x7ff8027f6217
    - addUsedRenderTarget:slices:  : v40@0:8Q16{_NSRange=QQ}24  imp=0x7ff8027f6248
    - bytesPerImage  : Q16@0:8  imp=0x7ff8027f6471
    - bytesPerRow  : Q16@0:8  imp=0x7ff8027f6460
    - common  : @16@0:8  imp=0x7ff8027f643e
    - doesAliasAllResources:count:  : c32@0:8r^@16Q24  imp=0x7ff8027f38f6
    - doesAliasAnyResources:count:  : c32@0:8r^@16Q24  imp=0x7ff8027f3913
    - doesAliasResource:  : c24@0:8@16  imp=0x7ff8027f37e9
    - getBytes:bytesPerRow:bytesPerImage:fromRegion:mipmapLevel:slice:  : v104@0:8^v16Q24Q32{?={?=QQQ}{?=QQQ}}40Q88Q96  imp=0x7ff8027f4741
    - getBytes:bytesPerRow:fromRegion:mipmapLevel:  : v88@0:8^v16Q24{?={?=QQQ}{?=QQQ}}32Q80  imp=0x7ff8027f53b9
    - initWithBaseTexture:device:  : @32@0:8@16@24  imp=0x7ff8027f31eb
    - initWithBaseTexture:device:buffer:offset:bytesPerRow:  : @56@0:8@16@24@32Q40Q48  imp=0x7ff8027f2ed8
    - initWithBaseTexture:device:buffer:offset:bytesPerRow:bytesPerImage:  : @64@0:8@16@24@32Q40Q48Q56  imp=0x7ff8027f305f
    - initWithBaseTexture:device:plane:  : @40@0:8@16@24Q32  imp=0x7ff8027f3200
    - initWithBaseTexture:device:texture:  : @40@0:8@16@24@32  imp=0x7ff8027f34ba
    - initWithBaseTexture:device:texture:pixelFormat:  : @48@0:8@16@24@32Q40  imp=0x7ff8027f3607
    - initWithBaseTexture:device:texture:pixelFormat:textureType:levels:slices:  : @88@0:8@16@24@32Q40Q48{_NSRange=QQ}56{_NSRange=QQ}72  imp=0x7ff8027f36a3
    - initWithBaseTexture:heap:device:  : @40@0:8@16@24@32  imp=0x7ff8027f3363
    - lockPurgeableState  : v16@0:8  imp=0x7ff8027f61f5
    - makeAliasable  : v16@0:8  imp=0x7ff8027f3806
    - newCompressedTextureViewWithPixelFormat:textureType:level:slice:  : @48@0:8Q16Q24Q32Q40  imp=0x7ff8027f5fd5
    - newTextureViewWithPixelFormat:  : @24@0:8Q16  imp=0x7ff8027f5e43
    - newTextureViewWithPixelFormat:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ff8027f5470
    - newTextureViewWithPixelFormat:textureType:levels:slices:  : @64@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48  imp=0x7ff8027f5e57
    - newTextureViewWithPixelFormat:textureType:levels:slices:resourceIndex:  : @72@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48Q64  imp=0x7ff8027f5d28
    - newTextureViewWithPixelFormat:textureType:levels:slices:swizzle:  : @68@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48{?=CCCC}64  imp=0x7ff8027f5fa2
    - newTextureViewWithPixelFormat:textureType:levels:slices:swizzle:resourceIndex:  : @76@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48{?=CCCC}64Q68  imp=0x7ff8027f5e83
    - offset  : Q16@0:8  imp=0x7ff8027f644f
    - plane  : Q16@0:8  imp=0x7ff8027f6482
    - removeUsedRenderTarget:slices:  : v40@0:8Q16{_NSRange=QQ}24  imp=0x7ff8027f634a
    - replaceRegion:mipmapLevel:slice:withBytes:bytesPerRow:bytesPerImage:  : v104@0:8{?={?=QQQ}{?=QQQ}}16Q64Q72r^v80Q88Q96  imp=0x7ff8027f3965
    - replaceRegion:mipmapLevel:withBytes:bytesPerRow:  : v88@0:8{?={?=QQQ}{?=QQQ}}16Q64r^v72Q80  imp=0x7ff8027f46a7
    - requireUsage:  : c24@0:8Q16  imp=0x7ff8027f3930
    - setPurgeableState:  : Q24@0:8Q16  imp=0x7ff8027f60e4
    - unlockPurgeableState  : v16@0:8  imp=0x7ff8027f6206

## MTLDebugTextureLayout : MTLToolsTextureLayout

- address: 0x7ff843af5a58  ro: 0x7ff8403b3178
- instance size: 56  ivar start: 40  flags: 0x0
  ivar _debugDevice : @"MTLDebugDevice" @ 40 (size 8)
  ivar _descriptor : @"MTLTextureDescriptor" @ 48 (size 8)
  property debugDevice : T@"MTLDebugDevice",R,N,V_debugDevice
  property descriptor : T@"MTLTextureDescriptor",R,C,N,V_descriptor
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ff8027f658f
    - debugDevice  : @16@0:8  imp=0x7ff8027f65d1
    - descriptor  : @16@0:8  imp=0x7ff8027f65e2
    - initWithBaseTextureLayout:device:descriptor:  : @40@0:8@16@24@32  imp=0x7ff8027f651c

## MTLDebugVideoCommandEncoder : MTLToolsVideoCommandEncoder

- address: 0x7ff843af5968  ro: 0x7ff8403b2658
- instance size: 56  ivar start: 48  flags: 0x0
  ivar _currentPipeline : @"<MTLMotionEstimationPipeline>" @ 48 (size 8)
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ff8027efa5a
    - generateMotionVectorsForTexture:previousTexture:resultBuffer:bufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff8027ef3c0
    - initWithBaseObject:parent:  : @32@0:8@16@24  imp=0x7ff8027ef2f1
    - setMotionEstimationPipeline:  : v24@0:8@16  imp=0x7ff8027ef32f

## MTLDebugVisibleFunctionTable : MTLToolsVisibleFunctionTable

- address: 0x7ff843af3708  ro: 0x7ff840383408
- instance size: 88  ivar start: 56  flags: 0x0
  ivar _purgeableStateToken : {atomic<int>="__a_"{__cxx_atomic_impl<int, std::__cxx_atomic_base_impl<int>>="__a_value"Ai}} @ 56 (size 4)
  ivar _purgeableStateHasBeenSet : B @ 60 (size 1)
  ivar _functionCount : Q @ 64 (size 8)
  ivar _pipelineState : @"MTLToolsObject" @ 72 (size 8)
  ivar _stage : Q @ 80 (size 8)
  property functionCount : TQ,R,V_functionCount
  property stage : TQ,R,V_stage
  instance methods (14):
    - dealloc  : v16@0:8  imp=0x7ff802710070
    - description  : @16@0:8  imp=0x7ff80271070f
    - purgeableStateValidForRendering  : c16@0:8  imp=0x7ff8027102f7
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff8027105f8
    - functionCount  : Q16@0:8  imp=0x7ff802710723
    - initWithBaseObject:parent:  : @32@0:8@16@24  imp=0x7ff8027101e0
    - initWithVisibleFunctionTable:parent:descriptor:pipelineState:stage:  : @56@0:8@16@24@32@40Q48  imp=0x7ff80271013b
    - initWithVisibleFunctionTable:parent:descriptor:stage:  : @48@0:8@16@24@32Q40  imp=0x7ff8027100b2
    - lockPurgeableState  : v16@0:8  imp=0x7ff8027102d5
    - setFunction:atIndex:  : v32@0:8@16Q24  imp=0x7ff802710328
    - setFunctions:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802710510
    - setPurgeableState:  : Q24@0:8Q16  imp=0x7ff80271023a
    - stage  : Q16@0:8  imp=0x7ff802710734
    - unlockPurgeableState  : v16@0:8  imp=0x7ff8027102e6

## MTLGPUDebugAccelerationStructure : MTLToolsAccelerationStructure

- address: 0x7ff843af38e8  ro: 0x7ff840386de8
- instance size: 88  ivar start: 64  flags: 0x0
  ivar _accelerationStructureType : Q @ 64 (size 8)
  ivar _debugBuf : @"<MTLBuffer>" @ 72 (size 8)
  ivar _childrenWrappersBuffer : @"<MTLBuffer>" @ 80 (size 8)
  property baseObject : T@"<MTLAccelerationStructure>",&,D,N
  property childrenWrappersBuffer : T@"<MTLBuffer>",&,N,V_childrenWrappersBuffer
  property length : TQ,R,N
  property gpuAddress : TQ,R,N
  property underlyingGPUAddress : TQ,R,N
  property responsibleProcess : Ti
  property allocationID : TQ,R
  property protectionOptions : TQ,R
  property unfilteredResourceOptions : TQ,R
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
  instance methods (15):
    - dealloc  : v16@0:8  imp=0x7ff80271675a
    - length  : Q16@0:8  imp=0x7ff80271669a
    - _setupIdentifier  : v16@0:8  imp=0x7ff8027165e1
    - childrenWrappersBuffer  : @16@0:8  imp=0x7ff8027167b2
    - debugBuf  : @16@0:8  imp=0x7ff8027166f9
    - gpuAddress  : Q16@0:8  imp=0x7ff8027166a2
    - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff8027166bf
    - handleForOffset:  : Q24@0:8Q16  imp=0x7ff80271667d
    - initWithAccelerationStructure:device:  : @32@0:8@16@24  imp=0x7ff8027164d9
    - initWithAccelerationStructure:device:type:  : @40@0:8@16@24Q32  imp=0x7ff802716588
    - initWithAccelerationStructure:heap:  : @32@0:8@16@24  imp=0x7ff80271652f
    - setChildrenWrappersBuffer:  : v24@0:8@16  imp=0x7ff8027167c3
    - underlyingGPUAddress  : Q16@0:8  imp=0x7ff8027166dc
    - useWithComputeEncoder:usage:  : v32@0:8@16Q24  imp=0x7ff80271670a
    - useWithRenderEncoder:usage:stages:  : v48@0:8@16Q24{optional<unsigned long>=(?=cQ)B}32  imp=0x7ff802716732

## MTLGPUDebugAccelerationStructureCommandEncoder : MTLToolsAccelerationStructureCommandEncoder

- address: 0x7ff843af3ca8  ro: 0x7ff84038fa10
- instance size: 120  ivar start: 48  flags: 0x4
  ivar _commandBuffer : @"MTLGPUDebugCommandBuffer" @ 48 (size 8)
  ivar _resourceAndUsageList : {list<resourceAndUsage, std::allocator<resourceAndUsage>>="__end_"{__list_node_base<resourceAndUsage, void *>="__prev_"^v"__next_"^v}"__size_alloc_"{__compressed_pair<unsigned long, std::allocator<std::__list_node<resourceAndUsage, void *>>>="__value_"Q}} @ 56 (size 24)
  ivar _heapList : {list<id<MTLHeap>, std::allocator<id<MTLHeap>>>="__end_"{__list_node_base<id<MTLHeap>, void *>="__prev_"^v"__next_"^v}"__size_alloc_"{__compressed_pair<unsigned long, std::allocator<std::__list_node<id<MTLHeap>, void *>>>="__value_"Q}} @ 80 (size 24)
  ivar _accelerationStructurePassDescriptor : @"MTLAccelerationStructurePassDescriptor" @ 104 (size 8)
  ivar _accelerationStructureSupportLibrary : @"<MTLLibrary>" @ 112 (size 8)
  instance methods (53):
    - dealloc  : v16@0:8  imp=0x7ff8027357d2
    - .cxx_destruct  : v16@0:8  imp=0x7ff80273582a
    - .cxx_construct  : @16@0:8  imp=0x7ff802735857
    - serializeAccelerationStructure:toBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff8027353c6
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ff802735784
    - blitAccelerationStructureType:toAccelerationStructure:  : v32@0:8Q16@24  imp=0x7ff802733e0c
    - blitChildrenWrappersBufferAddress:toAccelerationStructure:  : v32@0:8@16@24  imp=0x7ff802734aae
    - blitChildrenWrappersBufferFromAcceleratrionStructure:toAccelerationStructure:  : v32@0:8@16@24  imp=0x7ff802734bb2
    - blitInstanceTypetoAccelerationStructure:  : v24@0:8@16  imp=0x7ff802733eed
    - blitPrimitiveTypetoAccelerationStructure:  : v24@0:8@16  imp=0x7ff802733ed3
    - blitTypeFromAccelerationStructure:toAccelerationStructure:  : v32@0:8@16@24  imp=0x7ff802733f36
    - blitTypeFromAccelerationStructureDescriptor:toAccelerationStructure:  : v32@0:8@16@24  imp=0x7ff802733f07
    - buildAccelerationStructure:descriptor:scratchBuffer:scratchBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff802734c8e
    - copyAccelerationStructure:toAccelerationStructure:  : v32@0:8@16@24  imp=0x7ff802734f9c
    - copyAndCompactAccelerationStructure:toAccelerationStructure:  : v32@0:8@16@24  imp=0x7ff802735084
    - createChildrenWrappersBufferWithASDescriptor:  : @24@0:8@16  imp=0x7ff8027349dd
    - createChildrenWrappersBufferWithIASDescriptor:  : @24@0:8@16  imp=0x7ff802734774
    - createChildrenWrappersBufferWithIndirectIASDescriptor:  : @24@0:8@16  imp=0x7ff80273491b
    - createChildrenWrappersBufferWithInstanceDescriptorBuffer:maxInstanceCount:instanceCountBuffer:instanceCountBufferOffset:instanceDescriptorStride:instanceDescriptorBufferOffset:instanceDescriptorType:accelerationStructureIDs:  : @80@0:8@16Q24@32Q40Q48Q56Q64@72  imp=0x7ff8027344bc
    - deserializeAccelerationStructure:fromBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff8027353f5
    - deserializeAccelerationStructure:primitiveAccelerationStructures:fromBuffer:serializedBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff802735462
    - deserializeInstanceAccelerationStructure:primitiveAccelerationStructures:fromBuffer:serializedBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff802735266
    - deserializeInstanceAccelerationStructure:primitiveAccelerationStructures:fromBuffer:serializedBufferOffset:withDescriptor:  : v56@0:8@16@24@32Q40@48  imp=0x7ff80273534a
    - deserializePrimitiveAccelerationStructure:fromBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff8027351f9
    - deserializePrimitiveAccelerationStructure:fromBuffer:serializedBufferOffset:withDescriptor:  : v48@0:8@16@24Q32@40  imp=0x7ff8027352d3
    - destroyBaseAccelerationStructureCommandEncoder  : v16@0:8  imp=0x7ff802733dcf
    - encodeUnwrapAccelerationStructureDescriptor:  : @24@0:8@16  imp=0x7ff80273407b
    - endEncoding  : v16@0:8  imp=0x7ff802733c55
    - initWithAccelerationStructureCommandEncoder:parent:accelerationStructurePassDescriptor:  : @40@0:8@16@24@32  imp=0x7ff802733b80
    - newBaseAccelerationStructureCommandEncoder  : v16@0:8  imp=0x7ff802733c92
    - psoWithFunctionName:  : @24@0:8@16  imp=0x7ff802733fcb
    - refitAccelerationStructure:descriptor:destination:scratchBuffer:scratchBufferOffset:  : v56@0:8@16@24@32@40Q48  imp=0x7ff802734d88
    - refitAccelerationStructure:descriptor:destination:scratchBuffer:scratchBufferOffset:options:  : v64@0:8@16@24@32@40Q48Q56  imp=0x7ff802734e92
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ff802735653
    - serializeInstanceAccelerationStructure:primitiveAccelerationStructures:toBuffer:serializedBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff8027351ca
    - serializePrimitiveAccelerationStructure:toBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80273519b
    - updateFence:  : v24@0:8@16  imp=0x7ff802735682
    - useHeap:  : v24@0:8@16  imp=0x7ff802735739
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ff80273568e
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ff8027356e9
    - waitForFence:  : v24@0:8@16  imp=0x7ff802735688
    - writeAccelerationStructureSerializationData:toBuffer:offset:  : v40@0:8@16@24Q32  imp=0x7ff802735624
    - writeCompactedAccelerationStructureSize:toBuffer:offset:  : v40@0:8@16@24Q32  imp=0x7ff802735026
    - writeCompactedAccelerationStructureSize:toBuffer:offset:sizeDataType:  : v48@0:8@16@24Q32Q40  imp=0x7ff802735055
    - writeDeserializedAccelerationStructureSize:serializedOffset:toBuffer:sizeBufferOffset:  : v48@0:8@16Q24@32Q40  imp=0x7ff80273513d
    - writeDeserializedPrimitiveAccelerationStructureSizes:serializedOffset:toBuffer:sizesBufferOffset:  : v48@0:8@16Q24@32Q40  imp=0x7ff80273516c
    - writeGenericBVHStructureOfAccelerationStructure:headerBuffer:headerBufferOffset:innerNodeBuffer:innerNodeBufferOffset:leafNodeBuffer:leafNodeBufferOffset:primitiveBuffer:primitiveBufferOffset:geometryBuffer:geometryOffset:instanceTransformBuffer:instanceTransformOffset:controlPointBuffer:controlPointBufferOffset:  : v136@0:8@16@24Q32@40Q48@56Q64@72Q80@88Q96@104Q112@120Q128  imp=0x7ff8027355c0
    - writeGenericBVHStructureOfAccelerationStructure:into:  : c32@0:8@16@24  imp=0x7ff80273555f
    - writeGenericBVHStructureSizesOfAccelerationStructure:into:  : c32@0:8@16@24  imp=0x7ff80273552d
    - writeGenericBVHStructureSizesOfAccelerationStructure:toBuffer:sizesBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff802735591
    - writeGeometryOfAccelerationStructure:toBuffer:geometryBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff8027354fe
    - writeGeometrySizeOfAccelerationStructure:toBuffer:sizeBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff8027354cf
    - writeSerializedAccelerationStructureSize:toBuffer:sizeBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80273510e

## MTLGPUDebugAccelerationStructureErrorLog : MTLGPUDebugGPULog

- address: 0x7ff843af3258  ro: 0x7ff84037ef48
- instance size: 96  ivar start: 72  flags: 0x0
  ivar _functionName : @"NSString" @ 72 (size 8)
  ivar _expectedAccelerationStructureType : Q @ 80 (size 8)
  ivar _actualAccelerationStructureType : Q @ 88 (size 8)
  property functionName : T@"NSString",&,N,V_functionName
  property expectedAccelerationStructureType : TQ,N,V_expectedAccelerationStructureType
  property actualAccelerationStructureType : TQ,N,V_actualAccelerationStructureType
  instance methods (8):
    - dealloc  : v16@0:8  imp=0x7ff8026fa4ca
    - description  : @16@0:8  imp=0x7ff8026fa416
    - actualAccelerationStructureType  : Q16@0:8  imp=0x7ff8026fa550
    - expectedAccelerationStructureType  : Q16@0:8  imp=0x7ff8026fa52e
    - functionName  : @16@0:8  imp=0x7ff8026fa50c
    - setActualAccelerationStructureType:  : v24@0:8Q16  imp=0x7ff8026fa561
    - setExpectedAccelerationStructureType:  : v24@0:8Q16  imp=0x7ff8026fa53f
    - setFunctionName:  : v24@0:8@16  imp=0x7ff8026fa51d

## MTLGPUDebugArgumentEncoder : MTLToolsArgumentEncoder

- address: 0x7ff843af4ab8  ro: 0x7ff84039cb80
- instance size: 48  ivar start: 40  flags: 0x0
  ivar _layout : r^v @ 40 (size 8)
  instance methods (13):
    - setRenderPipelineState:atIndex:  : v32@0:8@16Q24  imp=0x7ff80278252f
    - initWithArgumentEncoder:layout:device:  : @40@0:8@16r^v24@32  imp=0x7ff8027822fe
    - newArgumentEncoderForBufferAtIndex:  : @24@0:8Q16  imp=0x7ff802782741
    - setAccelerationStructure:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027824de
    - setArgumentBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff802782345
    - setArgumentBuffer:startOffset:arrayElement:  : v40@0:8@16Q24Q32  imp=0x7ff8027823b1
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802782423
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff802782475
    - setComputePipelineState:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027825e4
    - setComputePipelineStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802782641
    - setIndirectCommandBuffer:atIndex:  : v32@0:8@16Q24  imp=0x7ff802782699
    - setIndirectCommandBuffers:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027826e9
    - setRenderPipelineStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80278258c

## MTLGPUDebugBinaryArchive : MTLToolsBinaryArchive

- address: 0x7ff843af4838  ro: 0x7ff84039c138
- instance size: 36  ivar start: 36  flags: 0x0
  instance methods (7):
    - addComputePipelineFunctionsWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff80277f1e3
    - addComputePipelineFunctionsWithDescriptor:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff80277f265
    - addRenderPipelineFunctionsWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff80277f2e8
    - addRenderPipelineFunctionsWithDescriptor:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff80277f36a
    - addTileRenderPipelineFunctionsWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff80277f3ed
    - addTileRenderPipelineFunctionsWithDescriptor:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff80277f46f
    - initWithBinaryArchive:device:  : @32@0:8@16@24  imp=0x7ff80277f1b4

## MTLGPUDebugBlitCommandEncoder : MTLToolsBlitCommandEncoder

- address: 0x7ff843af5418  ro: 0x7ff8403add08
- instance size: 52  ivar start: 48  flags: 0x0
  ivar _encoderID : I @ 48 (size 4)
  property encoderID : TI,R,V_encoderID
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (7):
    - copyFromInternalBuffer:sourceOffset:toInternalBuffer:destinationOffset:size:  : v56@0:8@16Q24@32Q40Q48  imp=0x7ff8027d737b
    - copyIndirectCommandBuffer:sourceRange:destination:destinationIndex:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ff8027d7245
    - encoderID  : I16@0:8  imp=0x7ff8027d73db
    - initWithBlitCommandEncoder:parent:descriptor:encoderID:  : @44@0:8@16@24@32I40  imp=0x7ff8027d7210
    - optimizeIndirectCommandBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff8027d723f
    - temporaryBufferWithBytes:length:  : @32@0:8r^v16Q24  imp=0x7ff8027d739b
    - temporaryBufferWithLength:  : @24@0:8Q16  imp=0x7ff8027d73bb

## MTLGPUDebugBuffer : MTLToolsBuffer

- address: 0x7ff843af3938  ro: 0x7ff8403879d0
- instance size: 104  ivar start: 64  flags: 0x0
  ivar _bufferIndex : Q @ 64 (size 8)
  ivar _offset : Q @ 72 (size 8)
  ivar _length : Q @ 80 (size 8)
  ivar _bufferEndAddress : Q @ 88 (size 8)
  ivar _descriptorHeap : ^v @ 96 (size 8)
  property offset : TQ,R,N
  property gpuAddress : TQ,R,N
  property bufferEndAddress : TQ,N,V_bufferEndAddress
  property baseObject : T@"<MTLBuffer>",&,D,N
  property bufferIndex : TQ,N
  property isTracked : TB,R,N
  property length : TQ,R,N
  property underlyingGPUAddress : TQ,R,N
  property responsibleProcess : Ti
  property allocationID : TQ,R
  property protectionOptions : TQ,R
  property unfilteredResourceOptions : TQ,R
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
  instance methods (22):
    - dealloc  : v16@0:8  imp=0x7ff802716b79
    - length  : Q16@0:8  imp=0x7ff802716dd3
    - setBufferIndex:  : v24@0:8Q16  imp=0x7ff802716ce7
    - bufferEndAddress  : Q16@0:8  imp=0x7ff802716ed6
    - bufferIndex  : Q16@0:8  imp=0x7ff802716d6c
    - contents  : ^v16@0:8  imp=0x7ff802716df5
    - gpuAddress  : Q16@0:8  imp=0x7ff802716e2b
    - handleForOffset:  : Q24@0:8Q16  imp=0x7ff802716d7d
    - initWithBuffer:device:  : @32@0:8@16@24  imp=0x7ff802716990
    - initWithBuffer:device:offset:length:  : @48@0:8@16@24Q32Q40  imp=0x7ff8027169e9
    - initWithBuffer:device:offset:length:track:  : @52@0:8@16@24Q32Q40c48  imp=0x7ff802716a0b
    - initWithBuffer:heap:device:  : @40@0:8@16@24@32  imp=0x7ff802716a35
    - initWithBuffer:heap:device:offset:length:track:  : @60@0:8@16@24@32Q40Q48c56  imp=0x7ff802716a8e
    - isTracked  : B16@0:8  imp=0x7ff802716e75
    - newLinearTextureWithDescriptor:offset:bytesPerRow:bytesPerImage:  : @48@0:8@16Q24Q32Q40  imp=0x7ff802716c61
    - newTextureWithDescriptor:offset:bytesPerRow:  : @40@0:8@16Q24Q32  imp=0x7ff802716ca4
    - newTiledTextureWithDescriptor:offset:bytesPerRow:  : @40@0:8@16Q24Q32  imp=0x7ff802716bca
    - offset  : Q16@0:8  imp=0x7ff802716de4
    - setBufferEndAddress:  : v24@0:8Q16  imp=0x7ff802716ee7
    - underlyingGPUAddress  : Q16@0:8  imp=0x7ff802716e3f
    - useWithComputeEncoder:usage:  : v32@0:8@16Q24  imp=0x7ff802716e8a
    - useWithRenderEncoder:usage:stages:  : v48@0:8@16Q24{optional<unsigned long>=(?=cQ)B}32  imp=0x7ff802716eb0

## MTLGPUDebugBufferErrorLog : MTLGPUDebugGPULog

- address: 0x7ff843af31b8  ro: 0x7ff84037eb48
- instance size: 112  ivar start: 72  flags: 0x0
  ivar _addressSpace : i @ 72 (size 4)
  ivar _operation : i @ 76 (size 4)
  ivar _specifiedUsage : i @ 80 (size 4)
  ivar _buffer : @"<MTLBuffer>" @ 88 (size 8)
  ivar _offset : Q @ 96 (size 8)
  ivar _argument : @"MTLArgument" @ 104 (size 8)
  property addressSpace : Ti,N,V_addressSpace
  property buffer : T@"<MTLBuffer>",&,N,V_buffer
  property offset : TQ,N,V_offset
  property operation : Ti,N,V_operation
  property argument : T@"MTLArgument",&,N,V_argument
  property specifiedUsage : Ti,N,V_specifiedUsage
  instance methods (15):
    - dealloc  : v16@0:8  imp=0x7ff8026f9fd4
    - description  : @16@0:8  imp=0x7ff8026f9d5f
    - init  : @16@0:8  imp=0x7ff8026f9d22
    - addressSpace  : i16@0:8  imp=0x7ff8026fa02c
    - argument  : @16@0:8  imp=0x7ff8026fa0b0
    - buffer  : @16@0:8  imp=0x7ff8026fa04c
    - offset  : Q16@0:8  imp=0x7ff8026fa06e
    - operation  : i16@0:8  imp=0x7ff8026fa090
    - setAddressSpace:  : v20@0:8i16  imp=0x7ff8026fa03c
    - setArgument:  : v24@0:8@16  imp=0x7ff8026fa0c1
    - setBuffer:  : v24@0:8@16  imp=0x7ff8026fa05d
    - setOffset:  : v24@0:8Q16  imp=0x7ff8026fa07f
    - setOperation:  : v20@0:8i16  imp=0x7ff8026fa0a0
    - setSpecifiedUsage:  : v20@0:8i16  imp=0x7ff8026fa0e2
    - specifiedUsage  : i16@0:8  imp=0x7ff8026fa0d2

## MTLGPUDebugCommandBuffer : MTLToolsCommandBuffer

- address: 0x7ff843af44c8  ro: 0x7ff840398a80
- instance size: 616  ivar start: 149  flags: 0x4
  ivar _initialized : B @ 149 (size 1)
  ivar _options : ^{Options=IiiiI{?=b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1}} @ 152 (size 8)
  ivar _deviceOptions : ^{GPUDebugDeviceOptions=b1b1b1b1} @ 160 (size 8)
  ivar _stageArgumentEncoder : @"<MTLArgumentEncoder>" @ 168 (size 8)
  ivar _vertexComputeReportBuffer : @"<MTLBuffer>" @ 176 (size 8)
  ivar _vertexComputeReportOffset : Q @ 184 (size 8)
  ivar _fragmentReportBuffer : @"<MTLBuffer>" @ 192 (size 8)
  ivar _fragmentReportOffset : Q @ 200 (size 8)
  ivar _usedBuffers : {vector<MetalBuffer, std::allocator<MetalBuffer>>="__begin_"^{MetalBuffer}"__end_"^{MetalBuffer}"__end_cap_"{__compressed_pair<MetalBuffer *, std::allocator<MetalBuffer>>="__value_"^{MetalBuffer}}} @ 208 (size 24)
  ivar _currentPooledBuffer : {MetalBuffer="heap"^{MetalBufferHeap}"index"I} @ 232 (size 16)
  ivar _currentPooledBufferOffset : Q @ 248 (size 8)
  ivar _currentEncoderID : I @ 256 (size 4)
  ivar _currentReportID : I @ 260 (size 4)
  ivar _reportBufferList : {vector<id<MTLBuffer>, std::allocator<id<MTLBuffer>>>="__begin_"^@"__end_"^@"__end_cap_"{__compressed_pair<id<MTLBuffer> *, std::allocator<id<MTLBuffer>>>="__value_"^@}} @ 264 (size 24)
  ivar _reportEntryList : {vector<(anonymous namespace)::ReportBufferEntry, std::allocator<(anonymous namespace)::ReportBufferEntry>>="__begin_"^{ReportBufferEntry}"__end_"^{ReportBufferEntry}"__end_cap_"{__compressed_pair<(anonymous namespace)::ReportBufferEntry *, std::allocator<(anonymous namespace)::ReportBufferEntry>>="__value_"^{ReportBufferEntry}}} @ 288 (size 24)
  ivar _encoderLabels : {vector<NSString *, std::allocator<NSString *>>="__begin_"^@"__end_"^@"__end_cap_"{__compressed_pair<NSString **, std::allocator<NSString *>>="__value_"^@}} @ 312 (size 24)
  ivar _allocationLock : {mutex="__m_"{_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]}} @ 336 (size 64)
  ivar _tempBufLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 400 (size 4)
  ivar _supportsTileStage : c @ 404 (size 1)
  ivar _supportsMeshStage : c @ 405 (size 1)
  ivar _hasDeferredBindingObjectAndMeshReportBuffers : c @ 406 (size 1)
  ivar _bufferUsageTables : [4{BufferUsageTable="_backingMemory"@"<MTLBuffer>"}] @ 408 (size 32)
  ivar _textureUsageTables : [4{TextureUsageTable="_backingMemory"@"<MTLBuffer>"}] @ 440 (size 32)
  ivar _textureTypeTables : [4{TextureTypeTable="_backingMemory"@"<MTLBuffer>"}] @ 472 (size 32)
  ivar _heapUsageTable : {HeapUsageTable="_heapUsage"Q"_heapEntries"{vector<(anonymous namespace)::HeapUsageTable::HeapUsageTableEntry, std::allocator<(anonymous namespace)::HeapUsageTable::HeapUsageTableEntry>>="__begin_"^{HeapUsageTableEntry}"__end_"^{HeapUsageTableEntry}"__end_cap_"{__compressed_pair<(anonymous namespace)::HeapUsageTable::HeapUsageTableEntry *, std::allocator<(anonymous namespace)::HeapUsageTable::HeapUsageTableEntry>>="__value_"^{HeapUsageTableEntry}}}} @ 504 (size 32)
  ivar _residencySets : {unordered_map<unsigned long, MTLGPUDebugResidencySet *, std::hash<unsigned long>, std::equal_to<unsigned long>, std::allocator<std::pair<const unsigned long, MTLGPUDebugResidencySet *>>>="__table_"{__hash_table<std::__hash_value_type<unsigned long, MTLGPUDebugResidencySet *>, std::__unordered_map_hasher<unsigned long, std::__hash_value_type<unsigned long, MTLGPUDebugResidencySet *>, std::hash<unsigned long>, std::equal_to<unsigned long>>, std::__unordered_map_equal<unsigned long, std::__hash_value_type<unsigned long, MTLGPUDebugResidencySet *>, std::equal_to<unsigned long>, std::hash<unsigned long>>, std::allocator<std::__hash_value_type<unsigned long, MTLGPUDebugResidencySet *>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, MTLGPUDebugResidencySet *>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, MTLGPUDebugResidencySet *>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, MTLGPUDebugResidencySet *>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, MTLGPUDebugResidencySet *>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, MTLGPUDebugResidencySet *>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, MTLGPUDebugResidencySet *>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, MTLGPUDebugResidencySet *>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<unsigned long, MTLGPUDebugResidencySet *>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, MTLGPUDebugResidencySet *>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<unsigned long, std::__hash_value_type<unsigned long, MTLGPUDebugResidencySet *>, std::hash<unsigned long>, std::equal_to<unsigned long>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<unsigned long, std::__hash_value_type<unsigned long, MTLGPUDebugResidencySet *>, std::equal_to<unsigned long>, std::hash<unsigned long>>>="__value_"f}}} @ 536 (size 40)
  ivar _encodersResourceUsage : {unordered_map<unsigned long, (anonymous namespace)::EncoderResourceUsage, std::hash<unsigned long>, std::equal_to<unsigned long>, std::allocator<std::pair<const unsigned long, (anonymous namespace)::EncoderResourceUsage>>>="__table_"{__hash_table<std::__hash_value_type<unsigned long, (anonymous namespace)::EncoderResourceUsage>, std::__unordered_map_hasher<unsigned long, std::__hash_value_type<unsigned long, (anonymous namespace)::EncoderResourceUsage>, std::hash<unsigned long>, std::equal_to<unsigned long>>, std::__unordered_map_equal<unsigned long, std::__hash_value_type<unsigned long, (anonymous namespace)::EncoderResourceUsage>, std::equal_to<unsigned long>, std::hash<unsigned long>>, std::allocator<std::__hash_value_type<unsigned long, (anonymous namespace)::EncoderResourceUsage>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, (anonymous namespace)::EncoderResourceUsage>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, (anonymous namespace)::EncoderResourceUsage>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, (anonymous namespace)::EncoderResourceUsage>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, (anonymous namespace)::EncoderResourceUsage>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, (anonymous namespace)::EncoderResourceUsage>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, (anonymous namespace)::EncoderResourceUsage>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, (anonymous namespace)::EncoderResourceUsage>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<unsigned long, (anonymous namespace)::EncoderResourceUsage>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, (anonymous namespace)::EncoderResourceUsage>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<unsigned long, std::__hash_value_type<unsigned long, (anonymous namespace)::EncoderResourceUsage>, std::hash<unsigned long>, std::equal_to<unsigned long>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<unsigned long, std::__hash_value_type<unsigned long, (anonymous namespace)::EncoderResourceUsage>, std::equal_to<unsigned long>, std::hash<unsigned long>>>="__value_"f}}} @ 576 (size 40)
  property device : T@"MTLGPUDebugDevice",R,D
  instance methods (43):
    - dealloc  : v16@0:8  imp=0x7ff80275a667
    - .cxx_destruct  : v16@0:8  imp=0x7ff80275a756
    - .cxx_construct  : @16@0:8  imp=0x7ff80275a8c2
    - beginUseOfMeshShadersInEncoder:  : v24@0:8@16  imp=0x7ff802758089
    - _allocReportEntryStorageForType:  : {ReportBufferEntry=Q@Q}24@0:8Q16  imp=0x7ff802758406
    - _checkReportBuffers  : v16@0:8  imp=0x7ff802757b11
    - _encodeReportBuffer:type:  : v32@0:8@16Q24  imp=0x7ff80275884f
    - _lateInit  : v16@0:8  imp=0x7ff802756aa5
    - _newReportBuffer  : @16@0:8  imp=0x7ff80275836e
    - _temporaryBufferWithLength:  : {pair<id<MTLBuffer>, unsigned long>=@Q}24@0:8Q16  imp=0x7ff802757024
    - accelerationStructureCommandEncoder  : @16@0:8  imp=0x7ff802758fa2
    - accelerationStructureCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff802759007
    - addResidencySetGPUDebug:fromEncoder:  : v32@0:8@16@24  imp=0x7ff80275909f
    - beginingEncoder:type:  : v32@0:8@16Q24  imp=0x7ff802757e59
    - blitCommandEncoder  : @16@0:8  imp=0x7ff802758e6d
    - blitCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff802758efd
    - computeCommandEncoder  : @16@0:8  imp=0x7ff802758e3f
    - computeCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff802758ce0
    - computeCommandEncoderWithDispatchType:  : @24@0:8Q16  imp=0x7ff802758ba0
    - encodeBuffers:offsets:withRange:resultOffset:  : @56@0:8r^@16r^Q24{_NSRange=QQ}32^Q48  imp=0x7ff802758161
    - encodeResourceTableBuffers:type:  : v32@0:8@16Q24  imp=0x7ff802758711
    - encoderIdentifierForEncoderIndex:  : @20@0:8I16  imp=0x7ff802757a95
    - endingEncoder:type:  : v32@0:8@16Q24  imp=0x7ff802757f10
    - initWithCommandBuffer:commandQueue:descriptor:  : @40@0:8@16@24@32  imp=0x7ff802756998
    - markBuffer:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ff802757354
    - markHeap:stages:  : v32@0:8@16Q24  imp=0x7ff8027578da
    - markHeap:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ff8027578f4
    - markTexture:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ff80275757b
    - parallelRenderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff802758b13
    - preCommit  : v16@0:8  imp=0x7ff802759a12
    - preCompletionHandlers  : v16@0:8  imp=0x7ff80275a587
    - renderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff8027589ba
    - resourceTypeForTexture:stage:  : Q32@0:8@16Q24  imp=0x7ff802756f58
    - resourceUsageForBuffer:stage:  : i32@0:8@16Q24  imp=0x7ff802756dc8
    - resourceUsageForTexture:stage:  : i32@0:8@16Q24  imp=0x7ff802756e90
    - sampledComputeCommandEncoderWithDescriptor:programInfoBuffer:capacity:  : @40@0:8@16^(?={?=b8b24IQQ}{?=b8b24IQQ})24Q32  imp=0x7ff802758d85
    - sampledComputeCommandEncoderWithDispatchType:programInfoBuffer:capacity:  : @40@0:8Q16^(?={?=b8b24IQQ}{?=b8b24IQQ})24Q32  imp=0x7ff802758c36
    - sampledComputeCommandEncoderWithProgramInfoBuffer:capacity:  : @32@0:8^(?={?=b8b24IQQ}{?=b8b24IQQ})16Q24  imp=0x7ff802758e53
    - sampledRenderCommandEncoderWithDescriptor:programInfoBuffer:capacity:  : @40@0:8@16^(?={?=b8b24IQQ}{?=b8b24IQQ})24Q32  imp=0x7ff802758a5c
    - temporaryBufferWithBytes:length:  : @32@0:8r^v16Q24  imp=0x7ff802757305
    - temporaryBufferWithLength:  : @24@0:8Q16  imp=0x7ff802757227
    - useResidencySet:  : v24@0:8@16  imp=0x7ff80275987c
    - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff802759930

## MTLGPUDebugCommandQueue : MTLToolsCommandQueue

- address: 0x7ff843af4748  ro: 0x7ff84039b0f0
- instance size: 104  ivar start: 88  flags: 0x0
  ivar _deviceOptions : ^{GPUDebugDeviceOptions=b1b1b1b1} @ 88 (size 8)
  ivar _tracePath : @"NSString" @ 96 (size 8)
  property tracePath : T@"NSString",R,N,V_tracePath
  instance methods (5):
    - commandBuffer  : @16@0:8  imp=0x7ff802775ad1
    - commandBufferWithDescriptor:  : @24@0:8@16  imp=0x7ff802775b45
    - commandBufferWithUnretainedReferences  : @16@0:8  imp=0x7ff802775b33
    - initWithCommandQueue:device:  : @32@0:8@16@24  imp=0x7ff802775a80
    - tracePath  : @16@0:8  imp=0x7ff802775c21

## MTLGPUDebugComputeCommandEncoder : MTLToolsComputeCommandEncoder

- address: 0x7ff843af5508  ro: 0x7ff8403b00e0
- instance size: 2152  ivar start: 52  flags: 0x4
  ivar useResourceIteration : I @ 52 (size 4)
  ivar _enableUseResourceValidation : B @ 56 (size 1)
  ivar _commandBufferJumpNestingLevel : I @ 60 (size 4)
  ivar _options : ^{Options=IiiiI{?=b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1}} @ 64 (size 8)
  ivar _handles : {MTLGPUDebugStageBufferHandles="handles"[31Q]"resources"[31@"<MTLGPUDebugResource>"]"offsets"[31Q]"strides"[31Q]"lengths"[31I]"gpu_address"[31[2Q]]"needsFlush"B} @ 72 (size 1624)
  ivar _threadgroup : {MTLGPUDebugThreadgroupLengths="threadgroupSizes"[31I]"entries"[32{GPUDebugThreadgroupTableEntry="offset"I"length"I}]"needsFlush"B} @ 1696 (size 384)
  ivar _dispatchID : {GPUDebugEventUUIDPacket="pipelineStateID"Q"entryPointImageID"Q"encoderID"I"eventID"I} @ 2080 (size 24)
  ivar _currentPipeline : @"MTLGPUDebugComputePipelineState" @ 2104 (size 8)
  ivar _reportBuffer : {MTLGPUDebugBufferSubAlloc="buffer"@"<MTLBuffer>""offset"Q} @ 2112 (size 16)
  ivar _bufferUsageTable : @"<MTLBuffer>" @ 2128 (size 8)
  ivar _textureUsageTable : @"<MTLBuffer>" @ 2136 (size 8)
  ivar _textureTypeTable : @"<MTLBuffer>" @ 2144 (size 8)
  property commandBuffer : T@"MTLGPUDebugCommandBuffer",R,D
  property encoderID : TI,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (53):
    - .cxx_construct  : @16@0:8  imp=0x7ff8027dadb3
    - setComputePipelineStateBuffers:  : v24@0:8@16  imp=0x7ff8027d9447
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ff8027da058
    - _initBufferArgumentData:  : v24@0:8@16  imp=0x7ff8027d8cee
    - beginVirtualSubstream  : v16@0:8  imp=0x7ff8027dad01
    - dispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ff8027d9d9b
    - dispatchThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerThreadgroup:  : v56@0:8@16Q24{?=QQQ}32  imp=0x7ff8027d9dfc
    - dispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ff8027d9ce8
    - dispatchThreadsWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ff8027d9d49
    - encodeEndDoWhile:offset:comparison:referenceValue:  : c44@0:8@16Q24Q32I40  imp=0x7ff8027daba1
    - encodeEndIf  : c16@0:8  imp=0x7ff8027dac33
    - encodeEndWhile  : c16@0:8  imp=0x7ff8027dacc5
    - encodeStartDoWhile  : v16@0:8  imp=0x7ff8027dab4b
    - encodeStartIf:offset:comparison:referenceValue:  : v44@0:8@16Q24Q32I40  imp=0x7ff8027dabdd
    - encodeStartWhile:offset:comparison:referenceValue:  : v44@0:8@16Q24Q32I40  imp=0x7ff8027dac6f
    - encoderID  : I16@0:8  imp=0x7ff8027d8eb2
    - endEncoding  : v16@0:8  imp=0x7ff8027da29f
    - endVirtualSubstream  : v16@0:8  imp=0x7ff8027dad57
    - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff8027daacc
    - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff8027da32a
    - flushBindings  : v16@0:8  imp=0x7ff8027d90af
    - initWithComputeCommandEncoder:commandBuffer:descriptor:encoderID:  : @44@0:8@16@24@32I40  imp=0x7ff8027d8dd7
    - initWithComputeCommandEncoder:parent:encoderID:  : @36@0:8@16@24I32  imp=0x7ff8027d8cf4
    - nextVirtualSubstream  : Q16@0:8  imp=0x7ff8027dad2c
    - setAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8027d9991
    - setAccelerationStructures:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027d99a8
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8027d9738
    - setBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff8027d9754
    - setBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff8027d97ca
    - setBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ff8027d97e6
    - setBufferUsageTable:textureUsageTable:textureTypeTable:  : v40@0:8@16@24@32  imp=0x7ff8027d8f03
    - setBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ff8027d98b1
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff8027d9800
    - setBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff8027d992e
    - setBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ff8027d994a
    - setComputePipelineState:  : v24@0:8@16  imp=0x7ff8027da1df
    - setIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8027d9c43
    - setIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027d9c97
    - setKernelReportBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff8027d9011
    - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027d99f9
    - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027d9aa4
    - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ff8027d9e5f
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8027d9b9e
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027d9bf2
    - temporaryBufferWithBytes:length:  : @32@0:8r^v16Q24  imp=0x7ff8027d8ec3
    - temporaryBufferWithLength:  : @24@0:8Q16  imp=0x7ff8027d8ee3
    - useHeap:  : v24@0:8@16  imp=0x7ff8027d9fed
    - useResidencySet:  : v24@0:8@16  imp=0x7ff8027da0a6
    - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff8027da127
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ff8027d9ed1
    - useResourceInternal:usage:  : v32@0:8@16Q24  imp=0x7ff8027d9eb1
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ff8027d9f9d
    - waitForVirtualSubstream:  : v24@0:8Q16  imp=0x7ff8027dad82

## MTLGPUDebugComputePipelineState : MTLToolsComputePipelineState

- address: 0x7ff843af4b08  ro: 0x7ff84039cea0
- instance size: 152  ivar start: 48  flags: 0x0
  ivar _kernelFunctionData : @"MTLGPUDebugImageData" @ 48 (size 8)
  ivar _internalReflection : @"MTLComputePipelineReflection" @ 56 (size 8)
  ivar _userReflection : @"MTLComputePipelineReflection" @ 64 (size 8)
  ivar _binaryFunctionData : @"NSMutableArray" @ 72 (size 8)
  ivar _constantOffset : Q @ 80 (size 8)
  ivar _threadgroupArgumentOffset : I @ 88 (size 4)
  ivar _activeThreadgroupMask : I @ 92 (size 4)
  ivar _indirectStateBuffer : @"MTLGPUDebugBuffer" @ 96 (size 8)
  ivar _supportsIndirectCommandBuffers : B @ 104 (size 1)
  ivar _shaderValidation : q @ 112 (size 8)
  ivar _shaderValidationState : q @ 120 (size 8)
  ivar _retainedFunctions : @"NSMutableArray" @ 128 (size 8)
  ivar _maxCallStackDepth : i @ 136 (size 4)
  ivar _UID : @"NSString" @ 144 (size 8)
  property binaryFunctionData : T@"NSArray",R,N,V_binaryFunctionData
  property kernelFunctionData : T@"MTLGPUDebugImageData",R,N
  property internalReflection : T@"MTLComputePipelineReflection",R,N
  property userReflection : T@"MTLComputePipelineReflection",R,N
  property globalConstantsBuffer : T@"MTLGPUDebugBuffer",R,N
  property constantOffset : TQ,R,N
  property staticThreadgroupMemoryLength : TQ,R
  property maxCallStackDepth : Ti,R,N,V_maxCallStackDepth
  property indirectStateBuffer : T@"MTLGPUDebugBuffer",R,N
  property shaderValidation : Tq,R,N
  property shaderValidationState : Tq,R,N
  property UID : T@"NSString",&,N,V_UID
  instance methods (22):
    - dealloc  : v16@0:8  imp=0x7ff802783a88
    - UID  : @16@0:8  imp=0x7ff802783d14
    - setUID:  : v24@0:8@16  imp=0x7ff802783d25
    - _initConstantsBuffer:device:  : v32@0:8@16@24  imp=0x7ff8027827e8
    - binaryFunctionData  : @16@0:8  imp=0x7ff802783cf3
    - constantOffset  : Q16@0:8  imp=0x7ff802783a0d
    - functionHandleWithFunction:  : @24@0:8@16  imp=0x7ff8027836a3
    - globalConstantsBuffer  : @16@0:8  imp=0x7ff8027839e6
    - indirectStateBuffer  : @16@0:8  imp=0x7ff802783a77
    - initWithComputePipelineState:binaryFunctions:withState:device:pipelineOptions:  : @56@0:8@16@24@32@40Q48  imp=0x7ff8027831a1
    - initWithComputePipelineState:descriptor:unwrappedDescriptor:reflection:device:pipelineOptions:  : @64@0:8@16@24@32@40@48Q56  imp=0x7ff802782bb8
    - internalReflection  : @16@0:8  imp=0x7ff802783576
    - kernelFunctionData  : @16@0:8  imp=0x7ff8027839d5
    - maxCallStackDepth  : i16@0:8  imp=0x7ff802783d04
    - newComputePipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ff802783798
    - newIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff80278360e
    - newVisibleFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff802783598
    - releaseReflection  : v16@0:8  imp=0x7ff802783531
    - shaderValidation  : q16@0:8  imp=0x7ff802783cd1
    - shaderValidationState  : q16@0:8  imp=0x7ff802783ce2
    - staticThreadgroupMemoryLength  : Q16@0:8  imp=0x7ff802783a1e
    - userReflection  : @16@0:8  imp=0x7ff802783587

## MTLGPUDebugDevice : MTLToolsDevice

- address: 0x7ff843af39d8  ro: 0x7ff840388778
- instance size: 776  ivar start: 112  flags: 0x4
  ivar bufferHeap : {MetalBufferHeap="_mutex"{mutex="__m_"{_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]}}"_buffers"{vector<id<MTLBuffer>, std::allocator<id<MTLBuffer>>>="__begin_"^@"__end_"^@"__end_cap_"{__compressed_pair<id<MTLBuffer> *, std::allocator<id<MTLBuffer>>>="__value_"^@}}"_freeList"{vector<unsigned int, std::allocator<unsigned int>>="__begin_"^I"__end_"^I"__end_cap_"{__compressed_pair<unsigned int *, std::allocator<unsigned int>>="__value_"^I}}"_currentFreeIndex"i"_totalMemoryAllocated"Q"_totalMemoryInUse"Q"_bufferLength"Q"_device"@"MTLGPUDebugDevice"} @ 112 (size 152)
  ivar boundsCheckOptions : {Options="version"I"mode"i"accessTypes"i"failMode"i"maxTrackedResourcesMultiplier"I""{?="enableForPerPSO"b1"enableReporting"b1"packPointerAddresses"b1"unpackPointerAddress"b1"forceInline"b1"enableBacktracking"b1"optimizeConstantDeref"b1"skipVertexFetchLoads"b1"enableGEPOptimization"b1"enableRuntimeStacktrace"b1"emitBoundsChecking"b1"runStandardOptimizations"b1"backtrackFailuresAssumeSafe"b1"pageDataIs32bitLength"b1"forceUnrollLoops"b1"mergeAccessChecks"b1"convertToAB"b1"arraysOfBuffersAB"b1"noInlineTrivialFunctions"b1"unrollMemCpyWA"b1"checkGlobalConstants"b1"enableTextureChecks"b1"demoteGlobalConstantsToArg"b1"argumentPointerIndirection"b1"enableThreadgroupMemoryChecks"b1"mergeThreadgroupGlobals"b1"mergeThreadgroupArguments"b1"tagThreadgroupPointers"b1"enableJumpThreading"b1"enableICBSupport"b1"enableGlobalRelocations"b1"enableTrapReporting"b1"enableRaytracing"b1"enableResourceUsageValidation"b1"enableStackOverflow"b1"enableDumpToStderr"b1"enableAccelerationStructureChecking"b1"enableRelaxedTextureArrayBindings"b1}} @ 264 (size 28)
  ivar deviceOptions : {GPUDebugDeviceOptions="retainReflection"b1"retainPSOFunctions"b1"abortOnFault"b1"enableDumpToStderr"b1} @ 292 (size 4)
  ivar globalBufferHeap : {GPUDebugBufferDescriptorHeap="s"{mutex="__m_"{_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]}}"_freeIndexList"{vector<unsigned int, std::allocator<unsigned int>>="__begin_"^I"__end_"^I"__end_cap_"{__compressed_pair<unsigned int *, std::allocator<unsigned int>>="__value_"^I}}"_bufferList"{vector<MTLGPUDebugBuffer *, std::allocator<MTLGPUDebugBuffer *>>="__begin_"^@"__end_"^@"__end_cap_"{__compressed_pair<MTLGPUDebugBuffer **, std::allocator<MTLGPUDebugBuffer *>>="__value_"^@}}"_freeIndex"Q"_argumentEncoder"@"<MTLArgumentEncoder>""_descriptorHeap"@"<MTLBuffer>"} @ 296 (size 136)
  ivar constantBufferCache : {GPUDebugConstantBufferCache="_totalUsedMemory"Q"_accessMutex"{mutex="__m_"{_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]}}"_cache"{unordered_map<GPUDebugConstantBufferCache::Key, GPUDebugConstantBufferCache::Value, GPUDebugConstantBufferCache::Key::Hash, std::equal_to<GPUDebugConstantBufferCache::Key>, std::allocator<std::pair<const GPUDebugConstantBufferCache::Key, GPUDebugConstantBufferCache::Value>>>="__table_"{__hash_table<std::__hash_value_type<GPUDebugConstantBufferCache::Key, GPUDebugConstantBufferCache::Value>, std::__unordered_map_hasher<GPUDebugConstantBufferCache::Key, std::__hash_value_type<GPUDebugConstantBufferCache::Key, GPUDebugConstantBufferCache::Value>, GPUDebugConstantBufferCache::Key::Hash, std::equal_to<GPUDebugConstantBufferCache::Key>>, std::__unordered_map_equal<GPUDebugConstantBufferCache::Key, std::__hash_value_type<GPUDebugConstantBufferCache::Key, GPUDebugConstantBufferCache::Value>, std::equal_to<GPUDebugConstantBufferCache::Key>, GPUDebugConstantBufferCache::Key::Hash>, std::allocator<std::__hash_value_type<GPUDebugConstantBufferCache::Key, GPUDebugConstantBufferCache::Value>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<GPUDebugConstantBufferCache::Key, GPUDebugConstantBufferCache::Value>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<GPUDebugConstantBufferCache::Key, GPUDebugConstantBufferCache::Value>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<GPUDebugConstantBufferCache::Key, GPUDebugConstantBufferCache::Value>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<GPUDebugConstantBufferCache::Key, GPUDebugConstantBufferCache::Value>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<GPUDebugConstantBufferCache::Key, GPUDebugConstantBufferCache::Value>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<GPUDebugConstantBufferCache::Key, GPUDebugConstantBufferCache::Value>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<GPUDebugConstantBufferCache::Key, GPUDebugConstantBufferCache::Value>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<GPUDebugConstantBufferCache::Key, GPUDebugConstantBufferCache::Value>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<GPUDebugConstantBufferCache::Key, GPUDebugConstantBufferCache::Value>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<GPUDebugConstantBufferCache::Key, std::__hash_value_type<GPUDebugConstantBufferCache::Key, GPUDebugConstantBufferCache::Value>, GPUDebugConstantBufferCache::Key::Hash, std::equal_to<GPUDebugConstantBufferCache::Key>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<GPUDebugConstantBufferCache::Key, std::__hash_value_type<GPUDebugConstantBufferCache::Key, GPUDebugConstantBufferCache::Value>, std::equal_to<GPUDebugConstantBufferCache::Key>, GPUDebugConstantBufferCache::Key::Hash>>="__value_"f}}}"_device"@"MTLGPUDebugDevice"} @ 432 (size 120)
  ivar globalICBBufferResidentList : {GlobalResidentBufferList="_iteration"I"_accessMutex"{mutex="__m_"{_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]}}"_bufferList"{list<id<MTLBuffer>, std::allocator<id<MTLBuffer>>>="__end_"{__list_node_base<id<MTLBuffer>, void *>="__prev_"^v"__next_"^v}"__size_alloc_"{__compressed_pair<unsigned long, std::allocator<std::__list_node<id<MTLBuffer>, void *>>>="__value_"Q}}} @ 552 (size 96)
  ivar uncheckedBuffer : @"<MTLBuffer>" @ 648 (size 8)
  ivar psoEnableChecksList : @"NSSet" @ 656 (size 8)
  ivar psoDisableChecksList : @"NSSet" @ 664 (size 8)
  ivar _boundsCheckOptionsData : @"NSData" @ 672 (size 8)
  ivar _argumentDescriptors : @"NSMutableArray" @ 680 (size 8)
  ivar _deviceInitFlag : {once_flag="__state_"Q} @ 688 (size 8)
  ivar _icbPipelineInit : {once_flag="__state_"Q} @ 696 (size 8)
  ivar _icbInheritVertexPipelineState : @"<MTLRenderPipelineState>" @ 704 (size 8)
  ivar _icbInheritNoneVertexPipelineState : @"<MTLRenderPipelineState>" @ 712 (size 8)
  ivar _icbInheritBuffersVertexPipelineState : @"<MTLRenderPipelineState>" @ 720 (size 8)
  ivar _icbDepthStencilState : @"<MTLDepthStencilState>" @ 728 (size 8)
  ivar _icbInheritComputePipelineState : @"<MTLComputePipelineState>" @ 736 (size 8)
  ivar _icbInheritNoneComputePipelineState : @"<MTLComputePipelineState>" @ 744 (size 8)
  ivar _icbInheritBuffersComputePipelineState : @"<MTLComputePipelineState>" @ 752 (size 8)
  ivar _icbInheritBothComputePipelineState : @"<MTLComputePipelineState>" @ 760 (size 8)
  ivar _accelerationStructureComputePipelineState : @"<MTLComputePipelineState>" @ 768 (size 8)
  property ICB_Inherit_PSO_VertexPipelineState : T@"<MTLRenderPipelineState>",R,N
  property ICB_Inherit_None_VertexPipelineState : T@"<MTLRenderPipelineState>",R,N
  property ICB_Inherit_Buffers_VertexPipelineState : T@"<MTLRenderPipelineState>",R,N
  property ICB_DepthStencilState : T@"<MTLDepthStencilState>",R,N
  property ICB_Inherit_PSO_ComputePipelineState : T@"<MTLComputePipelineState>",R,N
  property ICB_Inherit_None_ComputePipelineState : T@"<MTLComputePipelineState>",R,N
  property ICB_Inherit_Buffers_ComputePipelineState : T@"<MTLComputePipelineState>",R,N
  property ICB_Inherit_Both_ComputePipelineState : T@"<MTLComputePipelineState>",R,N
  property accelerationStructureComputePipelineState : T@"<MTLComputePipelineState>",R,N,V_accelerationStructureComputePipelineState
  property supportsResourceUsageValidation : Tc,R,N
  instance methods (140):
    - dealloc  : v16@0:8  imp=0x7ff802719100
    - .cxx_destruct  : v16@0:8  imp=0x7ff80271fb2d
    - .cxx_construct  : @16@0:8  imp=0x7ff80271fbc3
    - ICB_Inherit_Both_ComputePipelineState  : @16@0:8  imp=0x7ff80271c891
    - ICB_Inherit_Buffers_VertexPipelineState  : @16@0:8  imp=0x7ff80271c83c
    - ICB_Inherit_None_VertexPipelineState  : @16@0:8  imp=0x7ff80271c82b
    - ICB_Inherit_PSO_VertexPipelineState  : @16@0:8  imp=0x7ff80271c81a
    - newCommandQueue  : @16@0:8  imp=0x7ff80271a857
    - newDynamicLibraryFromURL:error:  : @32@0:8@16^@24  imp=0x7ff80271d947
    - newIndirectCommandBufferWithDescriptor:maxCommandCount:options:  : @40@0:8@16Q24Q32  imp=0x7ff80271c6a7
    - newRenderPipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff80271b455
    - ICB_DepthStencilState  : @16@0:8  imp=0x7ff80271c84d
    - ICB_Inherit_Buffers_ComputePipelineState  : @16@0:8  imp=0x7ff80271c880
    - ICB_Inherit_None_ComputePipelineState  : @16@0:8  imp=0x7ff80271c86f
    - ICB_Inherit_PSO_ComputePipelineState  : @16@0:8  imp=0x7ff80271c85e
    - getDynamicLibraryForBaseObject:  : @24@0:8@16  imp=0x7ff80271f874
    - newBufferWithBytesNoCopy:length:options:gpuAddress:deallocator:  : @56@0:8^v16Q24Q32Q40@?48  imp=0x7ff80271e473
    - newComputePipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff80271c087
    - newDynamicLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ff80271d92d
    - newLibraryWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80271d4dd
    - newSharedTextureWithDescriptor:  : @24@0:8@16  imp=0x7ff80271e70f
    - supportsResourceUsageValidation  : c16@0:8  imp=0x7ff80271f9ff
    - _modifyCompileOptions:  : v24@0:8^Q16  imp=0x7ff8027192e8
    - _modifyComputePipelineDescriptor:options:  : @32@0:8@16^Q24  imp=0x7ff802719e8a
    - _modifyMeshRenderPipelineDescriptor:options:  : v32@0:8@16^Q24  imp=0x7ff80271a32a
    - _modifyRenderPipelineDescriptor:options:  : @32@0:8@16^Q24  imp=0x7ff8027195a1
    - _modifyTilePipelineDescriptor:options:  : @32@0:8@16^Q24  imp=0x7ff80271a0c8
    - _prepareBinaryLinkedFunctions:  : v24@0:8@16  imp=0x7ff80271937a
    - _prepareInsertLibraries:  : v24@0:8@16  imp=0x7ff802719497
    - accelerationStructureComputePipelineState  : @16@0:8  imp=0x7ff80271fb1c
    - accelerationStructureSizesWithDescriptor:  : {?=QQQ}24@0:8@16  imp=0x7ff80271ee81
    - areWritableHeapsEnabled  : c16@0:8  imp=0x7ff80271fac2
    - deserializeInstanceAccelerationStructureFromBytes:primitiveAccelerationStructures:withDescriptor:  : @40@0:8^v16@24@32  imp=0x7ff80271f2ee
    - deserializePrimitiveAccelerationStructureFromBytes:withDescriptor:  : @32@0:8^v16@24  imp=0x7ff80271f248
    - getFunctionForBaseObject:library:  : @32@0:8@16@24  imp=0x7ff80271f96b
    - initWithBaseObject:parent:  : @32@0:8@16@24  imp=0x7ff8027182fe
    - loadDynamicLibrariesForComputeDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80271dc17
    - loadDynamicLibrariesForComputeDescriptor:options:error:  : @40@0:8@16Q24^@32  imp=0x7ff80271dc7b
    - loadDynamicLibrariesForFunction:insertLibraries:error:  : @40@0:8@16@24^@32  imp=0x7ff80271dcdf
    - loadDynamicLibrariesForFunction:insertLibraries:options:error:  : @48@0:8@16@24Q32^@40  imp=0x7ff80271dcf7
    - modifyFunctionDescriptor:  : v24@0:8@16  imp=0x7ff802719284
    - newAccelerationStructureWithBuffer:offset:  : @32@0:8@16Q24  imp=0x7ff80271f0d6
    - newAccelerationStructureWithBuffer:offset:resourceIndex:  : @40@0:8@16Q24Q32  imp=0x7ff80271f188
    - newAccelerationStructureWithDescriptor:  : @24@0:8@16  imp=0x7ff80271ef8b
    - newAccelerationStructureWithSize:  : @24@0:8Q16  imp=0x7ff80271eef7
    - newAccelerationStructureWithSize:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ff80271f033
    - newAccelerationStructureWithSize:withDescriptor:  : @32@0:8Q16@24  imp=0x7ff80271f51f
    - newArgumentEncoderWithArguments:  : @24@0:8@16  imp=0x7ff80271eaef
    - newArgumentEncoderWithArguments:structType:  : @32@0:8@16^@24  imp=0x7ff80271ea67
    - newArgumentEncoderWithBufferBinding:  : @24@0:8@16  imp=0x7ff80271fa18
    - newArgumentEncoderWithLayout:  : @24@0:8@16  imp=0x7ff80271ee5b
    - newBinaryArchiveWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80271e14a
    - newBinaryLibraryWithOptions:url:error:  : @40@0:8Q16@24^@32  imp=0x7ff80271e1c8
    - newBufferWithBytes:length:options:  : @40@0:8r^v16Q24Q32  imp=0x7ff80271e2d6
    - newBufferWithBytes:length:options:gpuAddress:  : @48@0:8r^v16Q24Q32Q40  imp=0x7ff80271e46b
    - newBufferWithBytesNoCopy:length:options:deallocator:  : @48@0:8^v16Q24Q32@?40  imp=0x7ff80271e35c
    - newBufferWithDescriptor:  : @24@0:8@16  imp=0x7ff80271e47b
    - newBufferWithIOSurface:  : @24@0:8^{__IOSurface=}16  imp=0x7ff80271e3f1
    - newBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ff80271e255
    - newBufferWithLength:options:gpuAddress:  : @40@0:8Q16Q24Q32  imp=0x7ff80271e463
    - newCommandQueueWithDescriptor:  : @24@0:8@16  imp=0x7ff80271a7e2
    - newCommandQueueWithMaxCommandBufferCount:  : @24@0:8Q16  imp=0x7ff80271a88f
    - newComputePipelineStateWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80271c24e
    - newComputePipelineStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80271c06d
    - newComputePipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff80271c2ae
    - newComputePipelineStateWithFunction:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80271c54a
    - newComputePipelineStateWithFunction:error:  : @32@0:8@16^@24  imp=0x7ff80271c4dc
    - newComputePipelineStateWithFunction:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff80271c5b9
    - newComputePipelineStateWithFunction:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff80271c626
    - newDagStringWithGraphs:  : @24@0:8@16  imp=0x7ff80271d513
    - newDefaultLibrary  : @16@0:8  imp=0x7ff80271cef2
    - newDefaultLibraryWithBundle:error:  : @32@0:8@16^@24  imp=0x7ff80271cf7d
    - newDynamicLibrary:computeDescriptor:error:  : @40@0:8@16@24^@32  imp=0x7ff80271db06
    - newDynamicLibrary:error:  : @32@0:8@16^@24  imp=0x7ff80271da2d
    - newDynamicLibraryWithURL:options:error:  : @40@0:8@16Q24^@32  imp=0x7ff80271d961
    - newHeapWithDescriptor:  : @24@0:8@16  imp=0x7ff80271e4ed
    - newInternalBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ff802719264
    - newIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff80271f5fc
    - newLibraryWithCIFilters:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ff80271cce0
    - newLibraryWithCIFiltersForComputePipeline:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ff80271c8a2
    - newLibraryWithDAG:functions:error:  : @40@0:8@16@24^@32  imp=0x7ff80271d014
    - newLibraryWithData:error:  : @32@0:8@16^@24  imp=0x7ff80271d5ca
    - newLibraryWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80271d4ef
    - newLibraryWithDescriptorSPI:error:  : @32@0:8@16^@24  imp=0x7ff80271d501
    - newLibraryWithFile:error:  : @32@0:8@16^@24  imp=0x7ff80271d533
    - newLibraryWithImageFilterFunctionsSPI:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ff80271cace
    - newLibraryWithSource:options:completionHandler:  : v40@0:8@16@24@?32  imp=0x7ff80271d855
    - newLibraryWithSource:options:error:  : @40@0:8@16@24^@32  imp=0x7ff80271d6f8
    - newLibraryWithStitchedDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80271d2ed
    - newLibraryWithStitchedDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80271d24d
    - newLibraryWithStitchedDescriptorSPI:error:  : @32@0:8@16^@24  imp=0x7ff80271d43d
    - newLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ff80271d661
    - newModifyPluginData:  : @24@0:8@16  imp=0x7ff802719315
    - newRemoteTextureView:parentTexture:  : @32@0:8@16@24  imp=0x7ff80271e84a
    - newRenderPipelineStateWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80271b3e1
    - newRenderPipelineStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80271a8e5
    - newRenderPipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff80271a8ff
    - newRenderPipelineStateWithMeshDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80271bdaa
    - newRenderPipelineStateWithMeshDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80271be0a
    - newRenderPipelineStateWithMeshDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff80271be24
    - newRenderPipelineStateWithMeshDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff80271bbbe
    - newRenderPipelineStateWithTileDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80271b91d
    - newRenderPipelineStateWithTileDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80271b97d
    - newRenderPipelineStateWithTileDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff80271b997
    - newRenderPipelineStateWithTileDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff80271b76b
    - newResidencySetWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80271f683
    - newSharedTextureWithHandle:  : @24@0:8@16  imp=0x7ff80271e6a6
    - newSharedTextureWithHandle:withResourceIndex:  : @32@0:8@16Q24  imp=0x7ff80271e778
    - newStageArgumentBuffer  : @16@0:8  imp=0x7ff80271923a
    - newStageBufferArgumentEncoder  : @16@0:8  imp=0x7ff80271920c
    - newTextureWithBytesNoCopy:length:descriptor:deallocator:  : @48@0:8^v16Q24@32@?40  imp=0x7ff80271e9fe
    - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ff80271e56b
    - newTextureWithDescriptor:iosurface:plane:  : @40@0:8@16^{__IOSurface=}24Q32  imp=0x7ff80271e63d
    - newTextureWithDescriptor:iosurface:plane:slice:  : @48@0:8@16^{__IOSurface=}24Q32Q40  imp=0x7ff80271e7e1
    - newTextureWithSurface:buffer:  : @32@0:8Q16Q24  imp=0x7ff80271e5d4
    - newTiledTextureWithBytesNoCopy:length:deallocator:descriptor:offset:bytesPerRow:  : @64@0:8^v16Q24@?32@40Q48Q56  imp=0x7ff80271e985
    - newTiledTextureWithBytesNoCopy:length:descriptor:offset:bytesPerRow:  : @56@0:8^v16Q24@32Q40Q48  imp=0x7ff80271e90c
    - newVisibleFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff80271f586
    - onComputePipelineCreated:  : v24@0:8@16  imp=0x7ff80271a79c
    - onRenderPipelineCreated:  : v24@0:8@16  imp=0x7ff80271a4df
    - setGPUCompilerSPIOptionShaderValidation:options:  : @32@0:8@16Q24  imp=0x7ff802719a63
    - setWritableHeapsEnabled:  : v20@0:8c16  imp=0x7ff80271faed
    - supportsArgumentBuffersTier2  : c16@0:8  imp=0x7ff80271f6fa
    - supportsCMPIndirectCommandBuffers  : c16@0:8  imp=0x7ff80271f711
    - supportsForkJoin  : c16@0:8  imp=0x7ff80271f861
    - supportsFunctionPointersFromRender  : c16@0:8  imp=0x7ff80271f7e6
    - supportsGFXIndirectCommandBuffers  : c16@0:8  imp=0x7ff80271f74c
    - supportsGlobalVariableBindings  : c16@0:8  imp=0x7ff80271f869
    - supportsRayTracingPerPrimitiveData  : c16@0:8  imp=0x7ff80271fab7
    - supportsRaytracing  : c16@0:8  imp=0x7ff80271f80a
    - supportsRaytracingFromRender  : c16@0:8  imp=0x7ff80271f81e
    - supportsRenderDynamicLibraries  : c16@0:8  imp=0x7ff80271f787
    - supportsSharedFunctionTables  : c16@0:8  imp=0x7ff80271f7f8
    - supportsStackOverflowErrorCode  : c16@0:8  imp=0x7ff80271f859
    - unwrapAndModifyComputePipelineDescriptor:options:  : @32@0:8^@16^Q24  imp=0x7ff80271a058
    - unwrapAndModifyMeshRenderPipelineDescriptor:options:  : @32@0:8@16^Q24  imp=0x7ff80271a472
    - unwrapAndModifyRenderPipelineDescriptor:options:  : @32@0:8^@16^Q24  imp=0x7ff8027199f3
    - unwrapAndModifyTileRenderPipelineDescriptor:options:  : @32@0:8^@16^Q24  imp=0x7ff80271a2ba
    - unwrapStitchedLibraryDescriptor:  : @24@0:8@16  imp=0x7ff80271d15f
    - validateRaytracing  : v16@0:8  imp=0x7ff80271ee63

## MTLGPUDebugDynamicLibrary : MTLToolsDynamicLibrary

- address: 0x7ff843af5b98  ro: 0x7ff8403b46f8
- instance size: 56  ivar start: 48  flags: 0x0
  ivar _imageData : @"MTLGPUDebugImageData" @ 48 (size 8)
  property imageData : T@"MTLGPUDebugImageData",R,N,V_imageData
  property binaryData : T@"NSObject<OS_dispatch_data>",R
  property reflectionData : T@"NSObject<OS_dispatch_data>",R
  property exportedFunctions : T@"NSArray",R
  property exportedVariables : T@"NSArray",R
  property importedSymbols : T@"NSArray",R
  property importedLibraries : T@"NSArray",R
  property libraryPath : T@"NSString",R
  property libraryUUID : Tr^{?=[32C]},R
  property relocations : T@"NSArray",C,N
  property debugInstrumentationData : T@"MTLDebugInstrumentationData",&,N
  property shaderValidationEnabled : Tc,R,N
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property installName : T@"NSString",R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ff8027f9148
    - prepareForUsage  : v16@0:8  imp=0x7ff8027f9090
    - imageData  : @16@0:8  imp=0x7ff8027f918a
    - initWithDynamicLibrary:device:  : @32@0:8@16@24  imp=0x7ff8027f9061

## MTLGPUDebugFunction : MTLToolsFunction

- address: 0x7ff843af5648  ro: 0x7ff8403b0868
- instance size: 160  ivar start: 48  flags: 0x4
  ivar data : @"MTLGPUDebugImageData" @ 48 (size 8)
  ivar _argumentLayoutsMutex : {mutex="__m_"{_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]}} @ 56 (size 64)
  ivar _argumentLayouts : {unordered_map<unsigned int, std::unique_ptr<GPUDebugArgumentEncoderLayout>, std::hash<unsigned int>, std::equal_to<unsigned int>, std::allocator<std::pair<const unsigned int, std::unique_ptr<GPUDebugArgumentEncoderLayout>>>>="__table_"{__hash_table<std::__hash_value_type<unsigned int, std::unique_ptr<GPUDebugArgumentEncoderLayout>>, std::__unordered_map_hasher<unsigned int, std::__hash_value_type<unsigned int, std::unique_ptr<GPUDebugArgumentEncoderLayout>>, std::hash<unsigned int>, std::equal_to<unsigned int>>, std::__unordered_map_equal<unsigned int, std::__hash_value_type<unsigned int, std::unique_ptr<GPUDebugArgumentEncoderLayout>>, std::equal_to<unsigned int>, std::hash<unsigned int>>, std::allocator<std::__hash_value_type<unsigned int, std::unique_ptr<GPUDebugArgumentEncoderLayout>>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, std::unique_ptr<GPUDebugArgumentEncoderLayout>>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, std::unique_ptr<GPUDebugArgumentEncoderLayout>>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, std::unique_ptr<GPUDebugArgumentEncoderLayout>>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, std::unique_ptr<GPUDebugArgumentEncoderLayout>>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, std::unique_ptr<GPUDebugArgumentEncoderLayout>>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, std::unique_ptr<GPUDebugArgumentEncoderLayout>>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, std::unique_ptr<GPUDebugArgumentEncoderLayout>>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<unsigned int, std::unique_ptr<GPUDebugArgumentEncoderLayout>>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, std::unique_ptr<GPUDebugArgumentEncoderLayout>>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<unsigned int, std::__hash_value_type<unsigned int, std::unique_ptr<GPUDebugArgumentEncoderLayout>>, std::hash<unsigned int>, std::equal_to<unsigned int>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<unsigned int, std::__hash_value_type<unsigned int, std::unique_ptr<GPUDebugArgumentEncoderLayout>>, std::equal_to<unsigned int>, std::hash<unsigned int>>>="__value_"f}}} @ 120 (size 40)
  instance methods (14):
    - dealloc  : v16@0:8  imp=0x7ff8027dc9ed
    - .cxx_destruct  : v16@0:8  imp=0x7ff8027dca2f
    - .cxx_construct  : @16@0:8  imp=0x7ff8027dca5c
    - _initImageData  : v16@0:8  imp=0x7ff8027dbab3
    - initWithFunction:library:  : @32@0:8@16@24  imp=0x7ff8027dba84
    - newArgumentEncoderWithBufferIndex:  : @24@0:8Q16  imp=0x7ff8027dc974
    - newArgumentEncoderWithBufferIndex:pipelineLibrary:  : @32@0:8Q16@24  imp=0x7ff8027dc9a6
    - newArgumentEncoderWithBufferIndex:reflection:  : @32@0:8Q16^@24  imp=0x7ff8027dc98e
    - newArgumentEncoderWithBufferIndex:reflection:binaryArchives:  : @40@0:8Q16^@24@32  imp=0x7ff8027dc9d5
    - newArgumentEncoderWithBufferIndex:reflection:pipelineLibrary:  : @40@0:8Q16^@24@32  imp=0x7ff8027dc9c0
    - newArgumentEncoderWithBufferIndex:reflection:pipelineLibrary:binaryArchives:  : @48@0:8Q16^@24@32@40  imp=0x7ff8027dc36f
    - prepareForBinaryFunctionUsage  : v16@0:8  imp=0x7ff8027dbb2a
    - prepareForComputePipelineUsage  : v16@0:8  imp=0x7ff8027dbb18
    - prepareForRenderPipelineUsage  : v16@0:8  imp=0x7ff8027dbb06
  class methods (3):
    - convertUserType:  : @24@0:8@16  imp=0x7ff8027dbb94
    - internalArrayTypeFromUserArrayType:  : @24@0:8@16  imp=0x7ff8027dbc0d
    - internalStructTypeFromUserStructType:  : @24@0:8@16  imp=0x7ff8027dbe4c

## MTLGPUDebugFunctionHandle : MTLToolsFunctionHandle

- address: 0x7ff843af50a8  ro: 0x7ff8403a9d28
- instance size: 48  ivar start: 48  flags: 0x0
  instance methods (2):
    - initWithFunctionHandle:computePiplineState:function:  : @40@0:8@16@24@32  imp=0x7ff8027b2b82
    - initWithFunctionHandle:renderPipelineState:stage:function:  : @48@0:8@16@24Q32@40  imp=0x7ff8027b2bb1

## MTLGPUDebugGPULog : NSObject

- address: 0x7ff843af3280  ro: 0x7ff84037e988
- instance size: 72  ivar start: 8  flags: 0x0
  ivar _image : @"MTLGPUDebugImageData" @ 8 (size 8)
  ivar _errorStackTrace : @"NSArray" @ 16 (size 8)
  ivar _callIndex : Q @ 24 (size 8)
  ivar _type : Q @ 32 (size 8)
  ivar _encoderLabel : @"NSString" @ 40 (size 8)
  ivar _function : @"<MTLFunction>" @ 48 (size 8)
  ivar _debugLocation : @"<MTLFunctionLogDebugLocation>" @ 56 (size 8)
  ivar _pipelineIdentifier : @"NSString" @ 64 (size 8)
  property locationDescription : T@"NSString",R,N
  property functionDescription : T@"NSString",R,N
  property image : T@"MTLGPUDebugImageData",&,N,V_image
  property errorStackTrace : T@"NSArray",&,N,V_errorStackTrace
  property callIndex : TQ,N,V_callIndex
  property type : TQ,N,V_type
  property encoderLabel : T@"NSString",&,N,V_encoderLabel
  property function : T@"<MTLFunction>",&,N,V_function
  property debugLocation : T@"<MTLFunctionLogDebugLocation>",&,N,V_debugLocation
  property pipelineIdentifier : T@"NSString",&,N,V_pipelineIdentifier
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (19):
    - dealloc  : v16@0:8  imp=0x7ff8026f974b
    - setType:  : v24@0:8Q16  imp=0x7ff8026f9cb4
    - type  : Q16@0:8  imp=0x7ff8026f9caa
    - setImage:  : v24@0:8@16  imp=0x7ff8026f9c6e
    - errorStackTrace  : @16@0:8  imp=0x7ff8026f9c7d
    - callIndex  : Q16@0:8  imp=0x7ff8026f9c96
    - debugLocation  : @16@0:8  imp=0x7ff8026f9cf0
    - encoderLabel  : @16@0:8  imp=0x7ff8026f9cbe
    - function  : @16@0:8  imp=0x7ff8026f9cd7
    - functionDescription  : @16@0:8  imp=0x7ff8026f97b1
    - image  : @16@0:8  imp=0x7ff8026f9c64
    - locationDescription  : @16@0:8  imp=0x7ff8026f9968
    - pipelineIdentifier  : @16@0:8  imp=0x7ff8026f9d09
    - setCallIndex:  : v24@0:8Q16  imp=0x7ff8026f9ca0
    - setDebugLocation:  : v24@0:8@16  imp=0x7ff8026f9cfa
    - setEncoderLabel:  : v24@0:8@16  imp=0x7ff8026f9cc8
    - setErrorStackTrace:  : v24@0:8@16  imp=0x7ff8026f9c87
    - setFunction:  : v24@0:8@16  imp=0x7ff8026f9ce1
    - setPipelineIdentifier:  : v24@0:8@16  imp=0x7ff8026f9d13

## MTLGPUDebugHeap : MTLToolsHeap

- address: 0x7ff843af4e28  ro: 0x7ff8403a74e0
- instance size: 136  ivar start: 36  flags: 0x4
  ivar _enableResourceUsageValidation : c @ 36 (size 1)
  ivar _bufferLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 40 (size 4)
  ivar _bufferIndices : {vector<unsigned int, std::allocator<unsigned int>>="__begin_"^I"__end_"^I"__end_cap_"{__compressed_pair<unsigned int *, std::allocator<unsigned int>>="__value_"^I}} @ 48 (size 24)
  ivar _textureLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 72 (size 4)
  ivar _textureIndicesAndTypes : {vector<std::pair<unsigned int, MTLTextureType>, std::allocator<std::pair<unsigned int, MTLTextureType>>>="__begin_"^v"__end_"^v"__end_cap_"{__compressed_pair<std::pair<unsigned int, MTLTextureType> *, std::allocator<std::pair<unsigned int, MTLTextureType>>>="__value_"^v}} @ 80 (size 24)
  ivar _accelerationStructureLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 104 (size 4)
  ivar _accelerationStructureIndices : {vector<unsigned int, std::allocator<unsigned int>>="__begin_"^I"__end_"^I"__end_cap_"{__compressed_pair<unsigned int *, std::allocator<unsigned int>>="__value_"^I}} @ 112 (size 24)
  instance methods (18):
    - .cxx_destruct  : v16@0:8  imp=0x7ff80279f07d
    - .cxx_construct  : @16@0:8  imp=0x7ff80279f0e1
    - initWithHeap:descriptor:device:  : @40@0:8@16@24@32  imp=0x7ff80279e3de
    - _newGPUDebugAccelerationStructure:  : @24@0:8@16  imp=0x7ff80279ed05
    - enumerateAccelerationStructureIndices:  : v24@0:8@?16  imp=0x7ff80279eca0
    - enumerateBufferIndices:  : v24@0:8@?16  imp=0x7ff80279ebd6
    - enumerateTextureIndicesAndTypes:  : v24@0:8@?16  imp=0x7ff80279ec3b
    - newAccelerationStructureWithDescriptor:  : @24@0:8@16  imp=0x7ff80279ef0f
    - newAccelerationStructureWithDescriptor:offset:  : @32@0:8@16Q24  imp=0x7ff80279efa4
    - newAccelerationStructureWithSize:  : @24@0:8Q16  imp=0x7ff80279eed0
    - newAccelerationStructureWithSize:offset:  : @32@0:8Q16Q24  imp=0x7ff80279ef65
    - newAccelerationStructureWithSize:offset:resourceIndex:  : @40@0:8Q16Q24Q32  imp=0x7ff80279f03e
    - newAccelerationStructureWithSize:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ff80279efff
    - newBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ff80279e45e
    - newBufferWithLength:options:offset:  : @40@0:8Q16Q24Q32  imp=0x7ff80279e666
    - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ff80279e6f0
    - newTextureWithDescriptor:offset:  : @32@0:8@16Q24  imp=0x7ff80279e912
    - notifyResourceReleasing:  : v24@0:8@16  imp=0x7ff80279e99c

## MTLGPUDebugImageData : NSObject

- address: 0x7ff843af3848  ro: 0x7ff840385580
- instance size: 200  ivar start: 8  flags: 0x214
  ivar constantDataBuffer : @"MTLGPUDebugBuffer" @ 8 (size 8)
  ivar _device : @"MTLGPUDebugDevice" @ 16 (size 8)
  ivar _constantDataMutex : {mutex="__m_"{_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]}} @ 24 (size 64)
  ivar _constantDataBufferIndex : Q @ 88 (size 8)
  ivar _constantDataKeyPair : {KeyBufferPair="key"{Key="hash"{?="key"[32C]}"data"@"NSData"}"buffer"@"<MTLBuffer>"} @ 96 (size 48)
  ivar _loadedImageName : @"NSString" @ 144 (size 8)
  ivar _debugInstrumentationData : @"MTLDebugInstrumentationData" @ 152 (size 8)
  ivar _imageType : i @ 160 (size 4)
  ivar _imageID : Q @ 168 (size 8)
  ivar _functionType : Q @ 176 (size 8)
  ivar _function : @"MTLGPUDebugFunction" @ 184 (size 8)
  ivar _dynamicLibrary : @"MTLGPUDebugDynamicLibrary" @ 192 (size 8)
  property loadedImageName : T@"NSString",R,N
  property imageType : Ti,R,N
  property debugInstrumentationData : T@"MTLDebugInstrumentationData",R,N
  property functionType : TQ,R,N
  property function : T@"MTLGPUDebugFunction",R,W,N
  property dynamicLibrary : T@"MTLGPUDebugDynamicLibrary",R,W,N
  instance methods (16):
    - dealloc  : v16@0:8  imp=0x7ff802713c04
    - .cxx_destruct  : v16@0:8  imp=0x7ff802713c75
    - .cxx_construct  : @16@0:8  imp=0x7ff802713ca8
    - loadedImageName  : @16@0:8  imp=0x7ff802713baf
    - _applyConstantRelocation  : v16@0:8  imp=0x7ff8027137c9
    - _applyConstantRelocation:  : v24@0:8@16  imp=0x7ff802713815
    - _applyImageIDRelocation:  : v24@0:8@16  imp=0x7ff802713952
    - debugInstrumentationData  : @16@0:8  imp=0x7ff802713beb
    - dynamicLibrary  : @16@0:8  imp=0x7ff802713bbc
    - function  : @16@0:8  imp=0x7ff802713bcd
    - functionType  : Q16@0:8  imp=0x7ff802713bde
    - imageType  : i16@0:8  imp=0x7ff802713bf8
    - initWithDynamicLibrary:  : @24@0:8@16  imp=0x7ff8027135ca
    - initWithFunction:  : @24@0:8@16  imp=0x7ff8027136a1
    - initWithFunction:debugInstrumentationData:  : @32@0:8@16@24  imp=0x7ff8027136e4
    - setConstantData:  : v24@0:8@16  imp=0x7ff802713a90

## MTLGPUDebugIndirectCommandBuffer : MTLToolsIndirectCommandBuffer

- address: 0x7ff843af4f68  ro: 0x7ff8403a9ae8
- instance size: 128  ivar start: 56  flags: 0x0
  ivar _hasRender : B @ 56 (size 1)
  ivar _hasCompute : B @ 57 (size 1)
  ivar _inheritsBuffers : B @ 58 (size 1)
  ivar _inheritsPipelineState : B @ 59 (size 1)
  ivar _argumentStorage : @"<MTLBuffer>" @ 64 (size 8)
  ivar _vertexKernelDrawOrDispatchIDBuffer : @"<MTLBuffer>" @ 72 (size 8)
  ivar _fragmentDrawIDBuffer : @"<MTLBuffer>" @ 80 (size 8)
  ivar _meshDrawIDBuffer : @"<MTLBuffer>" @ 88 (size 8)
  ivar _objectDrawIDBuffer : @"<MTLBuffer>" @ 96 (size 8)
  ivar _maxCommands : S @ 104 (size 2)
  ivar _maxVertexBindings : C @ 106 (size 1)
  ivar _maxFragmentBindings : C @ 107 (size 1)
  ivar _maxKernelBindings : C @ 108 (size 1)
  ivar _maxThreadgroupBindings : C @ 109 (size 1)
  ivar _maxObjectBindings : C @ 110 (size 1)
  ivar _maxMeshBindings : C @ 111 (size 1)
  ivar _mayContainDrawMeshes : B @ 112 (size 1)
  ivar _commandByteStride : S @ 114 (size 2)
  ivar _originalResourceOptions : Q @ 120 (size 8)
  property internalICBBuffer : T@"<MTLBuffer>",R,N
  property internalDispatchIDBuffer : T@"<MTLBuffer>",R,N
  property internalVertexDrawIDBuffer : T@"<MTLBuffer>",R,N
  property internalFragmentDrawIDBuffer : T@"<MTLBuffer>",R,N
  property internalMeshDrawIDBuffer : T@"<MTLBuffer>",R,N
  property internalObjectDrawIDBuffer : T@"<MTLBuffer>",R,N
  property maxCommands : TQ,R,N
  property maxVertexBindings : TQ,R,N
  property maxFragmentBindings : TQ,R,N
  property maxKernelBindings : TQ,R,N
  property maxObjectBindings : TQ,R,N
  property maxMeshBindings : TQ,R,N
  property mayContainDrawMeshes : Tc,R,N
  property commandByteStride : TQ,R,N
  property inheritsPipelineState : Tc,R,N
  property inheritsBuffers : Tc,R,N
  property baseObject : T@"<MTLIndirectCommandBufferSPI>",&,D,N
  property length : TQ,R,N
  property gpuAddress : TQ,R,N
  property underlyingGPUAddress : TQ,R,N
  property responsibleProcess : Ti
  property allocationID : TQ,R
  property protectionOptions : TQ,R
  property unfilteredResourceOptions : TQ,R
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
  instance methods (40):
    - dealloc  : v16@0:8  imp=0x7ff8027b2b00
    - length  : Q16@0:8  imp=0x7ff8027b2aa7
    - maxMeshBindings  : Q16@0:8  imp=0x7ff8027b21b4
    - resourceOptions  : Q16@0:8  imp=0x7ff8027b2aef
    - inheritsBuffers  : c16@0:8  imp=0x7ff8027b21e7
    - setBuffer:offset:attributeStride:atIndex:forStage:commandIndex:  : v64@0:8@16Q24Q32Q40Q48Q56  imp=0x7ff8027b2370
    - commandByteStride  : Q16@0:8  imp=0x7ff8027b21d6
    - cpuCacheMode  : Q16@0:8  imp=0x7ff8027b2ac5
    - gpuAddress  : Q16@0:8  imp=0x7ff8027b2a4a
    - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff8027b2a7c
    - handleForOffset:  : Q24@0:8Q16  imp=0x7ff8027b2a2a
    - hazardTrackingMode  : Q16@0:8  imp=0x7ff8027b2ad9
    - indirectComputeCommandAtIndex:  : @24@0:8Q16  imp=0x7ff8027b275b
    - indirectRenderCommandAtIndex:  : @24@0:8Q16  imp=0x7ff8027b26f6
    - inheritsPipelineState  : c16@0:8  imp=0x7ff8027b21f8
    - initWithIndirectCommandBuffer:descriptor:maxCommandCount:resourceOptions:device:  : @56@0:8@16@24Q32Q40@48  imp=0x7ff8027b1cd4
    - internalDispatchIDBuffer  : @16@0:8  imp=0x7ff8027b221a
    - internalFragmentDrawIDBuffer  : @16@0:8  imp=0x7ff8027b223c
    - internalICBBuffer  : @16@0:8  imp=0x7ff8027b2209
    - internalMeshDrawIDBuffer  : @16@0:8  imp=0x7ff8027b224d
    - internalObjectDrawIDBuffer  : @16@0:8  imp=0x7ff8027b225e
    - internalVertexDrawIDBuffer  : @16@0:8  imp=0x7ff8027b222b
    - maxCommands  : Q16@0:8  imp=0x7ff8027b215f
    - maxFragmentBindings  : Q16@0:8  imp=0x7ff8027b2181
    - maxKernelBindings  : Q16@0:8  imp=0x7ff8027b2192
    - maxObjectBindings  : Q16@0:8  imp=0x7ff8027b21a3
    - maxVertexBindings  : Q16@0:8  imp=0x7ff8027b2170
    - mayContainDrawMeshes  : c16@0:8  imp=0x7ff8027b21c5
    - onExecuteWithComputeEncoder:  : v24@0:8@16  imp=0x7ff8027b26f0
    - onExecuteWithRenderEncoder:  : v24@0:8@16  imp=0x7ff8027b26ea
    - resetAtIndex:  : v24@0:8Q16  imp=0x7ff8027b226f
    - setBuffer:offset:atIndex:forStage:commandIndex:  : v56@0:8@16Q24Q32Q40Q48  imp=0x7ff8027b2348
    - setComputePipelineStateBuffers:commandIndex:  : v32@0:8@16Q24  imp=0x7ff8027b2611
    - setRenderPipelineStateBuffers:commandIndex:  : v32@0:8@16Q24  imp=0x7ff8027b25a2
    - setTessellationControlPointIndexBuffer:offset:commandIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8027b253c
    - setThreadgroupMemoryLength:atIndex:commandIndex:  : v40@0:8Q16Q24Q32  imp=0x7ff8027b2680
    - storageMode  : Q16@0:8  imp=0x7ff8027b2aaf
    - underlyingGPUAddress  : Q16@0:8  imp=0x7ff8027b2a6a
    - useWithComputeEncoder:usage:  : v32@0:8@16Q24  imp=0x7ff8027b27c0
    - useWithRenderEncoder:usage:stages:  : v48@0:8@16Q24{optional<unsigned long>=(?=cQ)B}32  imp=0x7ff8027b284f

## MTLGPUDebugIndirectComputeCommand : MTLToolsIndirectComputeCommand

- address: 0x7ff843af4018  ro: 0x7ff840393880
- instance size: 48  ivar start: 40  flags: 0x0
  ivar _commandIndex : Q @ 40 (size 8)
  instance methods (12):
    - dealloc  : v16@0:8  imp=0x7ff80274623e
    - setKernelBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8027460aa
    - clearBarrier  : v16@0:8  imp=0x7ff80274606a
    - concurrentDispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ff8027461ec
    - concurrentDispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ff80274619a
    - initWithIndirectComputeCommand:commandIndex:indirectCommandBuffer:  : @40@0:8@16Q24@32  imp=0x7ff802745fb1
    - reset  : v16@0:8  imp=0x7ff802745ff8
    - setBarrier  : v16@0:8  imp=0x7ff80274604a
    - setComputePipelineState:  : v24@0:8@16  imp=0x7ff802746129
    - setKernelBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff8027460c6
    - setStageInRegion:  : v64@0:8{?={?=QQQ}{?=QQQ}}16  imp=0x7ff80274608a
    - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ff8027460fb

## MTLGPUDebugIndirectRenderCommand : MTLToolsIndirectRenderCommand

- address: 0x7ff843af4388  ro: 0x7ff840396860
- instance size: 48  ivar start: 40  flags: 0x0
  ivar _commandIndex : Q @ 40 (size 8)
  instance methods (9):
    - dealloc  : v16@0:8  imp=0x7ff80275500d
    - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802754e84
    - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802754df4
    - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:  : v112@0:8Q16Q24Q32@40Q48@56Q64Q72Q80@88Q96Q104  imp=0x7ff802754f73
    - initWithIndirectRenderCommand:commandIndex:indirectCommandBuffer:  : @40@0:8@16Q24@32  imp=0x7ff802754dad
    - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802754e45
    - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802754ec3
    - setRenderPipelineState:  : v24@0:8@16  imp=0x7ff802754f02
    - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff802754e10

## MTLGPUDebugIntersectionFunctionTable : MTLToolsIntersectionFunctionTable

- address: 0x7ff843af3e38  ro: 0x7ff8403923c0
- instance size: 112  ivar start: 64  flags: 0x0
  ivar _gpuIdentifier : Q @ 64 (size 8)
  ivar _functionCount : Q @ 72 (size 8)
  ivar _computePipelineState : @"MTLGPUDebugComputePipelineState" @ 80 (size 8)
  ivar _renderPipelineState : @"MTLGPUDebugRenderPipelineState" @ 88 (size 8)
  ivar _handleBuffer : @"<MTLBuffer>" @ 96 (size 8)
  ivar _stage : Q @ 104 (size 8)
  property baseObject : T@"<MTLIntersectionFunctionTable>",&,D,N
  property length : TQ,R,N
  property gpuAddress : TQ,R,N
  property underlyingGPUAddress : TQ,R,N
  property responsibleProcess : Ti
  property allocationID : TQ,R
  property protectionOptions : TQ,R
  property unfilteredResourceOptions : TQ,R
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
  instance methods (19):
    - dealloc  : v16@0:8  imp=0x7ff80273d0a9
    - length  : Q16@0:8  imp=0x7ff80273d0a1
    - _initHandleBuffer  : v16@0:8  imp=0x7ff80273cb49
    - _setupIdentifier  : v16@0:8  imp=0x7ff80273cbd5
    - bufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff80273cea3
    - gpuAddress  : Q16@0:8  imp=0x7ff80273d07e
    - handleForOffset:  : Q24@0:8Q16  imp=0x7ff80273d06d
    - initWithIntersectionFunctionTable:device:descriptor:  : @40@0:8@16@24@32  imp=0x7ff80273c8d3
    - initWithIntersectionFunctionTable:device:descriptor:computePipelineState:  : @48@0:8@16@24@32@40  imp=0x7ff80273c98a
    - initWithIntersectionFunctionTable:device:descriptor:renderPipelineState:stage:  : @56@0:8@16@24@32@40Q48  imp=0x7ff80273ca60
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80273cecf
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff80273cf4d
    - setFunction:atIndex:  : v32@0:8@16Q24  imp=0x7ff80273cdfe
    - setFunctions:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80273ce52
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80273cfa1
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80273d01c
    - underlyingGPUAddress  : Q16@0:8  imp=0x7ff80273d08f
    - useWithComputeEncoder:usage:  : v32@0:8@16Q24  imp=0x7ff80273cd2a
    - useWithRenderEncoder:usage:stages:  : v48@0:8@16Q24{optional<unsigned long>=(?=cQ)B}32  imp=0x7ff80273cd8d

## MTLGPUDebugLibrary : MTLToolsLibrary

- address: 0x7ff843af3578  ro: 0x7ff840380a10
- instance size: 36  ivar start: 36  flags: 0x0
  instance methods (11):
    - initWithLibrary:device:  : @32@0:8@16@24  imp=0x7ff802708cda
    - newFunctionWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff802708dba
    - newFunctionWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff802708d09
    - newFunctionWithName:  : @24@0:8@16  imp=0x7ff8027090ad
    - newFunctionWithName:constantValues:completionHandler:  : v40@0:8@16@24@?32  imp=0x7ff80270919d
    - newFunctionWithName:constantValues:error:  : @40@0:8@16@24^@32  imp=0x7ff80270911d
    - newFunctionWithName:constantValues:functionCache:error:  : @48@0:8@16@24@32^@40  imp=0x7ff802709263
    - newFunctionWithName:constantValues:pipelineLibrary:completionHandler:  : v48@0:8@16@24@32@?40  imp=0x7ff80270930d
    - newFunctionWithName:constantValues:pipelineLibrary:error:  : @48@0:8@16@24@32^@40  imp=0x7ff8027092b8
    - newIntersectionFunctionWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff802708edb
    - newIntersectionFunctionWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff802708ffc

## MTLGPUDebugParallelRenderCommandEncoder : MTLToolsParallelRenderCommandEncoder

- address: 0x7ff843af50f8  ro: 0x7ff8403a9de0
- instance size: 52  ivar start: 48  flags: 0x0
  ivar _encoderID : I @ 48 (size 4)
  instance methods (2):
    - initWithParallelRenderCommandEncoder:parent:descriptor:encoderID:  : @44@0:8@16@24@32I40  imp=0x7ff8027b2be3
    - renderCommandEncoder  : @16@0:8  imp=0x7ff8027b2c26

## MTLGPUDebugPipelineStateInfoEncoder : NSObject

- address: 0x7ff843af4888  ro: 0x7ff84039c208
- instance size: 16  ivar start: 8  flags: 0x10
  ivar _argumentEncoder : @"<MTLArgumentEncoder>" @ 8 (size 8)
  property encodedLength : TQ,R,N
  instance methods (6):
    - dealloc  : v16@0:8  imp=0x7ff80277ff0d
    - initWithDevice:  : @24@0:8@16  imp=0x7ff80277f4f2
    - encodedLength  : Q16@0:8  imp=0x7ff80277fef7
    - setArgumentBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff80277fa5e
    - setComputePipelineState:  : v24@0:8@16  imp=0x7ff80277fd1a
    - setRenderPipelineState:  : v24@0:8@16  imp=0x7ff80277fac0

## MTLGPUDebugRenderCommandEncoder : MTLToolsRenderCommandEncoder

- address: 0x7ff843af30c8  ro: 0x7ff84037da00
- instance size: 9096  ivar start: 52  flags: 0x4
  ivar useResourceIteration : I @ 52 (size 4)
  ivar _tileStageActive : B @ 56 (size 1)
  ivar _tileStageUsed : B @ 57 (size 1)
  ivar _fragmentStageActive : B @ 58 (size 1)
  ivar _vertexStageActive : B @ 59 (size 1)
  ivar _objectStageActive : B @ 60 (size 1)
  ivar _meshStageActive : B @ 61 (size 1)
  ivar _enableUseResourceValidation : B @ 62 (size 1)
  ivar _commandBuffer : @"MTLGPUDebugCommandBuffer" @ 64 (size 8)
  ivar _vertexHandles : {MTLGPUDebugStageBufferHandles="handles"[31Q]"resources"[31@"<MTLGPUDebugResource>"]"offsets"[31Q]"strides"[31Q]"lengths"[31I]"gpu_address"[31[2Q]]"needsFlush"B} @ 72 (size 1624)
  ivar _fragmentHandles : {MTLGPUDebugStageBufferHandles="handles"[31Q]"resources"[31@"<MTLGPUDebugResource>"]"offsets"[31Q]"strides"[31Q]"lengths"[31I]"gpu_address"[31[2Q]]"needsFlush"B} @ 1696 (size 1624)
  ivar _tileHandles : {MTLGPUDebugStageBufferHandles="handles"[31Q]"resources"[31@"<MTLGPUDebugResource>"]"offsets"[31Q]"strides"[31Q]"lengths"[31I]"gpu_address"[31[2Q]]"needsFlush"B} @ 3320 (size 1624)
  ivar _tileThreadgroup : {MTLGPUDebugTileThreadgroup="entries"[32{GPUDebugThreadgroupTableEntry="offset"I"length"I}]"needsFlush"B} @ 4944 (size 260)
  ivar _objectHandles : {MTLGPUDebugStageBufferHandles="handles"[31Q]"resources"[31@"<MTLGPUDebugResource>"]"offsets"[31Q]"strides"[31Q]"lengths"[31I]"gpu_address"[31[2Q]]"needsFlush"B} @ 5208 (size 1624)
  ivar _meshHandles : {MTLGPUDebugStageBufferHandles="handles"[31Q]"resources"[31@"<MTLGPUDebugResource>"]"offsets"[31Q]"strides"[31Q]"lengths"[31I]"gpu_address"[31[2Q]]"needsFlush"B} @ 6832 (size 1624)
  ivar _meshThreadgroup : {MTLGPUDebugThreadgroupLengths="threadgroupSizes"[31I]"entries"[32{GPUDebugThreadgroupTableEntry="offset"I"length"I}]"needsFlush"B} @ 8456 (size 384)
  ivar _options : ^{Options=IiiiI{?=b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1}} @ 8840 (size 8)
  ivar _drawID : {GPUDebugEventUUIDPacket="pipelineStateID"Q"entryPointImageID"Q"encoderID"I"eventID"I} @ 8848 (size 24)
  ivar _encoderType : Q @ 8872 (size 8)
  ivar _currentPipeline : @"MTLGPUDebugRenderPipelineState" @ 8880 (size 8)
  ivar _currentDepthStencil : @"MTLToolsDepthStencilState" @ 8888 (size 8)
  ivar _vertexReportBuffer : {MTLGPUDebugBufferSubAlloc="buffer"@"<MTLBuffer>""offset"Q} @ 8896 (size 16)
  ivar _fragmentReportBuffer : {MTLGPUDebugBufferSubAlloc="buffer"@"<MTLBuffer>""offset"Q} @ 8912 (size 16)
  ivar _tileReportBuffer : {MTLGPUDebugBufferSubAlloc="buffer"@"<MTLBuffer>""offset"Q} @ 8928 (size 16)
  ivar _objectReportBuffer : {MTLGPUDebugBufferSubAlloc="buffer"@"<MTLBuffer>""offset"Q} @ 8944 (size 16)
  ivar _meshReportBuffer : {MTLGPUDebugBufferSubAlloc="buffer"@"<MTLBuffer>""offset"Q} @ 8960 (size 16)
  ivar _vertexAmpState : {?="count"C"mappingsValid"B"mappings"[2{?="viewportArrayIndexOffset"I"renderTargetArrayIndexOffset"I}]} @ 8976 (size 20)
  ivar _vertexBufferUsageTable : @"<MTLBuffer>" @ 9000 (size 8)
  ivar _vertexTextureUsageTable : @"<MTLBuffer>" @ 9008 (size 8)
  ivar _fragmentBufferUsageTable : @"<MTLBuffer>" @ 9016 (size 8)
  ivar _fragmentTextureUsageTable : @"<MTLBuffer>" @ 9024 (size 8)
  ivar _objectBufferUsageTable : @"<MTLBuffer>" @ 9032 (size 8)
  ivar _objectTextureUsageTable : @"<MTLBuffer>" @ 9040 (size 8)
  ivar _meshBufferUsageTable : @"<MTLBuffer>" @ 9048 (size 8)
  ivar _meshTextureUsageTable : @"<MTLBuffer>" @ 9056 (size 8)
  ivar _vertexTextureTypeTable : @"<MTLBuffer>" @ 9064 (size 8)
  ivar _fragmentTextureTypeTable : @"<MTLBuffer>" @ 9072 (size 8)
  ivar _objectTextureTypeTable : @"<MTLBuffer>" @ 9080 (size 8)
  ivar _meshTextureTypeTable : @"<MTLBuffer>" @ 9088 (size 8)
  property commandBuffer : T@"MTLGPUDebugCommandBuffer",R,D
  property encoderID : TI,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (114):
    - .cxx_construct  : @16@0:8  imp=0x7ff8026f6b8e
    - prepareExecuteIndirect:variant:  : v48@0:8@16{variant<std::pair<MTLGPUDebugBuffer *, unsigned long>, MTLIndirectCommandBufferExecutionRange>={__impl<std::pair<MTLGPUDebugBuffer *, unsigned long>, MTLIndirectCommandBufferExecutionRange>=(__union<std::__variant_detail::_Trait::_TriviallyAvailable, 0UL, std::pair<MTLGPUDebugBuffer *, unsigned long>, MTLIndirectCommandBufferExecutionRange>=c{__alt<0UL, std::pair<MTLGPUDebugBuffer *, unsigned long>>={pair<MTLGPUDebugBuffer *, unsigned long>=@Q}}(__union<std::__variant_detail::_Trait::_TriviallyAvailable, 1UL, MTLIndirectCommandBufferExecutionRange>=c{__alt<1UL, MTLIndirectCommandBufferExecutionRange>={?=II}}(__union<std::__variant_detail::_Trait::_TriviallyAvailable, 2UL>=)))I}}24  imp=0x7ff8026f50d4
    - setFragmentReportBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff8026f2fca
    - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8026f3e65
    - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8026f38de
    - useHeap:stages:  : v32@0:8@16Q24  imp=0x7ff8026f5e32
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ff8026f5ec0
    - _initBufferArgumentData:  : v24@0:8@16  imp=0x7ff8026f15bc
    - _useResourceCommon:usage:stages:  : v48@0:8@16Q24{optional<unsigned long>=(?=cQ)B}32  imp=0x7ff8026f5bc0
    - dispatchThreadsPerTile:  : v40@0:8{?=QQQ}16  imp=0x7ff8026f4e4e
    - dispatchThreadsPerTile:inRegion:  : v88@0:8{?=QQQ}16{?={?=QQQ}{?=QQQ}}40  imp=0x7ff8026f4e9d
    - dispatchThreadsPerTile:inRegion:withRenderTargetArrayIndex:  : v92@0:8{?=QQQ}16{?={?=QQQ}{?=QQQ}}40I88  imp=0x7ff8026f4f07
    - drawIndexedPatches:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v72@0:8Q16@24Q32@40Q48@56Q64  imp=0x7ff8026f4cb2
    - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:  : v88@0:8Q16Q24Q32@40Q48@56Q64Q72Q80  imp=0x7ff8026f4d7a
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:  : v56@0:8Q16Q24Q32@40Q48  imp=0x7ff8026f4a10
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:  : v64@0:8Q16Q24Q32@40Q48Q56  imp=0x7ff8026f4a7e
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ff8026f4b5a
    - drawIndexedPrimitives:indexType:indexBuffer:indexBufferOffset:indirectBuffer:indirectBufferOffset:  : v64@0:8Q16Q24@32Q40@48Q56  imp=0x7ff8026f4aec
    - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ff8026f4f79
    - drawMeshThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v80@0:8@16Q24{?=QQQ}32{?=QQQ}56  imp=0x7ff8026f505f
    - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ff8026f4fec
    - drawPatches:patchIndexBuffer:patchIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v56@0:8Q16@24Q32@40Q48  imp=0x7ff8026f4bd1
    - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:  : v72@0:8Q16Q24Q32@40Q48Q56Q64  imp=0x7ff8026f4c3b
    - drawPrimitives:indirectBuffer:indirectBufferOffset:  : v40@0:8Q16@24Q32  imp=0x7ff8026f48e0
    - drawPrimitives:vertexStart:vertexCount:  : v40@0:8Q16Q24Q32  imp=0x7ff8026f4884
    - drawPrimitives:vertexStart:vertexCount:instanceCount:  : v48@0:8Q16Q24Q32Q40  imp=0x7ff8026f493c
    - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ff8026f49a2
    - encoderID  : I16@0:8  imp=0x7ff8026f17d5
    - endEncoding  : v16@0:8  imp=0x7ff8026f6a45
    - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff8026f5a7b
    - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff8026f59de
    - flushBindings  : v16@0:8  imp=0x7ff8026f1857
    - initWithRenderCommandEncoder:commandBuffer:descriptor:encoderID:  : @44@0:8@16@24@32I40  imp=0x7ff8026f15c2
    - initWithRenderCommandEncoder:parallelEncoder:encoderID:  : @36@0:8@16@24I32  imp=0x7ff8026f16ca
    - restoreInternalState:  : v24@0:8@16  imp=0x7ff8026f5927
    - setBufferUsageTable:textureUsageTable:textureTypeTable:forStage:  : v48@0:8@16@24@32Q40  imp=0x7ff8026f2b82
    - setDepthStencilState:  : v24@0:8@16  imp=0x7ff8026f6097
    - setFragmentAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8026f68d6
    - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8026f3b48
    - setFragmentBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff8026f3bb8
    - setFragmentBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff8026f3bcf
    - setFragmentBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff8026f3c2d
    - setFragmentIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8026f6769
    - setFragmentIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8026f67c3
    - setFragmentTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff8026f4278
    - setFragmentTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8026f4314
    - setFragmentVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8026f6412
    - setFragmentVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8026f646c
    - setMeshAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8026f6a2e
    - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8026f3fad
    - setMeshBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff8026f401d
    - setMeshBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff8026f4034
    - setMeshBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff8026f4092
    - setMeshIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8026f696c
    - setMeshIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8026f69c6
    - setMeshReportBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff8026f31a4
    - setMeshTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff8026f457e
    - setMeshTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8026f461a
    - setMeshVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8026f6613
    - setMeshVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8026f666d
    - setObjectAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8026f6a17
    - setObjectBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff8026f3ed5
    - setObjectBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff8026f3eec
    - setObjectBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff8026f3f4a
    - setObjectIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8026f6904
    - setObjectIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8026f691b
    - setObjectReportBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff8026f3106
    - setObjectTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff8026f4701
    - setObjectTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8026f479d
    - setObjectVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8026f6568
    - setObjectVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8026f65c2
    - setRenderPipelineState:  : v24@0:8@16  imp=0x7ff8026f60d1
    - setRenderPipelineStateBuffers:  : v24@0:8@16  imp=0x7ff8026f3242
    - setTessellationControlPointIndexBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff8026f2a63
    - setThreadgroupMemoryLength:offset:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ff8026f3dd8
    - setTileAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8026f68ed
    - setTileBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8026f3c90
    - setTileBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff8026f3d00
    - setTileBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff8026f3d17
    - setTileBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff8026f3d75
    - setTileIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8026f6814
    - setTileIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8026f686e
    - setTileReportBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff8026f3068
    - setTileTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff8026f43fb
    - setTileTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8026f4497
    - setTileVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8026f64bd
    - setTileVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8026f6517
    - setVertexAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8026f68bf
    - setVertexAmplificationCount:viewMappings:  : v32@0:8Q16r^{?=II}24  imp=0x7ff8026f5b0f
    - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff8026f38fa
    - setVertexBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff8026f3986
    - setVertexBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ff8026f39a2
    - setVertexBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ff8026f3a6d
    - setVertexBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff8026f39bc
    - setVertexBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff8026f3ae5
    - setVertexBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ff8026f3b01
    - setVertexIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8026f66be
    - setVertexIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8026f6718
    - setVertexReportBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff8026f2f2c
    - setVertexTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff8026f40f5
    - setVertexTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8026f4191
    - setVertexVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8026f6367
    - setVertexVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8026f63c1
    - temporaryBufferWithBytes:length:  : @32@0:8r^v16Q24  imp=0x7ff8026f17e6
    - temporaryBufferWithLength:  : @24@0:8Q16  imp=0x7ff8026f1826
    - useHeap:  : v24@0:8@16  imp=0x7ff8026f5da7
    - useHeaps:count:stages:  : v40@0:8r^@16Q24Q32  imp=0x7ff8026f5f0e
    - useResidencySet:  : v24@0:8@16  imp=0x7ff8026f5f5e
    - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff8026f5fdf
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ff8026f5ccc
    - useResource:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ff8026f5ce4
    - useResourceInternal:usage:stages:  : v48@0:8@16Q24{optional<unsigned long>=(?=cQ)B}32  imp=0x7ff8026f5b8c
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ff8026f5cfc
    - useResources:count:usage:stages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ff8026f5d4c

## MTLGPUDebugRenderPipelineState : MTLToolsRenderPipelineState

- address: 0x7ff843af3c08  ro: 0x7ff84038edd0
- instance size: 176  ivar start: 40  flags: 0x0
  ivar _internalReflection : @"MTLRenderPipelineReflection" @ 40 (size 8)
  ivar _userReflection : @"MTLRenderPipelineReflection" @ 48 (size 8)
  ivar _binaryFunctionData : @"NSMutableArray" @ 56 (size 8)
  ivar _vertexFunctionData : @"MTLGPUDebugImageData" @ 64 (size 8)
  ivar _fragmentFunctionData : @"MTLGPUDebugImageData" @ 72 (size 8)
  ivar _tileFunctionData : @"MTLGPUDebugImageData" @ 80 (size 8)
  ivar _objectFunctionData : @"MTLGPUDebugImageData" @ 88 (size 8)
  ivar _meshFunctionData : @"MTLGPUDebugImageData" @ 96 (size 8)
  ivar _retainedFunctions : @"NSMutableArray" @ 104 (size 8)
  ivar _indirectStateBuffer : @"MTLGPUDebugBuffer" @ 112 (size 8)
  ivar _supportsIndirectCommandBuffers : B @ 120 (size 1)
  ivar _shaderValidation : q @ 128 (size 8)
  ivar _shaderValidationState : q @ 136 (size 8)
  ivar _vertexMaxCallStackDepth : i @ 144 (size 4)
  ivar _fragmentMaxCallStackDepth : i @ 148 (size 4)
  ivar _meshMaxCallStackDepth : i @ 152 (size 4)
  ivar _objectMaxCallStackDepth : i @ 156 (size 4)
  ivar _tileMaxCallStackDepth : i @ 160 (size 4)
  ivar _UID : @"NSString" @ 168 (size 8)
  property binaryFunctionData : T@"NSArray",R,N,V_binaryFunctionData
  property vertexFunctionData : T@"MTLGPUDebugImageData",R,N
  property fragmentFunctionData : T@"MTLGPUDebugImageData",R,N
  property tileFunctionData : T@"MTLGPUDebugImageData",R,N
  property objectFunctionData : T@"MTLGPUDebugImageData",R,N
  property meshFunctionData : T@"MTLGPUDebugImageData",R,N
  property internalReflection : T@"MTLRenderPipelineReflection",R,N
  property userReflection : T@"MTLRenderPipelineReflection",R,N
  property vertexConstantsBuffer : T@"MTLGPUDebugBuffer",R,N
  property fragmentConstantsBuffer : T@"MTLGPUDebugBuffer",R,N
  property tileConstantsBuffer : T@"MTLGPUDebugBuffer",R,N
  property objectConstantsBuffer : T@"MTLGPUDebugBuffer",R,N
  property meshConstantsBuffer : T@"MTLGPUDebugBuffer",R,N
  property indirectStateBuffer : T@"MTLGPUDebugBuffer",R,N
  property vertexMaxCallStackDepth : Ti,R,N,V_vertexMaxCallStackDepth
  property fragmentMaxCallStackDepth : Ti,R,N,V_fragmentMaxCallStackDepth
  property meshMaxCallStackDepth : Ti,R,N,V_meshMaxCallStackDepth
  property objectMaxCallStackDepth : Ti,R,N,V_objectMaxCallStackDepth
  property tileMaxCallStackDepth : Ti,R,N,V_tileMaxCallStackDepth
  property shaderValidation : Tq,R,N
  property shaderValidationState : Tq,R,N
  property UID : T@"NSString",&,N,V_UID
  instance methods (47):
    - dealloc  : v16@0:8  imp=0x7ff8027331bb
    - UID  : @16@0:8  imp=0x7ff802733578
    - setUID:  : v24@0:8@16  imp=0x7ff802733589
    - _initConstantsBuffer:device:  : v32@0:8@16@24  imp=0x7ff80272fcb7
    - binaryFunctionData  : @16@0:8  imp=0x7ff802733517
    - fragmentConstantsBuffer  : @16@0:8  imp=0x7ff80273310e
    - fragmentFunctionData  : @16@0:8  imp=0x7ff802733081
    - fragmentMaxCallStackDepth  : i16@0:8  imp=0x7ff802733538
    - functionHandleWithFunction:stage:  : @32@0:8@16Q24  imp=0x7ff80273279a
    - indirectStateBuffer  : @16@0:8  imp=0x7ff8027331aa
    - initWithRenderPipelineState:descriptor:unwrappedDescriptor:reflection:device:pipelineOptions:  : @64@0:8@16@24@32@40@48Q56  imp=0x7ff80273016e
    - initWithRenderPipelineState:meshDescriptor:unwrappedDescriptor:reflection:device:pipelineOptions:  : @64@0:8@16@24@32@40@48Q56  imp=0x7ff802731928
    - initWithRenderPipelineState:tileDescriptor:reflection:device:pipelineOptions:  : @56@0:8@16@24@32@40Q48  imp=0x7ff802731372
    - initWithRenderPipelineState:vertexBinaryFunctions:fragmentBinaryFunctions:tileBinaryFunctions:objectBinaryFunctions:meshBinaryFunctions:withState:device:pipelineOptions:  : @88@0:8@16@24@32@40@48@56@64@72Q80  imp=0x7ff802730c79
    - internalReflection  : @16@0:8  imp=0x7ff8027330c5
    - meshConstantsBuffer  : @16@0:8  imp=0x7ff802733183
    - meshFunctionData  : @16@0:8  imp=0x7ff8027330b4
    - meshMaxCallStackDepth  : i16@0:8  imp=0x7ff802733548
    - newFragmentIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff802732fcf
    - newIntersectionFunctionTableWithDescriptor:stage:  : @32@0:8@16Q24  imp=0x7ff802732f14
    - newMeshIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff802733014
    - newObjectIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff802732ffd
    - newRenderPipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ff802732b1f
    - newRenderPipelineStateWithAdditionalBinaryFunctions:fragmentAdditionalBinaryFunctions:error:  : @40@0:8@16@24^@32  imp=0x7ff8027328a1
    - newTileIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff802732fe6
    - newTileRenderPipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ff802732a1f
    - newVertexIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff802732fb8
    - newVisibleFunctionTableFromFragmentStageWithDescriptor:  : @24@0:8@16  imp=0x7ff802732eb8
    - newVisibleFunctionTableFromMeshStageWithDescriptor:  : @24@0:8@16  imp=0x7ff802732efd
    - newVisibleFunctionTableFromObjectStageWithDescriptor:  : @24@0:8@16  imp=0x7ff802732ee6
    - newVisibleFunctionTableFromTileStageWithDescriptor:  : @24@0:8@16  imp=0x7ff802732ecf
    - newVisibleFunctionTableFromVertexStageWithDescriptor:  : @24@0:8@16  imp=0x7ff802732ea1
    - newVisibleFunctionTableWithDescriptor:stage:  : @32@0:8@16Q24  imp=0x7ff802732e1d
    - objectConstantsBuffer  : @16@0:8  imp=0x7ff80273315c
    - objectFunctionData  : @16@0:8  imp=0x7ff8027330a3
    - objectMaxCallStackDepth  : i16@0:8  imp=0x7ff802733558
    - releaseReflection  : v16@0:8  imp=0x7ff80273302b
    - shaderValidation  : q16@0:8  imp=0x7ff8027334f5
    - shaderValidationState  : q16@0:8  imp=0x7ff802733506
    - tileConstantsBuffer  : @16@0:8  imp=0x7ff802733135
    - tileFunctionData  : @16@0:8  imp=0x7ff802733092
    - tileMaxCallStackDepth  : i16@0:8  imp=0x7ff802733568
    - unwrapBinaryFunctions:  : @24@0:8@16  imp=0x7ff8027325fc
    - userReflection  : @16@0:8  imp=0x7ff8027330d6
    - vertexConstantsBuffer  : @16@0:8  imp=0x7ff8027330e7
    - vertexFunctionData  : @16@0:8  imp=0x7ff802733070
    - vertexMaxCallStackDepth  : i16@0:8  imp=0x7ff802733528

## MTLGPUDebugResidencySet : MTLToolsResidencySet

- address: 0x7ff843af3cf8  ro: 0x7ff84038faa0
- instance size: 72  ivar start: 72  flags: 0x0
  instance methods (1):
    - initWithResidencySet:device:descriptor:  : @40@0:8@16@24@32  imp=0x7ff8027358df

## MTLGPUDebugStackOverflowErrorLog : MTLGPUDebugGPULog

- address: 0x7ff843af3208  ro: 0x7ff84037ed48
- instance size: 80  ivar start: 72  flags: 0x0
  ivar _functionName : @"NSString" @ 72 (size 8)
  property functionName : T@"NSString",&,N,V_functionName
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ff8026fa2d2
    - description  : @16@0:8  imp=0x7ff8026fa256
    - functionName  : @16@0:8  imp=0x7ff8026fa314
    - setFunctionName:  : v24@0:8@16  imp=0x7ff8026fa325

## MTLGPUDebugTexture : MTLToolsTexture

- address: 0x7ff843af5c38  ro: 0x7ff8403b53c8
- instance size: 88  ivar start: 80  flags: 0x0
  ivar _identifier : Q @ 80 (size 8)
  property baseObject : T@"<MTLTextureSPI>",&,D,N
  property gpuIdentifier : TQ,R,N
  property length : TQ,R,N
  property gpuAddress : TQ,R,N
  property underlyingGPUAddress : TQ,R,N
  property responsibleProcess : Ti
  property allocationID : TQ,R
  property protectionOptions : TQ,R
  property unfilteredResourceOptions : TQ,R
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
  instance methods (17):
    - length  : Q16@0:8  imp=0x7ff8027f974b
    - baseObject  : @16@0:8  imp=0x7ff8027f975b
    - gpuIdentifier  : Q16@0:8  imp=0x7ff8027f976f
    - handleForOffset:  : Q24@0:8Q16  imp=0x7ff8027f9753
    - initWithTexture:heap:device:  : @40@0:8@16@24@32  imp=0x7ff8027f94b8
    - initWithTextureView:parentBuffer:heap:device:  : @48@0:8@16@24@32@40  imp=0x7ff8027f96c1
    - initWithTextureView:parentTexture:heap:device:  : @48@0:8@16@24@32@40  imp=0x7ff8027f9706
    - newCompressedTextureViewWithPixelFormat:textureType:level:slice:  : @48@0:8Q16Q24Q32Q40  imp=0x7ff8027f9b58
    - newTextureViewWithPixelFormat:  : @24@0:8Q16  imp=0x7ff8027f9780
    - newTextureViewWithPixelFormat:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ff8027f9963
    - newTextureViewWithPixelFormat:textureType:levels:slices:  : @64@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48  imp=0x7ff8027f9814
    - newTextureViewWithPixelFormat:textureType:levels:slices:resourceIndex:  : @72@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48Q64  imp=0x7ff8027f99f7
    - newTextureViewWithPixelFormat:textureType:levels:slices:swizzle:  : @68@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48{?=CCCC}64  imp=0x7ff8027f98b8
    - newTextureViewWithPixelFormat:textureType:levels:slices:swizzle:resourceIndex:  : @76@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48{?=CCCC}64Q68  imp=0x7ff8027f9aa4
    - underlyingGPUAddress  : Q16@0:8  imp=0x7ff8027f9bec
    - useWithComputeEncoder:usage:  : v32@0:8@16Q24  imp=0x7ff8027f9bfe
    - useWithRenderEncoder:usage:stages:  : v48@0:8@16Q24{optional<unsigned long>=(?=cQ)B}32  imp=0x7ff8027f9c24

## MTLGPUDebugTextureErrorLog : MTLGPUDebugGPULog

- address: 0x7ff843af31e0  ro: 0x7ff84037ec78
- instance size: 80  ivar start: 72  flags: 0x0
  ivar _expectedTextureType : C @ 72 (size 1)
  ivar _actualTextureType : C @ 73 (size 1)
  ivar _errorReason : i @ 76 (size 4)
  property errorReason : Ti,N,V_errorReason
  property expectedTextureType : TC,N,V_expectedTextureType
  property actualTextureType : TC,N,V_actualTextureType
  instance methods (7):
    - description  : @16@0:8  imp=0x7ff8026fa0f2
    - setErrorReason:  : v20@0:8i16  imp=0x7ff8026fa204
    - actualTextureType  : C16@0:8  imp=0x7ff8026fa235
    - errorReason  : i16@0:8  imp=0x7ff8026fa1f4
    - expectedTextureType  : C16@0:8  imp=0x7ff8026fa214
    - setActualTextureType:  : v20@0:8C16  imp=0x7ff8026fa246
    - setExpectedTextureType:  : v20@0:8C16  imp=0x7ff8026fa225

## MTLGPUDebugTrapErrorLog : MTLGPUDebugGPULog

- address: 0x7ff843af3230  ro: 0x7ff84037ee18
- instance size: 80  ivar start: 72  flags: 0x0
  ivar _functionName : @"NSString" @ 72 (size 8)
  property functionName : T@"NSString",&,N,V_functionName
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ff8026fa3b2
    - description  : @16@0:8  imp=0x7ff8026fa336
    - functionName  : @16@0:8  imp=0x7ff8026fa3f4
    - setFunctionName:  : v24@0:8@16  imp=0x7ff8026fa405

## MTLGPUDebugVisibleFunctionTable : MTLToolsVisibleFunctionTable

- address: 0x7ff843af5468  ro: 0x7ff8403ae870
- instance size: 80  ivar start: 56  flags: 0x0
  ivar _gpuIdentifier : Q @ 56 (size 8)
  ivar _handleBuffer : @"<MTLBuffer>" @ 64 (size 8)
  ivar _stage : Q @ 72 (size 8)
  property baseObject : T@"<MTLVisibleFunctionTable>",&,D,N
  property length : TQ,R,N
  property gpuAddress : TQ,R,N
  property underlyingGPUAddress : TQ,R,N
  property responsibleProcess : Ti
  property allocationID : TQ,R
  property protectionOptions : TQ,R
  property unfilteredResourceOptions : TQ,R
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
  instance methods (14):
    - dealloc  : v16@0:8  imp=0x7ff8027d7876
    - length  : Q16@0:8  imp=0x7ff8027d786e
    - _setupCommon  : v16@0:8  imp=0x7ff8027d7507
    - bufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff8027d74db
    - gpuAddress  : Q16@0:8  imp=0x7ff8027d784b
    - handleForOffset:  : Q24@0:8Q16  imp=0x7ff8027d783a
    - initWithVisibleFunctionTable:descriptor:computePipeline:  : @40@0:8@16@24@32  imp=0x7ff8027d73eb
    - initWithVisibleFunctionTable:descriptor:device:  : @40@0:8@16@24@32  imp=0x7ff8027d7491
    - initWithVisibleFunctionTable:descriptor:renderPipeline:stage:  : @48@0:8@16@24@32Q40  imp=0x7ff8027d7435
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8027d767f
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff8027d76fd
    - underlyingGPUAddress  : Q16@0:8  imp=0x7ff8027d785c
    - useWithComputeEncoder:usage:  : v32@0:8@16Q24  imp=0x7ff8027d7766
    - useWithRenderEncoder:usage:stages:  : v48@0:8@16Q24{optional<unsigned long>=(?=cQ)B}32  imp=0x7ff8027d77c9

## MTLLegacySVAccelerationStructure : MTLToolsAccelerationStructure

- address: 0x7ff843af5c88  ro: 0x7ff8403b5f70
- instance size: 96  ivar start: 64  flags: 0x0
  ivar _accelerationStructureHandle : Q @ 64 (size 8)
  ivar _accelerationStructureType : Q @ 72 (size 8)
  ivar _debugBuf : @"<MTLBuffer>" @ 80 (size 8)
  ivar _childrenWrappersBuffer : @"<MTLBuffer>" @ 88 (size 8)
  property baseObject : T@"<MTLAccelerationStructure>",&,D,N
  property accelerationStructureHandle : TQ,R,N,V_accelerationStructureHandle
  property childrenWrappersBuffer : T@"<MTLBuffer>",&,N,V_childrenWrappersBuffer
  property length : TQ,R,N
  property gpuAddress : TQ,R,N
  property underlyingGPUAddress : TQ,R,N
  property responsibleProcess : Ti
  property allocationID : TQ,R
  property protectionOptions : TQ,R
  property unfilteredResourceOptions : TQ,R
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
  instance methods (16):
    - dealloc  : v16@0:8  imp=0x7ff8027fa110
    - length  : Q16@0:8  imp=0x7ff8027f9f48
    - _setupIdentifier  : v16@0:8  imp=0x7ff8027f9d72
    - accelerationStructureHandle  : Q16@0:8  imp=0x7ff8027fa190
    - childrenWrappersBuffer  : @16@0:8  imp=0x7ff8027fa1a1
    - debugBuf  : @16@0:8  imp=0x7ff8027f9fa7
    - gpuAddress  : Q16@0:8  imp=0x7ff8027f9f50
    - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff8027f9f6d
    - handleForOffset:  : Q24@0:8Q16  imp=0x7ff8027f9f2b
    - initWithAccelerationStructure:device:  : @32@0:8@16@24  imp=0x7ff8027f9c6a
    - initWithAccelerationStructure:device:type:  : @40@0:8@16@24Q32  imp=0x7ff8027f9d19
    - initWithAccelerationStructure:heap:  : @32@0:8@16@24  imp=0x7ff8027f9cc0
    - setChildrenWrappersBuffer:  : v24@0:8@16  imp=0x7ff8027fa1b2
    - underlyingGPUAddress  : Q16@0:8  imp=0x7ff8027f9f8a
    - useWithComputeEncoder:usage:  : v32@0:8@16Q24  imp=0x7ff8027f9fb8
    - useWithRenderEncoder:usage:stages:  : v48@0:8@16Q24{optional<unsigned long>=(?=cQ)B}32  imp=0x7ff8027fa057

## MTLLegacySVAccelerationStructureCommandEncoder : MTLToolsAccelerationStructureCommandEncoder

- address: 0x7ff843af4e78  ro: 0x7ff8403a7618
- instance size: 120  ivar start: 48  flags: 0x4
  ivar _commandBuffer : @"MTLLegacySVCommandBuffer" @ 48 (size 8)
  ivar _LegacySVResourceAndUsageList : {list<LegacySVResourceAndUsage, std::allocator<LegacySVResourceAndUsage>>="__end_"{__list_node_base<LegacySVResourceAndUsage, void *>="__prev_"^v"__next_"^v}"__size_alloc_"{__compressed_pair<unsigned long, std::allocator<std::__list_node<LegacySVResourceAndUsage, void *>>>="__value_"Q}} @ 56 (size 24)
  ivar _heapList : {list<id<MTLHeap>, std::allocator<id<MTLHeap>>>="__end_"{__list_node_base<id<MTLHeap>, void *>="__prev_"^v"__next_"^v}"__size_alloc_"{__compressed_pair<unsigned long, std::allocator<std::__list_node<id<MTLHeap>, void *>>>="__value_"Q}} @ 80 (size 24)
  ivar _accelerationStructurePassDescriptor : @"MTLAccelerationStructurePassDescriptor" @ 104 (size 8)
  ivar _accelerationStructureSupportLibrary : @"<MTLLibrary>" @ 112 (size 8)
  instance methods (53):
    - dealloc  : v16@0:8  imp=0x7ff8027a0d61
    - .cxx_destruct  : v16@0:8  imp=0x7ff8027a0db9
    - .cxx_construct  : @16@0:8  imp=0x7ff8027a0de6
    - serializeAccelerationStructure:toBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff8027a095e
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ff8027a0d13
    - blitAccelerationStructureType:toAccelerationStructure:  : v32@0:8Q16@24  imp=0x7ff80279f3a4
    - blitChildrenWrappersBufferAddress:toAccelerationStructure:  : v32@0:8@16@24  imp=0x7ff8027a0046
    - blitChildrenWrappersBufferFromAcceleratrionStructure:toAccelerationStructure:  : v32@0:8@16@24  imp=0x7ff8027a014a
    - blitInstanceTypetoAccelerationStructure:  : v24@0:8@16  imp=0x7ff80279f485
    - blitPrimitiveTypetoAccelerationStructure:  : v24@0:8@16  imp=0x7ff80279f46b
    - blitTypeFromAccelerationStructure:toAccelerationStructure:  : v32@0:8@16@24  imp=0x7ff80279f4ce
    - blitTypeFromAccelerationStructureDescriptor:toAccelerationStructure:  : v32@0:8@16@24  imp=0x7ff80279f49f
    - buildAccelerationStructure:descriptor:scratchBuffer:scratchBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff8027a0226
    - copyAccelerationStructure:toAccelerationStructure:  : v32@0:8@16@24  imp=0x7ff8027a0534
    - copyAndCompactAccelerationStructure:toAccelerationStructure:  : v32@0:8@16@24  imp=0x7ff8027a061c
    - createChildrenWrappersBufferWithASDescriptor:  : @24@0:8@16  imp=0x7ff80279ff75
    - createChildrenWrappersBufferWithIASDescriptor:  : @24@0:8@16  imp=0x7ff80279fd0c
    - createChildrenWrappersBufferWithIndirectIASDescriptor:  : @24@0:8@16  imp=0x7ff80279feb3
    - createChildrenWrappersBufferWithInstanceDescriptorBuffer:maxInstanceCount:instanceCountBuffer:instanceCountBufferOffset:instanceDescriptorStride:instanceDescriptorBufferOffset:instanceDescriptorType:accelerationStructureIDs:  : @80@0:8@16Q24@32Q40Q48Q56Q64@72  imp=0x7ff80279fa54
    - deserializeAccelerationStructure:fromBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff8027a098d
    - deserializeAccelerationStructure:primitiveAccelerationStructures:fromBuffer:serializedBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff8027a09fa
    - deserializeInstanceAccelerationStructure:primitiveAccelerationStructures:fromBuffer:serializedBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff8027a07fe
    - deserializeInstanceAccelerationStructure:primitiveAccelerationStructures:fromBuffer:serializedBufferOffset:withDescriptor:  : v56@0:8@16@24@32Q40@48  imp=0x7ff8027a08e2
    - deserializePrimitiveAccelerationStructure:fromBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff8027a0791
    - deserializePrimitiveAccelerationStructure:fromBuffer:serializedBufferOffset:withDescriptor:  : v48@0:8@16@24Q32@40  imp=0x7ff8027a086b
    - destroyBaseAccelerationStructureCommandEncoder  : v16@0:8  imp=0x7ff80279f367
    - encodeUnwrapAccelerationStructureDescriptor:  : @24@0:8@16  imp=0x7ff80279f613
    - endEncoding  : v16@0:8  imp=0x7ff80279f205
    - initWithAccelerationStructureCommandEncoder:parent:accelerationStructurePassDescriptor:  : @40@0:8@16@24@32  imp=0x7ff80279f130
    - newBaseAccelerationStructureCommandEncoder  : v16@0:8  imp=0x7ff80279f242
    - psoWithFunctionName:  : @24@0:8@16  imp=0x7ff80279f563
    - refitAccelerationStructure:descriptor:destination:scratchBuffer:scratchBufferOffset:  : v56@0:8@16@24@32@40Q48  imp=0x7ff8027a0320
    - refitAccelerationStructure:descriptor:destination:scratchBuffer:scratchBufferOffset:options:  : v64@0:8@16@24@32@40Q48Q56  imp=0x7ff8027a042a
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ff8027a0be2
    - serializeInstanceAccelerationStructure:primitiveAccelerationStructures:toBuffer:serializedBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff8027a0762
    - serializePrimitiveAccelerationStructure:toBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff8027a0733
    - updateFence:  : v24@0:8@16  imp=0x7ff8027a0c11
    - useHeap:  : v24@0:8@16  imp=0x7ff8027a0cc8
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ff8027a0c1d
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ff8027a0c78
    - waitForFence:  : v24@0:8@16  imp=0x7ff8027a0c17
    - writeAccelerationStructureSerializationData:toBuffer:offset:  : v40@0:8@16@24Q32  imp=0x7ff8027a0bb3
    - writeCompactedAccelerationStructureSize:toBuffer:offset:  : v40@0:8@16@24Q32  imp=0x7ff8027a05be
    - writeCompactedAccelerationStructureSize:toBuffer:offset:sizeDataType:  : v48@0:8@16@24Q32Q40  imp=0x7ff8027a05ed
    - writeDeserializedAccelerationStructureSize:serializedOffset:toBuffer:sizeBufferOffset:  : v48@0:8@16Q24@32Q40  imp=0x7ff8027a06d5
    - writeDeserializedPrimitiveAccelerationStructureSizes:serializedOffset:toBuffer:sizesBufferOffset:  : v48@0:8@16Q24@32Q40  imp=0x7ff8027a0704
    - writeGenericBVHStructureOfAccelerationStructure:headerBuffer:headerBufferOffset:innerNodeBuffer:innerNodeBufferOffset:leafNodeBuffer:leafNodeBufferOffset:primitiveBuffer:primitiveBufferOffset:geometryBuffer:geometryOffset:instanceTransformBuffer:instanceTransformOffset:  : v120@0:8@16@24Q32@40Q48@56Q64@72Q80@88Q96@104Q112  imp=0x7ff8027a0b58
    - writeGenericBVHStructureOfAccelerationStructure:into:  : c32@0:8@16@24  imp=0x7ff8027a0af7
    - writeGenericBVHStructureSizesOfAccelerationStructure:into:  : c32@0:8@16@24  imp=0x7ff8027a0ac5
    - writeGenericBVHStructureSizesOfAccelerationStructure:toBuffer:sizesBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff8027a0b29
    - writeGeometryOfAccelerationStructure:toBuffer:geometryBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff8027a0a96
    - writeGeometrySizeOfAccelerationStructure:toBuffer:sizeBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff8027a0a67
    - writeSerializedAccelerationStructureSize:toBuffer:sizeBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff8027a06a6

## MTLLegacySVAccelerationStructureErrorLog : MTLLegacySVGPULog

- address: 0x7ff843af5828  ro: 0x7ff8403b23f0
- instance size: 96  ivar start: 72  flags: 0x0
  ivar _functionName : @"NSString" @ 72 (size 8)
  ivar _expectedAccelerationStructureType : Q @ 80 (size 8)
  ivar _actualAccelerationStructureType : Q @ 88 (size 8)
  property functionName : T@"NSString",&,N,V_functionName
  property expectedAccelerationStructureType : TQ,N,V_expectedAccelerationStructureType
  property actualAccelerationStructureType : TQ,N,V_actualAccelerationStructureType
  instance methods (8):
    - dealloc  : v16@0:8  imp=0x7ff8027eb361
    - description  : @16@0:8  imp=0x7ff8027eb2c8
    - actualAccelerationStructureType  : Q16@0:8  imp=0x7ff8027eb3e7
    - expectedAccelerationStructureType  : Q16@0:8  imp=0x7ff8027eb3c5
    - functionName  : @16@0:8  imp=0x7ff8027eb3a3
    - setActualAccelerationStructureType:  : v24@0:8Q16  imp=0x7ff8027eb3f8
    - setExpectedAccelerationStructureType:  : v24@0:8Q16  imp=0x7ff8027eb3d6
    - setFunctionName:  : v24@0:8@16  imp=0x7ff8027eb3b4

## MTLLegacySVArgumentEncoder : MTLToolsArgumentEncoder

- address: 0x7ff843af55a8  ro: 0x7ff8403b0680
- instance size: 48  ivar start: 40  flags: 0x0
  ivar _layout : r^v @ 40 (size 8)
  instance methods (13):
    - setRenderPipelineState:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027db618
    - initWithArgumentEncoder:layout:device:  : @40@0:8@16r^v24@32  imp=0x7ff8027db3e7
    - newArgumentEncoderForBufferAtIndex:  : @24@0:8Q16  imp=0x7ff8027db82a
    - setAccelerationStructure:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027db5c7
    - setArgumentBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff8027db42e
    - setArgumentBuffer:startOffset:arrayElement:  : v40@0:8@16Q24Q32  imp=0x7ff8027db49a
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8027db50c
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff8027db55e
    - setComputePipelineState:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027db6cd
    - setComputePipelineStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027db72a
    - setIndirectCommandBuffer:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027db782
    - setIndirectCommandBuffers:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027db7d2
    - setRenderPipelineStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027db675

## MTLLegacySVBinaryArchive : MTLToolsBinaryArchive

- address: 0x7ff843af3078  ro: 0x7ff84037d2d8
- instance size: 36  ivar start: 36  flags: 0x0
  instance methods (7):
    - addComputePipelineFunctionsWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff8026f12aa
    - addComputePipelineFunctionsWithDescriptor:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff8026f132c
    - addRenderPipelineFunctionsWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff8026f13af
    - addRenderPipelineFunctionsWithDescriptor:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff8026f1431
    - addTileRenderPipelineFunctionsWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff8026f14b4
    - addTileRenderPipelineFunctionsWithDescriptor:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff8026f1536
    - initWithBinaryArchive:device:  : @32@0:8@16@24  imp=0x7ff8026f127b

## MTLLegacySVBlitCommandEncoder : MTLToolsBlitCommandEncoder

- address: 0x7ff843af3f78  ro: 0x7ff840393390
- instance size: 52  ivar start: 48  flags: 0x0
  ivar _encoderID : I @ 48 (size 4)
  property encoderID : TI,R,V_encoderID
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (7):
    - copyFromInternalBuffer:sourceOffset:toInternalBuffer:destinationOffset:size:  : v56@0:8@16Q24@32Q40Q48  imp=0x7ff802745eeb
    - copyIndirectCommandBuffer:sourceRange:destination:destinationIndex:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ff802745db5
    - encoderID  : I16@0:8  imp=0x7ff802745f4b
    - initWithBlitCommandEncoder:parent:descriptor:encoderID:  : @44@0:8@16@24@32I40  imp=0x7ff802745d80
    - optimizeIndirectCommandBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff802745daf
    - temporaryBufferWithBytes:length:  : @32@0:8r^v16Q24  imp=0x7ff802745f0b
    - temporaryBufferWithLength:  : @24@0:8Q16  imp=0x7ff802745f2b

## MTLLegacySVBuffer : MTLToolsBuffer

- address: 0x7ff843af3c58  ro: 0x7ff84038f8d8
- instance size: 96  ivar start: 64  flags: 0x0
  ivar _bufferIndex : Q @ 64 (size 8)
  ivar _offset : Q @ 72 (size 8)
  ivar _length : Q @ 80 (size 8)
  ivar _descriptorHeap : ^v @ 88 (size 8)
  property offset : TQ,R,N
  property gpuAddress : TQ,R,N
  property baseObject : T@"<MTLBuffer>",&,D,N
  property bufferIndex : TQ,N
  property isTracked : TB,R,N
  property length : TQ,R,N
  property underlyingGPUAddress : TQ,R,N
  property responsibleProcess : Ti
  property allocationID : TQ,R
  property protectionOptions : TQ,R
  property unfilteredResourceOptions : TQ,R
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
  instance methods (20):
    - dealloc  : v16@0:8  imp=0x7ff80273385e
    - length  : Q16@0:8  imp=0x7ff802733a7a
    - setBufferIndex:  : v24@0:8Q16  imp=0x7ff8027339cc
    - bufferIndex  : Q16@0:8  imp=0x7ff802733a51
    - contents  : ^v16@0:8  imp=0x7ff802733a9c
    - gpuAddress  : Q16@0:8  imp=0x7ff802733ad2
    - handleForOffset:  : Q24@0:8Q16  imp=0x7ff802733a62
    - initWithBuffer:device:  : @32@0:8@16@24  imp=0x7ff8027336a7
    - initWithBuffer:device:offset:length:  : @48@0:8@16@24Q32Q40  imp=0x7ff802733700
    - initWithBuffer:device:offset:length:track:  : @52@0:8@16@24Q32Q40c48  imp=0x7ff802733722
    - initWithBuffer:heap:device:  : @40@0:8@16@24@32  imp=0x7ff80273374c
    - initWithBuffer:heap:device:offset:length:track:  : @60@0:8@16@24@32Q40Q48c56  imp=0x7ff8027337a5
    - isTracked  : B16@0:8  imp=0x7ff802733b1c
    - newLinearTextureWithDescriptor:offset:bytesPerRow:bytesPerImage:  : @48@0:8@16Q24Q32Q40  imp=0x7ff802733946
    - newTextureWithDescriptor:offset:bytesPerRow:  : @40@0:8@16Q24Q32  imp=0x7ff802733989
    - newTiledTextureWithDescriptor:offset:bytesPerRow:  : @40@0:8@16Q24Q32  imp=0x7ff8027338af
    - offset  : Q16@0:8  imp=0x7ff802733a8b
    - underlyingGPUAddress  : Q16@0:8  imp=0x7ff802733ae6
    - useWithComputeEncoder:usage:  : v32@0:8@16Q24  imp=0x7ff802733b31
    - useWithRenderEncoder:usage:stages:  : v48@0:8@16Q24{optional<unsigned long>=(?=cQ)B}32  imp=0x7ff802733b57

## MTLLegacySVBufferErrorLog : MTLLegacySVGPULog

- address: 0x7ff843af5788  ro: 0x7ff8403b2050
- instance size: 112  ivar start: 72  flags: 0x0
  ivar _addressSpace : i @ 72 (size 4)
  ivar _operation : i @ 76 (size 4)
  ivar _specifiedUsage : i @ 80 (size 4)
  ivar _buffer : @"<MTLBuffer>" @ 88 (size 8)
  ivar _offset : Q @ 96 (size 8)
  ivar _argument : @"MTLArgument" @ 104 (size 8)
  property addressSpace : Ti,N,V_addressSpace
  property buffer : T@"<MTLBuffer>",&,N,V_buffer
  property offset : TQ,N,V_offset
  property operation : Ti,N,V_operation
  property argument : T@"MTLArgument",&,N,V_argument
  property specifiedUsage : Ti,N,V_specifiedUsage
  instance methods (15):
    - dealloc  : v16@0:8  imp=0x7ff8027eaf60
    - description  : @16@0:8  imp=0x7ff8027ead07
    - init  : @16@0:8  imp=0x7ff8027eacca
    - addressSpace  : i16@0:8  imp=0x7ff8027eafb8
    - argument  : @16@0:8  imp=0x7ff8027eb03c
    - buffer  : @16@0:8  imp=0x7ff8027eafd8
    - offset  : Q16@0:8  imp=0x7ff8027eaffa
    - operation  : i16@0:8  imp=0x7ff8027eb01c
    - setAddressSpace:  : v20@0:8i16  imp=0x7ff8027eafc8
    - setArgument:  : v24@0:8@16  imp=0x7ff8027eb04d
    - setBuffer:  : v24@0:8@16  imp=0x7ff8027eafe9
    - setOffset:  : v24@0:8Q16  imp=0x7ff8027eb00b
    - setOperation:  : v20@0:8i16  imp=0x7ff8027eb02c
    - setSpecifiedUsage:  : v20@0:8i16  imp=0x7ff8027eb06e
    - specifiedUsage  : i16@0:8  imp=0x7ff8027eb05e

## MTLLegacySVCommandBuffer : MTLToolsCommandBuffer

- address: 0x7ff843af3ed8  ro: 0x7ff840392e00
- instance size: 584  ivar start: 149  flags: 0x4
  ivar _initialized : B @ 149 (size 1)
  ivar _options : ^{Options=IiiiI{?=b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1}} @ 152 (size 8)
  ivar _deviceOptions : ^{LegacySVDeviceOptions=b1b1b1b1} @ 160 (size 8)
  ivar _stageArgumentEncoder : @"<MTLArgumentEncoder>" @ 168 (size 8)
  ivar _vertexComputeReportBuffer : @"<MTLBuffer>" @ 176 (size 8)
  ivar _vertexComputeReportOffset : Q @ 184 (size 8)
  ivar _fragmentReportBuffer : @"<MTLBuffer>" @ 192 (size 8)
  ivar _fragmentReportOffset : Q @ 200 (size 8)
  ivar _usedBuffers : {vector<LegacySVMetalBuffer, std::allocator<LegacySVMetalBuffer>>="__begin_"^{LegacySVMetalBuffer}"__end_"^{LegacySVMetalBuffer}"__end_cap_"{__compressed_pair<LegacySVMetalBuffer *, std::allocator<LegacySVMetalBuffer>>="__value_"^{LegacySVMetalBuffer}}} @ 208 (size 24)
  ivar _currentPooledBuffer : {LegacySVMetalBuffer="heap"^{LegacySVMetalBufferHeap}"index"I} @ 232 (size 16)
  ivar _currentPooledBufferOffset : Q @ 248 (size 8)
  ivar _currentEncoderID : I @ 256 (size 4)
  ivar _currentReportID : I @ 260 (size 4)
  ivar _reportBufferList : {vector<id<MTLBuffer>, std::allocator<id<MTLBuffer>>>="__begin_"^@"__end_"^@"__end_cap_"{__compressed_pair<id<MTLBuffer> *, std::allocator<id<MTLBuffer>>>="__value_"^@}} @ 264 (size 24)
  ivar _reportEntryList : {vector<(anonymous namespace)::ReportBufferEntry, std::allocator<(anonymous namespace)::ReportBufferEntry>>="__begin_"^{ReportBufferEntry}"__end_"^{ReportBufferEntry}"__end_cap_"{__compressed_pair<(anonymous namespace)::ReportBufferEntry *, std::allocator<(anonymous namespace)::ReportBufferEntry>>="__value_"^{ReportBufferEntry}}} @ 288 (size 24)
  ivar _encoderLabels : {vector<NSString *, std::allocator<NSString *>>="__begin_"^@"__end_"^@"__end_cap_"{__compressed_pair<NSString **, std::allocator<NSString *>>="__value_"^@}} @ 312 (size 24)
  ivar _allocationLock : {mutex="__m_"{_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]}} @ 336 (size 64)
  ivar _tempBufLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 400 (size 4)
  ivar _supportsTileStage : c @ 404 (size 1)
  ivar _supportsMeshStage : c @ 405 (size 1)
  ivar _hasDeferredBindingObjectAndMeshReportBuffers : c @ 406 (size 1)
  ivar _bufferUsageTables : [4{BufferUsageTable="_backingMemory"@"<MTLBuffer>"}] @ 408 (size 32)
  ivar _textureUsageTables : [4{TextureUsageTable="_backingMemory"@"<MTLBuffer>"}] @ 440 (size 32)
  ivar _heapUsageTable : {HeapUsageTable="_heapUsage"Q"_heapEntries"{vector<(anonymous namespace)::(anonymous namespace)::HeapUsageTable::HeapUsageTableEntry, std::allocator<(anonymous namespace)::(anonymous namespace)::HeapUsageTable::HeapUsageTableEntry>>="__begin_"^{HeapUsageTableEntry}"__end_"^{HeapUsageTableEntry}"__end_cap_"{__compressed_pair<(anonymous namespace)::(anonymous namespace)::HeapUsageTable::HeapUsageTableEntry *, std::allocator<(anonymous namespace)::(anonymous namespace)::HeapUsageTable::HeapUsageTableEntry>>="__value_"^{HeapUsageTableEntry}}}} @ 472 (size 32)
  ivar _residencySets : {unordered_map<unsigned long, MTLLegacySVResidencySet *, std::hash<unsigned long>, std::equal_to<unsigned long>, std::allocator<std::pair<const unsigned long, MTLLegacySVResidencySet *>>>="__table_"{__hash_table<std::__hash_value_type<unsigned long, MTLLegacySVResidencySet *>, std::__unordered_map_hasher<unsigned long, std::__hash_value_type<unsigned long, MTLLegacySVResidencySet *>, std::hash<unsigned long>, std::equal_to<unsigned long>>, std::__unordered_map_equal<unsigned long, std::__hash_value_type<unsigned long, MTLLegacySVResidencySet *>, std::equal_to<unsigned long>, std::hash<unsigned long>>, std::allocator<std::__hash_value_type<unsigned long, MTLLegacySVResidencySet *>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, MTLLegacySVResidencySet *>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, MTLLegacySVResidencySet *>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, MTLLegacySVResidencySet *>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, MTLLegacySVResidencySet *>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, MTLLegacySVResidencySet *>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, MTLLegacySVResidencySet *>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, MTLLegacySVResidencySet *>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<unsigned long, MTLLegacySVResidencySet *>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, MTLLegacySVResidencySet *>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<unsigned long, std::__hash_value_type<unsigned long, MTLLegacySVResidencySet *>, std::hash<unsigned long>, std::equal_to<unsigned long>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<unsigned long, std::__hash_value_type<unsigned long, MTLLegacySVResidencySet *>, std::equal_to<unsigned long>, std::hash<unsigned long>>>="__value_"f}}} @ 504 (size 40)
  ivar _encodersResourceUsage : {unordered_map<unsigned long, (anonymous namespace)::EncoderResourceUsage, std::hash<unsigned long>, std::equal_to<unsigned long>, std::allocator<std::pair<const unsigned long, (anonymous namespace)::EncoderResourceUsage>>>="__table_"{__hash_table<std::__hash_value_type<unsigned long, (anonymous namespace)::EncoderResourceUsage>, std::__unordered_map_hasher<unsigned long, std::__hash_value_type<unsigned long, (anonymous namespace)::EncoderResourceUsage>, std::hash<unsigned long>, std::equal_to<unsigned long>>, std::__unordered_map_equal<unsigned long, std::__hash_value_type<unsigned long, (anonymous namespace)::EncoderResourceUsage>, std::equal_to<unsigned long>, std::hash<unsigned long>>, std::allocator<std::__hash_value_type<unsigned long, (anonymous namespace)::EncoderResourceUsage>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, (anonymous namespace)::EncoderResourceUsage>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, (anonymous namespace)::EncoderResourceUsage>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, (anonymous namespace)::EncoderResourceUsage>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, (anonymous namespace)::EncoderResourceUsage>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, (anonymous namespace)::EncoderResourceUsage>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, (anonymous namespace)::EncoderResourceUsage>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, (anonymous namespace)::EncoderResourceUsage>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<unsigned long, (anonymous namespace)::EncoderResourceUsage>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned long, (anonymous namespace)::EncoderResourceUsage>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<unsigned long, std::__hash_value_type<unsigned long, (anonymous namespace)::EncoderResourceUsage>, std::hash<unsigned long>, std::equal_to<unsigned long>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<unsigned long, std::__hash_value_type<unsigned long, (anonymous namespace)::EncoderResourceUsage>, std::equal_to<unsigned long>, std::hash<unsigned long>>>="__value_"f}}} @ 544 (size 40)
  property device : T@"MTLLegacySVDevice",R,D
  instance methods (43):
    - dealloc  : v16@0:8  imp=0x7ff80274209a
    - .cxx_destruct  : v16@0:8  imp=0x7ff802742189
    - .cxx_construct  : @16@0:8  imp=0x7ff8027422d2
    - beginUseOfMeshShadersInEncoder:  : v24@0:8@16  imp=0x7ff80273fb6d
    - _allocReportEntryStorageForType:  : {ReportBufferEntry=Q@Q}24@0:8Q16  imp=0x7ff80273feea
    - _checkReportBuffers  : v16@0:8  imp=0x7ff80273f5c8
    - _encodeReportBuffer:type:  : v32@0:8@16Q24  imp=0x7ff8027402f9
    - _lateInit  : v16@0:8  imp=0x7ff80273e711
    - _newReportBuffer  : @16@0:8  imp=0x7ff80273fe52
    - _temporaryBufferWithLength:  : {pair<id<MTLBuffer>, unsigned long>=@Q}24@0:8Q16  imp=0x7ff80273eb78
    - accelerationStructureCommandEncoder  : @16@0:8  imp=0x7ff802740a4c
    - accelerationStructureCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff802740ab1
    - addResidencySetGPUDebug:fromEncoder:  : v32@0:8@16@24  imp=0x7ff802740b49
    - beginingEncoder:type:  : v32@0:8@16Q24  imp=0x7ff80273f910
    - blitCommandEncoder  : @16@0:8  imp=0x7ff802740917
    - blitCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff8027409a7
    - computeCommandEncoder  : @16@0:8  imp=0x7ff8027408e9
    - computeCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff80274078a
    - computeCommandEncoderWithDispatchType:  : @24@0:8Q16  imp=0x7ff80274064a
    - encodeBuffers:offsets:withRange:resultOffset:  : @56@0:8r^@16r^Q24{_NSRange=QQ}32^Q48  imp=0x7ff80273fc45
    - encodeResourceTableBuffers:type:  : v32@0:8@16Q24  imp=0x7ff8027401f5
    - encoderIdentifierForEncoderIndex:  : @20@0:8I16  imp=0x7ff80273f54c
    - endingEncoder:type:  : v32@0:8@16Q24  imp=0x7ff80273f9c7
    - initWithCommandBuffer:commandQueue:descriptor:  : @40@0:8@16@24@32  imp=0x7ff80273e604
    - markAccelerationStructure:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ff80273f0ab
    - markBuffer:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ff80273eea8
    - markHeap:stages:  : v32@0:8@16Q24  imp=0x7ff80273f391
    - markHeap:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ff80273f3ab
    - markTexture:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ff80273f18d
    - parallelRenderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff8027405bd
    - preCommit  : v16@0:8  imp=0x7ff8027414bc
    - preCompletionHandlers  : v16@0:8  imp=0x7ff802741fba
    - renderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff802740464
    - resourceUsageForBuffer:stage:  : i32@0:8@16Q24  imp=0x7ff80273e9e9
    - resourceUsageForTexture:stage:  : i32@0:8@16Q24  imp=0x7ff80273eab0
    - sampledComputeCommandEncoderWithDescriptor:programInfoBuffer:capacity:  : @40@0:8@16^(?={?=b8b24IQQ}{?=b8b24IQQ})24Q32  imp=0x7ff80274082f
    - sampledComputeCommandEncoderWithDispatchType:programInfoBuffer:capacity:  : @40@0:8Q16^(?={?=b8b24IQQ}{?=b8b24IQQ})24Q32  imp=0x7ff8027406e0
    - sampledComputeCommandEncoderWithProgramInfoBuffer:capacity:  : @32@0:8^(?={?=b8b24IQQ}{?=b8b24IQQ})16Q24  imp=0x7ff8027408fd
    - sampledRenderCommandEncoderWithDescriptor:programInfoBuffer:capacity:  : @40@0:8@16^(?={?=b8b24IQQ}{?=b8b24IQQ})24Q32  imp=0x7ff802740506
    - temporaryBufferWithBytes:length:  : @32@0:8r^v16Q24  imp=0x7ff80273ee59
    - temporaryBufferWithLength:  : @24@0:8Q16  imp=0x7ff80273ed7b
    - useResidencySet:  : v24@0:8@16  imp=0x7ff802741326
    - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff8027413da

## MTLLegacySVCommandQueue : MTLToolsCommandQueue

- address: 0x7ff843af55f8  ro: 0x7ff8403b0770
- instance size: 104  ivar start: 88  flags: 0x0
  ivar _deviceOptions : ^{LegacySVDeviceOptions=b1b1b1b1} @ 88 (size 8)
  ivar _tracePath : @"NSString" @ 96 (size 8)
  property tracePath : T@"NSString",R,N,V_tracePath
  instance methods (5):
    - commandBuffer  : @16@0:8  imp=0x7ff8027db922
    - commandBufferWithDescriptor:  : @24@0:8@16  imp=0x7ff8027db996
    - commandBufferWithUnretainedReferences  : @16@0:8  imp=0x7ff8027db984
    - initWithCommandQueue:device:  : @32@0:8@16@24  imp=0x7ff8027db8d1
    - tracePath  : @16@0:8  imp=0x7ff8027dba72

## MTLLegacySVComputeCommandEncoder : MTLToolsComputeCommandEncoder

- address: 0x7ff843af59b8  ro: 0x7ff8403b2c40
- instance size: 2144  ivar start: 52  flags: 0x4
  ivar useResourceIteration : I @ 52 (size 4)
  ivar _enableUseResourceValidation : B @ 56 (size 1)
  ivar _commandBufferJumpNestingLevel : I @ 60 (size 4)
  ivar _options : ^{Options=IiiiI{?=b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1}} @ 64 (size 8)
  ivar _handles : {MTLLegacySVStageBufferHandles="handles"[31Q]"resources"[31@"<MTLLegacySVResource>"]"offsets"[31Q]"strides"[31Q]"lengths"[31I]"gpu_address"[31[2Q]]"needsFlush"B} @ 72 (size 1624)
  ivar _threadgroup : {MTLLegacySVThreadgroupLengths="threadgroupSizes"[31I]"entries"[32{GPUDebugThreadgroupTableEntry="offset"I"length"I}]"needsFlush"B} @ 1696 (size 384)
  ivar _dispatchID : {GPUDebugEventUUIDPacket="pipelineStateID"Q"entryPointImageID"Q"encoderID"I"eventID"I} @ 2080 (size 24)
  ivar _currentPipeline : @"MTLLegacySVComputePipelineState" @ 2104 (size 8)
  ivar _reportBuffer : {MTLLegacySVBufferSubAlloc="buffer"@"<MTLBuffer>""offset"Q} @ 2112 (size 16)
  ivar _bufferUsageTable : @"<MTLBuffer>" @ 2128 (size 8)
  ivar _textureUsageTable : @"<MTLBuffer>" @ 2136 (size 8)
  property commandBuffer : T@"MTLLegacySVCommandBuffer",R,D
  property encoderID : TI,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (49):
    - .cxx_construct  : @16@0:8  imp=0x7ff8027f1a26
    - setComputePipelineStateBuffers:  : v24@0:8@16  imp=0x7ff8027f01a4
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ff8027f0db5
    - _initBufferArgumentData:  : v24@0:8@16  imp=0x7ff8027efa9c
    - dispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ff8027f0af8
    - dispatchThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerThreadgroup:  : v56@0:8@16Q24{?=QQQ}32  imp=0x7ff8027f0b59
    - dispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ff8027f0a45
    - dispatchThreadsWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ff8027f0aa6
    - encodeEndDoWhile:offset:comparison:referenceValue:  : c44@0:8@16Q24Q32I40  imp=0x7ff8027f18c6
    - encodeEndIf  : c16@0:8  imp=0x7ff8027f1958
    - encodeEndWhile  : c16@0:8  imp=0x7ff8027f19ea
    - encodeStartDoWhile  : v16@0:8  imp=0x7ff8027f1870
    - encodeStartIf:offset:comparison:referenceValue:  : v44@0:8@16Q24Q32I40  imp=0x7ff8027f1902
    - encodeStartWhile:offset:comparison:referenceValue:  : v44@0:8@16Q24Q32I40  imp=0x7ff8027f1994
    - encoderID  : I16@0:8  imp=0x7ff8027efc60
    - endEncoding  : v16@0:8  imp=0x7ff8027f0ffc
    - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff8027f17f1
    - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff8027f1087
    - flushBindings  : v16@0:8  imp=0x7ff8027efe0c
    - initWithComputeCommandEncoder:commandBuffer:descriptor:encoderID:  : @44@0:8@16@24@32I40  imp=0x7ff8027efb85
    - initWithComputeCommandEncoder:parent:encoderID:  : @36@0:8@16@24I32  imp=0x7ff8027efaa2
    - setAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8027f06ee
    - setAccelerationStructures:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027f0705
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8027f0495
    - setBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff8027f04b1
    - setBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff8027f0527
    - setBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ff8027f0543
    - setBufferUsageTable:textureUsageTable:  : v32@0:8@16@24  imp=0x7ff8027efcb1
    - setBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ff8027f060e
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff8027f055d
    - setBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff8027f068b
    - setBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ff8027f06a7
    - setComputePipelineState:  : v24@0:8@16  imp=0x7ff8027f0f3c
    - setIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8027f09a0
    - setIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027f09f4
    - setKernelReportBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff8027efd6e
    - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027f0756
    - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027f0801
    - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ff8027f0bbc
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8027f08fb
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027f094f
    - temporaryBufferWithBytes:length:  : @32@0:8r^v16Q24  imp=0x7ff8027efc71
    - temporaryBufferWithLength:  : @24@0:8Q16  imp=0x7ff8027efc91
    - useHeap:  : v24@0:8@16  imp=0x7ff8027f0d4a
    - useResidencySet:  : v24@0:8@16  imp=0x7ff8027f0e03
    - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff8027f0e84
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ff8027f0c2e
    - useResourceInternal:usage:  : v32@0:8@16Q24  imp=0x7ff8027f0c0e
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ff8027f0cfa

## MTLLegacySVComputePipelineState : MTLToolsComputePipelineState

- address: 0x7ff843af4ec8  ro: 0x7ff8403a7908
- instance size: 140  ivar start: 48  flags: 0x0
  ivar _kernelFunctionData : @"MTLLegacySVImageData" @ 48 (size 8)
  ivar _internalReflection : @"MTLComputePipelineReflection" @ 56 (size 8)
  ivar _userReflection : @"MTLComputePipelineReflection" @ 64 (size 8)
  ivar _binaryFunctionData : @"NSMutableArray" @ 72 (size 8)
  ivar _constantOffset : Q @ 80 (size 8)
  ivar _threadgroupArgumentOffset : I @ 88 (size 4)
  ivar _activeThreadgroupMask : I @ 92 (size 4)
  ivar _indirectStateBuffer : @"MTLLegacySVBuffer" @ 96 (size 8)
  ivar _supportsIndirectCommandBuffers : B @ 104 (size 1)
  ivar _shaderValidation : q @ 112 (size 8)
  ivar _shaderValidationState : q @ 120 (size 8)
  ivar _retainedFunctions : @"NSMutableArray" @ 128 (size 8)
  ivar _maxCallStackDepth : i @ 136 (size 4)
  property binaryFunctionData : T@"NSArray",R,N,V_binaryFunctionData
  property kernelFunctionData : T@"MTLLegacySVImageData",R,N
  property internalReflection : T@"MTLComputePipelineReflection",R,N
  property userReflection : T@"MTLComputePipelineReflection",R,N
  property globalConstantsBuffer : T@"MTLLegacySVBuffer",R,N
  property constantOffset : TQ,R,N
  property staticThreadgroupMemoryLength : TQ,R
  property maxCallStackDepth : Ti,R,N,V_maxCallStackDepth
  property indirectStateBuffer : T@"MTLLegacySVBuffer",R,N
  property shaderValidation : Tq,R,N
  property shaderValidationState : Tq,R,N
  instance methods (20):
    - dealloc  : v16@0:8  imp=0x7ff8027a2068
    - _initConstantsBuffer:device:  : v32@0:8@16@24  imp=0x7ff8027a0e24
    - binaryFunctionData  : @16@0:8  imp=0x7ff8027a22c6
    - constantOffset  : Q16@0:8  imp=0x7ff8027a1fed
    - functionHandleWithFunction:  : @24@0:8@16  imp=0x7ff8027a1c83
    - globalConstantsBuffer  : @16@0:8  imp=0x7ff8027a1fc6
    - indirectStateBuffer  : @16@0:8  imp=0x7ff8027a2057
    - initWithComputePipelineState:binaryFunctions:withState:device:pipelineOptions:  : @56@0:8@16@24@32@40Q48  imp=0x7ff8027a1781
    - initWithComputePipelineState:descriptor:unwrappedDescriptor:reflection:device:pipelineOptions:  : @64@0:8@16@24@32@40@48Q56  imp=0x7ff8027a11f4
    - internalReflection  : @16@0:8  imp=0x7ff8027a1b56
    - kernelFunctionData  : @16@0:8  imp=0x7ff8027a1fb5
    - maxCallStackDepth  : i16@0:8  imp=0x7ff8027a22d7
    - newComputePipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ff8027a1d78
    - newIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff8027a1bee
    - newVisibleFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff8027a1b78
    - releaseReflection  : v16@0:8  imp=0x7ff8027a1b11
    - shaderValidation  : q16@0:8  imp=0x7ff8027a22a4
    - shaderValidationState  : q16@0:8  imp=0x7ff8027a22b5
    - staticThreadgroupMemoryLength  : Q16@0:8  imp=0x7ff8027a1ffe
    - userReflection  : @16@0:8  imp=0x7ff8027a1b67

## MTLLegacySVDevice : MTLToolsDevice

- address: 0x7ff843af4518  ro: 0x7ff840398e80
- instance size: 776  ivar start: 112  flags: 0x4
  ivar bufferHeap : {LegacySVMetalBufferHeap="_mutex"{mutex="__m_"{_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]}}"_buffers"{vector<id<MTLBuffer>, std::allocator<id<MTLBuffer>>>="__begin_"^@"__end_"^@"__end_cap_"{__compressed_pair<id<MTLBuffer> *, std::allocator<id<MTLBuffer>>>="__value_"^@}}"_freeList"{vector<unsigned int, std::allocator<unsigned int>>="__begin_"^I"__end_"^I"__end_cap_"{__compressed_pair<unsigned int *, std::allocator<unsigned int>>="__value_"^I}}"_currentFreeIndex"i"_totalMemoryAllocated"Q"_totalMemoryInUse"Q"_bufferLength"Q"_device"@"MTLLegacySVDevice"} @ 112 (size 152)
  ivar boundsCheckOptions : {Options="version"I"mode"i"accessTypes"i"failMode"i"maxTrackedResourcesMultiplier"I""{?="enableForPerPSO"b1"enableReporting"b1"packPointerAddresses"b1"unpackPointerAddress"b1"forceInline"b1"enableBacktracking"b1"optimizeConstantDeref"b1"skipVertexFetchLoads"b1"enableGEPOptimization"b1"enableRuntimeStacktrace"b1"emitBoundsChecking"b1"runStandardOptimizations"b1"backtrackFailuresAssumeSafe"b1"pageDataIs32bitLength"b1"forceUnrollLoops"b1"mergeAccessChecks"b1"convertToAB"b1"arraysOfBuffersAB"b1"noInlineTrivialFunctions"b1"unrollMemCpyWA"b1"checkGlobalConstants"b1"enableTextureChecks"b1"demoteGlobalConstantsToArg"b1"argumentPointerIndirection"b1"enableThreadgroupMemoryChecks"b1"mergeThreadgroupGlobals"b1"mergeThreadgroupArguments"b1"tagThreadgroupPointers"b1"enableJumpThreading"b1"enableICBSupport"b1"enableGlobalRelocations"b1"enableTrapReporting"b1"enableRaytracing"b1"enableResourceUsageValidation"b1"enableStackOverflow"b1"enableDumpToStderr"b1"enableAccelerationStructureChecking"b1"enableRelaxedTextureArrayBindings"b1}} @ 264 (size 28)
  ivar deviceOptions : {LegacySVDeviceOptions="retainReflection"b1"retainPSOFunctions"b1"abortOnFault"b1"enableDumpToStderr"b1} @ 292 (size 4)
  ivar globalBufferHeap : {LegacySVBufferDescriptorHeap="s"{mutex="__m_"{_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]}}"_freeIndexList"{vector<unsigned int, std::allocator<unsigned int>>="__begin_"^I"__end_"^I"__end_cap_"{__compressed_pair<unsigned int *, std::allocator<unsigned int>>="__value_"^I}}"_bufferList"{vector<MTLLegacySVBuffer *, std::allocator<MTLLegacySVBuffer *>>="__begin_"^@"__end_"^@"__end_cap_"{__compressed_pair<MTLLegacySVBuffer **, std::allocator<MTLLegacySVBuffer *>>="__value_"^@}}"_freeIndex"Q"_argumentEncoder"@"<MTLArgumentEncoder>""_descriptorHeap"@"<MTLBuffer>"} @ 296 (size 136)
  ivar constantBufferCache : {LegacySVConstantBufferCache="_totalUsedMemory"Q"_accessMutex"{mutex="__m_"{_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]}}"_cache"{unordered_map<LegacySVConstantBufferCache::Key, LegacySVConstantBufferCache::Value, LegacySVConstantBufferCache::Key::Hash, std::equal_to<LegacySVConstantBufferCache::Key>, std::allocator<std::pair<const LegacySVConstantBufferCache::Key, LegacySVConstantBufferCache::Value>>>="__table_"{__hash_table<std::__hash_value_type<LegacySVConstantBufferCache::Key, LegacySVConstantBufferCache::Value>, std::__unordered_map_hasher<LegacySVConstantBufferCache::Key, std::__hash_value_type<LegacySVConstantBufferCache::Key, LegacySVConstantBufferCache::Value>, LegacySVConstantBufferCache::Key::Hash, std::equal_to<LegacySVConstantBufferCache::Key>>, std::__unordered_map_equal<LegacySVConstantBufferCache::Key, std::__hash_value_type<LegacySVConstantBufferCache::Key, LegacySVConstantBufferCache::Value>, std::equal_to<LegacySVConstantBufferCache::Key>, LegacySVConstantBufferCache::Key::Hash>, std::allocator<std::__hash_value_type<LegacySVConstantBufferCache::Key, LegacySVConstantBufferCache::Value>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<LegacySVConstantBufferCache::Key, LegacySVConstantBufferCache::Value>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<LegacySVConstantBufferCache::Key, LegacySVConstantBufferCache::Value>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<LegacySVConstantBufferCache::Key, LegacySVConstantBufferCache::Value>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<LegacySVConstantBufferCache::Key, LegacySVConstantBufferCache::Value>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<LegacySVConstantBufferCache::Key, LegacySVConstantBufferCache::Value>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<LegacySVConstantBufferCache::Key, LegacySVConstantBufferCache::Value>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<LegacySVConstantBufferCache::Key, LegacySVConstantBufferCache::Value>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<LegacySVConstantBufferCache::Key, LegacySVConstantBufferCache::Value>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<LegacySVConstantBufferCache::Key, LegacySVConstantBufferCache::Value>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<LegacySVConstantBufferCache::Key, std::__hash_value_type<LegacySVConstantBufferCache::Key, LegacySVConstantBufferCache::Value>, LegacySVConstantBufferCache::Key::Hash, std::equal_to<LegacySVConstantBufferCache::Key>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<LegacySVConstantBufferCache::Key, std::__hash_value_type<LegacySVConstantBufferCache::Key, LegacySVConstantBufferCache::Value>, std::equal_to<LegacySVConstantBufferCache::Key>, LegacySVConstantBufferCache::Key::Hash>>="__value_"f}}}"_device"@"MTLLegacySVDevice"} @ 432 (size 120)
  ivar globalICBBufferResidentList : {LegacySVGlobalResidentBufferList="_iteration"I"_accessMutex"{mutex="__m_"{_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]}}"_bufferList"{list<id<MTLBuffer>, std::allocator<id<MTLBuffer>>>="__end_"{__list_node_base<id<MTLBuffer>, void *>="__prev_"^v"__next_"^v}"__size_alloc_"{__compressed_pair<unsigned long, std::allocator<std::__list_node<id<MTLBuffer>, void *>>>="__value_"Q}}} @ 552 (size 96)
  ivar uncheckedBuffer : @"<MTLBuffer>" @ 648 (size 8)
  ivar psoEnableChecksList : @"NSSet" @ 656 (size 8)
  ivar psoDisableChecksList : @"NSSet" @ 664 (size 8)
  ivar _boundsCheckOptionsData : @"NSData" @ 672 (size 8)
  ivar _argumentDescriptors : @"NSMutableArray" @ 680 (size 8)
  ivar _deviceInitFlag : {once_flag="__state_"Q} @ 688 (size 8)
  ivar _icbPipelineInit : {once_flag="__state_"Q} @ 696 (size 8)
  ivar _icbInheritVertexPipelineState : @"<MTLRenderPipelineState>" @ 704 (size 8)
  ivar _icbInheritNoneVertexPipelineState : @"<MTLRenderPipelineState>" @ 712 (size 8)
  ivar _icbInheritBuffersVertexPipelineState : @"<MTLRenderPipelineState>" @ 720 (size 8)
  ivar _icbDepthStencilState : @"<MTLDepthStencilState>" @ 728 (size 8)
  ivar _icbInheritComputePipelineState : @"<MTLComputePipelineState>" @ 736 (size 8)
  ivar _icbInheritNoneComputePipelineState : @"<MTLComputePipelineState>" @ 744 (size 8)
  ivar _icbInheritBuffersComputePipelineState : @"<MTLComputePipelineState>" @ 752 (size 8)
  ivar _icbInheritBothComputePipelineState : @"<MTLComputePipelineState>" @ 760 (size 8)
  ivar _accelerationStructureComputePipelineState : @"<MTLComputePipelineState>" @ 768 (size 8)
  property ICB_Inherit_PSO_VertexPipelineState : T@"<MTLRenderPipelineState>",R,N
  property ICB_Inherit_None_VertexPipelineState : T@"<MTLRenderPipelineState>",R,N
  property ICB_Inherit_Buffers_VertexPipelineState : T@"<MTLRenderPipelineState>",R,N
  property ICB_DepthStencilState : T@"<MTLDepthStencilState>",R,N
  property ICB_Inherit_PSO_ComputePipelineState : T@"<MTLComputePipelineState>",R,N
  property ICB_Inherit_None_ComputePipelineState : T@"<MTLComputePipelineState>",R,N
  property ICB_Inherit_Buffers_ComputePipelineState : T@"<MTLComputePipelineState>",R,N
  property ICB_Inherit_Both_ComputePipelineState : T@"<MTLComputePipelineState>",R,N
  property accelerationStructureComputePipelineState : T@"<MTLComputePipelineState>",R,N,V_accelerationStructureComputePipelineState
  property supportsResourceUsageValidation : Tc,R,N
  instance methods (139):
    - dealloc  : v16@0:8  imp=0x7ff80275d46a
    - .cxx_destruct  : v16@0:8  imp=0x7ff802763900
    - .cxx_construct  : @16@0:8  imp=0x7ff802763996
    - ICB_Inherit_Both_ComputePipelineState  : @16@0:8  imp=0x7ff802760828
    - ICB_Inherit_Buffers_VertexPipelineState  : @16@0:8  imp=0x7ff8027607d3
    - ICB_Inherit_None_VertexPipelineState  : @16@0:8  imp=0x7ff8027607c2
    - ICB_Inherit_PSO_VertexPipelineState  : @16@0:8  imp=0x7ff8027607b1
    - newCommandQueue  : @16@0:8  imp=0x7ff80275e942
    - newDynamicLibraryFromURL:error:  : @32@0:8@16^@24  imp=0x7ff80276187c
    - newIndirectCommandBufferWithDescriptor:maxCommandCount:options:  : @40@0:8@16Q24Q32  imp=0x7ff80276063e
    - newRenderPipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff80275f4ec
    - ICB_DepthStencilState  : @16@0:8  imp=0x7ff8027607e4
    - ICB_Inherit_Buffers_ComputePipelineState  : @16@0:8  imp=0x7ff802760817
    - ICB_Inherit_None_ComputePipelineState  : @16@0:8  imp=0x7ff802760806
    - ICB_Inherit_PSO_ComputePipelineState  : @16@0:8  imp=0x7ff8027607f5
    - getDynamicLibraryForBaseObject:  : @24@0:8@16  imp=0x7ff802763740
    - newBufferWithBytesNoCopy:length:options:gpuAddress:deallocator:  : @56@0:8^v16Q24Q32Q40@?48  imp=0x7ff8027623a8
    - newComputePipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff802760058
    - newDynamicLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ff802761862
    - newLibraryWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff802761412
    - newSharedTextureWithDescriptor:  : @24@0:8@16  imp=0x7ff802762644
    - supportsResourceUsageValidation  : c16@0:8  imp=0x7ff802763869
    - _modifyCompileOptions:  : v24@0:8^Q16  imp=0x7ff80275d652
    - _modifyComputePipelineDescriptor:options:  : @32@0:8@16^Q24  imp=0x7ff80275df97
    - _modifyMeshRenderPipelineDescriptor:options:  : v32@0:8@16^Q24  imp=0x7ff80275e437
    - _modifyRenderPipelineDescriptor:options:  : @32@0:8@16^Q24  imp=0x7ff80275d90b
    - _modifyTilePipelineDescriptor:options:  : @32@0:8@16^Q24  imp=0x7ff80275e1d5
    - _prepareBinaryLinkedFunctions:  : v24@0:8@16  imp=0x7ff80275d6e4
    - _prepareInsertLibraries:  : v24@0:8@16  imp=0x7ff80275d801
    - accelerationStructureComputePipelineState  : @16@0:8  imp=0x7ff8027638ef
    - accelerationStructureSizesWithDescriptor:  : {?=QQQ}24@0:8@16  imp=0x7ff802762d4d
    - areWritableHeapsEnabled  : c16@0:8  imp=0x7ff802763895
    - deserializeInstanceAccelerationStructureFromBytes:primitiveAccelerationStructures:withDescriptor:  : @40@0:8^v16@24@32  imp=0x7ff8027631ba
    - deserializePrimitiveAccelerationStructureFromBytes:withDescriptor:  : @32@0:8^v16@24  imp=0x7ff802763114
    - getFunctionForBaseObject:library:  : @32@0:8@16@24  imp=0x7ff8027637d5
    - initWithBaseObject:parent:  : @32@0:8@16@24  imp=0x7ff80275c680
    - loadDynamicLibrariesForComputeDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff802761b4c
    - loadDynamicLibrariesForComputeDescriptor:options:error:  : @40@0:8@16Q24^@32  imp=0x7ff802761bb0
    - loadDynamicLibrariesForFunction:insertLibraries:error:  : @40@0:8@16@24^@32  imp=0x7ff802761c14
    - loadDynamicLibrariesForFunction:insertLibraries:options:error:  : @48@0:8@16@24Q32^@40  imp=0x7ff802761c2c
    - modifyFunctionDescriptor:  : v24@0:8@16  imp=0x7ff80275d5ee
    - newAccelerationStructureWithBuffer:offset:  : @32@0:8@16Q24  imp=0x7ff802762fa2
    - newAccelerationStructureWithBuffer:offset:resourceIndex:  : @40@0:8@16Q24Q32  imp=0x7ff802763054
    - newAccelerationStructureWithDescriptor:  : @24@0:8@16  imp=0x7ff802762e57
    - newAccelerationStructureWithSize:  : @24@0:8Q16  imp=0x7ff802762dc3
    - newAccelerationStructureWithSize:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ff802762eff
    - newAccelerationStructureWithSize:withDescriptor:  : @32@0:8Q16@24  imp=0x7ff8027633eb
    - newArgumentEncoderWithArguments:  : @24@0:8@16  imp=0x7ff8027629bb
    - newArgumentEncoderWithArguments:structType:  : @32@0:8@16^@24  imp=0x7ff802762933
    - newArgumentEncoderWithBufferBinding:  : @24@0:8@16  imp=0x7ff802763882
    - newArgumentEncoderWithLayout:  : @24@0:8@16  imp=0x7ff802762d27
    - newBinaryArchiveWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80276207f
    - newBinaryLibraryWithOptions:url:error:  : @40@0:8Q16@24^@32  imp=0x7ff8027620fd
    - newBufferWithBytes:length:options:  : @40@0:8r^v16Q24Q32  imp=0x7ff80276220b
    - newBufferWithBytes:length:options:gpuAddress:  : @48@0:8r^v16Q24Q32Q40  imp=0x7ff8027623a0
    - newBufferWithBytesNoCopy:length:options:deallocator:  : @48@0:8^v16Q24Q32@?40  imp=0x7ff802762291
    - newBufferWithDescriptor:  : @24@0:8@16  imp=0x7ff8027623b0
    - newBufferWithIOSurface:  : @24@0:8^{__IOSurface=}16  imp=0x7ff802762326
    - newBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ff80276218a
    - newBufferWithLength:options:gpuAddress:  : @40@0:8Q16Q24Q32  imp=0x7ff802762398
    - newCommandQueueWithDescriptor:  : @24@0:8@16  imp=0x7ff80275e8cd
    - newCommandQueueWithMaxCommandBufferCount:  : @24@0:8Q16  imp=0x7ff80275e97a
    - newComputePipelineStateWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff802760204
    - newComputePipelineStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80276003e
    - newComputePipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff802760264
    - newComputePipelineStateWithFunction:completionHandler:  : v32@0:8@16@?24  imp=0x7ff8027604e1
    - newComputePipelineStateWithFunction:error:  : @32@0:8@16^@24  imp=0x7ff802760473
    - newComputePipelineStateWithFunction:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff802760550
    - newComputePipelineStateWithFunction:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff8027605bd
    - newDagStringWithGraphs:  : @24@0:8@16  imp=0x7ff802761448
    - newDefaultLibrary  : @16@0:8  imp=0x7ff802760e89
    - newDefaultLibraryWithBundle:error:  : @32@0:8@16^@24  imp=0x7ff802760f14
    - newDynamicLibrary:computeDescriptor:error:  : @40@0:8@16@24^@32  imp=0x7ff802761a3b
    - newDynamicLibrary:error:  : @32@0:8@16^@24  imp=0x7ff802761962
    - newDynamicLibraryWithURL:options:error:  : @40@0:8@16Q24^@32  imp=0x7ff802761896
    - newHeapWithDescriptor:  : @24@0:8@16  imp=0x7ff802762422
    - newInternalBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ff80275d5ce
    - newIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff8027634c8
    - newLibraryWithCIFilters:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ff802760c77
    - newLibraryWithCIFiltersForComputePipeline:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ff802760839
    - newLibraryWithDAG:functions:error:  : @40@0:8@16@24^@32  imp=0x7ff802760fab
    - newLibraryWithData:error:  : @32@0:8@16^@24  imp=0x7ff8027614ff
    - newLibraryWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff802761424
    - newLibraryWithDescriptorSPI:error:  : @32@0:8@16^@24  imp=0x7ff802761436
    - newLibraryWithFile:error:  : @32@0:8@16^@24  imp=0x7ff802761468
    - newLibraryWithImageFilterFunctionsSPI:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ff802760a65
    - newLibraryWithSource:options:completionHandler:  : v40@0:8@16@24@?32  imp=0x7ff80276178a
    - newLibraryWithSource:options:error:  : @40@0:8@16@24^@32  imp=0x7ff80276162d
    - newLibraryWithStitchedDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff802761284
    - newLibraryWithStitchedDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff8027611e4
    - newLibraryWithStitchedDescriptorSPI:error:  : @32@0:8@16^@24  imp=0x7ff802761372
    - newLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ff802761596
    - newModifyPluginData:  : @24@0:8@16  imp=0x7ff80275d67f
    - newRemoteTextureView:parentTexture:  : @32@0:8@16@24  imp=0x7ff802762716
    - newRenderPipelineStateWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80275f474
    - newRenderPipelineStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80275e9d0
    - newRenderPipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff80275e9ea
    - newRenderPipelineStateWithMeshDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80275fda0
    - newRenderPipelineStateWithMeshDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80275fe00
    - newRenderPipelineStateWithMeshDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff80275fe1a
    - newRenderPipelineStateWithMeshDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff80275fbdc
    - newRenderPipelineStateWithTileDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80275f958
    - newRenderPipelineStateWithTileDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80275f9b8
    - newRenderPipelineStateWithTileDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff80275f9d2
    - newRenderPipelineStateWithTileDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff80275f7bd
    - newResidencySetWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80276354f
    - newSharedTextureWithHandle:  : @24@0:8@16  imp=0x7ff8027625db
    - newStageArgumentBuffer  : @16@0:8  imp=0x7ff80275d5a4
    - newStageBufferArgumentEncoder  : @16@0:8  imp=0x7ff80275d576
    - newTextureWithBytesNoCopy:length:descriptor:deallocator:  : @48@0:8^v16Q24@32@?40  imp=0x7ff8027628ca
    - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ff8027624a0
    - newTextureWithDescriptor:iosurface:plane:  : @40@0:8@16^{__IOSurface=}24Q32  imp=0x7ff802762572
    - newTextureWithDescriptor:iosurface:plane:slice:  : @48@0:8@16^{__IOSurface=}24Q32Q40  imp=0x7ff8027626ad
    - newTextureWithSurface:buffer:  : @32@0:8Q16Q24  imp=0x7ff802762509
    - newTiledTextureWithBytesNoCopy:length:deallocator:descriptor:offset:bytesPerRow:  : @64@0:8^v16Q24@?32@40Q48Q56  imp=0x7ff802762851
    - newTiledTextureWithBytesNoCopy:length:descriptor:offset:bytesPerRow:  : @56@0:8^v16Q24@32Q40Q48  imp=0x7ff8027627d8
    - newVisibleFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff802763452
    - onComputePipelineCreated:  : v24@0:8@16  imp=0x7ff80275e887
    - onRenderPipelineCreated:  : v24@0:8@16  imp=0x7ff80275e5ca
    - setGpuCompilerSPIOptionShaderValidation:options:  : @32@0:8@16Q24  imp=0x7ff80275ddcd
    - setWritableHeapsEnabled:  : v20@0:8c16  imp=0x7ff8027638c0
    - supportsArgumentBuffersTier2  : c16@0:8  imp=0x7ff8027635c6
    - supportsCMPIndirectCommandBuffers  : c16@0:8  imp=0x7ff8027635dd
    - supportsForkJoin  : c16@0:8  imp=0x7ff80276372d
    - supportsFunctionPointersFromRender  : c16@0:8  imp=0x7ff8027636b2
    - supportsGFXIndirectCommandBuffers  : c16@0:8  imp=0x7ff802763618
    - supportsGlobalVariableBindings  : c16@0:8  imp=0x7ff802763735
    - supportsRayTracingPerPrimitiveData  : c16@0:8  imp=0x7ff80276388a
    - supportsRaytracing  : c16@0:8  imp=0x7ff8027636d6
    - supportsRaytracingFromRender  : c16@0:8  imp=0x7ff8027636ea
    - supportsRenderDynamicLibraries  : c16@0:8  imp=0x7ff802763653
    - supportsSharedFunctionTables  : c16@0:8  imp=0x7ff8027636c4
    - supportsStackOverflowErrorCode  : c16@0:8  imp=0x7ff802763725
    - unwrapAndModifyComputePipelineDescriptor:options:  : @32@0:8^@16^Q24  imp=0x7ff80275e165
    - unwrapAndModifyMeshRenderPipelineDescriptor:options:  : @32@0:8@16^Q24  imp=0x7ff80275e55d
    - unwrapAndModifyRenderPipelineDescriptor:options:  : @32@0:8^@16^Q24  imp=0x7ff80275dd5d
    - unwrapAndModifyTileRenderPipelineDescriptor:options:  : @32@0:8^@16^Q24  imp=0x7ff80275e3c7
    - unwrapStitchedLibraryDescriptor:  : @24@0:8@16  imp=0x7ff8027610f6
    - validateRaytracing  : v16@0:8  imp=0x7ff802762d2f

## MTLLegacySVDynamicLibrary : MTLToolsDynamicLibrary

- address: 0x7ff843af4f18  ro: 0x7ff8403a8b80
- instance size: 56  ivar start: 48  flags: 0x0
  ivar _imageData : @"MTLLegacySVImageData" @ 48 (size 8)
  property imageData : T@"MTLLegacySVImageData",R,N,V_imageData
  property binaryData : T@"NSObject<OS_dispatch_data>",R
  property reflectionData : T@"NSObject<OS_dispatch_data>",R
  property exportedFunctions : T@"NSArray",R
  property exportedVariables : T@"NSArray",R
  property importedSymbols : T@"NSArray",R
  property importedLibraries : T@"NSArray",R
  property libraryPath : T@"NSString",R
  property libraryUUID : Tr^{?=[32C]},R
  property relocations : T@"NSArray",C,N
  property debugInstrumentationData : T@"MTLDebugInstrumentationData",&,N
  property shaderValidationEnabled : Tc,R,N
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property installName : T@"NSString",R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ff8027b1923
    - prepareForUsage  : v16@0:8  imp=0x7ff8027b186b
    - imageData  : @16@0:8  imp=0x7ff8027b1965
    - initWithDynamicLibrary:device:  : @32@0:8@16@24  imp=0x7ff8027b183c

## MTLLegacySVFunction : MTLToolsFunction

- address: 0x7ff843af5a08  ro: 0x7ff8403b2d38
- instance size: 160  ivar start: 48  flags: 0x4
  ivar data : @"MTLLegacySVImageData" @ 48 (size 8)
  ivar _argumentLayoutsMutex : {mutex="__m_"{_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]}} @ 56 (size 64)
  ivar _argumentLayouts : {unordered_map<unsigned int, std::unique_ptr<LegacySVArgumentEncoderLayout>, std::hash<unsigned int>, std::equal_to<unsigned int>, std::allocator<std::pair<const unsigned int, std::unique_ptr<LegacySVArgumentEncoderLayout>>>>="__table_"{__hash_table<std::__hash_value_type<unsigned int, std::unique_ptr<LegacySVArgumentEncoderLayout>>, std::__unordered_map_hasher<unsigned int, std::__hash_value_type<unsigned int, std::unique_ptr<LegacySVArgumentEncoderLayout>>, std::hash<unsigned int>, std::equal_to<unsigned int>>, std::__unordered_map_equal<unsigned int, std::__hash_value_type<unsigned int, std::unique_ptr<LegacySVArgumentEncoderLayout>>, std::equal_to<unsigned int>, std::hash<unsigned int>>, std::allocator<std::__hash_value_type<unsigned int, std::unique_ptr<LegacySVArgumentEncoderLayout>>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, std::unique_ptr<LegacySVArgumentEncoderLayout>>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, std::unique_ptr<LegacySVArgumentEncoderLayout>>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, std::unique_ptr<LegacySVArgumentEncoderLayout>>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, std::unique_ptr<LegacySVArgumentEncoderLayout>>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, std::unique_ptr<LegacySVArgumentEncoderLayout>>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, std::unique_ptr<LegacySVArgumentEncoderLayout>>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, std::unique_ptr<LegacySVArgumentEncoderLayout>>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<unsigned int, std::unique_ptr<LegacySVArgumentEncoderLayout>>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, std::unique_ptr<LegacySVArgumentEncoderLayout>>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<unsigned int, std::__hash_value_type<unsigned int, std::unique_ptr<LegacySVArgumentEncoderLayout>>, std::hash<unsigned int>, std::equal_to<unsigned int>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<unsigned int, std::__hash_value_type<unsigned int, std::unique_ptr<LegacySVArgumentEncoderLayout>>, std::equal_to<unsigned int>, std::hash<unsigned int>>>="__value_"f}}} @ 120 (size 40)
  instance methods (14):
    - dealloc  : v16@0:8  imp=0x7ff8027f283d
    - .cxx_destruct  : v16@0:8  imp=0x7ff8027f287f
    - .cxx_construct  : @16@0:8  imp=0x7ff8027f28ac
    - _initImageData  : v16@0:8  imp=0x7ff8027f1a8b
    - initWithFunction:library:  : @32@0:8@16@24  imp=0x7ff8027f1a5c
    - newArgumentEncoderWithBufferIndex:  : @24@0:8Q16  imp=0x7ff8027f27c4
    - newArgumentEncoderWithBufferIndex:pipelineLibrary:  : @32@0:8Q16@24  imp=0x7ff8027f27f6
    - newArgumentEncoderWithBufferIndex:reflection:  : @32@0:8Q16^@24  imp=0x7ff8027f27de
    - newArgumentEncoderWithBufferIndex:reflection:binaryArchives:  : @40@0:8Q16^@24@32  imp=0x7ff8027f2825
    - newArgumentEncoderWithBufferIndex:reflection:pipelineLibrary:  : @40@0:8Q16^@24@32  imp=0x7ff8027f2810
    - newArgumentEncoderWithBufferIndex:reflection:pipelineLibrary:binaryArchives:  : @48@0:8Q16^@24@32@40  imp=0x7ff8027f21bf
    - prepareForBinaryFunctionUsage  : v16@0:8  imp=0x7ff8027f1b02
    - prepareForComputePipelineUsage  : v16@0:8  imp=0x7ff8027f1af0
    - prepareForRenderPipelineUsage  : v16@0:8  imp=0x7ff8027f1ade
  class methods (3):
    - convertUserType:  : @24@0:8@16  imp=0x7ff8027f1b6c
    - internalArrayTypeFromUserArrayType:  : @24@0:8@16  imp=0x7ff8027f1be5
    - internalStructTypeFromUserStructType:  : @24@0:8@16  imp=0x7ff8027f1d42

## MTLLegacySVFunctionHandle : MTLToolsFunctionHandle

- address: 0x7ff843af4568  ro: 0x7ff840398f10
- instance size: 48  ivar start: 48  flags: 0x0
  instance methods (2):
    - initWithFunctionHandle:computePiplineState:function:  : @40@0:8@16@24@32  imp=0x7ff802764584
    - initWithFunctionHandle:renderPipelineState:stage:function:  : @48@0:8@16@24Q32@40  imp=0x7ff8027645b3

## MTLLegacySVGPULog : NSObject

- address: 0x7ff843af5850  ro: 0x7ff8403b1e90
- instance size: 72  ivar start: 8  flags: 0x0
  ivar _image : @"MTLLegacySVImageData" @ 8 (size 8)
  ivar _errorStackTrace : @"NSArray" @ 16 (size 8)
  ivar _callIndex : Q @ 24 (size 8)
  ivar _type : Q @ 32 (size 8)
  ivar _encoderLabel : @"NSString" @ 40 (size 8)
  ivar _function : @"<MTLFunction>" @ 48 (size 8)
  ivar _debugLocation : @"<MTLFunctionLogDebugLocation>" @ 56 (size 8)
  ivar _pipelineIdentifier : @"NSString" @ 64 (size 8)
  property locationDescription : T@"NSString",R,N
  property image : T@"MTLLegacySVImageData",&,N,V_image
  property errorStackTrace : T@"NSArray",&,N,V_errorStackTrace
  property callIndex : TQ,N,V_callIndex
  property type : TQ,N,V_type
  property encoderLabel : T@"NSString",&,N,V_encoderLabel
  property function : T@"<MTLFunction>",&,N,V_function
  property debugLocation : T@"<MTLFunctionLogDebugLocation>",&,N,V_debugLocation
  property pipelineIdentifier : T@"NSString",&,N,V_pipelineIdentifier
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (18):
    - dealloc  : v16@0:8  imp=0x7ff8027ea895
    - setType:  : v24@0:8Q16  imp=0x7ff8027eac5c
    - type  : Q16@0:8  imp=0x7ff8027eac52
    - setImage:  : v24@0:8@16  imp=0x7ff8027eac16
    - errorStackTrace  : @16@0:8  imp=0x7ff8027eac25
    - callIndex  : Q16@0:8  imp=0x7ff8027eac3e
    - debugLocation  : @16@0:8  imp=0x7ff8027eac98
    - encoderLabel  : @16@0:8  imp=0x7ff8027eac66
    - function  : @16@0:8  imp=0x7ff8027eac7f
    - image  : @16@0:8  imp=0x7ff8027eac0c
    - locationDescription  : @16@0:8  imp=0x7ff8027ea8f4
    - pipelineIdentifier  : @16@0:8  imp=0x7ff8027eacb1
    - setCallIndex:  : v24@0:8Q16  imp=0x7ff8027eac48
    - setDebugLocation:  : v24@0:8@16  imp=0x7ff8027eaca2
    - setEncoderLabel:  : v24@0:8@16  imp=0x7ff8027eac70
    - setErrorStackTrace:  : v24@0:8@16  imp=0x7ff8027eac2f
    - setFunction:  : v24@0:8@16  imp=0x7ff8027eac89
    - setPipelineIdentifier:  : v24@0:8@16  imp=0x7ff8027eacbb

## MTLLegacySVHeap : MTLToolsHeap

- address: 0x7ff843af3668  ro: 0x7ff840382858
- instance size: 136  ivar start: 36  flags: 0x4
  ivar _enableResourceUsageValidation : c @ 36 (size 1)
  ivar _bufferLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 40 (size 4)
  ivar _bufferIndices : {vector<unsigned int, std::allocator<unsigned int>>="__begin_"^I"__end_"^I"__end_cap_"{__compressed_pair<unsigned int *, std::allocator<unsigned int>>="__value_"^I}} @ 48 (size 24)
  ivar _textureLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 72 (size 4)
  ivar _textureIndices : {vector<unsigned int, std::allocator<unsigned int>>="__begin_"^I"__end_"^I"__end_cap_"{__compressed_pair<unsigned int *, std::allocator<unsigned int>>="__value_"^I}} @ 80 (size 24)
  ivar _accelerationStructureLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 104 (size 4)
  ivar _accelerationStructureIndices : {vector<unsigned int, std::allocator<unsigned int>>="__begin_"^I"__end_"^I"__end_cap_"{__compressed_pair<unsigned int *, std::allocator<unsigned int>>="__value_"^I}} @ 112 (size 24)
  instance methods (18):
    - .cxx_destruct  : v16@0:8  imp=0x7ff80270eb1c
    - .cxx_construct  : @16@0:8  imp=0x7ff80270eb80
    - initWithHeap:descriptor:device:  : @40@0:8@16@24@32  imp=0x7ff80270df5e
    - _newGPUDebugAccelerationStructure:  : @24@0:8@16  imp=0x7ff80270e7a4
    - enumerateAccelerationStructureIndices:  : v24@0:8@?16  imp=0x7ff80270e73f
    - enumerateBufferIndices:  : v24@0:8@?16  imp=0x7ff80270e675
    - enumerateTextureIndices:  : v24@0:8@?16  imp=0x7ff80270e6da
    - newAccelerationStructureWithDescriptor:  : @24@0:8@16  imp=0x7ff80270e9ae
    - newAccelerationStructureWithDescriptor:offset:  : @32@0:8@16Q24  imp=0x7ff80270ea43
    - newAccelerationStructureWithSize:  : @24@0:8Q16  imp=0x7ff80270e96f
    - newAccelerationStructureWithSize:offset:  : @32@0:8Q16Q24  imp=0x7ff80270ea04
    - newAccelerationStructureWithSize:offset:resourceIndex:  : @40@0:8Q16Q24Q32  imp=0x7ff80270eadd
    - newAccelerationStructureWithSize:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ff80270ea9e
    - newBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ff80270dfde
    - newBufferWithLength:options:offset:  : @40@0:8Q16Q24Q32  imp=0x7ff80270e1e6
    - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ff80270e270
    - newTextureWithDescriptor:offset:  : @32@0:8@16Q24  imp=0x7ff80270e478
    - notifyResourceReleasing:  : v24@0:8@16  imp=0x7ff80270e502

## MTLLegacySVImageData : NSObject

- address: 0x7ff843af3118  ro: 0x7ff84037dc80
- instance size: 200  ivar start: 8  flags: 0x214
  ivar constantDataBuffer : @"MTLLegacySVBuffer" @ 8 (size 8)
  ivar _device : @"MTLLegacySVDevice" @ 16 (size 8)
  ivar _constantDataMutex : {mutex="__m_"{_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]}} @ 24 (size 64)
  ivar _constantDataBufferIndex : Q @ 88 (size 8)
  ivar _constantDataKeyPair : {KeyBufferPair="key"{Key="hash"{?="key"[32C]}"data"@"NSData"}"buffer"@"<MTLBuffer>"} @ 96 (size 48)
  ivar _loadedImageName : @"NSString" @ 144 (size 8)
  ivar _debugInstrumentationData : @"MTLDebugInstrumentationData" @ 152 (size 8)
  ivar _imageType : i @ 160 (size 4)
  ivar _imageID : Q @ 168 (size 8)
  ivar _functionType : Q @ 176 (size 8)
  ivar _function : @"MTLLegacySVFunction" @ 184 (size 8)
  ivar _dynamicLibrary : @"MTLLegacySVDynamicLibrary" @ 192 (size 8)
  property loadedImageName : T@"NSString",R,N
  property imageType : Ti,R,N
  property debugInstrumentationData : T@"MTLDebugInstrumentationData",R,N
  property functionType : TQ,R,N
  property function : T@"MTLLegacySVFunction",R,W,N
  property dynamicLibrary : T@"MTLLegacySVDynamicLibrary",R,W,N
  instance methods (16):
    - dealloc  : v16@0:8  imp=0x7ff8026f8609
    - .cxx_destruct  : v16@0:8  imp=0x7ff8026f867a
    - .cxx_construct  : @16@0:8  imp=0x7ff8026f86ad
    - loadedImageName  : @16@0:8  imp=0x7ff8026f85b4
    - _applyConstantRelocation  : v16@0:8  imp=0x7ff8026f81d5
    - _applyConstantRelocation:  : v24@0:8@16  imp=0x7ff8026f8221
    - _applyImageIDRelocation:  : v24@0:8@16  imp=0x7ff8026f8357
    - debugInstrumentationData  : @16@0:8  imp=0x7ff8026f85f0
    - dynamicLibrary  : @16@0:8  imp=0x7ff8026f85c1
    - function  : @16@0:8  imp=0x7ff8026f85d2
    - functionType  : Q16@0:8  imp=0x7ff8026f85e3
    - imageType  : i16@0:8  imp=0x7ff8026f85fd
    - initWithDynamicLibrary:  : @24@0:8@16  imp=0x7ff8026f7fd6
    - initWithFunction:  : @24@0:8@16  imp=0x7ff8026f80ad
    - initWithFunction:debugInstrumentationData:  : @32@0:8@16@24  imp=0x7ff8026f80f0
    - setConstantData:  : v24@0:8@16  imp=0x7ff8026f8495

## MTLLegacySVIndirectCommandBuffer : MTLToolsIndirectCommandBuffer

- address: 0x7ff843af54b8  ro: 0x7ff8403afad8
- instance size: 128  ivar start: 56  flags: 0x0
  ivar _hasRender : B @ 56 (size 1)
  ivar _hasCompute : B @ 57 (size 1)
  ivar _inheritsBuffers : B @ 58 (size 1)
  ivar _inheritsPipelineState : B @ 59 (size 1)
  ivar _argumentStorage : @"<MTLBuffer>" @ 64 (size 8)
  ivar _vertexKernelDrawOrDispatchIDBuffer : @"<MTLBuffer>" @ 72 (size 8)
  ivar _fragmentDrawIDBuffer : @"<MTLBuffer>" @ 80 (size 8)
  ivar _meshDrawIDBuffer : @"<MTLBuffer>" @ 88 (size 8)
  ivar _objectDrawIDBuffer : @"<MTLBuffer>" @ 96 (size 8)
  ivar _maxCommands : S @ 104 (size 2)
  ivar _maxVertexBindings : C @ 106 (size 1)
  ivar _maxFragmentBindings : C @ 107 (size 1)
  ivar _maxKernelBindings : C @ 108 (size 1)
  ivar _maxThreadgroupBindings : C @ 109 (size 1)
  ivar _maxObjectBindings : C @ 110 (size 1)
  ivar _maxMeshBindings : C @ 111 (size 1)
  ivar _mayContainDrawMeshes : B @ 112 (size 1)
  ivar _commandByteStride : S @ 114 (size 2)
  ivar _originalResourceOptions : Q @ 120 (size 8)
  property internalICBBuffer : T@"<MTLBuffer>",R,N
  property internalDispatchIDBuffer : T@"<MTLBuffer>",R,N
  property internalVertexDrawIDBuffer : T@"<MTLBuffer>",R,N
  property internalFragmentDrawIDBuffer : T@"<MTLBuffer>",R,N
  property internalMeshDrawIDBuffer : T@"<MTLBuffer>",R,N
  property internalObjectDrawIDBuffer : T@"<MTLBuffer>",R,N
  property maxCommands : TQ,R,N
  property maxVertexBindings : TQ,R,N
  property maxFragmentBindings : TQ,R,N
  property maxKernelBindings : TQ,R,N
  property maxObjectBindings : TQ,R,N
  property maxMeshBindings : TQ,R,N
  property mayContainDrawMeshes : Tc,R,N
  property commandByteStride : TQ,R,N
  property inheritsPipelineState : Tc,R,N
  property inheritsBuffers : Tc,R,N
  property baseObject : T@"<MTLIndirectCommandBufferSPI>",&,D,N
  property length : TQ,R,N
  property gpuAddress : TQ,R,N
  property underlyingGPUAddress : TQ,R,N
  property responsibleProcess : Ti
  property allocationID : TQ,R
  property protectionOptions : TQ,R
  property unfilteredResourceOptions : TQ,R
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
  instance methods (40):
    - dealloc  : v16@0:8  imp=0x7ff8027d8c6c
    - length  : Q16@0:8  imp=0x7ff8027d8c13
    - maxMeshBindings  : Q16@0:8  imp=0x7ff8027d8320
    - resourceOptions  : Q16@0:8  imp=0x7ff8027d8c5b
    - inheritsBuffers  : c16@0:8  imp=0x7ff8027d8353
    - setBuffer:offset:attributeStride:atIndex:forStage:commandIndex:  : v64@0:8@16Q24Q32Q40Q48Q56  imp=0x7ff8027d84dc
    - commandByteStride  : Q16@0:8  imp=0x7ff8027d8342
    - cpuCacheMode  : Q16@0:8  imp=0x7ff8027d8c31
    - gpuAddress  : Q16@0:8  imp=0x7ff8027d8bb6
    - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff8027d8be8
    - handleForOffset:  : Q24@0:8Q16  imp=0x7ff8027d8b96
    - hazardTrackingMode  : Q16@0:8  imp=0x7ff8027d8c45
    - indirectComputeCommandAtIndex:  : @24@0:8Q16  imp=0x7ff8027d88c7
    - indirectRenderCommandAtIndex:  : @24@0:8Q16  imp=0x7ff8027d8862
    - inheritsPipelineState  : c16@0:8  imp=0x7ff8027d8364
    - initWithIndirectCommandBuffer:descriptor:maxCommandCount:resourceOptions:device:  : @56@0:8@16@24Q32Q40@48  imp=0x7ff8027d7e40
    - internalDispatchIDBuffer  : @16@0:8  imp=0x7ff8027d8386
    - internalFragmentDrawIDBuffer  : @16@0:8  imp=0x7ff8027d83a8
    - internalICBBuffer  : @16@0:8  imp=0x7ff8027d8375
    - internalMeshDrawIDBuffer  : @16@0:8  imp=0x7ff8027d83b9
    - internalObjectDrawIDBuffer  : @16@0:8  imp=0x7ff8027d83ca
    - internalVertexDrawIDBuffer  : @16@0:8  imp=0x7ff8027d8397
    - maxCommands  : Q16@0:8  imp=0x7ff8027d82cb
    - maxFragmentBindings  : Q16@0:8  imp=0x7ff8027d82ed
    - maxKernelBindings  : Q16@0:8  imp=0x7ff8027d82fe
    - maxObjectBindings  : Q16@0:8  imp=0x7ff8027d830f
    - maxVertexBindings  : Q16@0:8  imp=0x7ff8027d82dc
    - mayContainDrawMeshes  : c16@0:8  imp=0x7ff8027d8331
    - onExecuteWithComputeEncoder:  : v24@0:8@16  imp=0x7ff8027d885c
    - onExecuteWithRenderEncoder:  : v24@0:8@16  imp=0x7ff8027d8856
    - resetAtIndex:  : v24@0:8Q16  imp=0x7ff8027d83db
    - setBuffer:offset:atIndex:forStage:commandIndex:  : v56@0:8@16Q24Q32Q40Q48  imp=0x7ff8027d84b4
    - setComputePipelineStateBuffers:commandIndex:  : v32@0:8@16Q24  imp=0x7ff8027d877d
    - setRenderPipelineStateBuffers:commandIndex:  : v32@0:8@16Q24  imp=0x7ff8027d870e
    - setTessellationControlPointIndexBuffer:offset:commandIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8027d86a8
    - setThreadgroupMemoryLength:atIndex:commandIndex:  : v40@0:8Q16Q24Q32  imp=0x7ff8027d87ec
    - storageMode  : Q16@0:8  imp=0x7ff8027d8c1b
    - underlyingGPUAddress  : Q16@0:8  imp=0x7ff8027d8bd6
    - useWithComputeEncoder:usage:  : v32@0:8@16Q24  imp=0x7ff8027d892c
    - useWithRenderEncoder:usage:stages:  : v48@0:8@16Q24{optional<unsigned long>=(?=cQ)B}32  imp=0x7ff8027d89bb

## MTLLegacySVIndirectComputeCommand : MTLToolsIndirectComputeCommand

- address: 0x7ff843af3528  ro: 0x7ff840380980
- instance size: 48  ivar start: 40  flags: 0x0
  ivar _commandIndex : Q @ 40 (size 8)
  instance methods (12):
    - dealloc  : v16@0:8  imp=0x7ff802708cab
    - setKernelBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802708b17
    - clearBarrier  : v16@0:8  imp=0x7ff802708ad7
    - concurrentDispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ff802708c59
    - concurrentDispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ff802708c07
    - initWithIndirectComputeCommand:commandIndex:indirectCommandBuffer:  : @40@0:8@16Q24@32  imp=0x7ff802708a1e
    - reset  : v16@0:8  imp=0x7ff802708a65
    - setBarrier  : v16@0:8  imp=0x7ff802708ab7
    - setComputePipelineState:  : v24@0:8@16  imp=0x7ff802708b96
    - setKernelBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff802708b33
    - setStageInRegion:  : v64@0:8{?={?=QQQ}{?=QQQ}}16  imp=0x7ff802708af7
    - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802708b68

## MTLLegacySVIndirectRenderCommand : MTLToolsIndirectRenderCommand

- address: 0x7ff843af34d8  ro: 0x7ff8403808c8
- instance size: 48  ivar start: 40  flags: 0x0
  ivar _commandIndex : Q @ 40 (size 8)
  instance methods (9):
    - dealloc  : v16@0:8  imp=0x7ff8027089ef
    - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802708866
    - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8027087d6
    - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:  : v112@0:8Q16Q24Q32@40Q48@56Q64Q72Q80@88Q96Q104  imp=0x7ff802708955
    - initWithIndirectRenderCommand:commandIndex:indirectCommandBuffer:  : @40@0:8@16Q24@32  imp=0x7ff80270878f
    - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802708827
    - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8027088a5
    - setRenderPipelineState:  : v24@0:8@16  imp=0x7ff8027088e4
    - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff8027087f2

## MTLLegacySVIntersectionFunctionTable : MTLToolsIntersectionFunctionTable

- address: 0x7ff843af42e8  ro: 0x7ff840395cc8
- instance size: 112  ivar start: 64  flags: 0x0
  ivar _gpuIdentifier : Q @ 64 (size 8)
  ivar _functionCount : Q @ 72 (size 8)
  ivar _computePipelineState : @"MTLLegacySVComputePipelineState" @ 80 (size 8)
  ivar _renderPipelineState : @"MTLLegacySVRenderPipelineState" @ 88 (size 8)
  ivar _handleBuffer : @"<MTLBuffer>" @ 96 (size 8)
  ivar _stage : Q @ 104 (size 8)
  property baseObject : T@"<MTLIntersectionFunctionTable>",&,D,N
  property length : TQ,R,N
  property gpuAddress : TQ,R,N
  property underlyingGPUAddress : TQ,R,N
  property responsibleProcess : Ti
  property allocationID : TQ,R
  property protectionOptions : TQ,R
  property unfilteredResourceOptions : TQ,R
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
  instance methods (19):
    - dealloc  : v16@0:8  imp=0x7ff8027545a6
    - length  : Q16@0:8  imp=0x7ff80275459e
    - _initHandleBuffer  : v16@0:8  imp=0x7ff802754046
    - _setupIdentifier  : v16@0:8  imp=0x7ff8027540d2
    - bufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff8027543a0
    - gpuAddress  : Q16@0:8  imp=0x7ff80275457b
    - handleForOffset:  : Q24@0:8Q16  imp=0x7ff80275456a
    - initWithIntersectionFunctionTable:device:descriptor:  : @40@0:8@16@24@32  imp=0x7ff802753dd0
    - initWithIntersectionFunctionTable:device:descriptor:computePipelineState:  : @48@0:8@16@24@32@40  imp=0x7ff802753e87
    - initWithIntersectionFunctionTable:device:descriptor:renderPipelineState:stage:  : @56@0:8@16@24@32@40Q48  imp=0x7ff802753f5d
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8027543cc
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff80275444a
    - setFunction:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027542fb
    - setFunctions:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80275434f
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80275449e
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802754519
    - underlyingGPUAddress  : Q16@0:8  imp=0x7ff80275458c
    - useWithComputeEncoder:usage:  : v32@0:8@16Q24  imp=0x7ff802754227
    - useWithRenderEncoder:usage:stages:  : v48@0:8@16Q24{optional<unsigned long>=(?=cQ)B}32  imp=0x7ff80275428a

## MTLLegacySVLibrary : MTLToolsLibrary

- address: 0x7ff843af5ff8  ro: 0x7ff8403b8110
- instance size: 36  ivar start: 36  flags: 0x0
  instance methods (11):
    - initWithLibrary:device:  : @32@0:8@16@24  imp=0x7ff8027fcd7c
    - newFunctionWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff8027fce5c
    - newFunctionWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff8027fcdab
    - newFunctionWithName:  : @24@0:8@16  imp=0x7ff8027fd14f
    - newFunctionWithName:constantValues:completionHandler:  : v40@0:8@16@24@?32  imp=0x7ff8027fd23f
    - newFunctionWithName:constantValues:error:  : @40@0:8@16@24^@32  imp=0x7ff8027fd1bf
    - newFunctionWithName:constantValues:functionCache:error:  : @48@0:8@16@24@32^@40  imp=0x7ff8027fd305
    - newFunctionWithName:constantValues:pipelineLibrary:completionHandler:  : v48@0:8@16@24@32@?40  imp=0x7ff8027fd3af
    - newFunctionWithName:constantValues:pipelineLibrary:error:  : @48@0:8@16@24@32^@40  imp=0x7ff8027fd35a
    - newIntersectionFunctionWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff8027fcf7d
    - newIntersectionFunctionWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff8027fd09e

## MTLLegacySVParallelRenderCommandEncoder : MTLToolsParallelRenderCommandEncoder

- address: 0x7ff843af4798  ro: 0x7ff84039b1a8
- instance size: 52  ivar start: 48  flags: 0x0
  ivar _encoderID : I @ 48 (size 4)
  instance methods (2):
    - initWithParallelRenderCommandEncoder:parent:descriptor:encoderID:  : @44@0:8@16@24@32I40  imp=0x7ff802775c32
    - renderCommandEncoder  : @16@0:8  imp=0x7ff802775c75

## MTLLegacySVPipelineStateInfoEncoder : NSObject

- address: 0x7ff843af4c48  ro: 0x7ff84039f710
- instance size: 16  ivar start: 8  flags: 0x10
  ivar _argumentEncoder : @"<MTLArgumentEncoder>" @ 8 (size 8)
  property encodedLength : TQ,R,N
  instance methods (6):
    - dealloc  : v16@0:8  imp=0x7ff80279956a
    - initWithDevice:  : @24@0:8@16  imp=0x7ff802798b4f
    - encodedLength  : Q16@0:8  imp=0x7ff802799554
    - setArgumentBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff8027990bb
    - setComputePipelineState:  : v24@0:8@16  imp=0x7ff802799377
    - setRenderPipelineState:  : v24@0:8@16  imp=0x7ff80279911d

## MTLLegacySVRenderCommandEncoder : MTLToolsRenderCommandEncoder

- address: 0x7ff843af33e8  ro: 0x7ff8403802d8
- instance size: 9064  ivar start: 52  flags: 0x4
  ivar useResourceIteration : I @ 52 (size 4)
  ivar _tileStageActive : B @ 56 (size 1)
  ivar _tileStageUsed : B @ 57 (size 1)
  ivar _fragmentStageActive : B @ 58 (size 1)
  ivar _vertexStageActive : B @ 59 (size 1)
  ivar _objectStageActive : B @ 60 (size 1)
  ivar _meshStageActive : B @ 61 (size 1)
  ivar _enableUseResourceValidation : B @ 62 (size 1)
  ivar _commandBuffer : @"MTLLegacySVCommandBuffer" @ 64 (size 8)
  ivar _vertexHandles : {MTLLegacySVStageBufferHandles="handles"[31Q]"resources"[31@"<MTLLegacySVResource>"]"offsets"[31Q]"strides"[31Q]"lengths"[31I]"gpu_address"[31[2Q]]"needsFlush"B} @ 72 (size 1624)
  ivar _fragmentHandles : {MTLLegacySVStageBufferHandles="handles"[31Q]"resources"[31@"<MTLLegacySVResource>"]"offsets"[31Q]"strides"[31Q]"lengths"[31I]"gpu_address"[31[2Q]]"needsFlush"B} @ 1696 (size 1624)
  ivar _tileHandles : {MTLLegacySVStageBufferHandles="handles"[31Q]"resources"[31@"<MTLLegacySVResource>"]"offsets"[31Q]"strides"[31Q]"lengths"[31I]"gpu_address"[31[2Q]]"needsFlush"B} @ 3320 (size 1624)
  ivar _tileThreadgroup : {MTLLegacySVTileThreadgroup="entries"[32{GPUDebugThreadgroupTableEntry="offset"I"length"I}]"needsFlush"B} @ 4944 (size 260)
  ivar _objectHandles : {MTLLegacySVStageBufferHandles="handles"[31Q]"resources"[31@"<MTLLegacySVResource>"]"offsets"[31Q]"strides"[31Q]"lengths"[31I]"gpu_address"[31[2Q]]"needsFlush"B} @ 5208 (size 1624)
  ivar _meshHandles : {MTLLegacySVStageBufferHandles="handles"[31Q]"resources"[31@"<MTLLegacySVResource>"]"offsets"[31Q]"strides"[31Q]"lengths"[31I]"gpu_address"[31[2Q]]"needsFlush"B} @ 6832 (size 1624)
  ivar _meshThreadgroup : {MTLLegacySVThreadgroupLengths="threadgroupSizes"[31I]"entries"[32{GPUDebugThreadgroupTableEntry="offset"I"length"I}]"needsFlush"B} @ 8456 (size 384)
  ivar _options : ^{Options=IiiiI{?=b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1b1}} @ 8840 (size 8)
  ivar _drawID : {GPUDebugEventUUIDPacket="pipelineStateID"Q"entryPointImageID"Q"encoderID"I"eventID"I} @ 8848 (size 24)
  ivar _encoderType : Q @ 8872 (size 8)
  ivar _currentPipeline : @"MTLLegacySVRenderPipelineState" @ 8880 (size 8)
  ivar _currentDepthStencil : @"MTLToolsDepthStencilState" @ 8888 (size 8)
  ivar _vertexReportBuffer : {MTLLegacySVBufferSubAlloc="buffer"@"<MTLBuffer>""offset"Q} @ 8896 (size 16)
  ivar _fragmentReportBuffer : {MTLLegacySVBufferSubAlloc="buffer"@"<MTLBuffer>""offset"Q} @ 8912 (size 16)
  ivar _tileReportBuffer : {MTLLegacySVBufferSubAlloc="buffer"@"<MTLBuffer>""offset"Q} @ 8928 (size 16)
  ivar _objectReportBuffer : {MTLLegacySVBufferSubAlloc="buffer"@"<MTLBuffer>""offset"Q} @ 8944 (size 16)
  ivar _meshReportBuffer : {MTLLegacySVBufferSubAlloc="buffer"@"<MTLBuffer>""offset"Q} @ 8960 (size 16)
  ivar _vertexAmpState : {?="count"C"mappingsValid"B"mappings"[2{?="viewportArrayIndexOffset"I"renderTargetArrayIndexOffset"I}]} @ 8976 (size 20)
  ivar _vertexBufferUsageTable : @"<MTLBuffer>" @ 9000 (size 8)
  ivar _vertexTextureUsageTable : @"<MTLBuffer>" @ 9008 (size 8)
  ivar _fragmentBufferUsageTable : @"<MTLBuffer>" @ 9016 (size 8)
  ivar _fragmentTextureUsageTable : @"<MTLBuffer>" @ 9024 (size 8)
  ivar _objectBufferUsageTable : @"<MTLBuffer>" @ 9032 (size 8)
  ivar _objectTextureUsageTable : @"<MTLBuffer>" @ 9040 (size 8)
  ivar _meshBufferUsageTable : @"<MTLBuffer>" @ 9048 (size 8)
  ivar _meshTextureUsageTable : @"<MTLBuffer>" @ 9056 (size 8)
  property commandBuffer : T@"MTLLegacySVCommandBuffer",R,D
  property encoderID : TI,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (114):
    - .cxx_construct  : @16@0:8  imp=0x7ff802707dce
    - prepareExecuteIndirect:variant:  : v48@0:8@16{variant<std::pair<MTLLegacySVBuffer *, unsigned long>, MTLIndirectCommandBufferExecutionRange>={__impl<std::pair<MTLLegacySVBuffer *, unsigned long>, MTLIndirectCommandBufferExecutionRange>=(__union<std::__variant_detail::_Trait::_TriviallyAvailable, 0UL, std::pair<MTLLegacySVBuffer *, unsigned long>, MTLIndirectCommandBufferExecutionRange>=c{__alt<0UL, std::pair<MTLLegacySVBuffer *, unsigned long>>={pair<MTLLegacySVBuffer *, unsigned long>=@Q}}(__union<std::__variant_detail::_Trait::_TriviallyAvailable, 1UL, MTLIndirectCommandBufferExecutionRange>=c{__alt<1UL, MTLIndirectCommandBufferExecutionRange>={?=II}}(__union<std::__variant_detail::_Trait::_TriviallyAvailable, 2UL>=)))I}}24  imp=0x7ff802706440
    - setFragmentReportBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff802704336
    - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8027051d1
    - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802704c4a
    - useHeap:stages:  : v32@0:8@16Q24  imp=0x7ff802707072
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ff802707100
    - _initBufferArgumentData:  : v24@0:8@16  imp=0x7ff802702a34
    - _useResourceCommon:usage:stages:  : v48@0:8@16Q24{optional<unsigned long>=(?=cQ)B}32  imp=0x7ff802706e00
    - dispatchThreadsPerTile:  : v40@0:8{?=QQQ}16  imp=0x7ff8027061ba
    - dispatchThreadsPerTile:inRegion:  : v88@0:8{?=QQQ}16{?={?=QQQ}{?=QQQ}}40  imp=0x7ff802706209
    - dispatchThreadsPerTile:inRegion:withRenderTargetArrayIndex:  : v92@0:8{?=QQQ}16{?={?=QQQ}{?=QQQ}}40I88  imp=0x7ff802706273
    - drawIndexedPatches:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v72@0:8Q16@24Q32@40Q48@56Q64  imp=0x7ff80270601e
    - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:  : v88@0:8Q16Q24Q32@40Q48@56Q64Q72Q80  imp=0x7ff8027060e6
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:  : v56@0:8Q16Q24Q32@40Q48  imp=0x7ff802705d7c
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:  : v64@0:8Q16Q24Q32@40Q48Q56  imp=0x7ff802705dea
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ff802705ec6
    - drawIndexedPrimitives:indexType:indexBuffer:indexBufferOffset:indirectBuffer:indirectBufferOffset:  : v64@0:8Q16Q24@32Q40@48Q56  imp=0x7ff802705e58
    - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ff8027062e5
    - drawMeshThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v80@0:8@16Q24{?=QQQ}32{?=QQQ}56  imp=0x7ff8027063cb
    - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ff802706358
    - drawPatches:patchIndexBuffer:patchIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v56@0:8Q16@24Q32@40Q48  imp=0x7ff802705f3d
    - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:  : v72@0:8Q16Q24Q32@40Q48Q56Q64  imp=0x7ff802705fa7
    - drawPrimitives:indirectBuffer:indirectBufferOffset:  : v40@0:8Q16@24Q32  imp=0x7ff802705c4c
    - drawPrimitives:vertexStart:vertexCount:  : v40@0:8Q16Q24Q32  imp=0x7ff802705bf0
    - drawPrimitives:vertexStart:vertexCount:instanceCount:  : v48@0:8Q16Q24Q32Q40  imp=0x7ff802705ca8
    - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ff802705d0e
    - encoderID  : I16@0:8  imp=0x7ff802702c4d
    - endEncoding  : v16@0:8  imp=0x7ff802707c85
    - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff802706cbb
    - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff802706c1e
    - flushBindings  : v16@0:8  imp=0x7ff802702ccf
    - initWithRenderCommandEncoder:commandBuffer:descriptor:encoderID:  : @44@0:8@16@24@32I40  imp=0x7ff802702a3a
    - initWithRenderCommandEncoder:parallelEncoder:encoderID:  : @36@0:8@16@24I32  imp=0x7ff802702b42
    - restoreInternalState:  : v24@0:8@16  imp=0x7ff802706b67
    - setBufferUsageTable:textureUsageTable:forStage:  : v40@0:8@16@24Q32  imp=0x7ff802703ffa
    - setDepthStencilState:  : v24@0:8@16  imp=0x7ff8027072d7
    - setFragmentAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff802707b16
    - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802704eb4
    - setFragmentBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802704f24
    - setFragmentBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff802704f3b
    - setFragmentBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff802704f99
    - setFragmentIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8027079a9
    - setFragmentIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802707a03
    - setFragmentTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027055e4
    - setFragmentTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802705680
    - setFragmentVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff802707652
    - setFragmentVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027076ac
    - setMeshAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff802707c6e
    - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802705319
    - setMeshBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802705389
    - setMeshBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff8027053a0
    - setMeshBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff8027053fe
    - setMeshIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff802707bac
    - setMeshIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802707c06
    - setMeshReportBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff802704510
    - setMeshTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027058ea
    - setMeshTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802705986
    - setMeshVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff802707853
    - setMeshVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027078ad
    - setObjectAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff802707c57
    - setObjectBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802705241
    - setObjectBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff802705258
    - setObjectBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff8027052b6
    - setObjectIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff802707b44
    - setObjectIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802707b5b
    - setObjectReportBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff802704472
    - setObjectTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff802705a6d
    - setObjectTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802705b09
    - setObjectVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8027077a8
    - setObjectVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802707802
    - setRenderPipelineState:  : v24@0:8@16  imp=0x7ff802707311
    - setRenderPipelineStateBuffers:  : v24@0:8@16  imp=0x7ff8027045ae
    - setTessellationControlPointIndexBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff802703edb
    - setThreadgroupMemoryLength:offset:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ff802705144
    - setTileAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff802707b2d
    - setTileBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802704ffc
    - setTileBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80270506c
    - setTileBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff802705083
    - setTileBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff8027050e1
    - setTileIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff802707a54
    - setTileIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802707aae
    - setTileReportBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff8027043d4
    - setTileTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff802705767
    - setTileTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802705803
    - setTileVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8027076fd
    - setTileVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802707757
    - setVertexAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff802707aff
    - setVertexAmplificationCount:viewMappings:  : v32@0:8Q16r^{?=II}24  imp=0x7ff802706d4f
    - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff802704c66
    - setVertexBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802704cf2
    - setVertexBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ff802704d0e
    - setVertexBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ff802704dd9
    - setVertexBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff802704d28
    - setVertexBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff802704e51
    - setVertexBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ff802704e6d
    - setVertexIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8027078fe
    - setVertexIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802707958
    - setVertexReportBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff802704298
    - setVertexTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff802705461
    - setVertexTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027054fd
    - setVertexVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8027075a7
    - setVertexVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802707601
    - temporaryBufferWithBytes:length:  : @32@0:8r^v16Q24  imp=0x7ff802702c5e
    - temporaryBufferWithLength:  : @24@0:8Q16  imp=0x7ff802702c9e
    - useHeap:  : v24@0:8@16  imp=0x7ff802706fe7
    - useHeaps:count:stages:  : v40@0:8r^@16Q24Q32  imp=0x7ff80270714e
    - useResidencySet:  : v24@0:8@16  imp=0x7ff80270719e
    - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff80270721f
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ff802706f0c
    - useResource:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ff802706f24
    - useResourceInternal:usage:stages:  : v48@0:8@16Q24{optional<unsigned long>=(?=cQ)B}32  imp=0x7ff802706dcc
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ff802706f3c
    - useResources:count:usage:stages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ff802706f8c

## MTLLegacySVRenderPipelineState : MTLToolsRenderPipelineState

- address: 0x7ff843af46a8  ro: 0x7ff84039af48
- instance size: 164  ivar start: 40  flags: 0x0
  ivar _internalReflection : @"MTLRenderPipelineReflection" @ 40 (size 8)
  ivar _userReflection : @"MTLRenderPipelineReflection" @ 48 (size 8)
  ivar _binaryFunctionData : @"NSMutableArray" @ 56 (size 8)
  ivar _vertexFunctionData : @"MTLLegacySVImageData" @ 64 (size 8)
  ivar _fragmentFunctionData : @"MTLLegacySVImageData" @ 72 (size 8)
  ivar _tileFunctionData : @"MTLLegacySVImageData" @ 80 (size 8)
  ivar _objectFunctionData : @"MTLLegacySVImageData" @ 88 (size 8)
  ivar _meshFunctionData : @"MTLLegacySVImageData" @ 96 (size 8)
  ivar _retainedFunctions : @"NSMutableArray" @ 104 (size 8)
  ivar _indirectStateBuffer : @"MTLLegacySVBuffer" @ 112 (size 8)
  ivar _supportsIndirectCommandBuffers : B @ 120 (size 1)
  ivar _shaderValidation : q @ 128 (size 8)
  ivar _shaderValidationState : q @ 136 (size 8)
  ivar _vertexMaxCallStackDepth : i @ 144 (size 4)
  ivar _fragmentMaxCallStackDepth : i @ 148 (size 4)
  ivar _meshMaxCallStackDepth : i @ 152 (size 4)
  ivar _objectMaxCallStackDepth : i @ 156 (size 4)
  ivar _tileMaxCallStackDepth : i @ 160 (size 4)
  property binaryFunctionData : T@"NSArray",R,N,V_binaryFunctionData
  property vertexFunctionData : T@"MTLLegacySVImageData",R,N
  property fragmentFunctionData : T@"MTLLegacySVImageData",R,N
  property tileFunctionData : T@"MTLLegacySVImageData",R,N
  property objectFunctionData : T@"MTLLegacySVImageData",R,N
  property meshFunctionData : T@"MTLLegacySVImageData",R,N
  property internalReflection : T@"MTLRenderPipelineReflection",R,N
  property userReflection : T@"MTLRenderPipelineReflection",R,N
  property vertexConstantsBuffer : T@"MTLLegacySVBuffer",R,N
  property fragmentConstantsBuffer : T@"MTLLegacySVBuffer",R,N
  property tileConstantsBuffer : T@"MTLLegacySVBuffer",R,N
  property objectConstantsBuffer : T@"MTLLegacySVBuffer",R,N
  property meshConstantsBuffer : T@"MTLLegacySVBuffer",R,N
  property indirectStateBuffer : T@"MTLLegacySVBuffer",R,N
  property vertexMaxCallStackDepth : Ti,R,N,V_vertexMaxCallStackDepth
  property fragmentMaxCallStackDepth : Ti,R,N,V_fragmentMaxCallStackDepth
  property meshMaxCallStackDepth : Ti,R,N,V_meshMaxCallStackDepth
  property objectMaxCallStackDepth : Ti,R,N,V_objectMaxCallStackDepth
  property tileMaxCallStackDepth : Ti,R,N,V_tileMaxCallStackDepth
  property shaderValidation : Tq,R,N
  property shaderValidationState : Tq,R,N
  instance methods (45):
    - dealloc  : v16@0:8  imp=0x7ff802775688
    - _initConstantsBuffer:device:  : v32@0:8@16@24  imp=0x7ff802772319
    - binaryFunctionData  : @16@0:8  imp=0x7ff8027759d7
    - fragmentConstantsBuffer  : @16@0:8  imp=0x7ff8027755db
    - fragmentFunctionData  : @16@0:8  imp=0x7ff80277554e
    - fragmentMaxCallStackDepth  : i16@0:8  imp=0x7ff8027759f8
    - functionHandleWithFunction:stage:  : @32@0:8@16Q24  imp=0x7ff802774c67
    - indirectStateBuffer  : @16@0:8  imp=0x7ff802775677
    - initWithRenderPipelineState:descriptor:unwrappedDescriptor:reflection:device:pipelineOptions:  : @64@0:8@16@24@32@40@48Q56  imp=0x7ff8027727d0
    - initWithRenderPipelineState:meshDescriptor:unwrappedDescriptor:reflection:device:pipelineOptions:  : @64@0:8@16@24@32@40@48Q56  imp=0x7ff802773ed3
    - initWithRenderPipelineState:tileDescriptor:reflection:device:pipelineOptions:  : @56@0:8@16@24@32@40Q48  imp=0x7ff80277394b
    - initWithRenderPipelineState:vertexBinaryFunctions:fragmentBinaryFunctions:tileBinaryFunctions:objectBinaryFunctions:meshBinaryFunctions:withState:device:pipelineOptions:  : @88@0:8@16@24@32@40@48@56@64@72Q80  imp=0x7ff802773252
    - internalReflection  : @16@0:8  imp=0x7ff802775592
    - meshConstantsBuffer  : @16@0:8  imp=0x7ff802775650
    - meshFunctionData  : @16@0:8  imp=0x7ff802775581
    - meshMaxCallStackDepth  : i16@0:8  imp=0x7ff802775a08
    - newFragmentIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff80277549c
    - newIntersectionFunctionTableWithDescriptor:stage:  : @32@0:8@16Q24  imp=0x7ff8027753e1
    - newMeshIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff8027754e1
    - newObjectIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff8027754ca
    - newRenderPipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ff802774fec
    - newRenderPipelineStateWithAdditionalBinaryFunctions:fragmentAdditionalBinaryFunctions:error:  : @40@0:8@16@24^@32  imp=0x7ff802774d6e
    - newTileIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff8027754b3
    - newTileRenderPipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ff802774eec
    - newVertexIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff802775485
    - newVisibleFunctionTableFromFragmentStageWithDescriptor:  : @24@0:8@16  imp=0x7ff802775385
    - newVisibleFunctionTableFromMeshStageWithDescriptor:  : @24@0:8@16  imp=0x7ff8027753ca
    - newVisibleFunctionTableFromObjectStageWithDescriptor:  : @24@0:8@16  imp=0x7ff8027753b3
    - newVisibleFunctionTableFromTileStageWithDescriptor:  : @24@0:8@16  imp=0x7ff80277539c
    - newVisibleFunctionTableFromVertexStageWithDescriptor:  : @24@0:8@16  imp=0x7ff80277536e
    - newVisibleFunctionTableWithDescriptor:stage:  : @32@0:8@16Q24  imp=0x7ff8027752ea
    - objectConstantsBuffer  : @16@0:8  imp=0x7ff802775629
    - objectFunctionData  : @16@0:8  imp=0x7ff802775570
    - objectMaxCallStackDepth  : i16@0:8  imp=0x7ff802775a18
    - releaseReflection  : v16@0:8  imp=0x7ff8027754f8
    - shaderValidation  : q16@0:8  imp=0x7ff8027759b5
    - shaderValidationState  : q16@0:8  imp=0x7ff8027759c6
    - tileConstantsBuffer  : @16@0:8  imp=0x7ff802775602
    - tileFunctionData  : @16@0:8  imp=0x7ff80277555f
    - tileMaxCallStackDepth  : i16@0:8  imp=0x7ff802775a28
    - unwrapBinaryFunctions:  : @24@0:8@16  imp=0x7ff802774ac9
    - userReflection  : @16@0:8  imp=0x7ff8027755a3
    - vertexConstantsBuffer  : @16@0:8  imp=0x7ff8027755b4
    - vertexFunctionData  : @16@0:8  imp=0x7ff80277553d
    - vertexMaxCallStackDepth  : i16@0:8  imp=0x7ff8027759e8

## MTLLegacySVResidencySet : MTLToolsResidencySet

- address: 0x7ff843af49c8  ro: 0x7ff84039c968
- instance size: 72  ivar start: 72  flags: 0x0
  instance methods (1):
    - initWithResidencySet:device:descriptor:  : @40@0:8@16@24@32  imp=0x7ff802780b38

## MTLLegacySVStackOverflowErrorLog : MTLLegacySVGPULog

- address: 0x7ff843af57d8  ro: 0x7ff8403b21f0
- instance size: 80  ivar start: 72  flags: 0x0
  ivar _functionName : @"NSString" @ 72 (size 8)
  property functionName : T@"NSString",&,N,V_functionName
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ff8027eb19b
    - description  : @16@0:8  imp=0x7ff8027eb136
    - functionName  : @16@0:8  imp=0x7ff8027eb1dd
    - setFunctionName:  : v24@0:8@16  imp=0x7ff8027eb1ee

## MTLLegacySVTexture : MTLToolsTexture

- address: 0x7ff843af52d8  ro: 0x7ff8403abe10
- instance size: 88  ivar start: 80  flags: 0x0
  ivar _identifier : Q @ 80 (size 8)
  property baseObject : T@"<MTLTextureSPI>",&,D,N
  property gpuIdentifier : TQ,R,N
  property length : TQ,R,N
  property gpuAddress : TQ,R,N
  property underlyingGPUAddress : TQ,R,N
  property responsibleProcess : Ti
  property allocationID : TQ,R
  property protectionOptions : TQ,R
  property unfilteredResourceOptions : TQ,R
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
  instance methods (17):
    - length  : Q16@0:8  imp=0x7ff8027b847f
    - baseObject  : @16@0:8  imp=0x7ff8027b848f
    - gpuIdentifier  : Q16@0:8  imp=0x7ff8027b84a3
    - handleForOffset:  : Q24@0:8Q16  imp=0x7ff8027b8487
    - initWithTexture:heap:device:  : @40@0:8@16@24@32  imp=0x7ff8027b81ec
    - initWithTextureView:parentBuffer:heap:device:  : @48@0:8@16@24@32@40  imp=0x7ff8027b83f5
    - initWithTextureView:parentTexture:heap:device:  : @48@0:8@16@24@32@40  imp=0x7ff8027b843a
    - newCompressedTextureViewWithPixelFormat:textureType:level:slice:  : @48@0:8Q16Q24Q32Q40  imp=0x7ff8027b888c
    - newTextureViewWithPixelFormat:  : @24@0:8Q16  imp=0x7ff8027b84b4
    - newTextureViewWithPixelFormat:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ff8027b8697
    - newTextureViewWithPixelFormat:textureType:levels:slices:  : @64@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48  imp=0x7ff8027b8548
    - newTextureViewWithPixelFormat:textureType:levels:slices:resourceIndex:  : @72@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48Q64  imp=0x7ff8027b872b
    - newTextureViewWithPixelFormat:textureType:levels:slices:swizzle:  : @68@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48{?=CCCC}64  imp=0x7ff8027b85ec
    - newTextureViewWithPixelFormat:textureType:levels:slices:swizzle:resourceIndex:  : @76@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48{?=CCCC}64Q68  imp=0x7ff8027b87d8
    - underlyingGPUAddress  : Q16@0:8  imp=0x7ff8027b8920
    - useWithComputeEncoder:usage:  : v32@0:8@16Q24  imp=0x7ff8027b8932
    - useWithRenderEncoder:usage:stages:  : v48@0:8@16Q24{optional<unsigned long>=(?=cQ)B}32  imp=0x7ff8027b8958

## MTLLegacySVTextureErrorLog : MTLLegacySVGPULog

- address: 0x7ff843af57b0  ro: 0x7ff8403b2120
- instance size: 76  ivar start: 72  flags: 0x0
  ivar _errorReason : i @ 72 (size 4)
  property errorReason : Ti,N,V_errorReason
  instance methods (3):
    - description  : @16@0:8  imp=0x7ff8027eb07e
    - setErrorReason:  : v20@0:8i16  imp=0x7ff8027eb126
    - errorReason  : i16@0:8  imp=0x7ff8027eb116

## MTLLegacySVTrapErrorLog : MTLLegacySVGPULog

- address: 0x7ff843af5800  ro: 0x7ff8403b22c0
- instance size: 80  ivar start: 72  flags: 0x0
  ivar _functionName : @"NSString" @ 72 (size 8)
  property functionName : T@"NSString",&,N,V_functionName
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ff8027eb264
    - description  : @16@0:8  imp=0x7ff8027eb1ff
    - functionName  : @16@0:8  imp=0x7ff8027eb2a6
    - setFunctionName:  : v24@0:8@16  imp=0x7ff8027eb2b7

## MTLLegacySVVisibleFunctionTable : MTLToolsVisibleFunctionTable

- address: 0x7ff843af5b48  ro: 0x7ff8403b3e68
- instance size: 80  ivar start: 56  flags: 0x0
  ivar _gpuIdentifier : Q @ 56 (size 8)
  ivar _handleBuffer : @"<MTLBuffer>" @ 64 (size 8)
  ivar _stage : Q @ 72 (size 8)
  property baseObject : T@"<MTLVisibleFunctionTable>",&,D,N
  property length : TQ,R,N
  property gpuAddress : TQ,R,N
  property underlyingGPUAddress : TQ,R,N
  property responsibleProcess : Ti
  property allocationID : TQ,R
  property protectionOptions : TQ,R
  property unfilteredResourceOptions : TQ,R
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
  instance methods (14):
    - dealloc  : v16@0:8  imp=0x7ff8027f901f
    - length  : Q16@0:8  imp=0x7ff8027f9017
    - _setupCommon  : v16@0:8  imp=0x7ff8027f8cb0
    - bufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff8027f8c84
    - gpuAddress  : Q16@0:8  imp=0x7ff8027f8ff4
    - handleForOffset:  : Q24@0:8Q16  imp=0x7ff8027f8fe3
    - initWithVisibleFunctionTable:descriptor:computePipeline:  : @40@0:8@16@24@32  imp=0x7ff8027f8b94
    - initWithVisibleFunctionTable:descriptor:device:  : @40@0:8@16@24@32  imp=0x7ff8027f8c3a
    - initWithVisibleFunctionTable:descriptor:renderPipeline:stage:  : @48@0:8@16@24@32Q40  imp=0x7ff8027f8bde
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8027f8e28
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff8027f8ea6
    - underlyingGPUAddress  : Q16@0:8  imp=0x7ff8027f9005
    - useWithComputeEncoder:usage:  : v32@0:8@16Q24  imp=0x7ff8027f8f0f
    - useWithRenderEncoder:usage:stages:  : v48@0:8@16Q24{optional<unsigned long>=(?=cQ)B}32  imp=0x7ff8027f8f72

## MTLTelemetryBlitCommandEncoder : MTLToolsBlitCommandEncoder

- address: 0x7ff843af5af8  ro: 0x7ff8403b3300
- instance size: 68  ivar start: 48  flags: 0x0
  ivar _telemetryDevice : @"MTLTelemetryDevice" @ 48 (size 8)
  ivar _telemetryCommandBuffer : @"MTLTelemetryCommandBuffer" @ 56 (size 8)
  ivar _beBlits : I @ 64 (size 4)
  instance methods (16):
    - accumulateBlitDistribution:samples:bytesPerRow:bytesPerImage:bufferSize:type:option:src:  : v80@0:8Q16Q24Q32Q40Q48Q56Q64Q72  imp=0x7ff8027f7dd9
    - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v120@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96  imp=0x7ff8027f852a
    - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:options:  : v128@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96Q120  imp=0x7ff8027f842a
    - copyFromBuffer:sourceOffset:toBuffer:destinationOffset:size:  : v56@0:8@16Q24@32Q40Q48  imp=0x7ff8027f858e
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:  : v120@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112  imp=0x7ff8027f83d1
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:options:  : v128@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112Q120  imp=0x7ff8027f82b7
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v136@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112  imp=0x7ff8027f818f
    - copyFromTexture:sourceSlice:sourceLevel:toTexture:destinationSlice:destinationLevel:sliceCount:levelCount:  : v80@0:8@16Q24Q32@40Q48Q56Q64Q72  imp=0x7ff8027f896a
    - copyFromTexture:toTexture:  : v32@0:8@16@24  imp=0x7ff8027f8a28
    - endEncoding  : v16@0:8  imp=0x7ff8027f8ad6
    - fillBuffer:range:pattern4:  : v44@0:8@16{_NSRange=QQ}24I40  imp=0x7ff8027f86c8
    - fillBuffer:range:value:  : v44@0:8@16{_NSRange=QQ}24C40  imp=0x7ff8027f8635
    - fillTexture:level:slice:region:bytes:length:  : v104@0:8@16Q24Q32{?={?=QQQ}{?=QQQ}}40r^v88Q96  imp=0x7ff8027f875b
    - fillTexture:level:slice:region:color:  : v120@0:8@16Q24Q32{?={?=QQQ}{?=QQQ}}40{?=dddd}88  imp=0x7ff8027f8810
    - fillTexture:level:slice:region:color:pixelFormat:  : v128@0:8@16Q24Q32{?={?=QQQ}{?=QQQ}}40{?=dddd}88Q120  imp=0x7ff8027f88b5
    - initWithBlitCommandEncoder:commandBuffer:descriptor:  : @40@0:8@16@24@32  imp=0x7ff8027f80fb

## MTLTelemetryBuffer : MTLToolsBuffer

- address: 0x7ff843af47e8  ro: 0x7ff84039b238
- instance size: 64  ivar start: 64  flags: 0x0
  instance methods (5):
    - accumBufferDistribution:options:  : v32@0:8@16Q24  imp=0x7ff802775e82
    - initWithBuffer:device:bytes:options:  : @48@0:8@16@24r^v32Q40  imp=0x7ff802775fb4
    - initWithBuffer:device:options:  : @40@0:8@16@24Q32  imp=0x7ff802775f51
    - newLinearTextureWithDescriptor:offset:bytesPerRow:bytesPerImage:  : @48@0:8@16Q24Q32Q40  imp=0x7ff8027760d1
    - newTextureWithDescriptor:offset:bytesPerRow:  : @40@0:8@16Q24Q32  imp=0x7ff802776017

## MTLTelemetryCommandBuffer : MTLToolsCommandBuffer

- address: 0x7ff843af5738  ro: 0x7ff8403b0e38
- instance size: 376  ivar start: 144  flags: 0x4
  ivar encoderCount : ^{MTLTelemetryEncoderCountRec=IIII} @ 144 (size 8)
  ivar attachmentCount : ^{MTLTelemetryStatisticUIRec=IIQI} @ 152 (size 8)
  ivar textureBindCount : ^{MTLTelemetryStatisticUIRec=IIQI} @ 160 (size 8)
  ivar parallellRenderEncoderDistribution : ^{MTLTelemetryStatisticUIRec=IIQI} @ 168 (size 8)
  ivar renderTargetArrayLengthDistribution : ^{MTLTelemetryStatisticUIRec=IIQI} @ 176 (size 8)
  ivar viewportDistribution : ^{MTLTelemetryViewportDistributionRec={MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticFRec=fffI}{MTLTelemetryStatisticFRec=fffI}{MTLTelemetryStatisticFRec=fffI}{MTLTelemetryStatisticFRec=fffI}} @ 184 (size 8)
  ivar scissorRectDistribution : ^{MTLTelemetryScissorRectDistributionRec={MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticFRec=fffI}{MTLTelemetryStatisticFRec=fffI}} @ 192 (size 8)
  ivar drawDistribution : ^{MTLTelemetryDrawDistributionRec=[5[3[3{MTLTelemetryDrawStatRec=I{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticUIRec=IIQI}}]]]} @ 200 (size 8)
  ivar dispatchDistribution : ^{MTLTelemetryDispatchDistributionRec=I{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticUIRec=IIQI}} @ 208 (size 8)
  ivar cbDraws : I @ 216 (size 4)
  ivar cbDispatches : I @ 220 (size 4)
  ivar cbBlits : I @ 224 (size 4)
  ivar cbMemoryBarriers : I @ 228 (size 4)
  ivar renderEncoderDrawCallDistribution : ^{MTLTelemetryStatisticUIRec=IIQI} @ 232 (size 8)
  ivar computeEncoderDispatchDistribution : ^{MTLTelemetryStatisticUIRec=IIQI} @ 240 (size 8)
  ivar blitEncoderBlitDistribution : ^{MTLTelemetryStatisticUIRec=IIQI} @ 248 (size 8)
  ivar renderTargetMap : {unordered_map<MTLPixelFormat, MTLTelemetryRenderTargetDistribution, std::hash<unsigned long long>, std::equal_to<MTLPixelFormat>, std::allocator<std::pair<const MTLPixelFormat, MTLTelemetryRenderTargetDistribution>>>="__table_"{__hash_table<std::__hash_value_type<MTLPixelFormat, MTLTelemetryRenderTargetDistribution>, std::__unordered_map_hasher<MTLPixelFormat, std::__hash_value_type<MTLPixelFormat, MTLTelemetryRenderTargetDistribution>, std::hash<unsigned long long>, std::equal_to<MTLPixelFormat>>, std::__unordered_map_equal<MTLPixelFormat, std::__hash_value_type<MTLPixelFormat, MTLTelemetryRenderTargetDistribution>, std::equal_to<MTLPixelFormat>, std::hash<unsigned long long>>, std::allocator<std::__hash_value_type<MTLPixelFormat, MTLTelemetryRenderTargetDistribution>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryRenderTargetDistribution>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryRenderTargetDistribution>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryRenderTargetDistribution>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryRenderTargetDistribution>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryRenderTargetDistribution>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryRenderTargetDistribution>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryRenderTargetDistribution>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryRenderTargetDistribution>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryRenderTargetDistribution>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<MTLPixelFormat, std::__hash_value_type<MTLPixelFormat, MTLTelemetryRenderTargetDistribution>, std::hash<unsigned long long>, std::equal_to<MTLPixelFormat>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<MTLPixelFormat, std::__hash_value_type<MTLPixelFormat, MTLTelemetryRenderTargetDistribution>, std::equal_to<MTLPixelFormat>, std::hash<unsigned long long>>>="__value_"f}}} @ 256 (size 40)
  ivar blitMap : {unordered_map<MTLPixelFormat, MTLTelemetryBlitDistribution, std::hash<unsigned long long>, std::equal_to<MTLPixelFormat>, std::allocator<std::pair<const MTLPixelFormat, MTLTelemetryBlitDistribution>>>="__table_"{__hash_table<std::__hash_value_type<MTLPixelFormat, MTLTelemetryBlitDistribution>, std::__unordered_map_hasher<MTLPixelFormat, std::__hash_value_type<MTLPixelFormat, MTLTelemetryBlitDistribution>, std::hash<unsigned long long>, std::equal_to<MTLPixelFormat>>, std::__unordered_map_equal<MTLPixelFormat, std::__hash_value_type<MTLPixelFormat, MTLTelemetryBlitDistribution>, std::equal_to<MTLPixelFormat>, std::hash<unsigned long long>>, std::allocator<std::__hash_value_type<MTLPixelFormat, MTLTelemetryBlitDistribution>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryBlitDistribution>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryBlitDistribution>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryBlitDistribution>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryBlitDistribution>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryBlitDistribution>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryBlitDistribution>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryBlitDistribution>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryBlitDistribution>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryBlitDistribution>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<MTLPixelFormat, std::__hash_value_type<MTLPixelFormat, MTLTelemetryBlitDistribution>, std::hash<unsigned long long>, std::equal_to<MTLPixelFormat>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<MTLPixelFormat, std::__hash_value_type<MTLPixelFormat, MTLTelemetryBlitDistribution>, std::equal_to<MTLPixelFormat>, std::hash<unsigned long long>>>="__value_"f}}} @ 296 (size 40)
  ivar anisoClippedCounts : ^{MTLTelemetryAnisoClippedCountsRec=[4I]} @ 336 (size 8)
  ivar depthClipModeClampCount : I @ 344 (size 4)
  ivar _telemetryDevice : @"MTLTelemetryDevice" @ 352 (size 8)
  ivar _initKernelState : {MTLTelemetryKernelStateRec="pbAlloc"i"spmRenderCount"i"tiledSceneBytes"i"renderCount"i} @ 360 (size 16)
  instance methods (13):
    - dealloc  : v16@0:8  imp=0x7ff8027e337d
    - .cxx_destruct  : v16@0:8  imp=0x7ff8027e570c
    - .cxx_construct  : @16@0:8  imp=0x7ff8027e5739
    - blitCommandEncoder  : @16@0:8  imp=0x7ff8027e53c1
    - blitCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff8027e55dc
    - computeCommandEncoder  : @16@0:8  imp=0x7ff8027e54ce
    - computeCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff8027e5544
    - initDistributions  : v16@0:8  imp=0x7ff8027e347e
    - initWithCommandBuffer:commandQueue:descriptor:  : @40@0:8@16@24@32  imp=0x7ff8027e366e
    - mergeDistributions  : v16@0:8  imp=0x7ff8027e36da
    - parallelRenderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff8027e5674
    - postCompletionHandlers  : v16@0:8  imp=0x7ff8027e52c3
    - renderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff8027e5437

## MTLTelemetryCommandQueue : MTLToolsCommandQueue

- address: 0x7ff843af5ad0  ro: 0x7ff8403b3208
- instance size: 88  ivar start: 88  flags: 0x0
  instance methods (3):
    - commandBuffer  : @16@0:8  imp=0x7ff8027f708e
    - commandBufferWithDescriptor:  : @24@0:8@16  imp=0x7ff8027f72a8
    - commandBufferWithUnretainedReferences  : @16@0:8  imp=0x7ff8027f7194

## MTLTelemetryComputeCommandEncoder : MTLToolsComputeCommandEncoder

- address: 0x7ff843af5198  ro: 0x7ff8403a9f90
- instance size: 68  ivar start: 48  flags: 0x0
  ivar _telemetryDevice : @"MTLTelemetryDevice" @ 48 (size 8)
  ivar _telemetryCommandBuffer : @"MTLTelemetryCommandBuffer" @ 56 (size 8)
  ivar _ceDispatches : I @ 64 (size 4)
  instance methods (13):
    - accumDispatchDistribution:threadgroupsPerGrid:threadsPerThreadgroup:threadsPerGrid:  : v96@0:8Q16{?=QQQ}24{?=QQQ}48{?=QQQ}72  imp=0x7ff8027b48ab
    - dispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ff8027b4c14
    - dispatchThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerThreadgroup:  : v56@0:8@16Q24{?=QQQ}32  imp=0x7ff8027b4c9d
    - dispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ff8027b4d59
    - dispatchThreadsWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ff8027b4de2
    - endEncoding  : v16@0:8  imp=0x7ff8027b4ea6
    - initWithComputeCommandEncoder:commandBuffer:descriptor:  : @40@0:8@16@24@32  imp=0x7ff8027b47c3
    - memoryBarrierWithResources:count:  : v32@0:8r^@16Q24  imp=0x7ff8027b5208
    - memoryBarrierWithScope:  : v24@0:8Q16  imp=0x7ff8027b5194
    - setComputePipelineState:  : v24@0:8@16  imp=0x7ff8027b4848
    - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027b4f64
    - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027b5047
    - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ff8027b4b65

## MTLTelemetryComputePipelineState : MTLToolsComputePipelineState

- address: 0x7ff843af4b58  ro: 0x7ff84039cf78
- instance size: 64  ivar start: 52  flags: 0x0
  ivar uniqueID : I @ 52 (size 4)
  ivar device : @"MTLTelemetryDevice" @ 56 (size 8)
  instance methods (2):
    - accumulateUsage  : v16@0:8  imp=0x7ff80278445a
    - initWithComputePipelineState:reflection:parent:descriptor:  : @48@0:8@16@24@32@40  imp=0x7ff802784567
  class methods (1):
    - generateUniqueID  : I16@0:8  imp=0x7ff802784445

## MTLTelemetryDepthStencilState : MTLToolsDepthStencilState

- address: 0x7ff843af3d48  ro: 0x7ff84038fc70
- instance size: 36  ivar start: 36  flags: 0x0
  instance methods (1):
    - initWithBaseDepthStencilState:device:descriptor:  : @40@0:8@16@24@32  imp=0x7ff8027361ab

## MTLTelemetryDevice : MTLToolsDevice

- address: 0x7ff843af4ba8  ro: 0x7ff84039edd8
- instance size: 848  ivar start: 112  flags: 0x4
  ivar commandBufferDistribution : ^{MTLTelemetryCommandBufferCounttRec=II} @ 112 (size 8)
  ivar encoderDistribution : ^{MTLTelemetryEncoderDistributionRec={MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticUIRec=IIQI}} @ 120 (size 8)
  ivar parallellRenderEncoderDistribution : ^{MTLTelemetryStatisticUIRec=IIQI} @ 128 (size 8)
  ivar attachmentCount : ^{MTLTelemetryStatisticUIRec=IIQI} @ 136 (size 8)
  ivar textureBindCount : ^{MTLTelemetryStatisticUIRec=IIQI} @ 144 (size 8)
  ivar renderTargetArrayLengthDistribution : ^{MTLTelemetryStatisticUIRec=IIQI} @ 152 (size 8)
  ivar viewportDistribution : ^{MTLTelemetryViewportDistributionRec={MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticFRec=fffI}{MTLTelemetryStatisticFRec=fffI}{MTLTelemetryStatisticFRec=fffI}{MTLTelemetryStatisticFRec=fffI}} @ 160 (size 8)
  ivar scissorRectDistribution : ^{MTLTelemetryScissorRectDistributionRec={MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticFRec=fffI}{MTLTelemetryStatisticFRec=fffI}} @ 168 (size 8)
  ivar renderTargetMap : {unordered_map<MTLPixelFormat, MTLTelemetryRenderTargetDistribution, std::hash<unsigned long long>, std::equal_to<MTLPixelFormat>, std::allocator<std::pair<const MTLPixelFormat, MTLTelemetryRenderTargetDistribution>>>="__table_"{__hash_table<std::__hash_value_type<MTLPixelFormat, MTLTelemetryRenderTargetDistribution>, std::__unordered_map_hasher<MTLPixelFormat, std::__hash_value_type<MTLPixelFormat, MTLTelemetryRenderTargetDistribution>, std::hash<unsigned long long>, std::equal_to<MTLPixelFormat>>, std::__unordered_map_equal<MTLPixelFormat, std::__hash_value_type<MTLPixelFormat, MTLTelemetryRenderTargetDistribution>, std::equal_to<MTLPixelFormat>, std::hash<unsigned long long>>, std::allocator<std::__hash_value_type<MTLPixelFormat, MTLTelemetryRenderTargetDistribution>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryRenderTargetDistribution>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryRenderTargetDistribution>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryRenderTargetDistribution>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryRenderTargetDistribution>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryRenderTargetDistribution>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryRenderTargetDistribution>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryRenderTargetDistribution>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryRenderTargetDistribution>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryRenderTargetDistribution>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<MTLPixelFormat, std::__hash_value_type<MTLPixelFormat, MTLTelemetryRenderTargetDistribution>, std::hash<unsigned long long>, std::equal_to<MTLPixelFormat>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<MTLPixelFormat, std::__hash_value_type<MTLPixelFormat, MTLTelemetryRenderTargetDistribution>, std::equal_to<MTLPixelFormat>, std::hash<unsigned long long>>>="__value_"f}}} @ 176 (size 40)
  ivar bufferDistribution : ^{MTLTelemetryBufferDistributionRec={MTLTelemetryBufferStatRec={MTLTelemetryStatisticUIRec=IIQI}}} @ 216 (size 8)
  ivar textureMap : {unordered_map<MTLPixelFormat, MTLTelemetryTextureDistribution, std::hash<unsigned long long>, std::equal_to<MTLPixelFormat>, std::allocator<std::pair<const MTLPixelFormat, MTLTelemetryTextureDistribution>>>="__table_"{__hash_table<std::__hash_value_type<MTLPixelFormat, MTLTelemetryTextureDistribution>, std::__unordered_map_hasher<MTLPixelFormat, std::__hash_value_type<MTLPixelFormat, MTLTelemetryTextureDistribution>, std::hash<unsigned long long>, std::equal_to<MTLPixelFormat>>, std::__unordered_map_equal<MTLPixelFormat, std::__hash_value_type<MTLPixelFormat, MTLTelemetryTextureDistribution>, std::equal_to<MTLPixelFormat>, std::hash<unsigned long long>>, std::allocator<std::__hash_value_type<MTLPixelFormat, MTLTelemetryTextureDistribution>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryTextureDistribution>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryTextureDistribution>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryTextureDistribution>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryTextureDistribution>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryTextureDistribution>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryTextureDistribution>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryTextureDistribution>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryTextureDistribution>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryTextureDistribution>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<MTLPixelFormat, std::__hash_value_type<MTLPixelFormat, MTLTelemetryTextureDistribution>, std::hash<unsigned long long>, std::equal_to<MTLPixelFormat>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<MTLPixelFormat, std::__hash_value_type<MTLPixelFormat, MTLTelemetryTextureDistribution>, std::equal_to<MTLPixelFormat>, std::hash<unsigned long long>>>="__value_"f}}} @ 224 (size 40)
  ivar samplerDistribution : ^{MTLTelemetrySamplerDistributionRec=I[5[8{MTLTelemetrySamplerStatRec=I{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticFRec=fffI}{MTLTelemetryStatisticFRec=fffI}{MTLTelemetryStatisticUIRec=IIQI}}]]} @ 264 (size 8)
  ivar renderPipeUsageMap : {unordered_map<unsigned int, MTLTelemetryRenderPipelineUsageRec, std::hash<unsigned int>, std::equal_to<unsigned int>, std::allocator<std::pair<const unsigned int, MTLTelemetryRenderPipelineUsageRec>>>="__table_"{__hash_table<std::__hash_value_type<unsigned int, MTLTelemetryRenderPipelineUsageRec>, std::__unordered_map_hasher<unsigned int, std::__hash_value_type<unsigned int, MTLTelemetryRenderPipelineUsageRec>, std::hash<unsigned int>, std::equal_to<unsigned int>>, std::__unordered_map_equal<unsigned int, std::__hash_value_type<unsigned int, MTLTelemetryRenderPipelineUsageRec>, std::equal_to<unsigned int>, std::hash<unsigned int>>, std::allocator<std::__hash_value_type<unsigned int, MTLTelemetryRenderPipelineUsageRec>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryRenderPipelineUsageRec>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryRenderPipelineUsageRec>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryRenderPipelineUsageRec>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryRenderPipelineUsageRec>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryRenderPipelineUsageRec>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryRenderPipelineUsageRec>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryRenderPipelineUsageRec>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryRenderPipelineUsageRec>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryRenderPipelineUsageRec>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<unsigned int, std::__hash_value_type<unsigned int, MTLTelemetryRenderPipelineUsageRec>, std::hash<unsigned int>, std::equal_to<unsigned int>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<unsigned int, std::__hash_value_type<unsigned int, MTLTelemetryRenderPipelineUsageRec>, std::equal_to<unsigned int>, std::hash<unsigned int>>>="__value_"f}}} @ 272 (size 40)
  ivar renderFuncUsageMap : {unordered_map<unsigned int, MTLTelemetryRenderFuncUsageRec, std::hash<unsigned int>, std::equal_to<unsigned int>, std::allocator<std::pair<const unsigned int, MTLTelemetryRenderFuncUsageRec>>>="__table_"{__hash_table<std::__hash_value_type<unsigned int, MTLTelemetryRenderFuncUsageRec>, std::__unordered_map_hasher<unsigned int, std::__hash_value_type<unsigned int, MTLTelemetryRenderFuncUsageRec>, std::hash<unsigned int>, std::equal_to<unsigned int>>, std::__unordered_map_equal<unsigned int, std::__hash_value_type<unsigned int, MTLTelemetryRenderFuncUsageRec>, std::equal_to<unsigned int>, std::hash<unsigned int>>, std::allocator<std::__hash_value_type<unsigned int, MTLTelemetryRenderFuncUsageRec>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryRenderFuncUsageRec>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryRenderFuncUsageRec>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryRenderFuncUsageRec>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryRenderFuncUsageRec>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryRenderFuncUsageRec>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryRenderFuncUsageRec>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryRenderFuncUsageRec>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryRenderFuncUsageRec>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryRenderFuncUsageRec>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<unsigned int, std::__hash_value_type<unsigned int, MTLTelemetryRenderFuncUsageRec>, std::hash<unsigned int>, std::equal_to<unsigned int>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<unsigned int, std::__hash_value_type<unsigned int, MTLTelemetryRenderFuncUsageRec>, std::equal_to<unsigned int>, std::hash<unsigned int>>>="__value_"f}}} @ 312 (size 40)
  ivar renderPipelineDistribution : ^{MTLTelemetryRenderPipelineDistributionRec=[8I]III{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticUIRec=IIQI}IIIIIII} @ 352 (size 8)
  ivar vtxStatDistributionMap : {unordered_map<std::string, MTLTelemetryStatisticUIRec, std::hash<std::string>, std::equal_to<std::string>, std::allocator<std::pair<const std::string, MTLTelemetryStatisticUIRec>>>="__table_"{__hash_table<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, std::__unordered_map_hasher<std::string, std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, std::hash<std::string>, std::equal_to<std::string>>, std::__unordered_map_equal<std::string, std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, std::equal_to<std::string>, std::hash<std::string>>, std::allocator<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<std::string, std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, std::hash<std::string>, std::equal_to<std::string>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<std::string, std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, std::equal_to<std::string>, std::hash<std::string>>>="__value_"f}}} @ 360 (size 40)
  ivar fragStatDistributionMap : {unordered_map<std::string, MTLTelemetryStatisticUIRec, std::hash<std::string>, std::equal_to<std::string>, std::allocator<std::pair<const std::string, MTLTelemetryStatisticUIRec>>>="__table_"{__hash_table<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, std::__unordered_map_hasher<std::string, std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, std::hash<std::string>, std::equal_to<std::string>>, std::__unordered_map_equal<std::string, std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, std::equal_to<std::string>, std::hash<std::string>>, std::allocator<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<std::string, std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, std::hash<std::string>, std::equal_to<std::string>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<std::string, std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, std::equal_to<std::string>, std::hash<std::string>>>="__value_"f}}} @ 400 (size 40)
  ivar depthStateDistribution : ^{MTLTelemetryDepthStateDistributionRec=I[8I]} @ 440 (size 8)
  ivar frontFaceStencilStateDistribution : ^{MTLTelemetryStencilStateDistributionRec=[8[8I]][8[8I]][8[8I]]} @ 448 (size 8)
  ivar backFaceStencilStateDistribution : ^{MTLTelemetryStencilStateDistributionRec=[8[8I]][8[8I]][8[8I]]} @ 456 (size 8)
  ivar depthClipModeClampDistribution : ^{MTLTelemetryStatisticUIRec=IIQI} @ 464 (size 8)
  ivar computePipeUsageMap : {unordered_map<unsigned int, MTLTelemetryComputePipelineUsageRec, std::hash<unsigned int>, std::equal_to<unsigned int>, std::allocator<std::pair<const unsigned int, MTLTelemetryComputePipelineUsageRec>>>="__table_"{__hash_table<std::__hash_value_type<unsigned int, MTLTelemetryComputePipelineUsageRec>, std::__unordered_map_hasher<unsigned int, std::__hash_value_type<unsigned int, MTLTelemetryComputePipelineUsageRec>, std::hash<unsigned int>, std::equal_to<unsigned int>>, std::__unordered_map_equal<unsigned int, std::__hash_value_type<unsigned int, MTLTelemetryComputePipelineUsageRec>, std::equal_to<unsigned int>, std::hash<unsigned int>>, std::allocator<std::__hash_value_type<unsigned int, MTLTelemetryComputePipelineUsageRec>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryComputePipelineUsageRec>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryComputePipelineUsageRec>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryComputePipelineUsageRec>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryComputePipelineUsageRec>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryComputePipelineUsageRec>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryComputePipelineUsageRec>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryComputePipelineUsageRec>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryComputePipelineUsageRec>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryComputePipelineUsageRec>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<unsigned int, std::__hash_value_type<unsigned int, MTLTelemetryComputePipelineUsageRec>, std::hash<unsigned int>, std::equal_to<unsigned int>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<unsigned int, std::__hash_value_type<unsigned int, MTLTelemetryComputePipelineUsageRec>, std::equal_to<unsigned int>, std::hash<unsigned int>>>="__value_"f}}} @ 472 (size 40)
  ivar kernelUsageMap : {unordered_map<unsigned int, MTLTelemetryKernelUsageRec, std::hash<unsigned int>, std::equal_to<unsigned int>, std::allocator<std::pair<const unsigned int, MTLTelemetryKernelUsageRec>>>="__table_"{__hash_table<std::__hash_value_type<unsigned int, MTLTelemetryKernelUsageRec>, std::__unordered_map_hasher<unsigned int, std::__hash_value_type<unsigned int, MTLTelemetryKernelUsageRec>, std::hash<unsigned int>, std::equal_to<unsigned int>>, std::__unordered_map_equal<unsigned int, std::__hash_value_type<unsigned int, MTLTelemetryKernelUsageRec>, std::equal_to<unsigned int>, std::hash<unsigned int>>, std::allocator<std::__hash_value_type<unsigned int, MTLTelemetryKernelUsageRec>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryKernelUsageRec>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryKernelUsageRec>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryKernelUsageRec>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryKernelUsageRec>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryKernelUsageRec>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryKernelUsageRec>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryKernelUsageRec>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryKernelUsageRec>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<unsigned int, MTLTelemetryKernelUsageRec>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<unsigned int, std::__hash_value_type<unsigned int, MTLTelemetryKernelUsageRec>, std::hash<unsigned int>, std::equal_to<unsigned int>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<unsigned int, std::__hash_value_type<unsigned int, MTLTelemetryKernelUsageRec>, std::equal_to<unsigned int>, std::hash<unsigned int>>>="__value_"f}}} @ 512 (size 40)
  ivar computePipelineDistribution : ^{MTLTelemetryComputePipelineDistributionRec=IIIII} @ 552 (size 8)
  ivar computeStatDistributionMap : {unordered_map<std::string, MTLTelemetryStatisticUIRec, std::hash<std::string>, std::equal_to<std::string>, std::allocator<std::pair<const std::string, MTLTelemetryStatisticUIRec>>>="__table_"{__hash_table<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, std::__unordered_map_hasher<std::string, std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, std::hash<std::string>, std::equal_to<std::string>>, std::__unordered_map_equal<std::string, std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, std::equal_to<std::string>, std::hash<std::string>>, std::allocator<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<std::string, std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, std::hash<std::string>, std::equal_to<std::string>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<std::string, std::__hash_value_type<std::string, MTLTelemetryStatisticUIRec>, std::equal_to<std::string>, std::hash<std::string>>>="__value_"f}}} @ 560 (size 40)
  ivar commandBufferDispatchDistribution : ^{MTLTelemetryStatisticUIRec=IIQI} @ 600 (size 8)
  ivar computeEncoderDispatchDistribution : ^{MTLTelemetryStatisticUIRec=IIQI} @ 608 (size 8)
  ivar commandBufferDrawCallDistribution : ^{MTLTelemetryStatisticUIRec=IIQI} @ 616 (size 8)
  ivar renderEncoderDrawCallDistribution : ^{MTLTelemetryStatisticUIRec=IIQI} @ 624 (size 8)
  ivar drawDistribution : ^{MTLTelemetryDrawDistributionRec=[5[3[3{MTLTelemetryDrawStatRec=I{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticUIRec=IIQI}}]]]} @ 632 (size 8)
  ivar dispatchDistribution : ^{MTLTelemetryDispatchDistributionRec=I{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticUIRec=IIQI}} @ 640 (size 8)
  ivar blitMap : {unordered_map<MTLPixelFormat, MTLTelemetryBlitDistribution, std::hash<unsigned long long>, std::equal_to<MTLPixelFormat>, std::allocator<std::pair<const MTLPixelFormat, MTLTelemetryBlitDistribution>>>="__table_"{__hash_table<std::__hash_value_type<MTLPixelFormat, MTLTelemetryBlitDistribution>, std::__unordered_map_hasher<MTLPixelFormat, std::__hash_value_type<MTLPixelFormat, MTLTelemetryBlitDistribution>, std::hash<unsigned long long>, std::equal_to<MTLPixelFormat>>, std::__unordered_map_equal<MTLPixelFormat, std::__hash_value_type<MTLPixelFormat, MTLTelemetryBlitDistribution>, std::equal_to<MTLPixelFormat>, std::hash<unsigned long long>>, std::allocator<std::__hash_value_type<MTLPixelFormat, MTLTelemetryBlitDistribution>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryBlitDistribution>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryBlitDistribution>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryBlitDistribution>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryBlitDistribution>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryBlitDistribution>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryBlitDistribution>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryBlitDistribution>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryBlitDistribution>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<MTLPixelFormat, MTLTelemetryBlitDistribution>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<MTLPixelFormat, std::__hash_value_type<MTLPixelFormat, MTLTelemetryBlitDistribution>, std::hash<unsigned long long>, std::equal_to<MTLPixelFormat>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<MTLPixelFormat, std::__hash_value_type<MTLPixelFormat, MTLTelemetryBlitDistribution>, std::equal_to<MTLPixelFormat>, std::hash<unsigned long long>>>="__value_"f}}} @ 648 (size 40)
  ivar commandBufferBlitDistribution : ^{MTLTelemetryStatisticUIRec=IIQI} @ 688 (size 8)
  ivar blitEncoderBlitDistribution : ^{MTLTelemetryStatisticUIRec=IIQI} @ 696 (size 8)
  ivar commandBufferMemoryBarrierDistribution : ^{MTLTelemetryStatisticUIRec=IIQI} @ 704 (size 8)
  ivar kernelDistribution : ^{MTLTelemetryKernelDistributionRec={MTLTelemetryStatisticIRec=iiqi}{MTLTelemetryStatisticIRec=iiqi}{MTLTelemetryStatisticIRec=iiqi}{MTLTelemetryStatisticIRec=iiqi}} @ 712 (size 8)
  ivar anisoClippedCounts : ^{MTLTelemetryAnisoClippedCountsRec=[4I]} @ 720 (size 8)
  ivar queue : @"NSObject<OS_dispatch_queue>" @ 728 (size 8)
  ivar timebase : {mach_timebase_info="numer"I"denom"I} @ 736 (size 8)
  ivar _timerScale : d @ 744 (size 8)
  ivar _timer : @"NSObject<OS_dispatch_source>" @ 752 (size 8)
  ivar _isGLMTL : c @ 760 (size 1)
  ivar supportQuery : {MTLTelemetrySupportQueryStatRec="featureSetCount"{unordered_map<std::string, unsigned int, std::hash<std::string>, std::equal_to<std::string>, std::allocator<std::pair<const std::string, unsigned int>>>="__table_"{__hash_table<std::__hash_value_type<std::string, unsigned int>, std::__unordered_map_hasher<std::string, std::__hash_value_type<std::string, unsigned int>, std::hash<std::string>, std::equal_to<std::string>>, std::__unordered_map_equal<std::string, std::__hash_value_type<std::string, unsigned int>, std::equal_to<std::string>, std::hash<std::string>>, std::allocator<std::__hash_value_type<std::string, unsigned int>>>="__bucket_list_"{unique_ptr<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, unsigned int>, void *> *> *[], std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, unsigned int>, void *> *> *>>>="__ptr_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, unsigned int>, void *> *> **, std::__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, unsigned int>, void *> *> *>>>="__value_"^^v"__value_"{__bucket_list_deallocator<std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, unsigned int>, void *> *> *>>="__data_"{__compressed_pair<unsigned long, std::allocator<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, unsigned int>, void *> *> *>>="__value_"Q}}}}"__p1_"{__compressed_pair<std::__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, unsigned int>, void *> *>, std::allocator<std::__hash_node<std::__hash_value_type<std::string, unsigned int>, void *>>>="__value_"{__hash_node_base<std::__hash_node<std::__hash_value_type<std::string, unsigned int>, void *> *>="__next_"^v}}"__p2_"{__compressed_pair<unsigned long, std::__unordered_map_hasher<std::string, std::__hash_value_type<std::string, unsigned int>, std::hash<std::string>, std::equal_to<std::string>>>="__value_"Q}"__p3_"{__compressed_pair<float, std::__unordered_map_equal<std::string, std::__hash_value_type<std::string, unsigned int>, std::equal_to<std::string>, std::hash<std::string>>>="__value_"f}}}"texSampleCount"{MTLTelemetryStatisticUIRec="min"I"max"I"total"Q"count"I}} @ 768 (size 64)
  ivar _telemetryLog : @"NSObject<OS_os_log>" @ 832 (size 8)
  ivar _startTime : Q @ 840 (size 8)
  property telemetryLog : T@"NSObject<OS_os_log>",R,N,V_telemetryLog
  property startTime : TQ,N,V_startTime
  instance methods (48):
    - dealloc  : v16@0:8  imp=0x7ff80278ea84
    - .cxx_destruct  : v16@0:8  imp=0x7ff802790d74
    - .cxx_construct  : @16@0:8  imp=0x7ff802790e28
    - newCommandQueue  : @16@0:8  imp=0x7ff80278fbd5
    - newRenderPipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff802790438
    - _newComputePipelineStateWithFunction:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff802790ac1
    - _newRenderPipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff8027902be
    - enableTelemetry  : B16@0:8  imp=0x7ff80278f2a9
    - newComputePipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff8027905e0
    - _newComputePipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff802790791
    - _newComputePipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff8027905f9
    - _newComputePipelineStateWithFunction:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff8027908ff
    - _newRenderPipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff80279049d
    - emitFeatureQueryUsage  : v16@0:8  imp=0x7ff80278f335
    - emitTelemetry  : v16@0:8  imp=0x7ff80278f626
    - heapBufferSizeAndAlignWithLength:options:  : {?=QQ}32@0:8Q16Q24  imp=0x7ff80278fd62
    - heapTextureSizeAndAlignWithDescriptor:  : {?=QQ}24@0:8@16  imp=0x7ff80278fd31
    - initDistributions  : v16@0:8  imp=0x7ff80278ec76
    - initWithBaseObject:parent:  : @32@0:8@16@24  imp=0x7ff80278f05a
    - newBufferWithBytes:length:options:  : @40@0:8r^v16Q24Q32  imp=0x7ff80278fe9f
    - newBufferWithBytesNoCopy:length:options:deallocator:  : @48@0:8^v16Q24Q32@?40  imp=0x7ff80278ff2f
    - newBufferWithDescriptor:  : @24@0:8@16  imp=0x7ff80278ffd2
    - newBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ff80278fe1e
    - newCommandQueueWithDescriptor:  : @24@0:8@16  imp=0x7ff80278fcb8
    - newCommandQueueWithMaxCommandBufferCount:  : @24@0:8Q16  imp=0x7ff80278fc3f
    - newComputePipelineStateWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff8027906c9
    - newComputePipelineStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff8027905b2
    - newComputePipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff80279072c
    - newComputePipelineStateWithFunction:completionHandler:  : v32@0:8@16@?24  imp=0x7ff8027909f9
    - newComputePipelineStateWithFunction:error:  : @32@0:8@16^@24  imp=0x7ff8027908b8
    - newComputePipelineStateWithFunction:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff802790a5c
    - newComputePipelineStateWithFunction:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff8027908e6
    - newDepthStencilStateWithDescriptor:  : @24@0:8@16  imp=0x7ff8027900b7
    - newHeapWithDescriptor:  : @24@0:8@16  imp=0x7ff80278fda2
    - newRenderPipelineStateWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff8027903d5
    - newRenderPipelineStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff8027903a7
    - newRenderPipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff80279038e
    - newSamplerStateWithDescriptor:  : @24@0:8@16  imp=0x7ff802790242
    - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ff802790133
    - newTextureWithDescriptor:iosurface:plane:  : @40@0:8@16^{__IOSurface=}24Q32  imp=0x7ff8027901af
    - setGLMode:  : v20@0:8c16  imp=0x7ff80278f2c0
    - setStartTime:  : v24@0:8Q16  imp=0x7ff802790d63
    - setTimerInterval:  : v24@0:8d16  imp=0x7ff80278efef
    - startTime  : Q16@0:8  imp=0x7ff802790d52
    - startTimerWithInterval:  : v24@0:8d16  imp=0x7ff80278fb60
    - supportsFeatureSet:  : c24@0:8Q16  imp=0x7ff802790c0a
    - supportsTextureSampleCount:  : c24@0:8Q16  imp=0x7ff802790cd6
    - telemetryLog  : @16@0:8  imp=0x7ff802790d41

## MTLTelemetryHeap : MTLToolsHeap

- address: 0x7ff843af3488  ro: 0x7ff840380810
- instance size: 48  ivar start: 40  flags: 0x0
  ivar _telemetryDevice : @"MTLTelemetryDevice" @ 40 (size 8)
  property telemetryDevice : T@"MTLTelemetryDevice",R,N,V_telemetryDevice
  instance methods (7):
    - initWithHeap:descriptor:device:  : @40@0:8@16@24@32  imp=0x7ff802707f08
    - telemetryDevice  : @16@0:8  imp=0x7ff80270828e
    - newBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ff80270802f
    - newBufferWithLength:options:offset:  : @40@0:8Q16Q24Q32  imp=0x7ff80270816d
    - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ff8027080b8
    - newTextureWithDescriptor:offset:  : @32@0:8@16Q24  imp=0x7ff802708205
    - setPurgeableState:  : Q24@0:8Q16  imp=0x7ff80270813c

## MTLTelemetryParallelRenderCommandEncoder : MTLToolsParallelRenderCommandEncoder

- address: 0x7ff843af4608  ro: 0x7ff8403995e8
- instance size: 76  ivar start: 48  flags: 0x0
  ivar _telemetryDevice : @"MTLTelemetryDevice" @ 48 (size 8)
  ivar _telemetryCommandBuffer : @"MTLTelemetryCommandBuffer" @ 56 (size 8)
  ivar _descriptor : @"MTLRenderPassDescriptor" @ 64 (size 8)
  ivar _encoderCount : I @ 72 (size 4)
  instance methods (3):
    - endEncoding  : v16@0:8  imp=0x7ff802764cdb
    - initWithBaseRenderPass:commandBuffer:descriptor:  : @40@0:8@16@24@32  imp=0x7ff802764bb4
    - renderCommandEncoder  : @16@0:8  imp=0x7ff802764c56

## MTLTelemetryRenderCommandEncoder : MTLToolsRenderCommandEncoder

- address: 0x7ff843af56e8  ro: 0x7ff8403b0ae0
- instance size: 96  ivar start: 48  flags: 0x0
  ivar _telemetryDevice : @"MTLTelemetryDevice" @ 48 (size 8)
  ivar _telemetryCommandBuffer : @"MTLTelemetryCommandBuffer" @ 56 (size 8)
  ivar _reDraws : I @ 64 (size 4)
  ivar _anisoFragmentSamplers : @"NSMutableSet" @ 72 (size 8)
  ivar _clippedMip2DFragmentTextures : @"NSMutableDictionary" @ 80 (size 8)
  ivar _telemetryPipeline : @"MTLTelemetryRenderPipelineState" @ 88 (size 8)
  instance methods (30):
    - setScissorRect:  : v48@0:8{?=QQQQ}16  imp=0x7ff8027e298d
    - accumDrawWithType:indexType:primitiveType:vertexCount:instanceCount:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ff8027e115a
    - accumScissorRectTelemetry:count:  : v32@0:8r^{?=QQQQ}16Q24  imp=0x7ff8027e27b9
    - accumViewportTelemetry:count:  : v32@0:8r^{?=dddddd}16Q24  imp=0x7ff8027e2449
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:  : v56@0:8Q16Q24Q32@40Q48  imp=0x7ff8027e1617
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:  : v64@0:8Q16Q24Q32@40Q48Q56  imp=0x7ff8027e1566
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ff8027e17f9
    - drawIndexedPrimitives:indexType:indexBuffer:indexBufferOffset:indirectBuffer:indirectBufferOffset:  : v64@0:8Q16Q24@32Q40@48Q56  imp=0x7ff8027e1954
    - drawPrimitives:indirectBuffer:indirectBufferOffset:  : v40@0:8Q16@24Q32  imp=0x7ff8027e18aa
    - drawPrimitives:vertexStart:vertexCount:  : v40@0:8Q16Q24Q32  imp=0x7ff8027e1764
    - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ff8027e16c8
    - endEncoding  : v16@0:8  imp=0x7ff8027e1a1b
    - initTelemetryWithDescriptor:commandBuffer:  : v32@0:8@16@24  imp=0x7ff8027e08fa
    - initWithRenderCommandEncoder:parent:commandBuffer:descriptor:  : @48@0:8@16@24@32@40  imp=0x7ff8027e0f5f
    - initWithRenderCommandEncoder:parent:descriptor:  : @40@0:8@16@24@32  imp=0x7ff8027e0fbf
    - memoryBarrierWithResources:count:afterStages:beforeStages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ff8027e23b9
    - memoryBarrierWithScope:afterStages:beforeStages:  : v40@0:8Q16Q24Q32  imp=0x7ff8027e2331
    - setDepthClipMode:  : v24@0:8Q16  imp=0x7ff8027e1108
    - setDepthStencilState:  : v24@0:8@16  imp=0x7ff8027e10c0
    - setFragmentSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027e1efc
    - setFragmentSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ff8027e20da
    - setFragmentSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ff8027e21b7
    - setFragmentSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027e1fc5
    - setFragmentTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027e1b25
    - setFragmentTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027e1cd5
    - setRenderPipelineState:  : v24@0:8@16  imp=0x7ff8027e1022
    - setScissorRects:count:  : v32@0:8r^{?=QQQQ}16Q24  imp=0x7ff8027e2a11
    - setViewport:  : v64@0:8{?=dddddd}16  imp=0x7ff8027e26b5
    - setViewports:count:  : v32@0:8r^{?=dddddd}16Q24  imp=0x7ff8027e2742
    - textureBarrier  : v16@0:8  imp=0x7ff8027e22ed

## MTLTelemetryRenderPipelineState : MTLToolsRenderPipelineState

- address: 0x7ff843af4ce8  ro: 0x7ff8403a0490
- instance size: 72  ivar start: 36  flags: 0x0
  ivar uniqueID : I @ 36 (size 4)
  ivar device : @"MTLTelemetryDevice" @ 40 (size 8)
  ivar hasAnisoConstantSampler : c @ 48 (size 1)
  ivar activeFragmentSamplers : @"NSSet" @ 56 (size 8)
  ivar activeFragmentTextures : @"NSSet" @ 64 (size 8)
  instance methods (3):
    - dealloc  : v16@0:8  imp=0x7ff80279c1c6
    - accumulateUsage  : v16@0:8  imp=0x7ff80279b2f6
    - initWithPipelineState:reflection:parent:descriptor:  : @48@0:8@16@24@32@40  imp=0x7ff80279b3b3
  class methods (1):
    - generateUniqueID  : I16@0:8  imp=0x7ff80279b2e1

## MTLTelemetrySamplerState : MTLToolsSamplerState

- address: 0x7ff843af3618  ro: 0x7ff840380bd0
- instance size: 48  ivar start: 36  flags: 0x0
  ivar isAniso : c @ 36 (size 1)
  ivar _descriptor : @"MTLSamplerDescriptor" @ 40 (size 8)
  property descriptor : T@"MTLSamplerDescriptor",R,C,N,V_descriptor
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ff80270a792
    - descriptor  : @16@0:8  imp=0x7ff80270a7d4
    - initWithBaseSamplerState:device:descriptor:  : @40@0:8@16@24@32  imp=0x7ff80270a552
    - setSamplerStatsWithDescriptor:telemetryStat:  : v32@0:8@16^{MTLTelemetrySamplerStatRec=I{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticUIRec=IIQI}{MTLTelemetryStatisticFRec=fffI}{MTLTelemetryStatisticFRec=fffI}{MTLTelemetryStatisticUIRec=IIQI}}24  imp=0x7ff80270a2f4

## MTLTelemetryTexture : MTLToolsTexture

- address: 0x7ff843af3f28  ro: 0x7ff840392ef8
- instance size: 104  ivar start: 80  flags: 0x0
  ivar mipmapClipType : Q @ 80 (size 8)
  ivar _telemetryDescriptor : @"MTLTextureDescriptor" @ 88 (size 8)
  ivar _telemetryDevice : @"MTLTelemetryDevice" @ 96 (size 8)
  instance methods (11):
    - accumTextureDistribution:category:pixelFormat:baseAddr:rowBytes:isLinear:  : v60@0:8@16Q24Q32Q40Q48c56  imp=0x7ff802744b0e
    - initMipmapClipType  : v16@0:8  imp=0x7ff802744ead
    - initWithBaseTexture:device:buffer:descriptor:offset:bytesPerRow:  : @64@0:8@16@24@32@40Q48Q56  imp=0x7ff802744fcd
    - initWithBaseTexture:device:descriptor:  : @40@0:8@16@24@32  imp=0x7ff8027451d0
    - initWithBaseTexture:device:descriptor:plane:  : @48@0:8@16@24@32Q40  imp=0x7ff8027450c8
    - initWithBaseTexture:device:texture:descriptor:  : @48@0:8@16@24@32@40  imp=0x7ff802745286
    - initWithBaseTexture:device:texture:pixelFormat:  : @48@0:8@16@24@32Q40  imp=0x7ff802745322
    - initWithBaseTexture:device:texture:pixelFormat:textureType:levels:slices:swizzle:  : @92@0:8@16@24@32Q40Q48{_NSRange=QQ}56{_NSRange=QQ}72{?=CCCC}88  imp=0x7ff80274533f
    - newTextureViewWithPixelFormat:  : @24@0:8Q16  imp=0x7ff8027456aa
    - newTextureViewWithPixelFormat:textureType:levels:slices:  : @64@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48  imp=0x7ff80274579a
    - newTextureViewWithPixelFormat:textureType:levels:slices:swizzle:  : @68@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48{?=CCCC}64  imp=0x7ff802745896

## MTLToolsAccelerationStructure : MTLToolsResource

- address: 0x7ff843af51e8  ro: 0x7ff8403aa8c8
- instance size: 64  ivar start: 56  flags: 0x0
  ivar _toolsBuffer : @"MTLToolsBuffer" @ 56 (size 8)
  property uniqueIdentifier : TQ,R,N
  property accelerationStructureUniqueIdentifier : TQ,R,N
  property buffer : T@"<MTLBuffer>",R,N
  property bufferOffset : TQ,R,N
  property descriptor : T@"MTLAccelerationStructureDescriptor",?,&,N
  property resourceIndex : TQ,R,N
  property gpuHandle : TQ,R
  property size : TQ,R,N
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
  instance methods (13):
    - dealloc  : v16@0:8  imp=0x7ff8027b5542
    - uniqueIdentifier  : Q16@0:8  imp=0x7ff8027b52d7
    - initWithBaseObject:parent:heap:  : @40@0:8@16@24@32  imp=0x7ff8027b54b0
    - accelerationStructureUniqueIdentifier  : Q16@0:8  imp=0x7ff8027b5302
    - buffer  : @16@0:8  imp=0x7ff8027b540a
    - bufferOffset  : Q16@0:8  imp=0x7ff8027b52ac
    - descriptor  : @16@0:8  imp=0x7ff8027b532d
    - gpuHandle  : Q16@0:8  imp=0x7ff8027b53b4
    - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff8027b53df
    - initWithBaseObject:parent:  : @32@0:8@16@24  imp=0x7ff8027b541b
    - resourceIndex  : Q16@0:8  imp=0x7ff8027b5389
    - setDescriptor:  : v24@0:8@16  imp=0x7ff8027b5358
    - size  : Q16@0:8  imp=0x7ff8027b5281

## MTLToolsAccelerationStructureCommandEncoder : MTLToolsCommandEncoder

- address: 0x7ff843af3898  ro: 0x7ff840385c18
- instance size: 48  ivar start: 48  flags: 0x0
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (36):
    - serializeAccelerationStructure:toBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff8027152c1
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ff802715cb0
    - buildAccelerationStructure:descriptor:scratchBuffer:scratchBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff802714996
    - copyAccelerationStructure:toAccelerationStructure:  : v32@0:8@16@24  imp=0x7ff802714b29
    - copyAndCompactAccelerationStructure:toAccelerationStructure:  : v32@0:8@16@24  imp=0x7ff802714c6a
    - deserializeAccelerationStructure:fromBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff802715329
    - deserializeAccelerationStructure:primitiveAccelerationStructures:fromBuffer:serializedBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff802715391
    - deserializeInstanceAccelerationStructure:primitiveAccelerationStructures:fromBuffer:serializedBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff80271500b
    - deserializeInstanceAccelerationStructure:primitiveAccelerationStructures:fromBuffer:serializedBufferOffset:withDescriptor:  : v56@0:8@16@24@32Q40@48  imp=0x7ff8027151a6
    - deserializePrimitiveAccelerationStructure:fromBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff802714fa3
    - deserializePrimitiveAccelerationStructure:fromBuffer:serializedBufferOffset:withDescriptor:  : v48@0:8@16@24Q32@40  imp=0x7ff802715125
    - endEncodingAndRetrieveProgramAddressTable  : @16@0:8  imp=0x7ff802715d7b
    - initWithAccelerationStructureCommandEncoder:parent:descriptor:  : @40@0:8@16@24@32  imp=0x7ff8027148db
    - refitAccelerationStructure:descriptor:destination:scratchBuffer:scratchBufferOffset:  : v56@0:8@16@24@32@40Q48  imp=0x7ff802714a17
    - refitAccelerationStructure:descriptor:destination:scratchBuffer:scratchBufferOffset:options:  : v64@0:8@16@24@32@40Q48Q56  imp=0x7ff802714aa0
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ff802715a13
    - serializeInstanceAccelerationStructure:primitiveAccelerationStructures:toBuffer:serializedBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff802714e89
    - serializePrimitiveAccelerationStructure:toBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff802714e21
    - updateFence:  : v24@0:8@16  imp=0x7ff802715a70
    - useHeap:  : v24@0:8@16  imp=0x7ff802715c58
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ff802715b20
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ff802715b87
    - waitForFence:  : v24@0:8@16  imp=0x7ff802715ac8
    - writeAccelerationStructureSerializationData:toBuffer:offset:  : v40@0:8@16@24Q32  imp=0x7ff8027159ab
    - writeAccelerationStructureTraversalDepth:toBuffer:offset:  : v40@0:8@16@24Q32  imp=0x7ff802715da6
    - writeCompactedAccelerationStructureSize:toBuffer:offset:  : v40@0:8@16@24Q32  imp=0x7ff802714b8c
    - writeCompactedAccelerationStructureSize:toBuffer:offset:sizeDataType:  : v48@0:8@16@24Q32Q40  imp=0x7ff802714bf4
    - writeDeserializedAccelerationStructureSize:serializedOffset:toBuffer:sizeBufferOffset:  : v48@0:8@16Q24@32Q40  imp=0x7ff802714d35
    - writeDeserializedPrimitiveAccelerationStructureSizes:serializedOffset:toBuffer:sizesBufferOffset:  : v48@0:8@16Q24@32Q40  imp=0x7ff802714dab
    - writeGenericBVHStructureOfAccelerationStructure:headerBuffer:headerBufferOffset:innerNodeBuffer:innerNodeBufferOffset:leafNodeBuffer:leafNodeBufferOffset:primitiveBuffer:primitiveBufferOffset:geometryBuffer:geometryOffset:instanceTransformBuffer:instanceTransformOffset:controlPointBuffer:controlPointBufferOffset:  : v136@0:8@16@24Q32@40Q48@56Q64@72Q80@88Q96@104Q112@120Q128  imp=0x7ff8027158c0
    - writeGenericBVHStructureOfAccelerationStructure:into:  : c32@0:8@16@24  imp=0x7ff8027155d2
    - writeGenericBVHStructureSizesOfAccelerationStructure:into:  : c32@0:8@16@24  imp=0x7ff80271557b
    - writeGenericBVHStructureSizesOfAccelerationStructure:toBuffer:sizesBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff802715858
    - writeGeometryOfAccelerationStructure:toBuffer:geometryBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff802715513
    - writeGeometrySizeOfAccelerationStructure:toBuffer:sizeBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff8027154ab
    - writeSerializedAccelerationStructureSize:toBuffer:sizeBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff802714ccd

## MTLToolsArgumentEncoder : MTLToolsObject

- address: 0x7ff843af26a0  ro: 0x7ff8403a7368
- instance size: 36  ivar start: 36  flags: 0x0
  property layout : T@"_MTLIndirectArgumentBufferLayout",R,N
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property encodedLength : TQ,R
  property alignment : TQ,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (31):
    - setRenderPipelineState:atIndex:  : v32@0:8@16Q24  imp=0x7ff80279dd29
    - alignment  : Q16@0:8  imp=0x7ff80279d878
    - constantDataAtIndex:  : ^v24@0:8Q16  imp=0x7ff80279d847
    - device  : @16@0:8  imp=0x7ff80279d8a3
    - encodedLength  : Q16@0:8  imp=0x7ff80279d81c
    - label  : @16@0:8  imp=0x7ff80279d7c0
    - layout  : @16@0:8  imp=0x7ff80279d8ed
    - newArgumentEncoderForBufferAtIndex:  : @24@0:8Q16  imp=0x7ff80279df21
    - setAccelerationStructure:atIndex:  : v32@0:8@16Q24  imp=0x7ff80279df9a
    - setArgumentBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff80279d918
    - setArgumentBuffer:startOffset:arrayElement:  : v40@0:8@16Q24Q32  imp=0x7ff80279d96f
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80279d9cc
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff80279dad7
    - setComputePipelineState:atIndex:  : v32@0:8@16Q24  imp=0x7ff80279ddd1
    - setComputePipelineStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80279de28
    - setIndirectCommandBuffer:atIndex:  : v32@0:8@16Q24  imp=0x7ff80279de79
    - setIndirectCommandBuffers:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80279ded0
    - setIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80279e099
    - setIntersectionFunctionTable:atIndex:  : v32@0:8@16Q24  imp=0x7ff80279e1e9
    - setIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80279e0f0
    - setIntersectionFunctionTables:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80279e240
    - setLabel:  : v24@0:8@16  imp=0x7ff80279d7eb
    - setRenderPipelineStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80279dd80
    - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff80279da80
    - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80279dc66
    - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff80279da29
    - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80279dba3
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80279dff1
    - setVisibleFunctionTable:atIndex:  : v32@0:8@16Q24  imp=0x7ff80279e141
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80279e048
    - setVisibleFunctionTables:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80279e198

## MTLToolsBinaryArchive : MTLToolsObject

- address: 0x7ff843af3820  ro: 0x7ff840384430
- instance size: 36  ivar start: 36  flags: 0x0
  property options : TQ,R
  property keys : T@"NSArray",R
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (27):
    - keys  : @16@0:8  imp=0x7ff8027110d8
    - options  : Q16@0:8  imp=0x7ff802710c6d
    - storeComputePipelineDescriptor:  : c24@0:8@16  imp=0x7ff8027111c1
    - addLibraryWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff802710fe4
    - addComputePipelineFunctionsWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff802710c98
    - addComputePipelineFunctionsWithDescriptor:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff802710cfa
    - addFunctionWithDescriptor:library:error:  : c40@0:8@16@24^@32  imp=0x7ff8027112f0
    - addMeshRenderPipelineFunctionsWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff802710f11
    - addMeshRenderPipelineFunctionsWithDescriptor:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff802710f73
    - addRenderPipelineFunctionsWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff802710d6b
    - addRenderPipelineFunctionsWithDescriptor:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff802710dcd
    - addTileRenderPipelineFunctionsWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff802710e3e
    - addTileRenderPipelineFunctionsWithDescriptor:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff802710ea0
    - archiveFunctionIds  : @16@0:8  imp=0x7ff802711285
    - device  : @16@0:8  imp=0x7ff802710c59
    - enumerateArchivesFromBackingFile:  : c24@0:8@?16  imp=0x7ff80271115f
    - enumerateArchivesFromPipelineCollection:  : c24@0:8@?16  imp=0x7ff802711190
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff802711103
    - label  : @16@0:8  imp=0x7ff802710bfd
    - pipelineCollection  : ^{MTLPipelineCollection=}16@0:8  imp=0x7ff802711134
    - recompileToArchiveWithURL:error:  : c32@0:8@16^@24  imp=0x7ff8027112b0
    - serializeToURL:error:  : c32@0:8@16^@24  imp=0x7ff802711053
    - serializeToURL:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff802711093
    - setLabel:  : v24@0:8@16  imp=0x7ff802710c28
    - storeMeshRenderPipelineDescriptor:  : c24@0:8@16  imp=0x7ff802711254
    - storeRenderPipelineDescriptor:  : c24@0:8@16  imp=0x7ff8027111f2
    - storeTileRenderPipelineDescriptor:  : c24@0:8@16  imp=0x7ff802711223

## MTLToolsBlitCommandEncoder : MTLToolsCommandEncoder

- address: 0x7ff843af26c8  ro: 0x7ff84037f510
- instance size: 48  ivar start: 48  flags: 0x0
  property commandBuffer : T@"MTLToolsCommandBuffer",R,D,N
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (35):
    - synchronizeTexture:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ff8026fd330
    - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v120@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96  imp=0x7ff8026fd4c6
    - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:options:  : v128@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96Q120  imp=0x7ff8026fd591
    - copyFromBuffer:sourceOffset:toBuffer:destinationOffset:size:  : v56@0:8@16Q24@32Q40Q48  imp=0x7ff8026fd78f
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:  : v120@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112  imp=0x7ff8026fd665
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:options:  : v128@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112Q120  imp=0x7ff8026fd6fa
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v136@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112  imp=0x7ff8026fd39c
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:options:  : v144@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112Q136  imp=0x7ff8026fd431
    - copyFromTexture:sourceSlice:sourceLevel:toTexture:destinationSlice:destinationLevel:sliceCount:levelCount:  : v80@0:8@16Q24Q32@40Q48Q56Q64Q72  imp=0x7ff8026fdb94
    - copyFromTexture:toTexture:  : v32@0:8@16@24  imp=0x7ff8026fdc29
    - copyIndirectCommandBuffer:sourceRange:destination:destinationIndex:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ff8026fdf9a
    - endEncodingAndRetrieveProgramAddressTable  : @16@0:8  imp=0x7ff8026fe19c
    - fillBuffer:range:pattern4:  : v44@0:8@16{_NSRange=QQ}24I40  imp=0x7ff8026fd8f6
    - fillBuffer:range:value:  : v44@0:8@16{_NSRange=QQ}24C40  imp=0x7ff8026fd87c
    - fillTexture:level:slice:region:bytes:length:  : v104@0:8@16Q24Q32{?={?=QQQ}{?=QQQ}}40r^v88Q96  imp=0x7ff8026fd970
    - fillTexture:level:slice:region:color:  : v120@0:8@16Q24Q32{?={?=QQQ}{?=QQQ}}40{?=dddd}88  imp=0x7ff8026fd9ea
    - fillTexture:level:slice:region:color:pixelFormat:  : v128@0:8@16Q24Q32{?={?=QQQ}{?=QQQ}}40{?=dddd}88Q120  imp=0x7ff8026fda56
    - generateMipmapsForTexture:  : v24@0:8@16  imp=0x7ff8026fd824
    - getTextureAccessCounters:region:mipLevel:slice:resetCounters:countersBuffer:countersBufferOffset:  : v108@0:8@16{?={?=QQQ}{?=QQQ}}24Q72Q80c88@92Q100  imp=0x7ff8026fdcab
    - initWithBaseObject:parent:  : @32@0:8@16@24  imp=0x7ff8026fd15c
    - initWithBlitCommandEncoder:parent:descriptor:  : @40@0:8@16@24@32  imp=0x7ff8026fd171
    - invalidateCompressedTexture:  : v24@0:8@16  imp=0x7ff8026fdad0
    - invalidateCompressedTexture:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ff8026fdb28
    - optimizeContentsForCPUAccess:  : v24@0:8@16  imp=0x7ff8026fde6a
    - optimizeContentsForCPUAccess:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ff8026fdec2
    - optimizeContentsForGPUAccess:  : v24@0:8@16  imp=0x7ff8026fdda6
    - optimizeContentsForGPUAccess:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ff8026fddfe
    - optimizeIndirectCommandBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff8026fe02f
    - resetCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff8026fdf2e
    - resetTextureAccessCounters:region:mipLevel:slice:  : v88@0:8@16{?={?=QQQ}{?=QQQ}}24Q72Q80  imp=0x7ff8026fdd49
    - resolveCounters:inRange:destinationBuffer:destinationOffset:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ff8026fe09b
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ff8026fe130
    - synchronizeResource:  : v24@0:8@16  imp=0x7ff8026fd2d8
    - updateFence:  : v24@0:8@16  imp=0x7ff8026fd228
    - waitForFence:  : v24@0:8@16  imp=0x7ff8026fd280

## MTLToolsBuffer : MTLToolsResource

- address: 0x7ff843af26f0  ro: 0x7ff840381600
- instance size: 64  ivar start: 56  flags: 0x0
  ivar _remoteStorageBuffer : @"<MTLBuffer>" @ 56 (size 8)
  property remoteStorageBuffer : T@"<MTLBuffer>",&,V_remoteStorageBuffer
  property iosurface : T^{__IOSurface=},R
  property resourceIndex : TQ,?,R,N
  property parentGPUAddress : TQ,?,N
  property parentGPUSize : TQ,?,N
  property responsibleProcess : Ti
  property allocationID : TQ,R
  property protectionOptions : TQ,R
  property unfilteredResourceOptions : TQ,R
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
  property length : TQ,R
  property gpuAddress : TQ,R
  instance methods (23):
    - dealloc  : v16@0:8  imp=0x7ff80270a7e5
    - length  : Q16@0:8  imp=0x7ff80270a947
    - didModifyRange:  : v32@0:8{_NSRange=QQ}16  imp=0x7ff80270aa80
    - _aneIOSurface  : ^{__IOSurface=}16@0:8  imp=0x7ff80270ab53
    - addDebugMarker:range:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff80270ab7e
    - contents  : ^v16@0:8  imp=0x7ff80270aa55
    - detachBacking  : c16@0:8  imp=0x7ff80270ae0f
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80270a827
    - gpuAddress  : Q16@0:8  imp=0x7ff80270a972
    - iosurface  : ^{__IOSurface=}16@0:8  imp=0x7ff80270ad28
    - newLinearTextureWithDescriptor:offset:bytesPerRow:bytesPerImage:  : @48@0:8@16Q24Q32Q40  imp=0x7ff80270aac0
    - newRemoteBufferViewForDevice:  : @24@0:8@16  imp=0x7ff80270ad53
    - newTextureWithDescriptor:offset:bytesPerRow:  : @40@0:8@16Q24Q32  imp=0x7ff80270abee
    - newTiledTextureWithDescriptor:offset:bytesPerRow:  : @40@0:8@16Q24Q32  imp=0x7ff80270ac8b
    - parentGPUAddress  : Q16@0:8  imp=0x7ff80270a99d
    - parentGPUSize  : Q16@0:8  imp=0x7ff80270a9f9
    - remoteStorageBuffer  : @16@0:8  imp=0x7ff80270aebd
    - removeAllDebugMarkers  : v16@0:8  imp=0x7ff80270abc3
    - replaceBackingWithBytesNoCopy:length:deallocator:  : c40@0:8^v16Q24@?32  imp=0x7ff80270ae78
    - replaceBackingWithRanges:readOnly:  : c28@0:8@16c24  imp=0x7ff80270ae3a
    - setParentGPUAddress:  : v24@0:8Q16  imp=0x7ff80270a9c8
    - setParentGPUSize:  : v24@0:8Q16  imp=0x7ff80270aa24
    - setRemoteStorageBuffer:  : v24@0:8@16  imp=0x7ff80270aed3

## MTLToolsCommandBuffer : MTLToolsObject

- address: 0x7ff843af2718  ro: 0x7ff840382198
- instance size: 144  ivar start: 36  flags: 0x4
  ivar _flags : {?="hasCommit"b1"addedCompletedHandler"b1"addedScheduledHandler"b1"padding"b29} @ 36 (size 4)
  ivar _retainedObjectsLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 40 (size 4)
  ivar _useRetainedObjectsLock : c @ 44 (size 1)
  ivar _handlerLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 48 (size 4)
  ivar _scheduledHandlers : {vector<void (^)(id<MTLCommandBuffer>), std::allocator<void (^)(id<MTLCommandBuffer>)>>="__begin_"^@?"__end_"^@?"__end_cap_"{__compressed_pair<void (^*)(id<MTLCommandBuffer>), std::allocator<void (^)(id<MTLCommandBuffer>)>>="__value_"^@?}} @ 56 (size 24)
  ivar _completedHandlers : {vector<void (^)(id<MTLCommandBuffer>), std::allocator<void (^)(id<MTLCommandBuffer>)>>="__begin_"^@?"__end_"^@?"__end_cap_"{__compressed_pair<void (^*)(id<MTLCommandBuffer>), std::allocator<void (^)(id<MTLCommandBuffer>)>>="__value_"^@?}} @ 80 (size 24)
  ivar _didInvokeHandlers : c @ 104 (size 1)
  ivar _perfSampleHandlerBlock : @? @ 112 (size 8)
  ivar _StatEnabled : c @ 120 (size 1)
  ivar _deadlineProfile : @"MTLToolsDeadlineProfile" @ 128 (size 8)
  ivar _retainedObjects : @"NSMutableSet" @ 136 (size 8)
  property useRetainedObjectsLock : Tc,V_useRetainedObjectsLock
  property retainedObjects : T@"NSMutableSet",R,N,V_retainedObjects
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
  instance methods (106):
    - dealloc  : v16@0:8  imp=0x7ff80270b000
    - respondsToSelector:  : c24@0:8:16  imp=0x7ff80270ced2
    - .cxx_destruct  : v16@0:8  imp=0x7ff80270dbe0
    - error  : @16@0:8  imp=0x7ff80270b8d7
    - .cxx_construct  : @16@0:8  imp=0x7ff80270dc2a
    - GPUStartTime  : d16@0:8  imp=0x7ff80270b657
    - addSynchronizationNotification:  : v24@0:8@?16  imp=0x7ff80270d1d1
    - enqueue  : v16@0:8  imp=0x7ff80270b734
    - kernelStartTime  : d16@0:8  imp=0x7ff80270bb0a
    - pushDebugGroup:  : v24@0:8@16  imp=0x7ff80270bb91
    - useInternalResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff80270dae3
    - GPUEndTime  : d16@0:8  imp=0x7ff80270b682
    - deadlineProfile  : @16@0:8  imp=0x7ff80270d71f
    - retainedObjects  : @16@0:8  imp=0x7ff80270dbae
    - unwrapMTLComputePassDescriptor:  : @24@0:8@16  imp=0x7ff80270c174
    - accelerationStructureCommandEncoder  : @16@0:8  imp=0x7ff80270ba06
    - accelerationStructureCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff80270d876
    - addCompletedHandler:  : v24@0:8@?16  imp=0x7ff80270c497
    - addPurgedHeap:  : v24@0:8@16  imp=0x7ff80270cf77
    - addPurgedResource:  : v24@0:8@16  imp=0x7ff80270cf2f
    - addRetainedObject:  : c24@0:8@16  imp=0x7ff80270b1cf
    - addScheduledHandler:  : v24@0:8@?16  imp=0x7ff80270c33f
    - blitCommandEncoder  : @16@0:8  imp=0x7ff80270b902
    - blitCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff80270caed
    - clearRetainedObjects  : v16@0:8  imp=0x7ff80270b26f
    - commandQueue  : @16@0:8  imp=0x7ff80270b618
    - commit  : v16@0:8  imp=0x7ff80270b4e0
    - commitAndHold  : v16@0:8  imp=0x7ff80270b51b
    - commitAndWaitUntilSubmitted  : c16@0:8  imp=0x7ff80270b556
    - commitAndWaitUntilSubmittedWithDeadline:  : c24@0:8Q16  imp=0x7ff80270d77a
    - commitWithDeadline:  : v24@0:8Q16  imp=0x7ff80270d730
    - computeCommandEncoder  : @16@0:8  imp=0x7ff80270b984
    - computeCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff80270c960
    - computeCommandEncoderWithDispatchType:  : @24@0:8Q16  imp=0x7ff80270c8da
    - debugBufferContentsWithLength:  : ^v24@0:8^Q16  imp=0x7ff80270bb60
    - debugCommandEncoder  : @16@0:8  imp=0x7ff80270b591
    - dropResourceGroups:count:  : v32@0:8r^@16Q24  imp=0x7ff80270d333
    - encodeCacheHintFinalize:resourceGroups:count:  : v40@0:8Q16r^@24Q32  imp=0x7ff80270d498
    - encodeCacheHintTag:resourceGroups:count:  : v40@0:8Q16r^@24Q32  imp=0x7ff80270d3e1
    - encodeConditionalAbortEvent:  : v24@0:8@16  imp=0x7ff80270ce13
    - encodeDashboardFinalizeForResourceGroup:dashboard:value:forIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff80270bc8f
    - encodeDashboardFinalizeForResourceGroup:dashboard:values:indices:count:  : v56@0:8@16Q24r^Q32r^Q40Q48  imp=0x7ff80270bcf9
    - encodeDashboardTagForResourceGroup:  : v24@0:8@16  imp=0x7ff80270bc47
    - encodeSignalEvent:value:  : v32@0:8@16Q24  imp=0x7ff80270cc6d
    - encodeSignalEvent:value:agentMask:  : v40@0:8@16Q24Q32  imp=0x7ff80270cda7
    - encodeSignalEventScheduled:value:  : v32@0:8@16Q24  imp=0x7ff80270ce6b
    - encodeWaitForEvent:value:  : v32@0:8@16Q24  imp=0x7ff80270ccd4
    - encodeWaitForEvent:value:timeout:  : v36@0:8@16Q24I32  imp=0x7ff80270cd3b
    - errorOptions  : Q16@0:8  imp=0x7ff80270d5ab
    - executeSynchronizationNotifications:  : v20@0:8i16  imp=0x7ff80270d202
    - executeSynchronizationNotifications:scope:resources:count:  : v44@0:8i16Q20r^@28Q36  imp=0x7ff80270d231
    - getListIndex  : Q16@0:8  imp=0x7ff80270d1a6
    - globalTraceObjectID  : Q16@0:8  imp=0x7ff80270b6ad
    - initWithBaseObject:parent:  : @32@0:8@16@24  imp=0x7ff80270aee4
    - initWithCommandBuffer:parent:descriptor:  : @40@0:8@16@24@32  imp=0x7ff80270aef9
    - invokeCompletedHandlers  : v16@0:8  imp=0x7ff80270b135
    - invokeScheduledHandlers  : v16@0:8  imp=0x7ff80270b09b
    - isProfilingEnabled  : c16@0:8  imp=0x7ff80270d0f6
    - kernelEndTime  : d16@0:8  imp=0x7ff80270bb35
    - label  : @16@0:8  imp=0x7ff80270b6d8
    - logs  : @16@0:8  imp=0x7ff80270b5bc
    - parallelRenderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff80270c6a3
    - popDebugGroup  : v16@0:8  imp=0x7ff80270bbc2
    - postCompletionHandlers  : v16@0:8  imp=0x7ff80270b2fd
    - postScheduledHandlers  : v16@0:8  imp=0x7ff80270b3d3
    - preCommit  : v16@0:8  imp=0x7ff80270b3ea
    - preCompletionHandlers  : v16@0:8  imp=0x7ff80270b30f
    - preScheduledHandlers  : v16@0:8  imp=0x7ff80270b3d9
    - presentDrawable:  : v24@0:8@16  imp=0x7ff80270b75f
    - presentDrawable:afterMinimumDuration:  : v32@0:8@16d24  imp=0x7ff80270b7d3
    - presentDrawable:atTime:  : v32@0:8@16d24  imp=0x7ff80270b790
    - presentDrawable:options:  : v32@0:8@16@24  imp=0x7ff80270b816
    - profilingResults  : @16@0:8  imp=0x7ff80270d150
    - protectionOptions  : Q16@0:8  imp=0x7ff80270d580
    - renderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff80270c5ef
    - resourceStateCommandEncoder  : @16@0:8  imp=0x7ff80270ba88
    - resourceStateCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff80270cbaa
    - retainObjectsFromRenderPassDescriptor:  : v24@0:8@16  imp=0x7ff80270d5d6
    - retainedReferences  : c16@0:8  imp=0x7ff80270b62c
    - sampledComputeCommandEncoderWithDescriptor:programInfoBuffer:capacity:  : @40@0:8@16^(?={?=b8b24IQQ}{?=b8b24IQQ})24Q32  imp=0x7ff80270ca1a
    - sampledComputeCommandEncoderWithDispatchType:programInfoBuffer:capacity:  : @40@0:8Q16^(?={?=b8b24IQQ}{?=b8b24IQQ})24Q32  imp=0x7ff80270cfbf
    - sampledComputeCommandEncoderWithProgramInfoBuffer:capacity:  : @32@0:8^(?={?=b8b24IQQ}{?=b8b24IQQ})16Q24  imp=0x7ff80270c82a
    - sampledRenderCommandEncoderWithDescriptor:programInfoBuffer:capacity:  : @40@0:8@16^(?={?=b8b24IQQ}{?=b8b24IQQ})24Q32  imp=0x7ff80270c757
    - setLabel:  : v24@0:8@16  imp=0x7ff80270b703
    - setLogs:  : v24@0:8@16  imp=0x7ff80270b5e7
    - setProfilingEnabled:  : v20@0:8c16  imp=0x7ff80270d121
    - setProtectionOptions:  : v24@0:8Q16  imp=0x7ff80270d54f
    - setResourceGroups:count:  : v32@0:8r^@16Q24  imp=0x7ff80270d285
    - setResponsibleTaskIDs:count:  : v28@0:8r^I16I24  imp=0x7ff80270d92a
    - setSharedIndirectionTable:  : v20@0:8c16  imp=0x7ff80270bc18
    - setUseRetainedObjectsLock:  : v20@0:8c16  imp=0x7ff80270dbd0
    - sharedIndirectionTable  : c16@0:8  imp=0x7ff80270bbed
    - status  : Q16@0:8  imp=0x7ff80270b8ac
    - unwrapMTLAccelerationStructurePassDescriptor:  : @24@0:8@16  imp=0x7ff80270d7ab
    - unwrapMTLBlitPassDescriptor:  : @24@0:8@16  imp=0x7ff80270c18d
    - unwrapMTLRenderPassDescriptor:  : @24@0:8@16  imp=0x7ff80270bd63
    - unwrapMTLResourceStatePassDescriptor:  : @24@0:8@16  imp=0x7ff80270c266
    - useInternalResidencySet:  : v24@0:8@16  imp=0x7ff80270da8b
    - useResidencySet:  : v24@0:8@16  imp=0x7ff80270d968
    - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff80270d9c0
    - useRetainedObjectsLock  : c16@0:8  imp=0x7ff80270dbbf
    - userDictionary  : @16@0:8  imp=0x7ff80270d17b
    - videoCommandEncoder  : @16@0:8  imp=0x7ff80270d074
    - waitUntilCompleted  : v16@0:8  imp=0x7ff80270b881
    - waitUntilScheduled  : v16@0:8  imp=0x7ff80270b856
    - willEncodeSignalEvent:value:writeableResources:  : v40@0:8@16Q24@32  imp=0x7ff80270cc67
  class methods (1):
    - unwrapMTLComputePassDescriptorInternal:  : @24@0:8@16  imp=0x7ff80270c09a

## MTLToolsCommandEncoder : MTLToolsObject

- address: 0x7ff843af2740  ro: 0x7ff8403826e0
- instance size: 48  ivar start: 40  flags: 0x0
  ivar _commandBuffer : @"<MTLToolsRetainingContainer>" @ 40 (size 8)
  property commandBuffer : T@"<MTLToolsRetainingContainer>",R,N,V_commandBuffer
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (12):
    - pushDebugGroup:  : v24@0:8@16  imp=0x7ff80270def1
    - addRetainedObject:  : v24@0:8@16  imp=0x7ff80270ddc6
    - commandBuffer  : @16@0:8  imp=0x7ff80270df4d
    - endEncoding  : v16@0:8  imp=0x7ff80270de95
    - globalTraceObjectID  : Q16@0:8  imp=0x7ff80270de3f
    - initWithBaseObject:parallelRenderCommandEncoder:  : @32@0:8@16@24  imp=0x7ff80270dd65
    - initWithBaseObject:parent:  : @32@0:8@16@24  imp=0x7ff80270dd1e
    - insertDebugSignpost:  : v24@0:8@16  imp=0x7ff80270dec0
    - label  : @16@0:8  imp=0x7ff80270dde3
    - numThisCommand  : Q16@0:8  imp=0x7ff80270de6a
    - popDebugGroup  : v16@0:8  imp=0x7ff80270df22
    - setLabel:  : v24@0:8@16  imp=0x7ff80270de0e

## MTLToolsCommandQueue : MTLToolsObject

- address: 0x7ff843af2768  ro: 0x7ff840383270
- instance size: 88  ivar start: 40  flags: 0x0
  ivar _perfSampleMailbox : @"MTLToolsPerfCounterMailbox" @ 40 (size 8)
  ivar _perfHandlerLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 48 (size 4)
  ivar _perfSampleHandlerBlock : @? @ 56 (size 8)
  ivar _residencySetsLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 64 (size 4)
  ivar _residencySets : @"NSCountedSet" @ 72 (size 8)
  ivar _internalResidencySets : @"NSCountedSet" @ 80 (size 8)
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
  instance methods (63):
    - dealloc  : v16@0:8  imp=0x7ff80270ede5
    - finish  : v16@0:8  imp=0x7ff80270f281
    - addInternalResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff80270fd88
    - completionQueue  : @16@0:8  imp=0x7ff80270f6b6
    - disableCrossQueueHazardTracking  : c16@0:8  imp=0x7ff80270f6e1
    - setCounterInfo:  : v24@0:8@16  imp=0x7ff80270f957
    - setStatOptions:  : v24@0:8Q16  imp=0x7ff80270f7e7
    - setGPUPriority:  : c24@0:8Q16  imp=0x7ff80270f0f3
    - setStatEnabled:  : v20@0:8c16  imp=0x7ff80270f78d
    - addInternalResidencySet:  : v24@0:8@16  imp=0x7ff80270fcf2
    - addPerfSampleHandler:  : v24@0:8@?16  imp=0x7ff80270f478
    - addResidencySet:  : v24@0:8@16  imp=0x7ff80270f9b3
    - addResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff80270fa49
    - availableCounters  : @16@0:8  imp=0x7ff80270f70c
    - backgroundTrackingPID  : i16@0:8  imp=0x7ff80270f227
    - commandBuffer  : @16@0:8  imp=0x7ff80270eeb7
    - commandBufferWithDescriptor:  : @24@0:8@16  imp=0x7ff80270efbb
    - commandBufferWithUnretainedReferences  : @16@0:8  imp=0x7ff80270ef39
    - commitQueue  : @16@0:8  imp=0x7ff80270f660
    - commitSynchronously  : c16@0:8  imp=0x7ff80270f68b
    - commitsWithQoS  : c16@0:8  imp=0x7ff80270f988
    - counterInfo  : @16@0:8  imp=0x7ff80270f92c
    - dispatchAvailableCompletionNotifications  : v16@0:8  imp=0x7ff80270f09d
    - executionEnabled  : c16@0:8  imp=0x7ff80270f306
    - getBackgroundGPUPriority  : Q16@0:8  imp=0x7ff80270f162
    - getGPUPriority  : Q16@0:8  imp=0x7ff80270f0c8
    - getRequestedCounters  : @16@0:8  imp=0x7ff80270f737
    - getStatLocations  : Q16@0:8  imp=0x7ff80270f818
    - getStatOptions  : Q16@0:8  imp=0x7ff80270f7bc
    - initWithBaseObject:parent:  : @32@0:8@16@24  imp=0x7ff80270ed65
    - insertDebugCaptureBoundary  : v16@0:8  imp=0x7ff80270f072
    - internalResidencySetsArray  : @16@0:8  imp=0x7ff802710014
    - isOpenGLQueue  : c16@0:8  imp=0x7ff80270f41c
    - isProfilingEnabled  : c16@0:8  imp=0x7ff80270f360
    - isStatEnabled  : c16@0:8  imp=0x7ff80270f762
    - label  : @16@0:8  imp=0x7ff80270ee5b
    - maxCommandBufferCount  : Q16@0:8  imp=0x7ff80270f1fc
    - numInternalSampleCounters  : Q16@0:8  imp=0x7ff80270f8d0
    - numRequestedCounters  : Q16@0:8  imp=0x7ff80270f874
    - qosLevel  : Q16@0:8  imp=0x7ff80270f635
    - removeInternalResidencySet:  : v24@0:8@16  imp=0x7ff80270fe83
    - removeInternalResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff80270ff19
    - removeResidencySet:  : v24@0:8@16  imp=0x7ff80270fb44
    - removeResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff80270fbda
    - requestCounters:  : i24@0:8@16  imp=0x7ff80270f447
    - requestCounters:withIndex:  : i32@0:8@16Q24  imp=0x7ff80270f5c4
    - residencySetsArray  : @16@0:8  imp=0x7ff80270fcd5
    - setBackgroundGPUPriority:  : c24@0:8Q16  imp=0x7ff80270f18d
    - setBackgroundGPUPriority:offset:  : c28@0:8Q16S24  imp=0x7ff80270f1be
    - setBackgroundTrackingPID:  : v20@0:8i16  imp=0x7ff80270f252
    - setCompletionQueue:  : v24@0:8@16  imp=0x7ff80270f3ba
    - setExecutionEnabled:  : v20@0:8c16  imp=0x7ff80270f331
    - setGPUPriority:offset:  : c28@0:8Q16S24  imp=0x7ff80270f124
    - setLabel:  : v24@0:8@16  imp=0x7ff80270ee86
    - setNumInternalSampleCounters:  : v24@0:8Q16  imp=0x7ff80270f8fb
    - setNumRequestedCounters:  : v24@0:8Q16  imp=0x7ff80270f89f
    - setProfilingEnabled:  : v20@0:8c16  imp=0x7ff80270f38b
    - setSkipRender:  : v20@0:8c16  imp=0x7ff80270f2d7
    - setStatLocations:  : v24@0:8Q16  imp=0x7ff80270f843
    - setSubmissionQueue:  : v24@0:8@16  imp=0x7ff80270f3eb
    - skipRender  : c16@0:8  imp=0x7ff80270f2ac
    - snapshotPerfSampleHandlerAndStatEnabled:forCommandBuffer:  : @?32@0:8*16@24  imp=0x7ff80270f556
    - subdivideCounterList:  : @24@0:8@16  imp=0x7ff80270f604

## MTLToolsComputeCommandEncoder : MTLToolsCommandEncoder

- address: 0x7ff843af2790  ro: 0x7ff840385300
- instance size: 48  ivar start: 48  flags: 0x0
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  property dispatchType : TQ,R
  instance methods (64):
    - encodeStartElse  : v16@0:8  imp=0x7ff802713052
    - signalProgress:  : v20@0:8I16  imp=0x7ff802713102
    - setThreadgroupDistributionMode:  : v24@0:8q16  imp=0x7ff80271318f
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ff8027127ed
    - dispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ff80271237a
    - dispatchThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerThreadgroup:  : v56@0:8@16Q24{?=QQQ}32  imp=0x7ff802712489
    - dispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ff8027124f0
    - dispatchThreadsWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ff80271251b
    - dispatchType  : Q16@0:8  imp=0x7ff80271299b
    - enableNullBufferBinds:  : v20@0:8c16  imp=0x7ff802712b1e
    - encodeEndDoWhile:offset:comparison:referenceValue:  : c44@0:8@16Q24Q32I40  imp=0x7ff802712eb9
    - encodeEndIf  : c16@0:8  imp=0x7ff80271307d
    - encodeEndWhile  : c16@0:8  imp=0x7ff802712fad
    - encodeStartDoWhile  : v16@0:8  imp=0x7ff802712e8e
    - encodeStartIf:offset:comparison:referenceValue:  : v44@0:8@16Q24Q32I40  imp=0x7ff802712fd8
    - encodeStartWhile:offset:comparison:referenceValue:  : v44@0:8@16Q24Q32I40  imp=0x7ff802712f33
    - endEncodingAndRetrieveProgramAddressTable  : @16@0:8  imp=0x7ff8027130a8
    - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff802712924
    - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff8027128b8
    - initWithBaseObject:parent:  : @32@0:8@16@24  imp=0x7ff802711a9a
    - initWithComputeCommandEncoder:parent:descriptor:  : @40@0:8@16@24@32  imp=0x7ff802711aaf
    - insertCompressedTextureReinterpretationFlush  : v16@0:8  imp=0x7ff802712e5d
    - insertUncompressedToCompressedFlush  : v16@0:8  imp=0x7ff802712e88
    - memoryBarrierWithResources:count:  : v32@0:8r^@16Q24  imp=0x7ff8027129f7
    - memoryBarrierWithScope:  : v24@0:8Q16  imp=0x7ff8027129c6
    - newKernelDebugInfo  : @16@0:8  imp=0x7ff802712582
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ff802712ab2
    - setAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff802712dc6
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802711c47
    - setBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff802711d8c
    - setBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802711c07
    - setBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ff802711ee6
    - setBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ff802711e06
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff802711cb3
    - setBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff802711bc2
    - setBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ff802711f2b
    - setComputePipelineState:  : v24@0:8@16  imp=0x7ff802711b6a
    - setImageBlockWidth:height:  : v32@0:8Q16Q24  imp=0x7ff802712437
    - setImageblockWidth:height:  : v32@0:8Q16Q24  imp=0x7ff802712449
    - setIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff802712cac
    - setIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802712d03
    - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027120af
    - setSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ff8027121df
    - setSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ff80271225a
    - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802712116
    - setStageInRegion:  : v64@0:8{?={?=QQQ}{?=QQQ}}16  imp=0x7ff8027123a5
    - setStageInRegionWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ff8027123d0
    - setSubstream:  : v20@0:8I16  imp=0x7ff8027130d3
    - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff802711f7f
    - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802711fe6
    - setThreadgroupDistributionModeWithClusterGroupIndex:  : v20@0:8I16  imp=0x7ff8027131c0
    - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80271233a
    - setThreadgroupPackingDisabled:  : v20@0:8c16  imp=0x7ff802713160
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff802712b92
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802712be9
    - updateFence:  : v24@0:8@16  imp=0x7ff8027125ad
    - useHeap:  : v24@0:8@16  imp=0x7ff802712795
    - useResidencySet:  : v24@0:8@16  imp=0x7ff8027131ef
    - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff802713247
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ff80271265d
    - useResourceGroup:usage:  : v32@0:8@16Q24  imp=0x7ff802712e1d
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ff8027126c4
    - waitForFence:  : v24@0:8@16  imp=0x7ff802712605
    - waitForProgress:  : v20@0:8I16  imp=0x7ff802713131

## MTLToolsComputePipelineState : MTLToolsObject

- address: 0x7ff843af27b8  ro: 0x7ff840386320
- instance size: 48  ivar start: 40  flags: 0x0
  ivar _function : @"<MTLFunction>" @ 40 (size 8)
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
  instance methods (23):
    - dealloc  : v16@0:8  imp=0x7ff802715e0e
    - uniqueIdentifier  : Q16@0:8  imp=0x7ff802716402
    - allocatedSize  : Q16@0:8  imp=0x7ff8027163d7
    - debugInstrumentationData  : @16@0:8  imp=0x7ff80271642d
    - device  : @16@0:8  imp=0x7ff802715e7b
    - functionHandleWithFunction:  : @24@0:8@16  imp=0x7ff802715efc
    - getComputeKernelTelemetryID  : I16@0:8  imp=0x7ff802716356
    - gpuAddress  : Q16@0:8  imp=0x7ff8027163ac
    - gpuHandle  : Q16@0:8  imp=0x7ff802716483
    - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff8027164ae
    - imageblockMemoryLengthForDimensions:  : Q40@0:8{?=QQQ}16  imp=0x7ff80271632b
    - label  : @16@0:8  imp=0x7ff802715e50
    - maxTotalThreadsPerThreadgroup  : Q16@0:8  imp=0x7ff8027162aa
    - newComputePipelineStateWithAdditionalBinaryFunctions:  : @24@0:8@16  imp=0x7ff802715f5c
    - newComputePipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ff802715f70
    - newIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff8027161db
    - newVisibleFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff802716162
    - pipelineBinaries  : @16@0:8  imp=0x7ff802716458
    - resourceIndex  : Q16@0:8  imp=0x7ff802716381
    - staticThreadgroupMemoryLength  : Q16@0:8  imp=0x7ff802716300
    - supportIndirectCommandBuffers  : c16@0:8  imp=0x7ff802716254
    - textureWriteRoundingMode  : q16@0:8  imp=0x7ff80271627f
    - threadExecutionWidth  : Q16@0:8  imp=0x7ff8027162d5

## MTLToolsCounterSampleBuffer : MTLToolsObject

- address: 0x7ff843af3460  ro: 0x7ff840380740
- instance size: 36  ivar start: 36  flags: 0x0
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",R
  property sampleCount : TQ,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (3):
    - label  : @16@0:8  imp=0x7ff802707e72
    - resolveCounterRange:  : @32@0:8{_NSRange=QQ}16  imp=0x7ff802707ec8
    - sampleCount  : Q16@0:8  imp=0x7ff802707e9d

## MTLToolsDeadlineProfile : MTLToolsObject

- address: 0x7ff843af53a0  ro: 0x7ff8403ad7a0
- instance size: 36  ivar start: 36  flags: 0x0
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C

## MTLToolsDepthStencilState : MTLToolsObject

- address: 0x7ff843af27e0  ro: 0x7ff840387ec8
- instance size: 36  ivar start: 36  flags: 0x0
  property readsDepth : Tc,R
  property writesDepth : Tc,R
  property readsStencil : Tc,R
  property writesStencil : Tc,R
  property label : T@"NSString",R
  property device : T@"<MTLDevice>",R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (8):
    - dealloc  : v16@0:8  imp=0x7ff802716f2a
    - device  : @16@0:8  imp=0x7ff802716fbd
    - initWithDepthStencilState:descriptor:device:  : @40@0:8@16@24@32  imp=0x7ff802716ef8
    - label  : @16@0:8  imp=0x7ff802716f92
    - readsDepth  : c16@0:8  imp=0x7ff802716fd1
    - readsStencil  : c16@0:8  imp=0x7ff802717027
    - writesDepth  : c16@0:8  imp=0x7ff802716ffc
    - writesStencil  : c16@0:8  imp=0x7ff802717052

## MTLToolsDevice : MTLToolsObject

- address: 0x7ff843af2808  ro: 0x7ff84038cbc8
- instance size: 112  ivar start: 40  flags: 0x304
  ivar _deviceWrapper : @"<MTLDeviceSPI>" @ 40 (size 8)
  ivar functionHandleObjectCache : @"MTLToolsObjectCache" @ 48 (size 8)
  ivar dynamicLibraryObjectCache : @"MTLToolsObjectCache" @ 56 (size 8)
  ivar sourceLibraryObjectCache : @"MTLToolsObjectCache" @ 64 (size 8)
  ivar functionObjectCache : @"MTLToolsObjectCache" @ 72 (size 8)
  ivar depthStencilObjectCache : @"MTLToolsObjectCache" @ 80 (size 8)
  ivar samplerObjectCache : @"MTLToolsObjectCache" @ 88 (size 8)
  ivar _integrated : c @ 96 (size 1)
  ivar _memorySize : Q @ 104 (size 8)
  property lowPower : Tc,R,GisLowPower
  property headless : Tc,R,GisHeadless
  property depth24Stencil8PixelFormatSupported : Tc,R,GisDepth24Stencil8PixelFormatSupported
  property integrated : Tc,R,GisIntegrated,V_integrated
  property memorySize : TQ,R,V_memorySize
  property recommendedMaxWorkingSetSize : TQ,R
  property removable : Tc,R,GisRemovable
  property registryID : TQ,R
  property hasUnifiedMemory : Tc,R
  property location : TQ,R
  property locationNumber : TQ,R
  property maxTransferRate : TQ,R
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
  property name : T@"NSString",R
  property architecture : T@"MTLArchitecture",R
  property maxThreadsPerThreadgroup : T{?=QQQ},R
  property readWriteTextureSupport : TQ,R
  property argumentBuffersSupport : TQ,R
  property rasterOrderGroupsSupported : Tc,R,GareRasterOrderGroupsSupported
  property barycentricCoordsSupported : Tc,R,GareBarycentricCoordsSupported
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
  property supportsRaytracing : Tc,R
  property shouldMaximizeConcurrentCompilation : Tc
  property maximumConcurrentCompilationTaskCount : TQ,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (587):
    - dealloc  : v16@0:8  imp=0x7ff80272102c
    - name  : @16@0:8  imp=0x7ff802721599
    - respondsToSelector:  : c24@0:8:16  imp=0x7ff802727a10
    - .cxx_destruct  : v16@0:8  imp=0x7ff80272be4c
    - vendorName  : @16@0:8  imp=0x7ff80272164b
    - GPUBVHBuilder  : @16@0:8  imp=0x7ff802721543
    - isBCTextureCompressionSupported  : c16@0:8  imp=0x7ff8027270af
    - maxBufferLength  : Q16@0:8  imp=0x7ff802726fd8
    - maxTileSamplers  : Q16@0:8  imp=0x7ff80272661a
    - minConstantBufferAlignmentBytes  : Q16@0:8  imp=0x7ff802726a22
    - newCommandQueue  : @16@0:8  imp=0x7ff8027227bc
    - newDynamicLibraryFromURL:error:  : @32@0:8@16^@24  imp=0x7ff802728417
    - newIndirectCommandBufferWithDescriptor:maxCommandCount:options:  : @40@0:8@16Q24Q32  imp=0x7ff802722b5d
    - newRenderPipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff802724763
    - supportsBGR10A2  : c16@0:8  imp=0x7ff80272939a
    - supportsFamily:  : c24@0:8q16  imp=0x7ff802725e88
    - supportsInvariantVertexPosition  : c16@0:8  imp=0x7ff8027299a6
    - supportsMemorylessRenderTargets  : c16@0:8  imp=0x7ff802729950
    - supportsStreamingCodecSignaling  : c16@0:8  imp=0x7ff802729242
    - supportsViewportAndScissorArray  : c16@0:8  imp=0x7ff80272a568
    - acceleratorPort  : I16@0:8  imp=0x7ff8027264ed
    - defaultTextureWriteRoundingMode  : q16@0:8  imp=0x7ff802728e8f
    - getDynamicLibraryForBaseObject:  : @24@0:8@16  imp=0x7ff80272b405
    - maxInterpolants  : Q16@0:8  imp=0x7ff80272679d
    - maxTileTextures  : Q16@0:8  imp=0x7ff8027265ef
    - maxTransferRate  : Q16@0:8  imp=0x7ff80272268b
    - newBufferWithBytesNoCopy:length:options:gpuAddress:deallocator:  : @56@0:8^v16Q24Q32Q40@?48  imp=0x7ff802721eac
    - newComputePipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff8027249d3
    - newDynamicLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ff802728429
    - newLibraryWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff802725a31
    - newSharedTextureWithDescriptor:  : @24@0:8@16  imp=0x7ff802722299
    - supportsBufferWithAddressRanges  : c16@0:8  imp=0x7ff80272a6c0
    - supportsIndirectDrawAndDispatch  : c16@0:8  imp=0x7ff802729e2f
    - supportsLargeFramebufferConfigs  : c16@0:8  imp=0x7ff802729298
    - supportsTextureOutOfBoundsReads  : c16@0:8  imp=0x7ff80272a0df
    - supportsWritableArrayOfTextures  : c16@0:8  imp=0x7ff80272a797
    - tileSizeWithSparsePageSize:textureType:pixelFormat:sampleCount:  : {?=QQQ}48@0:8q16Q24Q32Q40  imp=0x7ff80272725d
    - _deviceWrapper  : @16@0:8  imp=0x7ff8027261a4
    - _registerInterestNotification  : c16@0:8  imp=0x7ff80272627b
    - _removeRequested  : v16@0:8  imp=0x7ff8027261e9
    - _setDeviceWrapper:  : v24@0:8@16  imp=0x7ff802726190
    - _wasRemoved  : v16@0:8  imp=0x7ff802726232
    - accelerationStructureSizesWithDescriptor:  : {?=QQQ}24@0:8@16  imp=0x7ff8027286f8
    - allowLibrariesFromOtherPlatforms  : v16@0:8  imp=0x7ff802727c78
    - architecture  : @16@0:8  imp=0x7ff8027215ef
    - areBarycentricCoordsSupported  : c16@0:8  imp=0x7ff802727186
    - areGPUAssertionsEnabled  : c16@0:8  imp=0x7ff802721d5f
    - areProgrammableSamplePositionsSupported  : c16@0:8  imp=0x7ff802726050
    - areRasterOrderGroupsSupported  : c16@0:8  imp=0x7ff802727059
    - areWritableHeapsEnabled  : c16@0:8  imp=0x7ff802721db9
    - argumentBuffersSupport  : Q16@0:8  imp=0x7ff80272702e
    - bufferRobustnessSupport  : Q16@0:8  imp=0x7ff80272260a
    - commandBufferErrorOptions  : Q16@0:8  imp=0x7ff802728229
    - commandQueueLimit  : Q16@0:8  imp=0x7ff8027225df
    - compilerPropagatesThreadPriority:  : v20@0:8B16  imp=0x7ff80272278d
    - convertSparsePixelRegions:toTileRegions:withTileSize:alignmentMode:numRegions:  : v72@0:8r^{?={?=QQQ}{?=QQQ}}16^{?={?=QQQ}{?=QQQ}}24{?=QQQ}32Q56Q64  imp=0x7ff802727f81
    - convertSparseTileRegions:toPixelRegions:withTileSize:numRegions:  : v64@0:8r^{?={?=QQQ}{?=QQQ}}16^{?={?=QQQ}{?=QQQ}}24{?=QQQ}32Q56  imp=0x7ff802727fd5
    - copyIOSurfaceSharedTextureProperties:  : @24@0:8@16  imp=0x7ff802722409
    - counterSets  : @16@0:8  imp=0x7ff80272801a
    - currentAllocatedSize  : Q16@0:8  imp=0x7ff802727ba9
    - currentCommandQueueCount  : Q16@0:8  imp=0x7ff8027225b4
    - currentPerformanceState  : q16@0:8  imp=0x7ff80272bb05
    - debugPipelineOptions:includePipelinePerfStats:  : Q28@0:8Q16c24  imp=0x7ff802723cf0
    - dedicatedMemorySize  : Q16@0:8  imp=0x7ff802722589
    - deserializeInstanceAccelerationStructure:fromBytes:primitiveAccelerationStructures:withDescriptor:  : v48@0:8@16r^v24@32@40  imp=0x7ff802728c91
    - deserializeInstanceAccelerationStructureFromBytes:primitiveAccelerationStructures:withDescriptor:  : @40@0:8^v16@24@32  imp=0x7ff802728a7f
    - deserializePrimitiveAccelerationStructure:fromBytes:withDescriptor:  : v40@0:8@16r^v24@32  imp=0x7ff802728c27
    - deserializePrimitiveAccelerationStructureFromBytes:withDescriptor:  : @32@0:8^v16@24  imp=0x7ff8027289ed
    - deviceCreationFlags  : Q16@0:8  imp=0x7ff8027282e1
    - deviceLinearReadOnlyTextureAlignmentBytes  : Q16@0:8  imp=0x7ff802726c7c
    - deviceLinearTextureAlignmentBytes  : Q16@0:8  imp=0x7ff802726c51
    - deviceOrFeatureProfileSupportsFeatureSet:  : c24@0:8Q16  imp=0x7ff802725e26
    - deviceSupportsFeatureSet:  : c24@0:8Q16  imp=0x7ff802725df5
    - doubleFPConfig  : Q16@0:8  imp=0x7ff80272646c
    - endCollectingPipelineDescriptors  : @16@0:8  imp=0x7ff802723140
    - familyName  : @16@0:8  imp=0x7ff802721676
    - featureProfile  : Q16@0:8  imp=0x7ff802726497
    - getCompilerConnectionManager:  : ^{MTLCompilerConnectionManager=}20@0:8i16  imp=0x7ff80272bc11
    - getDefaultSamplePositions:count:  : v32@0:8^{?=ff}16Q24  imp=0x7ff80272607b
    - getDepthStencilStateForBaseObject:descriptor:  : @32@0:8@16@24  imp=0x7ff80272b527
    - getFunctionForBaseObject:library:  : @32@0:8@16@24  imp=0x7ff80272b496
    - getMostCompatibleArchitecture:  : @24@0:8@16  imp=0x7ff80272161a
    - getSamplerStateForBaseObject:descriptor:  : @32@0:8@16@24  imp=0x7ff80272b5c3
    - getShaderCacheKeys  : ^v16@0:8  imp=0x7ff802722762
    - getSupportedCommandBufferErrorOptions  : Q16@0:8  imp=0x7ff802728285
    - getSurfaceMode:width:height:forId:  : i44@0:8^Q16^I24^I32I40  imp=0x7ff8027281c9
    - halfFPConfig  : Q16@0:8  imp=0x7ff802726416
    - hasUnifiedMemory  : c16@0:8  imp=0x7ff802722508
    - heapAccelerationStructureSizeAndAlignWithDescriptor:  : {?=QQ}24@0:8@16  imp=0x7ff80272b690
    - heapAccelerationStructureSizeAndAlignWithSize:  : {?=QQ}24@0:8Q16  imp=0x7ff80272b65f
    - heapBufferSizeAndAlignWithLength:options:  : {?=QQ}32@0:8Q16Q24  imp=0x7ff80272332d
    - heapTextureSizeAndAlignWithDescriptor:  : {?=QQ}24@0:8@16  imp=0x7ff8027232fc
    - indirectArgumentBufferCapabilities  : {IndirectArgumentBufferCapabilities=b1b1b1b29}16@0:8  imp=0x7ff802723450
    - initWithBaseObject:parent:  : @32@0:8@16@24  imp=0x7ff802720f2c
    - iosurfaceReadOnlyTextureAlignmentBytes  : Q16@0:8  imp=0x7ff802726c26
    - iosurfaceTextureAlignmentBytes  : Q16@0:8  imp=0x7ff802726bfb
    - isASTCPixelFormatsSupported  : c16@0:8  imp=0x7ff80272631f
    - isAnisoSampleFixSupported  : c16@0:8  imp=0x7ff802728ecc
    - isClampToHalfBorderSupported  : c16@0:8  imp=0x7ff80272715b
    - isCompatibleWithAccelerationStructure:  : c24@0:8{?=II}16  imp=0x7ff802728896
    - isCustomBorderColorSupported  : c16@0:8  imp=0x7ff802727130
    - isDepth24Stencil8PixelFormatSupported  : c16@0:8  imp=0x7ff8027226b6
    - isFixedLinePointFillDepthGradientSupported  : c16@0:8  imp=0x7ff802727207
    - isFloat32FilteringSupported  : c16@0:8  imp=0x7ff802727084
    - isFramebufferReadSupported  : c16@0:8  imp=0x7ff80272634a
    - isHeadless  : c16@0:8  imp=0x7ff8027224b2
    - isIntegrated  : c16@0:8  imp=0x7ff80272be2a
    - isLargeMRTSupported  : c16@0:8  imp=0x7ff8027271b1
    - isLowPower  : c16@0:8  imp=0x7ff802722487
    - isMagicMipmapSupported  : c16@0:8  imp=0x7ff802726375
    - isMsaa32bSupported  : c16@0:8  imp=0x7ff8027270da
    - isPlacementHeapSupported  : c16@0:8  imp=0x7ff802728134
    - isQuadDataSharingSupported  : c16@0:8  imp=0x7ff8027271dc
    - isRGB10A2GammaSupported  : c16@0:8  imp=0x7ff802727105
    - isRTZRoundingSupported  : c16@0:8  imp=0x7ff802728e33
    - isRemovable  : c16@0:8  imp=0x7ff8027224dd
    - isVendorSliceCompatibleWithDeploymentTarget:platform:sdkVersion:compilerPluginVersion:  : c32@0:8I16I20I24I28  imp=0x7ff80272bd58
    - latestSupportedGenericBVHVersion  : Q16@0:8  imp=0x7ff80272156e
    - libraryCacheStats  : {?=II}16@0:8  imp=0x7ff80272270c
    - limits  : r^{?=IIIIIIIIIIIIIIIIIIIIIIIIIIffIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIQ}16@0:8  imp=0x7ff8027264c2
    - linearTextureAlignmentBytes  : Q16@0:8  imp=0x7ff802726bd0
    - linearTextureArrayAlignmentBytes  : Q16@0:8  imp=0x7ff80272656e
    - linearTextureArrayAlignmentSlice  : Q16@0:8  imp=0x7ff802726599
    - loadDynamicLibrariesForComputeDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff802721722
    - loadDynamicLibrariesForComputeDescriptor:options:error:  : @40@0:8@16Q24^@32  imp=0x7ff802721739
    - loadDynamicLibrariesForFunction:insertLibraries:error:  : @40@0:8@16@24^@32  imp=0x7ff80272191f
    - loadDynamicLibrariesForFunction:insertLibraries:options:error:  : @48@0:8@16@24Q32^@40  imp=0x7ff802721937
    - location  : Q16@0:8  imp=0x7ff802722635
    - locationNumber  : Q16@0:8  imp=0x7ff802722660
    - lookupRecompiledBinaryArchive:  : @24@0:8@16  imp=0x7ff80272bb30
    - mapShaderSampleBufferWithBuffer:capacity:size:  : c40@0:8^{?=III}16Q24Q32  imp=0x7ff80272147d
    - maxAccelerationStructureLevels  : Q16@0:8  imp=0x7ff802726f82
    - maxAccelerationStructureTraversalDepth  : Q16@0:8  imp=0x7ff80272bc6f
    - maxArgumentBufferSamplerCount  : Q16@0:8  imp=0x7ff80272368c
    - maxColorAttachments  : Q16@0:8  imp=0x7ff80272669b
    - maxComputeAttributes  : Q16@0:8  imp=0x7ff802726f01
    - maxComputeBuffers  : Q16@0:8  imp=0x7ff802726874
    - maxComputeInlineDataSize  : Q16@0:8  imp=0x7ff8027268f5
    - maxComputeLocalMemorySizes  : Q16@0:8  imp=0x7ff802726920
    - maxComputeSamplers  : Q16@0:8  imp=0x7ff8027268ca
    - maxComputeTextures  : Q16@0:8  imp=0x7ff80272689f
    - maxComputeThreadgroupMemory  : Q16@0:8  imp=0x7ff802726976
    - maxComputeThreadgroupMemoryAlignmentBytes  : Q16@0:8  imp=0x7ff802726cd2
    - maxConcurrentExecutingCompilationTasks  : Q16@0:8  imp=0x7ff80272bb61
    - maxConstantBufferArguments  : Q16@0:8  imp=0x7ff802726fad
    - maxCustomSamplePositions  : Q16@0:8  imp=0x7ff802726e55
    - maxFenceInstances  : Q16@0:8  imp=0x7ff802726dff
    - maxFragmentBuffers  : Q16@0:8  imp=0x7ff8027267c8
    - maxFragmentInlineDataSize  : Q16@0:8  imp=0x7ff802726849
    - maxFragmentSamplers  : Q16@0:8  imp=0x7ff80272681e
    - maxFragmentTextures  : Q16@0:8  imp=0x7ff8027267f3
    - maxFramebufferStorageBits  : Q16@0:8  imp=0x7ff802726543
    - maxFunctionConstantIndices  : Q16@0:8  imp=0x7ff802726ca7
    - maxIOCommandsInFlight  : Q16@0:8  imp=0x7ff802726f2c
    - maxIndirectBuffers  : Q16@0:8  imp=0x7ff802726d53
    - maxIndirectSamplers  : Q16@0:8  imp=0x7ff802726da9
    - maxIndirectSamplersPerDevice  : Q16@0:8  imp=0x7ff802726dd4
    - maxIndirectTextures  : Q16@0:8  imp=0x7ff802726d7e
    - maxInterpolatedComponents  : Q16@0:8  imp=0x7ff802726cfd
    - maxLineWidth  : f16@0:8  imp=0x7ff8027269a1
    - maxPointSize  : f16@0:8  imp=0x7ff8027269cc
    - maxPredicatedNestingDepth  : Q16@0:8  imp=0x7ff802726f57
    - maxRasterizationRateLayerCount  : Q16@0:8  imp=0x7ff802726165
    - maxTessellationFactor  : Q16@0:8  imp=0x7ff802726d28
    - maxTextureBufferWidth  : Q16@0:8  imp=0x7ff802726ed6
    - maxTextureDepth3D  : Q16@0:8  imp=0x7ff802726b4f
    - maxTextureDimensionCube  : Q16@0:8  imp=0x7ff802726b7a
    - maxTextureHeight2D  : Q16@0:8  imp=0x7ff802726ace
    - maxTextureHeight3D  : Q16@0:8  imp=0x7ff802726b24
    - maxTextureLayers  : Q16@0:8  imp=0x7ff802726ba5
    - maxTextureWidth1D  : Q16@0:8  imp=0x7ff802726a78
    - maxTextureWidth2D  : Q16@0:8  imp=0x7ff802726aa3
    - maxTextureWidth3D  : Q16@0:8  imp=0x7ff802726af9
    - maxThreadgroupMemoryLength  : Q16@0:8  imp=0x7ff802723661
    - maxThreadsPerThreadgroup  : {?=QQQ}16@0:8  imp=0x7ff80272243a
    - maxTileBuffers  : Q16@0:8  imp=0x7ff8027265c4
    - maxTileInlineDataSize  : Q16@0:8  imp=0x7ff802726645
    - maxTotalComputeThreadsPerThreadgroup  : Q16@0:8  imp=0x7ff80272694b
    - maxVertexAmplificationCount  : Q16@0:8  imp=0x7ff802726eab
    - maxVertexAmplificationFactor  : Q16@0:8  imp=0x7ff802726e80
    - maxVertexAttributes  : Q16@0:8  imp=0x7ff8027266c6
    - maxVertexBuffers  : Q16@0:8  imp=0x7ff8027266f1
    - maxVertexInlineDataSize  : Q16@0:8  imp=0x7ff802726772
    - maxVertexSamplers  : Q16@0:8  imp=0x7ff802726747
    - maxVertexTextures  : Q16@0:8  imp=0x7ff80272671c
    - maxViewportCount  : Q16@0:8  imp=0x7ff802726e2a
    - maxVisibilityQueryOffset  : Q16@0:8  imp=0x7ff8027269f7
    - maximumComputeSubstreams  : I16@0:8  imp=0x7ff8027273af
    - maximumConcurrentCompilationTaskCount  : Q16@0:8  imp=0x7ff80272bbe6
    - memorySize  : Q16@0:8  imp=0x7ff80272be3b
    - metalAssertionsEnabled  : c16@0:8  imp=0x7ff8027274c5
    - minBufferNoCopyAlignmentBytes  : Q16@0:8  imp=0x7ff802726a4d
    - minLinearTextureAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ff802725f1b
    - minLinearTextureBaseAddressAlignmentForDescriptor:  : Q24@0:8@16  imp=0x7ff802725f7d
    - minLinearTexturePitchAlignmentForDescriptor:mustMatchExactly:  : Q32@0:8@16^Q24  imp=0x7ff802725fae
    - minTilePixels  : Q16@0:8  imp=0x7ff802726670
    - minimumLinearTextureAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ff802725f4c
    - minimumTextureBufferAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ff80272601f
    - motionEstimatorCapabilities  : @16@0:8  imp=0x7ff802727bd4
    - newAccelerationStructureWithBuffer:offset:  : @32@0:8@16Q24  imp=0x7ff8027288c7
    - newAccelerationStructureWithBuffer:offset:resourceIndex:  : @40@0:8@16Q24Q32  imp=0x7ff802728956
    - newAccelerationStructureWithDescriptor:  : @24@0:8@16  imp=0x7ff8027287b7
    - newAccelerationStructureWithSize:  : @24@0:8Q16  imp=0x7ff80272874a
    - newAccelerationStructureWithSize:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ff802728824
    - newAccelerationStructureWithSize:withDescriptor:  : @32@0:8Q16@24  imp=0x7ff802728ba9
    - newArgumentEncoderWithArguments:  : @24@0:8@16  imp=0x7ff80272356a
    - newArgumentEncoderWithArguments:structType:  : @32@0:8@16^@24  imp=0x7ff8027235e3
    - newArgumentEncoderWithBufferBinding:  : @24@0:8@16  imp=0x7ff80272b6d5
    - newArgumentEncoderWithLayout:  : @24@0:8@16  imp=0x7ff802723539
    - newBinaryArchiveWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80272830c
    - newBinaryLibraryWithOptions:url:error:  : @40@0:8Q16@24^@32  imp=0x7ff80272838a
    - newBufferWithBytes:length:options:  : @40@0:8r^v16Q24Q32  imp=0x7ff802722996
    - newBufferWithBytes:length:options:gpuAddress:  : @48@0:8r^v16Q24Q32Q40  imp=0x7ff802721e58
    - newBufferWithBytesNoCopy:length:options:deallocator:  : @48@0:8^v16Q24Q32@?40  imp=0x7ff802722a23
    - newBufferWithDescriptor:  : @24@0:8@16  imp=0x7ff802721f40
    - newBufferWithIOSurface:  : @24@0:8^{__IOSurface=}16  imp=0x7ff8027262a6
    - newBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ff802722918
    - newBufferWithLength:options:gpuAddress:  : @40@0:8Q16Q24Q32  imp=0x7ff802721e13
    - newCommandQueueWithDescriptor:  : @24@0:8@16  imp=0x7ff80272289f
    - newCommandQueueWithMaxCommandBufferCount:  : @24@0:8Q16  imp=0x7ff802722826
    - newComputePipelineDescriptorWithSerializedData:deserializationContext:  : @32@0:8@16@24  imp=0x7ff80272325a
    - newComputePipelineStateWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff802724a74
    - newComputePipelineStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff802724948
    - newComputePipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff802724b5f
    - newComputePipelineStateWithFunction:completionHandler:  : v32@0:8@16@?24  imp=0x7ff802724d8d
    - newComputePipelineStateWithFunction:error:  : @32@0:8@16^@24  imp=0x7ff802724c5f
    - newComputePipelineStateWithFunction:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff802724e83
    - newComputePipelineStateWithFunction:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff802724cee
    - newComputePipelineStateWithImageFilterFunctionsSPI:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ff8027255a7
    - newCounterSampleBufferWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff8027280b6
    - newDagStringWithGraphs:  : @24@0:8@16  imp=0x7ff802725a67
    - newDefaultLibrary  : @16@0:8  imp=0x7ff802722db2
    - newDefaultLibraryWithBundle:error:  : @32@0:8@16^@24  imp=0x7ff802722e1c
    - newDepthStencilStateWithDescriptor:  : @24@0:8@16  imp=0x7ff802722c7d
    - newDynamicLibrary:computeDescriptor:error:  : @40@0:8@16@24^@32  imp=0x7ff802728579
    - newDynamicLibrary:error:  : @32@0:8@16^@24  imp=0x7ff8027284fe
    - newDynamicLibraryWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80272866a
    - newDynamicLibraryWithURL:options:error:  : @40@0:8@16Q24^@32  imp=0x7ff80272848c
    - newEvent  : @16@0:8  imp=0x7ff8027275ac
    - newEventWithOptions:  : @24@0:8q16  imp=0x7ff802727616
    - newFence  : @16@0:8  imp=0x7ff8027233e6
    - newFunctionWithGLCoreIR:functionType:  : @32@0:8^v16Q24  imp=0x7ff8027210c2
    - newFunctionWithGLCoreIR:inputsDescription:functionType:  : @40@0:8^v16@24Q32  imp=0x7ff802721140
    - newFunctionWithGLESIR:functionType:  : @32@0:8^v16Q24  imp=0x7ff8027211cd
    - newFunctionWithGLESIR:inputsDescription:functionType:  : @40@0:8^v16@24Q32  imp=0x7ff80272128b
    - newFunctionWithGLIR:functionType:  : @32@0:8^v16Q24  imp=0x7ff802721318
    - newFunctionWithGLIR:inputsDescription:functionType:  : @40@0:8^v16@24Q32  imp=0x7ff802721396
    - newGLDrawable  : @16@0:8  imp=0x7ff80272815f
    - newHeapWithDescriptor:  : @24@0:8@16  imp=0x7ff80272336d
    - newIOCommandQueueWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80272b982
    - newIOFileHandleWithURL:compressionMethod:error:  : @40@0:8@16q24^@32  imp=0x7ff80272b94c
    - newIOFileHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ff80272b93a
    - newIOHandleWithURL:compressionMethod:error:  : @40@0:8@16q24^@32  imp=0x7ff80272b835
    - newIOHandleWithURL:compressionType:error:  : @40@0:8@16q24^@32  imp=0x7ff80272b7b4
    - newIOHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ff80272b742
    - newIndirectArgumentBufferLayoutWithStructType:  : @24@0:8@16  imp=0x7ff8027234d7
    - newIndirectArgumentEncoderWithLayout:  : @24@0:8@16  imp=0x7ff802723508
    - newIndirectCommandBufferWithDescriptor:maxCount:options:  : @40@0:8@16Q24Q32  imp=0x7ff802722ab6
    - newIndirectComputeCommandEncoderWithBuffer:  : @24@0:8@16  imp=0x7ff802722b2c
    - newIndirectRenderCommandEncoderWithBuffer:  : @24@0:8@16  imp=0x7ff802722afb
    - newIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff802728f70
    - newLateEvalEvent  : @16@0:8  imp=0x7ff802727835
    - newLibraryWithCIFilters:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ff802725abc
    - newLibraryWithCIFiltersForComputePipeline:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ff802725aaa
    - newLibraryWithDAG:functions:error:  : @40@0:8@16@24^@32  imp=0x7ff802725621
    - newLibraryWithData:error:  : @32@0:8@16^@24  imp=0x7ff802723097
    - newLibraryWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff802725a43
    - newLibraryWithDescriptorSPI:error:  : @32@0:8@16^@24  imp=0x7ff802725a55
    - newLibraryWithFile:error:  : @32@0:8@16^@24  imp=0x7ff802722e9a
    - newLibraryWithImageFilterFunctionsSPI:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ff802725a98
    - newLibraryWithSource:options:completionHandler:  : v40@0:8@16@24@?32  imp=0x7ff802725ca2
    - newLibraryWithSource:options:error:  : @40@0:8@16@24^@32  imp=0x7ff802722f96
    - newLibraryWithStitchedDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff8027258a4
    - newLibraryWithStitchedDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff802725810
    - newLibraryWithStitchedDescriptorSPI:error:  : @32@0:8@16^@24  imp=0x7ff80272599d
    - newLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ff802722f18
    - newLogStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80272124b
    - newMotionEstimationPipelineWithDescriptor:  : @24@0:8@16  imp=0x7ff802727bff
    - newPerformanceStateAssertion:error:  : @32@0:8q16^@24  imp=0x7ff80272ba87
    - newPipelineLibraryWithFilePath:error:  : @32@0:8@16^@24  imp=0x7ff80272316b
    - newPrecompiledComputePipelineStateWithDescriptor:options:pipelineCache:completionHandler:  : v48@0:8@16Q24@32@?40  imp=0x7ff802728223
    - newPrecompiledRenderPipelineStateWithDescriptor:options:pipelineCache:completionHandler:  : v48@0:8@16Q24@32@?40  imp=0x7ff80272821d
    - newProfileWithExecutionSize:  : @24@0:8Q16  imp=0x7ff802728fe9
    - newRasterizationRateMapWithDescriptor:  : @24@0:8@16  imp=0x7ff8027260ec
    - newRemoteBufferView:parentBuffer:  : @32@0:8@16@24  imp=0x7ff802727d24
    - newRemoteTextureView:parentTexture:  : @32@0:8@16@24  imp=0x7ff802727e0f
    - newRenderPipelineDescriptorWithSerializedData:deserializationContext:  : @32@0:8@16@24  imp=0x7ff80272321a
    - newRenderPipelineStateWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80272485d
    - newRenderPipelineStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff802724636
    - newRenderPipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff8027246c1
    - newRenderPipelineStateWithMeshDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff8027254bc
    - newRenderPipelineStateWithMeshDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff802725295
    - newRenderPipelineStateWithMeshDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff8027253c2
    - newRenderPipelineStateWithMeshDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff802725320
    - newRenderPipelineStateWithTileDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff8027250b0
    - newRenderPipelineStateWithTileDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff802724f83
    - newRenderPipelineStateWithTileDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff80272519b
    - newRenderPipelineStateWithTileDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff80272500e
    - newResidencySetWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80272bdac
    - newResourceGroupFromResources:count:  : @32@0:8r^@16Q24  imp=0x7ff8027273da
    - newSamplerStateWithDescriptor:  : @24@0:8@16  imp=0x7ff802722d54
    - newSharedEvent  : @16@0:8  imp=0x7ff80272768f
    - newSharedEventWithHandle:  : @24@0:8@16  imp=0x7ff8027277c9
    - newSharedEventWithMachPort:  : @20@0:8I16  imp=0x7ff80272775f
    - newSharedEventWithOptions:  : @24@0:8q16  imp=0x7ff8027276f3
    - newSharedTextureWithHandle:  : @24@0:8@16  imp=0x7ff802722312
    - newSharedTextureWithHandle:withResourceIndex:  : @32@0:8@16Q24  imp=0x7ff80272238b
    - newStructTypeWithSerializedData:  : @24@0:8@16  imp=0x7ff8027232cb
    - newTextureLayoutWithDescriptor:isHeapOrBufferBacked:  : @28@0:8@16c24  imp=0x7ff80272791d
    - newTextureWithBytesNoCopy:length:descriptor:deallocator:  : @48@0:8^v16Q24@32@?40  imp=0x7ff802722bea
    - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ff802722cdb
    - newTextureWithDescriptor:iosurface:plane:  : @40@0:8@16^{__IOSurface=}24Q32  imp=0x7ff80272751f
    - newTextureWithDescriptor:iosurface:plane:slice:  : @48@0:8@16^{__IOSurface=}24Q32Q40  imp=0x7ff80272bcc5
    - newTextureWithSurface:buffer:  : @32@0:8Q16Q24  imp=0x7ff80272789f
    - newTiledTextureWithBytesNoCopy:length:deallocator:descriptor:offset:bytesPerRow:  : @64@0:8^v16Q24@?32@40Q48Q56  imp=0x7ff802727b0b
    - newTiledTextureWithBytesNoCopy:length:descriptor:offset:bytesPerRow:  : @56@0:8^v16Q24@32Q40Q48  imp=0x7ff802727a6d
    - newUncachedIOFileHandleWithURL:compressionMethod:error:  : @40@0:8@16q24^@32  imp=0x7ff80272b970
    - newUncachedIOFileHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ff80272b95e
    - newUncachedIOHandleWithURL:compressionType:error:  : @40@0:8@16q24^@32  imp=0x7ff80272b8b9
    - newUncachedIOHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ff80272b847
    - newVisibleFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff802728ef7
    - notifyExternalReferencesNonZeroOnDealloc:  : v24@0:8@16  imp=0x7ff8027210bc
    - peerCount  : I16@0:8  imp=0x7ff802727cf9
    - peerGroupID  : Q16@0:8  imp=0x7ff802727ca3
    - peerIndex  : I16@0:8  imp=0x7ff802727cce
    - pipelineCacheStats  : {?=II}16@0:8  imp=0x7ff802722737
    - pluginData  : @16@0:8  imp=0x7ff80272347b
    - productName  : @16@0:8  imp=0x7ff8027216a1
    - readWriteTextureSupport  : Q16@0:8  imp=0x7ff802727003
    - recommendedMaxWorkingSetSize  : Q16@0:8  imp=0x7ff802722533
    - registryID  : Q16@0:8  imp=0x7ff8027215c4
    - requiredLinearTextureBytesPerRowForDescriptor:  : Q24@0:8@16  imp=0x7ff802725fee
    - requiresBFloat16Emulation  : c16@0:8  imp=0x7ff80272bc9a
    - requiresMeshShaderEmulation  : c16@0:8  imp=0x7ff802728da8
    - requiresRaytracingEmulation  : c16@0:8  imp=0x7ff802721518
    - reserveGPUAddressRange:  : c32@0:8{_NSRange=QQ}16  imp=0x7ff802721f00
    - reserveResourceIndicesForResourceType:indices:indexCount:  : v40@0:8Q16^Q24Q32  imp=0x7ff8027263d1
    - resourcePatchingTypeForResourceType:  : Q24@0:8Q16  imp=0x7ff8027263a0
    - sampleTimestamps:gpuTimestamp:  : v32@0:8^Q16^Q24  imp=0x7ff802728045
    - samplerReductionModeSupport  : Q16@0:8  imp=0x7ff802727efa
    - serializeRenderPipelineDescriptor:  : @24@0:8@16  imp=0x7ff8027231e9
    - serializeStructType:  : @24@0:8@16  imp=0x7ff80272329a
    - setCommandBufferErrorOptions:  : v24@0:8Q16  imp=0x7ff802728254
    - setCompilerProcessesCount:  : c20@0:8i16  imp=0x7ff80272bc40
    - setGPUAssertionsEnabled:  : v20@0:8c16  imp=0x7ff802721d8a
    - setMetalAssertionsEnabled:  : v20@0:8c16  imp=0x7ff8027274f0
    - setPluginData:  : v24@0:8@16  imp=0x7ff8027234a6
    - setShaderDebugInfoCaching:  : v20@0:8c16  imp=0x7ff80272144e
    - setShouldMaximizeConcurrentCompilation:  : v20@0:8c16  imp=0x7ff80272bbb7
    - setWritableHeapsEnabled:  : v20@0:8c16  imp=0x7ff802721de4
    - setupMPSFunctionTable:  : v24@0:8^{MPSFunctionTable=}16  imp=0x7ff80272799b
    - shaderDebugInfoCaching  : c16@0:8  imp=0x7ff802721423
    - sharedMemorySize  : Q16@0:8  imp=0x7ff80272255e
    - shouldMaximizeConcurrentCompilation  : c16@0:8  imp=0x7ff80272bb8c
    - singleFPConfig  : Q16@0:8  imp=0x7ff802726441
    - sparseTexturesSupport  : Q16@0:8  imp=0x7ff802727232
    - sparseTileSizeInBytes  : Q16@0:8  imp=0x7ff802727f25
    - sparseTileSizeInBytesForSparsePageSize:  : Q24@0:8q16  imp=0x7ff802727f50
    - sparseTileSizeWithTextureType:pixelFormat:sampleCount:  : {?=QQQ}40@0:8Q16Q24Q32  imp=0x7ff8027272d3
    - sparseTileSizeWithTextureType:pixelFormat:sampleCount:sparsePageSize:  : {?=QQQ}48@0:8Q16Q24Q32q40  imp=0x7ff802727339
    - startCollectingPipelineDescriptors  : v16@0:8  imp=0x7ff802723115
    - supportPriorityBand  : c16@0:8  imp=0x7ff802726518
    - supports2DLinearTexArraySPI  : c16@0:8  imp=0x7ff80272a512
    - supports32BitFloatFiltering  : c16@0:8  imp=0x7ff802729548
    - supports32BitMSAA  : c16@0:8  imp=0x7ff80272951d
    - supports32bpcMSAATextures  : c16@0:8  imp=0x7ff8027294f2
    - supports3DASTCTextures  : c16@0:8  imp=0x7ff802729d58
    - supports3DBCTextures  : c16@0:8  imp=0x7ff802729344
    - supportsASTCHDRTextureCompression  : c16@0:8  imp=0x7ff80272a899
    - supportsASTCTextureCompression  : c16@0:8  imp=0x7ff802729c00
    - supportsAlphaYUVFormats  : c16@0:8  imp=0x7ff80272a135
    - supportsAnisoSampleFix  : c16@0:8  imp=0x7ff80272adf9
    - supportsArgumentBuffers  : c16@0:8  imp=0x7ff802729d02
    - supportsArgumentBuffersTier2  : c16@0:8  imp=0x7ff8027291ec
    - supportsArrayOfSamplers  : c16@0:8  imp=0x7ff802729edb
    - supportsArrayOfTextures  : c16@0:8  imp=0x7ff802729eb0
    - supportsAtomicFloat  : c16@0:8  imp=0x7ff80272b0d4
    - supportsAtomicUlongVoidMinMax  : c16@0:8  imp=0x7ff80272b07e
    - supportsBCTextureCompression  : c16@0:8  imp=0x7ff802729319
    - supportsBaseVertexInstanceDrawing  : c16@0:8  imp=0x7ff802729e04
    - supportsBfloat16Buffers  : c16@0:8  imp=0x7ff80272b1ab
    - supportsBfloat16Format  : c16@0:8  imp=0x7ff80272b028
    - supportsBinaryArchives  : c16@0:8  imp=0x7ff802729b29
    - supportsBinaryLibraries  : c16@0:8  imp=0x7ff802729b54
    - supportsBlackOrWhiteSamplerBorderColors  : c16@0:8  imp=0x7ff80272ac76
    - supportsBufferBoundsChecking  : c16@0:8  imp=0x7ff80272aea5
    - supportsBufferPrefetchStatistics  : c16@0:8  imp=0x7ff80272974c
    - supportsBufferWithIOSurface  : c16@0:8  imp=0x7ff8027298cf
    - supportsBufferlessClientStorageTexture  : c16@0:8  imp=0x7ff802729140
    - supportsCMPIndirectCommandBuffers  : c16@0:8  imp=0x7ff80272a033
    - supportsColorSpaceConversionMatrixSelection  : c16@0:8  imp=0x7ff80272b201
    - supportsCombinedMSAAStoreAndResolveAction  : c16@0:8  imp=0x7ff802729f06
    - supportsCommandBufferJump  : c16@0:8  imp=0x7ff80272b1d6
    - supportsCompressedTextureViewSPI  : c16@0:8  imp=0x7ff802729a7d
    - supportsComputeCompressedTextureWrite  : c16@0:8  imp=0x7ff80272af26
    - supportsComputeMemoryBarrier  : c16@0:8  imp=0x7ff80272916b
    - supportsConcurrentComputeDispatch  : c16@0:8  imp=0x7ff80272a3ba
    - supportsConditionalLoadStore  : c16@0:8  imp=0x7ff80272b257
    - supportsCounterSampling:  : c24@0:8Q16  imp=0x7ff802728085
    - supportsCountingOcclusionQuery  : c16@0:8  imp=0x7ff802729dd9
    - supportsCustomBorderColor  : c16@0:8  imp=0x7ff8027292c3
    - supportsDeadlineProfile  : c16@0:8  imp=0x7ff802729b7f
    - supportsDepthClipMode  : c16@0:8  imp=0x7ff802729cac
    - supportsDepthClipModeClampExtended  : c16@0:8  imp=0x7ff80272acf7
    - supportsDeviceCoherency  : c16@0:8  imp=0x7ff80272b3da
    - supportsDevicePartitioning  : c16@0:8  imp=0x7ff80272aefb
    - supportsDynamicAttributeStride  : c16@0:8  imp=0x7ff80272a466
    - supportsDynamicControlPointCount  : c16@0:8  imp=0x7ff802729ad3
    - supportsDynamicLibraries  : c16@0:8  imp=0x7ff80272a970
    - supportsExplicitVisibilityGroups  : c16@0:8  imp=0x7ff80272b303
    - supportsExtendedSamplerLODBiasRange  : c16@0:8  imp=0x7ff80272b3af
    - supportsExtendedVertexFormats  : c16@0:8  imp=0x7ff80272a66a
    - supportsExtendedXR10Formats  : c16@0:8  imp=0x7ff802729d83
    - supportsExtendedYUVFormats  : c16@0:8  imp=0x7ff802729c2b
    - supportsFP32TessFactors  : c16@0:8  imp=0x7ff80272a614
    - supportsFastMathInfNaNPropagation  : c16@0:8  imp=0x7ff80272997b
    - supportsFeatureSet:  : c24@0:8Q16  imp=0x7ff802725e57
    - supportsFillTexture  : c16@0:8  imp=0x7ff802729baa
    - supportsFixedLinePointFillDepthGradient  : c16@0:8  imp=0x7ff8027296a0
    - supportsFloat16BCubicFiltering  : c16@0:8  imp=0x7ff80272ad78
    - supportsFloat16InfNanFiltering  : c16@0:8  imp=0x7ff80272ada3
    - supportsForceSeamsOnCubemaps  : c16@0:8  imp=0x7ff80272ad4d
    - supportsForkJoin  : c16@0:8  imp=0x7ff80272aed0
    - supportsFragmentBufferWrites  : c16@0:8  imp=0x7ff802729dae
    - supportsFragmentOnlyEncoders  : c16@0:8  imp=0x7ff8027298a4
    - supportsFunctionPointers  : c16@0:8  imp=0x7ff80272a945
    - supportsFunctionPointersFromMesh  : c16@0:8  imp=0x7ff80272b12a
    - supportsFunctionPointersFromRender  : c16@0:8  imp=0x7ff80272a9f1
    - supportsGFXIndirectCommandBuffers  : c16@0:8  imp=0x7ff80272a008
    - supportsGPUStatistics  : c16@0:8  imp=0x7ff802729a52
    - supportsGlobalVariableBindingInDylibs  : c16@0:8  imp=0x7ff8027294c7
    - supportsGlobalVariableBindings  : c16@0:8  imp=0x7ff80272949c
    - supportsGlobalVariableRelocation  : c16@0:8  imp=0x7ff8027293f0
    - supportsGlobalVariableRelocationCompute  : c16@0:8  imp=0x7ff802729446
    - supportsGlobalVariableRelocationRender  : c16@0:8  imp=0x7ff80272941b
    - supportsHeapAccelerationStructureAllocation  : c16@0:8  imp=0x7ff80272aac8
    - supportsHeapWithAddressRanges  : c16@0:8  imp=0x7ff80272a6eb
    - supportsIABHashForTools  : c16@0:8  imp=0x7ff802729afe
    - supportsImageBlockSampleCoverageControl  : c16@0:8  imp=0x7ff80272a237
    - supportsImageBlocks  : c16@0:8  imp=0x7ff80272a1e1
    - supportsIndirectStageInRegion  : c16@0:8  imp=0x7ff80272a05e
    - supportsIndirectTessellation  : c16@0:8  imp=0x7ff80272a593
    - supportsIndirectTextures  : c16@0:8  imp=0x7ff80272a089
    - supportsIndirectWritableTextures  : c16@0:8  imp=0x7ff80272a91a
    - supportsInt64  : c16@0:8  imp=0x7ff802729675
    - supportsInterchangeTiled  : c16@0:8  imp=0x7ff80272af7c
    - supportsLateEvalEvent  : c16@0:8  imp=0x7ff8027296cb
    - supportsLayeredRendering  : c16@0:8  imp=0x7ff80272a53d
    - supportsLimitedYUVFormats  : c16@0:8  imp=0x7ff802729777
    - supportsLinearTexture2DArray  : c16@0:8  imp=0x7ff80272a491
    - supportsLinearTextureFromSharedBuffer  : c16@0:8  imp=0x7ff80272984e
    - supportsLossyCompression  : c16@0:8  imp=0x7ff80272b0a9
    - supportsMSAADepthResolve  : c16@0:8  imp=0x7ff802729f87
    - supportsMSAADepthResolveFilter  : c16@0:8  imp=0x7ff802729fdd
    - supportsMSAAStencilResolve  : c16@0:8  imp=0x7ff802729fb2
    - supportsMSAAStencilResolveFilter  : c16@0:8  imp=0x7ff80272a5be
    - supportsMemoryOrderAtomics  : c16@0:8  imp=0x7ff80272a160
    - supportsMeshRenderDynamicLibraries  : c16@0:8  imp=0x7ff80272b180
    - supportsMeshShaders  : c16@0:8  imp=0x7ff80272b0ff
    - supportsMeshShadersInICB  : c16@0:8  imp=0x7ff80272b155
    - supportsMipLevelsSmallerThanBlockSize  : c16@0:8  imp=0x7ff80272a2b8
    - supportsMirrorClampToEdgeSamplerMode  : c16@0:8  imp=0x7ff80272aca1
    - supportsMutableTier1ArgumentBuffers  : c16@0:8  imp=0x7ff802729f31
    - supportsNativeHardwareFP16  : c16@0:8  imp=0x7ff80272a262
    - supportsNonPrivateDepthStencilTextures  : c16@0:8  imp=0x7ff8027297a2
    - supportsNonPrivateMSAATextures  : c16@0:8  imp=0x7ff8027297cd
    - supportsNonSquareTileShaders  : c16@0:8  imp=0x7ff80272a4bc
    - supportsNonUniformThreadgroupSize  : c16@0:8  imp=0x7ff80272a2e3
    - supportsNonZeroTextureWriteLOD  : c16@0:8  imp=0x7ff8027296f6
    - supportsNorm16BCubicFiltering  : c16@0:8  imp=0x7ff80272a0b4
    - supportsOpenCLTextureWriteSwizzles  : c16@0:8  imp=0x7ff80272961f
    - supportsPacked32TextureBufferWrites  : c16@0:8  imp=0x7ff802729d2d
    - supportsPartialRenderMemoryBarrier  : c16@0:8  imp=0x7ff8027291c1
    - supportsPerPlaneCompression  : c16@0:8  imp=0x7ff80272b22c
    - supportsPerformanceStateAssertion  : c16@0:8  imp=0x7ff80272b2d8
    - supportsPipelineLibraries  : c16@0:8  imp=0x7ff802729879
    - supportsPlacementHeaps  : c16@0:8  imp=0x7ff8027295f4
    - supportsPostDepthCoverage  : c16@0:8  imp=0x7ff80272a28d
    - supportsPrimitiveMotionBlur  : c16@0:8  imp=0x7ff80272aa72
    - supportsPrimitiveRestartOverride  : c16@0:8  imp=0x7ff8027293c5
    - supportsPrimitiveType:  : c24@0:8Q16  imp=0x7ff8027282b0
    - supportsProgrammableBlending  : c16@0:8  imp=0x7ff8027298fa
    - supportsProgrammableSamplePositions  : c16@0:8  imp=0x7ff80272926d
    - supportsPublicXR10Formats  : c16@0:8  imp=0x7ff802729c56
    - supportsPullModelInterpolation  : c16@0:8  imp=0x7ff80272964a
    - supportsQuadGroup  : c16@0:8  imp=0x7ff80272a18b
    - supportsQuadReduction  : c16@0:8  imp=0x7ff80272afa7
    - supportsQuadShufflesAndBroadcast  : c16@0:8  imp=0x7ff80272a38f
    - supportsQueryTextureLOD  : c16@0:8  imp=0x7ff802729573
    - supportsRGBA10A2Gamma  : c16@0:8  imp=0x7ff80272936f
    - supportsRTZRounding  : c16@0:8  imp=0x7ff80272adce
    - supportsRasterOrderGroups  : c16@0:8  imp=0x7ff80272a410
    - supportsRasterOrderGroupsColorAttachment  : c16@0:8  imp=0x7ff80272a43b
    - supportsRasterizationRateMapWithLayerCount:  : c24@0:8Q16  imp=0x7ff8027260bb
    - supportsRayTracingAccelerationStructureCPUDeserialization  : c16@0:8  imp=0x7ff80272ab74
    - supportsRayTracingBuffersFromTables  : c16@0:8  imp=0x7ff80272ab49
    - supportsRayTracingCurves  : c16@0:8  imp=0x7ff80272ac20
    - supportsRayTracingDirectIntersectionResultAccess  : c16@0:8  imp=0x7ff80272b359
    - supportsRayTracingExtendedVertexFormats  : c16@0:8  imp=0x7ff80272aa9d
    - supportsRayTracingGPUTableUpdateBuffers  : c16@0:8  imp=0x7ff80272abf5
    - supportsRayTracingICBs  : c16@0:8  imp=0x7ff80272b2ad
    - supportsRayTracingIndirectInstanceAccelerationStructureBuild  : c16@0:8  imp=0x7ff80272abca
    - supportsRayTracingMatrixLayout  : c16@0:8  imp=0x7ff80272b32e
    - supportsRayTracingMultiLevelInstancing  : c16@0:8  imp=0x7ff80272ab9f
    - supportsRayTracingPerComponentMotionInterpolation  : c16@0:8  imp=0x7ff80272b384
    - supportsRayTracingPerPrimitiveData  : c16@0:8  imp=0x7ff80272aaf3
    - supportsRayTracingTraversalMetrics  : c16@0:8  imp=0x7ff80272ab1e
    - supportsRaytracing  : c16@0:8  imp=0x7ff8027214ed
    - supportsRaytracingFromRender  : c16@0:8  imp=0x7ff80272aa47
    - supportsReadWriteBufferArguments  : c16@0:8  imp=0x7ff802729e85
    - supportsReadWriteTextureArguments  : c16@0:8  imp=0x7ff80272a30e
    - supportsReadWriteTextureArgumentsTier2  : c16@0:8  imp=0x7ff802729217
    - supportsReadWriteTextureCubeArguments  : c16@0:8  imp=0x7ff80272a339
    - supportsRelaxedTextureViewRequirements  : c16@0:8  imp=0x7ff8027299fc
    - supportsRenderDynamicLibraries  : c16@0:8  imp=0x7ff80272a9c6
    - supportsRenderMemoryBarrier  : c16@0:8  imp=0x7ff802729196
    - supportsRenderPassWithoutRenderTarget  : c16@0:8  imp=0x7ff80272a3e5
    - supportsRenderTargetTextureRotation  : c16@0:8  imp=0x7ff802729aa8
    - supportsRenderTextureWrites  : c16@0:8  imp=0x7ff80272a1b6
    - supportsRenderToLinearTextures  : c16@0:8  imp=0x7ff802729925
    - supportsResourceDetachBacking  : c16@0:8  imp=0x7ff80272a695
    - supportsResourceHeaps  : c16@0:8  imp=0x7ff802729cd7
    - supportsSIMDGroup  : c16@0:8  imp=0x7ff80272a716
    - supportsSIMDGroupMatrix  : c16@0:8  imp=0x7ff80272af51
    - supportsSIMDReduction  : c16@0:8  imp=0x7ff80272accc
    - supportsSIMDShuffleAndFill  : c16@0:8  imp=0x7ff80272affd
    - supportsSIMDShufflesAndBroadcast  : c16@0:8  imp=0x7ff80272a76c
    - supportsSRGBwrites  : c16@0:8  imp=0x7ff802729c81
    - supportsSampleCount:  : c24@0:8Q16  imp=0x7ff802725eea
    - supportsSamplerAddressModeClampToHalfBorder  : c16@0:8  imp=0x7ff8027292ee
    - supportsSamplerCompareFunction  : c16@0:8  imp=0x7ff802729f5c
    - supportsSamplerReductionMode  : c16@0:8  imp=0x7ff8027295c9
    - supportsSeparateDepthStencil  : c16@0:8  imp=0x7ff802729a27
    - supportsSeparateVisibilityAndShadingRate  : c16@0:8  imp=0x7ff80272a4e7
    - supportsSetThreadgroupPackingDisabled  : c16@0:8  imp=0x7ff802729bd5
    - supportsShaderBarycentricCoordinates  : c16@0:8  imp=0x7ff80272ac4b
    - supportsShaderLODAverage  : c16@0:8  imp=0x7ff8027299d1
    - supportsShaderMinLODClamp  : c16@0:8  imp=0x7ff80272a741
    - supportsSharedFunctionTables  : c16@0:8  imp=0x7ff80272aa1c
    - supportsSharedStorageHeapResources  : c16@0:8  imp=0x7ff8027297f8
    - supportsSharedStorageTextures  : c16@0:8  imp=0x7ff802729823
    - supportsSharedTextureHandles  : c16@0:8  imp=0x7ff802729721
    - supportsSparseDepthAttachments  : c16@0:8  imp=0x7ff80272b053
    - supportsSparseHeaps  : c16@0:8  imp=0x7ff80272a8ef
    - supportsSparseTextures  : c16@0:8  imp=0x7ff80272a8c4
    - supportsStackOverflowErrorCode  : c16@0:8  imp=0x7ff80272b282
    - supportsStatefulDynamicLibraries  : c16@0:8  imp=0x7ff80272a99b
    - supportsStencilFeedback  : c16@0:8  imp=0x7ff80272a5e9
    - supportsTLS  : c16@0:8  imp=0x7ff802729471
    - supportsTessellation  : c16@0:8  imp=0x7ff802729e5a
    - supportsTexture2DMultisampleArray  : c16@0:8  imp=0x7ff80272ad22
    - supportsTextureCubeArray  : c16@0:8  imp=0x7ff80272a364
    - supportsTextureSampleCount:  : c24@0:8Q16  imp=0x7ff802725eb9
    - supportsTextureSwizzle  : c16@0:8  imp=0x7ff80272a10a
    - supportsTextureWriteFPRoundingMode:  : c24@0:8q16  imp=0x7ff802728eba
    - supportsTextureWriteRoundingMode:  : c24@0:8q16  imp=0x7ff802728e5e
    - supportsTileShaders  : c16@0:8  imp=0x7ff80272a20c
    - supportsUnalignedVertexFetch  : c16@0:8  imp=0x7ff80272a63f
    - supportsVariableRateRasterization  : c16@0:8  imp=0x7ff80272a7c2
    - supportsVertexAmplification  : c16@0:8  imp=0x7ff80272959e
    - supportsVertexAmplificationCount:  : c24@0:8Q16  imp=0x7ff8027286c7
    - supportsVirtualSubstreams  : c16@0:8  imp=0x7ff80272afd2
    - supportsYCBCRFormats  : c16@0:8  imp=0x7ff80272a7ed
    - supportsYCBCRFormats12  : c16@0:8  imp=0x7ff80272a843
    - supportsYCBCRFormatsPQ  : c16@0:8  imp=0x7ff80272a818
    - supportsYCBCRFormatsXR  : c16@0:8  imp=0x7ff80272a86e
    - supportsYCBCRPackedFormats12  : c16@0:8  imp=0x7ff80272ae4f
    - supportsYCBCRPackedFormatsPQ  : c16@0:8  imp=0x7ff80272ae24
    - supportsYCBCRPackedFormatsXR  : c16@0:8  imp=0x7ff80272ae7a
    - targetDeviceArchitecture  : @16@0:8  imp=0x7ff8027216f7
    - targetDeviceInfo  : r^{MTLTargetDeviceArch=QI*}16@0:8  imp=0x7ff8027216cc
    - unloadShaderCaches  : v16@0:8  imp=0x7ff8027226e1
    - unmapShaderSampleBuffer  : v16@0:8  imp=0x7ff8027214c2
    - unwrapMTLCommandBufferDescriptor:alwaysCopy:  : @28@0:8@16c24  imp=0x7ff802729062
    - unwrapMTLCompileOptions:  : @24@0:8@16  imp=0x7ff8027240d0
    - unwrapMTLComputePipelineDescriptor:  : @24@0:8@16  imp=0x7ff802723d0e
    - unwrapMTLDynamicLibraryDescriptorSPI:  : @24@0:8@16  imp=0x7ff802721c7e
    - unwrapMTLFunctionDescriptor:  : @24@0:8@16  imp=0x7ff8027245ba
    - unwrapMTLMeshRenderPipelineDescriptor:  : @24@0:8@16  imp=0x7ff802723ef9
    - unwrapMTLRelocations:  : @24@0:8@16  imp=0x7ff80272430e
    - unwrapMTLRenderPipelineDescriptor:  : @24@0:8@16  imp=0x7ff8027236b7
    - unwrapMTLStitchedLibraryDescriptor:  : @24@0:8@16  imp=0x7ff802724292
    - unwrapMTLTileRenderPipelineDescriptor:  : @24@0:8@16  imp=0x7ff802723e2a
    - validateDynamicLibrary:state:error:  : c36@0:8@16c24^@28  imp=0x7ff802721cda
    - validateDynamicLibraryDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff80272860e
    - validateDynamicLibraryURL:error:  : c32@0:8@16^@24  imp=0x7ff802721d1f
    - writeMeshShaderEmulatorDataStructureHeader:meshShaderPSO:scalingFactor:  : v40@0:8^{?=IIIIIIIIIIIIIIIIIIIIIIIIIIII[4I]}16@24Q32  imp=0x7ff802728dd3
  class methods (2):
    - newTextureDescriptorFromIOSurface:  : @24@0:8^{__IOSurface=}16  imp=0x7ff802722253
    - newTextureDescriptorFromIOSurfaceProperties:  : @24@0:8@16  imp=0x7ff802721fb9

## MTLToolsDynamicLibrary : MTLToolsObject

- address: 0x7ff843af3758  ro: 0x7ff840383a98
- instance size: 48  ivar start: 40  flags: 0x0
  ivar _relocations : @"NSArray" @ 40 (size 8)
  property binaryData : T@"NSObject<OS_dispatch_data>",R
  property reflectionData : T@"NSObject<OS_dispatch_data>",R
  property exportedFunctions : T@"NSArray",R
  property exportedVariables : T@"NSArray",R
  property importedSymbols : T@"NSArray",R
  property importedLibraries : T@"NSArray",R
  property libraryPath : T@"NSString",R
  property libraryUUID : Tr^{?=[32C]},R
  property relocations : T@"NSArray",C,N
  property debugInstrumentationData : T@"MTLDebugInstrumentationData",&,N
  property shaderValidationEnabled : Tc,R,N
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property installName : T@"NSString",R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (21):
    - dealloc  : v16@0:8  imp=0x7ff802710b2e
    - libraryPath  : @16@0:8  imp=0x7ff8027108e2
    - importedSymbols  : @16@0:8  imp=0x7ff802710861
    - setRelocations:  : v24@0:8@16  imp=0x7ff8027109ff
    - binaryData  : @16@0:8  imp=0x7ff8027107b5
    - debugInstrumentationData  : @16@0:8  imp=0x7ff802710ad2
    - device  : @16@0:8  imp=0x7ff8027107a1
    - exportedFunctions  : @16@0:8  imp=0x7ff80271080b
    - exportedVariables  : @16@0:8  imp=0x7ff802710836
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff8027109bd
    - importedLibraries  : @16@0:8  imp=0x7ff80271088c
    - installName  : @16@0:8  imp=0x7ff8027108b7
    - label  : @16@0:8  imp=0x7ff802710745
    - libraryUUID  : r^{?=[32C]}16@0:8  imp=0x7ff80271090d
    - reflectionData  : @16@0:8  imp=0x7ff8027107e0
    - relocations  : @16@0:8  imp=0x7ff8027109ee
    - serializeToURL:error:  : c32@0:8@16^@24  imp=0x7ff802710938
    - serializeToURL:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff802710978
    - setDebugInstrumentationData:  : v24@0:8@16  imp=0x7ff802710afd
    - setLabel:  : v24@0:8@16  imp=0x7ff802710770
    - shaderValidationEnabled  : c16@0:8  imp=0x7ff802710aa7

## MTLToolsEvent : MTLToolsObject

- address: 0x7ff843af3a50  ro: 0x7ff84038d080
- instance size: 36  ivar start: 36  flags: 0x0
  property enableBarrier : Tc,N
  property supportsRollback : Tc,R
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (6):
    - device  : @16@0:8  imp=0x7ff80272be5d
    - enableBarrier  : c16@0:8  imp=0x7ff80272becd
    - label  : @16@0:8  imp=0x7ff80272be71
    - setEnableBarrier:  : v20@0:8c16  imp=0x7ff80272bef8
    - setLabel:  : v24@0:8@16  imp=0x7ff80272be9c
    - supportsRollback  : c16@0:8  imp=0x7ff80272bf27

## MTLToolsFence : MTLToolsObject

- address: 0x7ff843af2830  ro: 0x7ff84037f968
- instance size: 36  ivar start: 36  flags: 0x0
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (3):
    - device  : @16@0:8  imp=0x7ff8026fe1c7
    - label  : @16@0:8  imp=0x7ff8026fe1db
    - setLabel:  : v24@0:8@16  imp=0x7ff8026fe206

## MTLToolsFunction : MTLToolsObject

- address: 0x7ff843af2858  ro: 0x7ff84038dbb0
- instance size: 48  ivar start: 40  flags: 0x0
  ivar _relocations : @"NSArray" @ 40 (size 8)
  property filePath : T@"NSString",R,C
  property lineNumber : Tq,R
  property unpackedFilePath : T@"NSString",R,C
  property renderTargetArrayIndexType : TQ,R
  property returnType : T@"MTLType",R
  property arguments : T@"NSArray",R
  property bindings : T@"NSArray",R
  property importedSymbols : T@"NSArray",R
  property importedLibraries : T@"NSArray",R
  property debugInstrumentationData : T@"MTLDebugInstrumentationData",R,N
  property functionHandle : T@"<MTLFunctionHandle>",R,N
  property relocations : T@"NSArray",C,N
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property functionType : TQ,R
  property patchType : TQ,R
  property patchControlPointCount : Tq,R
  property vertexAttributes : T@"NSArray",R
  property stageInputAttributes : T@"NSArray",R
  property name : T@"NSString",R
  property functionConstantsDictionary : T@"NSDictionary",R
  property options : TQ,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (40):
    - dealloc  : v16@0:8  imp=0x7ff80272ca8f
    - name  : @16@0:8  imp=0x7ff80272c2f7
    - arguments  : @16@0:8  imp=0x7ff80272c220
    - importedSymbols  : @16@0:8  imp=0x7ff80272c276
    - options  : Q16@0:8  imp=0x7ff80272c501
    - setRelocations:  : v24@0:8@16  imp=0x7ff80272c7cc
    - bindings  : @16@0:8  imp=0x7ff80272c24b
    - bitCodeHash  : r^{?=[32C]}16@0:8  imp=0x7ff80272c990
    - bitcodeData  : @16@0:8  imp=0x7ff80272c874
    - debugInstrumentationData  : @16@0:8  imp=0x7ff80272c3ce
    - filePath  : @16@0:8  imp=0x7ff80272c322
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80272c192
    - functionConstantsDictionary  : @16@0:8  imp=0x7ff80272c480
    - functionHandle  : @16@0:8  imp=0x7ff80272ca39
    - functionInputs  : @16@0:8  imp=0x7ff80272c3a3
    - functionType  : Q16@0:8  imp=0x7ff80272c19f
    - importedLibraries  : @16@0:8  imp=0x7ff80272c2a1
    - initWithFunction:library:  : @32@0:8@16@24  imp=0x7ff80272c163
    - label  : @16@0:8  imp=0x7ff80272c3f9
    - lineNumber  : q16@0:8  imp=0x7ff80272c34d
    - newArgumentEncoderWithBufferIndex:  : @24@0:8Q16  imp=0x7ff80272c52c
    - newArgumentEncoderWithBufferIndex:pipelineLibrary:  : @32@0:8Q16@24  imp=0x7ff80272c623
    - newArgumentEncoderWithBufferIndex:reflection:  : @32@0:8Q16^@24  imp=0x7ff80272c5a5
    - newArgumentEncoderWithBufferIndex:reflection:binaryArchives:  : @40@0:8Q16^@24@32  imp=0x7ff80272c72e
    - newArgumentEncoderWithBufferIndex:reflection:pipelineLibrary:  : @40@0:8Q16^@24@32  imp=0x7ff80272c6a1
    - newFunctionWithPluginData:bitcodeType:  : @28@0:8@16C24  imp=0x7ff80272c9bb
    - patchControlPointCount  : q16@0:8  imp=0x7ff80272c4d6
    - patchType  : Q16@0:8  imp=0x7ff80272c4ab
    - precompiledOutput  : @16@0:8  imp=0x7ff80272ca64
    - reflectionWithOptions:  : @24@0:8Q16  imp=0x7ff80272c89f
    - reflectionWithOptions:binaryArchives:  : @32@0:8Q16@24  imp=0x7ff80272c910
    - reflectionWithOptions:completionHandler:  : v32@0:8Q16@?24  imp=0x7ff80272c950
    - reflectionWithOptions:pipelineLibrary:  : @32@0:8Q16@24  imp=0x7ff80272c8d0
    - relocations  : @16@0:8  imp=0x7ff80272c7bb
    - renderTargetArrayIndexType  : Q16@0:8  imp=0x7ff80272c455
    - returnType  : @16@0:8  imp=0x7ff80272c1f5
    - setLabel:  : v24@0:8@16  imp=0x7ff80272c424
    - stageInputAttributes  : @16@0:8  imp=0x7ff80272c2cc
    - unpackedFilePath  : @16@0:8  imp=0x7ff80272c378
    - vertexAttributes  : @16@0:8  imp=0x7ff80272c1ca

## MTLToolsFunctionHandle : MTLToolsObject

- address: 0x7ff843af5558  ro: 0x7ff8403b05c8
- instance size: 48  ivar start: 40  flags: 0x0
  ivar _function : @"MTLToolsFunction" @ 40 (size 8)
  property function : T@"MTLToolsFunction",R,V_function
  property functionType : TQ,R
  property name : T@"NSString",R
  property device : T@"<MTLDevice>",R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (5):
    - dealloc  : v16@0:8  imp=0x7ff8027db1ec
    - name  : @16@0:8  imp=0x7ff8027db2e7
    - function  : @16@0:8  imp=0x7ff8027db312
    - functionType  : Q16@0:8  imp=0x7ff8027db2bc
    - initWithBaseObject:parent:function:  : @40@0:8@16@24@32  imp=0x7ff8027db265

## MTLToolsGLDrawable : MTLToolsObject

- address: 0x7ff843af4478  ro: 0x7ff840398650
- instance size: 36  ivar start: 36  flags: 0x0
  property windowMode : TQ,R
  property width : Ti,R
  property height : Ti,R
  property surfaceWidth : Ti,R
  property surfaceHeight : Ti,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (12):
    - respondsToSelector:  : c24@0:8:16  imp=0x7ff8027568dd
    - clearDrawable  : i16@0:8  imp=0x7ff80275679b
    - height  : i16@0:8  imp=0x7ff80275671a
    - lookupIOSurfaceAtIndex:  : @24@0:8Q16  imp=0x7ff8027567c6
    - setDrawableSurface:mode:colorDepthMode:face:level:volatile:fixedSource:scaleOptions:scaledWidth:scaledHeight:  : i60@0:8I16Q20I28I32I36I40I44I48I52I56  imp=0x7ff8027567f7
    - setSwapInterval:limit:  : i24@0:8i16i20  imp=0x7ff80275684b
    - setSwapRectX:y:w:h:  : i32@0:8I16I20I24I28  imp=0x7ff802756889
    - signalSharedEvent:value:operation:  : i40@0:8@16Q24Q32  imp=0x7ff80275693a
    - surfaceHeight  : i16@0:8  imp=0x7ff802756770
    - surfaceWidth  : i16@0:8  imp=0x7ff802756745
    - width  : i16@0:8  imp=0x7ff8027566ef
    - windowMode  : Q16@0:8  imp=0x7ff8027566c4

## MTLToolsHeap : MTLToolsObject

- address: 0x7ff843af2880  ro: 0x7ff840384b50
- instance size: 36  ivar start: 36  flags: 0x0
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
  instance methods (34):
    - type  : q16@0:8  imp=0x7ff802711617
    - _newToolsAccelerationStructure:  : @24@0:8@16  imp=0x7ff802711836
    - resourceOptions  : Q16@0:8  imp=0x7ff802711457
    - _newToolsBuffer:  : @24@0:8@16  imp=0x7ff802711698
    - _newToolsTexture:  : @24@0:8@16  imp=0x7ff8027116e6
    - allocatedSize  : Q16@0:8  imp=0x7ff802711596
    - cpuCacheMode  : Q16@0:8  imp=0x7ff8027113d6
    - currentAllocatedSize  : Q16@0:8  imp=0x7ff8027115c1
    - detachBacking  : c16@0:8  imp=0x7ff802711a31
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff8027114d8
    - gpuAddress  : Q16@0:8  imp=0x7ff8027115ec
    - hazardTrackingMode  : Q16@0:8  imp=0x7ff80271142c
    - label  : @16@0:8  imp=0x7ff80271137a
    - maxAvailableSizeWithAlignment:  : Q24@0:8Q16  imp=0x7ff802711534
    - memoryPoolId  : Q16@0:8  imp=0x7ff80271166d
    - newAccelerationStructureWithDescriptor:  : @24@0:8@16  imp=0x7ff8027118c3
    - newAccelerationStructureWithDescriptor:offset:  : @32@0:8@16Q24  imp=0x7ff802711958
    - newAccelerationStructureWithSize:  : @24@0:8Q16  imp=0x7ff802711884
    - newAccelerationStructureWithSize:offset:  : @32@0:8Q16Q24  imp=0x7ff802711919
    - newAccelerationStructureWithSize:offset:resourceIndex:  : @40@0:8Q16Q24Q32  imp=0x7ff8027119f2
    - newAccelerationStructureWithSize:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ff8027119b3
    - newBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ff802711734
    - newBufferWithLength:options:offset:  : @40@0:8Q16Q24Q32  imp=0x7ff802711773
    - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ff8027117b2
    - newTextureWithDescriptor:offset:  : @32@0:8@16Q24  imp=0x7ff8027117f1
    - notifyResourceReleasing:  : v24@0:8@16  imp=0x7ff802711830
    - protectionOptions  : Q16@0:8  imp=0x7ff802711642
    - replaceBackingWithRanges:readOnly:  : c28@0:8@16c24  imp=0x7ff802711a5c
    - setLabel:  : v24@0:8@16  imp=0x7ff8027113a5
    - setPurgeableState:  : Q24@0:8Q16  imp=0x7ff802711565
    - size  : Q16@0:8  imp=0x7ff8027114ad
    - storageMode  : Q16@0:8  imp=0x7ff802711401
    - unfilteredResourceOptions  : Q16@0:8  imp=0x7ff802711482
    - usedSize  : Q16@0:8  imp=0x7ff802711509

## MTLToolsIOCommandBuffer : MTLToolsObject

- address: 0x7ff843af5cd8  ro: 0x7ff8403b6510
- instance size: 65  ivar start: 36  flags: 0x4
  ivar _handlerLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 36 (size 4)
  ivar _completedHandlers : {vector<void (^)(id<MTLIOCommandBuffer>), std::allocator<void (^)(id<MTLIOCommandBuffer>)>>="__begin_"^@?"__end_"^@?"__end_cap_"{__compressed_pair<void (^*)(id<MTLIOCommandBuffer>), std::allocator<void (^)(id<MTLIOCommandBuffer>)>>="__value_"^@?}} @ 40 (size 24)
  ivar _didInvokeCompletedHandlers : c @ 64 (size 1)
  property globalTraceObjectID : TQ,R,N
  property label : T@"NSString",C
  property status : Tq,R
  property error : T@"NSError",R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (31):
    - dealloc  : v16@0:8  imp=0x7ff8027fa389
    - .cxx_destruct  : v16@0:8  imp=0x7ff8027fac08
    - error  : @16@0:8  imp=0x7ff8027fa2c0
    - .cxx_construct  : @16@0:8  imp=0x7ff8027fac2c
    - enqueue  : v16@0:8  imp=0x7ff8027faa8c
    - pushDebugGroup:  : v24@0:8@16  imp=0x7ff8027fa2eb
    - barrier  : v16@0:8  imp=0x7ff8027faa36
    - addBarrier  : v16@0:8  imp=0x7ff8027faa61
    - addCompletedHandler:  : v24@0:8@?16  imp=0x7ff8027fa405
    - commit  : v16@0:8  imp=0x7ff8027fa9a5
    - copyStatusToBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff8027fa94e
    - encodeSignalEvent:value:  : v32@0:8@16Q24  imp=0x7ff8027fa5a9
    - encodeWaitForEvent:value:  : v32@0:8@16Q24  imp=0x7ff8027fa552
    - globalTraceObjectID  : Q16@0:8  imp=0x7ff8027faae2
    - initWithBaseObject:parent:  : @32@0:8@16@24  imp=0x7ff8027fa347
    - invokeCompletedHandlers  : v16@0:8  imp=0x7ff8027fab0d
    - isCommitted  : B16@0:8  imp=0x7ff8027fa3d7
    - label  : @16@0:8  imp=0x7ff8027fa264
    - loadBuffer:offset:size:handle:handleOffset:  : v56@0:8@16Q24Q32@40Q48  imp=0x7ff8027fa6ae
    - loadBuffer:offset:size:sourceHandle:sourceHandleOffset:  : v56@0:8@16Q24Q32@40Q48  imp=0x7ff8027fa778
    - loadBytes:size:sourceHandle:sourceHandleOffset:  : v48@0:8^v16Q24@32Q40  imp=0x7ff8027fa724
    - loadTexture:slice:level:size:bytesPerRow:bytesPerImage:dstOrigin:handle:handleOffset:  : v120@0:8@16Q24Q32{?=QQQ}40Q64Q72{?=QQQ}80@104Q112  imp=0x7ff8027fa89e
    - loadTexture:slice:level:size:sourceBytesPerRow:sourceBytesPerImage:destinationOrigin:sourceHandle:sourceHandleOffset:  : v120@0:8@16Q24Q32{?=QQQ}40Q64Q72{?=QQQ}80@104Q112  imp=0x7ff8027fa7ee
    - popDebugGroup  : v16@0:8  imp=0x7ff8027fa31c
    - preCommit  : v16@0:8  imp=0x7ff8027fab95
    - setLabel:  : v24@0:8@16  imp=0x7ff8027fa28f
    - signalEvent:value:  : v32@0:8@16Q24  imp=0x7ff8027fa657
    - status  : q16@0:8  imp=0x7ff8027faab7
    - tryCancel  : v16@0:8  imp=0x7ff8027faa0b
    - waitForEvent:value:  : v32@0:8@16Q24  imp=0x7ff8027fa600
    - waitUntilCompleted  : v16@0:8  imp=0x7ff8027fa9e0

## MTLToolsIOCommandQueue : MTLToolsObject

- address: 0x7ff843af5e18  ro: 0x7ff8403b6e08
- instance size: 36  ivar start: 36  flags: 0x0
  property globalTraceObjectID : TQ,R,N
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (9):
    - dealloc  : v16@0:8  imp=0x7ff8027fb1c4
    - barrier  : v16@0:8  imp=0x7ff8027fb2db
    - commandBuffer  : @16@0:8  imp=0x7ff8027fb1f3
    - commandBufferWithUnretainedReferences  : @16@0:8  imp=0x7ff8027fb267
    - enqueueBarrier  : v16@0:8  imp=0x7ff8027fb306
    - globalTraceObjectID  : Q16@0:8  imp=0x7ff8027fb331
    - initWithBaseObject:parent:  : @32@0:8@16@24  imp=0x7ff8027fb195
    - label  : @16@0:8  imp=0x7ff8027fb139
    - setLabel:  : v24@0:8@16  imp=0x7ff8027fb164

## MTLToolsIOHandle : MTLToolsObject

- address: 0x7ff843af5d28  ro: 0x7ff8403b66f8
- instance size: 36  ivar start: 36  flags: 0x0
  property globalTraceObjectID : TQ,R,N
  property vnioID : TI,?,R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (14):
    - dealloc  : v16@0:8  imp=0x7ff8027fad11
    - length  : Q16@0:8  imp=0x7ff8027faf8f
    - decompress:size:offset:stagingBuffer:stagingBufferSize:  : q56@0:8^v16Q24Q32^v40Q48  imp=0x7ff8027faf3b
    - getHandleOffset:offset:  : Q32@0:8Q16Q24  imp=0x7ff8027faefb
    - globalTraceObjectID  : Q16@0:8  imp=0x7ff8027fad40
    - initWithBaseObject:parent:  : @32@0:8@16@24  imp=0x7ff8027facd3
    - label  : @16@0:8  imp=0x7ff8027fac4c
    - read:size:offset:stagingBuffer:stagingBufferSize:  : q56@0:8^v16Q24Q32^v40Q48  imp=0x7ff8027fae13
    - read:size:offset:stagingBuffer:stagingBufferSize:needsDecompress:  : q64@0:8^v16Q24Q32^v40Q48*56  imp=0x7ff8027fad6b
    - readIntoStagingBuffer:offset:stagingBuffer:stagingBufferSize:  : ^v48@0:8Q16Q24^v32Q40  imp=0x7ff8027fae67
    - readIntoStagingBuffer:offset:stagingBuffer:stagingBufferSize:needsDecompress:  : ^v56@0:8Q16Q24^v32Q40*48  imp=0x7ff8027fadbf
    - setLabel:  : v24@0:8@16  imp=0x7ff8027fac77
    - stagingBufferSize:offset:  : Q32@0:8Q16Q24  imp=0x7ff8027faebb
    - vnioID  : I16@0:8  imp=0x7ff8027faca8

## MTLToolsIOScratchBuffer : MTLToolsObject

- address: 0x7ff843af5da0  ro: 0x7ff8403b6c38
- instance size: 36  ivar start: 36  flags: 0x0
  property buffer : T@"<MTLBuffer>",R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (3):
    - dealloc  : v16@0:8  imp=0x7ff8027fb0d3
    - buffer  : @16@0:8  imp=0x7ff8027fb102
    - initWithBaseObject:parent:  : @32@0:8@16@24  imp=0x7ff8027fb095

## MTLToolsIOScratchBufferAllocator : MTLToolsObject

- address: 0x7ff843af5d78  ro: 0x7ff8403b6b00
- instance size: 36  ivar start: 36  flags: 0x0
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (3):
    - dealloc  : v16@0:8  imp=0x7ff8027faff9
    - initWithBaseObject:parent:  : @32@0:8@16@24  imp=0x7ff8027fafca
    - newScratchBufferWithMinimumSize:  : @24@0:8Q16  imp=0x7ff8027fb028

## MTLToolsIndirectCommandBuffer : MTLToolsResource

- address: 0x7ff843af3190  ro: 0x7ff84037e398
- instance size: 56  ivar start: 56  flags: 0x0
  property uniqueIdentifier : TQ,R
  property storageMode : TQ,R
  property gpuAddress : TQ,?,R,N
  property resourceIndex : TQ,?,R,D,N
  property gpuHandle : TQ,R
  property size : TQ,R
  property gpuResourceID : T{MTLResourceID=Q},R
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property cpuCacheMode : TQ,R
  property hazardTrackingMode : TQ,R
  property resourceOptions : TQ,R
  property heap : T@"<MTLHeap>",R
  property heapOffset : TQ,R
  property allocatedSize : TQ,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (11):
    - uniqueIdentifier  : Q16@0:8  imp=0x7ff8026f88c0
    - resetWithRange:  : v32@0:8{_NSRange=QQ}16  imp=0x7ff8026f8880
    - getHeader:headerSize:  : v32@0:8^^v16^Q24  imp=0x7ff8026f8840
    - gpuAddress  : Q16@0:8  imp=0x7ff8026f88eb
    - gpuHandle  : Q16@0:8  imp=0x7ff8026f8941
    - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff8026f896c
    - indirectComputeCommandAtIndex:  : @24@0:8Q16  imp=0x7ff8026f86dc
    - indirectRenderCommandAtIndex:  : @24@0:8Q16  imp=0x7ff8026f8763
    - resourceIndex  : Q16@0:8  imp=0x7ff8026f8916
    - size  : Q16@0:8  imp=0x7ff8026f87ea
    - storageMode  : Q16@0:8  imp=0x7ff8026f8815

## MTLToolsIndirectComputeCommand : MTLToolsObject

- address: 0x7ff843af39b0  ro: 0x7ff840388378
- instance size: 36  ivar start: 36  flags: 0x0
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (23):
    - setKernelBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802717371
    - clearBarrier  : v16@0:8  imp=0x7ff80271722f
    - concurrentDispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ff80271725a
    - concurrentDispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ff8027170c5
    - dispatchThreadgroupsArguments  : @16@0:8  imp=0x7ff802717285
    - dispatchThreadsArguments  : @16@0:8  imp=0x7ff8027172b0
    - getCommandType  : Q16@0:8  imp=0x7ff8027174af
    - getImageBlockSize  : @16@0:8  imp=0x7ff802717199
    - getKernelAttributeStrideAtIndex:  : Q24@0:8Q16  imp=0x7ff802717505
    - getKernelBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff80271747e
    - getKernelBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ff80271744d
    - getOptimizedStatus  : Q16@0:8  imp=0x7ff8027174da
    - getPipelineStateUniqueIdentifier  : Q16@0:8  imp=0x7ff802717422
    - getStageInRegion  : {?={?=QQQ}{?=QQQ}}16@0:8  imp=0x7ff802717121
    - getThreadgroupMemoryLengthAtIndex:  : Q24@0:8Q16  imp=0x7ff8027170f0
    - hasBarrier  : c16@0:8  imp=0x7ff80271716e
    - reset  : v16@0:8  imp=0x7ff8027172db
    - setBarrier  : v16@0:8  imp=0x7ff802717204
    - setComputePipelineState:  : v24@0:8@16  imp=0x7ff80271707d
    - setImageblockWidth:height:  : v32@0:8Q16Q24  imp=0x7ff8027171c4
    - setKernelBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff8027173ce
    - setStageInRegion:  : v64@0:8{?={?=QQQ}{?=QQQ}}16  imp=0x7ff802717346
    - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802717306

## MTLToolsIndirectRenderCommand : MTLToolsObject

- address: 0x7ff843af4950  ro: 0x7ff84039c7d8
- instance size: 36  ivar start: 36  flags: 0x0
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (35):
    - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80278062e
    - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802780550
    - clearBarrier  : v16@0:8  imp=0x7ff8027806e3
    - drawArguments  : @16@0:8  imp=0x7ff8027802d2
    - drawIndexedArguments  : @16@0:8  imp=0x7ff8027802fd
    - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:  : v112@0:8Q16Q24Q32@40Q48@56Q64Q72Q80@88Q96Q104  imp=0x7ff8027801c7
    - drawIndexedPatchesArguments  : @16@0:8  imp=0x7ff802780328
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ff802780084
    - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ff802780739
    - drawMeshThreadgroupsArguments  : @16@0:8  imp=0x7ff80278037e
    - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ff802780764
    - drawMeshThreadsArguments  : @16@0:8  imp=0x7ff8027803a9
    - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:  : v96@0:8Q16Q24Q32@40Q48Q56Q64@72Q80Q88  imp=0x7ff802780132
    - drawPatchesArguments  : @16@0:8  imp=0x7ff802780353
    - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ff802780030
    - getCommandType  : Q16@0:8  imp=0x7ff8027803ff
    - getFragmentBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff80278048c
    - getFragmentBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ff80278042a
    - getMeshBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff80278051f
    - getObjectBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff8027804ee
    - getObjectThreadgroupMemoryLengthAtIndex:  : Q24@0:8Q16  imp=0x7ff8027807cf
    - getOptimizedStatus  : Q16@0:8  imp=0x7ff802780800
    - getPipelineStateUniqueIdentifier  : Q16@0:8  imp=0x7ff8027802a7
    - getTessellationFactorArguments  : @16@0:8  imp=0x7ff8027803d4
    - getVertexAttributeStrideAtIndex:  : Q24@0:8Q16  imp=0x7ff80278082b
    - getVertexBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff8027804bd
    - getVertexBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ff80278045b
    - hasBarrier  : c16@0:8  imp=0x7ff80278070e
    - reset  : v16@0:8  imp=0x7ff80278027c
    - setBarrier  : v16@0:8  imp=0x7ff8027806b8
    - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8027805e9
    - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802780673
    - setObjectThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80278078f
    - setRenderPipelineState:  : v24@0:8@16  imp=0x7ff8027800ea
    - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff802780595

## MTLToolsIntersectionFunctionTable : MTLToolsResource

- address: 0x7ff843af3d98  ro: 0x7ff840390b58
- instance size: 64  ivar start: 56  flags: 0x0
  ivar _globalBuffer : @"<MTLBuffer>" @ 56 (size 8)
  property resourceIndex : TQ,?,R,N
  property uniqueIdentifier : TQ,?,R
  property globalBuffer : T@"<MTLBuffer>",?,&,N
  property globalBufferOffset : TQ,?,N
  property gpuHandle : TQ,R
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
  instance methods (20):
    - dealloc  : v16@0:8  imp=0x7ff802736cc4
    - uniqueIdentifier  : Q16@0:8  imp=0x7ff802736827
    - bufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff802736e20
    - globalBuffer  : @16@0:8  imp=0x7ff8027368a8
    - globalBufferOffset  : Q16@0:8  imp=0x7ff80273691b
    - gpuHandle  : Q16@0:8  imp=0x7ff802736852
    - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff80273687d
    - resourceIndex  : Q16@0:8  imp=0x7ff8027367fc
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802736977
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff8027369d4
    - setFunction:atIndex:  : v32@0:8@16Q24  imp=0x7ff802736aa0
    - setFunctions:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802736af7
    - setGlobalBuffer:  : v24@0:8@16  imp=0x7ff8027368b9
    - setGlobalBufferOffset:  : v24@0:8Q16  imp=0x7ff802736946
    - setOpaqueCurveIntersectionFunctionWithSignature:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802736c3f
    - setOpaqueCurveIntersectionFunctionWithSignature:withRange:  : v40@0:8Q16{_NSRange=QQ}24  imp=0x7ff802736c7f
    - setOpaqueTriangleIntersectionFunctionWithSignature:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802736bba
    - setOpaqueTriangleIntersectionFunctionWithSignature:withRange:  : v40@0:8Q16{_NSRange=QQ}24  imp=0x7ff802736bfa
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff802736d06
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802736d5d

## MTLToolsLateEvalEvent : MTLToolsSharedEvent

- address: 0x7ff843af3af0  ro: 0x7ff84038d3a0
- instance size: 36  ivar start: 36  flags: 0x0
  property signaledValue : TQ
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C

## MTLToolsLibrary : MTLToolsObject

- address: 0x7ff843af28a8  ro: 0x7ff84038def0
- instance size: 36  ivar start: 36  flags: 0x0
  property overrideTriple : T@"NSString",C
  property shaderValidationEnabled : Tc,N
  property externFunctionNames : T@"NSArray",R
  property bitcodeData : T@"NSData",R
  property libraryIdentifier : T@"NSUUID",R,C
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property functionNames : T@"NSArray",R
  property type : Tq,R
  property installName : T@"NSString",R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (27):
    - dealloc  : v16@0:8  imp=0x7ff80272cb08
    - type  : q16@0:8  imp=0x7ff80272d562
    - bitcodeData  : @16@0:8  imp=0x7ff80272d537
    - device  : @16@0:8  imp=0x7ff80272cc82
    - externFunctionNames  : @16@0:8  imp=0x7ff80272d50c
    - functionNames  : @16@0:8  imp=0x7ff80272d4e1
    - installName  : @16@0:8  imp=0x7ff80272d58d
    - label  : @16@0:8  imp=0x7ff80272cc26
    - libraryIdentifier  : @16@0:8  imp=0x7ff80272cc96
    - newExternFunctionWithName:  : @24@0:8@16  imp=0x7ff80272cd7a
    - newFunctionWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80272cfed
    - newFunctionWithDescriptor:destinationArchive:error:  : @40@0:8@16@24^@32  imp=0x7ff80272d454
    - newFunctionWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80272d0ed
    - newFunctionWithName:  : @24@0:8@16  imp=0x7ff80272cd01
    - newFunctionWithName:constantValues:completionHandler:  : v40@0:8@16@24@?32  imp=0x7ff80272cf13
    - newFunctionWithName:constantValues:error:  : @40@0:8@16@24^@32  imp=0x7ff80272cdf3
    - newFunctionWithName:constantValues:functionCache:error:  : @48@0:8@16@24@32^@40  imp=0x7ff80272d3c1
    - newFunctionWithName:constantValues:pipelineLibrary:completionHandler:  : v48@0:8@16@24@32@?40  imp=0x7ff80272d2e1
    - newFunctionWithName:constantValues:pipelineLibrary:error:  : @48@0:8@16@24@32^@40  imp=0x7ff80272ce80
    - newIntersectionFunctionWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80272d194
    - newIntersectionFunctionWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80272d264
    - overrideTriple  : @16@0:8  imp=0x7ff80272cbca
    - serializeToURL:error:  : c32@0:8@16^@24  imp=0x7ff80272ccc1
    - setLabel:  : v24@0:8@16  imp=0x7ff80272cc51
    - setOverrideTriple:  : v24@0:8@16  imp=0x7ff80272cbf5
    - setShaderValidationEnabled:  : v20@0:8c16  imp=0x7ff80272cb9b
    - shaderValidationEnabled  : c16@0:8  imp=0x7ff80272cb70

## MTLToolsMotionEstimationPipeline : MTLToolsObject

- address: 0x7ff843af3ff0  ro: 0x7ff8403937c8
- instance size: 36  ivar start: 36  flags: 0x0
  property textureWidth : TQ,R,N
  property textureHeight : TQ,R,N
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (2):
    - textureHeight  : Q16@0:8  imp=0x7ff802745f86
    - textureWidth  : Q16@0:8  imp=0x7ff802745f5b

## MTLToolsObject : NSObject

- address: 0x7ff843af28d0  ro: 0x7ff84038fbe0
- instance size: 36  ivar start: 8  flags: 0x0
  ivar _parent : @"MTLToolsObject" @ 8 (size 8)
  ivar _baseObject : @"MTLToolsObject" @ 16 (size 8)
  ivar _device : @"MTLToolsDevice" @ 24 (size 8)
  ivar _externalReferences : Ai @ 32 (size 4)
  property baseObject : T@,&,N,V_baseObject
  property device : T@"<MTLDevice>",R
  instance methods (10):
    - dealloc  : v16@0:8  imp=0x7ff802735992
    - description  : @16@0:8  imp=0x7ff8027359f7
    - baseObject  : @16@0:8  imp=0x7ff802735b98
    - device  : @16@0:8  imp=0x7ff80273590e
    - initWithBaseObject:parent:  : @32@0:8@16@24  imp=0x7ff802735918
    - originalObject  : @16@0:8  imp=0x7ff802735a6c
    - parent  : @16@0:8  imp=0x7ff802735b7a
    - setBaseObject:  : v24@0:8@16  imp=0x7ff802735ba2
    - setOriginalObject:  : v24@0:8@16  imp=0x7ff802735ad8
    - strongParent  : @16@0:8  imp=0x7ff802735b89

## MTLToolsObjectCache : NSObject

- address: 0x7ff843af5238  ro: 0x7ff8403aa9e0
- instance size: 108  ivar start: 8  flags: 0x14
  ivar _map : @"NSMapTable" @ 8 (size 8)
  ivar _lock : {recursive_mutex="__m_"{_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]}} @ 16 (size 64)
  ivar _keyRemoveList : {vector<id, std::allocator<id>>="__begin_"^@"__end_"^@"__end_cap_"{__compressed_pair<id *, std::allocator<id>>="__value_"^@}} @ 80 (size 24)
  ivar _listLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 104 (size 4)
  instance methods (7):
    - dealloc  : v16@0:8  imp=0x7ff8027b593b
    - init  : @16@0:8  imp=0x7ff8027b5584
    - .cxx_destruct  : v16@0:8  imp=0x7ff8027b5976
    - .cxx_construct  : @16@0:8  imp=0x7ff8027b59a3
    - getCachedObjectForKey:  : @24@0:8@16  imp=0x7ff8027b5808
    - getCachedObjectForKey:onMiss:  : @32@0:8@16@?24  imp=0x7ff8027b5888
    - removeKey:  : v24@0:8@16  imp=0x7ff8027b55f7

## MTLToolsParallelRenderCommandEncoder : MTLToolsCommandEncoder

- address: 0x7ff843af28f8  ro: 0x7ff840390270
- instance size: 48  ivar start: 48  flags: 0x0
  property separateCommits : Tc
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (15):
    - separateCommits  : c16@0:8  imp=0x7ff8027367a2
    - endEncoding  : v16@0:8  imp=0x7ff802736482
    - endEncodingAndRetrieveProgramAddressTable  : @16@0:8  imp=0x7ff8027364d0
    - initWithBaseObject:parent:  : @32@0:8@16@24  imp=0x7ff8027363d9
    - initWithParallelRenderCommandEncoder:parent:descriptor:  : @40@0:8@16@24@32  imp=0x7ff802736408
    - isMemorylessRender  : c16@0:8  imp=0x7ff80273651b
    - renderCommandEncoder  : @16@0:8  imp=0x7ff802736546
    - sampledRenderCommandEncoderWithProgramInfoBuffer:capacity:  : @32@0:8^(?={?=b8b24IQQ}{?=b8b24IQQ})16Q24  imp=0x7ff8027365c8
    - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80273665e
    - setColorStoreActionOptions:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802736700
    - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ff80273669e
    - setDepthStoreActionOptions:  : v24@0:8Q16  imp=0x7ff802736740
    - setSeparateCommits:  : v20@0:8c16  imp=0x7ff8027367cd
    - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ff8027366cf
    - setStencilStoreActionOptions:  : v24@0:8Q16  imp=0x7ff802736771

## MTLToolsPerfCounterMailbox : NSObject

- address: 0x7ff843af36e0  ro: 0x7ff840382950
- instance size: 48  ivar start: 8  flags: 0x14
  ivar _requester : ^v @ 8 (size 8)
  ivar _data : {vector<std::pair<NSData *, unsigned long>, std::allocator<std::pair<NSData *, unsigned long>>>="__begin_"^v"__end_"^v"__end_cap_"{__compressed_pair<std::pair<NSData *, unsigned long> *, std::allocator<std::pair<NSData *, unsigned long>>>="__value_"^v}} @ 16 (size 24)
  ivar _iterator : {__wrap_iter<std::pair<NSData *, unsigned long> *>="__i_"^v} @ 40 (size 8)
  instance methods (4):
    - .cxx_destruct  : v16@0:8  imp=0x7ff80270ed35
    - .cxx_construct  : @16@0:8  imp=0x7ff80270ed51
    - extractDataAndNumSamples:forRequester:isLast:  : @40@0:8^Q16^v24*32  imp=0x7ff80270ecff
    - insertData:andNumSamples:forRequester:  : v40@0:8@16Q24^v32  imp=0x7ff80270ebce

## MTLToolsPerformanceStateAssertion : MTLToolsObject

- address: 0x7ff843af37d0  ro: 0x7ff840383ed0
- instance size: 36  ivar start: 36  flags: 0x0
  property requestedPerformanceState : Tq,R
  property wasPerformanceStateAssertionMaintained : Tc,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (2):
    - requestedPerformanceState  : q16@0:8  imp=0x7ff802710ba7
    - wasPerformanceStateAssertionMaintained  : c16@0:8  imp=0x7ff802710bd2

## MTLToolsPipelineLibrary : MTLToolsObject

- address: 0x7ff843af4e00  ro: 0x7ff8403a0ce8
- instance size: 36  ivar start: 36  flags: 0x0
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property pipelineNames : T@"NSArray",R
  property disableRunTimeCompilation : Tc
  property pipelineCache : T@"<MTLPipelineCache>",R,N
  property functionCache : T@"<MTLPipelineCache>",R,N
  property metallibPaths : T@"NSArray",R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (13):
    - device  : @16@0:8  imp=0x7ff80279d58f
    - disableRunTimeCompilation  : c16@0:8  imp=0x7ff80279d5ce
    - functionCache  : @16@0:8  imp=0x7ff80279d794
    - label  : @16@0:8  imp=0x7ff80279d533
    - metallibPaths  : @16@0:8  imp=0x7ff80279d760
    - newComputePipelineDescriptorWithName:error:  : @32@0:8@16^@24  imp=0x7ff80279d74e
    - newComputePipelineStateWithName:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff80279d628
    - newRenderPipelineDescriptorWithName:error:  : @32@0:8@16^@24  imp=0x7ff80279d757
    - newRenderPipelineStateWithName:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff80279d6bb
    - pipelineCache  : @16@0:8  imp=0x7ff80279d769
    - pipelineNames  : @16@0:8  imp=0x7ff80279d5a3
    - setDisableRunTimeCompilation:  : v20@0:8c16  imp=0x7ff80279d5f9
    - setLabel:  : v24@0:8@16  imp=0x7ff80279d55e

## MTLToolsRasterizationRateMap : MTLToolsObject

- address: 0x7ff843af4090  ro: 0x7ff840393df8
- instance size: 36  ivar start: 36  flags: 0x0
  property mutability : TQ,R,N
  property minFactor : Tf,R,N
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",R
  property screenSize : T{?=QQQ},R
  property physicalGranularity : T{?=QQQ},R
  property layerCount : TQ,R
  property parameterBufferSizeAndAlign : T{?=QQ},R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (14):
    - copyParameterDataToBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff8027464c6
    - device  : @16@0:8  imp=0x7ff80274626d
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff802746551
    - label  : @16@0:8  imp=0x7ff802746281
    - layerCount  : Q16@0:8  imp=0x7ff802746346
    - mapPhysicalToScreenCoordinates:forLayer:  : {?=ff}32@0:8{?=ff}16Q24  imp=0x7ff80274642f
    - mapScreenToPhysicalCoordinates:forLayer:  : {?=ff}32@0:8{?=ff}16Q24  imp=0x7ff8027463ee
    - minFactor  : f16@0:8  imp=0x7ff802746470
    - mutability  : Q16@0:8  imp=0x7ff80274649b
    - parameterBufferSizeAndAlign  : {?=QQ}16@0:8  imp=0x7ff802746371
    - physicalGranularity  : {?=QQQ}16@0:8  imp=0x7ff8027462f9
    - physicalSizeForLayer:  : {?=QQQ}24@0:8Q16  imp=0x7ff80274639c
    - resetUsingDescriptor:  : v24@0:8@16  imp=0x7ff802746520
    - screenSize  : {?=QQQ}16@0:8  imp=0x7ff8027462ac

## MTLToolsRenderCommandEncoder : MTLToolsCommandEncoder

- address: 0x7ff843af2920  ro: 0x7ff840391740
- instance size: 48  ivar start: 48  flags: 0x0
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  property tileWidth : TQ,R
  property tileHeight : TQ,R
  instance methods (182):
    - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80273a009
    - setScissorRect:  : v48@0:8{?=QQQQ}16  imp=0x7ff8027379cd
    - setTileSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802739533
    - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802737026
    - useHeap:stages:  : v32@0:8@16Q24  imp=0x7ff802739c79
    - setDepthCleared  : v16@0:8  imp=0x7ff8027381c0
    - setMeshSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80273a8aa
    - setVisibilityResultMode:offset:  : v32@0:8Q16Q24  imp=0x7ff802738911
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ff802739bae
    - addSplitHandler:  : v24@0:8@?16  imp=0x7ff802739019
    - dispatchThreadsPerTile:  : v40@0:8{?=QQQ}16  imp=0x7ff802739763
    - dispatchThreadsPerTile:inRegion:  : v88@0:8{?=QQQ}16{?={?=QQQ}{?=QQQ}}40  imp=0x7ff802738735
    - dispatchThreadsPerTile:inRegion:withRenderTargetArrayIndex:  : v92@0:8{?=QQQ}16{?={?=QQQ}{?=QQQ}}40I88  imp=0x7ff802738760
    - drawIndexedPatches:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v72@0:8Q16@24Q32@40Q48@56Q64  imp=0x7ff802738f28
    - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:  : v88@0:8Q16Q24Q32@40Q48@56Q64Q72Q80  imp=0x7ff802738e6c
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:  : v56@0:8Q16Q24Q32@40Q48  imp=0x7ff802738a67
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:  : v64@0:8Q16Q24Q32@40Q48Q56  imp=0x7ff8027389ea
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ff802738b38
    - drawIndexedPrimitives:indexType:indexBuffer:indexBufferOffset:indirectBuffer:indirectBufferOffset:  : v64@0:8Q16Q24@32Q40@48Q56  imp=0x7ff802738c24
    - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ff80273aace
    - drawMeshThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v80@0:8@16Q24{?=QQQ}32{?=QQQ}56  imp=0x7ff80273aaf9
    - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ff80273ab60
    - drawPatches:patchIndexBuffer:patchIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v56@0:8Q16@24Q32@40Q48  imp=0x7ff802738dd4
    - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:  : v72@0:8Q16Q24Q32@40Q48Q56Q64  imp=0x7ff802738d57
    - drawPrimitives:indirectBuffer:indirectBufferOffset:  : v40@0:8Q16@24Q32  imp=0x7ff802738bb5
    - drawPrimitives:vertexStart:vertexCount:  : v40@0:8Q16Q24Q32  imp=0x7ff8027389a5
    - drawPrimitives:vertexStart:vertexCount:instanceCount:  : v48@0:8Q16Q24Q32Q40  imp=0x7ff802738951
    - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ff802738ae4
    - enableNullBufferBinds:  : v20@0:8c16  imp=0x7ff80273ba7f
    - endEncodingAndRetrieveProgramAddressTable  : @16@0:8  imp=0x7ff80273ba54
    - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff8027372f1
    - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff802737285
    - initWithBaseObject:parent:  : @32@0:8@16@24  imp=0x7ff802736e52
    - initWithRenderCommandEncoder:parent:  : @32@0:8@16@24  imp=0x7ff802736e64
    - initWithRenderCommandEncoder:parent:descriptor:  : @40@0:8@16@24@32  imp=0x7ff802736e93
    - isMemorylessRender  : c16@0:8  imp=0x7ff80273870a
    - memoryBarrierWithResources:count:afterStages:beforeStages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ff802739e4c
    - memoryBarrierWithScope:afterStages:beforeStages:  : v40@0:8Q16Q24Q32  imp=0x7ff802739e07
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ff802739f18
    - setAccelerationStructure:atBufferIndex:stage:  : v40@0:8@16Q24Q32  imp=0x7ff80273b9f7
    - setAlphaTestReferenceValue:  : v20@0:8f16  imp=0x7ff802738216
    - setBlendColorRed:green:blue:alpha:  : v32@0:8f16f20f24f28  imp=0x7ff802736ef3
    - setClipPlane:p2:p3:p4:atIndex:  : v40@0:8f16f20f24f28Q32  imp=0x7ff802738280
    - setColorResolveTexture:slice:depthPlane:level:atIndex:  : v56@0:8@16Q24Q32Q40Q48  imp=0x7ff802738421
    - setColorResolveTexture:slice:depthPlane:level:atIndex:yInvert:  : v60@0:8@16Q24Q32Q40Q48c56  imp=0x7ff80273849b
    - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ff8027387cd
    - setColorStoreActionOptions:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80273886f
    - setCommandDataCorruptModeSPI:  : v24@0:8Q16  imp=0x7ff802737b0b
    - setCullMode:  : v24@0:8Q16  imp=0x7ff802737950
    - setDepthBias:slopeScale:clamp:  : v28@0:8f16f20f24  imp=0x7ff802737981
    - setDepthClipMode:  : v24@0:8Q16  imp=0x7ff802737aa9
    - setDepthClipModeSPI:  : v24@0:8Q16  imp=0x7ff802737ada
    - setDepthResolveTexture:slice:depthPlane:level:  : v48@0:8@16Q24Q32Q40  imp=0x7ff802738522
    - setDepthResolveTexture:slice:depthPlane:level:yInvert:  : v52@0:8@16Q24Q32Q40c48  imp=0x7ff80273859c
    - setDepthStencilState:  : v24@0:8@16  imp=0x7ff802738139
    - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ff80273880d
    - setDepthStoreActionOptions:  : v24@0:8Q16  imp=0x7ff8027388af
    - setFragmentAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80273b5eb
    - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802737bc1
    - setFragmentBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802737b81
    - setFragmentBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff802737c2d
    - setFragmentBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff802737b3c
    - setFragmentIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80273b3d4
    - setFragmentIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80273b42b
    - setFragmentSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff802737e36
    - setFragmentSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ff802737f66
    - setFragmentSamplerState:lodMinClamp:lodMaxClamp:lodBias:atIndex:  : v44@0:8@16f24f28f32Q36  imp=0x7ff802737fe1
    - setFragmentSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ff802738059
    - setFragmentSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802737e9d
    - setFragmentTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff802737d06
    - setFragmentTexture:atTextureIndex:samplerState:atSamplerIndex:  : v48@0:8@16Q24@32Q40  imp=0x7ff80273904a
    - setFragmentTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802737d6d
    - setFragmentVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80273acea
    - setFragmentVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80273ad41
    - setFrontFacingWinding:  : v24@0:8Q16  imp=0x7ff80273791f
    - setIntersectionFunctionTable:atBufferIndex:stage:  : v40@0:8@16Q24Q32  imp=0x7ff80273b907
    - setIntersectionFunctionTables:withBufferRange:stage:  : v48@0:8r^@16{_NSRange=QQ}24Q40  imp=0x7ff80273b964
    - setLineWidth:  : v20@0:8f16  imp=0x7ff802738fe4
    - setMeshAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80273b8b0
    - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80273a5ce
    - setMeshBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80273a58e
    - setMeshBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff80273a63a
    - setMeshBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff80273a549
    - setMeshIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80273b7d0
    - setMeshIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80273b827
    - setMeshSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff80273a843
    - setMeshSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ff80273a973
    - setMeshSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ff80273a9ee
    - setMeshTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff80273a713
    - setMeshTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80273a77a
    - setMeshVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80273b038
    - setMeshVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80273b08f
    - setObjectAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80273b779
    - setObjectBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802739fc9
    - setObjectBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff80273a075
    - setObjectBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff802739f84
    - setObjectIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80273b699
    - setObjectIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80273b6f0
    - setObjectSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff80273a27e
    - setObjectSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ff80273a3ae
    - setObjectSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ff80273a429
    - setObjectSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80273a2e5
    - setObjectTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff80273a14e
    - setObjectTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80273a1b5
    - setObjectThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80273a509
    - setObjectVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80273af1e
    - setObjectVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80273af75
    - setPointSize:  : v20@0:8f16  imp=0x7ff80273824b
    - setPrimitiveRestartEnabled:  : v20@0:8c16  imp=0x7ff802738341
    - setPrimitiveRestartEnabled:index:  : v28@0:8c16Q20  imp=0x7ff802738370
    - setProvokingVertexMode:  : v24@0:8Q16  imp=0x7ff802738310
    - setRenderPipelineState:  : v24@0:8@16  imp=0x7ff802736f49
    - setScissorRects:count:  : v32@0:8r^{?=QQQQ}16Q24  imp=0x7ff8027378df
    - setStencilCleared  : v16@0:8  imp=0x7ff8027381eb
    - setStencilFrontReferenceValue:backReferenceValue:  : v24@0:8I16I20  imp=0x7ff80273878f
    - setStencilReferenceValue:  : v20@0:8I16  imp=0x7ff802738191
    - setStencilResolveTexture:slice:depthPlane:level:  : v48@0:8@16Q24Q32Q40  imp=0x7ff802738616
    - setStencilResolveTexture:slice:depthPlane:level:yInvert:  : v52@0:8@16Q24Q32Q40c48  imp=0x7ff802738690
    - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ff80273883e
    - setStencilStoreActionOptions:  : v24@0:8Q16  imp=0x7ff8027388e0
    - setTessellationFactorBuffer:offset:instanceStride:  : v40@0:8@16Q24Q32  imp=0x7ff802738cc5
    - setTessellationFactorScale:  : v20@0:8f16  imp=0x7ff802738d22
    - setThreadgroupMemoryLength:offset:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ff80273978e
    - setTileAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80273b642
    - setTileBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80273921d
    - setTileBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802739289
    - setTileBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff8027392c9
    - setTileBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff8027391d8
    - setTileIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80273b4b4
    - setTileIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80273b50b
    - setTileSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff8027394cc
    - setTileSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ff8027395fe
    - setTileSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ff802739679
    - setTileTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff80273939a
    - setTileTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802739401
    - setTileVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80273ae04
    - setTileVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80273ae5b
    - setTransformFeedbackState:  : v24@0:8Q16  imp=0x7ff8027383f0
    - setTriangleFillMode:  : v24@0:8Q16  imp=0x7ff8027379f8
    - setTriangleFrontFillMode:backFillMode:  : v32@0:8Q16Q24  imp=0x7ff8027383b0
    - setVertexAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80273b594
    - setVertexAmplificationCount:viewMappings:  : v32@0:8Q16r^{?=II}24  imp=0x7ff802737a69
    - setVertexAmplificationMode:value:  : v32@0:8Q16Q24  imp=0x7ff802737a29
    - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff802737092
    - setVertexBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802736fe6
    - setVertexBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ff8027371ec
    - setVertexBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ff80273710c
    - setVertexBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff802737368
    - setVertexBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff802736fa1
    - setVertexBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ff802737231
    - setVertexIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80273b27b
    - setVertexIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80273b2d2
    - setVertexSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff802737571
    - setVertexSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ff8027376a1
    - setVertexSamplerState:lodMinClamp:lodMaxClamp:lodBias:atIndex:  : v44@0:8@16f24f28f32Q36  imp=0x7ff80273771c
    - setVertexSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ff802737794
    - setVertexSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027375d8
    - setVertexTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff802737441
    - setVertexTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8027374a8
    - setVertexVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80273abd0
    - setVertexVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80273ac27
    - setViewport:  : v64@0:8{?=dddddd}16  imp=0x7ff802737874
    - setViewportTransformEnabled:  : v20@0:8c16  imp=0x7ff8027382e1
    - setViewports:count:  : v32@0:8r^{?=dddddd}16Q24  imp=0x7ff80273789f
    - setVisibleFunctionTable:atBufferIndex:stage:  : v40@0:8@16Q24Q32  imp=0x7ff80273b152
    - setVisibleFunctionTables:withBufferRange:stage:  : v48@0:8r^@16{_NSRange=QQ}24Q40  imp=0x7ff80273b1af
    - textureBarrier  : v16@0:8  imp=0x7ff8027390df
    - tileHeight  : Q16@0:8  imp=0x7ff802739ddc
    - tileWidth  : Q16@0:8  imp=0x7ff802739db1
    - updateFence:afterStages:  : v32@0:8@16Q24  imp=0x7ff80273910a
    - useHeap:  : v24@0:8@16  imp=0x7ff802739b56
    - useHeaps:count:stages:  : v40@0:8r^@16Q24Q32  imp=0x7ff802739ce0
    - useRenderPipelineState:  : v24@0:8@16  imp=0x7ff8027398a6
    - useRenderPipelineStates:count:  : v32@0:8r^@16Q24  imp=0x7ff8027398ee
    - useResidencySet:  : v24@0:8@16  imp=0x7ff80273baf3
    - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff80273bb4b
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ff8027397d3
    - useResource:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ff80273983a
    - useResourceGroup:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ff80273ab8b
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ff8027399a9
    - useResources:count:usage:stages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ff802739a7a
    - waitForFence:beforeStages:  : v32@0:8@16Q24  imp=0x7ff802739171

## MTLToolsRenderPipelineState : MTLToolsObject

- address: 0x7ff843af2948  ro: 0x7ff840395100
- instance size: 36  ivar start: 36  flags: 0x0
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
  instance methods (82):
    - dealloc  : v16@0:8  imp=0x7ff802752be2
    - uniqueIdentifier  : Q16@0:8  imp=0x7ff802752eec
    - maxTotalThreadgroupsPerMeshGrid  : Q16@0:8  imp=0x7ff80275358e
    - setEmulationMeshMaxVertexCount:  : v24@0:8Q16  imp=0x7ff80275322f
    - tileFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ff802753679
    - meshFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ff802753739
    - allocatedSize  : Q16@0:8  imp=0x7ff802752f17
    - device  : @16@0:8  imp=0x7ff802752c3c
    - emulationMeshMaxPrimitiveCount  : Q16@0:8  imp=0x7ff802753260
    - emulationMeshMaxVertexCount  : Q16@0:8  imp=0x7ff802753204
    - emulationMeshPrefixSum1PSO  : @16@0:8  imp=0x7ff802753127
    - emulationMeshPrefixSum2PSO  : @16@0:8  imp=0x7ff802753152
    - emulationMeshPrefixSum3PSO  : @16@0:8  imp=0x7ff80275317d
    - emulationMeshShaderIntermediateBufferSlot  : Q16@0:8  imp=0x7ff802753318
    - emulationMeshShaderPSO  : @16@0:8  imp=0x7ff802753075
    - emulationMeshSize  : Q16@0:8  imp=0x7ff8027531a8
    - emulationNoObjectPrefixSumPSO  : @16@0:8  imp=0x7ff8027530fc
    - emulationObjectPrefixSumPSO  : @16@0:8  imp=0x7ff8027530d1
    - emulationObjectShaderIntermediateBufferSlot  : Q16@0:8  imp=0x7ff8027532bc
    - emulationObjectShaderPSO  : @16@0:8  imp=0x7ff802753019
    - emulationPayloadMemoryLength  : Q16@0:8  imp=0x7ff80275342c
    - emulationPrimitiveTopology  : Q16@0:8  imp=0x7ff8027533d0
    - emulationVertexShaderIntermediateBufferSlot  : Q16@0:8  imp=0x7ff802753374
    - explicitVisibilityGroupID  : I16@0:8  imp=0x7ff802752e96
    - fragmentDebugInstrumentationData  : @16@0:8  imp=0x7ff802752f6d
    - fragmentFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ff802753619
    - functionHandleWithFunction:stage:  : @32@0:8@16Q24  imp=0x7ff802753799
    - getFragmentShaderTelemetryID  : I16@0:8  imp=0x7ff802752dea
    - getVertexShaderTelemetryID  : I16@0:8  imp=0x7ff802752dbf
    - gpuAddress  : Q16@0:8  imp=0x7ff802752ec1
    - gpuHandle  : Q16@0:8  imp=0x7ff802753d7a
    - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff802753da5
    - imageblockMemoryLengthForDimensions:  : Q40@0:8{?=QQQ}16  imp=0x7ff802752e40
    - imageblockSampleLength  : Q16@0:8  imp=0x7ff802752e15
    - initWithBaseObject:parent:  : @32@0:8@16@24  imp=0x7ff802752bb3
    - label  : @16@0:8  imp=0x7ff802752c11
    - maxTotalThreadsPerMeshThreadgroup  : Q16@0:8  imp=0x7ff80275350d
    - maxTotalThreadsPerObjectThreadgroup  : Q16@0:8  imp=0x7ff8027534e2
    - maxTotalThreadsPerThreadgroup  : Q16@0:8  imp=0x7ff802752cbd
    - meshDebugInstrumentationData  : @16@0:8  imp=0x7ff802752fee
    - meshThreadExecutionWidth  : Q16@0:8  imp=0x7ff802753563
    - newFragmentIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff802753c7d
    - newFragmentShaderDebugInfo  : @16@0:8  imp=0x7ff802752d94
    - newIntersectionFunctionTableWithDescriptor:selector:  : @32@0:8@16:24  imp=0x7ff802753bea
    - newIntersectionFunctionTableWithDescriptor:stage:  : @32@0:8@16Q24  imp=0x7ff802753cd1
    - newMeshIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff802753cbc
    - newObjectIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff802753ca7
    - newRenderPipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ff802753a8f
    - newRenderPipelineStateWithAdditionalBinaryFunctions:fragmentAdditionalBinaryFunctions:error:  : @40@0:8@16@24^@32  imp=0x7ff802753963
    - newTileIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff802753c92
    - newTileRenderPipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ff802753a06
    - newVertexIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff802753c68
    - newVertexShaderDebugInfo  : @16@0:8  imp=0x7ff802752d69
    - newVisibleFunctionTableFromFragmentStageWithDescriptor:  : @24@0:8@16  imp=0x7ff802753891
    - newVisibleFunctionTableFromMeshStageWithDescriptor:  : @24@0:8@16  imp=0x7ff8027538d0
    - newVisibleFunctionTableFromObjectStageWithDescriptor:  : @24@0:8@16  imp=0x7ff8027538bb
    - newVisibleFunctionTableFromTileStageWithDescriptor:  : @24@0:8@16  imp=0x7ff8027538a6
    - newVisibleFunctionTableFromVertexStageWithDescriptor:  : @24@0:8@16  imp=0x7ff80275387c
    - newVisibleFunctionTableWithDescriptor:selector:  : @32@0:8@16:24  imp=0x7ff8027537fe
    - newVisibleFunctionTableWithDescriptor:stage:  : @32@0:8@16Q24  imp=0x7ff8027538e5
    - objectDebugInstrumentationData  : @16@0:8  imp=0x7ff802752fc3
    - objectFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ff8027536d9
    - objectThreadExecutionWidth  : Q16@0:8  imp=0x7ff802753538
    - pipelineBinaries  : @16@0:8  imp=0x7ff802753d4f
    - resourceIndex  : Q16@0:8  imp=0x7ff802752e6b
    - setEmulationMeshMaxPrimitiveCount:  : v24@0:8Q16  imp=0x7ff80275328b
    - setEmulationMeshShaderIntermediateBufferSlot:  : v24@0:8Q16  imp=0x7ff802753343
    - setEmulationMeshShaderPSO:  : v24@0:8@16  imp=0x7ff8027530a0
    - setEmulationMeshSize:  : v24@0:8Q16  imp=0x7ff8027531d3
    - setEmulationObjectShaderIntermediateBufferSlot:  : v24@0:8Q16  imp=0x7ff8027532e7
    - setEmulationObjectShaderPSO:  : v24@0:8@16  imp=0x7ff802753044
    - setEmulationPayloadMemoryLength:  : v24@0:8Q16  imp=0x7ff802753457
    - setEmulationPrimitiveTopology:  : v24@0:8Q16  imp=0x7ff8027533fb
    - setEmulationVertexShaderIntermediateBufferSlot:  : v24@0:8Q16  imp=0x7ff80275339f
    - setUsesMeshShaderEmulation:  : v20@0:8c16  imp=0x7ff8027534b3
    - supportIndirectCommandBuffers  : c16@0:8  imp=0x7ff802752d13
    - textureWriteRoundingMode  : q16@0:8  imp=0x7ff802752d3e
    - threadgroupSizeMatchesTileSize  : c16@0:8  imp=0x7ff802752ce8
    - tileDebugInstrumentationData  : @16@0:8  imp=0x7ff802752f98
    - usesMeshShaderEmulation  : c16@0:8  imp=0x7ff802753488
    - vertexDebugInstrumentationData  : @16@0:8  imp=0x7ff802752f42
    - vertexFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ff8027535b9

## MTLToolsResidencySet : MTLToolsObject

- address: 0x7ff843af3e88  ro: 0x7ff8403929f0
- instance size: 72  ivar start: 40  flags: 0x0
  ivar _allocations : @"NSMutableSet" @ 40 (size 8)
  ivar _committedAllocations : ^v @ 48 (size 8)
  ivar _pendingAdds : @"NSMutableSet" @ 56 (size 8)
  ivar _pendingRemoves : @"NSMutableSet" @ 64 (size 8)
  property allCommittedAllocations : T@"NSArray",?,R,C
  property currentGeneration : TQ,?,N
  property expiredGeneration : TQ,?,N
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",R
  property allocatedSize : TQ,R
  property allAllocations : T@"NSArray",R,C
  property allocationCount : TQ,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (22):
    - dealloc  : v16@0:8  imp=0x7ff80273d325
    - allocationCount  : Q16@0:8  imp=0x7ff80273d952
    - addAllocation:  : v24@0:8@16  imp=0x7ff80273d673
    - addAllocations:count:  : v32@0:8r^@16Q24  imp=0x7ff80273d410
    - allAllocations  : @16@0:8  imp=0x7ff80273d8bc
    - allCommittedAllocations  : @16@0:8  imp=0x7ff80273d8d9
    - allocatedSize  : Q16@0:8  imp=0x7ff80273d13b
    - commit  : v16@0:8  imp=0x7ff80273d97d
    - containsAllocation:  : c24@0:8@16  imp=0x7ff80273d813
    - countForAllocation:  : Q24@0:8@16  imp=0x7ff80273d7a3
    - currentGeneration  : Q16@0:8  imp=0x7ff80273d1bc
    - endResidency  : v16@0:8  imp=0x7ff80273d166
    - expiredGeneration  : Q16@0:8  imp=0x7ff80273d218
    - generationForAllocation:  : Q24@0:8@16  imp=0x7ff80273d7cb
    - initWithBaseObject:parent:  : @32@0:8@16@24  imp=0x7ff80273d274
    - label  : @16@0:8  imp=0x7ff80273d110
    - removeAllAllocations  : v16@0:8  imp=0x7ff80273d83a
    - removeAllocation:  : v24@0:8@16  imp=0x7ff80273d705
    - removeAllocations:count:  : v32@0:8r^@16Q24  imp=0x7ff80273d534
    - requestResidency  : v16@0:8  imp=0x7ff80273d191
    - setCurrentGeneration:  : v24@0:8Q16  imp=0x7ff80273d1e7
    - setExpiredGeneration:  : v24@0:8Q16  imp=0x7ff80273d243

## MTLToolsResource : MTLToolsObject

- address: 0x7ff843af2970  ro: 0x7ff840396698
- instance size: 56  ivar start: 40  flags: 0x0
  ivar _options : Q @ 40 (size 8)
  ivar _heap : @"MTLToolsHeap" @ 48 (size 8)
  property options : TQ,R,N,V_options
  property responsibleProcess : Ti
  property allocationID : TQ,R
  property protectionOptions : TQ,R
  property unfilteredResourceOptions : TQ,R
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
  instance methods (31):
    - dealloc  : v16@0:8  imp=0x7ff8027549a8
    - options  : Q16@0:8  imp=0x7ff802754d54
    - resourceOptions  : Q16@0:8  imp=0x7ff8027546e9
    - initWithBaseObject:parent:heap:  : @40@0:8@16@24@32  imp=0x7ff802754951
    - isWriteComplete  : c16@0:8  imp=0x7ff802754c13
    - allocatedSize  : Q16@0:8  imp=0x7ff802754cfa
    - allocationID  : Q16@0:8  imp=0x7ff8027548a1
    - cpuCacheMode  : Q16@0:8  imp=0x7ff802754668
    - doesAliasAllResources:count:  : c32@0:8r^@16Q24  imp=0x7ff802754a4a
    - doesAliasAnyResources:count:  : c32@0:8r^@16Q24  imp=0x7ff802754afb
    - doesAliasResource:  : c24@0:8@16  imp=0x7ff802754a02
    - hazardTrackingMode  : Q16@0:8  imp=0x7ff8027546be
    - heap  : @16@0:8  imp=0x7ff802754bac
    - heapOffset  : Q16@0:8  imp=0x7ff8027547c6
    - initWithBaseObject:parent:  : @32@0:8@16@24  imp=0x7ff8027548cc
    - isAliasable  : c16@0:8  imp=0x7ff80275473f
    - isComplete  : c16@0:8  imp=0x7ff802754bbd
    - isPurgeable  : c16@0:8  imp=0x7ff8027547f1
    - label  : @16@0:8  imp=0x7ff80275460c
    - makeAliasable  : v16@0:8  imp=0x7ff80275476a
    - protectionOptions  : Q16@0:8  imp=0x7ff802754876
    - responsibleProcess  : i16@0:8  imp=0x7ff80275481c
    - setLabel:  : v24@0:8@16  imp=0x7ff802754637
    - setOwnerWithIdentity:  : i20@0:8I16  imp=0x7ff802754d25
    - setPurgeableState:  : Q24@0:8Q16  imp=0x7ff802754795
    - setResponsibleProcess:  : v20@0:8i16  imp=0x7ff802754847
    - storageMode  : Q16@0:8  imp=0x7ff802754693
    - unfilteredResourceOptions  : Q16@0:8  imp=0x7ff802754714
    - validateCPUReadable  : v16@0:8  imp=0x7ff802754c3e
    - validateCPUWriteable  : v16@0:8  imp=0x7ff802754c9c
    - waitUntilComplete  : v16@0:8  imp=0x7ff802754be8

## MTLToolsResourceGroupSPI : MTLToolsObject

- address: 0x7ff843af4360  ro: 0x7ff8403967a8
- instance size: 36  ivar start: 36  flags: 0x10
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (1):
    - containsResource:  : c24@0:8@16  imp=0x7ff802754d65

## MTLToolsResourceStateCommandEncoder : MTLToolsCommandEncoder

- address: 0x7ff843af45b8  ro: 0x7ff8403994d0
- instance size: 48  ivar start: 48  flags: 0x0
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (10):
    - updateTextureMappings:mode:regions:mipLevels:slices:numRegions:  : v64@0:8@16Q24r^{?={?=QQQ}{?=QQQ}}32r^Q40r^Q48Q56  imp=0x7ff8027646b1
    - copyMappingStateFromTexture:mipLevel:slice:toBuffer:offset:numTiles:  : v64@0:8@16Q24Q32@40Q48Q56  imp=0x7ff8027648c0
    - endEncodingAndRetrieveProgramAddressTable  : @16@0:8  imp=0x7ff802764a05
    - initWithBaseObject:parent:  : @32@0:8@16@24  imp=0x7ff8027645e5
    - initWithResourceStateCommandEncoder:parent:descriptor:  : @40@0:8@16@24@32  imp=0x7ff8027645fa
    - moveTextureMappingsFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v136@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112  imp=0x7ff80276482b
    - updateFence:  : v24@0:8@16  imp=0x7ff802764955
    - updateTextureMapping:mode:indirectBuffer:indirectBufferOffset:  : v48@0:8@16Q24@32Q40  imp=0x7ff8027647a5
    - updateTextureMapping:mode:region:mipLevel:slice:  : v96@0:8@16Q24{?={?=QQQ}{?=QQQ}}32Q80Q88  imp=0x7ff80276472b
    - waitForFence:  : v24@0:8@16  imp=0x7ff8027649ad

## MTLToolsSamplerState : MTLToolsObject

- address: 0x7ff843af2998  ro: 0x7ff840396db0
- instance size: 36  ivar start: 36  flags: 0x0
  property label : T@"NSString",R
  property device : T@"<MTLDevice>",R
  property gpuResourceID : T{MTLResourceID=Q},R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  property pixelFormat : TQ,R,N
  property resourceIndex : TQ,?,R,N
  property gpuAddress : TQ,?,R,N
  property uniqueIdentifier : TQ,?,R
  property gpuHandle : TQ,?,R
  instance methods (10):
    - dealloc  : v16@0:8  imp=0x7ff80275506e
    - uniqueIdentifier  : Q16@0:8  imp=0x7ff80275516b
    - device  : @16@0:8  imp=0x7ff802755101
    - gpuAddress  : Q16@0:8  imp=0x7ff802755140
    - gpuHandle  : Q16@0:8  imp=0x7ff8027551c1
    - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff8027551ec
    - initWithSamplerState:descriptor:device:  : @40@0:8@16@24@32  imp=0x7ff80275503c
    - label  : @16@0:8  imp=0x7ff8027550d6
    - pixelFormat  : Q16@0:8  imp=0x7ff802755196
    - resourceIndex  : Q16@0:8  imp=0x7ff802755115

## MTLToolsSharedEvent : MTLToolsEvent

- address: 0x7ff843af3aa0  ro: 0x7ff84038d268
- instance size: 36  ivar start: 36  flags: 0x0
  property IOSurfaceSharedEvent : T@"IOSurfaceSharedEvent",R,N
  property supportsRollback : Tc,R
  property signaledValue : TQ
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (9):
    - IOSurfaceSharedEvent  : @16@0:8  imp=0x7ff80272c10d
    - label  : @16@0:8  imp=0x7ff80272c071
    - newSharedEventHandle  : @16@0:8  imp=0x7ff80272bfea
    - notifyListener:atValue:block:  : v40@0:8@16Q24@?32  imp=0x7ff80272bf52
    - setLabel:  : v24@0:8@16  imp=0x7ff80272c09c
    - setSignaledValue:  : v24@0:8Q16  imp=0x7ff80272c040
    - signaledValue  : Q16@0:8  imp=0x7ff80272c015
    - supportsRollback  : c16@0:8  imp=0x7ff80272c138
    - waitUntilSignaledValue:timeoutMS:  : c32@0:8Q16Q24  imp=0x7ff80272c0cd

## MTLToolsTexture : MTLToolsResource

- address: 0x7ff843af29c0  ro: 0x7ff840397f10
- instance size: 80  ivar start: 56  flags: 0x0
  ivar _parentTexture : @"<MTLTexture>" @ 56 (size 8)
  ivar _buffer : @"<MTLBuffer>" @ 64 (size 8)
  ivar _remoteStorageTexture : @"<MTLTexture>" @ 72 (size 8)
  property parentTexture : T@"<MTLTexture>",R,V_parentTexture
  property buffer : T@"<MTLBuffer>",R,V_buffer
  property bufferOffset : TQ,R
  property bufferBytesPerRow : TQ,R
  property remoteStorageTexture : T@"<MTLTexture>",&,V_remoteStorageTexture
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
  property rootResource : T@"<MTLResource>",R
  property parentRelativeLevel : TQ,R
  property parentRelativeSlice : TQ,R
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
  instance methods (66):
    - dealloc  : v16@0:8  imp=0x7ff802755217
    - uniqueIdentifier  : Q16@0:8  imp=0x7ff802756184
    - swizzle  : {?=CCCC}16@0:8  imp=0x7ff802755633
    - tailSizeInBytes  : Q16@0:8  imp=0x7ff802755b79
    - compressionType  : q16@0:8  imp=0x7ff802755735
    - allowGPUOptimizedContents  : c16@0:8  imp=0x7ff802755ba4
    - arrayLength  : Q16@0:8  imp=0x7ff802755a4c
    - buffer  : @16@0:8  imp=0x7ff8027562a7
    - bufferBytesPerRow  : Q16@0:8  imp=0x7ff802755608
    - bufferOffset  : Q16@0:8  imp=0x7ff8027555dd
    - canGenerateMipmapLevels  : c16@0:8  imp=0x7ff802755fec
    - colorSpaceConversionMatrix  : Q16@0:8  imp=0x7ff8027561af
    - compressionFeedback  : q16@0:8  imp=0x7ff80275570a
    - compressionFootprint  : Q16@0:8  imp=0x7ff802755760
    - copyFromPixels:rowBytes:imageBytes:toSlice:mipmapLevel:origin:size:  : v104@0:8r^v16Q24Q32Q40Q48{?=QQQ}56{?=QQQ}80  imp=0x7ff8027557f8
    - copyFromSlice:mipmapLevel:origin:size:toPixels:rowBytes:imageBytes:  : v104@0:8Q16Q24{?=QQQ}32{?=QQQ}56^v80Q88Q96  imp=0x7ff80275578b
    - depth  : Q16@0:8  imp=0x7ff8027559cb
    - didModifyData  : v16@0:8  imp=0x7ff802756057
    - firstMipmapInTail  : Q16@0:8  imp=0x7ff802755b23
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff80275527d
    - generateMipmapLevel:slice:  : v32@0:8Q16Q24  imp=0x7ff802756017
    - getBytes:bytesPerRow:bytesPerImage:fromRegion:mipmapLevel:slice:  : v104@0:8^v16Q24Q32{?={?=QQQ}{?=QQQ}}40Q88Q96  imp=0x7ff802755bcf
    - getBytes:bytesPerRow:fromRegion:mipmapLevel:  : v88@0:8^v16Q24{?={?=QQQ}{?=QQQ}}32Q80  imp=0x7ff802755865
    - gpuAddress  : Q16@0:8  imp=0x7ff8027556b4
    - gpuHandle  : Q16@0:8  imp=0x7ff802755531
    - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff80275555c
    - height  : Q16@0:8  imp=0x7ff8027559a0
    - initWithBaseObject:parent:buffer:  : @40@0:8@16@24@32  imp=0x7ff802755420
    - initWithBaseObject:parent:parentTexture:  : @40@0:8@16@24@32  imp=0x7ff80275539d
    - iosurface  : ^{__IOSurface=}16@0:8  imp=0x7ff8027560d8
    - iosurfacePlane  : Q16@0:8  imp=0x7ff802756103
    - isCompressed  : c16@0:8  imp=0x7ff8027556df
    - isDrawable  : c16@0:8  imp=0x7ff802756159
    - isFramebufferOnly  : c16@0:8  imp=0x7ff802755acd
    - isShareable  : c16@0:8  imp=0x7ff802755a77
    - isSparse  : c16@0:8  imp=0x7ff802755aa2
    - mipmapLevelCount  : Q16@0:8  imp=0x7ff8027559f6
    - newCompressedTextureViewWithPixelFormat:textureType:level:slice:  : @48@0:8Q16Q24Q32Q40  imp=0x7ff802755f44
    - newRemoteTextureViewForDevice:  : @24@0:8@16  imp=0x7ff8027561da
    - newSharedTextureHandle  : @16@0:8  imp=0x7ff8027560ad
    - newTextureViewWithPixelFormat:  : @24@0:8Q16  imp=0x7ff802755def
    - newTextureViewWithPixelFormat:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ff802755c77
    - newTextureViewWithPixelFormat:textureType:levels:slices:  : @64@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48  imp=0x7ff802755e03
    - newTextureViewWithPixelFormat:textureType:levels:slices:resourceIndex:  : @72@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48Q64  imp=0x7ff802755d1d
    - newTextureViewWithPixelFormat:textureType:levels:slices:swizzle:  : @68@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48{?=CCCC}64  imp=0x7ff802755f11
    - newTextureViewWithPixelFormat:textureType:levels:slices:swizzle:resourceIndex:  : @76@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48{?=CCCC}64Q68  imp=0x7ff802755e2f
    - numFaces  : Q16@0:8  imp=0x7ff80275612e
    - parentRelativeLevel  : Q16@0:8  imp=0x7ff802755587
    - parentRelativeSlice  : Q16@0:8  imp=0x7ff8027555b2
    - parentTexture  : @16@0:8  imp=0x7ff802756296
    - pixelFormat  : Q16@0:8  imp=0x7ff80275591f
    - realRootResource  : @16@0:8  imp=0x7ff802755489
    - remoteStorageTexture  : @16@0:8  imp=0x7ff8027562b8
    - replaceRegion:mipmapLevel:slice:withBytes:bytesPerRow:bytesPerImage:  : v104@0:8{?={?=QQQ}{?=QQQ}}16Q64Q72r^v80Q88Q96  imp=0x7ff802755c23
    - replaceRegion:mipmapLevel:withBytes:bytesPerRow:  : v88@0:8{?={?=QQQ}{?=QQQ}}16Q64r^v72Q80  imp=0x7ff8027558ae
    - resourceIndex  : Q16@0:8  imp=0x7ff802755689
    - rootResource  : @16@0:8  imp=0x7ff802755510
    - rotation  : Q16@0:8  imp=0x7ff802756082
    - sampleCount  : Q16@0:8  imp=0x7ff802755a21
    - setRemoteStorageTexture:  : v24@0:8@16  imp=0x7ff8027562ce
    - sparseSurfaceDefaultValue  : Q16@0:8  imp=0x7ff802755af8
    - swizzleKey  : I16@0:8  imp=0x7ff80275565e
    - tailSize  : Q16@0:8  imp=0x7ff802755b4e
    - textureType  : Q16@0:8  imp=0x7ff8027558f4
    - usage  : Q16@0:8  imp=0x7ff80275594a
    - width  : Q16@0:8  imp=0x7ff802755975

## MTLToolsTextureLayout : MTLToolsObject

- address: 0x7ff843af4400  ro: 0x7ff8403980e0
- instance size: 36  ivar start: 36  flags: 0x0
  property size : TQ,R
  property alignment : TQ,R
  property copyGranularity : T{?=QQQ},R
  property watermark : T{?=[2Q]},R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (8):
    - copyFromTextureMemory:textureSlice:textureLevel:textureRegion:toLinearBytes:linearOffset:linearBytesPerRow:linearBytesPerImage:  : v120@0:8r^v16Q24Q32{?={?=QQQ}{?=QQQ}}40^v88Q96Q104Q112  imp=0x7ff802756432
    - copyFromLinearBytes:linearOffset:linearBytesPerRow:linearBytesPerImage:toTextureMemory:textureSlice:textureLevel:textureRegion:  : v120@0:8r^v16Q24Q32Q40^v48Q56Q64{?={?=QQQ}{?=QQQ}}72  imp=0x7ff8027563de
    - copyGranularity  : {?=QQQ}16@0:8  imp=0x7ff802756335
    - alignment  : Q16@0:8  imp=0x7ff80275630a
    - finalizeTextureMemory:  : v24@0:8^v16  imp=0x7ff802756486
    - initializeTextureMemory:  : v24@0:8^v16  imp=0x7ff8027563ad
    - size  : Q16@0:8  imp=0x7ff8027562df
    - watermark  : {?=[2Q]}16@0:8  imp=0x7ff802756382

## MTLToolsVideoCommandEncoder : MTLToolsCommandEncoder

- address: 0x7ff843af52b0  ro: 0x7ff8403ab1c8
- instance size: 48  ivar start: 48  flags: 0x0
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (5):
    - endEncodingAndRetrieveProgramAddressTable  : @16@0:8  imp=0x7ff8027b7678
    - generateMotionVectorsForTexture:previousTexture:resultBuffer:bufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff8027b750e
    - setMotionEstimationPipeline:  : v24@0:8@16  imp=0x7ff8027b74b6
    - updateFence:  : v24@0:8@16  imp=0x7ff8027b7620
    - waitForFence:  : v24@0:8@16  imp=0x7ff8027b75c8

## MTLToolsVisibleFunctionTable : MTLToolsResource

- address: 0x7ff843af3b40  ro: 0x7ff84038e7c8
- instance size: 56  ivar start: 56  flags: 0x0
  property resourceIndex : TQ,?,R,N
  property uniqueIdentifier : TQ,?,R
  property globalBuffer : T@"<MTLBuffer>",?,&,N
  property globalBufferOffset : TQ,?,N
  property gpuHandle : TQ,R
  property gpuAddress : TQ,R,N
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
  instance methods (14):
    - uniqueIdentifier  : Q16@0:8  imp=0x7ff80272d5e3
    - bufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff80272da71
    - gpuAddress  : Q16@0:8  imp=0x7ff80272d664
    - gpuHandle  : Q16@0:8  imp=0x7ff80272d60e
    - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff80272d639
    - resourceIndex  : Q16@0:8  imp=0x7ff80272d5b8
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80272d7a9
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff80272d806
    - setFunction:atIndex:  : v32@0:8@16Q24  imp=0x7ff80272d68f
    - setFunctions:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80272d6e6
    - setValue:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80272d8d2
    - setValue:withRange:  : v40@0:8Q16{_NSRange=QQ}24  imp=0x7ff80272d912
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80272d957
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80272d9ae

# Protocols

## MTLAccelerationStructure
  required_instance (2):
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff8028159a0
      - size  : Q16@0:8  imp=0x7ff8028159ac
  property size : TQ,R,N
  property gpuResourceID : T{MTLResourceID=Q},R

## MTLAccelerationStructureCommandEncoder
  required_instance (14):
      - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ff8028159c0
      - buildAccelerationStructure:descriptor:scratchBuffer:scratchBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff8028159cc
      - copyAccelerationStructure:toAccelerationStructure:  : v32@0:8@16@24  imp=0x7ff8028159d8
      - copyAndCompactAccelerationStructure:toAccelerationStructure:  : v32@0:8@16@24  imp=0x7ff8028159e4
      - refitAccelerationStructure:descriptor:destination:scratchBuffer:scratchBufferOffset:  : v56@0:8@16@24@32@40Q48  imp=0x7ff8028159f0
      - refitAccelerationStructure:descriptor:destination:scratchBuffer:scratchBufferOffset:options:  : v64@0:8@16@24@32@40Q48Q56  imp=0x7ff8028159fc
      - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ff802815a08
      - updateFence:  : v24@0:8@16  imp=0x7ff802815a14
      - useHeap:  : v24@0:8@16  imp=0x7ff802815a20
      - useResource:usage:  : v32@0:8@16Q24  imp=0x7ff802815a2c
      - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ff802815a38
      - waitForFence:  : v24@0:8@16  imp=0x7ff802815a44
      - writeCompactedAccelerationStructureSize:toBuffer:offset:  : v40@0:8@16@24Q32  imp=0x7ff802815a50
      - writeCompactedAccelerationStructureSize:toBuffer:offset:sizeDataType:  : v48@0:8@16@24Q32Q40  imp=0x7ff802815a5c

## MTLAccelerationStructureCommandEncoderSPI
  required_instance (12):
      - serializeAccelerationStructure:toBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff802815a70
      - deserializeAccelerationStructure:fromBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff802815a7c
      - deserializeAccelerationStructure:primitiveAccelerationStructures:fromBuffer:serializedBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff802815a88
      - deserializeInstanceAccelerationStructure:primitiveAccelerationStructures:fromBuffer:serializedBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff802815a94
      - deserializePrimitiveAccelerationStructure:fromBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff802815aa0
      - serializeInstanceAccelerationStructure:primitiveAccelerationStructures:toBuffer:serializedBufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff802815aac
      - serializePrimitiveAccelerationStructure:toBuffer:serializedBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff802815ab8
      - writeDeserializedAccelerationStructureSize:serializedOffset:toBuffer:sizeBufferOffset:  : v48@0:8@16Q24@32Q40  imp=0x7ff802815ac4
      - writeDeserializedPrimitiveAccelerationStructureSizes:serializedOffset:toBuffer:sizesBufferOffset:  : v48@0:8@16Q24@32Q40  imp=0x7ff802815ad0
      - writeGeometryOfAccelerationStructure:toBuffer:geometryBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff802815adc
      - writeGeometrySizeOfAccelerationStructure:toBuffer:sizeBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff802815ae8
      - writeSerializedAccelerationStructureSize:toBuffer:sizeBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff802815af4
  optional_instance (8):
      - deserializeInstanceAccelerationStructure:primitiveAccelerationStructures:fromBuffer:serializedBufferOffset:withDescriptor:  : v56@0:8@16@24@32Q40@48  imp=0x7ff80281a578
      - deserializePrimitiveAccelerationStructure:fromBuffer:serializedBufferOffset:withDescriptor:  : v48@0:8@16@24Q32@40  imp=0x7ff80281a584
      - writeAccelerationStructureSerializationData:toBuffer:offset:  : v40@0:8@16@24Q32  imp=0x7ff80281a590
      - writeAccelerationStructureTraversalDepth:toBuffer:offset:  : v40@0:8@16@24Q32  imp=0x7ff80281a59c
      - writeGenericBVHStructureOfAccelerationStructure:headerBuffer:headerBufferOffset:innerNodeBuffer:innerNodeBufferOffset:leafNodeBuffer:leafNodeBufferOffset:primitiveBuffer:primitiveBufferOffset:geometryBuffer:geometryOffset:instanceTransformBuffer:instanceTransformOffset:  : v120@0:8@16@24Q32@40Q48@56Q64@72Q80@88Q96@104Q112  imp=0x7ff80281a5a8
      - writeGenericBVHStructureOfAccelerationStructure:into:  : c32@0:8@16@24  imp=0x7ff80281a5b4
      - writeGenericBVHStructureSizesOfAccelerationStructure:into:  : c32@0:8@16@24  imp=0x7ff80281a5c0
      - writeGenericBVHStructureSizesOfAccelerationStructure:toBuffer:sizesBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff80281a5cc

## MTLAccelerationStructureSPI
  required_instance (6):
      - uniqueIdentifier  : Q16@0:8  imp=0x7ff802815b08
      - accelerationStructureUniqueIdentifier  : Q16@0:8  imp=0x7ff802815b14
      - buffer  : @16@0:8  imp=0x7ff802815b20
      - bufferOffset  : Q16@0:8  imp=0x7ff802815b2c
      - gpuHandle  : Q16@0:8  imp=0x7ff802815b38
      - resourceIndex  : Q16@0:8  imp=0x7ff802815b44
  optional_instance (2):
      - descriptor  : @16@0:8  imp=0x7ff80281a5e0
      - setDescriptor:  : v24@0:8@16  imp=0x7ff80281a5ec
  property uniqueIdentifier : TQ,R,N
  property accelerationStructureUniqueIdentifier : TQ,R,N
  property buffer : T@"<MTLBuffer>",R,N
  property bufferOffset : TQ,R,N
  property descriptor : T@"MTLAccelerationStructureDescriptor",?,&,N
  property resourceIndex : TQ,R,N
  property gpuHandle : TQ,R

## MTLAllocation
  required_instance (1):
      - allocatedSize  : Q16@0:8  imp=0x7ff802815b58
  property allocatedSize : TQ,R

## MTLArgumentEncoder
  required_instance (26):
      - setRenderPipelineState:atIndex:  : v32@0:8@16Q24  imp=0x7ff802815b70
      - alignment  : Q16@0:8  imp=0x7ff802815b7c
      - constantDataAtIndex:  : ^v24@0:8Q16  imp=0x7ff802815b88
      - device  : @16@0:8  imp=0x7ff802815b94
      - encodedLength  : Q16@0:8  imp=0x7ff802815ba0
      - label  : @16@0:8  imp=0x7ff802815bac
      - newArgumentEncoderForBufferAtIndex:  : @24@0:8Q16  imp=0x7ff802815bb8
      - setAccelerationStructure:atIndex:  : v32@0:8@16Q24  imp=0x7ff802815bc4
      - setArgumentBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff802815bd0
      - setArgumentBuffer:startOffset:arrayElement:  : v40@0:8@16Q24Q32  imp=0x7ff802815bdc
      - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802815be8
      - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff802815bf4
      - setComputePipelineState:atIndex:  : v32@0:8@16Q24  imp=0x7ff802815c00
      - setComputePipelineStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802815c0c
      - setIndirectCommandBuffer:atIndex:  : v32@0:8@16Q24  imp=0x7ff802815c18
      - setIndirectCommandBuffers:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802815c24
      - setIntersectionFunctionTable:atIndex:  : v32@0:8@16Q24  imp=0x7ff802815c30
      - setIntersectionFunctionTables:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802815c3c
      - setLabel:  : v24@0:8@16  imp=0x7ff802815c48
      - setRenderPipelineStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802815c54
      - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff802815c60
      - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802815c6c
      - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff802815c78
      - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802815c84
      - setVisibleFunctionTable:atIndex:  : v32@0:8@16Q24  imp=0x7ff802815c90
      - setVisibleFunctionTables:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802815c9c
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property encodedLength : TQ,R
  property alignment : TQ,R

## MTLArgumentEncoderSPI
  required_instance (1):
      - layout  : @16@0:8  imp=0x7ff802815cb0
  property layout : T@"_MTLIndirectArgumentBufferLayout",R,N

## MTLBinaryArchive
  required_instance (10):
      - addLibraryWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff802815cc8
      - addComputePipelineFunctionsWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff802815cd4
      - addFunctionWithDescriptor:library:error:  : c40@0:8@16@24^@32  imp=0x7ff802815ce0
      - addMeshRenderPipelineFunctionsWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff802815cec
      - addRenderPipelineFunctionsWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff802815cf8
      - addTileRenderPipelineFunctionsWithDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff802815d04
      - device  : @16@0:8  imp=0x7ff802815d10
      - label  : @16@0:8  imp=0x7ff802815d1c
      - serializeToURL:error:  : c32@0:8@16^@24  imp=0x7ff802815d28
      - setLabel:  : v24@0:8@16  imp=0x7ff802815d34
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R

## MTLBinaryArchiveSPI
  required_instance (17):
      - keys  : @16@0:8  imp=0x7ff802815d48
      - options  : Q16@0:8  imp=0x7ff802815d54
      - storeComputePipelineDescriptor:  : c24@0:8@16  imp=0x7ff802815d60
      - addComputePipelineFunctionsWithDescriptor:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff802815d6c
      - addMeshRenderPipelineFunctionsWithDescriptor:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff802815d78
      - addRenderPipelineFunctionsWithDescriptor:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff802815d84
      - addTileRenderPipelineFunctionsWithDescriptor:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff802815d90
      - archiveFunctionIds  : @16@0:8  imp=0x7ff802815d9c
      - enumerateArchivesFromBackingFile:  : c24@0:8@?16  imp=0x7ff802815da8
      - enumerateArchivesFromPipelineCollection:  : c24@0:8@?16  imp=0x7ff802815db4
      - formattedDescription:  : @24@0:8Q16  imp=0x7ff802815dc0
      - pipelineCollection  : ^{MTLPipelineCollection=}16@0:8  imp=0x7ff802815dcc
      - recompileToArchiveWithURL:error:  : c32@0:8@16^@24  imp=0x7ff802815dd8
      - serializeToURL:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff802815de4
      - storeMeshRenderPipelineDescriptor:  : c24@0:8@16  imp=0x7ff802815df0
      - storeRenderPipelineDescriptor:  : c24@0:8@16  imp=0x7ff802815dfc
      - storeTileRenderPipelineDescriptor:  : c24@0:8@16  imp=0x7ff802815e08
  property options : TQ,R
  property keys : T@"NSArray",R

## MTLBlitCommandEncoder
  required_instance (23):
      - synchronizeTexture:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ff802815e20
      - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v120@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96  imp=0x7ff802815e2c
      - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:options:  : v128@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96Q120  imp=0x7ff802815e38
      - copyFromBuffer:sourceOffset:toBuffer:destinationOffset:size:  : v56@0:8@16Q24@32Q40Q48  imp=0x7ff802815e44
      - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:  : v120@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112  imp=0x7ff802815e50
      - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:options:  : v128@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112Q120  imp=0x7ff802815e5c
      - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v136@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112  imp=0x7ff802815e68
      - copyFromTexture:sourceSlice:sourceLevel:toTexture:destinationSlice:destinationLevel:sliceCount:levelCount:  : v80@0:8@16Q24Q32@40Q48Q56Q64Q72  imp=0x7ff802815e74
      - copyFromTexture:toTexture:  : v32@0:8@16@24  imp=0x7ff802815e80
      - copyIndirectCommandBuffer:sourceRange:destination:destinationIndex:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ff802815e8c
      - fillBuffer:range:value:  : v44@0:8@16{_NSRange=QQ}24C40  imp=0x7ff802815e98
      - generateMipmapsForTexture:  : v24@0:8@16  imp=0x7ff802815ea4
      - optimizeContentsForCPUAccess:  : v24@0:8@16  imp=0x7ff802815eb0
      - optimizeContentsForCPUAccess:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ff802815ebc
      - optimizeContentsForGPUAccess:  : v24@0:8@16  imp=0x7ff802815ec8
      - optimizeContentsForGPUAccess:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ff802815ed4
      - optimizeIndirectCommandBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff802815ee0
      - resetCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff802815eec
      - resolveCounters:inRange:destinationBuffer:destinationOffset:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ff802815ef8
      - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ff802815f04
      - synchronizeResource:  : v24@0:8@16  imp=0x7ff802815f10
      - updateFence:  : v24@0:8@16  imp=0x7ff802815f1c
      - waitForFence:  : v24@0:8@16  imp=0x7ff802815f28
  optional_instance (2):
      - getTextureAccessCounters:region:mipLevel:slice:resetCounters:countersBuffer:countersBufferOffset:  : v108@0:8@16{?={?=QQQ}{?=QQQ}}24Q72Q80c88@92Q100  imp=0x7ff80281a600
      - resetTextureAccessCounters:region:mipLevel:slice:  : v88@0:8@16{?={?=QQQ}{?=QQQ}}24Q72Q80  imp=0x7ff80281a60c

## MTLBlitCommandEncoderSPI
  required_instance (7):
      - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:options:  : v144@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112Q136  imp=0x7ff802815f40
      - fillBuffer:range:pattern4:  : v44@0:8@16{_NSRange=QQ}24I40  imp=0x7ff802815f4c
      - fillTexture:level:slice:region:bytes:length:  : v104@0:8@16Q24Q32{?={?=QQQ}{?=QQQ}}40r^v88Q96  imp=0x7ff802815f58
      - fillTexture:level:slice:region:color:  : v120@0:8@16Q24Q32{?={?=QQQ}{?=QQQ}}40{?=dddd}88  imp=0x7ff802815f64
      - fillTexture:level:slice:region:color:pixelFormat:  : v128@0:8@16Q24Q32{?={?=QQQ}{?=QQQ}}40{?=dddd}88Q120  imp=0x7ff802815f70
      - invalidateCompressedTexture:  : v24@0:8@16  imp=0x7ff802815f7c
      - invalidateCompressedTexture:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ff802815f88

## MTLBuffer
  required_instance (9):
      - length  : Q16@0:8  imp=0x7ff802815fa0
      - didModifyRange:  : v32@0:8{_NSRange=QQ}16  imp=0x7ff802815fac
      - addDebugMarker:range:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff802815fb8
      - contents  : ^v16@0:8  imp=0x7ff802815fc4
      - gpuAddress  : Q16@0:8  imp=0x7ff802815fd0
      - newRemoteBufferViewForDevice:  : @24@0:8@16  imp=0x7ff802815fdc
      - newTextureWithDescriptor:offset:bytesPerRow:  : @40@0:8@16Q24Q32  imp=0x7ff802815fe8
      - remoteStorageBuffer  : @16@0:8  imp=0x7ff802815ff4
      - removeAllDebugMarkers  : v16@0:8  imp=0x7ff802816000
  property length : TQ,R
  property remoteStorageBuffer : T@"<MTLBuffer>",R
  property gpuAddress : TQ,R

## MTLBufferSPI
  required_instance (5):
      - didModifyRange:  : v32@0:8{_NSRange=QQ}16  imp=0x7ff802816018
      - _aneIOSurface  : ^{__IOSurface=}16@0:8  imp=0x7ff802816024
      - iosurface  : ^{__IOSurface=}16@0:8  imp=0x7ff802816030
      - newLinearTextureWithDescriptor:offset:bytesPerRow:bytesPerImage:  : @48@0:8@16Q24Q32Q40  imp=0x7ff80281603c
      - newTiledTextureWithDescriptor:offset:bytesPerRow:  : @40@0:8@16Q24Q32  imp=0x7ff802816048
  optional_instance (8):
      - detachBacking  : c16@0:8  imp=0x7ff80281a620
      - parentGPUAddress  : Q16@0:8  imp=0x7ff80281a62c
      - parentGPUSize  : Q16@0:8  imp=0x7ff80281a638
      - replaceBackingWithBytesNoCopy:length:deallocator:  : c40@0:8^v16Q24@?32  imp=0x7ff80281a644
      - replaceBackingWithRanges:readOnly:  : c28@0:8@16c24  imp=0x7ff80281a650
      - resourceIndex  : Q16@0:8  imp=0x7ff80281a65c
      - setParentGPUAddress:  : v24@0:8Q16  imp=0x7ff80281a668
      - setParentGPUSize:  : v24@0:8Q16  imp=0x7ff80281a674
  property iosurface : T^{__IOSurface=},R
  property resourceIndex : TQ,?,R,N
  property parentGPUAddress : TQ,?,N
  property parentGPUSize : TQ,?,N

## MTLCommandBuffer
  required_instance (39):
      - error  : @16@0:8  imp=0x7ff802816060
      - GPUStartTime  : d16@0:8  imp=0x7ff80281606c
      - enqueue  : v16@0:8  imp=0x7ff802816078
      - kernelStartTime  : d16@0:8  imp=0x7ff802816084
      - pushDebugGroup:  : v24@0:8@16  imp=0x7ff802816090
      - GPUEndTime  : d16@0:8  imp=0x7ff80281609c
      - accelerationStructureCommandEncoder  : @16@0:8  imp=0x7ff8028160a8
      - accelerationStructureCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff8028160b4
      - addCompletedHandler:  : v24@0:8@?16  imp=0x7ff8028160c0
      - addScheduledHandler:  : v24@0:8@?16  imp=0x7ff8028160cc
      - blitCommandEncoder  : @16@0:8  imp=0x7ff8028160d8
      - blitCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff8028160e4
      - commandQueue  : @16@0:8  imp=0x7ff8028160f0
      - commit  : v16@0:8  imp=0x7ff8028160fc
      - computeCommandEncoder  : @16@0:8  imp=0x7ff802816108
      - computeCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff802816114
      - computeCommandEncoderWithDispatchType:  : @24@0:8Q16  imp=0x7ff802816120
      - device  : @16@0:8  imp=0x7ff80281612c
      - encodeSignalEvent:value:  : v32@0:8@16Q24  imp=0x7ff802816138
      - encodeWaitForEvent:value:  : v32@0:8@16Q24  imp=0x7ff802816144
      - errorOptions  : Q16@0:8  imp=0x7ff802816150
      - kernelEndTime  : d16@0:8  imp=0x7ff80281615c
      - label  : @16@0:8  imp=0x7ff802816168
      - logs  : @16@0:8  imp=0x7ff802816174
      - parallelRenderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff802816180
      - popDebugGroup  : v16@0:8  imp=0x7ff80281618c
      - presentDrawable:  : v24@0:8@16  imp=0x7ff802816198
      - presentDrawable:afterMinimumDuration:  : v32@0:8@16d24  imp=0x7ff8028161a4
      - presentDrawable:atTime:  : v32@0:8@16d24  imp=0x7ff8028161b0
      - renderCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff8028161bc
      - resourceStateCommandEncoder  : @16@0:8  imp=0x7ff8028161c8
      - resourceStateCommandEncoderWithDescriptor:  : @24@0:8@16  imp=0x7ff8028161d4
      - retainedReferences  : c16@0:8  imp=0x7ff8028161e0
      - setLabel:  : v24@0:8@16  imp=0x7ff8028161ec
      - status  : Q16@0:8  imp=0x7ff8028161f8
      - useResidencySet:  : v24@0:8@16  imp=0x7ff802816204
      - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff802816210
      - waitUntilCompleted  : v16@0:8  imp=0x7ff80281621c
      - waitUntilScheduled  : v16@0:8  imp=0x7ff802816228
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
      - deadlineProfile  : @16@0:8  imp=0x7ff802816240
      - addPurgedHeap:  : v24@0:8@16  imp=0x7ff80281624c
      - addPurgedResource:  : v24@0:8@16  imp=0x7ff802816258
      - commitAndWaitUntilSubmittedWithDeadline:  : c24@0:8Q16  imp=0x7ff802816264
      - commitWithDeadline:  : v24@0:8Q16  imp=0x7ff802816270
      - encodeConditionalAbortEvent:  : v24@0:8@16  imp=0x7ff80281627c
      - encodeDashboardFinalizeForResourceGroup:dashboard:value:forIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff802816288
      - encodeDashboardFinalizeForResourceGroup:dashboard:values:indices:count:  : v56@0:8@16Q24r^Q32r^Q40Q48  imp=0x7ff802816294
      - encodeDashboardTagForResourceGroup:  : v24@0:8@16  imp=0x7ff8028162a0
      - encodeSignalEvent:value:agentMask:  : v40@0:8@16Q24Q32  imp=0x7ff8028162ac
      - isProfilingEnabled  : c16@0:8  imp=0x7ff8028162b8
      - presentDrawable:options:  : v32@0:8@16@24  imp=0x7ff8028162c4
      - profilingResults  : @16@0:8  imp=0x7ff8028162d0
      - setLogs:  : v24@0:8@16  imp=0x7ff8028162dc
      - setProfilingEnabled:  : v20@0:8c16  imp=0x7ff8028162e8
      - setResponsibleTaskIDs:count:  : v28@0:8r^I16I24  imp=0x7ff8028162f4
      - setSharedIndirectionTable:  : v20@0:8c16  imp=0x7ff802816300
      - sharedIndirectionTable  : c16@0:8  imp=0x7ff80281630c
      - userDictionary  : @16@0:8  imp=0x7ff802816318
  optional_instance (32):
      - GPUStartTime  : d16@0:8  imp=0x7ff80281a688
      - kernelStartTime  : d16@0:8  imp=0x7ff80281a694
      - setPrivateData:  : v24@0:8@16  imp=0x7ff80281a6a0
      - GPUEndTime  : d16@0:8  imp=0x7ff80281a6ac
      - doCorruptCBSPI:  : v20@0:8i16  imp=0x7ff80281a6b8
      - commitAndHold  : v16@0:8  imp=0x7ff80281a6c4
      - commitAndWaitUntilSubmitted  : c16@0:8  imp=0x7ff80281a6d0
      - computeCommandEncoderWithDispatchType:substreamCount:  : @28@0:8Q16I24  imp=0x7ff80281a6dc
      - configWithCommandBufferDescriptor:  : v24@0:8@16  imp=0x7ff80281a6e8
      - debugBufferContentsWithLength:  : ^v24@0:8^Q16  imp=0x7ff80281a6f4
      - debugCommandEncoder  : @16@0:8  imp=0x7ff80281a700
      - dropResourceGroups:count:  : v32@0:8r^@16Q24  imp=0x7ff80281a70c
      - encodeCacheHintFinalize:resourceGroups:count:  : v40@0:8Q16r^@24Q32  imp=0x7ff80281a718
      - encodeCacheHintTag:resourceGroups:count:  : v40@0:8Q16r^@24Q32  imp=0x7ff80281a724
      - encodeSignalEventScheduled:value:  : v32@0:8@16Q24  imp=0x7ff80281a730
      - encodeWaitForEvent:value:timeout:  : v36@0:8@16Q24I32  imp=0x7ff80281a73c
      - getListIndex  : Q16@0:8  imp=0x7ff80281a748
      - globalTraceObjectID  : Q16@0:8  imp=0x7ff80281a754
      - kernelEndTime  : d16@0:8  imp=0x7ff80281a760
      - privateData  : @16@0:8  imp=0x7ff80281a76c
      - privateDataOffset  : Q16@0:8  imp=0x7ff80281a778
      - privateLoggingBuffer  : @16@0:8  imp=0x7ff80281a784
      - protectionOptions  : Q16@0:8  imp=0x7ff80281a790
      - sampledComputeCommandEncoderWithDescriptor:programInfoBuffer:capacity:  : @40@0:8@16^(?={?=b8b24IQQ}{?=b8b24IQQ})24Q32  imp=0x7ff80281a79c
      - sampledComputeCommandEncoderWithDispatchType:programInfoBuffer:capacity:  : @40@0:8Q16^(?={?=b8b24IQQ}{?=b8b24IQQ})24Q32  imp=0x7ff80281a7a8
      - sampledComputeCommandEncoderWithProgramInfoBuffer:capacity:  : @32@0:8^(?={?=b8b24IQQ}{?=b8b24IQQ})16Q24  imp=0x7ff80281a7b4
      - sampledRenderCommandEncoderWithDescriptor:programInfoBuffer:capacity:  : @40@0:8@16^(?={?=b8b24IQQ}{?=b8b24IQQ})24Q32  imp=0x7ff80281a7c0
      - setPrivateDataOffset:  : v24@0:8Q16  imp=0x7ff80281a7cc
      - setPrivateLoggingBuffer:  : v24@0:8@16  imp=0x7ff80281a7d8
      - setProtectionOptions:  : v24@0:8Q16  imp=0x7ff80281a7e4
      - setResourceGroups:count:  : v32@0:8r^@16Q24  imp=0x7ff80281a7f0
      - videoCommandEncoder  : @16@0:8  imp=0x7ff80281a7fc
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
      - pushDebugGroup:  : v24@0:8@16  imp=0x7ff802816330
      - device  : @16@0:8  imp=0x7ff80281633c
      - endEncoding  : v16@0:8  imp=0x7ff802816348
      - insertDebugSignpost:  : v24@0:8@16  imp=0x7ff802816354
      - label  : @16@0:8  imp=0x7ff802816360
      - popDebugGroup  : v16@0:8  imp=0x7ff80281636c
      - setLabel:  : v24@0:8@16  imp=0x7ff802816378
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C

## MTLCommandEncoderSPI
  required_instance (1):
      - endEncodingAndRetrieveProgramAddressTable  : @16@0:8  imp=0x7ff802816390

## MTLCommandQueue
  required_instance (11):
      - addResidencySet:  : v24@0:8@16  imp=0x7ff8028163a8
      - addResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff8028163b4
      - commandBuffer  : @16@0:8  imp=0x7ff8028163c0
      - commandBufferWithDescriptor:  : @24@0:8@16  imp=0x7ff8028163cc
      - commandBufferWithUnretainedReferences  : @16@0:8  imp=0x7ff8028163d8
      - device  : @16@0:8  imp=0x7ff8028163e4
      - insertDebugCaptureBoundary  : v16@0:8  imp=0x7ff8028163f0
      - label  : @16@0:8  imp=0x7ff8028163fc
      - removeResidencySet:  : v24@0:8@16  imp=0x7ff802816408
      - removeResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff802816414
      - setLabel:  : v24@0:8@16  imp=0x7ff802816420
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R

## MTLCommandQueueSPI
  required_instance (25):
      - finish  : v16@0:8  imp=0x7ff802816438
      - completionQueue  : @16@0:8  imp=0x7ff802816444
      - disableCrossQueueHazardTracking  : c16@0:8  imp=0x7ff802816450
      - setGPUPriority:  : c24@0:8Q16  imp=0x7ff80281645c
      - backgroundTrackingPID  : i16@0:8  imp=0x7ff802816468
      - commitQueue  : @16@0:8  imp=0x7ff802816474
      - commitSynchronously  : c16@0:8  imp=0x7ff802816480
      - commitsWithQoS  : c16@0:8  imp=0x7ff80281648c
      - executionEnabled  : c16@0:8  imp=0x7ff802816498
      - getBackgroundGPUPriority  : Q16@0:8  imp=0x7ff8028164a4
      - getGPUPriority  : Q16@0:8  imp=0x7ff8028164b0
      - isOpenGLQueue  : c16@0:8  imp=0x7ff8028164bc
      - isProfilingEnabled  : c16@0:8  imp=0x7ff8028164c8
      - maxCommandBufferCount  : Q16@0:8  imp=0x7ff8028164d4
      - qosLevel  : Q16@0:8  imp=0x7ff8028164e0
      - setBackgroundGPUPriority:  : c24@0:8Q16  imp=0x7ff8028164ec
      - setBackgroundGPUPriority:offset:  : c28@0:8Q16S24  imp=0x7ff8028164f8
      - setBackgroundTrackingPID:  : v20@0:8i16  imp=0x7ff802816504
      - setCompletionQueue:  : v24@0:8@16  imp=0x7ff802816510
      - setExecutionEnabled:  : v20@0:8c16  imp=0x7ff80281651c
      - setGPUPriority:offset:  : c28@0:8Q16S24  imp=0x7ff802816528
      - setProfilingEnabled:  : v20@0:8c16  imp=0x7ff802816534
      - setSkipRender:  : v20@0:8c16  imp=0x7ff802816540
      - setSubmissionQueue:  : v24@0:8@16  imp=0x7ff80281654c
      - skipRender  : c16@0:8  imp=0x7ff802816558
  optional_instance (22):
      - StatOptions  : Q16@0:8  imp=0x7ff80281a810
      - setCounterInfo:  : v24@0:8@16  imp=0x7ff80281a81c
      - setStatOptions:  : v24@0:8Q16  imp=0x7ff80281a828
      - StatLocations  : Q16@0:8  imp=0x7ff80281a834
      - setStatEnabled:  : v20@0:8c16  imp=0x7ff80281a840
      - addPerfSampleHandler:  : v24@0:8@?16  imp=0x7ff80281a84c
      - availableCounters  : @16@0:8  imp=0x7ff80281a858
      - availableCountersAndDict  : @16@0:8  imp=0x7ff80281a864
      - counterInfo  : @16@0:8  imp=0x7ff80281a870
      - dispatchAvailableCompletionNotifications  : v16@0:8  imp=0x7ff80281a87c
      - getRequestedCounters  : @16@0:8  imp=0x7ff80281a888
      - getStatLocations  : Q16@0:8  imp=0x7ff80281a894
      - getStatOptions  : Q16@0:8  imp=0x7ff80281a8a0
      - isStatEnabled  : c16@0:8  imp=0x7ff80281a8ac
      - numInternalSampleCounters  : Q16@0:8  imp=0x7ff80281a8b8
      - numRequestedCounters  : Q16@0:8  imp=0x7ff80281a8c4
      - requestCounters:  : i24@0:8@16  imp=0x7ff80281a8d0
      - requestCounters:withIndex:  : i32@0:8@16Q24  imp=0x7ff80281a8dc
      - setNumInternalSampleCounters:  : v24@0:8Q16  imp=0x7ff80281a8e8
      - setNumRequestedCounters:  : v24@0:8Q16  imp=0x7ff80281a8f4
      - setStatLocations:  : v24@0:8Q16  imp=0x7ff80281a900
      - subdivideCounterList:  : @24@0:8@16  imp=0x7ff80281a90c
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
      - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ff802816570
      - dispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ff80281657c
      - dispatchThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerThreadgroup:  : v56@0:8@16Q24{?=QQQ}32  imp=0x7ff802816588
      - dispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ff802816594
      - dispatchType  : Q16@0:8  imp=0x7ff8028165a0
      - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff8028165ac
      - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff8028165b8
      - memoryBarrierWithResources:count:  : v32@0:8r^@16Q24  imp=0x7ff8028165c4
      - memoryBarrierWithScope:  : v24@0:8Q16  imp=0x7ff8028165d0
      - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ff8028165dc
      - setAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8028165e8
      - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8028165f4
      - setBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff802816600
      - setBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80281660c
      - setBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ff802816618
      - setBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ff802816624
      - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff802816630
      - setBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff80281663c
      - setBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ff802816648
      - setComputePipelineState:  : v24@0:8@16  imp=0x7ff802816654
      - setImageblockWidth:height:  : v32@0:8Q16Q24  imp=0x7ff802816660
      - setIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80281666c
      - setIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802816678
      - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff802816684
      - setSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ff802816690
      - setSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ff80281669c
      - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8028166a8
      - setStageInRegion:  : v64@0:8{?={?=QQQ}{?=QQQ}}16  imp=0x7ff8028166b4
      - setStageInRegionWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ff8028166c0
      - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff8028166cc
      - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8028166d8
      - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ff8028166e4
      - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8028166f0
      - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8028166fc
      - updateFence:  : v24@0:8@16  imp=0x7ff802816708
      - useHeap:  : v24@0:8@16  imp=0x7ff802816714
      - useResource:usage:  : v32@0:8@16Q24  imp=0x7ff802816720
      - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ff80281672c
      - waitForFence:  : v24@0:8@16  imp=0x7ff802816738
  property dispatchType : TQ,R

## MTLComputeCommandEncoderSPI
  required_instance (6):
      - setThreadgroupDistributionMode:  : v24@0:8q16  imp=0x7ff802816750
      - newKernelDebugInfo  : @16@0:8  imp=0x7ff80281675c
      - setThreadgroupDistributionModeWithClusterGroupIndex:  : v20@0:8I16  imp=0x7ff802816768
      - setThreadgroupPackingDisabled:  : v20@0:8c16  imp=0x7ff802816774
      - useResidencySet:  : v24@0:8@16  imp=0x7ff802816780
      - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff80281678c
  optional_instance (19):
      - encodeStartElse  : v16@0:8  imp=0x7ff80281a920
      - signalProgress:  : v20@0:8I16  imp=0x7ff80281a92c
      - beginVirtualSubstream  : v16@0:8  imp=0x7ff80281a938
      - dispatchThreadsWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ff80281a944
      - enableNullBufferBinds:  : v20@0:8c16  imp=0x7ff80281a950
      - encodeEndDoWhile:offset:comparison:referenceValue:  : c44@0:8@16Q24Q32I40  imp=0x7ff80281a95c
      - encodeEndIf  : c16@0:8  imp=0x7ff80281a968
      - encodeEndWhile  : c16@0:8  imp=0x7ff80281a974
      - encodeStartDoWhile  : v16@0:8  imp=0x7ff80281a980
      - encodeStartIf:offset:comparison:referenceValue:  : v44@0:8@16Q24Q32I40  imp=0x7ff80281a98c
      - encodeStartWhile:offset:comparison:referenceValue:  : v44@0:8@16Q24Q32I40  imp=0x7ff80281a998
      - endVirtualSubstream  : v16@0:8  imp=0x7ff80281a9a4
      - insertCompressedTextureReinterpretationFlush  : v16@0:8  imp=0x7ff80281a9b0
      - insertUncompressedToCompressedFlush  : v16@0:8  imp=0x7ff80281a9bc
      - nextVirtualSubstream  : Q16@0:8  imp=0x7ff80281a9c8
      - setSubstream:  : v20@0:8I16  imp=0x7ff80281a9d4
      - useResourceGroup:usage:  : v32@0:8@16Q24  imp=0x7ff80281a9e0
      - waitForProgress:  : v20@0:8I16  imp=0x7ff80281a9ec
      - waitForVirtualSubstream:  : v24@0:8Q16  imp=0x7ff80281a9f8

## MTLComputePipelineState
  required_instance (13):
      - device  : @16@0:8  imp=0x7ff8028167a0
      - functionHandleWithFunction:  : @24@0:8@16  imp=0x7ff8028167ac
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff8028167b8
      - imageblockMemoryLengthForDimensions:  : Q40@0:8{?=QQQ}16  imp=0x7ff8028167c4
      - label  : @16@0:8  imp=0x7ff8028167d0
      - maxTotalThreadsPerThreadgroup  : Q16@0:8  imp=0x7ff8028167dc
      - newComputePipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ff8028167e8
      - newIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff8028167f4
      - newVisibleFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff802816800
      - shaderValidation  : q16@0:8  imp=0x7ff80281680c
      - staticThreadgroupMemoryLength  : Q16@0:8  imp=0x7ff802816818
      - supportIndirectCommandBuffers  : c16@0:8  imp=0x7ff802816824
      - threadExecutionWidth  : Q16@0:8  imp=0x7ff802816830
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
      - uniqueIdentifier  : Q16@0:8  imp=0x7ff802816848
      - allocatedSize  : Q16@0:8  imp=0x7ff802816854
      - debugInstrumentationData  : @16@0:8  imp=0x7ff802816860
      - getComputeKernelTelemetryID  : I16@0:8  imp=0x7ff80281686c
      - gpuHandle  : Q16@0:8  imp=0x7ff802816878
      - shaderValidationState  : q16@0:8  imp=0x7ff802816884
      - staticThreadgroupMemoryLength  : Q16@0:8  imp=0x7ff802816890
      - textureWriteRoundingMode  : q16@0:8  imp=0x7ff80281689c
  optional_instance (2):
      - gpuAddress  : Q16@0:8  imp=0x7ff80281aa10
      - resourceIndex  : Q16@0:8  imp=0x7ff80281aa1c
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
      - device  : @16@0:8  imp=0x7ff8028168b0
      - label  : @16@0:8  imp=0x7ff8028168bc
      - resolveCounterRange:  : @32@0:8{_NSRange=QQ}16  imp=0x7ff8028168c8
      - sampleCount  : Q16@0:8  imp=0x7ff8028168d4
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",R
  property sampleCount : TQ,R

## MTLDeadlineProfile

## MTLDebugResourcePurgeable
  required_instance (4):
      - purgeableStateValidForRendering  : c16@0:8  imp=0x7ff8028168e8
      - label  : @16@0:8  imp=0x7ff8028168f4
      - lockPurgeableState  : v16@0:8  imp=0x7ff802816900
      - unlockPurgeableState  : v16@0:8  imp=0x7ff80281690c

## MTLDepthStencilState
  required_instance (2):
      - device  : @16@0:8  imp=0x7ff802816920
      - label  : @16@0:8  imp=0x7ff80281692c
  property label : T@"NSString",R
  property device : T@"<MTLDevice>",R

## MTLDepthStencilStateSPI
  required_instance (4):
      - readsDepth  : c16@0:8  imp=0x7ff802816940
      - readsStencil  : c16@0:8  imp=0x7ff80281694c
      - writesDepth  : c16@0:8  imp=0x7ff802816958
      - writesStencil  : c16@0:8  imp=0x7ff802816964
  property readsDepth : Tc,R
  property writesDepth : Tc,R
  property readsStencil : Tc,R
  property writesStencil : Tc,R

## MTLDevice
  required_instance (118):
      - name  : @16@0:8  imp=0x7ff802816978
      - maxBufferLength  : Q16@0:8  imp=0x7ff802816984
      - newCommandQueue  : @16@0:8  imp=0x7ff802816990
      - newIndirectCommandBufferWithDescriptor:maxCommandCount:options:  : @40@0:8@16Q24Q32  imp=0x7ff80281699c
      - newRenderPipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff8028169a8
      - supportsFamily:  : c24@0:8q16  imp=0x7ff8028169b4
      - maxTransferRate  : Q16@0:8  imp=0x7ff8028169c0
      - newComputePipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff8028169cc
      - newDynamicLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ff8028169d8
      - newSharedTextureWithDescriptor:  : @24@0:8@16  imp=0x7ff8028169e4
      - accelerationStructureSizesWithDescriptor:  : {?=QQQ}24@0:8@16  imp=0x7ff8028169f0
      - architecture  : @16@0:8  imp=0x7ff8028169fc
      - areBarycentricCoordsSupported  : c16@0:8  imp=0x7ff802816a08
      - areProgrammableSamplePositionsSupported  : c16@0:8  imp=0x7ff802816a14
      - areRasterOrderGroupsSupported  : c16@0:8  imp=0x7ff802816a20
      - argumentBuffersSupport  : Q16@0:8  imp=0x7ff802816a2c
      - counterSets  : @16@0:8  imp=0x7ff802816a38
      - currentAllocatedSize  : Q16@0:8  imp=0x7ff802816a44
      - getDefaultSamplePositions:count:  : v32@0:8^{?=ff}16Q24  imp=0x7ff802816a50
      - hasUnifiedMemory  : c16@0:8  imp=0x7ff802816a5c
      - heapAccelerationStructureSizeAndAlignWithDescriptor:  : {?=QQ}24@0:8@16  imp=0x7ff802816a68
      - heapAccelerationStructureSizeAndAlignWithSize:  : {?=QQ}24@0:8Q16  imp=0x7ff802816a74
      - heapBufferSizeAndAlignWithLength:options:  : {?=QQ}32@0:8Q16Q24  imp=0x7ff802816a80
      - heapTextureSizeAndAlignWithDescriptor:  : {?=QQ}24@0:8@16  imp=0x7ff802816a8c
      - isDepth24Stencil8PixelFormatSupported  : c16@0:8  imp=0x7ff802816a98
      - isHeadless  : c16@0:8  imp=0x7ff802816aa4
      - isLowPower  : c16@0:8  imp=0x7ff802816ab0
      - isRemovable  : c16@0:8  imp=0x7ff802816abc
      - location  : Q16@0:8  imp=0x7ff802816ac8
      - locationNumber  : Q16@0:8  imp=0x7ff802816ad4
      - maxArgumentBufferSamplerCount  : Q16@0:8  imp=0x7ff802816ae0
      - maxThreadgroupMemoryLength  : Q16@0:8  imp=0x7ff802816aec
      - maxThreadsPerThreadgroup  : {?=QQQ}16@0:8  imp=0x7ff802816af8
      - maximumConcurrentCompilationTaskCount  : Q16@0:8  imp=0x7ff802816b04
      - minimumLinearTextureAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ff802816b10
      - minimumTextureBufferAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ff802816b1c
      - newAccelerationStructureWithDescriptor:  : @24@0:8@16  imp=0x7ff802816b28
      - newAccelerationStructureWithSize:  : @24@0:8Q16  imp=0x7ff802816b34
      - newArgumentEncoderWithArguments:  : @24@0:8@16  imp=0x7ff802816b40
      - newArgumentEncoderWithBufferBinding:  : @24@0:8@16  imp=0x7ff802816b4c
      - newBinaryArchiveWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff802816b58
      - newBufferWithBytes:length:options:  : @40@0:8r^v16Q24Q32  imp=0x7ff802816b64
      - newBufferWithBytesNoCopy:length:options:deallocator:  : @48@0:8^v16Q24Q32@?40  imp=0x7ff802816b70
      - newBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ff802816b7c
      - newCommandQueueWithDescriptor:  : @24@0:8@16  imp=0x7ff802816b88
      - newCommandQueueWithMaxCommandBufferCount:  : @24@0:8Q16  imp=0x7ff802816b94
      - newComputePipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff802816ba0
      - newComputePipelineStateWithFunction:completionHandler:  : v32@0:8@16@?24  imp=0x7ff802816bac
      - newComputePipelineStateWithFunction:error:  : @32@0:8@16^@24  imp=0x7ff802816bb8
      - newComputePipelineStateWithFunction:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff802816bc4
      - newComputePipelineStateWithFunction:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff802816bd0
      - newCounterSampleBufferWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff802816bdc
      - newDefaultLibrary  : @16@0:8  imp=0x7ff802816be8
      - newDefaultLibraryWithBundle:error:  : @32@0:8@16^@24  imp=0x7ff802816bf4
      - newDepthStencilStateWithDescriptor:  : @24@0:8@16  imp=0x7ff802816c00
      - newDynamicLibrary:error:  : @32@0:8@16^@24  imp=0x7ff802816c0c
      - newEvent  : @16@0:8  imp=0x7ff802816c18
      - newFence  : @16@0:8  imp=0x7ff802816c24
      - newHeapWithDescriptor:  : @24@0:8@16  imp=0x7ff802816c30
      - newIOCommandQueueWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff802816c3c
      - newIOFileHandleWithURL:compressionMethod:error:  : @40@0:8@16q24^@32  imp=0x7ff802816c48
      - newIOFileHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ff802816c54
      - newIOHandleWithURL:compressionMethod:error:  : @40@0:8@16q24^@32  imp=0x7ff802816c60
      - newIOHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ff802816c6c
      - newLibraryWithData:error:  : @32@0:8@16^@24  imp=0x7ff802816c78
      - newLibraryWithFile:error:  : @32@0:8@16^@24  imp=0x7ff802816c84
      - newLibraryWithSource:options:completionHandler:  : v40@0:8@16@24@?32  imp=0x7ff802816c90
      - newLibraryWithSource:options:error:  : @40@0:8@16@24^@32  imp=0x7ff802816c9c
      - newLibraryWithStitchedDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff802816ca8
      - newLibraryWithStitchedDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff802816cb4
      - newLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ff802816cc0
      - newLogStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff802816ccc
      - newRasterizationRateMapWithDescriptor:  : @24@0:8@16  imp=0x7ff802816cd8
      - newRenderPipelineStateWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff802816ce4
      - newRenderPipelineStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff802816cf0
      - newRenderPipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff802816cfc
      - newRenderPipelineStateWithMeshDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff802816d08
      - newRenderPipelineStateWithMeshDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff802816d14
      - newRenderPipelineStateWithTileDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff802816d20
      - newRenderPipelineStateWithTileDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff802816d2c
      - newResidencySetWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff802816d38
      - newSamplerStateWithDescriptor:  : @24@0:8@16  imp=0x7ff802816d44
      - newSharedEvent  : @16@0:8  imp=0x7ff802816d50
      - newSharedEventWithHandle:  : @24@0:8@16  imp=0x7ff802816d5c
      - newSharedTextureWithHandle:  : @24@0:8@16  imp=0x7ff802816d68
      - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ff802816d74
      - newTextureWithDescriptor:iosurface:plane:  : @40@0:8@16^{__IOSurface=}24Q32  imp=0x7ff802816d80
      - peerCount  : I16@0:8  imp=0x7ff802816d8c
      - peerGroupID  : Q16@0:8  imp=0x7ff802816d98
      - peerIndex  : I16@0:8  imp=0x7ff802816da4
      - readWriteTextureSupport  : Q16@0:8  imp=0x7ff802816db0
      - recommendedMaxWorkingSetSize  : Q16@0:8  imp=0x7ff802816dbc
      - registryID  : Q16@0:8  imp=0x7ff802816dc8
      - sampleTimestamps:gpuTimestamp:  : v32@0:8^Q16^Q24  imp=0x7ff802816dd4
      - setShouldMaximizeConcurrentCompilation:  : v20@0:8c16  imp=0x7ff802816de0
      - shouldMaximizeConcurrentCompilation  : c16@0:8  imp=0x7ff802816dec
      - sparseTileSizeInBytes  : Q16@0:8  imp=0x7ff802816df8
      - sparseTileSizeInBytesForSparsePageSize:  : Q24@0:8q16  imp=0x7ff802816e04
      - sparseTileSizeWithTextureType:pixelFormat:sampleCount:  : {?=QQQ}40@0:8Q16Q24Q32  imp=0x7ff802816e10
      - sparseTileSizeWithTextureType:pixelFormat:sampleCount:sparsePageSize:  : {?=QQQ}48@0:8Q16Q24Q32q40  imp=0x7ff802816e1c
      - supports32BitFloatFiltering  : c16@0:8  imp=0x7ff802816e28
      - supports32BitMSAA  : c16@0:8  imp=0x7ff802816e34
      - supportsBCTextureCompression  : c16@0:8  imp=0x7ff802816e40
      - supportsCounterSampling:  : c24@0:8Q16  imp=0x7ff802816e4c
      - supportsDynamicLibraries  : c16@0:8  imp=0x7ff802816e58
      - supportsFeatureSet:  : c24@0:8Q16  imp=0x7ff802816e64
      - supportsFunctionPointers  : c16@0:8  imp=0x7ff802816e70
      - supportsFunctionPointersFromRender  : c16@0:8  imp=0x7ff802816e7c
      - supportsPrimitiveMotionBlur  : c16@0:8  imp=0x7ff802816e88
      - supportsPullModelInterpolation  : c16@0:8  imp=0x7ff802816e94
      - supportsQueryTextureLOD  : c16@0:8  imp=0x7ff802816ea0
      - supportsRasterizationRateMapWithLayerCount:  : c24@0:8Q16  imp=0x7ff802816eac
      - supportsRaytracing  : c16@0:8  imp=0x7ff802816eb8
      - supportsRaytracingFromRender  : c16@0:8  imp=0x7ff802816ec4
      - supportsRenderDynamicLibraries  : c16@0:8  imp=0x7ff802816ed0
      - supportsShaderBarycentricCoordinates  : c16@0:8  imp=0x7ff802816edc
      - supportsTextureSampleCount:  : c24@0:8Q16  imp=0x7ff802816ee8
      - supportsVertexAmplificationCount:  : c24@0:8Q16  imp=0x7ff802816ef4
  optional_instance (2):
      - convertSparsePixelRegions:toTileRegions:withTileSize:alignmentMode:numRegions:  : v72@0:8r^{?={?=QQQ}{?=QQQ}}16^{?={?=QQQ}{?=QQQ}}24{?=QQQ}32Q56Q64  imp=0x7ff80281aa30
      - convertSparseTileRegions:toPixelRegions:withTileSize:numRegions:  : v64@0:8r^{?={?=QQQ}{?=QQQ}}16^{?={?=QQQ}{?=QQQ}}24{?=QQQ}32Q56  imp=0x7ff80281aa3c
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
      - vendorName  : @16@0:8  imp=0x7ff802816f08
      - GPUBVHBuilder  : @16@0:8  imp=0x7ff802816f14
      - isBCTextureCompressionSupported  : c16@0:8  imp=0x7ff802816f20
      - maxTileSamplers  : Q16@0:8  imp=0x7ff802816f2c
      - minConstantBufferAlignmentBytes  : Q16@0:8  imp=0x7ff802816f38
      - newDynamicLibraryFromURL:error:  : @32@0:8@16^@24  imp=0x7ff802816f44
      - supportsBGR10A2  : c16@0:8  imp=0x7ff802816f50
      - supportsInvariantVertexPosition  : c16@0:8  imp=0x7ff802816f5c
      - supportsMemorylessRenderTargets  : c16@0:8  imp=0x7ff802816f68
      - supportsStreamingCodecSignaling  : c16@0:8  imp=0x7ff802816f74
      - supportsViewportAndScissorArray  : c16@0:8  imp=0x7ff802816f80
      - acceleratorPort  : I16@0:8  imp=0x7ff802816f8c
      - defaultTextureWriteRoundingMode  : q16@0:8  imp=0x7ff802816f98
      - maxInterpolants  : Q16@0:8  imp=0x7ff802816fa4
      - maxTileTextures  : Q16@0:8  imp=0x7ff802816fb0
      - newDynamicLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ff802816fbc
      - supportsBufferWithAddressRanges  : c16@0:8  imp=0x7ff802816fc8
      - supportsIndirectDrawAndDispatch  : c16@0:8  imp=0x7ff802816fd4
      - supportsLargeFramebufferConfigs  : c16@0:8  imp=0x7ff802816fe0
      - supportsTextureOutOfBoundsReads  : c16@0:8  imp=0x7ff802816fec
      - supportsWritableArrayOfTextures  : c16@0:8  imp=0x7ff802816ff8
      - _deviceWrapper  : @16@0:8  imp=0x7ff802817004
      - _registerInterestNotification  : c16@0:8  imp=0x7ff802817010
      - _removeRequested  : v16@0:8  imp=0x7ff80281701c
      - _setDeviceWrapper:  : v24@0:8@16  imp=0x7ff802817028
      - _wasRemoved  : v16@0:8  imp=0x7ff802817034
      - allowLibrariesFromOtherPlatforms  : v16@0:8  imp=0x7ff802817040
      - areGPUAssertionsEnabled  : c16@0:8  imp=0x7ff80281704c
      - areWritableHeapsEnabled  : c16@0:8  imp=0x7ff802817058
      - bufferRobustnessSupport  : Q16@0:8  imp=0x7ff802817064
      - commandBufferErrorOptions  : Q16@0:8  imp=0x7ff802817070
      - commandQueueLimit  : Q16@0:8  imp=0x7ff80281707c
      - compilerPropagatesThreadPriority:  : v20@0:8B16  imp=0x7ff802817088
      - currentCommandQueueCount  : Q16@0:8  imp=0x7ff802817094
      - currentPerformanceState  : q16@0:8  imp=0x7ff8028170a0
      - dedicatedMemorySize  : Q16@0:8  imp=0x7ff8028170ac
      - deserializeInstanceAccelerationStructure:fromBytes:primitiveAccelerationStructures:withDescriptor:  : v48@0:8@16r^v24@32@40  imp=0x7ff8028170b8
      - deserializeInstanceAccelerationStructureFromBytes:primitiveAccelerationStructures:withDescriptor:  : @40@0:8^v16@24@32  imp=0x7ff8028170c4
      - deserializePrimitiveAccelerationStructure:fromBytes:withDescriptor:  : v40@0:8@16r^v24@32  imp=0x7ff8028170d0
      - deserializePrimitiveAccelerationStructureFromBytes:withDescriptor:  : @32@0:8^v16@24  imp=0x7ff8028170dc
      - deviceCreationFlags  : Q16@0:8  imp=0x7ff8028170e8
      - deviceLinearReadOnlyTextureAlignmentBytes  : Q16@0:8  imp=0x7ff8028170f4
      - deviceLinearTextureAlignmentBytes  : Q16@0:8  imp=0x7ff802817100
      - deviceOrFeatureProfileSupportsFeatureSet:  : c24@0:8Q16  imp=0x7ff80281710c
      - deviceSupportsFeatureSet:  : c24@0:8Q16  imp=0x7ff802817118
      - doubleFPConfig  : Q16@0:8  imp=0x7ff802817124
      - familyName  : @16@0:8  imp=0x7ff802817130
      - featureProfile  : Q16@0:8  imp=0x7ff80281713c
      - getCompilerConnectionManager:  : ^{MTLCompilerConnectionManager=}20@0:8i16  imp=0x7ff802817148
      - getMostCompatibleArchitecture:  : @24@0:8@16  imp=0x7ff802817154
      - halfFPConfig  : Q16@0:8  imp=0x7ff802817160
      - indirectArgumentBufferCapabilities  : {IndirectArgumentBufferCapabilities=b1b1b1b29}16@0:8  imp=0x7ff80281716c
      - iosurfaceReadOnlyTextureAlignmentBytes  : Q16@0:8  imp=0x7ff802817178
      - iosurfaceTextureAlignmentBytes  : Q16@0:8  imp=0x7ff802817184
      - isAnisoSampleFixSupported  : c16@0:8  imp=0x7ff802817190
      - isCompatibleWithAccelerationStructure:  : c24@0:8{?=II}16  imp=0x7ff80281719c
      - isFixedLinePointFillDepthGradientSupported  : c16@0:8  imp=0x7ff8028171a8
      - isFloat32FilteringSupported  : c16@0:8  imp=0x7ff8028171b4
      - isLargeMRTSupported  : c16@0:8  imp=0x7ff8028171c0
      - isMagicMipmapSupported  : c16@0:8  imp=0x7ff8028171cc
      - isMsaa32bSupported  : c16@0:8  imp=0x7ff8028171d8
      - isPlacementHeapSupported  : c16@0:8  imp=0x7ff8028171e4
      - isRTZRoundingSupported  : c16@0:8  imp=0x7ff8028171f0
      - isVendorSliceCompatibleWithDeploymentTarget:platform:sdkVersion:compilerPluginVersion:  : c32@0:8I16I20I24I28  imp=0x7ff8028171fc
      - latestSupportedGenericBVHVersion  : Q16@0:8  imp=0x7ff802817208
      - libraryCacheStats  : {?=II}16@0:8  imp=0x7ff802817214
      - limits  : r^{?=IIIIIIIIIIIIIIIIIIIIIIIIIIffIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIQ}16@0:8  imp=0x7ff802817220
      - linearTextureAlignmentBytes  : Q16@0:8  imp=0x7ff80281722c
      - linearTextureArrayAlignmentBytes  : Q16@0:8  imp=0x7ff802817238
      - linearTextureArrayAlignmentSlice  : Q16@0:8  imp=0x7ff802817244
      - loadDynamicLibrariesForComputeDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff802817250
      - loadDynamicLibrariesForComputeDescriptor:options:error:  : @40@0:8@16Q24^@32  imp=0x7ff80281725c
      - loadDynamicLibrariesForFunction:insertLibraries:error:  : @40@0:8@16@24^@32  imp=0x7ff802817268
      - loadDynamicLibrariesForFunction:insertLibraries:options:error:  : @48@0:8@16@24Q32^@40  imp=0x7ff802817274
      - maxAccelerationStructureLevels  : Q16@0:8  imp=0x7ff802817280
      - maxAccelerationStructureTraversalDepth  : Q16@0:8  imp=0x7ff80281728c
      - maxColorAttachments  : Q16@0:8  imp=0x7ff802817298
      - maxComputeAttributes  : Q16@0:8  imp=0x7ff8028172a4
      - maxComputeBuffers  : Q16@0:8  imp=0x7ff8028172b0
      - maxComputeInlineDataSize  : Q16@0:8  imp=0x7ff8028172bc
      - maxComputeLocalMemorySizes  : Q16@0:8  imp=0x7ff8028172c8
      - maxComputeSamplers  : Q16@0:8  imp=0x7ff8028172d4
      - maxComputeTextures  : Q16@0:8  imp=0x7ff8028172e0
      - maxComputeThreadgroupMemory  : Q16@0:8  imp=0x7ff8028172ec
      - maxComputeThreadgroupMemoryAlignmentBytes  : Q16@0:8  imp=0x7ff8028172f8
      - maxConcurrentExecutingCompilationTasks  : Q16@0:8  imp=0x7ff802817304
      - maxConstantBufferArguments  : Q16@0:8  imp=0x7ff802817310
      - maxCustomSamplePositions  : Q16@0:8  imp=0x7ff80281731c
      - maxFenceInstances  : Q16@0:8  imp=0x7ff802817328
      - maxFragmentBuffers  : Q16@0:8  imp=0x7ff802817334
      - maxFragmentInlineDataSize  : Q16@0:8  imp=0x7ff802817340
      - maxFragmentSamplers  : Q16@0:8  imp=0x7ff80281734c
      - maxFragmentTextures  : Q16@0:8  imp=0x7ff802817358
      - maxFramebufferStorageBits  : Q16@0:8  imp=0x7ff802817364
      - maxFunctionConstantIndices  : Q16@0:8  imp=0x7ff802817370
      - maxIOCommandsInFlight  : Q16@0:8  imp=0x7ff80281737c
      - maxIndirectBuffers  : Q16@0:8  imp=0x7ff802817388
      - maxIndirectSamplers  : Q16@0:8  imp=0x7ff802817394
      - maxIndirectSamplersPerDevice  : Q16@0:8  imp=0x7ff8028173a0
      - maxIndirectTextures  : Q16@0:8  imp=0x7ff8028173ac
      - maxInterpolatedComponents  : Q16@0:8  imp=0x7ff8028173b8
      - maxLineWidth  : f16@0:8  imp=0x7ff8028173c4
      - maxPointSize  : f16@0:8  imp=0x7ff8028173d0
      - maxPredicatedNestingDepth  : Q16@0:8  imp=0x7ff8028173dc
      - maxRasterizationRateLayerCount  : Q16@0:8  imp=0x7ff8028173e8
      - maxTessellationFactor  : Q16@0:8  imp=0x7ff8028173f4
      - maxTextureBufferWidth  : Q16@0:8  imp=0x7ff802817400
      - maxTextureDepth3D  : Q16@0:8  imp=0x7ff80281740c
      - maxTextureDimensionCube  : Q16@0:8  imp=0x7ff802817418
      - maxTextureHeight2D  : Q16@0:8  imp=0x7ff802817424
      - maxTextureHeight3D  : Q16@0:8  imp=0x7ff802817430
      - maxTextureLayers  : Q16@0:8  imp=0x7ff80281743c
      - maxTextureWidth1D  : Q16@0:8  imp=0x7ff802817448
      - maxTextureWidth2D  : Q16@0:8  imp=0x7ff802817454
      - maxTextureWidth3D  : Q16@0:8  imp=0x7ff802817460
      - maxTileBuffers  : Q16@0:8  imp=0x7ff80281746c
      - maxTileInlineDataSize  : Q16@0:8  imp=0x7ff802817478
      - maxTotalComputeThreadsPerThreadgroup  : Q16@0:8  imp=0x7ff802817484
      - maxVertexAmplificationCount  : Q16@0:8  imp=0x7ff802817490
      - maxVertexAmplificationFactor  : Q16@0:8  imp=0x7ff80281749c
      - maxVertexAttributes  : Q16@0:8  imp=0x7ff8028174a8
      - maxVertexBuffers  : Q16@0:8  imp=0x7ff8028174b4
      - maxVertexInlineDataSize  : Q16@0:8  imp=0x7ff8028174c0
      - maxVertexSamplers  : Q16@0:8  imp=0x7ff8028174cc
      - maxVertexTextures  : Q16@0:8  imp=0x7ff8028174d8
      - maxViewportCount  : Q16@0:8  imp=0x7ff8028174e4
      - maxVisibilityQueryOffset  : Q16@0:8  imp=0x7ff8028174f0
      - metalAssertionsEnabled  : c16@0:8  imp=0x7ff8028174fc
      - minBufferNoCopyAlignmentBytes  : Q16@0:8  imp=0x7ff802817508
      - minLinearTextureAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ff802817514
      - minLinearTextureBaseAddressAlignmentForDescriptor:  : Q24@0:8@16  imp=0x7ff802817520
      - minLinearTexturePitchAlignmentForDescriptor:mustMatchExactly:  : Q32@0:8@16^Q24  imp=0x7ff80281752c
      - minTilePixels  : Q16@0:8  imp=0x7ff802817538
      - motionEstimatorCapabilities  : @16@0:8  imp=0x7ff802817544
      - newAccelerationStructureWithBuffer:offset:  : @32@0:8@16Q24  imp=0x7ff802817550
      - newAccelerationStructureWithBuffer:offset:resourceIndex:  : @40@0:8@16Q24Q32  imp=0x7ff80281755c
      - newAccelerationStructureWithSize:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ff802817568
      - newAccelerationStructureWithSize:withDescriptor:  : @32@0:8Q16@24  imp=0x7ff802817574
      - newArgumentEncoderWithLayout:  : @24@0:8@16  imp=0x7ff802817580
      - newBinaryArchiveWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80281758c
      - newBinaryLibraryWithOptions:url:error:  : @40@0:8Q16@24^@32  imp=0x7ff802817598
      - newCommandQueueWithDescriptor:  : @24@0:8@16  imp=0x7ff8028175a4
      - newDynamicLibrary:computeDescriptor:error:  : @40@0:8@16@24^@32  imp=0x7ff8028175b0
      - newDynamicLibrary:error:  : @32@0:8@16^@24  imp=0x7ff8028175bc
      - newDynamicLibraryWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff8028175c8
      - newDynamicLibraryWithURL:options:error:  : @40@0:8@16Q24^@32  imp=0x7ff8028175d4
      - newEventWithOptions:  : @24@0:8q16  imp=0x7ff8028175e0
      - newIndirectArgumentBufferLayoutWithStructType:  : @24@0:8@16  imp=0x7ff8028175ec
      - newIndirectCommandBufferWithDescriptor:maxCount:options:  : @40@0:8@16Q24Q32  imp=0x7ff8028175f8
      - newIndirectComputeCommandEncoderWithBuffer:  : @24@0:8@16  imp=0x7ff802817604
      - newIndirectRenderCommandEncoderWithBuffer:  : @24@0:8@16  imp=0x7ff802817610
      - newIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff80281761c
      - newPerformanceStateAssertion:error:  : @32@0:8q16^@24  imp=0x7ff802817628
      - newPrecompiledComputePipelineStateWithDescriptor:options:pipelineCache:completionHandler:  : v48@0:8@16Q24@32@?40  imp=0x7ff802817634
      - newPrecompiledRenderPipelineStateWithDescriptor:options:pipelineCache:completionHandler:  : v48@0:8@16Q24@32@?40  imp=0x7ff802817640
      - newProfileWithExecutionSize:  : @24@0:8Q16  imp=0x7ff80281764c
      - newRasterizationRateMapWithDescriptor:  : @24@0:8@16  imp=0x7ff802817658
      - newRenderPipelineStateWithMeshDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff802817664
      - newRenderPipelineStateWithMeshDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff802817670
      - newRenderPipelineStateWithMeshDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff80281767c
      - newRenderPipelineStateWithMeshDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff802817688
      - newSharedEventWithMachPort:  : @20@0:8I16  imp=0x7ff802817694
      - newSharedEventWithOptions:  : @24@0:8q16  imp=0x7ff8028176a0
      - newTextureWithDescriptor:iosurface:plane:  : @40@0:8@16^{__IOSurface=}24Q32  imp=0x7ff8028176ac
      - newTextureWithDescriptor:iosurface:plane:slice:  : @48@0:8@16^{__IOSurface=}24Q32Q40  imp=0x7ff8028176b8
      - newTextureWithSurface:buffer:  : @32@0:8Q16Q24  imp=0x7ff8028176c4
      - newTiledTextureWithBytesNoCopy:length:deallocator:descriptor:offset:bytesPerRow:  : @64@0:8^v16Q24@?32@40Q48Q56  imp=0x7ff8028176d0
      - newTiledTextureWithBytesNoCopy:length:descriptor:offset:bytesPerRow:  : @56@0:8^v16Q24@32Q40Q48  imp=0x7ff8028176dc
      - newVisibleFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff8028176e8
      - pipelineCacheStats  : {?=II}16@0:8  imp=0x7ff8028176f4
      - pluginData  : @16@0:8  imp=0x7ff802817700
      - productName  : @16@0:8  imp=0x7ff80281770c
      - requiredLinearTextureBytesPerRowForDescriptor:  : Q24@0:8@16  imp=0x7ff802817718
      - requiresBFloat16Emulation  : c16@0:8  imp=0x7ff802817724
      - requiresMeshShaderEmulation  : c16@0:8  imp=0x7ff802817730
      - requiresRaytracingEmulation  : c16@0:8  imp=0x7ff80281773c
      - samplerReductionModeSupport  : Q16@0:8  imp=0x7ff802817748
      - setCommandBufferErrorOptions:  : v24@0:8Q16  imp=0x7ff802817754
      - setCompilerProcessesCount:  : c20@0:8i16  imp=0x7ff802817760
      - setGPUAssertionsEnabled:  : v20@0:8c16  imp=0x7ff80281776c
      - setMetalAssertionsEnabled:  : v20@0:8c16  imp=0x7ff802817778
      - setPluginData:  : v24@0:8@16  imp=0x7ff802817784
      - setWritableHeapsEnabled:  : v20@0:8c16  imp=0x7ff802817790
      - sharedMemorySize  : Q16@0:8  imp=0x7ff80281779c
      - singleFPConfig  : Q16@0:8  imp=0x7ff8028177a8
      - supportPriorityBand  : c16@0:8  imp=0x7ff8028177b4
      - supports2DLinearTexArraySPI  : c16@0:8  imp=0x7ff8028177c0
      - supports32BitFloatFiltering  : c16@0:8  imp=0x7ff8028177cc
      - supports32BitMSAA  : c16@0:8  imp=0x7ff8028177d8
      - supports32bpcMSAATextures  : c16@0:8  imp=0x7ff8028177e4
      - supports3DASTCTextures  : c16@0:8  imp=0x7ff8028177f0
      - supports3DBCTextures  : c16@0:8  imp=0x7ff8028177fc
      - supportsASTCHDRTextureCompression  : c16@0:8  imp=0x7ff802817808
      - supportsASTCTextureCompression  : c16@0:8  imp=0x7ff802817814
      - supportsAlphaYUVFormats  : c16@0:8  imp=0x7ff802817820
      - supportsAnisoSampleFix  : c16@0:8  imp=0x7ff80281782c
      - supportsArgumentBuffers  : c16@0:8  imp=0x7ff802817838
      - supportsArgumentBuffersTier2  : c16@0:8  imp=0x7ff802817844
      - supportsArrayOfSamplers  : c16@0:8  imp=0x7ff802817850
      - supportsArrayOfTextures  : c16@0:8  imp=0x7ff80281785c
      - supportsAtomicFloat  : c16@0:8  imp=0x7ff802817868
      - supportsAtomicUlongVoidMinMax  : c16@0:8  imp=0x7ff802817874
      - supportsBCTextureCompression  : c16@0:8  imp=0x7ff802817880
      - supportsBaseVertexInstanceDrawing  : c16@0:8  imp=0x7ff80281788c
      - supportsBfloat16Buffers  : c16@0:8  imp=0x7ff802817898
      - supportsBfloat16Format  : c16@0:8  imp=0x7ff8028178a4
      - supportsBinaryArchives  : c16@0:8  imp=0x7ff8028178b0
      - supportsBinaryLibraries  : c16@0:8  imp=0x7ff8028178bc
      - supportsBlackOrWhiteSamplerBorderColors  : c16@0:8  imp=0x7ff8028178c8
      - supportsBufferBoundsChecking  : c16@0:8  imp=0x7ff8028178d4
      - supportsBufferPrefetchStatistics  : c16@0:8  imp=0x7ff8028178e0
      - supportsBufferWithIOSurface  : c16@0:8  imp=0x7ff8028178ec
      - supportsBufferlessClientStorageTexture  : c16@0:8  imp=0x7ff8028178f8
      - supportsCMPIndirectCommandBuffers  : c16@0:8  imp=0x7ff802817904
      - supportsColorSpaceConversionMatrixSelection  : c16@0:8  imp=0x7ff802817910
      - supportsCombinedMSAAStoreAndResolveAction  : c16@0:8  imp=0x7ff80281791c
      - supportsCommandBufferJump  : c16@0:8  imp=0x7ff802817928
      - supportsCompressedTextureViewSPI  : c16@0:8  imp=0x7ff802817934
      - supportsComputeCompressedTextureWrite  : c16@0:8  imp=0x7ff802817940
      - supportsComputeMemoryBarrier  : c16@0:8  imp=0x7ff80281794c
      - supportsConcurrentComputeDispatch  : c16@0:8  imp=0x7ff802817958
      - supportsConditionalLoadStore  : c16@0:8  imp=0x7ff802817964
      - supportsCountingOcclusionQuery  : c16@0:8  imp=0x7ff802817970
      - supportsCustomBorderColor  : c16@0:8  imp=0x7ff80281797c
      - supportsDeadlineProfile  : c16@0:8  imp=0x7ff802817988
      - supportsDepthClipMode  : c16@0:8  imp=0x7ff802817994
      - supportsDepthClipModeClampExtended  : c16@0:8  imp=0x7ff8028179a0
      - supportsDeviceCoherency  : c16@0:8  imp=0x7ff8028179ac
      - supportsDevicePartitioning  : c16@0:8  imp=0x7ff8028179b8
      - supportsDynamicAttributeStride  : c16@0:8  imp=0x7ff8028179c4
      - supportsDynamicControlPointCount  : c16@0:8  imp=0x7ff8028179d0
      - supportsDynamicLibraries  : c16@0:8  imp=0x7ff8028179dc
      - supportsExplicitVisibilityGroups  : c16@0:8  imp=0x7ff8028179e8
      - supportsExtendedSamplerLODBiasRange  : c16@0:8  imp=0x7ff8028179f4
      - supportsExtendedVertexFormats  : c16@0:8  imp=0x7ff802817a00
      - supportsExtendedXR10Formats  : c16@0:8  imp=0x7ff802817a0c
      - supportsExtendedYUVFormats  : c16@0:8  imp=0x7ff802817a18
      - supportsFP32TessFactors  : c16@0:8  imp=0x7ff802817a24
      - supportsFastMathInfNaNPropagation  : c16@0:8  imp=0x7ff802817a30
      - supportsFillTexture  : c16@0:8  imp=0x7ff802817a3c
      - supportsFixedLinePointFillDepthGradient  : c16@0:8  imp=0x7ff802817a48
      - supportsFloat16BCubicFiltering  : c16@0:8  imp=0x7ff802817a54
      - supportsFloat16InfNanFiltering  : c16@0:8  imp=0x7ff802817a60
      - supportsForceSeamsOnCubemaps  : c16@0:8  imp=0x7ff802817a6c
      - supportsForkJoin  : c16@0:8  imp=0x7ff802817a78
      - supportsFragmentBufferWrites  : c16@0:8  imp=0x7ff802817a84
      - supportsFragmentOnlyEncoders  : c16@0:8  imp=0x7ff802817a90
      - supportsFunctionPointers  : c16@0:8  imp=0x7ff802817a9c
      - supportsFunctionPointersFromMesh  : c16@0:8  imp=0x7ff802817aa8
      - supportsFunctionPointersFromRender  : c16@0:8  imp=0x7ff802817ab4
      - supportsGFXIndirectCommandBuffers  : c16@0:8  imp=0x7ff802817ac0
      - supportsGPUStatistics  : c16@0:8  imp=0x7ff802817acc
      - supportsGlobalVariableBindingInDylibs  : c16@0:8  imp=0x7ff802817ad8
      - supportsGlobalVariableBindings  : c16@0:8  imp=0x7ff802817ae4
      - supportsGlobalVariableRelocation  : c16@0:8  imp=0x7ff802817af0
      - supportsGlobalVariableRelocationCompute  : c16@0:8  imp=0x7ff802817afc
      - supportsGlobalVariableRelocationRender  : c16@0:8  imp=0x7ff802817b08
      - supportsHeapAccelerationStructureAllocation  : c16@0:8  imp=0x7ff802817b14
      - supportsHeapWithAddressRanges  : c16@0:8  imp=0x7ff802817b20
      - supportsIABHashForTools  : c16@0:8  imp=0x7ff802817b2c
      - supportsImageBlockSampleCoverageControl  : c16@0:8  imp=0x7ff802817b38
      - supportsImageBlocks  : c16@0:8  imp=0x7ff802817b44
      - supportsIndirectStageInRegion  : c16@0:8  imp=0x7ff802817b50
      - supportsIndirectTessellation  : c16@0:8  imp=0x7ff802817b5c
      - supportsIndirectTextures  : c16@0:8  imp=0x7ff802817b68
      - supportsIndirectWritableTextures  : c16@0:8  imp=0x7ff802817b74
      - supportsInt64  : c16@0:8  imp=0x7ff802817b80
      - supportsInterchangeTiled  : c16@0:8  imp=0x7ff802817b8c
      - supportsLateEvalEvent  : c16@0:8  imp=0x7ff802817b98
      - supportsLayeredRendering  : c16@0:8  imp=0x7ff802817ba4
      - supportsLimitedYUVFormats  : c16@0:8  imp=0x7ff802817bb0
      - supportsLinearTexture2DArray  : c16@0:8  imp=0x7ff802817bbc
      - supportsLinearTextureFromSharedBuffer  : c16@0:8  imp=0x7ff802817bc8
      - supportsLossyCompression  : c16@0:8  imp=0x7ff802817bd4
      - supportsMSAADepthResolve  : c16@0:8  imp=0x7ff802817be0
      - supportsMSAADepthResolveFilter  : c16@0:8  imp=0x7ff802817bec
      - supportsMSAAStencilResolve  : c16@0:8  imp=0x7ff802817bf8
      - supportsMSAAStencilResolveFilter  : c16@0:8  imp=0x7ff802817c04
      - supportsMemoryOrderAtomics  : c16@0:8  imp=0x7ff802817c10
      - supportsMeshRenderDynamicLibraries  : c16@0:8  imp=0x7ff802817c1c
      - supportsMeshShaders  : c16@0:8  imp=0x7ff802817c28
      - supportsMeshShadersInICB  : c16@0:8  imp=0x7ff802817c34
      - supportsMipLevelsSmallerThanBlockSize  : c16@0:8  imp=0x7ff802817c40
      - supportsMirrorClampToEdgeSamplerMode  : c16@0:8  imp=0x7ff802817c4c
      - supportsMutableTier1ArgumentBuffers  : c16@0:8  imp=0x7ff802817c58
      - supportsNativeHardwareFP16  : c16@0:8  imp=0x7ff802817c64
      - supportsNonPrivateDepthStencilTextures  : c16@0:8  imp=0x7ff802817c70
      - supportsNonPrivateMSAATextures  : c16@0:8  imp=0x7ff802817c7c
      - supportsNonSquareTileShaders  : c16@0:8  imp=0x7ff802817c88
      - supportsNonUniformThreadgroupSize  : c16@0:8  imp=0x7ff802817c94
      - supportsNonZeroTextureWriteLOD  : c16@0:8  imp=0x7ff802817ca0
      - supportsNorm16BCubicFiltering  : c16@0:8  imp=0x7ff802817cac
      - supportsOpenCLTextureWriteSwizzles  : c16@0:8  imp=0x7ff802817cb8
      - supportsPacked32TextureBufferWrites  : c16@0:8  imp=0x7ff802817cc4
      - supportsPartialRenderMemoryBarrier  : c16@0:8  imp=0x7ff802817cd0
      - supportsPerPlaneCompression  : c16@0:8  imp=0x7ff802817cdc
      - supportsPerformanceStateAssertion  : c16@0:8  imp=0x7ff802817ce8
      - supportsPipelineLibraries  : c16@0:8  imp=0x7ff802817cf4
      - supportsPlacementHeaps  : c16@0:8  imp=0x7ff802817d00
      - supportsPostDepthCoverage  : c16@0:8  imp=0x7ff802817d0c
      - supportsPrimitiveMotionBlur  : c16@0:8  imp=0x7ff802817d18
      - supportsPrimitiveRestartOverride  : c16@0:8  imp=0x7ff802817d24
      - supportsProgrammableBlending  : c16@0:8  imp=0x7ff802817d30
      - supportsProgrammableSamplePositions  : c16@0:8  imp=0x7ff802817d3c
      - supportsPublicXR10Formats  : c16@0:8  imp=0x7ff802817d48
      - supportsPullModelInterpolation  : c16@0:8  imp=0x7ff802817d54
      - supportsQuadGroup  : c16@0:8  imp=0x7ff802817d60
      - supportsQuadReduction  : c16@0:8  imp=0x7ff802817d6c
      - supportsQuadShufflesAndBroadcast  : c16@0:8  imp=0x7ff802817d78
      - supportsQueryTextureLOD  : c16@0:8  imp=0x7ff802817d84
      - supportsRGBA10A2Gamma  : c16@0:8  imp=0x7ff802817d90
      - supportsRTZRounding  : c16@0:8  imp=0x7ff802817d9c
      - supportsRasterOrderGroups  : c16@0:8  imp=0x7ff802817da8
      - supportsRasterOrderGroupsColorAttachment  : c16@0:8  imp=0x7ff802817db4
      - supportsRasterizationRateMapWithLayerCount:  : c24@0:8Q16  imp=0x7ff802817dc0
      - supportsRayTracingAccelerationStructureCPUDeserialization  : c16@0:8  imp=0x7ff802817dcc
      - supportsRayTracingBuffersFromTables  : c16@0:8  imp=0x7ff802817dd8
      - supportsRayTracingCurves  : c16@0:8  imp=0x7ff802817de4
      - supportsRayTracingDirectIntersectionResultAccess  : c16@0:8  imp=0x7ff802817df0
      - supportsRayTracingExtendedVertexFormats  : c16@0:8  imp=0x7ff802817dfc
      - supportsRayTracingGPUTableUpdateBuffers  : c16@0:8  imp=0x7ff802817e08
      - supportsRayTracingICBs  : c16@0:8  imp=0x7ff802817e14
      - supportsRayTracingIndirectInstanceAccelerationStructureBuild  : c16@0:8  imp=0x7ff802817e20
      - supportsRayTracingMatrixLayout  : c16@0:8  imp=0x7ff802817e2c
      - supportsRayTracingMultiLevelInstancing  : c16@0:8  imp=0x7ff802817e38
      - supportsRayTracingPerComponentMotionInterpolation  : c16@0:8  imp=0x7ff802817e44
      - supportsRayTracingPerPrimitiveData  : c16@0:8  imp=0x7ff802817e50
      - supportsRayTracingTraversalMetrics  : c16@0:8  imp=0x7ff802817e5c
      - supportsRaytracingFromRender  : c16@0:8  imp=0x7ff802817e68
      - supportsReadWriteBufferArguments  : c16@0:8  imp=0x7ff802817e74
      - supportsReadWriteTextureArguments  : c16@0:8  imp=0x7ff802817e80
      - supportsReadWriteTextureArgumentsTier2  : c16@0:8  imp=0x7ff802817e8c
      - supportsReadWriteTextureCubeArguments  : c16@0:8  imp=0x7ff802817e98
      - supportsRelaxedTextureViewRequirements  : c16@0:8  imp=0x7ff802817ea4
      - supportsRenderDynamicLibraries  : c16@0:8  imp=0x7ff802817eb0
      - supportsRenderMemoryBarrier  : c16@0:8  imp=0x7ff802817ebc
      - supportsRenderPassWithoutRenderTarget  : c16@0:8  imp=0x7ff802817ec8
      - supportsRenderTargetTextureRotation  : c16@0:8  imp=0x7ff802817ed4
      - supportsRenderTextureWrites  : c16@0:8  imp=0x7ff802817ee0
      - supportsRenderToLinearTextures  : c16@0:8  imp=0x7ff802817eec
      - supportsResourceDetachBacking  : c16@0:8  imp=0x7ff802817ef8
      - supportsResourceHeaps  : c16@0:8  imp=0x7ff802817f04
      - supportsSIMDGroup  : c16@0:8  imp=0x7ff802817f10
      - supportsSIMDGroupMatrix  : c16@0:8  imp=0x7ff802817f1c
      - supportsSIMDReduction  : c16@0:8  imp=0x7ff802817f28
      - supportsSIMDShuffleAndFill  : c16@0:8  imp=0x7ff802817f34
      - supportsSIMDShufflesAndBroadcast  : c16@0:8  imp=0x7ff802817f40
      - supportsSRGBwrites  : c16@0:8  imp=0x7ff802817f4c
      - supportsSampleCount:  : c24@0:8Q16  imp=0x7ff802817f58
      - supportsSamplerAddressModeClampToHalfBorder  : c16@0:8  imp=0x7ff802817f64
      - supportsSamplerCompareFunction  : c16@0:8  imp=0x7ff802817f70
      - supportsSamplerReductionMode  : c16@0:8  imp=0x7ff802817f7c
      - supportsSeparateDepthStencil  : c16@0:8  imp=0x7ff802817f88
      - supportsSeparateVisibilityAndShadingRate  : c16@0:8  imp=0x7ff802817f94
      - supportsSetThreadgroupPackingDisabled  : c16@0:8  imp=0x7ff802817fa0
      - supportsShaderBarycentricCoordinates  : c16@0:8  imp=0x7ff802817fac
      - supportsShaderLODAverage  : c16@0:8  imp=0x7ff802817fb8
      - supportsShaderMinLODClamp  : c16@0:8  imp=0x7ff802817fc4
      - supportsSharedFunctionTables  : c16@0:8  imp=0x7ff802817fd0
      - supportsSharedStorageHeapResources  : c16@0:8  imp=0x7ff802817fdc
      - supportsSharedStorageTextures  : c16@0:8  imp=0x7ff802817fe8
      - supportsSharedTextureHandles  : c16@0:8  imp=0x7ff802817ff4
      - supportsSparseDepthAttachments  : c16@0:8  imp=0x7ff802818000
      - supportsSparseHeaps  : c16@0:8  imp=0x7ff80281800c
      - supportsSparseTextures  : c16@0:8  imp=0x7ff802818018
      - supportsStackOverflowErrorCode  : c16@0:8  imp=0x7ff802818024
      - supportsStatefulDynamicLibraries  : c16@0:8  imp=0x7ff802818030
      - supportsStencilFeedback  : c16@0:8  imp=0x7ff80281803c
      - supportsTLS  : c16@0:8  imp=0x7ff802818048
      - supportsTessellation  : c16@0:8  imp=0x7ff802818054
      - supportsTexture2DMultisampleArray  : c16@0:8  imp=0x7ff802818060
      - supportsTextureCubeArray  : c16@0:8  imp=0x7ff80281806c
      - supportsTextureSwizzle  : c16@0:8  imp=0x7ff802818078
      - supportsTextureWriteRoundingMode:  : c24@0:8q16  imp=0x7ff802818084
      - supportsTileShaders  : c16@0:8  imp=0x7ff802818090
      - supportsUnalignedVertexFetch  : c16@0:8  imp=0x7ff80281809c
      - supportsVariableRateRasterization  : c16@0:8  imp=0x7ff8028180a8
      - supportsVertexAmplification  : c16@0:8  imp=0x7ff8028180b4
      - supportsVirtualSubstreams  : c16@0:8  imp=0x7ff8028180c0
      - supportsYCBCRFormats  : c16@0:8  imp=0x7ff8028180cc
      - supportsYCBCRFormats12  : c16@0:8  imp=0x7ff8028180d8
      - supportsYCBCRFormatsPQ  : c16@0:8  imp=0x7ff8028180e4
      - supportsYCBCRFormatsXR  : c16@0:8  imp=0x7ff8028180f0
      - supportsYCBCRPackedFormats12  : c16@0:8  imp=0x7ff8028180fc
      - supportsYCBCRPackedFormatsPQ  : c16@0:8  imp=0x7ff802818108
      - supportsYCBCRPackedFormatsXR  : c16@0:8  imp=0x7ff802818114
      - targetDeviceArchitecture  : @16@0:8  imp=0x7ff802818120
      - targetDeviceInfo  : r^{MTLTargetDeviceArch=QI*}16@0:8  imp=0x7ff80281812c
      - unloadShaderCaches  : v16@0:8  imp=0x7ff802818138
      - validateDynamicLibrary:state:error:  : c36@0:8@16c24^@28  imp=0x7ff802818144
      - validateDynamicLibraryDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff802818150
      - validateDynamicLibraryURL:error:  : c32@0:8@16^@24  imp=0x7ff80281815c
  optional_instance (80):
      - newBufferWithBytesNoCopy:length:options:gpuAddress:deallocator:  : @56@0:8^v16Q24Q32Q40@?48  imp=0x7ff80281aa50
      - newLibraryWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80281aa5c
      - tileSizeWithSparsePageSize:textureType:pixelFormat:sampleCount:  : {?=QQQ}48@0:8q16Q24Q32Q40  imp=0x7ff80281aa68
      - compileVisibleFunction:withDescriptor:completionHandler:  : v40@0:8@16@24@?32  imp=0x7ff80281aa74
      - compileVisibleFunction:withDescriptor:destinationBinaryArchive:error:  : v48@0:8@16@24@32^@40  imp=0x7ff80281aa80
      - compileVisibleFunction:withDescriptor:error:  : v40@0:8@16@24^@32  imp=0x7ff80281aa8c
      - copyIOSurfaceSharedTextureProperties:  : @24@0:8@16  imp=0x7ff80281aa98
      - deserializeCompileTimeStats:addToDictionary:  : v32@0:8@16@24  imp=0x7ff80281aaa4
      - endCollectingPipelineDescriptors  : @16@0:8  imp=0x7ff80281aab0
      - getBVHBuilderLock  : ^{os_unfair_lock_s=I}16@0:8  imp=0x7ff80281aabc
      - getRawBVHBuilderPtr  : @16@0:8  imp=0x7ff80281aac8
      - getShaderCacheKeys  : ^v16@0:8  imp=0x7ff80281aad4
      - getSurfaceMode:width:height:forId:  : i44@0:8^Q16^I24^I32I40  imp=0x7ff80281aae0
      - indirectArgumentBufferDecodingData  : @16@0:8  imp=0x7ff80281aaec
      - isASTCPixelFormatsSupported  : c16@0:8  imp=0x7ff80281aaf8
      - isClampToHalfBorderSupported  : c16@0:8  imp=0x7ff80281ab04
      - isCustomBorderColorSupported  : c16@0:8  imp=0x7ff80281ab10
      - isFramebufferReadSupported  : c16@0:8  imp=0x7ff80281ab1c
      - isQuadDataSharingSupported  : c16@0:8  imp=0x7ff80281ab28
      - isRGB10A2GammaSupported  : c16@0:8  imp=0x7ff80281ab34
      - isSystemDefaultDevice  : c16@0:8  imp=0x7ff80281ab40
      - mapShaderSampleBufferWithBuffer:capacity:size:  : c40@0:8^{?=III}16Q24Q32  imp=0x7ff80281ab4c
      - maximumComputeSubstreams  : I16@0:8  imp=0x7ff80281ab58
      - newBufferWithBytes:length:options:gpuAddress:  : @48@0:8r^v16Q24Q32Q40  imp=0x7ff80281ab64
      - newBufferWithDescriptor:  : @24@0:8@16  imp=0x7ff80281ab70
      - newBufferWithIOSurface:  : @24@0:8^{__IOSurface=}16  imp=0x7ff80281ab7c
      - newBufferWithLength:options:gpuAddress:  : @40@0:8Q16Q24Q32  imp=0x7ff80281ab88
      - newComputePipelineDescriptorWithSerializedData:deserializationContext:  : @32@0:8@16@24  imp=0x7ff80281ab94
      - newComputePipelineStateWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80281aba0
      - newComputePipelineStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80281abac
      - newComputePipelineStateWithImageFilterFunctionsSPI:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ff80281abb8
      - newDagStringWithGraphs:  : @24@0:8@16  imp=0x7ff80281abc4
      - newFunctionWithGLCoreIR:functionType:  : @32@0:8^v16Q24  imp=0x7ff80281abd0
      - newFunctionWithGLCoreIR:inputsDescription:functionType:  : @40@0:8^v16@24Q32  imp=0x7ff80281abdc
      - newFunctionWithGLESIR:functionType:  : @32@0:8^v16Q24  imp=0x7ff80281abe8
      - newFunctionWithGLESIR:inputsDescription:functionType:  : @40@0:8^v16@24Q32  imp=0x7ff80281abf4
      - newFunctionWithGLIR:functionType:  : @32@0:8^v16Q24  imp=0x7ff80281ac00
      - newFunctionWithGLIR:inputsDescription:functionType:  : @40@0:8^v16@24Q32  imp=0x7ff80281ac0c
      - newGLDrawable  : @16@0:8  imp=0x7ff80281ac18
      - newIndirectArgumentEncoderWithArguments:  : @24@0:8@16  imp=0x7ff80281ac24
      - newIndirectArgumentEncoderWithLayout:  : @24@0:8@16  imp=0x7ff80281ac30
      - newLateEvalEvent  : @16@0:8  imp=0x7ff80281ac3c
      - newLibraryWithCIFilters:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ff80281ac48
      - newLibraryWithCIFiltersForComputePipeline:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ff80281ac54
      - newLibraryWithDAG:functions:error:  : @40@0:8@16@24^@32  imp=0x7ff80281ac60
      - newLibraryWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80281ac6c
      - newLibraryWithDescriptorSPI:error:  : @32@0:8@16^@24  imp=0x7ff80281ac78
      - newLibraryWithGraphs:functions:error:  : @40@0:8@16@24^@32  imp=0x7ff80281ac84
      - newLibraryWithGraphsSPI:functions:error:  : @40@0:8@16@24^@32  imp=0x7ff80281ac90
      - newLibraryWithImageFilterFunctionsSPI:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ff80281ac9c
      - newLibraryWithStitchedDescriptorSPI:error:  : @32@0:8@16^@24  imp=0x7ff80281aca8
      - newMotionEstimationPipelineWithDescriptor:  : @24@0:8@16  imp=0x7ff80281acb4
      - newPipelineLibraryWithFilePath:error:  : @32@0:8@16^@24  imp=0x7ff80281acc0
      - newRenderPipelineDescriptorWithSerializedData:deserializationContext:  : @32@0:8@16@24  imp=0x7ff80281accc
      - newRenderPipelineStateWithTileDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff80281acd8
      - newRenderPipelineStateWithTileDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff80281ace4
      - newResourceGroupFromResources:count:  : @32@0:8r^@16Q24  imp=0x7ff80281acf0
      - newStructTypeWithSerializedData:  : @24@0:8@16  imp=0x7ff80281acfc
      - newTextureLayoutWithDescriptor:isHeapOrBufferBacked:  : @28@0:8@16c24  imp=0x7ff80281ad08
      - newTextureWithBytesNoCopy:length:descriptor:deallocator:  : @48@0:8^v16Q24@32@?40  imp=0x7ff80281ad14
      - newTileRenderPipelineDescriptorWithSerializedData:deserializationContext:  : @32@0:8@16@24  imp=0x7ff80281ad20
      - reserveGPUAddressRange:  : c32@0:8{_NSRange=QQ}16  imp=0x7ff80281ad2c
      - reserveResourceIndicesForResourceType:indices:indexCount:  : v40@0:8Q16^Q24Q32  imp=0x7ff80281ad38
      - resourcePatchingTypeForResourceType:  : Q24@0:8Q16  imp=0x7ff80281ad44
      - serializeComputePipelineDescriptor:  : @24@0:8@16  imp=0x7ff80281ad50
      - serializeRenderPipelineDescriptor:  : @24@0:8@16  imp=0x7ff80281ad5c
      - serializeStructType:  : @24@0:8@16  imp=0x7ff80281ad68
      - serializeStructType:version:  : @28@0:8@16I24  imp=0x7ff80281ad74
      - serializeTileRenderPipelineDescriptor:  : @24@0:8@16  imp=0x7ff80281ad80
      - setIndirectArgumentBufferDecodingData:  : v24@0:8@16  imp=0x7ff80281ad8c
      - setRawBVHBuilderPtr:  : v24@0:8@16  imp=0x7ff80281ad98
      - setShaderDebugInfoCaching:  : v20@0:8c16  imp=0x7ff80281ada4
      - setupMPSFunctionTable:  : v24@0:8^{MPSFunctionTable=}16  imp=0x7ff80281adb0
      - shaderDebugInfoCaching  : c16@0:8  imp=0x7ff80281adbc
      - sparseTexturesSupport  : Q16@0:8  imp=0x7ff80281adc8
      - startCollectingPipelineDescriptors  : v16@0:8  imp=0x7ff80281add4
      - startCollectingPipelineDescriptorsUsingPrefixForNames:  : v24@0:8@16  imp=0x7ff80281ade0
      - supportsPrimitiveType:  : c24@0:8Q16  imp=0x7ff80281adec
      - unmapShaderSampleBuffer  : v16@0:8  imp=0x7ff80281adf8
      - writeMeshShaderEmulatorDataStructureHeader:meshShaderPSO:scalingFactor:  : v40@0:8^{?=IIIIIIIIIIIIIIIIIIIIIIIIIIII[4I]}16@24Q32  imp=0x7ff80281ae04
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

## MTLDynamicLibrary
  required_instance (5):
      - device  : @16@0:8  imp=0x7ff802818170
      - installName  : @16@0:8  imp=0x7ff80281817c
      - label  : @16@0:8  imp=0x7ff802818188
      - serializeToURL:error:  : c32@0:8@16^@24  imp=0x7ff802818194
      - setLabel:  : v24@0:8@16  imp=0x7ff8028181a0
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property installName : T@"NSString",R

## MTLDynamicLibrarySPI
  required_instance (15):
      - libraryPath  : @16@0:8  imp=0x7ff8028181b8
      - importedSymbols  : @16@0:8  imp=0x7ff8028181c4
      - setRelocations:  : v24@0:8@16  imp=0x7ff8028181d0
      - binaryData  : @16@0:8  imp=0x7ff8028181dc
      - debugInstrumentationData  : @16@0:8  imp=0x7ff8028181e8
      - exportedFunctions  : @16@0:8  imp=0x7ff8028181f4
      - exportedVariables  : @16@0:8  imp=0x7ff802818200
      - formattedDescription:  : @24@0:8Q16  imp=0x7ff80281820c
      - importedLibraries  : @16@0:8  imp=0x7ff802818218
      - libraryUUID  : r^{?=[32C]}16@0:8  imp=0x7ff802818224
      - reflectionData  : @16@0:8  imp=0x7ff802818230
      - relocations  : @16@0:8  imp=0x7ff80281823c
      - serializeToURL:options:error:  : c40@0:8@16Q24^@32  imp=0x7ff802818248
      - setDebugInstrumentationData:  : v24@0:8@16  imp=0x7ff802818254
      - shaderValidationEnabled  : c16@0:8  imp=0x7ff802818260
  property binaryData : T@"NSObject<OS_dispatch_data>",R
  property reflectionData : T@"NSObject<OS_dispatch_data>",R
  property exportedFunctions : T@"NSArray",R
  property exportedVariables : T@"NSArray",R
  property importedSymbols : T@"NSArray",R
  property importedLibraries : T@"NSArray",R
  property libraryPath : T@"NSString",R
  property libraryUUID : Tr^{?=[32C]},R
  property relocations : T@"NSArray",C,N
  property debugInstrumentationData : T@"MTLDebugInstrumentationData",&,N
  property shaderValidationEnabled : Tc,R,N

## MTLEvent
  required_instance (3):
      - device  : @16@0:8  imp=0x7ff802818278
      - label  : @16@0:8  imp=0x7ff802818284
      - setLabel:  : v24@0:8@16  imp=0x7ff802818290
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C

## MTLEventSPI
  required_instance (3):
      - enableBarrier  : c16@0:8  imp=0x7ff8028182a8
      - setEnableBarrier:  : v20@0:8c16  imp=0x7ff8028182b4
      - supportsRollback  : c16@0:8  imp=0x7ff8028182c0
  property enableBarrier : Tc,N
  property supportsRollback : Tc,R

## MTLFence
  required_instance (3):
      - device  : @16@0:8  imp=0x7ff8028182d8
      - label  : @16@0:8  imp=0x7ff8028182e4
      - setLabel:  : v24@0:8@16  imp=0x7ff8028182f0
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C

## MTLFenceSPI

## MTLFunction
  required_instance (13):
      - name  : @16@0:8  imp=0x7ff802818308
      - options  : Q16@0:8  imp=0x7ff802818314
      - device  : @16@0:8  imp=0x7ff802818320
      - functionConstantsDictionary  : @16@0:8  imp=0x7ff80281832c
      - functionType  : Q16@0:8  imp=0x7ff802818338
      - label  : @16@0:8  imp=0x7ff802818344
      - newArgumentEncoderWithBufferIndex:  : @24@0:8Q16  imp=0x7ff802818350
      - newArgumentEncoderWithBufferIndex:reflection:  : @32@0:8Q16^@24  imp=0x7ff80281835c
      - patchControlPointCount  : q16@0:8  imp=0x7ff802818368
      - patchType  : Q16@0:8  imp=0x7ff802818374
      - setLabel:  : v24@0:8@16  imp=0x7ff802818380
      - stageInputAttributes  : @16@0:8  imp=0x7ff80281838c
      - vertexAttributes  : @16@0:8  imp=0x7ff802818398
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property functionType : TQ,R
  property patchType : TQ,R
  property patchControlPointCount : Tq,R
  property vertexAttributes : T@"NSArray",R
  property stageInputAttributes : T@"NSArray",R
  property name : T@"NSString",R
  property functionConstantsDictionary : T@"NSDictionary",R
  property options : TQ,R

## MTLFunctionHandle
  required_instance (3):
      - name  : @16@0:8  imp=0x7ff8028183b0
      - device  : @16@0:8  imp=0x7ff8028183bc
      - functionType  : Q16@0:8  imp=0x7ff8028183c8
  property functionType : TQ,R
  property name : T@"NSString",R
  property device : T@"<MTLDevice>",R

## MTLFunctionLog
  required_instance (4):
      - type  : Q16@0:8  imp=0x7ff8028183e0
      - debugLocation  : @16@0:8  imp=0x7ff8028183ec
      - encoderLabel  : @16@0:8  imp=0x7ff8028183f8
      - function  : @16@0:8  imp=0x7ff802818404
  property type : TQ,R,N
  property encoderLabel : T@"NSString",R,N
  property function : T@"<MTLFunction>",R,N
  property debugLocation : T@"<MTLFunctionLogDebugLocation>",R,N

## MTLFunctionSPI
  required_instance (23):
      - arguments  : @16@0:8  imp=0x7ff802818418
      - importedSymbols  : @16@0:8  imp=0x7ff802818424
      - setRelocations:  : v24@0:8@16  imp=0x7ff802818430
      - bindings  : @16@0:8  imp=0x7ff80281843c
      - bitCodeHash  : r^{?=[32C]}16@0:8  imp=0x7ff802818448
      - bitcodeData  : @16@0:8  imp=0x7ff802818454
      - debugInstrumentationData  : @16@0:8  imp=0x7ff802818460
      - filePath  : @16@0:8  imp=0x7ff80281846c
      - functionHandle  : @16@0:8  imp=0x7ff802818478
      - importedLibraries  : @16@0:8  imp=0x7ff802818484
      - lineNumber  : q16@0:8  imp=0x7ff802818490
      - newArgumentEncoderWithBufferIndex:pipelineLibrary:  : @32@0:8Q16@24  imp=0x7ff80281849c
      - newArgumentEncoderWithBufferIndex:reflection:binaryArchives:  : @40@0:8Q16^@24@32  imp=0x7ff8028184a8
      - newArgumentEncoderWithBufferIndex:reflection:pipelineLibrary:  : @40@0:8Q16^@24@32  imp=0x7ff8028184b4
      - newFunctionWithPluginData:bitcodeType:  : @28@0:8@16C24  imp=0x7ff8028184c0
      - reflectionWithOptions:  : @24@0:8Q16  imp=0x7ff8028184cc
      - reflectionWithOptions:binaryArchives:  : @32@0:8Q16@24  imp=0x7ff8028184d8
      - reflectionWithOptions:completionHandler:  : v32@0:8Q16@?24  imp=0x7ff8028184e4
      - reflectionWithOptions:pipelineLibrary:  : @32@0:8Q16@24  imp=0x7ff8028184f0
      - relocations  : @16@0:8  imp=0x7ff8028184fc
      - renderTargetArrayIndexType  : Q16@0:8  imp=0x7ff802818508
      - returnType  : @16@0:8  imp=0x7ff802818514
      - unpackedFilePath  : @16@0:8  imp=0x7ff802818520
  property filePath : T@"NSString",R,C
  property lineNumber : Tq,R
  property unpackedFilePath : T@"NSString",R,C
  property renderTargetArrayIndexType : TQ,R
  property returnType : T@"MTLType",R
  property arguments : T@"NSArray",R
  property bindings : T@"NSArray",R
  property importedSymbols : T@"NSArray",R
  property importedLibraries : T@"NSArray",R
  property debugInstrumentationData : T@"MTLDebugInstrumentationData",R,N
  property functionHandle : T@"<MTLFunctionHandle>",R,N
  property relocations : T@"NSArray",C,N

## MTLGLDrawable
  required_instance (10):
      - clearDrawable  : i16@0:8  imp=0x7ff802818538
      - height  : i16@0:8  imp=0x7ff802818544
      - lookupIOSurfaceAtIndex:  : @24@0:8Q16  imp=0x7ff802818550
      - setDrawableSurface:mode:colorDepthMode:face:level:volatile:fixedSource:scaleOptions:scaledWidth:scaledHeight:  : i60@0:8I16Q20I28I32I36I40I44I48I52I56  imp=0x7ff80281855c
      - setSwapInterval:limit:  : i24@0:8i16i20  imp=0x7ff802818568
      - setSwapRectX:y:w:h:  : i32@0:8I16I20I24I28  imp=0x7ff802818574
      - surfaceHeight  : i16@0:8  imp=0x7ff802818580
      - surfaceWidth  : i16@0:8  imp=0x7ff80281858c
      - width  : i16@0:8  imp=0x7ff802818598
      - windowMode  : Q16@0:8  imp=0x7ff8028185a4
  optional_instance (1):
      - signalSharedEvent:value:operation:  : i40@0:8@16Q24Q32  imp=0x7ff80281ae18
  property windowMode : TQ,R
  property width : Ti,R
  property height : Ti,R
  property surfaceWidth : Ti,R
  property surfaceHeight : Ti,R

## MTLGPUDebugBufferEncoder
  required_instance (1):
      - encodeBuffers:offsets:withRange:resultOffset:  : @56@0:8r^@16r^Q24{_NSRange=QQ}32^Q48  imp=0x7ff8028185b8

## MTLGPUDebugCommandEncoder
  required_instance (3):
      - encoderID  : I16@0:8  imp=0x7ff8028185d0
      - temporaryBufferWithBytes:length:  : @32@0:8r^v16Q24  imp=0x7ff8028185dc
      - temporaryBufferWithLength:  : @24@0:8Q16  imp=0x7ff8028185e8
  property encoderID : TI,R

## MTLGPUDebugResource
  required_instance (7):
      - length  : Q16@0:8  imp=0x7ff802818600
      - baseObject  : @16@0:8  imp=0x7ff80281860c
      - gpuAddress  : Q16@0:8  imp=0x7ff802818618
      - handleForOffset:  : Q24@0:8Q16  imp=0x7ff802818624
      - underlyingGPUAddress  : Q16@0:8  imp=0x7ff802818630
      - useWithComputeEncoder:usage:  : v32@0:8@16Q24  imp=0x7ff80281863c
      - useWithRenderEncoder:usage:stages:  : v48@0:8@16Q24{optional<unsigned long>=(?=cQ)B}32  imp=0x7ff802818648
  property baseObject : T@"<MTLResource>",R,N
  property length : TQ,R,N
  property gpuAddress : TQ,R,N
  property underlyingGPUAddress : TQ,R,N

## MTLHeap
  required_instance (21):
      - type  : q16@0:8  imp=0x7ff802818660
      - resourceOptions  : Q16@0:8  imp=0x7ff80281866c
      - cpuCacheMode  : Q16@0:8  imp=0x7ff802818678
      - currentAllocatedSize  : Q16@0:8  imp=0x7ff802818684
      - device  : @16@0:8  imp=0x7ff802818690
      - hazardTrackingMode  : Q16@0:8  imp=0x7ff80281869c
      - label  : @16@0:8  imp=0x7ff8028186a8
      - maxAvailableSizeWithAlignment:  : Q24@0:8Q16  imp=0x7ff8028186b4
      - newAccelerationStructureWithDescriptor:  : @24@0:8@16  imp=0x7ff8028186c0
      - newAccelerationStructureWithDescriptor:offset:  : @32@0:8@16Q24  imp=0x7ff8028186cc
      - newAccelerationStructureWithSize:  : @24@0:8Q16  imp=0x7ff8028186d8
      - newAccelerationStructureWithSize:offset:  : @32@0:8Q16Q24  imp=0x7ff8028186e4
      - newBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ff8028186f0
      - newBufferWithLength:options:offset:  : @40@0:8Q16Q24Q32  imp=0x7ff8028186fc
      - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ff802818708
      - newTextureWithDescriptor:offset:  : @32@0:8@16Q24  imp=0x7ff802818714
      - setLabel:  : v24@0:8@16  imp=0x7ff802818720
      - setPurgeableState:  : Q24@0:8Q16  imp=0x7ff80281872c
      - size  : Q16@0:8  imp=0x7ff802818738
      - storageMode  : Q16@0:8  imp=0x7ff802818744
      - usedSize  : Q16@0:8  imp=0x7ff802818750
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
      - formattedDescription:  : @24@0:8Q16  imp=0x7ff802818768
      - memoryPoolId  : Q16@0:8  imp=0x7ff802818774
      - newAccelerationStructureWithSize:offset:resourceIndex:  : @40@0:8Q16Q24Q32  imp=0x7ff802818780
      - newAccelerationStructureWithSize:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ff80281878c
      - unfilteredResourceOptions  : Q16@0:8  imp=0x7ff802818798
  optional_instance (4):
      - detachBacking  : c16@0:8  imp=0x7ff80281ae30
      - gpuAddress  : Q16@0:8  imp=0x7ff80281ae3c
      - protectionOptions  : Q16@0:8  imp=0x7ff80281ae48
      - replaceBackingWithRanges:readOnly:  : c28@0:8@16c24  imp=0x7ff80281ae54
  property unfilteredResourceOptions : TQ,R
  property gpuAddress : TQ,?,R,N
  property protectionOptions : TQ,?,R,N
  property memoryPoolId : TQ,R,N

## MTLIOCommandBuffer
  required_instance (18):
      - error  : @16@0:8  imp=0x7ff8028187b0
      - enqueue  : v16@0:8  imp=0x7ff8028187bc
      - pushDebugGroup:  : v24@0:8@16  imp=0x7ff8028187c8
      - addBarrier  : v16@0:8  imp=0x7ff8028187d4
      - addCompletedHandler:  : v24@0:8@?16  imp=0x7ff8028187e0
      - commit  : v16@0:8  imp=0x7ff8028187ec
      - copyStatusToBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff8028187f8
      - label  : @16@0:8  imp=0x7ff802818804
      - loadBuffer:offset:size:sourceHandle:sourceHandleOffset:  : v56@0:8@16Q24Q32@40Q48  imp=0x7ff802818810
      - loadBytes:size:sourceHandle:sourceHandleOffset:  : v48@0:8^v16Q24@32Q40  imp=0x7ff80281881c
      - loadTexture:slice:level:size:sourceBytesPerRow:sourceBytesPerImage:destinationOrigin:sourceHandle:sourceHandleOffset:  : v120@0:8@16Q24Q32{?=QQQ}40Q64Q72{?=QQQ}80@104Q112  imp=0x7ff802818828
      - popDebugGroup  : v16@0:8  imp=0x7ff802818834
      - setLabel:  : v24@0:8@16  imp=0x7ff802818840
      - signalEvent:value:  : v32@0:8@16Q24  imp=0x7ff80281884c
      - status  : q16@0:8  imp=0x7ff802818858
      - tryCancel  : v16@0:8  imp=0x7ff802818864
      - waitForEvent:value:  : v32@0:8@16Q24  imp=0x7ff802818870
      - waitUntilCompleted  : v16@0:8  imp=0x7ff80281887c
  property label : T@"NSString",C
  property status : Tq,R
  property error : T@"NSError",R

## MTLIOCommandBufferSPI
  required_instance (4):
      - barrier  : v16@0:8  imp=0x7ff802818890
      - encodeSignalEvent:value:  : v32@0:8@16Q24  imp=0x7ff80281889c
      - encodeWaitForEvent:value:  : v32@0:8@16Q24  imp=0x7ff8028188a8
      - globalTraceObjectID  : Q16@0:8  imp=0x7ff8028188b4
  property globalTraceObjectID : TQ,R,N

## MTLIOCommandQueue
  required_instance (5):
      - commandBuffer  : @16@0:8  imp=0x7ff8028188c8
      - commandBufferWithUnretainedReferences  : @16@0:8  imp=0x7ff8028188d4
      - enqueueBarrier  : v16@0:8  imp=0x7ff8028188e0
      - label  : @16@0:8  imp=0x7ff8028188ec
      - setLabel:  : v24@0:8@16  imp=0x7ff8028188f8
  property label : T@"NSString",C

## MTLIOCommandQueueSPI
  required_instance (3):
      - barrier  : v16@0:8  imp=0x7ff802818910
      - device  : @16@0:8  imp=0x7ff80281891c
      - globalTraceObjectID  : Q16@0:8  imp=0x7ff802818928
  property globalTraceObjectID : TQ,R,N
  property device : T@"<MTLDevice>",R

## MTLIOFileHandle
  required_instance (2):
      - label  : @16@0:8  imp=0x7ff802818940
      - setLabel:  : v24@0:8@16  imp=0x7ff80281894c
  property label : T@"NSString",C

## MTLIOHandleSPI
  required_instance (8):
      - decompress:size:offset:stagingBuffer:stagingBufferSize:  : q56@0:8^v16Q24Q32^v40Q48  imp=0x7ff802818960
      - getHandleOffset:offset:  : Q32@0:8Q16Q24  imp=0x7ff80281896c
      - globalTraceObjectID  : Q16@0:8  imp=0x7ff802818978
      - read:size:offset:stagingBuffer:stagingBufferSize:  : q56@0:8^v16Q24Q32^v40Q48  imp=0x7ff802818984
      - read:size:offset:stagingBuffer:stagingBufferSize:needsDecompress:  : q64@0:8^v16Q24Q32^v40Q48*56  imp=0x7ff802818990
      - readIntoStagingBuffer:offset:stagingBuffer:stagingBufferSize:  : ^v48@0:8Q16Q24^v32Q40  imp=0x7ff80281899c
      - readIntoStagingBuffer:offset:stagingBuffer:stagingBufferSize:needsDecompress:  : ^v56@0:8Q16Q24^v32Q40*48  imp=0x7ff8028189a8
      - stagingBufferSize:offset:  : Q32@0:8Q16Q24  imp=0x7ff8028189b4
  optional_instance (1):
      - vnioID  : I16@0:8  imp=0x7ff80281ae68
  property globalTraceObjectID : TQ,R,N
  property vnioID : TI,?,R

## MTLIOScratchBuffer
  required_instance (1):
      - buffer  : @16@0:8  imp=0x7ff8028189c8
  property buffer : T@"<MTLBuffer>",R

## MTLIOScratchBufferAllocator
  required_instance (1):
      - newScratchBufferWithMinimumSize:  : @24@0:8Q16  imp=0x7ff8028189e0

## MTLIndirectCommandBuffer
  required_instance (5):
      - resetWithRange:  : v32@0:8{_NSRange=QQ}16  imp=0x7ff8028189f8
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff802818a04
      - indirectComputeCommandAtIndex:  : @24@0:8Q16  imp=0x7ff802818a10
      - indirectRenderCommandAtIndex:  : @24@0:8Q16  imp=0x7ff802818a1c
      - size  : Q16@0:8  imp=0x7ff802818a28
  property size : TQ,R
  property gpuResourceID : T{MTLResourceID=Q},R

## MTLIndirectCommandBufferSPI
  required_instance (4):
      - uniqueIdentifier  : Q16@0:8  imp=0x7ff802818a40
      - getHeader:headerSize:  : v32@0:8^^v16^Q24  imp=0x7ff802818a4c
      - gpuHandle  : Q16@0:8  imp=0x7ff802818a58
      - storageMode  : Q16@0:8  imp=0x7ff802818a64
  optional_instance (2):
      - gpuAddress  : Q16@0:8  imp=0x7ff80281ae80
      - resourceIndex  : Q16@0:8  imp=0x7ff80281ae8c
  property uniqueIdentifier : TQ,R
  property storageMode : TQ,R
  property gpuAddress : TQ,?,R,N
  property resourceIndex : TQ,?,R,N
  property gpuHandle : TQ,R

## MTLIndirectComputeCommand
  required_instance (11):
      - setKernelBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802818a78
      - clearBarrier  : v16@0:8  imp=0x7ff802818a84
      - concurrentDispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ff802818a90
      - concurrentDispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ff802818a9c
      - reset  : v16@0:8  imp=0x7ff802818aa8
      - setBarrier  : v16@0:8  imp=0x7ff802818ab4
      - setComputePipelineState:  : v24@0:8@16  imp=0x7ff802818ac0
      - setImageblockWidth:height:  : v32@0:8Q16Q24  imp=0x7ff802818acc
      - setKernelBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff802818ad8
      - setStageInRegion:  : v64@0:8{?={?=QQQ}{?=QQQ}}16  imp=0x7ff802818ae4
      - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802818af0

## MTLIndirectComputeCommandSPI
  required_instance (12):
      - dispatchThreadgroupsArguments  : @16@0:8  imp=0x7ff802818b08
      - dispatchThreadsArguments  : @16@0:8  imp=0x7ff802818b14
      - getCommandType  : Q16@0:8  imp=0x7ff802818b20
      - getImageBlockSize  : @16@0:8  imp=0x7ff802818b2c
      - getKernelAttributeStrideAtIndex:  : Q24@0:8Q16  imp=0x7ff802818b38
      - getKernelBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff802818b44
      - getKernelBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ff802818b50
      - getOptimizedStatus  : Q16@0:8  imp=0x7ff802818b5c
      - getPipelineStateUniqueIdentifier  : Q16@0:8  imp=0x7ff802818b68
      - getStageInRegion  : {?={?=QQQ}{?=QQQ}}16@0:8  imp=0x7ff802818b74
      - getThreadgroupMemoryLengthAtIndex:  : Q24@0:8Q16  imp=0x7ff802818b80
      - hasBarrier  : c16@0:8  imp=0x7ff802818b8c

## MTLIndirectRenderCommand
  required_instance (16):
      - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802818ba0
      - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802818bac
      - clearBarrier  : v16@0:8  imp=0x7ff802818bb8
      - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:  : v112@0:8Q16Q24Q32@40Q48@56Q64Q72Q80@88Q96Q104  imp=0x7ff802818bc4
      - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ff802818bd0
      - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ff802818bdc
      - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ff802818be8
      - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:tessellationFactorBuffer:tessellationFactorBufferOffset:tessellationFactorBufferInstanceStride:  : v96@0:8Q16Q24Q32@40Q48Q56Q64@72Q80Q88  imp=0x7ff802818bf4
      - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ff802818c00
      - reset  : v16@0:8  imp=0x7ff802818c0c
      - setBarrier  : v16@0:8  imp=0x7ff802818c18
      - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802818c24
      - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802818c30
      - setObjectThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802818c3c
      - setRenderPipelineState:  : v24@0:8@16  imp=0x7ff802818c48
      - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff802818c54

## MTLIndirectRenderCommandSPI
  required_instance (25):
      - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802818c68
      - clearBarrier  : v16@0:8  imp=0x7ff802818c74
      - drawArguments  : @16@0:8  imp=0x7ff802818c80
      - drawIndexedArguments  : @16@0:8  imp=0x7ff802818c8c
      - drawIndexedPatchesArguments  : @16@0:8  imp=0x7ff802818c98
      - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ff802818ca4
      - drawMeshThreadgroupsArguments  : @16@0:8  imp=0x7ff802818cb0
      - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ff802818cbc
      - drawMeshThreadsArguments  : @16@0:8  imp=0x7ff802818cc8
      - drawPatchesArguments  : @16@0:8  imp=0x7ff802818cd4
      - getCommandType  : Q16@0:8  imp=0x7ff802818ce0
      - getFragmentBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff802818cec
      - getFragmentBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ff802818cf8
      - getMeshBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff802818d04
      - getObjectBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff802818d10
      - getObjectThreadgroupMemoryLengthAtIndex:  : Q24@0:8Q16  imp=0x7ff802818d1c
      - getOptimizedStatus  : Q16@0:8  imp=0x7ff802818d28
      - getPipelineStateUniqueIdentifier  : Q16@0:8  imp=0x7ff802818d34
      - getTessellationFactorArguments  : @16@0:8  imp=0x7ff802818d40
      - getVertexAttributeStrideAtIndex:  : Q24@0:8Q16  imp=0x7ff802818d4c
      - getVertexBufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff802818d58
      - getVertexBufferAtIndex:  : ^v24@0:8Q16  imp=0x7ff802818d64
      - hasBarrier  : c16@0:8  imp=0x7ff802818d70
      - setBarrier  : v16@0:8  imp=0x7ff802818d7c
      - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802818d88

## MTLIntersectionFunctionTable
  required_instance (11):
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff802818da0
      - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802818dac
      - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff802818db8
      - setFunction:atIndex:  : v32@0:8@16Q24  imp=0x7ff802818dc4
      - setFunctions:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802818dd0
      - setOpaqueCurveIntersectionFunctionWithSignature:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802818ddc
      - setOpaqueCurveIntersectionFunctionWithSignature:withRange:  : v40@0:8Q16{_NSRange=QQ}24  imp=0x7ff802818de8
      - setOpaqueTriangleIntersectionFunctionWithSignature:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802818df4
      - setOpaqueTriangleIntersectionFunctionWithSignature:withRange:  : v40@0:8Q16{_NSRange=QQ}24  imp=0x7ff802818e00
      - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff802818e0c
      - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802818e18
  property gpuResourceID : T{MTLResourceID=Q},R

## MTLIntersectionFunctionTableSPI
  required_instance (2):
      - bufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff802818e30
      - gpuHandle  : Q16@0:8  imp=0x7ff802818e3c
  optional_instance (6):
      - uniqueIdentifier  : Q16@0:8  imp=0x7ff80281aea0
      - globalBuffer  : @16@0:8  imp=0x7ff80281aeac
      - globalBufferOffset  : Q16@0:8  imp=0x7ff80281aeb8
      - resourceIndex  : Q16@0:8  imp=0x7ff80281aec4
      - setGlobalBuffer:  : v24@0:8@16  imp=0x7ff80281aed0
      - setGlobalBufferOffset:  : v24@0:8Q16  imp=0x7ff80281aedc
  property resourceIndex : TQ,?,R,N
  property uniqueIdentifier : TQ,?,R
  property globalBuffer : T@"<MTLBuffer>",?,&,N
  property globalBufferOffset : TQ,?,N
  property gpuHandle : TQ,R

## MTLLateEvalEvent

## MTLLegacySVBufferEncoder
  required_instance (1):
      - encodeBuffers:offsets:withRange:resultOffset:  : @56@0:8r^@16r^Q24{_NSRange=QQ}32^Q48  imp=0x7ff802818e50

## MTLLegacySVCommandEncoder
  required_instance (3):
      - encoderID  : I16@0:8  imp=0x7ff802818e68
      - temporaryBufferWithBytes:length:  : @32@0:8r^v16Q24  imp=0x7ff802818e74
      - temporaryBufferWithLength:  : @24@0:8Q16  imp=0x7ff802818e80
  property encoderID : TI,R

## MTLLegacySVResource
  required_instance (7):
      - length  : Q16@0:8  imp=0x7ff802818e98
      - baseObject  : @16@0:8  imp=0x7ff802818ea4
      - gpuAddress  : Q16@0:8  imp=0x7ff802818eb0
      - handleForOffset:  : Q24@0:8Q16  imp=0x7ff802818ebc
      - underlyingGPUAddress  : Q16@0:8  imp=0x7ff802818ec8
      - useWithComputeEncoder:usage:  : v32@0:8@16Q24  imp=0x7ff802818ed4
      - useWithRenderEncoder:usage:stages:  : v48@0:8@16Q24{optional<unsigned long>=(?=cQ)B}32  imp=0x7ff802818ee0
  property baseObject : T@"<MTLResource>",R,N
  property length : TQ,R,N
  property gpuAddress : TQ,R,N
  property underlyingGPUAddress : TQ,R,N

## MTLLibrary
  required_instance (13):
      - type  : q16@0:8  imp=0x7ff802818ef8
      - device  : @16@0:8  imp=0x7ff802818f04
      - functionNames  : @16@0:8  imp=0x7ff802818f10
      - installName  : @16@0:8  imp=0x7ff802818f1c
      - label  : @16@0:8  imp=0x7ff802818f28
      - newFunctionWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff802818f34
      - newFunctionWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff802818f40
      - newFunctionWithName:  : @24@0:8@16  imp=0x7ff802818f4c
      - newFunctionWithName:constantValues:completionHandler:  : v40@0:8@16@24@?32  imp=0x7ff802818f58
      - newFunctionWithName:constantValues:error:  : @40@0:8@16@24^@32  imp=0x7ff802818f64
      - newIntersectionFunctionWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff802818f70
      - newIntersectionFunctionWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff802818f7c
      - setLabel:  : v24@0:8@16  imp=0x7ff802818f88
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property functionNames : T@"NSArray",R
  property type : Tq,R
  property installName : T@"NSString",R

## MTLLibrarySPI
  required_instance (13):
      - bitcodeData  : @16@0:8  imp=0x7ff802818fa0
      - externFunctionNames  : @16@0:8  imp=0x7ff802818fac
      - libraryIdentifier  : @16@0:8  imp=0x7ff802818fb8
      - newExternFunctionWithName:  : @24@0:8@16  imp=0x7ff802818fc4
      - newFunctionWithDescriptor:destinationArchive:error:  : @40@0:8@16@24^@32  imp=0x7ff802818fd0
      - newFunctionWithName:constantValues:functionCache:error:  : @48@0:8@16@24@32^@40  imp=0x7ff802818fdc
      - newFunctionWithName:constantValues:pipelineLibrary:completionHandler:  : v48@0:8@16@24@32@?40  imp=0x7ff802818fe8
      - newFunctionWithName:constantValues:pipelineLibrary:error:  : @48@0:8@16@24@32^@40  imp=0x7ff802818ff4
      - overrideTriple  : @16@0:8  imp=0x7ff802819000
      - serializeToURL:error:  : c32@0:8@16^@24  imp=0x7ff80281900c
      - setOverrideTriple:  : v24@0:8@16  imp=0x7ff802819018
      - setShaderValidationEnabled:  : v20@0:8c16  imp=0x7ff802819024
      - shaderValidationEnabled  : c16@0:8  imp=0x7ff802819030
  property overrideTriple : T@"NSString",C
  property shaderValidationEnabled : Tc,N
  property externFunctionNames : T@"NSArray",R
  property bitcodeData : T@"NSData",R
  property libraryIdentifier : T@"NSUUID",R,C

## MTLMotionEstimationPipeline
  required_instance (2):
      - textureHeight  : Q16@0:8  imp=0x7ff802819048
      - textureWidth  : Q16@0:8  imp=0x7ff802819054
  property textureWidth : TQ,R,N
  property textureHeight : TQ,R,N

## MTLParallelRenderCommandEncoder
  required_instance (7):
      - renderCommandEncoder  : @16@0:8  imp=0x7ff802819068
      - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802819074
      - setColorStoreActionOptions:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802819080
      - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ff80281908c
      - setDepthStoreActionOptions:  : v24@0:8Q16  imp=0x7ff802819098
      - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ff8028190a4
      - setStencilStoreActionOptions:  : v24@0:8Q16  imp=0x7ff8028190b0

## MTLParallelRenderCommandEncoderSPI
  required_instance (2):
      - separateCommits  : c16@0:8  imp=0x7ff8028190c8
      - setSeparateCommits:  : v20@0:8c16  imp=0x7ff8028190d4
  optional_instance (1):
      - sampledRenderCommandEncoderWithProgramInfoBuffer:capacity:  : @32@0:8^(?={?=b8b24IQQ}{?=b8b24IQQ})16Q24  imp=0x7ff80281aef0
  property separateCommits : Tc

## MTLPerformanceStateAssertion
  required_instance (2):
      - requestedPerformanceState  : q16@0:8  imp=0x7ff8028190e8
      - wasPerformanceStateAssertionMaintained  : c16@0:8  imp=0x7ff8028190f4
  property requestedPerformanceState : Tq,R
  property wasPerformanceStateAssertionMaintained : Tc,R

## MTLPipelineLibrary

## MTLPipelineLibrarySPI
  required_instance (13):
      - device  : @16@0:8  imp=0x7ff802819108
      - disableRunTimeCompilation  : c16@0:8  imp=0x7ff802819114
      - functionCache  : @16@0:8  imp=0x7ff802819120
      - label  : @16@0:8  imp=0x7ff80281912c
      - metallibPaths  : @16@0:8  imp=0x7ff802819138
      - newComputePipelineDescriptorWithName:error:  : @32@0:8@16^@24  imp=0x7ff802819144
      - newComputePipelineStateWithName:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff802819150
      - newRenderPipelineDescriptorWithName:error:  : @32@0:8@16^@24  imp=0x7ff80281915c
      - newRenderPipelineStateWithName:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff802819168
      - pipelineCache  : @16@0:8  imp=0x7ff802819174
      - pipelineNames  : @16@0:8  imp=0x7ff802819180
      - setDisableRunTimeCompilation:  : v20@0:8c16  imp=0x7ff80281918c
      - setLabel:  : v24@0:8@16  imp=0x7ff802819198
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property pipelineNames : T@"NSArray",R
  property disableRunTimeCompilation : Tc
  property pipelineCache : T@"<MTLPipelineCache>",R,N
  property functionCache : T@"<MTLPipelineCache>",R,N
  property metallibPaths : T@"NSArray",R

## MTLPipelineStateWithProgramAddressTable
  required_instance (1):
      - pipelineBinaries  : @16@0:8  imp=0x7ff8028191b0

## MTLRasterizationRateMap
  required_instance (10):
      - copyParameterDataToBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff8028191c8
      - device  : @16@0:8  imp=0x7ff8028191d4
      - label  : @16@0:8  imp=0x7ff8028191e0
      - layerCount  : Q16@0:8  imp=0x7ff8028191ec
      - mapPhysicalToScreenCoordinates:forLayer:  : {?=ff}32@0:8{?=ff}16Q24  imp=0x7ff8028191f8
      - mapScreenToPhysicalCoordinates:forLayer:  : {?=ff}32@0:8{?=ff}16Q24  imp=0x7ff802819204
      - parameterBufferSizeAndAlign  : {?=QQ}16@0:8  imp=0x7ff802819210
      - physicalGranularity  : {?=QQQ}16@0:8  imp=0x7ff80281921c
      - physicalSizeForLayer:  : {?=QQQ}24@0:8Q16  imp=0x7ff802819228
      - screenSize  : {?=QQQ}16@0:8  imp=0x7ff802819234
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",R
  property screenSize : T{?=QQQ},R
  property physicalGranularity : T{?=QQQ},R
  property layerCount : TQ,R
  property parameterBufferSizeAndAlign : T{?=QQ},R

## MTLRasterizationRateMapSPI
  required_instance (4):
      - formattedDescription:  : @24@0:8Q16  imp=0x7ff802819248
      - minFactor  : f16@0:8  imp=0x7ff802819254
      - mutability  : Q16@0:8  imp=0x7ff802819260
      - resetUsingDescriptor:  : v24@0:8@16  imp=0x7ff80281926c
  property mutability : TQ,R,N
  property minFactor : Tf,R,N

## MTLRenderCommandEncoder
  required_instance (129):
      - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802819280
      - setScissorRect:  : v48@0:8{?=QQQQ}16  imp=0x7ff80281928c
      - setTileSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802819298
      - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff8028192a4
      - useHeap:stages:  : v32@0:8@16Q24  imp=0x7ff8028192b0
      - setMeshSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8028192bc
      - setVisibilityResultMode:offset:  : v32@0:8Q16Q24  imp=0x7ff8028192c8
      - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ff8028192d4
      - dispatchThreadsPerTile:  : v40@0:8{?=QQQ}16  imp=0x7ff8028192e0
      - drawIndexedPatches:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v72@0:8Q16@24Q32@40Q48@56Q64  imp=0x7ff8028192ec
      - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:  : v88@0:8Q16Q24Q32@40Q48@56Q64Q72Q80  imp=0x7ff8028192f8
      - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:  : v56@0:8Q16Q24Q32@40Q48  imp=0x7ff802819304
      - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:  : v64@0:8Q16Q24Q32@40Q48Q56  imp=0x7ff802819310
      - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ff80281931c
      - drawIndexedPrimitives:indexType:indexBuffer:indexBufferOffset:indirectBuffer:indirectBufferOffset:  : v64@0:8Q16Q24@32Q40@48Q56  imp=0x7ff802819328
      - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ff802819334
      - drawMeshThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v80@0:8@16Q24{?=QQQ}32{?=QQQ}56  imp=0x7ff802819340
      - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ff80281934c
      - drawPatches:patchIndexBuffer:patchIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v56@0:8Q16@24Q32@40Q48  imp=0x7ff802819358
      - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:  : v72@0:8Q16Q24Q32@40Q48Q56Q64  imp=0x7ff802819364
      - drawPrimitives:indirectBuffer:indirectBufferOffset:  : v40@0:8Q16@24Q32  imp=0x7ff802819370
      - drawPrimitives:vertexStart:vertexCount:  : v40@0:8Q16Q24Q32  imp=0x7ff80281937c
      - drawPrimitives:vertexStart:vertexCount:instanceCount:  : v48@0:8Q16Q24Q32Q40  imp=0x7ff802819388
      - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ff802819394
      - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff8028193a0
      - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff8028193ac
      - memoryBarrierWithResources:count:afterStages:beforeStages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ff8028193b8
      - memoryBarrierWithScope:afterStages:beforeStages:  : v40@0:8Q16Q24Q32  imp=0x7ff8028193c4
      - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ff8028193d0
      - setBlendColorRed:green:blue:alpha:  : v32@0:8f16f20f24f28  imp=0x7ff8028193dc
      - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ff8028193e8
      - setColorStoreActionOptions:atIndex:  : v32@0:8Q16Q24  imp=0x7ff8028193f4
      - setCullMode:  : v24@0:8Q16  imp=0x7ff802819400
      - setDepthBias:slopeScale:clamp:  : v28@0:8f16f20f24  imp=0x7ff80281940c
      - setDepthClipMode:  : v24@0:8Q16  imp=0x7ff802819418
      - setDepthStencilState:  : v24@0:8@16  imp=0x7ff802819424
      - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ff802819430
      - setDepthStoreActionOptions:  : v24@0:8Q16  imp=0x7ff80281943c
      - setFragmentAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff802819448
      - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802819454
      - setFragmentBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802819460
      - setFragmentBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff80281946c
      - setFragmentBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff802819478
      - setFragmentIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff802819484
      - setFragmentIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802819490
      - setFragmentSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff80281949c
      - setFragmentSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ff8028194a8
      - setFragmentSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ff8028194b4
      - setFragmentSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8028194c0
      - setFragmentTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff8028194cc
      - setFragmentTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8028194d8
      - setFragmentVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8028194e4
      - setFragmentVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8028194f0
      - setFrontFacingWinding:  : v24@0:8Q16  imp=0x7ff8028194fc
      - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802819508
      - setMeshBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802819514
      - setMeshBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff802819520
      - setMeshBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff80281952c
      - setMeshSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff802819538
      - setMeshSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ff802819544
      - setMeshSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ff802819550
      - setMeshTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff80281955c
      - setMeshTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802819568
      - setObjectBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802819574
      - setObjectBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff802819580
      - setObjectBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff80281958c
      - setObjectSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff802819598
      - setObjectSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ff8028195a4
      - setObjectSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ff8028195b0
      - setObjectSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8028195bc
      - setObjectTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff8028195c8
      - setObjectTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8028195d4
      - setObjectThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ff8028195e0
      - setRenderPipelineState:  : v24@0:8@16  imp=0x7ff8028195ec
      - setScissorRects:count:  : v32@0:8r^{?=QQQQ}16Q24  imp=0x7ff8028195f8
      - setStencilFrontReferenceValue:backReferenceValue:  : v24@0:8I16I20  imp=0x7ff802819604
      - setStencilReferenceValue:  : v20@0:8I16  imp=0x7ff802819610
      - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ff80281961c
      - setStencilStoreActionOptions:  : v24@0:8Q16  imp=0x7ff802819628
      - setTessellationFactorBuffer:offset:instanceStride:  : v40@0:8@16Q24Q32  imp=0x7ff802819634
      - setTessellationFactorScale:  : v20@0:8f16  imp=0x7ff802819640
      - setThreadgroupMemoryLength:offset:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ff80281964c
      - setTileAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff802819658
      - setTileBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802819664
      - setTileBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802819670
      - setTileBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff80281967c
      - setTileBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff802819688
      - setTileIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff802819694
      - setTileIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8028196a0
      - setTileSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff8028196ac
      - setTileSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ff8028196b8
      - setTileSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ff8028196c4
      - setTileTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff8028196d0
      - setTileTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8028196dc
      - setTileVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8028196e8
      - setTileVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8028196f4
      - setTriangleFillMode:  : v24@0:8Q16  imp=0x7ff802819700
      - setVertexAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80281970c
      - setVertexAmplificationCount:viewMappings:  : v32@0:8Q16r^{?=II}24  imp=0x7ff802819718
      - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ff802819724
      - setVertexBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802819730
      - setVertexBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ff80281973c
      - setVertexBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ff802819748
      - setVertexBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff802819754
      - setVertexBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff802819760
      - setVertexBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ff80281976c
      - setVertexIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff802819778
      - setVertexIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802819784
      - setVertexSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff802819790
      - setVertexSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ff80281979c
      - setVertexSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ff8028197a8
      - setVertexSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8028197b4
      - setVertexTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff8028197c0
      - setVertexTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8028197cc
      - setVertexVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff8028197d8
      - setVertexVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8028197e4
      - setViewport:  : v64@0:8{?=dddddd}16  imp=0x7ff8028197f0
      - setViewports:count:  : v32@0:8r^{?=dddddd}16Q24  imp=0x7ff8028197fc
      - textureBarrier  : v16@0:8  imp=0x7ff802819808
      - tileHeight  : Q16@0:8  imp=0x7ff802819814
      - tileWidth  : Q16@0:8  imp=0x7ff802819820
      - updateFence:afterStages:  : v32@0:8@16Q24  imp=0x7ff80281982c
      - useHeap:  : v24@0:8@16  imp=0x7ff802819838
      - useHeaps:count:stages:  : v40@0:8r^@16Q24Q32  imp=0x7ff802819844
      - useResource:usage:  : v32@0:8@16Q24  imp=0x7ff802819850
      - useResource:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ff80281985c
      - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ff802819868
      - useResources:count:usage:stages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ff802819874
      - waitForFence:beforeStages:  : v32@0:8@16Q24  imp=0x7ff802819880
  property tileWidth : TQ,R
  property tileHeight : TQ,R

## MTLRenderCommandEncoderSPI
  required_instance (36):
      - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802819898
      - setMeshSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8028198a4
      - addSplitHandler:  : v24@0:8@?16  imp=0x7ff8028198b0
      - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ff8028198bc
      - drawMeshThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v80@0:8@16Q24{?=QQQ}32{?=QQQ}56  imp=0x7ff8028198c8
      - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ff8028198d4
      - isMemorylessRender  : c16@0:8  imp=0x7ff8028198e0
      - setDepthClipModeSPI:  : v24@0:8Q16  imp=0x7ff8028198ec
      - setFragmentTexture:atTextureIndex:samplerState:atSamplerIndex:  : v48@0:8@16Q24@32Q40  imp=0x7ff8028198f8
      - setLineWidth:  : v20@0:8f16  imp=0x7ff802819904
      - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff802819910
      - setMeshBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80281991c
      - setMeshBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff802819928
      - setMeshBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff802819934
      - setMeshSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff802819940
      - setMeshSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ff80281994c
      - setMeshSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ff802819958
      - setMeshTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff802819964
      - setMeshTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802819970
      - setMeshVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80281997c
      - setMeshVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802819988
      - setObjectBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802819994
      - setObjectBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff8028199a0
      - setObjectBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ff8028199ac
      - setObjectSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff8028199b8
      - setObjectSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ff8028199c4
      - setObjectSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ff8028199d0
      - setObjectSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8028199dc
      - setObjectTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff8028199e8
      - setObjectTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff8028199f4
      - setObjectThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ff802819a00
      - setObjectVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff802819a0c
      - setObjectVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff802819a18
      - setVertexAmplificationMode:value:  : v32@0:8Q16Q24  imp=0x7ff802819a24
      - useResidencySet:  : v24@0:8@16  imp=0x7ff802819a30
      - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff802819a3c
  optional_instance (30):
      - setDepthCleared  : v16@0:8  imp=0x7ff80281af08
      - dispatchThreadsPerTile:inRegion:  : v88@0:8{?=QQQ}16{?={?=QQQ}{?=QQQ}}40  imp=0x7ff80281af14
      - dispatchThreadsPerTile:inRegion:withRenderTargetArrayIndex:  : v92@0:8{?=QQQ}16{?={?=QQQ}{?=QQQ}}40I88  imp=0x7ff80281af20
      - enableNullBufferBinds:  : v20@0:8c16  imp=0x7ff80281af2c
      - setAlphaTestReferenceValue:  : v20@0:8f16  imp=0x7ff80281af38
      - setClipPlane:p2:p3:p4:atIndex:  : v40@0:8f16f20f24f28Q32  imp=0x7ff80281af44
      - setColorResolveTexture:slice:depthPlane:level:atIndex:  : v56@0:8@16Q24Q32Q40Q48  imp=0x7ff80281af50
      - setColorResolveTexture:slice:depthPlane:level:yInvert:atIndex:  : v60@0:8@16Q24Q32Q40c48Q52  imp=0x7ff80281af5c
      - setCommandDataCorruptModeSPI:  : v24@0:8Q16  imp=0x7ff80281af68
      - setDepthResolveTexture:slice:depthPlane:level:  : v48@0:8@16Q24Q32Q40  imp=0x7ff80281af74
      - setDepthResolveTexture:slice:depthPlane:level:yInvert:  : v52@0:8@16Q24Q32Q40c48  imp=0x7ff80281af80
      - setFragmentSamplerState:lodMinClamp:lodMaxClamp:lodBias:atIndex:  : v44@0:8@16f24f28f32Q36  imp=0x7ff80281af8c
      - setMeshAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80281af98
      - setMeshIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80281afa4
      - setMeshIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80281afb0
      - setObjectAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80281afbc
      - setObjectIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80281afc8
      - setObjectIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80281afd4
      - setPointSize:  : v20@0:8f16  imp=0x7ff80281afe0
      - setPrimitiveRestartEnabled:  : v20@0:8c16  imp=0x7ff80281afec
      - setPrimitiveRestartEnabled:index:  : v28@0:8c16Q20  imp=0x7ff80281aff8
      - setProvokingVertexMode:  : v24@0:8Q16  imp=0x7ff80281b004
      - setStencilCleared  : v16@0:8  imp=0x7ff80281b010
      - setStencilResolveTexture:slice:depthPlane:level:  : v48@0:8@16Q24Q32Q40  imp=0x7ff80281b01c
      - setStencilResolveTexture:slice:depthPlane:level:yInvert:  : v52@0:8@16Q24Q32Q40c48  imp=0x7ff80281b028
      - setTransformFeedbackState:  : v24@0:8Q16  imp=0x7ff80281b034
      - setTriangleFrontFillMode:backFillMode:  : v32@0:8Q16Q24  imp=0x7ff80281b040
      - setVertexSamplerState:lodMinClamp:lodMaxClamp:lodBias:atIndex:  : v44@0:8@16f24f28f32Q36  imp=0x7ff80281b04c
      - setViewportTransformEnabled:  : v20@0:8c16  imp=0x7ff80281b058
      - useResourceGroup:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ff80281b064

## MTLRenderPipelineState
  required_instance (18):
      - maxTotalThreadgroupsPerMeshGrid  : Q16@0:8  imp=0x7ff802819a50
      - device  : @16@0:8  imp=0x7ff802819a5c
      - functionHandleWithFunction:stage:  : @32@0:8@16Q24  imp=0x7ff802819a68
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff802819a74
      - imageblockMemoryLengthForDimensions:  : Q40@0:8{?=QQQ}16  imp=0x7ff802819a80
      - imageblockSampleLength  : Q16@0:8  imp=0x7ff802819a8c
      - label  : @16@0:8  imp=0x7ff802819a98
      - maxTotalThreadsPerMeshThreadgroup  : Q16@0:8  imp=0x7ff802819aa4
      - maxTotalThreadsPerObjectThreadgroup  : Q16@0:8  imp=0x7ff802819ab0
      - maxTotalThreadsPerThreadgroup  : Q16@0:8  imp=0x7ff802819abc
      - meshThreadExecutionWidth  : Q16@0:8  imp=0x7ff802819ac8
      - newIntersectionFunctionTableWithDescriptor:stage:  : @32@0:8@16Q24  imp=0x7ff802819ad4
      - newRenderPipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ff802819ae0
      - newVisibleFunctionTableWithDescriptor:stage:  : @32@0:8@16Q24  imp=0x7ff802819aec
      - objectThreadExecutionWidth  : Q16@0:8  imp=0x7ff802819af8
      - shaderValidation  : q16@0:8  imp=0x7ff802819b04
      - supportIndirectCommandBuffers  : c16@0:8  imp=0x7ff802819b10
      - threadgroupSizeMatchesTileSize  : c16@0:8  imp=0x7ff802819b1c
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
      - uniqueIdentifier  : Q16@0:8  imp=0x7ff802819b30
      - setEmulationMeshMaxVertexCount:  : v24@0:8Q16  imp=0x7ff802819b3c
      - tileFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ff802819b48
      - meshFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ff802819b54
      - allocatedSize  : Q16@0:8  imp=0x7ff802819b60
      - emulationMeshMaxPrimitiveCount  : Q16@0:8  imp=0x7ff802819b6c
      - emulationMeshMaxVertexCount  : Q16@0:8  imp=0x7ff802819b78
      - emulationMeshPrefixSum1PSO  : @16@0:8  imp=0x7ff802819b84
      - emulationMeshPrefixSum2PSO  : @16@0:8  imp=0x7ff802819b90
      - emulationMeshPrefixSum3PSO  : @16@0:8  imp=0x7ff802819b9c
      - emulationMeshShaderIntermediateBufferSlot  : Q16@0:8  imp=0x7ff802819ba8
      - emulationMeshShaderPSO  : @16@0:8  imp=0x7ff802819bb4
      - emulationMeshSize  : Q16@0:8  imp=0x7ff802819bc0
      - emulationNoObjectPrefixSumPSO  : @16@0:8  imp=0x7ff802819bcc
      - emulationObjectPrefixSumPSO  : @16@0:8  imp=0x7ff802819bd8
      - emulationObjectShaderIntermediateBufferSlot  : Q16@0:8  imp=0x7ff802819be4
      - emulationObjectShaderPSO  : @16@0:8  imp=0x7ff802819bf0
      - emulationPayloadMemoryLength  : Q16@0:8  imp=0x7ff802819bfc
      - emulationPrimitiveTopology  : Q16@0:8  imp=0x7ff802819c08
      - emulationVertexShaderIntermediateBufferSlot  : Q16@0:8  imp=0x7ff802819c14
      - fragmentDebugInstrumentationData  : @16@0:8  imp=0x7ff802819c20
      - fragmentFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ff802819c2c
      - getFragmentShaderTelemetryID  : I16@0:8  imp=0x7ff802819c38
      - getVertexShaderTelemetryID  : I16@0:8  imp=0x7ff802819c44
      - gpuHandle  : Q16@0:8  imp=0x7ff802819c50
      - maxTotalThreadsPerMeshThreadgroup  : Q16@0:8  imp=0x7ff802819c5c
      - maxTotalThreadsPerObjectThreadgroup  : Q16@0:8  imp=0x7ff802819c68
      - meshDebugInstrumentationData  : @16@0:8  imp=0x7ff802819c74
      - meshThreadExecutionWidth  : Q16@0:8  imp=0x7ff802819c80
      - newFragmentIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff802819c8c
      - newFragmentShaderDebugInfo  : @16@0:8  imp=0x7ff802819c98
      - newRenderPipelineStateWithAdditionalBinaryFunctions:fragmentAdditionalBinaryFunctions:error:  : @40@0:8@16@24^@32  imp=0x7ff802819ca4
      - newTileIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff802819cb0
      - newTileRenderPipelineStateWithAdditionalBinaryFunctions:error:  : @32@0:8@16^@24  imp=0x7ff802819cbc
      - newVertexIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff802819cc8
      - newVertexShaderDebugInfo  : @16@0:8  imp=0x7ff802819cd4
      - newVisibleFunctionTableFromFragmentStageWithDescriptor:  : @24@0:8@16  imp=0x7ff802819ce0
      - newVisibleFunctionTableFromMeshStageWithDescriptor:  : @24@0:8@16  imp=0x7ff802819cec
      - newVisibleFunctionTableFromObjectStageWithDescriptor:  : @24@0:8@16  imp=0x7ff802819cf8
      - newVisibleFunctionTableFromTileStageWithDescriptor:  : @24@0:8@16  imp=0x7ff802819d04
      - newVisibleFunctionTableFromVertexStageWithDescriptor:  : @24@0:8@16  imp=0x7ff802819d10
      - objectDebugInstrumentationData  : @16@0:8  imp=0x7ff802819d1c
      - objectFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ff802819d28
      - objectThreadExecutionWidth  : Q16@0:8  imp=0x7ff802819d34
      - setEmulationMeshMaxPrimitiveCount:  : v24@0:8Q16  imp=0x7ff802819d40
      - setEmulationMeshShaderIntermediateBufferSlot:  : v24@0:8Q16  imp=0x7ff802819d4c
      - setEmulationMeshShaderPSO:  : v24@0:8@16  imp=0x7ff802819d58
      - setEmulationMeshSize:  : v24@0:8Q16  imp=0x7ff802819d64
      - setEmulationObjectShaderIntermediateBufferSlot:  : v24@0:8Q16  imp=0x7ff802819d70
      - setEmulationObjectShaderPSO:  : v24@0:8@16  imp=0x7ff802819d7c
      - setEmulationPayloadMemoryLength:  : v24@0:8Q16  imp=0x7ff802819d88
      - setEmulationPrimitiveTopology:  : v24@0:8Q16  imp=0x7ff802819d94
      - setEmulationVertexShaderIntermediateBufferSlot:  : v24@0:8Q16  imp=0x7ff802819da0
      - setUsesMeshShaderEmulation:  : v20@0:8c16  imp=0x7ff802819dac
      - shaderValidationState  : q16@0:8  imp=0x7ff802819db8
      - textureWriteRoundingMode  : q16@0:8  imp=0x7ff802819dc4
      - tileDebugInstrumentationData  : @16@0:8  imp=0x7ff802819dd0
      - usesMeshShaderEmulation  : c16@0:8  imp=0x7ff802819ddc
      - vertexDebugInstrumentationData  : @16@0:8  imp=0x7ff802819de8
      - vertexFunctionHandleWithFunction:  : @24@0:8@16  imp=0x7ff802819df4
  optional_instance (5):
      - explicitVisibilityGroupID  : I16@0:8  imp=0x7ff80281b078
      - gpuAddress  : Q16@0:8  imp=0x7ff80281b084
      - newMeshIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff80281b090
      - newObjectIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff80281b09c
      - resourceIndex  : Q16@0:8  imp=0x7ff80281b0a8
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

## MTLResidencySet
  required_instance (14):
      - allocationCount  : Q16@0:8  imp=0x7ff802819e08
      - addAllocation:  : v24@0:8@16  imp=0x7ff802819e14
      - addAllocations:count:  : v32@0:8r^@16Q24  imp=0x7ff802819e20
      - allAllocations  : @16@0:8  imp=0x7ff802819e2c
      - allocatedSize  : Q16@0:8  imp=0x7ff802819e38
      - commit  : v16@0:8  imp=0x7ff802819e44
      - containsAllocation:  : c24@0:8@16  imp=0x7ff802819e50
      - device  : @16@0:8  imp=0x7ff802819e5c
      - endResidency  : v16@0:8  imp=0x7ff802819e68
      - label  : @16@0:8  imp=0x7ff802819e74
      - removeAllAllocations  : v16@0:8  imp=0x7ff802819e80
      - removeAllocation:  : v24@0:8@16  imp=0x7ff802819e8c
      - removeAllocations:count:  : v32@0:8r^@16Q24  imp=0x7ff802819e98
      - requestResidency  : v16@0:8  imp=0x7ff802819ea4
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",R
  property allocatedSize : TQ,R
  property allAllocations : T@"NSArray",R,C
  property allocationCount : TQ,R

## MTLResidencySetSPI
  optional_instance (6):
      - allCommittedAllocations  : @16@0:8  imp=0x7ff80281b0c0
      - currentGeneration  : Q16@0:8  imp=0x7ff80281b0cc
      - expiredGeneration  : Q16@0:8  imp=0x7ff80281b0d8
      - generationForAllocation:  : Q24@0:8@16  imp=0x7ff80281b0e4
      - setCurrentGeneration:  : v24@0:8Q16  imp=0x7ff80281b0f0
      - setExpiredGeneration:  : v24@0:8Q16  imp=0x7ff80281b0fc
  property allCommittedAllocations : T@"NSArray",?,R,C
  property currentGeneration : TQ,?,N
  property expiredGeneration : TQ,?,N

## MTLResource
  required_instance (14):
      - resourceOptions  : Q16@0:8  imp=0x7ff802819eb8
      - allocatedSize  : Q16@0:8  imp=0x7ff802819ec4
      - cpuCacheMode  : Q16@0:8  imp=0x7ff802819ed0
      - device  : @16@0:8  imp=0x7ff802819edc
      - hazardTrackingMode  : Q16@0:8  imp=0x7ff802819ee8
      - heap  : @16@0:8  imp=0x7ff802819ef4
      - heapOffset  : Q16@0:8  imp=0x7ff802819f00
      - isAliasable  : c16@0:8  imp=0x7ff802819f0c
      - label  : @16@0:8  imp=0x7ff802819f18
      - makeAliasable  : v16@0:8  imp=0x7ff802819f24
      - setLabel:  : v24@0:8@16  imp=0x7ff802819f30
      - setOwnerWithIdentity:  : i20@0:8I16  imp=0x7ff802819f3c
      - setPurgeableState:  : Q24@0:8Q16  imp=0x7ff802819f48
      - storageMode  : Q16@0:8  imp=0x7ff802819f54
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property cpuCacheMode : TQ,R
  property storageMode : TQ,R
  property hazardTrackingMode : TQ,R
  property resourceOptions : TQ,R
  property heap : T@"<MTLHeap>",R
  property heapOffset : TQ,R
  property allocatedSize : TQ,R

## MTLResourceGroupSPI
  required_instance (1):
      - containsResource:  : c24@0:8@16  imp=0x7ff802819f68

## MTLResourceSPI
  required_instance (12):
      - isWriteComplete  : c16@0:8  imp=0x7ff802819f80
      - allocationID  : Q16@0:8  imp=0x7ff802819f8c
      - doesAliasAllResources:count:  : c32@0:8r^@16Q24  imp=0x7ff802819f98
      - doesAliasAnyResources:count:  : c32@0:8r^@16Q24  imp=0x7ff802819fa4
      - doesAliasResource:  : c24@0:8@16  imp=0x7ff802819fb0
      - isComplete  : c16@0:8  imp=0x7ff802819fbc
      - isPurgeable  : c16@0:8  imp=0x7ff802819fc8
      - protectionOptions  : Q16@0:8  imp=0x7ff802819fd4
      - responsibleProcess  : i16@0:8  imp=0x7ff802819fe0
      - setResponsibleProcess:  : v20@0:8i16  imp=0x7ff802819fec
      - unfilteredResourceOptions  : Q16@0:8  imp=0x7ff802819ff8
      - waitUntilComplete  : v16@0:8  imp=0x7ff80281a004
  optional_instance (1):
      - setOwnerWithIdentity:  : i20@0:8I16  imp=0x7ff80281b110
  property responsibleProcess : Ti
  property allocationID : TQ,R
  property protectionOptions : TQ,R
  property unfilteredResourceOptions : TQ,R

## MTLResourceStateCommandEncoder
  optional_instance (6):
      - updateTextureMappings:mode:regions:mipLevels:slices:numRegions:  : v64@0:8@16Q24r^{?={?=QQQ}{?=QQQ}}32r^Q40r^Q48Q56  imp=0x7ff80281b128
      - moveTextureMappingsFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v136@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112  imp=0x7ff80281b134
      - updateFence:  : v24@0:8@16  imp=0x7ff80281b140
      - updateTextureMapping:mode:indirectBuffer:indirectBufferOffset:  : v48@0:8@16Q24@32Q40  imp=0x7ff80281b14c
      - updateTextureMapping:mode:region:mipLevel:slice:  : v96@0:8@16Q24{?={?=QQQ}{?=QQQ}}32Q80Q88  imp=0x7ff80281b158
      - waitForFence:  : v24@0:8@16  imp=0x7ff80281b164

## MTLResourceStateCommandEncoderSPI
  optional_instance (1):
      - copyMappingStateFromTexture:mipLevel:slice:toBuffer:offset:numTiles:  : v64@0:8@16Q24Q32@40Q48Q56  imp=0x7ff80281b178

## MTLSamplerState
  required_instance (3):
      - device  : @16@0:8  imp=0x7ff80281a018
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff80281a024
      - label  : @16@0:8  imp=0x7ff80281a030
  property label : T@"NSString",R
  property device : T@"<MTLDevice>",R
  property gpuResourceID : T{MTLResourceID=Q},R

## MTLSamplerStateSPI
  required_instance (1):
      - pixelFormat  : Q16@0:8  imp=0x7ff80281a048
  optional_instance (4):
      - uniqueIdentifier  : Q16@0:8  imp=0x7ff80281b190
      - gpuAddress  : Q16@0:8  imp=0x7ff80281b19c
      - gpuHandle  : Q16@0:8  imp=0x7ff80281b1a8
      - resourceIndex  : Q16@0:8  imp=0x7ff80281b1b4
  property pixelFormat : TQ,R,N
  property resourceIndex : TQ,?,R,N
  property gpuAddress : TQ,?,R,N
  property uniqueIdentifier : TQ,?,R
  property gpuHandle : TQ,?,R

## MTLSharedEvent
  required_instance (5):
      - newSharedEventHandle  : @16@0:8  imp=0x7ff80281a060
      - notifyListener:atValue:block:  : v40@0:8@16Q24@?32  imp=0x7ff80281a06c
      - setSignaledValue:  : v24@0:8Q16  imp=0x7ff80281a078
      - signaledValue  : Q16@0:8  imp=0x7ff80281a084
      - waitUntilSignaledValue:timeoutMS:  : c32@0:8Q16Q24  imp=0x7ff80281a090
  property signaledValue : TQ

## MTLSharedEventSPI
  required_instance (2):
      - IOSurfaceSharedEvent  : @16@0:8  imp=0x7ff80281a0a8
      - supportsRollback  : c16@0:8  imp=0x7ff80281a0b4
  property IOSurfaceSharedEvent : T@"IOSurfaceSharedEvent",R,N
  property supportsRollback : Tc,R

## MTLTexture
  required_instance (34):
      - swizzle  : {?=CCCC}16@0:8  imp=0x7ff80281a0c8
      - compressionType  : q16@0:8  imp=0x7ff80281a0d4
      - allowGPUOptimizedContents  : c16@0:8  imp=0x7ff80281a0e0
      - arrayLength  : Q16@0:8  imp=0x7ff80281a0ec
      - buffer  : @16@0:8  imp=0x7ff80281a0f8
      - bufferBytesPerRow  : Q16@0:8  imp=0x7ff80281a104
      - bufferOffset  : Q16@0:8  imp=0x7ff80281a110
      - depth  : Q16@0:8  imp=0x7ff80281a11c
      - getBytes:bytesPerRow:bytesPerImage:fromRegion:mipmapLevel:slice:  : v104@0:8^v16Q24Q32{?={?=QQQ}{?=QQQ}}40Q88Q96  imp=0x7ff80281a128
      - getBytes:bytesPerRow:fromRegion:mipmapLevel:  : v88@0:8^v16Q24{?={?=QQQ}{?=QQQ}}32Q80  imp=0x7ff80281a134
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff80281a140
      - height  : Q16@0:8  imp=0x7ff80281a14c
      - iosurface  : ^{__IOSurface=}16@0:8  imp=0x7ff80281a158
      - iosurfacePlane  : Q16@0:8  imp=0x7ff80281a164
      - isFramebufferOnly  : c16@0:8  imp=0x7ff80281a170
      - isShareable  : c16@0:8  imp=0x7ff80281a17c
      - mipmapLevelCount  : Q16@0:8  imp=0x7ff80281a188
      - newRemoteTextureViewForDevice:  : @24@0:8@16  imp=0x7ff80281a194
      - newSharedTextureHandle  : @16@0:8  imp=0x7ff80281a1a0
      - newTextureViewWithPixelFormat:  : @24@0:8Q16  imp=0x7ff80281a1ac
      - newTextureViewWithPixelFormat:textureType:levels:slices:  : @64@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48  imp=0x7ff80281a1b8
      - newTextureViewWithPixelFormat:textureType:levels:slices:swizzle:  : @68@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48{?=CCCC}64  imp=0x7ff80281a1c4
      - parentRelativeLevel  : Q16@0:8  imp=0x7ff80281a1d0
      - parentRelativeSlice  : Q16@0:8  imp=0x7ff80281a1dc
      - parentTexture  : @16@0:8  imp=0x7ff80281a1e8
      - pixelFormat  : Q16@0:8  imp=0x7ff80281a1f4
      - remoteStorageTexture  : @16@0:8  imp=0x7ff80281a200
      - replaceRegion:mipmapLevel:slice:withBytes:bytesPerRow:bytesPerImage:  : v104@0:8{?={?=QQQ}{?=QQQ}}16Q64Q72r^v80Q88Q96  imp=0x7ff80281a20c
      - replaceRegion:mipmapLevel:withBytes:bytesPerRow:  : v88@0:8{?={?=QQQ}{?=QQQ}}16Q64r^v72Q80  imp=0x7ff80281a218
      - rootResource  : @16@0:8  imp=0x7ff80281a224
      - sampleCount  : Q16@0:8  imp=0x7ff80281a230
      - textureType  : Q16@0:8  imp=0x7ff80281a23c
      - usage  : Q16@0:8  imp=0x7ff80281a248
      - width  : Q16@0:8  imp=0x7ff80281a254
  optional_instance (3):
      - tailSizeInBytes  : Q16@0:8  imp=0x7ff80281b1c8
      - firstMipmapInTail  : Q16@0:8  imp=0x7ff80281b1d4
      - isSparse  : c16@0:8  imp=0x7ff80281b1e0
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
      - formattedDescription:  : @24@0:8Q16  imp=0x7ff80281a268

## MTLTextureLayout
  required_instance (7):
      - copyFromTextureMemory:textureSlice:textureLevel:textureRegion:toLinearBytes:linearOffset:linearBytesPerRow:linearBytesPerImage:  : v120@0:8r^v16Q24Q32{?={?=QQQ}{?=QQQ}}40^v88Q96Q104Q112  imp=0x7ff80281a280
      - copyFromLinearBytes:linearOffset:linearBytesPerRow:linearBytesPerImage:toTextureMemory:textureSlice:textureLevel:textureRegion:  : v120@0:8r^v16Q24Q32Q40^v48Q56Q64{?={?=QQQ}{?=QQQ}}72  imp=0x7ff80281a28c
      - copyGranularity  : {?=QQQ}16@0:8  imp=0x7ff80281a298
      - alignment  : Q16@0:8  imp=0x7ff80281a2a4
      - finalizeTextureMemory:  : v24@0:8^v16  imp=0x7ff80281a2b0
      - size  : Q16@0:8  imp=0x7ff80281a2bc
      - watermark  : {?=[2Q]}16@0:8  imp=0x7ff80281a2c8
  optional_instance (1):
      - initializeTextureMemory:  : v24@0:8^v16  imp=0x7ff80281b1f8
  property size : TQ,R
  property alignment : TQ,R
  property copyGranularity : T{?=QQQ},R
  property watermark : T{?=[2Q]},R

## MTLTextureSPI
  required_instance (12):
      - colorSpaceConversionMatrix  : Q16@0:8  imp=0x7ff80281a2e0
      - compressionFeedback  : q16@0:8  imp=0x7ff80281a2ec
      - compressionFootprint  : Q16@0:8  imp=0x7ff80281a2f8
      - didModifyData  : v16@0:8  imp=0x7ff80281a304
      - gpuHandle  : Q16@0:8  imp=0x7ff80281a310
      - iosurface  : ^{__IOSurface=}16@0:8  imp=0x7ff80281a31c
      - iosurfacePlane  : Q16@0:8  imp=0x7ff80281a328
      - isCompressed  : c16@0:8  imp=0x7ff80281a334
      - isDrawable  : c16@0:8  imp=0x7ff80281a340
      - numFaces  : Q16@0:8  imp=0x7ff80281a34c
      - rotation  : Q16@0:8  imp=0x7ff80281a358
      - swizzleKey  : I16@0:8  imp=0x7ff80281a364
  optional_instance (10):
      - uniqueIdentifier  : Q16@0:8  imp=0x7ff80281b210
      - canGenerateMipmapLevels  : c16@0:8  imp=0x7ff80281b21c
      - generateMipmapLevel:slice:  : v32@0:8Q16Q24  imp=0x7ff80281b228
      - gpuAddress  : Q16@0:8  imp=0x7ff80281b234
      - newCompressedTextureViewWithPixelFormat:textureType:level:slice:  : @48@0:8Q16Q24Q32Q40  imp=0x7ff80281b240
      - newTextureViewWithPixelFormat:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ff80281b24c
      - newTextureViewWithPixelFormat:textureType:levels:slices:resourceIndex:  : @72@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48Q64  imp=0x7ff80281b258
      - newTextureViewWithPixelFormat:textureType:levels:slices:swizzle:resourceIndex:  : @76@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48{?=CCCC}64Q68  imp=0x7ff80281b264
      - resourceIndex  : Q16@0:8  imp=0x7ff80281b270
      - sparseSurfaceDefaultValue  : Q16@0:8  imp=0x7ff80281b27c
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

## MTLToolsRetainingContainer
  required_instance (3):
      - retainedObjects  : @16@0:8  imp=0x7ff80281a378
      - addRetainedObject:  : c24@0:8@16  imp=0x7ff80281a384
      - clearRetainedObjects  : v16@0:8  imp=0x7ff80281a390
  property retainedObjects : T@"NSMutableSet",R,N

## MTLVideoCommandEncoderSPI
  required_instance (4):
      - generateMotionVectorsForTexture:previousTexture:resultBuffer:bufferOffset:  : v48@0:8@16@24@32Q40  imp=0x7ff80281a3a8
      - setMotionEstimationPipeline:  : v24@0:8@16  imp=0x7ff80281a3b4
      - updateFence:  : v24@0:8@16  imp=0x7ff80281a3c0
      - waitForFence:  : v24@0:8@16  imp=0x7ff80281a3cc

## MTLVisibleFunctionTable
  required_instance (3):
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff80281a3e0
      - setFunction:atIndex:  : v32@0:8@16Q24  imp=0x7ff80281a3ec
      - setFunctions:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80281a3f8
  property gpuResourceID : T{MTLResourceID=Q},R

## MTLVisibleFunctionTableSPI
  required_instance (9):
      - bufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff80281a410
      - gpuAddress  : Q16@0:8  imp=0x7ff80281a41c
      - gpuHandle  : Q16@0:8  imp=0x7ff80281a428
      - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff80281a434
      - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff80281a440
      - setValue:atIndex:  : v32@0:8Q16Q24  imp=0x7ff80281a44c
      - setValue:withRange:  : v40@0:8Q16{_NSRange=QQ}24  imp=0x7ff80281a458
      - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff80281a464
      - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff80281a470
  optional_instance (6):
      - uniqueIdentifier  : Q16@0:8  imp=0x7ff80281b290
      - globalBuffer  : @16@0:8  imp=0x7ff80281b29c
      - globalBufferOffset  : Q16@0:8  imp=0x7ff80281b2a8
      - resourceIndex  : Q16@0:8  imp=0x7ff80281b2b4
      - setGlobalBuffer:  : v24@0:8@16  imp=0x7ff80281b2c0
      - setGlobalBufferOffset:  : v24@0:8Q16  imp=0x7ff80281b2cc
  property resourceIndex : TQ,?,R,N
  property uniqueIdentifier : TQ,?,R
  property globalBuffer : T@"<MTLBuffer>",?,&,N
  property globalBufferOffset : TQ,?,N
  property gpuHandle : TQ,R
  property gpuAddress : TQ,R,N

## NSObject
  required_instance (19):
      - release  : Vv16@0:8  imp=0x7ff80281a488
      - isProxy  : c16@0:8  imp=0x7ff80281a494
      - autorelease  : @16@0:8  imp=0x7ff80281a4a0
      - class  : #16@0:8  imp=0x7ff80281a4ac
      - conformsToProtocol:  : c24@0:8@16  imp=0x7ff80281a4b8
      - description  : @16@0:8  imp=0x7ff80281a4c4
      - hash  : Q16@0:8  imp=0x7ff80281a4d0
      - isEqual:  : c24@0:8@16  imp=0x7ff80281a4dc
      - isKindOfClass:  : c24@0:8#16  imp=0x7ff80281a4e8
      - isMemberOfClass:  : c24@0:8#16  imp=0x7ff80281a4f4
      - performSelector:  : @24@0:8:16  imp=0x7ff80281a500
      - performSelector:withObject:  : @32@0:8:16@24  imp=0x7ff80281a50c
      - performSelector:withObject:withObject:  : @40@0:8:16@24@32  imp=0x7ff80281a518
      - respondsToSelector:  : c24@0:8:16  imp=0x7ff80281a524
      - retain  : @16@0:8  imp=0x7ff80281a530
      - retainCount  : Q16@0:8  imp=0x7ff80281a53c
      - self  : @16@0:8  imp=0x7ff80281a548
      - superclass  : #16@0:8  imp=0x7ff80281a554
      - zone  : ^{_NSZone=}16@0:8  imp=0x7ff80281a560
  optional_instance (1):
      - debugDescription  : @16@0:8  imp=0x7ff80281b2e0
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
