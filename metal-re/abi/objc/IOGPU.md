# ObjC ABI: /System/Library/PrivateFrameworks/IOGPU.framework/Versions/A/IOGPU

- image base: 0x7ff903595000
- rebase pointers: <sharedRegionStart base=0x7ff800000000>
- classes: 40 (undecodable class pointers: 0)
- methods: 1458 (undecodable entries: 0)
- protocols: 19 (undecodable: 0)
- ivars: 212 (undecodable: 0)
- properties: 631
- categories: 2

## IOGPUMTLEvent : NSObject

- address: 0x7ff94306bd38  ro: 0x7ff94039d830
- instance size: 41  ivar start: 8  flags: 0x0
  ivar _deviceRef : ^{__IOGPUDevice={__CFRuntimeBase=QAQ}II^I^^IiIIII{os_unfair_lock_s=I}QQQQ^{IOGPUDeviceCommPage}^{IOGPUClientSharedGlobalRO}@?{os_unfair_lock_s=I}{shmemlog_list=^{_s_shmemlog_}}QQQ{IOGPUDeviceConfigData=IIQQIIQQQII}} @ 8 (size 8)
  ivar _eventName : I @ 16 (size 4)
  ivar _globalTraceObjectID : Q @ 24 (size 8)
  ivar _eventOptions : Q @ 32 (size 8)
  ivar _enableBarrier : c @ 40 (size 1)
  property enableBarrier : Tc,N,V_enableBarrier
  property supportsRollback : Tc,R,N
  instance methods (11):
    - dealloc  : v16@0:8  imp=0x7ff9035aeaf1
    - enableBarrier  : c16@0:8  imp=0x7ff9035aebe8
    - setEnableBarrier:  : v20@0:8c16  imp=0x7ff9035aebf2
    - supportsRollback  : c16@0:8  imp=0x7ff9035aebdc
    - _encodeIOGPUKernelConditionalEventAbortCommandArgs:  : I24@0:8^{IOGPUKernelCommandSignalOrWaitEventArgs=IIQ}16  imp=0x7ff9035aebc0
    - _encodeIOGPUKernelSignalEventAgentCommandArgs:value:agentMask:  : I40@0:8^{IOGPUKernelCommandSignalEventAgentArgs=IIQQ}16Q24Q32  imp=0x7ff9035aeb9e
    - _encodeIOGPUKernelSignalEventCommandArgs:value:  : I32@0:8^{IOGPUKernelCommandSignalOrWaitEventArgs=IIQ}16Q24  imp=0x7ff9035aeb67
    - _encodeIOGPUKernelSignalEventScheduledCommandArgs:  : I24@0:8^{IOGPUKernelCommandSignalOrWaitEventArgs=IIQ}16  imp=0x7ff9035aebce
    - _encodeIOGPUKernelWaitEventCommandArgs:value:timeout:  : I36@0:8^{IOGPUKernelCommandSignalOrWaitEventArgs=IIQ}16Q24I32  imp=0x7ff9035aeb7b
    - initWithDeviceRef:  : @24@0:8^{__IOGPUDevice={__CFRuntimeBase=QAQ}II^I^^IiIIII{os_unfair_lock_s=I}QQQQ^{IOGPUDeviceCommPage}^{IOGPUClientSharedGlobalRO}@?{os_unfair_lock_s=I}{shmemlog_list=^{_s_shmemlog_}}QQQ{IOGPUDeviceConfigData=IIQQIIQQQII}}16  imp=0x7ff9035aea21
    - initWithDeviceRef:options:  : @32@0:8^{__IOGPUDevice={__CFRuntimeBase=QAQ}II^I^^IiIIII{os_unfair_lock_s=I}QQQQ^{IOGPUDeviceCommPage}^{IOGPUClientSharedGlobalRO}@?{os_unfair_lock_s=I}{shmemlog_list=^{_s_shmemlog_}}QQQ{IOGPUDeviceConfigData=IIQQIIQQQII}}16Q24  imp=0x7ff9035aea35

## IOGPUMTLFence : NSObject

- address: 0x7ff94306bd88  ro: 0x7ff94039d908
- instance size: 20  ivar start: 8  flags: 0x0
  ivar _deviceRef : ^{__IOGPUDevice={__CFRuntimeBase=QAQ}II^I^^IiIIII{os_unfair_lock_s=I}QQQQ^{IOGPUDeviceCommPage}^{IOGPUClientSharedGlobalRO}@?{os_unfair_lock_s=I}{shmemlog_list=^{_s_shmemlog_}}QQQ{IOGPUDeviceConfigData=IIQQIIQQQII}} @ 8 (size 8)
  ivar _fenceName : I @ 16 (size 4)
  instance methods (2):
    - dealloc  : v16@0:8  imp=0x7ff9035b04df
    - initWithDevice:  : @24@0:8^{__IOGPUDevice={__CFRuntimeBase=QAQ}II^I^^IiIIII{os_unfair_lock_s=I}QQQQ^{IOGPUDeviceCommPage}^{IOGPUClientSharedGlobalRO}@?{os_unfair_lock_s=I}{shmemlog_list=^{_s_shmemlog_}}QQQ{IOGPUDeviceConfigData=IIQQIIQQQII}}16  imp=0x7ff9035b043e

## IOGPUMTLLateEvalEvent : NSObject

- address: 0x7ff94327a500  ro: 0x7ff940397f28
- instance size: 32  ivar start: 8  flags: 0x0
  ivar _deviceRef : ^{__IOGPUDevice={__CFRuntimeBase=QAQ}II^I^^IiIIII{os_unfair_lock_s=I}QQQQ^{IOGPUDeviceCommPage}^{IOGPUClientSharedGlobalRO}@?{os_unfair_lock_s=I}{shmemlog_list=^{_s_shmemlog_}}QQQ{IOGPUDeviceConfigData=IIQQIIQQQII}} @ 8 (size 8)
  ivar _eventName : I @ 16 (size 4)
  ivar _globalTraceObjectID : Q @ 24 (size 8)
  property signaledValue : TQ
  instance methods (4):
    - dealloc  : v16@0:8  imp=0x7ff90359e973
    - initWithDevice:  : @24@0:8^{__IOGPUDevice={__CFRuntimeBase=QAQ}II^I^^IiIIII{os_unfair_lock_s=I}QQQQ^{IOGPUDeviceCommPage}^{IOGPUClientSharedGlobalRO}@?{os_unfair_lock_s=I}{shmemlog_list=^{_s_shmemlog_}}QQQ{IOGPUDeviceConfigData=IIQQIIQQQII}}16  imp=0x7ff90359e8a8
    - setSignaledValue:  : v24@0:8Q16  imp=0x7ff90359e9e9
    - signaledValue  : Q16@0:8  imp=0x7ff90359ea53

## IOGPUMemoryInfo : NSObject

- address: 0x7ff94306ba68  ro: 0x7ff94039c690
- instance size: 28  ivar start: 8  flags: 0x0
  ivar memlist_key : ^v @ 8 (size 8)
  ivar fResourceListHead : @"IOGPUMetalResource" @ 16 (size 8)
  ivar _memoryInfoLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 24 (size 4)
  instance methods (10):
    - dealloc  : v16@0:8  imp=0x7ff9035a7404
    - init  : @16@0:8  imp=0x7ff9035a72bb
    - lock  : v16@0:8  imp=0x7ff9035a7459
    - unlock  : v16@0:8  imp=0x7ff9035a7467
    - shutdown  : v16@0:8  imp=0x7ff9035a7289
    - addDataSource:  : ^v24@0:8@?16  imp=0x7ff9035a743f
    - addResourceToList:  : v24@0:8@16  imp=0x7ff9035a732e
    - annotationList  : ^{__CFArray=}16@0:8  imp=0x7ff9035a71d5
    - removeDataSource:  : v24@0:8^v16  imp=0x7ff9035a744c
    - removeResourceFromList:  : v24@0:8@16  imp=0x7ff9035a739d
  class methods (1):
    - initialize  : @16@0:8  imp=0x7ff9035a7163

## IOGPUMetalAccelerationStructure : IOGPUMetalResource

- address: 0x7ff94306bdd8  ro: 0x7ff94039dfb8
- instance size: 336  ivar start: 304  flags: 0x0
  ivar _buffer : @"IOGPUMetalBuffer<MTLBuffer>" @ 304 (size 8)
  ivar _bufferOffset : Q @ 312 (size 8)
  ivar _descriptor : @"MTLAccelerationStructureDescriptor" @ 320 (size 8)
  ivar _resourceIndex : Q @ 328 (size 8)
  property uniqueIdentifier : TQ,R,N
  property accelerationStructureUniqueIdentifier : TQ,R,N
  property buffer : T@"IOGPUMetalBuffer<MTLBuffer>",R,N
  property bufferOffset : TQ,R,N
  property descriptor : T@"MTLAccelerationStructureDescriptor",&,N,V_descriptor
  property resourceIndex : TQ,R,N,V_resourceIndex
  property gpuHandle : TQ,R,N
  property gpuResourceID : T{MTLResourceID=Q},R
  property size : TQ,R,N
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
    - dealloc  : v16@0:8  imp=0x7ff9035b6360
    - uniqueIdentifier  : Q16@0:8  imp=0x7ff9035b60c5
    - accelerationStructureUniqueIdentifier  : Q16@0:8  imp=0x7ff9035b60e2
    - allocatedSize  : Q16@0:8  imp=0x7ff9035b6178
    - buffer  : @16@0:8  imp=0x7ff9035b60ff
    - bufferOffset  : Q16@0:8  imp=0x7ff9035b6110
    - descriptor  : @16@0:8  imp=0x7ff9035b6401
    - gpuHandle  : Q16@0:8  imp=0x7ff9035b63dd
    - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff9035b63ef
    - heap  : @16@0:8  imp=0x7ff9035b613e
    - heapOffset  : Q16@0:8  imp=0x7ff9035b615b
    - isAliasable  : c16@0:8  imp=0x7ff9035b61b2
    - makeAliasable  : v16@0:8  imp=0x7ff9035b6195
    - resourceIndex  : Q16@0:8  imp=0x7ff9035b6423
    - setDescriptor:  : v24@0:8@16  imp=0x7ff9035b6412
    - size  : Q16@0:8  imp=0x7ff9035b6121
    - copyPropertiesFromBuffer:  : v24@0:8@16  imp=0x7ff9035b61cf
    - initWithBuffer:offset:  : @32@0:8@16Q24  imp=0x7ff9035b6256
    - initWithBuffer:offset:resourceIndex:  : @40@0:8@16Q24Q32  imp=0x7ff9035b62d2

## IOGPUMetalBlitCommandEncoder : IOGPUMetalCommandEncoder

- address: 0x7ff94306b4a0  ro: 0x7ff9403971c8
- instance size: 120  ivar start: 120  flags: 0x0
  instance methods (20):
    - synchronizeTexture:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ff903596197
    - copyFromTexture:sourceSlice:sourceLevel:toTexture:destinationSlice:destinationLevel:sliceCount:levelCount:  : v80@0:8@16Q24Q32@40Q48Q56Q64Q72  imp=0x7ff903596335
    - copyFromTexture:toTexture:  : v32@0:8@16@24  imp=0x7ff90359652e
    - copyIndirectCommandBuffer:sourceRange:destination:destinationIndex:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ff90359620b
    - fillBuffer:range:pattern4:  : v44@0:8@16{_NSRange=QQ}24I40  imp=0x7ff903596217
    - fillTexture:level:slice:region:bytes:length:  : v104@0:8@16Q24Q32{?={?=QQQ}{?=QQQ}}40r^v88Q96  imp=0x7ff90359622c
    - fillTexture:level:slice:region:color:  : v120@0:8@16Q24Q32{?={?=QQQ}{?=QQQ}}40{?=dddd}88  imp=0x7ff903596241
    - fillTexture:level:slice:region:color:pixelFormat:  : v128@0:8@16Q24Q32{?={?=QQQ}{?=QQQ}}40{?=dddd}88Q120  imp=0x7ff903596298
    - optimizeContentsForCPUAccess:  : v24@0:8@16  imp=0x7ff9035961f9
    - optimizeContentsForCPUAccess:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ff9035961ff
    - optimizeContentsForGPUAccess:  : v24@0:8@16  imp=0x7ff9035961ed
    - optimizeContentsForGPUAccess:slice:level:  : v40@0:8@16Q24Q32  imp=0x7ff9035961f3
    - optimizeIndirectCommandBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff903596211
    - resetCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff903596205
    - resolveCounters:inRange:destinationBuffer:destinationOffset:  : v56@0:8@16{_NSRange=QQ}24@40Q48  imp=0x7ff9035967fa
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ff9035967e5
    - synchronizeResource:  : v24@0:8@16  imp=0x7ff903596176
    - updateFence:  : v24@0:8@16  imp=0x7ff9035961b8
    - waitForFence:  : v24@0:8@16  imp=0x7ff9035961cd
    - getType  : Q16@0:8  imp=0x7ff9035961e2

## IOGPUMetalBuffer : IOGPUMetalResource

- address: 0x7ff94306b4c8  ro: 0x7ff9403973e8
- instance size: 368  ivar start: 304  flags: 0x0
  ivar _pointer : ^v @ 304 (size 8)
  ivar _deallocator : @? @ 312 (size 8)
  ivar _primaryBuffer : @"IOGPUMetalBuffer" @ 320 (size 8)
  ivar _primaryHeapIndex : s @ 328 (size 2)
  ivar _primaryBufferIndex : s @ 330 (size 2)
  ivar _primaryBufferOffset : Q @ 336 (size 8)
  ivar _length : Q @ 344 (size 8)
  ivar _iosurface : ^{__IOSurface=} @ 352 (size 8)
  ivar _aneIOSurface : ^{__IOSurface=} @ 360 (size 8)
  property length : TQ,R
  property contents : T^v,R,N
  property iosurface : T^{__IOSurface=},R,V_iosurface
  property allocatedSize : TQ,R
  property remoteStorageBuffer : T@"<MTLBuffer>",R
  property _aneIOSurface : T^{__IOSurface=},R
  instance methods (32):
    - dealloc  : v16@0:8  imp=0x7ff90359757e
    - description  : @16@0:8  imp=0x7ff903596a54
    - length  : Q16@0:8  imp=0x7ff903597a87
    - didModifyRange:  : v32@0:8{_NSRange=QQ}16  imp=0x7ff90359770d
    - _aneIOSurface  : ^{__IOSurface=}16@0:8  imp=0x7ff903597a98
    - addDebugMarker:range:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff903597701
    - allocatedSize  : Q16@0:8  imp=0x7ff903596a68
    - contents  : ^v16@0:8  imp=0x7ff9035976ef
    - detachBacking  : c16@0:8  imp=0x7ff903597b95
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff90359680f
    - iosurface  : ^{__IOSurface=}16@0:8  imp=0x7ff903597d95
    - newLinearTextureWithDescriptor:offset:bytesPerRow:bytesPerImage:  : @48@0:8@16Q24Q32Q40  imp=0x7ff903596ab1
    - newRemoteBufferViewForDevice:  : @24@0:8@16  imp=0x7ff903597a7f
    - remoteStorageBuffer  : @16@0:8  imp=0x7ff903597a67
    - removeAllDebugMarkers  : v16@0:8  imp=0x7ff903597707
    - replaceBackingWithBytesNoCopy:length:deallocator:  : c40@0:8^v16Q24@?32  imp=0x7ff903597bb9
    - replaceBackingWithRanges:readOnly:  : c28@0:8@16c24  imp=0x7ff903597c9d
    - setOwnerWithIdentity:  : i20@0:8I16  imp=0x7ff903597b45
    - copyAnnotations  : ^{__CFArray=}16@0:8  imp=0x7ff903597713
    - initStandinWithDevice:bytesNoCopy:length:deallocator:  : @48@0:8@16^v24Q32@?40  imp=0x7ff9035979b7
    - initWithDevice:iosurface:args:argsSize:  : @44@0:8@16^{__IOSurface=}24^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}32I40  imp=0x7ff9035972c6
    - initWithDevice:pointer:length:options:sysMemSize:vidMemSize:args:argsSize:deallocator:  : @84@0:8@16^v24Q32Q40Q48Q56^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}64I72@?76  imp=0x7ff903596ade
    - initWithDevice:remoteStorageBuffer:args:argsSize:  : @44@0:8@16@24^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}32I40  imp=0x7ff903597445
    - initWithHeap:resource:offset:length:  : @48@0:8@16@24Q32Q40  imp=0x7ff903596eb3
    - initWithDevice:addressRanges:addressRangeCount:length:options:gpuAddress:args:argsSize:  : @76@0:8@16^{IOGPUAddressRange=QQ}24Q32Q40Q48Q56^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}64I72  imp=0x7ff903597453
    - initWithDevice:iosurface:gpuAddress:args:argsSize:  : @52@0:8@16^{__IOSurface=}24Q32^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}40I48  imp=0x7ff9035972ee
    - initWithDevice:pointer:length:alignment:options:sysMemSize:gpuAddress:args:argsSize:deallocator:  : @88@0:8@16^v24Q32I40Q44Q52Q60^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}68I76@?80  imp=0x7ff903596b83
    - initWithDevice:pointer:length:alignment:options:sysMemSize:gpuAddress:gpuTag:args:argsSize:deallocator:  : @96@0:8@16^v24Q32I40Q44Q52Q60Q68^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}76I84@?88  imp=0x7ff903596bd9
    - initWithDevice:pointer:length:options:sysMemSize:gpuAddress:args:argsSize:deallocator:  : @84@0:8@16^v24Q32Q40Q48Q56^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}64I72@?76  imp=0x7ff903596b31
    - initWithHeap:resource:offset:length:gpuTag:  : @56@0:8@16@24Q32Q40Q48  imp=0x7ff903596ed6
    - initWithPrimaryBuffer:heapIndex:bufferIndex:bufferOffset:length:args:argsSize:  : @60@0:8@16s24s28Q32Q40^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}48I56  imp=0x7ff90359708a
    - initWithPrimaryBuffer:heapIndex:bufferIndex:bufferOffset:length:args:argsSize:gpuTag:  : @68@0:8@16s24s28Q32Q40^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}48I56Q60  imp=0x7ff9035970bd

## IOGPUMetalCommandBuffer : _MTLCommandBuffer

- address: 0x7ff94306b518  ro: 0x7ff9403975f8
- instance size: 744  ivar start: 672  flags: 0x0
  ivar _device : @"IOGPUMetalDevice<MTLDevice>" @ 672 (size 8)
  ivar _storage : ^{IOGPUMetalCommandBufferStorage=@^{IOGPUMetalCommandBufferStoragePool}{?=^{IOGPUMetalCommandBufferStorage}^^{IOGPUMetalCommandBufferStorage}}@***{IOGPUMetalCommandBufferSidebandBuffer=@***}@**^{IOGPUSegmentListHeader}^{IOGPUSegmentResourceListHeader}^{IOGPUSegmentResourceDescriptorGroup}{IOGPUResourceList=[114I]^I^Q^(?)IIIIIIII^{IOGPUSegmentResourceDescriptorGroup}QQIIIIIII^?^v}@@QQ^@^{IOGPUMetalCommandBufferResourceInfo}@^@IQ^{IOGPUSegmentListShmemHeader}^{IOGPUSegmentKernelCommmandListHeader}IIiiI^{IOGPUSegmentResourceListHeader}^{IOGPUSegmentResourceDescriptorGroup}I@**^{sIOGPUKernelCommandSetResourceGroupsArgs}[2@]@} @ 680 (size 8)
  ivar _submitToHardwareTimeStampPointer : ^Q @ 688 (size 8)
  ivar _protectionOptions : Q @ 696 (size 8)
  ivar _scheduledCallbackBlockPtr : ^v @ 704 (size 8)
  ivar _completedCallbackBlockPtr : ^v @ 712 (size 8)
  ivar _commitAndResetSem : @"NSObject<OS_dispatch_semaphore>" @ 720 (size 8)
  ivar _purgedResources : @"NSMutableSet" @ 728 (size 8)
  ivar _gpuFaultAddress : Q @ 736 (size 8)
  property commandBufferResourceInfo : T^{IOGPUMetalCommandBufferResourceInfo=Q^I^I^I@{IOGPUResourceInfo=^{__IOSurface}b56b8I}},R
  property ioGPUResourceList : T^{IOGPUResourceList=[114I]^I^Q^(?)IIIIIIII^{IOGPUSegmentResourceDescriptorGroup}QQIIIIIII^?^v},R
  property device : T@"<MTLDevice>",R,V_device
  property commandBufferStorage : T^{IOGPUMetalCommandBufferStorage=@^{IOGPUMetalCommandBufferStoragePool}{?=^{IOGPUMetalCommandBufferStorage}^^{IOGPUMetalCommandBufferStorage}}@***{IOGPUMetalCommandBufferSidebandBuffer=@***}@**^{IOGPUSegmentListHeader}^{IOGPUSegmentResourceListHeader}^{IOGPUSegmentResourceDescriptorGroup}{IOGPUResourceList=[114I]^I^Q^(?)IIIIIIII^{IOGPUSegmentResourceDescriptorGroup}QQIIIIIII^?^v}@@QQ^@^{IOGPUMetalCommandBufferResourceInfo}@^@IQ^{IOGPUSegmentListShmemHeader}^{IOGPUSegmentKernelCommmandListHeader}IIiiI^{IOGPUSegmentResourceListHeader}^{IOGPUSegmentResourceDescriptorGroup}I@**^{sIOGPUKernelCommandSetResourceGroupsArgs}[2@]@},R,V_storage
  property gpuFaultAddress : TQ,R,V_gpuFaultAddress
  instance methods (60):
    - dealloc  : v16@0:8  imp=0x7ff903597fe8
    - pushDebugGroup:  : v24@0:8@16  imp=0x7ff903598710
    - useInternalResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff903599988
    - doCorruptCBSPI:  : v20@0:8i16  imp=0x7ff9035992a6
    - addPurgedHeap:  : v24@0:8@16  imp=0x7ff903599066
    - addPurgedResource:  : v24@0:8@16  imp=0x7ff903599019
    - commit  : v16@0:8  imp=0x7ff90359837c
    - device  : @16@0:8  imp=0x7ff903599a4a
    - encodeConditionalAbortEvent:  : v24@0:8@16  imp=0x7ff903598dfa
    - encodeSignalEvent:value:  : v32@0:8@16Q24  imp=0x7ff903598a48
    - encodeSignalEvent:value:agentMask:  : v40@0:8@16Q24Q32  imp=0x7ff903598b2c
    - encodeSignalEventScheduled:value:  : v32@0:8@16Q24  imp=0x7ff903598c15
    - encodeWaitForEvent:value:  : v32@0:8@16Q24  imp=0x7ff903598cf9
    - encodeWaitForEvent:value:timeout:  : v36@0:8@16Q24I32  imp=0x7ff903598d11
    - popDebugGroup  : v16@0:8  imp=0x7ff9035987c2
    - protectionOptions  : Q16@0:8  imp=0x7ff903598f5d
    - setLabel:  : v24@0:8@16  imp=0x7ff903597f28
    - setProtectionOptions:  : v24@0:8Q16  imp=0x7ff903598f6e
    - setResponsibleTaskIDs:count:  : v28@0:8r^I16I24  imp=0x7ff903599717
    - useInternalResidencySet:  : v24@0:8@16  imp=0x7ff903599909
    - useResidencySet:  : v24@0:8@16  imp=0x7ff9035997df
    - useResidencySets:count:  : v32@0:8r^@16Q24  imp=0x7ff90359985b
    - validate  : v16@0:8  imp=0x7ff90359833c
    - _debugBytes:length:output_type:  : v36@0:8r*16Q24I32  imp=0x7ff9035988fa
    - growSegmentList  : v16@0:8  imp=0x7ff9035982fa
    - _encodePurgedResources  : v16@0:8  imp=0x7ff9035990e4
    - _reserveKernelCommandBufferSpace:  : ^v24@0:8Q16  imp=0x7ff903598859
    - akPrivateResourceList  : @16@0:8  imp=0x7ff9035985b2
    - akResourceList  : @16@0:8  imp=0x7ff90359859a
    - allocCommandBufferResourceAtIndex:  : v20@0:8I16  imp=0x7ff903598149
    - beginSegment:  : v24@0:8^v16  imp=0x7ff90359830f
    - commandBufferResourceInfo  : ^{IOGPUMetalCommandBufferResourceInfo=Q^I^I^I@{IOGPUResourceInfo=^{__IOSurface}b56b8I}}16@0:8  imp=0x7ff9035982bf
    - commandBufferStorage  : ^{IOGPUMetalCommandBufferStorage=@^{IOGPUMetalCommandBufferStoragePool}{?=^{IOGPUMetalCommandBufferStorage}^^{IOGPUMetalCommandBufferStorage}}@***{IOGPUMetalCommandBufferSidebandBuffer=@***}@**^{IOGPUSegmentListHeader}^{IOGPUSegmentResourceListHeader}^{IOGPUSegmentResourceDescriptorGroup}{IOGPUResourceList=[114I]^I^Q^(?)IIIIIIII^{IOGPUSegmentResourceDescriptorGroup}QQIIIIIII^?^v}@@QQ^@^{IOGPUMetalCommandBufferResourceInfo}@^@IQ^{IOGPUSegmentListShmemHeader}^{IOGPUSegmentKernelCommmandListHeader}IIiiI^{IOGPUSegmentResourceListHeader}^{IOGPUSegmentResourceDescriptorGroup}I@**^{sIOGPUKernelCommandSetResourceGroupsArgs}[2@]@}16@0:8  imp=0x7ff903599a39
    - commitAndReset  : v16@0:8  imp=0x7ff903598476
    - commitEncoder  : v16@0:8  imp=0x7ff903598981
    - didCompleteWithStartTime:endTime:error:  : v40@0:8Q16Q24@32  imp=0x7ff903598160
    - encodeSubmitSleepMS:  : v20@0:8I16  imp=0x7ff9035989cc
    - endCurrentSegment  : v16@0:8  imp=0x7ff903598327
    - getCurrentKernelCommandBufferPointer:end:  : v32@0:8^^v16^^v24  imp=0x7ff9035980f3
    - getCurrentKernelCommandBufferStart:current:end:  : v40@0:8^^v16^^v24^^v32  imp=0x7ff9035980be
    - getSegmentListHeader  : ^{IOGPUSegmentListHeader=QII[0{IOGPUSegmentResourceListHeader=QIIIIII[0{IOGPUSegmentResourceDescriptorGroup=[6I][6I][6S]SS}]}]}16@0:8  imp=0x7ff90359828c
    - getSegmentListLockedPeerIndex:  : c24@0:8^I16  imp=0x7ff903598ece
    - getSegmentListPointerStart:current:end:  : v40@0:8^^v16^^v24^^v32  imp=0x7ff9035982a1
    - growKernelCommandBuffer:  : v24@0:8Q16  imp=0x7ff903598131
    - initWithQueue:retainedReferences:  : @28@0:8@16c24  imp=0x7ff903597f13
    - initWithQueue:retainedReferences:synchronousDebugMode:  : @32@0:8@16c24c28  imp=0x7ff903597da6
    - kernelCommandCollectTimeStamp  : v16@0:8  imp=0x7ff9035985ca
    - kprintfBytes:length:  : v32@0:8r*16Q24  imp=0x7ff903598987
    - setCurrentCommandEncoder:  : v24@0:8@16  imp=0x7ff903598648
    - setCurrentKernelCommandBufferPointer:  : v24@0:8^v16  imp=0x7ff90359811c
    - setCurrentSegmentListPointer:  : v24@0:8^v16  imp=0x7ff9035982d7
    - setSegmentListLockedPeerIndex:  : v20@0:8I16  imp=0x7ff903598ee6
    - getDebugBufferPointerStart:end:  : v32@0:8^^v16^^v24  imp=0x7ff9035993cd
    - gpuFaultAddress  : Q16@0:8  imp=0x7ff903599a5b
    - allocDebugBuffer  : v16@0:8  imp=0x7ff9035993a1
    - allocateSidebandBuffer:  : v20@0:8I16  imp=0x7ff9035993e8
    - fillCommandBufferArgs:commandQueue:  : v32@0:8^{IOGPUCommandQueueCommandBufferArgs=III(?=@?Q)(?=@?Q)I}16@24  imp=0x7ff903599416
    - growDebugBuffer:  : v20@0:8I16  imp=0x7ff9035993b6
    - growSidebandBuffer:  : v20@0:8I16  imp=0x7ff9035993ff
    - ioGPUResourceList  : ^{IOGPUResourceList=[114I]^I^Q^(?)IIIIIIII^{IOGPUSegmentResourceDescriptorGroup}QQIIIIIII^?^v}16@0:8  imp=0x7ff903598276

