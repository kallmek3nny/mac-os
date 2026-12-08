# Metal compiler and AGX execution on macOS 26 and 27

This follows the M1 compute path on Tahoe `25G83` and Golden Gate `26B131`. The
native Intel Tahoe system `25G342` supplies an independent runtime check of the
Objective-C layouts. Build and binary provenance are in the [Metal survey](12-macos-26-27-metal.md).

## Compiler lowering

Four Metal framework libraries from each restore image contain 239 wrapped LLVM bitcode
modules per build. `metallib_air.py` reads the function records, extracts the AIR payload
specified by each record, and writes LLVM IR with llvmlite 0.50. The matching key is the
function record's name and type. [AIR comparison](<D:/metalre-scratch/macos-26-27/air-ir-comparison.json>)

| Library | Matched modules | Matching function text after removing instruction metadata references and definition attribute-group IDs |
|---|---:|---:|
| `default.metallib` | 5 | 0 |
| `MTLBVHBuilder.metallib` | 227 | 67 |
| `MTLECBE.metallib` | 2 | 2 |
| `MTLMeshShaderEmulator.metallib` | 5 | 0 |

The target triple changes from `air64_v28-apple-macosx26.6.0` to
`air64_v29-apple-macosx27.2.0`. All 239 matched bitcode payload hashes change. In both
`MTLECBE` libraries, `progressTrackKernel` stores `-1` as an aligned 32-bit value through
a device buffer in LLVM address space 1. The comparison retains call-site attribute-group
IDs, and local value renumbering can also change the result. Native Intel `25G342` ships
the same 239 function records as arm64e `25G83`, with matching normalized function text
for all 239. Its AIR target is `air64_v28-apple-macosx26.7.0`, and all 239 bitcode payload
hashes differ from the `25G83` hashes.

Golden Gate changes `air.wg.barrier(i32 2, i32 1)` to
`air.wg.barrier(i32 2, i32 5, i32 1)` in four entries each in `default.metallib` and
`MTLMeshShaderEmulator.metallib`, and in 66 `MTLBVHBuilder.metallib` entries. The
`binFragmentsKernel` definition also drops `weak_odr` linkage and adds `readonly` and
`captures(none)` to its first constant-address-space pointer. The additional barrier
operand changes the intrinsic signature. Its semantics require further evidence.

The lowering path is confirmed by decompilation and direct branch targets. For arm64e
stubs, the target comes from decoding the chained pointer in the slot referenced by the
stub instructions.

| Stage | Tahoe `25G83` | Golden Gate `26B131` | Observed behavior |
|---|---|---|---|
| `MTLCompilerObject::invokeLowerModule` | `0x2584372a0` | `0x221e73db4` | Reads request and stage metadata, configures selected emulations and native architecture, then calls `MTLGPUCompilerLowerModule`. |
| `llvm::airdevlower::DeviceLowering::lower` | `0x243aa0e98` | `0x228904e20` | Verifies input, removes stitching info, runs the selected pre-runtime pipeline, links runtimes, then runs the selected post-link pipeline. |
| `MTLCompilerObject::backendCompileModule` | `0x25843ab50` | `0x221e77850` | Selects the plugin and either passes it the stage script and LLVM module or invokes the legacy build-request entry. |
| `AIRNTEmitPipelineImageWithModuleRef` | `0x1ad1390c8` | `0x229489098` | Forwards to the internal emitter, which dispatches on the function-script variant. The compute case calls `AGCModule<ComputeProgramKey>::compileLLVMObject`. |
| `AGCLLVMCtx::compile` | `0x1ad0b3974` | `0x2293e62c4` | Creates a `CompileRequest` from the LLVM module and target options, initializes a plan, executes it, and reads the binary from `CompileReply`. |
| `llvm::AGX::AGXCompilePlan::execute` | `0x24489da24` | `0x2224fba3c` | Checks `agx.shaderHash` and fills `agxcompiler.config` metadata for `Request.ShaderID` and `Request.ShaderType` as needed. Branches between the compile helper and the request/reply assemble overload. |
| Compile helper | `0x244896c2c` | `0x2224f4f3c` | Can clone the input `Module` and serialize a replay request. Calls the routine that runs the LLVM legacy pass manager. |
| Pass pipeline runner | `0x24489c828` | `0x2224fa958` | Runs `legacy::PassManagerImpl::run(Module&)` at `0x24489ce10` and `0x2224faf30`. |
| `AGXAssemblePlan::execute(CompileRequest&, CompileReply&)` | `0x245ae1900` | `0x2224fbd94` | Calls `AssemblerImpl::run` and constructs the reply from a byte string and a diagnostic vector. |
| `AssemblePipeline::AssemblerImpl::run` | `0x245adf5d0` | `0x2224f39b8` | Calls `MCAsmBackend::createObjectWriter` and `createMCAsmParser`. Its streamer factory has a branch to `createMachOStreamer` at `0x245ae0bc8` and `0x2238456ac`, respectively. |
| `CompileReply::getBinary` | `0x24489f4ec` | `0x2224fdd88` | Supplies the reply's binary to `AGCLLVMCtx::compile`. |

