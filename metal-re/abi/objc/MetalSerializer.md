# ObjC ABI: /System/Library/PrivateFrameworks/MetalSerializer.framework/Versions/A/MetalSerializer

- image base: 0x7ffc0f605000
- rebase pointers: <sharedRegionStart base=0x7ff800000000>
- classes: 15 (undecodable class pointers: 0)
- methods: 1147 (undecodable entries: 0)
- protocols: 16 (undecodable: 0)
- ivars: 92 (undecodable: 0)
- properties: 93
- categories: 0

## DefaultObjectRefAllocator : NSObject

- address: 0x7ffc42acf118  ro: 0x7ffc40ce3fd8
- instance size: 24  ivar start: 8  flags: 0x10
  ivar _generator : ^v @ 8 (size 8)
  ivar _serialQueue : @"NSObject<OS_dispatch_queue>" @ 16 (size 8)
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ffc0f606cef
    - init  : @16@0:8  imp=0x7ffc0f606c5a
    - allocateObjectRef  : I16@0:8  imp=0x7ffc0f606d5e
    - releaseObjectRef:  : v20@0:8I16  imp=0x7ffc0f606d6c

## MTLByteIterator : NSObject

- address: 0x7ffc42acf4d8  ro: 0x7ffc40ce7ed0
- instance size: 32  ivar start: 8  flags: 0x10
  ivar buffer : ^v @ 8 (size 8)
  ivar currentOffset : Q @ 16 (size 8)
  ivar length : Q @ 24 (size 8)
  property bytesLeft : TQ,R
  instance methods (5):
    - readBytes:into:  : v32@0:8Q16^v24  imp=0x7ffc0f620b1b
    - advance:  : v24@0:8Q16  imp=0x7ffc0f620bc7
    - bytesLeft  : Q16@0:8  imp=0x7ffc0f620bb9
    - initWithBuffer:withLength:  : @32@0:8^v16Q24  imp=0x7ffc0f620a9d
    - truncateTo:  : v24@0:8Q16  imp=0x7ffc0f620b7d
  class methods (1):
    - iteratorForBuffer:withLength:  : @32@0:8^v16Q24  imp=0x7ffc0f620ae0

## MTLDeserializerBlitDecoder : NSObject

- address: 0x7ffc42acf0c8  ro: 0x7ffc40ce3ba0
- instance size: 24  ivar start: 8  flags: 0x10
  ivar deserializer : @"_MTLDeserializer" @ 8 (size 8)
  ivar blitEncoder : @"<MTLBlitCommandEncoderSPI>" @ 16 (size 8)
  property type : TC,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (22):
    - dealloc  : v16@0:8  imp=0x7ffc0f605e06
    - type  : C16@0:8  imp=0x7ffc0f606a93
    - fault  : v16@0:8  imp=0x7ffc0f606a60
    - decodeWithHeader:withIterator:  : v32@0:8^{?=ICCC}16@24  imp=0x7ffc0f6067ca
    - getBufferForReferenceNonNull:  : @20@0:8I16  imp=0x7ffc0f605f00
    - getTextureForReferenceNonNull:  : @20@0:8I16  imp=0x7ffc0f605f70
    - initWithDeserializer:commandBuffer:  : @32@0:8@16@24  imp=0x7ffc0f605da0
    - decodeBlitUpdateFence:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60671a
    - decodeBlitWaitForFence:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f606772
    - decodeCopyFromBufferToBuffer:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f6060a6
    - decodeCopyFromBufferToTexture:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f605fe0
    - decodeCopyFromTextureToBuffer:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60612e
    - decodeCopyFromTextureToTexture:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f6061f8
    - decodeCopyFromTextureToTextureWithNumSliceLevel:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f6062c5
    - decodeCopyFromTextureToTextureWithOptions:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60635e
    - decodeFillBuffer:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f606437
    - decodeGenerateMipmaps:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f606516
    - decodeOptimize:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60656d
    - decodeOptimizeImage:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f6065e2
    - decodeSynchronizeResource:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f606661
    - decodeSynchronizeTextureImage:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f6066b9
    - readCommand:withIterator:expectedSize:into:  : v48@0:8^{?=II}16@24Q32^v40  imp=0x7ffc0f605e41

## MTLDeserializerComputeDecoder : NSObject

- address: 0x7ffc42acf3e8  ro: 0x7ffc40ce71d0
- instance size: 32  ivar start: 8  flags: 0x10
  ivar deserializer : @"_MTLDeserializer" @ 8 (size 8)
  ivar computeEncoder : @"<MTLComputeCommandEncoderSPI>" @ 16 (size 8)
  ivar _computePipeline : @"<MTLComputePipelineState>" @ 24 (size 8)
  property type : TC,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (25):
    - dealloc  : v16@0:8  imp=0x7ffc0f61d286
    - type  : C16@0:8  imp=0x7ffc0f61ea49
    - fault  : v16@0:8  imp=0x7ffc0f61ea00
    - decodeWithHeader:withIterator:  : v32@0:8^{?=ICCC}16@24  imp=0x7ffc0f61e707
    - initWithDeserializer:commandBuffer:  : @32@0:8@16@24  imp=0x7ffc0f61d220
    - decodeSetSamplers:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f61d857
    - decodeUpdateFence:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f61e4aa
    - decodeSetTextures:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f61dc77
    - decodeBarrierResources:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f61e5a2
    - decodeBarrierScope:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f61e55a
    - decodeDispatchThreadgroups:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f61d42c
    - decodeDispatchThreadgroupsIndirect:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f61d4d9
    - decodeDispatchThreads:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f61d594
    - decodeSetBufferOffset:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f61e127
    - decodeSetBuffers:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f61d641
    - decodeSetPipelineState:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f61e1de
    - decodeSetSamplersLODClamp:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f61da35
    - decodeSetStageInRegion:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f61e2a4
    - decodeSetStageInRegionIndirect:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f61e32c
    - decodeSetThreadgroupMemoryLength:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f61e3f2
    - decodeUseHeaps:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f61dfc2
    - decodeUseResources:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f61de57
    - decodeWaitForFence:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f61e502
    - readCommand:withIterator:expectedSize:into:  : v48@0:8^{?=II}16@24Q32^v40  imp=0x7ffc0f61d2d0
    - readVariableCommand:withIterator:maxExpectedSize:into:  : v48@0:8^{?=II}16@24Q32^v40  imp=0x7ffc0f61d38f

## MTLDeserializerEventDecoder : NSObject

- address: 0x7ffc42acf1b8  ro: 0x7ffc40ce4670
- instance size: 24  ivar start: 8  flags: 0x10
  ivar deserializer : @"_MTLDeserializer" @ 8 (size 8)
  ivar commandBuffer : @"<MTLCommandBuffer>" @ 16 (size 8)
  property type : TC,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (8):
    - type  : C16@0:8  imp=0x7ffc0f609ffa
    - fault  : v16@0:8  imp=0x7ffc0f609ff4
    - decodeWithHeader:withIterator:  : v32@0:8^{?=ICCC}16@24  imp=0x7ffc0f609f0c
    - initWithDeserializer:commandBuffer:  : @32@0:8@16@24  imp=0x7ffc0f609ce9
    - decodeSignalEvent:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f609deb
    - decodeWaitForEvent:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f609e4a
    - decodeWaitForEventTimeout:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f609ea9
    - readCommand:withIterator:expectedSize:into:  : v48@0:8^{?=II}16@24Q32^v40  imp=0x7ffc0f609d2c

## MTLDeserializerRenderDecoder : NSObject

- address: 0x7ffc42acf208  ro: 0x7ffc40ce4b88
- instance size: 44  ivar start: 8  flags: 0x10
  ivar deserializer : @"_MTLDeserializer" @ 8 (size 8)
  ivar renderEncoder : @"<MTLRenderCommandEncoderSPI>" @ 16 (size 8)
  ivar commandBuffer : @"<MTLCommandBuffer>" @ 24 (size 8)
  ivar _pipelineState : @"<MTLRenderPipelineState>" @ 32 (size 8)
  ivar _maxColorAttachmentIndex : I @ 40 (size 4)
  property type : TC,R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (90):
    - dealloc  : v16@0:8  imp=0x7ffc0f60a053
    - type  : C16@0:8  imp=0x7ffc0f60f461
    - fault  : v16@0:8  imp=0x7ffc0f60f418
    - decodeWithHeader:withIterator:  : v32@0:8^{?=ICCC}16@24  imp=0x7ffc0f60e870
    - initWithDeserializer:commandBuffer:  : @32@0:8@16@24  imp=0x7ffc0f60a010
    - decodeSetViewport:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60d0a6
    - decodeSetCullMode:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60b94b
    - decodeDrawIndexedInstancedBasePrimitives16:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60aab1
    - decodeDrawIndexedInstancedBasePrimitives16_2:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60ac91
    - decodeDrawIndexedInstancedBasePrimitives64:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60a9c7
    - decodeDrawIndexedInstancedBasePrimitives64_2:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60aba7
    - decodeDrawIndexedInstancedPrimitives16:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60a8dd
    - decodeDrawIndexedInstancedPrimitives64:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60a7f7
    - decodeDrawIndexedPatches16:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60b03f
    - decodeDrawIndexedPatches64:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60af2c
    - decodeDrawIndexedPatchesIndirect:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60b440
    - decodeDrawIndexedPrimitives16:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60a711
    - decodeDrawIndexedPrimitives64:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60a62b
    - decodeDrawIndexedPrimitivesIndirect:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60b22c
    - decodeDrawInstancedBasePrimitives16:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60a57e
    - decodeDrawInstancedBasePrimitives64:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60a4d3
    - decodeDrawInstancedPrimitives16:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60a431
    - decodeDrawInstancedPrimitives64:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60a38e
    - decodeDrawPatches16:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60ae56
    - decodeDrawPatches64:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60ad87
    - decodeDrawPatchesIndirect:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60b346
    - decodeDrawPrimitives16:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60a2f3
    - decodeDrawPrimitives64:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60a201
    - decodeDrawPrimitivesIndirect:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60b153
    - decodeExecuteCommandsInBuffer:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60b570
    - decodeExecuteCommandsInBufferRanged:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60b576
    - decodeRenderBarrierResources:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60b57c
    - decodeRenderBarrierScope:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60b582
    - decodeRenderUpdateFence:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60b5d4
    - decodeRenderWaitForFence:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60b630
    - decodeSetAlphaTestReferenceValue:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60d94c
    - decodeSetBlendColor:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60b68c
    - decodeSetClipPlane:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60d9de
    - decodeSetColorResolveTexture:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60de38
    - decodeSetColorStoreAction:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60b6ea
    - decodeSetColorStoreActionOptions:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60b780
    - decodeSetDepthBias:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60b992
    - decodeSetDepthCleared:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60de0c
    - decodeSetDepthClipMode:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60b9ea
    - decodeSetDepthResolveTexture:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60df03
    - decodeSetDepthStencilState:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60b817
    - decodeSetDepthStoreAction:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60b8bd
    - decodeSetDepthStoreActionOptions:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60b904
    - decodeSetFragmentBufferOffset:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60bc47
    - decodeSetFragmentBuffers:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60ba31
    - decodeSetFragmentSamplerState:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60db5d
    - decodeSetFragmentSamplerStates:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60bcfe
    - decodeSetFragmentSamplerStatesLODClamp:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60bedc
    - decodeSetFragmentTextures:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60c11e
    - decodeSetFrontFacingWinding:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60c2fe
    - decodeSetLineWidth:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60d903
    - decodeSetPointSize:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60d995
    - decodeSetPrimitiveRestartIndexEnabled:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60dcc3
    - decodeSetProvokingVertexMode:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60dc7c
    - decodeSetRenderPipelineState:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60c345
    - decodeSetScissorRect:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60c40b
    - decodeSetScissorRects:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60c474
    - decodeSetStencilCleared:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60de22
    - decodeSetStencilRef:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60c628
    - decodeSetStencilResolveTexture:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60df75
    - decodeSetStencilStoreAction:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60c673
    - decodeSetStencilStoreActionOptions:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60c6ba
    - decodeSetTesselationFactorBuffer:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60c701
    - decodeSetTesselationFactorScale:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60c764
    - decodeSetTransformFeedbackState:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60ddc5
    - decodeSetTriangleFillMode:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60c7ad
    - decodeSetTriangleFillModeFrontBack:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60dd78
    - decodeSetVertexBufferOffset:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60ca0a
    - decodeSetVertexBuffers:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60c7f4
    - decodeSetVertexSamplerState:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60da86
    - decodeSetVertexSamplerStates:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60cac1
    - decodeSetVertexSamplerStatesLODClamp:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60cc84
    - decodeSetVertexTextures:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60cec6
    - decodeSetViewportTransformEnabled:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60dc34
    - decodeSetViewports:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60d127
    - decodeSetVisibilityResultMode:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60d2e8
    - decodeTextureBarrier:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60d336
    - decodeUseHeaps:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60d35c
    - decodeUseHeapsWithStages:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60d4c1
    - decodeUseResources:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60d62b
    - decodeUseResourcesWithStages:withIterator:  : v32@0:8^{?=II}16@24  imp=0x7ffc0f60d794
    - newDescriptor:  : @24@0:8@16  imp=0x7ffc0f60e7ef
    - newDescriptorFromVersion1:withIterator:  : @32@0:8^{?=II}16@24  imp=0x7ffc0f60dfe7
    - readCommand:withIterator:expectedSize:into:  : v48@0:8^{?=II}16@24Q32^v40  imp=0x7ffc0f60a0a5
    - readVariableCommand:withIterator:maxExpectedSize:into:  : v48@0:8^{?=II}16@24Q32^v40  imp=0x7ffc0f60a164

## MTLSerializer : NSObject