## IOGPUMetalCommandEncoder : _MTLCommandEncoder

- address: 0x7ff94306b568  ro: 0x7ff940397688
- instance size: 120  ivar start: 120  flags: 0x0
  instance methods (6):
    - pushDebugGroup:  : v24@0:8@16  imp=0x7ff90359b5c6
    - endEncoding  : v16@0:8  imp=0x7ff90359b435
    - globalTraceObjectID  : Q16@0:8  imp=0x7ff90359b715
    - popDebugGroup  : v16@0:8  imp=0x7ff90359b67b
    - setLabel:  : v24@0:8@16  imp=0x7ff90359b501
    - initWithCommandBuffer:  : @24@0:8@16  imp=0x7ff90359b36b

## IOGPUMetalCommandQueue : _MTLCommandQueue

- address: 0x7ff94306b5b8  ro: 0x7ff940397818
- instance size: 740  ivar start: 680  flags: 0x0
  ivar _commandQueue : ^{__IOGPUCommandQueue=} @ 680 (size 8)
  ivar _device : @"IOGPUMetalDevice<MTLDevice>" @ 688 (size 8)
  ivar _disableAsyncCompletionDispatch : c @ 696 (size 1)
  ivar _priority : Q @ 704 (size 8)
  ivar _backgroundPriority : Q @ 712 (size 8)
  ivar _resourceGroups : [2@"NSCountedSet"] @ 720 (size 16)
  ivar _resourceGroupsLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 736 (size 4)
  property device : T@"<MTLDevice>",R,V_device
  instance methods (23):
    - dealloc  : v16@0:8  imp=0x7ff90359bbf1
    - addInternalResidencySets:count:  : v32@0:8^@16Q24  imp=0x7ff90359c47a
    - setGPUPriority:  : c24@0:8Q16  imp=0x7ff90359bd3c
    - addInternalResidencySet:  : v24@0:8@16  imp=0x7ff90359c456
    - addResidencySet:  : v24@0:8@16  imp=0x7ff90359c2b6
    - addResidencySets:count:  : v32@0:8^@16Q24  imp=0x7ff90359c444
    - device  : @16@0:8  imp=0x7ff90359c5f6
    - dispatchAvailableCompletionNotifications  : v16@0:8  imp=0x7ff90359c27f
    - getBackgroundGPUPriority  : Q16@0:8  imp=0x7ff90359bdea
    - getGPUPriority  : Q16@0:8  imp=0x7ff90359bd2b
    - removeInternalResidencySet:  : v24@0:8@16  imp=0x7ff90359c5ba
    - removeInternalResidencySets:count:  : v32@0:8^@16Q24  imp=0x7ff90359c5de
    - removeResidencySet:  : v24@0:8@16  imp=0x7ff90359c492
    - removeResidencySets:count:  : v32@0:8^@16Q24  imp=0x7ff90359c5a8
    - setBackgroundGPUPriority:  : c24@0:8Q16  imp=0x7ff90359bdfb
    - setBackgroundGPUPriority:offset:  : c28@0:8Q16S24  imp=0x7ff90359be4f
    - setCompletionQueue:  : v24@0:8@16  imp=0x7ff90359bc65
    - setGPUPriority:offset:  : c28@0:8Q16S24  imp=0x7ff90359bdb1
    - setLabel:  : v24@0:8@16  imp=0x7ff90359bb31
    - initWithDevice:descriptor:  : @32@0:8@16@24  imp=0x7ff90359b760
    - _setGPUPriority:backgroundPriority:  : c32@0:8Q16Q24  imp=0x7ff90359bcc1
    - submitCommandBuffers:count:  : v32@0:8^@16Q24  imp=0x7ff90359bea3
    - _submitCommandBuffers:count:  : v32@0:8^@16Q24  imp=0x7ff90359bf08

## IOGPUMetalComputeCommandEncoder : IOGPUMetalCommandEncoder

- address: 0x7ff94306b630  ro: 0x7ff9403978a8
- instance size: 120  ivar start: 120  flags: 0x0
  instance methods (21):
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ff90359c8a1
    - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff90359c975
    - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff90359c96f
    - memoryBarrierWithResources:count:  : v32@0:8r^@16Q24  imp=0x7ff90359c8fd
    - memoryBarrierWithScope:  : v24@0:8Q16  imp=0x7ff90359c8a7
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ff90359c97b
    - setAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff90359c990
    - setIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff90359ca85
    - setIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff90359cb19
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff90359ca61
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff90359ca73
    - updateFence:  : v24@0:8@16  imp=0x7ff90359c835
    - useHeap:  : v24@0:8@16  imp=0x7ff90359c89b
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ff90359c88f
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ff90359c895
    - waitForFence:  : v24@0:8@16  imp=0x7ff90359c84a
    - getType  : Q16@0:8  imp=0x7ff90359c82a
    - getBufferContentsAtIndex:  : ^v24@0:8Q16  imp=0x7ff90359c877
    - getComputePipelineState  : @16@0:8  imp=0x7ff90359c85f
    - setFunctionTable:atIndex:  : v32@0:8@16Q24  imp=0x7ff90359ca37
    - setFunctionTables:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff90359ca4c

## IOGPUMetalDebugCommandEncoder : _MTLDebugCommandEncoder

- address: 0x7ff94306b658  ro: 0x7ff940397e18
- instance size: 152  ivar start: 120  flags: 0x0
  ivar _kernelCommandBufferCurrent : ^v @ 120 (size 8)
  ivar _kernelCommandBufferEnd : ^v @ 128 (size 8)
  ivar _resourceList : ^{IOGPUResourceList=[114I]^I^Q^(?)IIIIIIII^{IOGPUSegmentResourceDescriptorGroup}QQIIIIIII^?^v} @ 136 (size 8)
  ivar _api_resourceList : @"MTLResourceList" @ 144 (size 8)
  instance methods (10):
    - dealloc  : v16@0:8  imp=0x7ff90359e56b
    - endEncoding  : v16@0:8  imp=0x7ff90359e6c4
    - IOLogBytes:length:  : v32@0:8r*16Q24  imp=0x7ff90359e87b
    - addAPIResource:  : v24@0:8@16  imp=0x7ff90359e832
    - addDebugResourceListInfo:flag:  : I28@0:8^{IOGPUResourceInfo=^{__IOSurface}b56b8I}16I24  imp=0x7ff90359e762
    - debugBytes:length:output_type:  : v36@0:8r*16Q24I32  imp=0x7ff90359e7de
    - initWithCommandBuffer:  : @24@0:8@16  imp=0x7ff90359e474
    - kprintfBytes:length:  : v32@0:8r*16Q24  imp=0x7ff90359e851
    - reserveKernelCommandBufferSpace:  : ^v24@0:8Q16  imp=0x7ff90359e5c8
    - restartDebugPass  : v16@0:8  imp=0x7ff90359e661

## IOGPUMetalDevice : _MTLDevice

- address: 0x7ff94306b6a8  ro: 0x7ff94039aed8
- instance size: 1000  ivar start: 656  flags: 0x304
  ivar _deviceRef : ^{__IOGPUDevice=} @ 656 (size 8)
  ivar _acceleratorPort : I @ 664 (size 4)
  ivar _acceleratorService : @"MTLIOAccelService" @ 672 (size 8)
  ivar _storageCreateParams : {?="segmentListShmemPool"@"IOGPUMetalDeviceShmemPool""kernelCommandShmemPool"@"IOGPUMetalDeviceShmemPool""sidebandPool"@"IOGPUMetalDeviceShmemPool""hwResourcePools"^@"hwResourcePoolCount"I"akResourceListPool"@"MTLResourceListPool""akPrivateResourceListPool"@"MTLResourceListPool""debugBufferShmemPool"@"IOGPUMetalDeviceShmemPool"} @ 680 (size 64)
  ivar _commandBufferStoragePool : ^{IOGPUMetalCommandBufferStoragePool={gpuStorageQueue=^{IOGPUMetalCommandBufferStorage}^^{IOGPUMetalCommandBufferStorage}}{os_unfair_lock_s=I}iii@} @ 744 (size 8)
  ivar _configBits : I @ 752 (size 4)
  ivar _deviceBits : I @ 756 (size 4)
  ivar _textureRam : Q @ 760 (size 8)
  ivar _videoRam : Q @ 768 (size 8)
  ivar _sharedMemorySize : Q @ 776 (size 8)
  ivar _accelID : I @ 784 (size 4)
  ivar _numCommandBuffers : i @ 788 (size 4)
  ivar _segmentByteThreshold : Q @ 792 (size 8)
  ivar _peerGroupID : Q @ 800 (size 8)
  ivar _peerIndex : I @ 808 (size 4)
  ivar _peerCount : I @ 812 (size 4)
  ivar _peerMask : I @ 816 (size 4)
  ivar _peerConnectionsLock : @"NSLock" @ 824 (size 8)
  ivar _peerConnections : [4{?="device"@"IOGPUMetalDevice""refCount"i}] @ 832 (size 64)
  ivar _ioKernelCommandListShmemPool : @"IOGPUMetalDeviceShmemPool" @ 896 (size 8)
  ivar _disableGPUIO : B @ 904 (size 1)
  ivar _buffer_suballocator : ^{IOGPUMetalSuballocator=} @ 912 (size 8)
  ivar _device_dispatch_queue : @"NSObject<OS_dispatch_queue>" @ 920 (size 8)
  ivar _device_pool_cleanup_queue : @"NSObject<OS_dispatch_queue>" @ 928 (size 8)
  ivar _device_pool_cleanup_source : @"NSObject<OS_dispatch_source>" @ 936 (size 8)
  ivar _device_pool_cleanup_lock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 944 (size 4)
  ivar _device_pool_cleanup_scheduled : B @ 948 (size 1)
  ivar _device_pool_cleanup_requested : B @ 949 (size 1)
  ivar _bufferClass : # @ 952 (size 8)
  ivar _registryID : Q @ 960 (size 8)
  ivar _location : Q @ 968 (size 8)
  ivar _locationNumber : Q @ 976 (size 8)
  ivar _maxTransferRate : Q @ 984 (size 8)
  ivar _deviceWrapper : @"<MTLDeviceSPI>" @ 992 (size 8)
  property hwResourcePools : T^@,R
  property hwResourcePoolCount : TI,R
  property numCommandBuffers : Ti,R,V_numCommandBuffers
  property acceleratorPort : TI,R,V_acceleratorPort
  property sharedMemorySize : TQ,R
  property dedicatedMemorySize : TQ,R
  property recommendedMaxWorkingSetSize : TQ,R
  property registryID : TQ,R
  property peerGroupID : TQ,R,V_peerGroupID
  property peerIndex : TI,R,V_peerIndex
  property peerCount : TI,R,V_peerCount
  property lowPower : Tc,R,GisLowPower
  property headless : Tc,R,GisHeadless
  property removable : Tc,R,GisRemovable
  property hasUnifiedMemory : Tc,R
  property location : TQ,R,V_location
  property locationNumber : TQ,R,V_locationNumber
  property maxTransferRate : TQ,R,V_maxTransferRate
  property supportsVertexAmplification : Tc,R
  property supportPriorityBand : Tc,R
  property currentAllocatedSize : TQ,R
  property memoryInfo : T@"IOGPUMemoryInfo",R,D
  property bufferClass : T#,R
  instance methods (89):
    - dealloc  : v16@0:8  imp=0x7ff90359ed16
    - .cxx_destruct  : v16@0:8  imp=0x7ff9035a0e95
    - maxBufferLength  : Q16@0:8  imp=0x7ff9035a0461
    - newIndirectCommandBufferWithDescriptor:maxCommandCount:options:  : @40@0:8@16Q24Q32  imp=0x7ff9035a01db
    - acceleratorPort  : I16@0:8  imp=0x7ff9035a0e21
    - maxTransferRate  : Q16@0:8  imp=0x7ff9035a0e84
    - _deviceWrapper  : @16@0:8  imp=0x7ff9035a04b3
    - _setDeviceWrapper:  : v24@0:8@16  imp=0x7ff9035a049f
    - currentAllocatedSize  : Q16@0:8  imp=0x7ff9035a0362
    - dedicatedMemorySize  : Q16@0:8  imp=0x7ff90359f8d1
    - getSurfaceMode:width:height:forId:  : i44@0:8^Q16^I24^I32I40  imp=0x7ff90359f973
    - hasUnifiedMemory  : c16@0:8  imp=0x7ff90359f9c2
    - indirectArgumentBufferDecodingData  : @16@0:8  imp=0x7ff9035a023a
    - isHeadless  : c16@0:8  imp=0x7ff90359f919
    - isLowPower  : c16@0:8  imp=0x7ff90359f903
    - isRemovable  : c16@0:8  imp=0x7ff90359f92f
    - location  : Q16@0:8  imp=0x7ff9035a0e62
    - locationNumber  : Q16@0:8  imp=0x7ff9035a0e73
    - newAccelerationStructureWithBuffer:offset:  : @32@0:8@16Q24  imp=0x7ff9035a0642
    - newAccelerationStructureWithBuffer:offset:resourceIndex:  : @40@0:8@16Q24Q32  imp=0x7ff9035a06bc
    - newAccelerationStructureWithSize:  : @24@0:8Q16  imp=0x7ff9035a0511
    - newAccelerationStructureWithSize:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ff9035a05a7
    - newArgumentEncoderWithLayout:  : @24@0:8@16  imp=0x7ff9035a01c0
    - newCommandQueueWithDescriptor:  : @24@0:8@16  imp=0x7ff9035a0156
    - newEvent  : @16@0:8  imp=0x7ff9035a039c
    - newEventWithOptions:  : @24@0:8q16  imp=0x7ff9035a0400
    - newFence  : @16@0:8  imp=0x7ff9035a018a
    - newGLDrawable  : @16@0:8  imp=0x7ff90359f945
    - newIOCommandQueueWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff9035a0849
    - newIOFileHandleWithURL:compressionMethod:error:  : @40@0:8@16q24^@32  imp=0x7ff9035a0dd0
    - newIOFileHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ff9035a0dbe
    - newIOHandleWithURL:compressionMethod:error:  : @40@0:8@16q24^@32  imp=0x7ff9035a09f7
    - newIOHandleWithURL:compressionType:error:  : @40@0:8@16q24^@32  imp=0x7ff9035a08bb
    - newIOHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ff9035a0a09
    - newIndirectArgumentBufferLayoutWithStructType:  : @24@0:8@16  imp=0x7ff9035a01b8
    - newIndirectArgumentEncoderWithLayout:  : @24@0:8@16  imp=0x7ff9035a01d2
    - newIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff9035a074b
    - newLateEvalEvent  : @16@0:8  imp=0x7ff9035a0433
    - newTiledTextureWithBytesNoCopy:length:deallocator:descriptor:offset:bytesPerRow:  : @64@0:8^v16Q24@?32@40Q48Q56  imp=0x7ff9035a02db
    - newTiledTextureWithBytesNoCopy:length:descriptor:offset:bytesPerRow:  : @56@0:8^v16Q24@32Q40Q48  imp=0x7ff9035a02b7
    - newUncachedIOFileHandleWithURL:compressionMethod:error:  : @40@0:8@16q24^@32  imp=0x7ff9035a0df4
    - newUncachedIOFileHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ff9035a0de2
    - newUncachedIOHandleWithURL:compressionType:error:  : @40@0:8@16q24^@32  imp=0x7ff9035a0b44
    - newUncachedIOHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ff9035a0c80
    - peerCount  : I16@0:8  imp=0x7ff9035a0e52
    - peerGroupID  : Q16@0:8  imp=0x7ff9035a0e31
    - peerIndex  : I16@0:8  imp=0x7ff9035a0e42
    - recommendedMaxWorkingSetSize  : Q16@0:8  imp=0x7ff90359f8e2
    - registryID  : Q16@0:8  imp=0x7ff90359f88c
    - setIndirectArgumentBufferDecodingData:  : v24@0:8@16  imp=0x7ff9035a0242
    - sharedMemorySize  : Q16@0:8  imp=0x7ff90359f8c0
    - supportPriorityBand  : c16@0:8  imp=0x7ff9035a0248
    - supportsResourceDetachBacking  : c16@0:8  imp=0x7ff9035a0e06
    - supportsVertexAmplification  : c16@0:8  imp=0x7ff90359ffeb
    - supportsVertexAmplificationCount:  : c24@0:8Q16  imp=0x7ff90359fff3
    - memoryInfo  : @16@0:8  imp=0x7ff9035a04f8
    - hwResourcePools  : ^@16@0:8  imp=0x7ff90359f89d
    - deallocBufferSubData:heapIndex:bufferIndex:bufferOffset:length:  : v48@0:8@16s24s28Q32Q40  imp=0x7ff9035a0115
    - _addResource:  : v24@0:8@16  imp=0x7ff9035a0390
    - _purgeDevice  : v16@0:8  imp=0x7ff90359f75f
    - _removeResource:  : v24@0:8@16  imp=0x7ff9035a0396
    - _setAcceleratorService:  : v24@0:8@16  imp=0x7ff90359f060
    - akPrivateResourceListPool  : @16@0:8  imp=0x7ff90359f869
    - akResourceListPool  : @16@0:8  imp=0x7ff90359f857
    - allocBufferSubDataWithLength:options:alignment:heapIndex:bufferIndex:bufferOffset:  : @64@0:8Q16Q24Q32^s40^s48^Q56  imp=0x7ff9035a0029
    - bufferClass  : #16@0:8  imp=0x7ff9035a025f
    - deviceRef  : ^{__IOGPUDevice=}16@0:8  imp=0x7ff90359f87b
    - getBuiltInGPUProperties:transferRate:  : v32@0:8^Q16^Q24  imp=0x7ff90359ff04
    - getExternalGPUProperties:transferRate:  : v32@0:8^Q16^Q24  imp=0x7ff90359fca3
    - getSlottedGPUProperties:transferRate:  : v32@0:8^Q16^Q24  imp=0x7ff90359fae0
    - hwResourcePoolCount  : I16@0:8  imp=0x7ff90359f8af
    - initWithAcceleratorPort:  : @20@0:8I16  imp=0x7ff90359f084
    - initialKernelCommandShmemSize  : I16@0:8  imp=0x7ff90359f68d
    - initialSegmentListShmemSize  : I16@0:8  imp=0x7ff90359f698
    - isBuiltIn  : c16@0:8  imp=0x7ff90359f9cd
    - isSlotted  : c16@0:8  imp=0x7ff90359fa97
    - numCommandBuffers  : i16@0:8  imp=0x7ff9035a0e11
    - releasePeerConnection:  : v24@0:8@16  imp=0x7ff9035a0490
    - retainPeerConnection:  : c24@0:8@16  imp=0x7ff9035a0488
    - setComputePipelineStateCommandShmemSize:  : v20@0:8I16  imp=0x7ff90359efcd
    - setHwResourcePool:count:  : v28@0:8^@16i24  imp=0x7ff90359f6d7
    - setSegmentListShmemSize:  : v20@0:8I16  imp=0x7ff90359ef40
    - updateGPUSelectionProperties  : v16@0:8  imp=0x7ff90359ff2b
    - allocBufferSubDataWithLength:options:alignment:heapIndex:bufferIndex:bufferOffset:parentAddress:parentLength:  : @80@0:8Q16Q24Q32^s40^s48^Q56Q64Q72  imp=0x7ff9035a0054
    - cmdBufArgsSize  : I16@0:8  imp=0x7ff90359f6cc
    - initWithAcceleratorPort:options:  : @28@0:8I16Q20  imp=0x7ff90359f098
    - initialDebugBufferShmemSize  : I16@0:8  imp=0x7ff90359f6ae
    - initialIOKernelCommandListShmemSize  : I16@0:8  imp=0x7ff90359f6bd
    - initialSidebandShmemSize  : I16@0:8  imp=0x7ff90359f6a3
  class methods (2):
    - registerDevices  : v16@0:8  imp=0x7ff9035a0508
    - registerAcceleratorService:  : v24@0:8@16  imp=0x7ff90359eae0

