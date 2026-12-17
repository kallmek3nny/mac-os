# Metal and GPU-driver ABI, reversed out of Apple's own binaries

This directory is a standalone reverse-engineering workspace. Every other directory in the
parent project is about writing a driver; this one is about reading Apple's, and about
writing down the interfaces a Metal driver has to satisfy — the user-space Metal SPI, the
IOAccelerator/IOGPU user-client selector tables, and the Intel iGPU Metal driver's internals.

Nothing here is guesswork about what Apple "probably" does. Each artifact names the
measurement it came from: an ObjC type encoding in a shipped image, an array of
`IOExternalMethodDispatch` records in the shipping kernel collection, or an ivar offset read
out of `__objc_ivar`. Where something is *not* established, the document says so.

## What is here

The macOS 26 and 27 continuation is indexed in [the build comparison](docs/12-macos-26-27-metal.md).
It records the Apple Silicon build pair and the native Intel Tahoe source separately from the
original Sequoia artifacts below.
The [execution follow-up](docs/13-macos-26-27-execution.md) records compiler lowering,
AGX scheduling and the live layout checks for the newer builds.

| Path | What it holds |
|---|---|
| `tools/metal_survey.py` | inventories an identified cache or kernel collection, writes symbol-labeled disassembly and Objective-C metadata, and compares captures of the same architecture |
| `tools/metallib_air.py` | inventories and disassembles wrapped AIR bitcode from source-form Metal libraries |
| `tools/metallib_native.py` | extracts native AGX compute sections from universal Metal archives and optionally runs the vendored GPU decoder |
| `tools/metallib_keys.py` | joins AIRNT hash paths with compute scripts, native code and reflection in Golden Gate archives |
| `tools/replay_metal_keys.py` | checks those paths with Golden Gate's Rosetta Metal reader and key constructor under Unicorn |
| `tools/metal-runtime-layouts.m` | queries recovered Metal and IOGPU class layouts through the Objective-C runtime |
| `tools/stub_callers.py` | finds every call site of an imported function in a cache image, by resolving the stub through `LC_DYSYMTAB` and scanning for direct calls |
| `tools/gen_icl_tokens.py` | generates `abi/include/IntelMTLTokens.h` from the measured Intel token tables, then compiles it |
| `tools/check_tree.py` | self-check: every file a document names must exist, and the generated header must match its generator |
| `abi/amd-x6000-symbols.md` | what AMD's still-symbolised kext says: 4,877 symbols, 168 classes, and the three per-context token tables |
| `abi/token-tables.tsv` | all 88 tokens of the six dispatcher ranges: generation, class, token, inline size gate, dereferenced offsets — the tables in `docs/11` as data |
| `tools/decode_intel_stream.py` | walks a kernel command buffer by the measured rules (header ≥ 8 bytes, size ≥ 8, %4, in bounds) and reports each command against `abi/token-tables.tsv`; `--selftest` covers valid, overrunning, refused and malformed buffers |
| `tools/apfs_decmpfs.py` | reads a compressed (decmpfs) file out of an APFS image — how the dyld cache was recovered in the first place |
| `tools/apfs_pull.py` | pulls a single file out of an APFS volume without mounting it |
| `tools/dyldcache.py` | merges the main cache with its subcaches, rebases chained pointers, and exposes images, segments, symbols and import stubs |
| `tools/macho_splice.py` | writes one image out of a dyld cache (or one entry out of a kernel collection) as a standalone Mach-O for a decompiler |
| `tools/objc_dump.py` | dumps a single image's ObjC classes, methods, protocols, ivars and type encodings |
| `tools/dump_all.py` | runs the ObjC dump over a list of images and collapses the result into one JSON + Markdown pair per image |
| `tools/decompile.py` | decompiles a function (by symbol substring or by address) through IDA's Hex-Rays, with the stub-resolving wrapper it needs |
| `tools/instruction_map.py` | exports Hex-Rays line references and machine instructions, checks the map against the Mach-O, and shows SLEIGH effects by address |
| `tools/metal_recovery.py` | checks 26B131 Metal switch tables and recovers missing function bodies from a temporary IDA database |
| `tools/metal_coverage.py` | reconciles the Metal instruction maps with compact unwind records, landing pads and switch targets |
| `tools/metal_tailcalls.py` | re-decompiles arm64e Metal, IOGPU and G13G wrappers using verified cache targets and Objective-C signatures |
| `tools/metal_tail_lines.py` | traces shared wrapper exits to the corresponding pseudocode lines |
| `tools/metal_features.py` | replays the Metal feature predicates, initializer, family lookup and table accessors on 26B131 |
| `tools/metal_feature_versions.py` | compares Metal feature identifiers and labels across macOS releases |
| `tools/mtlcompiler_symbols.py` | compares compiler symbols and Objective-C metadata in UUID-matched surveys |
| `tools/agx_25g83.py` | verifies switch tables, Objective-C stub boundaries and the large BVH listing in the 25G83 G13G driver |
| `tools/agx_shader_cache.py` | replays G13G shader selection and compares the 26B131 driver kernel tables with compute archives |
| `tools/metal_listings.py` | exports searchable pseudocode and a checked address and line index from a Metal SQLite database |
| `tools/metal_corpus.py` | verifies whole-image maps and retries, indexes listings by image and 64-bit address, and checks retrieved bodies |
| `tools/metal_retry.py` | restores the 25G83 mapped-memory method and repairs five Intel compiler listings on database copies |
| `tools/compiler_recovery.py` | retries 26B131 GPUCompilerImpl decompilations with corrected callee types, dispatch bounds and function size limits |
| `tools/compiler_coverage.py` | merges verified GPUCompilerImpl instructions, switch metadata, displaced decodes and padding into a byte coverage report |
| `tools/compiler_emit_image.py` | replays AIRNT image selection, ownership transfer, cleanup and return values on arm64e and Rosetta |
| `tools/compiler_printer.py` | decompiles the two 26B131 GPUCompilerImpl AIRR node printers in control-flow regions |
| `tools/compiler_printer_index.py` | checks printer coverage, recovers Rosetta import stubs and exports searchable compiler listings |
| `tools/compiler_printer_replay.py` | compares the arm64e and Rosetta reflection printers on synthetic nodes and shipped compute archives |
| `tools/airr_reflection.py` | decodes all 256 measured AIRR node kinds in 26B131 using the standalone `tools/airr_schema.json` table |
| `tools/airr_layout.py` | regenerates the AIRR schema and compares populated field values with both compiler printers |
| `tools/airr_versions.py` | replays macOS 26 Tahoe AIRR printers, diffs the reflection schema against macOS 27 Golden Gate and checks wire compatibility on shipped compute archives |
| `tools/corpus_coverage.py` | computes exact deduplicated byte and line coverage across the 34-image corpus from verified maps and SQLite indexes |
| `tools/corpus_starts.py` | recovers missing dyld function starts, oversized failed listings, interrupted selected prefixes and the 25G342 AIRR printer regions |
| `tools/llvm_map.py` | recovers missing LLVM functions from dyld starts and verifies complete records in frozen export prefixes |
| `tools/air_intrinsics.py` | compares AIR names, overloads and versioned function IDs across both 26B131 compilers and identifies intersection declarations |
| `tools/air_runtime.py` | checks the driver runtime name directories against their LLVM definitions and resolves direct AIR calls by version |
| `tools/agx_recovery.py` | recovers G13G driver functions and exception handlers, checks their exits and indexes original and recovered listings |
| `tools/metal_calls.py` | resolves direct ARM64 calls and tail branches to dyld imports, Objective-C selectors and platform resolvers in a new index |
| `tools/kc_datasym.py` | decodes a plain data table of chained function pointers out of a kernel collection entry (stride and pointer offset selectable) and names every target — how AMD's GL token table was recovered |
| `tools/vtable_slot.py` | resolves a vtable slot in a kernel collection to the function it points at, decoding the chained fixups |
| `tools/kext_abi.py` | emits the dispatch tables of a kernel entry as Markdown, with unresolved handlers named as counts rather than guesses |
| `tools/gen_headers.py` | regenerates the C/ObjC headers in `abi/include/` from the ObjC dumps |
| `tools/gen_structs.py` | turns the type encodings of named C structures into field-and-bitfield declarations |
| `tools/find_immediate.py` | locates the code sites that reference a constant, which is how the encoder functions were found |
| `tools/run_gates.py` | runs every gate below and prints one summary, exiting non-zero if any fails — the single command this tree is missing |
| `tools/check_addresses.py` | every code address the docs cite must fall inside a segment of one of the eight reference images (non-vacuous — one mutated digit reddens it) |
| `tools/verify_tokens.py` | every enumerator in `abi/include/IntelMTLTokens.h` must occur as a 32-bit immediate in the binary its name names (the one legitimate absence is named in the tool) |
| `tools/` | The extraction pipeline (see `docs/04-method-and-tooling.md`), plus `find_immediate.py` for locating the call sites behind a kernel-side constant |
| `abi/objc/` | ObjC ABI dumps: one JSON + one Markdown page per image, plus `SUMMARY.md` |
| `abi/include/` | C/ObjC headers regenerated from the shipped type encodings |
| `abi/ioGPUFamily-dispatch.md` | `IOGPUDeviceUserClient` selector table decoded from the kernel collection |
| `abi/ioaccel-intel-dispatch.md` | `IOAcceleratorFamily2` + Intel framebuffer selector tables |
| `abi/iogpu-vtables.md` | 344 virtual-method slots of the IOGPU classes, with demangled signatures |
| `abi/igaccel-vtables.md` | the Intel accelerator's own vtables (`IGAccel*`), with honest named/unnamed counts |
| `abi/include/IntelICLStateStructures.h` | 58 named Intel Gen12 GPU state structures (field names + bitfields) |
| `abi/include/AMDX6000StateStructures.h` | 339 named AMD GFX10 state structures, same method |
| `docs/01-metal-abi.md` | Metal framework ABI: classes, protocols, the SPI boundary |
| `docs/02-driver-abi.md` | The kernel-side driver ABI: selectors, struct sizes, what each call does |
| `docs/03-intel-igpu-driver.md` | `AppleIntelICLGraphicsMTLDriver` internals (`MTLIGAccel*`) |
| `docs/04-method-and-tooling.md` | How each number was obtained, and how to re-run it |
| `docs/05-command-queue-abi.md` | `IOGPUDeviceNewCommandQueueArgs`, the 1032-byte queue descriptor |
| `docs/06-kernel-command-stream.md` | the kernel command opcode table with argument sizes |
| `docs/07-intel-gen12-state-commands.md` | Apple's own Gen12 pipeline-state and capability structures |
| `docs/08-resource-creation-abi.md` | `IOGPUNewResourceArgs`: the struct behind every buffer/texture allocation |
| `docs/09-intel-accelerator-personality.md` | how the accelerator is matched and how Metal finds its plugin; shipped tunables |
| `docs/10-userspace-selector-map.md` | the Intel driver's own IOConnect selectors, read from its call sites |
| `abi/include/IntelMTLTokens.h` | generated: Intel kernel-command tokens, structs and class enum |
| `docs/11-intel-mtl-token-stream.md` | the Intel kernel-command stream: header, class-tagged tokens, 49 opcodes, vtable slots |
| `docs/decompiled-iogpu.md` | Hex-Rays output for the IOGPU queue-create and submit handlers |
| `sources/` | Fetched third-party reference material (Apple `metal-cpp`, `applegpu`) and `libzbitmap` |
| `STATUS.md` | What is done, what is not, and the next move |

