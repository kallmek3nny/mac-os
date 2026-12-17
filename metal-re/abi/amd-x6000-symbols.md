# AMD Radeon X6000 kext: what its symbol table still says

`com.apple.kext.AMDRadeonX6000` is the AMD counterpart of the Intel accelerators this tree studies, and
unlike the Intel kexts it **still carries symbols** in the macOS 15.7.9 kernel collection
(`SystemKernelExtensions.kc`): **4,877** of them, read with `tools/kext_abi.py`'s machinery
(`kc_symbols.read_symbols`). Everything below is a count over those names, not a guess.

## Where the code is

| class | symbols |
|---|---:|
| `AMDRadeonX6000_AMDHardware` | 121 |
| `AMDRadeonX6000_AMDGraphicsAccelerator` | 114 |
| `AMDRadeonX6000_AMDAccelResource` | 97 |
| `AMDRadeonX6000_AMDGFX10Hardware` | 94 |
| `AMDRadeonX6000_AMDGFX10GLContext` | 67 |
| `AMDRadeonX6000_AMDAccelCPContext` | 59 |
| `AMDRadeonX6000_AMDHWMemory` | 56 |
| `AMDRadeonX6000_AMDNavi21Hardware` | 54 |
| `AMDRadeonX6000_AMDPspDPPTestInterface` | 53 |
| `AMDRadeonX6000_AMDSMLInterface` | 52 |
| `AMDRadeonX6000_AMDSWScheduler` | 51 |
| `AMDRadeonX6000_AMDBltMgr` | 50 |

## Token dispatch is table-driven, with one table per context

The interesting names are data symbols rather than functions:

| symbol | address |
|---|---|
| `AMDGFX10GLContext::ati_token_process_methods` | `0xbf8b7c0` |
| `AMDAccelVideoContext::token_process_methods` | `0xbf8ec40` |
| `AMDAccelCLContext::process_table` | `0xbf973c0` |

Three *different* contexts each holding a table of their own is the structural fact: unlike the Intel
kexts, where one `IntelMTLRenderFunctions::execute` switches over a single contiguous token range,
AMD's GL, OpenCL and video paths each get a separate dispatch table.

## The GL token table, decoded

`tools/kc_datasym.py` walks a plain data table with the kernel collection's chained-fixup reader
(`--stride 16`, pointer at `+0`, which the table's own layout dictated). `ati_token_process_methods` and
`token_process_methods` resolve to the **same** entries, so AMD has one GL token table reachable by two
symbols. All 24 slots decode:

| slot | handler | slot | handler |
|---:|---|---:|---|
| 0 | `process_UnhandledToken` | 12 | `process_StretchTex2Tex` |
| 1 | `process_InvalidateObject` | 13 | `process_StretchSurf2Surf` |
| 2 | `process_ExpandSurf` | 14 | `process_AAResolve` |
| 3 | `process_UnhandledToken` | 15 | `process_StretchSurf2Tex` |
| 4 | `process_UnhandledToken` | 16 | `process_ClearDepthStencil` |
| 5 | `process_ResourceList` | 17 | `process_SetFence` |
| 6 | `process_SubmitCommand` | 18–20 | `process_UnhandledToken` |
| 7 | `process_GenMipMapsSurf` | 21 | `process_ClearColor` |
| 8 | `process_PatchStreamTexBuf` | 22–23 | `process_UnhandledToken` |
| 9 | `process_SetMaskState` | | |
| 10 | `process_DrawBuffer` | | |
| 11 | `process_UnhandledToken` | | |

Two things are worth noting beyond the names. **`process_UnhandledToken` fills every gap** — eleven of
the twenty-four slots — so AMD's table is dense and total, where Intel's dispatcher instead relies on a
`default:` arm and a set of *refused* tokens. And the handlers take
`IOAccelCommandStreamInfo` (not the `IOAccelKernelCommand` the Intel arms take), which is the same
naming this tree already recorded for AMD's stream info.

## What is not decoded

**`AMDAccelCLContext::process_table` only partly decodes.** Its first slots resolve
(`process_SetFence` at 0, `process_RWCBuffer` at 2, `process_UnhandledToken` at 4), but by slot 5 the
walk reaches `AMDAccelCLContext::gMetaClass`, then a destructor, then a run of level-0 pointers to
addresses outside the entry — i.e. it has run past the end of the table into adjacent data. So the CL
table's *width* is not established here, and reading further slots would be reading unrelated objects.
Getting it right needs the table's declared length (a companion symbol or the code that indexes it),
not a bigger `--count`.

One bound *is* measurable without that: symbol values are ordered, so the next symbol after a table
gives an upper limit on its extent. For the GL table the next symbol is
`AMDGFX10CLContext::metaClass` at `0xbfa3990`, 592 bytes on — **at most** 37 slots of 16. That is an
upper bound and not the width: entries 24–36 are unknown territory until something says where the table
stops. The 24 decoded slots above are the ones that resolved.