## IOGPUMetalDeviceAssertion : NSObject

- address: 0x7ff94327a5f0  ro: 0x7ff94039c788
- instance size: 32  ivar start: 8  flags: 0x0
  ivar fSendRight : {_mach_right_send="mrs_name"I} @ 8 (size 4)
  ivar fAssertionType : Q @ 16 (size 8)
  ivar fAssertionOptions : Q @ 24 (size 8)
  instance methods (2):
    - dealloc  : v16@0:8  imp=0x7ff9035a7524
    - initWithDevice:assertionType:options:  : @40@0:8@16Q24Q32  imp=0x7ff9035a7475

## IOGPUMetalDeviceShmem : NSObject

- address: 0x7ff94306b6f8  ro: 0x7ff94039b068
- instance size: 145  ivar start: 8  flags: 0x0
  ivar _priv : {_IOGPUMetalDeviceShmemPrivate="pool"@"IOGPUMetalDeviceShmemPool""entry"{?="tqe_next"@"IOGPUMetalDeviceShmem""tqe_prev"^@}"time_added"Q"trim_level"q"used_history"[8q]"used_history_index"i} @ 8 (size 112)
  ivar _device : @"IOGPUMetalDevice" @ 120 (size 8)
  ivar _shmemID : I @ 128 (size 4)
  ivar _shmemSize : I @ 132 (size 4)
  ivar _virtualAddress : ^v @ 136 (size 8)
  ivar purgeable : B @ 144 (size 1)
  property virtualAddress : T^v,R,V_virtualAddress
  property shmemID : TI,R,V_shmemID
  property shmemSize : TI,R,V_shmemSize
  instance methods (5):
    - dealloc  : v16@0:8  imp=0x7ff9035a0fb2
    - virtualAddress  : ^v16@0:8  imp=0x7ff9035a121e
    - shmemID  : I16@0:8  imp=0x7ff9035a122b
    - shmemSize  : I16@0:8  imp=0x7ff9035a1237
    - initWithDevice:shmemSize:shmemType:  : @32@0:8@16I24i28  imp=0x7ff9035a0ea6

## IOGPUMetalDeviceShmemPool : NSObject

- address: 0x7ff94306b748  ro: 0x7ff94039b120
- instance size: 56  ivar start: 8  flags: 0x0
  ivar _priv : {_IOGPUMetalDeviceShmemPoolPrivate="queue"{shmemPoolQueue="tqh_first"@"IOGPUMetalDeviceShmem""tqh_last"^@}"lock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}"count"i"shmemClass"#"device"@"IOGPUMetalDevice""shmemSize"I"shmemType"i} @ 8 (size 48)
  instance methods (7):
    - dealloc  : v16@0:8  imp=0x7ff9035a12e8
    - purge  : v16@0:8  imp=0x7ff9035a138a
    - availableCount  : i16@0:8  imp=0x7ff9035a1381
    - prune  : v16@0:8  imp=0x7ff9035a15b3
    - setShmemSize:  : v20@0:8I16  imp=0x7ff9035a14ee
    - shmemSize  : I16@0:8  imp=0x7ff9035a14e5
    - initWithDevice:resourceClass:shmemSize:shmemType:options:  : @48@0:8@16#24I32i36@40  imp=0x7ff9035a1243

## IOGPUMetalFence : _MTLFence

- address: 0x7ff94306b838  ro: 0x7ff94039bef8
- instance size: 44  ivar start: 24  flags: 0x0
  ivar _device : @"IOGPUMetalDevice<MTLDevice>" @ 24 (size 8)
  ivar _fence : @"IOGPUMTLFence" @ 32 (size 8)
  ivar _fenceIndex : I @ 40 (size 4)
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C,D
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (3):
    - dealloc  : v16@0:8  imp=0x7ff9035a4814
    - initWithDevice:  : @24@0:8@16  imp=0x7ff9035a474e
    - device  : @16@0:8  imp=0x7ff9035a473d

## IOGPUMetalGLDrawable : NSObject

- address: 0x7ff94306b888  ro: 0x7ff94039bfd0
- instance size: 56  ivar start: 8  flags: 0x0
  ivar _drawableRef : ^{__IOGPUGLDrawable=} @ 8 (size 8)
  ivar _surfaceConfig : {IOGPUDrawableSurfaceConfig="window_mode"Q"width"i"height"i"sfc_width"i"sfc_height"i"config_bits"I"status_bits"I"texture_ram"Q} @ 16 (size 40)
  instance methods (13):
    - dealloc  : v16@0:8  imp=0x7ff9035a48db
    - initWithDevice:  : @24@0:8@16  imp=0x7ff9035a486c
    - clearDrawable  : i16@0:8  imp=0x7ff9035a4950
    - height  : I16@0:8  imp=0x7ff9035a4935
    - lookupIOSurfaceAtIndex:  : @24@0:8Q16  imp=0x7ff9035a4a10
    - setDrawableSurface:mode:colorDepthMode:face:level:volatile:fixedSource:scaleOptions:scaledWidth:scaledHeight:  : i60@0:8I16Q20I28I32I36I40I44I48I52I56  imp=0x7ff9035a495e
    - setSwapInterval:limit:  : i24@0:8i16i20  imp=0x7ff9035a49fe
    - setSwapRectX:y:w:h:  : i32@0:8I16I20I24I28  imp=0x7ff9035a49e6
    - signalSharedEvent:value:operation:  : i40@0:8@16Q24Q32  imp=0x7ff9035a4a3c
    - surfaceHeight  : I16@0:8  imp=0x7ff9035a4947
    - surfaceWidth  : I16@0:8  imp=0x7ff9035a493e
    - width  : I16@0:8  imp=0x7ff9035a492c
    - windowMode  : Q16@0:8  imp=0x7ff9035a4922

## IOGPUMetalHeap : _MTLHeap

- address: 0x7ff94306b8d8  ro: 0x7ff94039c1e0
- instance size: 184  ivar start: 56  flags: 0x0
  ivar _resource : @"IOGPUMetalResource" @ 56 (size 8)
  ivar _device : @"IOGPUMetalDevice<MTLDevice>" @ 64 (size 8)
  ivar _allocator : {MTLRangeAllocator="elements"^{MTLRangeAllocatorElement}"numElements"I"capacity"Q"capacityIncrement"Q"defaultAlignmentMask"Q} @ 72 (size 40)
  ivar _mutex : {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} @ 112 (size 64)
  ivar _size : Q @ 176 (size 8)
  property label : T@"NSString",C,D
  property device : T@"<MTLDevice>",R
  property size : TQ,R
  property usedSize : TQ,R
  property storageMode : TQ,R,D
  property cpuCacheMode : TQ,R,D
  property currentAllocatedSize : TQ,R
  property globalTraceObjectID : TQ,R
  property hazardTrackingMode : TQ,R,D
  property resourceOptions : TQ,R,D
  property unfilteredResourceOptions : TQ,R,D
  property protectionOptions : TQ,R,N
  property type : Tq,R,D
  instance methods (25):
    - dealloc  : v16@0:8  imp=0x7ff9035a5544
    - currentAllocatedSize  : Q16@0:8  imp=0x7ff9035a5807
    - detachBacking  : c16@0:8  imp=0x7ff9035a5e29
    - device  : @16@0:8  imp=0x7ff9035a5149
    - globalTraceObjectID  : Q16@0:8  imp=0x7ff9035a5245
    - gpuAddress  : Q16@0:8  imp=0x7ff9035a595a
    - maxAvailableSizeWithAlignment:  : Q24@0:8Q16  imp=0x7ff9035a51d4
    - newAccelerationStructureWithDescriptor:  : @24@0:8@16  imp=0x7ff9035a5a55
    - newAccelerationStructureWithDescriptor:offset:  : @32@0:8@16Q24  imp=0x7ff9035a5bc5
    - newAccelerationStructureWithSize:  : @24@0:8Q16  imp=0x7ff9035a5994
    - newAccelerationStructureWithSize:offset:  : @32@0:8Q16Q24  imp=0x7ff9035a5af2
    - newAccelerationStructureWithSize:offset:resourceIndex:  : @40@0:8Q16Q24Q32  imp=0x7ff9035a5d4a
    - newAccelerationStructureWithSize:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ff9035a5c77
    - protectionOptions  : Q16@0:8  imp=0x7ff9035a5977
    - replaceBackingWithRanges:readOnly:  : c28@0:8@16c24  imp=0x7ff9035a5e58
    - setLabel:  : v24@0:8@16  imp=0x7ff9035a54af
    - setPurgeableState:  : Q24@0:8Q16  imp=0x7ff9035a57b1
    - size  : Q16@0:8  imp=0x7ff9035a515a
    - usedSize  : Q16@0:8  imp=0x7ff9035a516b
    - unpinMemoryAtOffset:withLength:  : v32@0:8Q16Q24  imp=0x7ff9035a5716
    - deallocHeapSubResource  : v16@0:8  imp=0x7ff9035a5778
    - initWithDevice:size:options:args:argsSize:  : @52@0:8@16Q24Q32^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}40I48  imp=0x7ff9035a5265
    - initWithDevice:size:options:args:argsSize:desc:  : @60@0:8@16Q24Q32^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}40I48@52  imp=0x7ff9035a5282
    - newSubResourceAtOffset:withLength:alignment:options:  : @48@0:8Q16Q24Q32Q40  imp=0x7ff9035a5824
    - newSubResourceWithLength:alignment:options:offset:  : @48@0:8Q16Q24Q32^Q40  imp=0x7ff9035a55b6

## IOGPUMetalIOCommandBuffer : _MTLIOCommandBuffer

- address: 0x7ff94327a640  ro: 0x7ff94039dc00
- instance size: 440  ivar start: 296  flags: 0x4
  ivar _device : @"IOGPUMetalDevice<MTLDevice>" @ 296 (size 8)
  ivar _queue : @"IOGPUMetalIOCommandQueue" @ 304 (size 8)
  ivar _ioKernelCommandShmem : @"IOGPUMetalDeviceShmem" @ 312 (size 8)
  ivar _ioKernelCommandShmemStart : * @ 320 (size 8)
  ivar _ioKernelCommandShmemCurrent : * @ 328 (size 8)
  ivar _ioKernelCommandShmemEnd : * @ 336 (size 8)
  ivar _commandListHeader : ^{IOGPUIOKernelCommandListHeader=II} @ 344 (size 8)
  ivar _gpuCommandBuffer : @"IOGPUMetalCommandBuffer<MTLCommandBuffer>" @ 352 (size 8)
  ivar _gpuBlitEncoder : @"IOGPUMetalCommandEncoder<MTLBlitCommandEncoder>" @ 360 (size 8)
  ivar _stagingBuffers : @"NSMutableArray" @ 368 (size 8)
  ivar _ioCompletionGroup : @"NSObject<OS_dispatch_group>" @ 376 (size 8)
  ivar _notificationCount : AI @ 384 (size 4)
  ivar _lastBarrierNotificationCount : I @ 388 (size 4)
  ivar _commandBufferID : I @ 392 (size 4)
  ivar _globalTraceObjectID : Q @ 400 (size 8)
  ivar _hasFollowOnGPUWork : c @ 408 (size 1)
  ivar _committed : c @ 409 (size 1)
  ivar _tryCancel : c @ 410 (size 1)
  ivar _commandCallbackBlocks : {vector<IOGPUIOCommandQueueCommandBufferCallbackBlock, std::allocator<IOGPUIOCommandQueueCommandBufferCallbackBlock>>="__begin_"^(?)"__end_"^(?)"__end_cap_"{__compressed_pair<IOGPUIOCommandQueueCommandBufferCallbackBlock *, std::allocator<IOGPUIOCommandQueueCommandBufferCallbackBlock>>="__value_"^(?)}} @ 416 (size 24)
  instance methods (30):
    - dealloc  : v16@0:8  imp=0x7ff9035b2d3d
    - .cxx_destruct  : v16@0:8  imp=0x7ff9035b5f82
    - .cxx_construct  : @16@0:8  imp=0x7ff9035b5fa6
    - enqueue  : v16@0:8  imp=0x7ff9035b560a
    - barrier  : v16@0:8  imp=0x7ff9035b5479
    - addBarrier  : v16@0:8  imp=0x7ff9035b4efa
    - commit  : v16@0:8  imp=0x7ff9035b5640
    - encodeSignalEvent:value:  : v32@0:8@16Q24  imp=0x7ff9035b55f8
    - encodeWaitForEvent:value:  : v32@0:8@16Q24  imp=0x7ff9035b5532
    - globalTraceObjectID  : Q16@0:8  imp=0x7ff9035b5d3b
    - isCommitted  : c16@0:8  imp=0x7ff9035b56ec
    - loadBuffer:offset:size:handle:handleOffset:  : v56@0:8@16Q24Q32@40Q48  imp=0x7ff9035b3cec
    - loadBuffer:offset:size:sourceHandle:sourceHandleOffset:  : v56@0:8@16Q24Q32@40Q48  imp=0x7ff9035b345a
    - loadBytes:size:sourceHandle:sourceHandleOffset:  : v48@0:8^v16Q24@32Q40  imp=0x7ff9035b2e72
    - loadTexture:slice:level:size:bytesPerRow:bytesPerImage:dstOrigin:handle:handleOffset:  : v120@0:8@16Q24Q32{?=QQQ}40Q64Q72{?=QQQ}80@104Q112  imp=0x7ff9035b4eb8
    - loadTexture:slice:level:size:sourceBytesPerRow:sourceBytesPerImage:destinationOrigin:sourceHandle:sourceHandleOffset:  : v120@0:8@16Q24Q32{?=QQQ}40Q64Q72{?=QQQ}80@104Q112  imp=0x7ff9035b3cfe
    - setLabel:  : v24@0:8@16  imp=0x7ff9035b5d4c
    - signalEvent:value:  : v32@0:8@16Q24  imp=0x7ff9035b5544
    - tryCancel  : v16@0:8  imp=0x7ff9035b5a7c
    - waitForEvent:value:  : v32@0:8@16Q24  imp=0x7ff9035b548b
    - initWithQueue:  : @24@0:8@16  imp=0x7ff9035b2d20
    - didCompleteWithStatus:  : v24@0:8q16  imp=0x7ff9035b56fd
    - growKernelCommandBuffer:  : v20@0:8I16  imp=0x7ff9035b5abf
    - initWithQueue:resourceList:retained:  : @36@0:8@16@24c32  imp=0x7ff9035b2b1a
    - hasFollowOnWork  : c16@0:8  imp=0x7ff9035b5e0c
    - barrierComplete:  : v24@0:8q16  imp=0x7ff9035b4eca
    - completeCommandCallbackBlocks  : v16@0:8  imp=0x7ff9035b5f20
    - createCommandList  : v16@0:8  imp=0x7ff9035b2d37
    - getCommandBufferBytes:  : ^v20@0:8I16  imp=0x7ff9035b5c7d
    - validateNotificationCount  : c16@0:8  imp=0x7ff9035b5e33

## IOGPUMetalIOCommandQueue : _MTLIOCommandQueue

- address: 0x7ff94327a4b0  ro: 0x7ff940397d00
- instance size: 608  ivar start: 392  flags: 0x0
  ivar _device : @"IOGPUMetalDevice<MTLDevice>" @ 392 (size 8)
  ivar _ioCommandQueueRef : ^{__IOGPUIOCommandQueue=} @ 400 (size 8)
  ivar _gpuQueue : @"IOGPUMetalCommandQueue<MTLCommandQueue>" @ 408 (size 8)
  ivar _pendingQueue : @"NSMutableArray" @ 416 (size 8)
  ivar _submittedQueue : @"NSMutableArray" @ 424 (size 8)
  ivar _pendingQueueLock : {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} @ 432 (size 64)
  ivar _submittedQueueLock : {_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]} @ 496 (size 64)
  ivar _submissionQueueDispatch : @"NSObject<OS_dispatch_queue>" @ 560 (size 8)
  ivar _completionQueueDispatch : @"NSObject<OS_dispatch_queue>" @ 568 (size 8)
  ivar _commandQueueEventSource : @"NSObject<OS_dispatch_source>" @ 576 (size 8)
  ivar _ioThreadDispatch : @"NSObject<OS_dispatch_queue>" @ 584 (size 8)
  ivar _decompressionQueue : @"NSObject<OS_dispatch_queue>" @ 592 (size 8)
  ivar _globalTraceObjectID : Q @ 600 (size 8)
  instance methods (18):
    - dealloc  : v16@0:8  imp=0x7ff90359d5dc
    - barrier  : v16@0:8  imp=0x7ff90359d8e0
    - commandBuffer  : @16@0:8  imp=0x7ff90359d72c
    - commandBufferWithUnretainedReferences  : @16@0:8  imp=0x7ff90359d776
    - enqueueBarrier  : v16@0:8  imp=0x7ff90359d852
    - globalTraceObjectID  : Q16@0:8  imp=0x7ff90359e1d6
    - setLabel:  : v24@0:8@16  imp=0x7ff90359e1e7
    - initWithDevice:descriptor:  : @32@0:8@16@24  imp=0x7ff90359d266
    - didComplete:withStatus:  : v32@0:8@16q24  imp=0x7ff90359d8f2
    - enqueueCommandBuffer:  : v24@0:8@16  imp=0x7ff90359d7bd
    - launchIOWorkerThreads  : v16@0:8  imp=0x7ff90359d954
    - _submitAvailableCommands:  : v24@0:8^v16  imp=0x7ff90359d95a
    - commandBufferComplete  : v16@0:8  imp=0x7ff90359e381
    - commitCommandBuffer:  : v24@0:8@16  imp=0x7ff90359d838
    - getDecompressionQueue  : @16@0:8  imp=0x7ff90359e370
    - getPriority  : q16@0:8  imp=0x7ff90359d718
    - launchIOGPUIOThreads  : v16@0:8  imp=0x7ff90359e2a7
    - submitAvailableCommands  : v16@0:8  imp=0x7ff90359ddaf

## IOGPUMetalIOHandleCompressed : _MTLIOHandleCompressed

- address: 0x7ff94327a460  ro: 0x7ff940397ac8
- instance size: 80  ivar start: 56  flags: 0x0
  ivar _dev : @"IOGPUMetalDevice<MTLDevice>" @ 56 (size 8)
  ivar _vnioID : I @ 64 (size 4)
  ivar _globalTraceObjectID : Q @ 72 (size 8)
  property vnioID : TI,R,V_vnioID
  instance methods (5):
    - dealloc  : v16@0:8  imp=0x7ff90359d105
    - globalTraceObjectID  : Q16@0:8  imp=0x7ff90359d182
    - setLabel:  : v24@0:8@16  imp=0x7ff90359d193
    - vnioID  : I16@0:8  imp=0x7ff90359d256
    - initWithDevice:path:compressionType:error:uncached:  : @52@0:8@16r*24q32^@40c48  imp=0x7ff90359cf46

## IOGPUMetalIOHandleRaw : _MTLIOHandleRaw

- address: 0x7ff94327a410  ro: 0x7ff9403979b8
- instance size: 72  ivar start: 48  flags: 0x0
  ivar _dev : @"IOGPUMetalDevice<MTLDevice>" @ 48 (size 8)
  ivar _vnioID : I @ 56 (size 4)
  ivar _globalTraceObjectID : Q @ 64 (size 8)
  property vnioID : TI,R,V_vnioID
  instance methods (5):
    - dealloc  : v16@0:8  imp=0x7ff90359cde5
    - globalTraceObjectID  : Q16@0:8  imp=0x7ff90359ce62
    - setLabel:  : v24@0:8@16  imp=0x7ff90359ce73
    - vnioID  : I16@0:8  imp=0x7ff90359cf36
    - initWithDevice:path:error:uncached:  : @44@0:8@16r*24^@32c40  imp=0x7ff90359cc30

## IOGPUMetalIndirectArgumentEncoder : _MTLIndirectArgumentEncoder

- address: 0x7ff94306b950  ro: 0x7ff94039c288
- instance size: 40  ivar start: 40  flags: 0x0
  property encodedLength : TQ,R
  instance methods (21):
    - constantDataAtIndex:  : ^v24@0:8Q16  imp=0x7ff9035a5f85
    - encodedLength  : Q16@0:8  imp=0x7ff9035a5eda
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff9035a5f07
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff9035a5f1c
    - setIndirectCommandBuffer:atIndex:  : v32@0:8@16Q24  imp=0x7ff9035a5f9d
    - setIndirectCommandBuffers:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff9035a5fe2
    - setIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff9035a60a1
    - setIntersectionFunctionTable:atIndex:  : v32@0:8@16Q24  imp=0x7ff9035a626e
    - setIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff9035a6135
    - setIntersectionFunctionTables:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff9035a6280
    - setSamplerState:atIndex:  : v32@0:8@16Q24  imp=0x7ff9035a5f5b
    - setSamplerStates:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff9035a5f70
    - setTexture:atIndex:  : v32@0:8@16Q24  imp=0x7ff9035a5f31
    - setTextures:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff9035a5f46
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff9035a607d
    - setVisibleFunctionTable:atIndex:  : v32@0:8@16Q24  imp=0x7ff9035a624a
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff9035a608f
    - setVisibleFunctionTables:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff9035a625c
    - setIndirectArgumentBuffer:offset:  : v32@0:8@16Q24  imp=0x7ff9035a5ef2
    - setFunctionTable:atIndex:  : v32@0:8@16Q24  imp=0x7ff9035a6053
    - setFunctionTables:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff9035a6068

## IOGPUMetalIndirectCommandBuffer : IOGPUMetalResource