`AIRNTGetComputeFunctionScript` constructs an `AIRF` FlatBuffer on both builds. Its
root vtable slots at byte offsets 4, 6, 8 and 10 hold the copied version struct, a copied
byte, discriminator `3`, and the cloned compute descriptor, respectively. On the Golden
Gate backend, the same request script path reads the offset and size at `0xc4` and `0xc8`.
The backend also has a separate `AIRD` path for dynamic library images and an optional
output pair controlled by flag `0x200` in the next request word.

The resolved call maps and decompilations are under each build's `lowering` directory.
The `llvm-compile-phases` inventories record the assembled and pass-manager paths. The
request/reply assembly call is a branch in `AGXCompilePlan::execute`, so its presence
alone does not establish which emission branch a given Metal source request takes.
Three Golden Gate `AGXCompilerCore` routines required targeted analysis after the full
image stalled in IDA. The `AGCLLVMCtx::compile` comparison on that build uses resolved
assembly.

The backend's retained C++ symbols provide a pass inventory beyond the call to the legacy
runner. Tahoe has 69 `PassInfoMixin<...>::name()` symbols and Golden Gate has 80. Both
contain the compute-kernel common and validation passes, the generic IR and common
initialization passes, the legacy compute variants, the translator passes, tensor and
address-space lowering, runtime cleanup and alloca handling. Golden Gate additionally
retains `AtomicPass`, `ReplaceMemCpyPass`, the quantization passes, matrix utility and
verification passes, `YieldVerificationPass`, `FoldDeferredStaticAllocaSizePass`, and
the SIMD matrix multiply and load/store passes. The complete retained-name inventory is
preserved in [compiler-pass-inventory-arm64e.json](<D:/metalre-scratch/macos-26-27/compiler-pass-inventory-arm64e.json>).

The compute construction path is partly recoverable from direct calls. In both builds,
the compute-kernel base `addInitCompilePass` constructs a module pass object whose retained
name is `InitCompileComputeKernelCommonPass`. The legacy compute subclass calls that base
method and then constructs `InitCompileComputeShaderLegacyCollectIDPass`. The G10 subclass
calls the same base method and then constructs `InitCompileComputeShaderG10Pass`. The
common user-object initializer separately inserts `AlwaysInlinerPass`, and its body shows
the alloca-hoisting transformation in the same initialization path. The AGX module pass
manager has direct insertion wrappers for `AlwaysInlinerPass`, `ModuleToFunctionPassAdaptor`
and `ReplaceTensorIntrinsicsPass`. The recovered calls establish these construction and
nesting relationships. They do not establish the full order of every pass for every
pipeline variant.

The pass-order reports recover four proprietary pass classes at the `PassModel` and
`PassInfoMixin` level on both arm64e builds. They are
`InitCompileComputeKernelCommonPass`, `InitCompileComputeShaderLegacyPass`,
`InitCompileComputeShaderLegacyCollectIDPass` and `InitCompileComputeShaderG10Pass`.
The reports also recover direct template types for `AlwaysInlinerPass`,
`InitCompileFragmentShaderPass`, `ModuleToFunctionPassAdaptor`, `LoopSimplifyPass` and
`LCSSAPass`.

The vtable-backed allocation sites can be resolved to concrete pass types by decoding the
allocated object's vtable pointer and matching its `run` target against the retained
symbols. This recovers the shader-family constructors `InitCompileAGPFragmentShaderPass`,
`ValidateMaxTTPTGFragShaderGen3Pass`, `InitCompileAGPFragmentShaderGen3Pass`,
`ValidateMaxTTPTGMeshShaderPass`, `InitCompileUserMeshShaderPass`,
`ValidateMaxTTPTGMeshSWShaderPass`, `InitCompileUserMeshShaderSWPass`,
`InitCompileUserObjectShaderBasePass`, `ValidateMaxTTPTGObjectShaderPass`,
`ValidateMaxTTPTGObjectSWShaderPass`, `InitCompileAGPVertexShaderPass`,
`InitCompileAGPVertexShaderAnalysisPass`, `InitCompileAGPVertexShaderRegularPass`,
`InitCompileAGPVertexShaderPostTessellationPass`,
`InitCompileAGPVertexShaderPostTessellationHWPass`, `ValidateMaxTTPTGKernelPass`,
`InitCompileDynamicLibraryPass`, `ValidateMaxTTPTGDynamicLibraryPass`,
`InitCompileUserFragmentShaderPass`, `InitCompileGLFragmentShaderPass`,
`InitCompileGLVertexShaderPass`, `InitCompileTileShaderPass` and
`InitCompileCommonPass`. The intersection builder's vtables resolve to
`PostOrderFunctionAttrsPass`, `UnifyFunctionExitNodesPass`,
`AGCLLVMUserIntersectionShaderPass`, `LICMPass`, `IndVarSimplifyPass`,
`LoopUnrollPass`, `NewGVNPass`, `DSEPass`, `ADCEPass` and `SimplifyCFGPass`.
This vtable mapping recovers concrete class names for the allocations whose Hex-Rays
output shows only `&unk_...` values.

