# AppleIntelICLGraphics: virtual method tables (Intel iGPU accelerator, kernel side)

Decoded from `SystemKernelExtensions.kc` (24G830) with `tools/vtable_slot.py`,
loading `IOAcceleratorFamily2` symbols too because these classes inherit most of
their slots from it. Slot offsets are from the object vptr.

Read the trailing counts, not just the rows: "named" slots have a symbol, "unnamed"
slots resolve to code with no symbol in either entry (outlined thunks), and
"unresolved" slots are fixups this reader will not decode. A class showing few named
slots is mostly inherited or thunked, which is a fact about the build rather than
about the class.

## `16IGAccel2DContext`

```
== __ZTV16IGAccel2DContext (0x14256930)
  +0x000 -> 0x14142486  IGAccel2DContext::~IGAccel2DContext()
  +0x008 -> 0x14142490  IGAccel2DContext::~IGAccel2DContext()
  +0x038 -> 0x141424d0  IGAccel2DContext::getMetaClass() const
  +0x090 -> 0x1484b6c6  IOAccelContext2::free()
  (4 named, 92 unnamed, 0 unresolved, of 96 slots)

== __ZTVN16IGAccel2DContext9MetaClassE (0x142574c8)
  +0x000 -> 0x14142432  IGAccel2DContext::MetaClass::~MetaClass()
  +0x008 -> 0x1414308a  IGAccel2DContext::MetaClass::~MetaClass()
  +0x088 -> 0x14142510  IGAccel2DContext::MetaClass::alloc() const
  +0x0d8 -> 0x14270d38  IGAccelTask::gMetaClass
  +0x0e0 -> 0x148c4598  IOAccelTask::gMetaClass
  +0x0f8 -> 0x141434bc  IGAccelTask::~IGAccelTask()
  +0x100 -> 0x141434c6  IGAccelTask::~IGAccelTask()
  +0x120 -> 0x14143c1a  IGAccelTask::release() const
  +0x130 -> 0x14143506  IGAccelTask::getMetaClass() const
  +0x188 -> 0x14143b04  IGAccelTask::free()
  +0x210 -> 0x1487c2b8  IOAccelTask::init(IOGraphicsAccelerator2*, unsigned int, IORangeAllocator**)
  +0x218 -> 0x1487c92e  IOAccelTask::freeToAllocGPUAddress(IOAccelMemoryMap*)
  +0x220 -> 0x1487cbd2  IOAccelTask::freeAllGPUMappings()
  +0x228 -> 0x1487ce14  IOAccelTask::freeAllSysMemoryMappings()
  +0x230 -> 0x1487cd3a  IOAccelTask::freeAllVidMemoryMappings()
  +0x238 -> 0x1487c754  IOAccelTask::allocate(IOAccelMemoryMap const*)
  +0x240 -> 0x1487c81c  IOAccelTask::deallocate(IOAccelMemoryMap const*, unsigned long long)
  +0x248 -> 0x1487c88a  IOAccelTask::reserve(unsigned int, unsigned long long, unsigned long long)
  +0x250 -> 0x14143d04  IGAccelTask::describeDriverAllocations(IOAccelAllocationInfo*)
  +0x258 -> 0x1487d2cc  IOAccelTask::_RESERVEDIOAccelTask0()
  +0x260 -> 0x1487d2e0  IOAccelTask::_RESERVEDIOAccelTask1()
  +0x268 -> 0x1487d2f6  IOAccelTask::_RESERVEDIOAccelTask2()
  +0x270 -> 0x1487d30c  IOAccelTask::_RESERVEDIOAccelTask3()
  +0x278 -> 0x1487d322  IOAccelTask::_RESERVEDIOAccelTask4()
  +0x280 -> 0x1487d338  IOAccelTask::_RESERVEDIOAccelTask5()
  +0x288 -> 0x1487ca4e  IOAccelTask::freeWaitToAllocGPUAddress(IOAccelMemoryMap*, bool)
  +0x2a8 -> 0x14143468  IGAccelTask::MetaClass::~MetaClass()
  +0x2b0 -> 0x141441f2  IGAccelTask::MetaClass::~MetaClass()
  (28 named, 62 unnamed, 6 unresolved, of 96 slots)
```

