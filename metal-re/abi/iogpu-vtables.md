# IOGPUFamily: virtual method tables, slot order and names

Decoded from `SystemKernelExtensions.kc` (24G830) with `tools/vtable_slot.py`.
Slot offsets are measured from the object vptr, i.e. `__ZTV<class> + 0x10 + offset`,
which is the same offset the decompiled handlers call through (`*(vtable + N)()`).
Names are the collection's own C++ symbols, demangled with llvm-cxxfilt.

## `17IOGPUCommandQueue`

```
== __ZTV17IOGPUCommandQueue (0x149d6848)
  +0x000 -> 0x149ba79e  IOGPUCommandQueue::~IOGPUCommandQueue()
  +0x008 -> 0x149ba7a8  IOGPUCommandQueue::~IOGPUCommandQueue()
  +0x010 -> 0x1499ed7e  IOGPUObject::release(int) const
  +0x018 -> 0x1499ed2e  IOGPUObject::getRetainCount() const
  +0x020 -> 0x1499ed46  IOGPUObject::retain() const
  +0x028 -> 0x1499ed64  IOGPUObject::release() const
  +0x038 -> 0x149ba7e8  IOGPUCommandQueue::getMetaClass() const
  +0x048 -> 0x1499eda0  IOGPUObject::taggedRetain(void const*) const
  +0x050 -> 0x1499edce  IOGPUObject::taggedRelease(void const*) const
  +0x058 -> 0x1499edac  IOGPUObject::taggedRelease(void const*, int) const
  +0x088 -> 0x1499ecf0  IOGPUObject::init()
  +0x090 -> 0x149bac44  IOGPUCommandQueue::free()
  +0x118 -> 0x1499ed20  IOGPUObject::finalize()
  +0x120 -> 0x149bd458  IOGPUCommandQueue::setCurrentDebugBufferShmem(IOGPUDeviceShmem*)
  +0x128 -> 0x149bab88  IOGPUCommandQueue::clientRelease()
  +0x130 -> 0x149bb83e  IOGPUCommandQueue::processSegment(IOGPUSegmentResourceList*, IOGPUKernelCommand const*, IOGPUKernelCommand const*, unsigned char const*, unsigned char const*, IOGPUCommandQueueCommandBufferArgs const*)
  +0x138 -> 0x149bb728  IOGPUCommandQueue::processSegmentKernelCommands(IOGPUSegmentResourceList*, IOGPUKernelCommand const*, IOGPUKernelCommand const*, unsigned char const*, unsigned char const*, IOGPUCommandQueueCommandBufferArgs const*)
  +0x140 -> 0x149bb5b8  IOGPUCommandQueue::processSegmentKernelCommand(IOGPUSegmentResourceList*, IOGPUKernelCommand const*, IOGPUKernelCommand const*, unsigned char const*, unsigned char const*, IOGPUCommandQueueCommandBufferArgs const*)
  +0x148 -> 0x149bb85e  IOGPUCommandQueue::processCommandBuffer(IOGPUCommandQueueCommandBufferArgs const*)
  +0x150 -> 0x149bb58a  IOGPUCommandQueue::setPriority(eIOGPUCommandQueuePriority)
  +0x158 -> 0x149bb45a  IOGPUCommandQueue::setProtectionOptions(unsigned long long)
  +0x160 -> 0x149bb850  IOGPUCommandQueue::parseSegmentList(IOGPUDevice*, IOGPUSegmentResourceListHeader const*, IOGPUDeviceShmem*)
  +0x168 -> 0x149bca60  IOGPUCommandQueue::processKernelCommands(IOGPUKernelCommand const*, IOGPUKernelCommand const*)
  +0x170 -> 0x149bbe10  IOGPUCommandQueue::processKernelCommand(IOGPUKernelCommand const*, IOGPUKernelCommand const*)
  +0x178 -> 0x149ba8e4  IOGPUCommandQueue::init(IOGPU*, IOGPUDevice*, IOGPUDeviceNewCommandQueueArgs*)
  +0x180 -> 0x149bd30c  IOGPUCommandQueue::scrubEvents()
  +0x188 -> 0x149bd68a  IOGPUCommandQueue::affectedByHardwareReset(unsigned int)
  +0x190 -> 0x149bd2e8  IOGPUCommandQueue::setSubmissionError(unsigned int)
  +0x198 -> 0x149bd690  IOGPUCommandQueue::describeDriverAllocations(IOGPUAllocationInfo*)
  +0x1a0 -> 0x149bb590  IOGPUCommandQueue::isOpportunisticWorkload() const
  +0x1a8 -> 0x149bb858  IOGPUCommandQueue::reclaimSegmentList(IOGPUSegmentResourceList*)
  +0x1b0 -> 0x149bab18  IOGPUCommandQueue::clientClose()
  +0x1b8 -> 0x149bcb52  IOGPUCommandQueue::submitCommandBuffer(IOGPUCommandQueueCommandBufferArgs const*)
  +0x1d8 -> 0x149ba74a  IOGPUCommandQueue::MetaClass::~MetaClass()
  +0x1e0 -> 0x149bd696  IOGPUCommandQueue::MetaClass::~MetaClass()
  +0x260 -> 0x149ba828  IOGPUCommandQueue::MetaClass::alloc() const
  +0x2b0 -> 0x149d8c90  IOGPUAllocationInfo::gMetaClass
  +0x2d0 -> 0x149bd76a  IOGPUAllocationInfo::~IOGPUAllocationInfo()
  +0x2d8 -> 0x149bd774  IOGPUAllocationInfo::~IOGPUAllocationInfo()
  +0x308 -> 0x149bd7b4  IOGPUAllocationInfo::getMetaClass() const
  +0x360 -> 0x149bd8d8  IOGPUAllocationInfo::free()
  +0x3e8 -> 0x149bd8b0  IOGPUAllocationInfo::init(IOGPU*)
  +0x408 -> 0x149bd716  IOGPUAllocationInfo::MetaClass::~MetaClass()
  +0x410 -> 0x149becc4  IOGPUAllocationInfo::MetaClass::~MetaClass()
  +0x490 -> 0x149bd7f4  IOGPUAllocationInfo::MetaClass::alloc() const
  +0x4e8 -> 0x149d8cb8  IOGPUMemoryInfoUserClient::gMetaClass
  (46 named slots of 160)

== __ZTVN17IOGPUCommandQueue9MetaClassE (0x149d6a20)
  +0x000 -> 0x149ba74a  IOGPUCommandQueue::MetaClass::~MetaClass()
  +0x008 -> 0x149bd696  IOGPUCommandQueue::MetaClass::~MetaClass()
  +0x088 -> 0x149ba828  IOGPUCommandQueue::MetaClass::alloc() const
  +0x0d8 -> 0x149d8c90  IOGPUAllocationInfo::gMetaClass
  +0x0f8 -> 0x149bd76a  IOGPUAllocationInfo::~IOGPUAllocationInfo()
  +0x100 -> 0x149bd774  IOGPUAllocationInfo::~IOGPUAllocationInfo()
  +0x130 -> 0x149bd7b4  IOGPUAllocationInfo::getMetaClass() const
  +0x188 -> 0x149bd8d8  IOGPUAllocationInfo::free()
  +0x210 -> 0x149bd8b0  IOGPUAllocationInfo::init(IOGPU*)
  +0x230 -> 0x149bd716  IOGPUAllocationInfo::MetaClass::~MetaClass()
  +0x238 -> 0x149becc4  IOGPUAllocationInfo::MetaClass::~MetaClass()
  +0x2b8 -> 0x149bd7f4  IOGPUAllocationInfo::MetaClass::alloc() const
  +0x310 -> 0x149d8cb8  IOGPUMemoryInfoUserClient::gMetaClass
  +0x330 -> 0x149bf54c  IOGPUMemoryInfoUserClient::~IOGPUMemoryInfoUserClient()
  +0x338 -> 0x149bf556  IOGPUMemoryInfoUserClient::~IOGPUMemoryInfoUserClient()
  +0x368 -> 0x149bf596  IOGPUMemoryInfoUserClient::getMetaClass() const
  +0x3b8 -> 0x149bf692  IOGPUMemoryInfoUserClient::init()
  +0x3c0 -> 0x149bf6ba  IOGPUMemoryInfoUserClient::free()
  (18 named slots of 160)
```