The symbol surveys recover a wider exact class inventory through retained
`PassInfoMixin<...>::name()` symbols. Shared examples include `InitCompileCommonPass`,
`InitCompileUserObjectShaderBasePass`, `InitCompileUserFragmentShaderPass`,
`InitCompileAGPFragmentShaderPass`, `InitCompileAGPVertexShaderPass`,
`InitCompileAGPVertexShaderAnalysisPass`, `InitCompileTileShaderPass`,
`ValidateMaxTTPTGKernelPass`, `AGCLLVMUserIntersectionShaderPass`,
`ReplaceTensorIntrinsicsPass`, `RuntimeFunctionCleanupPass`,
`ReplaceAddressSpaceCastsAndChecksPass` and `HoistAllocaToEntryPass`. Tahoe retains 69
such symbols. Golden Gate retains 80 and adds `AtomicPass`, `ReplaceMemCpyPass`, the
quantization and matrix passes, `YieldVerificationPass`, SIMD matrix passes and
`air::FoldDeferredStaticAllocaSizePass`. This symbol evidence identifies exact pass class
names, while the constructor bodies establish only the classes and labels described above.

The intersection-shader initializer exposes a longer named optimization sequence on both
builds. After creating the intersection-specific loop pass and metadata analysis, it adds
`PostOrderFunctionAttrs`, `UnifyFunctionExitNodes`, `UserIntersectionShader`, loop
canonicalization through `LICMPass` and `IndVarSimplify`, then `LoopUnroll`, `NewGVN`,
`DSE`, `ADCE` and `SimplifyCFG`. It then calls the common object initializer. These names
are pipeline labels passed to the module-to-function adaptor, so they establish insertion
and relative order in this initializer. They do not identify every vtable-backed pass
class used by the wider compiler.

The manager evidence has two distinct forms. The AGX backend's
`AGCLLVMCtx::runModuleManagerPasses` constructs the new-pass-manager analysis managers,
registers module, CGSCC, function and loop analyses, cross-registers their proxies, and
calls `llvm::PassManager<Module>::run(Module&, ModuleAnalysisManager)`. The AGX compile
helper reached by `AGXCompilePlan::execute` also calls the legacy
`llvm::legacy::PassManagerImpl::run(Module&)`. The report therefore records both manager
families without treating the legacy call as the complete AGX lowering sequence.

The direct ordering constraints currently proved are that `AGXCompilePlan::execute`
dispatches either to the separate assembler plan or to the compile helper, the compute
subclass extends the common initialization path before its legacy or G10-specific pass
object is created, and the new pass manager executes after its analysis managers are
configured. The compile-helper branch reaches the legacy pass-manager runner. The exact
pass sequence for a selected AIR kernel, the per-operation AGX instruction-selection path
and the mapping between these pass outputs and freshly compiled native AGX objects remain
unverified. No supported local route has yet produced a fresh AGX object from the
extracted AIR that could be compared byte-for-byte with the preserved G17P archive.

The direct pass-construction reports are preserved separately from the broad compiler
decompilations. Each pass-order report contains 57 recovered function entries at 52
distinct entry addresses, including the compute initialization constructors, pass-manager
insertion helpers and the surrounding AGX module-object routines.

