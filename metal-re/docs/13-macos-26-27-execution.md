# Metal compiler and AGX execution on macOS 26 and 27

This follows the M1 compute path in the `Macmini9,1` Tahoe `25G83` and Golden Gate
`26B131` artifacts. Native Intel Tahoe `25G342` supplies an independent runtime check
of the Objective-C layouts. The Golden Gate Rosetta comparison uses static cache evidence.
Build and binary provenance are in the [Metal survey](12-macos-26-27-metal.md).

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
| `llvm::AGX::AGXCompilePlan::execute` | `0x24489da24` | `0x2224fba3c` | Checks `agx.shaderHash` and fills `agxcompiler.config` metadata for `Request.ShaderID` and `Request.ShaderType` as needed. Tries the request/reply assembly plan if present and falls back to the compile helper on a zero return. |
| Compile helper | `0x244896c2c` | `0x2224f4f3c` | Can clone the input `Module` and serialize a replay request. Calls the routine that runs the LLVM legacy pass manager. |
| Pass pipeline runner | `0x24489c828` | `0x2224fa958` | Runs `legacy::PassManagerImpl::run(Module&)` at `0x24489ce10` and `0x2224faf30`. |
| `AGXAssemblePlan::execute(CompileRequest&, CompileReply&)` | `0x245ae1900` | `0x2224fbd94` | Can call `AssemblerImpl::run` and construct the reply from a byte string and a diagnostic vector. |
| `AssemblePipeline::AssemblerImpl::run` | `0x245adf5d0` | `0x2224f39b8` | Calls `MCAsmBackend::createObjectWriter` and `createMCAsmParser`. Its streamer factory has a branch to `createMachOStreamer` at `0x245ae0bc8` and `0x2238456ac`, respectively. |
| `CompileReply::getBinary` | `0x24489f4ec` | `0x2224fdd88` | Supplies the reply's binary to `AGCLLVMCtx::compile`. |

`AIRNTGetComputeFunctionScript` constructs an `AIRF` FlatBuffer on both builds. Its
root vtable slots at byte offsets 4, 6, 8 and 10 hold the copied version struct, a copied
byte, discriminator `3`, and the cloned compute descriptor, respectively. On the Golden
Gate backend, the same request script path reads the offset and size at `0xc4` and `0xc8`.
The backend also has a separate `AIRD` path for dynamic library images and an optional
output pair controlled by flag `0x200` in the next request word.

The two arm64e `DeviceLowering::lower` bodies check target and AIR version compatibility,
materialize the module, call `upgradeAIRModule`, verify it and remove stitching information.
They select the optimized or CRT pre-runtime pipeline, link runtimes and select the
corresponding post-link pipeline. If no earlier errors occurred, the final AIR verifier
runs when `AIR_LOADER_ENABLE_VERIFIER` is present in the environment. This is the
AIR-to-lowered-AIR sequence before `AGCLLVMCtx::compile` hands the module to AGX.

The native Intel Tahoe focused decompilation and Golden Gate Rosetta survey show the
same stage ordering. On both x86-64 builds, the byte at `DeviceLowering + 0x1f8` must
equal `1` to select the optimized stages. Every other value selects CRT. The error
count gates runtime linking and the final verifier. The Rosetta comparison uses a
focused Hex-Rays body and resolved survey calls.

Golden Gate Rosetta inlines the AIRNT pipeline emitter inside `backendCompileModule`.
The arm64e report recovers it as a separate helper. In both builds, the backend selects
a plug-in from the request and tests the request flags, script size and plug-in
capabilities to choose between AIRNT and the legacy build-request call. `AIRP` inputs
are converted to stage-specific `AIRF` before passing a module reference or serialized
module bytes to the pipeline emitter. The `AIRD` branch uses the dynamic-library
emitter. Both builds pack backend, framework and reflection outputs into typed
compiler blocks when the backend succeeds and the request takes the packing branch.
The serializer writes a 64-bit block count, 64-bit type/length pairs and payloads
padded to eight bytes. Library replies use a separate length-prefixed module format.

The resolved call maps and decompilations are under each build's `lowering` directory.
The `llvm-compile-phases` inventories record the assembled and pass-manager paths. The
request/reply assembly call is a branch in `AGXCompilePlan::execute`, so its presence
alone does not establish which emission branch a given Metal source request takes.
Arm64e assembly and the native Intel and Rosetta `libLLVM` decompilations establish the
same dispatch on all four builds. After shader metadata handling, `AGXCompilePlan::execute`
loads the plan's secondary pointer at `+8`. A null pointer enters the compile helper.
A non-null pointer calls the request/reply overload of `AGXAssemblePlan::execute`. A zero
return handles the temporary reply and branches to the same compile helper. A nonzero
return keeps the assembly reply. The compile helper reaches the legacy pass-manager runner.
The assembly path can reach `AssemblerImpl::run` to produce object bytes and diagnostics.
Exact x86-64 entry addresses are in the focused plan reports indexed below. The arm64e
fallback branches are visible in the saved [Tahoe assembly](<D:/metalre-scratch/macos-26-27/25G83-arm64e/lowering/AGXCompilePlan7executeE.asm>)
and [Golden Gate assembly](<D:/metalre-scratch/macos-26-27/26B131-arm64e/lowering/AGXCompilePlan7executeE.asm>).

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
the legacy compute subclass first inserts `InitCompileComputeShaderLegacyPass`, calls the
common compute initializer, then inserts `InitCompileComputeShaderLegacyCollectIDPass`.
The common initializer inserts `ValidateMaxTTPTGKernelPass` followed by
`InitCompileComputeKernelCommonPass`, then calls the common object initializer. That object
initializer inserts `AlwaysInlinerPass` and the `InitCompileCommonPass` module pass. Thus
the observed legacy order is
`InitCompileComputeShaderLegacyPass` → `ValidateMaxTTPTGKernelPass` →
`InitCompileComputeKernelCommonPass` → `AlwaysInlinerPass` → `InitCompileCommonPass` →
`InitCompileComputeShaderLegacyCollectIDPass`. The G10 subclass inserts
`InitCompileComputeShaderG10Pass` before calling the same shared chain and has no collect-ID
insertion in its initializer. The appended vtable resolves to a module-pass `PassModel`
in both arm64e images. The corresponding `run` method calls the alloca-hoisting helper.
The AGX module pass manager has direct insertion wrappers
for `AlwaysInlinerPass`, `ModuleToFunctionPassAdaptor` and `ReplaceTensorIntrinsicsPass`.
These recovered bodies establish the listed order for these initializers, not the complete
runtime order for every pipeline variant.

Native Intel Tahoe Hex-Rays plus vtable resolution and Golden Gate Rosetta disassembly
confirm the same legacy and G10 initializer orders. The x86-64 initializers can also
insert conditional `AGCPrintIRPass` entries. Native Intel's `translatorCompile` inserts
the distinct `HoistAllocaToEntryPass` through a module-to-function adaptor. See the
native Intel AGX backend report and the Rosetta AGX survey indexed below.

In Golden Gate arm64e, G17P's configuration vtable at `0x26bc14330` resolves compute
factory slot `+0x30` to `AGCLLVMGen6TargetConfig::createMetalComputeShader`. That factory
calls `AGCLLVMUserComputeKernelG10`'s constructor at `0x2292e8610`. The kernel's primary
vtable then has `AGCLLVMUserComputeKernelG10::addInitCompilePass` at `+0x30`.
`AGCComputeFunction::createLLVMObject` dispatches the factory slot. Later,
`AGCLLVMUserObject::translatorCompile` calls the kernel's initializer slot at
`0x229349730` with the authentication discriminator `0x0b05`, which matches the
slide-v5 vtable entry. Tahoe arm64e makes the same slot call at `0x1ad023618`.
Native Intel Tahoe and Golden Gate Rosetta show the same adjacent `+0x28` then
`+0x30` calls in `translatorCompile`.
[Compute factory caller](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/AGXCompilerCore-C0B5DAB1-5876-36F9-813C-C514BE1F19A3.asm:597692>) ·
[G17P vtable installation](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/AGXCompilerCore-C0B5DAB1-5876-36F9-813C-C514BE1F19A3.asm:454789>) ·
[Gen6 compute factory](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/AGXCompilerCore-C0B5DAB1-5876-36F9-813C-C514BE1F19A3.asm:502351>) ·
[G10 vtable installation](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/AGXCompilerCore-C0B5DAB1-5876-36F9-813C-C514BE1F19A3.asm:147941>) ·
[Golden Gate initializer call](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/AGXCompilerCore-C0B5DAB1-5876-36F9-813C-C514BE1F19A3.asm:250058>) ·
[Tahoe arm64e caller](<D:/metalre-scratch/macos-26-27/25G83-arm64e/userspace-survey/AGXCompilerCore-48B7C651-945A-31AD-AAC2-D9AAF6E86904.asm:234622>) ·
[Native Intel caller](<D:/metalre-scratch/macos-26-27/25G342-x86_64h/userspace-survey/AGXCompilerCore-BA6A8037-C119-33CD-B122-84CDE0A40AF3.asm:235303>) ·
[Rosetta caller](<F:/metalre-26-27-archive/26B131-rosetta-survey/AGXCompilerCore-CFC10B1C-DFD9-33AB-AF89-1BA1C7B4A08B.asm:231676>)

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

On Golden Gate arm64e, `AGXCompilePlan` construction at `0x2224fc380` reaches the
legacy manager builder through `0x2224f4b98`. Both builder paths create a
`legacy::PassManager`, optionally add the `Lowered` status-printing pass, and add
`TargetLibraryInfoWrapperPass`. Subsequent factory calls through `0x2224f893c` use
vtable slot `+0x30` and schedule the resulting pass. The longer builder adds Extend
Memory References before checking `Optimize`. Its optimized path conditionally adds
Conservative Local Memory Fencing and chooses between two inlining sequences. The
shared portion runs through SROA, AGX Expand Builtins, array-load promotion, scalarization,
loop and alloca transformations, CFG preparation and flattening, memory optimizations,
and Replace Pointers with Generic. The shorter `PipelineType == 3` builder adds Extend
Memory References, an optional target transform info, Scalarize and InstCombine group,
then GPU Lower Memory Intrinsics and AGX Expand Builtins.
[Manager construction](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:6794341>) ·
[Longer pipeline](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:1658050>) ·
[Type-3 pipeline](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:1657762>)