## `5IOGPUE`

```
== __ZTV15IOGPUEventFence (0x149d2450)
  +0x000 -> 0x1499fb84  IOGPUEventFence::~IOGPUEventFence()
  +0x008 -> 0x1499fb8a  IOGPUEventFence::~IOGPUEventFence()
  +0x038 -> 0x1499fb90  IOGPUEventFence::getMetaClass() const
  +0x090 -> 0x1499fc5e  IOGPUEventFence::free()
  +0x118 -> 0x1499fc04  IOGPUEventFence::init(IOGPU*, IOGPUCommandQueue*)
  +0x128 -> 0x149a1842  IOGPUEventFence::notifyCLPCIOPerfControl(unsigned long long)
  +0x148 -> 0x1499fb50  IOGPUEventFence::MetaClass::~MetaClass()
  +0x150 -> 0x149a1838  IOGPUEventFence::MetaClass::~MetaClass()
  +0x1d0 -> 0x1499fbd0  IOGPUEventFence::MetaClass::alloc() const
  +0x220 -> 0x149d8818  IOGPUBlockFence::gMetaClass
  +0x228 -> 0x149d87f0  IOGPUEventFence::gMetaClass
  +0x240 -> 0x1499fcf6  IOGPUBlockFence::~IOGPUBlockFence()
  +0x248 -> 0x1499fd00  IOGPUBlockFence::~IOGPUBlockFence()
  +0x278 -> 0x1499fd40  IOGPUBlockFence::getMetaClass() const
  +0x2d0 -> 0x1499ff12  IOGPUBlockFence::free()
  +0x358 -> 0x1499fc04  IOGPUEventFence::init(IOGPU*, IOGPUCommandQueue*)
  +0x360 -> 0x1499ffaa  IOGPUBlockFence::notifyClient()
  +0x368 -> 0x149a02ba  IOGPUBlockFence::notifyCLPCIOPerfControl(unsigned long long)
  +0x370 -> 0x1499fe3c  IOGPUBlockFence::init(IOGPU*, IOGPUCommandQueue*, IOGPUBlockFencePort*, unsigned long long, unsigned long long)
  +0x378 -> 0x1499ff8c  IOGPUBlockFence::getHostTime(unsigned long long*, unsigned long long*)
  +0x380 -> 0x1499ffa0  IOGPUBlockFence::getGPUStartTime() const
  +0x3a0 -> 0x1499fca2  IOGPUBlockFence::MetaClass::~MetaClass()
  +0x3a8 -> 0x149a184a  IOGPUBlockFence::MetaClass::~MetaClass()
  +0x428 -> 0x1499fd80  IOGPUBlockFence::MetaClass::alloc() const
  +0x478 -> 0x149d8840  IOGPUSharedEventFence::gMetaClass
  +0x480 -> 0x149d87f0  IOGPUEventFence::gMetaClass
  +0x498 -> 0x149a04ec  IOGPUSharedEventFence::~IOGPUSharedEventFence()
  +0x4a0 -> 0x149a04f6  IOGPUSharedEventFence::~IOGPUSharedEventFence()
  +0x4d0 -> 0x149a0536  IOGPUSharedEventFence::getMetaClass() const
  (29 named slots of 160)

== __ZTVN15IOGPUEventFence9MetaClassE (0x149d2598)
  +0x000 -> 0x1499fb50  IOGPUEventFence::MetaClass::~MetaClass()
  +0x008 -> 0x149a1838  IOGPUEventFence::MetaClass::~MetaClass()
  +0x088 -> 0x1499fbd0  IOGPUEventFence::MetaClass::alloc() const
  +0x0d8 -> 0x149d8818  IOGPUBlockFence::gMetaClass
  +0x0e0 -> 0x149d87f0  IOGPUEventFence::gMetaClass
  +0x0f8 -> 0x1499fcf6  IOGPUBlockFence::~IOGPUBlockFence()
  +0x100 -> 0x1499fd00  IOGPUBlockFence::~IOGPUBlockFence()
  +0x130 -> 0x1499fd40  IOGPUBlockFence::getMetaClass() const
  +0x188 -> 0x1499ff12  IOGPUBlockFence::free()
  +0x210 -> 0x1499fc04  IOGPUEventFence::init(IOGPU*, IOGPUCommandQueue*)
  +0x218 -> 0x1499ffaa  IOGPUBlockFence::notifyClient()
  +0x220 -> 0x149a02ba  IOGPUBlockFence::notifyCLPCIOPerfControl(unsigned long long)
  +0x228 -> 0x1499fe3c  IOGPUBlockFence::init(IOGPU*, IOGPUCommandQueue*, IOGPUBlockFencePort*, unsigned long long, unsigned long long)
  +0x230 -> 0x1499ff8c  IOGPUBlockFence::getHostTime(unsigned long long*, unsigned long long*)
  +0x238 -> 0x1499ffa0  IOGPUBlockFence::getGPUStartTime() const
  +0x258 -> 0x1499fca2  IOGPUBlockFence::MetaClass::~MetaClass()
  +0x260 -> 0x149a184a  IOGPUBlockFence::MetaClass::~MetaClass()
  +0x2e0 -> 0x1499fd80  IOGPUBlockFence::MetaClass::alloc() const
  +0x330 -> 0x149d8840  IOGPUSharedEventFence::gMetaClass
  +0x338 -> 0x149d87f0  IOGPUEventFence::gMetaClass
  +0x350 -> 0x149a04ec  IOGPUSharedEventFence::~IOGPUSharedEventFence()
  +0x358 -> 0x149a04f6  IOGPUSharedEventFence::~IOGPUSharedEventFence()
  +0x388 -> 0x149a0536  IOGPUSharedEventFence::getMetaClass() const
  +0x3e0 -> 0x149a06fa  IOGPUSharedEventFence::free()
  +0x468 -> 0x1499fc04  IOGPUEventFence::init(IOGPU*, IOGPUCommandQueue*)
  +0x470 -> 0x149a0736  IOGPUSharedEventFence::notifyClient()
  +0x478 -> 0x149a1842  IOGPUEventFence::notifyCLPCIOPerfControl(unsigned long long)
  +0x498 -> 0x149a0498  IOGPUSharedEventFence::MetaClass::~MetaClass()
  +0x4a0 -> 0x149a1854  IOGPUSharedEventFence::MetaClass::~MetaClass()
  (29 named slots of 160)
```