| Build | Broad compiler report | AGX backend report | Direct pass-order report | AIR lowering and runtime-linker report |
|---|---|---|---|---|
| Tahoe `25G83` arm64e | [`MTLCompiler-32024-broad.md`](<D:/metalre-scratch/macos-26-27/25G83-arm64e/lowering/MTLCompiler-32024-broad.md>) — 370 functions | [`AGXCompilerCore-full.md`](<D:/metalre-scratch/macos-26-27/25G83-arm64e/lowering/AGXCompilerCore-full.md>) — 218 functions | [`AGXCompilerCore-pass-order.md`](<D:/metalre-scratch/macos-26-27/25G83-arm64e/lowering/AGXCompilerCore-pass-order.md>) — 57 functions | [`libGPUCompilerImpl-32023-full.md`](<D:/metalre-scratch/macos-26-27/25G83-arm64e/lowering/libGPUCompilerImpl-32023-full.md>) — 74 functions |
| Golden Gate `26B131` arm64e | [`MTLCompiler-32024-full.md`](<D:/metalre-scratch/macos-26-27/26B131-arm64e/lowering/MTLCompiler-32024-full.md>) — 354 functions | [`AGXCompilerCore-full.md`](<D:/metalre-scratch/macos-26-27/26B131-arm64e/lowering/AGXCompilerCore-full.md>) — 254 functions | [`AGXCompilerCore-pass-order.md`](<D:/metalre-scratch/macos-26-27/26B131-arm64e/lowering/AGXCompilerCore-pass-order.md>) — 57 functions | [`libGPUCompilerImpl-32023-full.md`](<D:/metalre-scratch/macos-26-27/26B131-arm64e/lowering/libGPUCompilerImpl-32023-full.md>) — 74 functions |

The arm64e Hex-Rays coverage index is summarized below. The function counts are report
contents, while the native archive count is an extracted-object count and has a different
meaning.

| Artifact | Architecture and build | Analysis form | Recovered or surveyed units | Evidence boundary |
|---|---|---|---:|---|
| `MTLCompiler-32024-broad.md` | arm64e Tahoe `25G83` | Hex-Rays decompilation | 370 functions | Broad Metal compiler and request orchestration coverage |
| `AGXCompilerCore-full.md` | arm64e Tahoe `25G83` | Hex-Rays decompilation | 218 functions | AGX backend and compiler-core coverage |
| `AGXCompilerCore-pass-order.md` | arm64e Tahoe `25G83` | Hex-Rays decompilation | 57 functions | Pass construction and insertion paths |
| `libGPUCompilerImpl-32023-full.md` | arm64e Tahoe `25G83` | Hex-Rays decompilation | 74 functions | AIR device lowering and runtime-linker coverage |
| `MTLCompiler-32024-full.md` | arm64e Golden Gate `26B131` | Hex-Rays decompilation | 354 functions | Metal compiler and request orchestration coverage |
| `AGXCompilerCore-full.md` | arm64e Golden Gate `26B131` | Hex-Rays decompilation | 254 functions | AGX backend and compiler-core coverage |
| `AGXCompilerCore-pass-order.md` | arm64e Golden Gate `26B131` | Hex-Rays decompilation | 57 functions | Pass construction and insertion paths |
| `libGPUCompilerImpl-32023-full.md` | arm64e Golden Gate `26B131` | Hex-Rays decompilation | 74 functions | AIR device lowering and runtime-linker coverage |
| Native Intel Tahoe compiler surveys | x86_64h Tahoe `25G342` | Symbols and disassembly | Survey artifacts | Assembly-level comparison without a matching Mach-O input for Hex-Rays |
| Rosetta Golden Gate compiler surveys | Translated x86_64 view of `26B131` | Symbols and disassembly | Survey artifacts | Assembly-level comparison without a matching Mach-O input for Hex-Rays |
| `agx-g17p-native-validated/` | AGX G17P native archive | Extraction and byte verification | 132 objects, 5,339,034 code bytes | Native output sample with tentative decoder boundaries |

The Intel survey is under
[`25G342-x86_64h/userspace-survey/`](<D:/metalre-scratch/macos-26-27/25G342-x86_64h/userspace-survey/>).
The Rosetta survey is under
[`26B131-rosetta-survey/`](<F:/metalre-26-27-archive/26B131-rosetta-survey/>).
The arm64e pass inventory is preserved in
[`compiler-pass-inventory-arm64e.json`](<D:/metalre-scratch/macos-26-27/compiler-pass-inventory-arm64e.json>),
with 69 retained pass-name symbols for Tahoe and 80 for Golden Gate. The inventory and
the pass-order reports identify pass classes and construction relationships. They do not
by themselves recover the runtime order of every pass instance for every shader variant.

### Shipped native GPU code

Golden Gate's `AGXMetalG17P.bundle/Contents/Resources/Archive_release.metallib` contains
an AGX Mach-O slice with CPU type `0x01000013` and subtype `0x143`. The slice's
`__TEXT,__compute` section contains 132 relocatable AGX objects. Each has a native
`__TEXT,__text` section and an `_agc.main` symbol. The first object is at archive offset
`0x1a690`, with `_agc.main` at `+0x80` within its code section and a constant program at
`+0x0`. Its `__GPU_METADATA`, `__GPU_LD_MD` and `__GPU_ARCH_LD_MD` compute sections
are separate from the code.