- address: 0x7ffc42acf168  ro: 0x7ffc40ce41b8
- instance size: 72  ivar start: 8  flags: 0x0
  ivar _device : @"<MTLDevice>" @ 8 (size 8)
  ivar _serialQueue : @"NSObject<OS_dispatch_queue>" @ 16 (size 8)
  ivar _objectIndex : @"<MTLSerializerObjectRefAllocator>" @ 24 (size 8)
  ivar _commandBufferIndex : ^v @ 32 (size 8)
  ivar _eventNotifications : ^v @ 40 (size 8)
  ivar _deserializerGeneratesResourceRefs : c @ 48 (size 1)
  ivar _reflectionSerializationVersion : Q @ 56 (size 8)
  ivar _features : {MTLSerializerFeatures="supportsGenerateResourceRefs"B"supportsReflectionSerializationVersion"B"supportsSharedTextures"B"supportsScripts"B"supportsOpenGL"B"supportsIOSurfaceTextureWithRotation"B"supportsCorrectBaseVertex"B"supportsCorrectSwizzleChannels"B} @ 64 (size 8)
  property deserializerGeneratesResourceRefs : Tc,R,N,V_deserializerGeneratesResourceRefs
  property reflectionSerializationVersion : TQ,V_reflectionSerializationVersion
  property supportsOpenGL : Tc,R
  property supportsCorrectBaseVertex : Tc,R
  instance methods (114):
    - dealloc  : v16@0:8  imp=0x7ffc0f606fd6
    - initWithDevice:  : @24@0:8@16  imp=0x7ffc0f606fb9
    - newDepthStencilStateWithDescriptor:  : @24@0:8@16  imp=0x7ffc0f607a81
    - newSamplerStateWithDescriptor:  : @24@0:8@16  imp=0x7ffc0f60789a
    - newSharedTextureWithHandle:  : I24@0:8@16  imp=0x7ffc0f60909a
    - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ffc0f60775b
    - didModifyRange:buffer:  : @40@0:8{_NSRange=QQ}16@32  imp=0x7ffc0f607dfa
    - releaseComputePipelineStateRef:  : v20@0:8I16  imp=0x7ffc0f6072f1
    - argumentEncoderSetSamplerStates:withRange:encoderRef:allocator:  : v52@0:8r^@16{_NSRange=QQ}24I40@44  imp=0x7ffc0f608cd9
    - releaseArgumentBufferLayoutRef:  : v20@0:8I16  imp=0x7ffc0f60745f
    - releaseHeapRef:  : v20@0:8I16  imp=0x7ffc0f607553
    - argumentBufferLayoutConstantAtIndex:layoutRef:allocator:  : v36@0:8Q16I24@28  imp=0x7ffc0f608670
    - argumentEncoderConstantAtIndex:encoderRef:bufferRef:allocator:  : v40@0:8Q16I24I28@32  imp=0x7ffc0f6086aa
    - argumentEncoderSetArgumentBuffer:offset:encoderRef:allocator:  : v44@0:8@16Q24I32@36  imp=0x7ffc0f608838
    - argumentEncoderSetBuffers:offsets:withRange:encoderRef:allocator:  : v60@0:8r^@16r^Q24{_NSRange=QQ}32I48@52  imp=0x7ffc0f6088bc
    - argumentEncoderSetTextures:withRange:encoderRef:allocator:  : v52@0:8r^@16{_NSRange=QQ}24I40@44  imp=0x7ffc0f608c44
    - bufferGPUAddress:allocator:  : v32@0:8@16@24  imp=0x7ffc0f608965
    - computePipelineWithReplyData:replyDataSize:pipelineInfo:errorMessage:  : I48@0:8r^v16Q24^{?=SIQ}32^@40  imp=0x7ffc0f609612
    - copyImageBytesFromSource:toDestination:dataSize:region:bytesPerRow:bytesPerImage:mipmapLevel:slice:texture:  : v128@0:8*16*24Q32{?={?=QQQ}{?=QQQ}}40Q88Q96Q104Q112@120  imp=0x7ffc0f607c2a
    - dataSizeForRegion:pixelFormat:bytesPerRow:bytesPerImage:  : Q88@0:8{?={?=QQQ}{?=QQQ}}16Q64Q72Q80  imp=0x7ffc0f607b80
    - deleteArgumentBufferLayoutRef:allocator:  : v28@0:8I16@20  imp=0x7ffc0f607465
    - deleteArgumentEncoderRef:allocator:  : v28@0:8I16@20  imp=0x7ffc0f6074df
    - deleteBufferRef:allocator:  : v28@0:8I16@20  imp=0x7ffc0f607095
    - deleteCommandQueueRef:allocator:  : v28@0:8I16@20  imp=0x7ffc0f60764d
    - deleteComputePipelineStateRef:allocator:  : v28@0:8I16@20  imp=0x7ffc0f6072f7
    - deleteDepthStencilStateRef:allocator:  : v28@0:8I16@20  imp=0x7ffc0f607189
    - deleteEventRef:allocator:  : v28@0:8I16@20  imp=0x7ffc0f6075d3
    - deleteFenceRef:allocator:  : v28@0:8I16@20  imp=0x7ffc0f6073eb
    - deleteFunctionRef:allocator:  : v28@0:8I16@20  imp=0x7ffc0f60727d
    - deleteHeapRef:allocator:  : v28@0:8I16@20  imp=0x7ffc0f607559
    - deleteRenderPipelineStateRef:allocator:  : v28@0:8I16@20  imp=0x7ffc0f607371
    - deleteSamplerStateRef:allocator:  : v28@0:8I16@20  imp=0x7ffc0f607203
    - deleteTextureRef:allocator:  : v28@0:8I16@20  imp=0x7ffc0f60710f
    - deserializerGeneratesResourceRefs  : c16@0:8  imp=0x7ffc0f60967e
    - doesAliasResources:count:all:resource:allocator:  : v52@0:8r^@16Q24c32@36@44  imp=0x7ffc0f608e39
    - getBytesFromRegion:bytesPerRow:bytesPerImage:mipmapLevel:slice:texture:outDataSize:  : @112@0:8{?={?=QQQ}{?=QQQ}}16Q64Q72Q80Q88@96^Q104  imp=0x7ffc0f607e73
    - getComputeInfoWithAllocator:  : v24@0:8@16  imp=0x7ffc0f6087b1
    - handleNewObjectReplyData:replyDataSize:  : I32@0:8r^v16Q24  imp=0x7ffc0f6095ec
    - handleNewObjectReplyData:replyDataSize:errorMessage:  : I40@0:8r^v16Q24^@32  imp=0x7ffc0f6095d9
    - heapBufferSizeAndAlignWithLength:options:allocator:  : v40@0:8Q16Q24@32  imp=0x7ffc0f608dab
    - heapTextureSizeAndAlignWithDescriptor:allocator:  : v32@0:8@16@24  imp=0x7ffc0f608d6e
    - initWithDevice:deserializerGeneratesResourceRefs:deserializerVersion:  : @32@0:8@16c24I28  imp=0x7ffc0f606f29
    - makeAliasableResource:allocator:  : v32@0:8@16@24  imp=0x7ffc0f608de7
    - maxAvailableSizeWithAlignment:heap:allocator:  : v40@0:8Q16@24@32  imp=0x7ffc0f6087e0
    - minimumLinearTextureAlignmentForPixelFormat:allocator:  : v32@0:8Q16@24  imp=0x7ffc0f608747
    - minimumTextureBufferAlignmentForPixelFormat:allocator:  : v32@0:8Q16@24  imp=0x7ffc0f60877c
    - newArgumentBufferLayoutWithStructType:allocator:  : I32@0:8@16@24  imp=0x7ffc0f608535
    - newArgumentEncoderWithLayout:allocator:  : I28@0:8I16@20  imp=0x7ffc0f608619
    - newBufferRef  : I16@0:8  imp=0x7ffc0f60706f
    - newBufferWithLength:options:heap:offset:useOffset:allocator:  : I60@0:8Q16Q24@32Q40c48@52  imp=0x7ffc0f60814e
    - newCommandBufferRef  : I16@0:8  imp=0x7ffc0f6076a1
    - newCommandQueueRef  : I16@0:8  imp=0x7ffc0f607627
    - newComputePipelineStateWithSerializedDescriptor:allocator:  : I32@0:8@16@24  imp=0x7ffc0f60921b
    - newFenceWithAllocator:  : I24@0:8@16  imp=0x7ffc0f60838f
    - newFunctionWithIR:  : I24@0:8@16  imp=0x7ffc0f60910b
    - newHeapWithDescriptor:allocator:  : I32@0:8@16@24  imp=0x7ffc0f6094d8
    - newIOSurfaceTextureWithDescriptor:plane:allocator:  : I40@0:8@16Q24@32  imp=0x7ffc0f6092d6
    - newRenderPipelineStateWithSerializedDescriptor:allocator:  : I32@0:8@16@24  imp=0x7ffc0f609160
    - newSharedEventWithAllocator:  : I24@0:8@16  imp=0x7ffc0f6083e4
    - newSharedEventWithHandle:allocator:  : I32@0:8@16@24  imp=0x7ffc0f608491
    - newSharedEventWithMachPort:allocator:  : I28@0:8I16@20  imp=0x7ffc0f6084e3
    - newSharedEventWithOptions:allocator:  : I32@0:8q16@24  imp=0x7ffc0f608439
    - newSharedTextureWithDescriptor:allocator:  : I32@0:8@16@24  imp=0x7ffc0f609017
    - newTextureViewWithPixelFormat:baseTexture:allocator:  : I40@0:8Q16@24@32  imp=0x7ffc0f60801f
    - newTextureViewWithPixelFormat:textureType:levels:slices:baseTexture:allocator:  : I80@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48@64@72  imp=0x7ffc0f608209
    - newTextureViewWithPixelFormat:textureType:levels:slices:swizzle:baseTexture:allocator:  : I84@0:8Q16Q24{_NSRange=QQ}32{_NSRange=QQ}48{?=CCCC}64@68@76  imp=0x7ffc0f6082aa
    - newTextureWithBuffer:descriptor:offset:bytesPerRow:allocator:  : I56@0:8@16@24Q32Q40@48  imp=0x7ffc0f608ee3
    - newTextureWithDescriptor:heap:offset:useOffset:allocator:  : I52@0:8@16@24Q32c40@44  imp=0x7ffc0f60809e
    - notifyListenerForEventRef:atValue:allocator:  : I36@0:8I16Q20@28  imp=0x7ffc0f608b1f
    - payloadFromReplyData:replyDataSize:  : r*32@0:8r*16Q24  imp=0x7ffc0f60963e
    - releaseArgumentEncoderRef:  : v20@0:8I16  imp=0x7ffc0f6074d9
    - releaseBufferRef:  : v20@0:8I16  imp=0x7ffc0f60708f
    - releaseCommandBufferRef:  : v20@0:8I16  imp=0x7ffc0f6076af
    - releaseCommandQueueRef:  : v20@0:8I16  imp=0x7ffc0f607647
    - releaseEventRef:  : v20@0:8I16  imp=0x7ffc0f6075cd
    - releaseFenceRef:  : v20@0:8I16  imp=0x7ffc0f6073e5
    - releaseRenderPipelineStateRef:  : v20@0:8I16  imp=0x7ffc0f60736b
    - releaseTextureRef:  : v20@0:8I16  imp=0x7ffc0f607109
    - replaceRegion:mipmapLevel:slice:dataSize:bytesPerRow:bytesPerImage:texture:allocator:  : ^v120@0:8{?={?=QQQ}{?=QQQ}}16Q64Q72Q80Q88Q96@104@112  imp=0x7ffc0f607f82
    - setReflectionSerializationVersion:  : v24@0:8Q16  imp=0x7ffc0f609692
    - sharedEventSetSignaledValue:eventRef:allocator:  : v36@0:8Q16I24@28  imp=0x7ffc0f608bbf
    - sharedEventSignaledValueForEventRef:allocator:  : v28@0:8I16@20  imp=0x7ffc0f608b8b
    - sharedEventWaitSignaledValue:timeoutMS:eventRef:allocator:  : v44@0:8Q16Q24I32@36  imp=0x7ffc0f608bf9
    - sizeInfoForHeap:allocator:  : v32@0:8@16@24  imp=0x7ffc0f6086f5
    - uniqueIdentifierForComputePipelineState:allocator:  : v32@0:8@16@24  imp=0x7ffc0f608ac5
    - uniqueIdentifierForRenderPipelineState:allocator:  : v32@0:8@16@24  imp=0x7ffc0f608a6b
    - uniqueIdentifierForSamplerState:allocator:  : v32@0:8@16@24  imp=0x7ffc0f608a11
    - uniqueIdentifierForTexture:allocator:  : v32@0:8@16@24  imp=0x7ffc0f6089b7
    - initWithDevice:deserializerGeneratesResourceRefs:  : @28@0:8@16c24  imp=0x7ffc0f606fa4
    - initWithDevice:objectRefAllocator:deserializerGeneratesResourceRefs:  : @36@0:8@16@24c32  imp=0x7ffc0f606f14
    - initWithDevice:objectRefAllocator:deserializerGeneratesResourceRefs:deserializerVersion:  : @40@0:8@16@24c32I36  imp=0x7ffc0f606dbb
    - newArgumentBufferLayoutRef  : I16@0:8  imp=0x7ffc0f60743f
    - newArgumentEncoderRef  : I16@0:8  imp=0x7ffc0f6074b9
    - newComputePipelineStateRef  : I16@0:8  imp=0x7ffc0f6072d1
    - newDepthStencilStateRef  : I16@0:8  imp=0x7ffc0f607163
    - newDepthStencilStateWithDescriptor:allocator:  : I32@0:8@16@24  imp=0x7ffc0f609410
    - newEventRef  : I16@0:8  imp=0x7ffc0f6075ad
    - newFenceRef  : I16@0:8  imp=0x7ffc0f6073c5
    - newFunctionRef  : I16@0:8  imp=0x7ffc0f607257
    - newHeapRef  : I16@0:8  imp=0x7ffc0f607533
    - newNotificationRef  : I16@0:8  imp=0x7ffc0f6076fe
    - newRenderPipelineStateRef  : I16@0:8  imp=0x7ffc0f60734b
    - newSamplerStateRef  : I16@0:8  imp=0x7ffc0f6071dd
    - newSamplerStateWithDescriptor:allocator:  : I32@0:8@16@24  imp=0x7ffc0f609474
    - newTextureRef  : I16@0:8  imp=0x7ffc0f6070e9
    - newTextureWithDescriptor:allocator:  : I32@0:8@16@24  imp=0x7ffc0f6093ac
    - newTiledTextureWithBuffer:descriptor:offset:bytesPerRow:allocator:  : I56@0:8@16@24Q32Q40@48  imp=0x7ffc0f608f7d
    - reflectionSerializationVersion  : Q16@0:8  imp=0x7ffc0f609688
    - releaseDepthStencilStateRef:  : v20@0:8I16  imp=0x7ffc0f607183
    - releaseFunctionRef:  : v20@0:8I16  imp=0x7ffc0f607277
    - releaseNotificationRef:  : v20@0:8I16  imp=0x7ffc0f60770c
    - releaseSamplerStateRef:  : v20@0:8I16  imp=0x7ffc0f6071fd
    - supportsCorrectBaseVertex  : c16@0:8  imp=0x7ffc0f609674
    - supportsOpenGL  : c16@0:8  imp=0x7ffc0f60966a

## MTLSerializerBlitCommandEncoder : MTLSerializerCommandEncoder