Both builders reach target-machine slot `+0x78`, resolved to
`LLVMTargetMachine::addPassesToEmitFile` for AGX2 and AGX3. That call schedules the
target pass config and machine-module info, reaches `TargetPassConfig::addISelPasses`,
and adds machine passes on success. The compile helper can run the secondary manager on
a cloned module before the primary manager. The runner reads the populated manager
implementation at `+0x58` and calls `legacy::PassManagerImpl::run`. Golden Gate Rosetta
independently shows `AGXInstCombine` scheduling and a separate `run(Module&)` call.
These are static scheduling and dispatch facts. The selected AIR kernel's executed pass
sequence remains open.
[Target-code generation](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:1660282>) ·
[Compile helper](<D:/metalre-scratch/macos-26-27/26B131-arm64e/lowering/llvm-compile-phases/2224f4f3c.asm:106>) ·
[Runner](<D:/metalre-scratch/macos-26-27/26B131-arm64e/lowering/llvm-compile-phases/2224fa958.asm:372>) ·
[Rosetta scheduling](<F:/metalre-26-27-archive/26B131-rosetta-survey/libLLVM.dylib-BA514B58-2E8B-3D57-9051-4968813B892D.asm:1573325>)

The direct pass-construction reports each contain 57 recovered function entries at 52
distinct entry addresses, including the compute initialization constructors, pass-manager
insertion helpers and surrounding AGX module-object routines.

### Golden Gate AGX3 machine passes

The AGX3 target-machine vtable at `0x26bb2b688` supplies the pass-config factory at
`+0x98`. It constructs the pass config with address point `0x26bb2b778`.
`addISelPasses` calls AGX3's IR hook, an empty `addCodeGenPrepare` override, common
exception handling, then AGX3's `addISelPrepare`, which adds `CodeGenPrepare` itself.
The IR hook includes `Expand Fence And Barrier`. Later, the shared `addMachinePasses`
driver runs through AGX3's machine hooks.
[AGX3 constructor](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:6749901>) ·
[Emission dispatch](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:7028363>) ·
[IR hook](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:6750991>)

| Stage | Static insertion order in the AGX3 hooks |
|---|---|
| GlobalISel | `IRTranslator` → AGX3 ldacc inserter → `AGX3PreLegalizerCombiner` → `Legalizer` → `AGX3PostLegalizerCombiner` → `AGX3InstructionExpansion` → `AGX3ISelPrepare` → `SingleRegBankSelect` → `Localizer` → `InstructionSelect` |
| Machine SSA | Write Uniform Folding → machine DCE → optional Early Machine LICM → Common Store Backfiller → Machine CSE → Machine Region Info → Machine Sinking → optional flag-def hoisting → Interpolation Predication → Peephole Optimizer → constant merger → nopifier → EarlyBlockPlacement → conditional CMW preprocessing and Row-Coord Tagging |
| Optimized scheduling | Before coalescing, machine DCE → GPU Sample Sink → Redundant PHI Copy Elim. Before scheduling, AGX3 IR canonicalizer → GPU Sample Sink. After scheduling, optional experimental copy LICM → rematerialization → pseudo wait placement → optional accumulator rewrite → SCS LU placement → interface register allocation → optional AGX Pre-RA Analysis |
| Register assignment and late optimization | Filtered Greedy Register Allocator → `VirtRegRewriter` → AGX3 FlagR-to-GPR Spiller → conditional managed WRB Allocator → base register assignment and rewrite. The post-RA hook adds an AGX3 peephole pass and Redundant PHI Elim CLR. |
| Pre-emission | Optional Slipstreaming Placement → GPU CFG Lowering → nopifier → pseudo expansion → optional Dis2x2 → Frag Sync → optional RLD Promotion → Drop Initializations of Zero → GIN-782-Extended SWWA → Fence Placement → optional register-usage collection → starvation-free execution → LUPlacement → ROC/WB Cache Control → optional Slipstreaming Footprint. A separate final machine hook can insert scheduling hints and Late Pipeline SWWA. |

The common driver adds `ResetMachineFunction` after `InstructionSelect`. The AGX3
fallback slot `+0xb8` returns a construction failure without adding a selector.
Successful construction reaches `FinalizeISel`. GlobalISel and abort-on-failure are
constructor defaults, and the compile-plan builder can override both fields.
`InstructionSelect` dispatches per instruction at `0x222bf0f48`. The selector comes
from the AGX3 subtarget at `+0x1a8`, with vptr `0x26bb772b0` and slot `+0x10`
resolving to `0x22216896c`.
[GlobalISel hooks](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:6749731>) ·
[Reset and fallback](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:7145275>) ·
[Selector dispatch](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:3520632>) ·
[Machine SSA hook](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:6750381>) ·
[Scheduling hooks](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:6750572>) ·
[Register assignment](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:6751614>) ·
[Pre-emission hooks](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:6750756>)

### Workgroup barrier lowering

The `default.metallib` entry `object_prefix_sum_kernel` contains five calls to
`air.wg.barrier`. The calls use `(2, 1)` on Tahoe and `(2, 5, 1)` on Golden Gate.
The compute-object constructor in each arm64e build looks up the intrinsic by name and
records the function pointer and a flag that checks whether it has uses.
[Tahoe AIR](<D:/metalre-scratch/macos-26-27/25G83-arm64e/lowering/air-ir/default.metallib/000-object_prefix_sum_kernel.ll>) ·
[Golden Gate AIR](<D:/metalre-scratch/macos-26-27/26B131-arm64e/lowering/air-ir/default.metallib/000-object_prefix_sum_kernel.ll>)

Native Intel Tahoe has the same function definition as arm64e Tahoe. After normalizing
metadata references and function attribute-group IDs, the Golden Gate definition differs
at the five barrier calls. All three variants use a read/write threadgroup buffer at
slot `0` and a read/write device buffer at slot `30`. The scan indexes 1,024 32-bit
scratch elements, implying at least 4 KiB when `tid == 0` participates. The AIR supplies
no fixed workgroup size or scratch allocation length. Static Tahoe `25G342` ICL, KBL,
AMD X5000 and AMD X6000 driver call sites bind `emulationObjectPrefixSumPSO` for one
threadgroup of `(512, 1, 1)` and request 8,192 dynamic threadgroup bytes at slot `0`.
The corresponding AGX dispatch dimensions and scratch request remain unverified.
[Intel AIR](<D:/metalre-scratch/macos-26-27/25G342-x86_64h/runtime/air-ir/default.metallib/000-object_prefix_sum_kernel.ll>)
[ICL dispatch](<D:/metalre-scratch/macos-26-27/25G342-x86_64h/core-userspace-survey/AppleIntelICLGraphicsMTLDriver-298157D9-63D0-37A4-8ED0-985F44C0B242.asm:74432>) ·
[KBL dispatch](<D:/metalre-scratch/macos-26-27/25G342-x86_64h/userspace-survey/AppleIntelKBLGraphicsMTLDriver-C3E90EC8-4EA0-3D6F-A7AE-CB87D5AE2BFC.asm:75611>) ·
[X5000 dispatch](<D:/metalre-scratch/macos-26-27/25G342-x86_64h/userspace-survey/AMDRadeonX5000MTLDriver-83B518DD-1953-3182-B556-B3744790E600.asm:367746>) ·
[X6000 dispatch](<D:/metalre-scratch/macos-26-27/25G342-x86_64h/userspace-survey/AMDRadeonX6000MTLDriver-F89F483D-39AC-368D-B9D9-FB689179EFD2.asm:370294>)

Both arm64e `AGCLLVMAirBuiltinsGen3::buildWGBarrier` bodies remap the first operand
with `(flags & ~16) | ((flags & 16) >> 4)`. Tahoe builds a two-operand target-side LLVM
call. Golden Gate selects the three-operand declaration when both additional operand
pointers are present. It emits the remapped first value followed by casts of the third
and second values, so the `(2, 5, 1)` input would give `(2, 1, 5)` through that branch.
Otherwise it uses the two-operand declaration with the available additional value or
constant `1` as the second argument. This traces the IR builder's behavior. The selected
declaration, complete pass order and machine instruction for this kernel remain unverified.
[Tahoe barrier bodies](<D:/metalre-scratch/macos-26-27/25G83-arm64e/lowering/AGX-workgroup-barrier-focused.md>) ·
[Golden Gate barrier bodies](<D:/metalre-scratch/macos-26-27/26B131-arm64e/lowering/AGX-workgroup-barrier-focused.md>) ·
[Golden Gate memory-flags remap](<D:/metalre-scratch/macos-26-27/26B131-arm64e/lowering/AGX-workgroup-barrier-dispatch.md>)

Golden Gate's builtin replacement splits `air.wg.barrier` into the `wg` map key and
`barrier` suffix. The map's thunk calls vtable slot `+0x1f0`, resolved to
`AGCLLVMAirBuiltinsGen3::buildWGBarrier` on Gen3, Gen5 and Gen6. Before these replacements,
the compute optimizer can replace WG uses with `air.simdgroup.barrier` when the effective
maximum workgroup size is `1` through `32` and the WG usage flag is set. That alternate
route uses slot `+0x1f8` and the SIMD builder. The input AIR has no corresponding
workgroup-size property. The effective value at optimizer entry remains unverified.
[Builtin thunk and map](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/AGXCompilerCore-C0B5DAB1-5876-36F9-813C-C514BE1F19A3.asm:128608>) ·
[Compute optimizer](<D:/metalre-scratch/macos-26-27/26B131-arm64e/lowering/AGX-workgroup-barrier-focused.md:223>)