`tools/metallib_native.py` extracted 5,339,034 bytes of native code. All 132 raw exports
and the byte columns of their assembly listings match the original archive. The vendored
decoder predates this GPU generation and leaves unrecognized words in every object.
The scan advances by two bytes at an unrecognized word; subsequent instructions and
their boundaries are tentative until a known symbol. The G17P archive supplies a
native output sample. The local Golden Gate APFS image contains that archive at the
same path and its SHA-256 is
`2c2f260052a026704844cacf1ff8e1d31f2db365b16dfe946c9dc63c9789db3e`. The Tahoe
System Cryptex listing contains framework metallibs but no `AGXMetal` bundle archive,
and the Golden Gate listing contains G15–G18 archives but no G13 archive. Neither
System Cryptex supplied a G13 sample for a matched M1 comparison. The available archive
entries have yet to be mapped to the framework AIR functions above.
[Native archive inventory](<D:/metalre-scratch/macos-26-27/26B131-arm64e/lowering/agx-g17p-native-validated/inventory.json>)

### Recompilation boundary

The extracted AIR is an LLVM bitcode payload held inside a metallib function record. The
current tools can decode that payload and write readable LLVM IR, but they do not produce
the private AIRNT object and pipeline-script structures consumed by the AGX emitter. The
compiler's own serialization path is present in the decompilation. It creates a MetalLib
executable for the module target triple, inserts a Metal function and writes a metallib
memory buffer. Reaching that path still requires Apple's private compiler libraries and
their matching runtime environment.

The retained Metal symbols also expose internal binary-archive operations named
`materializeAIRNTBlockForKey:reflectionType:`,
`newRecompiledFunctionWithAIRNTObject:destinationArchive:error:` and
`newRecompiledFunctionWithAIRNTObject:index:destinationArchive:error:`. These names show
an archive-recompilation path around AIRNT objects. The methods are present in the Tahoe
arm64e, Golden Gate arm64e, native Intel Tahoe and Golden Gate Rosetta Metal surveys.
Their presence across those four artifacts confirms a shared archive-side interface
across the compared compiler environments. They do not define a public API for accepting
arbitrary extracted LLVM bitcode, and no retained artifact here supplies the AIRNT object
wrapper or the archive key needed by those methods. The public pipeline archive APIs can
preserve compiled pipeline outputs when run on a target system, but they do not provide a
Windows-side AGX assembler.

Consequently, this workspace can reproduce AIR extraction, LLVM-IR comparison, compiler
call-graph evidence and byte-verified native-object extraction. It cannot currently
recompile a representative AIR payload into a fresh G13 or G17P object. A meaningful
byte comparison would require a matching Apple compiler/plugin execution, the target
architecture selection and a way to associate the resulting object with the source AIR
function. The available G17P archive remains an independent native sample until those
three inputs exist. The relevant retained Metal symbol survey is in
[the baseline Metal symbols](<D:/metalre-scratch/macos-26-27/baseline-smoke/Metal-AD660F07-B96D-3C9A-80CE-097A5D91A474.symbols.json>).

## M1 firmware queue and scheduler

The host-side `AGXG13G` queue code is paired with the `b100` RTKit firmware image from
`armfw_g13g.im4p` on each build. Firmware diagnostic string references identify candidate
functions, and instruction and decompiler cross-checks establish the behaviors below.
The hardware stepping that loads this payload still needs a live observation.

### Host to firmware

`AGXCLWorkQueue::submitCommand` prepares the compute command through its channel and
enqueues an `AGXWorkQueue::submitCommandToFirmware` block. The block loads the producer
index from channel `+0xf4`, uses capacity at `+0x58`, and writes one eight-byte entry at
`ring_base[producer % capacity]`, with the base pointer at `+0xe8`. The worker increments
the producer index. The sequence occurs at `0xfffffe0008959774` on Tahoe and
`0xfffffe0008b3f100` on Golden Gate. This is the work queue ring. The control ring below
uses a different record format.

`AGXArmFirmware::notifyFirmwareStarted` sends `0x81` in bits 48–55 and copies the low
44 bits of the initialization address into the message on both builds. The Tahoe kick
routine selects message type `0x83` or `0x87`. Golden Gate takes an `AGFAMessageType`
and places its low six bits at bit 48 with bit 55 set. Its channel field contains the
low three bits of the channel ID shifted left by two. `submitDeviceControl` uses the
same literal `0x84000000000011` on both builds. Incoming messages with type `2` after
masking the upper type field to six bits invoke the host-side event processing callback.

### Coprocessor consumer