- address: 0x7ff94306b978  ro: 0x7ff94039c478
- instance size: 384  ivar start: 304  flags: 0x0
  ivar _privateICBuffer : @"IOGPUMetalBuffer" @ 304 (size 8)
  ivar _maxCommandCount : Q @ 312 (size 8)
  ivar _commandBufferType : Q @ 320 (size 8)
  ivar _privateIndirectComputeEncoder : @"<MTLIndirectComputeCommandEncoder>" @ 328 (size 8)
  ivar _privateIndirectRenderEncoder : @"<MTLIndirectRenderCommandEncoder>" @ 336 (size 8)
  ivar _descriptor : @"MTLIndirectCommandBufferDescriptor" @ 344 (size 8)
  ivar _internalHeader : {MTLIndirectCommandBufferHeader="headerSize"Q"commandTypes"I"inheritPipelineState"c"inheritBuffers"c"maxVertexBufferBindCount"C"maxFragmentBufferBindCount"C"maxKernelBufferBindCount"C"maxObjectBufferBindCount"C"maxMeshBufferBindCount"C"supportRayTracing"c"supportDynamicAttributeStride"c"maxKernelThreadgroupMemoryBindCount"C"maxObjectThreadgroupMemoryBindCount"C"size"Q} @ 352 (size 32)
  property privateICBuffer : T@"IOGPUMetalBuffer",R
  property commandBufferType : TQ,R
  property descriptor : T@"MTLIndirectCommandBufferDescriptor",R
  property storageMode : TQ,R
  property size : TQ,R
  property gpuHandle : TQ,R,N
  property gpuResourceID : T{MTLResourceID=Q},R
  instance methods (23):
    - dealloc  : v16@0:8  imp=0x7ff9035a65df
    - uniqueIdentifier  : Q16@0:8  imp=0x7ff9035a6663
    - isWriteComplete  : c16@0:8  imp=0x7ff9035a6773
    - resetWithRange:  : v32@0:8{_NSRange=QQ}16  imp=0x7ff9035a6534
    - descriptor  : @16@0:8  imp=0x7ff9035a64ab
    - doesAliasAllResources:count:  : c32@0:8r^@16Q24  imp=0x7ff9035a66e2
    - doesAliasAnyResources:count:  : c32@0:8r^@16Q24  imp=0x7ff9035a66ff
    - doesAliasResource:  : c24@0:8@16  imp=0x7ff9035a671c
    - getHeader:headerSize:  : v32@0:8^^v16^Q24  imp=0x7ff9035a64bc
    - gpuHandle  : Q16@0:8  imp=0x7ff9035a6790
    - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff9035a67a2
    - indirectComputeCommandAtIndex:  : @24@0:8Q16  imp=0x7ff9035a6517
    - indirectRenderCommandAtIndex:  : @24@0:8Q16  imp=0x7ff9035a64fa
    - isAliasable  : c16@0:8  imp=0x7ff9035a669c
    - isComplete  : c16@0:8  imp=0x7ff9035a6739
    - makeAliasable  : v16@0:8  imp=0x7ff9035a66a4
    - setPurgeableState:  : Q24@0:8Q16  imp=0x7ff9035a66c5
    - size  : Q16@0:8  imp=0x7ff9035a65bd
    - storageMode  : Q16@0:8  imp=0x7ff9035a64dd
    - waitUntilComplete  : v16@0:8  imp=0x7ff9035a6756
    - privateICBuffer  : @16@0:8  imp=0x7ff9035a668b
    - commandBufferType  : Q16@0:8  imp=0x7ff9035a65ce
    - initWithBuffer:descriptor:maxCommandCount:  : @40@0:8@16@24Q32  imp=0x7ff9035a6292

## IOGPUMetalIndirectComputeCommand : _MTLIndirectComputeCommand

- address: 0x7ff94306b9f0  ro: 0x7ff94039c508
- instance size: 8  ivar start: 8  flags: 0x0

## IOGPUMetalIndirectRenderCommand : _MTLIndirectRenderCommand

- address: 0x7ff94306ba40  ro: 0x7ff94039c598
- instance size: 8  ivar start: 8  flags: 0x0

## IOGPUMetalIntersectionFunctionTable : IOGPUMetalResource

- address: 0x7ff94306b798  ro: 0x7ff94039b8c8
- instance size: 312  ivar start: 304  flags: 0x0
  ivar _visibleFunctionTable : @"IOGPUMetalResource<MTLVisibleFunctionTableSPI>" @ 304 (size 8)
  property globalBuffer : T@"<MTLBuffer>",&,N
  property globalBufferOffset : TQ,N
  property resourceIndex : TQ,R,N
  property uniqueIdentifier : TQ,R
  property gpuHandle : TQ,R,N
  property gpuResourceID : T{MTLResourceID=Q},R
  property visibleFunctionTable : T@"IOGPUMetalResource<MTLVisibleFunctionTableSPI>",R,N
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
    - dealloc  : v16@0:8  imp=0x7ff9035a40d3
    - uniqueIdentifier  : Q16@0:8  imp=0x7ff9035a3feb
    - bufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff9035a4235
    - globalBuffer  : @16@0:8  imp=0x7ff9035a3f94
    - globalBufferOffset  : Q16@0:8  imp=0x7ff9035a3fce
    - gpuHandle  : Q16@0:8  imp=0x7ff9035a4211
    - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff9035a4223
    - resourceIndex  : Q16@0:8  imp=0x7ff9035a4008
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff9035a4042
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff9035a405f
    - setFunction:atIndex:  : v32@0:8@16Q24  imp=0x7ff9035a4115
    - setFunctions:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff9035a4132
    - setGlobalBuffer:  : v24@0:8@16  imp=0x7ff9035a3fb1
    - setGlobalBufferOffset:  : v24@0:8Q16  imp=0x7ff9035a4025
    - setOpaqueCurveIntersectionFunctionWithSignature:atIndex:  : v32@0:8Q16Q24  imp=0x7ff9035a41cd
    - setOpaqueCurveIntersectionFunctionWithSignature:withRange:  : v40@0:8Q16{_NSRange=QQ}24  imp=0x7ff9035a41ef
    - setOpaqueTriangleIntersectionFunctionWithSignature:atIndex:  : v32@0:8Q16Q24  imp=0x7ff9035a4189
    - setOpaqueTriangleIntersectionFunctionWithSignature:withRange:  : v40@0:8Q16{_NSRange=QQ}24  imp=0x7ff9035a41ab
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff9035a414f
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff9035a416c
    - initWithVisibleFunctionTable:  : @24@0:8@16  imp=0x7ff9035a407c
    - visibleFunctionTable  : @16@0:8  imp=0x7ff9035a3f83

## IOGPUMetalParallelRenderCommandEncoder : _MTLParallelRenderCommandEncoder

- address: 0x7ff94306bab8  ro: 0x7ff94039c818
- instance size: 232  ivar start: 232  flags: 0x0
  instance methods (8):
    - pushDebugGroup:  : v24@0:8@16  imp=0x7ff9035a77e6
    - endEncoding  : v16@0:8  imp=0x7ff9035a771b
    - isMemorylessRender  : c16@0:8  imp=0x7ff9035a792d
    - popDebugGroup  : v16@0:8  imp=0x7ff9035a7899
    - setLabel:  : v24@0:8@16  imp=0x7ff9035a7658
    - getType  : Q16@0:8  imp=0x7ff9035a7922
    - _renderCommandEncoderCommon  : @16@0:8  imp=0x7ff9035a7935
    - initWithCommandBuffer:renderPassDescriptor:  : @32@0:8@16@24  imp=0x7ff9035a7565

## IOGPUMetalPooledResource : IOGPUMetalResource

- address: 0x7ff94306bb30  ro: 0x7ff94039c8d0
- instance size: 344  ivar start: 304  flags: 0x0
  ivar _priv : {_IOGPUMetalResourcePrivate="pool"@"IOGPUMetalResourcePool""entry"{?="tqe_next"@"IOGPUMetalPooledResource""tqe_prev"^@}"time_added"Q"pool_generation"I} @ 304 (size 40)

## IOGPUMetalRenderCommandEncoder : IOGPUMetalCommandEncoder

- address: 0x7ff94306bb58  ro: 0x7ff94039c960
- instance size: 120  ivar start: 120  flags: 0x0
  instance methods (53):
    - useHeap:stages:  : v32@0:8@16Q24  imp=0x7ff9035a7be9
    - setDepthCleared  : v16@0:8  imp=0x7ff9035a7b69
    - useHeaps:count:  : v32@0:8r^@16Q24  imp=0x7ff9035a7bd7
    - executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:  : v40@0:8@16@24Q32  imp=0x7ff9035a7cad
    - executeCommandsInBuffer:withRange:  : v40@0:8@16{_NSRange=QQ}24  imp=0x7ff9035a7c98
    - isMemorylessRender  : c16@0:8  imp=0x7ff9035a7b75
    - memoryBarrierWithResources:count:afterStages:beforeStages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ff9035a7c0a
    - memoryBarrierWithScope:afterStages:beforeStages:  : v40@0:8Q16Q24Q32  imp=0x7ff9035a7bf5
    - sampleCountersInBuffer:atSampleIndex:withBarrier:  : v36@0:8@16Q24c32  imp=0x7ff9035a7cc2
    - setColorStoreAction:atIndex:  : v32@0:8Q16Q24  imp=0x7ff9035a7aba
    - setColorStoreActionOptions:atIndex:  : v32@0:8Q16Q24  imp=0x7ff9035a7af9
    - setDepthClipModeSPI:  : v24@0:8Q16  imp=0x7ff9035a7b2d
    - setDepthStoreAction:  : v24@0:8Q16  imp=0x7ff9035a7acf
    - setDepthStoreActionOptions:  : v24@0:8Q16  imp=0x7ff9035a7aff
    - setFragmentAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff9035a865e
    - setFragmentIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff9035a7f13
    - setFragmentIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff9035a7fa7
    - setFragmentVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff9035a7d16
    - setFragmentVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff9035a7d2b
    - setMeshAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff9035a8853
    - setMeshIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff9035a840e
    - setMeshIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff9035a84a2
    - setObjectAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff9035a87ac
    - setObjectIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff9035a8265
    - setObjectIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff9035a82f9
    - setStencilCleared  : v16@0:8  imp=0x7ff9035a7b6f
    - setStencilStoreAction:  : v24@0:8Q16  imp=0x7ff9035a7ae4
    - setStencilStoreActionOptions:  : v24@0:8Q16  imp=0x7ff9035a7b05
    - setTileAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff9035a8705
    - setTileIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff9035a80bc
    - setTileIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff9035a8150
    - setTileVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff9035a7d40
    - setTileVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff9035a7d55
    - setVertexAccelerationStructure:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff9035a85b7
    - setVertexAmplificationCount:viewMappings:  : v32@0:8Q16r^{?=II}24  imp=0x7ff9035a7cd7
    - setVertexIntersectionFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff9035a7d6a
    - setVertexIntersectionFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff9035a7dfe
    - setVertexVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff9035a7cec
    - setVertexVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff9035a7d01
    - textureBarrier  : v16@0:8  imp=0x7ff9035a7b0b
    - updateFence:afterStages:  : v32@0:8@16Q24  imp=0x7ff9035a7b3f
    - useHeap:  : v24@0:8@16  imp=0x7ff9035a7bd1
    - useHeaps:count:stages:  : v40@0:8r^@16Q24Q32  imp=0x7ff9035a7bef
    - useResource:usage:  : v32@0:8@16Q24  imp=0x7ff9035a7bc5
    - useResource:usage:stages:  : v40@0:8@16Q24Q32  imp=0x7ff9035a7bdd
    - useResources:count:usage:  : v40@0:8r^@16Q24Q32  imp=0x7ff9035a7bcb
    - useResources:count:usage:stages:  : v48@0:8r^@16Q24Q32Q40  imp=0x7ff9035a7be3
    - waitForFence:beforeStages:  : v32@0:8@16Q24  imp=0x7ff9035a7b54
    - getType  : Q16@0:8  imp=0x7ff9035a7ab2
    - getVertexBufferContentsAtIndex:  : ^v24@0:8Q16  imp=0x7ff9035a7b7d
    - getFragmentBufferContentsAtIndex:  : ^v24@0:8Q16  imp=0x7ff9035a7b95
    - getRenderPipelineState  : @16@0:8  imp=0x7ff9035a7bad
    - initWithCommandBuffer:descriptor:  : @32@0:8@16@24  imp=0x7ff9035a7a83

## IOGPUMetalResidencySet : _MTLObjectWithLabel

- address: 0x7ff94327a550  ro: 0x7ff94039b538
- instance size: 208  ivar start: 24  flags: 0x4
  ivar _info : {IOGPUResourceInfo="iosurface"^{__IOSurface}"resourceSize"b56"iosurfaceField"b8"resourceID"I} @ 24 (size 24)
  ivar _globalTraceObjectID : Q @ 48 (size 8)
  ivar _labelTraceID : Q @ 56 (size 8)
  ivar _groupRef : ^{__IOGPUResource={__CFRuntimeBase=QAQ}^{__IOGPUDevice}^vQQIIQQ^{IOGPUClientSharedRO}QQQQ[0Q]} @ 64 (size 8)
  ivar _device : @"IOGPUMetalDevice<MTLDeviceSPI>" @ 72 (size 8)
  ivar _lock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 80 (size 4)
  ivar _evictsImmediately : B @ 84 (size 1)
  ivar _currentGeneration : Q @ 88 (size 8)
  ivar _expiredGeneration : Q @ 96 (size 8)
  ivar _hashTable : {IOGPUGenerationalSet<id, IOGPUMTLIdKey, IOGPUMTLObjectHashAllocator>="m_keyTable"^{IOGPUMTLIdKey}"m_generationTable"^Q"m_hopInfo"^I"m_usedInfo"^Q"m_dirtyInfo"^Q"m_dirtyInfoH"^Q"m_hashSize"I"m_hashMask"I"m_usedMask"I"m_dirtyHMask"I"m_hashShift"I"m_count"I"m_dirtyCount"I"m_maxSize"I"m_allocatedSize"Q"m_currentGeneration"Q"m_expiredGeneration"Q} @ 104 (size 104)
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
  instance methods (27):
    - dealloc  : v16@0:8  imp=0x7ff9035a1a5c
    - .cxx_destruct  : v16@0:8  imp=0x7ff9035a3834
    - .cxx_construct  : @16@0:8  imp=0x7ff9035a3845
    - allocationCount  : Q16@0:8  imp=0x7ff9035a2cac
    - addAllocation:  : v24@0:8@16  imp=0x7ff9035a22f2
    - addAllocations:count:  : v32@0:8r^@16Q24  imp=0x7ff9035a1c7b
    - allAllocations  : @16@0:8  imp=0x7ff9035a28b3
    - allCommittedAllocations  : @16@0:8  imp=0x7ff9035a2999
    - allocatedSize  : Q16@0:8  imp=0x7ff9035a1b7f
    - commit  : v16@0:8  imp=0x7ff9035a2db3
    - containsAllocation:  : c24@0:8@16  imp=0x7ff9035a2c39
    - countForAllocation:  : Q24@0:8@16  imp=0x7ff9035a2cbd
    - currentGeneration  : Q16@0:8  imp=0x7ff9035a168d
    - device  : @16@0:8  imp=0x7ff9035a1b94
    - endResidency  : v16@0:8  imp=0x7ff9035a1ba5
    - expiredGeneration  : Q16@0:8  imp=0x7ff9035a16bb
    - generationForAllocation:  : Q24@0:8@16  imp=0x7ff9035a2d30
    - removeAllAllocations  : v16@0:8  imp=0x7ff9035a2a7f
    - removeAllocation:  : v24@0:8@16  imp=0x7ff9035a26fc
    - removeAllocations:count:  : v32@0:8r^@16Q24  imp=0x7ff9035a20f1
    - requestResidency  : v16@0:8  imp=0x7ff9035a1c10
    - setCurrentGeneration:  : v24@0:8Q16  imp=0x7ff9035a1670
    - setExpiredGeneration:  : v24@0:8Q16  imp=0x7ff9035a169e
    - _commitAddedAllocations:count:removedAllocations:count:  : c48@0:8r^@16Q24r^@32Q40  imp=0x7ff9035a31a2
    - _commitAddedHeaps:count:removedHeaps:count:  : c48@0:8r^@16Q24r^@32Q40  imp=0x7ff9035a3661
    - _commitAddedResources:count:removedResources:count:  : c48@0:8r^@16Q24r^@32Q40  imp=0x7ff9035a34a3
    - initWithDevice:descriptor:args:argsSize:  : @48@0:8@16@24^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}32Q40  imp=0x7ff9035a16cc

## IOGPUMetalResource : _MTLResource

- address: 0x7ff94306bba8  ro: 0x7ff94039cd10
- instance size: 304  ivar start: 32  flags: 0x304
  ivar _res : {_IOGPUMetalResource="vendor"(?="reserved"[4Q])"info"{IOGPUResourceInfo="iosurface"^{__IOSurface}"resourceSize"b56"iosurfaceField"b8"resourceID"I}"sharedAllocationUniqueId"Q"cachedAllocationUniqueId"Q"gpuAddress"Q"device"@"IOGPUMetalDevice<MTLDevice>""label"@"NSString""globalTraceObjectID"Q"labelTraceID"Q"resourceRef"^{__IOGPUResource}"clientSharedRO"^{IOGPUClientSharedRO}"virtualAddress"^v"options"Q"storageMode"Q"cpuCacheMode"Q"responsibleProcess"i"purgeableState"Q"purgeableAllowed"c"heap"@"IOGPUMetalHeap""resource"@"IOGPUMetalResource""offset"Q"length"Q"pinned"c"labelLock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}"remoteStorageResource"@"IOGPUMetalResource"} @ 32 (size 232)
  ivar next : @"IOGPUMetalResource" @ 264 (size 8)
  ivar prev : @"IOGPUMetalResource" @ 272 (size 8)
  ivar uniqueId : Q @ 280 (size 8)
  ivar weakSelf : @"IOGPUMetalResource" @ 288 (size 8)
  ivar weakDevice : @"IOGPUMetalDevice<MTLDevice>" @ 296 (size 8)
  property resourceRef : T^{__IOGPUResource={__CFRuntimeBase=QAQ}^{__IOGPUDevice}^vQQIIQQ^{IOGPUClientSharedRO}QQQQ[0Q]},R
  property virtualAddress : T^v,R,N
  property gpuAddress : TQ,R,N
  property resourceID : TI,R,N
  property resourceSize : TQ,R,N
  property cpuCacheMode : TQ,R
  property storageMode : TQ,R
  property hazardTrackingMode : TQ,R
  property resourceOptions : TQ,R
  property unfilteredResourceOptions : TQ,R
  property allocatedSize : TQ,R
  property protectionOptions : TQ,R
  property heapOffset : TQ,R
  property weakDevice : T@"IOGPUMetalDevice<MTLDevice>",R,W,VweakDevice
  property responsibleProcess : Ti
  property allocationID : TQ,R
  property label : T@"NSString",C
  property device : T@"<MTLDevice>",R
  property heap : T@"<MTLHeap>",R
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (45):
    - dealloc  : v16@0:8  imp=0x7ff9035a93e9
    - .cxx_destruct  : v16@0:8  imp=0x7ff9035a9d7c
    - resourceOptions  : Q16@0:8  imp=0x7ff9035a8a76
    - isWriteComplete  : c16@0:8  imp=0x7ff9035a8b8f
    - allocatedSize  : Q16@0:8  imp=0x7ff9035a9cdd
    - allocationID  : Q16@0:8  imp=0x7ff9035a9d35
    - cpuCacheMode  : Q16@0:8  imp=0x7ff9035a8a4c
    - device  : @16@0:8  imp=0x7ff9035a956a
    - doesAliasAllResources:count:  : c32@0:8r^@16Q24  imp=0x7ff9035a9bb0
    - doesAliasAnyResources:count:  : c32@0:8r^@16Q24  imp=0x7ff9035a9c37
    - doesAliasResource:  : c24@0:8@16  imp=0x7ff9035a9b28
    - gpuAddress  : Q16@0:8  imp=0x7ff9035a9591
    - hazardTrackingMode  : Q16@0:8  imp=0x7ff9035a8ad0
    - heap  : @16@0:8  imp=0x7ff9035a9a63
    - heapOffset  : Q16@0:8  imp=0x7ff9035a9a78
    - isAliasable  : c16@0:8  imp=0x7ff9035a9aba
    - isComplete  : c16@0:8  imp=0x7ff9035a8b73
    - isPurgeable  : c16@0:8  imp=0x7ff9035a8b50
    - label  : @16@0:8  imp=0x7ff9035a8a32
    - makeAliasable  : v16@0:8  imp=0x7ff9035a9ad4
    - protectionOptions  : Q16@0:8  imp=0x7ff9035a95d0
    - responsibleProcess  : i16@0:8  imp=0x7ff9035a8b2a
    - setLabel:  : v24@0:8@16  imp=0x7ff9035a890c
    - setOwnerWithIdentity:  : i20@0:8I16  imp=0x7ff9035a9d47
    - setPurgeableState:  : Q24@0:8Q16  imp=0x7ff9035a95ef
    - setResponsibleProcess:  : v20@0:8i16  imp=0x7ff9035a8b16
    - storageMode  : Q16@0:8  imp=0x7ff9035a8a61
    - unfilteredResourceOptions  : Q16@0:8  imp=0x7ff9035a8abb
    - waitUntilComplete  : v16@0:8  imp=0x7ff9035a8bae
    - initWithResource:  : @24@0:8@16  imp=0x7ff9035a922d
    - virtualAddress  : ^v16@0:8  imp=0x7ff9035a957c
    - copyAnnotations  : ^{__CFArray=}16@0:8  imp=0x7ff9035a98fe
    - annotateResource:  : v24@0:8^{__CFDictionary=}16  imp=0x7ff9035a9858
    - copyAnnotationDictionary:obj_key_name:obj_dict:  : ^{__CFDictionary=}40@0:8Q16^{__CFString=}24^{__CFDictionary=}32  imp=0x7ff9035a96e6
    - initMemoryless:descriptor:  : @32@0:8@16@24  imp=0x7ff9035a9111
    - initStandinWithDevice:  : @24@0:8@16  imp=0x7ff9035a8bc6
    - initWithDevice:options:args:argsSize:  : @44@0:8@16Q24^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}32I40  imp=0x7ff9035a8cdf
    - initWithDevice:remoteStorageResource:options:args:argsSize:  : @52@0:8@16@24Q32^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}40I48  imp=0x7ff9035a8d09
    - releaseStrongDevice  : v16@0:8  imp=0x7ff9035a9d0b
    - resourceID  : I16@0:8  imp=0x7ff9035a95a3
    - resourceRef  : ^{__IOGPUResource={__CFRuntimeBase=QAQ}^{__IOGPUDevice}^vQQIIQQ^{IOGPUClientSharedRO}QQQQ[0Q]}16@0:8  imp=0x7ff9035a8b3e
    - resourceSize  : Q16@0:8  imp=0x7ff9035a95b4
    - retainedLabel  : @16@0:8  imp=0x7ff9035a89f1
    - weakDevice  : @16@0:8  imp=0x7ff9035a9d6b
    - _setLabel:  : v24@0:8@16  imp=0x7ff9035a88fa

## IOGPUMetalResourcePool : NSObject