## `11IOGPUDevice`

```
== __ZTV11IOGPUDevice (0x149d49e8)
  +0x000 -> 0x149aefd0  IOGPUDevice::~IOGPUDevice()
  +0x008 -> 0x149aefda  IOGPUDevice::~IOGPUDevice()
  +0x010 -> 0x1499ed7e  IOGPUObject::release(int) const
  +0x018 -> 0x1499ed2e  IOGPUObject::getRetainCount() const
  +0x020 -> 0x1499ed46  IOGPUObject::retain() const
  +0x028 -> 0x1499ed64  IOGPUObject::release() const
  +0x038 -> 0x149af01a  IOGPUDevice::getMetaClass() const
  +0x048 -> 0x1499eda0  IOGPUObject::taggedRetain(void const*) const
  +0x050 -> 0x1499edce  IOGPUObject::taggedRelease(void const*) const
  +0x058 -> 0x1499edac  IOGPUObject::taggedRelease(void const*, int) const
  +0x088 -> 0x1499ecf0  IOGPUObject::init()
  +0x090 -> 0x149af45e  IOGPUDevice::free()
  +0x118 -> 0x149af3fa  IOGPUDevice::finalize()
  +0x120 -> 0x149af128  IOGPUDevice::init(IOGPU*, task*)
  +0x128 -> 0x149af116  IOGPUDevice::init(IOGPU*, task*, unsigned long long)
  +0x130 -> 0x149b1304  IOGPUDevice::set_app_gpu_role(int, eIOGPUAppRole)
  +0x138 -> 0x149b1310  IOGPUDevice::get_app_gpu_role(int, eIOGPUAppRole*)
  +0x140 -> 0x149af612  IOGPUDevice::clientClose()
  +0x148 -> 0x149afc50  IOGPUDevice::shmemWithTask(task*, unsigned long, eIOGPUShmemType)
  +0x150 -> 0x149afd50  IOGPUDevice::create_mtllateevalevent(unsigned long long*)
  +0x158 -> 0x149afd5c  IOGPUDevice::destroy_mtllateevalevent(unsigned int)
  +0x160 -> 0x149af902  IOGPUDevice::describeDriverAllocations(IOGPUAllocationInfo*)
  +0x168 -> 0x149affbc  IOGPUDevice::scrubEvents()
  +0x170 -> 0x149b1180  IOGPUDevice::addStampIndex(int)
  +0x178 -> 0x149b1186  IOGPUDevice::removeStampIndex(int)
  +0x180 -> 0x149b115c  IOGPUDevice::createUserGPUTask(task*)
  +0x1a0 -> 0x149aef7c  IOGPUDevice::MetaClass::~MetaClass()
  +0x1a8 -> 0x149b1c72  IOGPUDevice::MetaClass::~MetaClass()
  +0x228 -> 0x149af05a  IOGPUDevice::MetaClass::alloc() const
  +0x288 -> 0x149b12b6  ___copy_helper_block_8_32c27_ZTS11OSSharedPtrI7OSArrayE
  +0x290 -> 0x149b12d3  ___destroy_helper_block_8_32c27_ZTS11OSSharedPtrI7OSArrayE
  +0x298 -> 0x149c61f3  IOGPUSysMemory::makeUntracked() [clone .cold.1]+0x31cb
  +0x2a8 -> 0x149d8a98  IOGPUGroupMemory::gMetaClass
  +0x2b0 -> 0x149d85c0  IOGPUMemory::gMetaClass
  +0x2c8 -> 0x149b1f1a  IOGPUGroupMemory::~IOGPUGroupMemory()
  +0x2d0 -> 0x149b1f50  IOGPUGroupMemory::~IOGPUGroupMemory()
  +0x2d8 -> 0x1499ed7e  IOGPUObject::release(int) const
  +0x2e0 -> 0x1499ed2e  IOGPUObject::getRetainCount() const
  +0x2e8 -> 0x1499ed46  IOGPUObject::retain() const
  +0x2f0 -> 0x1499ed64  IOGPUObject::release() const
  +0x300 -> 0x149b1f90  IOGPUGroupMemory::getMetaClass() const
  +0x310 -> 0x1499eda0  IOGPUObject::taggedRetain(void const*) const
  +0x318 -> 0x1499edce  IOGPUObject::taggedRelease(void const*) const
  +0x320 -> 0x1499edac  IOGPUObject::taggedRelease(void const*, int) const
  +0x350 -> 0x1499ecf0  IOGPUObject::init()
  +0x358 -> 0x149b225a  IOGPUGroupMemory::free()
  +0x3e0 -> 0x14994fe2  IOGPUMemory::finalize()
  +0x3e8 -> 0x14994f86  IOGPUMemory::init(IOGPU*)
  +0x3f0 -> 0x149b4882  IOGPUMemory::getLength() const
  +0x3f8 -> 0x149b2370  IOGPUGroupMemory::createGPUMappingInTask(IOGPUTask*, unsigned long long)
  +0x400 -> 0x149b2378  IOGPUGroupMemory::createGPUMappingInTask(IOGPUTask*, unsigned long long, unsigned int)
  +0x408 -> 0x149b2380  IOGPUGroupMemory::createGPUMappingInTaskAtAddressLength(IOGPUTask*, unsigned long long, unsigned long long, unsigned long long)
  +0x410 -> 0x149b2388  IOGPUGroupMemory::setPurgeable(unsigned int, unsigned int*)
  +0x418 -> 0x14995ab8  IOGPUMemory::replace_backing_bytes(task*, unsigned long long, unsigned long long)
  +0x420 -> 0x14995ac4  IOGPUMemory::replace_backing_ranges(task*, IOVirtualRange*, unsigned int, bool)
  +0x428 -> 0x14995906  IOGPUMemory::describeAllocation(OSDictionary*)
  +0x430 -> 0x149b3a1c  IOGPUGroupMemory::wire()
  +0x438 -> 0x149b436a  IOGPUGroupMemory::unwire()
  +0x440 -> 0x149b486e  IOGPUGroupMemory::get_iomd_ptr() const
  +0x448 -> 0x1499543e  IOGPUMemory::createGPUMappingInTaskAtAddressLengthAlignment(IOGPUTask*, unsigned long long, unsigned long long, unsigned long long, unsigned int)
  +0x468 -> 0x149b1d6a  IOGPUGroupMemory::MetaClass::~MetaClass()
  +0x470 -> 0x149b4878  IOGPUGroupMemory::MetaClass::~MetaClass()
  +0x4f0 -> 0x149b1fd0  IOGPUGroupMemory::MetaClass::alloc() const
  (63 named slots of 160)

== __ZTVN11IOGPUDevice9MetaClassE (0x149d4b88)
  +0x000 -> 0x149aef7c  IOGPUDevice::MetaClass::~MetaClass()
  +0x008 -> 0x149b1c72  IOGPUDevice::MetaClass::~MetaClass()
  +0x088 -> 0x149af05a  IOGPUDevice::MetaClass::alloc() const
  +0x0e8 -> 0x149b12b6  ___copy_helper_block_8_32c27_ZTS11OSSharedPtrI7OSArrayE
  +0x0f0 -> 0x149b12d3  ___destroy_helper_block_8_32c27_ZTS11OSSharedPtrI7OSArrayE
  +0x0f8 -> 0x149c61f3  IOGPUSysMemory::makeUntracked() [clone .cold.1]+0x31cb
  +0x108 -> 0x149d8a98  IOGPUGroupMemory::gMetaClass
  +0x110 -> 0x149d85c0  IOGPUMemory::gMetaClass
  +0x128 -> 0x149b1f1a  IOGPUGroupMemory::~IOGPUGroupMemory()
  +0x130 -> 0x149b1f50  IOGPUGroupMemory::~IOGPUGroupMemory()
  +0x138 -> 0x1499ed7e  IOGPUObject::release(int) const
  +0x140 -> 0x1499ed2e  IOGPUObject::getRetainCount() const
  +0x148 -> 0x1499ed46  IOGPUObject::retain() const
  +0x150 -> 0x1499ed64  IOGPUObject::release() const
  +0x160 -> 0x149b1f90  IOGPUGroupMemory::getMetaClass() const
  +0x170 -> 0x1499eda0  IOGPUObject::taggedRetain(void const*) const
  +0x178 -> 0x1499edce  IOGPUObject::taggedRelease(void const*) const
  +0x180 -> 0x1499edac  IOGPUObject::taggedRelease(void const*, int) const
  +0x1b0 -> 0x1499ecf0  IOGPUObject::init()
  +0x1b8 -> 0x149b225a  IOGPUGroupMemory::free()
  +0x240 -> 0x14994fe2  IOGPUMemory::finalize()
  +0x248 -> 0x14994f86  IOGPUMemory::init(IOGPU*)
  +0x250 -> 0x149b4882  IOGPUMemory::getLength() const
  +0x258 -> 0x149b2370  IOGPUGroupMemory::createGPUMappingInTask(IOGPUTask*, unsigned long long)
  +0x260 -> 0x149b2378  IOGPUGroupMemory::createGPUMappingInTask(IOGPUTask*, unsigned long long, unsigned int)
  +0x268 -> 0x149b2380  IOGPUGroupMemory::createGPUMappingInTaskAtAddressLength(IOGPUTask*, unsigned long long, unsigned long long, unsigned long long)
  +0x270 -> 0x149b2388  IOGPUGroupMemory::setPurgeable(unsigned int, unsigned int*)
  +0x278 -> 0x14995ab8  IOGPUMemory::replace_backing_bytes(task*, unsigned long long, unsigned long long)
  +0x280 -> 0x14995ac4  IOGPUMemory::replace_backing_ranges(task*, IOVirtualRange*, unsigned int, bool)
  +0x288 -> 0x14995906  IOGPUMemory::describeAllocation(OSDictionary*)
  +0x290 -> 0x149b3a1c  IOGPUGroupMemory::wire()
  +0x298 -> 0x149b436a  IOGPUGroupMemory::unwire()
  +0x2a0 -> 0x149b486e  IOGPUGroupMemory::get_iomd_ptr() const
  +0x2a8 -> 0x1499543e  IOGPUMemory::createGPUMappingInTaskAtAddressLengthAlignment(IOGPUTask*, unsigned long long, unsigned long long, unsigned long long, unsigned int)
  +0x2c8 -> 0x149b1d6a  IOGPUGroupMemory::MetaClass::~MetaClass()
  +0x2d0 -> 0x149b4878  IOGPUGroupMemory::MetaClass::~MetaClass()
  +0x350 -> 0x149b1fd0  IOGPUGroupMemory::MetaClass::alloc() const
  +0x3a8 -> 0x149d8ac0  IOGPUStatistics::gMetaClass
  +0x3c8 -> 0x149b4956  IOGPUStatistics::~IOGPUStatistics()
  +0x3d0 -> 0x149b4960  IOGPUStatistics::~IOGPUStatistics()
  +0x400 -> 0x149b49a0  IOGPUStatistics::getMetaClass() const
  +0x458 -> 0x149b4dca  IOGPUStatistics::free()
  +0x4e0 -> 0x149b4a9c  IOGPUStatistics::init(IOGPU*)
  +0x4e8 -> 0x149b5104  IOGPUStatistics::writePerformanceStats(OSDictionary*, bool)
  +0x4f0 -> 0x149b4f04  IOGPUStatistics::setupIOReporters()
  +0x4f8 -> 0x149b4e18  IOGPUStatistics::setupChannels()
  (46 named slots of 160)
```

