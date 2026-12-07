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
assembly. The exact pass sequence, per-operation AGX instruction selection and correlation
with freshly compiled machine code remain unverified.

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
| `8` | yes | yes | Matches a control sequence against the firmware sequence counter, updates a per-engine status word and records a completion event. |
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

This inventory identifies firmware-side control and completion state transitions. The
records are not themselves an identified GPU command stream. The reviewed cases call
helpers, update shared queue state and arm completion bits, while the engine register
programming performed by those helpers still requires separate tracing.

Three helper bodies sharpen that boundary. Command type `4` calls
`0xffffff800001e3d0` on Tahoe and `0xffffff800001ef7c` on Golden Gate. Those helpers
clear the shared scheduler masks, initialize the 256-entry control structures, walk
each engine's 56-byte command descriptors and rebuild the per-engine ready masks. The
engine-state stride changes from 1,328 bytes to 1,336 bytes. Command type `5` calls
`0xffffff80000214d4` and `0xffffff80000222b4`, which apply the dashboard or engine
enable state, clear or repopulate control records and wait for the associated firmware
poll state.

Command type `8` calls `0xffffff8000023068` on Tahoe and `0xffffff8000023f34` on
Golden Gate. The helper returns immediately when its producer and consumer indices
match. Otherwise it prepares the selected engine, writes a mailbox word with class
`0xf0000` and an argument in the high 32 bits, waits for the firmware status bit, and
copies command words from the source ring into the destination ring. It handles command
buffers from `0x8000` through `0x20000` bytes in the recovered branch and updates the
engine queue pointers and hardware-facing descriptor fields before the final barrier.
The helper then writes packed queue-descriptor fields, issues a data barrier and calls
the engine-specific finalizer. This is the strongest static evidence for the firmware
command-transport step. The register names and the GPU microcommand meanings remain
unresolved.

The type-8 helper's engine finalizers expose the completion handshake without naming
the underlying registers. Tahoe and Golden Gate each write three dependent-poll words,
wait for a status bit with a 28–30 microsecond floor, and then read four packed fields
from a per-engine descriptor: two 22-bit values, an upper flag bit and a low ready bit.
The helper derives the next queue index modulo the engine ring capacity and publishes
those fields before the final data barrier. This establishes a firmware-to-engine
command/acknowledgement protocol; it does not identify the hardware register block or
prove that a Metal submission reached this path on a live device.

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