- address: 0x7ffc42acf438  ro: 0x7ffc40ce7858
- instance size: 136  ivar start: 136  flags: 0x0
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (38):
    - dealloc  : v16@0:8  imp=0x7ffc0f61eb08
    - synchronizeTexture:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ffc0f61f89e
    - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v120@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96  imp=0x7ffc0f61eb50
    - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:options:  : v128@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96Q120  imp=0x7ffc0f61ebb4
    - copyFromBuffer:sourceOffset:toBuffer:destinationOffset:size:  : v56@0:8@16Q24@32Q40Q48  imp=0x7ffc0f61ed0d
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:  : v120@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112  imp=0x7ffc0f61ee16
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:options:  : v128@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112Q120  imp=0x7ffc0f61ee6f
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v136@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112  imp=0x7ffc0f61efc3
    - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:options:  : v144@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112Q136  imp=0x7ffc0f61f11e
    - copyFromTexture:sourceSlice:sourceLevel:toTexture:destinationSlice:destinationLevel:sliceCount:levelCount:  : v80@0:8@16Q24Q32@40Q48Q56Q64Q72  imp=0x7ffc0f61fb23
    - copyFromTexture:toTexture:  : v32@0:8@16@24  imp=0x7ffc0f61fc4e
    - copyIndirectCommandBuffer:sourceRange:destination:destinationIndex:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ffc0f61f281
    - fillBuffer:range:pattern4:  : v44@0:8@16{_NSRange=QQ}24I40  imp=0x7ffc0f61fac4
    - fillBuffer:range:value:  : v44@0:8@16{_NSRange=QQ}24C40  imp=0x7ffc0f61f38a
    - fillTexture:level:slice:region:bytes:length:  : v104@0:8@16Q24Q32{?={?=QQQ}{?=QQQ}}40r^v88Q96  imp=0x7ffc0f61fad9
    - fillTexture:level:slice:region:color:  : v120@0:8@16Q24Q32{?={?=QQQ}{?=QQQ}}40{?=dddd}88  imp=0x7ffc0f61faee
    - fillTexture:level:slice:region:color:pixelFormat:  : v128@0:8@16Q24Q32{?={?=QQQ}{?=QQQ}}40{?=dddd}88Q120  imp=0x7ffc0f61fb03
    - generateMipmapsForTexture:  : v24@0:8@16  imp=0x7ffc0f61f465
    - getTextureAccessCounters:region:mipLevel:slice:resetCounters:countersBuffer:countersBufferOffset:  : v108@0:8@16{?={?=QQQ}{?=QQQ}}24Q72Q80c88@92Q100  imp=0x7ffc0f61feba
    - optimizeContentsForCPUAccess:  : v24@0:8@16  imp=0x7ffc0f61f695
    - optimizeContentsForCPUAccess:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ffc0f61f6ac
    - optimizeContentsForGPUAccess:  : v24@0:8@16  imp=0x7ffc0f61f6c4
    - optimizeContentsForGPUAccess:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ffc0f61f6db
    - optimizeIndirectCommandBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffc0f61f7be
    - resetCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffc0f61f7d6
    - resetTextureAccessCounters:region:mipLevel:slice:  : v88@0:8@16{?={?=QQQ}{?=QQQ}}24Q72Q80  imp=0x7ffc0f61fedb
    - resolveCounters:inRange:destinationBuffer:destinationOffset:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ffc0f61fefc
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffc0f61ff02
    - synchronizeResource:  : v24@0:8@16  imp=0x7ffc0f61f7ee
    - updateFence:  : v24@0:8@16  imp=0x7ffc0f61f966
    - waitForFence:  : v24@0:8@16  imp=0x7ffc0f61fa15
    - getType  : Q16@0:8  imp=0x7ffc0f61fb18
    - beginSegment:  : v20@0:8c16  imp=0x7ffc0f61eb37
    - initWithCommandBuffer:  : @24@0:8@16  imp=0x7ffc0f61ea60
    - initWithCommandBuffer:descriptor:serializer:  : @40@0:8@16@24@32  imp=0x7ffc0f61eab2
    - optimize:slice:level:withCommand:  : v44@0:8@16Q24Q32I40  imp=0x7ffc0f61f5ca
    - optimize:withCommand:  : v28@0:8@16I24  imp=0x7ffc0f61f515
    - optimizeReset:withRange:withCommand:  : v44@0:8@16{_NSRange=QQ}24I40  imp=0x7ffc0f61f6f3

## MTLSerializerCommandEncoder : _MTLCommandEncoder

- address: 0x7ffc42acf488  ro: 0x7ffc40ce7dc0
- instance size: 136  ivar start: 120  flags: 0x0
  ivar stream : @"<MTLSerializerCommandStream>" @ 120 (size 8)
  ivar _serializer : @"MTLSerializer" @ 128 (size 8)
  property serializer : T@"MTLSerializer",R,V_serializer
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (18):
    - dealloc  : v16@0:8  imp=0x7ffc0f61ff93
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ffc0f6206a3
    - endEncoding  : v16@0:8  imp=0x7ffc0f6208ff
    - useHeap:  : v24@0:8@16  imp=0x7ffc0f6208a8
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ffc0f6208d2
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ffc0f6207ad
    - beginSegment:  : v20@0:8c16  imp=0x7ffc0f620963
    - initWithCommandBuffer:  : @24@0:8@16  imp=0x7ffc0f61ff08
    - serializer  : @16@0:8  imp=0x7ffc0f620a8c
    - getCommandBytes:forCommand:  : ^v28@0:8Q16I24  imp=0x7ffc0f6209fb
    - getCommandBytesRetry:forCommand:  : ^v28@0:8Q16I24  imp=0x7ffc0f620a42
    - initWithCommandBuffer:serializer:  : @32@0:8@16@24  imp=0x7ffc0f61ff1c
    - setBuffers:offsets:withRange:withCommand:array:rangeMax:  : v64@0:8r^@16r^Q24{_NSRange=QQ}32I48^@52I60  imp=0x7ffc0f61fffe
    - setBytes:length:atIndex:withCommand:array:rangeMax:  : v56@0:8r^v16Q24Q32I40^@44I52  imp=0x7ffc0f620169
    - setSamplerStates:lodMinClamps:lodMaxClamps:withRange:withCommand:array:rangeMax:  : v72@0:8r^@16r^f24r^f32{_NSRange=QQ}40I56^@60I68  imp=0x7ffc0f6203aa
    - setSamplerStates:withRange:withCommand:array:rangeMax:  : v56@0:8r^@16{_NSRange=QQ}24I40^@44I52  imp=0x7ffc0f62025c
    - setTextures:withRange:withCommand:array:rangeMax:  : v56@0:8r^@16{_NSRange=QQ}24I40^@44I52  imp=0x7ffc0f620536
    - writeSegmentHeader:continuation:  : v24@0:8C16c20  imp=0x7ffc0f620969

## MTLSerializerComputeCommandEncoder : MTLSerializerCommandEncoder

- address: 0x7ffc42acf528  ro: 0x7ffc40ce8798
- instance size: 1569  ivar start: 136  flags: 0x0
  ivar hadSplit : c @ 136 (size 1)
  ivar buffers : [31@"<MTLSerializerBuffer>"] @ 144 (size 248)
  ivar textures : [128@"<MTLSerializerTexture>"] @ 392 (size 1024)
  ivar samplers : [16@"<MTLSerializerSamplerState>"] @ 1416 (size 128)
  ivar pipelineState : @"<MTLSerializerComputePipelineState>" @ 1544 (size 8)
  ivar _resourcesDirty : c @ 1552 (size 1)
  ivar _dispatchType : Q @ 1560 (size 8)
  ivar needsWrites : c @ 1568 (size 1)
  property needsWrites : Tc,VneedsWrites
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  property dispatchType : TQ,R,V_dispatchType
  instance methods (46):
    - dealloc  : v16@0:8  imp=0x7ffc0f620e19
    - dispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffc0f6211d8
    - dispatchThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerThreadgroup:  : v56@0:8@16Q24{?=QQQ}32  imp=0x7ffc0f621291
    - dispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffc0f62139a
    - dispatchType  : Q16@0:8  imp=0x7ffc0f621e02
    - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffc0f621cfa
    - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffc0f621d1b
    - memoryBarrierWithResources:count:  : v32@0:8r^@16Q24  imp=0x7ffc0f621b6c
    - memoryBarrierWithScope:  : v24@0:8Q16  imp=0x7ffc0f621c8e
    - newKernelDebugInfo  : @16@0:8  imp=0x7ffc0f621b64
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffc0f621cee
    - setAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f621d3c
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffc0f621453
    - setBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffc0f621563
    - setBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffc0f6214b3
    - setBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffc0f6215e9
    - setBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ffc0f621592
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffc0f6214e2
    - setBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffc0f621524
    - setBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ffc0f621618
    - setComputePipelineState:  : v24@0:8@16  imp=0x7ffc0f621647
    - setImageblockWidth:height:  : v32@0:8Q16Q24  imp=0x7ffc0f621cf4
    - setIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f621d9f
    - setIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f621dc0
    - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffc0f621736
    - setSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffc0f621775
    - setSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffc0f6217e0
    - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f621820
    - setStageInRegion:  : v64@0:8{?={?=QQQ}{?=QQQ}}16  imp=0x7ffc0f62184a
    - setStageInRegionWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ffc0f621886
    - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffc0f621942
    - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f621995
    - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffc0f6219d7
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f621d5d
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f621d7e
    - updateFence:  : v24@0:8@16  imp=0x7ffc0f621a06
    - waitForFence:  : v24@0:8@16  imp=0x7ffc0f621ab5
    - getType  : Q16@0:8  imp=0x7ffc0f621ce3
    - beginSegment:  : v20@0:8c16  imp=0x7ffc0f620ee8
    - split  : v16@0:8  imp=0x7ffc0f620c0f
    - flushWrites  : v16@0:8  imp=0x7ffc0f621049
    - initWithCommandBuffer:descriptor:serializer:  : @40@0:8@16@24@32  imp=0x7ffc0f620c9c
    - setNeedsWrites:  : v20@0:8c16  imp=0x7ffc0f621df2
    - handleSplits  : c16@0:8  imp=0x7ffc0f620f01
    - initWithCommandBuffer:dispatchType:  : @32@0:8@16Q24  imp=0x7ffc0f620c20
    - needsWrites  : c16@0:8  imp=0x7ffc0f621de1

## MTLSerializerParallelRenderCommandEncoder : _MTLParallelRenderCommandEncoder

- address: 0x7ffc42acf258  ro: 0x7ffc40ce5170
- instance size: 265  ivar start: 232  flags: 0x0
  ivar _encodersSize : Q @ 232 (size 8)
  ivar _encodersCount : Q @ 240 (size 8)
  ivar _encoders : ^@ @ 248 (size 8)
  ivar _serializer : @"MTLSerializer" @ 256 (size 8)
  ivar separateCommits : c @ 264 (size 1)
  property serializer : T@"MTLSerializer",R,V_serializer
  property separateCommits : Tc,VseparateCommits
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (14):
    - dealloc  : v16@0:8  imp=0x7ffc0f60f639
    - separateCommits  : c16@0:8  imp=0x7ffc0f60f996
    - endEncoding  : v16@0:8  imp=0x7ffc0f60f69e
    - renderCommandEncoder  : @16@0:8  imp=0x7ffc0f60f57d
    - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ffc0f60f7e4
    - setColorStoreActionOptions:atIndex:  : v32@0:8Q16Q24  imp=0x7ffc0f60f83f
    - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ffc0f60f89a
    - setDepthStoreActionOptions:  : v24@0:8Q16  imp=0x7ffc0f60f8d9
    - setSeparateCommits:  : v20@0:8c16  imp=0x7ffc0f60f9a7
    - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ffc0f60f918
    - setStencilStoreActionOptions:  : v24@0:8Q16  imp=0x7ffc0f60f957
    - initWithCommandBuffer:renderPassDescriptor:  : @32@0:8@16@24  imp=0x7ffc0f60f4ba
    - serializer  : @16@0:8  imp=0x7ffc0f60f9b7
    - initWithCommandBuffer:renderPassDescriptor:serializer:  : @40@0:8@16@24@32  imp=0x7ffc0f60f4cf

## MTLSerializerRenderCommandEncoder : MTLSerializerCommandEncoder