## `21IOGPUDeviceUserClient`

```
== __ZTV21IOGPUDeviceUserClient (0x149ce7c0)
  +0x000 -> 0x14997da4  IOGPUDeviceUserClient::~IOGPUDeviceUserClient()
  +0x008 -> 0x14997dae  IOGPUDeviceUserClient::~IOGPUDeviceUserClient()
  +0x038 -> 0x14997dee  IOGPUDeviceUserClient::getMetaClass() const
  +0x090 -> 0x14997fdc  IOGPUDeviceUserClient::free()
  (4 named slots of 160)

== __ZTVN21IOGPUDeviceUserClient9MetaClassE (0x149cf150)
  +0x000 -> 0x14997d50  IOGPUDeviceUserClient::MetaClass::~MetaClass()
  +0x008 -> 0x1499a38c  IOGPUDeviceUserClient::MetaClass::~MetaClass()
  +0x088 -> 0x14997e2e  IOGPUDeviceUserClient::MetaClass::alloc() const
  +0x0e0 -> 0x14998258  IOGPUDeviceUserClient::s_get_config(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x0f8 -> 0x14998320  IOGPUDeviceUserClient::s_get_name(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x110 -> 0x14998348  IOGPUDeviceUserClient::s_get_event_machine(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x128 -> 0x149983ea  IOGPUDeviceUserClient::s_get_surface_info(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x140 -> 0x14998406  IOGPUDeviceUserClient::s_get_current_trace_filter(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x158 -> 0x1499842e  IOGPUDeviceUserClient::s_get_device_info(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x170 -> 0x149984ee  IOGPUDeviceUserClient::s_get_next_gid_group(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x188 -> 0x14998534  IOGPUDeviceUserClient::s_set_api_property(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x1a0 -> 0x149985aa  IOGPUDeviceUserClient::s_new_command_queue(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x1b8 -> 0x149987c0  IOGPUDeviceUserClient::s_delete_command_queue(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x1d0 -> 0x14998838  IOGPUDeviceUserClient::s_new_resource(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x1e8 -> 0x14998964  IOGPUDeviceUserClient::s_delete_resource(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x200 -> 0x1499897c  IOGPUDeviceUserClient::s_finish_object_event(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x218 -> 0x14998996  IOGPUDeviceUserClient::s_set_resource_purgeable(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x248 -> 0x149989b4  IOGPUDeviceUserClient::s_create_shmem(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x260 -> 0x149989da  IOGPUDeviceUserClient::s_destroy_shmem(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x278 -> 0x149989f2  IOGPUDeviceUserClient::s_create_notificationqueue(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x290 -> 0x14998a10  IOGPUDeviceUserClient::s_destroy_notificationqueue(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x2a8 -> 0x14998a28  IOGPUDeviceUserClient::s_get_shared_info(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x2f0 -> 0x14998a3e  IOGPUDeviceUserClient::s_create_mtlfence(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x308 -> 0x14998a54  IOGPUDeviceUserClient::s_destroy_mtlfence(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x320 -> 0x14998a6c  IOGPUDeviceUserClient::s_create_mtlevent(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x338 -> 0x14998a88  IOGPUDeviceUserClient::s_destroy_mtlevent(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x350 -> 0x14998aa0  IOGPUDeviceUserClient::s_get_memory_data(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x368 -> 0x14998ab6  IOGPUDeviceUserClient::s_unsupported(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x380 -> 0x14998ac2  IOGPUDeviceUserClient::s_get_allocated_size(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x398 -> 0x14998ad8  IOGPUDeviceUserClient::s_set_notification_queue(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x3b0 -> 0x14998b5e  IOGPUDeviceUserClient::s_submit_command_buffers(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x3c8 -> 0x14998d1a  IOGPUDeviceUserClient::s_set_priority_and_background(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x3e0 -> 0x14998d90  IOGPUDeviceUserClient::s_set_quality_of_service(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x3f8 -> 0x14998e08  IOGPUDeviceUserClient::s_create_mtllateevalevent(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x410 -> 0x14998e24  IOGPUDeviceUserClient::s_destroy_mtllateevalevent(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x428 -> 0x14998e42  IOGPUDeviceUserClient::s_async_signal_mtlLateEvalevent(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x440 -> 0x14998ec8  IOGPUDeviceUserClient::s_query_mtlLateEvalevent(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x458 -> 0x14998f54  IOGPUDeviceUserClient::s_set_display_params_for_gpu(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x470 -> 0x14998f70  IOGPUDeviceUserClient::s_set_app_gpu_role(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x488 -> 0x14998f92  IOGPUDeviceUserClient::s_get_app_gpu_role(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x4a0 -> 0x14998fd8  IOGPUDeviceUserClient::s_set_resource_owner_identity(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x4b8 -> 0x14998ff2  IOGPUDeviceUserClient::s_create_resource_iosurface(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x4d0 -> 0x14999086  IOGPUDeviceUserClient::s_resource_detach_backing(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  +0x4e8 -> 0x1499909e  IOGPUDeviceUserClient::s_resource_replace_backing_bytes(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)
  (44 named slots of 160)
```