- address: 0x7ff94306bbf8  ro: 0x7ff94039ceb0
- instance size: 92  ivar start: 8  flags: 0x0
  ivar _priv : {_IOGPUMetalResourcePoolPrivate="volatileQueue"{_IOGPUMetalResourceQueue="tqh_first"@"IOGPUMetalPooledResource""tqh_last"^@}"nonvolatileQueue"{_IOGPUMetalResourceQueue="tqh_first"@"IOGPUMetalPooledResource""tqh_last"^@}"lock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}"count"i} @ 8 (size 40)
  ivar _resourceClass : # @ 48 (size 8)
  ivar _device : @"IOGPUMetalDevice<MTLDevice>" @ 56 (size 8)
  ivar _resourceArgs : ^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}} @ 64 (size 8)
  ivar _resourceArgsSize : I @ 72 (size 4)
  ivar age_to_purge : Q @ 80 (size 8)
  ivar generation : I @ 88 (size 4)
  property resourceArgs : T^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}},R,V_resourceArgs
  property resourceArgsSize : TI,R,V_resourceArgsSize
  instance methods (9):
    - dealloc  : v16@0:8  imp=0x7ff9035a9f53
    - purge  : v16@0:8  imp=0x7ff9035aa06a
    - availableCount  : i16@0:8  imp=0x7ff9035a9fa2
    - initWithDevice:resourceClass:resourceArgs:resourceArgsSize:options:  : @52@0:8@16#24r^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}32I40@44  imp=0x7ff9035a9da9
    - purgeWithLock  : v16@0:8  imp=0x7ff9035a9fab
    - resourceArgs  : ^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}16@0:8  imp=0x7ff9035aa326
    - resourceArgsSize  : I16@0:8  imp=0x7ff9035aa330
    - setResourceArgs:resourceArgsSize:  : v28@0:8r^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}16I24  imp=0x7ff9035a9ebe
    - updateResourcePurgeability  : c16@0:8  imp=0x7ff9035aa1e7

## IOGPUMetalResourceStateCommandEncoder : IOGPUMetalCommandEncoder

- address: 0x7ff94306bc70  ro: 0x7ff94039cf40
- instance size: 120  ivar start: 120  flags: 0x0
  instance methods (5):
    - updateTextureMappings:mode:regions:mipLevels:slices:numRegions:  : v64@0:8@16Q24r^{?={?=QQQ}{?=QQQ}}32r^Q40r^Q48Q56  imp=0x7ff9035aa339
    - moveTextureMappingsFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:  : v136@0:8@16Q24Q32{?=QQQ}40{?=QQQ}64@88Q96Q104{?=QQQ}112  imp=0x7ff9035aa34b
    - updateTextureMapping:mode:indirectBuffer:indirectBufferOffset:  : v48@0:8@16Q24@32Q40  imp=0x7ff9035aa345
    - updateTextureMapping:mode:region:mipLevel:slice:  : v96@0:8@16Q24{?={?=QQQ}{?=QQQ}}32Q80Q88  imp=0x7ff9035aa33f
    - getType  : Q16@0:8  imp=0x7ff9035aa351

## IOGPUMetalTexture : IOGPUMetalResource

- address: 0x7ff94306bc98  ro: 0x7ff94039d640
- instance size: 513  ivar start: 304  flags: 0x0
  ivar _parentTexture : @"IOGPUMetalTexture" @ 304 (size 8)
  ivar _parentRelativeLevel : Q @ 312 (size 8)
  ivar _parentRelativeSlice : Q @ 320 (size 8)
  ivar _buffer : @"IOGPUMetalBuffer" @ 328 (size 8)
  ivar _swizzle : I @ 336 (size 4)
  ivar _writeSwizzleEnabled : c @ 340 (size 1)
  ivar _isCompressed : c @ 341 (size 1)
  ivar _primaryBuffer : @"IOGPUMetalBuffer" @ 344 (size 8)
  ivar _iosurface : ^{__IOSurface=} @ 352 (size 8)
  ivar _iosurfacePlane : Q @ 360 (size 8)
  ivar _textureType : Q @ 368 (size 8)
  ivar _pixelFormat : Q @ 376 (size 8)
  ivar _usage : Q @ 384 (size 8)
  ivar _rotation : Q @ 392 (size 8)
  ivar _width : Q @ 400 (size 8)
  ivar _height : Q @ 408 (size 8)
  ivar _depth : Q @ 416 (size 8)
  ivar _mipmapLevelCount : Q @ 424 (size 8)
  ivar _sampleCount : Q @ 432 (size 8)
  ivar _arrayLength : Q @ 440 (size 8)
  ivar _numFaces : Q @ 448 (size 8)
  ivar _shareable : c @ 456 (size 1)
  ivar _framebufferOnly : c @ 457 (size 1)
  ivar _isDrawable : c @ 458 (size 1)
  ivar _rootResourceIsSuballocatedBuffer : c @ 459 (size 1)
  ivar _primaryHeapIndex : s @ 460 (size 2)
  ivar _primaryBufferIndex : s @ 462 (size 2)
  ivar _primaryBufferOffset : Q @ 464 (size 8)
  ivar _length : Q @ 472 (size 8)
  ivar _bufferOffset : Q @ 480 (size 8)
  ivar _bufferBytesPerRow : Q @ 488 (size 8)
  ivar _pointer : ^v @ 496 (size 8)
  ivar _deallocator : @? @ 504 (size 8)
  ivar _allowGPUOptimizedContents : c @ 512 (size 1)
  property uniqueIdentifier : TQ,R
  property rootResource : T@"IOGPUMetalResource",R
  property parentTexture : T@"IOGPUMetalTexture",R
  property parentRelativeLevel : TQ,R,V_parentRelativeLevel
  property parentRelativeSlice : TQ,R,V_parentRelativeSlice
  property buffer : T@"IOGPUMetalBuffer",R
  property bufferOffset : TQ,R
  property bufferBytesPerRow : TQ,R
  property iosurface : T^{__IOSurface=},R,V_iosurface
  property iosurfacePlane : TQ,R,V_iosurfacePlane
  property allocatedSize : TQ,R
  property rotation : TQ,R,V_rotation
  property swizzle : T{?=CCCC},R
  property swizzleKey : TI,R
  property isCompressed : Tc,R,V_isCompressed
  property compressionFeedback : Tq,R,D
  property textureType : TQ,R,V_textureType
  property pixelFormat : TQ,R,V_pixelFormat
  property usage : TQ,R,V_usage
  property width : TQ,R,V_width
  property height : TQ,R,V_height
  property depth : TQ,R,V_depth
  property mipmapLevelCount : TQ,R,V_mipmapLevelCount
  property sampleCount : TQ,R,V_sampleCount
  property arrayLength : TQ,R,V_arrayLength
  property numFaces : TQ,R,V_numFaces
  property shareable : Tc,R,GisShareable,V_shareable
  property framebufferOnly : Tc,R,GisFramebufferOnly,V_framebufferOnly
  property isDrawable : Tc,R,V_isDrawable
  property rootResourceIsSuballocatedBuffer : Tc,R,V_rootResourceIsSuballocatedBuffer
  property allowGPUOptimizedContents : Tc,R,V_allowGPUOptimizedContents
  property gpuHandle : TQ,R,N
  property gpuResourceID : T{MTLResourceID=Q},R
  property remoteStorageTexture : T@"<MTLTexture>",R
  instance methods (65):
    - dealloc  : v16@0:8  imp=0x7ff9035aad71
    - description  : @16@0:8  imp=0x7ff9035aaaec
    - uniqueIdentifier  : Q16@0:8  imp=0x7ff9035acd83
    - swizzle  : {?=CCCC}16@0:8  imp=0x7ff9035acd8c
    - allocatedSize  : Q16@0:8  imp=0x7ff9035aabc1
    - allowGPUOptimizedContents  : c16@0:8  imp=0x7ff9035ad8dd
    - arrayLength  : Q16@0:8  imp=0x7ff9035ad888
    - buffer  : @16@0:8  imp=0x7ff9035aab50
    - bufferBytesPerRow  : Q16@0:8  imp=0x7ff9035ad66d
    - bufferOffset  : Q16@0:8  imp=0x7ff9035ad64a
    - compressionFeedback  : q16@0:8  imp=0x7ff9035ad72f
    - copyFromPixels:rowBytes:imageBytes:toSlice:mipmapLevel:origin:size:  : v104@0:8r^v16Q24Q32Q40Q48{?=QQQ}56{?=QQQ}80  imp=0x7ff9035ace1d
    - copyFromSlice:mipmapLevel:origin:size:toPixels:rowBytes:imageBytes:  : v104@0:8Q16Q24{?=QQQ}32{?=QQQ}56^v80Q88Q96  imp=0x7ff9035acdb0
    - depth  : Q16@0:8  imp=0x7ff9035ad855
    - didModifyData  : v16@0:8  imp=0x7ff9035ad644
    - formattedDescription:  : @24@0:8Q16  imp=0x7ff9035aa35c
    - getBytes:bytesPerRow:fromRegion:mipmapLevel:  : v88@0:8^v16Q24{?={?=QQQ}{?=QQQ}}32Q80  imp=0x7ff9035ace8a
    - gpuHandle  : Q16@0:8  imp=0x7ff9035ad737
    - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff9035ad749
    - hazardTrackingMode  : Q16@0:8  imp=0x7ff9035ad690
    - height  : Q16@0:8  imp=0x7ff9035ad844
    - iosurface  : ^{__IOSurface=}16@0:8  imp=0x7ff9035aad0d
    - iosurfacePlane  : Q16@0:8  imp=0x7ff9035ad7cd
    - isAliasable  : c16@0:8  imp=0x7ff9035aac0a
    - isCompressed  : c16@0:8  imp=0x7ff9035ad7ef
    - isDrawable  : c16@0:8  imp=0x7ff9035ad8bb
    - isFramebufferOnly  : c16@0:8  imp=0x7ff9035ad8aa
    - isShareable  : c16@0:8  imp=0x7ff9035aad32
    - isSparse  : c16@0:8  imp=0x7ff9035ad6f9
    - makeAliasable  : v16@0:8  imp=0x7ff9035aac58
    - mipmapLevelCount  : Q16@0:8  imp=0x7ff9035ad866
    - newRemoteTextureViewForDevice:  : @24@0:8@16  imp=0x7ff9035aad69
    - newSharedTextureHandle  : @16@0:8  imp=0x7ff9035aaca4
    - numFaces  : Q16@0:8  imp=0x7ff9035ad899
    - parentRelativeLevel  : Q16@0:8  imp=0x7ff9035ad7ab
    - parentRelativeSlice  : Q16@0:8  imp=0x7ff9035ad7bc
    - parentTexture  : @16@0:8  imp=0x7ff9035aab00
    - pixelFormat  : Q16@0:8  imp=0x7ff9035ad811
    - remoteStorageTexture  : @16@0:8  imp=0x7ff9035aad51
    - replaceRegion:mipmapLevel:withBytes:bytesPerRow:  : v88@0:8{?={?=QQQ}{?=QQQ}}16Q64r^v72Q80  imp=0x7ff9035aced3
    - rootResource  : @16@0:8  imp=0x7ff9035aaba0
    - rotation  : Q16@0:8  imp=0x7ff9035ad7de
    - sampleCount  : Q16@0:8  imp=0x7ff9035ad877
    - setOwnerWithIdentity:  : i20@0:8I16  imp=0x7ff9035ad75b
    - swizzleKey  : I16@0:8  imp=0x7ff9035acda0
    - textureType  : Q16@0:8  imp=0x7ff9035ad800
    - usage  : Q16@0:8  imp=0x7ff9035ad822
    - width  : Q16@0:8  imp=0x7ff9035ad833
    - copyAnnotations  : ^{__CFArray=}16@0:8  imp=0x7ff9035acf19
    - initWithBuffer:descriptor:offset:bytesPerRow:  : @48@0:8@16@24Q32Q40  imp=0x7ff9035ac790
    - initWithBuffer:descriptor:sysMemOffset:sysMemRowBytes:vidMemSize:vidMemRowBytes:args:argsSize:  : @76@0:8@16@24Q32Q40Q48Q56^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}64I72  imp=0x7ff9035ac753
    - initWithBuffer:descriptor:sysMemOffset:sysMemRowBytes:vidMemSize:vidMemRowBytes:args:argsSize:isStrideTexture:  : @80@0:8@16@24Q32Q40Q48Q56^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}64I72c76  imp=0x7ff9035ac287
    - initWithCompressedTexture:pixelFormat:textureType:level:slice:  : @56@0:8@16Q24Q32Q40Q48  imp=0x7ff9035abd1d
    - initWithDevice:descriptor:iosurface:plane:field:args:argsSize:  : @60@0:8@16@24^{__IOSurface=}32I40I44^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}48I56  imp=0x7ff9035ab5a7
    - initWithDevice:descriptor:sysMemPointer:sysMemSize:sysMemLength:sysMemRowBytes:args:argsSize:deallocator:  : @84@0:8@16@24^v32Q40Q48Q56^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}64I72@?76  imp=0x7ff9035ab2bd
    - initWithDevice:descriptor:sysMemSize:sysMemRowBytes:vidMemSize:vidMemRowBytes:args:argsSize:  : @76@0:8@16@24Q32Q40Q48Q56^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}64I72  imp=0x7ff9035ab036
    - initWithDevice:remoteStorageTexture:args:argsSize:  : @44@0:8@16@24^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}32I40  imp=0x7ff9035aad43
    - initWithHeap:resource:offset:length:device:descriptor:  : @64@0:8@16@24Q32Q40@48@56  imp=0x7ff9035aca52
    - initWithTexture:pixelFormat:  : @32@0:8@16Q24  imp=0x7ff9035abbfd
    - initWithTexture:pixelFormat:textureType:levels:slices:  : @72@0:8@16Q24Q32{_NSRange=QQ}40{_NSRange=QQ}56  imp=0x7ff9035abcab
    - initWithTexture:pixelFormat:textureType:levels:slices:swizzle:  : @76@0:8@16Q24Q32{_NSRange=QQ}40{_NSRange=QQ}56{?=CCCC}72  imp=0x7ff9035abda8
    - initWithTextureInternal:pixelFormat:textureType:levels:slices:swizzle:compressedView:  : @80@0:8@16Q24Q32{_NSRange=QQ}40{_NSRange=QQ}56{?=CCCC}72c76  imp=0x7ff9035abddc
    - rootResourceIsSuballocatedBuffer  : c16@0:8  imp=0x7ff9035ad8cc
    - _setLabel:  : v24@0:8@16  imp=0x7ff9035aaa89
    - initWithPrimaryBuffer:heapIndex:bufferIndex:bufferOffset:length:descriptor:sysMemRowBytes:vidMemSize:vidMemRowBytes:args:argsSize:  : @92@0:8@16s24s28Q32Q40@48Q56Q64Q72^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}80I88  imp=0x7ff9035accd3
  class methods (1):
    - initNewTextureDataWithDevice:descriptor:sysMemSize:sysMemRowBytes:vidMemSize:vidMemRowBytes:args:  : v72@0:8@16@24Q32Q40Q48Q56^{IOGPUNewResourceArgs={IOGPUNewResourceData=IISSSSCCCCIQQQII(?={?=QQQ(?=IQ)}{?=IIII[2Q]}{?=QQQ}{?=I})}}64  imp=0x7ff9035aaee3

## IOGPUMetalTextureLayout : NSObject

- address: 0x7ff94306bce8  ro: 0x7ff94039d6d0
- instance size: 8  ivar start: 8  flags: 0x0
  instance methods (1):
    - initWithDevice:descriptor:  : @32@0:8@16@24  imp=0x7ff9035ad8ee

## IOGPUMetalVisibleFunctionTable : IOGPUMetalBuffer

- address: 0x7ff94306b450  ro: 0x7ff940397138
- instance size: 368  ivar start: 368  flags: 0x0
  property globalBuffer : T@"<MTLBuffer>",&,N
  property globalBufferOffset : TQ,N
  property gpuHandle : TQ,R,N
  property gpuResourceID : T{MTLResourceID=Q},R
  property gpuAddress : TQ,R,N
  property resourceIndex : TQ,?,R,N
  property uniqueIdentifier : TQ,?,R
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
    - bufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff90359615e
    - globalBuffer  : @16@0:8  imp=0x7ff903596020
    - globalBufferOffset  : Q16@0:8  imp=0x7ff90359604d
    - gpuAddress  : Q16@0:8  imp=0x7ff903596146
    - gpuHandle  : Q16@0:8  imp=0x7ff903596122
    - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff903596134
    - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff90359607a
    - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff90359608f
    - setFunction:atIndex:  : v32@0:8@16Q24  imp=0x7ff9035960a4
    - setFunctions:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff9035960b9
    - setGlobalBuffer:  : v24@0:8@16  imp=0x7ff903596038
    - setGlobalBufferOffset:  : v24@0:8Q16  imp=0x7ff903596065
    - setValue:atIndex:  : v32@0:8Q16Q24  imp=0x7ff9035960f8
    - setValue:withRange:  : v40@0:8Q16{_NSRange=QQ}24  imp=0x7ff90359610d
    - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff9035960ce
    - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff9035960e3

## _IOGPUMetalMTLEvent : IOGPUMTLEvent

- address: 0x7ff94306b7e8  ro: 0x7ff94039baf8
- instance size: 76  ivar start: 48  flags: 0x0
  ivar _device : @"IOGPUMetalDevice<MTLDevice>" @ 48 (size 8)
  ivar _labelTraceID : Q @ 56 (size 8)
  ivar _label : @"NSString" @ 64 (size 8)
  ivar _labelLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 72 (size 4)
  property device : T@"<MTLDevice>",R,V_device
  property label : T@"NSString",C,D
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (7):
    - dealloc  : v16@0:8  imp=0x7ff9035a43b2
    - initWithDevice:  : @24@0:8@16  imp=0x7ff9035a431b
    - device  : @16@0:8  imp=0x7ff9035a4523
    - label  : @16@0:8  imp=0x7ff9035a444a
    - setLabel:  : v24@0:8@16  imp=0x7ff9035a4464
    - initWithDevice:options:  : @32@0:8@16Q24  imp=0x7ff9035a432f
    - retainedLabel  : @16@0:8  imp=0x7ff9035a440a

## _IOGPUMetalMTLLateEvalEvent : IOGPUMTLLateEvalEvent

- address: 0x7ff94327a5a0  ro: 0x7ff94039bd10
- instance size: 60  ivar start: 32  flags: 0x0
  ivar _device : @"IOGPUMetalDevice<MTLDevice>" @ 32 (size 8)
  ivar _labelTraceID : Q @ 40 (size 8)
  ivar _label : @"NSString" @ 48 (size 8)
  ivar _labelLock : {os_unfair_lock_s="_os_unfair_lock_opaque"I} @ 56 (size 4)
  property device : T@"<MTLDevice>",R,V_device
  property label : T@"NSString",C,D
  property signaledValue : TQ,D
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C
  instance methods (8):
    - dealloc  : v16@0:8  imp=0x7ff9035a45ad
    - initWithDevice:  : @24@0:8@16  imp=0x7ff9035a4534
    - device  : @16@0:8  imp=0x7ff9035a472c
    - label  : @16@0:8  imp=0x7ff9035a4645
    - newSharedEventHandle  : @16@0:8  imp=0x7ff9035a4724
    - notifyListener:atValue:block:  : v40@0:8@16Q24@?32  imp=0x7ff9035a471e
    - setLabel:  : v24@0:8@16  imp=0x7ff9035a465f
    - retainedLabel  : @16@0:8  imp=0x7ff9035a4605

# Protocols

## MTLAccelerationStructure
  required_instance (2):
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff9035bb4b8
      - size  : Q16@0:8  imp=0x7ff9035bb4c4
  property size : TQ,R,N
  property gpuResourceID : T{MTLResourceID=Q},R

## MTLAccelerationStructureSPI
  required_instance (6):
      - uniqueIdentifier  : Q16@0:8  imp=0x7ff9035bb4d8
      - accelerationStructureUniqueIdentifier  : Q16@0:8  imp=0x7ff9035bb4e4
      - buffer  : @16@0:8  imp=0x7ff9035bb4f0
      - bufferOffset  : Q16@0:8  imp=0x7ff9035bb4fc
      - gpuHandle  : Q16@0:8  imp=0x7ff9035bb508
      - resourceIndex  : Q16@0:8  imp=0x7ff9035bb514
  optional_instance (2):
      - descriptor  : @16@0:8  imp=0x7ff9035bd220
      - setDescriptor:  : v24@0:8@16  imp=0x7ff9035bd22c
  property uniqueIdentifier : TQ,R,N
  property accelerationStructureUniqueIdentifier : TQ,R,N
  property buffer : T@"<MTLBuffer>",R,N
  property bufferOffset : TQ,R,N
  property descriptor : T@"MTLAccelerationStructureDescriptor",?,&,N
  property resourceIndex : TQ,R,N
  property gpuHandle : TQ,R

## MTLAllocation
  required_instance (1):
      - allocatedSize  : Q16@0:8  imp=0x7ff9035bb528
  property allocatedSize : TQ,R

