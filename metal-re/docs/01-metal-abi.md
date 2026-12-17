# The Metal ABI, as measured

Build: macOS 15.7.9, 24G830, x86_64h. Source: `Metal.framework` inside the dyld shared
cache (image base `0x7ff80d343000`). Raw data: `abi/objc/Metal.json`, regenerated header:
`abi/include/Metal.h`.

## Size of the interface

| | count |
|---|---:|
| ObjC classes | 341 |
| instance + class methods | 7766 |
| protocols | 90 |
| ivars | 1760 |
| properties | 2834 |
| categories | 2 |
| method-encoding decode failures | 0 |

This is not a sample: `tools/dump_all.py` reads `__objc_classlist`, `__objc_protolist`,
`__objc_catlist` and derives every method list, ivar list and property list from them, and
reports 0 undecodable entries. The same run over the whole stack:

| image | classes | methods | protocols |
|---|---:|---:|---:|
| Metal | 341 | 7766 | 90 |
| MetalTools | 195 | 6881 | 101 |
| MetalSerializer | 15 | 1147 | 16 |
| MetalFX | 12 | 424 | 6 |
| MTLSimImplementation | 2 | 28 | 3 |
| IOGPU (user space) | 40 | 1458 | 19 |
| IOAccelerator (user space) | 1 | 8 | 0 |
| AppleIntelICLGraphicsMTLDriver | 36 | 2322 | 58 |
| AppleIntelKBLGraphicsMTLDriver | 36 | 2319 | 58 |
| AMDRadeonX6000MTLDriver | 59 | 2676 | 69 |
| AMDMTLBronzeDriver | 36 | 2250 | 50 |

`MTLCompiler`, `GPUCompiler`, `AGXCompilerCore` and `libairutility` contain **no** ObjC
metadata at all — they are C++ libraries. Their ABI is a symbol-level C++ ABI, not an ObjC
one, and is not in this document.

## The shape of the ABI

Three layers, and the interesting one is the middle:

1. **Public `MTL*` protocols** — what an app compiles against (`MTLDevice`, `MTLBuffer`,
   `MTLCommandBuffer`, `MTLRenderCommandEncoder`, …). Stable, documented by Apple.
2. **`*SPI` protocols** — the private but still Objective-C contract that a Metal *driver*
   implements: `MTLDeviceSPI`, `MTLCommandQueueSPI`, `MTLCommandBufferSPI`,
   `MTLBufferSPI`, `MTLCommandEncoderSPI`, `MTLAccelerationStructureSPI`,
   `MTLBinaryArchiveSPI`. The framework (`Metal.framework`) holds the app-facing classes and
   forwards into a per-GPU driver bundle that conforms to these. **This is the boundary a
   third-party or reimplemented driver has to satisfy**, and it is fully enumerated here.
3. **The IOKit user client below that** — see `docs/02-driver-abi.md`.

`Metal.framework` itself declares 90 protocols. The driver bundles implement 58 of them
(ICL/KBL) or 69 (AMD X6000), which is the concrete statement of what "implementing a Metal
driver" means: a class graph hanging off `MTLDeviceSPI` plus the encoders.

## Reconstructed declarations

`abi/include/Metal.h` is generated from the type encodings, e.g.

```objc
@protocol MTLDeviceSPI
  - (id)vendorName;
  - (unsigned long long)maxTileSamplers;
  - (id)newDynamicLibraryFromURL:(id)a0 error:(id *)a1;
  - (unsigned long long)maxBufferLength;
@end
```

Structs are recovered from the encodings that name them, with field types in the shipped
order — `{MTLViewport=dddddd}` becomes a six-`double` struct, `{?=QQ}` becomes an anonymous
struct with two `unsigned long long`s. Everything the decoder cannot parse is emitted as a
comment naming the raw encoding (`26` in Metal, `8` in the ICL driver, `3` in IOGPU), so the
header is honest about its own holes rather than silently dropping methods.