- address: 0x7ffc42acf398  ro: 0x7ffc40ce6cf8
- instance size: 3016  ivar start: 136  flags: 0x0
  ivar splitHandlers : @"NSMutableArray" @ 136 (size 8)
  ivar renderPassDescriptor : @"MTLRenderPassDescriptor" @ 144 (size 8)
  ivar hadSplit : c @ 152 (size 1)
  ivar pipelineState : @"<MTLSerializerRenderPipelineState>" @ 160 (size 8)
  ivar depthStencilState : @"<MTLSerializerDepthStencilState>" @ 168 (size 8)
  ivar fragmentBuffers : [31@"<MTLSerializerBuffer>"] @ 176 (size 248)
  ivar fragmentTextures : [128@"<MTLSerializerTexture>"] @ 424 (size 1024)
  ivar fragmentSamplers : [16@"<MTLSerializerSamplerState>"] @ 1448 (size 128)
  ivar vertexBuffers : [31@"<MTLSerializerBuffer>"] @ 1576 (size 248)
  ivar vertexTextures : [128@"<MTLSerializerTexture>"] @ 1824 (size 1024)
  ivar vertexSamplers : [16@"<MTLSerializerSamplerState>"] @ 2848 (size 128)
  ivar tessellationFactorBuffer : @"<MTLSerializerBuffer>" @ 2976 (size 8)
  ivar renderPassCommand : ^v @ 2984 (size 8)
  ivar _resourcesDirty : c @ 2992 (size 1)
  ivar _supportsCorrectBaseVertex : c @ 2993 (size 1)
  ivar needsWrites : c @ 2994 (size 1)
  ivar tileWidth : Q @ 3000 (size 8)
  ivar tileHeight : Q @ 3008 (size 8)
  property needsWrites : Tc,VneedsWrites
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  property tileWidth : TQ,R,VtileWidth
  property tileHeight : TQ,R,VtileHeight
  instance methods (149):
    - dealloc  : v16@0:8  imp=0x7ffc0f6187c8
    - setScissorRect:  : v48@0:8{?=QQQQ}16  imp=0x7ffc0f61b591
    - setTileSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f61c016
    - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffc0f61b81d
    - useHeap:stages:  : v32@0:8@16Q24  imp=0x7ffc0f61bcf6
    - setDepthCleared  : v16@0:8  imp=0x7ffc0f61cde6
    - setVisibilityResultMode:offset:  : v32@0:8Q16Q24  imp=0x7ffc0f61bc24
    - addSplitHandler:  : v24@0:8@?16  imp=0x7ffc0f61bc6d
    - dispatchThreadsPerTile:  : v40@0:8{?=QQQ}16  imp=0x7ffc0f61bf59
    - drawIndexedPatches:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v72@0:8Q16@24Q32@40Q48@56Q64  imp=0x7ffc0f61a917
    - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:  : v88@0:8Q16Q24Q32@40Q48@56Q64Q72Q80  imp=0x7ffc0f61a32f
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:  : v56@0:8Q16Q24Q32@40Q48  imp=0x7ffc0f619da3
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:  : v64@0:8Q16Q24Q32@40Q48Q56  imp=0x7ffc0f619c18
    - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ffc0f619f0e
    - drawIndexedPrimitives:indexType:indexBuffer:indexBufferOffset:indirectBuffer:indirectBufferOffset:  : v64@0:8Q16Q24@32Q40@48Q56  imp=0x7ffc0f61a658
    - drawPatches:patchIndexBuffer:patchIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v56@0:8Q16@24Q32@40Q48  imp=0x7ffc0f61a7c0
    - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:  : v72@0:8Q16Q24Q32@40Q48Q56Q64  imp=0x7ffc0f61a160
    - drawPrimitives:indirectBuffer:indirectBufferOffset:  : v40@0:8Q16@24Q32  imp=0x7ffc0f61a553
    - drawPrimitives:vertexStart:vertexCount:  : v40@0:8Q16Q24Q32  imp=0x7ffc0f6199f9
    - drawPrimitives:vertexStart:vertexCount:instanceCount:  : v48@0:8Q16Q24Q32Q40  imp=0x7ffc0f6198e9
    - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ffc0f619aed
    - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffc0f61aabc
    - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffc0f61abce
    - isMemorylessRender  : c16@0:8  imp=0x7ffc0f61bc79
    - memoryBarrierWithResources:count:afterStages:beforeStages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ffc0f61aca6
    - memoryBarrierWithScope:afterStages:beforeStages:  : v40@0:8Q16Q24Q32  imp=0x7ffc0f61ad9c
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffc0f61c061
    - setAlphaTestReferenceValue:  : v20@0:8f16  imp=0x7ffc0f61c6aa
    - setBlendColorRed:green:blue:alpha:  : v32@0:8f16f20f24f28  imp=0x7ffc0f61af48
    - setClipPlane:p2:p3:p4:atIndex:  : v40@0:8f16f20f24f28Q32  imp=0x7ffc0f61c7b2
    - setColorResolveTexture:slice:depthPlane:level:yInvert:atIndex:  : v60@0:8@16Q24Q32Q40c48Q52  imp=0x7ffc0f61cebe
    - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ffc0f61afa8
    - setColorStoreActionOptions:atIndex:  : v32@0:8Q16Q24  imp=0x7ffc0f61afd7
    - setCullMode:  : v24@0:8Q16  imp=0x7ffc0f61b006
    - setDepthBias:slopeScale:clamp:  : v28@0:8f16f20f24  imp=0x7ffc0f61b030
    - setDepthClipMode:  : v24@0:8Q16  imp=0x7ffc0f61b081
    - setDepthClipModeSPI:  : v24@0:8Q16  imp=0x7ffc0f61bc73
    - setDepthResolveTexture:slice:depthPlane:level:yInvert:  : v52@0:8@16Q24Q32Q40c48  imp=0x7ffc0f61cfcd
    - setDepthStencilState:  : v24@0:8@16  imp=0x7ffc0f61b0ab
    - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ffc0f61b17b
    - setDepthStoreActionOptions:  : v24@0:8Q16  imp=0x7ffc0f61b1a5
    - setFragmentAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f61c5a2
    - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffc0f61b1fe
    - setFragmentBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffc0f61b1cf
    - setFragmentBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffc0f61b25b
    - setFragmentBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffc0f61b29a
    - setFragmentIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f61c4fd
    - setFragmentIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f61c51e
    - setFragmentSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffc0f61b2d9
    - setFragmentSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffc0f61b342
    - setFragmentSamplerState:lodMinClamp:lodMaxClamp:lodBias:atIndex:  : v44@0:8@16f24f28f32Q36  imp=0x7ffc0f61c9b3
    - setFragmentSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffc0f61b3ad
    - setFragmentSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f61b318
    - setFragmentTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffc0f61b3ed
    - setFragmentTexture:atTextureIndex:samplerState:atSamplerIndex:  : v48@0:8@16Q24@32Q40  imp=0x7ffc0f61bc81
    - setFragmentTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f61b440
    - setFragmentVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f61c3b3
    - setFragmentVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f61c3d4
    - setFrontFacingWinding:  : v24@0:8Q16  imp=0x7ffc0f61b482
    - setLineWidth:  : v20@0:8f16  imp=0x7ffc0f61bcc3
    - setMeshAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f61c689
    - setMeshIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f61c647
    - setMeshIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f61c668
    - setMeshVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f61c479
    - setMeshVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f61c49a
    - setObjectAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f61c626
    - setObjectIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f61c5e4
    - setObjectIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f61c605
    - setObjectVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f61c437
    - setObjectVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f61c458
    - setPointSize:  : v20@0:8f16  imp=0x7ffc0f61c72e
    - setPrimitiveRestartEnabled:  : v20@0:8c16  imp=0x7ffc0f61cbf6
    - setPrimitiveRestartEnabled:index:  : v28@0:8c16Q20  imp=0x7ffc0f61cc52
    - setProvokingVertexMode:  : v24@0:8Q16  imp=0x7ffc0f61cb7a
    - setRenderPipelineState:  : v24@0:8@16  imp=0x7ffc0f61b4ac
    - setScissorRects:count:  : v32@0:8r^{?=QQQQ}16Q24  imp=0x7ffc0f61b5bd
    - setStencilCleared  : v16@0:8  imp=0x7ffc0f61ce52
    - setStencilFrontReferenceValue:backReferenceValue:  : v24@0:8I16I20  imp=0x7ffc0f61b617
    - setStencilReferenceValue:  : v20@0:8I16  imp=0x7ffc0f61b645
    - setStencilResolveTexture:slice:depthPlane:level:yInvert:  : v52@0:8@16Q24Q32Q40c48  imp=0x7ffc0f61d0d3
    - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ffc0f61b659
    - setStencilStoreActionOptions:  : v24@0:8Q16  imp=0x7ffc0f61b683
    - setTessellationFactorBuffer:offset:instanceStride:  : v40@0:8@16Q24Q32  imp=0x7ffc0f61b6ad
    - setTessellationFactorScale:  : v20@0:8f16  imp=0x7ffc0f61b791
    - setThreadgroupMemoryLength:offset:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffc0f61bf6e
    - setTileAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f61c5c3
    - setTileBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffc0f61bf83
    - setTileBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffc0f61bf98
    - setTileBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffc0f61bfad
    - setTileBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffc0f61bfc2
    - setTileIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f61c53f
    - setTileIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f61c560
    - setTileSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffc0f61bfd7
    - setTileSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffc0f61bfec
    - setTileSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffc0f61c001
    - setTileTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffc0f61c02b
    - setTileTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f61c040
    - setTileVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f61c3f5
    - setTileVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f61c416
    - setTransformFeedbackState:  : v24@0:8Q16  imp=0x7ffc0f61cd6a
    - setTriangleFillMode:  : v24@0:8Q16  imp=0x7ffc0f61b7c4
    - setTriangleFrontFillMode:backFillMode:  : v32@0:8Q16Q24  imp=0x7ffc0f61cce2
    - setVertexAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f61c581
    - setVertexAmplificationCount:viewMappings:  : v32@0:8Q16r^{?=II}24  imp=0x7ffc0f61c05b
    - setVertexAmplificationMode:value:  : v32@0:8Q16Q24  imp=0x7ffc0f61c055
    - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffc0f61b8f8
    - setVertexBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffc0f61b7ee
    - setVertexBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffc0f61b97e
    - setVertexBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ffc0f61b927
    - setVertexBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffc0f61b87a
    - setVertexBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffc0f61b8b9
    - setVertexBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ffc0f61b9ad
    - setVertexIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f61c4bb
    - setVertexIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f61c4dc
    - setVertexSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffc0f61b9dc
    - setVertexSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffc0f61ba45
    - setVertexSamplerState:lodMinClamp:lodMaxClamp:lodBias:atIndex:  : v44@0:8@16f24f28f32Q36  imp=0x7ffc0f61c86d
    - setVertexSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffc0f61bab0
    - setVertexSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f61ba1b
    - setVertexTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffc0f61baf0
    - setVertexTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f61bb43
    - setVertexVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f61c371
    - setVertexVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f61c392
    - setViewport:  : v64@0:8{?=dddddd}16  imp=0x7ffc0f61bb85
    - setViewportTransformEnabled:  : v20@0:8c16  imp=0x7ffc0f61caf9
    - setViewports:count:  : v32@0:8r^{?=dddddd}16Q24  imp=0x7ffc0f61bbb9
    - textureBarrier  : v16@0:8  imp=0x7ffc0f61bc54
    - tileHeight  : Q16@0:8  imp=0x7ffc0f61d1ea
    - tileWidth  : Q16@0:8  imp=0x7ffc0f61d1d9
    - updateFence:afterStages:  : v32@0:8@16Q24  imp=0x7ffc0f61addc
    - useHeaps:count:stages:  : v40@0:8r^@16Q24Q32  imp=0x7ffc0f61bd23
    - useResource:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ffc0f61be1d
    - useResources:count:usage:stages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ffc0f61be4d
    - waitForFence:beforeStages:  : v32@0:8@16Q24  imp=0x7ffc0f61ae92
    - getType  : Q16@0:8  imp=0x7ffc0f61c067
    - beginSegment:  : v20@0:8c16  imp=0x7ffc0f619186
    - initWithCommandBuffer:descriptor:  : @32@0:8@16@24  imp=0x7ffc0f6185ba
    - split  : v16@0:8  imp=0x7ffc0f6184ab
    - flushWrites  : v16@0:8  imp=0x7ffc0f619657
    - initWithCommandBuffer:descriptor:serializer:  : @40@0:8@16@24@32  imp=0x7ffc0f6185cf
    - setNeedsWrites:  : v20@0:8c16  imp=0x7ffc0f61d20c
    - addRenderTargetReferences  : c16@0:8  imp=0x7ffc0f61919c
    - writeDescriptor  : c16@0:8  imp=0x7ffc0f61895a
    - fixStoreActions:  : v24@0:8@16  imp=0x7ffc0f61c06f
    - forceLoadActions  : v16@0:8  imp=0x7ffc0f61c2b4
    - forceStoreActionsForPosition:  : v24@0:8Q16  imp=0x7ffc0f61c204
    - handleSplits  : c16@0:8  imp=0x7ffc0f619405
    - needsWrites  : c16@0:8  imp=0x7ffc0f61d1fb
    - setEncoderPosition:  : v24@0:8Q16  imp=0x7ffc0f61c2fb

## _MTLDeserializer : NSObject