## Source of the binaries

Everything was extracted from the macOS 15.7.9 (build 24G830) OS cryptex that was already on
this machine at `C:/Users/Kentl/metal10-scratch/os.dmg` — a raw APFS container holding
`/System/Library/dyld/dyld_shared_cache_x86_64h` and six subcaches, 4.9 GB of address space
across 3258 images:

* user-space Metal: `Metal.framework`, `MetalTools`, `MetalSerializer`, `MetalFX`,
  `MTLCompiler.framework` (both 32023 and 32024 versions), `GPUCompiler`, `IOAccelerator`,
  `IOGPU`;
* per-GPU Metal drivers that do **not** exist on the system volume as files, only inside the
  cache: `AppleIntelICLGraphicsMTLDriver`, `AppleIntelKBLGraphicsMTLDriver`,
  `AMDRadeonX6000MTLDriver`, `AMDMTLBronzeDriver`;
* kernel side, from `SystemKernelExtensions.kc` (24G830): `IOAcceleratorFamily2`,
  `IOGPUFamily`, `AppleIntelICLGraphics`, `AppleIntelICLLPGraphicsFramebuffer`.

The cache files are APFS-decmpfs-compressed with LZBITMAP. dissect's pure-Python decoder
fails partway through the main cache file, so `sources/zblz/` holds a build of Corellium's
`libzbitmap` (MIT) that this workspace calls through `ctypes`; a chunk either decodes exactly
or is rejected.