## `15IOGPUSurfaceMTL`

```
== __ZTV15IOGPUSurfaceMTL (0x149d0150)
  +0x000 -> 0x1499a716  IOGPUSurfaceMTL::~IOGPUSurfaceMTL()
  +0x008 -> 0x1499a720  IOGPUSurfaceMTL::~IOGPUSurfaceMTL()
  +0x038 -> 0x1499a760  IOGPUSurfaceMTL::getMetaClass() const
  +0x090 -> 0x1499afa4  IOGPUSurfaceMTL::free()
  (4 named slots of 160)

== __ZTVN15IOGPUSurfaceMTL9MetaClassE (0x149d0ae8)
  +0x000 -> 0x1499a6c2  IOGPUSurfaceMTL::MetaClass::~MetaClass()
  +0x008 -> 0x1499c7de  IOGPUSurfaceMTL::MetaClass::~MetaClass()
  +0x088 -> 0x1499a7a0  IOGPUSurfaceMTL::MetaClass::alloc() const
  +0x0d8 -> 0x1499a85c  IOGPUSurfaceMTL::s_signal_shared_event(IOGPUSurfaceMTL*, void*, IOExternalMethodArguments*)
  +0x100 -> 0x1499a87c  IOGPUSurfaceMTL::surface_read_lock_options(unsigned int, IOAccelSurfaceInformation*, unsigned long long*)
  +0x130 -> 0x1499a88c  IOGPUSurfaceMTL::surface_read_unlock_options(unsigned int)
  +0x160 -> 0x1499a894  IOGPUSurfaceMTL::get_state(eIOAccelSurfaceStateBits*)
  +0x190 -> 0x1499a8bc  IOGPUSurfaceMTL::surface_write_lock_options(unsigned int, IOAccelSurfaceInformation*, unsigned long long*)
  +0x1c0 -> 0x1499a8cc  IOGPUSurfaceMTL::surface_write_unlock_options(unsigned int)
  +0x1f0 -> 0x1499a8d4  IOGPUSurfaceMTL::surface_read(IOAccelSurfaceReadData*, unsigned long long)
  +0x250 -> 0x1499a8e0  IOGPUSurfaceMTL::set_id_mode(unsigned int, unsigned int)
  +0x280 -> 0x1499aaf6  IOGPUSurfaceMTL::set_scale(unsigned int, IOAccelSurfaceScaling*, unsigned long long)
  +0x2b0 -> 0x1499ab5c  IOGPUSurfaceMTL::set_shape(eIOAccelSurfaceShapeBits, unsigned int, IOAccelDeviceRegion*, unsigned long long)
  +0x2e0 -> 0x1499ab82  IOGPUSurfaceMTL::surface_flush(unsigned int, unsigned int)
  +0x310 -> 0x1499ab8e  IOGPUSurfaceMTL::surface_query_lock()
  +0x340 -> 0x1499ab96  IOGPUSurfaceMTL::surface_read_lock(IOAccelSurfaceInformation*, unsigned long long*)
  +0x370 -> 0x1499aba6  IOGPUSurfaceMTL::surface_read_unlock()
  +0x3a0 -> 0x1499abae  IOGPUSurfaceMTL::surface_write_lock(IOAccelSurfaceInformation*, unsigned long long*)
  +0x3d0 -> 0x1499abbe  IOGPUSurfaceMTL::surface_write_unlock()
  +0x400 -> 0x1499abc6  IOGPUSurfaceMTL::surface_control(unsigned int, unsigned int, unsigned int*)
  +0x488 -> 0x1499b950  IOGPUSurfaceMTL::s_set_shape(IOGPUSurfaceMTL*, void*, IOExternalMethodArguments*)
  +0x4a0 -> 0x149d8700  IOSurfaceMTLSharedEventFence::gMetaClass
  +0x4c0 -> 0x1499c606  IOSurfaceMTLSharedEventFence::~IOSurfaceMTLSharedEventFence()
  +0x4c8 -> 0x1499c610  IOSurfaceMTLSharedEventFence::~IOSurfaceMTLSharedEventFence()
  +0x4f8 -> 0x1499c650  IOSurfaceMTLSharedEventFence::getMetaClass() const
  (25 named slots of 160)
```