| Firmware routine | Tahoe `25G83` | Golden Gate `26B131` | Observed behavior |
|---|---|---|---|
| `AGFAcceleratorDrainDeviceControlRing` | `0xffffff8000003800` | `0xffffff800000381c` | Checks the requested producer against the read index, processes the pending range across wraparound, dispatches by the entry's first `uint32_t`, and advances the read index modulo 256. The record stride grows from 48 to 64 bytes. |
| Scheduler queue and PID index update | `0xffffff800000dac0` | `0xffffff800000dfe0` | Reads queue index state, maintains membership bitsets, and detects an invalid queue-table or PID-table index. |
| Noncontiguous stamp retirement | `0xffffff800000ef68` | `0xffffff800000f480` | Reaches the diagnostic that compares the requested stamp, reorder-buffer stamp and value at the stamp address. |
| DAG stamp insertion | `0xffffff800001578c` | `0xffffff80000161d8` | Uses bits 8–14 of the stamp value to index 88-byte entries, records the channel command index at entry `+0x20`, signals readiness in a bitset, and advances the per-stamp index modulo 128. |

Within the control-ring consumer's shared state, `+0x1a0` points to the read index,
`+0x1a8` points to an index updated to the supplied producer position, and `+0x1b8`
holds the ring data pointer on both builds.

### Device-control command dispatch

The device-control drain copies pending records into a temporary span, then walks the
records from the shared consumer index. Tahoe advances through 48-byte records and
Golden Gate advances through 64-byte records. Both versions dispatch on the first
32-bit word and increment the shared consumer index after each record. The recovered
switches contain these command types.

| Command type | Tahoe `25G83` | Golden Gate `26B131` | Observed action |
|---:|:---:|:---:|---|
| `4` | yes | yes | Recomputes the firmware-wide waiting state by scanning engine state records and publishes the result after a barrier-like control operation. |
| `5` | yes | yes | Resets per-engine scheduling state, clears control masks, drains engine-side counters and releases the shared control buffer. |
| `6` | yes | yes | Waits for per-engine counters to reach their required state and emits the corresponding diagnostic result. |
| `8` | yes | yes | Accepts the record only when its 64-bit field at `+0x18` matches a shared control-block value. A nonzero `+0x04` value dispatches the selected engine's command-transfer helper and stores status `2`; zero stores status `3`. When the runtime stop flag is clear, both accepted arms set a shared event bit and pass that event word to the common event-processing helper. |
| `9` | yes | yes | Decrements a context or queue reference count, updates the global in-flight count and raises the next state event when the count reaches zero. |
| `0xa`–`0xe` | yes | yes | Updates control flags, per-data-master state, and completion masks. Type `0xe` also writes a per-engine value and invalidates the associated state when its pair does not match. |
| `0x10`, `0x11` | yes | no | Enable and disable a firmware control mode, followed by the mode-update helper. |
| `0xf`, `0x13` | no | yes | Golden Gate counterparts for control-mode enable and an engine-state update. |
| `0x14`, `0x15` | yes | yes | Retires or reinitializes per-engine state and publishes the supplied state pointer. Golden Gate also accepts `0x30` as an alias for the type-`0x15` recovery action. |
| `0x16`, `0x2f` | yes | no | Requests the firmware recovery helper. |
| `0x21`, `0x30` | no | yes | Golden Gate recovery aliases. Type `0x30` calls the same recovery helper used by Tahoe type `0x16`. |
| `0x17`, `0x18` | yes | yes | Stores firmware control addresses and mode values. |
| `0x1a`, `0x1b` | no / yes | yes / yes | Updates per-engine flags. Tahoe names the flag command `0x1b`, while Golden Gate uses `0x1a` for the corresponding state write and keeps `0x1b` for shared timing values. |
| `0x1d`, `0x1e` | yes | yes | Publishes one control value or a masked control-value array. |
| `0x1f` | yes | yes | Validates a sequence and engine identifier pair, adjusts a global count on success, and records an error state on mismatch. |
| `0x22`, `0x24`, `0x25` | yes | yes | Captures firmware timing or address state, reports an unsupported AFR override, and updates a data-master address register. Type `0x25` rejects unknown data-master types. |
| `0x26`, `0x27` | yes | yes | Updates queue bitmaps and marks a shared queue state as ready. |
| `0x29` | yes | yes | Enqueues a 48-byte stamp or statistics record and signals the pending-record bit. |
| `0x2c` | no | yes | Aborts with the explicit `ExternalCSRequest` unsupported-command diagnostic. |
| `0x32`–`0x35` | no | yes | Clears a firmware statistics region, writes a mailbox command, and updates two control values. |
| `0x37`, `0x38` | yes / no | no / yes | Tahoe type `0x37` sets a recovery flag. Golden Gate type `0x38` sets a recovery flag and arms a control bit. |

These are control-ring records, not GPU command words themselves. Type `8` is the
exception in the dispatch behavior: it selects an engine helper that transfers words
from an engine ring and updates that engine's queue state. The actual GPU command
encoding and the meanings of the engine-facing fields remain unresolved.