- address: 0x7ffc42acf348  ro: 0x7ffc40ce5eb8
- instance size: 57  ivar start: 8  flags: 0x10
  ivar submissionQueue : @"NSObject<OS_dispatch_queue>" @ 8 (size 8)
  ivar completionQueue : @"NSObject<OS_dispatch_queue>" @ 16 (size 8)
  ivar commandQueue : @"<MTLCommandQueue>" @ 24 (size 8)
  ivar device : @"<MTLDevice>" @ 32 (size 8)
  ivar _objectDelegate : @"<MTLDeserializerObjectDelegate>" @ 40 (size 8)
  ivar eventListener : @"MTLSharedEventListener" @ 48 (size 8)
  ivar _generateResourceRefs : c @ 56 (size 1)
  property device : T@"<MTLDevice>",R,Vdevice
  property generateResourceRefs : Tc,R,V_generateResourceRefs
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (105):
    - dealloc  : v16@0:8  imp=0x7ffc0f61349a
    - initWithDevice:  : @24@0:8@16  imp=0x7ffc0f613482
    - device  : @16@0:8  imp=0x7ffc0f6176c7
    - newDepthStencilStateWithDescriptor:  : @24@0:8^{?=I{?=b3b1b1b1b26{?=b3b3b3b3b20II}{?=b3b3b3b3b20II}}}16  imp=0x7ffc0f613f73
    - newHeapWithDescriptor:  : @24@0:8^{?=I{?=QSCC}}16  imp=0x7ffc0f6140ca
    - newSamplerStateWithDescriptor:  : @24@0:8^{?=I{?=b2b2b1b3b4b4b4b4b2b5b1b1b3b28ffQ}}16  imp=0x7ffc0f613e1c
    - newTextureWithDescriptor:  : @24@0:8^{?=I{?=b4b1b1b1b1b8b16IIISSSSQ}}16  imp=0x7ffc0f613cc5
    - functionWithFunctionRef:  : @24@0:8Q16  imp=0x7ffc0f6176b5
    - deleteResource:  : v20@0:8I16  imp=0x7ffc0f616cfc
    - deleteSamplerStateForReference:  : v20@0:8I16  imp=0x7ffc0f6136d3
    - decodeSegmentWithHeader:withIterator:withDecoder:into:  : @48@0:8^{?=ICCC}16@24@32@40  imp=0x7ffc0f616e50
    - decodeSegments:lengths:count:into:  : v48@0:8^^v16^Q24Q32@40  imp=0x7ffc0f617555
    - deleteBufferForReference:  : v20@0:8I16  imp=0x7ffc0f61364f
    - deleteComputePipelineStateForReference:  : v20@0:8I16  imp=0x7ffc0f6135cb
    - deleteDepthStencilStateForReference:  : v20@0:8I16  imp=0x7ffc0f613715
    - deleteFenceForReference:  : v20@0:8I16  imp=0x7ffc0f613757
    - deleteFunctionForReference:  : v20@0:8I16  imp=0x7ffc0f613589
    - deleteHeapForReference:  : v20@0:8I16  imp=0x7ffc0f61381d
    - deleteObjectWithSerializedData:serializedDataSize:  : v32@0:8r*16Q24  imp=0x7ffc0f616d12
    - deleteRenderPipelineStateForReference:  : v20@0:8I16  imp=0x7ffc0f61360d
    - deleteTextureForReference:  : v20@0:8I16  imp=0x7ffc0f613691
    - getBufferForReference:  : @20@0:8I16  imp=0x7ffc0f613639
    - getComputePipelineStateForReference:  : @20@0:8I16  imp=0x7ffc0f6135b5
    - getDepthStencilStateForReference:  : @20@0:8I16  imp=0x7ffc0f6136ff
    - getFenceForReference:  : @20@0:8I16  imp=0x7ffc0f613741
    - getFunctionForReference:  : @20@0:8I16  imp=0x7ffc0f613573
    - getHeapForReference:  : @20@0:8I16  imp=0x7ffc0f613807
    - getRenderPipelineStateForReference:  : @20@0:8I16  imp=0x7ffc0f6135f7
    - getResourceForReference:  : @20@0:8I16  imp=0x7ffc0f617669
    - getSamplerStateForReference:  : @20@0:8I16  imp=0x7ffc0f6136bd
    - getTextureForReference:  : @20@0:8I16  imp=0x7ffc0f61367b
    - newHeapWithDescriptor:allocator:  : c32@0:8^{?=I{?=QSCC}}16@24  imp=0x7ffc0f614184
    - newSharedEventWithOptions:allocator:  : c32@0:8^{?=IQ}16@24  imp=0x7ffc0f615b75
    - registerBuffer:  : I24@0:8@16  imp=0x7ffc0f61767f
    - generateResourceRefs  : c16@0:8  imp=0x7ffc0f6176d1
    - getBytes:dataSize:command:  : v40@0:8^v16Q24r^{?=II}32  imp=0x7ffc0f615d9f
    - getEventForReference:  : @20@0:8I16  imp=0x7ffc0f613849
    - newFunctionWithSerializedMetallib:commandData:commandDataSize:overrideTargetTriple:allocator:  : c56@0:8@16r*24Q32@40@48  imp=0x7ffc0f61593a
    - newObjectCommandWithSerializedData:serializedDataSize:  : @32@0:8r*16Q24  imp=0x7ffc0f616d6d
    - newSharedEventWithEventPort:label:serializedData:serializedDataSize:allocator:  : v52@0:8I16@20r*28Q36@44  imp=0x7ffc0f615c68
    - newSharedTextureWithDescriptorSerializedData:serializedDataSize:allocator:  : @40@0:8r*16Q24@32  imp=0x7ffc0f61699a
    - newSharedTextureWithHandle:serializedData:serializedDataSize:allocator:  : v48@0:8@16r*24Q32@40  imp=0x7ffc0f616a7d
    - newTextureWithIOSurface:serializedData:serializedDataSize:allocator:  : v48@0:8^{__IOSurface=}16r*24Q32@40  imp=0x7ffc0f61680d
    - notifyListenerForEventWithSerializedData:serializedDataSize:block:allocator:  : v48@0:8r*16Q24@?32@40  imp=0x7ffc0f616c10
    - operationWithSerializedData:serializedDataSize:  : c32@0:8r*16Q24  imp=0x7ffc0f615f3b
    - operationWithSerializedData:serializedDataSize:allocator:  : c40@0:8r*16Q24@32  imp=0x7ffc0f615fa2
    - registerBufferForReference:buffer:  : I28@0:8I16@20  imp=0x7ffc0f613623
    - registerCommandQueue:  : I24@0:8@16  imp=0x7ffc0f61769a
    - registerCommandQueueForReference:commandQueue:  : I28@0:8I16@20  imp=0x7ffc0f61351b
    - submitCommandSegments:lengths:count:submissionCompleted:commandBufferCompleted:commandQueueRef:  : v60@0:8^^v16^Q24Q32@?40@?48I56  imp=0x7ffc0f616f77
    - getArgumentEncoderForReference:  : @20@0:8I16  imp=0x7ffc0f6137c5
    - heapMaxAvailableSizeWithAlignment:serializedDataSize:allocator:  : c40@0:8^{?=IQ}16Q24@32  imp=0x7ffc0f6145eb
    - deleteCommandQueueForReference:  : v20@0:8I16  imp=0x7ffc0f613547
    - argumentBufferLayoutConstantAtIndex:serializedDataSize:allocator:  : c40@0:8^{?=IQ}16Q24@32  imp=0x7ffc0f614dbe
    - argumentEncoderConstantAtIndex:serializedDataSize:allocator:  : c40@0:8^{?=IIQ}16Q24@32  imp=0x7ffc0f614e52
    - argumentEncoderSetValues:serializedDataSize:allocator:  : c40@0:8^{?=IC{?=QQ}}16Q24@32  imp=0x7ffc0f615150
    - bufferGPUAddress:serializedDataSize:allocator:  : c40@0:8^{?=I}16Q24@32  imp=0x7ffc0f61442e
    - computeInfo:serializedDataSize:allocator:  : c40@0:8^{?=I}16Q24@32  imp=0x7ffc0f61454b
    - deleteArgumentBufferLayoutForReference:  : v20@0:8I16  imp=0x7ffc0f613799
    - deleteArgumentEncoderForReference:  : v20@0:8I16  imp=0x7ffc0f6137db
    - deleteEventForReference:  : v20@0:8I16  imp=0x7ffc0f61385f
    - didModifyRange:serializedDataSize:  : c32@0:8^{?=IQQ}16Q24  imp=0x7ffc0f615bf5
    - doResourcesAlias:serializedDataSize:allocator:  : c40@0:8^{?=Ib1b31I[0I]}16Q24@32  imp=0x7ffc0f614f1a
    - getArgumentBufferLayoutForReference:  : @20@0:8I16  imp=0x7ffc0f613783
    - getCommandQueueForReference:  : @20@0:8I16  imp=0x7ffc0f613531
    - heapBufferSizeAndAlign:serializedDataSize:allocator:  : c40@0:8^{?=QS}16Q24@32  imp=0x7ffc0f6154c3
    - heapTextureSizeAndAlign:serializedDataSize:allocator:  : c40@0:8^{?={?=b4b1b1b1b1b8b16IIISSSSQ}}16Q24@32  imp=0x7ffc0f615424
    - initWithDevice:generateResourceRefs:  : @28@0:8@16c24  imp=0x7ffc0f61341a
    - initWithDevice:generateResourceRefs:objectDelegate:createQueues:  : @40@0:8@16c24@28c36  imp=0x7ffc0f613304
    - makeAliasiableResource:serializedDataSize:allocator:  : c40@0:8^{?=I}16Q24@32  imp=0x7ffc0f615554
    - minimumLinearTextureAlignment:serializedDataSize:allocator:  : c40@0:8^{?=I}16Q24@32  imp=0x7ffc0f614495
    - minimumTextureBufferAlignment:serializedDataSize:allocator:  : c40@0:8^{?=I}16Q24@32  imp=0x7ffc0f6144f0
    - newArgumentBufferLayoutWithStructType:serializedDataSize:allocator:  : c40@0:8^{?=IQ}16Q24@32  imp=0x7ffc0f614acf
    - newArgumentEncoderWithBufferLayout:serializedDataSize:allocator:  : c40@0:8^{?=II}16Q24@32  imp=0x7ffc0f614c81
    - newBufferWithHeap:allocator:  : c32@0:8^{?=IIQQSb1b16}16@24  imp=0x7ffc0f6142ee
    - newComputePipelineStateWithDescriptor:serializedDataSize:allocator:  : c40@0:8^{?=II}16Q24@32  imp=0x7ffc0f614662
    - newDepthStencilStateWithDescriptor:allocator:  : c32@0:8^{?=I{?=b3b1b1b1b26{?=b3b3b3b3b20II}{?=b3b3b3b3b20II}}}16@24  imp=0x7ffc0f61402d
    - newFence:allocator:  : c32@0:8^{?=I}16@24  imp=0x7ffc0f615a7d
    - newRenderPipelineStateWithDescriptor:serializedDataSize:allocator:  : c40@0:8^{?=II}16Q24@32  imp=0x7ffc0f61498d
    - newSamplerStateWithDescriptor:allocator:  : c32@0:8^{?=I{?=b2b2b1b3b4b4b4b4b2b5b1b1b3b28ffQ}}16@24  imp=0x7ffc0f613ed6
    - newSharedEvent:allocator:  : c32@0:8^{?=I}16@24  imp=0x7ffc0f615af9
    - newTextureViewWithBuffer:allocator:  : c32@0:8^{?=IIQQ{?=b4b1b1b1b1b8b16IIISSSSQ}}16@24  imp=0x7ffc0f6157da
    - newTextureViewWithPixelFormat:allocator:  : c32@0:8^{?=IIS}16@24  imp=0x7ffc0f6155dc
    - newTextureViewWithSwizzle:allocator:  : c32@0:8^{?=IISS{?=QQ}{?=QQ}CCCC}16@24  imp=0x7ffc0f615720
    - newTextureViewWithTextureType:allocator:  : c32@0:8^{?=IISS{?=QQ}{?=QQ}}16@24  imp=0x7ffc0f61566e
    - newTextureWithDescriptor:allocator:  : c32@0:8^{?=I{?=b4b1b1b1b1b8b16IIISSSSQ}}16@24  imp=0x7ffc0f613d7f
    - newTextureWithHeap:allocator:  : c32@0:8^{?=II{?=b4b1b1b1b1b8b16IIISSSSQ}b1b31Q}16@24  imp=0x7ffc0f614221
    - newTiledTextureViewWithBuffer:allocator:  : c32@0:8^{?=IIQQ{?=b4b1b1b1b1b8b16IIISSSSQ}}16@24  imp=0x7ffc0f61588a
    - registerArgumentBufferLayoutForReference:argumentBufferLayout:  : I28@0:8I16@20  imp=0x7ffc0f61376d
    - registerArgumentEncoderForReference:argumentEncoder:  : I28@0:8I16@20  imp=0x7ffc0f6137af
    - registerComputePipelineStateForReference:computePipeline:  : I28@0:8I16@20  imp=0x7ffc0f61359f
    - registerDepthStencilStateForReference:depthStencil:  : I28@0:8I16@20  imp=0x7ffc0f6136e9
    - registerEventForReference:event:  : I28@0:8I16@20  imp=0x7ffc0f613833
    - registerFenceForReference:fence:  : I28@0:8I16@20  imp=0x7ffc0f61372b
    - registerFunctionForReference:function:  : I28@0:8I16@20  imp=0x7ffc0f61355d
    - registerHeapForReference:heap:  : I28@0:8I16@20  imp=0x7ffc0f6137f1
    - registerRenderPipelineStateForReference:renderPipeline:  : I28@0:8I16@20  imp=0x7ffc0f6135e1
    - registerSamplerStateForReference:sampler:  : I28@0:8I16@20  imp=0x7ffc0f6136a7
    - registerTextureForReference:texture:  : I28@0:8I16@20  imp=0x7ffc0f613665
    - replaceRegion:  : @24@0:8r^{?=II}16  imp=0x7ffc0f615d10
    - sharedEventSetSignaledValue:serializedDataSize:allocator:  : c40@0:8^{?=IQ}16Q24@32  imp=0x7ffc0f61509f
    - sharedEventSignaledValue:serializedDataSize:allocator:  : c40@0:8^{?=I}16Q24@32  imp=0x7ffc0f61503e
    - sharedEventWaitSignaledValue:serializedDataSize:allocator:  : c40@0:8^{?=IQQ}16Q24@32  imp=0x7ffc0f6150e0
    - sizeInfoForHeap:serializedDataSize:allocator:  : c40@0:8^{?=I}16Q24@32  imp=0x7ffc0f6143a5
    - uniqueIdentifier:serializedDataSize:allocator:  : c40@0:8^{?=Ii}16Q24@32  imp=0x7ffc0f6148c9

## _MTLDeserializerHashObjectDelegate : NSObject

- address: 0x7ffc42acf2a8  ro: 0x7ffc40ce5868
- instance size: 112  ivar start: 8  flags: 0x10
  ivar _commandQueues : @"NSMutableDictionary" @ 8 (size 8)
  ivar _functions : @"NSMutableDictionary" @ 16 (size 8)
  ivar _computePipelines : @"NSMutableDictionary" @ 24 (size 8)
  ivar _renderPipelines : @"NSMutableDictionary" @ 32 (size 8)
  ivar _buffers : @"NSMutableDictionary" @ 40 (size 8)
  ivar _textures : @"NSMutableDictionary" @ 48 (size 8)
  ivar _samplers : @"NSMutableDictionary" @ 56 (size 8)
  ivar _depthStencils : @"NSMutableDictionary" @ 64 (size 8)
  ivar _fences : @"NSMutableDictionary" @ 72 (size 8)
  ivar _argumentBufferLayouts : @"NSMutableDictionary" @ 80 (size 8)
  ivar _argumentEncoders : @"NSMutableDictionary" @ 88 (size 8)
  ivar _heaps : @"NSMutableDictionary" @ 96 (size 8)
  ivar _events : @"NSMutableDictionary" @ 104 (size 8)
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (44):
    - dealloc  : v16@0:8  imp=0x7ffc0f6102d4
    - init  : @16@0:8  imp=0x7ffc0f6101c4
    - functionWithFunctionRef:  : @24@0:8Q16  imp=0x7ffc0f6123c9
    - deleteSamplerStateForReference:  : v20@0:8I16  imp=0x7ffc0f611387
    - deleteBufferForReference:  : v20@0:8I16  imp=0x7ffc0f610ef1
    - deleteComputePipelineStateForReference:  : v20@0:8I16  imp=0x7ffc0f610a5b
    - deleteDepthStencilStateForReference:  : v20@0:8I16  imp=0x7ffc0f6115d2
    - deleteFenceForReference:  : v20@0:8I16  imp=0x7ffc0f61181d
    - deleteFunctionForReference:  : v20@0:8I16  imp=0x7ffc0f610810
    - deleteHeapForReference:  : v20@0:8I16  imp=0x7ffc0f611efe
    - deleteRenderPipelineStateForReference:  : v20@0:8I16  imp=0x7ffc0f610ca6
    - deleteTextureForReference:  : v20@0:8I16  imp=0x7ffc0f61113c
    - getBufferForReference:  : @20@0:8I16  imp=0x7ffc0f610e3e
    - getComputePipelineStateForReference:  : @20@0:8I16  imp=0x7ffc0f6109a8
    - getDepthStencilStateForReference:  : @20@0:8I16  imp=0x7ffc0f61151f
    - getFenceForReference:  : @20@0:8I16  imp=0x7ffc0f61176a
    - getFunctionForReference:  : @20@0:8I16  imp=0x7ffc0f61075d
    - getHeapForReference:  : @20@0:8I16  imp=0x7ffc0f611e4b
    - getRenderPipelineStateForReference:  : @20@0:8I16  imp=0x7ffc0f610bf3
    - getResourceForReference:  : @20@0:8I16  imp=0x7ffc0f6122f5
    - getSamplerStateForReference:  : @20@0:8I16  imp=0x7ffc0f6112d4
    - getTextureForReference:  : @20@0:8I16  imp=0x7ffc0f611089
    - getEventForReference:  : @20@0:8I16  imp=0x7ffc0f612096
    - registerBufferForReference:buffer:  : I28@0:8I16@20  imp=0x7ffc0f610d6a
    - registerCommandQueueForReference:commandQueue:  : I28@0:8I16@20  imp=0x7ffc0f61043e
    - getArgumentEncoderForReference:  : @20@0:8I16  imp=0x7ffc0f611c00
    - deleteCommandQueueForReference:  : v20@0:8I16  imp=0x7ffc0f6105c5
    - deleteArgumentBufferLayoutForReference:  : v20@0:8I16  imp=0x7ffc0f611a68
    - deleteArgumentEncoderForReference:  : v20@0:8I16  imp=0x7ffc0f611cb3
    - deleteEventForReference:  : v20@0:8I16  imp=0x7ffc0f612149
    - deleteResourceForReference:  : v20@0:8I16  imp=0x7ffc0f61220d
    - getArgumentBufferLayoutForReference:  : @20@0:8I16  imp=0x7ffc0f6119b5
    - getCommandQueueForReference:  : @20@0:8I16  imp=0x7ffc0f610512
    - registerArgumentBufferLayoutForReference:argumentBufferLayout:  : I28@0:8I16@20  imp=0x7ffc0f6118e1
    - registerArgumentEncoderForReference:argumentEncoder:  : I28@0:8I16@20  imp=0x7ffc0f611b2c
    - registerComputePipelineStateForReference:computePipeline:  : I28@0:8I16@20  imp=0x7ffc0f6108d4
    - registerDepthStencilStateForReference:depthStencil:  : I28@0:8I16@20  imp=0x7ffc0f61144b
    - registerEventForReference:event:  : I28@0:8I16@20  imp=0x7ffc0f611fc2
    - registerFenceForReference:fence:  : I28@0:8I16@20  imp=0x7ffc0f611696
    - registerFunctionForReference:function:  : I28@0:8I16@20  imp=0x7ffc0f610689
    - registerHeapForReference:heap:  : I28@0:8I16@20  imp=0x7ffc0f611d77
    - registerRenderPipelineStateForReference:renderPipeline:  : I28@0:8I16@20  imp=0x7ffc0f610b1f
    - registerSamplerStateForReference:sampler:  : I28@0:8I16@20  imp=0x7ffc0f611200
    - registerTextureForReference:texture:  : I28@0:8I16@20  imp=0x7ffc0f610fb5