## `19IGAccelCommandQueue`

```
== __ZTV19IGAccelCommandQueue (0x1425ebd0)
  +0x000 -> 0x1416932e  IGAccelCommandQueue::~IGAccelCommandQueue()
  +0x008 -> 0x14169338  IGAccelCommandQueue::~IGAccelCommandQueue()
  +0x038 -> 0x14169378  IGAccelCommandQueue::getMetaClass() const
  +0x090 -> 0x14887ff8  IOAccelCommandQueue::free()
  (4 named, 92 unnamed, 0 unresolved, of 96 slots)

== __ZTVN19IGAccelCommandQueue9MetaClassE (0x1425f670)
  +0x000 -> 0x14169248  IGAccelCommandQueue::MetaClass::~MetaClass()
  +0x008 -> 0x1416a324  IGAccelCommandQueue::MetaClass::~MetaClass()
  +0x088 -> 0x141693b8  IGAccelCommandQueue::MetaClass::alloc() const
  +0x0e0 -> 0x142713a0  IGAccelVideoContextMain::gMetaClass
  +0x0e8 -> 0x14271700  IGAccelVideoContext::gMetaClass
  +0x100 -> 0x1416fdb4  IGAccelVideoContextMain::~IGAccelVideoContextMain()
  +0x108 -> 0x1416fdbe  IGAccelVideoContextMain::~IGAccelVideoContextMain()
  +0x138 -> 0x1416fdfe  IGAccelVideoContextMain::getMetaClass() const
  +0x190 -> 0x1484b6c6  IOAccelContext2::free()
  (9 named, 83 unnamed, 4 unresolved, of 96 slots)
```

## `12IGAccelDevice`: no vtable decoded

## `16IGAccelCLContext`

```
== __ZTV16IGAccelCLContext (0x14255880)
  +0x000 -> 0x1413f5e2  IGAccelCLContext::~IGAccelCLContext()
  +0x008 -> 0x1413f610  IGAccelCLContext::~IGAccelCLContext()
  +0x038 -> 0x1413f66a  IGAccelCLContext::getMetaClass() const
  +0x090 -> 0x1484b6c6  IOAccelContext2::free()
  (4 named, 92 unnamed, 0 unresolved, of 96 slots)

== __ZTVN16IGAccelCLContext9MetaClassE (0x14256438)
  +0x000 -> 0x1413f4a6  IGAccelCLContext::MetaClass::~MetaClass()
  +0x008 -> 0x14141db8  IGAccelCLContext::MetaClass::~MetaClass()
  +0x088 -> 0x1413f6aa  IGAccelCLContext::MetaClass::alloc() const
  +0x0e0 -> 0x1413f7c4  IGAccelCLContext::map_user_memory(IntelCLMapUserMemoryIn*, IntelCLMapUserMemoryOut*, unsigned long long, unsigned long long*)
  +0x110 -> 0x1413fa34  IGAccelCLContext::unmap_user_memory(IntelCLUnmapUserMemoryIn*, unsigned long long)
  +0x140 -> 0x1413fc44  IGAccelCLContext::get_wa_table(_WA_TABLE*, _WA_TABLE*, unsigned long long, unsigned long long*)
  +0x170 -> 0x1413fc70  IGAccelCLContext::get_timestamp(unsigned long long*, unsigned long long*)
  +0x1a0 -> 0x1413fcde  IGAccelCLContext::telemetryOperation(TelemetryOperation*, TelemetryOperation*, unsigned long long, unsigned long long*)
  +0x1d0 -> 0x1413fd46  IGAccelCLContext::telemetryInitOABuffer(MDAPIInitOABufferOp*, MDAPIInitOABufferOp*, unsigned long long, unsigned long long*)
  +0x200 -> 0x1413fd74  IGAccelCLContext::telemetryReadOABuffer(MDAPIReadOABufferOpIn*, MDAPIReadOABufferOpOut*, unsigned long long, unsigned long long*)
  +0x230 -> 0x1413fd96  IGAccelCLContext::telemetryMapOABufferMemory(IntelDeviceMapStatsMemInOut*, IntelDeviceMapStatsMemInOut*, unsigned long long, unsigned long long*)
  +0x258 -> 0x1413fed0  IGAccelCLContext::process_token_SetFence(IOAccelCommandStreamInfo&)
  +0x270 -> 0x141c35e8  IGHardwareContext::free() [clone .cold.2]+0x293
  +0x278 -> 0x1413ffcc  IGAccelCLContext::process_token_IndirectStateBaseAddress(IOAccelCommandStreamInfo&)
  +0x290 -> 0x141c35ff  IGHardwareContext::free() [clone .cold.2]+0x2aa
  +0x298 -> 0x1414031a  IGAccelCLContext::process_token_MILoadRegMem(IOAccelCommandStreamInfo&)
  +0x2b0 -> 0x141c3626  IGHardwareContext::free() [clone .cold.2]+0x2d1
  +0x2b8 -> 0x14140454  IGAccelCLContext::process_token_ISHIndirectPatch(IOAccelCommandStreamInfo&)
  +0x2d0 -> 0x141c3641  IGHardwareContext::free() [clone .cold.2]+0x2ec
  +0x2d8 -> 0x14140552  IGAccelCLContext::process_token_SurfaceStatePatch(IOAccelCommandStreamInfo&)
  +0x2f0 -> 0x141c3660  IGHardwareContext::free() [clone .cold.2]+0x30b
  +0x2f8 -> 0x1414084e  IGAccelCLContext::process_token_PipeControl(IOAccelCommandStreamInfo&)
  (22 named, 23 unnamed, 51 unresolved, of 96 slots)
```