Tahoe's G13 target calls the Gen5 constructor and retains its AGX2 workgroup and
SIMD-group names at `+0x408` and `+0x418`. The workgroup and SIMD-group builders emit
`llvm.agx2.tg.barrier.var` (`0xa70`) and `llvm.agx2.sg.barrier.var` (`0xa19`), each
with two `i16` operands. Tahoe's `TranslatorLegacyPass` runs the workgroup optimizer
before the post-runtime-linking pass replaces builtins. The optimizer's size parser
takes the maximum parsed `max-work-group-size` attribute, then falls back to
`air.max_work_group_size` in `air.kernel`. Neither annotation is present in the
saved scan AIR, so the parser would return zero on that input alone. LLVM's
Expand Fence And Barrier pass then has a rewrite to the two-operand scoped intrinsics
at IDs `0xa74` and `0xa46` for the workgroup and SIMD-group forms, respectively.
The Tahoe machine path checks workgroup ID `0xa74` and the state byte at `+0x6a1`.
The non-erasure branch reads operands and invokes `0x2443905f8` before deleting the
input instruction. Tahoe's final descriptor and encoding for this kernel remain open.
[G13 lowerer](<D:/metalre-scratch/macos-26-27/25G83-arm64e/userspace-survey/AGXCompilerCore-48B7C651-945A-31AD-AAC2-D9AAF6E86904.asm:403129>) ·
[Size parser](<D:/metalre-scratch/macos-26-27/25G83-arm64e/userspace-survey/AGXCompilerCore-48B7C651-945A-31AD-AAC2-D9AAF6E86904.asm:222406>) ·
[Post-link replacement](<D:/metalre-scratch/macos-26-27/25G83-arm64e/userspace-survey/AGXCompilerCore-48B7C651-945A-31AD-AAC2-D9AAF6E86904.asm:239662>) ·
[Scoped call emission](<D:/metalre-scratch/macos-26-27/25G83-arm64e/userspace-survey/libLLVM.dylib-E1488B3D-7D0B-3D47-8224-A69B937C9B95.asm:3713697>) ·
[Tahoe machine dispatch](<D:/metalre-scratch/macos-26-27/25G83-arm64e/userspace-survey/libLLVM.dylib-E1488B3D-7D0B-3D47-8224-A69B937C9B95.asm:298999>)

The Golden Gate Gen5 constructor initially stores `llvm.agx1.cl.barrier` in
the two-operand slot at `+0x460` and `llvm.agx1.cl.global.barrier` at `+0x468`.
Later in the same constructor it overwrites `+0x460` with `llvm.agx2.tg.barrier.var`,
zeros `+0x468`, and installs `llvm.agx2.tg.barrier` at `+0x478` for the three-operand
builder. The corresponding SIMD-group names occupy `+0x470` and `+0x480`.
Golden Gate's G17P factory reaches Gen5 through the HAL200 and Gen6 constructors.
The recovered G17P, HAL200 and Gen6 constructor bodies leave those name slots in place.
The G17P configuration stores target triple `agx3-apple-ios`, so the `llvm.agx2.*`
intrinsic names also appear on a path configured for AGX3 code generation.
[G17P target configuration](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/AGXCompilerCore-C0B5DAB1-5876-36F9-813C-C514BE1F19A3.asm:454764>) ·
[G17P lowerer factory](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/AGXCompilerCore-C0B5DAB1-5876-36F9-813C-C514BE1F19A3.asm:454812>) ·
[HAL200 constructor](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/AGXCompilerCore-C0B5DAB1-5876-36F9-813C-C514BE1F19A3.asm:558705>) ·
[Gen6 base call](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/AGXCompilerCore-C0B5DAB1-5876-36F9-813C-C514BE1F19A3.asm:504301>)

In the Golden Gate LLVM intrinsic name table, `llvm.agx2.tg.barrier` and
`llvm.agx2.tg.barrier.var` have IDs `0xa73` and `0xa74`. A recovered call rewrite maps
them to `llvm.agx2.threadgroup.barrier.with.scope.memorder` (`0xa79`) and
`llvm.agx2.threadgroup.barrier.with.scope` (`0xa78`), respectively. The machine pass
at `0x221fd1718` checks both scoped IDs and can erase the input instruction immediately
when its target-state byte at `+0x6a1` equals `1`. On another path it reads scope or
ordering operands and cache-policy properties, and calls `0x2236ef864`. That helper
selects target instruction descriptors and calls `MachineFunction::CreateMachineInstr`.
The descriptor sequence selected for the kernel and its emitted bytes remain unverified.
[AGX2 names](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/AGXCompilerCore-C0B5DAB1-5876-36F9-813C-C514BE1F19A3.asm:487141>) ·
[AGX1 name](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/AGXCompilerCore-C0B5DAB1-5876-36F9-813C-C514BE1F19A3.asm:486606>) ·
[Intrinsic lookup](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:3221153>) ·
[Scoped rewrite](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:3704932>) ·
[Machine-instruction dispatch](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:298803>) ·
[Machine-instruction creation](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:6437613>)

### Tahoe G13 barrier expansion

For Tahoe's scoped intrinsic `0xa74`, the G13 default feature state selects central
opcode `0x1ea`, tier `7`, cache policy `0` and persistence `0`. If the saved scan's
`(2, 1)` barrier survives the earlier workgroup-to-SIMD rewrite and reaches this
path with those settings, the machine pass calls the fence helper with mask `7`,
inserts the central opcode with immediate `0`, then calls the helper with mask `6`.
The result below is the static insertion order for one barrier. The registered Tahoe
emitter reproduced all five byte pairs in emulation with the supplied G13 feature bit,
decoded opcode descriptors and immediate operands. The effective request and final
scheduled stream for the selected kernel remain unobserved.

| Opcode and immediate operands | AGX2 bytes |
|---|---|
| `0x204b(2, 1)` | `f5 a9` |
| `0x204b(3, 1)` | `f5 ad` |
| `0x1ea(0)` | `68 00` |
| `0x204b(2, 2)` | `f5 aa` |
| `0x204b(3, 2)` | `f5 ae` |

The Tahoe AGX2 emitter at `0x24463b164` uses the same descriptor table as its machine
instructions, at `0x2906df2b0`. Its `0x204b` template begins `f5 a0`. The operand
handler inserts the first immediate into bits `11:10` and the second into bits `9:8`.
For `0x1e9`, `0x1ea`, `0x1fd` and `0x1fe`, Tahoe and Golden Gate agree on all 16
template bytes and the first 24 descriptor bytes. Those four Tahoe encoding paths
return directly after seeding the byte buffer.
[Tahoe machine insertion](<D:/metalre-scratch/macos-26-27/25G83-arm64e/userspace-survey/libLLVM.dylib-E1488B3D-7D0B-3D47-8224-A69B937C9B95.asm:301828>) ·
[Pre-barrier operands](<D:/metalre-scratch/macos-26-27/25G83-arm64e/userspace-survey/libLLVM.dylib-E1488B3D-7D0B-3D47-8224-A69B937C9B95.asm:309905>) ·
[Post-barrier operands](<D:/metalre-scratch/macos-26-27/25G83-arm64e/userspace-survey/libLLVM.dylib-E1488B3D-7D0B-3D47-8224-A69B937C9B95.asm:310213>) ·
[Tahoe emitter](<D:/metalre-scratch/macos-26-27/25G83-arm64e/userspace-survey/libLLVM.dylib-E1488B3D-7D0B-3D47-8224-A69B937C9B95.asm:1017645>) ·
[Archived Tahoe emitter replay](<F:/metalre-26-27-archive/compiler-decompilation/25G83-arm64e/lowering/Tahoe-AGX2-mc-emitter-probe.txt>)

### Scoped barrier candidates in the Golden Gate AGX2 emitter

The scoped-barrier machine path selects descriptor `0x1e9` or `0x1ea` at
`0x221fd5088`. One branch of its helper, `0x2236ef864`, passes offsets `0x5f70`
or `0x5fa0` into `CreateMachineInstr`. These are descriptors `0x1fd` and `0x1fe`
in the 48-byte descriptor table. The helper also has branches that create other
instructions, including `0x204a`–`0x204c` in a conditional group.
[Descriptor selection](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:301059>) ·
[Helper descriptor offsets](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:6437223>)

`LLVMInitializeAGX2TargetMC` registers an `MCCodeEmitter` factory. Its vtable
resolves the encoder to `0x2222a5934`, which reads the descriptor and calls
`0x2222a5c88` to seed a bit buffer from the opcode's 16-byte template. All four
candidate entries go straight to the helper's return after seeding the buffer.
An emulator probe ran this emitter with a synthetic G14 feature bit and fixed
`MCInst` prefixes. It wrote exactly two bytes per candidate and left the remaining
sentinel bytes untouched.

| LLVM machine opcode | Bytes written |
|---|---|
| `0x1e9` | `0d 00` |
| `0x1ea` | `68 00` |
| `0x1fd` | `b5 01` |
| `0x1fe` | `f5 03` |

The probe substitutes the stack guard and memory helpers and removes pointer
authentication instructions in private emulator memory. It exercises the AGX2
compiler emitter from `libLLVM`. `LLVMInitializeAGX3TargetMC` registers a separate
compiler emitter at `0x222398534`. Its route calls `0x222399ed8` to translate the
`MCInst` and `0x2223d4274` to select encoding rows. The latter uses a different
index table and row base than the G17P host encoder below.
[MC registration](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:6759109>) ·
[Emitter](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:1047946>) ·
[AGX3 MC registration](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:6760171>) ·
[AGX3 encoder table lookup](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:1358993>) ·
[Probe](<D:/metalre-scratch/macos-26-27/26B131-arm64e/lowering/probe-agx2-mc-emitter.py>) ·
[Archived output](<F:/metalre-26-27-archive/compiler-decompilation/26B131-arm64e/lowering/AGX2-mc-emitter-probe.txt>)