## MTLDevice
  required_instance (118):
      - name  : @16@0:8  imp=0x7ff9035bb540
      - maxBufferLength  : Q16@0:8  imp=0x7ff9035bb54c
      - newCommandQueue  : @16@0:8  imp=0x7ff9035bb558
      - newIndirectCommandBufferWithDescriptor:maxCommandCount:options:  : @40@0:8@16Q24Q32  imp=0x7ff9035bb564
      - newRenderPipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff9035bb570
      - supportsFamily:  : c24@0:8q16  imp=0x7ff9035bb57c
      - maxTransferRate  : Q16@0:8  imp=0x7ff9035bb588
      - newComputePipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff9035bb594
      - newDynamicLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ff9035bb5a0
      - newSharedTextureWithDescriptor:  : @24@0:8@16  imp=0x7ff9035bb5ac
      - accelerationStructureSizesWithDescriptor:  : {?=QQQ}24@0:8@16  imp=0x7ff9035bb5b8
      - architecture  : @16@0:8  imp=0x7ff9035bb5c4
      - areBarycentricCoordsSupported  : c16@0:8  imp=0x7ff9035bb5d0
      - areProgrammableSamplePositionsSupported  : c16@0:8  imp=0x7ff9035bb5dc
      - areRasterOrderGroupsSupported  : c16@0:8  imp=0x7ff9035bb5e8
      - argumentBuffersSupport  : Q16@0:8  imp=0x7ff9035bb5f4
      - counterSets  : @16@0:8  imp=0x7ff9035bb600
      - currentAllocatedSize  : Q16@0:8  imp=0x7ff9035bb60c
      - getDefaultSamplePositions:count:  : v32@0:8^{?=ff}16Q24  imp=0x7ff9035bb618
      - hasUnifiedMemory  : c16@0:8  imp=0x7ff9035bb624
      - heapAccelerationStructureSizeAndAlignWithDescriptor:  : {?=QQ}24@0:8@16  imp=0x7ff9035bb630
      - heapAccelerationStructureSizeAndAlignWithSize:  : {?=QQ}24@0:8Q16  imp=0x7ff9035bb63c
      - heapBufferSizeAndAlignWithLength:options:  : {?=QQ}32@0:8Q16Q24  imp=0x7ff9035bb648
      - heapTextureSizeAndAlignWithDescriptor:  : {?=QQ}24@0:8@16  imp=0x7ff9035bb654
      - isDepth24Stencil8PixelFormatSupported  : c16@0:8  imp=0x7ff9035bb660
      - isHeadless  : c16@0:8  imp=0x7ff9035bb66c
      - isLowPower  : c16@0:8  imp=0x7ff9035bb678
      - isRemovable  : c16@0:8  imp=0x7ff9035bb684
      - location  : Q16@0:8  imp=0x7ff9035bb690
      - locationNumber  : Q16@0:8  imp=0x7ff9035bb69c
      - maxArgumentBufferSamplerCount  : Q16@0:8  imp=0x7ff9035bb6a8
      - maxThreadgroupMemoryLength  : Q16@0:8  imp=0x7ff9035bb6b4
      - maxThreadsPerThreadgroup  : {?=QQQ}16@0:8  imp=0x7ff9035bb6c0
      - maximumConcurrentCompilationTaskCount  : Q16@0:8  imp=0x7ff9035bb6cc
      - minimumLinearTextureAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ff9035bb6d8
      - minimumTextureBufferAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ff9035bb6e4
      - newAccelerationStructureWithDescriptor:  : @24@0:8@16  imp=0x7ff9035bb6f0
      - newAccelerationStructureWithSize:  : @24@0:8Q16  imp=0x7ff9035bb6fc
      - newArgumentEncoderWithArguments:  : @24@0:8@16  imp=0x7ff9035bb708
      - newArgumentEncoderWithBufferBinding:  : @24@0:8@16  imp=0x7ff9035bb714
      - newBinaryArchiveWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff9035bb720
      - newBufferWithBytes:length:options:  : @40@0:8r^v16Q24Q32  imp=0x7ff9035bb72c
      - newBufferWithBytesNoCopy:length:options:deallocator:  : @48@0:8^v16Q24Q32@?40  imp=0x7ff9035bb738
      - newBufferWithLength:options:  : @32@0:8Q16Q24  imp=0x7ff9035bb744
      - newCommandQueueWithDescriptor:  : @24@0:8@16  imp=0x7ff9035bb750
      - newCommandQueueWithMaxCommandBufferCount:  : @24@0:8Q16  imp=0x7ff9035bb75c
      - newComputePipelineStateWithDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff9035bb768
      - newComputePipelineStateWithFunction:completionHandler:  : v32@0:8@16@?24  imp=0x7ff9035bb774
      - newComputePipelineStateWithFunction:error:  : @32@0:8@16^@24  imp=0x7ff9035bb780
      - newComputePipelineStateWithFunction:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff9035bb78c
      - newComputePipelineStateWithFunction:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff9035bb798
      - newCounterSampleBufferWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff9035bb7a4
      - newDefaultLibrary  : @16@0:8  imp=0x7ff9035bb7b0
      - newDefaultLibraryWithBundle:error:  : @32@0:8@16^@24  imp=0x7ff9035bb7bc
      - newDepthStencilStateWithDescriptor:  : @24@0:8@16  imp=0x7ff9035bb7c8
      - newDynamicLibrary:error:  : @32@0:8@16^@24  imp=0x7ff9035bb7d4
      - newEvent  : @16@0:8  imp=0x7ff9035bb7e0
      - newFence  : @16@0:8  imp=0x7ff9035bb7ec
      - newHeapWithDescriptor:  : @24@0:8@16  imp=0x7ff9035bb7f8
      - newIOCommandQueueWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff9035bb804
      - newIOFileHandleWithURL:compressionMethod:error:  : @40@0:8@16q24^@32  imp=0x7ff9035bb810
      - newIOFileHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ff9035bb81c
      - newIOHandleWithURL:compressionMethod:error:  : @40@0:8@16q24^@32  imp=0x7ff9035bb828
      - newIOHandleWithURL:error:  : @32@0:8@16^@24  imp=0x7ff9035bb834
      - newLibraryWithData:error:  : @32@0:8@16^@24  imp=0x7ff9035bb840
      - newLibraryWithFile:error:  : @32@0:8@16^@24  imp=0x7ff9035bb84c
      - newLibraryWithSource:options:completionHandler:  : v40@0:8@16@24@?32  imp=0x7ff9035bb858
      - newLibraryWithSource:options:error:  : @40@0:8@16@24^@32  imp=0x7ff9035bb864
      - newLibraryWithStitchedDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff9035bb870
      - newLibraryWithStitchedDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff9035bb87c
      - newLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ff9035bb888
      - newLogStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff9035bb894
      - newRasterizationRateMapWithDescriptor:  : @24@0:8@16  imp=0x7ff9035bb8a0
      - newRenderPipelineStateWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff9035bb8ac
      - newRenderPipelineStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff9035bb8b8
      - newRenderPipelineStateWithDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff9035bb8c4
      - newRenderPipelineStateWithMeshDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff9035bb8d0
      - newRenderPipelineStateWithMeshDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff9035bb8dc
      - newRenderPipelineStateWithTileDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff9035bb8e8
      - newRenderPipelineStateWithTileDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff9035bb8f4
      - newResidencySetWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff9035bb900
      - newSamplerStateWithDescriptor:  : @24@0:8@16  imp=0x7ff9035bb90c
      - newSharedEvent  : @16@0:8  imp=0x7ff9035bb918
      - newSharedEventWithHandle:  : @24@0:8@16  imp=0x7ff9035bb924
      - newSharedTextureWithHandle:  : @24@0:8@16  imp=0x7ff9035bb930
      - newTextureWithDescriptor:  : @24@0:8@16  imp=0x7ff9035bb93c
      - newTextureWithDescriptor:iosurface:plane:  : @40@0:8@16^{__IOSurface=}24Q32  imp=0x7ff9035bb948
      - peerCount  : I16@0:8  imp=0x7ff9035bb954
      - peerGroupID  : Q16@0:8  imp=0x7ff9035bb960
      - peerIndex  : I16@0:8  imp=0x7ff9035bb96c
      - readWriteTextureSupport  : Q16@0:8  imp=0x7ff9035bb978
      - recommendedMaxWorkingSetSize  : Q16@0:8  imp=0x7ff9035bb984
      - registryID  : Q16@0:8  imp=0x7ff9035bb990
      - sampleTimestamps:gpuTimestamp:  : v32@0:8^Q16^Q24  imp=0x7ff9035bb99c
      - setShouldMaximizeConcurrentCompilation:  : v20@0:8c16  imp=0x7ff9035bb9a8
      - shouldMaximizeConcurrentCompilation  : c16@0:8  imp=0x7ff9035bb9b4
      - sparseTileSizeInBytes  : Q16@0:8  imp=0x7ff9035bb9c0
      - sparseTileSizeInBytesForSparsePageSize:  : Q24@0:8q16  imp=0x7ff9035bb9cc
      - sparseTileSizeWithTextureType:pixelFormat:sampleCount:  : {?=QQQ}40@0:8Q16Q24Q32  imp=0x7ff9035bb9d8
      - sparseTileSizeWithTextureType:pixelFormat:sampleCount:sparsePageSize:  : {?=QQQ}48@0:8Q16Q24Q32q40  imp=0x7ff9035bb9e4
      - supports32BitFloatFiltering  : c16@0:8  imp=0x7ff9035bb9f0
      - supports32BitMSAA  : c16@0:8  imp=0x7ff9035bb9fc
      - supportsBCTextureCompression  : c16@0:8  imp=0x7ff9035bba08
      - supportsCounterSampling:  : c24@0:8Q16  imp=0x7ff9035bba14
      - supportsDynamicLibraries  : c16@0:8  imp=0x7ff9035bba20
      - supportsFeatureSet:  : c24@0:8Q16  imp=0x7ff9035bba2c
      - supportsFunctionPointers  : c16@0:8  imp=0x7ff9035bba38
      - supportsFunctionPointersFromRender  : c16@0:8  imp=0x7ff9035bba44
      - supportsPrimitiveMotionBlur  : c16@0:8  imp=0x7ff9035bba50
      - supportsPullModelInterpolation  : c16@0:8  imp=0x7ff9035bba5c
      - supportsQueryTextureLOD  : c16@0:8  imp=0x7ff9035bba68
      - supportsRasterizationRateMapWithLayerCount:  : c24@0:8Q16  imp=0x7ff9035bba74
      - supportsRaytracing  : c16@0:8  imp=0x7ff9035bba80
      - supportsRaytracingFromRender  : c16@0:8  imp=0x7ff9035bba8c
      - supportsRenderDynamicLibraries  : c16@0:8  imp=0x7ff9035bba98
      - supportsShaderBarycentricCoordinates  : c16@0:8  imp=0x7ff9035bbaa4
      - supportsTextureSampleCount:  : c24@0:8Q16  imp=0x7ff9035bbab0
      - supportsVertexAmplificationCount:  : c24@0:8Q16  imp=0x7ff9035bbabc
  optional_instance (2):
      - convertSparsePixelRegions:toTileRegions:withTileSize:alignmentMode:numRegions:  : v72@0:8r^{?={?=QQQ}{?=QQQ}}16^{?={?=QQQ}{?=QQQ}}24{?=QQQ}32Q56Q64  imp=0x7ff9035bd240
      - convertSparseTileRegions:toPixelRegions:withTileSize:numRegions:  : v64@0:8r^{?={?=QQQ}{?=QQQ}}16^{?={?=QQQ}{?=QQQ}}24{?=QQQ}32Q56  imp=0x7ff9035bd24c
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
      - vendorName  : @16@0:8  imp=0x7ff9035bbad0
      - GPUBVHBuilder  : @16@0:8  imp=0x7ff9035bbadc
      - isBCTextureCompressionSupported  : c16@0:8  imp=0x7ff9035bbae8
      - maxTileSamplers  : Q16@0:8  imp=0x7ff9035bbaf4
      - minConstantBufferAlignmentBytes  : Q16@0:8  imp=0x7ff9035bbb00
      - newDynamicLibraryFromURL:error:  : @32@0:8@16^@24  imp=0x7ff9035bbb0c
      - supportsBGR10A2  : c16@0:8  imp=0x7ff9035bbb18
      - supportsInvariantVertexPosition  : c16@0:8  imp=0x7ff9035bbb24
      - supportsMemorylessRenderTargets  : c16@0:8  imp=0x7ff9035bbb30
      - supportsStreamingCodecSignaling  : c16@0:8  imp=0x7ff9035bbb3c
      - supportsViewportAndScissorArray  : c16@0:8  imp=0x7ff9035bbb48
      - acceleratorPort  : I16@0:8  imp=0x7ff9035bbb54
      - defaultTextureWriteRoundingMode  : q16@0:8  imp=0x7ff9035bbb60
      - maxInterpolants  : Q16@0:8  imp=0x7ff9035bbb6c
      - maxTileTextures  : Q16@0:8  imp=0x7ff9035bbb78
      - newDynamicLibraryWithURL:error:  : @32@0:8@16^@24  imp=0x7ff9035bbb84
      - supportsBufferWithAddressRanges  : c16@0:8  imp=0x7ff9035bbb90
      - supportsIndirectDrawAndDispatch  : c16@0:8  imp=0x7ff9035bbb9c
      - supportsLargeFramebufferConfigs  : c16@0:8  imp=0x7ff9035bbba8
      - supportsTextureOutOfBoundsReads  : c16@0:8  imp=0x7ff9035bbbb4
      - supportsWritableArrayOfTextures  : c16@0:8  imp=0x7ff9035bbbc0
      - _deviceWrapper  : @16@0:8  imp=0x7ff9035bbbcc
      - _registerInterestNotification  : c16@0:8  imp=0x7ff9035bbbd8
      - _removeRequested  : v16@0:8  imp=0x7ff9035bbbe4
      - _setDeviceWrapper:  : v24@0:8@16  imp=0x7ff9035bbbf0
      - _wasRemoved  : v16@0:8  imp=0x7ff9035bbbfc
      - allowLibrariesFromOtherPlatforms  : v16@0:8  imp=0x7ff9035bbc08
      - areGPUAssertionsEnabled  : c16@0:8  imp=0x7ff9035bbc14
      - areWritableHeapsEnabled  : c16@0:8  imp=0x7ff9035bbc20
      - bufferRobustnessSupport  : Q16@0:8  imp=0x7ff9035bbc2c
      - commandBufferErrorOptions  : Q16@0:8  imp=0x7ff9035bbc38
      - commandQueueLimit  : Q16@0:8  imp=0x7ff9035bbc44
      - compilerPropagatesThreadPriority:  : v20@0:8B16  imp=0x7ff9035bbc50
      - currentCommandQueueCount  : Q16@0:8  imp=0x7ff9035bbc5c
      - currentPerformanceState  : q16@0:8  imp=0x7ff9035bbc68
      - dedicatedMemorySize  : Q16@0:8  imp=0x7ff9035bbc74
      - deserializeInstanceAccelerationStructure:fromBytes:primitiveAccelerationStructures:withDescriptor:  : v48@0:8@16r^v24@32@40  imp=0x7ff9035bbc80
      - deserializeInstanceAccelerationStructureFromBytes:primitiveAccelerationStructures:withDescriptor:  : @40@0:8^v16@24@32  imp=0x7ff9035bbc8c
      - deserializePrimitiveAccelerationStructure:fromBytes:withDescriptor:  : v40@0:8@16r^v24@32  imp=0x7ff9035bbc98
      - deserializePrimitiveAccelerationStructureFromBytes:withDescriptor:  : @32@0:8^v16@24  imp=0x7ff9035bbca4
      - deviceCreationFlags  : Q16@0:8  imp=0x7ff9035bbcb0
      - deviceLinearReadOnlyTextureAlignmentBytes  : Q16@0:8  imp=0x7ff9035bbcbc
      - deviceLinearTextureAlignmentBytes  : Q16@0:8  imp=0x7ff9035bbcc8
      - deviceOrFeatureProfileSupportsFeatureSet:  : c24@0:8Q16  imp=0x7ff9035bbcd4
      - deviceSupportsFeatureSet:  : c24@0:8Q16  imp=0x7ff9035bbce0
      - doubleFPConfig  : Q16@0:8  imp=0x7ff9035bbcec
      - familyName  : @16@0:8  imp=0x7ff9035bbcf8
      - featureProfile  : Q16@0:8  imp=0x7ff9035bbd04
      - getCompilerConnectionManager:  : ^{MTLCompilerConnectionManager=}20@0:8i16  imp=0x7ff9035bbd10
      - getMostCompatibleArchitecture:  : @24@0:8@16  imp=0x7ff9035bbd1c
      - halfFPConfig  : Q16@0:8  imp=0x7ff9035bbd28
      - indirectArgumentBufferCapabilities  : {IndirectArgumentBufferCapabilities=b1b1b1b29}16@0:8  imp=0x7ff9035bbd34
      - iosurfaceReadOnlyTextureAlignmentBytes  : Q16@0:8  imp=0x7ff9035bbd40
      - iosurfaceTextureAlignmentBytes  : Q16@0:8  imp=0x7ff9035bbd4c
      - isAnisoSampleFixSupported  : c16@0:8  imp=0x7ff9035bbd58
      - isCompatibleWithAccelerationStructure:  : c24@0:8{?=II}16  imp=0x7ff9035bbd64
      - isFixedLinePointFillDepthGradientSupported  : c16@0:8  imp=0x7ff9035bbd70
      - isFloat32FilteringSupported  : c16@0:8  imp=0x7ff9035bbd7c
      - isLargeMRTSupported  : c16@0:8  imp=0x7ff9035bbd88
      - isMagicMipmapSupported  : c16@0:8  imp=0x7ff9035bbd94
      - isMsaa32bSupported  : c16@0:8  imp=0x7ff9035bbda0
      - isPlacementHeapSupported  : c16@0:8  imp=0x7ff9035bbdac
      - isRTZRoundingSupported  : c16@0:8  imp=0x7ff9035bbdb8
      - isVendorSliceCompatibleWithDeploymentTarget:platform:sdkVersion:compilerPluginVersion:  : c32@0:8I16I20I24I28  imp=0x7ff9035bbdc4
      - latestSupportedGenericBVHVersion  : Q16@0:8  imp=0x7ff9035bbdd0
      - libraryCacheStats  : {?=II}16@0:8  imp=0x7ff9035bbddc
      - limits  : r^{?=IIIIIIIIIIIIIIIIIIIIIIIIIIffIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIQ}16@0:8  imp=0x7ff9035bbde8
      - linearTextureAlignmentBytes  : Q16@0:8  imp=0x7ff9035bbdf4
      - linearTextureArrayAlignmentBytes  : Q16@0:8  imp=0x7ff9035bbe00
      - linearTextureArrayAlignmentSlice  : Q16@0:8  imp=0x7ff9035bbe0c
      - loadDynamicLibrariesForComputeDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff9035bbe18
      - loadDynamicLibrariesForComputeDescriptor:options:error:  : @40@0:8@16Q24^@32  imp=0x7ff9035bbe24
      - loadDynamicLibrariesForFunction:insertLibraries:error:  : @40@0:8@16@24^@32  imp=0x7ff9035bbe30
      - loadDynamicLibrariesForFunction:insertLibraries:options:error:  : @48@0:8@16@24Q32^@40  imp=0x7ff9035bbe3c
      - maxAccelerationStructureLevels  : Q16@0:8  imp=0x7ff9035bbe48
      - maxAccelerationStructureTraversalDepth  : Q16@0:8  imp=0x7ff9035bbe54
      - maxColorAttachments  : Q16@0:8  imp=0x7ff9035bbe60
      - maxComputeAttributes  : Q16@0:8  imp=0x7ff9035bbe6c
      - maxComputeBuffers  : Q16@0:8  imp=0x7ff9035bbe78
      - maxComputeInlineDataSize  : Q16@0:8  imp=0x7ff9035bbe84
      - maxComputeLocalMemorySizes  : Q16@0:8  imp=0x7ff9035bbe90
      - maxComputeSamplers  : Q16@0:8  imp=0x7ff9035bbe9c
      - maxComputeTextures  : Q16@0:8  imp=0x7ff9035bbea8
      - maxComputeThreadgroupMemory  : Q16@0:8  imp=0x7ff9035bbeb4
      - maxComputeThreadgroupMemoryAlignmentBytes  : Q16@0:8  imp=0x7ff9035bbec0
      - maxConcurrentExecutingCompilationTasks  : Q16@0:8  imp=0x7ff9035bbecc
      - maxConstantBufferArguments  : Q16@0:8  imp=0x7ff9035bbed8
      - maxCustomSamplePositions  : Q16@0:8  imp=0x7ff9035bbee4
      - maxFenceInstances  : Q16@0:8  imp=0x7ff9035bbef0
      - maxFragmentBuffers  : Q16@0:8  imp=0x7ff9035bbefc
      - maxFragmentInlineDataSize  : Q16@0:8  imp=0x7ff9035bbf08
      - maxFragmentSamplers  : Q16@0:8  imp=0x7ff9035bbf14
      - maxFragmentTextures  : Q16@0:8  imp=0x7ff9035bbf20
      - maxFramebufferStorageBits  : Q16@0:8  imp=0x7ff9035bbf2c
      - maxFunctionConstantIndices  : Q16@0:8  imp=0x7ff9035bbf38
      - maxIOCommandsInFlight  : Q16@0:8  imp=0x7ff9035bbf44
      - maxIndirectBuffers  : Q16@0:8  imp=0x7ff9035bbf50
      - maxIndirectSamplers  : Q16@0:8  imp=0x7ff9035bbf5c
      - maxIndirectSamplersPerDevice  : Q16@0:8  imp=0x7ff9035bbf68
      - maxIndirectTextures  : Q16@0:8  imp=0x7ff9035bbf74
      - maxInterpolatedComponents  : Q16@0:8  imp=0x7ff9035bbf80
      - maxLineWidth  : f16@0:8  imp=0x7ff9035bbf8c
      - maxPointSize  : f16@0:8  imp=0x7ff9035bbf98
      - maxPredicatedNestingDepth  : Q16@0:8  imp=0x7ff9035bbfa4
      - maxRasterizationRateLayerCount  : Q16@0:8  imp=0x7ff9035bbfb0
      - maxTessellationFactor  : Q16@0:8  imp=0x7ff9035bbfbc
      - maxTextureBufferWidth  : Q16@0:8  imp=0x7ff9035bbfc8
      - maxTextureDepth3D  : Q16@0:8  imp=0x7ff9035bbfd4
      - maxTextureDimensionCube  : Q16@0:8  imp=0x7ff9035bbfe0
      - maxTextureHeight2D  : Q16@0:8  imp=0x7ff9035bbfec
      - maxTextureHeight3D  : Q16@0:8  imp=0x7ff9035bbff8
      - maxTextureLayers  : Q16@0:8  imp=0x7ff9035bc004
      - maxTextureWidth1D  : Q16@0:8  imp=0x7ff9035bc010
      - maxTextureWidth2D  : Q16@0:8  imp=0x7ff9035bc01c
      - maxTextureWidth3D  : Q16@0:8  imp=0x7ff9035bc028
      - maxTileBuffers  : Q16@0:8  imp=0x7ff9035bc034
      - maxTileInlineDataSize  : Q16@0:8  imp=0x7ff9035bc040
      - maxTotalComputeThreadsPerThreadgroup  : Q16@0:8  imp=0x7ff9035bc04c
      - maxVertexAmplificationCount  : Q16@0:8  imp=0x7ff9035bc058
      - maxVertexAmplificationFactor  : Q16@0:8  imp=0x7ff9035bc064
      - maxVertexAttributes  : Q16@0:8  imp=0x7ff9035bc070
      - maxVertexBuffers  : Q16@0:8  imp=0x7ff9035bc07c
      - maxVertexInlineDataSize  : Q16@0:8  imp=0x7ff9035bc088
      - maxVertexSamplers  : Q16@0:8  imp=0x7ff9035bc094
      - maxVertexTextures  : Q16@0:8  imp=0x7ff9035bc0a0
      - maxViewportCount  : Q16@0:8  imp=0x7ff9035bc0ac
      - maxVisibilityQueryOffset  : Q16@0:8  imp=0x7ff9035bc0b8
      - metalAssertionsEnabled  : c16@0:8  imp=0x7ff9035bc0c4
      - minBufferNoCopyAlignmentBytes  : Q16@0:8  imp=0x7ff9035bc0d0
      - minLinearTextureAlignmentForPixelFormat:  : Q24@0:8Q16  imp=0x7ff9035bc0dc
      - minLinearTextureBaseAddressAlignmentForDescriptor:  : Q24@0:8@16  imp=0x7ff9035bc0e8
      - minLinearTexturePitchAlignmentForDescriptor:mustMatchExactly:  : Q32@0:8@16^Q24  imp=0x7ff9035bc0f4
      - minTilePixels  : Q16@0:8  imp=0x7ff9035bc100
      - motionEstimatorCapabilities  : @16@0:8  imp=0x7ff9035bc10c
      - newAccelerationStructureWithBuffer:offset:  : @32@0:8@16Q24  imp=0x7ff9035bc118
      - newAccelerationStructureWithBuffer:offset:resourceIndex:  : @40@0:8@16Q24Q32  imp=0x7ff9035bc124
      - newAccelerationStructureWithSize:resourceIndex:  : @32@0:8Q16Q24  imp=0x7ff9035bc130
      - newAccelerationStructureWithSize:withDescriptor:  : @32@0:8Q16@24  imp=0x7ff9035bc13c
      - newArgumentEncoderWithLayout:  : @24@0:8@16  imp=0x7ff9035bc148
      - newBinaryArchiveWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff9035bc154
      - newBinaryLibraryWithOptions:url:error:  : @40@0:8Q16@24^@32  imp=0x7ff9035bc160
      - newCommandQueueWithDescriptor:  : @24@0:8@16  imp=0x7ff9035bc16c
      - newDynamicLibrary:computeDescriptor:error:  : @40@0:8@16@24^@32  imp=0x7ff9035bc178
      - newDynamicLibrary:error:  : @32@0:8@16^@24  imp=0x7ff9035bc184
      - newDynamicLibraryWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff9035bc190
      - newDynamicLibraryWithURL:options:error:  : @40@0:8@16Q24^@32  imp=0x7ff9035bc19c
      - newEventWithOptions:  : @24@0:8q16  imp=0x7ff9035bc1a8
      - newIndirectArgumentBufferLayoutWithStructType:  : @24@0:8@16  imp=0x7ff9035bc1b4
      - newIndirectCommandBufferWithDescriptor:maxCount:options:  : @40@0:8@16Q24Q32  imp=0x7ff9035bc1c0
      - newIndirectComputeCommandEncoderWithBuffer:  : @24@0:8@16  imp=0x7ff9035bc1cc
      - newIndirectRenderCommandEncoderWithBuffer:  : @24@0:8@16  imp=0x7ff9035bc1d8
      - newIntersectionFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff9035bc1e4
      - newPerformanceStateAssertion:error:  : @32@0:8q16^@24  imp=0x7ff9035bc1f0
      - newPrecompiledComputePipelineStateWithDescriptor:options:pipelineCache:completionHandler:  : v48@0:8@16Q24@32@?40  imp=0x7ff9035bc1fc
      - newPrecompiledRenderPipelineStateWithDescriptor:options:pipelineCache:completionHandler:  : v48@0:8@16Q24@32@?40  imp=0x7ff9035bc208
      - newProfileWithExecutionSize:  : @24@0:8Q16  imp=0x7ff9035bc214
      - newRasterizationRateMapWithDescriptor:  : @24@0:8@16  imp=0x7ff9035bc220
      - newRenderPipelineStateWithMeshDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff9035bc22c
      - newRenderPipelineStateWithMeshDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff9035bc238
      - newRenderPipelineStateWithMeshDescriptor:options:completionHandler:  : v40@0:8@16Q24@?32  imp=0x7ff9035bc244
      - newRenderPipelineStateWithMeshDescriptor:options:reflection:error:  : @48@0:8@16Q24^@32^@40  imp=0x7ff9035bc250
      - newSharedEventWithMachPort:  : @20@0:8I16  imp=0x7ff9035bc25c
      - newSharedEventWithOptions:  : @24@0:8q16  imp=0x7ff9035bc268
      - newTextureWithDescriptor:iosurface:plane:  : @40@0:8@16^{__IOSurface=}24Q32  imp=0x7ff9035bc274
      - newTextureWithDescriptor:iosurface:plane:slice:  : @48@0:8@16^{__IOSurface=}24Q32Q40  imp=0x7ff9035bc280
      - newTextureWithSurface:buffer:  : @32@0:8Q16Q24  imp=0x7ff9035bc28c
      - newTiledTextureWithBytesNoCopy:length:deallocator:descriptor:offset:bytesPerRow:  : @64@0:8^v16Q24@?32@40Q48Q56  imp=0x7ff9035bc298
      - newTiledTextureWithBytesNoCopy:length:descriptor:offset:bytesPerRow:  : @56@0:8^v16Q24@32Q40Q48  imp=0x7ff9035bc2a4
      - newVisibleFunctionTableWithDescriptor:  : @24@0:8@16  imp=0x7ff9035bc2b0
      - pipelineCacheStats  : {?=II}16@0:8  imp=0x7ff9035bc2bc
      - pluginData  : @16@0:8  imp=0x7ff9035bc2c8
      - productName  : @16@0:8  imp=0x7ff9035bc2d4
      - requiredLinearTextureBytesPerRowForDescriptor:  : Q24@0:8@16  imp=0x7ff9035bc2e0
      - requiresBFloat16Emulation  : c16@0:8  imp=0x7ff9035bc2ec
      - requiresMeshShaderEmulation  : c16@0:8  imp=0x7ff9035bc2f8
      - requiresRaytracingEmulation  : c16@0:8  imp=0x7ff9035bc304
      - samplerReductionModeSupport  : Q16@0:8  imp=0x7ff9035bc310
      - setCommandBufferErrorOptions:  : v24@0:8Q16  imp=0x7ff9035bc31c
      - setCompilerProcessesCount:  : c20@0:8i16  imp=0x7ff9035bc328
      - setGPUAssertionsEnabled:  : v20@0:8c16  imp=0x7ff9035bc334
      - setMetalAssertionsEnabled:  : v20@0:8c16  imp=0x7ff9035bc340
      - setPluginData:  : v24@0:8@16  imp=0x7ff9035bc34c
      - setWritableHeapsEnabled:  : v20@0:8c16  imp=0x7ff9035bc358
      - sharedMemorySize  : Q16@0:8  imp=0x7ff9035bc364
      - singleFPConfig  : Q16@0:8  imp=0x7ff9035bc370
      - supportPriorityBand  : c16@0:8  imp=0x7ff9035bc37c
      - supports2DLinearTexArraySPI  : c16@0:8  imp=0x7ff9035bc388
      - supports32BitFloatFiltering  : c16@0:8  imp=0x7ff9035bc394
      - supports32BitMSAA  : c16@0:8  imp=0x7ff9035bc3a0
      - supports32bpcMSAATextures  : c16@0:8  imp=0x7ff9035bc3ac
      - supports3DASTCTextures  : c16@0:8  imp=0x7ff9035bc3b8
      - supports3DBCTextures  : c16@0:8  imp=0x7ff9035bc3c4
      - supportsASTCHDRTextureCompression  : c16@0:8  imp=0x7ff9035bc3d0
      - supportsASTCTextureCompression  : c16@0:8  imp=0x7ff9035bc3dc
      - supportsAlphaYUVFormats  : c16@0:8  imp=0x7ff9035bc3e8
      - supportsAnisoSampleFix  : c16@0:8  imp=0x7ff9035bc3f4
      - supportsArgumentBuffers  : c16@0:8  imp=0x7ff9035bc400
      - supportsArgumentBuffersTier2  : c16@0:8  imp=0x7ff9035bc40c
      - supportsArrayOfSamplers  : c16@0:8  imp=0x7ff9035bc418
      - supportsArrayOfTextures  : c16@0:8  imp=0x7ff9035bc424
      - supportsAtomicFloat  : c16@0:8  imp=0x7ff9035bc430
      - supportsAtomicUlongVoidMinMax  : c16@0:8  imp=0x7ff9035bc43c
      - supportsBCTextureCompression  : c16@0:8  imp=0x7ff9035bc448
      - supportsBaseVertexInstanceDrawing  : c16@0:8  imp=0x7ff9035bc454
      - supportsBfloat16Buffers  : c16@0:8  imp=0x7ff9035bc460
      - supportsBfloat16Format  : c16@0:8  imp=0x7ff9035bc46c
      - supportsBinaryArchives  : c16@0:8  imp=0x7ff9035bc478
      - supportsBinaryLibraries  : c16@0:8  imp=0x7ff9035bc484
      - supportsBlackOrWhiteSamplerBorderColors  : c16@0:8  imp=0x7ff9035bc490
      - supportsBufferBoundsChecking  : c16@0:8  imp=0x7ff9035bc49c
      - supportsBufferPrefetchStatistics  : c16@0:8  imp=0x7ff9035bc4a8
      - supportsBufferWithIOSurface  : c16@0:8  imp=0x7ff9035bc4b4
      - supportsBufferlessClientStorageTexture  : c16@0:8  imp=0x7ff9035bc4c0
      - supportsCMPIndirectCommandBuffers  : c16@0:8  imp=0x7ff9035bc4cc
      - supportsColorSpaceConversionMatrixSelection  : c16@0:8  imp=0x7ff9035bc4d8
      - supportsCombinedMSAAStoreAndResolveAction  : c16@0:8  imp=0x7ff9035bc4e4
      - supportsCommandBufferJump  : c16@0:8  imp=0x7ff9035bc4f0
      - supportsCompressedTextureViewSPI  : c16@0:8  imp=0x7ff9035bc4fc
      - supportsComputeCompressedTextureWrite  : c16@0:8  imp=0x7ff9035bc508
      - supportsComputeMemoryBarrier  : c16@0:8  imp=0x7ff9035bc514
      - supportsConcurrentComputeDispatch  : c16@0:8  imp=0x7ff9035bc520
      - supportsConditionalLoadStore  : c16@0:8  imp=0x7ff9035bc52c
      - supportsCountingOcclusionQuery  : c16@0:8  imp=0x7ff9035bc538
      - supportsCustomBorderColor  : c16@0:8  imp=0x7ff9035bc544
      - supportsDeadlineProfile  : c16@0:8  imp=0x7ff9035bc550
      - supportsDepthClipMode  : c16@0:8  imp=0x7ff9035bc55c
      - supportsDepthClipModeClampExtended  : c16@0:8  imp=0x7ff9035bc568
      - supportsDeviceCoherency  : c16@0:8  imp=0x7ff9035bc574
      - supportsDevicePartitioning  : c16@0:8  imp=0x7ff9035bc580
      - supportsDynamicAttributeStride  : c16@0:8  imp=0x7ff9035bc58c
      - supportsDynamicControlPointCount  : c16@0:8  imp=0x7ff9035bc598
      - supportsDynamicLibraries  : c16@0:8  imp=0x7ff9035bc5a4
      - supportsExplicitVisibilityGroups  : c16@0:8  imp=0x7ff9035bc5b0
      - supportsExtendedSamplerLODBiasRange  : c16@0:8  imp=0x7ff9035bc5bc
      - supportsExtendedVertexFormats  : c16@0:8  imp=0x7ff9035bc5c8
      - supportsExtendedXR10Formats  : c16@0:8  imp=0x7ff9035bc5d4
      - supportsExtendedYUVFormats  : c16@0:8  imp=0x7ff9035bc5e0
      - supportsFP32TessFactors  : c16@0:8  imp=0x7ff9035bc5ec
      - supportsFastMathInfNaNPropagation  : c16@0:8  imp=0x7ff9035bc5f8
      - supportsFillTexture  : c16@0:8  imp=0x7ff9035bc604
      - supportsFixedLinePointFillDepthGradient  : c16@0:8  imp=0x7ff9035bc610
      - supportsFloat16BCubicFiltering  : c16@0:8  imp=0x7ff9035bc61c
      - supportsFloat16InfNanFiltering  : c16@0:8  imp=0x7ff9035bc628
      - supportsForceSeamsOnCubemaps  : c16@0:8  imp=0x7ff9035bc634
      - supportsForkJoin  : c16@0:8  imp=0x7ff9035bc640
      - supportsFragmentBufferWrites  : c16@0:8  imp=0x7ff9035bc64c
      - supportsFragmentOnlyEncoders  : c16@0:8  imp=0x7ff9035bc658
      - supportsFunctionPointers  : c16@0:8  imp=0x7ff9035bc664
      - supportsFunctionPointersFromMesh  : c16@0:8  imp=0x7ff9035bc670
      - supportsFunctionPointersFromRender  : c16@0:8  imp=0x7ff9035bc67c
      - supportsGFXIndirectCommandBuffers  : c16@0:8  imp=0x7ff9035bc688
      - supportsGPUStatistics  : c16@0:8  imp=0x7ff9035bc694
      - supportsGlobalVariableBindingInDylibs  : c16@0:8  imp=0x7ff9035bc6a0
      - supportsGlobalVariableBindings  : c16@0:8  imp=0x7ff9035bc6ac
      - supportsGlobalVariableRelocation  : c16@0:8  imp=0x7ff9035bc6b8
      - supportsGlobalVariableRelocationCompute  : c16@0:8  imp=0x7ff9035bc6c4
      - supportsGlobalVariableRelocationRender  : c16@0:8  imp=0x7ff9035bc6d0
      - supportsHeapAccelerationStructureAllocation  : c16@0:8  imp=0x7ff9035bc6dc
      - supportsHeapWithAddressRanges  : c16@0:8  imp=0x7ff9035bc6e8
      - supportsIABHashForTools  : c16@0:8  imp=0x7ff9035bc6f4
      - supportsImageBlockSampleCoverageControl  : c16@0:8  imp=0x7ff9035bc700
      - supportsImageBlocks  : c16@0:8  imp=0x7ff9035bc70c
      - supportsIndirectStageInRegion  : c16@0:8  imp=0x7ff9035bc718
      - supportsIndirectTessellation  : c16@0:8  imp=0x7ff9035bc724
      - supportsIndirectTextures  : c16@0:8  imp=0x7ff9035bc730
      - supportsIndirectWritableTextures  : c16@0:8  imp=0x7ff9035bc73c
      - supportsInt64  : c16@0:8  imp=0x7ff9035bc748
      - supportsInterchangeTiled  : c16@0:8  imp=0x7ff9035bc754
      - supportsLateEvalEvent  : c16@0:8  imp=0x7ff9035bc760
      - supportsLayeredRendering  : c16@0:8  imp=0x7ff9035bc76c
      - supportsLimitedYUVFormats  : c16@0:8  imp=0x7ff9035bc778
      - supportsLinearTexture2DArray  : c16@0:8  imp=0x7ff9035bc784
      - supportsLinearTextureFromSharedBuffer  : c16@0:8  imp=0x7ff9035bc790
      - supportsLossyCompression  : c16@0:8  imp=0x7ff9035bc79c
      - supportsMSAADepthResolve  : c16@0:8  imp=0x7ff9035bc7a8
      - supportsMSAADepthResolveFilter  : c16@0:8  imp=0x7ff9035bc7b4
      - supportsMSAAStencilResolve  : c16@0:8  imp=0x7ff9035bc7c0
      - supportsMSAAStencilResolveFilter  : c16@0:8  imp=0x7ff9035bc7cc
      - supportsMemoryOrderAtomics  : c16@0:8  imp=0x7ff9035bc7d8
      - supportsMeshRenderDynamicLibraries  : c16@0:8  imp=0x7ff9035bc7e4
      - supportsMeshShaders  : c16@0:8  imp=0x7ff9035bc7f0
      - supportsMeshShadersInICB  : c16@0:8  imp=0x7ff9035bc7fc
      - supportsMipLevelsSmallerThanBlockSize  : c16@0:8  imp=0x7ff9035bc808
      - supportsMirrorClampToEdgeSamplerMode  : c16@0:8  imp=0x7ff9035bc814
      - supportsMutableTier1ArgumentBuffers  : c16@0:8  imp=0x7ff9035bc820
      - supportsNativeHardwareFP16  : c16@0:8  imp=0x7ff9035bc82c
      - supportsNonPrivateDepthStencilTextures  : c16@0:8  imp=0x7ff9035bc838
      - supportsNonPrivateMSAATextures  : c16@0:8  imp=0x7ff9035bc844
      - supportsNonSquareTileShaders  : c16@0:8  imp=0x7ff9035bc850
      - supportsNonUniformThreadgroupSize  : c16@0:8  imp=0x7ff9035bc85c
      - supportsNonZeroTextureWriteLOD  : c16@0:8  imp=0x7ff9035bc868
      - supportsNorm16BCubicFiltering  : c16@0:8  imp=0x7ff9035bc874
      - supportsOpenCLTextureWriteSwizzles  : c16@0:8  imp=0x7ff9035bc880
      - supportsPacked32TextureBufferWrites  : c16@0:8  imp=0x7ff9035bc88c
      - supportsPartialRenderMemoryBarrier  : c16@0:8  imp=0x7ff9035bc898
      - supportsPerPlaneCompression  : c16@0:8  imp=0x7ff9035bc8a4
      - supportsPerformanceStateAssertion  : c16@0:8  imp=0x7ff9035bc8b0
      - supportsPipelineLibraries  : c16@0:8  imp=0x7ff9035bc8bc
      - supportsPlacementHeaps  : c16@0:8  imp=0x7ff9035bc8c8
      - supportsPostDepthCoverage  : c16@0:8  imp=0x7ff9035bc8d4
      - supportsPrimitiveMotionBlur  : c16@0:8  imp=0x7ff9035bc8e0
      - supportsPrimitiveRestartOverride  : c16@0:8  imp=0x7ff9035bc8ec
      - supportsProgrammableBlending  : c16@0:8  imp=0x7ff9035bc8f8
      - supportsProgrammableSamplePositions  : c16@0:8  imp=0x7ff9035bc904
      - supportsPublicXR10Formats  : c16@0:8  imp=0x7ff9035bc910
      - supportsPullModelInterpolation  : c16@0:8  imp=0x7ff9035bc91c
      - supportsQuadGroup  : c16@0:8  imp=0x7ff9035bc928
      - supportsQuadReduction  : c16@0:8  imp=0x7ff9035bc934
      - supportsQuadShufflesAndBroadcast  : c16@0:8  imp=0x7ff9035bc940
      - supportsQueryTextureLOD  : c16@0:8  imp=0x7ff9035bc94c
      - supportsRGBA10A2Gamma  : c16@0:8  imp=0x7ff9035bc958
      - supportsRTZRounding  : c16@0:8  imp=0x7ff9035bc964
      - supportsRasterOrderGroups  : c16@0:8  imp=0x7ff9035bc970
      - supportsRasterOrderGroupsColorAttachment  : c16@0:8  imp=0x7ff9035bc97c
      - supportsRasterizationRateMapWithLayerCount:  : c24@0:8Q16  imp=0x7ff9035bc988
      - supportsRayTracingAccelerationStructureCPUDeserialization  : c16@0:8  imp=0x7ff9035bc994
      - supportsRayTracingBuffersFromTables  : c16@0:8  imp=0x7ff9035bc9a0
      - supportsRayTracingCurves  : c16@0:8  imp=0x7ff9035bc9ac
      - supportsRayTracingDirectIntersectionResultAccess  : c16@0:8  imp=0x7ff9035bc9b8
      - supportsRayTracingExtendedVertexFormats  : c16@0:8  imp=0x7ff9035bc9c4
      - supportsRayTracingGPUTableUpdateBuffers  : c16@0:8  imp=0x7ff9035bc9d0
      - supportsRayTracingICBs  : c16@0:8  imp=0x7ff9035bc9dc
      - supportsRayTracingIndirectInstanceAccelerationStructureBuild  : c16@0:8  imp=0x7ff9035bc9e8
      - supportsRayTracingMatrixLayout  : c16@0:8  imp=0x7ff9035bc9f4
      - supportsRayTracingMultiLevelInstancing  : c16@0:8  imp=0x7ff9035bca00
      - supportsRayTracingPerComponentMotionInterpolation  : c16@0:8  imp=0x7ff9035bca0c
      - supportsRayTracingPerPrimitiveData  : c16@0:8  imp=0x7ff9035bca18
      - supportsRayTracingTraversalMetrics  : c16@0:8  imp=0x7ff9035bca24
      - supportsRaytracingFromRender  : c16@0:8  imp=0x7ff9035bca30
      - supportsReadWriteBufferArguments  : c16@0:8  imp=0x7ff9035bca3c
      - supportsReadWriteTextureArguments  : c16@0:8  imp=0x7ff9035bca48
      - supportsReadWriteTextureArgumentsTier2  : c16@0:8  imp=0x7ff9035bca54
      - supportsReadWriteTextureCubeArguments  : c16@0:8  imp=0x7ff9035bca60
      - supportsRelaxedTextureViewRequirements  : c16@0:8  imp=0x7ff9035bca6c
      - supportsRenderDynamicLibraries  : c16@0:8  imp=0x7ff9035bca78
      - supportsRenderMemoryBarrier  : c16@0:8  imp=0x7ff9035bca84
      - supportsRenderPassWithoutRenderTarget  : c16@0:8  imp=0x7ff9035bca90
      - supportsRenderTargetTextureRotation  : c16@0:8  imp=0x7ff9035bca9c
      - supportsRenderTextureWrites  : c16@0:8  imp=0x7ff9035bcaa8
      - supportsRenderToLinearTextures  : c16@0:8  imp=0x7ff9035bcab4
      - supportsResourceDetachBacking  : c16@0:8  imp=0x7ff9035bcac0
      - supportsResourceHeaps  : c16@0:8  imp=0x7ff9035bcacc
      - supportsSIMDGroup  : c16@0:8  imp=0x7ff9035bcad8
      - supportsSIMDGroupMatrix  : c16@0:8  imp=0x7ff9035bcae4
      - supportsSIMDReduction  : c16@0:8  imp=0x7ff9035bcaf0
      - supportsSIMDShuffleAndFill  : c16@0:8  imp=0x7ff9035bcafc
      - supportsSIMDShufflesAndBroadcast  : c16@0:8  imp=0x7ff9035bcb08
      - supportsSRGBwrites  : c16@0:8  imp=0x7ff9035bcb14
      - supportsSampleCount:  : c24@0:8Q16  imp=0x7ff9035bcb20
      - supportsSamplerAddressModeClampToHalfBorder  : c16@0:8  imp=0x7ff9035bcb2c
      - supportsSamplerCompareFunction  : c16@0:8  imp=0x7ff9035bcb38
      - supportsSamplerReductionMode  : c16@0:8  imp=0x7ff9035bcb44
      - supportsSeparateDepthStencil  : c16@0:8  imp=0x7ff9035bcb50
      - supportsSeparateVisibilityAndShadingRate  : c16@0:8  imp=0x7ff9035bcb5c
      - supportsSetThreadgroupPackingDisabled  : c16@0:8  imp=0x7ff9035bcb68
      - supportsShaderBarycentricCoordinates  : c16@0:8  imp=0x7ff9035bcb74
      - supportsShaderLODAverage  : c16@0:8  imp=0x7ff9035bcb80
      - supportsShaderMinLODClamp  : c16@0:8  imp=0x7ff9035bcb8c
      - supportsSharedFunctionTables  : c16@0:8  imp=0x7ff9035bcb98
      - supportsSharedStorageHeapResources  : c16@0:8  imp=0x7ff9035bcba4
      - supportsSharedStorageTextures  : c16@0:8  imp=0x7ff9035bcbb0
      - supportsSharedTextureHandles  : c16@0:8  imp=0x7ff9035bcbbc
      - supportsSparseDepthAttachments  : c16@0:8  imp=0x7ff9035bcbc8
      - supportsSparseHeaps  : c16@0:8  imp=0x7ff9035bcbd4
      - supportsSparseTextures  : c16@0:8  imp=0x7ff9035bcbe0
      - supportsStackOverflowErrorCode  : c16@0:8  imp=0x7ff9035bcbec
      - supportsStatefulDynamicLibraries  : c16@0:8  imp=0x7ff9035bcbf8
      - supportsStencilFeedback  : c16@0:8  imp=0x7ff9035bcc04
      - supportsTLS  : c16@0:8  imp=0x7ff9035bcc10
      - supportsTessellation  : c16@0:8  imp=0x7ff9035bcc1c
      - supportsTexture2DMultisampleArray  : c16@0:8  imp=0x7ff9035bcc28
      - supportsTextureCubeArray  : c16@0:8  imp=0x7ff9035bcc34
      - supportsTextureSwizzle  : c16@0:8  imp=0x7ff9035bcc40
      - supportsTextureWriteRoundingMode:  : c24@0:8q16  imp=0x7ff9035bcc4c
      - supportsTileShaders  : c16@0:8  imp=0x7ff9035bcc58
      - supportsUnalignedVertexFetch  : c16@0:8  imp=0x7ff9035bcc64
      - supportsVariableRateRasterization  : c16@0:8  imp=0x7ff9035bcc70
      - supportsVertexAmplification  : c16@0:8  imp=0x7ff9035bcc7c
      - supportsVirtualSubstreams  : c16@0:8  imp=0x7ff9035bcc88
      - supportsYCBCRFormats  : c16@0:8  imp=0x7ff9035bcc94
      - supportsYCBCRFormats12  : c16@0:8  imp=0x7ff9035bcca0
      - supportsYCBCRFormatsPQ  : c16@0:8  imp=0x7ff9035bccac
      - supportsYCBCRFormatsXR  : c16@0:8  imp=0x7ff9035bccb8
      - supportsYCBCRPackedFormats12  : c16@0:8  imp=0x7ff9035bccc4
      - supportsYCBCRPackedFormatsPQ  : c16@0:8  imp=0x7ff9035bccd0
      - supportsYCBCRPackedFormatsXR  : c16@0:8  imp=0x7ff9035bccdc
      - targetDeviceArchitecture  : @16@0:8  imp=0x7ff9035bcce8
      - targetDeviceInfo  : r^{MTLTargetDeviceArch=QI*}16@0:8  imp=0x7ff9035bccf4
      - unloadShaderCaches  : v16@0:8  imp=0x7ff9035bcd00
      - validateDynamicLibrary:state:error:  : c36@0:8@16c24^@28  imp=0x7ff9035bcd0c
      - validateDynamicLibraryDescriptor:error:  : c32@0:8@16^@24  imp=0x7ff9035bcd18
      - validateDynamicLibraryURL:error:  : c32@0:8@16^@24  imp=0x7ff9035bcd24
  optional_instance (80):
      - newBufferWithBytesNoCopy:length:options:gpuAddress:deallocator:  : @56@0:8^v16Q24Q32Q40@?48  imp=0x7ff9035bd260
      - newLibraryWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff9035bd26c
      - tileSizeWithSparsePageSize:textureType:pixelFormat:sampleCount:  : {?=QQQ}48@0:8q16Q24Q32Q40  imp=0x7ff9035bd278
      - compileVisibleFunction:withDescriptor:completionHandler:  : v40@0:8@16@24@?32  imp=0x7ff9035bd284
      - compileVisibleFunction:withDescriptor:destinationBinaryArchive:error:  : v48@0:8@16@24@32^@40  imp=0x7ff9035bd290
      - compileVisibleFunction:withDescriptor:error:  : v40@0:8@16@24^@32  imp=0x7ff9035bd29c
      - copyIOSurfaceSharedTextureProperties:  : @24@0:8@16  imp=0x7ff9035bd2a8
      - deserializeCompileTimeStats:addToDictionary:  : v32@0:8@16@24  imp=0x7ff9035bd2b4
      - endCollectingPipelineDescriptors  : @16@0:8  imp=0x7ff9035bd2c0
      - getBVHBuilderLock  : ^{os_unfair_lock_s=I}16@0:8  imp=0x7ff9035bd2cc
      - getRawBVHBuilderPtr  : @16@0:8  imp=0x7ff9035bd2d8
      - getShaderCacheKeys  : ^v16@0:8  imp=0x7ff9035bd2e4
      - getSurfaceMode:width:height:forId:  : i44@0:8^Q16^I24^I32I40  imp=0x7ff9035bd2f0
      - indirectArgumentBufferDecodingData  : @16@0:8  imp=0x7ff9035bd2fc
      - isASTCPixelFormatsSupported  : c16@0:8  imp=0x7ff9035bd308
      - isClampToHalfBorderSupported  : c16@0:8  imp=0x7ff9035bd314
      - isCustomBorderColorSupported  : c16@0:8  imp=0x7ff9035bd320
      - isFramebufferReadSupported  : c16@0:8  imp=0x7ff9035bd32c
      - isQuadDataSharingSupported  : c16@0:8  imp=0x7ff9035bd338
      - isRGB10A2GammaSupported  : c16@0:8  imp=0x7ff9035bd344
      - isSystemDefaultDevice  : c16@0:8  imp=0x7ff9035bd350
      - mapShaderSampleBufferWithBuffer:capacity:size:  : c40@0:8^{?=III}16Q24Q32  imp=0x7ff9035bd35c
      - maximumComputeSubstreams  : I16@0:8  imp=0x7ff9035bd368
      - newBufferWithBytes:length:options:gpuAddress:  : @48@0:8r^v16Q24Q32Q40  imp=0x7ff9035bd374
      - newBufferWithDescriptor:  : @24@0:8@16  imp=0x7ff9035bd380
      - newBufferWithIOSurface:  : @24@0:8^{__IOSurface=}16  imp=0x7ff9035bd38c
      - newBufferWithLength:options:gpuAddress:  : @40@0:8Q16Q24Q32  imp=0x7ff9035bd398
      - newComputePipelineDescriptorWithSerializedData:deserializationContext:  : @32@0:8@16@24  imp=0x7ff9035bd3a4
      - newComputePipelineStateWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff9035bd3b0
      - newComputePipelineStateWithDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff9035bd3bc
      - newComputePipelineStateWithImageFilterFunctionsSPI:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ff9035bd3c8
      - newDagStringWithGraphs:  : @24@0:8@16  imp=0x7ff9035bd3d4
      - newFunctionWithGLCoreIR:functionType:  : @32@0:8^v16Q24  imp=0x7ff9035bd3e0
      - newFunctionWithGLCoreIR:inputsDescription:functionType:  : @40@0:8^v16@24Q32  imp=0x7ff9035bd3ec
      - newFunctionWithGLESIR:functionType:  : @32@0:8^v16Q24  imp=0x7ff9035bd3f8
      - newFunctionWithGLESIR:inputsDescription:functionType:  : @40@0:8^v16@24Q32  imp=0x7ff9035bd404
      - newFunctionWithGLIR:functionType:  : @32@0:8^v16Q24  imp=0x7ff9035bd410
      - newFunctionWithGLIR:inputsDescription:functionType:  : @40@0:8^v16@24Q32  imp=0x7ff9035bd41c
      - newGLDrawable  : @16@0:8  imp=0x7ff9035bd428
      - newIndirectArgumentEncoderWithArguments:  : @24@0:8@16  imp=0x7ff9035bd434
      - newIndirectArgumentEncoderWithLayout:  : @24@0:8@16  imp=0x7ff9035bd440
      - newLateEvalEvent  : @16@0:8  imp=0x7ff9035bd44c
      - newLibraryWithCIFilters:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ff9035bd458
      - newLibraryWithCIFiltersForComputePipeline:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ff9035bd464
      - newLibraryWithDAG:functions:error:  : @40@0:8@16@24^@32  imp=0x7ff9035bd470
      - newLibraryWithDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff9035bd47c
      - newLibraryWithDescriptorSPI:error:  : @32@0:8@16^@24  imp=0x7ff9035bd488
      - newLibraryWithGraphs:functions:error:  : @40@0:8@16@24^@32  imp=0x7ff9035bd494
      - newLibraryWithGraphsSPI:functions:error:  : @40@0:8@16@24^@32  imp=0x7ff9035bd4a0
      - newLibraryWithImageFilterFunctionsSPI:imageFilterFunctionInfo:error:  : @40@0:8@16r^{?=BQ^{?}}24^@32  imp=0x7ff9035bd4ac
      - newLibraryWithStitchedDescriptorSPI:error:  : @32@0:8@16^@24  imp=0x7ff9035bd4b8
      - newMotionEstimationPipelineWithDescriptor:  : @24@0:8@16  imp=0x7ff9035bd4c4
      - newPipelineLibraryWithFilePath:error:  : @32@0:8@16^@24  imp=0x7ff9035bd4d0
      - newRenderPipelineDescriptorWithSerializedData:deserializationContext:  : @32@0:8@16@24  imp=0x7ff9035bd4dc
      - newRenderPipelineStateWithTileDescriptor:completionHandler:  : v32@0:8@16@?24  imp=0x7ff9035bd4e8
      - newRenderPipelineStateWithTileDescriptor:error:  : @32@0:8@16^@24  imp=0x7ff9035bd4f4
      - newResourceGroupFromResources:count:  : @32@0:8r^@16Q24  imp=0x7ff9035bd500
      - newStructTypeWithSerializedData:  : @24@0:8@16  imp=0x7ff9035bd50c
      - newTextureLayoutWithDescriptor:isHeapOrBufferBacked:  : @28@0:8@16c24  imp=0x7ff9035bd518
      - newTextureWithBytesNoCopy:length:descriptor:deallocator:  : @48@0:8^v16Q24@32@?40  imp=0x7ff9035bd524
      - newTileRenderPipelineDescriptorWithSerializedData:deserializationContext:  : @32@0:8@16@24  imp=0x7ff9035bd530
      - reserveGPUAddressRange:  : c32@0:8{_NSRange=QQ}16  imp=0x7ff9035bd53c
      - reserveResourceIndicesForResourceType:indices:indexCount:  : v40@0:8Q16^Q24Q32  imp=0x7ff9035bd548
      - resourcePatchingTypeForResourceType:  : Q24@0:8Q16  imp=0x7ff9035bd554
      - serializeComputePipelineDescriptor:  : @24@0:8@16  imp=0x7ff9035bd560
      - serializeRenderPipelineDescriptor:  : @24@0:8@16  imp=0x7ff9035bd56c
      - serializeStructType:  : @24@0:8@16  imp=0x7ff9035bd578
      - serializeStructType:version:  : @28@0:8@16I24  imp=0x7ff9035bd584
      - serializeTileRenderPipelineDescriptor:  : @24@0:8@16  imp=0x7ff9035bd590
      - setIndirectArgumentBufferDecodingData:  : v24@0:8@16  imp=0x7ff9035bd59c
      - setRawBVHBuilderPtr:  : v24@0:8@16  imp=0x7ff9035bd5a8
      - setShaderDebugInfoCaching:  : v20@0:8c16  imp=0x7ff9035bd5b4
      - setupMPSFunctionTable:  : v24@0:8^{MPSFunctionTable=}16  imp=0x7ff9035bd5c0
      - shaderDebugInfoCaching  : c16@0:8  imp=0x7ff9035bd5cc
      - sparseTexturesSupport  : Q16@0:8  imp=0x7ff9035bd5d8
      - startCollectingPipelineDescriptors  : v16@0:8  imp=0x7ff9035bd5e4
      - startCollectingPipelineDescriptorsUsingPrefixForNames:  : v24@0:8@16  imp=0x7ff9035bd5f0
      - supportsPrimitiveType:  : c24@0:8Q16  imp=0x7ff9035bd5fc
      - unmapShaderSampleBuffer  : v16@0:8  imp=0x7ff9035bd608
      - writeMeshShaderEmulatorDataStructureHeader:meshShaderPSO:scalingFactor:  : v40@0:8^{?=IIIIIIIIIIIIIIIIIIIIIIIIIIII[4I]}16@24Q32  imp=0x7ff9035bd614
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