## _MTLDeserializerObjectMapObjectDelegate : NSObject

- address: 0x7ffc42acf2f8  ro: 0x7ffc40ce5b28
- instance size: 120  ivar start: 8  flags: 0x10
  ivar _commandQueueMap : ^v @ 8 (size 8)
  ivar _functionMap : ^v @ 16 (size 8)
  ivar _computePipelineMap : ^v @ 24 (size 8)
  ivar _renderPipelineMap : ^v @ 32 (size 8)
  ivar _bufferMap : ^v @ 40 (size 8)
  ivar _textureMap : ^v @ 48 (size 8)
  ivar _samplerMap : ^v @ 56 (size 8)
  ivar _depthStencilMap : ^v @ 64 (size 8)
  ivar _fenceMap : ^v @ 72 (size 8)
  ivar _argumentBufferLayoutMap : ^v @ 80 (size 8)
  ivar _argumentEncoderMap : ^v @ 88 (size 8)
  ivar _heapMap : ^v @ 96 (size 8)
  ivar _eventMap : ^v @ 104 (size 8)
  ivar _resourceMapQueue : @"NSObject<OS_dispatch_queue>" @ 112 (size 8)
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (44):
    - dealloc  : v16@0:8  imp=0x7ffc0f612952
    - init  : @16@0:8  imp=0x7ffc0f6125ad
    - functionWithFunctionRef:  : @24@0:8Q16  imp=0x7ffc0f6132af
    - deleteSamplerStateForReference:  : v20@0:8I16  imp=0x7ffc0f612f7e
    - deleteBufferForReference:  : v20@0:8I16  imp=0x7ffc0f612e88
    - deleteComputePipelineStateForReference:  : v20@0:8I16  imp=0x7ffc0f612d92
    - deleteDepthStencilStateForReference:  : v20@0:8I16  imp=0x7ffc0f612ff9
    - deleteFenceForReference:  : v20@0:8I16  imp=0x7ffc0f613074
    - deleteFunctionForReference:  : v20@0:8I16  imp=0x7ffc0f612d17
    - deleteHeapForReference:  : v20@0:8I16  imp=0x7ffc0f6131e5
    - deleteRenderPipelineStateForReference:  : v20@0:8I16  imp=0x7ffc0f612e0d
    - deleteTextureForReference:  : v20@0:8I16  imp=0x7ffc0f612f03
    - getBufferForReference:  : @20@0:8I16  imp=0x7ffc0f612e71
    - getComputePipelineStateForReference:  : @20@0:8I16  imp=0x7ffc0f612d7b
    - getDepthStencilStateForReference:  : @20@0:8I16  imp=0x7ffc0f612fe2
    - getFenceForReference:  : @20@0:8I16  imp=0x7ffc0f61305d
    - getFunctionForReference:  : @20@0:8I16  imp=0x7ffc0f612d00
    - getHeapForReference:  : @20@0:8I16  imp=0x7ffc0f6131ce
    - getRenderPipelineStateForReference:  : @20@0:8I16  imp=0x7ffc0f612df6
    - getResourceForReference:  : @20@0:8I16  imp=0x7ffc0f6132d1
    - getSamplerStateForReference:  : @20@0:8I16  imp=0x7ffc0f612f67
    - getTextureForReference:  : @20@0:8I16  imp=0x7ffc0f612eec
    - getEventForReference:  : @20@0:8I16  imp=0x7ffc0f613249
    - registerBufferForReference:buffer:  : I28@0:8I16@20  imp=0x7ffc0f612e5c
    - registerCommandQueueForReference:commandQueue:  : I28@0:8I16@20  imp=0x7ffc0f612b3e
    - getArgumentEncoderForReference:  : @20@0:8I16  imp=0x7ffc0f613153
    - deleteCommandQueueForReference:  : v20@0:8I16  imp=0x7ffc0f612c9c
    - deleteArgumentBufferLayoutForReference:  : v20@0:8I16  imp=0x7ffc0f6130ef
    - deleteArgumentEncoderForReference:  : v20@0:8I16  imp=0x7ffc0f61316a
    - deleteEventForReference:  : v20@0:8I16  imp=0x7ffc0f613260
    - deleteResourceForReference:  : v20@0:8I16  imp=0x7ffc0f6132c1
    - getArgumentBufferLayoutForReference:  : @20@0:8I16  imp=0x7ffc0f6130d8
    - getCommandQueueForReference:  : @20@0:8I16  imp=0x7ffc0f612be4
    - registerArgumentBufferLayoutForReference:argumentBufferLayout:  : I28@0:8I16@20  imp=0x7ffc0f6130c3
    - registerArgumentEncoderForReference:argumentEncoder:  : I28@0:8I16@20  imp=0x7ffc0f61313e
    - registerComputePipelineStateForReference:computePipeline:  : I28@0:8I16@20  imp=0x7ffc0f612d66
    - registerDepthStencilStateForReference:depthStencil:  : I28@0:8I16@20  imp=0x7ffc0f612fcd
    - registerEventForReference:event:  : I28@0:8I16@20  imp=0x7ffc0f613234
    - registerFenceForReference:fence:  : I28@0:8I16@20  imp=0x7ffc0f613048
    - registerFunctionForReference:function:  : I28@0:8I16@20  imp=0x7ffc0f612ceb
    - registerHeapForReference:heap:  : I28@0:8I16@20  imp=0x7ffc0f6131b9
    - registerRenderPipelineStateForReference:renderPipeline:  : I28@0:8I16@20  imp=0x7ffc0f612de1
    - registerSamplerStateForReference:sampler:  : I28@0:8I16@20  imp=0x7ffc0f612f52
    - registerTextureForReference:texture:  : I28@0:8I16@20  imp=0x7ffc0f612ed7

# Protocols

## MTLBlitCommandEncoder
  required_instance (23):
      - synchronizeTexture:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ffc0f6249f0
      - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v120@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96  imp=0x7ffc0f6249fc
      - copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:options:  : v128@0:8@16Q24Q32Q40{?=QQQ}48@72Q80Q88{?=QQQ}96Q120  imp=0x7ffc0f624a08
      - copyFromBuffer:sourceOffset:toBuffer:destinationOffset:size:  : v56@0:8@16Q24@32Q40Q48  imp=0x7ffc0f624a14
      - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:  : v120@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112  imp=0x7ffc0f624a20
      - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:options:  : v128@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104Q112Q120  imp=0x7ffc0f624a2c
      - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v136@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112  imp=0x7ffc0f624a38
      - copyFromTexture:sourceSlice:sourceLevel:toTexture:destinationSlice:destinationLevel:sliceCount:levelCount:  : v80@0:8@16Q24Q32@40Q48Q56Q64Q72  imp=0x7ffc0f624a44
      - copyFromTexture:toTexture:  : v32@0:8@16@24  imp=0x7ffc0f624a50
      - copyIndirectCommandBuffer:sourceRange:destination:destinationIndex:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ffc0f624a5c
      - fillBuffer:range:value:  : v44@0:8@16{_NSRange=QQ}24C40  imp=0x7ffc0f624a68
      - generateMipmapsForTexture:  : v24@0:8@16  imp=0x7ffc0f624a74
      - optimizeContentsForCPUAccess:  : v24@0:8@16  imp=0x7ffc0f624a80
      - optimizeContentsForCPUAccess:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ffc0f624a8c
      - optimizeContentsForGPUAccess:  : v24@0:8@16  imp=0x7ffc0f624a98
      - optimizeContentsForGPUAccess:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ffc0f624aa4
      - optimizeIndirectCommandBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffc0f624ab0
      - resetCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffc0f624abc
      - resolveCounters:inRange:destinationBuffer:destinationOffset:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ffc0f624ac8
      - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffc0f624ad4
      - synchronizeResource:  : v24@0:8@16  imp=0x7ffc0f624ae0
      - updateFence:  : v24@0:8@16  imp=0x7ffc0f624aec
      - waitForFence:  : v24@0:8@16  imp=0x7ffc0f624af8
  optional_instance (2):
      - getTextureAccessCounters:region:mipLevel:slice:resetCounters:countersBuffer:countersBufferOffset:  : v108@0:8@16{?={?=QQQ}{?=QQQ}}24Q72Q80c88@92Q100  imp=0x7ffc0f625bd0
      - resetTextureAccessCounters:region:mipLevel:slice:  : v88@0:8@16{?={?=QQQ}{?=QQQ}}24Q72Q80  imp=0x7ffc0f625bdc

## MTLBlitCommandEncoderSPI
  required_instance (7):
      - copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:options:  : v144@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112Q136  imp=0x7ffc0f624b10
      - fillBuffer:range:pattern4:  : v44@0:8@16{_NSRange=QQ}24I40  imp=0x7ffc0f624b1c
      - fillTexture:level:slice:region:bytes:length:  : v104@0:8@16Q24Q32{?={?=QQQ}{?=QQQ}}40r^v88Q96  imp=0x7ffc0f624b28
      - fillTexture:level:slice:region:color:  : v120@0:8@16Q24Q32{?={?=QQQ}{?=QQQ}}40{?=dddd}88  imp=0x7ffc0f624b34
      - fillTexture:level:slice:region:color:pixelFormat:  : v128@0:8@16Q24Q32{?={?=QQQ}{?=QQQ}}40{?=dddd}88Q120  imp=0x7ffc0f624b40
      - invalidateCompressedTexture:  : v24@0:8@16  imp=0x7ffc0f624b4c
      - invalidateCompressedTexture:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ffc0f624b58

## MTLCommandEncoder
  required_instance (7):
      - pushDebugGroup:  : v24@0:8@16  imp=0x7ffc0f624b70
      - device  : @16@0:8  imp=0x7ffc0f624b7c
      - endEncoding  : v16@0:8  imp=0x7ffc0f624b88
      - insertDebugSignpost:  : v24@0:8@16  imp=0x7ffc0f624b94
      - label  : @16@0:8  imp=0x7ffc0f624ba0
      - popDebugGroup  : v16@0:8  imp=0x7ffc0f624bac
      - setLabel:  : v24@0:8@16  imp=0x7ffc0f624bb8
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C

## MTLCommandEncoderSPI
  required_instance (1):
      - endEncodingAndRetrieveProgramAddressTable  : @16@0:8  imp=0x7ffc0f624bd0

## MTLComputeCommandEncoder
  required_instance (39):
      - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ffc0f624be8
      - dispatchThreadgroups:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffc0f624bf4
      - dispatchThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerThreadgroup:  : v56@0:8@16Q24{?=QQQ}32  imp=0x7ffc0f624c00
      - dispatchThreads:threadsPerThreadgroup:  : v64@0:8{?=QQQ}16{?=QQQ}40  imp=0x7ffc0f624c0c
      - dispatchType  : Q16@0:8  imp=0x7ffc0f624c18
      - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffc0f624c24
      - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffc0f624c30
      - memoryBarrierWithResources:count:  : v32@0:8r^@16Q24  imp=0x7ffc0f624c3c
      - memoryBarrierWithScope:  : v24@0:8Q16  imp=0x7ffc0f624c48
      - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffc0f624c54
      - setAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f624c60
      - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffc0f624c6c
      - setBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffc0f624c78
      - setBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffc0f624c84
      - setBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffc0f624c90
      - setBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ffc0f624c9c
      - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffc0f624ca8
      - setBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffc0f624cb4
      - setBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ffc0f624cc0
      - setComputePipelineState:  : v24@0:8@16  imp=0x7ffc0f624ccc
      - setImageblockWidth:height:  : v32@0:8Q16Q24  imp=0x7ffc0f624cd8
      - setIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f624ce4
      - setIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f624cf0
      - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffc0f624cfc
      - setSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffc0f624d08
      - setSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffc0f624d14
      - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f624d20
      - setStageInRegion:  : v64@0:8{?={?=QQQ}{?=QQQ}}16  imp=0x7ffc0f624d2c
      - setStageInRegionWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ffc0f624d38
      - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffc0f624d44
      - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f624d50
      - setThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffc0f624d5c
      - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f624d68
      - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f624d74
      - updateFence:  : v24@0:8@16  imp=0x7ffc0f624d80
      - useHeap:  : v24@0:8@16  imp=0x7ffc0f624d8c
      - useResource:usage:  : v32@0:8@16Q24  imp=0x7ffc0f624d98
      - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ffc0f624da4
      - waitForFence:  : v24@0:8@16  imp=0x7ffc0f624db0
  property dispatchType : TQ,R