### Barrier encoding in the Golden Gate AGX3 compiler

The AGX3 compiler helper's authenticated mapper slot for USC enum `4` decodes to
`0x2223de1c4`. The mapper reads the barrier record's tag at `+0xc` and payload at
`+4`. Its encoding row at `0x227cd0748` has header `08 02 0a 02 0c 02 00 04 04 04`,
which supplies candidate entries at all five indices. The G17P host helper's
corresponding row has zero candidates. Both helpers' enum `3` branch mapper bodies
share an identical first 96 bytes and their row headers also match.
[Compiler barrier mapper](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:1369300>)

The compiler helper produced `07 04 54 00 00 00` at index `0` for all five tested
hand-built barrier records. For those records, indices `1`–`4` returned zero and left
the output untouched. The enum `3` control emitted the same ten bytes at index `0` as
the host helper. The compiler probe uses the default encoder-option value and substitutes
the stack guard and memory helpers in private emulator memory. It also replaces PAC
instructions and uses a plain byte load in place of the acquire load on the
initialized option.
[Compiler helper probe](<D:/metalre-scratch/macos-26-27/26B131-arm64e/lowering/probe-agx3-compiler-barrier.py>) ·
[Archived output](<F:/metalre-26-27-archive/compiler-decompilation/26B131-arm64e/lowering/AGX3-compiler-barrier-probe.txt>)

The compiler's `MCInst` translator maps opcode `0x1d2` through case `7` at
`0x22239a338` to handler `0x2223b3b38`. That handler writes USC enum `4` and builds a
96-byte barrier record. The decoded operand table maps field IDs `0x4b`, `0x1a` and
`0x58` to operand positions 0, 1 and 2. The translator changes the record at indices
1 and 2, and its branch for indices 3 and 4 also copies the third operand into the
record at `+4` and sets two tag words at `+0xc` and `+0x10`. In the compiler emitter,
the same index from `0x22370a230` reaches both the translation context and the
encoding helper.
[Translator dispatch](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:1298593>) ·
[Barrier record construction](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:1325127>) ·
[Emitter calls](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:1296668>)

A paired emulation probe used operands `(0, 0x1000, 0x42)` and passed the translated
record directly to the encoder at the same synthetic index. A zero-operand control
at index 0 emitted `07 04 54 00 00 00`.

| Index | Encoding selected | Bytes written |
|---|---:|---|
| 0 | 0 | `07 04 54 01 00 00` |
| 1 and 2 | 0 | `07 40 00 06 00 00` |
| 3 and 4 | 1 | `00 c4 00 c2 00 40 00 00` |

All four distinct sequences had zero matches at any byte offset across the 132 raw
G17P exports. The probe used private copies of the compiler code, substituted PAC
instructions and resolved the operand-table pointer from the cache. It exercised the
translator and encoding helper separately with synthetic inputs.
[Paired probe](<D:/metalre-scratch/macos-26-27/26B131-arm64e/lowering/compare-agx3-barrier-probes.py>) ·
[Archived records and output](<F:/metalre-26-27-archive/compiler-decompilation/26B131-arm64e/lowering/AGX3-barrier-mcinst-probe.txt>)

The registered emitter slot `0x26bb2dcc8` resolves to `0x222398534`. A separate
probe ran through this emitter using the cache's actual opcode descriptor. It reproduced
the table's results through the output stream and checked the byte count and untouched
suffix on every run. The feature-driven fixture supplies the subtarget feature words,
runs the real index search and feature predicate, returns success from the validation
helper, and substitutes PAC and memory routines in private emulator memory.
[Emitter factory](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:6759754>) ·
[Registered emitter probe](<F:/metalre-26-27-archive/compiler-decompilation/26B131-arm64e/lowering/AGX3-mc-emitter-feature-probe.txt>)

G17P's default compiler encoding index is `0`. The Mach-O subtype `0x143` resolves to
`applegpu_g17p` and CPU `g17p-a0`. The AGXCompilerCore G17P configuration independently
passes the same CPU to the `agx3-apple-ios` compiler. Its default feature set has bit
`45` (`g15g-b0-encodings`) among the five selector bits `45`, `47`, `49`, `51` and `53`.
The predicate at `0x22239c8c8` checks the feature words at `MCSubtargetInfo+0xc0`, and
the ordered search in `0x22370a230` selects index `0`. The emitter probe replayed that
selection using the five feature words from the `g17p-a0` record and emitted
`07 04 54 01 00 00` for the synthetic operands. Per-function CPU or feature overrides
can affect the effective subtarget. The selected AIR kernel's machine opcode and
effective compiler settings remain open.
[Mach-O G17P arm](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:4792478>) ·
[Compiler CPU selection](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/AGXCompilerCore-C0B5DAB1-5876-36F9-813C-C514BE1F19A3.asm:599225>) ·
[Subtarget tables](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:6748958>) ·
[Feature predicate](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:1301040>)

### Golden Gate scoped barrier selection and emission

The AGX3 selector at `0x22216896c` sends machine opcode `0x75` to the intrinsic
handler at `0x222190f4c`. Its scoped arm accepts both `0xa78` and `0xa79`, unless
the target byte at `+0x679` selects immediate erasure. The default `g17p-a0` state
clears that byte. The two-operand `0xa78` arm supplies order `4`. The `0xa79` arm
reads its explicit order and both arms call `0x223700394`. The helper's first
constructor at `0x223700668` selects descriptor `0x1d2`. The second constructor at
`0x2237006e4` is available on a split branch that requires order `3`, mask bit 2 and
the corresponding subtarget state.
[Selector dispatch](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:723474>) ·
[Scoped IDs and erase gate](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:761815>) ·
[Helper call](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:764289>) ·
[Instruction construction](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:6454833>)

If the saved scan barrier reaches that helper with mask `2`, scope `1`, order `5`
and the traced caller flag, the static route constructs one `0x1d2`. A helper replay
using those values intercepted the instruction-construction and operand calls and
captured `(0, 0x1114, 0)`. Passing those immediates to the registered emitter with the
`g17p-a0` feature words selected index `0` and wrote `07 04 54 61 09 00`. This is
the 789-occurrence barrier form in the independently decoded archive. The samples
are from different shaders and establish that the conditional scan route's encoding
exists in shipped native code. A matched compile still needs to establish the scan
kernel's effective inputs, whether its barriers reach this route, and the final stream.
[Machine helper replay](<D:/metalre-scratch/macos-26-27/26B131-arm64e/lowering/probe-agx3-scoped-barrier-helper.py>) ·
[Archived helper and emitter output](<F:/metalre-26-27-archive/compiler-decompilation/26B131-arm64e/lowering/AGX3-scoped-barrier-helper-probe.txt>)

### Barrier encoding in the Golden Gate G17P host binary

The `AGXMetalG17P` host binary contains `llvm::AGX3::encode` and a named
`mapInstrSpecFields_barrier` body. The encoder's authenticated dispatch table maps
instruction enum `4` to that body. The mapper populates a field-value map and its
presence mask from an existing USC instruction record. The encoder then consults
`llvm::AGX3::G15` encoding-point and length tables. The barrier row has zero candidate
lengths at all five target indices represented in its header.
[Saved disassembly](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/AGXMetalG17P-476834F4-98A2-3A52-B16C-2FFEA467AB9B.asm:138>) ·
[Focused decompilation](<D:/metalre-scratch/macos-26-27/26B131-arm64e/lowering/AGXMetalG17P-barrier-encoding-focused.md>)

An AArch64 emulator probe of this routine left the output buffer untouched for
instruction enum `4` at indices `0` through `4`. The same probe produced ten bytes
for a synthetic branch at index `0`, which verifies that the fixture can reach the
byte-writing path. The probe resolves the authenticated dispatch pointer in emulator
memory and substitutes local allocation and memory routines. These results cover the
host encoder with synthetic records. The selected AIR kernel's exact barrier emission
remains unverified. The archive contains independently decoded barriers in other shaders.
[Encoder probe](<D:/metalre-scratch/macos-26-27/26B131-arm64e/lowering/probe-g17p-barrier-encoder.py>) ·
[Probe output](<D:/metalre-scratch/macos-26-27/26B131-arm64e/lowering/AGXMetalG17P-barrier-encoder-probe.txt>)

## Compiler and archive coverage index

Counts below are recovered report entries and distinct entry addresses, not executed
functions. Archive-object and native-code counts are identified separately. Intel and
Rosetta rows are kept separate from the Apple Silicon builds because they are independent
architectures or execution modes, not runtime validation for the M1.