## MTLEvent
  required_instance (3):
      - device  : @16@0:8  imp=0x7ff9035bcd38
      - label  : @16@0:8  imp=0x7ff9035bcd44
      - setLabel:  : v24@0:8@16  imp=0x7ff9035bcd50
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C

## MTLFence
  required_instance (3):
      - device  : @16@0:8  imp=0x7ff9035bcd68
      - label  : @16@0:8  imp=0x7ff9035bcd74
      - setLabel:  : v24@0:8@16  imp=0x7ff9035bcd80
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",C

## MTLFenceSPI

## MTLIntersectionFunctionTable
  required_instance (11):
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff9035bcd98
      - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff9035bcda4
      - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff9035bcdb0
      - setFunction:atIndex:  : v32@0:8@16Q24  imp=0x7ff9035bcdbc
      - setFunctions:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff9035bcdc8
      - setOpaqueCurveIntersectionFunctionWithSignature:atIndex:  : v32@0:8Q16Q24  imp=0x7ff9035bcdd4
      - setOpaqueCurveIntersectionFunctionWithSignature:withRange:  : v40@0:8Q16{_NSRange=QQ}24  imp=0x7ff9035bcde0
      - setOpaqueTriangleIntersectionFunctionWithSignature:atIndex:  : v32@0:8Q16Q24  imp=0x7ff9035bcdec
      - setOpaqueTriangleIntersectionFunctionWithSignature:withRange:  : v40@0:8Q16{_NSRange=QQ}24  imp=0x7ff9035bcdf8
      - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff9035bce04
      - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff9035bce10
  property gpuResourceID : T{MTLResourceID=Q},R