Further helper bodies sharpen that boundary. Command type `4` calls
`0xffffff800001e3d0` on Tahoe and `0xffffff800001ef7c` on Golden Gate. Those helpers
clear the shared scheduler masks, initialize the 256-entry control structures, walk
each engine's 56-byte command descriptors and rebuild the per-engine ready masks. The
engine-state stride changes from 1,328 bytes to 1,336 bytes. Command type `5` calls
`0xffffff80000214d4` and `0xffffff80000222b4`, which apply the dashboard or engine
enable state, clear or repopulate control records and wait for the associated firmware
poll state.

Command type `8` calls `0xffffff8000023068` on Tahoe and `0xffffff8000023f34` on
Golden Gate. The helper returns immediately when its producer and consumer indices
match. Otherwise it runs a three-stage engine handshake, writes the engine selector at
shared control-block offset `+0x16860`, sends mailbox word `(argument << 32) | 0xf0000`
at `+0x18030`, waits for the busy bit at `+0x18038` to clear, and transfers 32-bit words
from the engine source ring into a destination stream. The explicit copy loop is guarded
to unit sizes from `0x8000` through `0x20000` bytes; the other size branches do not
execute that loop. It then updates engine queue pointers and writes packed per-engine
queue state before a final barrier. This is direct static evidence for a firmware
command-data transfer step. The register names and GPU command-word meanings remain
unresolved.

The three handshake helpers are structurally matched across builds. They write request
words at shared control-block offsets `+0x16860`, `+0x16870` and `+0x16878`, and poll bit
0 at `+0x16868`, `+0x16870` and `+0x16878` respectively (the first waits for set; the
latter two wait for clear). The first poll has a 30-microsecond floor and the latter
polls have a 28-microsecond floor. The middle helper reads a per-engine 16-byte descriptor, extracts
two 22-bit values, bit 31 of one word and bit 0 of another, and derives the next queue
index modulo the engine ring capacity. The final helper waits for its poll and the caller
rewrites the selector as `engine << 8`, clearing the low request bit. These are shared
firmware-control-block fields, not identified hardware register names. The code
establishes a firmware-to-engine command/acknowledgment protocol but does not prove that
a Metal submission reached it on a live device.

### Host device-control submission and completion

The host-side path confirms the other half of this protocol. `AGXFirmware::submitDeviceControl`
waits in 10-millisecond intervals while the 256-entry control ring is full, copies one
record into the slot named by the write index, issues a barrier and advances the index.
The slot stride is 48 bytes in Tahoe and 64 bytes in Golden Gate, matching the firmware
consumer's record strides. `AGXArmFirmware::submitDeviceControl` sends the shared
`0x84000000000011` firmware kick when requested by its flags or when ring occupancy
exceeds 192 entries.

`AGXFirmware::waitForDeviceControlCompletion` samples the control-ring values returned
by virtual slots `+48` and `+56`; the ring accessors reject values at or above the
256-entry capacity. It returns zero when those values are equal or when unsigned
arithmetic satisfies `index48 - a2 > a3 - a2`. `AGXFirmware::submitCommand` snapshots
the value returned by slot `+48` before submitting, and calls this wait helper only when
its flags include bit `2`, passing the snapshot as `a2` and zero as `a3`. The exact role
of the slot-`+48` value is left unnamed here; this return predicate alone does not
establish GPU completion. Otherwise, the helper polls until its configured time budget
expires or a device/channel stop check fires; that polling exit returns `0xE00002BC`.
This host-side result is distinct from the firmware's per-engine poll handshake above.
Together the paths expose host-to-firmware records, a firmware-to-engine transfer, and
a host-observable ring-index boundary, while leaving GPU command semantics and live
execution unverified.

The matched decompilation exhibits are preserved in each build's
`host-device-control.md`, `host-control-ring-accessors.md`, `rtkit-control-helpers.md`,
`rtkit-engine-transport.md` and `rtkit-notify-helpers.md` under `firmware-execution/`.

The recovery command calls `0xffffff8000026b00` on Tahoe and `0xffffff8000027ae4` on
Golden Gate. It refreshes the timebase, rebuilds the callback tables when requested,
sets recovery bits and resets firmware state. Tahoe command types `0x10` and `0x11`
call `0xffffff800001fa78`, while Golden Gate types `0xf` and `0x10` call
`0xffffff800002082c` for the corresponding control-mode update. These versioned command
numbers are why the inventory records both the shared cases and build-specific aliases.

### Data-master dispatch and retirement