| Build and architecture | Component | Decompilation or survey | Entries / distinct addresses | Evidence boundary |
|---|---|---|---:|---|
| Tahoe `25G83` arm64e | Metal compiler | [`MTLCompiler-32024-broad.md`](<D:/metalre-scratch/macos-26-27/25G83-arm64e/lowering/MTLCompiler-32024-broad.md>) | 370 / 240 | Compiler request orchestration and serialization |
| Tahoe `25G83` arm64e | AGX backend | [`AGXCompilerCore-full.md`](<D:/metalre-scratch/macos-26-27/25G83-arm64e/lowering/AGXCompilerCore-full.md>) | 218 / 209 | AGX compiler core and backend paths |
| Tahoe `25G83` arm64e | Pass construction | [`AGXCompilerCore-pass-order.md`](<D:/metalre-scratch/macos-26-27/25G83-arm64e/lowering/AGXCompilerCore-pass-order.md>) | 57 / 52 | Pass constructors, insertion helpers and module-object routines |
| Tahoe `25G83` arm64e | Workgroup barrier lowering | [`AGX-workgroup-barrier-focused.md`](<D:/metalre-scratch/macos-26-27/25G83-arm64e/lowering/AGX-workgroup-barrier-focused.md>) | 3 / 3 | Two-operand IR call construction, memory-flag remap and optimizer |
| Tahoe `25G83` arm64e | AIR lowering/runtime linker | [`libGPUCompilerImpl-32023-full.md`](<D:/metalre-scratch/macos-26-27/25G83-arm64e/lowering/libGPUCompilerImpl-32023-full.md>) | 74 / 47 | Device lowering and runtime linking |
| Golden Gate `26B131` arm64e | Metal compiler | [`MTLCompiler-32024-full.md`](<D:/metalre-scratch/macos-26-27/26B131-arm64e/lowering/MTLCompiler-32024-full.md>) | 354 / 247 | Compiler request orchestration and serialization |
| Golden Gate `26B131` arm64e | AGX backend | [`AGXCompilerCore-full.md`](<D:/metalre-scratch/macos-26-27/26B131-arm64e/lowering/AGXCompilerCore-full.md>) | 254 / 245 | AGX compiler core and backend paths |
| Golden Gate `26B131` arm64e | Pass construction | [`AGXCompilerCore-pass-order.md`](<D:/metalre-scratch/macos-26-27/26B131-arm64e/lowering/AGXCompilerCore-pass-order.md>) | 57 / 52 | Pass constructors, insertion helpers and module-object routines |
| Golden Gate `26B131` arm64e | Workgroup barrier lowering | [`AGX-workgroup-barrier-focused.md`](<D:/metalre-scratch/macos-26-27/26B131-arm64e/lowering/AGX-workgroup-barrier-focused.md>), [`AGX-workgroup-barrier-dispatch.md`](<D:/metalre-scratch/macos-26-27/26B131-arm64e/lowering/AGX-workgroup-barrier-dispatch.md>) | 6 / 6 builder and optimizer, 2 / 2 remap and builtin map | IR call construction and memory-flag remap |
| Golden Gate `26B131` arm64e | G17P host encoder | [`AGXMetalG17P-barrier-encoding-focused.md`](<D:/metalre-scratch/macos-26-27/26B131-arm64e/lowering/AGXMetalG17P-barrier-encoding-focused.md>) | 2 / 2 | Bit-field mapper and table-driven encoder in the host driver |
| Golden Gate `26B131` arm64e | AIR lowering/runtime linker | [`libGPUCompilerImpl-32023-full.md`](<D:/metalre-scratch/macos-26-27/26B131-arm64e/lowering/libGPUCompilerImpl-32023-full.md>) | 74 / 47 | Device lowering and runtime linking |
| Tahoe `25G342` native Intel x86_64h | Metal compiler | [`MTLCompiler-32024-focused.md`](<D:/metalre-scratch/macos-26-27/25G342-x86_64h/lowering/MTLCompiler-32024-focused.md>) | 92 / 92 | Focused Hex-Rays recovery from the native Intel cache image |
| Tahoe `25G342` native Intel x86_64h | AGX backend | [`AGXCompilerCore-focused.md`](<D:/metalre-scratch/macos-26-27/25G342-x86_64h/lowering/AGXCompilerCore-focused.md>) | 60 / 60 | New-pass-manager setup, `compileLLVMObject` paths and compute insertion order |
| Tahoe `25G342` native Intel x86_64h | AGX emission plans | [`AGX-plan-focused.md`](<D:/metalre-scratch/macos-26-27/25G342-x86_64h/lowering/AGX-plan-focused.md>) | 4 / 4 | Compile dispatch, fallback and assembler bodies in `libLLVM` |
| Tahoe `25G342` native Intel x86_64h | AIR lowering/runtime linker | [`libGPUCompilerImpl-32023-focused.md`](<D:/metalre-scratch/macos-26-27/25G342-x86_64h/lowering/libGPUCompilerImpl-32023-focused.md>) | 37 / 36 | Device lowering, pre-runtime and CRT/optimized pipeline helpers, runtime linking |
| Tahoe `25G342` native Intel x86_64h | Metal binary archive | [`Metal-archive-focused.md`](<D:/metalre-scratch/macos-26-27/25G342-x86_64h/lowering/Metal-archive-focused.md>) | 6 / 6 | AIRNT materialization and archive recompilation calls |
| Tahoe `25G342` native Intel x86_64h | Metal archive key | [`Metal-hash-focused.md`](<D:/metalre-scratch/macos-26-27/25G342-x86_64h/lowering/Metal-hash-focused.md>) | 5 / 5 | Hash constructors, accessor and constructor forwarding entries |
| Golden Gate `26B131` Rosetta x86_64 | Metal compiler | [`MTLCompiler-32024-focused.md`](<D:/metalre-scratch/macos-26-27/26B131-rosetta/lowering/MTLCompiler-32024-focused.md>) | 93 / 93 | Focused Hex-Rays recovery from the Rosetta cache image |
| Golden Gate `26B131` Rosetta x86_64 | AGX backend | [`AGXCompilerCore-focused.md`](<D:/metalre-scratch/macos-26-27/26B131-rosetta/lowering/AGXCompilerCore-focused.md>) | 4 / 2 | `AGCLLVMCtx::compile` and `initializePlan`, each with two report entries at the same address. Pass construction and the new-PM runner are covered by survey assembly. |
| Golden Gate `26B131` Rosetta x86_64 | AGX emission plans | [`AGX-plan-focused.md`](<D:/metalre-scratch/macos-26-27/26B131-rosetta/lowering/AGX-plan-focused.md>) | 4 / 4 | Compile dispatch, fallback and assembler bodies in `libLLVM` |
| Golden Gate `26B131` Rosetta x86_64 | AIR lowering/runtime linker | [`libGPUCompilerImpl-32023-device-lower-focused.md`](<D:/metalre-scratch/macos-26-27/26B131-rosetta/lowering/libGPUCompilerImpl-32023-device-lower-focused.md>) | 1 / 1 | `DeviceLowering::lower` order and branch predicates checked against arm64e using the focused body and resolved survey calls |
| Golden Gate `26B131` Rosetta x86_64 | Metal binary archive | [`Metal-archive-focused.md`](<D:/metalre-scratch/macos-26-27/26B131-rosetta/lowering/Metal-archive-focused.md>) | 6 / 6 | AIRNT materialization and archive recompilation calls |
| Golden Gate `26B131` AGX G17P archive | Native object output | [`agx-g17p-native-validated/inventory.json`](<D:/metalre-scratch/macos-26-27/26B131-arm64e/lowering/agx-g17p-native-validated/inventory.json>) | 132 objects; 5,339,034 code bytes | Raw bytes verified against the archive. Shipping decoder walked all objects and selected barrier boundaries were round-tripped. |

The native Intel survey inputs are under
[`25G342-x86_64h/userspace-survey/`](<D:/metalre-scratch/macos-26-27/25G342-x86_64h/userspace-survey/>).
The Rosetta survey inputs are under
[`26B131-rosetta-survey/`](<F:/metalre-26-27-archive/26B131-rosetta-survey/>).
The focused reports and selected Mach-O inputs, both b100 firmware images, and the
validated G17P exports have SHA-256-verified copies in the
[compiler decompilation archive](<F:/metalre-26-27-archive/compiler-decompilation/>).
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
The scan advances by two bytes at an unrecognized word. Subsequent instructions and their
boundaries are tentative until a known symbol. The 132 objects provide 324 distinct
per-object symbol offsets for restarting the scan. The objects have no section or dynamic
relocations, and the legacy decoder's branch targets add no independently verified
boundaries. The G17P archive supplies a
native output sample. The local Golden Gate APFS image contains that archive at the
same path and its SHA-256 is
`2c2f260052a026704844cacf1ff8e1d31f2db365b16dfe946c9dc63c9789db3e`. The Tahoe
System Cryptex listing contains framework metallibs but no `AGXMetal` bundle archive,
and the Golden Gate listing contains G15–G18 archives but no G13 archive. Neither
System Cryptex supplied a G13 sample for a matched M1 comparison.

The G17P archive itself identifies all 132 objects by name. Its `AIR_OBJECT` table links
native offsets to `AIR_MODULE` hashes. These resolve to the same names in the embedded
`MTLB` name/hash records, descriptors, reflection and `__GPU_LD_MD`. For example,
archive offset `0x1a690` resolves to `bitonicSortPairs16`. Only one object matches its
name by row order, so table order cannot serve as the join. The archive names
`Shaders_release.metallib` and declares an empty AIR payload section. None of its names
match the 234 distinct entry names or 251 distinct LLVM definitions in the 239 compared
Golden Gate framework AIR records. No wrapped-module digest matches were found either.
[Native archive inventory](<D:/metalre-scratch/macos-26-27/26B131-arm64e/lowering/agx-g17p-native-validated/inventory.json>)