## MTLIntersectionFunctionTableSPI
  required_instance (2):
      - bufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff9035bce28
      - gpuHandle  : Q16@0:8  imp=0x7ff9035bce34
  optional_instance (6):
      - uniqueIdentifier  : Q16@0:8  imp=0x7ff9035bd628
      - globalBuffer  : @16@0:8  imp=0x7ff9035bd634
      - globalBufferOffset  : Q16@0:8  imp=0x7ff9035bd640
      - resourceIndex  : Q16@0:8  imp=0x7ff9035bd64c
      - setGlobalBuffer:  : v24@0:8@16  imp=0x7ff9035bd658
      - setGlobalBufferOffset:  : v24@0:8Q16  imp=0x7ff9035bd664
  property resourceIndex : TQ,?,R,N
  property uniqueIdentifier : TQ,?,R
  property globalBuffer : T@"<MTLBuffer>",?,&,N
  property globalBufferOffset : TQ,?,N
  property gpuHandle : TQ,R

## MTLLateEvalEvent

## MTLResidencySet
  required_instance (14):
      - allocationCount  : Q16@0:8  imp=0x7ff9035bce48
      - addAllocation:  : v24@0:8@16  imp=0x7ff9035bce54
      - addAllocations:count:  : v32@0:8r^@16Q24  imp=0x7ff9035bce60
      - allAllocations  : @16@0:8  imp=0x7ff9035bce6c
      - allocatedSize  : Q16@0:8  imp=0x7ff9035bce78
      - commit  : v16@0:8  imp=0x7ff9035bce84
      - containsAllocation:  : c24@0:8@16  imp=0x7ff9035bce90
      - device  : @16@0:8  imp=0x7ff9035bce9c
      - endResidency  : v16@0:8  imp=0x7ff9035bcea8
      - label  : @16@0:8  imp=0x7ff9035bceb4
      - removeAllAllocations  : v16@0:8  imp=0x7ff9035bcec0
      - removeAllocation:  : v24@0:8@16  imp=0x7ff9035bcecc
      - removeAllocations:count:  : v32@0:8r^@16Q24  imp=0x7ff9035bced8
      - requestResidency  : v16@0:8  imp=0x7ff9035bcee4
  property device : T@"<MTLDevice>",R
  property label : T@"NSString",R
  property allocatedSize : TQ,R
  property allAllocations : T@"NSArray",R,C
  property allocationCount : TQ,R

## MTLResidencySetSPI
  optional_instance (6):
      - allCommittedAllocations  : @16@0:8  imp=0x7ff9035bd678
      - currentGeneration  : Q16@0:8  imp=0x7ff9035bd684
      - expiredGeneration  : Q16@0:8  imp=0x7ff9035bd690
      - generationForAllocation:  : Q24@0:8@16  imp=0x7ff9035bd69c
      - setCurrentGeneration:  : v24@0:8Q16  imp=0x7ff9035bd6a8
      - setExpiredGeneration:  : v24@0:8Q16  imp=0x7ff9035bd6b4
  property allCommittedAllocations : T@"NSArray",?,R,C
  property currentGeneration : TQ,?,N
  property expiredGeneration : TQ,?,N

## MTLResource
  required_instance (14):
      - resourceOptions  : Q16@0:8  imp=0x7ff9035bcef8
      - allocatedSize  : Q16@0:8  imp=0x7ff9035bcf04
      - cpuCacheMode  : Q16@0:8  imp=0x7ff9035bcf10
      - device  : @16@0:8  imp=0x7ff9035bcf1c
      - hazardTrackingMode  : Q16@0:8  imp=0x7ff9035bcf28
      - heap  : @16@0:8  imp=0x7ff9035bcf34
      - heapOffset  : Q16@0:8  imp=0x7ff9035bcf40
      - isAliasable  : c16@0:8  imp=0x7ff9035bcf4c
      - label  : @16@0:8  imp=0x7ff9035bcf58
      - makeAliasable  : v16@0:8  imp=0x7ff9035bcf64
      - setLabel:  : v24@0:8@16  imp=0x7ff9035bcf70
      - setOwnerWithIdentity:  : i20@0:8I16  imp=0x7ff9035bcf7c
      - setPurgeableState:  : Q24@0:8Q16  imp=0x7ff9035bcf88
      - storageMode  : Q16@0:8  imp=0x7ff9035bcf94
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
      - isWriteComplete  : c16@0:8  imp=0x7ff9035bcfa8
      - allocationID  : Q16@0:8  imp=0x7ff9035bcfb4
      - doesAliasAllResources:count:  : c32@0:8r^@16Q24  imp=0x7ff9035bcfc0
      - doesAliasAnyResources:count:  : c32@0:8r^@16Q24  imp=0x7ff9035bcfcc
      - doesAliasResource:  : c24@0:8@16  imp=0x7ff9035bcfd8
      - isComplete  : c16@0:8  imp=0x7ff9035bcfe4
      - isPurgeable  : c16@0:8  imp=0x7ff9035bcff0
      - protectionOptions  : Q16@0:8  imp=0x7ff9035bcffc
      - responsibleProcess  : i16@0:8  imp=0x7ff9035bd008
      - setResponsibleProcess:  : v20@0:8i16  imp=0x7ff9035bd014
      - unfilteredResourceOptions  : Q16@0:8  imp=0x7ff9035bd020
      - waitUntilComplete  : v16@0:8  imp=0x7ff9035bd02c
  optional_instance (1):
      - setOwnerWithIdentity:  : i20@0:8I16  imp=0x7ff9035bd6c8
  property responsibleProcess : Ti
  property allocationID : TQ,R
  property protectionOptions : TQ,R
  property unfilteredResourceOptions : TQ,R

## MTLSharedEvent
  required_instance (5):
      - newSharedEventHandle  : @16@0:8  imp=0x7ff9035bd040
      - notifyListener:atValue:block:  : v40@0:8@16Q24@?32  imp=0x7ff9035bd04c
      - setSignaledValue:  : v24@0:8Q16  imp=0x7ff9035bd058
      - signaledValue  : Q16@0:8  imp=0x7ff9035bd064
      - waitUntilSignaledValue:timeoutMS:  : c32@0:8Q16Q24  imp=0x7ff9035bd070
  property signaledValue : TQ

## MTLVisibleFunctionTable
  required_instance (3):
      - gpuResourceID  : {MTLResourceID=Q}16@0:8  imp=0x7ff9035bd088
      - setFunction:atIndex:  : v32@0:8@16Q24  imp=0x7ff9035bd094
      - setFunctions:withRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff9035bd0a0
  property gpuResourceID : T{MTLResourceID=Q},R

## MTLVisibleFunctionTableSPI
  required_instance (9):
      - bufferAddressAtIndex:  : Q24@0:8Q16  imp=0x7ff9035bd0b8
      - gpuAddress  : Q16@0:8  imp=0x7ff9035bd0c4
      - gpuHandle  : Q16@0:8  imp=0x7ff9035bd0d0
      - setBuffer:offset:atIndex:  : v40@0:8@16Q24Q32  imp=0x7ff9035bd0dc
      - setBuffers:offsets:withRange:  : v48@0:8r^@16r^Q24{_NSRange=QQ}32  imp=0x7ff9035bd0e8
      - setValue:atIndex:  : v32@0:8Q16Q24  imp=0x7ff9035bd0f4
      - setValue:withRange:  : v40@0:8Q16{_NSRange=QQ}24  imp=0x7ff9035bd100
      - setVisibleFunctionTable:atBufferIndex:  : v32@0:8@16Q24  imp=0x7ff9035bd10c
      - setVisibleFunctionTables:withBufferRange:  : v40@0:8r^@16{_NSRange=QQ}24  imp=0x7ff9035bd118
  optional_instance (6):
      - uniqueIdentifier  : Q16@0:8  imp=0x7ff9035bd6e0
      - globalBuffer  : @16@0:8  imp=0x7ff9035bd6ec
      - globalBufferOffset  : Q16@0:8  imp=0x7ff9035bd6f8
      - resourceIndex  : Q16@0:8  imp=0x7ff9035bd704
      - setGlobalBuffer:  : v24@0:8@16  imp=0x7ff9035bd710
      - setGlobalBufferOffset:  : v24@0:8Q16  imp=0x7ff9035bd71c
  property resourceIndex : TQ,?,R,N
  property uniqueIdentifier : TQ,?,R
  property globalBuffer : T@"<MTLBuffer>",?,&,N
  property globalBufferOffset : TQ,?,N
  property gpuHandle : TQ,R
  property gpuAddress : TQ,R,N

## NSObject
  required_instance (19):
      - release  : Vv16@0:8  imp=0x7ff9035bd130
      - isProxy  : c16@0:8  imp=0x7ff9035bd13c
      - autorelease  : @16@0:8  imp=0x7ff9035bd148
      - class  : #16@0:8  imp=0x7ff9035bd154
      - conformsToProtocol:  : c24@0:8@16  imp=0x7ff9035bd160
      - description  : @16@0:8  imp=0x7ff9035bd16c
      - hash  : Q16@0:8  imp=0x7ff9035bd178
      - isEqual:  : c24@0:8@16  imp=0x7ff9035bd184
      - isKindOfClass:  : c24@0:8#16  imp=0x7ff9035bd190
      - isMemberOfClass:  : c24@0:8#16  imp=0x7ff9035bd19c
      - performSelector:  : @24@0:8:16  imp=0x7ff9035bd1a8
      - performSelector:withObject:  : @32@0:8:16@24  imp=0x7ff9035bd1b4
      - performSelector:withObject:withObject:  : @40@0:8:16@24@32  imp=0x7ff9035bd1c0
      - respondsToSelector:  : c24@0:8:16  imp=0x7ff9035bd1cc
      - retain  : @16@0:8  imp=0x7ff9035bd1d8
      - retainCount  : Q16@0:8  imp=0x7ff9035bd1e4
      - self  : @16@0:8  imp=0x7ff9035bd1f0
      - superclass  : #16@0:8  imp=0x7ff9035bd1fc
      - zone  : ^{_NSZone=}16@0:8  imp=0x7ff9035bd208
  optional_instance (1):
      - debugDescription  : @16@0:8  imp=0x7ff9035bd730
  property hash : TQ,R
  property superclass : T#,R
  property description : T@"NSString",R,C
  property debugDescription : T@"NSString",?,R,C

# Categories

## NSError (IOGPUMetalErrors)
    - initWithIOGPUError:  : @24@0:8q16  imp=0x7ff9035a3e76

## _MTLSharedEvent (IOGPUFamilySupport)
    - _encodeIOGPUKernelConditionalEventAbortCommandArgs:  : I24@0:8^{IOGPUKernelCommandSignalOrWaitEventArgs=IIQ}16  imp=0x7ff9035a42cd
    - _encodeIOGPUKernelSignalEventAgentCommandArgs:value:agentMask:  : I40@0:8^{IOGPUKernelCommandSignalEventAgentArgs=IIQQ}16Q24Q32  imp=0x7ff9035a42a4
    - _encodeIOGPUKernelSignalEventCommandArgs:value:  : I32@0:8^{IOGPUKernelCommandSignalOrWaitEventArgs=IIQ}16Q24  imp=0x7ff9035a4252
    - _encodeIOGPUKernelSignalEventScheduledCommandArgs:value:  : I32@0:8^{IOGPUKernelCommandSignalOrWaitEventArgs=IIQ}16Q24  imp=0x7ff9035a42f6
    - _encodeIOGPUKernelWaitEventCommandArgs:value:timeout:  : I36@0:8^{IOGPUKernelCommandSignalOrWaitEventArgs=IIQ}16Q24I32  imp=0x7ff9035a4277