## `24IGAccelCommandDescriptor`

```
== __ZTV24IGAccelCommandDescriptor (0x1425eb40)
  +0x000 -> 0x141688da  IGAccelCommandDescriptor::init(IOGraphicsAccelerator2*)
  +0x008 -> 0x14168922  IGAccelCommandDescriptor::~IGAccelCommandDescriptor()
  +0x010 -> 0x14168928  IGAccelCommandDescriptor::~IGAccelCommandDescriptor()
  +0x030 -> 0x1416893c  IGBlockFenceManager::~IGBlockFenceManager()
  +0x038 -> 0x1416897a  IGBlockFenceManager::~IGBlockFenceManager()
  +0x058 -> 0x14168aa8  IGHashTable<unsigned long long, PerThreadInfo*, IGHashTraits<unsigned long long>, IGIOMallocAllocatorPolicy>::~IGHashTable()
  +0x060 -> 0x14168bf4  IGHashTable<unsigned long long, PerThreadInfo*, IGHashTraits<unsigned long long>, IGIOMallocAllocatorPolicy>::~IGHashTable()
  +0x070 -> 0x14271378  IGAccelCommandQueue::gMetaClass
  +0x078 -> 0x148c4688  IOAccelCommandQueue::gMetaClass
  +0x090 -> 0x1416932e  IGAccelCommandQueue::~IGAccelCommandQueue()
  +0x098 -> 0x14169338  IGAccelCommandQueue::~IGAccelCommandQueue()
  +0x0c8 -> 0x14169378  IGAccelCommandQueue::getMetaClass() const
  +0x120 -> 0x14887ff8  IOAccelCommandQueue::free()
  (13 named, 74 unnamed, 9 unresolved, of 96 slots)
```

## `17IGAccelBlockFence`