| Routine | Tahoe `25G83` | Golden Gate `26B131` | Evidence |
|---|---|---|---|
| Scheduler dispatch | `0xffffff8000015950` | `0xffffff80000163a4` | Walks 88-byte scheduler records with 7-bit indices. Before calling the per-engine table it checks barriers for entries with bit `0x200000` set. A successful callback sets `0x400000`, marks the record at `+0x0` and advances the index modulo 128. |
| Barrier check | `0xffffff8000015c48` | `0xffffff80000166bc` | Scans backward through the channel's 8-byte command pointers, wrapping at the channel capacity. Treats command type `4` as a barrier and can return zero when the observed stamp value has yet to satisfy it. |
| `AGFCLDataMasterPreProcessingCallback` | `0xffffff8000019ab4` | `0xffffff800001a528` | The compute callback accepts command types `3`, `7` and `9`, prefetches descriptors for type `3`, and increments global, per-priority and channel in-flight counters. |
| `AGFCLDataMasterPostProcessingCallback` | `0xffffff800001a158` | `0xffffff800001ac10` | In the completed-batch path, subtracts the retired count from the in-flight counters, checks for per-priority underflow, and writes `(lastCommandIndex + 1) % capacity` to the channel's shared consumer index. |
| CDM context-store timing | `0xffffff8000008008` | `0xffffff8000008228` | Called directly from the compute post-processing callback. Subtracts request time from completion time and records a latency histogram when enabled. |
| Host `AGXFirmware::handleEvent` | `0xfffffe00088ea150` | `0xfffffe0008acc714` | Interrupt index `4` reaches `drainFirmwareRings(true)` on both builds. |

The scheduler calls its engine table with the channel state, the command pointer from
record `+0x10` with the low five bits cleared, a second pointer from `+0x18`, and the
record itself. Walking the format-7 `__chain_starts` fixups resolved the five static
callback groups in firmware `__DATA,__const` on both builds. Each group contains three
eight-byte function pointers, in tiler, 3D, compute order. The scheduler initializer
copies them into its live tables. The following are the third slots in the pre- and
post-processing groups:

| Compute callback slot | Tahoe `25G83` | Golden Gate `26B131` |
|---|---|---|
| Pre-processing | `0xffffff8000058c20` → `0xffffff8000019ab4` | `0xffffff800005cc70` → `0xffffff800001a528` |
| Post-processing | `0xffffff8000058c80` → `0xffffff800001a158` | `0xffffff800005ccd0` → `0xffffff800001ac10` |

`rtkit-dispatch-table-pointers.json` records all 15 entries per build and
`rtkit-data-master-registration.md` shows their use by the scheduler. The compute
callback updates its channel in-flight count at `+0x70`. Stamp retirement uses a
per-channel reorder record to check the next stamp and can publish a buffered successor
at the current stamp plus 256. On the host, `drainFirmwareRings` also reads 72-byte
statistics records through the firmware ring validator. The full opcode map, per-engine
register programming and live completion remain open.
[Tahoe firmware evidence](<D:/metalre-scratch/macos-26-27/25G83-arm64e/firmware-execution/>)
[Golden Gate firmware evidence](<D:/metalre-scratch/macos-26-27/26B131-arm64e/firmware-execution/>)

## Runtime layout validation

The `25G342` laptop loaded Metal plus IOGPU through its normal userspace loader. Objective-C
runtime APIs confirmed the following observations from the static survey.

| Check | Observed on `25G342` |
|---|---|
| `MTL4CommandQueueDescriptor` instance size | 32 bytes |
| Descriptor `_qosLevel` and accessors | Absent |
| `_MTLDevice` auxiliary-plane creation and capability methods | Absent |
| `IOGPUMetal4CommandQueue` instance size | 208 bytes |
| Queue `_qosLevel` | Signed 32-bit integer at `+0x90` |
| Queue `_priority` and `_backgroundPriority` | Absent |

The compute smoke test built and ran on native Intel Tahoe. In that capture, it found
zero enumerated Metal devices and returned its no-device exit status. The same physical
`25G342` laptop subsequently passed 401 compute results and 2,438 offscreen clear
pixels with the project's explicitly loaded Intel Metal test plugin. See
[Intel compute](../../intel-handoff73.md) and [Intel clear](../../intel-handoff74.md).
Those tests cover the project's Intel device path. The Apple Silicon builds are restore
captures; live queue requests, GPU execution and firmware state for them remain
unverified. [Intel runtime logs](<D:/metalre-scratch/macos-26-27/25G342-x86_64h/runtime/>)

Build the layout probe on a Mac with the command-line tools and run the compute probe
separately on a Metal device.

```sh
xcrun clang -Wall -Wextra -Werror -fobjc-arc -framework Foundation -framework Metal \
  tools/metal-runtime-layouts.m -o /tmp/metal-runtime-layouts
/tmp/metal-runtime-layouts
xcrun swiftc -framework Metal tools/metal-compute-smoke.swift -o /tmp/metal-compute-smoke
/tmp/metal-compute-smoke
```