A wider source search parsed 3,985 wrapped LLVM modules across the distinct files from
130 extracted metallib paths. None matched the native archive's names or module digests.
The Golden Gate Rosetta cryptex's G17P MTLB lists the same 132 name/digest pairs and also
has an empty AIR section. The search covers the preserved extracts and readable
cryptexes. Both preserved restore ZIPs end inside their main OS images and lack ZIP
central directories. The Tahoe `094-96884-092.dmg.aea` member is short by
4,120,047,292 bytes and Golden Gate's `141-12228-174.dmg.aea` member by 2,938,411,271.
CRC-verified APFS walks of Tahoe's App Cryptex and Golden Gate's upgrade ramdisk
found zero metallibs.
Apple's CDN returned readable ZIP central directories through HTTP ranges. They
identify stored main OS members of 10,334,765,056 bytes for Tahoe and 11,274,289,152
bytes for Golden Gate. Initial filesystem range scans timed out. Anchoring the scan
at the driver bundle paths recovered 16 Tahoe and 25 Golden Gate metallibs in about
9.2 MB and 22.0 MB of HTTP range payload, respectively. The 23 SHA-256-distinct runtime
AIR files contain 3,690 wrapped modules, with zero G17P name or digest matches. The
newly read Golden Gate `Archive_release.metallib` matches the original 132-object
sample byte-for-byte. `Archive_release_gen2.metallib` adds an independent subtype
`0x143` archive with 40 compute objects and an empty embedded AIR section. Its 40 names
and 40 module hashes are disjoint from the original archive's. None match the 3,690
runtime modules by name or hash. Its names also miss the preserved Golden Gate framework
AIR definitions, and the two offline probe libraries match by neither name nor hash.
The targeted driver resources yielded neither `Shaders_release.metallib` nor a G13
native archive.
[Tahoe manifest](<D:/metalre-scratch/macos-26-27/25G83-BuildManifest.plist:12157>) ·
[Golden Gate manifest](<D:/metalre-scratch/macos-26-27/26B131-BuildManifest.plist:13213>) ·
[Main OS inventory](<F:/metalre-26-27-archive/compiler-decompilation/main-os-metallib-inventory.json>) ·
[Tahoe extracted resources](<F:/metalre-26-27-archive/compiler-decompilation/25G83-arm64e/lowering/main-os-shader-anchored/>) ·
[Golden Gate extracted resources](<F:/metalre-26-27-archive/compiler-decompilation/26B131-arm64e/lowering/main-os-shader-anchored/>) ·
[Gen2 name and hash comparison](<F:/metalre-26-27-archive/compiler-decompilation/g17p-gen2-air-comparison.json>)

The legacy decoder labels 807 offsets `threadgroup_barrier` and 797 `memory_barrier`.
Every label follows an unresolved word since the preceding symbol. Across all 132 raw
exports, the four AGX2 probe byte pairs
occur at 1,146 (`0d 00`), 464 (`68 00`), 41 (`b5 01`), and 45 (`f5 03`)
even offsets, with zero hits at any `__text` symbol start.

Golden Gate's shipping AGX3 disassembler registers `getInstruction` at `0x2224d8118`,
which reaches the low-level decoder at `0x2223d4b04` through `0x2223d5260`. A replay
of the low-level decoder used G17P's index `0`, the shipped code and tables, and
private emulator substitutions for pointer authentication and scratch-memory helpers.
Starting at the preserved symbols, the decoder reported positive instruction widths
to the next symbol or section end across all 132 objects, 324 symbol-delimited spans
and 5,339,034 code bytes. The walks from `_agc.main` report 1,160 USC enum `4` barriers.
One representative of each of the six byte forms re-encoded exactly.
[Decoder registration](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:1626210>) ·
[Decode call path](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:1626709>) ·
[Archived decoder replay](<F:/metalre-26-27-archive/compiler-decompilation/26B131-arm64e/lowering/AGX3-G17P-native-decoder-replay.txt>) ·
[Replay source](<D:/metalre-scratch/macos-26-27/26B131-arm64e/lowering/probe-agx3-g17p-native-decoder.py>)

The same decoder walked all 126 symbol-delimited spans and 4,224,908 code bytes in
the 40 Gen2 objects. It decoded 193 enum `4` barriers, all from `_agc.main`. Counts
were 142 for `07 04 54 61 09 00`, 40 for `07 04 54 85 08 00` and 11 for
`07 04 64 85 08 00`. A representative of each form re-encoded exactly. The first
form matches the conditional scan replay in both independent archives.
[Gen2 decoder replay](<F:/metalre-26-27-archive/compiler-decompilation/26B131-arm64e/lowering/AGX3-G17P-gen2-native-decoder-replay.txt>) ·
[Gen2 raw code and tentative legacy listings](<F:/metalre-26-27-archive/compiler-decompilation/26B131-arm64e/lowering/agx-g17p-gen2-native-validated/>)

| USC enum `4` bytes | Decoded count |
|---|---:|
| `07 04 24 61 09 00` | 1 |
| `07 04 24 85 08 00` | 1 |
| `07 04 54 61 09 00` | 789 |
| `07 04 54 84 0a 00` | 2 |
| `07 04 54 85 08 00` | 314 |
| `07 04 64 85 08 00` | 53 |

The `genericBVHNodesPrefixSum` walk starts at `_agc.main` (`__text+0x80`) and reaches
the section end (`+0x2f4`) in 80 instructions. Its 12-byte enum `81` instruction at
`+0x170` contains the legacy decoder's `68 00` label at `+0x176`. Two six-byte
barriers at `+0x19e` and `+0x212` contain `07 04 54 61 09 00`. Both fail the
five-byte truncation controls and re-encode byte-for-byte. In two other shaders,
the shipping decoder and PC-relative fixup independently reproduce branches directly
to barrier instructions. The fixup uses `target − instruction start`.

| Archived shader | Branch offset in `__text` | Barrier offset in `__text` | Archive offset | Barrier bytes |
|---|---|---|---|---|
| `genericBVHNodesPrefixSum` | — | `0x19e` and `0x212` | `0x4b8ae` and `0x4b922` | `07 04 54 61 09 00` |
| `plocCountLeafHandles` | `0xc976` | `0xc830` | `0x16b680` | `07 04 24 61 09 00` |
| `plocExpandSplitLeaves` | `0xc412` | `0xc2c2` | `0x43e9e2` | `07 04 24 85 08 00` |

These are shipping archive boundaries and instruction identities. The AIR that produced
the archived shaders remains unidentified, and the raw exports and tentative legacy
listings are preserved.
[Prefix-sum raw export](<D:/metalre-scratch/macos-26-27/26B131-arm64e/lowering/agx-g17p-native-validated/143-0004b460.bin>) ·
[Legacy listing](<D:/metalre-scratch/macos-26-27/26B131-arm64e/lowering/agx-g17p-native-validated/143-0004b460.asm:146>) ·
[Branch fixup](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/libLLVM.dylib-BF7E705C-2FE2-3C0C-AAA8-D67D03B9D9E0.asm:1360221>)

### Recompilation boundary

The extracted AIR is an LLVM bitcode payload held inside a metallib function record. The
current tools can decode that payload and write readable LLVM IR, but they do not produce
the private AIRNT object and pipeline-script structures consumed by the AGX emitter. The
compiler's own serialization path is present in the decompilation. It creates a MetalLib
executable for the module target triple, inserts a Metal function and writes a metallib
memory buffer. Reaching that path still requires Apple's private compiler libraries and
their matching runtime environment.

The Metal surveys retain the archive selectors in all four environments. Native Intel
Tahoe and Golden Gate Rosetta additionally have recovered method bodies.
`materializeAIRNTBlockForKey:reflectionType:` gets the function ID from `MTLBinaryKey`
and looks it up in `_executableFileIndex` to obtain the executable and driver-reflection
offsets and lengths. It slices the archive's backing dispatch data. On success it caches
an `MTLBinaryEntry` and removes the executable-index row. `materializeAllAIRNTLegacy`
copies a stored `MTLHashKey` and
constructs an `MTLBinaryKey` wrapper before requesting materialization.

`recompilePipelinesToArchive:error:` walks `_airntPipelineList`, selects from
`_airntObjectList`, and rebuilds descriptors from the stored AIR scripts. The cases
are render (`0`), compute (`1`), tile (`2`) and mesh render (`3`). Optional function
indices use `0xffffffff` for absence. Each recognized case hands the rebuilt descriptor
to the corresponding destination archive method. The bodies distinguish invalid-file
and compilation-failure errors. The no-index `newRecompiledFunctionWithAIRNTObject:`
wrapper supplies index zero. The indexed worker uses `newFunctionWithHash:` on native
Intel Tahoe and `newFunctionWithHash:linkResolver:` on Golden Gate Rosetta. The
corresponding arm64e surveys retain the same build-specific selectors.

For a nonzero reflection request, the x86-64 materializer can add the archive's
default driver-reflection bit. Mask `0x2` selects the driver slice and `0x4` selects
the reflection-index lookup. That index uses a hash of the 32-byte function digest
followed by the 8-byte binary position. The recovered ivar offsets differ between
Tahoe and Golden Gate, so the matching control flow leaves archive interchange and
the full AIRNT schema unverified.

The native Intel `MTLHashKey` array constructor takes 256-bit component hashes and
32-bit tool tags. It keeps the first hash first, sorts the following untagged hashes
by byte order, and appends the tagged hashes in input order. Tag values `0x402`,
`0x403` and `0x408` set mask bits `0x2`, `0x4` and `0x8`. SHA-256 over the concatenated
component hashes produces the 32-byte digest at `+0x18`. Equality compares the packed
mask and that full digest. The digest-only constructor copies a supplied digest.

In the native Intel Metal disassembly, `MTLCompiler`'s
`getFunctionId:airScript:vendorPluginFunctionId:bitcodeHashList:` supplies the function's
`bitCodeHash`, dependency hashes, GPU compiler script hash (`0x402`), vendor plug-in
function ID (`0x403`) and framework AIR script hash (`0x408`). The legacy archive loader
can also rebuild keys from stored hash/tag arrays. A complete input tuple for a selected
framework function and its association with a G17P archive record remain unverified.
[Native Intel Metal disassembly](<D:/metalre-scratch/macos-26-27/25G342-x86_64h/core-userspace-survey/Metal-6F93BBF4-F2EA-3F4B-904D-1E907FAF705A.asm>)