Method encodings also carry the frame size and the byte offset of each argument, which is
the calling convention: `v24@0:8@16` means a 24-byte frame with `self` at 0, `_cmd` at 8 and
one argument at 16. That is how the ABI can be checked against a reimplementation without
running it.

## `_MTLDevice`: the object a driver actually talks to

The framework's device wrapper is a small class whose ivars name the SPI objects it holds;
the ICL driver's mirror is `MTLIGAccelDevice` (see `docs/03-intel-igpu-driver.md`). Notable
ivar offsets recovered from `__objc_ivar` (offset, size) are how the two sides are matched up
— for example `_deviceWrapper` at offset 54360 holds an `id<MTLDeviceSPI>`, i.e. one of the
driver classes.

## Where a compiled shader actually lives

`docs/01` used to list the shader container format as uncovered. The pipeline state object answers the
neighbouring question — *where the compiled code sits* — and it is measurable from the driver's own
ivars (`abi/objc/IntelICLMTLDriver.json`, `MTLIGRenderPipelineState`):

| ivar | type | offset | size |
|---|---|---:|---:|
| `mHWCommands` | `IGRenderPipelineStateCommands` | 160 | 30224 |
| `mPS` | `IGPixelShaderInfo *` | 30384 | 8 |
| `mVS` | `IGVertexShaderInfo *` | 30392 | 8 |
| `mHS` | `IGHullShaderInfo *` | 30400 | 8 |
| `mDS` | `IGDomainShaderInfo *` | 30408 | 8 |
| `mPSCompilerOutput`, `mVSCompilerOutput` | `id<OS_dispatch_data>` | 30416, 30424 | 8 each |
| `mWATable` | `_WA_TABLE *` | 30432 | 8 |
| `mHWCaps` | `_IntelHwCapsInfo *` | 30440 | 8 |

So one render pipeline state carries **the whole hardware state block (30 KB) plus four shader infos and
the compiler's output blobs**. Each shader info (`IGPixelShaderInfo`, `IGVertexShaderInfo`,
`IGHullShaderInfo`, `IGDomainShaderInfo`, all in `abi/include/IntelICLStateStructures.h`) begins with a
vptr, then points at the kernel descriptor, kernel output, BTI layout and — the field that matters here —
`m_pKernelProgramPtr` with `m_kernelProgramSize`, alongside `m_threadCount`, `m_scratchSize`,
`m_constantBuffer0..3ReadLength` and a `gtpinShaderInformation_s {kernelId, kernelProgramSize,
pKernelProgram}`.

The other half is in the hardware state commands: `SGfx3dStateVs`, `SGfx3dStatePs`, `SGfx3dStateHs` and
`SGfx3dStateDs` each carry a **`KernelStartPointer`** (a 58-bit bitfield, seven occurrences across
`IntelICLStateStructures.h`) and a `ScratchSpaceBasePointer` — an *address*, not a program.

That pairing is the answer to "what happens to a compiled shader": the code lives in the pipeline
object, and the command stream carries only the address it was placed at. Which means a driver must,
between the two, allocate GPU-visible memory for the kernel program, copy it there, and patch
`KernelStartPointer` to that address.

**The initialiser was read, and it does not do that.** `-[MTLIGRenderPipelineState
initWithDevice:pipelineStateDescriptor:vertexVariant:fragmentVariant:]` (`0x7ffb0449da84`) copies the
descriptor into the 30 KB state block with unrolled `vmovups` sequences — descriptor offsets `+8…+0xFB`
into object offsets `+2278…+2388` for the vertex half and `+2488…+25F8` for the fragment half — then
fills bookkeeping fields (`+30194`, `+30240`, `+30248`, `+30256`, `+30272`, `+30276`, `+30296`,
`+30304`, `+30344…+30368`). At two points it *reads* the shader info:
`*(u32 *)(*(v10 + 30392) + 8)` and `*(u32 *)(*(v10 + 30384) + 84)` — fields inside `mVS` and `mPS`.

