# ObjC ABI: /System/Library/PrivateFrameworks/IOAccelerator.framework/Versions/A/IOAccelerator

- image base: 0x7ff80d33a000
- rebase pointers: <sharedRegionStart base=0x7ff800000000>
- classes: 1 (undecodable class pointers: 0)
- methods: 8 (undecodable entries: 0)
- protocols: 0 (undecodable: 0)
- ivars: 4 (undecodable: 0)
- properties: 1
- categories: 0

## IOAccelMTLEvent : NSObject

- address: 0x7ff843e0c370  ro: 0x7ff8410c6e38
- instance size: 40  ivar start: 8  flags: 0x0
  ivar _sharedRef : ^{__IOAccelShared={__CFRuntimeBase=QAQ}^{__IOAccelDevice}I@?Q{os_unfair_lock_s=I}^{IOAcceldirtyRingRO}^{IOAcceldirtyRingRW}^{IOAccelDirtyResourceCommand}I{os_unfair_lock_s=I}{shmemlog_list=^{_s_shmemlog_}}^Q} @ 8 (size 8)
  ivar _eventName : I @ 16 (size 4)
  ivar _globalTraceObjectID : Q @ 24 (size 8)
  ivar _eventOptions : Q @ 32 (size 8)
  property supportsRollback : Tc,R
  instance methods (8):
    - dealloc  : v16@0:8  imp=0x7ff80d33e6eb
    - supportsRollback  : c16@0:8  imp=0x7ff80d33e7b6
    - initWithShared:  : @24@0:8^{__IOAccelShared={__CFRuntimeBase=QAQ}^{__IOAccelDevice}I@?Q{os_unfair_lock_s=I}^{IOAcceldirtyRingRO}^{IOAcceldirtyRingRW}^{IOAccelDirtyResourceCommand}I{os_unfair_lock_s=I}{shmemlog_list=^{_s_shmemlog_}}^Q}16  imp=0x7ff80d33e5fd
    - encodeKernelSignalEventCommandArgs:value:  : I32@0:8^{IOAccelKernelCommandSignalOrWaitEventArgs=ISSQ}16Q24  imp=0x7ff80d33e761
    - encodeKernelWaitEventCommandArgs:  : I24@0:8^{IOAccelKernelCommandSignalOrWaitEventArgs=ISSQ}16  imp=0x7ff80d33e7ad
    - encodeKernelWaitEventCommandArgs:value:  : I32@0:8^{IOAccelKernelCommandSignalOrWaitEventArgs=ISSQ}16Q24  imp=0x7ff80d33e775
    - encodeKernelWaitEventCommandArgs:value:timeout:  : I36@0:8^{IOAccelKernelCommandSignalOrWaitEventArgs=ISSQ}16Q24I32  imp=0x7ff80d33e789
    - initWithShared:options:  : @32@0:8^{__IOAccelShared={__CFRuntimeBase=QAQ}^{__IOAccelDevice}I@?Q{os_unfair_lock_s=I}^{IOAcceldirtyRingRO}^{IOAcceldirtyRingRW}^{IOAccelDirtyResourceCommand}I{os_unfair_lock_s=I}{shmemlog_list=^{_s_shmemlog_}}^Q}16Q24  imp=0x7ff80d33e611