```
== __ZTV17IGAccelBlockFence (0x14263648)
  +0x000 -> 0x1418716c  IGAccelBlockFence::~IGAccelBlockFence()
  +0x008 -> 0x14187176  IGAccelBlockFence::~IGAccelBlockFence()
  +0x038 -> 0x141871b6  IGAccelBlockFence::getMetaClass() const
  +0x090 -> 0x14860c40  IOAccelBlockFence::free()
  +0x118 -> 0x1486099e  IOAccelEventFence::init(IOGraphicsAccelerator2*, IOAccelSubmitter2*)
  +0x120 -> 0x14860c8c  IOAccelBlockFence::notifyClient()
  +0x128 -> 0x141872b2  IGAccelBlockFence::init(IOGraphicsAccelerator2*, IOAccelSubmitter2*, IOAccelBlockFencePort2*, unsigned long long, unsigned long long)
  +0x130 -> 0x141872f8  IGAccelBlockFence::getHostTime(unsigned long long*, unsigned long long*)
  +0x150 -> 0x14187118  IGAccelBlockFence::MetaClass::~MetaClass()
  +0x158 -> 0x141876cc  IGAccelBlockFence::MetaClass::~MetaClass()
  +0x1d8 -> 0x141871f6  IGAccelBlockFence::MetaClass::alloc() const
  +0x228 -> 0x142715b8  IGHardwareRingBufferBlit::gMetaClass
  +0x230 -> 0x14271468  IGHardwareRingBuffer::gMetaClass
  +0x248 -> 0x141877a0  IGHardwareRingBufferBlit::~IGHardwareRingBufferBlit()
  +0x250 -> 0x141877aa  IGHardwareRingBufferBlit::~IGHardwareRingBufferBlit()
  +0x280 -> 0x141877ea  IGHardwareRingBufferBlit::getMetaClass() const
  +0x2d8 -> 0x1417ad48  IGHardwareRingBuffer::free()
  (17 named, 73 unnamed, 6 unresolved, of 96 slots)

== __ZTVN17IGAccelBlockFence9MetaClassE (0x14263798)
  +0x000 -> 0x14187118  IGAccelBlockFence::MetaClass::~MetaClass()
  +0x008 -> 0x141876cc  IGAccelBlockFence::MetaClass::~MetaClass()
  +0x088 -> 0x141871f6  IGAccelBlockFence::MetaClass::alloc() const
  +0x0d8 -> 0x142715b8  IGHardwareRingBufferBlit::gMetaClass
  +0x0e0 -> 0x14271468  IGHardwareRingBuffer::gMetaClass
  +0x0f8 -> 0x141877a0  IGHardwareRingBufferBlit::~IGHardwareRingBufferBlit()
  +0x100 -> 0x141877aa  IGHardwareRingBufferBlit::~IGHardwareRingBufferBlit()
  +0x130 -> 0x141877ea  IGHardwareRingBufferBlit::getMetaClass() const
  +0x188 -> 0x1417ad48  IGHardwareRingBuffer::free()
  +0x210 -> 0x1417c298  IGHardwareRingBuffer::submitBatchBuffer(unsigned long long, unsigned int, unsigned int*, unsigned int, bool, bool)
  +0x218 -> 0x14187976  IGHardwareRingBufferBlit::waitForSemaphore(unsigned int, unsigned int)
  +0x220 -> 0x1417bd06  IGHardwareRingBuffer::getFlushSpace()
  +0x228 -> 0x1417bd12  IGHardwareRingBuffer::writeFlush()
  +0x230 -> 0x1417c5b8  IGHardwareRingBuffer::submitToRing()
  +0x238 -> 0x1417b7e4  IGHardwareRingBuffer::commitStampCommand(unsigned int, bool)
  +0x240 -> 0x1417b7d8  IGHardwareRingBuffer::getStampSpace()
  +0x248 -> 0x1417bd28  IGHardwareRingBuffer::getFlushTLBSpace()
  +0x250 -> 0x1417bd46  IGHardwareRingBuffer::writeFlushTLB()
  +0x258 -> 0x1417b85e  IGHardwareRingBuffer::writeStamp(unsigned int, bool)
  +0x260 -> 0x1417c846  IGHardwareRingBuffer::resetGraphicsEngine(IGHardwareContext*)
  +0x268 -> 0x141878e6  IGHardwareRingBufferBlit::init(IGHardwareContext*)
  +0x288 -> 0x1418774c  IGHardwareRingBufferBlit::MetaClass::~MetaClass()
  +0x290 -> 0x14187aae  IGHardwareRingBufferBlit::MetaClass::~MetaClass()
  (23 named, 67 unnamed, 6 unresolved, of 96 slots)
```

## `14IGAccelShared`: no vtable decoded

## `21IGAccelVideoContextMain`: no vtable decoded