There is no `memcpy`, no allocation and no write to any `KernelStartPointer` in that function. So the
upload is **not in pipeline creation**: it happens later, most plausibly in the bind/use path that hands
the pipeline to a command buffer, which is where the next session should look. That is a narrowing of
the question rather than an answer to it, and it is stated as such.

### The compute pipeline names the upload target

`MTLIGComputePipelineState` has 53 ivars and, unlike the render pipeline, it records the placement
explicitly. The ones that matter here:

| ivar | offset | size |
|---|---:|---:|
| `chalDecodedKernelBinaries` | 64 | 24 (three pointers) |
| `mRelocationMap`, `mRelocationEnable`, `mRelocationHasBarriers` | 96, 168, 174 | 72, 3, 3 |
| `mRelocationISH`, `mRelocationISHSize`, `mRelocationScratchSize` | 184, 192, 196 | 8, 4, 4 |
| **`mPsoAddress`** | **416** | 8 |
| **`mPsoGpuAddress`** | **424** | 8 |
| **`mPsoSize`**, `mPsoNeedSLM` | 432, 436 | 4, 4 |
| **`mPsoBuffer`** | **440** | 8 |
| `mPsoHeapOffset`, `mPsoAllocatedSize` | 448, 544 | 4, 8 |

A compute pipeline keeps a **CPU address and a GPU address for the same program, plus the object that
holds it** (`mPsoBuffer`) and how much was allocated. So the upload this document was looking for
exists: the program is copied into some buffer and its GPU address cached, and `KernelStartPointer` in
the state commands is that cached value.

**The initialiser zeroes all three.** `-[MTLIGComputePipelineState initWithDevice:pipelineStateDescriptor:]`
(`0x7ffb0452d2b0`) ends with `+416 = 0`, `+424 = 0`, `+432 = 0`, `+436 = 0`, `+440 = 0`, `+448 = 0` — CPU
address, GPU address, size, SLM flag, buffer and heap offset are all cleared. So creation does **not**
place the program; a later step does, and the naming (`mPso*`) says the placement belongs to the PSO
itself rather than to a generic resource.

Two other things in that same function are worth having:

* `chalDecodedKernelBinaries` is filled by a loop of **three** allocations of **24,560 bytes** each
  (`sub_7FFB0455AD06(24560)`, then memset to the same length), and each object gets a device handle
  written at **`+23208`**. That is the closest this tree can get to `CHAL_DECODED_BINARY_INFO`: the type
  is still unnamed, but it is exactly 24,560 bytes and has one known field.
* `mDynamicStrideMask` (`+464`) is built by a 31-iteration loop, setting bit `i` when query `i` returns
  `-1`. So the mask has **31 meaningful bits**, each meaning "this argument's stride came back
  unanswered", built at creation rather than at draw time.

One more thing worth recording because it bounds a different question: `CHAL_DECODED_BINARY_INFO` —
the decoded shader representation behind `chalDecodedKernelBinaries` — **is not defined anywhere in this
binary's metadata**. It appears 40 times in the ObjC dump of the driver and in the Kaby Lake driver, and
in no other image dumped here, always as an opaque pointer. So the shader container format is opaque at
this layer, which is *why* `docs/01` cannot describe it: not for want of looking, but because the type
lives outside the code that uses it.

## What this does not tell you

* Nothing about *behaviour*: the headers give signatures, not semantics. Semantics live in
  the method bodies, which is what `tools/macho_splice.py` + a disassembler are for.
* Nothing about the AIR/metallib container formats beyond the fact that they are consumed by
  `MTLCompiler.framework` and `GPUCompiler.framework` and compiled per-GPU at pipeline
  creation time.
* Nothing about Apple Silicon: this cache is the Intel build, so `AGX*` appears only as
  `AGXCompilerCore` and `AGXGPURawCounter`. An arm64e cache would be needed for that.