Golden Gate Rosetta uses the same three tool tags in its request path. The caller
collects dependency hashes from visible and private visible functions, hashes the
actual compute script and obtains the vendor plug-in function ID from the device.
This overload emits all three tagged slots and packs the mask as
`(dependency_count << 4) | 0xf`. The stateless and required-keys callers use the
overload with an empty dependency vector.
Rosetta's framework passes `object_prefix_sum_kernel` from `MTLMeshShaderEmulator.metallib`
to `newComputePipelineStateWithFunction:error:`. The preserved library supplies the
primary `bitCodeHash`, `80ce46fd285072f3f51d0cc029f0d706f6581a3cca26b7f1de01a45bedb4cc36`,
which is SHA-256 of the 5,184-byte AIR wrapper. The framework convenience method
creates a default compute descriptor and sets only `computeFunction`.
[Rosetta key caller](<F:/metalre-26-27-archive/26B131-rosetta-survey/Metal-48F171CD-FACE-36BC-B493-35D09729952E.asm:457878>) ·
[Framework pipeline creation](<F:/metalre-26-27-archive/26B131-rosetta-survey/Metal-48F171CD-FACE-36BC-B493-35D09729952E.asm:341127>)

The reconstructed default descriptor produces a 416-byte `AIRP` script with SHA-256
`b3058adb95d5624a2de6667732c99ddeca7924bf5f5520e91155f5b594244848`. The FlatBuffers
rebuild matches the Rosetta serializer replay with stubbed Objective-C getters. The
cached GPUCompilerUtils hash routine returns 32 zero bytes for `0x402` on this input
and a nonzero digest when required threads change to `[32, 1, 1]`. The ordinary
framework compute arm supplies 32 zero bytes for `0x408`. The fast-math replacement
branch can alter that component. The raw `AIRP` SHA-256 verifies the rebuilt bytes.
Rosetta's outer request holds `airScript` at `+0x128` and writes its offset and size
at wire-header `+0xc4` and `+0xc8`.
[FlatBuffers rebuild](<F:/metalre-26-27-archive/compiler-decompilation/26B131-rosetta/lowering/rebuild-prefix-sum-airp.py>) ·
[Reconstructed script](<F:/metalre-26-27-archive/compiler-decompilation/26B131-rosetta/lowering/object_prefix_sum_kernel-default.airp>) ·
[Hash dispatch](<F:/metalre-26-27-archive/26B131-rosetta-survey/Metal-48F171CD-FACE-36BC-B493-35D09729952E.asm:429988>) ·
[Wire fields](<F:/metalre-26-27-archive/26B131-rosetta-survey/Metal-48F171CD-FACE-36BC-B493-35D09729952E.asm:43887>)

G17P sets `0x403` from `ProgramKey<6,0>::getFunctionId` at `0x25136d760`. The call
uses the root of the AGX pipeline script, with `ComputeProgramKey::addToDigest` at
`0x2518f211c` hashing tagged differences from `defaultComputeDescriptor()`. The
wrapper can also hash serialized vertex-format data. G13G has the same request shape
with its own ID helper.
[G17P request](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/AGXMetalG17P-476834F4-98A2-3A52-B16C-2FFEA467AB9B.asm:736426>) ·
[G17P digest fields](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/AGXMetalG17P-476834F4-98A2-3A52-B16C-2FFEA467AB9B.asm:2196753>) ·
[G13G request](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/AGXMetal13_3-0A57038E-467A-3697-94C2-0220A1C4AE8D.asm:447538>)

For the reconstructed default request, the G17P compute key factory reads a zero
buffer mutability bitmap and zero values in the descriptor fields used by the digest.
The cached key's vtable slot `0x26de36890` resolves to `0x2518f211c`. Emulation of the
factory and ID wrapper supplied the saved `AIRP`, empty dependency vectors, an
omitted-field default descriptor and host SHA-256 hooks. The real key digest and
vertex-format helper ran without supplying hash bytes. Changing the key maximum to
32 added the two-byte tag `06 00` and four-byte value `20 00 00 00`. The default
`0x403` candidate is SHA-256 of the empty stream,
`e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855`.
[Factory call](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/AGXMetalG17P-476834F4-98A2-3A52-B16C-2FFEA467AB9B.asm:735725>) ·
[Default descriptor initializer](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/AGXMetalG17P-476834F4-98A2-3A52-B16C-2FFEA467AB9B.asm:2199266>) ·
[Default vendor ID replay](<F:/metalre-26-27-archive/compiler-decompilation/26B131-arm64e/lowering/G17P-default-vendor-id-probe.txt>)

Combining that G17P candidate with the preserved AIR hash and Rosetta's default
`0x402` and `0x408` values gives a reconstructed zero-dependency mask `0xf` and
digest `fd3dcbeae3a77b52653bdef01e5e74a5cf16f4af92f55b24a7c8b9181327eb0a`.
This calculation assumes the ordinary framework defaults and the replayed G17P
key state; it is a static G17P candidate for the reconstructed Rosetta default
script, not a captured device-populated G13G key. A live emitted ID on either AGX
family remains unverified.

The default framework descriptor supplies `maxTotalThreadsPerThreadgroup = 0` and
required threads `(0, 0, 0)`. G13G copies that maximum into its compute key at `+0x38`.
`ValidateMaxTTPTGKernelPass` then reconciles the AIR metadata and the request's maximum
before the barrier optimizer. The saved AIR lacks a maximum, so both zero inputs leave
the effective maximum at zero and skip the `1..32` rewrite gate for that reconstructed
request. The G13G driver can calculate a public pipeline maximum after a zero compiler
reply. The AGX request and public pipeline value for this kernel remain unobserved.
[G13G descriptor maximum](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/AGXMetal13_3-0A57038E-467A-3697-94C2-0220A1C4AE8D.asm:446959>) ·
[Validation pass](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/AGXCompilerCore-C0B5DAB1-5876-36F9-813C-C514BE1F19A3.asm:159972>) ·
[Driver reply fallback](<D:/metalre-scratch/macos-26-27/26B131-arm64e/userspace-survey/AGXMetal13_3-0A57038E-467A-3697-94C2-0220A1C4AE8D.asm:671883>)

**Correction, 2026-12-13.** The earlier `0x7` calculation stopped at the first
`AIR_HASHES` row. Metal follows its child range and appends `0x408`, including
the 32 zero bytes in that slot. The complete `bitonicSortPairs16` key has mask
`0xf` and digest `46a490f00d68da7c8942a7724be88d9ed7e5c3a0de6f524f3576e7ed2d2df360`.
The Rosetta loader and constructor replay agreed with `tools/metallib_keys.py`
on all 2,156 entries. G13G and G17P also agreed on the default vendor digest
for the reconstructed framework script. The [AIRNT handoff](<D:/nerd shit/other projects/vault/codex/Projects/mac-os/Metal-Compiler/2026-12-13 AIRNT compute archive keys.md>)
links the decompilations, descriptor checks and archive inventory.
[G17P archive bytes](<F:/metalre-26-27-archive/compiler-decompilation/26B131-arm64e/lowering/apfs-g17p/System/Library/Extensions/AGXMetalG17P.bundle/Contents/Resources/Archive_release.metallib>) ·
[Archive key loader](<F:/metalre-26-27-archive/26B131-rosetta-survey/Metal-48F171CD-FACE-36BC-B493-35D09729952E.asm:216721>)