## Reproducing it

```sh
# 1. pull the cache out of the cryptex (needs the dissect venv)
C:/Users/Kentl/.venvs/dissect-ro/Scripts/python.exe metal-re/tools/apfs_pull.py \
    --image C:/Users/Kentl/metal10-scratch/os.dmg \
    --extract /System/Library/dyld --out D:/metalre-scratch/dyld

# 2. dump the ObjC ABI of every Metal/driver image
python metal-re/tools/dump_all.py

# 3. regenerate headers from the type encodings
python metal-re/tools/gen_headers.py --image Metal --image IntelICLMTLDriver --image IOGPU
python metal-re/tools/gen_structs.py --image IntelICLMTLDriver --min-size 512     --out metal-re/abi/include/IntelICLStateStructures.h

# 4. decode the kernel-side selector tables
python metal-re/tools/kext_abi.py \
    --kc "reference/apple-kexts/macos-15.7.9-24G830-system/Macintosh HD/System/Library/KernelCollections/SystemKernelExtensions.kc" \
    --entry com.apple.iokit.IOGPUFamily --json metal-re/abi/ioGPUFamily-dispatch.json \
    --md metal-re/abi/ioGPUFamily-dispatch.md

# 5. decompile a handler (needs IDA 9.4 + Hex-Rays; idalib is driven directly)
python metal-re/tools/decompile.py --macho D:/metalre-scratch/macho/IOGPUFamily.macho     --ea 0x149985aa --ea 0x14998b5e --out D:/metalre-scratch/decomp-iogpu.md

# 6. resolve a vtable slot, or map a whole vtable, to named members
python metal-re/tools/vtable_slot.py --kc "$KC" --entry com.apple.iokit.IOGPUFamily     --vtable 17IOGPUCommandQueue --map 0x400 --demangle

# 7. hand any image to a normal disassembler
python metal-re/tools/macho_splice.py \
    --image /System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/MacOS/AppleIntelICLGraphicsMTLDriver \
    --out D:/metalre-scratch/macho/AppleIntelICLGraphicsMTLDriver.macho
```

The cache and the spliced binaries live outside the repo (5 GB and 150 MB respectively) in
`D:/metalre-scratch/`. Only text, headers and tooling are kept here.
