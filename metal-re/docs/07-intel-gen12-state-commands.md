# Apple's Intel Gen12 GPU state commands, recovered field by field

The ICL Metal driver carries its own description of the hardware. It does not need to be
disassembled to be read: `-[MTLIGRenderPipelineState mHWCommands]` is a **30224-byte**
structure whose ObjC type encoding spells out every member with its name, its dword order and
its bitfield widths. `tools/gen_structs.py` parses those encodings and emits C.

Generated output: `abi/include/IntelICLStateStructures.h` (58 named structures),
inventory: `abi/include/IntelICLStateStructures.h`-style table in `abi/intel-icl-state-structures.md`.

Three ivars carry all of it:

| ivar | type | size |
|---|---|---:|
| `-[MTLIGRenderPipelineState mHWCommands]` | `IGRenderPipelineStateCommands` | 30224 |
| `-[MTLIGAccelTexture m_Info]` | `MTLIGAccelTextureInfo` | 4040 |
| `-[MTLIGAccelDevice hwInfo]` | `IntelHwInfoRec` | 648 |

## The device capabilities record

`IntelHwInfoRec` opens with `_IntelHwCapsInfo`, and its field list is the device's identity and
geometry as the driver sees it:

```c
unsigned int fRevisionID, fRevisionID_PCH, fDeviceID, fDeviceID_PCH, fGpuSku;
unsigned int fExecutionUnitCount;
unsigned int fPixelShaderMinThreads, fPoshShaderMaxThreads, fVertexShaderMaxThreads,
             fHullShaderMaxThreads, fDomainShaderMaxThreads, fGeometryShaderMaxThreads,
             fPixelShaderMaxThreads;
unsigned int fMaxPixelShaderDispatchers, fPixelShaderDispatchers;
unsigned int fMaxFrequencyInMhz, fMinFrequencyInMhz;
unsigned int fNumSubSlices, fSubSlicesDisabled, fNumSlices;
unsigned int fL3CacheSizeInKb, fL3BankCount;
unsigned int fMaxFillRate, fMaxEuPerSubSlice;
unsigned int fDisplayTileMode, fNumThreadsPerEU, fMinThreadsPerPSD, fMaxThreadsPerPSD,
             fMaxFillRatePerSlice, fTimestampFreq;
```

These are the same quantities the parent project's Intel track derived from fuses and MMIO
captures (`IG_EU_PER_SS`, slice/sub-slice counts, L3 bank count, timestamp frequency). Here
they are as a *structure Apple fills at probe time*, in a fixed order, which is the shape a
reimplementation would have to reproduce.

## The 3D command set

`IGRenderPipelineStateCommands` aggregates the per-stage Intel 3D commands. Recovered member
structures, in encoding order:

```
SGfx3dState3dMode                SGfx3dStateWm               SGfx3dStateDepthBuffer
SGfx3dStateVs                    SGfx3dStateHs               SGfx3dStateTe
SGfx3dStateConstant              SGfx3dStateDs               SGfx3dStateSbe
SGfx3dStateConstantBody          SGfx3dStateClip             SGfx3dStateSfBackEndSwizzle
SGfx3dStateGatherConstant        SGfx3dStatePs               SGfx3dStateSliceTableStatePointers
SGfx3dStateGatherConstantHeader  SGfx3dStatePsExtra          SGfx3dStateSampleMask
SGfx3dStateVfSgvs                SGfx3dStatePsBlend          SGfxRenderSurfaceState
SGfx3dStateVfSgvs2               SGfxBlendState              SGfx3dStateBlendStatePointers
SGfx3dStateVertexElements        SGfxBlendStateHeader        SGfx3dStateVfComponentPacking
SGfx3dStateVertexElementsHeader  SGfx3dStateVfInstancings    SGfx3dStateVertexBuffers(Header)
```

Every one of them begins with the Intel Gen graphics command header, and the encoding gives its
bit layout directly:

```c
struct SGfx3dStateBlendStatePointers {
  unsigned int DWordLength : 8;
  unsigned int Reserved_8 : 8;
  unsigned int _3DCommandSubOpcode : 8;
  unsigned int _3DCommandOpcode : 3;
  ...
```

`DWordLength`, `_3DCommandOpcode` and `_3DCommandSubOpcode` are Intel's own field names, so
this is the command header a driver writes before each state packet — 3-bit opcode, 8-bit
sub-opcode, and a length in dwords, which together are the "how much follows" contract the
hardware enforces.

A second example, showing that the depth/blend semantics are explicit rather than implied:

```c
struct SGfxBlendStateHeader {
  unsigned int Reserved_0 : 19;
  unsigned int YDitherOffset : 2;
  unsigned int XDitherOffset : 2;
  unsigned int ColorDitherEnable : 1;
  unsigned int AlphaTestFunction : 3;
  unsigned int AlphaTestEnable : 1;
  unsigned int AlphaToCoverageDitherEnable : 1;
  unsigned int AlphaToOneEnable : 1;
  unsigned int IndependentAlphaBlendEnable : 1;
  unsigned int AlphaToCoverageEnable : 1;
};
```

## Shader records

Per-stage shader descriptions are separate structure families, 29–32 members each:
`IGVertexShaderInfo`, `IGPixelShaderInfo`, `IGHullShaderInfo`, `IGDomainShaderInfo` (plus
geometry). Their prefixes are uniform and describe the kernel binding:

```c
_vptr$ShaderInfo  m_pKernelDescriptor  m_pKernelDescriptorHigh  m_pKernelDescriptorHighLocal
m_pKernelOutput   m_pKernelOutputHigh  m_pBTILayout             m_isValid
m_threadCount     m_scratchSize        m_scratchSizeAligned     m_perThreadScratchSpace
m_perThreadScratchSizeExp  m_kernelSize  m_kernelSizeAligned
m_constantBuffer0ReadLength  m_constantBuffer1ReadLength ...
```

`m_pBTILayout` is the layout the GPU uses to read the binding table, and the
`constantBuffer0/1ReadLength` pair is the driver telling the hardware how much of each constant
buffer the shader may read — the kind of detail that is invisible in any public Metal API.

## Pixel formats and SKU tables

`MTLPixelFormatInfo` / `MTLNormalPixelFormatInfo` / `MTLCompressedPixelFormatInfo` give per-format
fields (the numbers behind `MTLPixelFormat`), and `IntelSkuFeatureTableExRec`,
`IntelSharedSkuFeatureTableExRec`, `IntelGlobalSkuFeatureTableExRec` and the static variant are
the feature gating by SKU — which is how Apple disables EUs or L3 slices per part without a
separate binary.

## What this establishes and what it does not

* **Establishes**: the field names, order, bit widths and nesting of Apple's own hardware state
  structures for Intel Gen12. This is the layout, not a reconstruction of it.
* **Does not establish**: the *values*. No pipeline was created and no state command was
  captured, so this says what a blend-header dword looks like, not what Apple sets it to for a
  given `MTLRenderPipelineDescriptor`.
* The encodings are the runtime's, so anything the compiler could not describe (C++ base
  classes, methods) is absent; `_vptr$ShaderInfo` appearing as a field is the visible seam.