Consequently, this workspace can reproduce AIR extraction, LLVM-IR comparison, compiler
call-graph evidence and byte-verified native-object extraction. It cannot currently
recompile a representative AIR payload into a fresh G13 or G17P object. A meaningful
byte comparison would require a matching Apple compiler/plugin execution, the target
architecture selection and a way to associate the resulting object with the source AIR
function. The available G17P archive remains an independent native sample until those
three inputs exist. Apple's documented `metal-tt` workflow can take a compatible original
Metal IR metallib and a pipeline description for offline cross-compilation. The translator
is unavailable in the checked environment. Acceptance of the preserved framework libraries
and emission for G13 or G17P have not been tested.
[Apple's Metal translator documentation](https://developer.apple.com/documentation/metal/compiling-binary-archives-from-a-custom-configuration-script)

The original Tahoe `MTLECBE.metallib` supplies a small offline probe. Its entry
`progressTrackKernel` performs one aligned 32-bit store and returns. The probe bundle
contains the original library beside a `.mtlp-json` that names that entry as its only
compute pipeline. Both files match across the scratch and archive copies. Apple
documents `applegpu_g13g` as an archive target. The Golden Gate bundle also stages
the original `MTLECBE.metallib` and `MTLMeshShaderEmulator.metallib`, with one
compute pipeline description each for `progressTrackKernel` and
`object_prefix_sum_kernel`. The libraries and both descriptions match across the two
volumes. Xcode 27.2 plus Metal Toolchain `27B47` is the version-aligned candidate
for the Golden Gate AIR. Both builds' probe inputs still await execution.
[Tahoe probe AIR](<D:/metalre-scratch/macos-26-27/25G83-arm64e/lowering/air-ir/MTLECBE.metallib/000-progressTrackKernel.ll>) ·
[Tahoe probe bundle](<F:/metalre-26-27-archive/compiler-decompilation/25G83-arm64e/lowering/metal-tt-probe/>) ·
[Golden Gate probe bundle](<F:/metalre-26-27-archive/compiler-decompilation/26B131-arm64e/lowering/metal-tt-probe/>) ·
[Apple archive targets](https://developer.apple.com/documentation/metal/creating-binary-archives-from-device-built-pipeline-state-objects) ·
[Apple's toolchain component index](https://devimages-cdn.apple.com/downloads/xcode/simulators/index2.dvtdownloadableindex)

The relevant retained Metal symbol survey is in
[the baseline Metal symbols](<D:/metalre-scratch/macos-26-27/baseline-smoke/Metal-AD660F07-B96D-3C9A-80CE-097A5D91A474.symbols.json>).

## M1 firmware queue and scheduler

The host-side `AGXG13G` queue code is paired with the `b100` RTKit firmware image from
`armfw_g13g.im4p` on each build. Firmware diagnostic string references identify candidate
functions, and instruction and decompiler cross-checks establish the behaviors below.
The hardware stepping that loads this payload still needs a live observation.

### Host to firmware

`AGXCLWorkQueue::submitCommand` prepares the compute command through its channel and
enqueues an `AGXWorkQueue::submitCommandToFirmware` block with the work queue, channel
and descriptor. The block loads the producer
index from channel `+0xf4`, uses capacity at `+0x58`, and writes one eight-byte entry at
`ring_base[producer % capacity]`, with the base pointer at `+0xe8`. The worker increments
the producer index. The sequence occurs at `0xfffffe0008959774` on Tahoe and
`0xfffffe0008b3f100` on Golden Gate. This is the work queue ring. The control ring below
uses a different record format.
[Tahoe work queue](<D:/metalre-scratch/macos-26-27/25G83-arm64e/firmware-execution/AGXG13G.md:101>) ·
[Golden Gate work queue](<D:/metalre-scratch/macos-26-27/26B131-arm64e/firmware-execution/AGXG13G.md:101>)

In Golden Gate, `AGXFirmware::submitCLChannel` reserves an
`AGFIAcceleratorDataMasterEntry`, passes data-master value `2` and the channel to the
entry writer, issues `dmb ish`, and advances the ring producer index modulo 256.
`AGXArmFirmware::submitCLChannel` can then send the compute mailbox word
`0x83000000000002 | ((index & 7) << 2)`. Tahoe has the same wrapper and handoff to the
base compute submitter. Submission of the selected AIR kernel remains unobserved.
[Golden Gate data-master ring](<D:/metalre-scratch/macos-26-27/26B131-arm64e/kernel-survey/com.apple.AGXG13G-0F32D385-4EE0-3F1D-9F0A-7AEBDD39E4CF.asm:73740>) ·
[Golden Gate mailbox word](<D:/metalre-scratch/macos-26-27/26B131-arm64e/kernel-survey/com.apple.AGXG13G-0F32D385-4EE0-3F1D-9F0A-7AEBDD39E4CF.asm:111997>) ·
[Tahoe wrapper](<D:/metalre-scratch/macos-26-27/25G83-arm64e/kernel-survey/com.apple.AGXG13G-9590C128-01B2-3A95-8BD4-132CC8984315.asm:109356>)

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
| Control-mode enable / disable | `0x10` / `0x11` | `0xf` / `0x10` | Sets or clears the mode flag and calls the mode-update helper. |
| Indexed state retirement | `0x14` | `0x13` | Checks the stored value for the supplied index, clears the matching entry and updates reference state. |
| Engine-state reset | `0x15` | `0x14` | Clears per-engine state and publishes the supplied state value through the record's pointer. |
| Recovery request | `0x16`, `0x2f` | `0x15`, `0x30` | Sets a recovery flag and calls the build's shared request helper. |
| Control values | `0x17`, `0x18` | `0x16`, `0x17` | Stores two firmware control values in separate cases. |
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

On both builds, command type `0xa` calls the state reset helper when the record's
second word is zero. The helper is `0xffffff8000026b00` on Tahoe and
`0xffffff8000027ae4` on Golden Gate. It refreshes the timebase, rebuilds the callback tables when requested,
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
callback updates its channel in-flight count at `+0x9c` on Tahoe and `+0x70` on Golden
Gate. After writing the consumer index, it can call the RTKit cache clean/invalidate
helper. In both builds `AGXCLChannelSKU::submitBuffer` writes a type-3 stamp record
with two addresses at `+0x298` and `+0x2a0`, a value at `+0x2a8` and an event stamp
index at `+0x2ac`. The firmware post-processing callback uses command `+0x2b0` to
choose a slot in the array at stamp-state `+0x74`, stores `command + 0x298` in that
slot, and sets the corresponding pending bit at stamp-state `+0x70`. The ordinary
stamp-retirement path can publish a buffered successor at the current stamp plus
256 and set event bit `0x8` for firmware waiters.
[Tahoe stamp fields](<D:/metalre-scratch/macos-26-27/25G83-arm64e/kernel-survey/com.apple.AGXG13G-9590C128-01B2-3A95-8BD4-132CC8984315.asm:37889>) ·
[Golden Gate stamp fields](<D:/metalre-scratch/macos-26-27/26B131-arm64e/kernel-survey/com.apple.AGXG13G-0F32D385-4EE0-3F1D-9F0A-7AEBDD39E4CF.asm:38503>) ·
[Tahoe firmware type-3 path](<D:/metalre-scratch/macos-26-27/25G83-arm64e/firmware-execution/rtkit-compute-post.asm:267>) ·
[Golden Gate firmware type-3 path](<D:/metalre-scratch/macos-26-27/26B131-arm64e/firmware-execution/rtkit-compute-post.asm:268>)

### Firmware stamp publication and host event consumption

The b100 producer snapshots the stamp state, collects the pending bit and entry from
`+0x70` and `+0x74`, and clears the live copies. At `0xffffff800001acb0` on Tahoe and
`0xffffff800001b754` on Golden Gate, it loads the saved record pointer. It reads the
address pair and the value/index pair from the record, stores the value through the
first address, and sets the event's bit for that index. The publish path writes type `1`
at record `+0x0`, two 64-bit stamp masks at `+0x4` and `+0xc`, and a 16-bit count at
`+0x14`. It copies 72 bytes into a 256-entry firmware event ring, advances the producer
at ring state `+0x20` between barriers, and sends payload `0x42000000000000` on endpoint
`0x20`. The send call sites are `0xffffff800001adfc` and `0xffffff800001b8a4`.
[Tahoe saved-record consumer](<F:/metalre-26-27-archive/compiler-decompilation/25G83-arm64e/firmware-execution/rtkit-stamp-event-producer-full.asm:300>) ·
[Tahoe event publication](<F:/metalre-26-27-archive/compiler-decompilation/25G83-arm64e/firmware-execution/rtkit-stamp-event-producer-full.asm:326>) ·
[Golden Gate saved-record consumer](<F:/metalre-26-27-archive/compiler-decompilation/26B131-arm64e/firmware-execution/rtkit-stamp-event-producer-full.asm:294>) ·
[Golden Gate event publication](<F:/metalre-26-27-archive/compiler-decompilation/26B131-arm64e/firmware-execution/rtkit-stamp-event-producer-full.asm:320>)

The firmware's type-4 producer uses the same event-ring pointer pair and notification.
On the host, `AGXFirmware::drainFirmwareEventRing` uses a validator at `+0x7d8` on
Tahoe and `+0x7b0` on Golden Gate. The type-1 branch reads the two stamp masks,
iterates their set bits as stamp indices `0..127`, and calls the event machine with
`(index, 0)`; the drain can then take its stamps-updated path. The statistics
validator used by `drainFirmwareRings` lives at `+0x7a8` and `+0x780`. Golden Gate's
host initializer loads fields `+0x870` and `+0x890` into the event validator state
at `+0x7b8` and `+0x7c0`. Separately, mapping handles at `+0x8b0` and `+0x8d0` are
passed through mapping calls and stored in a host structure. The b100 producer reads
a ring pointer pair at `+0x1c0` from firmware state reached through its saved
startup-state pointer. The available static evidence does not prove that these
host and firmware pointer pairs resolve to the same shared allocation.

The notification payload's upper type bits identify it as type `2` to
`AGXArmFirmware::receivedMessageFromAKF`; that receiver selects a role object and
calls its indirect slot `+0x258`. The exact slot target has not been resolved to the
event-ring drain. The host's separate `handleEvent` path maps interrupt index `4`
to `drainFirmwareRings(true)`, which invokes the event-ring drain. On command
submission, the host also updates event barriers and calls
`generateMTLFenceBarrier` for an `IOGPUEvent`. The inspected code does not join that
fence event identity to the firmware stamp index or the saved type-3 record.
Consequently the static producer, type-1 consumer and host fence builder are now
individually traced, but their cross-address-space allocation, mailbox callback,
descriptor-to-stamp identity and fence-retirement correlation remain open. No
matched live M1 trace correlates those steps.
[Tahoe type-1 host consumer](<D:/metalre-scratch/macos-26-27/25G83-arm64e/kernel-survey/com.apple.AGXG13G-9590C128-01B2-3A95-8BD4-132CC8984315.asm:67971>) ·
[Golden Gate type-1 host consumer](<D:/metalre-scratch/macos-26-27/26B131-arm64e/kernel-survey/com.apple.AGXG13G-0F32D385-4EE0-3F1D-9F0A-7AEBDD39E4CF.asm:69520>) ·
[Golden Gate post-drain calls](<D:/metalre-scratch/macos-26-27/26B131-arm64e/kernel-survey/com.apple.AGXG13G-0F32D385-4EE0-3F1D-9F0A-7AEBDD39E4CF.asm:70215>) ·
[Golden Gate type-4 ring write](<D:/metalre-scratch/macos-26-27/26B131-arm64e/firmware-execution/rtkit-data-master-registration.md:1192>) ·
[Golden Gate host validator setup](<D:/metalre-scratch/macos-26-27/26B131-arm64e/kernel-survey/com.apple.AGXG13G-0F32D385-4EE0-3F1D-9F0A-7AEBDD39E4CF.asm:79324>) ·
[Golden Gate shared ring pointer writes](<D:/metalre-scratch/macos-26-27/26B131-arm64e/kernel-survey/com.apple.AGXG13G-0F32D385-4EE0-3F1D-9F0A-7AEBDD39E4CF.asm:76074>) ·
[Golden Gate mailbox receiver](<D:/metalre-scratch/macos-26-27/26B131-arm64e/kernel-survey/com.apple.AGXG13G-0F32D385-4EE0-3F1D-9F0A-7AEBDD39E4CF.asm:92481>) ·
[Golden Gate host interrupt dispatch](<D:/metalre-scratch/macos-26-27/26B131-arm64e/firmware-execution/host-event-handler.md:6>) ·
[Golden Gate submission fence barrier](<D:/metalre-scratch/macos-26-27/26B131-arm64e/kernel-survey/com.apple.AGXG13G-0F32D385-4EE0-3F1D-9F0A-7AEBDD39E4CF.asm:42610>)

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