## `13IOGPUKernel`: no vtable decoded
## `15IOGPUSysMemory`: no vtable decoded
## `13IOGPUEventFence`: no vtable decoded
## `9IOGPUTask`

```
== __ZTV9IOGPUTask (0x149d5b10)
  +0x000 -> 0x149b684e  IOGPUTask::~IOGPUTask()
  +0x008 -> 0x149b6858  IOGPUTask::~IOGPUTask()
  +0x010 -> 0x1499ed7e  IOGPUObject::release(int) const
  +0x018 -> 0x1499ed2e  IOGPUObject::getRetainCount() const
  +0x020 -> 0x1499ed46  IOGPUObject::retain() const
  +0x028 -> 0x1499ed64  IOGPUObject::release() const
  +0x038 -> 0x149b6898  IOGPUTask::getMetaClass() const
  +0x048 -> 0x1499eda0  IOGPUObject::taggedRetain(void const*) const
  +0x050 -> 0x1499edce  IOGPUObject::taggedRelease(void const*) const
  +0x058 -> 0x1499edac  IOGPUObject::taggedRelease(void const*, int) const
  +0x088 -> 0x1499ecf0  IOGPUObject::init()
  +0x090 -> 0x149b6a50  IOGPUTask::free()
  +0x118 -> 0x1499ed20  IOGPUObject::finalize()
  +0x120 -> 0x149b6994  IOGPUTask::init(IOGPU*, task*, unsigned int, IORangeAllocator**)
  +0x128 -> 0x149b6b62  IOGPUTask::allocate(IOGPUMemoryMap*)
  +0x130 -> 0x149b6c5c  IOGPUTask::deallocate(IOGPUMemoryMap*, unsigned long long)
  +0x138 -> 0x149b6d22  IOGPUTask::reserve(unsigned int, unsigned long long, unsigned long long)
  +0x140 -> 0x149b6f18  IOGPUTask::describeDriverAllocations(IOGPUAllocationInfo*)
  +0x160 -> 0x149b67fa  IOGPUTask::MetaClass::~MetaClass()
  +0x168 -> 0x149b6f28  IOGPUTask::MetaClass::~MetaClass()
  +0x1e8 -> 0x149b68d8  IOGPUTask::MetaClass::alloc() const
  +0x238 -> 0x149d8bb0  IOGPU::gMetaClass
  +0x240 -> 0x14a1a160  IOGPUGroupMemory::addMemoryFromResources(IOGPUResource**, unsigned int)::__desc+0x3f17c
  +0x258 -> 0x149b6fde  IOGPU::~IOGPU()
  +0x260 -> 0x149b6fe4  IOGPU::~IOGPU()
  +0x290 -> 0x149b6fea  IOGPU::getMetaClass() const
  +0x2e8 -> 0x149b862a  IOGPU::free()
  (27 named slots of 160)

== __ZTVN9IOGPUTask9MetaClassE (0x149d5c70)
  +0x000 -> 0x149b67fa  IOGPUTask::MetaClass::~MetaClass()
  +0x008 -> 0x149b6f28  IOGPUTask::MetaClass::~MetaClass()
  +0x088 -> 0x149b68d8  IOGPUTask::MetaClass::alloc() const
  +0x0d8 -> 0x149d8bb0  IOGPU::gMetaClass
  +0x0e0 -> 0x14a1a160  IOGPUGroupMemory::addMemoryFromResources(IOGPUResource**, unsigned int)::__desc+0x3f17c
  +0x0f8 -> 0x149b6fde  IOGPU::~IOGPU()
  +0x100 -> 0x149b6fe4  IOGPU::~IOGPU()
  +0x130 -> 0x149b6fea  IOGPU::getMetaClass() const
  +0x188 -> 0x149b862a  IOGPU::free()
  (9 named slots of 160)
```

## `21IOGPUCommandDescriptor`: no vtable decoded
## `25IOGPUSegmentResourceList`: no vtable decoded
