# Inside `AppleIntelICLGraphicsMTLDriver`

The Intel iGPU Metal driver — the one that would matter for a Tiger Lake / Ice Lake laptop
running macOS. It does **not** exist as a file on the system volume: `Contents/MacOS` of the
bundle holds only `libigdmd.dylib`, and the executable lives inside the dyld shared cache at
`0x7ffb04497000` (image path
`/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/MacOS/AppleIntelICLGraphicsMTLDriver`).
Its ABI is dumped in full in `abi/objc/IntelICLMTLDriver.{json,md}` and regenerated as
`abi/include/IntelICLMTLDriver.h`.

## Inventory

36 classes, 2322 methods, 58 protocols, 355 ivars, 0 decode failures.

The class names alone describe the architecture:

```
MTLIGAccelDevice            MTLIGAccelCommandQueue      MTLIGAccelCommandBuffer
MTLIGAccelRenderCommandEncoder   MTLIGAccelComputeCommandEncoder
MTLIGAccelBlitCommandEncoder     MTLIGAccelIndirectRenderCommandEncoder
MTLIGAccelIndirectComputeCommandEncoder
MTLIGAccelBuffer  MTLIGAccelHeap  MTLIGAccelIndirectCommandBuffer
MTLIGAccelCounter  MTLIGAccelCounterSet  MTLIGAccelCounterSampleBuffer
MTLIGAccelIndirectArgumentEncoder
IGGPURawCounterSource  IGGPURawCounterSourceGroup
MPSIGCNNConvolution ... MPSIGMatrixMultiplication   (the MPS plugin classes)
```

`MTLIGAccel*` is the driver's implementation of the `<MTL*SPI>` protocols that
`Metal.framework` declares; `MPSIG*` are the MetalPerformanceShaders external plugins that
hand a neural-network or matrix op straight to the GPU without going through Metal's own
shaders. That is the same "IGAccel" naming the kernel side uses (`IOAccelDevice2`), which is
how the two halves are recognisably one product.

## What the device object carries

`MTLIGAccelDevice` is a large object whose trailing ivars are the per-GPU capability block.
Every one of these is an exact type encoding lifted from `__objc_ivar`, not a summary:

| ivar | type (decoded) | offset |
|---|---|---:|
| `deviceSettings` | `IntelMtlDeviceSettingsRec` — a bitfield union: `ExFtrMPSPluginEnable:1`, `ExFtrFastFillBufferEnable:1`, `ExFtrReservedQword0:62` plus a `qword0` alias | 55016 |
| `hwCLCaps` | `_IntelHwCLCapsInfo { unsigned fTotalThreadCount, fNumEusPerSubSlice, fThreadsPerSubSlice, fMaxWorkGroupSize; }` | 55024 |
| `clHangOnL3ParityErr` | `bool` | 55040 |
| `bHizDisable`, `heuristicHiZDisable` | `bool` — Hi-Z is a render-pipeline feature that is switched off per part | 55045, 55046 |
| `clampMaxWorkGroupSizeTo1024Disable` | `bool` | 55047 |
| `enableComputeFixedComputeRecycle`, `enableIcbPsoFixedComputeRecycle` | `bool` — EU scheduling workarounds | 55048, 55049 |
| `enableDynamicHeapGrow` | `bool` | 55050 |

`_IntelHwCLCapsInfo` is the interesting one for a from-scratch driver: Apple discovers EU
count, threads per sub-slice and max work-group size at runtime and keeps them in this
record, which means the driver is not hard-coded per SKU. `bPtbrDisable`, `bRenderCmpDisable`
and the Hi-Z switches are per-stepping workarounds — the same kind of thing the parent
project's `IntelDisplay.hpp` encodes as policy constants.

## The command queue

`MTLIGAccelCommandQueue` is 808 bytes, 20 methods, and its ivars are mostly telemetry and
the MDAPI (Intel's GPU performance-counter interface) handle:

| ivar | type | offset |
|---|---|---:|
| `_RenderContextInit`, `_BlitContextInit` | `char` | 712, 713 |
| `connect` | `unsigned` | 720 |
| `_pStatsMem` | pointer to a huge `TelemetryStatsMem` struct (perf counters, 16-deep histories) | 728 |
| `_pVST` | pointer to `MTLVendorStatistics`, which itself embeds `IntelReportPerfCount { unsigned×4, unsigned[36], char[32], unsigned[8], unsigned[8] }` and `_WA_TABLE` | 760 |
| `m_pMDAPI` | pointer to `IGMDAPIMetal` | 768 |

Two things follow. First, the driver carries its own counter/telemetry machinery inside the
command queue object, which is why `s_get_memory_data` (selector 26) returns 48 bytes from
the kernel side. Second, `_WA_TABLE` — a workaround table embedded in the stats structure —
confirms the per-stepping workaround approach.

## How it reaches the GPU

The driver does not program rings itself. It goes through the `IOGPUDeviceUserClient`
selector table in `docs/02-driver-abi.md`: create a command queue (selector 8, 1032-byte
struct), create resources (10), submit command buffers (30). The strings, structs and
capability blocks above are what fills those structures in. That mapping — which ivar of
which `MTLIGAccel*` object lands in which field of the 1032-byte queue struct — is the next
piece of work and needs the disassembly, not the metadata; see `STATUS.md`.

## The other Intel driver, and the GL one

`AppleIntelKBLGraphicsMTLDriver` is the Kaby Lake sibling: same 36-class shape, 2319
methods, 58 protocols — i.e. one source tree, different device tables. `libigdmd.dylib`
(the GL/metal "media driver") is present as a real file on the system volume in four copies
(ICL and KBL, GL and MTL bundles); it is C++, so it has no ObjC ABI and is not covered here.