## MTLComputeCommandEncoderSPI
  required_instance (6):
      - setThreadgroupDistributionMode:  : v24@0:8q16  imp=0x7ffc0f624dc8
      - newKernelDebugInfo  : @16@0:8  imp=0x7ffc0f624dd4
      - setThreadgroupDistributionModeWithClusterGroupIndex:  : v20@0:8I16  imp=0x7ffc0f624de0
      - setThreadgroupPackingDisabled:  : v20@0:8c16  imp=0x7ffc0f624dec
      - useResidencySet:  : v24@0:8@16  imp=0x7ffc0f624df8
      - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ffc0f624e04
  optional_instance (19):
      - encodeStartElse  : v16@0:8  imp=0x7ffc0f625bf0
      - signalProgress:  : v20@0:8I16  imp=0x7ffc0f625bfc
      - beginVirtualSubstream  : v16@0:8  imp=0x7ffc0f625c08
      - dispatchThreadsWithIndirectBuffer:indirectBufferOffset:  : v32@0:8@16Q24  imp=0x7ffc0f625c14
      - enableNullBufferBinds:  : v20@0:8c16  imp=0x7ffc0f625c20
      - encodeEndDoWhile:offset:comparison:referenceValue:  : c44@0:8@16Q24Q32I40  imp=0x7ffc0f625c2c
      - encodeEndIf  : c16@0:8  imp=0x7ffc0f625c38
      - encodeEndWhile  : c16@0:8  imp=0x7ffc0f625c44
      - encodeStartDoWhile  : v16@0:8  imp=0x7ffc0f625c50
      - encodeStartIf:offset:comparison:referenceValue:  : v44@0:8@16Q24Q32I40  imp=0x7ffc0f625c5c
      - encodeStartWhile:offset:comparison:referenceValue:  : v44@0:8@16Q24Q32I40  imp=0x7ffc0f625c68
      - endVirtualSubstream  : v16@0:8  imp=0x7ffc0f625c74
      - insertCompressedTextureReinterpretationFlush  : v16@0:8  imp=0x7ffc0f625c80
      - insertUncompressedToCompressedFlush  : v16@0:8  imp=0x7ffc0f625c8c
      - nextVirtualSubstream  : Q16@0:8  imp=0x7ffc0f625c98
      - setSubstream:  : v20@0:8I16  imp=0x7ffc0f625ca4
      - useResourceGroup:usage:  : v32@0:8@16Q24  imp=0x7ffc0f625cb0
      - waitForProgress:  : v20@0:8I16  imp=0x7ffc0f625cbc
      - waitForVirtualSubstream:  : v24@0:8Q16  imp=0x7ffc0f625cc8

## MTLDeserializationContext
  required_instance (1):
      - functionWithFunctionRef:  : @24@0:8Q16  imp=0x7ffc0f624e18

## MTLDeserializer
  required_instance (44):
      - deleteResource:  : v20@0:8I16  imp=0x7ffc0f624e30
      - decodeSegments:lengths:count:into:  : v48@0:8^^v16^Q24Q32@40  imp=0x7ffc0f624e3c
      - deleteObjectWithSerializedData:serializedDataSize:  : v32@0:8r*16Q24  imp=0x7ffc0f624e48
      - getBufferForReference:  : @20@0:8I16  imp=0x7ffc0f624e54
      - getComputePipelineStateForReference:  : @20@0:8I16  imp=0x7ffc0f624e60
      - getDepthStencilStateForReference:  : @20@0:8I16  imp=0x7ffc0f624e6c
      - getFenceForReference:  : @20@0:8I16  imp=0x7ffc0f624e78
      - getFunctionForReference:  : @20@0:8I16  imp=0x7ffc0f624e84
      - getHeapForReference:  : @20@0:8I16  imp=0x7ffc0f624e90
      - getRenderPipelineStateForReference:  : @20@0:8I16  imp=0x7ffc0f624e9c
      - getResourceForReference:  : @20@0:8I16  imp=0x7ffc0f624ea8
      - getSamplerStateForReference:  : @20@0:8I16  imp=0x7ffc0f624eb4
      - getTextureForReference:  : @20@0:8I16  imp=0x7ffc0f624ec0
      - registerBuffer:  : I24@0:8@16  imp=0x7ffc0f624ecc
      - generateResourceRefs  : c16@0:8  imp=0x7ffc0f624ed8
      - getBytes:dataSize:command:  : v40@0:8^v16Q24r^{?=II}32  imp=0x7ffc0f624ee4
      - getEventForReference:  : @20@0:8I16  imp=0x7ffc0f624ef0
      - newFunctionWithSerializedMetallib:commandData:commandDataSize:overrideTargetTriple:allocator:  : c56@0:8@16r*24Q32@40@48  imp=0x7ffc0f624efc
      - newObjectCommandWithSerializedData:serializedDataSize:  : @32@0:8r*16Q24  imp=0x7ffc0f624f08
      - newSharedEventWithEventPort:label:serializedData:serializedDataSize:allocator:  : v52@0:8I16@20r*28Q36@44  imp=0x7ffc0f624f14
      - newSharedTextureWithDescriptorSerializedData:serializedDataSize:allocator:  : @40@0:8r*16Q24@32  imp=0x7ffc0f624f20
      - newSharedTextureWithHandle:serializedData:serializedDataSize:allocator:  : v48@0:8@16r*24Q32@40  imp=0x7ffc0f624f2c
      - newTextureWithIOSurface:serializedData:serializedDataSize:allocator:  : v48@0:8^{__IOSurface=}16r*24Q32@40  imp=0x7ffc0f624f38
      - notifyListenerForEventWithSerializedData:serializedDataSize:block:allocator:  : v48@0:8r*16Q24@?32@40  imp=0x7ffc0f624f44
      - operationWithSerializedData:serializedDataSize:  : c32@0:8r*16Q24  imp=0x7ffc0f624f50
      - operationWithSerializedData:serializedDataSize:allocator:  : c40@0:8r*16Q24@32  imp=0x7ffc0f624f5c
      - registerBufferForReference:buffer:  : I28@0:8I16@20  imp=0x7ffc0f624f68
      - registerCommandQueue:  : I24@0:8@16  imp=0x7ffc0f624f74
      - registerCommandQueueForReference:commandQueue:  : I28@0:8I16@20  imp=0x7ffc0f624f80
      - submitCommandSegments:lengths:count:submissionCompleted:commandBufferCompleted:commandQueueRef:  : v60@0:8^^v16^Q24Q32@?40@?48I56  imp=0x7ffc0f624f8c
      - getArgumentEncoderForReference:  : @20@0:8I16  imp=0x7ffc0f624f98
      - getArgumentBufferLayoutForReference:  : @20@0:8I16  imp=0x7ffc0f624fa4
      - getCommandQueueForReference:  : @20@0:8I16  imp=0x7ffc0f624fb0
      - registerArgumentBufferLayoutForReference:argumentBufferLayout:  : I28@0:8I16@20  imp=0x7ffc0f624fbc
      - registerArgumentEncoderForReference:argumentEncoder:  : I28@0:8I16@20  imp=0x7ffc0f624fc8
      - registerComputePipelineStateForReference:computePipeline:  : I28@0:8I16@20  imp=0x7ffc0f624fd4
      - registerDepthStencilStateForReference:depthStencil:  : I28@0:8I16@20  imp=0x7ffc0f624fe0
      - registerEventForReference:event:  : I28@0:8I16@20  imp=0x7ffc0f624fec
      - registerFenceForReference:fence:  : I28@0:8I16@20  imp=0x7ffc0f624ff8
      - registerFunctionForReference:function:  : I28@0:8I16@20  imp=0x7ffc0f625004
      - registerHeapForReference:heap:  : I28@0:8I16@20  imp=0x7ffc0f625010
      - registerRenderPipelineStateForReference:renderPipeline:  : I28@0:8I16@20  imp=0x7ffc0f62501c
      - registerSamplerStateForReference:sampler:  : I28@0:8I16@20  imp=0x7ffc0f625028
      - registerTextureForReference:texture:  : I28@0:8I16@20  imp=0x7ffc0f625034
  property generateResourceRefs : Tc,R

## MTLDeserializerDecoder
  required_instance (3):
      - type  : C16@0:8  imp=0x7ffc0f625048
      - fault  : v16@0:8  imp=0x7ffc0f625054
      - decodeWithHeader:withIterator:  : v32@0:8^{?=ICCC}16@24  imp=0x7ffc0f625060
  property type : TC,R

## MTLDeserializerObjectDelegate
  required_instance (41):
      - deleteSamplerStateForReference:  : v20@0:8I16  imp=0x7ffc0f625078
      - deleteBufferForReference:  : v20@0:8I16  imp=0x7ffc0f625084
      - deleteComputePipelineStateForReference:  : v20@0:8I16  imp=0x7ffc0f625090
      - deleteDepthStencilStateForReference:  : v20@0:8I16  imp=0x7ffc0f62509c
      - deleteFenceForReference:  : v20@0:8I16  imp=0x7ffc0f6250a8
      - deleteFunctionForReference:  : v20@0:8I16  imp=0x7ffc0f6250b4
      - deleteHeapForReference:  : v20@0:8I16  imp=0x7ffc0f6250c0
      - deleteRenderPipelineStateForReference:  : v20@0:8I16  imp=0x7ffc0f6250cc
      - deleteTextureForReference:  : v20@0:8I16  imp=0x7ffc0f6250d8
      - getBufferForReference:  : @20@0:8I16  imp=0x7ffc0f6250e4
      - getComputePipelineStateForReference:  : @20@0:8I16  imp=0x7ffc0f6250f0
      - getDepthStencilStateForReference:  : @20@0:8I16  imp=0x7ffc0f6250fc
      - getFenceForReference:  : @20@0:8I16  imp=0x7ffc0f625108
      - getFunctionForReference:  : @20@0:8I16  imp=0x7ffc0f625114
      - getHeapForReference:  : @20@0:8I16  imp=0x7ffc0f625120
      - getRenderPipelineStateForReference:  : @20@0:8I16  imp=0x7ffc0f62512c
      - getResourceForReference:  : @20@0:8I16  imp=0x7ffc0f625138
      - getSamplerStateForReference:  : @20@0:8I16  imp=0x7ffc0f625144
      - getTextureForReference:  : @20@0:8I16  imp=0x7ffc0f625150
      - getEventForReference:  : @20@0:8I16  imp=0x7ffc0f62515c
      - registerBufferForReference:buffer:  : I28@0:8I16@20  imp=0x7ffc0f625168
      - registerCommandQueueForReference:commandQueue:  : I28@0:8I16@20  imp=0x7ffc0f625174
      - getArgumentEncoderForReference:  : @20@0:8I16  imp=0x7ffc0f625180
      - deleteCommandQueueForReference:  : v20@0:8I16  imp=0x7ffc0f62518c
      - deleteArgumentBufferLayoutForReference:  : v20@0:8I16  imp=0x7ffc0f625198
      - deleteArgumentEncoderForReference:  : v20@0:8I16  imp=0x7ffc0f6251a4
      - deleteEventForReference:  : v20@0:8I16  imp=0x7ffc0f6251b0
      - deleteResourceForReference:  : v20@0:8I16  imp=0x7ffc0f6251bc
      - getArgumentBufferLayoutForReference:  : @20@0:8I16  imp=0x7ffc0f6251c8
      - getCommandQueueForReference:  : @20@0:8I16  imp=0x7ffc0f6251d4
      - registerArgumentBufferLayoutForReference:argumentBufferLayout:  : I28@0:8I16@20  imp=0x7ffc0f6251e0
      - registerArgumentEncoderForReference:argumentEncoder:  : I28@0:8I16@20  imp=0x7ffc0f6251ec
      - registerComputePipelineStateForReference:computePipeline:  : I28@0:8I16@20  imp=0x7ffc0f6251f8
      - registerDepthStencilStateForReference:depthStencil:  : I28@0:8I16@20  imp=0x7ffc0f625204
      - registerEventForReference:event:  : I28@0:8I16@20  imp=0x7ffc0f625210
      - registerFenceForReference:fence:  : I28@0:8I16@20  imp=0x7ffc0f62521c
      - registerFunctionForReference:function:  : I28@0:8I16@20  imp=0x7ffc0f625228
      - registerHeapForReference:heap:  : I28@0:8I16@20  imp=0x7ffc0f625234
      - registerRenderPipelineStateForReference:renderPipeline:  : I28@0:8I16@20  imp=0x7ffc0f625240
      - registerSamplerStateForReference:sampler:  : I28@0:8I16@20  imp=0x7ffc0f62524c
      - registerTextureForReference:texture:  : I28@0:8I16@20  imp=0x7ffc0f625258

## MTLParallelRenderCommandEncoder
  required_instance (7):
      - renderCommandEncoder  : @16@0:8  imp=0x7ffc0f625270
      - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ffc0f62527c
      - setColorStoreActionOptions:atIndex:  : v32@0:8Q16Q24  imp=0x7ffc0f625288
      - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ffc0f625294
      - setDepthStoreActionOptions:  : v24@0:8Q16  imp=0x7ffc0f6252a0
      - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ffc0f6252ac
      - setStencilStoreActionOptions:  : v24@0:8Q16  imp=0x7ffc0f6252b8

## MTLParallelRenderCommandEncoderSPI
  required_instance (2):
      - separateCommits  : c16@0:8  imp=0x7ffc0f6252d0
      - setSeparateCommits:  : v20@0:8c16  imp=0x7ffc0f6252dc
  optional_instance (1):
      - sampledRenderCommandEncoderWithProgramInfoBuffer:capacity:  : @32@0:8^(?={?=b8b24IQQ}{?=b8b24IQQ})16Q24  imp=0x7ffc0f625ce0
  property separateCommits : Tc

## MTLRenderCommandEncoder
  required_instance (129):
      - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffc0f6252f0
      - setScissorRect:  : v48@0:8{?=QQQQ}16  imp=0x7ffc0f6252fc
      - setTileSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f625308
      - setVertexBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffc0f625314
      - useHeap:stages:  : v32@0:8@16Q24  imp=0x7ffc0f625320
      - setMeshSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f62532c
      - setVisibilityResultMode:offset:  : v32@0:8Q16Q24  imp=0x7ffc0f625338
      - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ffc0f625344
      - dispatchThreadsPerTile:  : v40@0:8{?=QQQ}16  imp=0x7ffc0f625350
      - drawIndexedPatches:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v72@0:8Q16@24Q32@40Q48@56Q64  imp=0x7ffc0f62535c
      - drawIndexedPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:controlPointIndexBuffer:controlPointIndexBufferOffset:instanceCount:baseInstance:  : v88@0:8Q16Q24Q32@40Q48@56Q64Q72Q80  imp=0x7ffc0f625368
      - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:  : v56@0:8Q16Q24Q32@40Q48  imp=0x7ffc0f625374
      - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:  : v64@0:8Q16Q24Q32@40Q48Q56  imp=0x7ffc0f625380
      - drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:  : v80@0:8Q16Q24Q32@40Q48Q56q64Q72  imp=0x7ffc0f62538c
      - drawIndexedPrimitives:indexType:indexBuffer:indexBufferOffset:indirectBuffer:indirectBufferOffset:  : v64@0:8Q16Q24@32Q40@48Q56  imp=0x7ffc0f625398
      - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffc0f6253a4
      - drawMeshThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v80@0:8@16Q24{?=QQQ}32{?=QQQ}56  imp=0x7ffc0f6253b0
      - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffc0f6253bc
      - drawPatches:patchIndexBuffer:patchIndexBufferOffset:indirectBuffer:indirectBufferOffset:  : v56@0:8Q16@24Q32@40Q48  imp=0x7ffc0f6253c8
      - drawPatches:patchStart:patchCount:patchIndexBuffer:patchIndexBufferOffset:instanceCount:baseInstance:  : v72@0:8Q16Q24Q32@40Q48Q56Q64  imp=0x7ffc0f6253d4
      - drawPrimitives:indirectBuffer:indirectBufferOffset:  : v40@0:8Q16@24Q32  imp=0x7ffc0f6253e0
      - drawPrimitives:vertexStart:vertexCount:  : v40@0:8Q16Q24Q32  imp=0x7ffc0f6253ec
      - drawPrimitives:vertexStart:vertexCount:instanceCount:  : v48@0:8Q16Q24Q32Q40  imp=0x7ffc0f6253f8
      - drawPrimitives:vertexStart:vertexCount:instanceCount:baseInstance:  : v56@0:8Q16Q24Q32Q40Q48  imp=0x7ffc0f625404
      - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ffc0f625410
      - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ffc0f62541c
      - memoryBarrierWithResources:count:afterStages:beforeStages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ffc0f625428
      - memoryBarrierWithScope:afterStages:beforeStages:  : v40@0:8Q16Q24Q32  imp=0x7ffc0f625434
      - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ffc0f625440
      - setBlendColorRed:green:blue:alpha:  : v32@0:8f16f20f24f28  imp=0x7ffc0f62544c
      - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ffc0f625458
      - setColorStoreActionOptions:atIndex:  : v32@0:8Q16Q24  imp=0x7ffc0f625464
      - setCullMode:  : v24@0:8Q16  imp=0x7ffc0f625470
      - setDepthBias:slopeScale:clamp:  : v28@0:8f16f20f24  imp=0x7ffc0f62547c
      - setDepthClipMode:  : v24@0:8Q16  imp=0x7ffc0f625488
      - setDepthStencilState:  : v24@0:8@16  imp=0x7ffc0f625494
      - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ffc0f6254a0
      - setDepthStoreActionOptions:  : v24@0:8Q16  imp=0x7ffc0f6254ac
      - setFragmentAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f6254b8
      - setFragmentBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffc0f6254c4
      - setFragmentBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffc0f6254d0
      - setFragmentBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffc0f6254dc
      - setFragmentBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffc0f6254e8
      - setFragmentIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f6254f4
      - setFragmentIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f625500
      - setFragmentSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffc0f62550c
      - setFragmentSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffc0f625518
      - setFragmentSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffc0f625524
      - setFragmentSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f625530
      - setFragmentTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffc0f62553c
      - setFragmentTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f625548
      - setFragmentVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f625554
      - setFragmentVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f625560
      - setFrontFacingWinding:  : v24@0:8Q16  imp=0x7ffc0f62556c
      - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffc0f625578
      - setMeshBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffc0f625584
      - setMeshBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffc0f625590
      - setMeshBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffc0f62559c
      - setMeshSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffc0f6255a8
      - setMeshSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffc0f6255b4
      - setMeshSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffc0f6255c0
      - setMeshTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffc0f6255cc
      - setMeshTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f6255d8
      - setObjectBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffc0f6255e4
      - setObjectBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffc0f6255f0
      - setObjectBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffc0f6255fc
      - setObjectSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffc0f625608
      - setObjectSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffc0f625614
      - setObjectSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffc0f625620
      - setObjectSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f62562c
      - setObjectTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffc0f625638
      - setObjectTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f625644
      - setObjectThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffc0f625650
      - setRenderPipelineState:  : v24@0:8@16  imp=0x7ffc0f62565c
      - setScissorRects:count:  : v32@0:8r^{?=QQQQ}16Q24  imp=0x7ffc0f625668
      - setStencilFrontReferenceValue:backReferenceValue:  : v24@0:8I16I20  imp=0x7ffc0f625674
      - setStencilReferenceValue:  : v20@0:8I16  imp=0x7ffc0f625680
      - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ffc0f62568c
      - setStencilStoreActionOptions:  : v24@0:8Q16  imp=0x7ffc0f625698
      - setTessellationFactorBuffer:offset:instanceStride:  : v40@0:8@16Q24Q32  imp=0x7ffc0f6256a4
      - setTessellationFactorScale:  : v20@0:8f16  imp=0x7ffc0f6256b0
      - setThreadgroupMemoryLength:offset:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffc0f6256bc
      - setTileAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f6256c8
      - setTileBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffc0f6256d4
      - setTileBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffc0f6256e0
      - setTileBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffc0f6256ec
      - setTileBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffc0f6256f8
      - setTileIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f625704
      - setTileIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f625710
      - setTileSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffc0f62571c
      - setTileSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffc0f625728
      - setTileSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffc0f625734
      - setTileTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffc0f625740
      - setTileTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f62574c
      - setTileVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f625758
      - setTileVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f625764
      - setTriangleFillMode:  : v24@0:8Q16  imp=0x7ffc0f625770
      - setVertexAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f62577c
      - setVertexAmplificationCount:viewMappings:  : v32@0:8Q16r^{?=II}24  imp=0x7ffc0f625788
      - setVertexBuffer:offset:attributeStride:atIndex:  : v48@0:8@16Q24Q32Q40  imp=0x7ffc0f625794
      - setVertexBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffc0f6257a0
      - setVertexBufferOffset:attributeStride:atIndex:  : v40@0:8Q16Q24Q32  imp=0x7ffc0f6257ac
      - setVertexBuffers:offsets:attributeStrides:withRange:  : v56@0:8r^@16r^Q24r^Q32{_NSRange=QQ}40  imp=0x7ffc0f6257b8
      - setVertexBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffc0f6257c4
      - setVertexBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffc0f6257d0
      - setVertexBytes:length:attributeStride:atIndex:  : v48@0:8r^v16Q24Q32Q40  imp=0x7ffc0f6257dc
      - setVertexIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f6257e8
      - setVertexIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f6257f4
      - setVertexSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffc0f625800
      - setVertexSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffc0f62580c
      - setVertexSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffc0f625818
      - setVertexSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f625824
      - setVertexTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffc0f625830
      - setVertexTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f62583c
      - setVertexVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f625848
      - setVertexVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f625854
      - setViewport:  : v64@0:8{?=dddddd}16  imp=0x7ffc0f625860
      - setViewports:count:  : v32@0:8r^{?=dddddd}16Q24  imp=0x7ffc0f62586c
      - textureBarrier  : v16@0:8  imp=0x7ffc0f625878
      - tileHeight  : Q16@0:8  imp=0x7ffc0f625884
      - tileWidth  : Q16@0:8  imp=0x7ffc0f625890
      - updateFence:afterStages:  : v32@0:8@16Q24  imp=0x7ffc0f62589c
      - useHeap:  : v24@0:8@16  imp=0x7ffc0f6258a8
      - useHeaps:count:stages:  : v40@0:8r^@16Q24Q32  imp=0x7ffc0f6258b4
      - useResource:usage:  : v32@0:8@16Q24  imp=0x7ffc0f6258c0
      - useResource:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ffc0f6258cc
      - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ffc0f6258d8
      - useResources:count:usage:stages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ffc0f6258e4
      - waitForFence:beforeStages:  : v32@0:8@16Q24  imp=0x7ffc0f6258f0
  property tileWidth : TQ,R
  property tileHeight : TQ,R

## MTLRenderCommandEncoderSPI
  required_instance (36):
      - setObjectBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffc0f625908
      - setMeshSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f625914
      - addSplitHandler:  : v24@0:8@?16  imp=0x7ffc0f625920
      - drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffc0f62592c
      - drawMeshThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v80@0:8@16Q24{?=QQQ}32{?=QQQ}56  imp=0x7ffc0f625938
      - drawMeshThreads:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:  : v88@0:8{?=QQQ}16{?=QQQ}40{?=QQQ}64  imp=0x7ffc0f625944
      - isMemorylessRender  : c16@0:8  imp=0x7ffc0f625950
      - setDepthClipModeSPI:  : v24@0:8Q16  imp=0x7ffc0f62595c
      - setFragmentTexture:atTextureIndex:samplerState:atSamplerIndex:  : v48@0:8@16Q24@32Q40  imp=0x7ffc0f625968
      - setLineWidth:  : v20@0:8f16  imp=0x7ffc0f625974
      - setMeshBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ffc0f625980
      - setMeshBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffc0f62598c
      - setMeshBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffc0f625998
      - setMeshBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffc0f6259a4
      - setMeshSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffc0f6259b0
      - setMeshSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffc0f6259bc
      - setMeshSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffc0f6259c8
      - setMeshTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffc0f6259d4
      - setMeshTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f6259e0
      - setMeshVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f6259ec
      - setMeshVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f6259f8
      - setObjectBufferOffset:atIndex:  : v32@0:8Q16Q24  imp=0x7ffc0f625a04
      - setObjectBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ffc0f625a10
      - setObjectBytes:length:atIndex:  : v40@0:8r^v16Q24Q32  imp=0x7ffc0f625a1c
      - setObjectSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ffc0f625a28
      - setObjectSamplerState:lodMinClamp:lodMaxClamp:atIndex:  : v40@0:8@16f24f28Q32  imp=0x7ffc0f625a34
      - setObjectSamplerStates:lodMinClamps:lodMaxClamps:withRange:  : v56@0:8r^@16r^f24r^f32{_NSRange=QQ}40  imp=0x7ffc0f625a40
      - setObjectSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f625a4c
      - setObjectTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ffc0f625a58
      - setObjectTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f625a64
      - setObjectThreadgroupMemoryLength:atIndex:  : v32@0:8Q16Q24  imp=0x7ffc0f625a70
      - setObjectVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f625a7c
      - setObjectVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f625a88
      - setVertexAmplificationMode:value:  : v32@0:8Q16Q24  imp=0x7ffc0f625a94
      - useResidencySet:  : v24@0:8@16  imp=0x7ffc0f625aa0
      - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ffc0f625aac
  optional_instance (30):
      - setDepthCleared  : v16@0:8  imp=0x7ffc0f625cf8
      - dispatchThreadsPerTile:inRegion:  : v88@0:8{?=QQQ}16{?={?=QQQ}{?=QQQ}}40  imp=0x7ffc0f625d04
      - dispatchThreadsPerTile:inRegion:withRenderTargetArrayIndex:  : v92@0:8{?=QQQ}16{?={?=QQQ}{?=QQQ}}40I88  imp=0x7ffc0f625d10
      - enableNullBufferBinds:  : v20@0:8c16  imp=0x7ffc0f625d1c
      - setAlphaTestReferenceValue:  : v20@0:8f16  imp=0x7ffc0f625d28
      - setClipPlane:p2:p3:p4:atIndex:  : v40@0:8f16f20f24f28Q32  imp=0x7ffc0f625d34
      - setColorResolveTexture:slice:depthPlane:level:atIndex:  : v56@0:8@16Q24Q32Q40Q48  imp=0x7ffc0f625d40
      - setColorResolveTexture:slice:depthPlane:level:yInvert:atIndex:  : v60@0:8@16Q24Q32Q40c48Q52  imp=0x7ffc0f625d4c
      - setCommandDataCorruptModeSPI:  : v24@0:8Q16  imp=0x7ffc0f625d58
      - setDepthResolveTexture:slice:depthPlane:level:  : v48@0:8@16Q24Q32Q40  imp=0x7ffc0f625d64
      - setDepthResolveTexture:slice:depthPlane:level:yInvert:  : v52@0:8@16Q24Q32Q40c48  imp=0x7ffc0f625d70
      - setFragmentSamplerState:lodMinClamp:lodMaxClamp:lodBias:atIndex:  : v44@0:8@16f24f28f32Q36  imp=0x7ffc0f625d7c
      - setMeshAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f625d88
      - setMeshIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f625d94
      - setMeshIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f625da0
      - setObjectAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f625dac
      - setObjectIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ffc0f625db8
      - setObjectIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ffc0f625dc4
      - setPointSize:  : v20@0:8f16  imp=0x7ffc0f625dd0
      - setPrimitiveRestartEnabled:  : v20@0:8c16  imp=0x7ffc0f625ddc
      - setPrimitiveRestartEnabled:index:  : v28@0:8c16Q20  imp=0x7ffc0f625de8
      - setProvokingVertexMode:  : v24@0:8Q16  imp=0x7ffc0f625df4
      - setStencilCleared  : v16@0:8  imp=0x7ffc0f625e00
      - setStencilResolveTexture:slice:depthPlane:level:  : v48@0:8@16Q24Q32Q40  imp=0x7ffc0f625e0c
      - setStencilResolveTexture:slice:depthPlane:level:yInvert:  : v52@0:8@16Q24Q32Q40c48  imp=0x7ffc0f625e18
      - setTransformFeedbackState:  : v24@0:8Q16  imp=0x7ffc0f625e24
      - setTriangleFrontFillMode:backFillMode:  : v32@0:8Q16Q24  imp=0x7ffc0f625e30
      - setVertexSamplerState:lodMinClamp:lodMaxClamp:lodBias:atIndex:  : v44@0:8@16f24f28f32Q36  imp=0x7ffc0f625e3c
      - setViewportTransformEnabled:  : v20@0:8c16  imp=0x7ffc0f625e48
      - useResourceGroup:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ffc0f625e54

## MTLSerializerObjectRefAllocator
  required_instance (2):
      - allocateObjectRef  : I16@0:8  imp=0x7ffc0f625ac0
      - releaseObjectRef:  : v20@0:8I16  imp=0x7ffc0f625acc

## NSObject
  required_instance (19):
      - release  : Vv16@0:8  imp=0x7ffc0f625ae0
      - isProxy  : c16@0:8  imp=0x7ffc0f625aec
      - autorelease  : @16@0:8  imp=0x7ffc0f625af8
      - class  : #16@0:8  imp=0x7ffc0f625b04
      - conformsToProtocol:  : c24@0:8@16  imp=0x7ffc0f625b10
      - description  : @16@0:8  imp=0x7ffc0f625b1c
      - hash  : Q16@0:8  imp=0x7ffc0f625b28
      - isEqual:  : c24@0:8@16  imp=0x7ffc0f625b34
      - isKindOfClass:  : c24@0:8#16  imp=0x7ffc0f625b40
      - isMemberOfClass:  : c24@0:8#16  imp=0x7ffc0f625b4c
      - performSelector:  : @24@0:8:16  imp=0x7ffc0f625b58
      - performSelector:withObject:  : @32@0:8:16@24  imp=0x7ffc0f625b64
      - performSelector:withObject:withObject:  : @40@0:8:16@24@32  imp=0x7ffc0f625b70
      - respondsToSelector:  : c24@0:8:16  imp=0x7ffc0f625b7c
      - retain  : @16@0:8  imp=0x7ffc0f625b88
      - retainCount  : Q16@0:8  imp=0x7ffc0f625b94
      - self  : @16@0:8  imp=0x7ffc0f625ba0
      - superclass  : #16@0:8  imp=0x7ffc0f625bac
      - zone  : ^{_NSZone=}16@0:8  imp=0x7ffc0f625bb8
  optional_instance (1):
      - debugDescription  : @16@0:8  imp=0x7ffc0f625e68
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
